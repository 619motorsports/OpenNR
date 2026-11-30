#pragma runtime_checks("", off)
#include "car_packet_queries.h"
#include "game_server_session_transition.h"
#include "game_server_track_reset_providers.h"
#include "graphics/main_model_render_update.h"
#include "network/session_protected_double.h"
#include "physics/model_damage_totals.h"
#include "physics/track_initialization.h"
#include "random.h"
#include "task_scheduler.h"

namespace nr2003::core {
// Main 00554FA0 loads one Float32 and returns its value through x87 ST0.
__declspec(noinline) float __cdecl car_packet_x87_00554fa0() {
  return *reinterpret_cast<const volatile float *>(car_query_float_00bf6360);
}
// Main 005550C0 selects a z cutoff or a motion-angle cutoff.
// Keep the first x87 magnitude in ST0 for the native angle calculation.
__declspec(noinline) std::uint32_t __cdecl car_packet_value_005550c0() {
  std::uint16_t status;
  __asm {
        fld	dword ptr [offset car_query_motion_x_00bf6d88]
        fabs
        fcom	qword ptr [offset nr::physics::track_constant_006e9808]
        fnstsw	ax
        mov	status, ax
  }
  if ((status & 0x0100u) != 0u) {
    // C0 also selects this path for an unordered first comparison.
    __asm {
            fstp	st(0)
            fld	dword ptr [offset car_query_motion_z_00bf6db8]
            fabs
            fcomp	qword ptr [offset random_five_006ed050]
            fnstsw	ax
            mov	status, ax
    }
  }
  else {
    __asm {
            fld	dword ptr [offset car_query_motion_x_00bf6d88]
            fsub	dword ptr [offset car_query_motion_z_00bf6db8]
            fabs
            fxch	st(1)
            fpatan
            fcomp	qword ptr [offset car_query_angle_006ef7f8]
            fnstsw	ax
            mov	status, ax
    }
  }
  // C0 or C3 means less, equal, or unordered; native returns one only for
  // greater.
  return (status & 0x4100u) == 0u;
}
// Main 005550A0 returns one only for an ordered magnitude below 0.1.
__declspec(noinline) std::uint32_t __cdecl car_packet_convert_005550a0() {
  std::uint16_t status;
  // Keep this x87 compare to preserve the native status and exception behavior.
  __asm {
        fld	dword ptr [offset car_query_motion_z_00bf6db8]
        fabs
        fcomp	qword ptr [offset car_query_tenth_006ef6c8]
        fnstsw	ax
        mov	status, ax
  }
  return ((status >> 8) & 5u) == 1u;
}
// Main 00555080 returns one only for an ordered magnitude below 0.1.
__declspec(noinline) std::uint32_t __cdecl car_packet_convert_00555080() {
  std::uint16_t status;
  // Keep this x87 compare to preserve the native status and exception behavior.
  __asm {
        fld	dword ptr [offset car_query_motion_x_00bf6d88]
        fabs
        fcomp	qword ptr [offset car_query_tenth_006ef6c8]
        fnstsw	ax
        mov	status, ax
  }
  return ((status >> 8) & 5u) == 1u;
}
// Main 00554F10 scales the rate and clamps x87 ST0 to [300, 32000].
// Keep naked: one caller chains the extended ST0 value into more x87 math.
__declspec(naked) float __cdecl car_packet_x87_00554f10() {
  __asm {
        fld	dword ptr [offset car_query_motion_rate_00bf6dc8]
        fmul	dword ptr [offset car_query_rate_scale_006f5a54]
        fcom	dword ptr [offset network::model_render_constant_006ecff8]
        fnstsw	ax
        test	ah, 05h
        jp loc_00554f32
        fstp	st(0)
        fld	dword ptr [offset network::model_render_constant_006ecff8]
        ret
    loc_00554f32:
        fcom	dword ptr [offset network::model_render_constant_006f51f4]
        fnstsw	ax
        and	eax, 04100h
        jne loc_00554f49
        fstp	st(0)
        fld	dword ptr [offset network::model_render_constant_006f51f4]
    loc_00554f49:
        ret
  }
}
// Main 005A1DE0 selects a model frame mode when both checks pass.
__declspec(noinline) std::uint32_t __cdecl car_packet_mode_005a1de0() {
  const bool server_mode = in_server_005f8890();
  const std::int32_t model_index = selected_server_model_0055ab00();
  std::uint8_t *model =
      server_mode ? nr::physics::get_model_record_004f5970(model_index)
                  : server_model_interface_00562f70(
                        static_cast<std::uint32_t>(model_index));
  const std::uint32_t frame_mode =
      *reinterpret_cast<const volatile std::uint32_t *>(model + 0x5AE);
  if (car_packet_enabled_005a1e30() != 0u &&
      static_cast<std::uint8_t>(car_packet_ratio_005a1e40()) != 0u) {
    return track_reset_frame_mode_005a1f00(
        reinterpret_cast<void *>(static_cast<std::uintptr_t>(frame_mode)));
  }
  return 2;
}
// Main 005A1E30, 3 bytes. Return the native AL byte.
__declspec(noinline) std::uint8_t __cdecl car_packet_enabled_005a1e30() {
  return 1;
}
// Main 005A1E40 computes a motion ratio and returns its native AL predicate.
std::uint8_t __cdecl car_packet_ratio_005a1e40() {
  const std::uint32_t mode = car_packet_mode_00555060();
  if (static_cast<std::int32_t>(mode) < 2) {
    return 0;
  }

  auto *configuration =
      reinterpret_cast<network::ProtectedDoubleConfiguration *>(
          network::protected_double_configuration_00c055c0);
  std::uint32_t *rate_field = configuration->field_00557d60(mode + 0x66u);
  std::uint32_t *scale_field = configuration->field_00557d60(0x6Eu);

  float normalized_rate;
  __asm {
        call car_packet_x87_00554f10
        mov ecx, dword ptr [rate_field]
        fld dword ptr [ecx]
        mov ecx, dword ptr [scale_field]
        fmul dword ptr [ecx]
        fdivp st(1), st
        fmul dword ptr [car_query_ratio_scale_006f6f10]
        fstp dword ptr [normalized_rate]
  }

  float motion_y;
  float average;
  __asm {
        push 1
        call car_packet_motion_00551950
        add esp, 4
        fstp dword ptr [motion_y]
        push 0
        call car_packet_motion_00551950
        add esp, 4
    // Keep motion(0) in ST0 until the average is stored.
        fadd dword ptr [motion_y]
        fmul dword ptr [nr::physics::track_half_006ea44c]
        fstp dword ptr [average]
  }

  float absolute_average;
  __asm {
        mov eax, dword ptr [average]
        and eax, 07fffffffh
        mov dword ptr [absolute_average], eax
  }

  std::uint16_t status;
  __asm {
        fld dword ptr [absolute_average]
        fcomp dword ptr [menus::audio_percent_scale_006ea4a4]
        fnstsw ax
        mov status, ax
  }
  if ((status & 0x4100u) != 0u) {
    return 0;
  }

  std::uint8_t result = 0;
  __asm {
        fld dword ptr [normalized_rate]
        fdiv dword ptr [absolute_average]
        fcom dword ptr [track_reset_literal_006f49dc]
        fnstsw ax
        and eax, 04100h
        jnz ratio_below_minimum
        fcomp dword ptr [track_reset_literal_006f6f0c]
        fnstsw ax
        test ah, 05h
        jp ratio_done
        mov byte ptr [result], 1
        jmp ratio_done
    ratio_below_minimum:
        fstp st(0)
    ratio_done:
  }
  return result;
}
// Main 00551950, 43 bytes. Return the selected Float32 sample through ST0.
__declspec(noinline) float __cdecl
car_packet_motion_00551950(std::uint32_t index) {
  switch (index) {
  case 0:
    return *reinterpret_cast<const volatile float *>(
        car_query_motion_x_00bf6d88);
  case 1:
    return *reinterpret_cast<const volatile float *>(
        car_query_motion_y_00bf6da0);
  case 2:
    return *reinterpret_cast<const volatile float *>(
        car_query_motion_z_00bf6db8);
  default:
    return *reinterpret_cast<const volatile float *>(
        car_query_motion_other_00bf6dc0);
  }
}
} // namespace nr2003::core
