#include "rts_finder_lifecycle.h"

namespace nr::physics {

// rts.dll 10001850, 29 bytes. The actual incoming size word also receives the allocation.
void* __cdecl rts_notrack_allocate_10001850(std::uint32_t bytes) {
#ifndef _WIN32
    void* memory = nullptr;
    const auto result = rts_memory_allocate_1000c530(&memory, bytes);
    return result != 0 ? memory : nullptr;
#else
    const auto size = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    const auto result = rts_memory_allocate_1000c530(reinterpret_cast<void**>(&bytes), size);
    const auto memory = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    return reinterpret_cast<void*>((0u - static_cast<std::uint32_t>(result != 0)) & memory);
#endif
}

// rts.dll 10001830, 18 bytes. COFF proof must retain the incoming home and direct tail.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) void __cdecl rts_notrack_delete_10001830(void* memory) {
    auto* const home = reinterpret_cast<void* volatile*>(&memory);
    const auto value = *home;
    if (value != nullptr) {
        rts_memory_free_1000c5b0(value);
    }
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// rts.dll 10014D30, 23 bytes. Ordinary handles leave the original invalid-sentinel word unchanged.
RtsFindHandle* RtsFindHandle::construct_access_10014d30(void* invalid) {
    auto* value = *reinterpret_cast<void* volatile*>(&invalid);
    if (value == nullptr || value == reinterpret_cast<void*>(UINT32_MAX)) rts_find_field<void*>(this, 0) = value;
    rts_find_field<void*>(this, sizeof(void*)) = value;
    return this;
}

// rts.dll 10014DE0, 17 bytes.
RtsFindHandle* RtsFindHandle::construct_handle_10014de0(void* invalid) {
    construct_access_10014d30(*reinterpret_cast<void* volatile*>(&invalid));
    return this;
}

// rts.dll 10014CA0, 14 bytes.
RtsFindHandle* RtsFindHandle::construct_10014ca0() {
    construct_handle_10014de0(reinterpret_cast<void*>(UINT32_MAX));
    return this;
}

// rts.dll 10014D60, 1 byte. The original access destructor is an empty RET.
void RtsFindHandle::destroy_access_10014d60() {}

// rts.dll 1000D060, 50 bytes. Keep both allocations and retain a failed partial construction.
RtsFileFinder* RtsFileFinder::construct_1000d060() {
    auto* handle = static_cast<RtsFindHandle*>(rts_notrack_allocate_10001850(2 * sizeof(void*)));
    if (handle != nullptr) handle = handle->construct_10014ca0();
    rts_find_field<RtsFindHandle*>(this, 0) = handle;
    auto* data = rts_notrack_allocate_10001850(0x44e);
    rts_find_field<void*>(this, sizeof(void*)) = data;
    return this;
}

// rts.dll 1000D0A0, 43 bytes. The handle-pointer read follows the data-release callback.
void RtsFileFinder::destroy_1000d0a0() {
    auto* data = rts_find_field<void*>(this, sizeof(void*));
    if (data != nullptr) rts_notrack_delete_10001830(data);
    auto* handle = rts_find_field<RtsFindHandle*>(this, 0);
    if (handle != nullptr) {
        handle->destroy_access_10014d60();
        rts_notrack_delete_10001830(handle);
    }
}

// rts.dll 10005210, 10 bytes. Construct the real shared finder and return its result.
RtsFileFinder* __cdecl rts_construct_directory_finder_10005210() {
    return reinterpret_cast<RtsFileFinder*>(rts_directory_finder_1003bd78)->construct_1000d060();
}

// rts.dll 10005230, 10 bytes. No host destructor replaces the native finalizer.
void __cdecl rts_destroy_directory_finder_10005230() {
    reinterpret_cast<RtsFileFinder*>(rts_directory_finder_1003bd78)->destroy_1000d0a0();
}

// rts.dll 10005220, 12 bytes. Preserve the actual CRT callback registration and full return.
std::int32_t __cdecl rts_register_directory_finder_10005220() {
    return rts_register_exit_100167b9(rts_destroy_directory_finder_10005230);
}

// rts.dll 10005200, 10 bytes. Initialize the actual finder before registering its finalizer.
void __cdecl rts_initializer_10005200() {
    rts_construct_directory_finder_10005210();
    rts_register_directory_finder_10005220();
}

}
