#include "Renderer.h"
#include <android/log.h>
#include <cmath>
#include <cstring>

#define SGE_LOG(...) \
    __android_log_print(ANDROID_LOG_ERROR, "SGE", __VA_ARGS__)

namespace SGE {

static const GLfloat vertices[] = {
    -1,-1,-1, 1,-1,-1, 1,1,-1,
    -1,-1,-1, 1,1,-1, -1,1,-1,

    -1,-1,1, 1,1,1, 1,-1,1,
    -1,-1,1, -1,1,1, 1,1,1,

    -1,-1,-1, -1,1,1, -1,-1,1,
    -1,-1,-1, -1,1,-1, -1,1,1,

    1,-1,-1, 1,-1,1, 1,1,1,
    1,-1,-1, 1,1,1, 1,1,-1,

    -1,-1,-1, -1,-1,1, 1,-1,1,
    -1,-1,-1, 1,-1,1, 1,-1,-1,

    -1,1,-1, 1,1,1, -1,1,1,
    -1,1,-1, 1,1,-1, 1,1,1
};

Mat4 identity() {
    Mat4 m{};
    m.v[0]=m.v[5]=m.v[10]=m.v[15]=1;
    return m;
}

Mat4 multiply(const Mat4& a,const Mat4& b) {
    Mat4 r{};

    for(int c=0;c<4;c++)
        for(int row=0;row<4;row++)
            for(int k=0;k<4;k++)
                r.v[c*4+row] +=
                    a.v[k*4+row]*b.v[c*4+k];

    return r;
}

Mat4 translate(float x,float y,float z) {
    Mat4 m=identity();
    m.v[12]=x;
    m.v[13]=y;
    m.v[14]=z;
    return m;
}

Mat4 scale(float x,float y,float z) {
    Mat4 m=identity();
    m.v[0]=x;
    m.v[5]=y;
    m.v[10]=z;
    return m;
}

Mat4 perspective(float f,float aspect,float n,float far) {
    Mat4 m{};
    float t=1.0f/tanf(f*0.5f);

    m.v[0]=t/aspect;
    m.v[5]=t;
    m.v[10]=(far+n)/(n-far);
    m.v[11]=-1;
    m.v[14]=(2*far*n)/(n-far);

    return m;
}

static float dot(float ax,float ay,float az,
                 float bx,float by,float bz) {
    return ax*bx+ay*by+az*bz;
}

Mat4 lookAt(float ex,float ey,float ez,
            float tx,float ty,float tz) {

    float fx=tx-ex, fy=ty-ey, fz=tz-ez;
    float fl=sqrtf(fx*fx+fy*fy+fz*fz);

    fx/=fl; fy/=fl; fz/=fl;

    float sx=-fz, sy=0, sz=fx;
    float sl=sqrtf(sx*sx+sz*sz);

    sx/=sl;
    sz/=sl;

    float ux=-sy*fz;
    float uy=sz*fx-sx*fz;
    float uz=sx*fy;

    Mat4 m=identity();

    m.v[0]=sx;  m.v[4]=sy;  m.v[8]=sz;
    m.v[1]=ux;  m.v[5]=uy;  m.v[9]=uz;
    m.v[2]=-fx; m.v[6]=-fy; m.v[10]=-fz;

    m.v[12]=-dot(sx,sy,sz,ex,ey,ez);
    m.v[13]=-dot(ux,uy,uz,ex,ey,ez);
    m.v[14]= dot(fx,fy,fz,ex,ey,ez);

    return m;
}

bool Renderer::initialize(ANativeWindow* window) {
    display=eglGetDisplay(EGL_DEFAULT_DISPLAY);

    if(display==EGL_NO_DISPLAY) return false;

    if(!eglInitialize(display,nullptr,nullptr))
        return false;

    EGLint configAttrs[]={
        EGL_RENDERABLE_TYPE,
        EGL_OPENGL_ES3_BIT_KHR,
        EGL_SURFACE_TYPE,EGL_WINDOW_BIT,
        EGL_RED_SIZE,8,
        EGL_GREEN_SIZE,8,
        EGL_BLUE_SIZE,8,
        EGL_DEPTH_SIZE,16,
        EGL_NONE
    };

    EGLConfig config;
    EGLint count=0;

    if(!eglChooseConfig(display,configAttrs,
                        &config,1,&count) || count==0) {

        configAttrs[1]=EGL_OPENGL_ES2_BIT;

        if(!eglChooseConfig(display,configAttrs,
                            &config,1,&count) || count==0)
            return false;
    }

    EGLint contextAttrs[]={
        EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE
    };

    context=eglCreateContext(
        display,config,EGL_NO_CONTEXT,contextAttrs
    );

    if(context==EGL_NO_CONTEXT) {
        contextAttrs[1]=2;

        context=eglCreateContext(
            display,config,EGL_NO_CONTEXT,contextAttrs
        );

        es3=false;
    } else {
        es3=true;
    }

    if(context==EGL_NO_CONTEXT) return false;

    surface=eglCreateWindowSurface(
        display,config,window,nullptr
    );

    if(surface==EGL_NO_SURFACE) return false;

    if(!eglMakeCurrent(display,surface,surface,context))
        return false;

    width=ANativeWindow_getWidth(window);
    height=ANativeWindow_getHeight(window);

    glViewport(0,0,width,height);
    glEnable(GL_DEPTH_TEST);

    return createShaders();
}

bool Renderer::createShaders() {
    const char* vs3 =
        "#version 300 es\n"
        "in vec3 aPos;\n"
        "uniform mat4 uMVP;\n"
        "void main(){gl_Position=uMVP*vec4(aPos,1.0);}\n";

    const char* fs3 =
        "#version 300 es\n"
        "precision mediump float;\n"
        "uniform vec4 uColor;\n"
        "out vec4 fragColor;\n"
        "void main(){fragColor=uColor;}\n";

    const char* vs2 =
        "attribute vec3 aPos;\n"
        "uniform mat4 uMVP;\n"
        "void main(){gl_Position=uMVP*vec4(aPos,1.0);}\n";

    const char* fs2 =
        "precision mediump float;\n"
        "uniform vec4 uColor;\n"
        "void main(){gl_FragColor=uColor;}\n";

    GLuint vs=glCreateShader(GL_VERTEX_SHADER);
    GLuint fs=glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(vs,1,es3?&vs3:&vs2,nullptr);
    glShaderSource(fs,1,es3?&fs3:&fs2,nullptr);

    glCompileShader(vs);
    glCompileShader(fs);

    GLint ok=0;

    glGetShaderiv(vs,GL_COMPILE_STATUS,&ok);
    if(!ok) {
        char log[1024];
        glGetShaderInfoLog(vs,1024,nullptr,log);
        SGE_LOG("Vertex shader: %s",log);
        return false;
    }

    glGetShaderiv(fs,GL_COMPILE_STATUS,&ok);
    if(!ok) {
        char log[1024];
        glGetShaderInfoLog(fs,1024,nullptr,log);
        SGE_LOG("Fragment shader: %s",log);
        return false;
    }

    program=glCreateProgram();
    glAttachShader(program,vs);
    glAttachShader(program,fs);

    glBindAttribLocation(program,0,"aPos");
    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    glGetProgramiv(program,GL_LINK_STATUS,&ok);

    if(!ok) return false;

    positionLoc=0;
    colorLoc=glGetUniformLocation(program,"uColor");
    mvpLoc=glGetUniformLocation(program,"uMVP");

    return true;
}

void Renderer::beginFrame() {
    glViewport(0,0,width,height);

    glClearColor(0.42f,0.66f,0.86f,1);

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glUseProgram(program);
}

void Renderer::drawCube(
    const Mat4& vp,
    float x,float y,float z,
    float sx,float sy,float sz,
    float r,float g,float b
) {
    Mat4 model=multiply(
        translate(x,y,z),
        scale(sx,sy,sz)
    );

    Mat4 mvp=multiply(vp,model);

    glUniformMatrix4fv(mvpLoc,1,GL_FALSE,mvp.v);
    glUniform4f(colorLoc,r,g,b,1);

    glEnableVertexAttribArray(positionLoc);

    glVertexAttribPointer(
        positionLoc,3,GL_FLOAT,
        GL_FALSE,0,vertices
    );

    glDrawArrays(GL_TRIANGLES,0,36);
}

void Renderer::endFrame() {
    eglSwapBuffers(display,surface);
}

void Renderer::shutdown() {
    if(display==EGL_NO_DISPLAY) return;

    eglMakeCurrent(
        display,EGL_NO_SURFACE,
        EGL_NO_SURFACE,EGL_NO_CONTEXT
    );

    if(program) glDeleteProgram(program);

    if(surface!=EGL_NO_SURFACE)
        eglDestroySurface(display,surface);

    if(context!=EGL_NO_CONTEXT)
        eglDestroyContext(display,context);

    eglTerminate(display);

    display=EGL_NO_DISPLAY;
    surface=EGL_NO_SURFACE;
    context=EGL_NO_CONTEXT;
    program=0;
}

}
