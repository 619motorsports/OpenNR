#include "ogl_drawable.h"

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
