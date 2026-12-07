#include "renderer_texture_image.h"
#include "main_surface_validation.h"

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
static constexpr auto skip_surface = skip_startup_surface_005eb4d0;
#else
namespace nr2003::menus {
static constexpr auto skip_surface = skip_main_surface_005eb9c0;
#endif

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E9F70..005E9FFD.
__declspec(noinline) std::uint32_t __stdcall skip_texture_surfaces_005e9f70(PapyFile* volatile file_home) {
#else
// NR2003.exe 005EA460..005EA4ED, 142 bytes. Reload the count after each skip.
__declspec(noinline) std::uint32_t __stdcall skip_texture_surfaces_005ea460(PapyFile* volatile file_home) {
#endif
    auto* file = file_home;
    volatile std::uint32_t header[8] = {};
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(header);
    if (::_fileReadExact(reinterpret_cast<::PapyFile*>(file),
        const_cast<std::uint8_t*>(bytes), 2) != 1) return 0;
    const auto version = *reinterpret_cast<const volatile std::uint16_t*>(bytes);
    if (version != 2 && version != 3 && version != 4) return 0;
    if (::_fileReadExact(reinterpret_cast<::PapyFile*>(file),
        const_cast<std::uint8_t*>(bytes + 2), 30) != 1) return 0;
    const auto count = header[4];
    if (static_cast<std::int32_t>(count) > 0) {
        std::uint32_t index = 0;
        do {
            if (skip_surface(file) != 1) return 0;
            const auto limit = header[4];
            index += 1;
            if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(limit)) break;
        } while (true);
    }
    return 1;
}
#pragma runtime_checks("", restore)

}
