#include "track_fields.h"

#if defined(NR2003_EXTENDED_X87)
#include "core/model_frame_lookups.h"
#include "core/server_material_state.h"
#include "core/x87_trig.h"
#include "physics/model_material_force.h"
#include "physics/track_path_startup_state.h"
#include "physics/track_surface_population.h"

#if !defined(__clang__) || !defined(_M_IX86)
#error The material initializer requires the selected Clang i686 x87 profile.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);
#endif

#if defined(NR2003_EXTENDED_X87) && defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
}
#endif

namespace nr::physics {

#if defined(NR2003_MATERIAL_FORCE_X87)
namespace {
__attribute__((always_inline)) inline volatile float &
force_component(void *pointer, std::uint32_t offset = 0) {
  return *reinterpret_cast<volatile float *>(
      reinterpret_cast<std::uintptr_t>(pointer) + offset);
}
__attribute__((always_inline)) inline long double
force_channel(const std::uint8_t *table, std::uint32_t channel,
              std::uint32_t kind) {
  const auto index = kind + (channel * 5u - 0x55u) * 4u;
  return *reinterpret_cast<const volatile float *>(
      reinterpret_cast<std::uintptr_t>(table) + index * 4u);
}
__attribute__((always_inline)) inline float force_float(std::uint32_t bits) {
  return __builtin_bit_cast(float, bits);
}
__attribute__((always_inline)) inline std::uint32_t force_bits(float value) {
  return __builtin_bit_cast(std::uint32_t, value);
}
} // namespace

// Main 00579F10..0057A119. The reused formals are genuine incoming DWORD homes.
long double __cdecl solve_material_force_00579f10(
    void *, void *, void *, std::uint32_t, std::uint32_t, float, const void *,
    const void *, const void *, float, float, std::uint32_t, float, float) {
  auto *const homes = reinterpret_cast<volatile std::uint32_t *>(
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8);
  auto &accumulated = *reinterpret_cast<void *volatile *>(homes);
  auto &normal = *reinterpret_cast<void *volatile *>(homes + 1);
  auto &response = *reinterpret_cast<void *volatile *>(homes + 2);
  auto &channel = homes[3];
  auto &kind = homes[4];
  auto &load = *reinterpret_cast<volatile float *>(homes + 5);
  auto &normal_direction = *reinterpret_cast<const void *volatile *>(homes + 6);
  auto &response_direction =
      *reinterpret_cast<const void *volatile *>(homes + 7);
  auto &force_direction = *reinterpret_cast<const void *volatile *>(homes + 8);
  auto &normal_response = *reinterpret_cast<volatile float *>(homes + 9);
  auto &tangent_response = *reinterpret_cast<volatile float *>(homes + 10);
  auto &normal_force_bits = homes[11];
  auto &tangent_force = *reinterpret_cast<volatile float *>(homes + 12);
  auto &speed = *reinterpret_cast<volatile float *>(homes + 13);
  const long double speed_left = speed;
  const long double speed_square = speed_left * static_cast<long double>(speed);
  volatile float square = static_cast<float>(speed_square);
  void *const normal_output = normal;
  const std::uint32_t saved_kind = kind;
  const std::uint32_t saved_channel = channel;
  force_component(normal_output) = 0.0f;

  const long double force_lookup = force_channel(
      nr2003::core::model_frame_channels_00d35a18, saved_channel, saved_kind);
  const long double force_square =
      force_lookup * static_cast<long double>(square);
  const long double normal_force =
      force_square * static_cast<long double>(force_float(normal_force_bits));
  const long double response_lookup = force_channel(
      nr2003::core::model_frame_channels_00d35928, saved_channel, saved_kind);
  const long double normal_damping =
      response_lookup * static_cast<long double>(normal_response);
  const void *const normal_axis = normal_direction;
  void *const vector_output = accumulated;
  const long double damping_speed =
      normal_damping * static_cast<long double>(speed);
  const long double normal_sum = normal_force + damping_speed;
  normal = reinterpret_cast<void *>(force_bits(static_cast<float>(normal_sum)));
  const long double normal_x =
      normal_sum * static_cast<long double>(
                       force_component(const_cast<void *>(normal_axis)));
  force_component(vector_output) = static_cast<float>(normal_x);
  const long double normal_y =
      static_cast<long double>(force_float(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(normal)))) *
      static_cast<long double>(
          force_component(const_cast<void *>(normal_axis), 4));
  force_component(vector_output, 4) = static_cast<float>(normal_y);
  const long double normal_z =
      static_cast<long double>(force_float(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(normal)))) *
      static_cast<long double>(
          force_component(const_cast<void *>(normal_axis), 8));
  force_component(vector_output, 8) = static_cast<float>(normal_z);

  const long double tangent_lookup = force_channel(
      nr2003::core::model_frame_channels_00d35a18, saved_channel, saved_kind);
  const long double tangent_square =
      tangent_lookup * static_cast<long double>(square);
  const void *const force_axis = force_direction;
  const long double tangent_scale =
      tangent_square * static_cast<long double>(tangent_force);
  volatile float tangent[3];
  tangent[0] = static_cast<float>(
      tangent_scale * static_cast<long double>(
                          force_component(const_cast<void *>(force_axis))));
  tangent[1] = static_cast<float>(
      tangent_scale * static_cast<long double>(
                          force_component(const_cast<void *>(force_axis), 4)));
  tangent[2] = static_cast<float>(
      tangent_scale * static_cast<long double>(
                          force_component(const_cast<void *>(force_axis), 8)));
  const long double tangent_lookup_response = force_channel(
      nr2003::core::model_frame_channels_00d35928, saved_channel, saved_kind);
  const long double tangent_damping =
      tangent_lookup_response * static_cast<long double>(tangent_response);
  const void *const response_axis = response_direction;
  const long double tangent_damping_speed =
      tangent_damping * static_cast<long double>(speed);
  volatile float damping[3];
  homes[13] =
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&damping[0]));
  kind =
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&tangent[0]));
  damping[0] = static_cast<float>(tangent_damping_speed *
                                  static_cast<long double>(force_component(
                                      const_cast<void *>(response_axis))));
  damping[1] = static_cast<float>(tangent_damping_speed *
                                  static_cast<long double>(force_component(
                                      const_cast<void *>(response_axis), 4)));
  channel =
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&tangent[0]));
  damping[2] = static_cast<float>(tangent_damping_speed *
                                  static_cast<long double>(force_component(
                                      const_cast<void *>(response_axis), 8)));
  auto *const sum = reinterpret_cast<volatile float *>(channel);
  auto *const first = reinterpret_cast<const volatile float *>(kind);
  auto *const second = reinterpret_cast<const volatile float *>(homes[13]);
  const long double sum_x =
      static_cast<long double>(first[0]) + static_cast<long double>(second[0]);
  const long double sum_y =
      static_cast<long double>(first[1]) + static_cast<long double>(second[1]);
  const long double sum_z =
      static_cast<long double>(first[2]) + static_cast<long double>(second[2]);
  sum[0] = static_cast<float>(sum_x);
  sum[1] = static_cast<float>(sum_y);
  sum[2] = static_cast<float>(sum_z);
  const long double z_left = tangent[2];
  const long double z_square = z_left * static_cast<long double>(tangent[2]);
  const long double y_left = tangent[1];
  const long double y_square = y_left * static_cast<long double>(tangent[1]);
  const long double zy_square = z_square + y_square;
  const long double x_left = tangent[0];
  const long double x_square = x_left * static_cast<long double>(tangent[0]);
  kind = force_bits(static_cast<float>(__builtin_sqrtl(zy_square + x_square)));
  const long double rounded_normal = force_float(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(normal)));
  speed = static_cast<float>(rounded_normal * static_cast<long double>(load));
  channel = homes[13] & 0x7fffffffu;
  const long double absolute_limit = force_float(channel);
  const long double cap =
      *reinterpret_cast<const volatile float *>(&material_force_cap_006f6614);
  const bool exceeds_cap = absolute_limit > cap;
  homes[13] = channel;
  if (exceeds_cap) {
    homes[13] = 0x471c4000u;
  }
  long double scale = static_cast<const volatile float &>(track_one_006e97d8);
  // Main 0057A077/0057A08A: compare and divide using the published limit word.
  const long double magnitude_for_compare = force_float(kind);
  const long double limit_for_compare = force_float(homes[13]);
  if (magnitude_for_compare > limit_for_compare) {
    const long double numerator = force_float(homes[13]);
    scale = numerator / static_cast<long double>(force_float(kind));
    kind = homes[13];
    tangent[0] =
        static_cast<float>(static_cast<long double>(tangent[0]) * scale);
    tangent[1] =
        static_cast<float>(static_cast<long double>(tangent[1]) * scale);
    tangent[2] =
        static_cast<float>(static_cast<long double>(tangent[2]) * scale);
  }
  const long double scaled_square = scale * static_cast<long double>(square);
  void *const response_output = response;
  homes[13] =
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&tangent[0]));
  force_component(response_output) = static_cast<float>(
      scaled_square * static_cast<long double>(tangent_force));
  void *const destination = accumulated;
  void *const current = accumulated;
  auto *const addition = reinterpret_cast<const volatile float *>(homes[13]);
  const long double final_x =
      static_cast<long double>(force_component(current)) +
      static_cast<long double>(addition[0]);
  const long double final_y =
      static_cast<long double>(force_component(current, 4)) +
      static_cast<long double>(addition[1]);
  const long double final_z =
      static_cast<long double>(force_component(current, 8)) +
      static_cast<long double>(addition[2]);
  force_component(destination) = static_cast<float>(final_x);
  force_component(destination, 4) = static_cast<float>(final_y);
  force_component(destination, 8) = static_cast<float>(final_z);
  homes[13] =
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(normal));
  homes[12] = homes[13] & 0x7fffffffu;
  const long double magnitude = force_float(kind);
  const long double quarter =
      *reinterpret_cast<const volatile float *>(&surface_quarter_006ea50c);
  const long double quarter_magnitude = magnitude * quarter;
  return quarter_magnitude + static_cast<long double>(tangent_force);
}
#elif defined(NR2003_EXTENDED_X87)
namespace {
// These read-only tables match at Main 006F6148/006F6198 and Server
// 006F5148/006F5198.
constexpr std::uint32_t force_words[]{
    0xc9802c80, 0xc9802c80, 0xc9802c80, 0xc9802c80, 0xc9802c80,
    0xc84d1400, 0xc8aae600, 0xc7a64780, 0xc8077300, 0xc65de000,
    0xc9802c80, 0xc70d6800, 0xc70d6800, 0xc6d22800, 0xc65de000,
    0xc65de000, 0xc91f59c0, 0xc9802c80, 0xc7966400, 0xc98d9a00,
};
constexpr std::uint32_t response_words[]{
    0xc6c35000, 0xc6c35000, 0xc6c35000, 0xc6c35000, 0xc6c35000,
    0xc61c4000, 0xc5c80000, 0xc66a6000, 0xc63b8000, 0xc66a6000,
    0xc68a4800, 0xc5098000, 0xc5c80000, 0xc47a0000, 0xc5098000,
    0xc5098000, 0xc68a4800, 0xc6b3b000, 0xc52f0000, 0xc47a0000,
};

#if !defined(NR2003_SERVER_FOREGROUND)
__attribute__((always_inline)) inline const volatile float &
material_input(const std::uint8_t *table, std::uint32_t index) {
  return *reinterpret_cast<const volatile float *>(
      reinterpret_cast<std::uintptr_t>(table) + index * 4u);
}
__attribute__((always_inline)) inline volatile float &
material_output(std::uint8_t *table, std::uint32_t index) {
  return *reinterpret_cast<volatile float *>(
      reinterpret_cast<std::uintptr_t>(table) + index * 4u);
}

void build_material_tables(const std::uint8_t *scalar, std::uint8_t *forces,
                           std::uint8_t *responses) {
  const long double half_scalar = material_input(scalar, 0) * 0.5L;
  for (std::uint32_t channel = 17; channel != 20; ++channel) {
    long double force_scale = 1.0L;
    long double response_scale = 1.0L;
    if (channel == 18) {
      force_scale = half_scalar;
      response_scale = __builtin_sqrtl(half_scalar);
    }
    for (std::uint32_t kind = 0; kind != 20; ++kind) {
      const auto index = (channel - 17u) * 20u + kind;
      const long double force_row =
          __builtin_bit_cast(float, force_words[channel]);
      const long double force_column =
          __builtin_bit_cast(float, force_words[kind]);
      const long double force_product = force_column * force_row;
      const long double force_scaled = force_product * force_scale;
      const long double force_sum = force_column + force_row;
      material_output(forces, index) =
          static_cast<float>(force_scaled / force_sum);

      const long double response_row =
          __builtin_bit_cast(float, response_words[channel]);
      const long double response_column =
          __builtin_bit_cast(float, response_words[kind]);
      const long double response_product = response_column * response_row;
      const long double response_scaled = response_product * response_scale;
      const long double response_sum = response_column + response_row;
      material_output(responses, index) =
          static_cast<float>(response_scaled / response_sum);
    }
  }
}
#endif
} // namespace

#if !defined(NR2003_SERVER_FOREGROUND)
// 00579CD0..00579D5D.
void __cdecl initialize_track_materials_00579cd0() {
  build_material_tables(nr2003::core::model_prepare_scalar_00b8f258,
                        nr2003::core::model_frame_channels_00d35a18,
                        nr2003::core::model_frame_channels_00d35928);
}
#endif
#else

// NR2003.exe 0x00579D60 through 0x00579DEC, both original dispatch domains.
std::uint32_t __cdecl map_track_material_00579d60(std::int32_t input) {
  switch (input) {
  case 1:
    return 1;
  case 2:
  case 9:
  case 0x801:
  case 0x809:
    return 2;
  case 12:
    return 3;
  case 3:
    return 4;
  case 4:
    return 5;
  case 5:
    return 6;
  case 6:
    return 7;
  case 7:
    return 8;
  case 8:
    return 9;
  case 0x802:
  case 0x80B:
    return 10;
  case 0x803:
    return 11;
  case 0x804:
    return 12;
  case 0x805:
  case 0x80A:
    return 13;
  case 0x806:
    return 14;
  case 0x807:
    return 15;
  case 0x808:
    return 16;
  default:
    return 0;
  }
}
#endif

} // namespace nr::physics

#if defined(NR2003_EXTENDED_X87) && defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// 0050FAA3 and 0050FB57 write the live track scale read by 0050FB90.
volatile float track_tire_wear_0074aa40 = 1.0f;
volatile float track_tire_heat_0074aa44 = 1.0f;

volatile float track_tire_wear_loss_0074aa48 = 0.2f;
volatile float track_tire_wear_exponent_0074aa4c = 1.0f;
volatile float track_material_grips_0074eb98[20] = {
    1.0f, 1.0f, 0.96f, 0.96f, 0.9f, 0.58f, 0.65f, 0.8f, 0.8f, 0.1f,
    0.9f, 1.0f, 0.45f, 0.7f,  0.4f, 0.4f,  0.8f,  0.9f, 1.0f, 1.0f,
};

// 0050FB90..0050FBD0 return one binary32 load in ST(0).
__declspec(noinline) long double __cdecl track_tire_wear_value_0050fb90() {
  return core::binding_load_float(track_tire_wear_0074aa40);
}

__declspec(noinline) long double __cdecl track_tire_heat_value_0050fba0() {
  return core::binding_load_float(track_tire_heat_0074aa44);
}

__declspec(noinline) long double __cdecl track_tire_wear_loss_value_0050fbb0() {
  return core::binding_load_float(track_tire_wear_loss_0074aa48);
}

__declspec(noinline) long double __cdecl
track_tire_wear_exponent_value_0050fbc0() {
  return core::binding_load_float(track_tire_wear_exponent_0074aa4c);
}

__declspec(noinline) long double __cdecl
track_material_grip_0050fbd0(std::uint32_t surface) {
  static constexpr float one = 1.0f; // 006E87D8
  const volatile float *source = &one;
  if (surface < 20)
    source = &track_material_grips_0074eb98[surface];
  return core::binding_load_float(*source);
}

// 0050FB50 copies the scalar words first, then walks the table forward.
void __cdecl write_track_material_record_0050fb50(const void *record) {
  struct __attribute__((packed, may_alias)) RawWord {
    std::uint32_t value;
  };
  const auto *source = static_cast<const std::uint8_t *>(record);
  const auto copy_word = [source](volatile float &destination,
                                  unsigned offset) {
    reinterpret_cast<volatile RawWord &>(destination).value =
        reinterpret_cast<const volatile RawWord *>(source + offset)->value;
  };
  copy_word(track_tire_wear_0074aa40, 0x50);
  copy_word(track_tire_heat_0074aa44, 0x54);
  copy_word(track_tire_wear_loss_0074aa48, 0x58);
  copy_word(track_tire_wear_exponent_0074aa4c, 0x5c);
  for (unsigned i = 0; i != 20; ++i)
    copy_word(track_material_grips_0074eb98[i], 4 * i);
}

namespace {
extern const std::uint32_t material_half_006e944c;
extern const std::uint32_t material_one_006e87d8;
using nr::physics::force_words;
using nr::physics::response_words;
} // namespace

// Server 005797E0..0057986D; 00572B37 calls this after the paths load.
// Keep half-scalar live across all rows and round only at the two stores.
__declspec(naked) void __cdecl initialize_track_materials_005797e0() {
  __asm {
        fld dword ptr [server_zero_state_00760000 + 42e2c8h]
        fmul dword ptr [material_half_006e944c]
        mov edx, 11h
    material_row:
        fld dword ptr [material_one_006e87d8]
        fld dword ptr [material_one_006e87d8]
        cmp edx, 12h
        jne material_row_index
        fstp st(0)
        fstp st(0)
        fld st(0)
        fld st(1)
        fsqrt
    material_row_index:
        lea ecx, [edx + edx*4 - 55h]
        xor eax, eax
        shl ecx, 4
    material_kind:
        fld dword ptr [force_words + edx*4]
        fld dword ptr [force_words + eax]
        fld st(0)
        fmul st(0), st(2)
        add eax, 4
        cmp eax, 50h
        fmul st(0), st(4)
        fxch st(1)
        fadd st(0), st(2)
        fdivp st(1), st(0)
        fstp dword ptr [server_zero_state_00760000 + ecx + eax + 5d4a84h]
        fstp st(0)
        fld dword ptr [response_words + edx*4]
        fld dword ptr [response_words + eax - 4]
        fld st(0)
        fmul st(0), st(2)
        fmul st(0), st(3)
        fxch st(1)
        fadd st(0), st(2)
        fdivp st(1), st(0)
        fstp dword ptr [server_zero_state_00760000 + ecx + eax + 5d4994h]
        fstp st(0)
        jl material_kind
        inc edx
        fstp st(0)
        cmp edx, 14h
        fstp st(0)
        jl material_row
        fstp st(0)
        ret
  }
}

namespace {
const std::uint32_t material_half_006e944c = 0x3f000000;
const std::uint32_t material_one_006e87d8 = 0x3f800000;
} // namespace

} // namespace nr2003::server
#endif
