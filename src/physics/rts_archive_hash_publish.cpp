#include "rts_archive_hash_insert.h"

namespace nr::physics {
// RTS 10001DE0: 21 bytes. Preserve original public words and nested call packets.
__declspec(naked) std::uint32_t __fastcall publish_archive_identifier_10001de0(void*, void*, std::int32_t, void*) {
    __asm {
        mov eax, dword ptr [esp + 4h]
        mov edx, dword ptr [esp + 8h]
        push eax
        push edx
        add ecx, 0fh
        call RtsArchiveHashView::add_by_identifier_100023f0
        ret 8h
    }
}

// RTS 10001E00: 21 bytes. Preserve original public words and nested call packets.
__declspec(naked) std::uint32_t __fastcall publish_archive_pointer_10001e00(void*, void*, std::int32_t, void*) {
    __asm {
        mov eax, dword ptr [esp + 4h]
        mov edx, dword ptr [esp + 8h]
        push eax
        push edx
        add ecx, 0fh
        call RtsArchiveHashView::add_by_pointer_10002390
        ret 8h
    }
}
}
