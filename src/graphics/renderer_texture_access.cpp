#include "renderer_texture_descriptor.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

const char texture_descriptor_name_text[] = "TextureDescriptor";

// NR2003.exe 0x005e4360. See docs/graphics.md.
__declspec(naked) const char* __fastcall texture_descriptor_name_005e4360(void*) {
    __asm {
        MOV EAX,offset texture_descriptor_name_text
        RET
    }
}

}
