#pragma runtime_checks("", off)
#include "graphics/main_model_render_selection.h"
#include "recorded_model_activation.h"
#include "session_model_geometry.h"

namespace nr2003::server {
bool __cdecl in_server_005f83a0();
std::uint32_t __cdecl track_reset_frame_mode_005a1a10(void *frame);
extern std::uint8_t rule_model_records_00acbaa0[];

const double track_constant_006e8808 = 1.0;

namespace {
// Float32 and Float64 literals from the stock Server .rdata.
const float rate_scale_006f4a54 = 0x1.3193d6p+3f;
const float rate_minimum_006ebff8 = 300.0f;
const float rate_maximum_006f41f4 = 32000.0f;
const double small_motion_006ee6c8 = 0x1.999999999999ap-4;
const double motion_angle_cutoff_006ee7f8 = 0x1.6666666666666p-2;
const double motion_z_cutoff_006ec050 = 5.0;
const float ratio_scale_006f5f10 = 0x1.ace688p-4f;
const float ratio_floor_006f39dc = 0x1.b33334p-1f;
const float ratio_ceiling_006f5f0c = 0x1.2b851ep+0f;

// CRT_SETUP_RECORD(2509) supplies this live configuration record.
enum : unsigned {
  ratio_configuration_offset = 0x00c04630u - 0x00760000u,
  ratio_factor_offset = 0x6eu * 4u,
};
} // namespace

// 00554AB0 returns the live Float32 at 00BF53D0 through ST0.
__declspec(noinline) float __cdecl car_packet_load_float_00554ab0() {
  return *reinterpret_cast<const volatile float *>(server_zero_state_00760000 +
                                                   (0x00bf53d0 - 0x00760000));
}

// 00554A20 scales the live rate at 00BF5E38. Keep the in-range or unordered
// result in extended ST0; the two clamps replace only ordered strict extremes.
__declspec(naked) float __cdecl car_packet_clamped_rate_00554a20() {
  __asm {
        fld dword ptr [server_zero_state_00760000 + 495e38h]
        fmul dword ptr [rate_scale_006f4a54]
        fcom dword ptr [rate_minimum_006ebff8]
        fnstsw ax
        test ah, 05h
        jp compare_maximum
        fstp st(0)
        fld dword ptr [rate_minimum_006ebff8]
        ret
    compare_maximum:
        fcom dword ptr [rate_maximum_006f41f4]
        fnstsw ax
        and eax, 04100h
        jne rate_ready
        fstp st(0)
        fld dword ptr [rate_maximum_006f41f4]
    rate_ready:
        ret
  }
}

std::uint32_t __cdecl car_packet_style_00554b70() {
  return model_frame_styles_0074b9e0[1];
}

// The two 0.1 checks return one only for ordered strict less-than.
__declspec(noinline) std::uint32_t __cdecl
car_packet_motion_x_small_00554b90() {
  std::uint16_t status;
  __asm {
        fld dword ptr [server_zero_state_00760000 + 495df8h]
        fabs
        fcomp qword ptr [small_motion_006ee6c8]
        fnstsw ax
        mov status, ax
  }
  return (status & 0x0500u) == 0x0100u;
}

__declspec(noinline) std::uint32_t __cdecl
car_packet_motion_z_small_00554bb0() {
  std::uint16_t status;
  __asm {
        fld dword ptr [server_zero_state_00760000 + 495e28h]
        fabs
        fcomp qword ptr [small_motion_006ee6c8]
        fnstsw ax
        mov status, ax
  }
  return (status & 0x0500u) == 0x0100u;
}

// 00554BD0 uses |Z| if |X| is less than 1 or unordered. Otherwise FPATAN
// takes |X(late) - Z| and the original |X|, in that order, as atan2 inputs.
__declspec(noinline) std::uint32_t __cdecl
car_packet_motion_above_cutoff_00554bd0() {
  std::uint16_t status;
  __asm {
        fld dword ptr [server_zero_state_00760000 + 495df8h]
        fabs
        fcom qword ptr [track_constant_006e8808]
        fnstsw ax
        test ah, 01h
        jne compare_z
        fld dword ptr [server_zero_state_00760000 + 495df8h]
        fsub dword ptr [server_zero_state_00760000 + 495e28h]
        fabs
        fxch st(1)
        fpatan
        fcomp qword ptr [motion_angle_cutoff_006ee7f8]
        jmp compare_done
    compare_z:
        fstp st(0)
        fld dword ptr [server_zero_state_00760000 + 495e28h]
        fabs
        fcomp qword ptr [motion_z_cutoff_006ec050]
    compare_done:
        fnstsw ax
        mov status, ax
  }
  return (status & 0x4100u) == 0u;
}

// 005A1D60 reads the argument homes in order 3, 1, 2, stopping early.
__declspec(noinline) std::uint32_t __cdecl
car_packet_control_mode_005a1d60(volatile std::uint32_t x_small,
                                 volatile std::uint32_t z_small,
                                 volatile std::uint32_t motion_above_cutoff) {
  if (motion_above_cutoff != 0u)
    return 1u;
  if (x_small == 0u)
    return 0u;
  return z_small != 0u ? 3u : 2u;
}

// 005A1940 sets only AL.
__declspec(noinline) std::uint8_t __cdecl car_packet_enabled_005a1940() {
  return 1;
}

// 005A1950. Keep X in ST0 and round only Y before adding the motion samples.
__declspec(naked) std::uint8_t __cdecl car_packet_ratio_005a1950() {
  __asm {
        sub esp, 0ch
        call car_packet_style_00554b70
        cmp eax, 2
        jl ratio_rejected

        push esi
        add eax, 66h
        push edi
        // Inline the two 00557870 field addresses; LEA wraps at 32 bits.
        mov ecx, offset server_zero_state_00760000 + ratio_configuration_offset
        lea esi, [ecx + eax * 4]
        lea edi, [ecx + ratio_factor_offset]
        call car_packet_clamped_rate_00554a20
        fld dword ptr [esi]
        fmul dword ptr [edi]
        push 1
        fdivp st(1), st(0)
        fmul dword ptr [ratio_scale_006f5f10]
        fstp dword ptr [esp + 14h]
        call model_frame_motion_00551460
        fstp dword ptr [esp + 0ch]
        push 0
        call model_frame_motion_00551460
        fadd dword ptr [esp + 10h]
        add esp, 8
        fmul dword ptr [session_half_006e944c]
        fstp dword ptr [esp + 0ch]
        mov eax, dword ptr [esp + 0ch]
        and eax, 07fffffffh
        mov dword ptr [esp + 8], eax
        fld dword ptr [esp + 8]
        fcomp dword ptr [session_percent_006e94a4]
        pop edi
        pop esi
        fnstsw ax
        and eax, 04100h
        jne ratio_rejected

        // With ESI and EDI restored, +8 holds the rate and +0 the magnitude.
        fld dword ptr [esp + 8]
        fdiv dword ptr [esp]
        fcom dword ptr [ratio_floor_006f39dc]
        fnstsw ax
        and eax, 04100h
        jne ratio_pop_rejected
        fcomp dword ptr [ratio_ceiling_006f5f0c]
        fnstsw ax
        test ah, 5
        jp ratio_rejected
        mov al, 1
        add esp, 0ch
        ret

    ratio_pop_rejected:
        fstp st(0)
    ratio_rejected:
        xor al, al
        add esp, 0ch
        ret
  }
}

// 005A18F0. Read the frame before either packet gate.
__declspec(noinline) std::uint32_t __cdecl car_packet_mode_005a18f0() {
  const bool server = in_server_005f83a0();
  const auto index = selected_model_index_0055a610();
  // 004F5480 forms this address without checking the index.
  const auto model =
      server ? reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
                   index * 0x2214u
             : reinterpret_cast<std::uintptr_t>(
                   model_render_record_00562a80(index));
  auto *const frame = *reinterpret_cast<void *const volatile *>(model + 0x5aeu);
  if (car_packet_enabled_005a1940() == 0 || car_packet_ratio_005a1950() == 0)
    return 2;
  return track_reset_frame_mode_005a1a10(frame);
}
} // namespace nr2003::server
