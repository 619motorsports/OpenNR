#include "main_model_render_selection.h"
#include "../physics/track_coordinates.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "network/context_protected.h"
#include "network/context_protocol.h"

#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl update_model_render_offsets_00565740(void *);
void __cdecl
update_model_render_surface_coefficients_00556940(void *, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);

// Stock Server .data bytes, not the Main style globals.
volatile std::uint32_t model_frame_styles_0074b9e0[2]{4, 1};
extern const std::uint32_t surface_weight_006f54b8[]{
    0,          0x40000000, 0x40000000, 0x40000000, 0x40000000,
    0x41a00000, 0x41a00000, 0x40000000, 0x40000000, 0,
    0,          0,          0x40000000, 0,          0x40000000,
    0x40000000, 0x40000000, 0,          0,          0};

namespace {
using Word = std::uint32_t;

#pragma pack(push, 1)
template <class T> struct Unaligned {
  T value;
};
#pragma pack(pop)

template <class T = Word> volatile T &field(const void *base, Word offset = 0) {
  return reinterpret_cast<volatile Unaligned<T> *>(
             reinterpret_cast<std::uintptr_t>(base) + offset)
      ->value;
}

constexpr auto *cell(Word address) {
  return server_zero_state_00760000 + (address - 0x760000u);
}

const Word half_006e944c = 0x3f000000;
const Word zero_006e9454 = 0;
const Word minimum_006f42cc = 0xbe75c28f;
const Word surface_kind_006f5520[]{0, 1, 1, 4, 1, 2, 2, 2, 3, 0,
                                   0, 0, 0, 0, 2, 2, 0, 0, 0, 0};

// 00560060..005600BA. The final two cases add the common frame and apply a
// bias.
__declspec(noinline) void __cdecl model_frame_suspension_00560060(Word wheel) {
  switch (wheel) {
  case 0: {
    const auto *frame = field<void *>(cell(0xc07530));
    __asm {
            mov eax, frame
            fld dword ptr [eax + 4ch]
    }
    return;
  }
  case 1: {
    const auto *frame = field<void *>(cell(0xc07380));
    __asm {
            mov eax, frame
            fld dword ptr [eax + 4ch]
    }
    return;
  }
  case 2:
    __asm {
            mov edx, dword ptr [server_zero_state_00760000 + 4a7524h]
            mov eax, dword ptr [server_zero_state_00760000 + 4a72c4h]
            fld dword ptr [edx + 4ch]
            fadd dword ptr [eax + 4ch]
            fadd dword ptr [server_zero_state_00760000 + 4a770ch]
    }
    return;
  case 3:
    __asm {
            mov ecx, dword ptr [server_zero_state_00760000 + 4a7528h]
            mov edx, dword ptr [server_zero_state_00760000 + 4a72c4h]
            fld dword ptr [ecx + 4ch]
            fadd dword ptr [edx + 4ch]
            fsub dword ptr [server_zero_state_00760000 + 4a770ch]
    }
    return;
  default:
    __asm {
        fld dword ptr [zero_006e9454]
    }
    return;
  }
}

// 00562A60..00562A74. The original sends the model in ECX.
__declspec(noinline) void *__fastcall
model_render_offset_00562a60(void *model) {
  return static_cast<std::uint8_t *>(model_render_configuration_004284f0(
             static_cast<std::uint8_t *>(model) + 0x58e)) +
         0x1c0;
}

// 00565680..00565734. Read the angles again after each output store.
__declspec(noinline) void __cdecl
update_model_render_steering_00565680(void *model) {
  const auto *configuration = model_render_configuration_004284f0(
      static_cast<std::uint8_t *>(model) + 0x58e);
  std::uint8_t negative;
  __asm {
        mov ecx, model
        mov eax, configuration
        fld dword ptr [ecx + 158ch]
        fsin
        fmul dword ptr [eax + 1bch]
        fchs
        fld dword ptr [ecx + 1588h]
        fsin
        fmul st(0), st(1)
        fsubr dword ptr [eax + 1b0h]
        fstp dword ptr [ecx + 1594h]
        fld dword ptr [ecx + 1588h]
        fcos
        fmul st(0), st(1)
        fadd dword ptr [eax + 1b4h]
        fstp dword ptr [ecx + 1598h]
        fstp st(0)
        fld dword ptr [ecx + 158ch]
        fcos
        fmul dword ptr [eax + 1bch]
        fadd dword ptr [eax + 1b8h]
        fstp dword ptr [ecx + 159ch]
        fld dword ptr [eax + 1b4h]
        fcomp dword ptr [zero_006e9454]
        mov dword ptr [ecx + 15a4h], 0
        fnstsw ax
        test ah, 5
        setnp negative
  }
  field(model, 0x15a0) = negative ? 0xbe19999au : 0x3e19999au;
  field(model, 0x15a8) = negative ? 0xbf333333u : 0x3f333333u;
}

} // namespace

// 00554C30..00554C4C. Read the selector again after the steering or offset
// update.
__declspec(noinline) Word __cdecl car_packet_flag_00554c30() {
  const auto mode = field(cell(0xbf5f10));
  return mode == 5 || mode == 6 || mode == 7;
}

// 00551390..00551395. Only AL carries the result.
__declspec(noinline) std::uint8_t __cdecl model_frame_enabled_00551390() {
  return field<std::uint8_t>(cell(0xbf5e74));
}

namespace {

void publish_blend(void *model, Word *home, bool complement, Word numerator,
                   const void *denominator) {
  // Modes 1 and 5 write the difference into the original caller's argument
  // word.
  const auto *source = cell(numerator);
  if (complement) {
    const auto total = field(denominator);
    *static_cast<volatile Word *>(home) = total - field(source);
    source = reinterpret_cast<std::uint8_t *>(home);
  }
  __asm {
        mov eax, source
        mov ecx, denominator
        mov edx, model
        fild dword ptr [eax]
        fidiv dword ptr [ecx]
        fstp dword ptr [edx + 1590h]
  }
}

// 00551770..005517E3. The enabled tail selects its own model, not the entry
// argument.
void refresh_selected_model() {
  auto *model = model_render_record_00562a80(selected_model_index_0055a610());
  field(cell(0xbf2a70)) = field(model, 0x5aa);
  auto *sample = cell(0xbf2d70);
  for (Word wheel = 0; wheel != 4; ++wheel, sample += 0xa39) {
    const auto surface = field(sample - 0x20);
    reinterpret_cast<ModelFrameCarRow *>(sample - 0x2e0)->refresh_0054d120();
    const auto auxiliary = field(sample);
    const auto material = surface_kind_006f5520[surface];
    const auto *weight = surface_weight_006f54b8 + surface;
    Word unweighted, weighted;
    __asm {
            mov eax, sample
            mov edx, weight
            fld dword ptr [eax - 10h]
            fstp dword ptr [unweighted]
            fld dword ptr [eax - 0ch]
            fmul dword ptr [edx]
            fstp dword ptr [weighted]
    }
    update_model_render_surface_coefficients_00556940(
        model, wheel, material, weighted, unweighted, auxiliary);
  }
}
} // namespace

// 005513A0..00551426. Round the base in the caller's wheel argument word.
__declspec(noinline) void __cdecl model_frame_height_005513a0(Word wheel) {
  auto *home = static_cast<Word *>(_AddressOfReturnAddress()) + 1;
  const volatile Word captured_wheel = wheel;
  if (captured_wheel < 2) {
    *static_cast<volatile Word *>(home) =
        field(cell(captured_wheel == 0 ? 0xbf5de4 : 0xbf5dfc));
  } else {
    __asm {
            fld dword ptr [server_zero_state_00760000 + 495e1ch]
            fsin
            fmul dword ptr [server_zero_state_00760000 + 4a740ch]
            cmp captured_wheel, 2
            je add_base
            fsubr dword ptr [server_zero_state_00760000 + 495e14h]
            jmp save_base
        add_base:
            fadd dword ptr [server_zero_state_00760000 + 495e14h]
        save_base:
            mov eax, home
            fstp dword ptr [eax]
    }
  }
  __asm {
        push captured_wheel
        call model_frame_suspension_00560060
        mov eax, home
        fadd dword ptr [eax]
        add esp, 4
        fcom dword ptr [zero_006e9454]
        fnstsw ax
        test ah, 41h
        jne test_lower
        fstp st(0)
        fld dword ptr [zero_006e9454]
        jmp height_ready
    test_lower:
        fcom dword ptr [minimum_006f42cc]
        fnstsw ax
        test ah, 5
        jp height_ready
        fstp st(0)
        fld dword ptr [minimum_006f42cc]
    height_ready:
  }
}

// 00551430..0055145A. Select the fourth operand for every index above two.
__declspec(noinline) void __cdecl model_frame_lateral_00551430(Word wheel) {
  const auto *value = cell(wheel == 0   ? 0xbf5df4
                           : wheel == 1 ? 0xbf5e0c
                           : wheel == 2 ? 0xbf5e24
                                        : 0xbf5e2c);
  __asm {
        mov eax, value
        fld dword ptr [eax]
  }
}

// 00551460..0055148A. Return the selected memory load in ST0.
__declspec(noinline) void __cdecl model_frame_motion_00551460(Word wheel) {
  const auto *value = cell(wheel == 0   ? 0xbf5df8
                           : wheel == 1 ? 0xbf5e10
                           : wheel == 2 ? 0xbf5e28
                                        : 0xbf5e30);
  __asm {
        mov eax, value
        fld dword ptr [eax]
  }
}

// Server 005514A0..005517E3 pairs with Main 00551990..00551CD3.
__declspec(noinline) void __cdecl
select_model_render_frame_005514a0(void *model_argument) {
  auto *home = static_cast<Word *>(_AddressOfReturnAddress()) + 1;
  auto *model = static_cast<std::uint8_t *>(model_argument);
  for (Word wheel = 0; wheel != 4; ++wheel) {
    auto *lateral = model + 0x1568 + wheel * 4;
    __asm {
            mov ebx, lateral
            push wheel
            call model_frame_height_005513a0
            fstp dword ptr [ebx - 10h]
            push wheel
            call model_frame_lateral_00551430
            fstp dword ptr [ebx]
            push wheel
            call model_frame_motion_00551460
            fstp dword ptr [ebx + 10h]
            add esp, 0ch
    }
  }
  __asm {
        mov ecx, model
        fld dword ptr [server_zero_state_00760000 + 495dech]
        fadd dword ptr [server_zero_state_00760000 + 495e04h]
        fmul dword ptr [half_006e944c]
        fstp dword ptr [ecx + 1554h]
  }
  const auto *render_offset = model_render_offset_00562a60(model);
  __asm {
        mov ecx, model
        mov eax, render_offset
        fld dword ptr [server_zero_state_00760000 + 495e4ch]
        fadd dword ptr [eax]
        fstp dword ptr [ecx + 153ch]
        fld dword ptr [server_zero_state_00760000 + 495e54h]
        fmul dword ptr [half_006e944c]
        fadd dword ptr [eax + 4]
        fstp dword ptr [ecx + 1540h]
        fld dword ptr [server_zero_state_00760000 + 495e5ch]
        fadd dword ptr [eax + 8]
        fstp dword ptr [ecx + 1544h]
        mov eax, dword ptr [server_zero_state_00760000 + 495f18h]
        fld dword ptr [ecx + 490h]
        mov dword ptr [ecx + 154ch], eax
        mov eax, dword ptr [server_zero_state_00760000 + 4953f4h]
        mov dword ptr [ecx + 1550h], eax
        mov edx, dword ptr [server_zero_state_00760000 + 495408h]
        fstp dword ptr [ecx + 1508h]
        fld dword ptr [ecx + 4dch]
        fstp dword ptr [ecx + 151ch]
        mov dword ptr [ecx + 1548h], edx
  }

  auto *first_lock = model + 0x4bc;
  lock_protected_005f53a0(first_lock);
  const auto *first_key = field<void *>(model, 0x4b8);
  const auto *first_encoded = field<void *>(model, 0x4b0);
  network::xor_bytes_00425e80(model + 0x4b0, nullptr, home, first_encoded,
                              first_key, 4);
  unlock_protected_005f53b0(first_lock);
  field(model, 0x1520) = *static_cast<volatile Word *>(home);

  auto *second_lock = model + 0x4ec;
  lock_protected_005f53a0(second_lock);
  const auto *second_key = field<void *>(model, 0x4e8);
  const auto *second_encoded = field<void *>(model, 0x4e0);
  const auto key = field(second_key);
  *static_cast<volatile Word *>(home) = key ^ field(second_encoded);
  unlock_protected_005f53b0(second_lock);
  Word flags;
  __asm {
        mov ecx, model
        mov edx, home
        fld dword ptr [ecx + 50ch]
        mov eax, dword ptr [edx]
        fstp dword ptr [ecx + 1528h]
        fld dword ptr [ecx + 510h]
        mov dword ptr [ecx + 1524h], eax
        mov eax, dword ptr [ecx + 14fch]
        fstp dword ptr [ecx + 152ch]
        mov flags, eax
  }

  field(model, 0x14fc) = (flags & ~7u) | (model_frame_styles_0074b9e0[1] & 7u);
  field(model, 0x1500) = field(cell(0xbf5ed0));
  field(model, 0x1504) = field(cell(0xbf5ed4));
  field<std::uint8_t>(model, 0x14fb) = 1;
  field(model, 0x15ac) = field(cell(0x762754));
  const auto *configuration =
      model_render_configuration_004284f0(model + 0x58e);
  const auto style = model_frame_styles_0074b9e0[1];
  const auto variant = model_frame_styles_0074b9e0[0];
  // The configuration result remains as the unused fifth stack word.
  __asm {
        mov ecx, model
        push configuration
        push variant
        push style
        lea edx, [ecx + 158ch]
        push edx
        lea eax, [ecx + 1588h]
        push eax
        call model_render_style_pair_00565350
        add esp, 14h
  }

  switch (field(cell(0xbf5f10))) {
  case 0:
    field(model, 0x1590) = 0;
    break;
  case 1:
    update_model_render_steering_00565680(model);
    publish_blend(model, home, true, 0xbf5f08, cell(0xbf5e64));
    break;
  case 2:
  case 3:
    update_model_render_steering_00565680(model);
    field(model, 0x1590) = 0x3f800000;
    break;
  case 4:
    update_model_render_steering_00565680(model);
    publish_blend(model, home, false, 0xbf5f08, cell(0xbf5e64));
    break;
  case 5:
    update_model_render_offsets_00565740(model);
    publish_blend(model, home, true, 0xbf5e7c, cell(0xbf5e80));
    break;
  case 6:
    update_model_render_offsets_00565740(model);
    field(model, 0x1590) = 0x3f800000;
    break;
  case 7:
    update_model_render_offsets_00565740(model);
    publish_blend(model, home, false, 0xbf5e7c, cell(0xbf5e80));
    break;
  }
  const auto flag = car_packet_flag_00554c30();
  field(model, 0x14fc) =
      (field(model, 0x14fc) & ~0x18u) | ((flag << 3) & 0x18u);
  if (model_frame_enabled_00551390())
    refresh_selected_model();
}
} // namespace nr2003::server

#else

#include <intrin.h>

namespace nr2003::core {
extern std::uint8_t server_background_pending_00bf6e04[];
extern const std::uint8_t track_response_positive_scale_006f52cc[];
} // namespace nr2003::core

namespace nr2003::network {

// The native caller reads the result from x87 ST0.
void __cdecl model_frame_suspension_00560550(std::uint32_t wheel) {
  using nr::physics::track_zero_006ea454;
  switch (wheel) {
  case 0:
    __asm {
            mov eax, dword ptr [model_frame_view_00c084c0]
            fld dword ptr [eax + 4ch]
    }
    return;
  case 1:
    __asm {
            mov ecx, dword ptr [model_frame_view_00c08310]
            fld dword ptr [ecx + 4ch]
    }
    return;
  case 2:
    __asm {
            mov edx, dword ptr [model_frame_view_00c084b4]
            mov eax, dword ptr [model_frame_view_00c08254]
            fld dword ptr [edx + 4ch]
            fadd dword ptr [eax + 4ch]
            fadd dword ptr [model_frame_view_00c0869c]
    }
    return;
  case 3:
    __asm {
            mov ecx, dword ptr [model_frame_view_00c084b8]
            mov edx, dword ptr [model_frame_view_00c08254]
            fld dword ptr [ecx + 4ch]
            fadd dword ptr [edx + 4ch]
            fsub dword ptr [model_frame_view_00c0869c]
    }
    return;
  default:
    __asm {
        fld dword ptr [track_zero_006ea454]
    }
    return;
  }
}

// Main 00551880..00551885, 6 bytes. Return the unmodified flag byte.
std::uint8_t __cdecl model_frame_enabled_00551880() {
  return *static_cast<volatile std::uint8_t *>(
      core::server_background_pending_00bf6e04);
}

// Main 00551890. Preserve the incoming wheel value while using its argument
// home as scratch.
void __cdecl model_frame_height_00551890(std::uint32_t wheel) {
  auto *argument_home =
      static_cast<std::uint32_t *>(_AddressOfReturnAddress()) + 1;
  const volatile std::uint32_t captured_wheel = wheel;
  if (captured_wheel == 0) {
    *static_cast<volatile std::uint32_t *>(argument_home) =
        *reinterpret_cast<volatile std::uint32_t *>(model_frame_view_00bf6d74);
  } else if (captured_wheel == 1) {
    *static_cast<volatile std::uint32_t *>(argument_home) =
        *reinterpret_cast<volatile std::uint32_t *>(model_frame_view_00bf6d8c);
  } else {
    __asm {
            fld dword ptr [model_frame_view_00bf6dac]
            fsin
            fmul dword ptr [model_frame_view_00c0839c]
            cmp captured_wheel, 2
            je add_base
            fsubr dword ptr [model_frame_view_00bf6da4]
            jmp save_base
        add_base:
            fadd dword ptr [model_frame_view_00bf6da4]
        save_base:
            mov eax, argument_home
            fstp dword ptr [eax]
    }
  }

  const auto *minimum = core::track_response_positive_scale_006f52cc;
  using nr::physics::track_zero_006ea454;
  __asm {
        push captured_wheel
        call model_frame_suspension_00560550
        mov eax, argument_home
        fadd dword ptr [eax]
        add esp, 4
        fcom dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jne test_minimum
        fstp st(0)
        fld dword ptr [track_zero_006ea454]
        jmp height_ready
    test_minimum:
        mov eax, minimum
        fcom dword ptr [eax]
        fnstsw ax
        test ah, 5
        jp height_ready
        fstp st(0)
        mov eax, minimum
        fld dword ptr [eax]
    height_ready:
  }
}

// Main 004284F0, 25 bytes. Keep unsigned wrap and the single index read.
void *__cdecl model_render_configuration_004284f0(void *state) {
  const auto index = *reinterpret_cast<volatile std::uint32_t *>(
      reinterpret_cast<std::uintptr_t>(state) + 8u);
  return reinterpret_cast<void *>(
      reinterpret_cast<std::uintptr_t>(
          model_render_configuration_bank_008726f8) +
      index * 0xe00u);
}
} // namespace nr2003::network
#endif
