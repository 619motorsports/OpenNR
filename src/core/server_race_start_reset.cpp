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

// Server 005411E0 receives only ECX and leaves the x87 stack balanced.
__declspec(noinline) void __thiscall
initialize_lap_recorder_005411e0(Byte *recorder) {
  const auto *const coefficients = coefficient_records_00749ad8;
  __asm__ volatile(
      "flds %[c81]; fstpl 0x88(%[out]);"
      "flds %[c82]; fstpl 0x90(%[out]);"
      "flds %[c83]; fstpl 0x98(%[out]);"
      :
      : [out] "r"(recorder), [c81] "m"(coefficients[81].value),
        [c82] "m"(coefficients[82].value), [c83] "m"(coefficients[83].value)
      : "memory", "st");

  const std::int64_t mode =
      field<Word>(race_configuration_00544700() + 0x50) & 3u;
  // The stock multiplier remains in ST(1) across both scaled stores.
  __asm__ volatile(
      "fildll %[mode]; faddl %[bias]; fmull %[scale];"
      "flds %[c118]; fmul %%st(1), %%st; fstpl 0xa0(%[out]);"
      "flds %[c119]; fstpl 0xa8(%[out]);"
      "flds %[c120]; fmul %%st(1), %%st; fstpl 0xb0(%[out]);"
      "fstp %%st(0);"
      "flds %[c121]; fstpl 0xb8(%[out]);"
      :
      : [out] "r"(recorder), [mode] "m"(mode), [bias] "m"(mode_bias),
        [scale] "m"(mode_scale), [c118] "m"(coefficients[118].value),
        [c119] "m"(coefficients[119].value),
        [c120] "m"(coefficients[120].value), [c121] "m"(coefficients[121].value)
      : "memory", "st", "st(1)");

  const auto full_scale = static_cast<Byte>(
      (field<Word>(race_configuration_00544700() + 0x4c) >> 20) & 1u);
  __asm__ volatile(
      "movb %[flag], 0xe8(%[out]);"
      "flds %[c122]; testb %[flag], %[flag]; jnz 1f;"
      "fmuls %[scale]; movb $1, 0xe8(%[out]);"
      "1: fstpl 0xc0(%[out]);"
      "fldl 0x98(%[out]); faddl %[bias]; fdivs %[divisor]; fstpl 0xc8(%[out]);"
      "flds %[c123]; fstpl 0xd0(%[out]);"
      "flds %[c124]; fstpl 0xd8(%[out]);"
      "flds %[c125]; fstpl 0xe0(%[out]);"
      :
      : [out] "r"(recorder), [flag] "q"(full_scale), [scale] "m"(reduced_scale),
        [bias] "m"(span_bias), [divisor] "m"(field<float>(cell(0x00b8eacc))),
        [c122] "m"(coefficients[122].value),
        [c123] "m"(coefficients[123].value),
        [c124] "m"(coefficients[124].value), [c125] "m"(coefficients[125].value)
      : "cc", "memory", "st");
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
