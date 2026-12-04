#include "ogl_exception_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

OglJumpRecord ogl_jump_record_10074f30{0x19930520, nullptr, 0, nullptr};

// rend_ogl.dll 0x10061a86. See docs/graphics.md.
__declspec(naked) void __stdcall notify_ogl_jump_10061a86(std::uint32_t) {
    __asm {
        PUSH EBX
        PUSH ECX
        MOV EBX,offset ogl_jump_record_10074f30
        MOV ECX,dword ptr [EBP + 08h]
        MOV dword ptr [EBX + 08h],ECX
        MOV dword ptr [EBX + 04h],EAX
        MOV dword ptr [EBX + 0ch],EBP
        POP ECX
        POP EBX
        RET 04h
    }
}

}
