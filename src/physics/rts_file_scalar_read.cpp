#include "rts_file_scalar_read.h"
#include "rts_startup_providers.h"
namespace nr::physics {
// rts.dll 10006720, 100067A0, and 100067C0. Only the full status word 1 means success.
std::uint32_t __cdecl rts_read_float_10006720(void* file, void* output) {
    return rts_profile_read_file_10006680(file, output, 4) == 1;
}

std::uint32_t __cdecl rts_read_uint8_100067a0(void* file, void* output) {
    return rts_profile_read_file_10006680(file, output, 1) == 1;
}

std::uint32_t __cdecl rts_read_uint16_100067c0(void* file, void* output) {
    return rts_profile_read_file_10006680(file, output, 2) == 1;
}

#pragma runtime_checks("", off)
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
