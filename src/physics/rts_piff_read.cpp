#include "rts_piff_read.h"
#include "rts_archive_manager.h"
#include "rts_directory_operation.h"
#include "../menus/rts_streaming_source.h"

#pragma runtime_checks("", off)
namespace nr::physics {
using nr2003::menus::seek_stream_file_10006900;

// rts.dll 1000D4C0, 100 bytes. Keep the pending position word and fresh output reads across each scalar read.
__declspec(naked) std::uint32_t __cdecl rts_piff_peek_1000d4c0(std::uint32_t*, std::uint32_t*, std::int32_t*, void*) {
    __asm {
        push ebx
        push esi
        mov esi, dword ptr [esp + 018h]
        push edi
        push esi
        xor ebx, ebx
        call rts_archive_file_position_100060d0
        mov edi, eax
        mov eax, dword ptr [esp + 014h]
        push eax
        push esi
        call rts_archive_read_uint32_100067e0
        add esp, 0ch
        cmp eax, 01h
        jne L_1000d51e
        mov ecx, dword ptr [esp + 014h]
        push ecx
        push esi
        call rts_archive_read_uint32_100067e0
        add esp, 08h
        cmp eax, 01h
        jne L_1000d51e
        mov edx, dword ptr [esp + 018h]
        push edx
        push esi
        call rts_file_read_int32_10006780
        add esp, 08h
        cmp eax, 01h
        jne L_1000d51e
        push edi
        push esi
        call seek_stream_file_10006900
        add esp, 08h
        cmp eax, 01h
        mov eax, 01h
        je L_1000d520
    L_1000d51e:
        mov eax, ebx
    L_1000d520:
        pop edi
        pop esi
        pop ebx
        ret
    }
}

// rts.dll 1000D530, 75 bytes. The file is captured; later output-pointer words remain fresh.
__declspec(naked) std::uint32_t __cdecl rts_piff_header_1000d530(std::uint32_t*, std::uint32_t*, std::int32_t*, void*) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        push esi
        mov esi, dword ptr [esp + 014h]
        push edi
        push eax
        push esi
        xor edi, edi
        call rts_archive_read_uint32_100067e0
        add esp, 08h
        cmp eax, 01h
        jne L_1000d576
        mov ecx, dword ptr [esp + 010h]
        push ecx
        push esi
        call rts_archive_read_uint32_100067e0
        add esp, 08h
        cmp eax, 01h
        jne L_1000d576
        mov edx, dword ptr [esp + 014h]
        push edx
        push esi
        call rts_file_read_int32_10006780
        add esp, 08h
        cmp eax, 01h
        mov eax, 01h
        je L_1000d578
    L_1000d576:
        mov eax, edi
    L_1000d578:
        pop edi
        pop esi
        ret
    }
}

// rts.dll 1000D630, 282 bytes. Retain the native public count/remaining words and callback-visible local header words.
__declspec(naked) std::uint32_t __cdecl rts_piff_parse_1000d630(void*, RtsPiffParseEntry*, std::int32_t, void*) {
    __asm {
        sub esp, 010h
        lea eax, [esp + 020h]
        lea ecx, [esp + 08h]
        lea edx, [esp + 0ch]
        push ebx
        push ebp
        push esi
        push edi
        mov edi, dword ptr [esp + 030h]
        xor esi, esi
        push edi
        push eax
        push ecx
        push edx
        call rts_piff_header_1000d530
        add esp, 010h
        test eax, eax
        je L_1000d736
        mov ebp, dword ptr [esp + 02ch]
        mov esi, 01h
    L_1000d666:
        mov eax, dword ptr [esp + 030h]
        test eax, eax
        jle L_1000d736
        lea eax, [esp + 02ch]
        push edi
        lea ecx, [esp + 014h]
        push eax
        lea edx, [esp + 01ch]
        push ecx
        push edx
        xor ebx, ebx
        call rts_piff_peek_1000d4c0
        add esp, 010h
        test eax, eax
        je L_1000d740
        mov ecx, dword ptr [esp + 030h]
        push edi
        sub ecx, 0ch
        mov dword ptr [esp + 034h], ecx
        call rts_archive_file_position_100060d0
        mov ecx, dword ptr [esp + 034h]
        mov esi, eax
        mov eax, dword ptr [esp + 030h]
        add esp, 04h
        add esi, 0ch
        cmp eax, ecx
        jg L_1000d740
        mov ecx, dword ptr [esp + 028h]
        mov edx, dword ptr [esp + 010h]
        push edi
        push ebp
        push ecx
        mov ecx, dword ptr [esp + 030h]
        push eax
        mov eax, dword ptr [esp + 024h]
        push edx
        push eax
        push ecx
        call rts_piff_dispatch_1000d750
        add esp, 01ch
        test eax, eax
        je L_1000d740
        push edi
        call rts_archive_file_position_100060d0
        mov ecx, dword ptr [esp + 030h]
        sub eax, esi
        add esp, 04h
        cmp eax, ecx
        jne L_1000d740
        mov eax, ecx
        mov esi, 01h
        and eax, 03h
        je L_1000d724
        mov edx, 04h
        sub edx, eax
        push edx
        push edi
        call rts_file_seek_current_10006800
        add esp, 08h
        test eax, eax
        jne L_1000d716
        xor esi, esi
    L_1000d716:
        mov eax, dword ptr [esp + 02ch]
        lea ecx, [eax + 03h]
        and ecx, -04h
        mov dword ptr [esp + 02ch], ecx
    L_1000d724:
        mov edx, dword ptr [esp + 030h]
        sub edx, ecx
        test esi, esi
        mov dword ptr [esp + 030h], edx
        jne L_1000d666
    L_1000d736:
        mov eax, esi
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 010h
        ret
    L_1000d740:
        pop edi
        pop esi
        mov eax, ebx
        pop ebp
        pop ebx
        add esp, 010h
        ret
    }
}

// rts.dll 1000D750, 162 bytes. Keep both ordered searches, raw callback results, recursion, and skip fallback.
__declspec(naked) std::uint32_t __cdecl rts_piff_dispatch_1000d750(void*, std::uint32_t, std::uint32_t, std::int32_t, RtsPiffParseEntry*, std::int32_t, void*) {
    __asm {
        mov edx, dword ptr [esp + 018h]
        mov ecx, dword ptr [esp + 014h]
        xor eax, eax
        push esi
        mov esi, dword ptr [esp + 0ch]
        test edx, edx
        jle L_1000d76d
    L_1000d763:
        cmp dword ptr [ecx + 8*eax], esi
        je L_1000d780
        inc eax
        cmp eax, edx
        jl L_1000d763
    L_1000d76d:
        xor eax, eax
        test edx, edx
        jle L_1000d7de
    L_1000d773:
        cmp dword ptr [ecx + 8*eax], 00h
        je L_1000d7a4
        inc eax
        cmp eax, edx
        jl L_1000d773
        jmp L_1000d7de
    L_1000d780:
        mov eax, dword ptr [ecx + 8*eax + 04h]
        test eax, eax
        je L_1000d7c8
        mov ecx, dword ptr [esp + 020h]
        mov edx, dword ptr [esp + 014h]
        push ecx
        mov ecx, dword ptr [esp + 014h]
        push edx
        mov edx, dword ptr [esp + 010h]
        push ecx
        push esi
        push edx
        call eax
        add esp, 014h
        pop esi
        ret
    L_1000d7a4:
        mov eax, dword ptr [ecx + 8*eax + 04h]
        test eax, eax
        je L_1000d7c8
        mov edx, dword ptr [esp + 020h]
        mov ecx, dword ptr [esp + 014h]
        push edx
        mov edx, dword ptr [esp + 014h]
        push ecx
        mov ecx, dword ptr [esp + 010h]
        push edx
        push esi
        push ecx
        call eax
        add esp, 014h
        pop esi
        ret
    L_1000d7c8:
        mov eax, dword ptr [esp + 020h]
        push eax
        push edx
        push ecx
        mov ecx, dword ptr [esp + 014h]
        push ecx
        call rts_piff_parse_1000d630
        add esp, 010h
        pop esi
        ret
    L_1000d7de:
        mov edx, dword ptr [esp + 014h]
        mov eax, dword ptr [esp + 020h]
        push edx
        push eax
        call rts_file_seek_current_10006800
        add esp, 08h
        pop esi
        ret
    }
}

}
#pragma runtime_checks("", restore)
