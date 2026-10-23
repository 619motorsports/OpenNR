#include "rts_native_lowio.h"

namespace nr::physics {

// rts.dll 0x1001faba, 66 bytes (_get_osfhandle).
HANDLE __cdecl rts_get_osfhandle_1001faba(std::uint32_t descriptor) {
    if (descriptor < rts_lowio_limit_10059360) {
        auto* entry = rts_lowio_entry(descriptor);
        if ((entry->flags & 1) != 0) return entry->handle;
    }
    *rts_errno() = 9;
    *rts_doserrno() = 0;
    return INVALID_HANDLE_VALUE;
}

// rts.dll 0x1001fa3b, 127 bytes (_free_osfhnd). Reload the page after SetStdHandle.
std::int32_t __cdecl rts_free_osfhandle_1001fa3b(std::uint32_t descriptor) {
    if (descriptor < rts_lowio_limit_10059360) {
        auto* entry = rts_lowio_entry(descriptor);
        if ((entry->flags & 1) != 0 && entry->handle != INVALID_HANDLE_VALUE) {
            if (rts_application_type_10058b58 == 1) {
                if (descriptor == 0) SetStdHandle(STD_INPUT_HANDLE, nullptr);
                else if (descriptor == 1) SetStdHandle(STD_OUTPUT_HANDLE, nullptr);
                else if (descriptor == 2) SetStdHandle(STD_ERROR_HANDLE, nullptr);
            }
            rts_lowio_entry(descriptor)->handle = INVALID_HANDLE_VALUE;
            return 0;
        }
    }
    *rts_errno() = 9;
    *rts_doserrno() = 0;
    return -1;
}

// rts.dll 0x1001aafc, 131 bytes (_close_lk).
std::int32_t __cdecl rts_close_lk_1001aafc(std::uint32_t descriptor) {
    DWORD error = 0;
    if (rts_get_osfhandle_1001faba(descriptor) != INVALID_HANDLE_VALUE) {
        bool shared = false;
        if (descriptor == 1 || descriptor == 2) {
            const auto stderr_handle = rts_get_osfhandle_1001faba(2);
            shared = rts_get_osfhandle_1001faba(1) == stderr_handle;
        }
        if (!shared) {
            const auto handle = rts_get_osfhandle_1001faba(descriptor);
            if (CloseHandle(handle) == 0) error = GetLastError();
        }
    }
    rts_free_osfhandle_1001fa3b(descriptor);
    rts_lowio_entry(descriptor)->flags = 0;
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

// rts.dll 0x1001b057, 115 bytes (_lseek_lk). Keep the captured descriptor and pending SetFilePointer packet.
#pragma runtime_checks("", off)
__declspec(naked) std::int32_t __cdecl rts_lseek_lk_1001b057(std::uint32_t descriptor, std::int32_t distance, std::uint32_t origin){
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push edi
        push esi
        call rts_get_osfhandle_1001faba
        cmp eax, -0x1
        pop ecx
        jne native_1001b076
        call rts_errno
        mov dword ptr [eax], 0x9
        jmp native_1001b0a3
    native_1001b076:
        push dword ptr [esp + 0x14]
        push 0x0
        push dword ptr [esp + 0x18]
        push eax
        call dword ptr [SetFilePointer]
        mov edi, eax
        cmp edi, -0x1
        jne native_1001b096
        call dword ptr [GetLastError]
        jmp native_1001b098
    native_1001b096:
        xor eax, eax
    native_1001b098:
        test eax, eax
        je native_1001b0a8
        push eax
        call rts_dosmaperr
        pop ecx
    native_1001b0a3:
        or eax, -0x1
        jmp native_1001b0c7
    native_1001b0a8:
        mov ecx, esi
        and esi, 0x1f
        sar ecx, 0x5
        mov eax, esi
        mov ecx, dword ptr [4*ecx + rts_lowio_pages_10059260]
        lea eax, [eax + 8*eax]
        and byte ptr [ecx + 4*eax + 0x4], -0x3
        lea eax, [ecx + 4*eax + 0x4]
        mov eax, edi
    native_1001b0c7:
        pop edi
        pop esi
        ret
    }
}
#pragma runtime_checks("", restore)

}
