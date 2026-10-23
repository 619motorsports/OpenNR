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

// Main 0050C8D0, 1193 bytes; retain public argument and callback homes.
__declspec(naked) std::uint32_t __cdecl load_track_paths_0050c8d0(const char*) {
    __asm {
        sub esp, 0x10
        mov edx, offset track_path_track_name_00b8f370
        push ebp
        push esi
        push edi
        mov edi, dword ptr [esp + 0x20]
        mov ebp, 0x1
        mov eax, edi
        sub edx, edi
    path_0050c8e8:
        mov cl, byte ptr [eax]
        mov byte ptr [edx + eax], cl
        inc eax
        test cl, cl
        jne path_0050c8e8
        call track_length_00516e1a
        fmul dword ptr [track_path_density_00b8f814]
        sub esp, 0x8
        fstp qword ptr [esp]
        call crt_floor_006c503f
        call ftol_006c5018
        inc eax
        push edi
        mov dword ptr [track_frame_row_00b8faa0], eax
        call load_ai_coefficients_0050ee70
        add esp, 0xc
        call configure_track_path_model_0050cd80
        mov eax, dword ptr [track_notify_rows_00749378]
        mov dword ptr [eax - 0x4], 0x0
        xor eax, eax
    path_0050c92f:
        mov ecx, dword ptr [track_notify_rows_00749378]
        inc eax
        cmp eax, 0xd
        mov dword ptr [ecx + 4*eax - 0x4], 0x0
        mov byte ptr [eax + track_path_loaded_00b8fa7c-0x1], 0x0
        jl path_0050c92f
        mov edx, dword ptr [track_frame_row_00b8faa0]
        lea esi, [4*edx + 0xc]
        push esi
        push offset track_path_field_00b8faa4
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050c96b
        xor ebp, ebp
    path_0050c96b:
        push esi
        push offset track_path_field_00b8faa8
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050c97f
        xor ebp, ebp
    path_0050c97f:
        push esi
        push offset track_path_field_00b8faac
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050c993
        xor ebp, ebp
    path_0050c993:
        push esi
        push offset track_path_field_00b8fab0
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050c9a7
        xor ebp, ebp
    path_0050c9a7:
        push esi
        push offset track_path_field_00b8fab4
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050c9bb
        xor ebp, ebp
    path_0050c9bb:
        push esi
        push offset track_path_field_00b8fab8
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050c9cf
        xor ebp, ebp
    path_0050c9cf:
        push esi
        push offset track_path_field_00b8fabc
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050c9e3
        xor ebp, ebp
    path_0050c9e3:
        push esi
        push offset track_path_field_00b8fac0
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050c9f7
        xor ebp, ebp
    path_0050c9f7:
        mov eax, dword ptr [track_frame_row_00b8faa0]
        lea esi, [eax + 2*eax + 0x9]
        shl esi, 0x3
        push esi
        push offset track_path_field_00b8fae4
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050ca17
        xor ebp, ebp
    path_0050ca17:
        push esi
        push offset track_path_field_00b8fae8
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        jne path_0050ca2b
        xor ebp, ebp
    path_0050ca2b:
        push esi
        push offset track_path_field_00b8faec
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        je path_0050cd49
        cmp ebp, 0x1
        jne path_0050cd49
        call file_home_directory_005cfd1a
        push eax
        call file_change_directory_005cfd14
        add esp, 0x4
        test eax, eax
        je path_0050cd49
        push offset track_path_directory_0074948c
        call file_change_directory_005cfd14
        add esp, 0x4
        test eax, eax
        je path_0050cd49
        push edi
        call file_change_directory_005cfd14
        add esp, 0x4
        test eax, eax
        je path_0050cd49
        mov dword ptr [model_prepare_scalar_00b8f258], 0x0
        xor esi, esi
    path_0050ca92:
        mov eax, dword ptr [4*esi + track_path_options_0071e7f4]
        test eax, eax
        je path_0050caf9
        mov eax, dword ptr [4*esi + track_path_names_007493f0]
        lea edx, [esp + 0xc]
        sub edx, eax
    path_0050caaa:
        mov cl, byte ptr [eax]
        mov byte ptr [edx + eax], cl
        inc eax
        test cl, cl
        jne path_0050caaa
        lea edi, [esp + 0xc]
        or ecx, -0x1
        xor eax, eax
        push esi
        repne scasb
        mov eax, dword ptr [track_path_extension_00749494]
        lea ecx, [esp + 0x10]
        push ecx
        mov dword ptr [edi - 0x1], eax
        call load_track_path_file_0050c630
        add esp, 0x8
        test eax, eax
        je path_0050caed
        mov edx, dword ptr [track_notify_rows_00749378]
        mov dword ptr [edx + 4*esi], eax
        mov dword ptr [eax], esi
        mov byte ptr [esi + track_path_loaded_00b8fa7c], 0x1
        jmp path_0050caf9
    path_0050caed:
        cmp dword ptr [4*esi + track_path_options_0071e7f4], 0x2
        je path_0050caf9
        xor ebp, ebp
    path_0050caf9:
        inc esi
        cmp esi, 0xd
        jl path_0050ca92
        fld dword ptr [model_prepare_scalar_00b8f258]
        fdiv dword ptr [track_path_divisor_006f40b0]
        mov al, byte ptr [track_path_loaded_00b8fa7c]
        test al, al
        fchs
        fstp dword ptr [model_prepare_scalar_00b8f258]
        je path_0050cba3
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x1]
        test al, al
        je path_0050cba3
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x2]
        test al, al
        je path_0050cba3
        mov eax, dword ptr [track_notify_rows_00749378]
        push 0x0
        mov ecx, dword ptr [eax]
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov ecx, dword ptr [eax]
        push ecx
        mov ecx, dword ptr [eax + 0x8]
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [eax + 0x4]
        push edx
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_frame_row_00b8faa0]
        fstp st(0)
        lea ecx, [8*eax]
        sub ecx, eax
        mov eax, dword ptr [track_notify_rows_00749378]
        mov edx, dword ptr [eax]
        fld dword ptr [edx + 4*ecx]
        fmul dword ptr [track_child_update_speed_bias_006efe48]
        fstp dword ptr [track_reference_00b8fa5c]
        mov ecx, dword ptr [eax + 0x4]
        mov edx, dword ptr [eax + 0x8]
        mov eax, dword ptr [eax]
        push ecx
        push edx
        push eax
        mov ecx, offset track_pair_default_00bd7954
        call build_track_path_spline_00526b90
        test al, al
        jne path_0050cba5
    path_0050cba3:
        xor ebp, ebp
    path_0050cba5:
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x3]
        test al, al
        je path_0050cc17
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x4]
        test al, al
        je path_0050cc17
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x5]
        test al, al
        je path_0050cc17
        mov ecx, dword ptr [track_notify_rows_00749378]
        push 0x0
        mov ecx, dword ptr [ecx + 0xc]
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov edx, dword ptr [eax + 0xc]
        mov ecx, dword ptr [eax + 0x14]
        push edx
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov ecx, dword ptr [eax + 0xc]
        push ecx
        mov ecx, dword ptr [eax + 0x10]
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov edx, dword ptr [eax + 0x10]
        mov ecx, dword ptr [eax + 0x14]
        push edx
        mov edx, dword ptr [eax + 0xc]
        push ecx
        push edx
        mov ecx, offset track_path_field_00bd78bc
        call build_track_path_spline_00526b90
        test al, al
        jne path_0050cc19
    path_0050cc17:
        xor ebp, ebp
    path_0050cc19:
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x6]
        test al, al
        je path_0050cc8c
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x7]
        test al, al
        je path_0050cc8c
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x8]
        test al, al
        je path_0050cc8c
        mov eax, dword ptr [track_notify_rows_00749378]
        push 0x0
        mov ecx, dword ptr [eax + 0x18]
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov ecx, dword ptr [eax + 0x18]
        push ecx
        mov ecx, dword ptr [eax + 0x20]
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov edx, dword ptr [eax + 0x18]
        mov ecx, dword ptr [eax + 0x1c]
        push edx
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov ecx, dword ptr [eax + 0x1c]
        mov edx, dword ptr [eax + 0x20]
        mov eax, dword ptr [eax + 0x18]
        push ecx
        push edx
        push eax
        mov ecx, offset track_path_field_00bd78a0
        call build_track_path_spline_00526b90
        test al, al
        jne path_0050cc8c
        xor ebp, ebp
    path_0050cc8c:
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x9]
        test al, al
        je path_0050ccc2
        mov al, byte ptr [track_path_loaded_00b8fa7c+0xa]
        test al, al
        je path_0050ccc2
        mov eax, dword ptr [track_notify_rows_00749378]
        mov ecx, dword ptr [eax]
        push ecx
        mov ecx, dword ptr [eax + 0x28]
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [eax + 0x24]
        push edx
        call derive_track_path_distance_0050b8e0
        fstp st(0)
    path_0050ccc2:
        mov al, byte ptr [track_path_loaded_00b8fa7c]
        test al, al
        je path_0050ccfb
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x9]
        test al, al
        je path_0050ccfb
        mov al, byte ptr [track_path_loaded_00b8fa7c+0xa]
        test al, al
        je path_0050ccfb
        mov eax, dword ptr [track_notify_rows_00749378]
        mov ecx, dword ptr [eax + 0x24]
        mov edx, dword ptr [eax + 0x28]
        mov eax, dword ptr [eax]
        push ecx
        push edx
        push eax
        mov ecx, offset track_path_field_00bd7878
        call build_track_path_spline_00526b90
        test al, al
        jne path_0050ccfd
    path_0050ccfb:
        xor ebp, ebp
    path_0050ccfd:
        mov al, byte ptr [track_path_loaded_00b8fa7c+0xc]
        test al, al
        je path_0050cd49
        mov al, byte ptr [track_path_loaded_00b8fa7c+0x9]
        test al, al
        je path_0050cd49
        mov al, byte ptr [track_path_loaded_00b8fa7c+0xa]
        test al, al
        je path_0050cd49
        mov ecx, dword ptr [track_notify_rows_00749378]
        push 0x0
        mov ecx, dword ptr [ecx + 0x30]
        call derive_track_path_distance_0050b8e0
        mov eax, dword ptr [track_notify_rows_00749378]
        fstp st(0)
        mov edx, dword ptr [eax + 0x24]
        mov ecx, dword ptr [eax + 0x28]
        push edx
        mov edx, dword ptr [eax + 0x30]
        push ecx
        push edx
        mov ecx, offset track_path_field_00bd7988
        call build_track_path_spline_00526b90
        test al, al
        jne path_0050cd59
    path_0050cd49:
        xor ebp, ebp
        call release_track_paths_0050d050
        pop edi
        mov eax, ebp
        pop esi
        pop ebp
        add esp, 0x10
        ret
    path_0050cd59:
        test ebp, ebp
        jne path_0050cd6b
        call release_track_paths_0050d050
        pop edi
        mov eax, ebp
        pop esi
        pop ebp
        add esp, 0x10
        ret
    path_0050cd6b:
        call initialize_track_path_scratch_0050d200
        pop edi
        mov eax, ebp
        pop esi
        pop ebp
        add esp, 0x10
        ret
    }
}

// Main 0050D050, 374 bytes; retain public argument and callback homes.
__declspec(naked) void __cdecl release_track_paths_0050d050() {
    __asm {
        push ebx
        push esi
        call release_track_path_scratch_0050d370
        mov ecx, offset track_pair_default_00bd7954
        call TrackPathSpline::release_00526b70
        mov ecx, offset track_path_field_00bd78bc
        call TrackPathSpline::release_00526b70
        mov ecx, offset track_path_field_00bd78a0
        call TrackPathSpline::release_00526b70
        mov ecx, offset track_path_field_00bd7878
        call TrackPathSpline::release_00526b70
        mov ecx, offset track_path_field_00bd7988
        call TrackPathSpline::release_00526b70
        mov eax, dword ptr [track_path_field_00b8faa4]
        xor ebx, ebx
        cmp eax, ebx
        je path_0050d09d
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d09d:
        mov eax, dword ptr [track_path_field_00b8faa8]
        mov dword ptr [track_path_field_00b8faa4], ebx
        cmp eax, ebx
        je path_0050d0b5
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d0b5:
        mov eax, dword ptr [track_path_field_00b8faac]
        mov dword ptr [track_path_field_00b8faa8], ebx
        cmp eax, ebx
        je path_0050d0cd
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d0cd:
        mov eax, dword ptr [track_path_field_00b8fab0]
        mov dword ptr [track_path_field_00b8faac], ebx
        cmp eax, ebx
        je path_0050d0e5
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d0e5:
        mov eax, dword ptr [track_path_field_00b8fab4]
        mov dword ptr [track_path_field_00b8fab0], ebx
        cmp eax, ebx
        je path_0050d0fd
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d0fd:
        mov eax, dword ptr [track_path_field_00b8fab8]
        mov dword ptr [track_path_field_00b8fab4], ebx
        cmp eax, ebx
        je path_0050d115
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d115:
        mov eax, dword ptr [track_path_field_00b8fabc]
        mov dword ptr [track_path_field_00b8fab8], ebx
        cmp eax, ebx
        je path_0050d12d
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d12d:
        mov eax, dword ptr [track_path_field_00b8fac0]
        mov dword ptr [track_path_field_00b8fabc], ebx
        cmp eax, ebx
        je path_0050d145
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d145:
        mov eax, dword ptr [track_path_field_00b8fae4]
        mov dword ptr [track_path_field_00b8fac0], ebx
        cmp eax, ebx
        je path_0050d15d
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d15d:
        mov eax, dword ptr [track_path_field_00b8fae8]
        mov dword ptr [track_path_field_00b8fae4], ebx
        cmp eax, ebx
        je path_0050d175
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d175:
        mov eax, dword ptr [track_path_field_00b8faec]
        mov dword ptr [track_path_field_00b8fae8], ebx
        cmp eax, ebx
        je path_0050d18d
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_0050d18d:
        mov dword ptr [track_path_field_00b8faec], ebx
        mov esi, 0xc
    path_0050d198:
        cmp byte ptr [esi + track_path_loaded_00b8fa7c], bl
        je path_0050d1c0
        mov eax, dword ptr [track_notify_rows_00749378]
        mov ecx, dword ptr [eax + 4*esi]
        push ecx
        call delete_track_path_0050c8b0
        mov edx, dword ptr [track_notify_rows_00749378]
        mov byte ptr [esi + track_path_loaded_00b8fa7c], bl
        add esp, 0x4
        mov dword ptr [edx + 4*esi], ebx
    path_0050d1c0:
        dec esi
        jns path_0050d198
        pop esi
        pop ebx
        ret
    }
}

}
