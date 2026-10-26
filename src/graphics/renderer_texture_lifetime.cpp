#include "renderer_texture_descriptor.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

#pragma optimize("", off)
// NR2003.exe 005DEAC0..005DEADE, 31 bytes. Publish the descriptor table last.
__declspec(noinline) void* __fastcall initialize_texture_descriptor_005deac0(void* object) {
    auto* original = static_cast<volatile RendererTextureDescriptor*>(object);
    initialize_renderer_object_005d8c00(object);
    original->flag_15 = 1;
    original->image = nullptr;
    original->filename = nullptr;
    original->flag_14 = 0;
    original->base.table = texture_descriptor_table_006f88c8;
    return object;
}
#pragma optimize("", on)

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
// NR2003.exe 005DEB50..005DEB98, 73 bytes. Keep the genuine base tail transfer.
__declspec(noinline) void __fastcall dispose_texture_descriptor_005deb50(void* object) {
    auto* original = static_cast<volatile RendererTextureDescriptor*>(object);
    auto* filename = original->filename;
    original->base.table = texture_descriptor_table_006f88c8;
    if (filename) _memFree(filename);
    auto* image = original->image;
    original->filename = nullptr;
    if (image) {
        auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(image) + 4);
        const auto remaining = *count - 1u;
        *count = remaining;
        if (static_cast<std::int32_t>(remaining) <= 0) {
            auto* table = *reinterpret_cast<void** volatile*>(image);
            using Destroy = void* (__fastcall*)(void*, void*, std::uint32_t);
            auto destroy = *reinterpret_cast<Destroy volatile*>(table);
            destroy(image, reinterpret_cast<void*>(remaining), 1);
        }
    }
    original->image = nullptr;
    dispose_renderer_object_005d8c20(object);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

#pragma optimize("", off)
// NR2003.exe 005E4370..005E4391, 34 bytes. Read the actual flag BYTE after disposal.
__declspec(noinline) void* __fastcall destroy_texture_descriptor_005e4370(
    void* object, void*, std::uint32_t volatile flags_home) {
    dispose_texture_descriptor_005deb50(object);
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home);
    if ((flags & 1u) != 0 && object) _memFree(object);
    return object;
}
#pragma optimize("", on)

#pragma optimize("", off)
// NR2003.exe 005D8700..005D872D, 46 bytes. Increment only the returned object.
__declspec(noinline) void* __cdecl create_texture_descriptor_005d8700() {
    void* volatile allocation;
    if (_memAlloc(const_cast<void**>(&allocation), 0x16) == 0) return nullptr;
    auto* candidate = allocation;
    if (!candidate) return nullptr;
    auto* object = initialize_texture_descriptor_005deac0(candidate);
    if (object) {
        auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 4);
        *count = *count + 1u;
    }
    return object;
}
#pragma optimize("", on)

#pragma optimize("", off)
// NR2003.exe 005DEAE0..005DEB4A, 107 bytes. Allocate through the actual text home.
__declspec(noinline) std::uint32_t __fastcall set_texture_filename_005deae0(
    void* object, void*, const char* volatile text_home) {
    auto* original = static_cast<volatile RendererTextureDescriptor*>(object);
    auto* previous = original->filename;
    if (previous) {
        _memFree(previous);
        original->filename = nullptr;
    }
    auto* source = reinterpret_cast<const volatile std::uint8_t*>(text_home);
    auto* scan = source;
    std::uint32_t remaining = 0xFFFFFFFFu;
    do {
        const auto byte = *scan++;
        --remaining;
        if (byte == 0) break;
    } while (remaining != 0);
    const auto allocated = _memAlloc(reinterpret_cast<void**>(const_cast<char**>(&text_home)), ~remaining);
    auto* candidate = text_home;
    auto* output = allocated != 0 ? reinterpret_cast<volatile std::uint8_t*>(const_cast<char*>(candidate)) : nullptr;
    original->filename = reinterpret_cast<char*>(const_cast<std::uint8_t*>(output));
    if (!output) return 0;
    std::uint8_t byte;
    do {
        byte = *source++;
        *output++ = byte;
    } while (byte != 0);
    return 1;
}
#pragma optimize("", on)

}
