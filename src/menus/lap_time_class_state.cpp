#include "lap_time_class.h"
namespace nr2003::menus {
std::uint32_t __fastcall lap_class_detach_looked_up_controls_0048c900(void* receiver, void*) {
    auto* state = static_cast<std::uint8_t*>(receiver);
    *reinterpret_cast<volatile std::uint32_t*>(state + 0x15) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(state + 0x11) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(state + 0xd) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(state + 0x4) = 0;
    return 0;
}
// Main 004E2370, 1 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_original_empty_virtual_hook_004e2370(void* , void*) {
    __asm {
        _emit 0xc3
    }
}
// Main 004E2F70, 92 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_show_heading_and_group_publish_visibility_004e2f70(void* , void*) {
    __asm {
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esi + 04h]
        test edi, edi
        je lap_label_004e2fa4
        mov eax, dword ptr [esi + 08h]
        test eax, eax
        jge lap_label_004e2f8b
        mov eax, dword ptr [edi]
        mov ecx, edi
        call dword ptr [eax + 04ch]
        jmp lap_label_004e2fa4
    lap_label_004e2f8b:
        mov ecx, dword ptr [edi + 01aeh]
        mov ecx, dword ptr [ecx]
        test ecx, ecx
        je lap_label_004e2f9d
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 070h]
    lap_label_004e2f9d:
        mov eax, dword ptr [edi]
        mov ecx, edi
        call dword ptr [eax + 050h]
    lap_label_004e2fa4:
        mov ecx, dword ptr [esi + 011h]
        test ecx, ecx
        je lap_label_004e2fb0
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 050h]
    lap_label_004e2fb0:
        mov al, byte ptr [esi + 0ch]
        test al, al
        jne lap_label_004e2fc5
        mov al, 01h
        pop edi
        mov byte ptr [esi + 01021h], al
        mov byte ptr [esi + 0ch], al
        pop esi
        _emit 0xc3
    lap_label_004e2fc5:
        mov byte ptr [esi + 0ch], 01h
        pop edi
        pop esi
        _emit 0xc3
    }
}
// Main 004E23F0, 76 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_set_heading_resource_and_update_visible_heading_004e23f0(void* , void*, std::uint32_t ) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        push esi
        push edi
        mov edi, ecx
        mov edx, dword ptr [edi]
        mov dword ptr [edi + 08h], eax
        call dword ptr [edx + 020h]
        test al, al
        je lap_label_004e2437
        mov esi, dword ptr [edi + 04h]
        test esi, esi
        je lap_label_004e2437
        mov edi, dword ptr [edi + 08h]
        test edi, edi
        jge lap_label_004e241e
        mov eax, dword ptr [esi]
        mov ecx, esi
        call dword ptr [eax + 04ch]
        pop edi
        pop esi
        ret 04h
    lap_label_004e241e:
        mov ecx, dword ptr [esi + 01aeh]
        mov ecx, dword ptr [ecx]
        test ecx, ecx
        je lap_label_004e2430
        mov edx, dword ptr [ecx]
        push edi
        call dword ptr [edx + 070h]
    lap_label_004e2430:
        mov eax, dword ptr [esi]
        mov ecx, esi
        call dword ptr [eax + 050h]
    lap_label_004e2437:
        pop edi
        pop esi
        ret 04h
    }
}
// Main 004E2440, 4 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_read_visibility_byte_intoal_004e2440(void* , void*) {
    __asm {
        mov al, byte ptr [ecx + 0ch]
        _emit 0xc3
    }
}
// Main 004E2310, 26 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_base_constructor_004e2310(void* , void*, std::uint32_t ) {
    __asm {
        mov edx, dword ptr [esp + 04h]
        mov eax, ecx
        xor ecx, ecx
        mov dword ptr [eax + 04h], ecx
        mov dword ptr [eax + 08h], edx
        mov byte ptr [eax + 0ch], cl
        mov dword ptr [eax], offset lap_class_data_006f34cc
        ret 04h
    }
}
// Main 004E2D40, 502 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_aggregate_constructor_with_five_embedded_lap_time_objec_004e2d40(void* , void*) {
    __asm {
        push ebx
        push ebp
        mov ebp, ecx
        push esi
        push edi
        xor ebx, ebx
        lea edi, [ebp + 011h]
        mov ecx, 0ah
        xor eax, eax
        mov dword ptr [ebp + 04h], 049a3h
        mov dword ptr [ebp + 08h], ebx
        mov dword ptr [ebp + 0ch], ebx
        mov byte ptr [ebp + 010h], bl
        mov dword ptr [ebp], offset lap_class_data_006f34f0
        rep stosd
        lea ecx, [ebp + 0105bh]
        push 0200h
        push 01h
        mov dword ptr [ebp + 03dh], ebx
        lea eax, [ecx + 0854h]
        lea edx, [ecx + 0844h]
        push eax
        lea eax, [ecx + 044h]
        push edx
        push eax
        mov dword ptr [ebp + 041h], 049aah
        mov byte ptr [ebp + 045h], bl
        mov dword ptr [ebp + 039h], offset lap_class_data_006f34cc
        call lap_class_provider_005433c0
        lea esi, [ebp + 05ah]
        mov dword ptr [ebp + 039h], offset lap_class_data_006f364c
        mov byte ptr [ebp + 020afh], bl
        mov ecx, 03feh
        lea edi, [esi + 08h]
        mov dword ptr [esi], ebx
        mov dword ptr [esi + 04h], 0bff00000h
        push 0200h
        rep movsd
        lea esi, [ebp + 020d1h]
        push 01h
        mov byte ptr [ebp + 020d0h], bl
        lea ecx, [esi + 01022h]
        mov dword ptr [esi + 04h], ebx
        mov dword ptr [esi + 08h], 049a6h
        mov byte ptr [esi + 0ch], bl
        lea edx, [ecx + 0854h]
        lea eax, [ecx + 0844h]
        push edx
        lea edx, [ecx + 044h]
        push eax
        push edx
        mov dword ptr [esi], offset lap_class_data_006f34cc
        call lap_class_provider_005433c0
        mov ecx, esi
        mov dword ptr [esi], offset lap_class_data_006f364c
        mov byte ptr [esi + 02076h], bl
        call lap_class_replicate512_negative_one_double_sentinels_004e3010
        mov byte ptr [esi + 02097h], bl
        lea esi, [ebp + 04169h]
        push 0200h
        push 01h
        lea ecx, [esi + 01022h]
        mov dword ptr [esi + 04h], ebx
        mov dword ptr [esi + 08h], 049a8h
        mov byte ptr [esi + 0ch], bl
        lea eax, [ecx + 0854h]
        lea edx, [ecx + 0844h]
        push eax
        lea eax, [ecx + 044h]
        push edx
        push eax
        mov dword ptr [esi], offset lap_class_data_006f34cc
        call lap_class_provider_005433c0
        mov ecx, esi
        mov dword ptr [esi], offset lap_class_data_006f364c
        mov byte ptr [esi + 02076h], bl
        call lap_class_replicate512_negative_one_double_sentinels_004e3010
        mov byte ptr [esi + 02097h], bl
        lea esi, [ebp + 06201h]
        mov dword ptr [esi + 04h], ebx
        mov dword ptr [esi + 08h], 049a7h
        lea ecx, [esi + 01022h]
        push 0200h
        push 01h
        mov byte ptr [esi + 0ch], bl
        lea edx, [ecx + 0854h]
        lea eax, [ecx + 0844h]
        push edx
        lea edx, [ecx + 044h]
        push eax
        push edx
        mov dword ptr [esi], offset lap_class_data_006f34cc
        call lap_class_provider_005433c0
        mov ecx, esi
        mov dword ptr [esi], offset lap_class_data_006f364c
        mov byte ptr [esi + 02076h], bl
        call lap_class_replicate512_negative_one_double_sentinels_004e3010
        mov byte ptr [esi + 02097h], bl
        lea esi, [ebp + 08299h]
        push 049a9h
        mov ecx, esi
        call lap_class_base_constructor_004e2310
        lea ecx, [esi + 01022h]
        call lap_class_embedded_recorded_grid_constructor_adapter_004e32d0
        mov ecx, esi
        mov dword ptr [esi], offset lap_class_data_006f364c
        mov byte ptr [esi + 02076h], bl
        call lap_class_replicate512_negative_one_double_sentinels_004e3010
        mov byte ptr [esi + 02097h], bl
        lea edi, [ebp + 0a331h]
        mov ecx, 08h
        xor eax, eax
        mov dword ptr [ebp], offset lap_class_data_006f35f8
        mov byte ptr [lap_class_data_008c5f30], bl
        rep stosd
        or eax, -01h
        pop edi
        mov dword ptr [ebp + 0a351h], eax
        mov dword ptr [ebp + 0a355h], eax
        mov eax, ebp
        pop esi
        pop ebp
        pop ebx
        _emit 0xc3
    }
}
// Main 004E3010, 31 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_replicate512_negative_one_double_sentinels_004e3010(void* , void*) {
    __asm {
        push esi
        lea esi, [ecx + 021h]
        push edi
        mov ecx, 03feh
        lea edi, [esi + 08h]
        mov dword ptr [esi], 00h
        mov dword ptr [esi + 04h], 0bff00000h
        rep movsd
        pop edi
        pop esi
        _emit 0xc3
    }
}
// Main 004E32D0, 39 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_embedded_recorded_grid_constructor_adapter_004e32d0(void* , void*) {
    __asm {
        push esi
        mov esi, ecx
        push 0200h
        push 01h
        lea eax, [esi + 0854h]
        lea ecx, [esi + 0844h]
        push eax
        lea edx, [esi + 044h]
        push ecx
        push edx
        mov ecx, esi
        call lap_class_provider_005433c0
        mov eax, esi
        pop esi
        _emit 0xc3
    }
}
std::uint32_t __fastcall lap_class_aggregate_child_count_004e2480(void* receiver, void*) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 8);
}
// Main 004E2490, 37 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_append_nonnull_child_within_ten_cell_bound_004e2490(void* , void*, std::uint32_t ) {
    __asm {
        mov eax, dword ptr [ecx + 08h]
        cmp eax, 0ah
        jge lap_label_004e24b0
        mov edx, dword ptr [esp + 04h]
        test edx, edx
        je lap_label_004e24b0
        mov dword ptr [ecx + 4*eax + 011h], edx
        mov eax, dword ptr [ecx + 08h]
        inc eax
        mov dword ptr [ecx + 08h], eax
        mov al, 01h
        ret 04h
    lap_label_004e24b0:
        xor al, al
        ret 04h
    }
}
// Main 004E24C0, 59 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_navigate_active_child_004e24c0(void* , void*) {
    __asm {
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 08h]
        test eax, eax
        jne lap_label_004e24ce
        xor al, al
        pop esi
        _emit 0xc3
    lap_label_004e24ce:
        mov ecx, dword ptr [esi + 0ch]
        dec eax
        cmp ecx, eax
        jne lap_label_004e24e8
        test ecx, ecx
        mov ecx, esi
        je lap_label_004e24e3
        mov eax, dword ptr [esi]
        call dword ptr [eax + 034h]
        jmp lap_label_004e24e8
    lap_label_004e24e3:
        mov edx, dword ptr [esi]
        call dword ptr [edx + 028h]
    lap_label_004e24e8:
        mov eax, dword ptr [esi + 08h]
        dec eax
        mov dword ptr [esi + 08h], eax
        mov dword ptr [esi + 4*eax + 011h], 00h
        mov al, 01h
        pop esi
        _emit 0xc3
    }
}
std::uint32_t __fastcall lap_class_read_active_index_004e2500(void* receiver, void*) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(receiver) + 4);
}
// Main 004E2510, 19 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_can_select_next_004e2510(void* , void*) {
    __asm {
        mov eax, dword ptr [ecx + 08h]
        push esi
        mov esi, dword ptr [ecx + 0ch]
        dec eax
        xor edx, edx
        cmp esi, eax
        setl dl
        mov al, dl
        pop esi
        _emit 0xc3
    }
}
// Main 004E2530, 11 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_can_select_previous_004e2530(void* , void*) {
    __asm {
        mov edx, dword ptr [ecx + 0ch]
        xor eax, eax
        test edx, edx
        setg al
        _emit 0xc3
    }
}
// Main 004E2540, 117 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_initialize_generic_children_and_detach_prior_initialize_004e2540(void* , void*, std::uint32_t ) {
    __asm {
        push ecx
        push ebx
        push ebp
        mov ebp, dword ptr [ecx + 08h]
        push esi
        xor esi, esi
        push edi
        test ebp, ebp
        mov dword ptr [esp + 010h], ecx
        mov eax, 01h
        jle lap_label_004e25ad
        lea ebx, [ecx + 011h]
    lap_label_004e255a:
        mov edi, dword ptr [ebx]
        test edi, edi
        je lap_label_004e2576
        mov ecx, dword ptr [esp + 018h]
        mov eax, dword ptr [edi]
        push ecx
        mov ecx, edi
        call dword ptr [eax]
        test eax, eax
        je lap_label_004e258b
        mov edx, dword ptr [edi]
        mov ecx, edi
        call dword ptr [edx + 010h]
    lap_label_004e2576:
        inc esi
        add ebx, 04h
        cmp esi, ebp
        jl lap_label_004e255a
        pop edi
        pop esi
        pop ebp
        mov eax, 01h
        pop ebx
        pop ecx
        ret 04h
    lap_label_004e258b:
        xor ebx, ebx
        test esi, esi
        jl lap_label_004e25ab
        mov eax, dword ptr [esp + 010h]
        lea edi, [eax + 4*esi + 011h]
        inc esi
    lap_label_004e259a:
        mov ecx, dword ptr [edi]
        test ecx, ecx
        je lap_label_004e25a5
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04h]
    lap_label_004e25a5:
        sub edi, 04h
        dec esi
        jne lap_label_004e259a
    lap_label_004e25ab:
        mov eax, ebx
    lap_label_004e25ad:
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 04h
    }
}
// Main 004E25C0, 34 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_detach_all_children_004e25c0(void* , void*) {
    __asm {
        mov eax, dword ptr [ecx + 08h]
        test eax, eax
        jle lap_label_004e25e1
        push esi
        push edi
        lea esi, [ecx + 011h]
        mov edi, eax
    lap_label_004e25ce:
        mov ecx, dword ptr [esi]
        test ecx, ecx
        je lap_label_004e25d9
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04h]
    lap_label_004e25d9:
        add esi, 04h
        dec edi
        jne lap_label_004e25ce
        pop edi
        pop esi
    lap_label_004e25e1:
        _emit 0xc3
    }
}
// Main 004E25F0, 34 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_reset_all_children_004e25f0(void* , void*) {
    __asm {
        mov eax, dword ptr [ecx + 08h]
        test eax, eax
        jle lap_label_004e2611
        push esi
        push edi
        lea esi, [ecx + 011h]
        mov edi, eax
    lap_label_004e25fe:
        mov ecx, dword ptr [esi]
        test ecx, ecx
        je lap_label_004e2609
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 08h]
    lap_label_004e2609:
        add esi, 04h
        dec edi
        jne lap_label_004e25fe
        pop edi
        pop esi
    lap_label_004e2611:
        _emit 0xc3
    }
}
// Main 004E2620, 33 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_tail_show_current_child_004e2620(void* , void*) {
    __asm {
        mov eax, ecx
        mov ecx, dword ptr [eax + 08h]
        test ecx, ecx
        jle lap_label_004e2640
        mov ecx, dword ptr [eax + 0ch]
        mov ecx, dword ptr [eax + 4*ecx + 011h]
        test ecx, ecx
        je lap_label_004e2640
        mov dl, byte ptr [eax + 010h]
        test dl, dl
        jne lap_label_004e2640
        mov edx, dword ptr [ecx]
        jmp dword ptr [edx + 014h]
    lap_label_004e2640:
        _emit 0xc3
    }
}
// Main 004E2650, 24 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_tail_hide_current_child_004e2650(void* , void*) {
    __asm {
        mov eax, dword ptr [ecx + 08h]
        test eax, eax
        jle lap_label_004e2667
        mov eax, dword ptr [ecx + 0ch]
        mov ecx, dword ptr [ecx + 4*eax + 011h]
        test ecx, ecx
        je lap_label_004e2667
        mov edx, dword ptr [ecx]
        jmp dword ptr [edx + 010h]
    lap_label_004e2667:
        _emit 0xc3
    }
}
// Main 004E2670, 50 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_test_active_child_visibility_004e2670(void* , void*) {
    __asm {
        push ebx
        mov ebx, dword ptr [ecx + 08h]
        push esi
        xor esi, esi
        test ebx, ebx
        push edi
        jle lap_label_004e2696
        lea edi, [ecx + 011h]
    lap_label_004e267f:
        mov ecx, dword ptr [edi]
        test ecx, ecx
        je lap_label_004e268e
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 020h]
        test al, al
        jne lap_label_004e269c
    lap_label_004e268e:
        inc esi
        add edi, 04h
        cmp esi, ebx
        jl lap_label_004e267f
    lap_label_004e2696:
        pop edi
        pop esi
        xor al, al
        pop ebx
        _emit 0xc3
    lap_label_004e269c:
        pop edi
        pop esi
        mov al, 01h
        pop ebx
        _emit 0xc3
    }
}
// Main 004E26C0, 57 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_navigate_previous_child_with_hide_show_callbacks_004e26c0(void* , void*) {
    __asm {
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 0ch]
        test eax, eax
        jle lap_label_004e26f7
        mov eax, dword ptr [esi]
        push ebx
        call dword ptr [eax + 02ch]
        mov edx, dword ptr [esi]
        mov ecx, esi
        mov bl, al
        call dword ptr [edx + 028h]
        mov edx, dword ptr [esi + 0ch]
        mov ecx, esi
        dec edx
        mov dword ptr [esi + 0ch], edx
        mov eax, edx
        mov edx, dword ptr [esi]
        push eax
        call dword ptr [edx + 030h]
        test bl, bl
        pop ebx
        je lap_label_004e26f7
        mov eax, dword ptr [esi]
        mov ecx, esi
        pop esi
        jmp dword ptr [eax + 024h]
    lap_label_004e26f7:
        pop esi
        _emit 0xc3
    }
}
// Main 004E2700, 63 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_navigate_next_child_with_hide_show_callbacks_004e2700(void* , void*) {
    __asm {
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 08h]
        mov ecx, dword ptr [esi + 0ch]
        dec eax
        cmp ecx, eax
        jge lap_label_004e273d
        mov edx, dword ptr [esi]
        push ebx
        mov ecx, esi
        call dword ptr [edx + 02ch]
        mov bl, al
        mov eax, dword ptr [esi]
        mov ecx, esi
        call dword ptr [eax + 028h]
        mov edx, dword ptr [esi + 0ch]
        mov ecx, esi
        inc edx
        mov dword ptr [esi + 0ch], edx
        mov eax, edx
        mov edx, dword ptr [esi]
        push eax
        call dword ptr [edx + 030h]
        test bl, bl
        pop ebx
        je lap_label_004e273d
        mov eax, dword ptr [esi]
        mov ecx, esi
        pop esi
        jmp dword ptr [eax + 024h]
    lap_label_004e273d:
        pop esi
        _emit 0xc3
    }
}
// Main 004E2740, 117 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_activate_specific_child_and_refresh_004e2740(void* , void*, std::uint32_t ) {
    __asm {
        push ecx
        push esi
        push edi
        mov edi, dword ptr [esp + 010h]
        mov esi, ecx
        test edi, edi
        jl lap_label_004e27af
        cmp edi, dword ptr [esi + 08h]
        jge lap_label_004e27af
        mov eax, dword ptr [esi]
        push ebx
        push ebp
        call dword ptr [eax + 02ch]
        mov ebx, dword ptr [esi + 08h]
        xor ebp, ebp
        test ebx, ebx
        mov byte ptr [esp + 013h], al
        jle lap_label_004e27a2
        lea edi, [esi + 011h]
    lap_label_004e2769:
        cmp ebp, dword ptr [esp + 018h]
        je lap_label_004e277c
        mov ecx, dword ptr [edi]
        test ecx, ecx
        je lap_label_004e2796
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 010h]
        jmp lap_label_004e2796
    lap_label_004e277c:
        mov al, byte ptr [esp + 013h]
        test al, al
        je lap_label_004e2796
        mov ecx, dword ptr [edi]
        test ecx, ecx
        je lap_label_004e2796
        mov al, byte ptr [esi + 010h]
        test al, al
        jne lap_label_004e2796
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 014h]
    lap_label_004e2796:
        inc ebp
        add edi, 04h
        cmp ebp, ebx
        jl lap_label_004e2769
        mov edi, dword ptr [esp + 018h]
    lap_label_004e27a2:
        mov edx, dword ptr [esi]
        push edi
        mov ecx, esi
        mov dword ptr [esi + 0ch], edi
        call dword ptr [edx + 030h]
        pop ebp
        pop ebx
    lap_label_004e27af:
        pop edi
        pop esi
        pop ecx
        ret 04h
    }
}
// Main 004E27C0, 28 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_tail_export_current_child_004e27c0(void* , void*, std::uint32_t ) {
    __asm {
        mov eax, dword ptr [ecx + 08h]
        test eax, eax
        jle lap_label_004e27d7
        mov eax, dword ptr [ecx + 0ch]
        mov ecx, dword ptr [ecx + 4*eax + 011h]
        test ecx, ecx
        je lap_label_004e27d7
        mov edx, dword ptr [ecx]
        jmp dword ptr [edx + 018h]
    lap_label_004e27d7:
        xor eax, eax
        ret 04h
    }
}
// Main 004E27E0, 45 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __fastcall lap_class_iterate_report_children_004e27e0(void* , void*, std::uint32_t ) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 08h]
        push esi
        push edi
        xor eax, eax
        xor edi, edi
        lea esi, [ecx + 011h]
    lap_label_004e27ee:
        mov ecx, dword ptr [esi]
        test ecx, ecx
        je lap_label_004e27fe
        mov eax, dword ptr [ecx]
        push ebx
        call dword ptr [eax + 018h]
        test eax, eax
        je lap_label_004e2807
    lap_label_004e27fe:
        inc edi
        add esi, 04h
        cmp edi, 0ah
        jb lap_label_004e27ee
    lap_label_004e2807:
        pop edi
        pop esi
        pop ebx
        ret 04h
    }
}
}
