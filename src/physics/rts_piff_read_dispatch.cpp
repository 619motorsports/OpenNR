#include "rts_piff_read.h"
#include "rts_archive_manager.h"
#include "rts_directory_operation.h"
#include "../menus/rts_streaming_source.h"

#pragma runtime_checks("", off)
namespace nr::physics {
using nr2003::menus::seek_stream_file_10006900;

// rts.dll 10006780, 27 bytes. The nested read sees the original three-word packet and full result comparison.
__declspec(naked) std::uint32_t __cdecl rts_file_read_int32_10006780(void*, void*) {
    __asm {
        mov eax, dword ptr [esp + 08h]
        mov ecx, dword ptr [esp + 04h]
        push 04h
        push eax
        push ecx
        call rts_profile_read_file_10006680
        add esp, 0ch
        dec eax
        neg eax
        sbb eax, eax
        inc eax
        ret
    }
}

// rts.dll 10006800, 105 bytes. Both tails retain the original public words and the six-word dispatch packet.
__declspec(naked) std::uint32_t __cdecl rts_file_seek_current_10006800(void*, std::int32_t) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 01h
        jne L_1000680f
        jmp rts_directory_raw_10005ad0
    L_1000680f:
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        cmp al, 01h
        jne L_1000681e
        jmp L_10006830
    L_1000681e:
        call dword ptr [rts_memory_unavailable_1002bb94]
        xor eax, eax
        ret
    L_10006830:
        sub esp, 018h
        lea eax, [esp + 01ch]
        lea edx, [esp + 04h]
        mov dword ptr [esp + 04h], eax
        xor eax, eax
        mov dword ptr [esp + 0ch], eax
        mov dword ptr [esp + 010h], eax
        lea eax, [esp]
        push edx
        lea ecx, [esp + 024h]
        push eax
        push offset rts_directory_operation_10005290
        mov dword ptr [esp + 020h], 018h
        mov dword ptr [esp + 014h], ecx
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, dword ptr [esp + 0ch]
        add esp, 024h
        ret
    }
}

}
#pragma runtime_checks("", restore)
