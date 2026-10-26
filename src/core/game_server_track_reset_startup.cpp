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
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
#pragma float_control(except, off)
#pragma fenv_access(off)
#pragma float_control(precise, off)
__declspec(noinline)
void __cdecl initialize_track_reset_linear_scale_005a1a70() {
    const auto numerator = network::tapi_phase_numerator_006e97d4;
    *reinterpret_cast<float*>(track_reset_scale_00e0b6f4) =
        numerator / *reinterpret_cast<const float*>(track_reset_range_006f6edc);
}

// NR2003.exe 005A1AD0, 19 bytes.
__declspec(noinline) void __cdecl initialize_track_reset_angular_scale_005a1ad0() {
    const auto numerator = network::tapi_frame_numerator_006e97dc;
    *reinterpret_cast<float*>(track_reset_scale_00e0b6bc) =
        numerator / *reinterpret_cast<const float*>(track_reset_range_006f6ee0);
}

// Original five-byte startup glue, not another recovered body.
__declspec(noinline) void __cdecl start_track_reset_linear_scale_005a1a60() {
    initialize_track_reset_linear_scale_005a1a70();
}
__declspec(noinline) void __cdecl start_track_reset_angular_scale_005a1ac0() {
    initialize_track_reset_angular_scale_005a1ad0();
}
}
