#include "game_server_track_step.h"

namespace nr2003::core {
using namespace nr::physics;
using namespace nr2003::network;
using nr2003::menus::audio_percent_scale_006ea4a4;
using nr2003::menus::audio_fade_step_006ea4cc;

// Little-endian x87 operands, with the width read by 0051AAC0.
alignas(8) const std::uint8_t controller_step_constant_006e9830[]{0, 0, 0, 0, 0, 0, 0, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006ea504[]{0x9a, 0x99, 0x19, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006ea698[]{0xcd, 0xcc, 0xac, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006ec744[]{0x33, 0x33, 0xb3, 0x3e};
alignas(8) const std::uint8_t controller_step_constant_006ecfe8[]{0, 0, 0, 0, 0, 0, 0xe8, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006ed000[]{0, 0, 0x48, 0x42};
alignas(4) const std::uint8_t controller_step_constant_006ee390[]{0xcd, 0xcc, 0xcc, 0x3c};
alignas(4) const std::uint8_t controller_step_constant_006ee4c4[]{0x9a, 0x99, 0x19, 0x3e};
alignas(4) const std::uint8_t controller_step_constant_006ee598[]{0, 0, 0x20, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006ee5a4[]{0x00, 0x00, 0xd2, 0x42};
alignas(8) const std::uint8_t controller_step_constant_006ef720[]{0x9a, 0x99, 0x99, 0x99, 0x99, 0x99, 0xc9, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006efac4[]{0x55, 0x55, 0x55, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f053c[]{0x33, 0x33, 0x73, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f21d4[]{0x89, 0x88, 0x88, 0x3c};
alignas(4) const std::uint8_t controller_step_constant_006f4714[]{0x00, 0x00, 0x40, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f4768[]{0x4a, 0x77, 0xd6, 0x3d};
alignas(4) const std::uint8_t controller_step_constant_006f476c[]{0x00, 0x90, 0xb0, 0x45};
alignas(8) const std::uint8_t controller_step_constant_006f4770[]{0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0xf3, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f4778[]{0xa1, 0x0e, 0xea, 0x3c};
alignas(4) const std::uint8_t controller_step_constant_006f477c[]{0x29, 0x5c, 0x8f, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f4780[]{0x52, 0xb8, 0x7e, 0x3f};
alignas(4) const std::uint8_t controller_scale_numerator_006f4784[]{0x00, 0x00, 0xe6, 0x42};
alignas(4) const std::uint8_t controller_step_constant_006f4788[]{0x89, 0x88, 0x08, 0x3c};
alignas(4) const std::uint8_t controller_step_constant_006f478c[]{0xb4, 0xa2, 0x91, 0x3a};
alignas(4) const std::uint8_t controller_step_constant_006f4790[]{0xac, 0xc5, 0x27, 0x36};
alignas(4) const std::uint8_t controller_step_constant_006f4794[]{0xee, 0x68, 0x67, 0x36};
alignas(4) const std::uint8_t controller_step_constant_006f4798[]{0x00, 0xc0, 0xda, 0x46};
alignas(4) const std::uint8_t controller_step_constant_006f479c[]{0xf6, 0x28, 0x3c, 0x3e};
alignas(4) const std::uint8_t controller_step_constant_006f47a0[]{0, 0x80, 0x3b, 0x46};
alignas(4) const std::uint8_t controller_step_constant_006f47a4[]{0x71, 0x3d, 0x4a, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f47a8[]{0xc7, 0xfa, 0x50, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006f47b0[]{0x50, 0x26, 0xae, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006f47b4[]{0x66, 0x66, 0x26, 0x3f};
alignas(4) const std::uint8_t controller_step_constant_006f47b8[]{0x33, 0x33, 0xeb, 0x40};
alignas(4) const std::uint8_t controller_step_constant_006f47bc[]{0x88, 0xc6, 0xfa, 0x3d};
alignas(4) const std::uint8_t controller_step_constant_006f47c0[]{0x15, 0xbc, 0x1c, 0x3f};
alignas(8) const std::uint8_t controller_step_constant_006f47c8[]{0x00, 0x00, 0x00, 0xe0, 0x4d, 0x62, 0x50, 0x3f};
alignas(8) const std::uint8_t controller_step_constant_006f47d0[]{0xa5, 0x7c, 0x80, 0xe5, 0xb7, 0x16, 0xf3, 0x3d};

// Main 0051AAC0, 4892 bytes. Keep the aligned scratch region and published callback words.
__declspec(naked) void TrackFrameController::step_0051aac0(std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -08h
        sub esp, 048h
        push esi
        mov esi, ecx
        push edi
        mov dword ptr [esp + 020h], esi
        call selected_double_controller_0051a000
        fld dword ptr [esi + 0550h]
        fcomp dword ptr [track_zero_006ea454]
        cmp esi, eax
        sete cl
        mov byte ptr [esp + 0bh], cl
        fnstsw ax
        and eax, 04100h
        jne L0051ab1a
        fld dword ptr [esi + 0550h]
        fsub dword ptr [ebp + 08h]
        fst dword ptr [esi + 0550h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 05h
        jp L0051ab1a
        mov dword ptr [esi + 0550h], 00h
    L0051ab1a:
        test cl, cl
        je L0051ab25
        mov ecx, esi
        call TrackControllerState::advance_flags_0051a9c0
    L0051ab25:
        mov ecx, dword ptr [esi + 056eh]
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 04h]
        mov edi, eax
        mov dword ptr [esp + 014h], edi
        mov ecx, dword ptr [edi + 058h]
        mov dword ptr [esp + 010h], ecx
        fld dword ptr [esp + 010h]
        fcomp dword ptr [controller_step_constant_006f053c]
        fnstsw ax
        and eax, 0100h
        je L0051ab8a
        fld dword ptr [esp + 010h]
        fcomp dword ptr [track_link_constant_006ea508]
        fnstsw ax
        test ah, 041h
        jnp L0051ab8a
        push 00h
        call random_uniform_005f56b0
        fcomp dword ptr [esp + 014h]
        add esp, 04h
        fnstsw ax
        and eax, 04100h
        je L0051ab8a
        fld dword ptr [esp + 010h]
        fmul dword ptr [track_half_006ea44c]
        fsubr dword ptr [track_one_006e97d8]
        jmp L0051ab94
    L0051ab8a:
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [esp + 010h]
    L0051ab94:
        fstp dword ptr [esi + 0554h]
        mov edx, dword ptr [edi + 060h]
        mov dword ptr [esp + 0ch], edx
        fld dword ptr [esp + 0ch]
        fcomp dword ptr [audio_percent_scale_006ea4a4]
        fnstsw ax
        and eax, 04100h
        jne L0051ac1d
        fld dword ptr [esp + 0ch]
        fcomp dword ptr [controller_step_constant_006f053c]
        fnstsw ax
        and eax, 04100h
        je L0051abf0
        push 00h
        call random_uniform_005f56b0
        fcomp qword ptr [controller_step_constant_006ecfe8]
        add esp, 04h
        fnstsw ax
        test ah, 05h
        jnp L0051abf0
        fld dword ptr [esp + 0ch]
        fmul dword ptr [track_half_006ea44c]
        fsubr dword ptr [esi + 0554h]
        jmp L0051abfa
    L0051abf0:
        fld dword ptr [esi + 0554h]
        fsub dword ptr [esp + 0ch]
    L0051abfa:
        fstp dword ptr [esi + 0554h]
        fld dword ptr [esi + 0554h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 05h
        jp L0051ac1d
        mov dword ptr [esi + 0554h], 00h
    L0051ac1d:
        fld dword ptr [esi + 048ch]
        fmul dword ptr [esi + 0484h]
        mov eax, dword ptr [esi + 0484h]
        mov ecx, esi
        push eax
        fmul dword ptr [controller_step_constant_006f4768]
        fstp dword ptr [esi + 0494h]
        fld dword ptr [esi + 0490h]
        fmul dword ptr [esi + 0484h]
        fmul dword ptr [controller_step_constant_006f4768]
        fstp dword ptr [esi + 0498h]
        call TrackControllerState::scale_0051be00
        fmul dword ptr [esi + 0494h]
        fmul dword ptr [ebp + 08h]
        fmul qword ptr [controller_step_constant_006f47d0]
        fstp qword ptr [esp + 048h]
        call in_server_005f8890
        test al, al
        je L0051aca7
        call race_mode_005099b0
        cmp eax, 05h
        jne L0051ac89
        fld dword ptr [track_one_006e97d8]
        jmp L0051acd5
    L0051ac89:
        call race_configuration_00544bf0
        mov ecx, dword ptr [eax + 050h]
        mov dword ptr [esp + 044h], 00h
        and ecx, 03h
        inc ecx
        mov dword ptr [esp + 040h], ecx
        fild qword ptr [esp + 040h]
        jmp L0051acd5
    L0051aca7:
        call selected_session_kind_00567280
        cmp eax, 05h
        jne L0051acb9
        fld dword ptr [track_one_006e97d8]
        jmp L0051acd5
    L0051acb9:
        call background_configuration_0055a680
        mov edx, dword ptr [eax + 050h]
        mov dword ptr [esp + 044h], 00h
        and edx, 03h
        inc edx
        mov dword ptr [esp + 040h], edx
        fild qword ptr [esp + 040h]
    L0051acd5:
        fmul qword ptr [esp + 048h]
        fstp qword ptr [esp + 048h]
        call in_server_005f8890
        test al, al
        je L0051ad12
        call race_configuration_00544bf0
        test dword ptr [eax + 04ch], 02000000h
        je L0051ad12
        mov eax, dword ptr [esi + 056eh]
        mov cl, byte ptr [eax + 059bh]
        test cl, cl
        je L0051ad12
        fld dword ptr [coefficient_records_0074aa70 + 778h]
        fmul qword ptr [esp + 048h]
        fstp qword ptr [esp + 048h]
    L0051ad12:
        lea edi, [esi + 050ch]
        mov dword ptr [esp + 0ch], edi
        lea eax, [edi + 0ch]
        push eax
        call lock_protected_005f5890
        mov ecx, dword ptr [edi + 08h]
        mov edx, dword ptr [edi]
        add esp, 04h
        lea eax, [esp + 040h]
        push 08h
        push ecx
        push edx
        push eax
        mov ecx, edi
        call read_protected_words_0040e980
        lea eax, [edi + 0ch]
        push eax
        call unlock_protected_005f58a0
        fld qword ptr [esp + 044h]
        fsub qword ptr [esp + 04ch]
        add esp, 04h
        lea ecx, [esp + 038h]
        push ecx
        mov ecx, edi
        fstp qword ptr [esp + 03ch]
        call TrackStepProtected::replace_0040bde0
        lea eax, [edi + 0ch]
        push eax
        fstp st(0)
        call lock_protected_005f5890
        mov edx, dword ptr [edi]
        mov ecx, dword ptr [edi + 08h]
        add esp, 04h
        mov dword ptr [esp + 018h], edx
        lea eax, [esp + 048h]
        mov dword ptr [esp + 028h], 02h
    L0051ad84:
        mov edx, dword ptr [esp + 018h]
        add eax, 04h
        add ecx, 04h
        mov edx, dword ptr [edx]
        xor edx, dword ptr [ecx - 04h]
        mov dword ptr [eax - 04h], edx
        mov edx, dword ptr [esp + 018h]
        add edx, 04h
        mov dword ptr [esp + 018h], edx
        mov edx, dword ptr [esp + 028h]
        dec edx
        mov dword ptr [esp + 028h], edx
        jne L0051ad84
        lea eax, [edi + 0ch]
        push eax
        call unlock_protected_005f58a0
        fld qword ptr [esp + 04ch]
        fcomp qword ptr [controller_step_constant_006f47c8]
        add esp, 04h
        fnstsw ax
        test ah, 041h
        jp L0051af69
        lea eax, [edi + 0ch]
        mov dword ptr [esp + 048h], 00h
        push eax
        mov dword ptr [esp + 050h], 00h
        mov dword ptr [esp + 028h], eax
        call lock_protected_005f5890
        mov edi, dword ptr [edi + 04h]
        add esp, 04h
        mov ecx, offset protected_double_mask_00f72120
        lea eax, [esp + 040h]
        mov edx, 02h
    L0051adfe:
        mov esi, dword ptr [edi]
        add eax, 04h
        xor esi, dword ptr [ecx]
        add edi, 04h
        add ecx, 04h
        dec edx
        mov dword ptr [eax - 04h], esi
        jne L0051adfe
        mov eax, dword ptr [esp + 0ch]
        mov ecx, 02h
        lea esi, [esp + 040h]
        xor edx, edx
        mov edi, dword ptr [eax]
        repe cmpsd
        je L0051ae34
    L0051ae26:
        call rdtsc_005cfcfc
        test eax, eax
        mov dword ptr [protected_fault_00f7212c], eax
        je L0051ae26
    L0051ae34:
        call rdtsc_005cfcfc
        mov esi, dword ptr [esp + 0ch]
        and eax, 03fh
        xor edx, edx
        or eax, edx
        jne L0051ae66
        mov edi, dword ptr [esi + 08h]
        mov dword ptr [esp + 028h], 02h
    L0051ae51:
        call rdtsc_005cfcfc
        mov dword ptr [edi], eax
        mov eax, dword ptr [esp + 028h]
        add edi, 04h
        dec eax
        mov dword ptr [esp + 028h], eax
        jne L0051ae51
    L0051ae66:
        mov eax, dword ptr [esi + 08h]
        mov edx, dword ptr [esi]
        push 08h
        lea ecx, [esp + 04ch]
        push eax
        push ecx
        push edx
        mov ecx, esi
        call read_protected_words_0040e980
        mov eax, dword ptr [esi]
        mov ecx, dword ptr [esi + 04h]
        push 08h
        push eax
        push offset protected_double_mask_00f72120
        push ecx
        mov ecx, esi
        call read_protected_words_0040e980
        call rdtsc_005cfcfc
        and eax, 03ffh
        xor edx, edx
        or eax, edx
        jne L0051aeae
        mov edx, dword ptr [esi + 08h]
        mov ecx, esi
        push edx
        call relocate_double_cell_0051c850
        mov dword ptr [esi + 08h], eax
    L0051aeae:
        call rdtsc_005cfcfc
        and eax, 01ffh
        xor edx, edx
        or eax, edx
        jne L0051aeca
        mov eax, dword ptr [esi]
        mov ecx, esi
        push eax
        call relocate_double_cell_0051c850
        mov dword ptr [esi], eax
    L0051aeca:
        call rdtsc_005cfcfc
        and eax, 07ffh
        xor edx, edx
        or eax, edx
        jne L0051aee8
        mov ecx, dword ptr [esi + 04h]
        push ecx
        mov ecx, esi
        call relocate_double_cell_0051c850
        mov dword ptr [esi + 04h], eax
    L0051aee8:
        mov edx, dword ptr [esp + 024h]
        push edx
        call unlock_protected_005f58a0
        mov eax, dword ptr [esp + 024h]
        mov ecx, dword ptr [esp + 018h]
        add esp, 04h
        mov esi, eax
        mov dword ptr [eax + 0554h], 00h
        mov edx, dword ptr [ecx + 0ch]
        shr edx, 01ch
        test dl, 01h
        jne L0051afc3
        mov ecx, dword ptr [esi + 056eh]
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 08h]
        push 01h
        mov ecx, eax
        mov dword ptr [esp + 02ch], eax
        call TrackStepDamage::set_flag_0054b610
        call in_server_005f8890
        test al, al
        je L0051af58
        mov ecx, dword ptr [esi + 056eh]
        mov al, byte ptr [ecx + 059bh]
        test al, al
        je L0051af58
        mov edx, dword ptr [esp + 028h]
        mov eax, dword ptr [esp + 014h]
        push edx
        push eax
        call apply_damage_conditions_0052e270
    L0051af58:
        mov ecx, dword ptr [esi + 056eh]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 0ch]
        mov esi, dword ptr [esp + 020h]
        jmp L0051afc3
    L0051af69:
        mov eax, dword ptr [esp + 014h]
        mov ecx, dword ptr [eax + 0ch]
        shr ecx, 01ch
        test cl, 01h
        je L0051afc3
        mov ecx, dword ptr [esi + 056eh]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 08h]
        push 00h
        mov ecx, eax
        mov dword ptr [esp + 02ch], eax
        call TrackStepDamage::set_flag_0054b610
        call in_server_005f8890
        test al, al
        je L0051afb8
        mov ecx, dword ptr [esi + 056eh]
        mov al, byte ptr [ecx + 059bh]
        test al, al
        je L0051afb8
        mov eax, dword ptr [esp + 028h]
        mov edx, dword ptr [esp + 014h]
        push eax
        push edx
        call apply_damage_conditions_0052e270
    L0051afb8:
        mov ecx, dword ptr [esi + 056eh]
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0ch]
    L0051afc3:
        mov edi, dword ptr [esp + 0ch]
        mov dword ptr [esp + 024h], 03f1cbc15h
        lea eax, [edi + 0ch]
        push eax
        call lock_protected_005f5890
        mov edx, dword ptr [edi]
        mov ecx, dword ptr [edi + 08h]
        add esp, 04h
        mov dword ptr [esp + 018h], edx
        lea eax, [esp + 048h]
        mov dword ptr [esp + 028h], 02h
    L0051aff0:
        mov edx, dword ptr [esp + 018h]
        add eax, 04h
        add ecx, 04h
        mov edx, dword ptr [edx]
        xor edx, dword ptr [ecx - 04h]
        mov dword ptr [eax - 04h], edx
        mov edx, dword ptr [esp + 018h]
        add edx, 04h
        mov dword ptr [esp + 018h], edx
        mov edx, dword ptr [esp + 028h]
        dec edx
        mov dword ptr [esp + 028h], edx
        jne L0051aff0
        lea eax, [edi + 0ch]
        push eax
        call unlock_protected_005f58a0
        fld qword ptr [esp + 04ch]
        fcomp qword ptr [random_five_006ed050]
        add esp, 04h
        fnstsw ax
        test ah, 05h
        jp L0051b090
        lea eax, [edi + 0ch]
        push eax
        mov dword ptr [esp + 028h], eax
        call lock_protected_005f5890
        mov ecx, dword ptr [edi + 08h]
        mov edi, dword ptr [edi]
        add esp, 04h
        lea eax, [esp + 048h]
        mov dword ptr [esp + 028h], 02h
    L0051b056:
        mov edx, dword ptr [edi]
        add eax, 04h
        xor edx, dword ptr [ecx]
        add edi, 04h
        add ecx, 04h
        mov dword ptr [eax - 04h], edx
        mov edx, dword ptr [esp + 028h]
        dec edx
        mov dword ptr [esp + 028h], edx
        jne L0051b056
        mov eax, dword ptr [esp + 024h]
        push eax
        call unlock_protected_005f58a0
        fld qword ptr [esp + 04ch]
        fmul qword ptr [controller_step_constant_006ef720]
        add esp, 04h
        fmul dword ptr [controller_step_constant_006f47c0]
        jmp L0051b094
    L0051b090:
        fld dword ptr [esp + 024h]
    L0051b094:
        mov ecx, dword ptr [esi + 0548h]
        and ecx, 020h
        cmp cl, 020h
        jne L0051b0bf
        fld dword ptr [esi + 0554h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jne L0051b0bf
        fstp dword ptr [esi + 0500h]
        jmp L0051b10d
    L0051b0bf:
        fld dword ptr [esi + 0484h]
        fdiv dword ptr [esi + 0438h]
        fcom dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 04100h
        jne L0051b0e4
        fstp st(0)
        fld dword ptr [track_one_006e97d8]
        jmp L0051b0f9
    L0051b0e4:
        fcom dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 05h
        jp L0051b0f9
        fstp st(0)
        fld dword ptr [track_zero_006ea454]
    L0051b0f9:
        fmul st(0), st(1)
        mov dword ptr [esi + 0554h], 00h
        fstp dword ptr [esi + 0500h]
        fstp st(0)
    L0051b10d:
        fld dword ptr [esi + 0500h]
        fcomp dword ptr [controller_step_constant_006f47bc]
        fnstsw ax
        test ah, 05h
        jp L0051b151
        push 00h
        call random_uniform_005f56b0
        fld dword ptr [esi + 0500h]
        fmul dword ptr [controller_step_constant_006f47b8]
        add esp, 04h
        fcompp
        fnstsw ax
        test ah, 05h
        jp L0051b151
        fld dword ptr [esi + 0554h]
        fmul dword ptr [controller_step_constant_006f47b4]
        fstp dword ptr [esi + 0554h]
    L0051b151:
        fld dword ptr [controller_step_constant_006f47b0]
        fld dword ptr [esi + 0438h]
        fmul dword ptr [controller_step_constant_006efb28]
        mov edx, dword ptr [esi + 056ah]
        fstp dword ptr [esp + 018h]
        fld dword ptr [esi + 0438h]
        fmul dword ptr [controller_step_constant_006ec744]
        fstp dword ptr [esp + 024h]
        fld dword ptr [edx + 034h]
        fmul dword ptr [surface_three_quarters_006ed6c8]
        fstp dword ptr [esp + 028h]
        fld dword ptr [esi + 04a0h]
        fcomp dword ptr [esp + 028h]
        fnstsw ax
        test ah, 05h
        jp L0051b1ad
        fstp st(0)
        fld dword ptr [esi + 04a0h]
        fdiv dword ptr [esp + 028h]
        fmul dword ptr [controller_step_constant_006f47b0]
    L0051b1ad:
        fld dword ptr [track_half_006ea44c]
        fmul st(0), st(1)
        fstp dword ptr [esp + 028h]
        fld dword ptr [esi + 0554h]
        fcomp dword ptr [server_phase_margin_006f3fe8]
        fnstsw ax
        test ah, 05h
        jp L0051b1f9
        fld dword ptr [controller_step_constant_006f47ac]
        fmul st(0), st(1)
        fsubr dword ptr [esi + 04d0h]
        fst dword ptr [esi + 04d0h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 05h
        jp L0051b25f
        mov dword ptr [esi + 04d0h], 00h
        jmp L0051b25f
    L0051b1f9:
        fld dword ptr [esi + 0484h]
        fcomp dword ptr [esp + 018h]
        fnstsw ax
        and eax, 04100h
        jne L0051b210
        fld st(0)
        jmp L0051b247
    L0051b210:
        fld dword ptr [esi + 0484h]
        fcomp dword ptr [esp + 024h]
        fnstsw ax
        test ah, 05h
        jp L0051b227
        fld dword ptr [esp + 028h]
        jmp L0051b247
    L0051b227:
        fld dword ptr [esi + 0484h]
        fsub dword ptr [esp + 024h]
        fld st(1)
        fsub dword ptr [esp + 028h]
        fmulp st(1), st(0)
        fld dword ptr [esp + 018h]
        fsub dword ptr [esp + 024h]
        fdivp st(1), st(0)
        fadd dword ptr [esp + 028h]
    L0051b247:
        fsub dword ptr [esi + 04d0h]
        fmul dword ptr [controller_step_constant_006ee4c4]
        fadd dword ptr [esi + 04d0h]
        fstp dword ptr [esi + 04d0h]
    L0051b25f:
        fld dword ptr [esi + 04d0h]
        fcomp dword ptr [controller_step_constant_006f47a8]
        fnstsw ax
        test ah, 05h
        jp L0051b29f
        fld dword ptr [esi + 0484h]
        fcomp dword ptr [esp + 018h]
        fnstsw ax
        and eax, 04100h
        jne L0051b29f
        fmul dword ptr [controller_step_constant_006ea504]
        fdivr dword ptr [esi + 04d0h]
        fmul dword ptr [esi + 0554h]
        fstp dword ptr [esi + 0554h]
        jmp L0051b2a1
    L0051b29f:
        fstp st(0)
    L0051b2a1:
        fld dword ptr [esi + 047ch]
        fsqrt
        lea edi, [esi + 04a4h]
        mov dword ptr [esp + 048h], edi
        lea eax, [edi + 0ch]
        push eax
        fld dword ptr [esi + 0480h]
        fsubr dword ptr [track_one_006e97d8]
        fmul dword ptr [controller_step_constant_006f47a4]
        fsubr dword ptr [track_one_006e97d8]
        fmulp st(1), st(0)
        fmul dword ptr [controller_step_constant_006ea698]
        fadd dword ptr [track_half_006ea44c]
        fstp dword ptr [esp + 02ch]
        fld dword ptr [esi + 04a0h]
        fadd dword ptr [track_field_three_006ea62c]
        fmul dword ptr [controller_step_constant_006f47a0]
        fdivr dword ptr [ebp + 08h]
        fst dword ptr [esp + 01ch]
        fmul dword ptr [esi + 0498h]
        fstp dword ptr [esp + 034h]
        call lock_protected_005f5890
        mov eax, dword ptr [edi + 08h]
        mov ecx, dword ptr [edi]
        add esp, 04h
        lea edx, [esp + 024h]
        push 04h
        push eax
        push ecx
        push edx
        mov ecx, edi
        call xor_bytes_00425e80
        lea eax, [edi + 0ch]
        push eax
        call unlock_protected_005f58a0
        fld dword ptr [esp + 028h]
        fadd dword ptr [esp + 034h]
        add esp, 04h
        lea eax, [esp + 038h]
        mov ecx, edi
        push eax
        fstp dword ptr [esp + 03ch]
        call store_protected_float_0051c3f0
        lea eax, [edi + 0ch]
        push eax
        fstp st(0)
        call lock_protected_005f5890
        mov eax, dword ptr [edi + 08h]
        mov ecx, dword ptr [edi]
        mov ecx, dword ptr [ecx]
        mov edx, dword ptr [eax]
        lea eax, [edi + 0ch]
        xor ecx, edx
        push eax
        mov dword ptr [esp + 040h], ecx
        call unlock_protected_005f58a0
        fld dword ptr [esp + 040h]
        fsub dword ptr [esi + 0478h]
        fld dword ptr [esi + 04d0h]
        fmul dword ptr [controller_step_constant_006f479c]
        lea eax, [edi + 0ch]
        fmulp st(1), st(0)
        push eax
        fmul dword ptr [esi + 043ch]
        fmul dword ptr [esp + 024h]
        fmul dword ptr [esp + 034h]
        fstp dword ptr [esp + 03ch]
        call lock_protected_005f5890
        mov edx, dword ptr [edi + 08h]
        add esp, 0ch
        push 04h
        push edx
        mov eax, dword ptr [edi]
        lea ecx, [esp + 040h]
        push eax
        push ecx
        mov ecx, edi
        call xor_bytes_00425e80
        lea eax, [edi + 0ch]
        push eax
        call unlock_protected_005f58a0
        fld dword ptr [esp + 03ch]
        fsub dword ptr [esp + 034h]
        add esp, 04h
        lea edx, [esp + 024h]
        mov ecx, edi
        push edx
        fstp dword ptr [esp + 028h]
        call store_protected_float_0051c3f0
        fstp st(0)
        fld dword ptr [esi + 049ch]
        fadd dword ptr [track_field_three_006ea62c]
        lea edi, [esi + 04d4h]
        mov dword ptr [esp + 040h], edi
        fmul dword ptr [controller_step_constant_006f4798]
        lea eax, [edi + 0ch]
        push eax
        fdivr dword ptr [ebp + 08h]
        fst dword ptr [esp + 01ch]
        fmul dword ptr [esi + 0494h]
        fstp dword ptr [esp + 034h]
        call lock_protected_005f5890
        mov eax, dword ptr [edi + 08h]
        mov ecx, dword ptr [edi]
        add esp, 04h
        lea edx, [esp + 038h]
        push 04h
        push eax
        push ecx
        push edx
        mov ecx, edi
        call xor_bytes_00425e80
        lea eax, [edi + 0ch]
        push eax
        call unlock_protected_005f58a0
        fld dword ptr [esp + 03ch]
        fadd dword ptr [esp + 034h]
        add esp, 04h
        lea eax, [esp + 024h]
        mov ecx, edi
        push eax
        fstp dword ptr [esp + 028h]
        call store_protected_float_0051c3f0
        lea eax, [edi + 0ch]
        push eax
        fstp st(0)
        call lock_protected_005f5890
        mov eax, dword ptr [edi + 08h]
        mov ecx, dword ptr [edi]
        mov ecx, dword ptr [ecx]
        mov edx, dword ptr [eax]
        lea eax, [edi + 0ch]
        xor ecx, edx
        push eax
        mov dword ptr [esp + 040h], ecx
        call unlock_protected_005f58a0
        fld dword ptr [esi + 0484h]
        fdiv dword ptr [esi + 0438h]
        lea eax, [edi + 0ch]
        push eax
        fld dword ptr [esp + 044h]
        fsub dword ptr [esi + 0478h]
        fmulp st(1), st(0)
        fmul dword ptr [esi + 0440h]
        fmul dword ptr [esp + 024h]
        fmul dword ptr [esp + 034h]
        fstp dword ptr [esp + 03ch]
        call lock_protected_005f5890
        add esp, 0ch
        mov edx, dword ptr [edi + 08h]
        mov eax, dword ptr [edi]
        push 04h
        push edx
        lea ecx, [esp + 040h]
        push eax
        push ecx
        mov ecx, edi
        call xor_bytes_00425e80
        lea eax, [edi + 0ch]
        push eax
        call unlock_protected_005f58a0
        fld dword ptr [esp + 03ch]
        fsub dword ptr [esp + 034h]
        add esp, 04h
        lea edx, [esp + 028h]
        mov ecx, edi
        push edx
        fstp dword ptr [esp + 02ch]
        call store_protected_float_0051c3f0
        mov eax, dword ptr [esp + 014h]
        fstp st(0)
        fld dword ptr [eax + 04ch]
        fld st(0)
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jne L0051b529
        fld st(0)
        fmulp st(1), st(0)
        fmul dword ptr [ebp + 08h]
        fmul dword ptr [input_span_threshold_006e9824]
        fsubr dword ptr [esi + 04a0h]
        fst dword ptr [esi + 04a0h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 05h
        jp L0051b52b
        mov dword ptr [esi + 04a0h], 00h
        jmp L0051b52b
    L0051b529:
        fstp st(0)
    L0051b52b:
        mov ecx, dword ptr [esp + 014h]
        fld dword ptr [ecx + 050h]
        fld st(0)
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jne L0051b575
        fld st(0)
        fmulp st(1), st(0)
        fmul dword ptr [ebp + 08h]
        fmul dword ptr [controller_step_constant_006efb28]
        fsubr dword ptr [esi + 049ch]
        fst dword ptr [esi + 049ch]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 05h
        jp L0051b577
        mov dword ptr [esi + 049ch], 00h
        jmp L0051b577
    L0051b575:
        fstp st(0)
    L0051b577:
        fld dword ptr [ecx + 054h]
        fld st(0)
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jne L0051b800
        fld st(0)
        fmul st(0), st(1)
        mov ecx, dword ptr [esp + 0ch]
        fmul dword ptr [ebp + 08h]
        lea eax, [ecx + 0ch]
        push eax
        fmul dword ptr [controller_step_constant_006ee598]
        fmul dword ptr [controller_step_constant_006f4714]
        fstp dword ptr [esp + 03ch]
        fstp st(0)
        call lock_protected_005f5890
        mov eax, dword ptr [esp + 010h]
        add esp, 04h
        mov dword ptr [esp + 024h], 02h
        mov edx, dword ptr [eax + 08h]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 028h], edx
        lea eax, [esp + 030h]
    L0051b5d1:
        mov edx, dword ptr [esp + 028h]
        add eax, 04h
        add ecx, 04h
        mov edx, dword ptr [edx]
        xor edx, dword ptr [ecx - 04h]
        mov dword ptr [eax - 04h], edx
        mov edx, dword ptr [esp + 028h]
        add edx, 04h
        mov dword ptr [esp + 028h], edx
        mov edx, dword ptr [esp + 024h]
        dec edx
        mov dword ptr [esp + 024h], edx
        jne L0051b5d1
        mov eax, dword ptr [esp + 0ch]
        add eax, 0ch
        push eax
        call unlock_protected_005f58a0
        fld dword ptr [esp + 03ch]
        fsubr qword ptr [esp + 034h]
        add esp, 04h
        lea ecx, [esp + 018h]
        fstp qword ptr [esp + 018h]
        push ecx
        mov ecx, dword ptr [esp + 010h]
        call TrackStepProtected::replace_0040bde0
        mov edx, dword ptr [esp + 0ch]
        fstp st(0)
        lea eax, [edx + 0ch]
        push eax
        call lock_protected_005f5890
        mov eax, dword ptr [esp + 010h]
        add esp, 04h
        mov dword ptr [esp + 024h], 02h
        mov ecx, dword ptr [eax + 08h]
        mov eax, dword ptr [eax]
        mov dword ptr [esp + 028h], eax
        lea eax, [esp + 038h]
    L0051b64e:
        mov edx, dword ptr [esp + 028h]
        add eax, 04h
        add ecx, 04h
        mov edx, dword ptr [edx]
        xor edx, dword ptr [ecx - 04h]
        mov dword ptr [eax - 04h], edx
        mov edx, dword ptr [esp + 028h]
        add edx, 04h
        mov dword ptr [esp + 028h], edx
        mov edx, dword ptr [esp + 024h]
        dec edx
        mov dword ptr [esp + 024h], edx
        jne L0051b64e
        mov eax, dword ptr [esp + 0ch]
        add eax, 0ch
        push eax
        call unlock_protected_005f58a0
        fld qword ptr [esp + 03ch]
        fcomp qword ptr [track_constant_006ea4b0]
        add esp, 04h
        fnstsw ax
        test ah, 05h
        jp L0051b802
        mov esi, dword ptr [esp + 0ch]
        mov dword ptr [esp + 030h], 00h
        mov dword ptr [esp + 034h], 00h
        lea eax, [esi + 0ch]
        push eax
        mov dword ptr [esp + 03ch], eax
        call lock_protected_005f5890
        mov ecx, dword ptr [esi + 04h]
        add esp, 04h
        mov edx, offset protected_double_mask_00f72120
        lea eax, [esp + 028h]
        mov esi, 02h
    L0051b6d0:
        mov edi, dword ptr [ecx]
        add eax, 04h
        xor edi, dword ptr [edx]
        add ecx, 04h
        add edx, 04h
        dec esi
        mov dword ptr [eax - 04h], edi
        jne L0051b6d0
        mov edx, dword ptr [esp + 0ch]
        mov ecx, 02h
        lea esi, [esp + 028h]
        xor eax, eax
        mov edi, dword ptr [edx]
        repe cmpsd
        je L0051b706
    L0051b6f8:
        call rdtsc_005cfcfc
        test eax, eax
        mov dword ptr [protected_fault_00f7212c], eax
        je L0051b6f8
    L0051b706:
        call rdtsc_005cfcfc
        mov esi, dword ptr [esp + 0ch]
        and eax, 03fh
        xor edx, edx
        or eax, edx
        jne L0051b738
        mov edi, dword ptr [esi + 08h]
        mov dword ptr [esp + 028h], 02h
    L0051b723:
        call rdtsc_005cfcfc
        mov dword ptr [edi], eax
        mov eax, dword ptr [esp + 028h]
        add edi, 04h
        dec eax
        mov dword ptr [esp + 028h], eax
        jne L0051b723
    L0051b738:
        mov edx, dword ptr [esi + 08h]
        mov eax, dword ptr [esi]
        lea ecx, [esp + 030h]
        mov dword ptr [esp + 028h], 02h
    L0051b749:
        mov edi, dword ptr [ecx]
        add eax, 04h
        xor edi, dword ptr [edx]
        add ecx, 04h
        add edx, 04h
        mov dword ptr [eax - 04h], edi
        mov edi, dword ptr [esp + 028h]
        dec edi
        mov dword ptr [esp + 028h], edi
        jne L0051b749
        mov edx, dword ptr [esi]
        mov eax, dword ptr [esi + 04h]
        mov ecx, offset protected_double_mask_00f72120
        mov dword ptr [esp + 028h], 02h
    L0051b776:
        mov edi, dword ptr [ecx]
        add eax, 04h
        xor edi, dword ptr [edx]
        add ecx, 04h
        add edx, 04h
        mov dword ptr [eax - 04h], edi
        mov edi, dword ptr [esp + 028h]
        dec edi
        mov dword ptr [esp + 028h], edi
        jne L0051b776
        call rdtsc_005cfcfc
        and eax, 03ffh
        xor edx, edx
        or eax, edx
        jne L0051b7af
        mov ecx, dword ptr [esi + 08h]
        push ecx
        mov ecx, esi
        call relocate_double_cell_0051c850
        mov dword ptr [esi + 08h], eax
    L0051b7af:
        call rdtsc_005cfcfc
        and eax, 01ffh
        xor edx, edx
        or eax, edx
        jne L0051b7cb
        mov edx, dword ptr [esi]
        mov ecx, esi
        push edx
        call relocate_double_cell_0051c850
        mov dword ptr [esi], eax
    L0051b7cb:
        call rdtsc_005cfcfc
        and eax, 07ffh
        xor edx, edx
        or eax, edx
        jne L0051b7e9
        mov eax, dword ptr [esi + 04h]
        mov ecx, esi
        push eax
        call relocate_double_cell_0051c850
        mov dword ptr [esi + 04h], eax
    L0051b7e9:
        mov ecx, dword ptr [esp + 038h]
        push ecx
        call unlock_protected_005f58a0
        mov edi, dword ptr [esp + 044h]
        mov esi, dword ptr [esp + 024h]
        add esp, 04h
        jmp L0051b802
    L0051b800:
        fstp st(0)
    L0051b802:
        fld dword ptr [ebp + 08h]
        fadd dword ptr [esi + 0558h]
        mov al, byte ptr [esp + 0bh]
        test al, al
        fstp dword ptr [esp + 020h]
        mov edx, dword ptr [esp + 020h]
        mov dword ptr [esi + 0558h], edx
        je L0051bd1c
        fld dword ptr [esp + 020h]
        fcomp dword ptr [input_span_threshold_006e9824]
        fnstsw ax
        and eax, 04100h
        jne L0051bd1c
        fld dword ptr [esp + 020h]
        fmul dword ptr [controller_step_constant_006f4794]
        fld dword ptr [esi + 0494h]
        fadd dword ptr [esi + 0498h]
        fmul dword ptr [controller_step_constant_006f4790]
        fld st(0)
        fmul st(0), st(1)
        fstp dword ptr [esp + 018h]
        fstp st(0)
        fld dword ptr [esp + 018h]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 04100h
        jne L0051b87f
        mov dword ptr [esp + 018h], 03f800000h
        jmp L0051b898
    L0051b87f:
        fld dword ptr [esp + 018h]
        fcomp dword ptr [controller_step_constant_006ef640]
        fnstsw ax
        test ah, 05h
        jp L0051b898
        mov dword ptr [esp + 018h], 03e99999ah
    L0051b898:
        fld dword ptr [esp + 018h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0ch]
        fstp st(0)
        fld dword ptr [esp + 010h]
        fcomp dword ptr [track_link_constant_006ea508]
        fnstsw ax
        and eax, 04100h
        jne L0051b8e6
        fld dword ptr [esi + 0438h]
        fmul dword ptr [controller_step_constant_006ea504]
        fcomp dword ptr [esi + 0484h]
        fnstsw ax
        test ah, 05h
        jp L0051b8e6
        fld dword ptr [esp + 020h]
        fmul dword ptr [esp + 010h]
        fmul dword ptr [controller_step_constant_006f478c]
        fadd dword ptr [esp + 0ch]
        fstp dword ptr [esp + 0ch]
    L0051b8e6:
        lea eax, [edi + 0ch]
        push eax
        call lock_protected_005f5890
        mov eax, dword ptr [edi + 08h]
        mov ecx, dword ptr [edi]
        mov ecx, dword ptr [ecx]
        mov edx, dword ptr [eax]
        lea eax, [edi + 0ch]
        xor ecx, edx
        push eax
        mov dword ptr [esp + 048h], ecx
        call unlock_protected_005f58a0
        fld dword ptr [esp + 048h]
        fcomp dword ptr [controller_step_constant_006ee5a4]
        add esp, 08h
        fnstsw ax
        and eax, 04100h
        jne L0051b972
        lea eax, [edi + 0ch]
        push eax
        mov dword ptr [esp + 044h], eax
        call lock_protected_005f5890
        mov eax, dword ptr [edi + 08h]
        mov edi, dword ptr [edi]
        mov edx, dword ptr [eax]
        mov eax, dword ptr [edi]
        xor edx, eax
        mov eax, dword ptr [esp + 044h]
        push eax
        mov dword ptr [esp + 040h], edx
        call unlock_protected_005f58a0
        fld dword ptr [esp + 040h]
        fsub dword ptr [controller_step_constant_006ee5a4]
        add esp, 08h
        fmul dword ptr [controller_step_constant_006ee390]
        fld st(0)
        fmul st(0), st(1)
        fld dword ptr [esi + 0558h]
        fmul dword ptr [controller_step_constant_006f4788]
        fmulp st(1), st(0)
        fadd dword ptr [esp + 0ch]
        fstp dword ptr [esp + 0ch]
        fstp st(0)
    L0051b972:
        mov edi, dword ptr [esp + 048h]
        lea eax, [edi + 0ch]
        push eax
        call lock_protected_005f5890
        mov eax, dword ptr [edi + 08h]
        mov ecx, dword ptr [edi]
        mov ecx, dword ptr [ecx]
        mov edx, dword ptr [eax]
        lea eax, [edi + 0ch]
        xor ecx, edx
        push eax
        mov dword ptr [esp + 050h], ecx
        call unlock_protected_005f58a0
        fld dword ptr [esp + 050h]
        fcomp dword ptr [controller_scale_numerator_006f4784]
        add esp, 08h
        fnstsw ax
        and eax, 04100h
        jne L0051b9fe
        lea eax, [edi + 0ch]
        push eax
        mov dword ptr [esp + 04ch], eax
        call lock_protected_005f5890
        mov eax, dword ptr [edi + 08h]
        mov edi, dword ptr [edi]
        mov edx, dword ptr [edi]
        mov edi, dword ptr [eax]
        mov eax, dword ptr [esp + 04ch]
        xor edx, edi
        push eax
        mov dword ptr [esp + 048h], edx
        call unlock_protected_005f58a0
        fld dword ptr [esp + 048h]
        fsub dword ptr [controller_scale_numerator_006f4784]
        add esp, 08h
        fmul dword ptr [controller_step_constant_006ee390]
        fld st(0)
        fmulp st(1), st(0)
        fld dword ptr [esi + 0558h]
        fmul dword ptr [controller_step_constant_006f4788]
        fmulp st(1), st(0)
        fadd dword ptr [esp + 0ch]
        jmp L0051ba02
    L0051b9fe:
        fld dword ptr [esp + 0ch]
    L0051ba02:
        fld dword ptr [esi + 0438h]
        fmul dword ptr [controller_step_constant_006f4780]
        fadd dword ptr [track_constant_006ed00c]
        fcom dword ptr [esi + 0484h]
        fnstsw ax
        test ah, 05h
        jp L0051ba88
        fld dword ptr [esi + 0508h]
        fadd dword ptr [esi + 0558h]
        fstp dword ptr [esi + 0508h]
        fld dword ptr [esi + 0438h]
        fmul dword ptr [controller_step_constant_006f477c]
        fsub st(0), st(1)
        fdivr dword ptr [track_one_006e97d8]
        fld dword ptr [esi + 0484h]
        fsub st(0), st(2)
        fmulp st(1), st(0)
        fstp st(1)
        fcom dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 04100h
        jne L0051ba6a
        fstp st(0)
        fld dword ptr [track_one_006e97d8]
    L0051ba6a:
        fmul dword ptr [esp + 018h]
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(1)
        fld dword ptr [esi + 0558h]
        fmul dword ptr [track_constant_006ea478]
        fmulp st(1), st(0)
        faddp st(2), st(0)
        fstp st(0)
        jmp L0051ba9c
    L0051ba88:
        fstp st(0)
        fld dword ptr [esi + 0508h]
        fsub dword ptr [esi + 0558h]
        fstp dword ptr [esi + 0508h]
    L0051ba9c:
        fld dword ptr [esi + 0508h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 05h
        jp L0051bab7
        fld dword ptr [track_zero_006ea454]
        jmp L0051bada
    L0051bab7:
        fld dword ptr [esi + 0508h]
        fcomp dword ptr [controller_step_constant_006ed000]
        fnstsw ax
        and eax, 04100h
        jne L0051bad4
        fld dword ptr [controller_step_constant_006ed000]
        jmp L0051bada
    L0051bad4:
        fld dword ptr [esi + 0508h]
    L0051bada:
        fst dword ptr [esi + 0508h]
        fmul dword ptr [audio_fade_step_006ea4cc]
        fld dword ptr [esi + 0558h]
        fmul dword ptr [audio_fade_step_006ea4cc]
        fmulp st(1), st(0)
        fadd st(0), st(1)
        fstp dword ptr [esp + 0ch]
        fstp st(0)
        fld dword ptr [esi + 0438h]
        fmul dword ptr [controller_step_constant_006efb28]
        fstp dword ptr [esp + 018h]
        fld dword ptr [esi + 04d0h]
        fcomp dword ptr [controller_step_constant_006f47b0]
        fnstsw ax
        test ah, 05h
        jp L0051bb95
        fld dword ptr [esi + 0484h]
        fcomp dword ptr [esp + 018h]
        fnstsw ax
        and eax, 04100h
        jne L0051bb95
        fld dword ptr [esi + 04d0h]
        fmul dword ptr [controller_step_constant_006f479c]
        fsubr dword ptr [track_one_006e97d8]
        fld st(0)
        fmulp st(1), st(0)
        fld dword ptr [esi + 0484h]
        fsub dword ptr [esp + 018h]
        fld dword ptr [esi + 0438h]
        fsub dword ptr [esp + 018h]
        fdivp st(1), st(0)
        fcom dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 04100h
        jne L0051bb75
        fstp st(0)
        fld dword ptr [track_one_006e97d8]
    L0051bb75:
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fld dword ptr [esi + 0558h]
        fmul dword ptr [controller_step_constant_006f21d4]
        fmulp st(1), st(0)
        fadd dword ptr [esp + 0ch]
        fstp dword ptr [esp + 0ch]
        fstp st(0)
        fstp st(0)
    L0051bb95:
        mov eax, dword ptr [esp + 014h]
        test byte ptr [eax + 0fh], 01h
        je L0051bba4
        fld dword ptr [eax + 054h]
        jmp L0051bbaa
    L0051bba4:
        fld dword ptr [track_zero_006ea454]
    L0051bbaa:
        fld st(0)
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jne L0051bbd1
        fld dword ptr [esi + 0558h]
        fmul dword ptr [controller_step_constant_006f4778]
        fmul st(0), st(1)
        fadd dword ptr [esp + 0ch]
        fstp dword ptr [esp + 0ch]
    L0051bbd1:
        fstp st(0)
        fld dword ptr [esi + 0558h]
        fdiv dword ptr [esp + 0ch]
        push 00h
        fmul dword ptr [esi + 046ch]
        fstp dword ptr [esi + 055ch]
        call random_uniform_005f56b0
        fmul dword ptr [esi + 046ch]
        add esp, 04h
        fcomp dword ptr [esp + 0ch]
        fnstsw ax
        test ah, 05h
        jp L0051bd12
        push 00h
        call random_uniform_005f56b0
        fmul qword ptr [controller_step_constant_006f4770]
        add esp, 04h
        fadd dword ptr [controller_step_constant_006ea504]
        fst dword ptr [esp + 0ch]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 04100h
        jne L0051bc39
        mov dword ptr [esp + 0ch], 03f800000h
    L0051bc39:
        mov ecx, dword ptr [esi + 056eh]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 08h]
        fld dword ptr [esp + 0ch]
        fadd dword ptr [esp + 010h]
        mov edi, eax
        mov dword ptr [esp + 040h], edi
        fst dword ptr [esp + 028h]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 0100h
        jne L0051bcd3
        mov eax, dword ptr [esi + 056eh]
        mov dword ptr [esi + 0554h], 00h
        mov dword ptr [esp + 028h], 03f800000h
        mov cl, byte ptr [eax + 059bh]
        test cl, cl
        jne L0051bcd3
        push 00h
        mov dword ptr [esp + 04ch], 00h
        mov dword ptr [esp + 050h], 040000000h
        call random_normal_005f56e0
        fsub qword ptr [controller_step_constant_006e9830]
        fld qword ptr [esp + 04ch]
        fxch st(1)
        call crt_x87_pow_006c5c40
        mov ecx, dword ptr [esi + 0438h]
        lea edx, [esi + 0224h]
        fstp dword ptr [esp + 04ch]
        push ecx
        push edx
        call interpolate_track_controller_005677d1
        fmul dword ptr [esp + 054h]
        add esp, 0ch
        fstp dword ptr [esi + 0560h]
    L0051bcd3:
        mov eax, dword ptr [esp + 028h]
        mov ecx, edi
        push eax
        call TrackStepDamage::set_ratio_0054b5a0
        call in_server_005f8890
        test al, al
        je L0051bd07
        mov ecx, dword ptr [esi + 056eh]
        mov al, byte ptr [ecx + 059bh]
        test al, al
        je L0051bd07
        mov edx, dword ptr [esp + 040h]
        mov eax, dword ptr [esp + 014h]
        push edx
        push eax
        call apply_damage_conditions_0052e270
    L0051bd07:
        mov ecx, dword ptr [esi + 056eh]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 0ch]
    L0051bd12:
        mov dword ptr [esi + 0558h], 00h
    L0051bd1c:
        fld dword ptr [esi + 0474h]
        fmul dword ptr [esi + 0554h]
        mov al, byte ptr [esp + 0bh]
        test al, al
        fmul dword ptr [controller_step_constant_006efac4]
        fst dword ptr [esi + 0554h]
        je L0051bdd2
        fcomp dword ptr [server_phase_margin_006f3fe8]
        fnstsw ax
        test ah, 05h
        jp L0051bd64
        push 043160000h
        push 00h
        call write_selected_controller_feedback_00551e10
        add esp, 08h
        pop edi
        pop esi
        mov esp, ebp
        pop ebp
        ret 04h
    L0051bd64:
        fld dword ptr [esi + 0498h]
        fmul dword ptr [track_half_006ea44c]
        fadd dword ptr [esi + 0494h]
        fst dword ptr [esp + 028h]
        fcomp dword ptr [controller_step_constant_006f476c]
        fnstsw ax
        and eax, 04100h
        je L0051bd91
        mov dword ptr [esp + 028h], 045b09000h
    L0051bd91:
        fld dword ptr [esi + 0484h]
        fld dword ptr [model_render_constant_006ecff8]
        fcomp st(1)
        fnstsw ax
        and eax, 04100h
        jne L0051bdb4
        fstp st(0)
        mov dword ptr [esp + 024h], 043960000h
        jmp L0051bdb8
    L0051bdb4:
        fstp dword ptr [esp + 024h]
    L0051bdb8:
        mov eax, dword ptr [esp + 024h]
        mov ecx, dword ptr [esp + 028h]
        push eax
        push ecx
        call write_selected_controller_feedback_00551e10
        add esp, 08h
        pop edi
        pop esi
        mov esp, ebp
        pop ebp
        ret 04h
    L0051bdd2:
        pop edi
        pop esi
        fstp st(0)
        mov esp, ebp
        pop ebp
        ret 04h
    }
}

// Main 0051C0B0, 236 bytes. Keep the aligned scratch region and published callback words.
__declspec(naked) void TrackControllerTime::gap_0051c0b0(std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 08h
        mov eax, dword ptr [esp + 0ch]
        push ebx
        push ebp
        push esi
        mov esi, ecx
        push edi
        sub eax, dword ptr [esi + 0544h]
        mov dword ptr [esp + 01ch], eax
        fild dword ptr [esp + 01ch]
        fmul dword ptr [esi + 0540h]
        fst dword ptr [esp + 01ch]
        fcomp dword ptr [esp + 020h]
        fnstsw ax
        and eax, 04100h
        jne L0051c0ea
        mov ecx, dword ptr [esp + 020h]
        mov dword ptr [esp + 01ch], ecx
    L0051c0ea:
        lea ebx, [esi + 0518h]
        push ebx
        call lock_protected_005f5890
        mov edx, dword ptr [esi + 0514h]
        mov ecx, dword ptr [esi + 050ch]
        add esp, 04h
        lea eax, [esp + 010h]
        mov edi, 02h
    L0051c10e:
        mov ebp, dword ptr [ecx]
        add eax, 04h
        xor ebp, dword ptr [edx]
        add ecx, 04h
        add edx, 04h
        dec edi
        mov dword ptr [eax - 04h], ebp
        jne L0051c10e
        push ebx
        call unlock_protected_005f58a0
        fld qword ptr [esp + 014h]
        fcomp dword ptr [esp + 020h]
        add esp, 04h
        fnstsw ax
        test ah, 05h
        jp L0051c18c
        lea edi, [esi + 0518h]
        push edi
        call lock_protected_005f5890
        mov ecx, dword ptr [esi + 0514h]
        mov esi, dword ptr [esi + 050ch]
        add esp, 04h
        lea eax, [esp + 010h]
        mov edx, 02h
    L0051c15d:
        mov ebx, dword ptr [esi]
        mov ebp, dword ptr [ecx]
        xor ebx, ebp
        add esi, 04h
        mov dword ptr [eax], ebx
        add eax, 04h
        add ecx, 04h
        dec edx
        jne L0051c15d
        push edi
        call unlock_protected_005f58a0
        fld qword ptr [esp + 014h]
        fsubr dword ptr [esp + 020h]
        add esp, 04h
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 08h
        ret 08h
    L0051c18c:
        fld dword ptr [track_zero_006ea454]
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 08h
        ret 08h
    }
}

}
