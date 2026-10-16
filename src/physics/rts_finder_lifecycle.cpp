#include "rts_finder_lifecycle.h"

namespace nr::physics {

// rts.dll 10001850, 29 bytes. The actual incoming size word also receives the allocation.
void* __cdecl rts_notrack_allocate_10001850(std::uint32_t bytes) {
    const auto size = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    const auto result = rts_memory_allocate_1000c530(reinterpret_cast<void**>(&bytes), size);
    const auto memory = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    return reinterpret_cast<void*>((0u - static_cast<std::uint32_t>(result != 0)) & memory);
}

// rts.dll 10001830, 18 bytes. Keep the native argument-word store and direct release tail.
__declspec(naked) void __cdecl rts_notrack_delete_10001830(void*) {
    __asm {
        mov eax, dword ptr [esp + 4]
        test eax, eax
        jz finished
        mov dword ptr [esp + 4], eax
        jmp rts_memory_free_1000c5b0
    finished:
        ret
    }
}

// rts.dll 10014D30, 23 bytes. Ordinary handles leave the original invalid-sentinel word unchanged.
RtsFindHandle* RtsFindHandle::construct_access_10014d30(void* invalid) {
    auto* value = *reinterpret_cast<void* volatile*>(&invalid);
    if (value == nullptr || value == reinterpret_cast<void*>(UINT32_MAX)) rts_find_field<void*>(this, 0) = value;
    rts_find_field<void*>(this, 4) = value;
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
    auto* handle = static_cast<RtsFindHandle*>(rts_notrack_allocate_10001850(8));
    if (handle != nullptr) handle = handle->construct_10014ca0();
    rts_find_field<RtsFindHandle*>(this, 0) = handle;
    auto* data = rts_notrack_allocate_10001850(0x44e);
    rts_find_field<void*>(this, 4) = data;
    return this;
}

// rts.dll 1000D0A0, 43 bytes. The handle-pointer read follows the data-release callback.
void RtsFileFinder::destroy_1000d0a0() {
    auto* data = rts_find_field<void*>(this, 4);
    if (data != nullptr) rts_notrack_delete_10001830(data);
    auto* handle = rts_find_field<RtsFindHandle*>(this, 0);
    if (handle != nullptr) {
        handle->destroy_access_10014d60();
        rts_notrack_delete_10001830(handle);
    }
}

// rts.dll 10005210, 10 bytes. Retain the real global receiver and constructor tail.
__declspec(naked) RtsFileFinder* __cdecl rts_construct_directory_finder_10005210() {
    __asm {
        mov ecx, offset rts_directory_finder_1003bd78
        jmp RtsFileFinder::construct_1000d060
    }
}

// rts.dll 10005230, 10 bytes. No host destructor replaces the native finalizer.
__declspec(naked) void __cdecl rts_destroy_directory_finder_10005230() {
    __asm {
        mov ecx, offset rts_directory_finder_1003bd78
        jmp RtsFileFinder::destroy_1000d0a0
    }
}

// rts.dll 10005220, 12 bytes. Preserve the actual CRT callback registration and full return.
std::int32_t __cdecl rts_register_directory_finder_10005220() {
    return rts_register_exit_100167b9(rts_destroy_directory_finder_10005230);
}

// rts.dll 10005200, 10 bytes. Initialize the actual finder before registering its finalizer.
__declspec(naked) void __cdecl rts_initializer_10005200() {
    __asm {
        call rts_construct_directory_finder_10005210
        jmp rts_register_directory_finder_10005220
    }
}

}
