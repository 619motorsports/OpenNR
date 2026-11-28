#include "ogl_pbuffer.h"
#include "ogl_compiled_state.h"
#include <cstddef>

namespace nr::graphics {
namespace {
struct PbufferScratch {
    std::int32_t width;
    std::uint32_t count;
    std::int32_t height;
    HGLRC previous_context;
    std::int32_t integer_attributes[512];
    std::int32_t formats[256];
    FLOAT float_attributes[512];
};
static_assert(sizeof(PbufferScratch) == 5136);
static_assert(offsetof(PbufferScratch, width) == 0);
static_assert(offsetof(PbufferScratch, count) == 4);
static_assert(offsetof(PbufferScratch, height) == 8);
static_assert(offsetof(PbufferScratch, previous_context) == 0xC);
static_assert(offsetof(PbufferScratch, integer_attributes) == 0x10);
static_assert(offsetof(PbufferScratch, formats) == 0x810);
static_assert(offsetof(PbufferScratch, float_attributes) == 0xC10);
using ChooseFormat = BOOL (__stdcall*)(HDC, const int*, const FLOAT*, UINT, int*, UINT*);
using CreatePbuffer = void* (__stdcall*)(HDC, int, int, int, const int*);
using GetPbufferDC = HDC (__stdcall*)(void*);
using QueryPbuffer = BOOL (__stdcall*)(void*, int, int*);
using ReleasePbufferDC = int (__stdcall*)(void*, HDC);
using DestroyPbuffer = BOOL (__stdcall*)(void*);

// 100156E0 restores the base table without releasing a GL context.
void* __fastcall delete_ogl_pbuffer_base_100156e0(void* object, void*, std::uint8_t flags) {
    ogl_frame_field<const void*>(object, 0) = ogl_pbuffer_base_table_100659d0;
    if (flags & 1u) ogl_mem_free_10057d08(object);
    return object;
}
}

const void* const ogl_pbuffer_base_table_100659d0[5]{
    reinterpret_cast<const void*>(delete_ogl_pbuffer_base_100156e0),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
};

const void* const ogl_pbuffer_table_100659e4[5]{
    reinterpret_cast<const void*>(delete_ogl_pbuffer_10015700),
    reinterpret_cast<const void*>(enter_ogl_pbuffer_capture_100124b0),
    reinterpret_cast<const void*>(leave_ogl_pbuffer_capture_100125b0),
    reinterpret_cast<const void*>(release_ogl_pbuffer_texture_100126a0),
    reinterpret_cast<const void*>(read_ogl_pbuffer_texture_100126d0),
};

// rend_ogl.dll 10012040, 1035 bytes. The output format array remains uninitialized.
__declspec(noinline) void __fastcall initialize_ogl_pbuffer_10012040(void* object) {
    PbufferScratch scratch;
    if (!ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x83)) return;
    auto renderer = ogl_renderer_interface_10079e64;
    scratch.width = ogl_frame_field<std::int32_t>(renderer, 0x6DA);
    scratch.height = ogl_frame_field<std::int32_t>(renderer, 0x6DE);
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
        if (active) {
            const auto unit = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0xC) = 1;
            active(unit + 1u);
        }
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
            if (client) client(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27) + 1u);
        }
    }
    glDisable(GL_TEXTURE_2D);
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
        if (active) {
            const auto unit = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0xC) = 0;
            active(unit);
        }
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
            if (client) client(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27));
        }
    }
    glEnable(GL_TEXTURE_2D);
    glGenTextures(1, reinterpret_cast<GLuint*>(static_cast<std::uint8_t*>(object) + 4));
    glBindTexture(GL_TEXTURE_2D, ogl_frame_field<GLuint>(object, 4));
    const auto parameter_i = &glTexParameteri;
    parameter_i(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, ogl_frame_field<GLint>(ogl_capabilities_10075d60, 0x15));
    parameter_i(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, ogl_frame_field<GLint>(ogl_capabilities_10075d60, 0x15));
    parameter_i(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    parameter_i(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    const auto mode = ogl_frame_field<std::uint32_t>(ogl_configuration_10079ed0, 0x2A);
    const auto parameter_f = &glTexParameterf;
    if (mode == 2) {
        std::uint32_t status;
        __asm {
            FLD DWORD PTR [ogl_configuration_10079ed0 + 018h]
            FCOMP DWORD PTR [ogl_upload_one_100653d0]
            FNSTSW AX
            AND EAX, 4100h
            MOV status, EAX
        }
        if (!status) {
            __asm {
                FLD DWORD PTR [ogl_configuration_10079ed0 + 018h]
                PUSH ECX
                FSTP DWORD PTR [ESP]
                PUSH 84FEh
                PUSH 0DE1h
                CALL parameter_f
            }
        }
    }
    parameter_f(GL_TEXTURE_2D, 0x8066, 1.0f);
    ogl_frame_field<std::uint32_t>(object, 8) = 0;
    ogl_frame_field<std::uint32_t>(object, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x10) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x14) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x18) = 0;
    const auto previous_dc = wglGetCurrentDC();
    scratch.previous_context = wglGetCurrentContext();
    for (auto& attribute : scratch.integer_attributes) attribute = 0;
    for (auto& attribute : scratch.float_attributes) attribute = 0.0f;
    scratch.count = 0;
    scratch.integer_attributes[1] = 1;
    scratch.integer_attributes[3] = 1;
    const auto choose = ogl_frame_field<ChooseFormat>(ogl_capabilities_10075d60, 0x47);
    scratch.integer_attributes[0] = 0x202D;
    scratch.integer_attributes[2] = 0x2071;
    if (!choose || !choose(previous_dc, scratch.integer_attributes, scratch.float_attributes, 256, scratch.formats, &scratch.count) || !scratch.count) return;
    for (auto& attribute : scratch.integer_attributes) attribute = 0;
    const auto create = ogl_frame_field<CreatePbuffer>(ogl_capabilities_10075d60, 0x4B);
    scratch.integer_attributes[0] = 0x2072;
    scratch.integer_attributes[1] = 0x2076;
    scratch.integer_attributes[2] = 0x2073;
    scratch.integer_attributes[3] = 0x207A;
    scratch.integer_attributes[4] = 0x2074;
    scratch.integer_attributes[5] = 0;
    scratch.integer_attributes[6] = 0x2033;
    scratch.integer_attributes[7] = 0;
    const auto pbuffer = create ? create(previous_dc, scratch.formats[0], scratch.width, scratch.height, scratch.integer_attributes) : nullptr;
    ogl_frame_field<void*>(object, 8) = pbuffer;
    if (!pbuffer) return;
    const auto get_dc = ogl_frame_field<GetPbufferDC>(ogl_capabilities_10075d60, 0x4F);
    const auto dc = get_dc ? get_dc(pbuffer) : nullptr;
    ogl_frame_field<HDC>(object, 0xC) = dc;
    if (!dc) {
        const auto destroy = ogl_frame_field<DestroyPbuffer>(ogl_capabilities_10075d60, 0x5B);
        if (destroy) destroy(ogl_frame_field<void*>(object, 8));
        ogl_frame_field<void*>(object, 8) = nullptr;
        return;
    }
    const auto context = wglCreateContext(dc);
    ogl_frame_field<HGLRC>(object, 0x10) = context;
    if (context) {
        const auto query_width = ogl_frame_field<QueryPbuffer>(ogl_capabilities_10075d60, 0x53);
        if (query_width) {
            query_width(ogl_frame_field<void*>(object, 8), 0x2034, reinterpret_cast<int*>(static_cast<std::uint8_t*>(object) + 0x14));
            const auto query_height = ogl_frame_field<QueryPbuffer>(ogl_capabilities_10075d60, 0x53);
            if (query_height) query_height(ogl_frame_field<void*>(object, 8), 0x2035, reinterpret_cast<int*>(static_cast<std::uint8_t*>(object) + 0x18));
        }
        if (ogl_frame_field<std::int32_t>(object, 0x14) == scratch.width && ogl_frame_field<std::int32_t>(object, 0x18) == scratch.height) {
            const auto make_current = &wglMakeCurrent;
            if (!make_current(ogl_frame_field<HDC>(object, 0xC), ogl_frame_field<HGLRC>(object, 0x10))) return;
            glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
            const auto matrix_mode = &glMatrixMode;
            matrix_mode(GL_PROJECTION);
            glLoadIdentity();
            matrix_mode(GL_MODELVIEW);
            const auto previous_context = scratch.previous_context;
            make_current(previous_dc, previous_context);
            wglShareLists(previous_context, ogl_frame_field<HGLRC>(object, 0x10));
            return;
        }
        wglDeleteContext(ogl_frame_field<HGLRC>(object, 0x10));
        const auto release = ogl_frame_field<ReleasePbufferDC>(ogl_capabilities_10075d60, 0x57);
        ogl_frame_field<HGLRC>(object, 0x10) = nullptr;
        if (release) release(ogl_frame_field<void*>(object, 8), ogl_frame_field<HDC>(object, 0xC));
        const auto destroy = ogl_frame_field<DestroyPbuffer>(ogl_capabilities_10075d60, 0x5B);
        ogl_frame_field<HDC>(object, 0xC) = nullptr;
        if (destroy) destroy(ogl_frame_field<void*>(object, 8));
        ogl_frame_field<void*>(object, 8) = nullptr;
        return;
    }
    const auto release = ogl_frame_field<ReleasePbufferDC>(ogl_capabilities_10075d60, 0x57);
    if (release) release(ogl_frame_field<void*>(object, 8), ogl_frame_field<HDC>(object, 0xC));
    const auto destroy = ogl_frame_field<DestroyPbuffer>(ogl_capabilities_10075d60, 0x5B);
    ogl_frame_field<HDC>(object, 0xC) = nullptr;
    if (destroy) destroy(ogl_frame_field<void*>(object, 8));
    ogl_frame_field<void*>(object, 8) = nullptr;
}

// rend_ogl.dll 10014BFE, 110 bytes.
void __fastcall acquire_ogl_renderer_pbuffer_10014bfe(OglRendererStorage* renderer) {
    if (!ogl_frame_field<void*>(renderer, 0x6C1)) {
        auto allocation = allocate_ogl_renderer_10001000(0x1C);
        auto child = allocation ? construct_ogl_pbuffer_10015bb0(allocation) : nullptr;
        ogl_frame_field<void*>(renderer, 0x6C1) = child;
        if (ogl_frame_field<void*>(renderer, 0x6C1))
            initialize_ogl_pbuffer_10012040(ogl_frame_field<void*>(renderer, 0x6C1));
    }
    retain_ogl_renderer_pbuffer_10014c7f(renderer);
}

// rend_ogl.dll 10015BB0, 35 bytes. The native allocation is 1C bytes.
void* __fastcall construct_ogl_pbuffer_10015bb0(void* object) {
    ogl_frame_field<std::uint32_t>(object, 4) = 0;
    ogl_frame_field<const void*>(object, 0) = ogl_pbuffer_table_100659e4;
    ogl_frame_field<std::uint32_t>(object, 8) = 0;
    ogl_frame_field<std::uint32_t>(object, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x10) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x14) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x18) = 0;
    return object;
}

// rend_ogl.dll 10014C7F, 44 bytes.
void __fastcall retain_ogl_renderer_pbuffer_10014c7f(OglRendererStorage* renderer) {
    if (ogl_frame_field<void*>(renderer, 0x6C1))
        ogl_frame_field<std::uint32_t>(renderer, 0x6C5) = ogl_frame_field<std::uint32_t>(renderer, 0x6C5) + 1u;
}

// rend_ogl.dll 10012020, 22 bytes.
void __fastcall destroy_ogl_pbuffer_10012020(void* object) {
    ogl_frame_field<const void*>(object, 0) = ogl_pbuffer_table_100659e4;
    release_ogl_pbuffer_10012450(object);
    ogl_frame_field<const void*>(object, 0) = ogl_pbuffer_base_table_100659d0;
}

// rend_ogl.dll 10012450, 92 bytes. A zero context skips all native cleanup.
void __fastcall release_ogl_pbuffer_10012450(void* object) {
    const auto context = ogl_frame_field<HGLRC>(object, 0x10);
    if (!context) return;
    wglDeleteContext(context);
    const auto release = ogl_frame_field<ReleasePbufferDC>(ogl_capabilities_10075d60, 0x57);
    ogl_frame_field<HGLRC>(object, 0x10) = nullptr;
    if (release) release(ogl_frame_field<void*>(object, 8), ogl_frame_field<HDC>(object, 0xC));
    const auto destroy = ogl_frame_field<DestroyPbuffer>(ogl_capabilities_10075d60, 0x5B);
    ogl_frame_field<HDC>(object, 0xC) = nullptr;
    if (destroy) destroy(ogl_frame_field<void*>(object, 8));
    ogl_frame_field<void*>(object, 8) = nullptr;
    glDeleteTextures(1, reinterpret_cast<GLuint*>(static_cast<std::uint8_t*>(object) + 4));
    ogl_frame_field<GLuint>(object, 4) = 0;
}

// rend_ogl.dll 10015700, 34 bytes.
void* __fastcall delete_ogl_pbuffer_10015700(void* object, void*, volatile std::uint8_t flags) {
    destroy_ogl_pbuffer_10012020(object);
    if ((flags & 1) && object) ogl_mem_free_10057d08(object);
    return object;
}
}
