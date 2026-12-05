#include "ogl_smaa_postfx.h"

#include "modern_gfx_options.h"
#include "shaders/smaa_glsl.h"
#include "smaa_luts.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <GL/gl.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr::graphics::ogl_smaa {
namespace {

// OpenGL 2.0 / 3.0 / 3.3 constants (not present in Windows <GL/gl.h> 1.1).
constexpr GLenum kGL_CLAMP_TO_EDGE              = 0x812Fu;
constexpr GLenum kGL_TEXTURE0                   = 0x84C0u;
constexpr GLenum kGL_ACTIVE_TEXTURE             = 0x84E0u;
constexpr GLenum kGL_FRAGMENT_SHADER            = 0x8B30u;
constexpr GLenum kGL_VERTEX_SHADER              = 0x8B31u;
constexpr GLenum kGL_COMPILE_STATUS             = 0x8B81u;
constexpr GLenum kGL_LINK_STATUS                = 0x8B82u;
constexpr GLenum kGL_CURRENT_PROGRAM            = 0x8B8Du;
constexpr GLenum kGL_RG                         = 0x8227u;
constexpr GLenum kGL_R8                         = 0x8229u;
constexpr GLenum kGL_RG8                        = 0x822Bu;
constexpr GLenum kGL_DEPTH_COMPONENT24          = 0x81A6u;
constexpr GLenum kGL_FRAMEBUFFER                = 0x8D40u;
constexpr GLenum kGL_READ_FRAMEBUFFER           = 0x8CA8u;
constexpr GLenum kGL_DRAW_FRAMEBUFFER           = 0x8CA9u;
constexpr GLenum kGL_READ_FRAMEBUFFER_BINDING   = 0x8CAAu;
constexpr GLenum kGL_DRAW_FRAMEBUFFER_BINDING   = 0x8CA6u;
constexpr GLenum kGL_FRAMEBUFFER_COMPLETE       = 0x8CD5u;
constexpr GLenum kGL_COLOR_ATTACHMENT0          = 0x8CE0u;
constexpr GLenum kGL_VERTEX_ARRAY_BINDING       = 0x85B5u;
constexpr GLenum kGL_TEXTURE_COMPARE_MODE       = 0x884Cu;

using GLchar = char;

using PFNGLACTIVETEXTUREPROC           = void(APIENTRY*)(GLenum texture);
using PFNGLCREATESHADERPROC            = GLuint(APIENTRY*)(GLenum type);
using PFNGLSHADERSOURCEPROC            = void(APIENTRY*)(GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
using PFNGLCOMPILESHADERPROC           = void(APIENTRY*)(GLuint shader);
using PFNGLGETSHADERIVPROC             = void(APIENTRY*)(GLuint shader, GLenum pname, GLint* params);
using PFNGLDELETESHADERPROC            = void(APIENTRY*)(GLuint shader);
using PFNGLCREATEPROGRAMPROC           = GLuint(APIENTRY*)();
using PFNGLATTACHSHADERPROC            = void(APIENTRY*)(GLuint program, GLuint shader);
using PFNGLLINKPROGRAMPROC             = void(APIENTRY*)(GLuint program);
using PFNGLGETPROGRAMIVPROC            = void(APIENTRY*)(GLuint program, GLenum pname, GLint* params);
using PFNGLDELETEPROGRAMPROC           = void(APIENTRY*)(GLuint program);
using PFNGLUSEPROGRAMPROC              = void(APIENTRY*)(GLuint program);
using PFNGLGETUNIFORMLOCATIONPROC      = GLint(APIENTRY*)(GLuint program, const GLchar* name);
using PFNGLUNIFORM1IPROC               = void(APIENTRY*)(GLint location, GLint v0);
using PFNGLUNIFORM4FVPROC              = void(APIENTRY*)(GLint location, GLsizei count, const GLfloat* value);
using PFNGLUNIFORMMATRIX4FVPROC        = void(APIENTRY*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
using PFNGLGENFRAMEBUFFERSPROC         = void(APIENTRY*)(GLsizei n, GLuint* framebuffers);
using PFNGLDELETEFRAMEBUFFERSPROC      = void(APIENTRY*)(GLsizei n, const GLuint* framebuffers);
using PFNGLBINDFRAMEBUFFERPROC         = void(APIENTRY*)(GLenum target, GLuint framebuffer);
using PFNGLFRAMEBUFFERTEXTURE2DPROC    = void(APIENTRY*)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
using PFNGLCHECKFRAMEBUFFERSTATUSPROC  = GLenum(APIENTRY*)(GLenum target);
using PFNGLBLITFRAMEBUFFERPROC         = void(APIENTRY*)(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1,
                                                         GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1,
                                                         GLbitfield mask, GLenum filter);
using PFNGLGENVERTEXARRAYSPROC         = void(APIENTRY*)(GLsizei n, GLuint* arrays);
using PFNGLDELETEVERTEXARRAYSPROC      = void(APIENTRY*)(GLsizei n, const GLuint* arrays);
using PFNGLBINDVERTEXARRAYPROC         = void(APIENTRY*)(GLuint array);

struct GlProcs {
    PFNGLACTIVETEXTUREPROC          activeTexture;
    PFNGLCREATESHADERPROC           createShader;
    PFNGLSHADERSOURCEPROC           shaderSource;
    PFNGLCOMPILESHADERPROC          compileShader;
    PFNGLGETSHADERIVPROC            getShaderiv;
    PFNGLDELETESHADERPROC           deleteShader;
    PFNGLCREATEPROGRAMPROC          createProgram;
    PFNGLATTACHSHADERPROC           attachShader;
    PFNGLLINKPROGRAMPROC            linkProgram;
    PFNGLGETPROGRAMIVPROC           getProgramiv;
    PFNGLDELETEPROGRAMPROC          deleteProgram;
    PFNGLUSEPROGRAMPROC             useProgram;
    PFNGLGETUNIFORMLOCATIONPROC     getUniformLocation;
    PFNGLUNIFORM1IPROC              uniform1i;
    PFNGLUNIFORM4FVPROC             uniform4fv;
    PFNGLUNIFORMMATRIX4FVPROC       uniformMatrix4fv;
    PFNGLGENFRAMEBUFFERSPROC        genFramebuffers;
    PFNGLDELETEFRAMEBUFFERSPROC     deleteFramebuffers;
    PFNGLBINDFRAMEBUFFERPROC        bindFramebuffer;
    PFNGLFRAMEBUFFERTEXTURE2DPROC   framebufferTexture2D;
    PFNGLCHECKFRAMEBUFFERSTATUSPROC checkFramebufferStatus;
    PFNGLBLITFRAMEBUFFERPROC        blitFramebuffer;
    PFNGLGENVERTEXARRAYSPROC        genVertexArrays;
    PFNGLDELETEVERTEXARRAYSPROC     deleteVertexArrays;
    PFNGLBINDVERTEXARRAYPROC        bindVertexArray;
};

struct SmaaState {
    bool enabled;
    bool initialized;
    bool unsupported;
    bool primarySceneActive;
    bool ranSceneThisFrame;
    bool cameraValidThisFrame;
    bool historyValid;
    bool viewportIsFullscreen;

    HGLRC boundContext;
    GlProcs gl;

    // Static GL resources (lifetime = context)
    GLuint emptyVao;
    GLuint areaTex;
    GLuint searchTex;

    GLuint edgeProgram;
    GLuint weightProgram;
    GLuint blendProgram;
    GLuint reprojectProgram;

    // Cached uniform locations
    GLint edge_uRtMetrics;
    GLint edge_uColorTex;

    GLint weight_uRtMetrics;
    GLint weight_uSubsampleIndices;
    GLint weight_uEdgesTex;
    GLint weight_uAreaTex;
    GLint weight_uSearchTex;

    GLint blend_uRtMetrics;
    GLint blend_uCurrToPrevClip;
    GLint blend_uColorTex;
    GLint blend_uBlendTex;
    GLint blend_uDepthTex;

    GLint reproj_uRtMetrics;
    GLint reproj_uReprojParams;
    GLint reproj_uCurrToPrevClip;
    GLint reproj_uCurrentTex;
    GLint reproj_uHistoryTex;
    GLint reproj_uDepthTex;

    // Viewport-dependent GL resources
    std::int32_t texW;
    std::int32_t texH;
    GLuint colorTex;
    GLuint depthTex;
    GLuint edgesTex;
    GLuint weightsTex;
    GLuint blendTex;
    GLuint historyTex[2];

    GLuint edgesFbo;
    GLuint weightsFbo;
    GLuint blendFbo;
    GLuint historyFbo[2];

    // Per-frame state
    std::int32_t vpX;
    std::int32_t vpY;
    std::int32_t vpW;
    std::int32_t vpH;

    std::uint32_t frameIndex;
    std::uint32_t historyIndex;

    double currViewProj[16];
    double prevViewProj[16];
    double currCamPos[3];
    double prevCamPos[3];
};

// Zero-initialized POD so rend_ogl.dll's custom CRT entry needs no dynamic initializers.
SmaaState g_smaa{};

bool is_fullscreen_viewport(std::int32_t vp_w, std::int32_t vp_h) {
    const HDC hdc = wglGetCurrentDC();
    const HWND hwnd = hdc ? WindowFromDC(hdc) : nullptr;
    RECT rc{};
    if (!hwnd || !GetClientRect(hwnd, &rc)) {
        return true;
    }
    const std::int32_t rt_w = static_cast<std::int32_t>(rc.right - rc.left);
    const std::int32_t rt_h = static_cast<std::int32_t>(rc.bottom - rc.top);
    if (rt_w <= 0 || rt_h <= 0) {
        return true;
    }
    return (static_cast<std::int64_t>(vp_w) * 4 >= static_cast<std::int64_t>(rt_w) * 3) &&
           (static_cast<std::int64_t>(vp_h) * 4 >= static_cast<std::int64_t>(rt_h) * 3);
}

bool is_valid_proc(PROC proc) {
    const auto addr = reinterpret_cast<std::uintptr_t>(proc);
    return addr != 0u && addr != 1u && addr != 2u && addr != 3u &&
           addr != static_cast<std::uintptr_t>(-1);
}

template <typename Fn>
bool load_gl_proc(Fn& out, const char* name) {
    const PROC p = wglGetProcAddress(name);
    if (!is_valid_proc(p)) {
        out = nullptr;
        return false;
    }
    out = reinterpret_cast<Fn>(p);
    return true;
}

bool load_all_gl_procs(GlProcs& gl) {
    return load_gl_proc(gl.activeTexture,          "glActiveTexture") &&
           load_gl_proc(gl.createShader,           "glCreateShader") &&
           load_gl_proc(gl.shaderSource,           "glShaderSource") &&
           load_gl_proc(gl.compileShader,          "glCompileShader") &&
           load_gl_proc(gl.getShaderiv,            "glGetShaderiv") &&
           load_gl_proc(gl.deleteShader,           "glDeleteShader") &&
           load_gl_proc(gl.createProgram,          "glCreateProgram") &&
           load_gl_proc(gl.attachShader,           "glAttachShader") &&
           load_gl_proc(gl.linkProgram,            "glLinkProgram") &&
           load_gl_proc(gl.getProgramiv,           "glGetProgramiv") &&
           load_gl_proc(gl.deleteProgram,          "glDeleteProgram") &&
           load_gl_proc(gl.useProgram,             "glUseProgram") &&
           load_gl_proc(gl.getUniformLocation,     "glGetUniformLocation") &&
           load_gl_proc(gl.uniform1i,              "glUniform1i") &&
           load_gl_proc(gl.uniform4fv,             "glUniform4fv") &&
           load_gl_proc(gl.uniformMatrix4fv,       "glUniformMatrix4fv") &&
           load_gl_proc(gl.genFramebuffers,        "glGenFramebuffers") &&
           load_gl_proc(gl.deleteFramebuffers,     "glDeleteFramebuffers") &&
           load_gl_proc(gl.bindFramebuffer,        "glBindFramebuffer") &&
           load_gl_proc(gl.framebufferTexture2D,   "glFramebufferTexture2D") &&
           load_gl_proc(gl.checkFramebufferStatus, "glCheckFramebufferStatus") &&
           load_gl_proc(gl.blitFramebuffer,        "glBlitFramebuffer") &&
           load_gl_proc(gl.genVertexArrays,        "glGenVertexArrays") &&
           load_gl_proc(gl.deleteVertexArrays,     "glDeleteVertexArrays") &&
           load_gl_proc(gl.bindVertexArray,        "glBindVertexArray");
}

void mul_mat4_col(double out[16], const double a[16], const double b[16]) {
    double tmp[16];
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            tmp[col * 4 + row] =
                a[0 * 4 + row] * b[col * 4 + 0] +
                a[1 * 4 + row] * b[col * 4 + 1] +
                a[2 * 4 + row] * b[col * 4 + 2] +
                a[3 * 4 + row] * b[col * 4 + 3];
        }
    }
    std::memcpy(out, tmp, sizeof(tmp));
}

bool invert_mat4_col(double out[16], const double m[16]) {
    double inv[16];

    inv[0] = m[5]  * m[10] * m[15] -
             m[5]  * m[11] * m[14] -
             m[9]  * m[6]  * m[15] +
             m[9]  * m[7]  * m[14] +
             m[13] * m[6]  * m[11] -
             m[13] * m[7]  * m[10];

    inv[4] = -m[4]  * m[10] * m[15] +
              m[4]  * m[11] * m[14] +
              m[8]  * m[6]  * m[15] -
              m[8]  * m[7]  * m[14] -
              m[12] * m[6]  * m[11] +
              m[12] * m[7]  * m[10];

    inv[8] = m[4]  * m[9]  * m[15] -
             m[4]  * m[11] * m[13] -
             m[8]  * m[5]  * m[15] +
             m[8]  * m[7]  * m[13] +
             m[12] * m[5]  * m[11] -
             m[12] * m[7]  * m[9];

    inv[12] = -m[4]  * m[9]  * m[14] +
               m[4]  * m[10] * m[13] +
               m[8]  * m[5]  * m[14] -
               m[8]  * m[6]  * m[13] -
               m[12] * m[5]  * m[10] +
               m[12] * m[6]  * m[9];

    inv[1] = -m[1]  * m[10] * m[15] +
              m[1]  * m[11] * m[14] +
              m[9]  * m[2]  * m[15] -
              m[9]  * m[3]  * m[14] -
              m[13] * m[2]  * m[11] +
              m[13] * m[3]  * m[10];

    inv[5] = m[0]  * m[10] * m[15] -
             m[0]  * m[11] * m[14] -
             m[8]  * m[2]  * m[15] +
             m[8]  * m[3]  * m[14] +
             m[12] * m[2]  * m[11] -
             m[12] * m[3]  * m[10];

    inv[9] = -m[0]  * m[9]  * m[15] +
              m[0]  * m[11] * m[13] +
              m[8]  * m[1]  * m[15] -
              m[8]  * m[3]  * m[13] -
              m[12] * m[1]  * m[11] +
              m[12] * m[3]  * m[9];

    inv[13] = m[0]  * m[9]  * m[14] -
              m[0]  * m[10] * m[13] -
              m[8]  * m[1]  * m[14] +
              m[8]  * m[2]  * m[13] +
              m[12] * m[1]  * m[10] -
              m[12] * m[2]  * m[9];

    inv[2] = m[1]  * m[6] * m[15] -
             m[1]  * m[7] * m[14] -
             m[5]  * m[2] * m[15] +
             m[5]  * m[3] * m[14] +
             m[13] * m[2] * m[7]  -
             m[13] * m[3] * m[6];

    inv[6] = -m[0]  * m[6] * m[15] +
              m[0]  * m[7] * m[14] +
              m[4]  * m[2] * m[15] -
              m[4]  * m[3] * m[14] -
              m[12] * m[2] * m[7]  +
              m[12] * m[3] * m[6];

    inv[10] = m[0]  * m[5] * m[15] -
              m[0]  * m[7] * m[13] -
              m[4]  * m[1] * m[15] +
              m[4]  * m[3] * m[13] +
              m[12] * m[1] * m[7]  -
              m[12] * m[3] * m[5];

    inv[14] = -m[0]  * m[5] * m[14] +
               m[0]  * m[6] * m[13] +
               m[4]  * m[1] * m[14] -
               m[4]  * m[2] * m[13] -
               m[12] * m[1] * m[6]  +
               m[12] * m[2] * m[5];

    inv[3] = -m[1] * m[6] * m[11] +
              m[1] * m[7] * m[10] +
              m[5] * m[2] * m[11] -
              m[5] * m[3] * m[10] -
              m[9] * m[2] * m[7]  +
              m[9] * m[3] * m[6];

    inv[7] = m[0] * m[6] * m[11] -
             m[0] * m[7] * m[10] -
             m[4] * m[2] * m[11] +
             m[4] * m[3] * m[10] +
             m[8] * m[2] * m[7]  -
             m[8] * m[3] * m[6];

    inv[11] = -m[0] * m[5] * m[11] +
               m[0] * m[7] * m[9]  +
               m[4] * m[1] * m[11] -
               m[4] * m[3] * m[9]  -
               m[8] * m[1] * m[7]  +
               m[8] * m[3] * m[5];

    inv[15] = m[0] * m[5] * m[10] -
              m[0] * m[6] * m[9]  -
              m[4] * m[1] * m[10] +
              m[4] * m[2] * m[9]  +
              m[8] * m[1] * m[6]  -
              m[8] * m[2] * m[5];

    const double det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    if (std::fabs(det) < 1e-18) {
        return false;
    }

    const double inv_det = 1.0 / det;
    for (int i = 0; i < 16; ++i) {
        out[i] = inv[i] * inv_det;
    }
    return true;
}

void set_identity_float(float m[16]) {
    std::memset(m, 0, sizeof(float) * 16);
    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
    m[15] = 1.0f;
}

GLuint compile_shader(GLenum stage, const char* source) {
    const GLuint shader = g_smaa.gl.createShader(stage);
    if (shader == 0u) {
        return 0u;
    }
    const GLchar* srcs[1] = {source};
    g_smaa.gl.shaderSource(shader, 1, srcs, nullptr);
    g_smaa.gl.compileShader(shader);
    GLint ok = GL_FALSE;
    g_smaa.gl.getShaderiv(shader, kGL_COMPILE_STATUS, &ok);
    if (ok != GL_TRUE) {
        g_smaa.gl.deleteShader(shader);
        return 0u;
    }
    return shader;
}

GLuint build_program(GLuint vs, const char* fs_source) {
    const GLuint fs = compile_shader(kGL_FRAGMENT_SHADER, fs_source);
    if (fs == 0u) {
        return 0u;
    }
    const GLuint prog = g_smaa.gl.createProgram();
    if (prog == 0u) {
        g_smaa.gl.deleteShader(fs);
        return 0u;
    }
    g_smaa.gl.attachShader(prog, vs);
    g_smaa.gl.attachShader(prog, fs);
    g_smaa.gl.linkProgram(prog);
    g_smaa.gl.deleteShader(fs);

    GLint ok = GL_FALSE;
    g_smaa.gl.getProgramiv(prog, kGL_LINK_STATUS, &ok);
    if (ok != GL_TRUE) {
        g_smaa.gl.deleteProgram(prog);
        return 0u;
    }
    return prog;
}

void destroy_viewport_targets() {
    if (g_smaa.gl.deleteFramebuffers != nullptr) {
        if (g_smaa.edgesFbo != 0u) {
            g_smaa.gl.deleteFramebuffers(1, &g_smaa.edgesFbo);
            g_smaa.edgesFbo = 0u;
        }
        if (g_smaa.weightsFbo != 0u) {
            g_smaa.gl.deleteFramebuffers(1, &g_smaa.weightsFbo);
            g_smaa.weightsFbo = 0u;
        }
        if (g_smaa.blendFbo != 0u) {
            g_smaa.gl.deleteFramebuffers(1, &g_smaa.blendFbo);
            g_smaa.blendFbo = 0u;
        }
        if (g_smaa.historyFbo[0] != 0u || g_smaa.historyFbo[1] != 0u) {
            g_smaa.gl.deleteFramebuffers(2, g_smaa.historyFbo);
            g_smaa.historyFbo[0] = 0u;
            g_smaa.historyFbo[1] = 0u;
        }
    }

    auto del_tex = [](GLuint& tex) {
        if (tex != 0u) {
            glDeleteTextures(1, &tex);
            tex = 0u;
        }
    };
    del_tex(g_smaa.colorTex);
    del_tex(g_smaa.depthTex);
    del_tex(g_smaa.edgesTex);
    del_tex(g_smaa.weightsTex);
    del_tex(g_smaa.blendTex);
    del_tex(g_smaa.historyTex[0]);
    del_tex(g_smaa.historyTex[1]);

    g_smaa.texW = 0;
    g_smaa.texH = 0;
    g_smaa.historyValid = false;
}

void destroy_all_gl_resources() {
    destroy_viewport_targets();

    if (g_smaa.gl.deleteProgram != nullptr) {
        auto del_prog = [](GLuint& prog) {
            if (prog != 0u) {
                g_smaa.gl.deleteProgram(prog);
                prog = 0u;
            }
        };
        del_prog(g_smaa.edgeProgram);
        del_prog(g_smaa.weightProgram);
        del_prog(g_smaa.blendProgram);
        del_prog(g_smaa.reprojectProgram);
    }

    if (g_smaa.gl.deleteVertexArrays != nullptr && g_smaa.emptyVao != 0u) {
        g_smaa.gl.deleteVertexArrays(1, &g_smaa.emptyVao);
        g_smaa.emptyVao = 0u;
    }

    if (g_smaa.areaTex != 0u) {
        glDeleteTextures(1, &g_smaa.areaTex);
        g_smaa.areaTex = 0u;
    }
    if (g_smaa.searchTex != 0u) {
        glDeleteTextures(1, &g_smaa.searchTex);
        g_smaa.searchTex = 0u;
    }

    g_smaa.initialized = false;
    g_smaa.boundContext = nullptr;
    g_smaa.historyValid = false;
}

GLuint create_2d_texture(
    GLenum internal_format,
    GLsizei width,
    GLsizei height,
    GLenum format,
    GLenum type,
    const void* pixels,
    GLint filter,
    bool is_depth) {
    GLuint tex = 0u;
    glGenTextures(1, &tex);
    if (tex == 0u) {
        return 0u;
    }
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, static_cast<GLint>(kGL_CLAMP_TO_EDGE));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, static_cast<GLint>(kGL_CLAMP_TO_EDGE));
    if (is_depth) {
        glTexParameteri(GL_TEXTURE_2D, kGL_TEXTURE_COMPARE_MODE, GL_NONE);
    }
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(internal_format), width, height, 0, format, type, pixels);
    return tex;
}

bool create_color_fbo(GLuint& out_fbo, GLuint color_tex) {
    GLuint fbo = 0u;
    g_smaa.gl.genFramebuffers(1, &fbo);
    if (fbo == 0u) {
        return false;
    }
    g_smaa.gl.bindFramebuffer(kGL_FRAMEBUFFER, fbo);
    g_smaa.gl.framebufferTexture2D(kGL_FRAMEBUFFER, kGL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color_tex, 0);
    const GLenum status = g_smaa.gl.checkFramebufferStatus(kGL_FRAMEBUFFER);
    if (status != kGL_FRAMEBUFFER_COMPLETE) {
        g_smaa.gl.deleteFramebuffers(1, &fbo);
        return false;
    }
    out_fbo = fbo;
    return true;
}

bool ensure_viewport_targets(std::int32_t width, std::int32_t height) {
    if (width < 4 || height < 4) {
        return false;
    }
    if (g_smaa.texW == width && g_smaa.texH == height && g_smaa.colorTex != 0u) {
        return true;
    }

    destroy_viewport_targets();

    GLint prev_read_fbo = 0;
    GLint prev_draw_fbo = 0;
    GLint prev_tex = 0;
    glGetIntegerv(kGL_READ_FRAMEBUFFER_BINDING, &prev_read_fbo);
    glGetIntegerv(kGL_DRAW_FRAMEBUFFER_BINDING, &prev_draw_fbo);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev_tex);

    const auto w = static_cast<GLsizei>(width);
    const auto h = static_cast<GLsizei>(height);

    g_smaa.colorTex      = create_2d_texture(GL_RGBA8, w, h, GL_RGBA, GL_UNSIGNED_BYTE, nullptr, GL_LINEAR, false);
    g_smaa.depthTex      = create_2d_texture(kGL_DEPTH_COMPONENT24, w, h, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr, GL_NEAREST, true);
    g_smaa.edgesTex      = create_2d_texture(kGL_RG8, w, h, kGL_RG, GL_UNSIGNED_BYTE, nullptr, GL_LINEAR, false);
    g_smaa.weightsTex    = create_2d_texture(GL_RGBA8, w, h, GL_RGBA, GL_UNSIGNED_BYTE, nullptr, GL_LINEAR, false);
    g_smaa.blendTex      = create_2d_texture(GL_RGBA8, w, h, GL_RGBA, GL_UNSIGNED_BYTE, nullptr, GL_LINEAR, false);
    g_smaa.historyTex[0] = create_2d_texture(GL_RGBA8, w, h, GL_RGBA, GL_UNSIGNED_BYTE, nullptr, GL_LINEAR, false);
    g_smaa.historyTex[1] = create_2d_texture(GL_RGBA8, w, h, GL_RGBA, GL_UNSIGNED_BYTE, nullptr, GL_LINEAR, false);

    bool ok = g_smaa.colorTex != 0u &&
              g_smaa.depthTex != 0u &&
              g_smaa.edgesTex != 0u &&
              g_smaa.weightsTex != 0u &&
              g_smaa.blendTex != 0u &&
              g_smaa.historyTex[0] != 0u &&
              g_smaa.historyTex[1] != 0u;

    if (ok) {
        ok = create_color_fbo(g_smaa.edgesFbo, g_smaa.edgesTex) &&
             create_color_fbo(g_smaa.weightsFbo, g_smaa.weightsTex) &&
             create_color_fbo(g_smaa.blendFbo, g_smaa.blendTex) &&
             create_color_fbo(g_smaa.historyFbo[0], g_smaa.historyTex[0]) &&
             create_color_fbo(g_smaa.historyFbo[1], g_smaa.historyTex[1]);
    }

    g_smaa.gl.bindFramebuffer(kGL_READ_FRAMEBUFFER, static_cast<GLuint>(prev_read_fbo));
    g_smaa.gl.bindFramebuffer(kGL_DRAW_FRAMEBUFFER, static_cast<GLuint>(prev_draw_fbo));
    glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(prev_tex));

    if (!ok) {
        destroy_viewport_targets();
        g_smaa.unsupported = true;
        return false;
    }

    g_smaa.texW = width;
    g_smaa.texH = height;
    g_smaa.historyValid = false;
    return true;
}

bool ensure_initialized() {
    if (!g_smaa.enabled || g_smaa.unsupported) {
        return false;
    }
    const HGLRC current_ctx = wglGetCurrentContext();
    if (current_ctx == nullptr) {
        return false;
    }
    if (g_smaa.initialized && g_smaa.boundContext == current_ctx) {
        return true;
    }
    if (g_smaa.initialized && g_smaa.boundContext != current_ctx) {
        // Context changed without explicit shutdown; drop stale handles.
        g_smaa.initialized = false;
        g_smaa.boundContext = nullptr;
        g_smaa.emptyVao = 0u;
        g_smaa.areaTex = 0u;
        g_smaa.searchTex = 0u;
        g_smaa.edgeProgram = 0u;
        g_smaa.weightProgram = 0u;
        g_smaa.blendProgram = 0u;
        g_smaa.reprojectProgram = 0u;
        g_smaa.colorTex = 0u;
        g_smaa.depthTex = 0u;
        g_smaa.edgesTex = 0u;
        g_smaa.weightsTex = 0u;
        g_smaa.blendTex = 0u;
        g_smaa.historyTex[0] = 0u;
        g_smaa.historyTex[1] = 0u;
        g_smaa.edgesFbo = 0u;
        g_smaa.weightsFbo = 0u;
        g_smaa.blendFbo = 0u;
        g_smaa.historyFbo[0] = 0u;
        g_smaa.historyFbo[1] = 0u;
        g_smaa.texW = 0;
        g_smaa.texH = 0;
        g_smaa.historyValid = false;
    }

    if (!load_all_gl_procs(g_smaa.gl)) {
        g_smaa.unsupported = true;
        return false;
    }

    // Drain any pre-existing GL error before creating our resources.
    while (glGetError() != GL_NO_ERROR) {}

    const GLuint vs = compile_shader(kGL_VERTEX_SHADER, nr::graphics::smaa::glsl::kFullscreenVS);
    if (vs == 0u) {
        g_smaa.unsupported = true;
        return false;
    }

    g_smaa.edgeProgram      = build_program(vs, nr::graphics::smaa::glsl::kEdgePS);
    g_smaa.weightProgram    = build_program(vs, nr::graphics::smaa::glsl::kWeightPS);
    g_smaa.blendProgram     = build_program(vs, nr::graphics::smaa::glsl::kBlendPS);
    g_smaa.reprojectProgram = build_program(vs, nr::graphics::smaa::glsl::kReprojectPS);
    g_smaa.gl.deleteShader(vs);

    if (g_smaa.edgeProgram == 0u ||
        g_smaa.weightProgram == 0u ||
        g_smaa.blendProgram == 0u ||
        g_smaa.reprojectProgram == 0u) {
        destroy_all_gl_resources();
        g_smaa.unsupported = true;
        return false;
    }

    g_smaa.edge_uRtMetrics          = g_smaa.gl.getUniformLocation(g_smaa.edgeProgram, "uRtMetrics");
    g_smaa.edge_uColorTex           = g_smaa.gl.getUniformLocation(g_smaa.edgeProgram, "uColorTex");

    g_smaa.weight_uRtMetrics        = g_smaa.gl.getUniformLocation(g_smaa.weightProgram, "uRtMetrics");
    g_smaa.weight_uSubsampleIndices = g_smaa.gl.getUniformLocation(g_smaa.weightProgram, "uSubsampleIndices");
    g_smaa.weight_uEdgesTex         = g_smaa.gl.getUniformLocation(g_smaa.weightProgram, "uEdgesTex");
    g_smaa.weight_uAreaTex          = g_smaa.gl.getUniformLocation(g_smaa.weightProgram, "uAreaTex");
    g_smaa.weight_uSearchTex        = g_smaa.gl.getUniformLocation(g_smaa.weightProgram, "uSearchTex");

    g_smaa.blend_uRtMetrics         = g_smaa.gl.getUniformLocation(g_smaa.blendProgram, "uRtMetrics");
    g_smaa.blend_uCurrToPrevClip    = g_smaa.gl.getUniformLocation(g_smaa.blendProgram, "uCurrToPrevClip");
    g_smaa.blend_uColorTex          = g_smaa.gl.getUniformLocation(g_smaa.blendProgram, "uColorTex");
    g_smaa.blend_uBlendTex          = g_smaa.gl.getUniformLocation(g_smaa.blendProgram, "uBlendTex");
    g_smaa.blend_uDepthTex          = g_smaa.gl.getUniformLocation(g_smaa.blendProgram, "uDepthTex");

    g_smaa.reproj_uRtMetrics        = g_smaa.gl.getUniformLocation(g_smaa.reprojectProgram, "uRtMetrics");
    g_smaa.reproj_uReprojParams     = g_smaa.gl.getUniformLocation(g_smaa.reprojectProgram, "uReprojParams");
    g_smaa.reproj_uCurrToPrevClip   = g_smaa.gl.getUniformLocation(g_smaa.reprojectProgram, "uCurrToPrevClip");
    g_smaa.reproj_uCurrentTex       = g_smaa.gl.getUniformLocation(g_smaa.reprojectProgram, "uCurrentTex");
    g_smaa.reproj_uHistoryTex       = g_smaa.gl.getUniformLocation(g_smaa.reprojectProgram, "uHistoryTex");
    g_smaa.reproj_uDepthTex         = g_smaa.gl.getUniformLocation(g_smaa.reprojectProgram, "uDepthTex");

    g_smaa.gl.genVertexArrays(1, &g_smaa.emptyVao);
    if (g_smaa.emptyVao == 0u) {
        destroy_all_gl_resources();
        g_smaa.unsupported = true;
        return false;
    }

    // Upload AreaTex (160x560 RG8) and SearchTex (64x16 R8) as-is without vertical flip.
    GLint prev_unpack_align = 4;
    GLint prev_unpack_row_len = 0;
    GLint prev_unpack_skip_rows = 0;
    GLint prev_unpack_skip_pixels = 0;
    GLint prev_tex = 0;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &prev_unpack_align);
    glGetIntegerv(GL_UNPACK_ROW_LENGTH, &prev_unpack_row_len);
    glGetIntegerv(GL_UNPACK_SKIP_ROWS, &prev_unpack_skip_rows);
    glGetIntegerv(GL_UNPACK_SKIP_PIXELS, &prev_unpack_skip_pixels);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev_tex);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);

    g_smaa.areaTex = create_2d_texture(
        kGL_RG8,
        static_cast<GLsizei>(nr::graphics::smaa::kAreaTexWidth),
        static_cast<GLsizei>(nr::graphics::smaa::kAreaTexHeight),
        kGL_RG,
        GL_UNSIGNED_BYTE,
        nr::graphics::smaa::kAreaTexBytes,
        GL_LINEAR,
        false);

    g_smaa.searchTex = create_2d_texture(
        kGL_R8,
        static_cast<GLsizei>(nr::graphics::smaa::kSearchTexWidth),
        static_cast<GLsizei>(nr::graphics::smaa::kSearchTexHeight),
        GL_RED,
        GL_UNSIGNED_BYTE,
        nr::graphics::smaa::kSearchTexBytes,
        GL_NEAREST,
        false);

    glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(prev_tex));
    glPixelStorei(GL_UNPACK_ALIGNMENT, prev_unpack_align);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, prev_unpack_row_len);
    glPixelStorei(GL_UNPACK_SKIP_ROWS, prev_unpack_skip_rows);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, prev_unpack_skip_pixels);

    if (g_smaa.areaTex == 0u || g_smaa.searchTex == 0u || glGetError() != GL_NO_ERROR) {
        destroy_all_gl_resources();
        g_smaa.unsupported = true;
        return false;
    }

    g_smaa.initialized = true;
    g_smaa.boundContext = current_ctx;
    return true;
}

} // namespace

void on_context_init() {
    const ModernGfxOptions& opts = get_cached_modern_gfx_options(true);
    g_smaa.enabled = opts.enableSmaaT2x;
    g_smaa.unsupported = false;
    g_smaa.historyValid = false;
    g_smaa.frameIndex = 0u;
    g_smaa.historyIndex = 0u;
    g_smaa.primarySceneActive = false;
    g_smaa.ranSceneThisFrame = false;
    g_smaa.cameraValidThisFrame = false;

    if (g_smaa.enabled) {
        ensure_initialized();
    }
}

void on_context_shutdown() {
    if (g_smaa.initialized && wglGetCurrentContext() != nullptr) {
        destroy_all_gl_resources();
    } else {
        g_smaa.initialized = false;
        g_smaa.boundContext = nullptr;
        g_smaa.historyValid = false;
        g_smaa.texW = 0;
        g_smaa.texH = 0;
    }
    g_smaa.primarySceneActive = false;
    g_smaa.ranSceneThisFrame = false;
    g_smaa.cameraValidThisFrame = false;
    g_smaa.viewportIsFullscreen = false;
}

void set_primary_scene_active(bool active) {
    g_smaa.primarySceneActive = active;
    if (active && g_smaa.enabled && !g_smaa.unsupported && !g_smaa.initialized) {
        ensure_initialized();
    }
}

void record_primary_camera(
    std::int32_t vp_x,
    std::int32_t vp_y,
    std::int32_t vp_w,
    std::int32_t vp_h,
    const float* unjittered_projection_col16,
    const float* unjittered_modelview_col16) {
    if (!g_smaa.primarySceneActive || !g_smaa.enabled || g_smaa.unsupported) {
        return;
    }
    if (vp_w < 4 || vp_h < 4 || !unjittered_projection_col16 || !unjittered_modelview_col16) {
        return;
    }

    g_smaa.vpX = vp_x;
    g_smaa.vpY = vp_y;
    g_smaa.vpW = vp_w;
    g_smaa.vpH = vp_h;
    g_smaa.viewportIsFullscreen = is_fullscreen_viewport(vp_w, vp_h);

    double proj[16];
    double mv[16];
    for (int i = 0; i < 16; ++i) {
        proj[i] = static_cast<double>(unjittered_projection_col16[i]);
        mv[i]   = static_cast<double>(unjittered_modelview_col16[i]);
    }

    // Column-major clip = P * V * world.
    mul_mat4_col(g_smaa.currViewProj, proj, mv);

    // Extract camera world position from orthonormal rigid-body modelview: pos = -R^T * t.
    const double tx = mv[12];
    const double ty = mv[13];
    const double tz = mv[14];
    g_smaa.currCamPos[0] = -(mv[0] * tx + mv[1] * ty + mv[2]  * tz);
    g_smaa.currCamPos[1] = -(mv[4] * tx + mv[5] * ty + mv[6]  * tz);
    g_smaa.currCamPos[2] = -(mv[8] * tx + mv[9] * ty + mv[10] * tz);

    g_smaa.cameraValidThisFrame = true;
}

void apply_active_jitter_to_current_projection() {
    if (!g_smaa.primarySceneActive || !g_smaa.enabled || g_smaa.unsupported || !g_smaa.initialized) {
        return;
    }
    if (!g_smaa.viewportIsFullscreen || g_smaa.vpW < 4 || g_smaa.vpH < 4) {
        return;
    }

    // OpenGL bottom-left origin: flip Y sign relative to D3D T2x subsample pattern.
    // frame 0 (subsample 1): (+0.25, +0.25) px -> (+0.5 / W, +0.5 / H) NDC
    // frame 1 (subsample 2): (-0.25, -0.25) px -> (-0.5 / W, -0.5 / H) NDC
    const float sign = ((g_smaa.frameIndex & 1u) == 0u) ? 1.0f : -1.0f;
    const float jx_ndc = (sign * 0.5f) / static_cast<float>(g_smaa.vpW);
    const float jy_ndc = (sign * 0.5f) / static_cast<float>(g_smaa.vpH);

    float p[16];
    glGetFloatv(GL_PROJECTION_MATRIX, p);

    // Left-multiply by T(jx_ndc, jy_ndc, 0): P'[col*4 + 0/1] += j * P[col*4 + 3].
    for (int col = 0; col < 4; ++col) {
        const float w_term = p[col * 4 + 3];
        p[col * 4 + 0] += jx_ndc * w_term;
        p[col * 4 + 1] += jy_ndc * w_term;
    }
    glLoadMatrixf(p);
}

void execute_postfx() {
    if (!g_smaa.enabled || g_smaa.unsupported || !g_smaa.cameraValidThisFrame) {
        return;
    }
    if (!ensure_initialized()) {
        return;
    }
    if (!ensure_viewport_targets(g_smaa.vpW, g_smaa.vpH)) {
        return;
    }

    const std::int32_t vpX = g_smaa.vpX;
    const std::int32_t vpY = g_smaa.vpY;
    const std::int32_t vpW = g_smaa.vpW;
    const std::int32_t vpH = g_smaa.vpH;
    const bool last3dIsFullscreen = g_smaa.viewportIsFullscreen;

    // Detect camera cuts (e.g. replay camera switch) to disable stale temporal history for 1 frame.
    // Non-fullscreen viewports (e.g. Weekend / Player Info previews) run unjittered SMAA 1x (zero bobbing).
    bool use_history = last3dIsFullscreen && g_smaa.historyValid;
    if (use_history) {
        const double dx = g_smaa.currCamPos[0] - g_smaa.prevCamPos[0];
        const double dy = g_smaa.currCamPos[1] - g_smaa.prevCamPos[1];
        const double dz = g_smaa.currCamPos[2] - g_smaa.prevCamPos[2];
        const double dist_sq = dx * dx + dy * dy + dz * dz;
        if (dist_sq > 625.0) { // > 25 meters in a single frame
            use_history = false;
        }
    }

    // Compute uCurrToPrevClip = prevVP_col * inv(currVP_col) in double precision.
    // Uploaded with GL_FALSE so GLSL `uCurrToPrevClip * currClip` computes prevClip.
    float curr_to_prev_f[16];
    if (use_history) {
        double inv_curr[16];
        if (invert_mat4_col(inv_curr, g_smaa.currViewProj)) {
            double curr_to_prev[16];
            mul_mat4_col(curr_to_prev, g_smaa.prevViewProj, inv_curr);
            for (int i = 0; i < 16; ++i) {
                curr_to_prev_f[i] = static_cast<float>(curr_to_prev[i]);
            }
        } else {
            set_identity_float(curr_to_prev_f);
            use_history = false;
        }
    } else {
        set_identity_float(curr_to_prev_f);
    }

    const float rt_metrics[4] = {
        1.0f / static_cast<float>(vpW),
        1.0f / static_cast<float>(vpH),
        static_cast<float>(vpW),
        static_cast<float>(vpH)
    };
    const float subsample_val = !last3dIsFullscreen
                                    ? 0.0f
                                    : (((g_smaa.frameIndex & 1u) == 0u) ? 1.0f : 2.0f);
    const float subsample_indices[4] = {subsample_val, subsample_val, subsample_val, 0.0f};
    const float reproj_params[4] = {30.0f, use_history ? 0.5f : 0.0f, 1.25f, 0.0f};

    // Save OpenGL state cleanly.
    glPushAttrib(GL_ALL_ATTRIB_BITS);

    GLint prev_program = 0;
    GLint prev_read_fbo = 0;
    GLint prev_draw_fbo = 0;
    GLint prev_vao = 0;
    GLint prev_active_tex = static_cast<GLint>(kGL_TEXTURE0);
    GLint prev_tex2d[3] = {0, 0, 0};

    glGetIntegerv(kGL_CURRENT_PROGRAM, &prev_program);
    glGetIntegerv(kGL_READ_FRAMEBUFFER_BINDING, &prev_read_fbo);
    glGetIntegerv(kGL_DRAW_FRAMEBUFFER_BINDING, &prev_draw_fbo);
    glGetIntegerv(kGL_VERTEX_ARRAY_BINDING, &prev_vao);
    glGetIntegerv(kGL_ACTIVE_TEXTURE, &prev_active_tex);

    for (int unit = 0; unit < 3; ++unit) {
        g_smaa.gl.activeTexture(kGL_TEXTURE0 + static_cast<GLenum>(unit));
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev_tex2d[unit]);
    }

    // Copy default framebuffer color & depth for the 3D viewport rect.
    g_smaa.gl.bindFramebuffer(kGL_READ_FRAMEBUFFER, 0u);
    g_smaa.gl.activeTexture(kGL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_smaa.colorTex);
    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, vpX, vpY, vpW, vpH);

    glBindTexture(GL_TEXTURE_2D, g_smaa.depthTex);
    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, vpX, vpY, vpW, vpH);

    // Clean fixed-function raster state for fullscreen post-processing passes.
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDisable(GL_ALPHA_TEST);
    glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glViewport(0, 0, vpW, vpH);
    g_smaa.gl.bindVertexArray(g_smaa.emptyVao);

    // Pass 1: Color Edge Detection -> edgesFbo (clear to 0)
    g_smaa.gl.bindFramebuffer(kGL_DRAW_FRAMEBUFFER, g_smaa.edgesFbo);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    g_smaa.gl.useProgram(g_smaa.edgeProgram);
    g_smaa.gl.uniform4fv(g_smaa.edge_uRtMetrics, 1, rt_metrics);
    g_smaa.gl.uniform1i(g_smaa.edge_uColorTex, 0);
    g_smaa.gl.activeTexture(kGL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_smaa.colorTex);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // Pass 2: Blending Weight Calculation -> weightsFbo (clear to 0)
    g_smaa.gl.bindFramebuffer(kGL_DRAW_FRAMEBUFFER, g_smaa.weightsFbo);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    g_smaa.gl.useProgram(g_smaa.weightProgram);
    g_smaa.gl.uniform4fv(g_smaa.weight_uRtMetrics, 1, rt_metrics);
    g_smaa.gl.uniform4fv(g_smaa.weight_uSubsampleIndices, 1, subsample_indices);
    g_smaa.gl.uniform1i(g_smaa.weight_uEdgesTex, 0);
    g_smaa.gl.uniform1i(g_smaa.weight_uAreaTex, 1);
    g_smaa.gl.uniform1i(g_smaa.weight_uSearchTex, 2);
    g_smaa.gl.activeTexture(kGL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_smaa.edgesTex);
    g_smaa.gl.activeTexture(kGL_TEXTURE0 + 1u);
    glBindTexture(GL_TEXTURE_2D, g_smaa.areaTex);
    g_smaa.gl.activeTexture(kGL_TEXTURE0 + 2u);
    glBindTexture(GL_TEXTURE_2D, g_smaa.searchTex);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // Pass 3: Neighborhood Blending + Velocity Encoding -> blendFbo
    g_smaa.gl.bindFramebuffer(kGL_DRAW_FRAMEBUFFER, g_smaa.blendFbo);
    g_smaa.gl.useProgram(g_smaa.blendProgram);
    g_smaa.gl.uniform4fv(g_smaa.blend_uRtMetrics, 1, rt_metrics);
    g_smaa.gl.uniformMatrix4fv(g_smaa.blend_uCurrToPrevClip, 1, GL_FALSE, curr_to_prev_f);
    g_smaa.gl.uniform1i(g_smaa.blend_uColorTex, 0);
    g_smaa.gl.uniform1i(g_smaa.blend_uBlendTex, 1);
    g_smaa.gl.uniform1i(g_smaa.blend_uDepthTex, 2);
    g_smaa.gl.activeTexture(kGL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_smaa.colorTex);
    g_smaa.gl.activeTexture(kGL_TEXTURE0 + 1u);
    glBindTexture(GL_TEXTURE_2D, g_smaa.weightsTex);
    g_smaa.gl.activeTexture(kGL_TEXTURE0 + 2u);
    glBindTexture(GL_TEXTURE_2D, g_smaa.depthTex);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // Pass 4: Temporal Reprojection Resolve -> historyFbo[currIdx]
    const std::uint32_t curr_idx = g_smaa.historyIndex & 1u;
    const std::uint32_t prev_idx = curr_idx ^ 1u;

    g_smaa.gl.bindFramebuffer(kGL_DRAW_FRAMEBUFFER, g_smaa.historyFbo[curr_idx]);
    g_smaa.gl.useProgram(g_smaa.reprojectProgram);
    g_smaa.gl.uniform4fv(g_smaa.reproj_uRtMetrics, 1, rt_metrics);
    g_smaa.gl.uniform4fv(g_smaa.reproj_uReprojParams, 1, reproj_params);
    g_smaa.gl.uniformMatrix4fv(g_smaa.reproj_uCurrToPrevClip, 1, GL_FALSE, curr_to_prev_f);
    g_smaa.gl.uniform1i(g_smaa.reproj_uCurrentTex, 0);
    g_smaa.gl.uniform1i(g_smaa.reproj_uHistoryTex, 1);
    g_smaa.gl.uniform1i(g_smaa.reproj_uDepthTex, 2);
    g_smaa.gl.activeTexture(kGL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_smaa.blendTex);
    g_smaa.gl.activeTexture(kGL_TEXTURE0 + 1u);
    glBindTexture(GL_TEXTURE_2D, g_smaa.historyTex[prev_idx]);
    g_smaa.gl.activeTexture(kGL_TEXTURE0 + 2u);
    glBindTexture(GL_TEXTURE_2D, g_smaa.depthTex);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // Blit resolved result back to the default framebuffer's 3D viewport rect.
    g_smaa.gl.bindFramebuffer(kGL_READ_FRAMEBUFFER, g_smaa.historyFbo[curr_idx]);
    g_smaa.gl.bindFramebuffer(kGL_DRAW_FRAMEBUFFER, 0u);
    g_smaa.gl.blitFramebuffer(
        0, 0, vpW, vpH,
        vpX, vpY, vpX + vpW, vpY + vpH,
        GL_COLOR_BUFFER_BIT, GL_NEAREST);

    // Restore OpenGL state cleanly.
    g_smaa.gl.useProgram(static_cast<GLuint>(prev_program));
    g_smaa.gl.bindVertexArray(static_cast<GLuint>(prev_vao));
    g_smaa.gl.bindFramebuffer(kGL_READ_FRAMEBUFFER, static_cast<GLuint>(prev_read_fbo));
    g_smaa.gl.bindFramebuffer(kGL_DRAW_FRAMEBUFFER, static_cast<GLuint>(prev_draw_fbo));
    for (int unit = 0; unit < 3; ++unit) {
        g_smaa.gl.activeTexture(kGL_TEXTURE0 + static_cast<GLenum>(unit));
        glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(prev_tex2d[unit]));
    }
    g_smaa.gl.activeTexture(static_cast<GLenum>(prev_active_tex));
    glPopAttrib();

    // Advance temporal history & jitter phase for next frame (only for fullscreen T2x viewports).
    if (last3dIsFullscreen) {
        std::memcpy(g_smaa.prevViewProj, g_smaa.currViewProj, sizeof(g_smaa.prevViewProj));
        std::memcpy(g_smaa.prevCamPos, g_smaa.currCamPos, sizeof(g_smaa.prevCamPos));
        g_smaa.historyIndex = prev_idx;
        g_smaa.historyValid = true;
        g_smaa.frameIndex ^= 1u;
    } else {
        g_smaa.historyValid = false;
    }
    g_smaa.ranSceneThisFrame = true;
    g_smaa.cameraValidThisFrame = false;
}

void on_present() {
    if (!g_smaa.ranSceneThisFrame) {
        g_smaa.historyValid = false;
    }
    g_smaa.ranSceneThisFrame = false;
    g_smaa.cameraValidThisFrame = false;
    g_smaa.viewportIsFullscreen = false;
}

} // namespace nr::graphics::ogl_smaa
