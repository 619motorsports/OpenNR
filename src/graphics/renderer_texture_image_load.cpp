#include "renderer_texture_image.h"
#include "renderer_texture_image_lifetime.h"
#include "menus/bff_input.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered function requires MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern void* renderer_00f5d8e4;
static auto& texture_renderer = static_cast<void* volatile&>(renderer_00f5d8e4);
static constexpr auto prepare_names = prepare_texture_names_005e9360;
static constexpr auto read_header = read_texture_header_005e9250;
static constexpr auto skip_surfaces = skip_texture_surfaces_005e9f70;
static constexpr auto read_surfaces = read_texture_surfaces_005e9d80;
static constexpr auto clear_surfaces = clear_texture_image_surfaces_005e8db0;

// Server 005E9CA0..005E9D74.
__declspec(noinline) std::uint32_t __fastcall load_texture_image_005e9ca0(
#else
namespace nr2003::menus {
static auto& texture_renderer = static_cast<void* volatile&>(renderer_00f5e874);
static constexpr auto prepare_names = prepare_texture_names_005e9850;
static constexpr auto read_header = read_texture_header_005e9740;
static constexpr auto skip_surfaces = skip_texture_surfaces_005ea460;
static constexpr auto read_surfaces = read_texture_surfaces_005ea270;
static constexpr auto clear_surfaces = clear_texture_image_surfaces_005e92a0;

// NR2003.exe 005EA190..005EA264, 213 bytes. Keep late flags and the raw fallback word.
__declspec(noinline) std::uint32_t __fastcall load_texture_image_005ea190(
#endif
    void* object, void*, const char*, PapyFile*, std::uint32_t, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* base = static_cast<std::uint8_t*>(object);
    const auto name = reinterpret_cast<const char*>(homes[0]);
    auto* file = reinterpret_cast<PapyFile*>(homes[1]);
    prepare_names(object, nullptr, file, name);
    const auto old_name = *reinterpret_cast<void* volatile*>(base + 8);
    if (old_name) _memFree(old_name);
    const auto directory = *reinterpret_cast<const volatile Word*>(base + 0x14);
    const auto filename = *reinterpret_cast<const char* volatile*>(base + 0x10);
    auto* header = read_header(file, filename, directory);
    *reinterpret_cast<char* volatile*>(base + 8) = header;
    if (!header) return 0;
    Word result = fileGetCurrentPosition(reinterpret_cast<::PapyFile*>(file));
    if (static_cast<std::int32_t>(result) > 0)
        *reinterpret_cast<volatile Word*>(base + 0xC) = result;
    auto* renderer = texture_renderer;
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
            return skip_surfaces(file) != 0 ? 1u : 0u;
        }
    }
    if (file) {
        const Word fallback = (result & 0xFFFFFF00u) | static_cast<Word>(force_file == 0);
        if (read_surfaces(object, nullptr, file, fallback) == 1) return 1;
    }
    clear_surfaces(object);
    return 0;
}

}
