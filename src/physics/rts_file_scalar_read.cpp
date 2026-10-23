#include "rts_file_scalar_read.h"
#include "rts_profile_file_operations.h"
#pragma runtime_checks("", off)
namespace nr::physics {
// rts.dll 10006720, 27 bytes. Keep original public words and the complete status.
__declspec(naked) std::uint32_t __cdecl rts_read_float_10006720(void*, void*) {
    __asm {
        mov	eax, dword ptr [esp + 08h]
        mov	ecx, dword ptr [esp + 04h]
        push	04h
        push	eax
        push	ecx
        call	rts_profile_read_file_10006680
        add	esp, 0ch
        dec	eax
        neg	eax
        sbb	eax, eax
        inc	eax
        ret
    }
}
// rts.dll 100067A0, 27 bytes. Keep original public words and the complete status.
__declspec(naked) std::uint32_t __cdecl rts_read_uint8_100067a0(void*, void*) {
    __asm {
        mov	eax, dword ptr [esp + 08h]
        mov	ecx, dword ptr [esp + 04h]
        push	01h
        push	eax
        push	ecx
        call	rts_profile_read_file_10006680
        add	esp, 0ch
        dec	eax
        neg	eax
        sbb	eax, eax
        inc	eax
        ret
    }
}
// rts.dll 100067C0, 27 bytes. Keep original public words and the complete status.
__declspec(naked) std::uint32_t __cdecl rts_read_uint16_100067c0(void*, void*) {
    __asm {
        mov	eax, dword ptr [esp + 08h]
        mov	ecx, dword ptr [esp + 04h]
        push	02h
        push	eax
        push	ecx
        call	rts_profile_read_file_10006680
        add	esp, 0ch
        dec	eax
        neg	eax
        sbb	eax, eax
        inc	eax
        ret
    }
}
// rts.dll 10006A60, 9 bytes. Keep original public words and the complete status.
__declspec(naked) const char* __cdecl rts_file_name_10006a60(void*) {
    __asm {
        mov	ecx, dword ptr [esp + 04h]
        mov	eax, dword ptr [ecx]
        jmp	dword ptr [eax + 028h]
    }
}
}
#pragma runtime_checks("", restore)
