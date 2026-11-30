#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "physics/track_fields.h"
#include "sound_curves.h"
#include "view_manager_pump.h"
#include "view_registry_finalizers.h"
#include <intrin.h>

namespace nr2003::menus {
extern "C" std::int64_t __cdecl ftol_006c5018();

namespace {
using Word = std::uint32_t;
using SignedWord = std::int32_t;
using Byte = std::uint8_t;
using nr::physics::track_edge_constant_006ea668;
using nr::physics::track_field_three_006ea62c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using pump_detail::field;

__forceinline SignedWord signed_word(Word value) {
  return static_cast<SignedWord>(value);
}

__forceinline Word signed_remainder(Word numerator, Word denominator) {
  // Preserve IDIV's signed remainder and divide-error behavior on raw words.
  Word remainder;
  __asm {
        mov eax, numerator
        mov ecx, denominator
        cdq
        idiv ecx
        mov remainder, edx
  }
  return remainder;
}

// Main [00615A10, 00615AB8): remap an index through the configured region.
__declspec(noinline) Word __fastcall remap_tile_index_00615a10(void *region,
                                                               void *, Word) {
  const auto *home =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word repeats = field<Word>(region, 8);
  if (!repeats)
    return *home;
  const Word mode = field<Word>(region, 0xC);
  if (!mode)
    return *home;
  const Word first = field<Word>(region, 0);
  const Word index = *home;
  if (signed_word(index) < signed_word(first))
    return index;

  const Word last = field<Word>(region, 4);
  if (mode == 1) {
    const Word period = last - first + 1u;
    const Word end = first + repeats * period;
    if (signed_word(index) >= signed_word(end))
      return last - end + index + 1u;
    return first + signed_remainder(index - first, period);
  }

  const Word period = 2u * (last - first);
  const Word end = first + repeats * period;
  if (signed_word(index) >= signed_word(end))
    return first - end + index;
  const Word offset = signed_remainder(index - first, period);
  if (signed_word(offset) < signed_word(period) / 2 + 1)
    return first + offset;
  return first - offset + period;
}

// Main [00615AC0, 00615B05): compute the region's extension, or zero to disable
// it.
__declspec(noinline) Word __fastcall
tile_region_extension_00615ac0(void *region, void *, Word) {
  const Word mode = field<Word>(region, 0xC);
  if (!mode)
    return 0;
  const Word repeats = field<Word>(region, 8);
  if (signed_word(repeats) < 1)
    return 0;
  const Word first = field<Word>(region, 0);
  const Word last = field<Word>(region, 4);
  if (signed_word(first) > signed_word(last))
    return 0;
  const auto *home =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const auto bound = signed_word(*home - 1u);
  if (signed_word(first) > bound || signed_word(last) > bound)
    return 0;
  const Word span = last - first;
  return mode == 1 ? span + 1u : 2u * span * repeats;
}

// Main [00615ED0, 00615EFE): restore the tile subobject's start state.
__declspec(noinline) Word __fastcall reset_tile_state_00615ed0(void *tile,
                                                               void *) {
  field<Word>(tile, 0x20) = field<Word>(tile, 0x18);
  field<Word>(tile, 0x29) = field<Word>(tile, 0x41);
  const Word y = field<Word>(tile, 0x45);
  field<Word>(tile, 4) = 0;
  field<Word>(tile, 8) = 0;
  field<Word>(tile, 0xC) = 0;
  field<Byte>(tile, 0x24) = 0;
  field<Word>(tile, 0x2D) = y;
  field<Byte>(tile, 0x61) = 0;
  if (void *timing = field<void *>(tile, 0x62))
    field<Byte>(timing, 0x29) = 0;
  return 0;
}

Word __fastcall advance_tile_state_00616500(void *, void *, Word);

// Main [00615F00, 00615FAB): measure one tile cycle while temporarily using the
// one-way mode. The quotient is returned live in ST0, not rounded to binary32.
__declspec(naked) float __fastcall measure_tile_rate_00615f00(void *, void *,
                                                              Word) {
  __asm {
        mov eax, dword ptr [esp + 4]
        sub esp, 8
        test eax, eax
        push esi
        mov esi, ecx
        jle invalid_rate
        mov eax, dword ptr [esi + 10h]
        test eax, eax
        je invalid_rate
        push ebx
        push ebp
        mov ebx, 1
        push edi
        mov edi, ebx
        mov byte ptr [esi + 61h], bl
        mov dword ptr [esp + 10h], edi
        call reset_tile_state_00615ed0
        mov ebp, dword ptr [esi + 10h]
        cmp ebp, 2
        jne try_cubic
        mov dword ptr [esi + 10h], ebx
        jmp measure_cycle
    try_cubic:
        cmp ebp, 4
        jne measure_cycle
        mov dword ptr [esi + 10h], 3
    measure_cycle:
        mov eax, dword ptr [esi + 25h]
        push ebx
        mov ecx, esi
        mov dword ptr [esp + 18h], eax
        mov dword ptr [esi + 25h], 3f800000h
        call advance_tile_state_00616500
        cmp dword ptr [esi + 4], ebx
        jge restore_tile
    count_cycle:
        push ebx
        mov ecx, esi
        call advance_tile_state_00616500
        mov eax, dword ptr [esi + 4]
        inc edi
        cmp eax, ebx
        jl count_cycle
        mov dword ptr [esp + 10h], edi
    restore_tile:
        mov ecx, dword ptr [esp + 14h]
        mov dword ptr [esi + 10h], ebp
        mov dword ptr [esi + 25h], ecx
        mov ecx, esi
        call reset_tile_state_00615ed0
        fild dword ptr [esp + 10h]
        pop edi
        pop ebp
        pop ebx
        pop esi
        fidiv dword ptr [esp + 0Ch]
        add esp, 8
        ret 4
    invalid_rate:
        fld dword ptr [exponential_curve_negative_one_006ea4a8]
        pop esi
        add esp, 8
        ret 4
  }
}

// Main [00615FB0, 006160A4). Retain the x87 status/parity test, zero-extended
// qword conversion, and unsigned DIV used after the timed frame calculation.
__declspec(naked) Word __fastcall timed_tile_index_00615fb0(void *, void *,
                                                            Word) {
  __asm {
        sub esp, 8
        push esi
        push edi
        mov edi, ecx
        mov al, byte ptr [edi + 24h]
        test al, al
        je inactive_time
        mov esi, dword ptr [edi + 62h]
        fld dword ptr [esi + 0Ch]
        fcomp qword ptr [registry_timing_minimum_006f0688]
        fnstsw ax
        test ah, 5
        jnp inactive_time
        mov al, byte ptr [esi + 29h]
        test al, al
        je add_time
        mov byte ptr [esi + 29h], 0
        mov dword ptr [esi], 0
    add_time:
        mov eax, dword ptr [esp + 14h]
        mov edx, dword ptr [esi]
        add edx, eax
        mov dword ptr [esp + 0Ch], 0
        mov eax, edx
        mov dword ptr [esi], edx
        mov dword ptr [esp + 8], eax
        fild qword ptr [esp + 8]
        fdiv dword ptr [esi + 0Ch]
        call ftol_006c5018
        mov edi, dword ptr [edi + 10h]
        cmp edi, 2
        je mirror_time
        cmp edi, 4
        je mirror_time
        mov esi, dword ptr [esi + 8]
        lea ecx, [esi - 1]
        cmp eax, ecx
        jbe limit_time
        jmp use_limit
    mirror_time:
        mov esi, dword ptr [esi + 8]
        lea ecx, [esi + esi]
        lea edx, [ecx - 1]
        cmp eax, edx
        jbe check_mirror_time
        xor eax, eax
        jmp limit_time
    check_mirror_time:
        lea edx, [esi - 1]
        cmp eax, edx
        jbe limit_time
        sub ecx, eax
        dec ecx
    use_limit:
        mov eax, ecx
    limit_time:
        lea ecx, [esi + esi]
        lea edx, [ecx - 1]
        cmp eax, edx
        jbe check_reflection
        xor edx, edx
        pop edi
        div esi
        pop esi
        mov eax, edx
        add esp, 8
        ret 4
    check_reflection:
        dec esi
        cmp eax, esi
        jbe finish_time
        sub ecx, eax
        pop edi
        mov eax, ecx
        pop esi
        add esp, 8
        ret 4
    inactive_time:
        mov eax, dword ptr [edi + 62h]
        mov ecx, dword ptr [edi + 4]
        test ecx, ecx
        mov byte ptr [eax + 29h], 0
        mov dword ptr [eax], 0
        jle zero_time
        mov edi, dword ptr [edi + 10h]
        cmp edi, 2
        je zero_time
        cmp edi, 4
        je zero_time
        mov eax, dword ptr [eax + 8]
        pop edi
        dec eax
        pop esi
        add esp, 8
        ret 4
    zero_time:
        xor eax, eax
    finish_time:
        pop edi
        pop esi
        add esp, 8
        ret 4
  }
}

// Main [00615C10, 00615D7E). Mixed signed/unsigned tick arithmetic and the
// three ST0 conversions share native locals and depend on their exact rounding.
__declspec(naked) Byte __fastcall advance_sprite_frame_00615c10(void *, void *,
                                                                Word, void *) {
  __asm {
        sub esp, 8
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esi + 18h]
        test ecx, ecx
        je no_frame_change
        mov eax, dword ptr [esp + 10h]
        test eax, eax
        je no_frame_change
        cmp ecx, 3
        je timed_frame
        mov cl, byte ptr [esi + 28h]
        push ebx
        mov ebx, dword ptr [esi + 4]
        push ebp
        mov ebp, dword ptr [esi]
        add eax, ebp
        test cl, cl
        mov dword ptr [esi], eax
        jne check_frame_active
        cmp eax, dword ptr [esi + 24h]
        jbe check_frame_active
        mov dword ptr [esi], 0
        xor ebp, ebp
        mov byte ptr [esi + 28h], 1
    check_frame_active:
        mov al, byte ptr [esi + 28h]
        test al, al
        je map_frame
        mov eax, dword ptr [esi + 10h]
        cmp eax, 1
        jl calculate_frame
        cmp dword ptr [esi + 14h], eax
        jge map_frame
    calculate_frame:
        mov eax, dword ptr [esi + 8]
        mov dword ptr [esp + 10h], 0
        mov dword ptr [esp + 0Ch], eax
        push edi
        fild qword ptr [esp + 10h]
        fmul dword ptr [esi + 0Ch]
        call ftol_006c5018
        mov ecx, eax
        mov eax, dword ptr [esi]
        xor edx, edx
        mov dword ptr [esp + 14h], 0
        div ecx
        mov edi, edx
        mov dword ptr [esp + 10h], edi
        mov dword ptr [esi], edi
        fild qword ptr [esp + 10h]
        fdiv dword ptr [esi + 0Ch]
        call ftol_006c5018
        cmp ebp, edi
        mov ebx, eax
        jbe check_frame_mode
        mov edx, dword ptr [esi + 14h]
        mov eax, dword ptr [esi + 10h]
        inc edx
        cmp eax, 1
        mov dword ptr [esi + 14h], edx
        je check_frame_mode
        mov eax, dword ptr [esi + 20h]
        test eax, eax
        jbe check_frame_mode
        mov byte ptr [esi + 28h], 0
        xor ebx, ebx
        mov dword ptr [esi + 24h], eax
    check_frame_mode:
        mov eax, dword ptr [esi + 18h]
        cmp eax, 2
        jne check_frame_limit
        mov eax, dword ptr [esi + 8]
        inc eax
        shr eax, 1
        cmp ebp, edi
        lea ecx, [eax - 1]
        jbe reflect_frame
        mov al, byte ptr [esi + 28h]
        test al, al
        je check_frame_limit
        fld dword ptr [esi + 0Ch]
        mov ebx, 1
        call ftol_006c5018
        mov dword ptr [esi], eax
        jmp check_frame_limit
    reflect_frame:
        cmp ebx, eax
        jb check_frame_limit
        sub ecx, ebx
        lea ebx, [ecx + eax - 1]
    check_frame_limit:
        mov eax, dword ptr [esi + 10h]
        pop edi
        test eax, eax
        jle map_frame
        cmp dword ptr [esi + 14h], eax
        jl map_frame
        mov eax, dword ptr [esi + 18h]
        cmp eax, 2
        jne check_last_frame
        xor ebx, ebx
        jmp map_frame
    check_last_frame:
        cmp eax, 1
        jne map_frame
        mov ebx, dword ptr [esi + 8]
        dec ebx
    map_frame:
        push ebx
        lea ecx, [esi + 2Ah]
        call remap_tile_index_00615a10
        mov ecx, dword ptr [esi + 4]
        pop ebp
        cmp ecx, eax
        pop ebx
        je no_frame_change
        mov dword ptr [esi + 4], eax
        mov al, 1
        pop esi
        add esp, 8
        ret 8
    timed_frame:
        mov ecx, dword ptr [esp + 14h]
        push eax
        call timed_tile_index_00615fb0
        push eax
        lea ecx, [esi + 2Ah]
        call remap_tile_index_00615a10
        cmp dword ptr [esi + 4], eax
        je no_frame_change
        mov dword ptr [esi + 4], eax
        mov al, 1
        pop esi
        add esp, 8
        ret 8
    no_frame_change:
        xor al, al
        pop esi
        add esp, 8
        ret 8
  }
}

// Main [006160B0, 00616111) and [00616120, 006161B9): linear and cubic
// interpolation. The cubic basis stays on the x87 stack across both ftol calls.
__declspec(naked) void __fastcall
interpolate_tile_linear_006160b0(void *, void *, Word) {
  __asm {
        sub esp, 8
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 41h]
        mov ecx, dword ptr [esi + 49h]
        sub ecx, eax
        mov dword ptr [esp + 8], eax
        mov dword ptr [esp + 4], ecx
        fild dword ptr [esp + 4]
        fmul dword ptr [esp + 10h]
        fiadd dword ptr [esp + 8]
        fadd qword ptr [track_edge_constant_006ea668]
        call ftol_006c5018
        mov edx, dword ptr [esi + 4Dh]
        mov dword ptr [esi + 29h], eax
        mov eax, dword ptr [esi + 45h]
        sub edx, eax
        mov dword ptr [esp + 4], eax
        mov dword ptr [esp + 8], edx
        fild dword ptr [esp + 8]
        fmul dword ptr [esp + 10h]
        fiadd dword ptr [esp + 4]
        fadd qword ptr [track_edge_constant_006ea668]
        call ftol_006c5018
        mov dword ptr [esi + 2Dh], eax
        pop esi
        add esp, 8
        ret 4
  }
}

__declspec(naked) void __fastcall
interpolate_tile_cubic_00616120(void *, void *, Word) {
  __asm {
        fld dword ptr [esp + 4]
        fmul dword ptr [esp + 4]
        fld dword ptr [esp + 4]
        push esi
        mov esi, ecx
        fmul st, st(1)
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [esp + 8]
        fld st(0)
        fmul st, st(1)
        fld st(0)
        fmul st, st(2)
        fild dword ptr [esi + 59h]
        fmul st, st(3)
        fmul st, st(5)
        fild dword ptr [esi + 51h]
        fmul st, st(3)
        fmul dword ptr [esp + 8]
        faddp st(1), st
        fmul dword ptr [track_field_three_006ea62c]
        fild dword ptr [esi + 41h]
        fmul st, st(2)
        faddp st(1), st
        fild dword ptr [esi + 49h]
        fmul st, st(5)
        faddp st(1), st
        fadd qword ptr [track_edge_constant_006ea668]
        call ftol_006c5018
        fild dword ptr [esi + 5Dh]
        mov dword ptr [esi + 29h], eax
        fmul st, st(3)
        fmul st, st(5)
        fild dword ptr [esi + 55h]
        fmul st, st(3)
        fmul dword ptr [esp + 8]
        faddp st(1), st
        fmul dword ptr [track_field_three_006ea62c]
        fild dword ptr [esi + 45h]
        fmul st, st(2)
        faddp st(1), st
        fild dword ptr [esi + 4Dh]
        fmul st, st(5)
        faddp st(1), st
        fadd qword ptr [track_edge_constant_006ea668]
        call ftol_006c5018
        fstp st(0)
        fstp st(0)
        fstp st(0)
        fstp st(0)
        mov dword ptr [esi + 2Dh], eax
        pop esi
        fstp st(0)
        ret 4
  }
}

// Main [006161C0, 00616322): forward stepping spills progress to binary32
// per tick. The wrap loop reuses the caller's tick home for its endpoint.
__declspec(naked) void __fastcall step_tile_forward_006161c0(void *, void *,
                                                             Word) {
  __asm {
        fld dword ptr [ecx + 0Ch]
        fcomp dword ptr [ecx + 35h]
        sub esp, 8
        push esi
        fnstsw ax
        test ah, 5
        jp forward_check_exit_span
        mov esi, dword ptr [esp + 10h]
        xor edx, edx
        test esi, esi
        jbe forward_check_wrap
    forward_entry_span:
        fld dword ptr [ecx + 0Ch]
        fcomp dword ptr [ecx + 35h]
        fnstsw ax
        test ah, 5
        jp forward_check_wrap
        fld dword ptr [ecx + 14h]
        fsub dword ptr [ecx + 31h]
        fld dword ptr [ecx + 0Ch]
        fdiv dword ptr [ecx + 35h]
        inc edx
        cmp edx, esi
        fmulp st(1), st
        fadd dword ptr [ecx + 31h]
        fadd dword ptr [ecx + 0Ch]
        fstp dword ptr [ecx + 0Ch]
        jb forward_entry_span
        jmp forward_check_wrap
    forward_check_exit_span:
        fld dword ptr [ecx + 0Ch]
        fcomp dword ptr [ecx + 3Dh]
        fnstsw ax
        and eax, 4100h
        jne forward_uniform_span
        mov esi, dword ptr [esp + 10h]
        xor edx, edx
        test esi, esi
        jbe forward_check_wrap
    forward_exit_span:
        fld dword ptr [ecx + 0Ch]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        test ah, 5
        jp forward_check_wrap
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [ecx + 0Ch]
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [ecx + 3Dh]
        inc edx
        fdivp st(1), st
        cmp edx, esi
        fld dword ptr [ecx + 14h]
        fsub dword ptr [ecx + 39h]
        fmulp st(1), st
        fadd dword ptr [ecx + 39h]
        fadd dword ptr [ecx + 0Ch]
        fstp dword ptr [ecx + 0Ch]
        jb forward_exit_span
        jmp forward_check_wrap
    forward_uniform_span:
        mov eax, dword ptr [esp + 10h]
        mov dword ptr [esp + 8], 0
        mov dword ptr [esp + 4], eax
        fild qword ptr [esp + 4]
        fmul dword ptr [ecx + 14h]
        fadd dword ptr [ecx + 0Ch]
        fstp dword ptr [ecx + 0Ch]
    forward_check_wrap:
        fld dword ptr [ecx + 0Ch]
        fcomp dword ptr [ecx + 25h]
        fnstsw ax
        and eax, 100h
        jne forward_done
        mov edx, dword ptr [ecx]
        mov eax, dword ptr [ecx + 25h]
        cmp edx, 1
        je forward_clamp
        fld dword ptr [ecx + 0Ch]
        mov dword ptr [esp + 10h], eax
        fcom dword ptr [esp + 10h]
        fnstsw ax
        and eax, 100h
        jne forward_drop_progress
        fld dword ptr [esp + 10h]
    forward_wrap:
        fxch st(1)
        fsub st, st(1)
        fxch st(1)
        fld st(1)
        fcomp st(1)
        fnstsw ax
        and eax, 100h
        je forward_wrap
        fstp st(0)
        fstp dword ptr [ecx + 0Ch]
        jmp forward_count_cycle
    forward_clamp:
        mov dword ptr [ecx + 0Ch], eax
        jmp forward_count_cycle
    forward_drop_progress:
        fstp st(0)
    forward_count_cycle:
        mov esi, dword ptr [ecx + 4]
        inc esi
        cmp edx, 1
        mov dword ptr [ecx + 4], esi
        je forward_mark_timing
        mov eax, dword ptr [ecx + 1Ch]
        test eax, eax
        jbe forward_mark_timing
        mov edx, dword ptr [ecx + 25h]
        mov byte ptr [ecx + 24h], 0
        mov dword ptr [ecx + 0Ch], edx
        mov edx, dword ptr [ecx + 41h]
        mov dword ptr [ecx + 29h], edx
        mov edx, dword ptr [ecx + 45h]
        mov dword ptr [ecx + 8], 0
        mov dword ptr [ecx + 2Dh], edx
        mov dword ptr [ecx + 20h], eax
        pop esi
        add esp, 8
        ret 4
    forward_mark_timing:
        mov ecx, dword ptr [ecx + 62h]
        test ecx, ecx
        je forward_done
        mov byte ptr [ecx + 29h], 1
    forward_done:
        pop esi
        add esp, 8
        ret 4
  }
}

// Main [00616330, 006164F4): reflected stepping holds the working value in
// extended precision. Its original input home becomes the direction multiplier.
__declspec(naked) void __fastcall step_tile_reflected_00616330(void *, void *,
                                                               Word) {
  __asm {
        push ecx
        mov eax, dword ptr [esp + 8]
        push ebx
        xor ebx, ebx
        push esi
        cmp eax, ebx
        push edi
        mov edx, eax
        je reflected_done
        mov esi, dword ptr [ecx]
    reflected_check_limit:
        cmp esi, 1
        jl reflected_direction
        cmp dword ptr [ecx + 4], esi
        jge reflected_done
    reflected_direction:
        fld dword ptr [ecx + 0Ch]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        test ah, 5
        jp reflected_reverse
        fld dword ptr [ecx + 0Ch]
        mov dword ptr [esp + 14h], 3f800000h
        jmp reflected_check_entry
    reflected_reverse:
        fld dword ptr [ecx + 25h]
        fsub dword ptr [ecx + 0Ch]
        mov dword ptr [esp + 14h], 0bf800000h
    reflected_check_entry:
        fcom dword ptr [ecx + 35h]
        fnstsw ax
        test ah, 5
        jp reflected_check_exit
        cmp edx, ebx
        je reflected_store_progress
    reflected_entry_span:
        fcom dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 100h
        jne reflected_store_progress
        fcom dword ptr [ecx + 35h]
        fnstsw ax
        test ah, 5
        jp reflected_store_progress
        fld dword ptr [ecx + 14h]
        fsub dword ptr [ecx + 31h]
        fld st(1)
        fdiv dword ptr [ecx + 35h]
        dec edx
        fmulp st(1), st
        fadd dword ptr [ecx + 31h]
        fmul dword ptr [esp + 14h]
        faddp st(1), st
        jne reflected_entry_span
        jmp reflected_store_progress
    reflected_check_exit:
        fld dword ptr [ecx + 3Dh]
        fcomp qword ptr [exponential_curve_span_limit_006efdf0]
        fnstsw ax
        and eax, 4100h
        jne reflected_uniform_span
        fcom dword ptr [ecx + 3Dh]
        fnstsw ax
        and eax, 4100h
        jne reflected_uniform_span
        cmp edx, ebx
        je reflected_store_progress
    reflected_exit_span:
        fcom dword ptr [track_one_006e97d8]
        fnstsw ax
        test ah, 41h
        jp reflected_store_progress
        fcom dword ptr [ecx + 3Dh]
        fnstsw ax
        and eax, 4100h
        jne reflected_store_progress
        fld dword ptr [track_one_006e97d8]
        fsub st, st(1)
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [ecx + 3Dh]
        dec edx
        fdivp st(1), st
        fld dword ptr [ecx + 14h]
        fsub dword ptr [ecx + 39h]
        fmulp st(1), st
        fadd dword ptr [ecx + 39h]
        fmul dword ptr [esp + 14h]
        faddp st(1), st
        jne reflected_exit_span
        jmp reflected_store_progress
    reflected_uniform_span:
        fld dword ptr [esp + 14h]
        fmul dword ptr [ecx + 14h]
        dec edx
        faddp st(1), st
    reflected_store_progress:
        fld dword ptr [ecx + 0Ch]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        test ah, 5
        jp reflected_store_reverse
        fstp dword ptr [ecx + 0Ch]
        jmp reflected_check_wrap
    reflected_store_reverse:
        fld dword ptr [ecx + 25h]
        fsub st, st(1)
        fstp dword ptr [ecx + 0Ch]
        fstp st(0)
    reflected_check_wrap:
        fld dword ptr [ecx + 0Ch]
        fcomp dword ptr [ecx + 25h]
        fnstsw ax
        and eax, 100h
        jne reflected_next_tick
        mov eax, dword ptr [ecx + 25h]
        cmp esi, 1
        je reflected_clamp
        fld dword ptr [ecx + 0Ch]
        mov dword ptr [esp + 0Ch], eax
        fcom dword ptr [esp + 0Ch]
        fnstsw ax
        and eax, 100h
        jne reflected_drop_progress
        fld dword ptr [esp + 0Ch]
    reflected_wrap:
        fxch st(1)
        fsub st, st(1)
        fxch st(1)
        fld st(1)
        fcomp st(1)
        fnstsw ax
        and eax, 100h
        je reflected_wrap
        fstp st(0)
        fstp dword ptr [ecx + 0Ch]
        jmp reflected_count_cycle
    reflected_clamp:
        mov dword ptr [ecx + 0Ch], eax
        jmp reflected_count_cycle
    reflected_drop_progress:
        fstp st(0)
    reflected_count_cycle:
        mov edi, dword ptr [ecx + 4]
        inc edi
        cmp esi, 1
        mov dword ptr [ecx + 4], edi
        je reflected_mark_timing
        mov eax, dword ptr [ecx + 1Ch]
        cmp eax, ebx
        jbe reflected_mark_timing
        mov edi, dword ptr [ecx + 25h]
        mov byte ptr [ecx + 24h], bl
        mov dword ptr [ecx + 0Ch], edi
        mov edi, dword ptr [ecx + 41h]
        mov dword ptr [ecx + 29h], edi
        mov edi, dword ptr [ecx + 45h]
        mov dword ptr [ecx + 8], ebx
        mov dword ptr [ecx + 2Dh], edi
        mov dword ptr [ecx + 20h], eax
        jmp reflected_next_tick
    reflected_mark_timing:
        mov eax, dword ptr [ecx + 62h]
        cmp eax, ebx
        je reflected_next_tick
        mov byte ptr [eax + 29h], 1
    reflected_next_tick:
        cmp edx, ebx
        jne reflected_check_limit
    reflected_done:
        pop edi
        pop esi
        pop ebx
        pop ecx
        ret 4
  }
}

// The reflected switch branches compare in x87 (including the unordered
// status), and round the complemented parameter once before interpolation.
__forceinline Word reflected_tile_parameter(void *tile) {
  Word parameter;
  __asm {
        mov ecx, tile
        fld dword ptr [ecx + 0Ch]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        test ah, 5
        jp complement_parameter
        mov eax, dword ptr [ecx + 0Ch]
        mov parameter, eax
        jmp parameter_ready
    complement_parameter:
        fld dword ptr [ecx + 25h]
        fsub dword ptr [ecx + 0Ch]
        fstp parameter
    parameter_ready:
  }
  return parameter;
}

// Main [00616500, 0061673A), selectors at [0061673C, 0061674C).
__declspec(noinline) Word __fastcall advance_tile_state_00616500(void *tile,
                                                                 void *, Word) {
  const auto *home =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  Word ticks = *home;
  if (!ticks)
    return 0;
  const Word mode = field<Word>(tile, 0x10);
  if (!mode)
    return 0;
  const auto limit = signed_word(field<Word>(tile, 0));
  if (limit >= 1 && signed_word(field<Word>(tile, 4)) >= limit)
    return 0;
  if (ticks > 100)
    ticks = 100;

  const Word previous_x = field<Word>(tile, 0x29);
  const Word previous_y = field<Word>(tile, 0x2D);
  const bool forward = mode == 1 || mode == 3;
  for (Word i = 0; i < ticks; ++i) {
    const auto current_limit = signed_word(field<Word>(tile, 0));
    if (current_limit >= 1 &&
        signed_word(field<Word>(tile, 4)) >= current_limit)
      break;
    const Word elapsed = field<Word>(tile, 8) + 1u;
    const Byte active = field<Byte>(tile, 0x24);
    field<Word>(tile, 8) = elapsed;
    if (active) {
      if (forward)
        step_tile_forward_006161c0(tile, nullptr, 1);
      else
        step_tile_reflected_00616330(tile, nullptr, 1);
    } else {
      void *timing = field<void *>(tile, 0x62);
      if (timing)
        field<Byte>(timing, 0x29) = 0;
      if (elapsed > field<Word>(tile, 0x20)) {
        field<Word>(tile, 8) = 0;
        field<Byte>(tile, 0x24) = 1;
        field<Word>(tile, 0xC) = 0;
        if (timing)
          field<Byte>(timing, 0x29) = 1;
      }
    }
  }

  if (field<Byte>(tile, 0x24)) {
    const auto current_limit = signed_word(field<Word>(tile, 0));
    if (current_limit >= 1 &&
        signed_word(field<Word>(tile, 4)) >= current_limit) {
      const Word final_mode = field<Word>(tile, 0x10);
      if (final_mode == 2 || final_mode == 4) {
        const Word x = field<Word>(tile, 0x41);
        const Word y = field<Word>(tile, 0x45);
        field<Word>(tile, 0x29) = x;
        field<Word>(tile, 0x2D) = y;
        field<Word>(tile, 0xC) = 0;
      } else if (final_mode == 1 || final_mode == 3) {
        const Word x = field<Word>(tile, 0x49);
        const Word y = field<Word>(tile, 0x4D);
        field<Word>(tile, 0x29) = x;
        field<Word>(tile, 0x2D) = y;
        field<Word>(tile, 0xC) = 0x3f800000u;
      }
    } else if (!field<Byte>(tile, 0x61)) {
      switch (field<Word>(tile, 0x10) - 1u) {
      case 0: // 0061667C
        interpolate_tile_linear_006160b0(tile, nullptr, field<Word>(tile, 0xC));
        break;
      case 1: // 00616689
        interpolate_tile_linear_006160b0(tile, nullptr,
                                         reflected_tile_parameter(tile));
        break;
      case 2: // 006166B9
        interpolate_tile_cubic_00616120(tile, nullptr, field<Word>(tile, 0xC));
        break;
      case 3: // 006166C6
        interpolate_tile_cubic_00616120(tile, nullptr,
                                        reflected_tile_parameter(tile));
        break;
      }
    }
  } else if (void *timing = field<void *>(tile, 0x62)) {
    field<Byte>(timing, 0x29) = 0;
  }
  return field<Word>(tile, 0x29) != previous_x ||
         field<Word>(tile, 0x2D) != previous_y;
}
} // namespace

// Main [00615B10, 00615BD7). Retain the +14h virtual call and the x87
// conversion of caller word 2 or the live ST0 return from the measurement.
__declspec(naked) void __fastcall
bitmap_sprite_set_tile_region_00615b10(void *, void *, Word, Word, Word, Word,
                                       Word, Word, Word, Word, Word) {
  __asm {
        push ebx
        push esi
        mov esi, ecx
        xor ebx, ebx
        mov ecx, dword ptr [esi + 47h]
        cmp ecx, ebx
        je copy_region
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 14h]
        mov dword ptr [esi + 58h], eax
    copy_region:
        mov eax, dword ptr [esp + 20h]
        lea ecx, [esi + 7Ah]
        mov edx, ecx
        mov dword ptr [edx], eax
        mov eax, dword ptr [esp + 24h]
        mov dword ptr [edx + 4], eax
        mov eax, dword ptr [esp + 28h]
        mov dword ptr [edx + 8], eax
        mov eax, dword ptr [esp + 2Ch]
        mov dword ptr [edx + 0Ch], eax
        mov edx, dword ptr [esi + 58h]
        push edx
        call tile_region_extension_00615ac0
        mov edx, dword ptr [esi + 58h]
        add edx, eax
        cmp eax, ebx
        mov dword ptr [esi + 58h], edx
        jne configure_mode
        mov dword ptr [esi + 86h], ebx
        mov dword ptr [esi + 82h], ebx
    configure_mode:
        mov eax, dword ptr [esp + 0Ch]
        mov dword ptr [esi + 54h], ebx
        cmp eax, 3
        je measure_mode
        mov ecx, dword ptr [esp + 14h]
        push edi
        fild dword ptr [esp + 14h]
        mov edi, dword ptr [esp + 20h]
        mov dword ptr [esi + 60h], ecx
        mov ecx, dword ptr [esp + 1Ch]
        mov dword ptr [esi + 70h], edi
        fstp dword ptr [esi + 5Ch]
        cmp eax, 2
        mov dword ptr [esi + 64h], ebx
        mov dword ptr [esi + 50h], ebx
        mov dword ptr [esi + 68h], eax
        mov dword ptr [esi + 6Ch], ecx
        mov dword ptr [esi + 74h], ecx
        mov byte ptr [esi + 78h], bl
        pop edi
        jne region_done
        lea edx, [edx + edx - 1]
        mov dword ptr [esi + 58h], edx
        pop esi
        pop ebx
        ret 24h
    measure_mode:
        push edx
        lea ecx, [esi + 8Ah]
        mov dword ptr [esi + 68h], 3
        call measure_tile_rate_00615f00
        fstp dword ptr [esi + 5Ch]
        lea eax, [esi + 50h]
        mov byte ptr [esi + 79h], bl
        mov dword ptr [esi + 0ECh], eax
    region_done:
        pop esi
        pop ebx
        ret 24h
  }
}

// Main [00615BE0, 00615C04).
Word __fastcall bitmap_sprite_reset_00615be0(void *sprite, void *) {
  if (field<Word>(sprite, 0x68) == 3) {
    field<Byte>(sprite, 0x79) = 0;
  } else {
    const Word delay = field<Word>(sprite, 0x6C);
    field<Word>(sprite, 0x64) = 0;
    field<Word>(sprite, 0x50) = 0;
    field<Word>(sprite, 0x74) = delay;
    field<Byte>(sprite, 0x78) = 0;
  }
  field<Word>(sprite, 0x54) = 0;
  return 0;
}

// Main [00615D80, 00615D97). Forward two stack words and leave the inner
// call's AL unchanged even though this vtable entry is declared void.
__declspec(naked) void __fastcall
bitmap_sprite_apply_tiling_00615d80(void *, void *, Word) {
  __asm {
        mov edx, dword ptr [esp + 4]
        lea eax, [ecx + 8Ah]
        push eax
        push edx
        add ecx, 50h
        call advance_sprite_frame_00615c10
        ret 4
  }
}

// Main [00615DA0, 00615EBC). Read the original homes in stock order: these
// stores target packed fields, and some input words feed more than one field.
__declspec(noinline) Word __fastcall bitmap_sprite_update_transform_00615da0(
    void *sprite, void *, Word, Word, Word, Word, Word, Word, Word, Word, Word,
    Word, Word, Word, Word, Word, Word, Word, Word) {
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress());
  Word late = homes[12];
  field<Word>(sprite, 0x9E) = homes[2];
  field<Word>(sprite, 0xBB) = homes[3];
  Word early = homes[4];
  field<Word>(sprite, 0xD3) = late;
  late = homes[13];
  const Word limit = homes[7];
  field<Word>(sprite, 0xBF) = early;
  early = homes[5];
  field<Word>(sprite, 0xD7) = late;
  late = homes[14];
  field<Word>(sprite, 0xC3) = early;
  early = homes[6];
  field<Word>(sprite, 0xDB) = late;
  late = homes[15];
  const Word delay = homes[9];
  field<Word>(sprite, 0xC7) = early;
  const Word start_delay = homes[8];
  field<Word>(sprite, 0xDF) = late;
  late = homes[16];
  field<Word>(sprite, 0xA6) = delay;
  const Word start_y = homes[11];
  field<Word>(sprite, 0xA2) = start_delay;
  field<Word>(sprite, 0xAA) = start_delay;
  const Word start_x = homes[10];
  field<Word>(sprite, 0x8A) = limit;
  const Word mode = homes[1];
  field<Word>(sprite, 0xE3) = late;
  late = homes[17];
  field<Word>(sprite, 0xCF) = start_y;
  field<Word>(sprite, 0xB7) = start_y;
  field<Word>(sprite, 0xCB) = start_x;
  field<Word>(sprite, 0xB3) = start_x;
  field<Word>(sprite, 0xE7) = late;
  field<Word>(sprite, 0xEC) = 0;
  field<Word>(sprite, 0x8E) = 0;
  field<Word>(sprite, 0x92) = 0;
  field<Word>(sprite, 0x96) = 0;
  field<Word>(sprite, 0x9A) = mode;
  field<Byte>(sprite, 0xAE) = 0;
  if (mode == 1 || mode == 3)
    field<Word>(sprite, 0xAF) = 0x3f800000u;
  else if (mode == 2 || mode == 4)
    field<Word>(sprite, 0xAF) = 0x40000000u;
  field<Byte>(sprite, 0xEB) = 0;
  return 0;
}

// Main [00615EC0, 00615ECB): adjust ECX and tail-enter the shared reset.
__declspec(naked) Word __fastcall bitmap_sprite_release_tiles_00615ec0(void *,
                                                                       void *) {
  __asm {
        add ecx, 8Ah
        jmp reset_tile_state_00615ed0
  }
}

// Main [00616750, 006167B3): move the sprite to the new tile position
// without changing the size, including DWORD wrap at either edge.
Byte __fastcall bitmap_sprite_set_tiling_00616750(void *sprite, void *, Word) {
  const auto *home =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word ticks = *home;
  if (!static_cast<Byte>(advance_tile_state_00616500(
          static_cast<char *>(sprite) + 0x8A, nullptr, ticks)))
    return 0;
  const Word old_x = field<Word>(sprite, 8);
  const Word x = field<Word>(sprite, 0xB3);
  if (old_x == x) {
    const Word old_y = field<Word>(sprite, 0xC);
    const Word y = field<Word>(sprite, 0xB7);
    if (old_y == y)
      return 0;
  }
  const Word old_right = field<Word>(sprite, 0x10);
  const Word old_y = field<Word>(sprite, 0xC);
  const Word old_bottom = field<Word>(sprite, 0x14);
  const Word y = field<Word>(sprite, 0xB7);
  field<Word>(sprite, 8) = x;
  field<Word>(sprite, 0xC) = y;
  field<Word>(sprite, 0x10) = x + (old_right - old_x);
  field<Word>(sprite, 0x14) = y + (old_bottom - old_y);
  return 1;
}
} // namespace nr2003::menus
