#include "rts_directory_find.h"

namespace nr::physics {

// rts.dll 1000D0D0, 13 bytes.
bool __thiscall RtsFileFinder::close_1000d0d0() { return rts_find_field<RtsFindHandle*>(this, 0)->close_10014cb0() != 0; }

// rts.dll 1000D0E0, 46 bytes.
bool __thiscall RtsFileFinder::first_1000d0e0(const char* pattern) {
    auto* data = rts_find_field<void*>(this, 4);
    auto* handle = rts_find_field<RtsFindHandle*>(this, 0);
    auto* path = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) + 0x13eu);
    *reinterpret_cast<volatile char*>(path) = 0;
    rts_find_field<char*>(data, 0x242) = path;
    rts_find_field<char>(data, 0x34a) = 0;
    return handle->first_10014cd0(*reinterpret_cast<const char* volatile*>(&pattern), data) != 0;
}

// rts.dll 1000D110, 156 bytes. Reload the path cursor after the canonical bounded copy.
bool __thiscall RtsFileFinder::advance_path_1000d110() {
    auto* data = rts_find_field<void*>(this, 4);
    const auto* start = rts_find_field<char*>(data, 0x242);
    auto* separator = rts_strchr(start, ';');
    if (separator == nullptr) separator = const_cast<char*>(start) + rts_find_text_bytes(start) - 1u;
    auto* path = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) + 0x34au);
    rts_strncpy(path, start, static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(separator) - reinterpret_cast<std::uintptr_t>(start)));
    const auto late_start = reinterpret_cast<std::uintptr_t>(rts_find_field<char*>(data, 0x242));
    auto* end = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) - late_start + reinterpret_cast<std::uintptr_t>(separator) + 0x34au);
    if (*reinterpret_cast<volatile char*>(end - 1) != '\\') *reinterpret_cast<volatile char*>(end++) = '\\';
    rts_find_field<char*>(data, 0x242) = separator + 1;
    rts_find_copy_text(end, reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(data) + 0x246u));
    const auto result = rts_find_field<RtsFindHandle*>(this, 0)->first_10014cd0(path, data);
    *reinterpret_cast<volatile char*>(end) = 0;
    return result != 0;
}

// rts.dll 1000D1B0, 183 bytes.
bool __thiscall RtsFileFinder::first_paths_1000d1b0(const char* paths, const char* pattern) {
    const auto* input = *reinterpret_cast<const char* volatile*>(&paths);
    if (rts_find_text_bytes(input) > 260) return false;
    auto* data = rts_find_field<void*>(this, 4);
    auto* cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) + 0x13eu);
    rts_find_copy_text(cursor, input);
    rts_find_field<char*>(data, 0x242) = cursor;
    const auto* mask = *reinterpret_cast<const char* volatile*>(&pattern);
    if (rts_find_text_bytes(mask) > 260) return false;
    rts_find_copy_text(reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(data) + 0x246u), mask);
    if (*reinterpret_cast<volatile char*>(rts_find_field<char*>(data, 0x242)) == 0) return false;
    do {
        if (advance_path_1000d110()) {
            do {
                if ((attribute_1000d300() & 0x16u) == 0) return true;
            } while (next_1000d270());
        }
        data = rts_find_field<void*>(this, 4);
    } while (*reinterpret_cast<volatile char*>(rts_find_field<char*>(data, 0x242)) != 0);
    return false;
}

// rts.dll 1000D270, 142 bytes. The alternate-path branch filters hidden, system, and directory entries.
bool __thiscall RtsFileFinder::next_1000d270() {
    auto* data = rts_find_field<void*>(this, 4);
    if (rts_find_field<std::uint8_t>(data, 0x13e) == 0) return rts_find_field<RtsFindHandle*>(this, 0)->next_10014d10(data) != 0;
    for (;;) {
        data = rts_find_field<void*>(this, 4);
        auto result = rts_find_field<RtsFindHandle*>(this, 0)->next_10014d10(data);
        while (result != 0) {
            if ((attribute_1000d300() & 0x16u) == 0) return true;
            data = rts_find_field<void*>(this, 4);
            result = rts_find_field<RtsFindHandle*>(this, 0)->next_10014d10(data);
        }
        data = rts_find_field<void*>(this, 4);
        if (*reinterpret_cast<volatile char*>(rts_find_field<char*>(data, 0x242)) == 0) return false;
        bool advanced;
        do {
            advanced = advance_path_1000d110();
            if (advanced) {
                if ((attribute_1000d300() & 0x16u) == 0) return true;
                break;
            }
            data = rts_find_field<void*>(this, 4);
        } while (*reinterpret_cast<volatile char*>(rts_find_field<char*>(data, 0x242)) != 0);
        if (!advanced) return false;
    }
}

// rts.dll 1000D300, 15 bytes.
std::uint32_t __thiscall RtsFileFinder::attribute_1000d300() {
    const auto value = rts_find_field<std::uint32_t>(rts_find_field<void*>(this, 4), 0);
    return value == 0 ? 0x80u : value;
}

// rts.dll 1000D310, 7 bytes.
const char* __thiscall RtsFileFinder::name_1000d310() {
    return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(rts_find_field<void*>(this, 4)) + 0x2cu);
}

// RTS 1000D320. Return the path buffer inside the active find data.
const char* __thiscall RtsFileFinder::path_name_1000d320() const {
    auto* const data = rts_find_field<void*>(const_cast<RtsFileFinder*>(this), 4);
    return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(data) + 0x34au);
}

}
