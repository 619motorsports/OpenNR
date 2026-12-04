#include "application_profile.h"

namespace nr2003::menus {
using pump_detail::field;
// NR2003.exe 0061A8C0..0061A8CB.
__declspec(noinline) std::uint32_t __cdecl bitmap_width_0061a8c0(void* bitmap) {
    auto* table = field<const volatile std::uintptr_t*>(bitmap, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t)>(table[3])(bitmap, 0);
}

// NR2003.exe 0061A8D0..0061A8DB.
__declspec(noinline) std::uint32_t __cdecl bitmap_height_0061a8d0(void* bitmap) {
    auto* table = field<const volatile std::uintptr_t*>(bitmap, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t)>(table[4])(bitmap, 0);
}

// NR2003.exe 0061AA20..0061AA2F. The native caller supplies all six words.
__declspec(noinline) std::uint32_t __cdecl store_profile_bitmap_0061aa20(void** output, void* bitmap,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    *output = bitmap;
    return 1;
}

// NR2003.exe 0061AA50. This complete native body is one RET instruction.
__declspec(noinline) void __cdecl release_profile_bitmap_0061aa50(void*) {}
}
