#include "renderer_texture_callers.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// server.exe 005D3960. Keep the in-place increment and EAX result.
__declspec(naked) void __cdecl retain_graphics_object_005d3960(void *) {
  __asm {
    mov eax, dword ptr [esp + 4]
    inc dword ptr [eax + 4]
    ret
  }
}
} // namespace nr2003::server
#else
namespace nr2003::menus {

// NR2003.exe 0x005d3e50. See docs/graphics.md.
__declspec(naked) void __cdecl retain_graphics_object_005d3e50(void *) {
  __asm {
        MOV EAX,dword ptr [ESP + 04h]
        INC dword ptr [EAX + 04h]
        RET
  }
}

// NR2003.exe 0x005d3e80. See docs/graphics.md.
__declspec(naked) void __cdecl retain_graphics_object_005d3e80(void *) {
  __asm {
        MOV EAX,dword ptr [ESP + 04h]
        INC dword ptr [EAX + 04h]
        RET
  }
}

} // namespace nr2003::menus
#endif
