#include "ogl_drawable.h"
#include "ogl_smaa_postfx.h"
#include <GL/gl.h>

// === src/graphics/ogl_drawable_lifetime.cpp ===
namespace nr::graphics {

const void* const ogl_drawable_table_100656fc[1]{
    reinterpret_cast<const void*>(rebind_ogl_drawable_10006860),
};

// rend_ogl.dll 10006690, 409 bytes. The factory allocates exactly 40 bytes.
OglDrawableStorage* __fastcall construct_ogl_drawable_10006690(
    OglDrawableStorage* drawable, void*, HWND window, std::int32_t buffers,
    std::uint8_t depth, std::uint8_t stencil) {
    ogl_frame_field<std::int32_t>(drawable, 0x24) = -1;
    ogl_frame_field<const void*>(drawable, 0) = ogl_drawable_table_100656fc;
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
        const volatile auto color_word =
            ogl_frame_field<std::uint32_t>(&actual, offsetof(PIXELFORMATDESCRIPTOR, cColorBits));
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
    ogl_frame_field<const void*>(drawable, 0) = ogl_drawable_table_100656fc;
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

// === src/graphics/ogl_drawable_registry.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100069C0, 268 bytes.
void __fastcall register_ogl_drawable_100069c0(OglRendererStorage* renderer, void*, OglDrawableStorage* drawable) {
    auto count = ogl_frame_field<std::int32_t>(renderer, 0xAE);
    if (!count) {
        using Bind = std::int32_t (__fastcall*)(OglRendererStorage*, void*, OglDrawableStorage*);
        auto table = ogl_frame_field<void*>(renderer, 0);
        auto bind = ogl_frame_field<Bind>(table, 0x1C);
        bind(renderer, nullptr, drawable);
        table = ogl_frame_field<void*>(renderer, 0);
        bind = ogl_frame_field<Bind>(table, 0x1C);
        bind(renderer, nullptr, drawable);
        initialize_ogl_alpha_texture_10006f80(renderer);
        initialize_ogl_noise_texture_10013760(renderer);
        initialize_ogl_white_texture_100138c0(renderer);
        initialize_ogl_draw_state_100133b0(renderer);
        ogl_smaa::on_context_init();
        count = ogl_frame_field<std::int32_t>(renderer, 0xAE);
    }
    if (count > 0) {
        const auto vector = ogl_frame_field<void*>(renderer, 0xBA);
        const auto target_context = ogl_frame_field<HGLRC>(drawable, 0x10);
        const auto first = ogl_frame_field<void*>(vector, 0);
        const auto first_context = ogl_frame_field<HGLRC>(first, 0x10);
        wglShareLists(first_context, target_context);
    }
    const auto capacity = ogl_frame_field<std::int32_t>(renderer, 0xB2);
    const auto current_count = ogl_frame_field<std::int32_t>(renderer, 0xAE);
    if (current_count >= capacity) {
        const auto growth = ogl_frame_field<std::uint32_t>(renderer, 0xB6);
        void* allocation = nullptr;
        const auto bytes = (growth + static_cast<std::uint32_t>(capacity)) * 4u;
        if (!ogl_mem_allocate_10057d0e(&allocation, bytes)) return;
        const auto current_growth = ogl_frame_field<std::uint32_t>(renderer, 0xB6);
        const auto current_capacity = ogl_frame_field<std::uint32_t>(renderer, 0xB2);
        ogl_frame_field<std::uint32_t>(renderer, 0xB2) = current_capacity + current_growth;
        const auto copied_count = ogl_frame_field<std::int32_t>(renderer, 0xAE);
        for (std::int32_t i = 0; i < copied_count; ++i) {
            const auto destination = reinterpret_cast<std::uintptr_t>(allocation) + static_cast<std::uint32_t>(i) * 4u;
            if (destination) {
                const auto old_vector = ogl_frame_field<void*>(renderer, 0xBA);
                *reinterpret_cast<void* volatile*>(destination) = ogl_frame_field<void*>(old_vector, static_cast<std::uint32_t>(i) * 4u);
            }
        }
        const auto old_vector = ogl_frame_field<void*>(renderer, 0xBA);
        if (old_vector) ogl_mem_free_10057d08(old_vector);
        ogl_frame_field<void*>(renderer, 0xBA) = allocation;
    }
    const auto appended_count = ogl_frame_field<std::uint32_t>(renderer, 0xAE);
    const auto vector = ogl_frame_field<void*>(renderer, 0xBA);
    const auto destination = reinterpret_cast<std::uintptr_t>(vector) + appended_count * 4u;
    if (destination) *reinterpret_cast<OglDrawableStorage* volatile*>(destination) = drawable;
    ogl_frame_field<std::uint32_t>(renderer, 0xAE) = appended_count + 1u;
}

// rend_ogl.dll 10006C00, 162 bytes. The native search has no not-found guard.
void __fastcall remove_ogl_drawable_10006c00(OglRendererStorage* renderer, void*, OglDrawableStorage* drawable) {
    const auto count = ogl_frame_field<std::int32_t>(renderer, 0xAE);
    std::uintptr_t position = 0;
    bool found = false;
    if (count > 0) {
        const auto vector = ogl_frame_field<void*>(renderer, 0xBA);
        auto cursor = reinterpret_cast<std::uintptr_t>(vector);
        for (std::int32_t i = 0; i < count; ++i, cursor += 4u) {
            if (*reinterpret_cast<OglDrawableStorage* volatile*>(cursor) == drawable) {
                position = cursor;
                found = true;
                break;
            }
        }
    }
    if (!found) {
        const auto vector = ogl_frame_field<void*>(renderer, 0xBA);
        position = reinterpret_cast<std::uintptr_t>(vector) + static_cast<std::uint32_t>(count) * 4u;
    }
    if (ogl_frame_field<std::int32_t>(renderer, 0xAE) == 1) {
        ogl_smaa::on_context_shutdown();
        release_ogl_white_texture_10013af0(renderer);
        release_ogl_noise_texture_100138a0(renderer);
        release_ogl_alpha_texture_10007030(renderer);
    }
    const auto remaining_count = ogl_frame_field<std::uint32_t>(renderer, 0xAE);
    if (remaining_count) {
        const auto vector = ogl_frame_field<void*>(renderer, 0xBA);
        auto source = position + 4u;
        const auto end = reinterpret_cast<std::uintptr_t>(vector) + remaining_count * 4u;
        const auto displacement = position - source;
        while (source != end) {
            const auto item = *reinterpret_cast<OglDrawableStorage* volatile*>(source);
            *reinterpret_cast<OglDrawableStorage* volatile*>(source + displacement) = item;
            source += 4u;
        }
        ogl_frame_field<std::uint32_t>(renderer, 0xAE) = remaining_count - 1u;
    }
    if (drawable) {
        destroy_ogl_drawable_10006830(drawable);
        ogl_mem_free_10057d08(drawable);
    }
}
}

// === src/graphics/ogl_drawable_texture_teardown.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10007030, 28 bytes.
void __fastcall release_ogl_alpha_texture_10007030(OglRendererStorage* renderer) {
    if (ogl_frame_field<GLuint>(renderer, 0x5B)) {
        glDeleteTextures(1, reinterpret_cast<GLuint*>(renderer->bytes + 0x5B));
        ogl_frame_field<GLuint>(renderer, 0x5B) = 0;
    }
}

// rend_ogl.dll 100138A0, 28 bytes.
void __fastcall release_ogl_noise_texture_100138a0(OglRendererStorage* renderer) {
    if (ogl_frame_field<GLuint>(renderer, 0x5F)) {
        glDeleteTextures(1, reinterpret_cast<GLuint*>(renderer->bytes + 0x5F));
        ogl_frame_field<GLuint>(renderer, 0x5F) = 0;
    }
}

// rend_ogl.dll 10013AF0, 44 bytes.
void __fastcall release_ogl_white_texture_10013af0(OglRendererStorage* renderer) {
    if (ogl_frame_field<GLuint>(renderer, 0x63)) {
        const auto resource = ogl_frame_field<void*>(renderer, 0x67);
        if (resource) {
            const auto table = ogl_frame_field<void*>(resource, 8);
            using Release = void (__fastcall*)(void*);
            const auto release = ogl_frame_field<Release>(table, 4);
            release(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(resource) + 8));
        }
        glDeleteTextures(1, reinterpret_cast<GLuint*>(renderer->bytes + 0x63));
        ogl_frame_field<GLuint>(renderer, 0x63) = 0;
    }
}
}
