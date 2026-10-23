#include "track_path_startup_state.h"
#include "track_path_geometry.h"
#include "coefficient_loader.h"
#include "track_frame.h"
#include "core/crt_floor.h"
#include "core/crt_startup.h"
#include "core/task_clock_math.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::menus::mem_allocate_005cfce4;

// Main 0050D1D0..0050D1F6.
void __cdecl reset_track_path_status_0050d1d0() {
    *reinterpret_cast<volatile std::uint32_t*>(track_path_field_00b8fa94) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(track_path_field_00b8fa98) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(track_path_field_00b8fa9c) = 0;
    for (unsigned row = 0; row < 3; ++row) {
        *reinterpret_cast<volatile std::uint8_t*>(track_path_status_rows_00b8f830 + row * 80) = 0;
    }
}

// Main 0050D200, 354 bytes; retain public argument and callback homes.
__declspec(naked) void __cdecl initialize_track_path_scratch_0050d200() {
    __asm {
        push ebx
        push esi
        xor ebx, ebx
        push edi
        mov byte ptr [track_path_field_00b8fac4], bl
        mov byte ptr [server_step_selected_00b8fac5], bl
        mov dword ptr [track_path_field_00b8fad8], ebx
        mov dword ptr [track_path_field_00b8fad4], ebx
        mov dword ptr [track_path_field_00b8fae0], ebx
        mov dword ptr [track_path_field_00b8fadc], ebx
        mov byte ptr [track_path_field_00b8fad2], bl
        mov byte ptr [track_path_field_00b8fad1], bl
        mov byte ptr [track_path_field_00b8fad0], bl
        mov dword ptr [track_pending_second_00b8faf8], ebx
        mov dword ptr [track_pending_first_00b8faf4], ebx
        mov dword ptr [track_path_smooth_time_00749424], 0x40400000
        mov dword ptr [track_path_selected_00749428], 0xffffffff
        call reset_track_path_status_0050d1d0
        mov eax, dword ptr [track_frame_row_00b8faa0]
        mov edi, dword ptr [track_path_field_00b8fae4]
        lea edx, [eax + 2*eax + 0x9]
        xor eax, eax
        shl edx, 0x3
        mov ecx, edx
        mov esi, ecx
        shr ecx, 0x2
        rep stosd
        mov ecx, esi
        and ecx, 0x3
        rep stosb
        mov edi, dword ptr [track_path_field_00b8fae8]
        mov ecx, edx
        xor eax, eax
        shr ecx, 0x2
        rep stosd
        mov ecx, esi
        and ecx, 0x3
        rep stosb
        mov edi, dword ptr [track_path_field_00b8faec]
        mov ecx, edx
        xor eax, eax
        shr ecx, 0x2
        rep stosd
        mov ecx, edx
        and ecx, 0x3
        rep stosb
        mov eax, dword ptr [track_path_field_00b8faf0]
        cmp eax, ebx
        je path_0050d2c8
        push eax
        call memory_free_005cfccc
        add esp, 0x4
        mov dword ptr [track_path_field_00b8faf0], ebx
    path_0050d2c8:
        mov eax, dword ptr [track_frame_row_00b8faa0]
        lea ecx, [8*eax]
        sub ecx, eax
        lea esi, [4*ecx + 0x40]
        push esi
        push offset track_path_field_00b8faf0
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        je path_0050d312
        mov edi, dword ptr [track_path_field_00b8faf0]
        mov ecx, esi
        mov edx, ecx
        xor eax, eax
        shr ecx, 0x2
        rep stosd
        mov ecx, edx
        and ecx, 0x3
        rep stosb
        mov eax, dword ptr [track_path_field_00b8faf0]
        mov dword ptr [eax], 0x64
    path_0050d312:
        mov ecx, 0x104
        xor eax, eax
        mov edi, offset track_pending_short_rows_00b8f3f0
        mov word ptr [track_pending_slots_00b8f20c+0xd], bx
        rep stosd
        xor ecx, ecx
        mov edi, offset track_pending_long_rows_00b8f930
        mov dword ptr [track_pending_slots_00b8f20c], ecx
        mov dword ptr [track_pending_slots_00b8f20c+0x4], ecx
        mov dword ptr [track_pending_slots_00b8f20c+0x8], ecx
        mov byte ptr [track_pending_slots_00b8f20c+0xc], cl
        mov ecx, 0x4a
        rep stosd
        call format_track_path_status_0050ddb0
        mov edx, dword ptr [track_surface_scale_0074c36c]
        pop edi
        pop esi
        mov dword ptr [track_path_field_00b8fac8], edx
        pop ebx
        ret
    }
}

// Main 0050D370, 52 bytes; retain public argument and callback homes.
__declspec(naked) void __cdecl release_track_path_scratch_0050d370() {
    __asm {
        mov eax, dword ptr [track_path_field_00b8faf0]
        test eax, eax
        je path_0050d397
        push eax
        call memory_free_005cfccc
        mov eax, dword ptr [track_path_field_00b8fac8]
        add esp, 0x4
        mov dword ptr [track_path_field_00b8faf0], 0x0
        mov dword ptr [track_surface_scale_0074c36c], eax
        ret
    path_0050d397:
        mov ecx, dword ptr [track_path_field_00b8fac8]
        mov dword ptr [track_surface_scale_0074c36c], ecx
        ret
    }
}

// Main 0050DDB0, 152 bytes; retain public argument and callback homes.
__declspec(naked) void __cdecl format_track_path_status_0050ddb0() {
    __asm {
        push ecx
        mov eax, dword ptr [track_frame_row_00b8faa0]
        mov edx, dword ptr [track_path_field_00b8faf0]
        lea ecx, [8*eax]
        sub ecx, eax
        fld dword ptr [edx + 4*ecx]
        fmul dword ptr [track_child_update_speed_bias_006efe48]
        fld dword ptr [controller_step_constant_006f21d4]
        fmul st, st(1)
        call ftol_006c5018
        lea ecx, [eax + 2*eax]
        mov edx, offset track_path_none_0074953c
        lea ecx, [ecx + 4*ecx]
        shl ecx, 0x2
        // Keep the native zero ESP displacement.
        _emit 0x89
        _emit 0x4c
        _emit 0x24
        _emit 0x0
        mov ecx, dword ptr [track_path_selected_00749428]
        // Keep the native zero ESP displacement.
        _emit 0xda
        _emit 0x64
        _emit 0x24
        _emit 0x0
        test ecx, ecx
        jl path_0050de02
        mov edx, dword ptr [4*ecx + track_path_names_007493f0]
    path_0050de02:
        sub esp, 0x8
        fstp qword ptr [esp]
        fld dword ptr [track_path_smooth_time_00749424]
        push eax
        push edx
        push ecx
        sub esp, 0x8
        fstp qword ptr [esp]
        push offset track_path_status_format_00749544
        push offset track_path_status_00b8f268
        call format_006c4f81
        add esp, 0x24
        xor eax, eax
    path_0050de2b:
        mov cl, byte ptr [eax + track_path_status_00b8f268]
        mov byte ptr [eax + track_path_selected_status_00b8f8d0], cl
        inc eax
        test cl, cl
        jne path_0050de2b
        mov dword ptr [track_path_field_00b8fa9c], offset track_path_selected_status_00b8f8d0
        pop ecx
        ret
    }
}

}
