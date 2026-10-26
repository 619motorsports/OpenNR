#include "track_path_startup_state.h"
#include "track_path_geometry.h"
#include "coefficient_loader.h"
#include "track_frame.h"
#include "core/crt_floor.h"
#include "core/crt_startup.h"
#include "core/task_clock_math.h"
#include <intrin.h>

#pragma intrinsic(__stosd, _ReadWriteBarrier)
// Keep bulk clears ordered with the native volatile field stores.

namespace nr::physics {
using namespace nr2003::core;
using nr2003::menus::mem_allocate_005cfce4;

// Main 0050D1D0..0050D1F6.
__declspec(noinline) void __cdecl reset_track_path_status_0050d1d0() {
    *reinterpret_cast<volatile std::uint32_t*>(track_path_field_00b8fa94) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(track_path_field_00b8fa98) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(track_path_field_00b8fa9c) = 0;
    for (unsigned row = 0; row < 3; ++row) {
        *reinterpret_cast<volatile std::uint8_t*>(track_path_status_rows_00b8f830 + row * 80) = 0;
    }
}

#pragma runtime_checks("", off)
// Main 0050D200, 354 bytes. Buffer pointers reload between each ordered DWORD clear pass.
void __cdecl initialize_track_path_scratch_0050d200() {
    using U=std::uint32_t;
    *reinterpret_cast<volatile std::uint8_t*>(track_path_field_00b8fac4)=0;
    *reinterpret_cast<volatile std::uint8_t*>(server_step_selected_00b8fac5)=0;
    *reinterpret_cast<volatile U*>(track_path_field_00b8fad8)=0;
    *reinterpret_cast<volatile U*>(track_path_field_00b8fad4)=0;
    *reinterpret_cast<volatile U*>(track_path_field_00b8fae0)=0;
    *reinterpret_cast<volatile U*>(track_path_field_00b8fadc)=0;
    *reinterpret_cast<volatile std::uint8_t*>(track_path_field_00b8fad2)=0;
    *reinterpret_cast<volatile std::uint8_t*>(track_path_field_00b8fad1)=0;
    *reinterpret_cast<volatile std::uint8_t*>(track_path_field_00b8fad0)=0;
    *reinterpret_cast<volatile U*>(track_pending_second_00b8faf8)=0;
    *reinterpret_cast<volatile U*>(track_pending_first_00b8faf4)=0;
    *reinterpret_cast<volatile U*>(track_path_smooth_time_00749424)=0x40400000u;
    *reinterpret_cast<volatile U*>(track_path_selected_00749428)=0xffffffffu;
    reset_track_path_status_0050d1d0();
    const U clear_size=(*reinterpret_cast<volatile U*>(track_frame_row_00b8faa0)*3u+9u)*8u;
    U buffer=*reinterpret_cast<volatile U*>(track_path_field_00b8fae4);
    _ReadWriteBarrier();
    __stosd(reinterpret_cast<unsigned long*>(buffer),0,clear_size/4u);
    _ReadWriteBarrier();
    buffer=*reinterpret_cast<volatile U*>(track_path_field_00b8fae8);
    _ReadWriteBarrier();
    __stosd(reinterpret_cast<unsigned long*>(buffer),0,clear_size/4u);
    _ReadWriteBarrier();
    buffer=*reinterpret_cast<volatile U*>(track_path_field_00b8faec);
    _ReadWriteBarrier();
    __stosd(reinterpret_cast<unsigned long*>(buffer),0,clear_size/4u);
    _ReadWriteBarrier();
    void* const previous=*reinterpret_cast<void* volatile*>(track_path_field_00b8faf0);
    if(previous) {
        memory_free_005cfccc(previous);
        *reinterpret_cast<volatile U*>(track_path_field_00b8faf0)=0;
    }
    const U allocation_size=*reinterpret_cast<volatile U*>(track_frame_row_00b8faa0)*28u+64u;
    if(mem_allocate_005cfce4(reinterpret_cast<void**>(track_path_field_00b8faf0),allocation_size)!=0) {
        buffer=*reinterpret_cast<volatile U*>(track_path_field_00b8faf0);
        _ReadWriteBarrier();
        __stosd(reinterpret_cast<unsigned long*>(buffer),0,allocation_size/4u);
        _ReadWriteBarrier();
        buffer=*reinterpret_cast<volatile U*>(track_path_field_00b8faf0);
        *reinterpret_cast<volatile U*>(buffer)=100;
    }
    *reinterpret_cast<volatile std::uint16_t*>(track_pending_slots_00b8f20c+13)=0;
    _ReadWriteBarrier();
    __stosd(reinterpret_cast<unsigned long*>(track_pending_short_rows_00b8f3f0),0,0x104);
    _ReadWriteBarrier();
    *reinterpret_cast<volatile U*>(track_pending_slots_00b8f20c)=0;
    *reinterpret_cast<volatile U*>(track_pending_slots_00b8f20c+4)=0;
    *reinterpret_cast<volatile U*>(track_pending_slots_00b8f20c+8)=0;
    *reinterpret_cast<volatile std::uint8_t*>(track_pending_slots_00b8f20c+12)=0;
    _ReadWriteBarrier();
    __stosd(reinterpret_cast<unsigned long*>(track_pending_long_rows_00b8f930),0,0x4a);
    _ReadWriteBarrier();
    format_track_path_status_0050ddb0();
    const U scale=*reinterpret_cast<volatile U*>(&track_surface_scale_0074c36c);
    *reinterpret_cast<volatile U*>(track_path_field_00b8fac8)=scale;
}
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
// Main 0050D370, 52 bytes. Reload the saved scale after the release callback.
void __cdecl release_track_path_scratch_0050d370() {
    void* const scratch=*reinterpret_cast<void* volatile*>(track_path_field_00b8faf0);
    if(scratch)memory_free_005cfccc(scratch);
    const auto scale=*reinterpret_cast<volatile std::uint32_t*>(track_path_field_00b8fac8);
    if(scratch)*reinterpret_cast<volatile std::uint32_t*>(track_path_field_00b8faf0)=0;
    *reinterpret_cast<volatile std::uint32_t*>(&track_surface_scale_0074c36c)=scale;
}

#pragma runtime_checks("", restore)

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
