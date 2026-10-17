#include "ogl_space_bridge_10059edb.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This native ABI bridge requires MSVC x86 inline assembly.
#endif

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::graphics {
// rend_ogl.dll 10059EDB..10059F02.
// Keep native read order; two POPs preserve flags and leave ECX equal to eight.
__declspec(naked) std::uint32_t __cdecl classify_ogl_space_10059edb(int) {
    __asm {
        CMP dword ptr [ogl_multibyte_width_10072bac],01h
        JLE SHORT single_byte
        PUSH 08h
        PUSH dword ptr [ESP + 08h]
        CALL classify_ogl_character_1005d34b
        POP ECX
        POP ECX
        RET
    single_byte:
        MOV EAX,dword ptr [ESP + 04h]
        MOV ECX,dword ptr [ogl_character_types_100729a0]
        MOV AL,byte ptr [ECX + EAX*02h]
        AND EAX,08h
        RET
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
