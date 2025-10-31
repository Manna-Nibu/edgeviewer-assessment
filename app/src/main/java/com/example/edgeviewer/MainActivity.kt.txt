package com.example.edgeviewer

import android.Manifest
import android.content.Context
import android.graphics.ImageFormat
import android.media.ImageReader
import android.os.Bundle
import android.view.Gravity
import android.view.ViewGroup
import android.widget.Button
import android.widget.FrameLayout
import androidx.activity.result.contract.ActivityResultContracts
import androidx.appcompat.app.AppCompatActivity
import android.hardware.camera2.*
import kotlin.concurrent.thread

class MainActivity : AppCompatActivity() {
    private lateinit var cameraManager: CameraManager
    private var cameraDevice: CameraDevice? = null
    private var captureSession: CameraCaptureSession? = null
    private lateinit var imageReader: ImageReader
    private lateinit var glView: androidx.opengl.GLSurfaceView
    private lateinit var renderer: GLSurfaceRenderer
    private var processing = true

    private val requestPermissionLauncher = registerForActivityResult(ActivityResultContracts.RequestPermission()) { granted ->
        if (granted) openCamera()
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val root = FrameLayout(this)
        setContentView(root, ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT))

        glView = androidx.opengl.GLSurfaceView(this)
        glView.setEGLContextClientVersion(2)
        renderer = GLSurfaceRenderer()
        glView.setRenderer(renderer)
        glView.renderMode = androidx.opengl.GLSurfaceView.RENDERMODE_CONTINUOUSLY

        val toggleBtn = Button(this).apply {
            text = "Toggle Proc"
            setOnClickListener { processing = !processing }
        }

        root.addView(glView, FrameLayout.LayoutParams(FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT))
        val btnParams = FrameLayout.LayoutParams(FrameLayout.LayoutParams.WRAP_CONTENT, FrameLayout.LayoutParams.WRAP_CONTENT)
        btnParams.gravity = Gravity.TOP or Gravity.END
        root.addView(toggleBtn, btnParams)

        cameraManager = getSystemService(Context.CAMERA_SERVICE) as CameraManager
        requestPermissionLauncher.launch(Manifest.permission.CAMERA)
    }

    override fun onResume() { super.onResume(); glView.onResume() }
    override fun onPause() { glView.onPause(); closeCamera(); super.onPause() }

    private fun openCamera() {
        try {
            val cameraId = cameraManager.cameraIdList[0]
            val characteristics = cameraManager.getCameraCharacteristics(cameraId)
            val map = characteristics.get(CameraCharacteristics.SCALER_STREAM_CONFIGURATION_MAP)
            val size = map!!.getOutputSizes(ImageFormat.YUV_420_888)[0]
            imageReader = ImageReader.newInstance(size.width, size.height, ImageFormat.YUV_420_888, 4)
            imageReader.setOnImageAvailableListener({ reader ->
                val image = reader.acquireLatestImage() ?: return@setOnImageAvailableListener
                val nv21 = yuv420888ToNV21(image)
                image.close()
                thread {
                    val outRGBA = if (processing) NativeBridge.processFrameNV21(nv21, size.width, size.height, true)
                                  else NativeBridge.processFrameNV21(nv21, size.width, size.height, false)
                    if (outRGBA != null) renderer.updateFrame(outRGBA, size.width, size.height)
                }
            }, null)

            cameraManager.openCamera(cameraId, object : CameraDevice.StateCallback() {
                override fun onOpened(device: CameraDevice) {
                    cameraDevice = device
                    val surface = imageReader.surface
                    device.createCaptureSession(listOf(surface), object : CameraCaptureSession.StateCallback() {
                        override fun onConfigured(session: CameraCaptureSession) {
                            captureSession = session
                            val captureRequestBuilder = device.createCaptureRequest(CameraDevice.TEMPLATE_PREVIEW)
                            captureRequestBuilder.addTarget(surface)
                            captureRequestBuilder.set(CaptureRequest.CONTROL_AF_MODE, CaptureRequest.CONTROL_AF_MODE_CONTINUOUS_PICTURE)
                            session.setRepeatingRequest(captureRequestBuilder.build(), null, null)
                        }
                        override fun onConfigureFailed(session: CameraCaptureSession) {}
                    }, null)
                }
                override fun onDisconnected(device: CameraDevice) { device.close() }
                override fun onError(device: CameraDevice, error: Int) { device.close() }
            }, null)
        } catch (e: SecurityException) { e.printStackTrace() }
    }

    private fun closeCamera() {
        captureSession?.close(); cameraDevice?.close(); imageReader.close()
    }

    private fun yuv420888ToNV21(image: android.media.Image): ByteArray {
        val width = image.width
        val height = image.height
        val ySize = width * height
        val uvSize = width * height / 2
        val nv21 = ByteArray(ySize + uvSize)
        val yBuffer = image.planes[0].buffer
        val uBuffer = image.planes[1].buffer
        val vBuffer = image.planes[2].buffer
        yBuffer.get(nv21, 0, ySize)
        val chromaRowStride = image.planes[2].rowStride
        val chromaPixelStride = image.planes[2].pixelStride
        var pos = ySize
        for (row in 0 until height / 2) {
            for (col in 0 until width / 2) {
                val v = vBuffer.get(row * chromaRowStride + col * chromaPixelStride)
                val u = uBuffer.get(row * chromaRowStride + col * chromaPixelStride)
                nv21[pos++] = v
                nv21[pos++] = u
            }
        }
        return nv21
    }
}