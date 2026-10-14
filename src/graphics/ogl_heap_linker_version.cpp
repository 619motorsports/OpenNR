#include "ogl_heap_selector.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

static_assert(offsetof(IMAGE_DOS_HEADER, e_lfanew) == 0x3c);
static_assert(offsetof(IMAGE_NT_HEADERS32, OptionalHeader) +
    offsetof(IMAGE_OPTIONAL_HEADER32, MajorLinkerVersion) == 0x1a);
static_assert(offsetof(IMAGE_NT_HEADERS32, OptionalHeader) +
    offsetof(IMAGE_OPTIONAL_HEADER32, MinorLinkerVersion) == 0x1b);

// rend_ogl.dll 0x1005f2ae. See docs/graphics.md.
__declspec(naked) void __cdecl read_ogl_linker_version_1005f2ae(std::uint32_t*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 08h]
        PUSH 00h
        AND dword ptr [ESI],00h
        CALL dword ptr [GetModuleHandleA]
        CMP word ptr [EAX],05a4dh
        JNZ loc_1005f2d9
        MOV ECX,dword ptr [EAX + 03ch]
        TEST ECX,ECX
        JZ loc_1005f2d9
        ADD EAX,ECX
        MOV CL,byte ptr [EAX + 01ah]
        MOV byte ptr [ESI],CL
        MOV AL,byte ptr [EAX + 01bh]
        MOV byte ptr [ESI + 01h],AL
    loc_1005f2d9:
        POP ESI
        _emit 0c3h
    }
}

}
