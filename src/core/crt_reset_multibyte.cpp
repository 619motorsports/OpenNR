#include "crt_multibyte.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_reset_multibyte_006d61fb() {
    __asm {
            PUSH EDI
            PUSH 0x40
            POP ECX
            XOR EAX,EAX
            MOV EDI,offset crt_multibyte_type_00faea40
            REP STOSD
            STOSB
            XOR EAX,EAX
            MOV EDI,offset crt_multibyte_fullwidth_00fae920
            MOV [crt_multibyte_codepage_00fae910],EAX
            MOV [crt_multibyte_active_00fae92c],EAX
            MOV [crt_multibyte_lcid_00faeb44],EAX
            STOSD
            STOSD
            STOSD
            POP EDI
            RET
    }
}

}

