#include "game_server_track_reset_startup.h"

namespace nr2003::core {
// Main 005A1D30, 176 bytes. Keep native pending arguments and x87 operands.
__declspec(naked) void __cdecl initialize_track_reset_descriptors_005a1d30() {
    __asm {
        push	01h
        push	0ah
        push	03fc90fdbh
        push	041800000h
        push	offset track_reset_descriptor_00e0b65c
        call initialize_track_reset_descriptor_005bea40
        push	01h
        push	0ah
        push	040490fdbh
        push	041800000h
        push	offset track_reset_descriptor_00e0b6a4
        call initialize_track_reset_descriptor_005bea40
        push	00h
        push	09h
        push	041c80000h
        push	044800000h
        push	offset track_reset_descriptor_00e0b640
        call initialize_track_reset_descriptor_005bea40
        mov	eax, dword ptr [offset track_reset_range_006f6edc]
        push	01h
        push	011h
        push	eax
        push	043000000h
        push	offset track_reset_descriptor_00e0b68c
        call initialize_track_reset_descriptor_005bea40
        add	esp, 050h
        push	00h
        push	0ah
        push	046fa0000h
        push	041800000h
        push	offset track_reset_descriptor_00e0b6c0
        call initialize_track_reset_descriptor_005bea40
        push	01h
        push	06h
        push	03f060a92h
        push	043000000h
        push	offset track_reset_descriptor_00e0b6dc
        call initialize_track_reset_descriptor_005bea40
        push	00h
        push	05h
        push	03f800000h
        push	041400000h
        push	offset track_reset_descriptor_00e0b704
        call initialize_track_reset_descriptor_005bea40
        add	esp, 03ch
        ret
    }
}

// NR2003.exe 005A1A70, 19 bytes.
void __cdecl initialize_track_reset_linear_scale_005a1a70() {
    __asm {
        fld dword ptr [network::tapi_phase_numerator_006e97d4]
        fdiv dword ptr [track_reset_range_006f6edc]
        fstp dword ptr [track_reset_scale_00e0b6f4]
    }
}

// NR2003.exe 005A1AD0, 19 bytes.
void __cdecl initialize_track_reset_angular_scale_005a1ad0() {
    __asm {
        fld dword ptr [network::tapi_frame_numerator_006e97dc]
        fdiv dword ptr [track_reset_range_006f6ee0]
        fstp dword ptr [track_reset_scale_00e0b6bc]
    }
}

// Original five-byte startup glue, not another recovered body.
__declspec(naked) void __cdecl start_track_reset_linear_scale_005a1a60() {
    __asm jmp initialize_track_reset_linear_scale_005a1a70
}
__declspec(naked) void __cdecl start_track_reset_angular_scale_005a1ac0() {
    __asm jmp initialize_track_reset_angular_scale_005a1ad0
}
}
