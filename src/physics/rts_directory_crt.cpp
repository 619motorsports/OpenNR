#include "rts_directory_crt.h"

namespace nr::physics {

// rts.dll 10017128, 67 bytes.
std::uint32_t __cdecl rts_get_drive_10017128() {
    char directory[260];
    if (GetCurrentDirectoryA(260, directory) == 0 ||
        *reinterpret_cast<const volatile char*>(directory + 1) != ':') return 0;
    const auto letter = *reinterpret_cast<const volatile std::uint8_t*>(directory);
    return static_cast<std::uint32_t>(rts_toupper(letter)) - 0x40u;
}

// rts.dll 1001716B, 115 bytes. The directory string uses the actual incoming argument word.
std::int32_t __cdecl rts_set_drive_1001716b(std::uint32_t drive) {
    const auto number = *reinterpret_cast<volatile std::uint32_t*>(&drive);
    if (static_cast<std::int32_t>(number) < 1 || static_cast<std::int32_t>(number) > 31) {
        *rts_errno() = 13;
        *rts_doserrno() = 15;
        return -1;
    }
    rts_profile_lock_1001a7ec(12);
    auto* path = reinterpret_cast<volatile std::uint8_t*>(&drive);
    path[2] = 0;
    path[0] = static_cast<std::uint8_t>(number + 0x40u);
    path[1] = ':';
    std::int32_t result = 0;
    if (SetCurrentDirectoryA(reinterpret_cast<const char*>(&drive)) == 0) {
        rts_dosmaperr(GetLastError());
        result = -1;
    }
    rts_profile_unlock_1001a84d(12);
    return result;
}

}

namespace nr2003::network {

// rts.dll 10017F78, 39 bytes. Reuse the canonical startup declaration.
char* __cdecl rts_runtime_getcwd_10017f78(char* output, std::uint32_t capacity) {
    nr::physics::rts_profile_lock_1001a7ec(12);
    const auto bytes = *reinterpret_cast<volatile std::uint32_t*>(&capacity);
    auto* destination = *reinterpret_cast<char* volatile*>(&output);
    auto* result = nr::physics::rts_get_directory_locked_10017fc8(0, destination, bytes);
    nr::physics::rts_profile_unlock_1001a84d(12);
    return result;
}

}
