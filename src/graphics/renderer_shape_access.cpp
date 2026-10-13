#include "renderer_shape.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char child_node_name_text_00754ec4[] = "ChildNodeDescriptor";
static const char shape_descriptor_name_text_00755174[] = "ShapeDescriptor";

// NR2003.exe 0x005e3b30. See docs/graphics.md.
__declspec(naked) const char* __fastcall child_node_name_005e3b30(void*) {
    __asm {
        MOV EAX,offset child_node_name_text_00754ec4
        RET
    }
}

// NR2003.exe 0x005e43e0. See docs/graphics.md.
__declspec(naked) const char* __fastcall shape_descriptor_name_005e43e0(void*) {
    __asm {
        MOV EAX,offset shape_descriptor_name_text_00755174
        RET
    }
}

}
