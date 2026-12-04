#pragma once

#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <android/native_window.h>

namespace SGE {

struct Mat4 {
    float v[16]{};
};

class Renderer {
public:
    bool initialize(ANativeWindow* window);
    void beginFrame();
    void endFrame();
    void shutdown();

    void drawCube(
        const Mat4& vp,
        float x, float y, float z,
        float sx, float sy, float sz,
        float r, float g, float b
    );

private:
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLSurface surface = EGL_NO_SURFACE;
    EGLContext context = EGL_NO_CONTEXT;

    GLuint program = 0;

    GLint positionLoc = -1;
    GLint colorLoc = -1;
    GLint mvpLoc = -1;

    int width = 1;
    int height = 1;

    bool es3 = false;

    bool createShaders();
};

Mat4 identity();
Mat4 multiply(const Mat4& a, const Mat4& b);
Mat4 translate(float x, float y, float z);
Mat4 scale(float x, float y, float z);
Mat4 perspective(float fov, float aspect,
                 float nearPlane, float farPlane);
Mat4 lookAt(float ex, float ey, float ez,
            float tx, float ty, float tz);

}
