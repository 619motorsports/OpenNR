#include "physics/coefficient_table.h"
#include "server_race_restore_providers.h"

#include <cstdint>

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern void *selected_model_0075fba8;
std::uint8_t *__cdecl race_configuration_00544700();
bool __cdecl next_enabled_model_004f5a80(void **);
bool __cdecl recording_playing_00501f70();

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

#pragma pack(push, 1)
template <class T> struct PackedField {
  volatile T value;
};
#pragma pack(pop)

template <class T> volatile T &field(Byte *bytes) {
  return reinterpret_cast<PackedField<T> *>(bytes)->value;
}

Byte *cell(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

constexpr double mode_bias = 6.0;                   // Server 006EE808.
constexpr double mode_scale = 0x1.5555555555555p-3; // Server 006F4468.
constexpr float reduced_scale = 0x1.99999ap-3f;     // Server 006E8824.
constexpr double span_bias = 16.0;                  // Server 006EE730.
} // namespace

// Server 005411E0.
__declspec(noinline) void __thiscall
initialize_lap_recorder_005411e0(Byte *recorder) {
  const auto *const coefficients = coefficient_records_00749ad8;
  field<double>(recorder + 0x88) = static_cast<double>(coefficients[81].value);
  field<double>(recorder + 0x90) = static_cast<double>(coefficients[82].value);
  field<double>(recorder + 0x98) = static_cast<double>(coefficients[83].value);

  const std::int64_t mode =
      field<Word>(race_configuration_00544700() + 0x50) & 3u;
  const long double multiplier =
      (static_cast<long double>(mode) + static_cast<long double>(mode_bias)) *
      static_cast<long double>(mode_scale);
  field<double>(recorder + 0xa0) = static_cast<double>(
      static_cast<long double>(coefficients[118].value) * multiplier);
  field<double>(recorder + 0xa8) = static_cast<double>(coefficients[119].value);
  field<double>(recorder + 0xb0) = static_cast<double>(
      static_cast<long double>(coefficients[120].value) * multiplier);
  field<double>(recorder + 0xb8) = static_cast<double>(coefficients[121].value);

  const auto full_scale = static_cast<Byte>(
      (field<Word>(race_configuration_00544700() + 0x4c) >> 20) & 1u);
  field<Byte>(recorder + 0xe8) = full_scale;
  long double c122 = static_cast<long double>(coefficients[122].value);
  if (!full_scale) {
    c122 *= static_cast<long double>(reduced_scale);
    field<Byte>(recorder + 0xe8) = 1;
  }
  field<double>(recorder + 0xc0) = static_cast<double>(c122);
  field<double>(recorder + 0xc8) = static_cast<double>(
      (static_cast<long double>(field<double>(recorder + 0x98)) +
       static_cast<long double>(span_bias)) /
      static_cast<long double>(field<float>(cell(0x00b8eacc))));
  field<double>(recorder + 0xd0) = static_cast<double>(coefficients[123].value);
  field<double>(recorder + 0xd8) = static_cast<double>(coefficients[124].value);
  field<double>(recorder + 0xe0) = static_cast<double>(coefficients[125].value);
}

__declspec(noinline) void __cdecl initialize_pit_record_indices_004ffa40() {
  field<Word>(cell(0x00b6e4f0)) = 0;
  field<Word>(cell(0x00b6e530)) = 1;
}

__declspec(noinline) void __cdecl select_active_model_00401850() {
  auto &selected = static_cast<void *volatile &>(selected_model_0075fba8);
  void *cursor = nullptr;
  while (next_enabled_model_004f5a80(&cursor)) {
    auto *const model = static_cast<Byte *>(cursor);
    if (field<Byte>(model + 0x59b)) {
      selected = model;
      break;
    }
  }
  // Preserve a prior selection when nothing qualifies, and the null-path live
  // reads.
  if (!selected)
    recording_playing_00501f70();
  [[clang::musttail]] return initialize_pit_record_indices_004ffa40();
}

void __cdecl reset_race_start_0050eca0() {
  field<Byte>(cell(0x00bd6a28)) = 0;
  initialize_lap_recorder_005411e0(cell(0x00bdff40));
  [[clang::musttail]] return select_active_model_00401850();
}

void __cdecl set_race_subphase_005449b0(std::int32_t subphase) {
  field<std::int32_t>(cell(0x00beada4)) = subphase;
}

} // namespace nr2003::server
