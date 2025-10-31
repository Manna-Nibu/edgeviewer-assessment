package com.example.edgeviewer

object NativeBridge {
    init { System.loadLibrary("native-lib") }
    external fun processFrameNV21(nv21: ByteArray, width: Int, height: Int, doCanny: Boolean): ByteArray?
}