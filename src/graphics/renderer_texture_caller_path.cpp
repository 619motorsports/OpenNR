#include "renderer_texture_callers.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

#pragma runtime_checks("", off)
// NR2003.exe 005D3B60..005D3BA8, 73 bytes. Keep the original second home as the file output cell.
__declspec(noinline) std::uint32_t __cdecl load_texture_path_005d3b60(const char*, void**) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto path = reinterpret_cast<const char*>(homes[0]);
    auto* output = reinterpret_cast<void* volatile*>(homes[1]);
    *output = nullptr;
    if (libfileOpenRead(reinterpret_cast<::PapyFile**>(const_cast<Word*>(homes + 1)), path) != 1) return 0;
    auto* file = reinterpret_cast<PapyFile*>(homes[1]);
    const Word result = load_texture_file_005d3bb0(file, const_cast<void**>(output), 0, 0, 1);
    auto* closing = reinterpret_cast<::PapyFile*>(homes[1]);
    fileClose(closing);
    return result;
}

// NR2003.exe 005D3D80..005D3DC2, 67 bytes. Keep the late output home and complete bind result.
__declspec(noinline) std::uint32_t __cdecl bind_texture_path_005d3d80(const char*, void**) {
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    void* volatile image = nullptr;
    const auto path = reinterpret_cast<const char*>(homes[0]);
    if (load_texture_path_005d3b60(path, const_cast<void**>(&image)) != 0) {
        auto* output = reinterpret_cast<void**>(homes[1]);
        const auto current_image = image;
        return bind_texture_image_005d39d0(current_image, output, 1);
    }
    *reinterpret_cast<void* volatile*>(homes[1]) = nullptr;
    return 0;
}
#pragma runtime_checks("", restore)

}
