# EdgeViewer — Android + OpenCV(C++) + OpenGL ES + Web Viewer

EdgeViewer is a realtime camera → native OpenCV (C++) → OpenGL ES renderer on Android, plus a minimal TypeScript web viewer showing a saved processed frame.

This repo includes:
- Camera2 + ImageReader capture (Kotlin)
- JNI bridge to native C++ (NDK) that runs OpenCV Canny or grayscale
- OpenGL ES 2.0 GLSurfaceView renderer (texture upload of RGBA frames)
- Minimal TypeScript web viewer that displays a base64 sample processed frame and overlays FPS/resolution

Important: You must add OpenCV Android SDK locally (instructions below) before building.

Quick start (minimal)
1. Place OpenCV Android SDK folder at the project root as `OpenCV-android-sdk` (see details below).
2. Open the project in Android Studio (ensure NDK & CMake installed).
3. Build & Run on a real device (API 24+ recommended). Grant camera permission.
4. For the web viewer:
   - cd web
   - npm install
   - npm run build
   - serve the web folder (e.g., python3 -m http.server 8080) and open http://localhost:8080

Features implemented
- Camera2 + ImageReader capture (YUV_420_888)
- JNI: NV21 byte[] → native C++ (OpenCV) conversion & optional Canny
- GL renderer: upload RGBA bytes to texture and draw a textured quad with simple shaders
- Toggle button to switch processed/raw
- Web viewer (TypeScript) showing a base64-embedded PNG + FPS/resolution overlay

Where to add OpenCV
- Download OpenCV Android SDK from https://opencv.org/releases/
- Unzip and put the folder in the project root and name it exactly `OpenCV-android-sdk`
- Edit `app/src/main/cpp/CMakeLists.txt` if using a different path (see in-file comments)

How to export a processed PNG for the web viewer
- Convert the RGBA byte[] to a Bitmap in Kotlin and write a PNG to external files. Then base64 it into `web/src/index.ts` or copy the PNG to `web/` and update the viewer.

Architecture (short)
- Camera2 (Kotlin) → ImageReader (YUV_420_888) → convert to NV21 in Kotlin → JNI call processFrameNV21(nv21, w, h, doCanny).
- Native C++ (OpenCV): NV21 → Mat → Canny (optional) → return RGBA bytes to Java.
- GLSurfaceView renderer uploads RGBA via glTexImage2D and draws a textured quad.
- Web viewer: TypeScript loads a base64 PNG and shows FPS/resolution overlay.

Recommended commits (I include the exact git commands after the files)
- chore: scaffold
- feat(camera): Camera2 + NV21 conversion
- feat(native): JNI bridge + NV21→RGBA
- feat(opencv): Canny processing
- feat(gl): GL renderer & shaders
- feat(ui): toggle/process UI
- feat(web): TypeScript web viewer
- docs: README + screenshots (add them to docs/ locally)

License: educational