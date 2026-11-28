#pragma once

#include "rts_directory_operation.h"
#include "rts_profile_heap_startup.h"
#include "rts_profile_native_error.h"

namespace nr::physics {

template<class T> inline volatile T& rts_find_field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

inline std::uint32_t rts_find_text_bytes(const char* text) {
    std::uint32_t remaining = UINT32_MAX;
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(text++);
        --remaining;
    } while (remaining != 0 && byte != 0);
    return ~remaining;
}

inline void rts_find_copy_text(char* output, const char* input) {
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(input++);
        *reinterpret_cast<volatile std::uint8_t*>(output++) = byte;
    } while (byte != 0);
}

inline bool rts_find_equal_bytes(const char* first, const char* second, std::uint32_t count) {
    while (count != 0) {
        const auto a = *reinterpret_cast<const volatile std::uint8_t*>(first++);
        const auto b = *reinterpret_cast<const volatile std::uint8_t*>(second++);
        if (a != b) return false;
        --count;
    }
    return true;
}

struct RtsFindHandle {
    RtsFindHandle* __thiscall construct_access_10014d30(void*);
    RtsFindHandle* __thiscall construct_handle_10014de0(void*);
    RtsFindHandle* __thiscall construct_10014ca0();
    void __thiscall destroy_access_10014d60();
    void* __thiscall assign_10014d70(void* const*);
    void* __thiscall get_10014d80();
    bool __thiscall valid_10014d90();
    void __thiscall invalidate_10014dd0();
    std::int32_t __thiscall first_10014cd0(const char*, void*);
    std::int32_t __thiscall next_10014d10(void*);
    std::int32_t __thiscall close_10014cb0();
};

struct RtsFileFinder {
    RtsFileFinder* __thiscall construct_1000d060();
    void __thiscall destroy_1000d0a0();
    bool __thiscall close_1000d0d0();
    bool __thiscall first_1000d0e0(const char*);
    bool __thiscall advance_path_1000d110();
    bool __thiscall first_paths_1000d1b0(const char*, const char*);
    bool __thiscall next_1000d270();
    std::uint32_t __thiscall attribute_1000d300();
    const char* __thiscall name_1000d310();
    const char* __thiscall path_name_1000d320() const;
};

extern std::uint8_t rts_directory_finder_1003bd78[];
extern volatile std::uint32_t rts_directory_find_mode_1003bde8;
extern const std::uint32_t rts_find_hidden_10025390[];
extern const std::uint32_t rts_find_system_10025394[];
extern const std::uint32_t rts_find_directory_10025398[];
extern const std::uint32_t rts_find_offline_100253ac[];
extern char rts_find_dot_1002b278[2];
extern char rts_find_parent_1002b27c[3];
extern char rts_remove_files_1002b280[4];
extern char rts_remove_directories_1002b284[2];
extern char rts_remove_dot_1002b286[2];
extern char rts_remove_parent_1002b288[3];

std::uint32_t __cdecl rts_find_directory_entry_100056e0(std::int32_t, char*, const char*);
void __cdecl rts_directory_find_done_10005e30();
std::int32_t __cdecl rts_remove_directory_crt_100170fe(const char*);

}
