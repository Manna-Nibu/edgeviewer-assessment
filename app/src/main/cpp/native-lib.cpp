#include <jni.h>
#include <android/log.h>
#include <opencv2/opencv.hpp>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "native-lib", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "native-lib", __VA_ARGS__)

using namespace cv;
using namespace std;

static Mat nv21ToMatRGBA(const uint8_t* nv21, int width, int height) {
    Mat yuv(height + height/2, width, CV_8UC1, (uchar*)nv21);
    Mat bgr;
    cvtColor(yuv, bgr, COLOR_YUV2BGR_NV21);
    Mat rgba;
    cvtColor(bgr, rgba, COLOR_BGR2RGBA);
    return rgba;
}

extern "C"
JNIEXPORT jbyteArray JNICALL
Java_com_example_edgeviewer_NativeBridge_processFrameNV21(JNIEnv* env, jclass clazz, jbyteArray nv21Array, jint width, jint height, jboolean doCanny) {
    jbyte* nv21 = env->GetByteArrayElements(nv21Array, nullptr);
    if (!nv21) return nullptr;

    try {
        Mat rgba = nv21ToMatRGBA(reinterpret_cast<uint8_t*>(nv21), width, height);
        if (doCanny) {
            Mat gray, edges, edgesRGBA;
            cvtColor(rgba, gray, COLOR_RGBA2GRAY);
            Canny(gray, edges, 80, 200);
            cvtColor(edges, edgesRGBA, COLOR_GRAY2RGBA);
            rgba = edgesRGBA;
        }

        int outSize = rgba.total() * rgba.elemSize();
        jbyteArray out = env->NewByteArray(outSize);
        env->SetByteArrayRegion(out, 0, outSize, reinterpret_cast<const jbyte*>(rgba.data));
        env->ReleaseByteArrayElements(nv21Array, nv21, JNI_ABORT);
        return out;
    } catch (const cv::Exception &e) {
        LOGE("OpenCV exception: %s", e.what());
    } catch (...) {
        LOGE("Unknown exception in native processing");
    }

    env->ReleaseByteArrayElements(nv21Array, nv21, JNI_ABORT);
    return nullptr;
}