#include "renderer_appearance.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char appearance_text_0075515c[] = "AppearanceDescriptor";

// NR2003.exe 0x005e43a0. See docs/graphics.md.
__declspec(naked) const char* __fastcall appearance_name_005e43a0(void*) {
    __asm {
        MOV EAX,offset appearance_text_0075515c
        RET
    }
}

}
