#include "renderer_texture_image.h"
#include "menus/bff_input.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// NR2003.exe 005E9A00..005E9AA5, 166 bytes. Keep captured file and late flags.
__declspec(noinline) std::uint32_t __fastcall read_texture_image_005e9a00(
    void* object, void*, PapyFile* volatile file_home,
    const char* volatile path_home, std::uint32_t volatile flags_home) {
    if (*static_cast<void* volatile*>(&renderer_00f5e874) == nullptr) return 0;
    auto* base = static_cast<std::uint8_t*>(object);
    const auto path = path_home;
    auto* file = file_home;
    prepare_texture_names_005e9850(object, nullptr, file, path);
    const auto directory = *reinterpret_cast<const volatile std::uint32_t*>(base + 0x14);
    auto* secondary = *reinterpret_cast<const char* volatile*>(base + 0x10);
    auto* name = read_texture_header_005e9740(file, secondary, directory);
    *reinterpret_cast<char* volatile*>(base + 8) = name;
    if (name) {
        const auto flags = flags_home;
        auto* renderer = *static_cast<void* volatile*>(&renderer_00f5e874);
        auto* table = *reinterpret_cast<void** volatile*>(renderer);
        using Read = std::uint32_t (__fastcall*)(void*, void*, void**, const char*, std::uint32_t);
        auto read = *reinterpret_cast<Read volatile*>(reinterpret_cast<std::uint8_t*>(table) + 0xF8);
        auto* output = reinterpret_cast<void**>(base + 0x18);
        if (read(renderer, table, output, name, flags) == 1) return 1;
        auto* current_name = *reinterpret_cast<void* volatile*>(base + 8);
        if (current_name) _memFree(current_name);
        *reinterpret_cast<void* volatile*>(base + 8) = nullptr;
    }
    auto* current_secondary = *reinterpret_cast<void* volatile*>(base + 0x10);
    if (current_secondary) _memFree(current_secondary);
    auto* current_directory = *reinterpret_cast<void* volatile*>(base + 0x14);
    if (current_directory) _memFree(current_directory);
    *reinterpret_cast<void* volatile*>(base + 0x10) = nullptr;
    *reinterpret_cast<void* volatile*>(base + 0x14) = nullptr;
    return 0;
}

}
