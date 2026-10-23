#include "rts_profile_file_open.h"

namespace nr::physics {
namespace {

struct OpenArguments {
    void* volatile first;
    void* volatile second;
    void* volatile third;
    void* volatile fourth;
    volatile std::uint32_t operation;
};
static_assert(sizeof(OpenArguments) == 20);
static_assert(offsetof(OpenArguments, operation) == 16);

}

// rts.dll 10008340/5 bytes and 10008720/5 bytes. Both native bridges retain the real backend.
__declspec(naked) std::uint32_t __cdecl rts_profile_open_read_10008340(void**, const char*) { __asm jmp rts_profile_open_bridge_10008720 }


__declspec(naked) std::uint32_t __cdecl rts_profile_open_bridge_10008720(void**, const char*) { __asm jmp rts_profile_open_shared_10009430 }


// rts.dll 100064C0, 105 bytes in two ranges. The frame points to the logical incoming slots.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_file_open_raw_100064c0(void**, const char*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne dispatch_check
        jmp rts_file_open_direct_10005a70
    dispatch_check:
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        cmp al, 1
        jne unavailable
        jmp dispatch
    unavailable:
        call dword ptr [rts_memory_unavailable_1002bb94]
        xor eax, eax
        ret
    dispatch:
        sub esp, 0x18
        lea eax, [esp + 0x1c]
        lea edx, [esp + 4]
        mov [esp + 4], eax
        xor eax, eax
        mov [esp + 0xc], eax
        mov [esp + 0x10], eax
        lea eax, [esp]
        push edx
        lea ecx, [esp + 0x24]
        push eax
        push offset rts_directory_operation_10005290
        mov dword ptr [esp + 0x20], 0x14
        mov [esp + 0x14], ecx
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, [esp + 0xc]
        add esp, 0x24
        ret
    }
}
#pragma runtime_checks("", restore)

// rts.dll 10005A70, 5 bytes. The original direct provider is another native bridge.
__declspec(naked) std::uint32_t __cdecl rts_file_open_direct_10005a70(void**, const char*) {
    __asm jmp rts_file_open_native_100073e0
}

// rts.dll 100063D0, 101 bytes in two ranges. The getter returns the complete callback result.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_file_get_failed_callback_100063d0(RtsFailedLoadCallback*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne dispatch_check
        jmp rts_file_get_failed_callback_direct_10006340
    dispatch_check:
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        cmp al, 1
        jne unavailable
        jmp dispatch
    unavailable:
        call dword ptr [rts_memory_unavailable_1002bb94]
        xor eax, eax
        ret
    dispatch:
        sub esp, 0x18
        lea eax, [esp + 0x1c]
        lea ecx, [esp + 4]
        lea edx, [esp]
        mov [esp + 4], eax
        push ecx
        xor eax, eax
        push edx
        push offset rts_directory_operation_10005290
        mov dword ptr [esp + 0x20], 5
        mov [esp + 0x14], eax
        mov [esp + 0x18], eax
        mov [esp + 0x1c], eax
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, [esp + 0xC]
        add esp, 0x24
        ret
    }
}
#pragma runtime_checks("", restore)


// rts.dll 10006340, 18 bytes. Read the supplied slot before the shared callback value.
std::uint32_t __cdecl rts_file_get_failed_callback_direct_10006340(RtsFailedLoadCallback* output) {
    auto* slot = *reinterpret_cast<RtsFailedLoadCallback* volatile*>(&output);
    const auto callback = *reinterpret_cast<RtsFailedLoadCallback volatile*>(rts_file_failed_load_callback_1003bdf0);
    *reinterpret_cast<RtsFailedLoadCallback volatile*>(slot) = callback;
    return 1;
}

}
