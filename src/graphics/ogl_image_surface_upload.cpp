#include "ogl_texture_refresh.h"

namespace nr::graphics {
// rend_ogl.dll 100113E0, 250 bytes. The caller keeps ownership of the supplied surfaces.
std::uint32_t __fastcall upload_ogl_image_surfaces_100113e0(void* image, void*, const char* name, std::int32_t count, PixelSurface** supplied, std::uint32_t alpha, std::uint8_t mode) {
    const auto original_name = name;
    const auto allocated = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(const_cast<char**>(&name)), scan_ogl_image_text(name));
    auto text = allocated ? const_cast<char*>(name) : nullptr;
    ogl_frame_field<char*>(image, 8) = text;
    if (!text) return 0;
    copy_ogl_image_text(text, original_name);
    const auto captured_count = count;
    auto input = supplied;
    ogl_frame_field<std::int32_t>(image, 0x28) = captured_count;
    ogl_frame_field<std::uint32_t>(image, 0x35) = 0;
    const auto first = *reinterpret_cast<PixelSurface* volatile*>(input);
    const auto width = ogl_frame_field<std::uint32_t>(first, 4);
    const auto height = ogl_frame_field<std::uint32_t>(first, 8);
    ogl_frame_field<std::uint32_t>(image, 0x1C) = width;
    ogl_frame_field<std::uint32_t>(image, 0x20) = height;
    const auto opaque = static_cast<std::uint16_t>(static_cast<std::uint8_t>(alpha) == 0);
    ogl_frame_field<std::uint16_t>(image, 0x24) = opaque;
    ogl_frame_field<std::uint16_t>(image, 0x26) = opaque;
    ogl_frame_field<std::uint8_t>(image, 0x34) = mode;
    const auto success = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&alpha), static_cast<std::uint32_t>(captured_count) * 4u);
    const auto allocation = reinterpret_cast<PixelSurface**>(alpha);
    auto output = success ? allocation : nullptr;
    ogl_frame_field<PixelSurface**>(image, 0x30) = output;
    if (!output) return 0;
    if (captured_count > 0) {
        __asm {
            MOV ESI, input
            MOV EDI, output
            MOV ECX, captured_count
            REP MOVSD
        }
    }
    const auto renderer = ogl_frame_field<void*>(&renderer_10079e88, 0);
    const auto table = ogl_frame_field<std::uintptr_t>(renderer, 0);
    const auto upload = *reinterpret_cast<std::uint32_t (__thiscall* volatile*)(void*, void*, void*, std::uint32_t)>(table + 0xF4);
    const auto result = upload(renderer, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(image) + 0x18u), image, 1);
    if (captured_count > 0) {
        output = ogl_frame_field<PixelSurface**>(image, 0x30);
        __asm {
            MOV EDI, output
            MOV ECX, captured_count
            XOR EAX, EAX
            REP STOSD
        }
    }
    ogl_frame_field<std::uint32_t>(image, 0x28) = 0;
    release_surface_set(static_cast<SurfaceSet*>(image));
    return result == 1 ? 1u : 0u;
}
}
