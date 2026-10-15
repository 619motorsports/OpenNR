#include "ogl_drawable.h"

namespace nr::graphics {

// rend_ogl.dll 10006690, 409 bytes. The factory allocates exactly 40 bytes.
OglDrawableStorage* __fastcall construct_ogl_drawable_10006690(
    OglDrawableStorage* drawable, void*, HWND window, std::int32_t buffers,
    std::uint8_t depth, std::uint8_t stencil) {
    ogl_frame_field<std::int32_t>(drawable, 0x24) = -1;
    ogl_frame_field<void**>(drawable, 0) = ogl_drawable_table_100656fc;
    DWORD flags = buffers > 1 ? 0x25u : 0x24u;
    if (!depth) flags |= 0x20000000u;
    PIXELFORMATDESCRIPTOR desired{};
    desired.nSize = 40;
    desired.cStencilBits = stencil;
    desired.nVersion = 1;
    desired.dwFlags = flags;
    desired.iPixelType = 0;
    if (depth) desired.cDepthBits = 32;
    PIXELFORMATDESCRIPTOR actual{};
    actual.nSize = 40;
    actual.nVersion = 1;
    ogl_frame_field<HWND>(drawable, 8) = window;
    const auto acquired = GetDC(window);
    ogl_frame_field<HDC>(drawable, 0x0C) = acquired;
    ogl_frame_field<std::uint32_t>(drawable, 4) = 0;
    if (!acquired) return drawable;
    const auto index = ChoosePixelFormat(acquired, &desired);
    const auto described_dc = ogl_frame_field<HDC>(drawable, 0x0C);
    if (!index) {
        const auto old_window = ogl_frame_field<HWND>(drawable, 8);
        ReleaseDC(old_window, described_dc);
        ogl_frame_field<HDC>(drawable, 0x0C) = nullptr;
        return drawable;
    }
    if (DescribePixelFormat(described_dc, index, 40, &actual)) {
        std::uint32_t color_word;
        const auto color_address = reinterpret_cast<const std::uint8_t*>(&actual) + 9;
        // MSVC narrows the masked volatile C++ load to one byte.
        __asm {
            MOV EAX, color_address
            MOV EAX, DWORD PTR [EAX]
            MOV color_word, EAX
        }
        ogl_frame_field<std::uint32_t>(drawable, 4) = color_word & 0xFFu;
        const auto actual_flags = ogl_frame_field<std::uint8_t>(&actual, 4);
        if (!(actual_flags & 0x80u)) {
            if (depth && ogl_frame_field<std::uint8_t>(&actual, 23) < 1) {
                const auto dc = ogl_frame_field<HDC>(drawable, 0x0C);
                const auto old_window = ogl_frame_field<HWND>(drawable, 8);
                ReleaseDC(old_window, dc);
                ogl_frame_field<HDC>(drawable, 0x0C) = nullptr;
                return drawable;
            }
            const auto actual_stencil = ogl_frame_field<std::uint8_t>(&actual, 24);
            const auto dc = ogl_frame_field<HDC>(drawable, 0x0C);
            if (stencil > actual_stencil) {
                const auto old_window = ogl_frame_field<HWND>(drawable, 8);
                ReleaseDC(old_window, dc);
                ogl_frame_field<HDC>(drawable, 0x0C) = nullptr;
                return drawable;
            }
            if (SetPixelFormat(dc, index, &desired)) {
                const auto context_dc = ogl_frame_field<HDC>(drawable, 0x0C);
                ogl_frame_field<std::int32_t>(drawable, 0x24) = index;
                ogl_frame_field<HGLRC>(drawable, 0x10) = wglCreateContext(context_dc);
                return drawable;
            }
        }
    }
    const auto dc = ogl_frame_field<HDC>(drawable, 0x0C);
    const auto old_window = ogl_frame_field<HWND>(drawable, 8);
    ReleaseDC(old_window, dc);
    ogl_frame_field<HDC>(drawable, 0x0C) = nullptr;
    return drawable;
}

// rend_ogl.dll 10006830, 42 bytes. The native destructor has no handle guards.
void __fastcall destroy_ogl_drawable_10006830(OglDrawableStorage* drawable) {
    const auto context = ogl_frame_field<HGLRC>(drawable, 0x10);
    ogl_frame_field<void**>(drawable, 0) = ogl_drawable_table_100656fc;
    wglDeleteContext(context);
    const auto dc = ogl_frame_field<HDC>(drawable, 0x0C);
    const auto window = ogl_frame_field<HWND>(drawable, 8);
    ReleaseDC(window, dc);
    ogl_frame_field<HDC>(drawable, 0x0C) = nullptr;
}

// rend_ogl.dll 10006860, 170 bytes. This is the actual slot-zero method.
std::int32_t __fastcall rebind_ogl_drawable_10006860(OglDrawableStorage* drawable, void*, HWND window) {
    const auto acquired = GetDC(window);
    if (!acquired) return 0;
    const auto old_dc = ogl_frame_field<HDC>(drawable, 0x0C);
    const auto old_window = ogl_frame_field<HWND>(drawable, 8);
    ReleaseDC(old_window, old_dc);
    ogl_frame_field<HWND>(drawable, 8) = window;
    ogl_frame_field<HDC>(drawable, 0x0C) = acquired;
    const auto current_index = GetPixelFormat(acquired);
    const auto desired_index = ogl_frame_field<std::int32_t>(drawable, 0x24);
    if (current_index == desired_index) return 1;
    PIXELFORMATDESCRIPTOR actual{};
    const auto dc = ogl_frame_field<HDC>(drawable, 0x0C);
    actual.nSize = 40;
    actual.nVersion = 1;
    if (DescribePixelFormat(dc, desired_index, 40, &actual)) {
        const auto index = ogl_frame_field<std::int32_t>(drawable, 0x24);
        const auto current_dc = ogl_frame_field<HDC>(drawable, 0x0C);
        if (SetPixelFormat(current_dc, index, &actual) == 1) return 1;
    }
    return 0;
}

// rend_ogl.dll 10006AD0, 18 bytes.
OglDrawableStorage* __fastcall create_default_ogl_drawable_10006ad0(OglRendererStorage* renderer, void*, HWND window) {
    using Create = OglDrawableStorage* (__fastcall*)(OglRendererStorage*, void*, HWND, std::int32_t, std::uint8_t, std::uint8_t);
    const auto table = ogl_frame_field<void*>(renderer, 0);
    const auto create = ogl_frame_field<Create>(table, 0);
    return create(renderer, nullptr, window, 3, 1, 0);
}

// rend_ogl.dll 10006B70, 134 bytes.
OglDrawableStorage* __fastcall create_ogl_drawable_10006b70(OglRendererStorage* renderer, void*,
    HWND window, std::int32_t buffers, std::uint8_t depth, std::uint8_t stencil) {
    void* allocation;
    if (!ogl_mem_allocate_10057d0e(&allocation, 0x28) || !allocation) return nullptr;
    auto drawable = construct_ogl_drawable_10006690(static_cast<OglDrawableStorage*>(allocation), nullptr,
        window, buffers, depth, stencil);
    if (!drawable) return nullptr;
    const auto drawable_window = ogl_frame_field<HWND>(drawable, 8);
    if (drawable_window) {
        const auto dc = ogl_frame_field<HDC>(drawable, 0x0C);
        if (dc) {
            const auto context = ogl_frame_field<HGLRC>(drawable, 0x10);
            if (context) {
                register_ogl_drawable_100069c0(renderer, nullptr, drawable);
                probe_ogl_capabilities_1000aa40(ogl_capabilities_10075d60);
                return drawable;
            }
        }
    }
    destroy_ogl_drawable_10006830(drawable);
    ogl_mem_free_10057d08(drawable);
    return nullptr;
}
}
