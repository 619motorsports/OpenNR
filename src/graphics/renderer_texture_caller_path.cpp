#include "renderer_texture_callers.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::menus {
#endif

#pragma runtime_checks("", off)
// Main 005D3B60 / Server 005D3670 reuse the second argument as the file output cell.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __cdecl load_texture_path_005d3670(const char* path, void** result_cell) {
    constexpr auto read_image = load_texture_file_005d36c0;
#else
__declspec(noinline) std::uint32_t __cdecl load_texture_path_005d3b60(const char* path, void** result_cell) {
    constexpr auto read_image = load_texture_file_005d3bb0;
#endif
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* output = static_cast<void* volatile*>(result_cell);
    *output = nullptr;
    if (libfileOpenRead(reinterpret_cast<::PapyFile**>(const_cast<Word*>(homes + 1)), path) != 1) return 0;
    auto* file = reinterpret_cast<PapyFile*>(homes[1]);
    const Word result = read_image(file, const_cast<void**>(output), 0, 0, 1);
    auto* closing = reinterpret_cast<::PapyFile*>(homes[1]);
    fileClose(closing);
    return result;
}

// Main 005D3D80 / Server 005D3890 reread the output after loading the image.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __cdecl bind_texture_path_005d3890(const char*, void**) {
    constexpr auto load_image = load_texture_path_005d3670;
    constexpr auto bind_image = bind_texture_image_005d34e0;
#else
__declspec(noinline) std::uint32_t __cdecl bind_texture_path_005d3d80(const char*, void**) {
    constexpr auto load_image = load_texture_path_005d3b60;
    constexpr auto bind_image = bind_texture_image_005d39d0;
#endif
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    void* volatile image = nullptr;
    const auto path = reinterpret_cast<const char*>(homes[0]);
    if (load_image(path, const_cast<void**>(&image)) != 0) {
        auto* output = reinterpret_cast<void**>(homes[1]);
        const auto current_image = image;
        return bind_image(current_image, output, 1);
    }
    *reinterpret_cast<void* volatile*>(homes[1]) = nullptr;
    return 0;
}
#pragma runtime_checks("", restore)

}
