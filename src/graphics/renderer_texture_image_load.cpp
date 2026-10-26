#include "renderer_texture_image.h"
#include "menus/bff_input.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires MSVC x86.
#endif

namespace nr2003::menus {

// NR2003.exe 005EA190..005EA264, 213 bytes. Keep late flags and the raw fallback word.
__declspec(noinline) std::uint32_t __fastcall load_texture_image_005ea190(
    void* object, void*, const char*, PapyFile*, std::uint32_t, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* base = static_cast<std::uint8_t*>(object);
    const auto name = reinterpret_cast<const char*>(homes[0]);
    auto* file = reinterpret_cast<PapyFile*>(homes[1]);
    prepare_texture_names_005e9850(object, nullptr, file, name);
    const auto old_name = *reinterpret_cast<void* volatile*>(base + 8);
    if (old_name) _memFree(old_name);
    const auto directory = *reinterpret_cast<const volatile Word*>(base + 0x14);
    const auto filename = *reinterpret_cast<const char* volatile*>(base + 0x10);
    auto* header = read_texture_header_005e9740(file, filename, directory);
    *reinterpret_cast<char* volatile*>(base + 8) = header;
    if (!header) return 0;
    Word result = fileGetCurrentPosition(reinterpret_cast<::PapyFile*>(file));
    if (static_cast<std::int32_t>(result) > 0)
        *reinterpret_cast<volatile Word*>(base + 0xC) = result;
    auto* renderer = *static_cast<void* volatile*>(&renderer_00f5e874);
    const auto force_file = *reinterpret_cast<const volatile std::uint8_t*>(homes + 2);
    if (renderer && force_file == 0) {
        auto* text = *reinterpret_cast<void* volatile*>(base + 8);
        auto* table = *reinterpret_cast<void** volatile*>(renderer);
        using Acquire = Word (__fastcall*)(void*, void*, void**, void*, Word);
        const auto acquire = *reinterpret_cast<Acquire volatile*>(reinterpret_cast<std::uint8_t*>(table) + 0xF8);
        auto* output = reinterpret_cast<void**>(base + 0x18);
        result = acquire(renderer, output, output, text, 1);
        if (result == 1) {
            if (*reinterpret_cast<const volatile std::uint8_t*>(homes + 3) == 0) return 1;
            if (*reinterpret_cast<const volatile std::uint8_t*>(homes + 4) == 0) return 1;
            if (!file) return 0;
            return skip_texture_surfaces_005ea460(file) != 0 ? 1u : 0u;
        }
    }
    if (file) {
        const Word fallback = (result & 0xFFFFFF00u) | static_cast<Word>(force_file == 0);
        if (read_texture_surfaces_005ea270(object, nullptr, file, fallback) == 1) return 1;
    }
    clear_texture_image_surfaces_005e92a0(object);
    return 0;
}

}
