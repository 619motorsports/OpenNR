#include "crt_math_startup.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_install_float_entries_006c4e7a() {
    __asm {
            MOV EAX,offset crt_float_convert_006cc019
            MOV dword ptr [crt_float_entries_0075d468 + 4],offset crt_float_output_006cbcc3
            MOV [crt_float_entries_0075d468],EAX
            MOV dword ptr [crt_float_entries_0075d468 + 8],offset crt_float_assign_006cbd29
            MOV dword ptr [crt_float_entries_0075d468 + 12],offset crt_float_decimal_006cbc69
            MOV dword ptr [crt_float_entries_0075d468 + 16],offset crt_float_adjust_006cbd11
            MOV [crt_float_entries_0075d468 + 20],EAX
            RET
    }
}

}

