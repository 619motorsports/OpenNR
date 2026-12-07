#include "renderer_texture_descriptor.h"

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86 inline assembly.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using menus::RendererTextureDescriptor;
namespace {
constexpr auto initialize_base = initialize_renderer_object_005d8710;
constexpr auto dispose_base = dispose_renderer_object_005d8730;
constexpr auto descriptor_table = texture_descriptor_table_006f78c8;
}
#else
namespace nr2003::menus {
namespace {
constexpr auto initialize_base = initialize_renderer_object_005d8c00;
constexpr auto dispose_base = dispose_renderer_object_005d8c20;
constexpr auto descriptor_table = texture_descriptor_table_006f88c8;
}
#endif

#pragma optimize("", off)
// Main 005DEAC0 / Server 005DE5D0. Publish the descriptor table last.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void* __fastcall initialize_texture_descriptor_005de5d0(void* object) {
#else
__declspec(noinline) void* __fastcall initialize_texture_descriptor_005deac0(void* object) {
#endif
    auto* original = static_cast<volatile RendererTextureDescriptor*>(object);
    initialize_base(object);
    original->flag_15 = 1;
    original->image = nullptr;
    original->filename = nullptr;
    original->flag_14 = 0;
    original->base.table = descriptor_table;
    return object;
}
#pragma optimize("", on)

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
// Main 005DEB50 / Server 005DE660.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __fastcall dispose_texture_descriptor_005de660(void* object) {
#else
__declspec(noinline) void __fastcall dispose_texture_descriptor_005deb50(void* object) {
#endif
    auto* original = static_cast<volatile RendererTextureDescriptor*>(object);
    auto* filename = original->filename;
    original->base.table = descriptor_table;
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
    dispose_base(object);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

#pragma optimize("", off)
// Main 005E4370 / Server 005E3E80. Reload the flag byte after disposal.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void* __fastcall destroy_texture_descriptor_005e3e80(
    void* object, void*, std::uint32_t volatile flags_home) {
    dispose_texture_descriptor_005de660(object);
#else
__declspec(noinline) void* __fastcall destroy_texture_descriptor_005e4370(
    void* object, void*, std::uint32_t volatile flags_home) {
    dispose_texture_descriptor_005deb50(object);
#endif
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home);
    if ((flags & 1u) != 0 && object) _memFree(object);
    return object;
}
#pragma optimize("", on)

#pragma optimize("", off)
// Main 005D8700 / Server 005D8210.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void* __cdecl create_texture_descriptor_005d8210() {
#else
__declspec(noinline) void* __cdecl create_texture_descriptor_005d8700() {
#endif
    void* volatile allocation;
    if (_memAlloc(const_cast<void**>(&allocation), 0x16) == 0) return nullptr;
    auto* candidate = allocation;
    if (!candidate) return nullptr;
#if defined(NR2003_SERVER_FOREGROUND)
    auto* object = initialize_texture_descriptor_005de5d0(candidate);
#else
    auto* object = initialize_texture_descriptor_005deac0(candidate);
#endif
    if (object) {
        auto* count = reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(object) + 4);
        *count = *count + 1u;
    }
    return object;
}
#pragma optimize("", on)

#pragma optimize("", off)
// Main 005DEAE0 / Server 005DE5F0. Allocate through the filename argument word.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __fastcall set_texture_filename_005de5f0(
#else
__declspec(noinline) std::uint32_t __fastcall set_texture_filename_005deae0(
#endif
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
