#include "lap_time_class.h"
namespace nr2003::menus {
// Main 0048C910, 57 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_copy_recorded_grid_and_request_refresh_0048c910(void* , void*, std::uint32_t ) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        push esi
        mov esi, ecx
        push 00h
        push eax
        lea ecx, [esi + 01022h]
        call lap_class_provider_00543470
        mov edx, dword ptr [esi]
        mov ecx, esi
        mov byte ptr [esi + 02076h], 01h
        call dword ptr [edx + 020h]
        test al, al
        je lap_label_0048c945
        mov cl, byte ptr [lap_class_data_008c5f30]
        mov eax, dword ptr [esi]
        push ecx
        mov ecx, esi
        call dword ptr [eax + 030h]
    lap_label_0048c945:
        pop esi
        ret 04h
    }
}
// Main 0048C950, 575 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_build512_row_snapshot_and_optional_minimum_order_0048c950(void* , void*, std::uint32_t , std::uint32_t ) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -08h
        mov eax, 0101ch
        call lap_class_provider_006c5af0
        mov al, byte ptr [ebp + 0ch]
        push ebx
        mov ebx, ecx
        mov ecx, dword ptr [ebp + 08h]
        mov byte ptr [lap_class_data_008c5f30], al
        mov edx, 0200h
        push esi
        lea eax, [ecx + 010h]
        push edi
        mov ecx, edx
    lap_label_0048c97a:
        mov dword ptr [eax - 04h], edx
        mov dword ptr [eax], 00h
        mov dword ptr [eax + 04h], 00h
        add eax, 0ch
        dec ecx
        jne lap_label_0048c97a
        mov al, byte ptr [ebx + 02076h]
        test al, al
        je lap_label_0048cb52
        lea edx, [esp + 024h]
        lea esi, [ebx + 01022h]
        push edx
        push 00h
        mov ecx, esi
        mov dword ptr [esp + 01ch], esi
        call lap_class_provider_005443f0
        fstp qword ptr [esp + 018h]
        push 00h
        mov ecx, esi
        call lap_class_provider_005443c0
        add ebx, 021h
        mov edx, eax
        mov ecx, 03feh
        mov esi, ebx
        lea edi, [ebx + 08h]
        xor eax, eax
        mov dword ptr [ebx], 00h
        mov dword ptr [ebx + 04h], 0bff00000h
        test edx, edx
        mov dword ptr [esp + 010h], edx
        rep movsd
        jle lap_label_0048ca1a
        mov edi, ebx
    lap_label_0048c9ed:
        mov ecx, dword ptr [esp + 014h]
        lea esi, [eax + 01h]
        push esi
        push 00h
        call lap_class_unsigned28_bit_timestamp_difference_and_extended_x87_in_00543a40
        fcom qword ptr [edi]
        fnstsw ax
        test ah, 044h
        jnp lap_label_0048ca09
        fstp qword ptr [edi]
        jmp lap_label_0048ca0b
    lap_label_0048ca09:
        fstp st(0)
    lap_label_0048ca0b:
        mov ecx, dword ptr [esp + 010h]
        mov eax, esi
        add edi, 08h
        cmp eax, ecx
        jl lap_label_0048c9ed
        mov edx, ecx
    lap_label_0048ca1a:
        mov al, byte ptr [lap_class_data_008c5f30]
        test al, al
        je lap_label_0048cb5b
        xor eax, eax
        mov esi, 0d1eb851fh
        mov ecx, 041106249h
    lap_label_0048ca33:
        cmp dword ptr [ebx], 00h
        jne lap_label_0048ca4f
        cmp dword ptr [ebx + 04h], 0bff00000h
        jne lap_label_0048ca4f
        cmp eax, edx
        jge lap_label_0048ca4f
        mov dword ptr [esp + 8*eax + 028h], esi
        mov dword ptr [esp + 8*eax + 02ch], ecx
        jmp lap_label_0048ca5c
    lap_label_0048ca4f:
        mov edi, dword ptr [ebx]
        mov dword ptr [esp + 8*eax + 028h], edi
        mov edi, dword ptr [ebx + 04h]
        mov dword ptr [esp + 8*eax + 02ch], edi
    lap_label_0048ca5c:
        inc eax
        add ebx, 08h
        cmp eax, 0200h
        jl lap_label_0048ca33
        test edx, edx
        jle lap_label_0048cb0f
        mov eax, dword ptr [ebp + 08h]
        mov ebx, edx
        lea edi, [eax + 010h]
    lap_label_0048ca77:
        fld qword ptr [lap_class_data_006f0ee0]
        mov esi, 0200h
        xor ecx, ecx
    lap_label_0048ca84:
        mov eax, dword ptr [esp + 8*ecx + 028h]
        test eax, eax
        jne lap_label_0048ca96
        cmp dword ptr [esp + 8*ecx + 02ch], 0bff00000h
        je lap_label_0048cabc
    lap_label_0048ca96:
        fld qword ptr [esp + 8*ecx + 028h]
        fcomp qword ptr [lap_class_data_006f0ee0]
        fnstsw ax
        test ah, 041h
        jp lap_label_0048cabc
        fcom qword ptr [esp + 8*ecx + 028h]
        fnstsw ax
        and eax, 0100h
        jne lap_label_0048cabc
        fstp st(0)
        fld qword ptr [esp + 8*ecx + 028h]
        mov esi, ecx
    lap_label_0048cabc:
        inc ecx
        cmp ecx, 0200h
        jl lap_label_0048ca84
        fcom qword ptr [lap_class_data_006ea4b8]
        fnstsw ax
        test ah, 044h
        jnp lap_label_0048caf6
        fcom qword ptr [lap_class_data_006f0ee0]
        fnstsw ax
        test ah, 041h
        jp lap_label_0048caf6
        fstp qword ptr [edi]
        mov dword ptr [edi - 04h], esi
        mov dword ptr [esp + 8*esi + 028h], 00h
        mov dword ptr [esp + 8*esi + 02ch], 0bff00000h
        jmp lap_label_0048cb05
    lap_label_0048caf6:
        fstp st(0)
        mov dword ptr [edi], 00h
        mov dword ptr [edi + 04h], 0bff00000h
    lap_label_0048cb05:
        add edi, 0ch
        dec ebx
        jne lap_label_0048ca77
    lap_label_0048cb0f:
        mov esi, dword ptr [ebp + 08h]
    lap_label_0048cb12:
        mov ecx, dword ptr [esp + 018h]
        mov eax, dword ptr [esp + 01ch]
        cmp edx, 0200h
        mov dword ptr [esi], edx
        mov dword ptr [esi + 04h], ecx
        mov dword ptr [esi + 08h], eax
        jge lap_label_0048cb52
        lea ecx, [edx + 2*edx + 03h]
        lea eax, [esi + 4*ecx]
        mov ecx, 0200h
        sub ecx, edx
    lap_label_0048cb38:
        mov dword ptr [eax + 04h], 00h
        mov dword ptr [eax + 08h], 0bff00000h
        mov dword ptr [eax], 0200h
        add eax, 0ch
        dec ecx
        jne lap_label_0048cb38
    lap_label_0048cb52:
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 08h
    lap_label_0048cb5b:
        mov eax, dword ptr [esp + 010h]
        mov esi, dword ptr [ebp + 08h]
        xor edx, edx
        test eax, eax
        jle lap_label_0048cb89
        lea eax, [esi + 0ch]
        mov ecx, ebx
    lap_label_0048cb6d:
        mov edi, dword ptr [ecx]
        mov dword ptr [eax], edx
        mov dword ptr [eax + 04h], edi
        mov edi, dword ptr [ecx + 04h]
        mov dword ptr [eax + 08h], edi
        mov edi, dword ptr [esp + 010h]
        inc edx
        add ecx, 08h
        add eax, 0ch
        cmp edx, edi
        jl lap_label_0048cb6d
    lap_label_0048cb89:
        mov edx, dword ptr [esp + 010h]
        jmp lap_label_0048cb12
    }
}
// Main 0048CD40, 55 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_build_then_update_through_current_virtual_table_0048cd40(void* , void*, std::uint32_t ) {
    __asm {
        mov eax, 0180ch
        call lap_class_provider_006c5af0
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esp + 01814h]
        lea edx, [esp + 04h]
        mov eax, dword ptr [esi]
        push ecx
        push edx
        mov ecx, esi
        call dword ptr [eax + 028h]
        mov eax, dword ptr [esi]
        lea ecx, [esp + 04h]
        push ecx
        mov ecx, esi
        call dword ptr [eax + 02ch]
        pop esi
        add esp, 0180ch
        ret 04h
    }
}
// Main 0048C350, 183 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_aggregate_initialize_five_children_0048c350(void* , void*, std::uint32_t ) {
    __asm {
        push ebx
        push ebp
        mov ebx, dword ptr [esp + 0ch]
        push esi
        push edi
        mov edi, ecx
        push ebx
        mov ebp, 01h
        mov eax, dword ptr [edi + 039h]
        lea esi, [edi + 039h]
        mov ecx, esi
        call dword ptr [eax]
        test eax, eax
        je lap_label_0048c377
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 010h]
        jmp lap_label_0048c379
    lap_label_0048c377:
        xor ebp, ebp
    lap_label_0048c379:
        mov eax, dword ptr [edi + 020d1h]
        lea esi, [edi + 020d1h]
        push ebx
        mov ecx, esi
        call dword ptr [eax]
        test eax, eax
        je lap_label_0048c397
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 010h]
        jmp lap_label_0048c399
    lap_label_0048c397:
        xor ebp, ebp
    lap_label_0048c399:
        mov eax, dword ptr [edi + 04169h]
        lea esi, [edi + 04169h]
        push ebx
        mov ecx, esi
        call dword ptr [eax]
        test eax, eax
        je lap_label_0048c3b7
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 010h]
        jmp lap_label_0048c3b9
    lap_label_0048c3b7:
        xor ebp, ebp
    lap_label_0048c3b9:
        mov eax, dword ptr [edi + 06201h]
        lea esi, [edi + 06201h]
        push ebx
        mov ecx, esi
        call dword ptr [eax]
        test eax, eax
        je lap_label_0048c3d7
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 010h]
        jmp lap_label_0048c3d9
    lap_label_0048c3d7:
        xor ebp, ebp
    lap_label_0048c3d9:
        mov eax, dword ptr [edi + 08299h]
        lea esi, [edi + 08299h]
        push ebx
        mov ecx, esi
        call dword ptr [eax]
        test eax, eax
        je lap_label_0048c3fe
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 010h]
        pop edi
        mov eax, ebp
        pop esi
        pop ebp
        pop ebx
        ret 04h
    lap_label_0048c3fe:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        ret 04h
    }
}
// Main 0048C410, 84 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_aggregate_reset_then_detach_five_children_0048c410(void* , void*) {
    __asm {
        push esi
        mov esi, ecx
    lap_label_0048c413:
        mov eax, dword ptr [esi]
        mov ecx, esi
        call dword ptr [eax + 08h]
        test al, al
        jne lap_label_0048c413
        mov edx, dword ptr [esi + 039h]
        lea ecx, [esi + 039h]
        call dword ptr [edx + 04h]
        mov eax, dword ptr [esi + 020d1h]
        lea ecx, [esi + 020d1h]
        call dword ptr [eax + 04h]
        mov edx, dword ptr [esi + 04169h]
        lea ecx, [esi + 04169h]
        call dword ptr [edx + 04h]
        mov eax, dword ptr [esi + 06201h]
        lea ecx, [esi + 06201h]
        call dword ptr [eax + 04h]
        mov edx, dword ptr [esi + 08299h]
        lea ecx, [esi + 08299h]
        pop esi
        jmp dword ptr [edx + 04h]
    }
}
// Main 0048C470, 190 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_bind_aggregate_children_by_session_type_0048c470(void* , void*, std::uint32_t ) {
    __asm {
        push ecx
        mov edx, dword ptr [esp + 08h]
        or eax, -01h
        push ebx
        push ebp
        mov dword ptr [ecx + 0a351h], eax
        mov dword ptr [ecx + 0a355h], eax
        mov eax, dword ptr [edx + 067h]
        push esi
        xor esi, esi
        push edi
        xor ebx, ebx
        mov dword ptr [esp + 018h], eax
        mov dword ptr [ecx + 0a359h], esi
        mov dword ptr [esp + 010h], esi
        xor ebp, ebp
        lea eax, [ecx + 0a331h]
        lea edi, [edx + 06bh]
    lap_label_0048c4a8:
        cmp esi, dword ptr [esp + 018h]
        jge lap_label_0048c4b3
        movsx edx, word ptr [edi]
        jmp lap_label_0048c4b5
    lap_label_0048c4b3:
        xor edx, edx
    lap_label_0048c4b5:
        add edx, -02h
        cmp edx, 05h
        ja lap_label_0048c514
        jmp dword ptr [4*edx + lap_class_data_0048c530]
        mov edx, dword ptr [esp + 010h]
        inc edx
        mov dword ptr [esp + 010h], edx
        dec edx
        jne lap_label_0048c514
        lea edx, [ecx + 06201h]
        mov dword ptr [eax], edx
        jmp lap_label_0048c51a
        inc ebp
        mov edx, ebp
        dec edx
        jne lap_label_0048c514
        lea edx, [ecx + 08299h]
        mov dword ptr [eax], edx
        jmp lap_label_0048c51a
        inc ebx
        mov edx, ebx
        dec edx
        jne lap_label_0048c514
        lea edx, [ecx + 039h]
        mov dword ptr [eax], edx
        jmp lap_label_0048c51a
        inc ebx
        mov edx, ebx
        dec edx
        je lap_label_0048c50a
        dec edx
        jne lap_label_0048c514
        lea edx, [ecx + 04169h]
        mov dword ptr [eax], edx
        jmp lap_label_0048c51a
    lap_label_0048c50a:
        lea edx, [ecx + 020d1h]
        mov dword ptr [eax], edx
        jmp lap_label_0048c51a
    lap_label_0048c514:
        mov dword ptr [eax], 00h
    lap_label_0048c51a:
        inc esi
        add edi, 08h
        add eax, 04h
        cmp esi, 08h
        jl lap_label_0048c4a8
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 04h
    }
}
// Main 0048C550, 13 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_publish_pending_session_index_0048c550(void* , void*, std::uint32_t ) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        mov dword ptr [ecx + 0a351h], eax
        ret 04h
    }
}
// Main 0048C560, 204 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_switch_active_session_and_show_current_child_0048c560(void* , void*, std::uint32_t , std::uint32_t ) {
    __asm {
        push ebx
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esp + 010h]
        mov eax, dword ptr [esi + 0a355h]
        cmp edi, eax
        jle lap_label_0048c5c1
        inc eax
        cmp eax, edi
        jg lap_label_0048c59b
        mov ebx, edi
        push ebp
        sub ebx, eax
        lea ebp, [esi + 4*eax + 0a331h]
        inc ebx
    lap_label_0048c585:
        mov eax, dword ptr [ebp]
        test eax, eax
        je lap_label_0048c594
        mov edx, dword ptr [esi]
        push eax
        mov ecx, esi
        call dword ptr [edx + 04h]
    lap_label_0048c594:
        add ebp, 04h
        dec ebx
        jne lap_label_0048c585
        pop ebp
    lap_label_0048c59b:
        mov eax, dword ptr [esp + 014h]
        mov dword ptr [esi + 0a355h], edi
        mov dword ptr [esi + 0a359h], eax
        mov eax, dword ptr [esi + 0a351h]
        test eax, eax
        jge lap_label_0048c626
        mov dword ptr [esi + 0a351h], edi
        pop edi
        pop esi
        pop ebx
        ret 08h
    lap_label_0048c5c1:
        mov ebx, dword ptr [esi + 0a351h]
        cmp edi, ebx
        jl lap_label_0048c5df
        jne lap_label_0048c626
        mov ecx, dword ptr [esp + 014h]
        mov eax, dword ptr [esi + 0a359h]
        cmp ecx, eax
        je lap_label_0048c626
        cmp ebx, edi
        jl lap_label_0048c5ef
    lap_label_0048c5df:
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 08h]
        test al, al
        je lap_label_0048c5ef
        dec ebx
        cmp ebx, edi
        jge lap_label_0048c5df
    lap_label_0048c5ef:
        mov eax, dword ptr [esp + 014h]
        mov dword ptr [esi + 0a351h], edi
        mov dword ptr [esi + 0a355h], edi
        mov dword ptr [esi + 0a359h], eax
        mov edi, dword ptr [esi + 4*edi + 0a331h]
        test edi, edi
        je lap_label_0048c618
        mov edx, dword ptr [esi]
        push edi
        mov ecx, esi
        call dword ptr [edx + 04h]
    lap_label_0048c618:
        mov ecx, dword ptr [esi + 0a351h]
        mov eax, dword ptr [esi]
        push ecx
        mov ecx, esi
        call dword ptr [eax + 03ch]
    lap_label_0048c626:
        pop edi
        pop esi
        pop ebx
        ret 08h
    }
}
// Main 0048C630, 19 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_unpack_switch_event_0048c630(void* , void*, std::uint32_t ) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        mov edx, dword ptr [eax + 04h]
        mov eax, dword ptr [eax]
        push edx
        push eax
        call lap_class_switch_active_session_and_show_current_child_0048c560
        ret 04h
    }
}
// Main 0048C650, 76 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_select_session_and_deliver_recorded_grid_update_0048c650(void* , void*, std::uint32_t , std::uint32_t , std::uint32_t ) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0ch]
        push edi
        mov edi, ecx
        test esi, esi
        jl lap_label_0048c697
        cmp esi, 08h
        jge lap_label_0048c697
        mov eax, dword ptr [edi + 0a355h]
        mov ecx, dword ptr [esp + 014h]
        cmp esi, eax
        jg lap_label_0048c679
        jne lap_label_0048c682
        cmp ecx, dword ptr [edi + 0a359h]
        je lap_label_0048c682
    lap_label_0048c679:
        push ecx
        push esi
        mov ecx, edi
        call lap_class_switch_active_session_and_show_current_child_0048c560
    lap_label_0048c682:
        mov ecx, dword ptr [edi + 4*esi + 0a331h]
        test ecx, ecx
        je lap_label_0048c697
        mov edx, dword ptr [esp + 0ch]
        mov eax, dword ptr [ecx]
        push edx
        call dword ptr [eax + 024h]
    lap_label_0048c697:
        pop edi
        pop esi
        ret 0ch
    }
}
// Main 0048C6A0, 44 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_deliver_sort_mode_refresh_to_matching_child_0048c6a0(void* , void*, std::uint32_t ) {
    __asm {
        mov eax, dword ptr [ecx + 0a351h]
        test eax, eax
        jl lap_label_0048c6c9
        cmp eax, 08h
        jge lap_label_0048c6c9
        mov eax, dword ptr [ecx + 4*eax + 0a331h]
        test eax, eax
        je lap_label_0048c6c9
        mov ecx, dword ptr [esp + 04h]
        mov edx, dword ptr [eax]
        mov dword ptr [esp + 04h], ecx
        mov ecx, eax
        jmp dword ptr [edx + 030h]
    lap_label_0048c6c9:
        ret 04h
    }
}
// Main 0048C6D0, 46 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_publish_current_session_metadata_0048c6d0(void* , void*, std::uint32_t , std::uint32_t , std::uint32_t ) {
    __asm {
        mov eax, dword ptr [esp + 08h]
        mov eax, dword ptr [ecx + 4*eax + 0a331h]
        test eax, eax
        je lap_label_0048c6fb
        push esi
        mov esi, dword ptr [esp + 08h]
        push edi
        lea edi, [eax + 02077h]
        mov ecx, 08h
        mov byte ptr [eax + 02097h], 01h
        rep movsd
        pop edi
        pop esi
    lap_label_0048c6fb:
        ret 0ch
    }
}
}
