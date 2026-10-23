#include "menus/rts_streaming_source.h"

namespace nr2003::menus {

// rts.dll 10005AF0, 15 bytes. Keep the original public callback packet.
__declspec(naked) std::uint32_t __cdecl seek_stream_file_direct_10005af0(void*, std::uint32_t) {
    __asm {
        mov ecx, [esp + 4]
        mov edx, [esp + 8]
        push edx
        mov eax, [ecx]
        call dword ptr [eax + 20]
        ret
    }
}

}
