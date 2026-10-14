#include "startup_audio.h"

namespace nr2003::menus {

using nr2003::graphics::startup_home_005cfd1a;
using nr2003::graphics::startup_chdir_005cfd14;
using nr2003::graphics::startup_open_005cfd0e;
using nr2003::graphics::startup_close_005cfd08;
using nr2003::graphics::startup_free_005cfccc;

__declspec(naked) std::int32_t __cdecl load_sound_banks_00556a50() {
    __asm {
        SUB ESP,08h
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
        XOR ESI,ESI
    label_556a59:
        PUSH ESI
        CALL load_sound_resource_00593ad0
        ADD ESP,04h
        TEST EAX,EAX
        JZ label_556b73
        INC ESI
        CMP ESI,029h
        JL label_556a59
        CALL startup_home_005cfd1a
        PUSH EAX
        CALL startup_chdir_005cfd14
        ADD ESP,04h
        CMP EAX,01h
        JNZ label_556b98
        PUSH offset sound_directory_0074da60
        CALL startup_chdir_005cfd14
        ADD ESP,04h
        CMP EAX,01h
        JNZ label_556b98
        XOR EBX,EBX
        MOV ESI,offset sound_banks_00bf9810 + 030a0h
        MOV dword ptr [ESP + 014h],EBX
    label_556aa8:
        MOV EAX,dword ptr [EBX + tire_bank_filenames_0074d0dc]
        LEA ECX,[ESP + 010h]
        PUSH EAX
        PUSH ECX
        CALL startup_open_005cfd0e
        ADD ESP,08h
        TEST EAX,EAX
        JZ label_556b1b
        MOV EDX,dword ptr [ESP + 010h]
        LEA EBP,[ESI + 0ffffe7e0h]
        PUSH EDX
        MOV ECX,EBP
        CALL read_sound_bank_004ea2d0
        MOV EAX,dword ptr [ESP + 010h]
        PUSH EAX
        CALL startup_close_005cfd08
        MOV EAX,dword ptr [ESI]
        ADD ESP,04h
        XOR EDI,EDI
        TEST EAX,EAX
        JLE label_556b08
        LEA EBX,[ESI + -080h]
    label_556aea:
        MOV ECX,dword ptr [EBX]
        CALL load_sound_sample_004ea050
        CMP EAX,01h
        JNZ label_556b84
        MOV EAX,dword ptr [ESI]
        INC EDI
        ADD EBX,04h
        CMP EDI,EAX
        JL label_556aea
        MOV EBX,dword ptr [ESP + 014h]
    label_556b08:
        PUSH 00h
        PUSH 00h
        PUSH EBP
        CALL create_sound_bank_resource_004ea990
        ADD ESP,0ch
        MOV dword ptr [EBX + sound_bank_resources_00c0150c + 04h],EAX
    label_556b1b:
        ADD ESI,01880h
        ADD EBX,04h
        CMP ESI,offset sound_banks_00bf9810 + 092a0h
        MOV dword ptr [ESP + 014h],EBX
        JL label_556aa8
        LEA ECX,[ESP + 010h]
        PUSH offset engine_sound_filename_0074da68
        PUSH ECX
        CALL startup_open_005cfd0e
        ADD ESP,08h
        TEST EAX,EAX
        JZ label_556b8e
        MOV EDX,dword ptr [ESP + 010h]
        MOV ECX,offset engine_sound_bank_00bf7268
        PUSH EDX
        CALL read_sound_bank_004ea2d0
        MOV EAX,dword ptr [ESP + 010h]
        PUSH EAX
        CALL startup_close_005cfd08
        ADD ESP,04h
        MOV EAX,01h
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,08h
        RET
    label_556b73:
        DEC ESI
        TEST ESI,ESI
        JL label_556b84
    label_556b78:
        PUSH ESI
        CALL release_sound_resource_00593cc0
        ADD ESP,04h
        DEC ESI
        JNS label_556b78
    label_556b84:
        POP EDI
        POP ESI
        POP EBP
        XOR EAX,EAX
        POP EBX
        ADD ESP,08h
        RET
    label_556b8e:
        MOV dword ptr [engine_sound_bank_00bf7268 + 01820h],00h
    label_556b98:
        POP EDI
        POP ESI
        POP EBP
        MOV EAX,01h
        POP EBX
        ADD ESP,08h
        RET
    }
}

__declspec(naked) void __cdecl release_sound_banks_00556bb0() {
    __asm {
        SUB ESP,08h
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
        MOV ESI,028h
    label_556bbc:
        PUSH ESI
        CALL release_sound_resource_00593cc0
        ADD ESP,04h
        DEC ESI
        JNS label_556bbc
        MOV EDI,offset sound_banks_00bf9810 + 01820h
        MOV ESI,offset sound_bank_resources_00c0150c
        MOV dword ptr [ESP + 010h],EDI
        MOV dword ptr [ESP + 014h],ESI
        XOR EBX,EBX
    label_556bdc:
        MOV ECX,dword ptr [ESI]
        CMP ECX,EBX
        JZ label_556bea
        MOV EAX,dword ptr [ECX]
        PUSH 01h
        CALL dword ptr [EAX]
        MOV dword ptr [ESI],EBX
    label_556bea:
        MOV EAX,dword ptr [EDI]
        XOR EBP,EBP
        CMP EAX,EBX
        JLE label_556c88
        ADD EDI,-080h
    label_556bf9:
        MOV ECX,dword ptr [EDI]
        CALL release_sound_sample_004ea030
        MOV ESI,dword ptr [EDI]
        ADD ESI,040h
        MOV EAX,dword ptr [ESI + 014h]
        CMP EAX,EBX
        JZ label_556c18
        PUSH EAX
        CALL startup_free_005cfccc
        ADD ESP,04h
        MOV dword ptr [ESI + 014h],EBX
    label_556c18:
        MOV dword ptr [ESI + 04h],03h
        MOV EAX,dword ptr [ESI + 02ch]
        CMP EAX,EBX
        JZ label_556c32
        PUSH EAX
        CALL startup_free_005cfccc
        ADD ESP,04h
        MOV dword ptr [ESI + 02ch],EBX
    label_556c32:
        MOV dword ptr [ESI + 01ch],03h
        MOV ESI,dword ptr [EDI]
        ADD ESI,070h
        MOV EAX,dword ptr [ESI + 014h]
        CMP EAX,EBX
        JZ label_556c51
        PUSH EAX
        CALL startup_free_005cfccc
        ADD ESP,04h
        MOV dword ptr [ESI + 014h],EBX
    label_556c51:
        MOV dword ptr [ESI + 04h],03h
        MOV EAX,dword ptr [ESI + 02ch]
        CMP EAX,EBX
        JZ label_556c6b
        PUSH EAX
        CALL startup_free_005cfccc
        ADD ESP,04h
        MOV dword ptr [ESI + 02ch],EBX
    label_556c6b:
        MOV ECX,dword ptr [ESP + 010h]
        MOV dword ptr [ESI + 01ch],03h
        INC EBP
        ADD EDI,04h
        CMP EBP,dword ptr [ECX]
        JL label_556bf9
        MOV ESI,dword ptr [ESP + 014h]
        MOV EDI,ECX
    label_556c88:
        ADD ESI,04h
        ADD EDI,01880h
        CMP ESI,offset sound_bank_resources_00c0150c + 014h
        MOV dword ptr [ESP + 014h],ESI
        MOV dword ptr [ESP + 010h],EDI
        JL label_556bdc
        MOV EAX,dword ptr [engine_sound_bank_00bf7268 + 01820h]
        XOR EDI,EDI
        CMP EAX,EBX
        JLE label_556d2b
    label_556cb0:
        MOV ESI,dword ptr [EDI*04h + engine_sound_bank_00bf7268 + 017a0h]
        ADD ESI,040h
        MOV EAX,dword ptr [ESI + 014h]
        CMP EAX,EBX
        JZ label_556ccd
        PUSH EAX
        CALL startup_free_005cfccc
        ADD ESP,04h
        MOV dword ptr [ESI + 014h],EBX
    label_556ccd:
        MOV EBP,03h
        MOV dword ptr [ESI + 04h],EBP
        MOV EAX,dword ptr [ESI + 02ch]
        CMP EAX,EBX
        JZ label_556ce8
        PUSH EAX
        CALL startup_free_005cfccc
        ADD ESP,04h
        MOV dword ptr [ESI + 02ch],EBX
    label_556ce8:
        MOV dword ptr [ESI + 01ch],EBP
        MOV ESI,dword ptr [EDI*04h + engine_sound_bank_00bf7268 + 017a0h]
        ADD ESI,070h
        MOV EAX,dword ptr [ESI + 014h]
        CMP EAX,EBX
        JZ label_556d08
        PUSH EAX
        CALL startup_free_005cfccc
        ADD ESP,04h
        MOV dword ptr [ESI + 014h],EBX
    label_556d08:
        MOV dword ptr [ESI + 04h],EBP
        MOV EAX,dword ptr [ESI + 02ch]
        CMP EAX,EBX
        JZ label_556d1e
        PUSH EAX
        CALL startup_free_005cfccc
        ADD ESP,04h
        MOV dword ptr [ESI + 02ch],EBX
    label_556d1e:
        MOV dword ptr [ESI + 01ch],EBP
        MOV EAX,dword ptr [engine_sound_bank_00bf7268 + 01820h]
        INC EDI
        CMP EDI,EAX
        JL label_556cb0
    label_556d2b:
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,08h
        RET
    }
}

}
