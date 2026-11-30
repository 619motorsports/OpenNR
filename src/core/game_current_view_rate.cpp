#include "game_current_view_rate.h"

#include "crt_integer_math.h"
#include "game_main.h"
#include "network/model_auxiliary_math.h"
#include "network/session_transition.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error The current-view rate routines require x86 MS inline assembly.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
#include "recorded_model_activation.h"
#include "session_model_geometry.h"
#define VIEW_NAMESPACE nr2003::server
#define VIEW_EDITION(main, server) server
#else
#include "menus/sound_curves.h"
#include "network/communication.h"
#include "network/socket_service.h"
#include "physics/track_initialization.h"
#include "vehicle_state_startup.h"
#define VIEW_NAMESPACE nr2003::core
#define VIEW_EDITION(main, server) main
namespace nr2003::network {
extern std::uint8_t session_transition_destroyed_00c5c279;
}
#endif

#define VIEW_ROWS VIEW_EDITION(current_view_rows_00ebbd28, current_view_rows_00ebad98)
#define VIEW_SELECTOR VIEW_EDITION(current_view_selector_00ebbd78, current_view_selector_00ebade8)
#define VIEW_EPOCH VIEW_EDITION(current_view_epoch_00ebbd04, current_view_epoch_00ebad74)
#define VIEW_PRIMARY VIEW_EDITION(current_view_rate_primary_00ebbd7c, current_view_rate_primary_00ebadec)
#define VIEW_SECONDARY VIEW_EDITION(current_view_rate_secondary_00ebbd80, current_view_rate_secondary_00ebadf0)
#define VIEW_VALID VIEW_EDITION(current_view_rate_valid_00ebbd84, current_view_rate_valid_00ebadf4)
#define VIEW_ZERO VIEW_EDITION(track_zero_006ea454, session_zero_006e9454)
#define VIEW_ONE VIEW_EDITION(track_one_006e97d8, session_one_006e87d8)
#define VIEW_NEGATIVE_ONE VIEW_EDITION(exponential_curve_negative_one_006ea4a8, bank_negative_one_006e94a8)
#define VIEW_SELECTED VIEW_EDITION(selected_current_view_row_005b9e70, selected_current_view_row_005b9980)
#define VIEW_OTHER VIEW_EDITION(other_current_view_row_005b9e90, other_current_view_row_005b99a0)
#define VIEW_TICK_DELTA VIEW_EDITION(difference10_005ceb90, difference10_005ce6a0)
#define VIEW_TIMESTAMP VIEW_EDITION(rdtsc_005cfcfc, rdtsc_005cf80c)
#define VIEW_CAMERA_SELECTED VIEW_EDITION(selected_row_0056b720, selected_row_0056b230)
#define VIEW_CAMERA_READY VIEW_EDITION(background_view_snapshot_ready_0056b710, background_view_snapshot_ready_0056b220)
#define VIEW_EPOCH_MATCH VIEW_EDITION(matches_005ba080, matches_005b9b90)
#define VIEW_EPOCH_STAMP VIEW_EDITION(stamp_005ba070, stamp_005b9b80)
#define VIEW_DIRECT_SELECTED VIEW_EDITION(selected_row_direct_005ba150, selected_row_direct_005b9c60)
#define VIEW_ROW_TRANSFORM VIEW_EDITION(network::transform_auxiliary_snapshot_005f5c10, network::transform_auxiliary_snapshot_005f5720)
#define VIEW_TASK_RATE VIEW_EDITION(network::task_rate_005f7c50, task_get_rate_005f7760)
#define VIEW_ROW_PI VIEW_EDITION(track_constant_006e97f8, snapshot_pi_006e87f8)
#define VIEW_ROW_NEGATIVE_PI VIEW_EDITION(track_constant_006f4638, snapshot_negative_pi_006f3638)
#define VIEW_ROW_TURN32 VIEW_EDITION(auxiliary_turn_006ee484, snapshot_turn_006ed484)
#define VIEW_ROW_TURN64 VIEW_EDITION(track_constant_006efb78, snapshot_turn_006eeb78)

#pragma runtime_checks("", off)

namespace VIEW_NAMESPACE {

#if defined(NR2003_SERVER_FOREGROUND)
using core::divide_signed64_006c6b50;
using model_bank_property_detail::bank_negative_one_006e94a8;
std::int32_t __cdecl difference10_005ce6a0(std::uint32_t, std::uint32_t);
std::int32_t __cdecl task_get_rate_005f7760();
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
using menus::exponential_curve_negative_one_006ea4a8;
using network::difference10_005ceb90;
using nr::physics::track_constant_006e97f8;
using nr::physics::track_constant_006efb78;
using nr::physics::track_constant_006f4638;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
#endif

std::uint8_t __fastcall VIEW_CAMERA_READY(const void*);

namespace {

enum : unsigned {
    row_stride = sizeof(current_view_rate::Row),
    stamp_high = offsetof(current_view_rate::Row, timestamp_high),
    row_tick = offsetof(current_view_rate::Row, tick),
    row_tail = offsetof(current_view_rate::Row, comparison),
    tail_size = row_stride - row_tail,
    first_generation = offsetof(CurrentViewEpoch, generation),

    // Local homes measured from ESP before the saved registers. The tick
    // difference and then the rounded elapsed time use the same dword home.
    elapsed32_home = 0,
    elapsed64_home = 4,
    interval64_home = 12,
    frame_size = 20,
    row_saves = 8,    // ESI, EDI
    match_saves = 8,  // EBX, EBP (only after a matching comparison)
    early_tick = elapsed32_home + row_saves + match_saves,
    early_elapsed = elapsed64_home + row_saves + match_saves,
    early_interval = interval64_home + row_saves + match_saves,
    late_elapsed = elapsed64_home + row_saves,
    late_interval = interval64_home + row_saves,
    divide_args = 16,
};

enum : unsigned {
    camera_kind = offsetof(CurrentViewCamera, kind),
    camera_row = offsetof(CurrentViewCamera, rows),
    camera_other_row = camera_row + sizeof(current_view_rate::CameraRow),
    camera_presented = offsetof(CurrentViewCamera, presented),
    interpolation_frame = 0x18,
    interpolation_factor = interpolation_frame + 0x0c, // ESI, EDI, return address
    vector_factor = interpolation_factor + 4,          // saved EBX
    server_transition_destroyed_offset = 0x00c5b2e9 - 0x00760000,
};

enum : unsigned {
    snapshot_interpolation = offsetof(CurrentViewSnapshotOwner, interpolation),
    snapshot_stride = sizeof(current_view_rate::SnapshotRow),
    snapshot_first = 0xf4, // Relative to the adjusted interpolation receiver.
    snapshot_second = snapshot_first + snapshot_stride,
    snapshot_output = snapshot_second + snapshot_stride,
    snapshot_outer_first = snapshot_interpolation + snapshot_first,
    snapshot_outer_output = snapshot_interpolation + snapshot_output,
    snapshot_selected_slot = 0x18,
    snapshot_phase_rates = 0x50,
    snapshot_frame = 0x28,
    snapshot_call_args = 0x10, // Four cdecl arguments to the transform worker.
    snapshot_saved_receiver = 0x10, // Four saved registers above the local frame.
    snapshot_products = 0x2c, // Three rounded dwords for each vector.
    snapshot_factor = snapshot_frame + snapshot_saved_receiver + 4,
};
static_assert(snapshot_stride == 4 * ((1 << 6) - 1));

// Paired image bytes. The scalar wraps use a different precision for the
// step than the phase reduction, and the midpoint tests use binary32 bounds.
const std::uint32_t snapshot_negative_midpoint = 0xbfc90fdb; // 006F59CC / 006F49CC
const std::uint32_t snapshot_positive_midpoint = 0x3fc90fdb; // 006EE480 / 006ED480
const std::uint64_t snapshot_inverse_turn = 0x3fc45f306dc9d611ULL; // 006F7598 / 006F6598
#if defined(NR2003_SERVER_FOREGROUND)
const std::uint64_t snapshot_pi_006e87f8 = 0x400921fb54441c5fULL;
const std::uint64_t snapshot_negative_pi_006f3638 = 0xc00921fb54441c5fULL;
const std::uint32_t snapshot_turn_006ed484 = 0x40c90fdb;
const std::uint64_t snapshot_turn_006eeb78 = 0x401921fb54441c5fULL;
#endif

} // namespace

// The reader passes its rounded binary32 stack value and consumes signed AL.
// Keep the separate x87 loads and status tests, including the unordered path.
__declspec(naked) std::int8_t __cdecl
VIEW_EDITION(classify_playback_scalar_0059a900, classify_playback_scalar_0059a410)(float) {
    __asm {
        fld dword ptr [esp + 4]
        fcomp dword ptr [VIEW_ZERO]
        fnstsw ax
        test ah, 44h
        jp compare_one
        xor al, al
        ret
    compare_one:
        fld dword ptr [esp + 4]
        fcomp dword ptr [VIEW_ONE]
        fnstsw ax
        and eax, 100h
        jne compare_negative_one
        mov al, 2
        ret
    compare_negative_one:
        fld dword ptr [esp + 4]
        fcomp dword ptr [VIEW_NEGATIVE_ONE]
        fnstsw ax
        test ah, 41h
        jp compare_zero_again
        mov al, 0feh
        ret
    compare_zero_again:
        fld dword ptr [esp + 4]
        fcomp dword ptr [VIEW_ZERO]
        fnstsw ax
        and eax, 4100h
        jne negative_fraction
        mov al, 1
        ret
    negative_fraction:
        or al, -1
        ret
    }
}

// Each accessor reloads the selector. The selected accessor also leaves EDX
// intact: refresh keeps the preceding other-row pointer there across the call.
__declspec(naked) volatile current_view_rate::Row* __cdecl VIEW_SELECTED() {
    __asm {
        mov ecx, dword ptr [VIEW_SELECTOR]
        lea eax, [ecx + 4*ecx]
        shl eax, 3
        sub eax, ecx
        add eax, offset VIEW_ROWS
        ret
    }
}

__declspec(naked) volatile current_view_rate::Row* __cdecl VIEW_OTHER() {
    __asm {
        mov eax, dword ptr [VIEW_SELECTOR]
        lea ecx, [eax + 4*eax]
        shl ecx, 3
        sub ecx, eax
        mov eax, offset VIEW_ROWS + row_stride
        sub eax, ecx
        ret
    }
}

// Camera row stride is 32 bytes. Merge keeps both ECX and EDX live here.
__declspec(naked) current_view_rate::CameraRow* __thiscall
CurrentViewCamera::VIEW_CAMERA_SELECTED() {
    __asm {
        mov eax, dword ptr [VIEW_SELECTOR]
        shl eax, 5
        lea eax, [eax + ecx + camera_row]
        ret
    }
}

__declspec(naked) current_view_rate::CameraSample* __thiscall
CurrentViewCamera::VIEW_EDITION(presented_row_0056b730, presented_row_0056b240)() {
    __asm {
        push esi
        mov esi, ecx
        call CurrentViewEpoch::VIEW_EPOCH_MATCH
        test al, al
        je use_selected
        lea eax, [esi + camera_presented]
        pop esi
        ret
    use_selected:
        mov ecx, esi
        pop esi
        jmp CurrentViewCamera::VIEW_CAMERA_SELECTED
    }
}

// Main 0056B750..0056B89C / Server 0056B260..0056B3AC. For each vector,
// round the third delta before multiplying, and all products before adding
// the other row. The second vector also reuses the caller's factor home.
__declspec(naked) void __thiscall
CurrentViewCamera::VIEW_EDITION(interpolate_0056b750, interpolate_0056b260)(float) {
    __asm {
        sub esp, interpolation_frame
        push esi
        push edi
        mov esi, ecx
        call CurrentViewEpoch::VIEW_EPOCH_MATCH
        test al, al
        je finish_interpolation
        mov edi, dword ptr [VIEW_SELECTOR]
        mov edx, esi
        shl edi, 5
        sub edx, edi
        fld dword ptr [edi + esi + camera_row]
        fsub dword ptr [edx + camera_other_row]
        add edx, camera_other_row
        fmul dword ptr [esp + interpolation_factor]
        fadd dword ptr [edx]
        fstp dword ptr [esi + camera_presented]
        cmp dword ptr [esi + camera_kind], 10h
        jne clear_vectors

        fld dword ptr [edi + esi + camera_row + 4]
        fsub dword ptr [edx + 4]
        fld dword ptr [edi + esi + camera_row + 8]
        fsub dword ptr [edx + 8]
        lea eax, [edx + 4]
        lea ecx, [esp + 14h]
        fld dword ptr [edi + esi + camera_row + 0ch]
        fsub dword ptr [eax + 8]
        mov dword ptr [esp + 0ch], eax
        lea eax, [esi + camera_presented + 4]
        push ebx
        mov dword ptr [esp + 0ch], ecx
        mov dword ptr [esp + 14h], eax
        fstp dword ptr [esp + 20h]
        fxch st(1)
        fmul dword ptr [esp + vector_factor]
        fstp dword ptr [esp + 18h]
        fmul dword ptr [esp + vector_factor]
        fstp dword ptr [esp + 1ch]
        fld dword ptr [esp + 20h]
        fmul dword ptr [esp + vector_factor]
        fstp dword ptr [esp + 20h]
        mov eax, dword ptr [esp + 14h]
        mov ebx, dword ptr [esp + 10h]
        mov ecx, dword ptr [esp + 0ch]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [ebx + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]

        fld dword ptr [edi + esi + camera_row + 10h]
        fsub dword ptr [edx + 10h]
        fld dword ptr [edi + esi + camera_row + 14h]
        lea ecx, [edi + esi + camera_row + 10h]
        lea eax, [edx + 10h]
        add esi, camera_presented + 10h
        mov dword ptr [esp + 14h], eax
        fsub dword ptr [eax + 4]
        fld dword ptr [ecx + 8]
        fsub dword ptr [eax + 8]
        lea ecx, [esp + 18h]
        mov dword ptr [esp + 10h], esi
        fstp dword ptr [esp + 20h]
        fxch st(1)
        fmul dword ptr [esp + vector_factor]
        fstp dword ptr [esp + 18h]
        fmul dword ptr [esp + vector_factor]
        fstp dword ptr [esp + 1ch]
        fld dword ptr [esp + 20h]
        fmul dword ptr [esp + vector_factor]
        mov dword ptr [esp + vector_factor], ecx
        fstp dword ptr [esp + 20h]
        mov eax, dword ptr [esp + 10h]
        mov ebx, dword ptr [esp + 14h]
        mov ecx, dword ptr [esp + vector_factor]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [ebx + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
        pop ebx
        pop edi
        pop esi
        add esp, interpolation_frame
        ret 4

    clear_vectors:
        xor eax, eax
        mov dword ptr [esi + camera_presented + 4], eax
        mov dword ptr [esi + camera_presented + 8], eax
        mov dword ptr [esi + camera_presented + 0ch], eax
        mov dword ptr [esi + camera_presented + 10h], eax
        mov dword ptr [esi + camera_presented + 14h], eax
        mov dword ptr [esi + camera_presented + 18h], eax
    finish_interpolation:
        pop edi
        pop esi
        add esp, interpolation_frame
        ret 4
    }
}

// The transition merge caller uses these predicates for model-view flags.
__declspec(naked) bool __cdecl
VIEW_EDITION(camera_kind_allows_flag_02_0056bb00, camera_kind_allows_flag_02_0056b610)(std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        cmp eax, 0ah
        je kind_matches
        cmp eax, 4
        je kind_matches
        cmp eax, 5
        je kind_matches
        cmp eax, 0dh
        je kind_matches
        xor eax, eax
        ret
    kind_matches:
        mov eax, 1
        ret
    }
}

__declspec(naked) bool __cdecl
VIEW_EDITION(camera_kind_clears_flag_20_0056bb30, camera_kind_clears_flag_20_0056b640)(std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        cmp eax, 0ah
        je kind_matches
        cmp eax, 0eh
        je kind_matches
        cmp eax, 0bh
        je kind_matches
        cmp eax, 0fh
        je kind_matches
        xor eax, eax
        ret
    kind_matches:
        mov eax, 1
        ret
    }
}

__declspec(naked) std::uint32_t __cdecl
VIEW_EDITION(rotate_current_view_005b9eb0, rotate_current_view_005b99c0)() {
    __asm {
        mov eax, dword ptr [VIEW_SELECTOR]
        xor eax, 1
        mov dword ptr [VIEW_SELECTOR], eax
        mov eax, dword ptr [VIEW_EPOCH]
        inc eax
        mov dword ptr [VIEW_EPOCH], eax
        ret
    }
}

// Main 005B9ED0..005BA066 / Server 005B99E0..005B9B76. The x87 operand
// widths and valid-byte store position are observable with pending exceptions.
__declspec(naked) void __cdecl
VIEW_EDITION(refresh_current_view_rate_005b9ed0, refresh_current_view_rate_005b99e0)() {
    __asm {
        sub esp, frame_size
        mov byte ptr [VIEW_VALID], 0
        push esi
        push edi
        call VIEW_OTHER
        mov edi, eax
        add edi, row_tail
        call VIEW_SELECTED
        mov esi, eax
        mov ecx, tail_size
        add esi, row_tail
        xor eax, eax
        rep cmpsb
        jne restore_rows

        // E = selected timestamp - counter, wrapping in 64 bits. Fetch the
        // row pointer before calling the counter and read its dwords after it.
        push ebx
        push ebp
        call VIEW_SELECTED
        mov esi, eax
        call VIEW_TIMESTAMP
        mov ebp, dword ptr [esi]
        mov ebx, dword ptr [esi + stamp_high]
        sub ebp, eax
        sbb ebx, edx
        mov dword ptr [esp + early_elapsed], ebp
        mov dword ptr [esp + early_elapsed + 4], ebx

        // D = selected timestamp - other timestamp, in native dword order.
        call VIEW_OTHER
        mov edx, eax
        call VIEW_SELECTED
        mov esi, dword ptr [eax]
        mov ecx, dword ptr [edx]
        mov edi, dword ptr [eax + stamp_high]
        mov eax, dword ptr [edx + stamp_high]
        sub esi, ecx
        sbb edi, eax
        mov dword ptr [esp + early_interval], esi
        mov dword ptr [esp + early_interval + 4], edi

        call VIEW_OTHER
        mov ecx, dword ptr [eax + row_tick]
        push ecx
        call VIEW_SELECTED
        mov edx, dword ptr [eax + row_tick]
        push edx
        call VIEW_TICK_DELTA
        add esp, 8
        mov dword ptr [esp + early_tick], eax

        // Clamp E against D / -8 first, then against wrapping D + D / 8.
        // All divider arguments are signed qwords; compare signed high dwords
        // before comparing unsigned low dwords.
        push -1
        push -8
        push edi
        push esi
        call divide_signed64_006c6b50
        cmp ebx, edx
        jg upper_bound
        jl clamp_elapsed
        cmp ebp, eax
        jb clamp_elapsed
    upper_bound:
        push 0
        push 8
        push edi
        push esi
        call divide_signed64_006c6b50
        add eax, esi
        adc edx, edi
        cmp ebx, edx
        jl elapsed_ready
        jg clamp_elapsed
        cmp ebp, eax
        jbe elapsed_ready
    clamp_elapsed:
        mov dword ptr [esp + early_elapsed], eax
        mov dword ptr [esp + early_elapsed + 4], edx
    elapsed_ready:
        mov eax, dword ptr [esp + early_tick]
        pop ebp
        test eax, eax
        pop ebx
        jle check_negative_tick
        cmp eax, 32
        jg reject_positive_tick

        // Round E to binary32, then store 1 - E32 / D. Prepare the signed
        // integer divisor |d| without performing the call before this store.
        fild qword ptr [esp + late_elapsed]
        cdq
        fstp dword ptr [esp + elapsed32_home + row_saves]
        fild qword ptr [esp + late_interval]
        push edx
        push eax
        push edi
        push esi
        fdivr dword ptr [esp + elapsed32_home + row_saves + divide_args]
        fsubr dword ptr [VIEW_ONE]
        fstp dword ptr [VIEW_PRIMARY]
        call divide_signed64_006c6b50
        mov dword ptr [esp + late_interval], eax
        mov dword ptr [esp + late_interval + 4], edx
        fild qword ptr [esp + late_interval]
        pop edi
        mov byte ptr [VIEW_VALID], 1
        pop esi
        fdivr dword ptr [esp + elapsed32_home]
        fsubr dword ptr [VIEW_ONE]
        fstp dword ptr [VIEW_SECONDARY]
        add esp, frame_size
        ret

    reject_positive_tick:
        test eax, eax
    check_negative_tick:
        jge fallback_rates
        cmp eax, -32
        jl fallback_rates

        // Negative d has the same first store and |d| division but no final
        // FSUBR. Keep the valid byte between FILD and FDIVR in both paths.
        fild qword ptr [esp + late_elapsed]
        neg eax
        cdq
        fstp dword ptr [esp + elapsed32_home + row_saves]
        fild qword ptr [esp + late_interval]
        push edx
        push eax
        push edi
        push esi
        fdivr dword ptr [esp + elapsed32_home + row_saves + divide_args]
        fsubr dword ptr [VIEW_ONE]
        fstp dword ptr [VIEW_PRIMARY]
        call divide_signed64_006c6b50
        mov dword ptr [esp + late_interval], eax
        mov dword ptr [esp + late_interval + 4], edx
        fild qword ptr [esp + late_interval]
        pop edi
        mov byte ptr [VIEW_VALID], 1
        pop esi
        fdivr dword ptr [esp + elapsed32_home]
        fstp dword ptr [VIEW_SECONDARY]
        add esp, frame_size
        ret

    fallback_rates:
        mov dword ptr [VIEW_PRIMARY], 3f800000h
        mov dword ptr [VIEW_SECONDARY], 3f800000h
        mov byte ptr [VIEW_VALID], 1
    restore_rows:
        pop edi
        pop esi
        add esp, frame_size
        ret
    }
}

__declspec(naked) void __thiscall CurrentViewEpoch::VIEW_EDITION(stamp_005ba070, stamp_005b9b80)() {
    __asm {
        mov eax, dword ptr [VIEW_SELECTOR]
        mov edx, dword ptr [VIEW_EPOCH]
        mov dword ptr [ecx + 4*eax + first_generation], edx
        ret
    }
}

__declspec(naked) bool __thiscall CurrentViewEpoch::VIEW_EDITION(matches_005ba080, matches_005b9b90)() const {
    __asm {
        mov al, byte ptr [VIEW_VALID]
        push esi
        test al, al
        je no_match
        mov eax, dword ptr [VIEW_SELECTOR]
        mov edx, dword ptr [VIEW_EPOCH]
        mov esi, 2
        push ebx
        sub esi, eax
        push edi
        lea edi, [edx - 1]
        mov ebx, dword ptr [ecx + 4*esi]
        cmp edi, ebx
        pop edi
        pop ebx
        jne no_match
        cmp edx, dword ptr [ecx + 4*eax + first_generation]
        jne no_match
        mov eax, 1
        pop esi
        ret
    no_match:
        xor eax, eax
        pop esi
        ret
    }
}

__declspec(naked) void __thiscall CurrentViewEpoch::VIEW_EDITION(clear_005ba0c0, clear_005b9bd0)() {
    __asm {
        mov eax, dword ptr [VIEW_SELECTOR]
        mov edx, 2
        mov dword ptr [ecx + 4*eax + first_generation], 0
        mov eax, dword ptr [VIEW_SELECTOR]
        sub edx, eax
        mov dword ptr [ecx + 4*edx], 0
        ret
    }
}

// Main 005BA0F0 / Server 005B9C00. Misses dispatch the selected getter
// through the outer receiver's real vtable, not the adjacent direct getter.
__declspec(naked) current_view_rate::SnapshotRow* __thiscall
CurrentViewSnapshotOwner::VIEW_EDITION(presented_row_005ba0f0, presented_row_005b9c00)() {
    __asm {
        push esi
        mov esi, ecx
        lea ecx, [esi + snapshot_interpolation]
        call CurrentViewEpoch::VIEW_EPOCH_MATCH
        test al, al
        je use_virtual_selected
        lea eax, [esi + snapshot_outer_output]
        pop esi
        ret
    use_virtual_selected:
        mov eax, dword ptr [esi]
        mov ecx, esi
        pop esi
        jmp dword ptr [eax + snapshot_selected_slot]
    }
}

__declspec(naked) current_view_rate::SnapshotRow* __thiscall
CurrentViewSnapshotOwner::VIEW_EDITION(selected_row_005ba110, selected_row_005b9c20)() {
    __asm {
        mov eax, dword ptr [VIEW_SELECTOR]
        mov edx, eax
        shl edx, 6
        sub edx, eax
        lea eax, [ecx + 4*edx + snapshot_outer_first]
        ret
    }
}

// Unlike the virtual accessor above, the miss restores the outer receiver
// and jumps directly to the separate selected-row entry below.
__declspec(naked) current_view_rate::SnapshotRow* __thiscall
CurrentViewSnapshotOwner::VIEW_EDITION(presented_row_direct_005ba130, presented_row_direct_005b9c40)() {
    __asm {
        push esi
        mov esi, ecx
        lea ecx, [esi + snapshot_interpolation]
        call CurrentViewEpoch::VIEW_EPOCH_MATCH
        test al, al
        je use_direct_selected
        lea eax, [esi + snapshot_outer_output]
        pop esi
        ret
    use_direct_selected:
        mov ecx, esi
        pop esi
        jmp CurrentViewSnapshotOwner::VIEW_DIRECT_SELECTED
    }
}

// Same body as the virtual selected-row entry, but a distinct target.
__declspec(naked) current_view_rate::SnapshotRow* __thiscall
CurrentViewSnapshotOwner::VIEW_DIRECT_SELECTED() {
    __asm {
        mov eax, dword ptr [VIEW_SELECTOR]
        mov edx, eax
        shl edx, 6
        sub edx, eax
        lea eax, [ecx + 4*edx + snapshot_outer_first]
        ret
    }
}

// Main 005BA170..005BA6C4 / Server 005B9C80..005BA1D4.
// This virtual slot already receives the adjusted epoch subobject in ECX.
__declspec(naked) void __thiscall
CurrentViewSnapshotInterpolation::VIEW_EDITION(interpolate_005ba170, interpolate_005b9c80)(float) {
    __asm {
        sub esp, snapshot_frame
        mov dword ptr [esp], ecx
        call CurrentViewEpoch::VIEW_EPOCH_MATCH
        test al, al
        je finish_snapshot
        mov eax, dword ptr [VIEW_SELECTOR]
        push ebx
        push ebp
        push esi
        push edi
        mov edi, eax
        shl edi, 6
        sub edi, eax
        mov eax, dword ptr [esp + snapshot_factor]
        shl edi, 2
        mov esi, ecx
        lea ebp, [ecx + snapshot_output]
        sub esi, edi
        lea edi, [edi + ecx + snapshot_first]
        add esi, snapshot_second
        push edi
        push esi
        push eax
        push ebp
        call VIEW_ROW_TRANSFORM

        // Spill the first two deltas, but leave the third extended until
        // after its multiply. All three products round before the adds.
        fld dword ptr [edi + 98h]
        fsub dword ptr [esi + 98h]
        lea eax, [esi + 98h]
        lea ecx, [esp + snapshot_call_args + snapshot_products]
        lea edx, [ebp + 98h]
        add esp, snapshot_call_args
        mov dword ptr [esp + 1ch], ecx
        mov dword ptr [esp + 18h], eax
        fstp dword ptr [esp + snapshot_products]
        fld dword ptr [edi + 9ch]
        fsub dword ptr [eax + 4]
        mov dword ptr [esp + 14h], edx
        fstp dword ptr [esp + snapshot_products + 4]
        fld dword ptr [edi + 0a0h]
        fsub dword ptr [eax + 8]
        fld dword ptr [esp + snapshot_products]
        fmul dword ptr [esp + snapshot_factor]
        fstp dword ptr [esp + snapshot_products]
        fld dword ptr [esp + snapshot_products + 4]
        fmul dword ptr [esp + snapshot_factor]
        fstp dword ptr [esp + snapshot_products + 4]
        fmul dword ptr [esp + snapshot_factor]
        fstp dword ptr [esp + snapshot_products + 8]
        mov eax, dword ptr [esp + 14h]
        mov ebx, dword ptr [esp + 18h]
        mov ecx, dword ptr [esp + 1ch]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [ebx + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]

        fld dword ptr [edi + 0a4h]
        fsub dword ptr [esi + 0a4h]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [esi + 0a4h]
        fstp dword ptr [ebp + 0a4h]
        fld dword ptr [edi + 0a8h]
        fsub dword ptr [esi + 0a8h]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [esi + 0a8h]
        fstp dword ptr [ebp + 0a8h]
        fld dword ptr [edi + 0ach]
        fsub dword ptr [esi + 0ach]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [esi + 0ach]
        fstp dword ptr [ebp + 0ach]
        fld dword ptr [edi + 0b0h]
        fsub dword ptr [esi + 0b0h]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [esi + 0b0h]
        fstp dword ptr [ebp + 0b0h]

        // Each angle keeps the native C0/C3 and parity predicates. Once
        // entered, each correction loop retests only its original bound.
        fld dword ptr [edi + 0b4h]
        fsub dword ptr [esi + 0b4h]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [esi + 0b4h]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        jne b4_lower_bound
    b4_subtract_turn:
        fsub dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        je b4_subtract_turn
        jmp b4_store
    b4_lower_bound:
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jp b4_store
    b4_add_turn:
        fadd dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jnp b4_add_turn
    b4_store:
        fstp dword ptr [ebp + 0b4h]

        fld dword ptr [edi + 0b8h]
        fsub dword ptr [esi + 0b8h]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [esi + 0b8h]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        jne b8_lower_bound
    b8_subtract_turn:
        fsub dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        je b8_subtract_turn
        jmp b8_store
    b8_lower_bound:
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jp b8_store
    b8_add_turn:
        fadd dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jnp b8_add_turn
    b8_store:
        fstp dword ptr [ebp + 0b8h]

        fld dword ptr [edi + 0bch]
        fsub dword ptr [esi + 0bch]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [esi + 0bch]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        jne bc_lower_bound
    bc_subtract_turn:
        fsub dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        je bc_subtract_turn
        jmp bc_store
    bc_lower_bound:
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jp bc_store
    bc_add_turn:
        fadd dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jnp bc_add_turn
    bc_store:
        fstp dword ptr [ebp + 0bch]

        fld dword ptr [edi + 0c0h]
        fsub dword ptr [esi + 0c0h]
        lea eax, [esi + 0c0h]
        lea ecx, [esp + snapshot_products]
        lea edx, [ebp + 0c0h]
        mov dword ptr [esp + 1ch], ecx
        mov dword ptr [esp + 18h], eax
        mov dword ptr [esp + 14h], edx
        fstp dword ptr [esp + snapshot_products]
        fld dword ptr [edi + 0c4h]
        fsub dword ptr [eax + 4]
        fstp dword ptr [esp + snapshot_products + 4]
        fld dword ptr [edi + 0c8h]
        fsub dword ptr [eax + 8]
        fld dword ptr [esp + snapshot_products]
        fmul dword ptr [esp + snapshot_factor]
        fstp dword ptr [esp + snapshot_products]
        fld dword ptr [esp + snapshot_products + 4]
        fmul dword ptr [esp + snapshot_factor]
        fstp dword ptr [esp + snapshot_products + 4]
        fmul dword ptr [esp + snapshot_factor]
        fstp dword ptr [esp + snapshot_products + 8]
        mov eax, dword ptr [esp + 14h]
        mov ebx, dword ptr [esp + 18h]
        mov ecx, dword ptr [esp + 1ch]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [ebx + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]

        fld dword ptr [edi + 0cch]
        fsub dword ptr [esi + 0cch]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [esi + 0cch]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        jne cc_lower_bound
    cc_subtract_turn:
        fsub dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        je cc_subtract_turn
        jmp cc_store
    cc_lower_bound:
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jp cc_store
    cc_add_turn:
        fadd dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jnp cc_add_turn
    cc_store:
        fstp dword ptr [ebp + 0cch]

        fld dword ptr [edi + 0d0h]
        fsub dword ptr [esi + 0d0h]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [esi + 0d0h]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        jne d0_lower_bound
    d0_subtract_turn:
        fsub dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        je d0_subtract_turn
        jmp d0_store
    d0_lower_bound:
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jp d0_store
    d0_add_turn:
        fadd dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jnp d0_add_turn
    d0_store:
        fstp dword ptr [ebp + 0d0h]

        // The last angle also adjusts the selected input against the other
        // row before lerping. Keep both on the x87 stack until the blend.
        fld dword ptr [esi + 0d4h]
        fld dword ptr [edi + 0d4h]
        fld st(1)
        fcomp dword ptr [snapshot_negative_midpoint]
        fnstsw ax
        test ah, 5
        jp d4_other_high
        fcom dword ptr [snapshot_positive_midpoint]
        fnstsw ax
        and eax, 4100h
        jne d4_blend
    d4_selected_subtract_turn:
        fsub dword ptr [VIEW_ROW_TURN32]
        fcom dword ptr [snapshot_positive_midpoint]
        fnstsw ax
        and eax, 4100h
        je d4_selected_subtract_turn
        jmp d4_blend
    d4_other_high:
        fld st(1)
        fcomp dword ptr [snapshot_positive_midpoint]
        fnstsw ax
        and eax, 4100h
        jne d4_blend
        fcom dword ptr [snapshot_negative_midpoint]
        fnstsw ax
        test ah, 5
        jp d4_blend
    d4_selected_add_turn:
        fadd dword ptr [VIEW_ROW_TURN32]
        fcom dword ptr [snapshot_negative_midpoint]
        fnstsw ax
        test ah, 5
        jnp d4_selected_add_turn
    d4_blend:
        fsub st, st(1)
        fmul dword ptr [esp + snapshot_factor]
        faddp st(1), st
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        jne d4_lower_bound
    d4_subtract_turn:
        fsub dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_PI]
        fnstsw ax
        and eax, 4100h
        je d4_subtract_turn
        jmp d4_store
    d4_lower_bound:
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jp d4_store
    d4_add_turn:
        fadd dword ptr [VIEW_ROW_TURN32]
        fcom qword ptr [VIEW_ROW_NEGATIVE_PI]
        fnstsw ax
        test ah, 5
        jnp d4_add_turn
    d4_store:
        fstp dword ptr [ebp + 0d4h]

        // Four interleaved linear and phase stores. FST rounds a copy of
        // the phase but leaves ST(0) extended for the inverse-turn multiply.
        call VIEW_TASK_RATE
        mov dword ptr [esp + 1ch], eax
        mov ecx, dword ptr [esp + snapshot_saved_receiver]
        fild dword ptr [esp + 1ch]
        mov edx, edi
        mov ebx, ebp
        lea eax, [ebp + 0e8h]
        add ecx, snapshot_phase_rates
        fdivr dword ptr [VIEW_ONE]
        sub edx, esi
        sub ebx, esi
        mov dword ptr [esp + 18h], eax
        lea eax, [esi + 0d8h]
        mov dword ptr [esp + 20h], ebx
        mov dword ptr [esp + 1ch], 4
        fstp dword ptr [esp + 24h]
    blend_channel:
        fld dword ptr [edx + eax]
        fsub dword ptr [eax]
        mov ebx, dword ptr [esp + 20h]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [eax]
        fstp dword ptr [ebx + eax]
        fld dword ptr [esp + 24h]
        fmul dword ptr [ecx]
        fmul dword ptr [esp + snapshot_factor]
        fadd dword ptr [eax + 10h]
        fst dword ptr [esp + snapshot_saved_receiver]
        fmul qword ptr [snapshot_inverse_turn]
        fstp dword ptr [esp + 28h]
        fld dword ptr [esp + 28h]
        fistp dword ptr [esp + 14h]
        mov ebx, dword ptr [esp + 14h]
        test ebx, ebx
        jne reduce_channel_phase
        fld dword ptr [esp + snapshot_saved_receiver]
        jmp store_channel_phase
    reduce_channel_phase:
        fld dword ptr [esp + snapshot_saved_receiver]
        fild dword ptr [esp + 14h]
        fmul qword ptr [VIEW_ROW_TURN64]
        fsubp st(1), st
    store_channel_phase:
        mov ebx, dword ptr [esp + 18h]
        add eax, 4
        add ecx, 4
        fstp dword ptr [ebx]
        add ebx, 4
        mov dword ptr [esp + 18h], ebx
        mov ebx, dword ptr [esp + 1ch]
        dec ebx
        mov dword ptr [esp + 1ch], ebx
        jne blend_channel

        fld dword ptr [edi + 0f8h]
        fsub dword ptr [esi + 0f8h]
        pop edi
        fmul dword ptr [esp + snapshot_factor - 4]
        fadd dword ptr [esi + 0f8h]
        pop esi
        fstp dword ptr [ebp + 0f8h]
        pop ebp
        pop ebx
    finish_snapshot:
        add esp, snapshot_frame
        ret 4
    }
}

// Only the dword at +0x10 of the already adjusted receiver is known here.
// INC leaves EAX and CF unchanged; DEC's signed result is tested before
// SETLE replaces AL, leaving the upper EAX bytes and TEST flags intact.
__declspec(naked) void __fastcall
VIEW_EDITION(increment_current_view_refcount_005869b0, increment_current_view_refcount_005864c0)(void*) {
    __asm {
        inc dword ptr [ecx + 10h]
        ret
    }
}

__declspec(naked) std::uint8_t __fastcall
VIEW_EDITION(decrement_current_view_refcount_005869c0, decrement_current_view_refcount_005864d0)(void*) {
    __asm {
        mov eax, dword ptr [ecx + 10h]
        dec eax
        test eax, eax
        mov dword ptr [ecx + 10h], eax
        setle al
        ret
    }
}

// The native entry ignores the stack word and changes only AL.
__declspec(naked) std::uint8_t __fastcall
VIEW_EDITION(current_view_always_accept_0059b2f0, current_view_always_accept_0059ae00)(void*, void*, std::uint32_t) {
    __asm {
        mov al, 1
        ret 4
    }
}

} // namespace VIEW_NAMESPACE

// Main 0056B8A0..0056B950 / Server 0056B3B0..0056B460. Keep transition
// in EDX across readiness and row selection; ECX changes to the output.
__declspec(naked) std::uint32_t __thiscall
VIEW_EDITION(nr2003::network::SessionTransition::merge_current_view_0056b8a0,
             nr2003::server::RecordingTransition::merge_current_view_0056b3b0)(VIEW_NAMESPACE::CurrentViewCamera*) {
    using namespace VIEW_NAMESPACE;
    __asm {
        mov edx, ecx
        call VIEW_NAMESPACE::VIEW_CAMERA_READY
        test al, al
        je merge_miss
        mov ecx, dword ptr [esp + 4]
        mov eax, dword ptr [edx + 4]
        mov dword ptr [ecx + camera_kind], eax
        mov eax, dword ptr [edx + 0ch]
        mov dword ptr [ecx + 10h], eax
        mov eax, dword ptr [ecx + camera_kind]
        cmp eax, 13h
        jl merge_row
        cmp eax, 15h
        jg merge_row
        add eax, -13h
        mov dword ptr [ecx + 14h], eax
        mov eax, dword ptr [edx + 4*eax + 165h]
        mov dword ptr [ecx + 18h], eax

    merge_row:
        push esi
        call VIEW_NAMESPACE::CurrentViewCamera::VIEW_CAMERA_SELECTED
        fld dword ptr [edx + 350h]
        fmul dword ptr [edx + 34ch]
        fstp dword ptr [eax]
        mov esi, dword ptr [edx + 354h]
        mov dword ptr [eax + 1ch], esi
        mov esi, dword ptr [edx + 4]
        cmp esi, 10h
        jne merge_success
        mov esi, dword ptr [edx + 171h]
        mov dword ptr [eax + 4], esi
        mov esi, dword ptr [edx + 175h]
        mov dword ptr [eax + 8], esi
        mov esi, dword ptr [edx + 179h]
        mov dword ptr [eax + 0ch], esi
        mov esi, dword ptr [edx + 17dh]
        mov dword ptr [eax + 10h], esi
        mov esi, dword ptr [edx + 181h]
        mov dword ptr [eax + 14h], esi
        mov edx, dword ptr [edx + 185h]
        mov dword ptr [eax + 18h], edx
        call VIEW_NAMESPACE::CurrentViewEpoch::VIEW_EPOCH_STAMP
    merge_success:
        mov eax, 1
        pop esi
        ret 4

    merge_miss:
#if defined(NR2003_SERVER_FOREGROUND)
        mov byte ptr [server_zero_state_00760000 + server_transition_destroyed_offset], 0
#else
        mov byte ptr [nr2003::network::session_transition_destroyed_00c5c279], 0
#endif
        xor eax, eax
        ret 4
    }
}

#pragma runtime_checks("", restore)
