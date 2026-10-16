#include "rts_directory_find.h"

namespace nr::physics {

// rts.dll 10014D70, 14 bytes.
void* __thiscall RtsFindHandle::assign_10014d70(void* const* handle) {
    rts_find_field<void*>(this, 4) = *reinterpret_cast<void* const volatile*>(handle);
    return this;
}

// rts.dll 10014D80, 4 bytes.
void* __thiscall RtsFindHandle::get_10014d80() { return rts_find_field<void*>(this, 4); }

// rts.dll 10014D90, 17 bytes.
bool __thiscall RtsFindHandle::valid_10014d90() {
    const auto handle = rts_find_field<void*>(this, 4);
    const auto invalid = rts_find_field<void*>(this, 0);
    return handle != invalid;
}

// rts.dll 10014DD0, 6 bytes.
void __thiscall RtsFindHandle::invalidate_10014dd0() { rts_find_field<void*>(this, 4) = rts_find_field<void*>(this, 0); }

// rts.dll 10014CB0, 30 bytes. Invalidate after FindClose, including failure.
std::int32_t __thiscall RtsFindHandle::close_10014cb0() {
    const auto result = FindClose(get_10014d80());
    invalidate_10014dd0();
    return result;
}

// rts.dll 10014CD0, 51 bytes. The returned handle overwrites the incoming data-pointer word.
std::int32_t __thiscall RtsFindHandle::first_10014cd0(const char* pattern, void* data) {
    *reinterpret_cast<void* volatile*>(&data) = FindFirstFileA(pattern, static_cast<WIN32_FIND_DATAA*>(data));
    assign_10014d70(reinterpret_cast<void* const*>(&data));
    return valid_10014d90();
}

// rts.dll 10014D10, 20 bytes.
std::int32_t __thiscall RtsFindHandle::next_10014d10(void* data) {
    const auto captured = *reinterpret_cast<void* volatile*>(&data);
    return FindNextFileA(get_10014d80(), static_cast<WIN32_FIND_DATAA*>(captured));
}

}
