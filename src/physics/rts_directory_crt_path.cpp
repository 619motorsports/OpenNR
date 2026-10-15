#include "rts_directory_crt.h"

namespace nr::physics {

// rts.dll 10017FC8, 213 bytes. Keep signed capacity comparisons and late incoming-slot reads.
char* __cdecl rts_get_directory_locked_10017fc8(std::uint32_t drive, char*, std::uint32_t capacity) {
    const auto number = *reinterpret_cast<volatile std::uint32_t*>(&drive);
    char directory[260];
    std::uint32_t length;
    if (number != 0) {
        if (rts_drive_present_1001809d(number) == 0) {
            *rts_doserrno() = 15;
            *rts_errno() = 13;
            return nullptr;
        }
        auto* path = reinterpret_cast<volatile std::uint8_t*>(&drive);
        path[3] = 0;
        path[0] = static_cast<std::uint8_t>(number + 0x40u);
        path[1] = ':';
        path[2] = '.';
        char* filename;
        length = GetFullPathNameA(reinterpret_cast<const char*>(&drive), 260, directory, &filename);
    } else length = GetCurrentDirectoryA(260, directory);
    if (length == 0) return nullptr;
    ++length;
    if (length > 260u) return nullptr;
    // /GS must not substitute its entry-time copy for the native late argument read.
    char* destination;
    __asm {
        mov eax, dword ptr [ebp + 0x0c]
        mov destination, eax
    }
    if (destination == nullptr) {
        const auto bytes = *reinterpret_cast<volatile std::uint32_t*>(&capacity);
        const auto allocated = static_cast<std::int32_t>(length) <= static_cast<std::int32_t>(bytes) ? bytes : length;
        destination = static_cast<char*>(rts_profile_crt_malloc_100191be(allocated));
        if (destination == nullptr) {
            *rts_errno() = 12;
            return nullptr;
        }
    } else if (static_cast<std::int32_t>(length) > static_cast<std::int32_t>(*reinterpret_cast<volatile std::uint32_t*>(&capacity))) {
        *rts_errno() = 34;
        return nullptr;
    }
    return rts_strcpy(destination, directory);
}

// rts.dll 1001809D, 55 bytes. The root string uses the actual incoming argument word.
std::uint32_t __cdecl rts_drive_present_1001809d(std::uint32_t drive) {
    const auto number = *reinterpret_cast<volatile std::uint32_t*>(&drive);
    if (number == 0) return 1;
    auto* path = reinterpret_cast<volatile std::uint8_t*>(&drive);
    path[3] = 0;
    path[0] = static_cast<std::uint8_t>(number + 0x40u);
    path[1] = ':';
    path[2] = '\\';
    const auto type = GetDriveTypeA(reinterpret_cast<const char*>(&drive));
    return type != 0 && type != 1 ? 1u : 0u;
}

}
