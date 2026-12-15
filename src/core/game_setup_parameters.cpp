#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "crt_formatted_output.h"
#include "embedded_car_interface.h"
#include "game_main.h"
#include "game_server_phases.h"
#include "game_server_track_initialize.h"
#include "graphics/main_model_render_selection.h"
#include "model_frame_lookups.h"
#include "network/comm_frame.h"
#include "network/context_protected.h"
#include "network/context_protected_values.h"
#include "network/context_protocol.h"
#include "network/record_bank_insertion.h"
#include "runtime/rts.h"
#include "task_thread.h"
#include "x87_integer.h"
#include "x87_trig.h"

#if !defined(NR2003_SERVER_FOREGROUND)
#include "background_configuration_file.h"
#include "game_server_session_step.h"
#include "game_server_session_transition.h"
#include "game_server_track_updates.h"
#include "network/record_controller_phase.h"
#include "network/recording_events.h"
#include "network/recording_playback_results.h"
#include "network/session_protected_double.h"
#include "physics/pit_lane_query.h"
#include "series_flag.h"
#include "task_scheduler.h"
#endif

#include <cstddef>
#include <cstring>

__declspec(dllimport) bool __cdecl libfileExists(const char *);
__declspec(dllimport) success __cdecl fileOpenRead(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileCreate(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileMkDir(const char *);
__declspec(dllimport) success __cdecl piffWriteChunk(PapyFile *, unsigned long,
                                                     unsigned long, long,
                                                     void *);

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint32_t car_configuration_map_00724ab8[];
extern std::uint8_t car_template_head_00726280[];
struct StartupBackground;
extern StartupBackground *volatile background_interface_00bdfeb0;
const std::uint8_t *__cdecl background_configuration_0055a190();
bool __cdecl in_background_005f8380();
std::int32_t __cdecl race_mode_005094c0();
std::uint8_t *__cdecl race_configuration_00544700();
bool __cdecl recording_ready_00500310();
std::uint8_t __cdecl recording_active_00500f90();
void __cdecl stop_recording_00501640();
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void *,
                                                void *);
char *__cdecl current_track_settings_suffix_00424290();
char *__cdecl default_track_settings_suffix_00424350();
void __cdecl build_track_settings_name_004243d0(char *);
void __cdecl build_default_track_settings_name_00424430(char *);
char *__cdecl local_replay_player_name_00574d20();
std::uint8_t *__cdecl initialize_selected_double_00550770();
struct TrackSettings {
  std::uint32_t __thiscall load_005585b0(const char *);
};
std::int32_t __fastcall
unpack_track_settings_words_00558340(std::uint8_t *, void *, int, unsigned long,
                                     void *, std::uint32_t);
std::uint32_t __fastcall normalize_track_settings_005588b0(std::uint8_t *);
std::uint32_t __fastcall load_replay_preset_setups_00558f80(std::uint8_t *,
                                                            void *,
                                                            const char *,
                                                            void *);
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
std::uint32_t __fastcall decode_replay_setup_005589e0(std::uint8_t *, void *,
                                                      std::uint32_t,
                                                      const std::uint8_t *,
                                                      std::uint32_t *);
std::uint32_t __fastcall encode_replay_setup_00558980(std::uint8_t *, void *,
                                                      std::uint32_t,
                                                      std::uint8_t *,
                                                      std::uint32_t *);
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
extern std::uint8_t auxiliary_parameter_entries_00c05150[];
std::uint32_t __fastcall load_track_setup_00558aa0(std::uint8_t *, void *,
                                                   const char *);
std::int32_t __fastcall
unpack_track_settings_words_00558830(std::uint8_t *, void *, int, unsigned long,
                                     void *, std::uint32_t);
std::uint32_t __fastcall normalize_track_settings_00558da0(std::uint8_t *);
std::uint32_t __fastcall load_replay_preset_setups_00559470(std::uint8_t *,
                                                            void *,
                                                            const char *,
                                                            void *);
std::uint32_t __fastcall decode_replay_setup_00558ed0(std::uint8_t *, void *,
                                                      std::uint32_t,
                                                      const std::uint8_t *,
                                                      std::uint32_t *);
std::uint32_t __fastcall encode_replay_setup_00558e70(std::uint8_t *, void *,
                                                      std::uint32_t,
                                                      std::uint8_t *,
                                                      std::uint32_t *);
#endif
std::uint8_t *__cdecl update_setup_calibration_004254d0(std::uint8_t *);
std::uint8_t *__cdecl apply_setup_calibration_00425ad0(std::uint8_t *);
// Native angle offsets outside the ratio tables refer to other image data.
std::int32_t __cdecl read_setup_angle_image_word(std::uint32_t byte_offset);

namespace {
using Word = std::uint32_t;
using Converter = Word(__cdecl *)(Word);

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto *state = server_zero_state_00760000;
constexpr Word base = 0x00760000, entries_address = 0x00c041c0,
               ready_address = 0x00c05534;
constexpr Word scale_address = 0x00870aec;
#else
constexpr auto *state = main_zero_state_00761000;
constexpr Word base = 0x00761000, ready_address = 0x00c064c4;
constexpr Word scale_address = 0x00871a7c;
#endif

float live_scale() {
  return *reinterpret_cast<const volatile float *>(state +
                                                   (scale_address - base));
}

#pragma pack(push, 1)
struct ParameterDescriptor {
  std::uint16_t kind;
  Word minimum, maximum, step, initial;
  Converter encode, decode;
  std::uint16_t reserved;
};
#ifndef _WIN32
struct ParameterDescriptorPtr32 {
  std::uint32_t token;
  ParameterDescriptorPtr32() = default;
  ParameterDescriptorPtr32(const ParameterDescriptor *ptr)
      : token(nr::platform::ptr_to_u32(ptr)) {}
  ParameterDescriptorPtr32 &operator=(const ParameterDescriptor *ptr) {
    token = nr::platform::ptr_to_u32(ptr);
    return *this;
  }
  void operator=(const ParameterDescriptor *ptr) volatile {
    token = nr::platform::ptr_to_u32(ptr);
  }
  operator const ParameterDescriptor *() const {
    return nr::platform::u32_to_ptr<const ParameterDescriptor>(token);
  }
  operator const ParameterDescriptor *() const volatile {
    return nr::platform::u32_to_ptr<const ParameterDescriptor>(token);
  }
};
struct ParameterEntry {
  std::uint16_t kind;
  ParameterDescriptorPtr32 descriptor;
};
#else
struct ParameterEntry {
  std::uint16_t kind;
  const ParameterDescriptor *descriptor;
};
#endif
template <class T> struct ReplayField {
  T value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ParameterDescriptor) == 28 &&
              offsetof(ParameterDescriptor, decode) == 0x16), "");
static_assert(sizeof(ParameterEntry) == 6 &&
              offsetof(ParameterEntry, descriptor) == 2, "");

Word float_bits(long double value) {
  return __builtin_bit_cast(Word, static_cast<float>(value));
}
float as_float(Word word) { return __builtin_bit_cast(float, word); }
std::int32_t as_integer(Word word) {
  return __builtin_bit_cast(std::int32_t, word);
}

Word biased_integer(long double value) {
  const volatile float single = static_cast<float>(value + 0.1f);
  volatile Word result;
  core::binding_store_rounded_integer(result, single);
  return result;
}

// Both images use the same conversion bodies at 00423DC0–0042420F.
constexpr float radians = 0x1.1df472p-6f, degrees = 0x1.ca5dc2p+5f;
constexpr float distance_scale = 0x1.a02752p-6f,
                inverse_distance_scale = 0x1.3af5c2p+5f;
constexpr float mass_scale = 0x1.d07c84p-2f,
                inverse_mass_scale = 0x1.1a3d70p+1f;
constexpr float spring_scale = 0x1.5ep+7f;

Word __cdecl preserve_float_00423dc0(Word word) { return word; }
Word __cdecl preserve_integer_00423dd0(Word word) { return word; }
Word __cdecl encode_percent_00423de0(Word word) {
  return float_bits(static_cast<long double>(as_integer(word)) * 0.01f);
}
Word __cdecl decode_percent_00423e00(Word word) {
  return biased_integer(static_cast<long double>(as_float(word)) * 100.0f);
}
Word __cdecl encode_integer_00423e30(Word word) {
  return float_bits(as_integer(word));
}
Word __cdecl decode_integer_00423e40(Word word) {
  return biased_integer(as_float(word));
}
Word __cdecl encode_angle_00423e60(Word word) {
  return float_bits(static_cast<long double>(as_float(word)) * radians);
}
Word __cdecl decode_angle_00423e80(Word word) {
  return float_bits(static_cast<long double>(as_float(word)) * degrees);
}
Word __cdecl convert_00423ea0(Word word) {
  return float_bits(static_cast<long double>(as_float(word)) * distance_scale *
                    0x1.461d58p-3f);
}
Word __cdecl convert_00423ec0(Word word) {
  return float_bits(static_cast<long double>(as_float(word)) *
                    inverse_distance_scale * 0x1.91eb86p+2f);
}
Word __cdecl convert_00423ee0(Word word) {
  return float_bits(static_cast<long double>(as_integer(word)) * spring_scale *
                    -0x1.41205cp-2f);
}
Word __cdecl convert_00423f00(Word word) {
  return biased_integer(static_cast<long double>(live_scale()) *
                        as_float(word) * -0x1.9829ccp+1f);
}
Word __cdecl convert_00423f30(Word word) {
  return float_bits(static_cast<long double>(as_integer(word)) * spring_scale *
                    -0x1.71eb86p-1f);
}
Word __cdecl convert_00423f50(Word word) {
  return biased_integer(static_cast<long double>(live_scale()) *
                        as_float(word) * -0x1.625344p+0f);
}
Word __cdecl encode_distance_00423f80(Word word) {
  return float_bits(static_cast<long double>(as_float(word)) * distance_scale);
}
Word __cdecl decode_distance_00423fa0(Word word) {
  return float_bits(static_cast<long double>(as_float(word)) *
                    inverse_distance_scale);
}
Word __cdecl convert_00423fc0(Word word) {
  return float_bits(static_cast<long double>(as_float(word)) * -0x1.259ebep-5f);
}
Word __cdecl convert_00423fe0(Word word) {
  return float_bits(static_cast<long double>(as_float(word)) * -0x1.be6666p+4f);
}
Word __cdecl encode_mass_00424000(Word word) {
  return float_bits(static_cast<long double>(as_integer(word)) * mass_scale);
}
Word __cdecl decode_mass_00424020(Word word) {
  return biased_integer(static_cast<long double>(as_float(word)) *
                        inverse_mass_scale);
}

// These callbacks use the same conversions but have distinct stock addresses.
Word __cdecl encode_mass_00424110(Word word) {
  return encode_mass_00424000(word);
}
Word __cdecl decode_mass_00424130(Word word) {
  return decode_mass_00424020(word);
}
Word __cdecl convert_00424050(Word word) {
  return float_bits(static_cast<long double>(as_integer(word)) /
                    0x1.68db8cp-2f);
}
Word __cdecl convert_00424070(Word word) {
  return biased_integer(static_cast<long double>(as_float(word)) *
                        0x1.68db8cp-2f);
}
Word __cdecl convert_004240a0(Word word) {
  return float_bits(static_cast<long double>(as_float(word)) - 0x1.112666p+8f);
}
Word __cdecl convert_00424160(Word word) {
  const auto value = as_float(word);
  if (!(value < 0.0f))
    return 0;
  return float_bits((-static_cast<long double>(live_scale()) * value - 222.0f) *
                        0x1.1cf06ap-10f +
                    1.0f);
}
Word __cdecl convert_004241a0(Word word) {
  const long double value =
      (static_cast<long double>(as_float(word)) - 0x1.838p+12f) *
      0x1.bb369ap+1f * live_scale() * -0x1.917216p-10f;
  return float_bits(__builtin_sqrtl(__builtin_sqrtl(value)));
}
Word __cdecl convert_004241d0(Word word) {
  return float_bits(as_integer(word - 45u));
}
Word __cdecl convert_004241f0(Word word) {
  return biased_integer(as_float(word)) + 45u;
}

constexpr ParameterDescriptor
integer_range(std::int32_t min, std::int32_t max, std::int32_t step,
              std::int32_t initial,
              Converter encode = preserve_integer_00423dd0,
              Converter decode = preserve_integer_00423dd0) {
  return {3,      Word(min), Word(max), Word(step), Word(initial),
          encode, decode,    0};
}

constexpr ParameterDescriptor
float_range(float min, float max, float step, float initial,
            Converter encode = preserve_float_00423dc0,
            Converter decode = preserve_float_00423dc0) {
  return {4,
          __builtin_bit_cast(Word, min),
          __builtin_bit_cast(Word, max),
          __builtin_bit_cast(Word, step),
          __builtin_bit_cast(Word, initial),
          encode,
          decode,
          0};
}

// Main 006EDD2C–006EE330 and 00721FBC. Server addresses are 0x1000 lower.
constexpr ParameterDescriptor descriptors[]{
    float_range(0, 0, .25f, 0),
    float_range(0, 0, .25f, 0),
    float_range(0, 0, .25f, 0),
    float_range(0, 0, .25f, 0),
    integer_range(12, 32, 1, 18, encode_integer_00423e30,
                  decode_integer_00423e40),
    float_range(8, 60, .5f, 36),
    float_range(0, 4, .25f, 0, convert_00423ea0, convert_00423ec0),
    float_range(-7, 7, .1f, -2, encode_angle_00423e60, decode_angle_00423e80),
    float_range(-7, 7, .1f, -2, encode_angle_00423e60, decode_angle_00423e80),
    float_range(-1.8f, 1.8f, 1.8f, 0, encode_angle_00423e60,
                decode_angle_00423e80),
    float_range(-2, 6, .25f, 2.5f, encode_angle_00423e60,
                decode_angle_00423e80),
    float_range(-2, 6, .25f, 2.5f, encode_angle_00423e60,
                decode_angle_00423e80),
    integer_range(450, 2500, 50, 1300, convert_00423ee0, convert_00423f00),
    integer_range(150, 650, 25, 325, convert_00423f30, convert_00423f50),
    float_range(1.25f, 1.25f, .25f, 1.25f, encode_distance_00423f80,
                decode_distance_00423fa0),
    float_range(-.2f, .2f, .025f, -.125f, convert_00423fc0, convert_00423fe0),
    float_range(.0625f, .0625f, .025f, .0625f, convert_00423fc0,
                convert_00423fe0),
    float_range(4.5f, 5.5f, .25f, 5, encode_distance_00423f80,
                decode_distance_00423fa0),
    float_range(5.5f, 6.5f, .25f, 6, encode_distance_00423f80,
                decode_distance_00423fa0),
    float_range(6, 7, .25f, 6, encode_distance_00423f80,
                decode_distance_00423fa0),
    float_range(8.5f, 14, .25f, 10, encode_distance_00423f80,
                decode_distance_00423fa0),
    integer_range(50, 90, 1, 74, encode_percent_00423de0,
                  decode_percent_00423e00),
    integer_range(1, 9, 1, 4),
    integer_range(1, 9, 1, 4),
    integer_range(-50, 150, 5, 0, encode_mass_00424000,
                  decode_mass_00424020), // 004240C0/E0
    integer_range(-200, 150, 5, 0, encode_mass_00424110, decode_mass_00424130),
    integer_range(-150, 150, 5, 0, encode_mass_00424000, decode_mass_00424020),
    integer_range(0, 9, 1, 4),
    integer_range(0, 0, 1, 0),
    integer_range(0, 34, 1, 12),
    integer_range(8, 59, 1, 23),
    integer_range(15, 68, 1, 44),
    integer_range(22, 68, 1, 65),
    integer_range(22, 68, 1, 66),
    integer_range(22, 68, 1, 67),
    integer_range(100, 148, 1, 127),
    integer_range(0, 100, 5, 0, encode_percent_00423de0,
                  decode_percent_00423e00),
    integer_range(45, 70, 1, 65, convert_004241d0, convert_004241f0),
    integer_range(0, 1, 1, 1),
    integer_range(0, 32767, 1, 0),
    integer_range(0, 1, 1, 0),
    integer_range(0, 19, 1, 4),
    integer_range(0, 31, 1, 0),
    integer_range(0, 1, 0, 0),
    float_range(0, 0, 0, 0, nullptr, decode_distance_00423fa0),
    float_range(0, 0, 0, 0, nullptr, convert_004240a0),
    integer_range(0, 0, 0, 0, nullptr, decode_mass_00424020),
    integer_range(0, 0, 0, 0, nullptr, preserve_integer_00423dd0),
    float_range(0, 0, 0, 0, nullptr, preserve_float_00423dc0),
    float_range(0, 0, 0, 0, nullptr, convert_00424160),
    float_range(0, 0, 0, 0, nullptr, convert_004241a0),
};
NR_ASSERT_LAYOUT_32((sizeof descriptors / sizeof *descriptors == 51), "");

// Main 00721FBC / Server 00720FBC: 0042550D updates the live maximum at +6.
// Like the native initialized descriptor, this is shared by all setup objects.
ParameterDescriptor model_limit_descriptor =
    integer_range(1, 22, 1, 1, convert_00424050, convert_00424070);

constexpr auto background_damper_3 = integer_range(3, 3, 1, 3);
constexpr auto background_damper_4 = integer_range(4, 4, 1, 4);
constexpr auto background_spring =
    integer_range(350, 350, 25, 350, convert_00423f30, convert_00423f50);
constexpr auto background_mass =
    integer_range(-200, 0, 5, 0, encode_mass_00424110, decode_mass_00424130);
// Main 00721FD8 / Server 00720FD8: the selector updates this separate limit.
ParameterDescriptor background_car_limit_descriptor =
    integer_range(55, 55, 1, 55, convert_004241d0, convert_004241f0);

constexpr auto integer(unsigned descriptor) { return descriptor | 0x80u; }
// The row type can differ from its descriptor type. The last 55 rows have no
// descriptor.
constexpr std::uint8_t row_descriptors[]{
    6,           6,           6,           6,           integer(23),
    integer(23), integer(24), integer(24), integer(44), integer(44),
    integer(44), integer(44), integer(23), integer(23), integer(24),
    integer(24), integer(44), integer(44), integer(44), integer(44),
    13,          13,          14,          14,          1,
    2,           3,           4,           15,          15,
    15,          15,          8,           9,           10,
    10,          18,          45,          19,          20,
    22,          16,          17,          integer(42), integer(43),
    21,          21,          integer(41), 5,           52,
    integer(39), integer(28), integer(29), integer(30), integer(31),
    integer(32), integer(33), integer(36), integer(40), 37,
    37,          38,          25,          26,          27,
    7,           7,           11,          12,          integer(34),
    integer(35), 49,          49,          49,          49,
    46,          46,          46,          46,          46,
    46,          46,          46,          46,          46,
    46,          46,          49,          49,          49,
    49,          49,          49,          49,          47,
    47,          47,          47,          49,          50,
    51,          integer(48), 49,          49,          49,
    49,          49,          49,          49,          49,
    49,          integer(48), integer(48), integer(48), integer(48),
    integer(48), integer(48), integer(48), integer(48), integer(48),
    integer(48), integer(48), integer(48), integer(48), integer(48),
    integer(48), integer(48), integer(48), integer(48),
};
constexpr unsigned entry_count = 184;
NR_ASSERT_LAYOUT_32((sizeof row_descriptors == 129), "");

ParameterEntry *parameter_entries() {
#if defined(NR2003_SERVER_FOREGROUND)
  return reinterpret_cast<ParameterEntry *>(state + (entries_address - base));
#else
  return reinterpret_cast<ParameterEntry *>(
      auxiliary_parameter_entries_00c05150);
#endif
}

// 004233F0 fills the table once for all setup objects.
void initialize_parameter_entries_004233f0(ParameterEntry *entries) {
  for (unsigned i = 0; i != entry_count; ++i) {
    const auto row = i < sizeof row_descriptors ? row_descriptors[i]
                     : i < 182                  ? 0u
                                                : integer(0);
    const auto descriptor = row & 0x7fu;
    entries[i] = {static_cast<std::uint16_t>(row & 0x80u ? 3 : 4),
                  descriptor == 52 ? &model_limit_descriptor
                  : descriptor     ? descriptors + descriptor - 1
                                   : nullptr};
  }
}

// Main 00557D20 / Server 00557830.
void reset_setup_parameter_words(void *setup,
                                 const volatile ParameterEntry *entries) {
  auto *const words = static_cast<volatile std::uint8_t *>(setup);
  for (unsigned i = 0; i != entry_count; ++i) {
    const volatile ParameterDescriptor *const desc = entries[i].descriptor;
    const auto encode = desc ? desc->encode : nullptr;
    const auto value = encode ? encode(desc->initial) : 0u;
    reinterpret_cast<volatile ReplayField<Word> *>(words + i * 4u)->value =
        value;
  }
}

// The setup constructor also applies 00424490.
void reset_setup_words(void *setup, const ParameterEntry *entries) {
  reset_setup_parameter_words(setup, entries);
  auto *const words = static_cast<std::uint8_t *>(setup);
  const auto put = [words](unsigned index, Word value) {
    std::memcpy(words + index * 4, &value, sizeof value);
  };
  const auto clearance =
      encode_distance_00423f80(__builtin_bit_cast(Word, 8.0f));
  for (unsigned i = 149; i != 153; ++i)
    put(i, clearance);
  const auto front = convert_00423ee0(2400);
  put(137, front);
  put(138, front);
  const auto rear = convert_00423f30(2400);
  put(139, rear);
  put(140, rear);
}

using Byte = std::uint8_t;
constexpr Word setup_size = 0xefd;
constexpr Word maximum_replay_parameter = 0x31;

template <class T>
volatile T &replay_field(const void *object, Word offset = 0) {
  return reinterpret_cast<volatile ReplayField<T> *>(
             reinterpret_cast<std::uintptr_t>(object) + offset)
      ->value;
}

Byte *replay_cell(Word address) { return state + (address - base); }

// Paired 00424690.
void reset_background_car_setup_00424690(volatile ParameterEntry *entries) {
  entries[6].kind = 3;
  entries[6].descriptor = &descriptors[23];
  entries[7].kind = 3;
  entries[7].descriptor = &descriptors[23];
  entries[14].kind = 3;
  entries[14].descriptor = &descriptors[23];
  entries[15].kind = 3;
  entries[15].descriptor = &descriptors[23];
  entries[22].kind = 4;
  entries[22].descriptor = &descriptors[13];
  entries[23].kind = 4;
  entries[23].descriptor = &descriptors[13];
  entries[63].kind = 4;
  entries[63].descriptor = &descriptors[25];
  entries[61].kind = 4;
  entries[61].descriptor = &descriptors[37];
}

const void *lookup_background_car_configuration_00432cd0(std::int32_t car_class,
                                                         Word context) {
#if defined(NR2003_SERVER_FOREGROUND)
  constexpr auto *map = car_configuration_map_00724ab8;
#else
  constexpr auto *map = car_configuration_map_00725ab8;
#endif
  // On Win32, class -1 and context 1 read the live word 20 bytes before
  // the map. Use a wrapping byte offset, not an array index.
  const Word offset = (static_cast<Word>(car_class) * 6u + context) * 4u;
  return reinterpret_cast<const void *>(replay_field<Word>(map, offset));
}

} // namespace

void __cdecl select_background_car_setup_00424710(std::int32_t car_class,
                                                  std::uint32_t selection) {
  volatile auto *const entries = parameter_entries();
  if (selection != 1) {
    reset_background_car_setup_00424690(entries);
    return;
  }

  entries[6].kind = 3;
  entries[7].kind = 3;
  entries[14].kind = 3;
  entries[15].kind = 3;
  entries[22].descriptor = &background_spring;
  entries[23].descriptor = &background_spring;
  entries[6].descriptor = &background_damper_3;
  entries[7].descriptor = &background_damper_3;
  entries[14].descriptor = &background_damper_4;
  entries[15].descriptor = &background_damper_4;
  entries[22].kind = 4;
  entries[23].kind = 4;
  entries[63].kind = 4;
  entries[63].descriptor = &background_mass;

  const auto *const configuration =
      lookup_background_car_configuration_00432cd0(car_class, 1);
  std::int32_t limit = 55;
  if (configuration != nullptr) {
    const auto value = replay_field<std::int32_t>(configuration, 0x1b8);
    if (value != -1)
      limit = value;
  }

  entries[61].kind = 4;
  volatile auto &descriptor = background_car_limit_descriptor;
  descriptor.minimum = static_cast<Word>(limit);
  descriptor.maximum = static_cast<Word>(limit);
  descriptor.initial = static_cast<Word>(limit);
  entries[61].descriptor = &background_car_limit_descriptor;
}

namespace {

void append_setup_name(char *output, const char *source, unsigned limit) {
  while (*output)
    ++output;
  for (; limit && *source; --limit)
    *output++ = *source++;
  *output = '\0';
}

#if defined(NR2003_SERVER_FOREGROUND)
// Stock 00559470 / 00559870 preset buffers:
//   PLSD slot 0 (Qualifying) -> Main 0xC01528 / Server 0xC00598 (session kinds 5, 6)
//   PLSD slot 1 (Race)       -> Main 0xC02430 / Server 0xC014A0 (session kind 7 & Happy Hour 4->7)
//   PLSD slot 2 (Default)    -> Main 0xC04250 / Server 0xC032C0 (Testing/Practice)
constexpr Word active_setup = 0xc04630, track_setup = 0xc023c0,
               default_setup = 0xc032c0;
constexpr Word qualifying_setup = 0xc00598, race_setup = 0xc014a0;
constexpr Word use_recorder = 0xc0720a, recorder_pending = 0xc0720b;
constexpr auto configuration = background_configuration_0055a190;
constexpr auto in_background = in_background_005f8380;
constexpr auto race_session_kind = race_mode_005094c0;
constexpr auto race_configuration = race_configuration_00544700;
constexpr auto race_session_index = current_session_index_005094a0;
constexpr auto request_setup = request_foreground_action_005f74b0;
constexpr auto player_name = local_replay_player_name_00574d20;
constexpr auto recording_ready = recording_ready_00500310;
constexpr auto recording_active = recording_active_00500f90;
constexpr auto stop_recording = stop_recording_00501640;
constexpr auto initialize_double = initialize_selected_double_00550770;
constexpr auto decode_setup = decode_replay_setup_005589e0;
constexpr auto encode_setup = encode_replay_setup_00558980;
constexpr auto load_presets = load_replay_preset_setups_00558f80;
constexpr auto insert_setup = network::insert_outer_record_bank_00540690;
constexpr auto format_setup_name = format_006c4a91;
constexpr Word calibration_scale_address = 0x00870aa8;
constexpr Word refresh_numerator_address = 0x00bdcf9c,
               refresh_wheel_banks_address = 0x00bf2a90;
constexpr auto lock_setup_sample = lock_protected_005f53a0;
constexpr auto unlock_setup_sample = unlock_protected_005f53b0;
constexpr Word finish_flags_address = 0x00870ac4,
               finish_force_scale_address = 0x00870ad8;
constexpr auto &calibration_templates = car_template_head_00726280;
constexpr auto &calibration_banks = track_initial_banks_00733368;
constexpr auto calibration_frame_channel = model_frame_channel_00579990;

Byte *selected_model() {
  return static_cast<Byte *>(
      model_render_record_00562a80(selected_model_index_0055a610()));
}
Byte *replay_recorder() {
  return reinterpret_cast<Byte *>(background_interface_00bdfeb0);
} // 00538630
Word load_track_settings(const char *name) {
  return reinterpret_cast<TrackSettings *>(replay_cell(track_setup))
      ->load_005585b0(name);
}

Word session_index() {
  return replay_field<Word>(replay_cell(0xc05848));
} // 00566D70 -> 0055A1B0

// 00566D90 -> 0055A210. The word load still faults when the first index is -1.
std::int32_t session_kind() {
  const auto address = reinterpret_cast<std::uintptr_t>(replay_cell(0xc05a05));
  const auto row =
      session_index() == 0xffffffffu ? 0u : address + session_index() * 8u;
  return *reinterpret_cast<const volatile std::int16_t *>(row);
}
#else
// Stock 00559470 / 00559870 preset buffers:
//   PLSD slot 0 (Qualifying) -> Main 0xC01528 / Server 0xC00598 (session kinds 5, 6)
//   PLSD slot 1 (Race)       -> Main 0xC02430 / Server 0xC014A0 (session kind 7 & Happy Hour 4->7)
//   PLSD slot 2 (Default)    -> Main 0xC04250 / Server 0xC032C0 (Testing/Practice)
constexpr Word active_setup = 0xc055c0, track_setup = 0xc03350,
               default_setup = 0xc04250;
constexpr Word qualifying_setup = 0xc01528, race_setup = 0xc02430;
constexpr Word use_recorder = 0xc0819a, recorder_pending = 0xc0819b;
constexpr auto configuration = background_configuration_0055a680;
constexpr auto in_background = in_background_005f8870;
constexpr auto race_session_kind = nr::physics::race_mode_005099b0;
constexpr auto race_configuration = nr::physics::race_configuration_00544bf0;
constexpr auto race_session_index = game_server_session_index_00509990;
constexpr auto request_setup = request_foreground_action_005f79a0;
constexpr auto player_name =
    player_profile_name_jump_00411960; // 00575210 jumps here.
constexpr auto recording_ready = nr::physics::default_model_ready_00500800;
constexpr auto recording_active = network::recording_active_00501480;
constexpr auto stop_recording = network::stop_recording_00501b30;
constexpr auto initialize_double = network::initialize_selected_double_00550c60;
constexpr auto decode_setup = decode_replay_setup_00558ed0;
constexpr auto encode_setup = encode_replay_setup_00558e70;
constexpr auto load_presets = load_replay_preset_setups_00559470;
constexpr auto insert_setup = network::insert_outer_record_bank_00540b80;
constexpr auto format_setup_name = format_006c4f81;
constexpr auto session_index = network::selected_recorded_session_00567260;
constexpr auto session_kind = network::selected_session_kind_00567280;
constexpr Word calibration_scale_address = 0x00871a38;
constexpr Word refresh_numerator_address = 0x00bddf2c,
               refresh_wheel_banks_address = 0x00bf3a20;
constexpr auto lock_setup_sample = network::lock_protected_005f5890;
constexpr auto unlock_setup_sample = network::unlock_protected_005f58a0;
constexpr Word finish_flags_address = 0x00871a54,
               finish_force_scale_address = 0x00871a68;
constexpr auto &calibration_templates = car_template_head_00727280;
constexpr auto &calibration_banks = track_initial_banks_00734368;
constexpr auto calibration_frame_channel = model_frame_channel_00579e80;

Byte *selected_model() {
  return server_model_interface_00562f70(selected_server_model_0055ab00());
}
Byte *replay_recorder() {
  return static_cast<Byte *>(server_background_interface_00538b20());
}

Word load_track_settings(const char *name) {
  return load_track_setup_00558aa0(replay_cell(track_setup), nullptr, name);
}

char *track_settings_suffix(Word address, std::int32_t category) {
  auto *const suffix = reinterpret_cast<char *>(replay_cell(address));
  *static_cast<volatile char *>(suffix) = '\0';
  append_setup_name(suffix, series_category_name_0056c0f0(category), 24);
  append_setup_name(suffix, car_configuration_flag_0055a770() ? ".acd" : ".sim",
                    24);
  return suffix;
}

char *current_track_settings_suffix_00424290() {
  return track_settings_suffix(0x00871ab8, -1);
}

char *default_track_settings_suffix_00424350() {
  std::int32_t category = 0;
  for (; category < series_count_0056c030(); ++category) {
    if (series_category_0056c120(category) == 0)
      break;
  }
  return track_settings_suffix(0x00871a3c, category);
}

void start_track_settings_name(char *name) {
  copy_n_006c4b00(name, car_configuration_flag_0055a770() ? "arcade" : "fast",
                  256);
  append_setup_name(name, ".", 256);
}

} // namespace

void build_track_settings_name_004243d0(char *name) {
  start_track_settings_name(name);
  append_setup_name(name, current_track_settings_suffix_00424290(), 256);
}

void build_default_track_settings_name_00424430(char *name) {
  start_track_settings_name(name);
  append_setup_name(name, default_track_settings_suffix_00424350(), 256);
}

namespace {
#endif

struct GearRatio {
  std::int32_t denominator, numerator;
};

struct SetupRatioTables {
  std::int32_t angle_words[20][2];
  GearRatio gears[149];
};

// The angle lookup at 0042531D can run into the gear table at Main 006ED880 /
// Server 006EC880.
#if defined(NR2003_SERVER_FOREGROUND)
constexpr std::int32_t angle_table_word = 0x006ec7e0;
#else
constexpr std::int32_t angle_table_word = 0x006ed7e0;
#endif
constexpr SetupRatioTables setup_ratios{
    {
        {85, 30}, {85, 85}, {-1, -1}, {-1, -1}, {-1, -1},
        {-1, -1}, {-1, -1}, {-1, -1}, {66, 68}, {70, angle_table_word},
        {2, 0},   {0, 0},   {8, 15},  {22, 22}, {22, 100},
        {9, 0},   {34, 59}, {68, 68}, {68, 68}, {148, 0},
    },
    {
        {13, 46}, {14, 46}, {14, 45}, {12, 35}, {13, 35}, {16, 42}, {15, 38},
        {14, 34}, {17, 41}, {14, 33}, {14, 32}, {15, 33}, {15, 32}, {15, 31},
        {16, 32}, {16, 31}, {20, 38}, {16, 30}, {17, 31}, {17, 30}, {17, 29},
        {20, 34}, {18, 30}, {18, 29}, {18, 28}, {19, 29}, {21, 32}, {19, 28},
        {18, 26}, {19, 27}, {24, 34}, {20, 28}, {21, 29}, {24, 33}, {25, 34},
        {20, 27}, {24, 32}, {25, 33}, {19, 25}, {23, 30}, {21, 27}, {25, 32},
        {26, 33}, {19, 24}, {23, 29}, {25, 31}, {21, 26}, {26, 32}, {19, 23},
        {24, 29}, {27, 32}, {22, 26}, {25, 29}, {19, 22}, {27, 31}, {28, 32},
        {22, 25}, {25, 28}, {27, 30}, {28, 31}, {29, 32}, {22, 24}, {24, 26},
        {25, 27}, {23, 24}, {24, 24}, {25, 24}, {26, 24}, {26, 23}, {1, 1},
        {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},
        {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},
        {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},
        {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},   {1, 1},
        {1, 1},   {1, 1},   {21, 60}, {20, 58}, {20, 59}, {20, 60}, {19, 58},
        {19, 59}, {19, 60}, {18, 57}, {18, 58}, {18, 59}, {18, 60}, {17, 58},
        {16, 56}, {16, 57}, {17, 61}, {16, 58}, {16, 59}, {16, 60}, {15, 57},
        {16, 61}, {15, 58}, {15, 59}, {15, 60}, {15, 62}, {14, 59}, {13, 56},
        {14, 62}, {12, 54}, {13, 59}, {12, 55}, {13, 60}, {13, 61}, {13, 62},
        {12, 58}, {12, 60}, {12, 62}, {12, 63}, {11, 58}, {11, 60}, {10, 55},
        {11, 61}, {11, 62}, {11, 63}, {10, 58}, {10, 60}, {9, 55},  {10, 62},
        {9, 57},  {9, 59},
    }};
NR_ASSERT_LAYOUT_32((offsetof(SetupRatioTables, gears) == 0xa0 &&
              sizeof(SetupRatioTables) == 169 * 8), "");

std::int32_t setup_angle_word(std::uint32_t offset) {
  if (offset < sizeof(setup_ratios))
    return replay_field<std::int32_t>(&setup_ratios, offset);
  return read_setup_angle_image_word(offset);
}

constexpr Word gear_selection[]{0x33, 0x34, 0x35, 0x36, 0x37,
                                0x38, 0x45, 0x46, 0x39};
constexpr std::int32_t first_gear_ratio[]{0, 0, 0, 8, 15, 22, 22, 22, 100};
constexpr std::int32_t last_gear_ratio[]{9, 0, 34, 59, 68, 68, 68, 68, 148};
constexpr float model_limit_scale = 0x1.68db8cp-2f;

template <class T = Word>
volatile T &setup_parameter(const Byte *setup, Word index) {
  return replay_field<T>(setup, index * 4u);
}

void store_calibration_single(volatile float &destination, long double value) {
  destination = static_cast<float>(value);
}

float calibration_single(long double value) {
  volatile float single;
  store_calibration_single(single, value);
  return single;
}

const Byte *calibration_bank(const void *configuration, Word wheel) {
#if defined(NR2003_SERVER_FOREGROUND)
  // Server 0056E870 selects the bank slot from the live direction.
  const auto direction = replay_field<std::int32_t>(replay_cell(0x00bdce50));
  if (direction < 0 && wheel < 4)
    wheel ^= 1;
  else if (direction == 0 && (wheel == 0 || wheel == 2))
    ++wheel;
  const auto index = replay_field<Word>(configuration, 0x4c + 4u * wheel);
#else
  auto *const geometry =
      static_cast<TrackInitialGeometry *>(const_cast<void *>(configuration));
  const auto index = geometry->bank_0056ed60(wheel);
#endif
  return calibration_banks.records[index];
}

const void *calibration_configuration(const Byte *setup) {
#if defined(NR2003_SERVER_FOREGROUND)
  // Server 00432CF0 uses the paired configuration map.
  const auto kind = replay_field<Word>(setup, 0xef9);
  const auto index = replay_field<Word>(setup, 0xef1);
  return reinterpret_cast<const void *>(replay_field<Word>(
      car_configuration_map_00724ab8, 4u * (index + kind * 6u)));
#else
  return map_car_configuration_00432cf0(setup + 0xef1);
#endif
}

// Main 00558780 / Server 00558290. The setup selects the bank again here.
long double calibrated_tire_deflection(const Byte *setup, float load,
                                       Word pressure, Word wheel) {
  const auto *const bank =
      calibration_bank(calibration_configuration(setup), wheel);
  const auto reference = replay_field<Word>(bank, 0x28);
  const long double channel = calibration_frame_channel(0x13, 1);
  long double stiffness =
      static_cast<long double>(as_float(pressure)) / as_float(reference);
  stiffness *= 0.9f;
  stiffness += 0.1f;
  stiffness *= channel;
  return static_cast<long double>(load) / -stiffness;
}

const Byte *calibration_controller() {
#if defined(NR2003_SERVER_FOREGROUND)
  // Server 00519B10 reselects the model on each call, as Main 0051A000 does.
  return reinterpret_cast<const Byte *>(
      reinterpret_cast<std::uintptr_t>(selected_model()) + 0xc);
#else
  return network::selected_double_controller_0051a000();
#endif
}

template <class T> T read_protected_setup_sample(Byte *record) {
  auto *const lock = record + 0xc;
  lock_setup_sample(lock);
  const auto *const key = replay_field<const void *>(record, 8);
  const auto *const data = replay_field<const void *>(record);
  T result;
  // 0040E980 (eight bytes here) and 00425E80 (four bytes here) have
  // byte-identical bodies and calling conventions in both images.
  network::xor_bytes_00425e80(record, nullptr, &result, data, key, sizeof(T));
  unlock_setup_sample(lock);
  return result;
}

std::int32_t gear_ratio_word(Word index, Word offset) {
  return replay_field<std::int32_t>(setup_ratios.gears,
                                    index * sizeof(GearRatio) + offset);
}

// 00425690: expand the selected ratios back into the working setup.
void apply_selected_gear_ratios(Byte *setup) {
  for (Word gear = 0; gear != 9; ++gear) {
    if (gear == 1)
      continue;
    const Word index = setup_parameter(setup, gear_selection[gear]);
    const long double numerator =
        gear_ratio_word(index, offsetof(GearRatio, numerator));
    const long double denominator =
        gear_ratio_word(index, offsetof(GearRatio, denominator));
    store_calibration_single(setup_parameter<float>(setup, 0x66 + gear),
                             numerator / denominator);
    setup_parameter(setup, 0x6f + gear) =
        gear_ratio_word(index, offsetof(GearRatio, denominator));
    setup_parameter(setup, 0x78 + gear) =
        gear_ratio_word(index, offsetof(GearRatio, numerator));
  }
  store_calibration_single(
      setup_parameter<float>(setup, 0x66),
      -static_cast<long double>(setup_parameter<float>(setup, 0x66)));
  setup_parameter(setup, 0x67) = 0;
}

// 004257A0: retain the single-precision stores between the derived
// calculations.
void apply_spring_balance(Byte *setup) {
  const auto front_option = setup_parameter(setup, 0x2b);
  const auto rear_option = setup_parameter(setup, 0x2c);
  volatile float front_shift = 0.0f;
  if (front_option) {
    long double value = as_integer(front_option + 13u) * 0.0625L - 1.0L;
    value = value * 920.0L + 222.0L;
    store_calibration_single(front_shift, -(value * spring_scale));
  }
  const long double rate = static_cast<long double>(as_integer(
                               rear_option ? rear_option + 9u : rear_option)) *
                           0.025f;
  volatile float rear_shift;
  store_calibration_single(rear_shift, 6200.0L - rate * rate * rate * rate *
                                                     653.0f * spring_scale *
                                                     0x1.27bb30p-2f);

  const auto *const configuration = calibration_configuration(setup);
  setup_parameter(setup, 0x63) =
      __builtin_bit_cast(Word, static_cast<float>(front_shift));
  const long double factor = replay_field<float>(configuration, 0x3c);
  long double front = setup_parameter<float>(setup, 0x63);
  front += front;
  front += setup_parameter<float>(setup, 0x14);
  front += setup_parameter<float>(setup, 0x15);
  volatile float front_total;
  store_calibration_single(front_total, front * (factor * factor) * 0.25f);

  setup_parameter(setup, 0x64) =
      __builtin_bit_cast(Word, static_cast<float>(rear_shift));
  long double rear = setup_parameter<float>(setup, 0x17);
  rear += setup_parameter<float>(setup, 0x16);
  rear *= 0x1.a7fcbap-3f;
  rear += setup_parameter<float>(setup, 0x64);
  volatile float rear_total;
  store_calibration_single(rear_total, rear);
  const long double front_percent =
      static_cast<long double>(front_total) * 100.0f;
  const long double total = static_cast<long double>(rear_total) + front_total;
  store_calibration_single(setup_parameter<float>(setup, 0x5d),
                           front_percent / total);
}

// 00425900 calls the descriptor decoder (Main 00557EE0 / Server 005579F0),
// then 00425A20 loads the result from Main 00721FF0 / Server 00720FF0 into ST0.
void apply_damper_rates(Byte *setup) {
  constexpr Word input_indices[]{4, 5, 6, 7, 12, 13, 14, 15};
  // Index zero overlaps the preceding record in the PE; retain its bytes.
  static constexpr Word rate_bits[]{
      0x00000042, 0x3e6b851f, 0x3e947ae1, 0x3eb851ec, 0x3ee147ae,
      0x3f0a3d71, 0x3f28f5c3, 0x3f4f5c29, 0x3f800000, 0x3fa00000,
  };
  for (Word i = 0; i != 8; ++i) {
    const auto value = setup_parameter(setup, input_indices[i]);
    const ParameterDescriptor *const descriptor = static_cast<const volatile ParameterEntry *>(
                                       parameter_entries())[input_indices[i]]
                                       .descriptor;
    const auto index = replay_field<Converter>(
        descriptor, offsetof(ParameterDescriptor, decode))(value);
    const auto rate = as_float(replay_field<Word>(rate_bits, 4u * index));
    store_calibration_single(setup_parameter<float>(setup, 0x81 + i), rate);
  }
}

// 00425A30: quantize the adjusted measurement in quarter units.
void apply_quantized_clearance(Byte *setup) {
  long double difference = setup_parameter<float>(setup, 0x27);
  difference -= setup_parameter<float>(setup, 0x26);
  store_calibration_single(setup_parameter<float>(setup, 0x9e), difference);
  long double total = setup_parameter<float>(setup, 0x24);
  total += setup_parameter<float>(setup, 0x9e);
  total *= inverse_distance_scale;
  total *= 4.0f;
  volatile float single;
  store_calibration_single(single, total + 0.1f);
  volatile Word rounded;
  core::binding_store_rounded_integer(rounded, single);
  store_calibration_single(setup_parameter<float>(setup, 0x25),
                           static_cast<long double>(as_integer(rounded)) *
                               distance_scale * 0.25f);
}

// Both images use 00425E20 to refresh these two names.
void refresh_setup_names(std::uint8_t *setup) {
  auto *const category = reinterpret_cast<char *>(setup + 0x2e0);
  core::copy_n_006c4b00(category, current_track_settings_suffix_00424290(), 12);
  char filename[256];
  format_setup_name(filename, "%s.%s", category, "def");
  core::copy_n_006c4b00(reinterpret_cast<char *>(setup + 0x2ec), filename,
                        sizeof filename);
}

// Main 00559950 / Server 00559460. The model triple is read again for the
// second setup.
void apply_model_setup(Byte *setup, const Byte *source) {
  replay_field<Word>(setup, 4 * 0xb7) = replay_field<Word>(source, 8);
  replay_field<Word>(setup, 4 * 0xb6) = replay_field<Word>(source);
  replay_field<Word>(setup, 0xef1) = replay_field<Word>(source);
  replay_field<Word>(setup, 0xef5) = replay_field<Word>(source, 4);
  replay_field<Word>(setup, 0xef9) = replay_field<Word>(source, 8);
  update_setup_calibration_004254d0(setup);
  refresh_setup_names(setup);
}

#pragma pack(push, 1)
struct ReplaySetupRequest {
  Byte *setup;
  char track[0x21];
  char player[0x103];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ReplaySetupRequest) == 0x128 &&
              offsetof(ReplaySetupRequest, player) == 0x25), "");

// Main 00559400 / Server 00558F10.
void __cdecl load_replay_presets_on_foreground(void *result, void *data) {
  auto *const request = static_cast<ReplaySetupRequest *>(data);
  if (fileChDir(fileGetHomeDir()) && fileChDir("tracks") &&
      request->track[0] != '\0') {
    (void)fileChDir(request->track);
  }
  char name[256];
  build_track_settings_name_004243d0(name);
  if (load_track_settings(name) == 0) {
    build_default_track_settings_name_00424430(name);
    load_track_settings(name);
  }
  const auto loaded =
      load_presets(request->setup, nullptr, request->player, request->track);
  replay_field<Word>(result) = loaded;
}

void copy_request_text(char *destination, const char *source) {
  while ((*destination++ = *source++) != '\0') {
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr Word track_data_capacity = 0x00c04610;
constexpr Word track_data_guard = 0x00c0462c;
constexpr auto unpack_track_settings = unpack_track_settings_words_00558340;
constexpr auto normalize_track_settings = normalize_track_settings_005588b0;
#else
constexpr Word track_data_capacity = 0x00c055a0;
constexpr Word track_data_guard = 0x00c055bc;
constexpr auto unpack_track_settings = unpack_track_settings_words_00558830;
constexpr auto normalize_track_settings = normalize_track_settings_00558da0;
#endif

// Main 00558830 / Server 00558340. The version table stores the last row.
std::int32_t transfer_track_settings_words(Byte *settings, int direction,
                                           Word version, void *data) {
  const auto last = setup_angle_word(0x10u + version * 4u);
  const volatile auto *const entries = parameter_entries();
  if (direction == 0)
    reset_setup_parameter_words(settings, entries);
  if (last <= 0)
    return 0;

  Word bytes = 0;
  for (Word row = 0; row <= static_cast<Word>(last); ++row) {
    const volatile ParameterDescriptor *const descriptor = entries[row].descriptor;
    if (!descriptor || !descriptor->encode)
      continue;
    auto &value = setup_parameter(settings, row);
    auto &packed_value = replay_field<Word>(data, bytes);
    if (direction == 1)
      packed_value = value;
    else
      value = packed_value;
    bytes += 4;
  }
  if (direction == 0)
    apply_setup_calibration_00425ad0(settings);
  return as_integer(bytes);
}

// Both images 004247E0. Chassis 1 and 5 constrain the first decoded value.
void constrain_track_settings(Byte *settings,
                              const volatile ParameterEntry *entries) {
#if defined(NR2003_SERVER_FOREGROUND)
  constexpr Word chassis_address = 0x00870b44;
#else
  constexpr Word chassis_address = 0x00871ad4;
#endif
  const auto chassis = replay_field<Word>(replay_cell(chassis_address));
  if (chassis != 1 && chassis != 5)
    return;
  const volatile ParameterDescriptor *const first = entries[45].descriptor;
  const volatile ParameterDescriptor *const second = entries[46].descriptor;
  const auto lower = as_float(first->decode(setup_parameter(settings, 45)));
  const auto upper_bits = second->decode(setup_parameter(settings, 46));
  const auto upper = as_float(upper_bits);
  if (core::binding_compare_float(core::binding_load_float(upper), lower) ==
      core::X87Order::greater)
    setup_parameter(settings, 45) = first->encode(upper_bits);
}

// Main 00558DA0 / Server 005588B0.
bool normalize_track_setting_words(Byte *settings) {
  const volatile auto *const entries = parameter_entries();
  for (Word row = 0; row != entry_count; ++row) {
    const volatile ParameterDescriptor *const descriptor = entries[row].descriptor;
    if (!descriptor || !descriptor->encode)
      continue;
    const auto kind = descriptor->kind;
    if (kind != 3 && kind != 4)
      return false;
    auto &encoded = setup_parameter(settings, row);
    auto value = descriptor->decode(encoded);
    if (descriptor->kind == 4) {
      const auto raw = as_float(value);
      const auto *const bounds =
          const_cast<const ParameterDescriptor *>(descriptor);
      const auto &minimum = replay_field<float>(bounds, 2);
      const auto &maximum = replay_field<float>(bounds, 6);
      if (core::binding_compare_float(core::binding_load_float(raw), minimum) ==
          core::X87Order::less)
        value = float_bits(core::binding_load_float(minimum));
      else if (core::binding_compare_float(core::binding_load_float(raw),
                                           maximum) == core::X87Order::greater)
        value = float_bits(core::binding_load_float(maximum));
    } else {
      const auto minimum = descriptor->minimum;
      if (as_integer(value) < as_integer(minimum))
        value = minimum;
      else if (const auto maximum = descriptor->maximum;
               as_integer(value) > as_integer(maximum))
        value = maximum;
    }
    encoded = descriptor->encode(value);
  }
  constrain_track_settings(settings, entries);
  return true;
}

// STGH: Main 00558B90 / Server 005586A0.
int __cdecl read_track_settings_header(void *settings, unsigned long tag,
                                       unsigned long version, long size,
                                       PapyFile *file) {
  char header[0x202];
  if (!piffReadChunkHeader(&tag, &version, &size, file) ||
      size != sizeof header || !_fileReadExact(file, header, sizeof header))
    return 0;
  replay_field<std::uint16_t>(settings, 0x4ed) =
      replay_field<std::uint16_t>(header);
  auto *const bytes = static_cast<char *>(settings);
  copy_request_text(bytes + 0x4f1, header + 2);
  copy_request_text(bytes + 0x5f1, header + 0x102);
  return 1;
}

// STGD: Main 00558C50 / Server 00558760.
int __cdecl read_track_settings_words(void *settings, unsigned long tag,
                                      unsigned long version, long size,
                                      PapyFile *file) {
  auto &initialized = replay_field<Byte>(replay_cell(track_data_guard));
  auto &capacity = replay_field<Word>(replay_cell(track_data_capacity));
  if (!(initialized & 1u)) {
    initialized |= 1u;
    capacity = 70 * 4 + 4; // Main 006ED828 / Server 006EC828.
  }
  void *data;
  if (!_memAlloc(&data, capacity) || !data)
    return 0;
  int result = 0;
  if (piffReadChunkHeader(&tag, &version, &size, file) &&
      size <= as_integer(capacity) &&
      _fileReadExact(file, data, static_cast<unsigned long>(size))) {
    replay_field<std::uint16_t>(settings, 0x4ef) = network::crc16_005f7610(
        static_cast<const Byte *>(data), static_cast<Word>(size), 0xffffu);
    const auto used = unpack_track_settings(
        static_cast<Byte *>(settings), nullptr, 0, version, data, capacity);
    result = used <= as_integer(capacity) && used == size;
  }
  _memFree(data);
  return result;
}

// STGT: Main 00558D40 / Server 00558850.
int __cdecl read_track_settings_notes(void *settings, unsigned long tag,
                                      unsigned long version, long size,
                                      PapyFile *file) {
  return piffReadChunkHeader(&tag, &version, &size, file) && size == 0x800 &&
         _fileReadExact(file, static_cast<Byte *>(settings) + 0x6f1, 0x800);
}

std::uint32_t read_track_settings(Byte *settings, const char *name) {
  if (!libfileExists(name))
    return 0;
  PapyFile *file;
  if (!libfileOpenRead(&file, name))
    return 0;

  unsigned long tag, version;
  long size;
  static piffParseList chunks[]{
      {0x53544748, read_track_settings_header},
      {0x53544744, read_track_settings_words},
      {0x53544754, read_track_settings_notes},
  };
  if (piffPeekChunkHeader(&tag, &version, &size, file) && tag == 0x53544750 &&
      version == 5 && piffParseContainer(settings, chunks, 3, file) &&
      replay_field<std::uint16_t>(settings, 0x4ed) ==
          replay_field<std::uint16_t>(settings, 0x4ef)) {
    copy_request_text(
        reinterpret_cast<char *>(settings + 0x3ec),
        reinterpret_cast<const char *>(replay_cell(ready_address + 1)));
    fileClose(file);
    if (normalize_track_settings(settings)) {
      apply_setup_calibration_00425ad0(settings);
      return 1;
    }
  }
  fileClose(file);
  return 0;
}

// Main 00558FA0 / Server 00558AB0: read raw PLSD preset list (3 x 257 bytes)
// from <home>\players\<player>\setups\<track>\<settings + 0x2ec>.
bool read_replay_preset_list(Byte *settings, const char *player,
                             const char *track, char (&list)[3][257]) {
  if (!player || !player[0] || !track || !track[0])
    return false;
  if (!fileChDir(fileGetHomeDir()) || !fileChDir("players") ||
      !fileChDir(player))
    return false;
  if (!fileChDir("setups") && (!fileMkDir("setups") || !fileChDir("setups")))
    return false;
  if (!fileChDir(track) && (!fileMkDir(track) || !fileChDir(track)))
    return false;

  const auto *const path = reinterpret_cast<const char *>(settings + 0x2ec);
  PapyFile *file;
  if (!path[0] || !fileExists(path) || !fileOpenRead(&file, path))
    return false;
  if (piffReadChunk(list, 0x44534c50, 4, sizeof list, file) &&
      fileClose(file)) {
    return true;
  }
  fileClose(file);
  return false;
}

// Main 005590D0 / Server 00558BE0: write raw PLSD preset list (3 x 257 bytes)
// to <home>\players\<player>\setups\<track>\<settings + 0x2ec>.
bool write_replay_preset_list(Byte *settings, const char *player,
                              const char *track, char (&list)[3][257]) {
  if (!player || !player[0] || !track || !track[0])
    return false;
  if (!fileChDir(fileGetHomeDir()) || !fileChDir("players") ||
      !fileChDir(player))
    return false;
  if (!fileChDir("setups") && (!fileMkDir("setups") || !fileChDir("setups")))
    return false;
  if (!fileChDir(track) && (!fileMkDir(track) || !fileChDir(track)))
    return false;

  const auto *const path = reinterpret_cast<const char *>(settings + 0x2ec);
  PapyFile *file;
  if (!path[0] || !fileCreate(&file, path))
    return false;
  if (piffWriteChunk(file, 0x44534c50, 4, sizeof list, list) &&
      fileClose(file)) {
    return true;
  }
  fileClose(file);
  return false;
}

// Main 00558FA0 and 005591F0 / Server 00558AB0 and 00558D00.
void read_replay_preset_names(Byte *settings, const char *player,
                              const char *track, char (&names)[3][260]) {
  char list[3][257]{};
  if (!read_replay_preset_list(settings, player, track, list))
    return;
  for (unsigned i = 0; i != 3; ++i)
    copy_request_text(names[i], list[i]);
}

// Main 005596D0 / Server 005591E0. A leading backslash selects the track
// directory.
bool load_named_replay_preset(Byte *settings, const char *player,
                              const char *track, const char *name,
                              bool from_track) {
  if (!fileChDir(fileGetHomeDir()))
    return false;
  if (from_track) {
    if (!fileChDir("tracks"))
      return false;
  } else {
    if (!fileChDir("players") || !fileChDir(player) || !fileChDir("setups"))
      return false;
  }
  if (!fileChDir(track) || !read_track_settings(settings, name))
    return false;

  auto *const label = reinterpret_cast<char *>(settings + 0x3ec);
  copy_request_text(label, name);
  if (from_track) {
    std::memmove(label + 1, label, std::strlen(label) + 1);
    label[0] = '\\';
  }
  return true;
}

// Main 005595E0 / Server 005590F0.
bool load_replay_preset(Byte *settings, const char *player, const char *track,
                        const char *requested) {
  char name[260];
  copy_request_text(name, requested);
  const bool from_track = name[0] == '\\';
  if (from_track)
    std::memmove(name, name + 1, std::strlen(name + 1) + 1);
  if (load_named_replay_preset(settings, player, track, name, from_track))
    return true;

  for (unsigned fallback = 0; fallback != 2; ++fallback) {
#if defined(NR2003_SERVER_FOREGROUND)
    const bool arcade =
        (replay_field<Word>(configuration(), 0x4c) & (1u << 25)) != 0;
#else
    const bool arcade =
        static_cast<Byte>(car_configuration_flag_0055a770()) != 0;
#endif
    core::copy_n_006c4b00(name, arcade ? "arcade" : "easy", 256);
    append_setup_name(name, ".", 256);
    append_setup_name(name,
                      fallback ? default_track_settings_suffix_00424350()
                               : current_track_settings_suffix_00424290(),
                      256);
    if (load_named_replay_preset(settings, player, track, name, true))
      return true;
  }
  return false;
}

std::uint32_t load_replay_presets(Byte *settings, const char *player,
                                  const char *track) {
  char names[3][260];
  for (unsigned i = 0; i != 3; ++i)
    copy_request_text(names[i], reinterpret_cast<const char *>(
                                    replay_cell(ready_address + 2 + i)));
  read_replay_preset_names(settings, player, track, names);
  constexpr Word destinations[]{qualifying_setup, race_setup, default_setup};
  for (unsigned i = 0; i != 3; ++i) {
    const char *name = names[i];
    if (i < 2 && (!*name || std::strcmp(name, "-NONE-") == 0 ||
                  std::strcmp(name, "<-None->") == 0))
      name = names[2];
    const bool loaded = load_replay_preset(settings, player, track, name);
    std::memcpy(replay_cell(destinations[i]),
                loaded ? settings : replay_cell(track_setup), setup_size);
  }
  return 1;
}

// Main 00559360 / Server 00558E70. The foreground callback takes result, then
// request.
void load_replay_setup_presets() {
  auto *const setup = replay_cell(active_setup);
  std::memcpy(setup, replay_cell(track_setup), setup_size);
  ReplaySetupRequest request;
  request.setup = setup;
  copy_request_text(request.track,
                    reinterpret_cast<const char *>(configuration()));
  const char *const active_player = player_name();
  copy_request_text(request.player, active_player ? active_player : "");
  if (static_cast<Byte>(recording_ready()) && recording_active())
    stop_recording();
  Word result;
  request_setup(load_replay_presets_on_foreground, &result, &request);
  apply_setup_calibration_00425ad0(setup);
  initialize_double();
}

// Main 0056E780 / Server 0056E290.
bool qualifying_before_race(const Byte *config, Word index) {
  if (as_integer(index) < 0 ||
      as_integer(index) >= as_integer(replay_field<Word>(config, 0x67) - 1u))
    return false;
  const Word current = 8u * index;
  return replay_field<std::uint16_t>(config, 0x6b + current) == 4 &&
         replay_field<std::uint16_t>(config, 0x73 + current) == 7;
}

bool has_preset_name(Word setup) {
  auto *const start =
      static_cast<const volatile Byte *>(replay_cell(setup + 0x3ec));
  auto *scan = start;
  while (*scan++ != 0) {
  }
  return scan != start + 1;
}

// Main 005581D0 / Server 00557CE0. Float bounds test the input, not the snapped
// value.
void set_setup_parameter(Byte *setup, Word index, Word input) {
  const ParameterDescriptor *const desc =
      static_cast<volatile ParameterEntry *>(parameter_entries())[index]
          .descriptor;
  Word step_index;
  if (desc->kind == 3) {
    step_index =
        Word(as_integer(input - desc->minimum) / as_integer(desc->step));
  } else {
    step_index = biased_integer(
        (static_cast<long double>(as_float(input)) - as_float(desc->minimum)) /
        as_float(desc->step));
  }
  Word value;
  if (desc->kind == 4) {
    value = float_bits(static_cast<long double>(as_integer(step_index)) *
                           as_float(desc->step) +
                       as_float(desc->minimum));
    if (as_float(input) < as_float(desc->minimum))
      value = float_bits(as_float(desc->minimum));
    else if (as_float(input) > as_float(desc->maximum))
      value = float_bits(as_float(desc->maximum));
  } else {
    value = step_index * desc->step + desc->minimum;
    if (as_integer(value) < as_integer(desc->minimum))
      value = desc->minimum;
    else if (as_integer(value) > as_integer(desc->maximum))
      value = desc->maximum;
  }
  replay_field<Word>(setup, 4u * index) = desc->encode(value);
}
} // namespace

// Paired 00424570. Each AL gate independently selects its live provider.
__declspec(noinline) Word __cdecl
prepare_setup_geometry_00424570(const Byte *setup) {
  auto *const car = selected_model();
  auto selector = replay_field<Word>(setup, 0xc8);
  const auto kind = in_background() ? session_kind() : race_session_kind();
  const auto *const config =
      in_background() ? configuration()
                      : static_cast<const Byte *>(race_configuration());
  const auto index = in_background() ? session_index() : race_session_index();

  if (kind == 5 || kind == 6)
    selector = 0;
  else if (kind == 7 || qualifying_before_race(config, index))
    selector = 1;

  const auto *const mapped = calibration_configuration(setup);
  const auto template_index =
      replay_field<Word>(mapped, selector == 0 ? 4 : 0); // 00424210
  auto *const live_config = replay_field<void *>(car, 0x58a);
  const auto raw_setup = replay_field<Word>(live_config, 0x98);
#if defined(NR2003_SERVER_FOREGROUND)
  return reinterpret_cast<EmbeddedCarGeometry *>(car + 0xc)
      ->initialize_0051a240(nr::platform::ptr_to_u32(car), template_index,
                            raw_setup);
#else
  return configure_embedded_car_0051a730(car + 0xc, live_config, car,
                                         template_index, raw_setup);
#endif
}

// 00424860–004254CE in both images.
Byte *__cdecl finish_setup_calibration_00424860(Byte *setup) {
  const auto *const config = calibration_configuration(setup);
  const auto template_index =
      replay_field<Word>(config); // 00424210 with selector 1
  const auto *const templates =
      replay_field<const Byte *const *>(calibration_templates);
  const auto gear_count = replay_field<Word>(templates[template_index], 0x44);
  const auto rear_config_mass = replay_field<Word>(config, 0x20);
  setup_parameter(setup, 0x65) = gear_count;
  const auto front_config_mass = replay_field<Word>(config, 0x1c);
  const auto front_left_mass =
      replay_field<Word>(calibration_bank(config, 0), 0x10);
  const auto front_right_mass =
      replay_field<Word>(calibration_bank(config, 1), 0x10);
  const auto rear_left_mass =
      replay_field<Word>(calibration_bank(config, 2), 0x10);
  const auto *const rear_right = calibration_bank(config, 3);

  constexpr float ballast = 136.08f;
  constexpr float rear_deflection_scale = 0x1.195194p-1f;
  constexpr float rear_roll_scale = 0x1.195194p+0f;
  const auto front_mass = calibration_single(
      static_cast<long double>(as_float(front_right_mass)) +
      as_float(front_left_mass) + as_float(front_config_mass));
  const auto rear_mass = calibration_single(
      static_cast<long double>(replay_field<float>(rear_right, 0x10)) +
      as_float(rear_left_mass) + as_float(rear_config_mass));
  const auto gross_mass = (90.0L + replay_field<float>(config, 8)) - ballast;
  const auto sprung_mass = calibration_single(
      gross_mass - (static_cast<long double>(rear_mass) + front_mass));
  const auto rear_sprung = calibration_single(
      gross_mass * replay_field<float>(config, 0x48) - rear_mass);
  const auto front_sprung =
      calibration_single(static_cast<long double>(sprung_mass) - rear_sprung);

  const auto front_track_inverse = 1.0L / replay_field<float>(config, 0x3c);
  const auto front_transfer = calibration_single(
      (static_cast<long double>(replay_field<float>(config, 0x5c)) -
       replay_field<float>(config, 0x68)) *
      front_track_inverse * setup_parameter<float>(setup, 0x9e) *
      front_track_inverse * front_sprung);
  const auto rear_arm = calibration_single(
      replay_field<float>(config, 0x5c) -
      (static_cast<long double>(setup_parameter<float>(setup, 0x2e)) +
       setup_parameter<float>(setup, 0x2d)) *
          0.5L);
  const auto rear_track_inverse = 1.0L / replay_field<float>(config, 0x40);
  const auto rear_transfer = calibration_single(
      rear_track_inverse * setup_parameter<float>(setup, 0x9e) * rear_arm *
      rear_track_inverse * rear_sprung);

  // 004249DB: initial corner loads before the setup bias and ballast.
  const auto rear_limit_fraction =
      ((static_cast<long double>(rear_sprung) / sprung_mass) *
           replay_field<float>(config, 0x38) -
       replay_field<float>(config, 0x2c)) /
      replay_field<float>(config, 0x38);
  const long double limit = replay_field<float>(config, 0x24);
  const auto rear_load =
      calibration_single(limit * rear_limit_fraction + rear_sprung);
  const auto total_load = calibration_single(
      (1.0L - rear_limit_fraction) * limit + front_sprung + rear_load);
  const auto inverse_load = calibration_single(1.0L / total_load);
  const auto left_fraction = calibration_single(
      (limit * 0.5L + static_cast<long double>(sprung_mass) * 0.5L) *
      inverse_load);
  const auto rear_fraction =
      calibration_single(static_cast<long double>(inverse_load) * rear_load);
  const long double cross = setup_parameter<float>(setup, 0x40);
  const auto left_load = calibration_single(total_load - cross);
  const auto front_fraction = calibration_single(1.0L - rear_fraction);
  store_calibration_single(setup_parameter<float>(setup, 0xa9),
                           static_cast<long double>(front_fraction) *
                               left_load * left_fraction);
  const auto right_load = calibration_single(cross + total_load);
  const auto right_fraction = calibration_single(1.0L - left_fraction);
  store_calibration_single(setup_parameter<float>(setup, 0xaa),
                           static_cast<long double>(right_fraction) *
                               right_load * front_fraction);
  store_calibration_single(setup_parameter<float>(setup, 0xab),
                           static_cast<long double>(right_load) *
                               rear_fraction * left_fraction);
  store_calibration_single(setup_parameter<float>(setup, 0xac),
                           static_cast<long double>(right_fraction) *
                               left_load * rear_fraction);

  for (Word wheel = 0; wheel < 4; ++wheel) {
    const long double half_mass =
        static_cast<long double>(wheel < 2 ? front_mass : rear_mass) * 0.5L;
    store_calibration_single(setup_parameter<float>(setup, 0x5e + wheel),
                             half_mass +
                                 setup_parameter<float>(setup, 0xa9 + wheel));
  }

  // 00424BB2: keep the native sum order and the intermediate single stores.
  const auto supported_load = calibration_single(
      static_cast<long double>(setup_parameter<float>(setup, 0x5f)) +
      setup_parameter<float>(setup, 0x61) +
      setup_parameter<float>(setup, 0x5e) +
      setup_parameter<float>(setup, 0x60));
  const auto inverse_supported = calibration_single(1.0L / supported_load);
  const auto left_share = calibration_single(
      (static_cast<long double>(setup_parameter<float>(setup, 0x60)) +
       setup_parameter<float>(setup, 0x5e)) *
      inverse_supported);
  const auto rear_share = calibration_single(
      (static_cast<long double>(setup_parameter<float>(setup, 0x61)) +
       setup_parameter<float>(setup, 0x60)) *
      inverse_supported);
  const auto axle_bias = setup_parameter<float>(setup, 0x3e);
  const auto side_bias = setup_parameter<float>(setup, 0x3f);
  const auto front_share_extended = 1.0L - rear_share;
  const auto front_share = calibration_single(front_share_extended);
  const auto front_bias = calibration_single(front_share_extended * axle_bias);
  const auto left_bias =
      calibration_single(static_cast<long double>(side_bias) * left_share);
  store_calibration_single(setup_parameter<float>(setup, 0xa5),
                           static_cast<long double>(front_bias) - left_bias);
  const auto right_share_extended = 1.0L - left_share;
  const auto right_share = calibration_single(right_share_extended);
  const auto right_bias = calibration_single(right_share_extended * side_bias);
  store_calibration_single(
      setup_parameter<float>(setup, 0xa6),
      -(static_cast<long double>(right_bias) + front_bias));
  const auto rear_bias =
      calibration_single(static_cast<long double>(axle_bias) * rear_share);
  store_calibration_single(setup_parameter<float>(setup, 0xa7),
                           static_cast<long double>(left_bias) + rear_bias);
  store_calibration_single(setup_parameter<float>(setup, 0xa8),
                           static_cast<long double>(right_bias) - rear_bias);

  const float corner_ballast[]{
      calibration_single(static_cast<long double>(front_share) * left_share *
                         ballast),
      calibration_single(static_cast<long double>(right_share) * front_share *
                         ballast),
      calibration_single(static_cast<long double>(rear_share) * left_share *
                         ballast),
      calibration_single(static_cast<long double>(right_share) * rear_share *
                         ballast),
  };
  const auto corner_load = [setup](Word wheel)->volatile float & {
    return setup_parameter<float>(setup, 0x5e + wheel);
  };
  const auto corner_bias = [setup](Word wheel)->volatile float & {
    return setup_parameter<float>(setup, 0xa5 + wheel);
  };
  const auto spring_load = [setup](Word wheel)->volatile float & {
    return setup_parameter<float>(setup, 0xa9 + wheel);
  };
  store_calibration_single(corner_load(0),
                           static_cast<long double>(corner_bias(0)) +
                               corner_load(0) + corner_ballast[0]);
  store_calibration_single(corner_load(1),
                           static_cast<long double>(corner_ballast[1]) +
                               corner_bias(1) + corner_load(1));
  store_calibration_single(corner_load(2),
                           static_cast<long double>(corner_ballast[2]) +
                               corner_load(2) + corner_bias(2));
  store_calibration_single(corner_load(3),
                           static_cast<long double>(corner_load(3)) +
                               corner_bias(3) + corner_ballast[3]);
  store_calibration_single(corner_bias(0),
                           static_cast<long double>(corner_bias(0)) -
                               front_transfer);
  store_calibration_single(corner_bias(1),
                           static_cast<long double>(front_transfer) +
                               corner_bias(1));
  store_calibration_single(
      corner_bias(2), static_cast<long double>(corner_bias(2)) - rear_transfer);
  store_calibration_single(
      corner_bias(3), static_cast<long double>(rear_transfer) + corner_bias(3));
  store_calibration_single(spring_load(0),
                           static_cast<long double>(corner_ballast[0]) +
                               spring_load(0) + corner_bias(0));
  store_calibration_single(spring_load(1),
                           static_cast<long double>(spring_load(1)) +
                               corner_bias(1) + corner_ballast[1]);
  store_calibration_single(spring_load(2),
                           static_cast<long double>(corner_ballast[2]) +
                               corner_bias(2) + spring_load(2));
  store_calibration_single(spring_load(3),
                           static_cast<long double>(spring_load(3)) +
                               corner_bias(3) + corner_ballast[3]);

  // 00424E6D: the guard byte and its force scale belong to the active image.
  auto &finish_flags = replay_field<Byte>(replay_cell(finish_flags_address));
  auto &force_scale =
      replay_field<float>(replay_cell(finish_force_scale_address));
  const auto flags = finish_flags;
  if (!(flags & 1)) {
    const long double product = static_cast<long double>(4.448f) * 2.205f;
    finish_flags = flags | 1;
    store_calibration_single(force_scale, product);
  }
  volatile float wheel_force[4];
  for (Word wheel = 0; wheel < 4; ++wheel)
    store_calibration_single(wheel_force[wheel],
                             static_cast<long double>(force_scale) *
                                 spring_load(wheel));

  float travel[4];
  travel[0] = calibration_single(static_cast<long double>(wheel_force[0]) /
                                 setup_parameter<float>(setup, 0x14));
  travel[1] = calibration_single(static_cast<long double>(wheel_force[1]) /
                                 setup_parameter<float>(setup, 0x15));
  store_calibration_single(setup_parameter<float>(setup, 0x99),
                           static_cast<long double>(travel[1]) - travel[0]);
  const auto mean_force = calibration_single(
      (static_cast<long double>(wheel_force[3]) + wheel_force[2]) * 0.5L);
  const auto rear_left_travel = calibration_single(
      (((static_cast<long double>(wheel_force[2]) - wheel_force[3]) *
        replay_field<float>(config, 0x40) * rear_deflection_scale) +
       mean_force) /
      setup_parameter<float>(setup, 0x16));
  const auto rear_right_travel_extended =
      (((static_cast<long double>(wheel_force[3]) - wheel_force[2]) *
        replay_field<float>(config, 0x40) * rear_deflection_scale) +
       mean_force) /
      setup_parameter<float>(setup, 0x17);
  const auto rear_right_travel = calibration_single(rear_right_travel_extended);
  const auto rear_travel_delta =
      calibration_single(rear_right_travel_extended - rear_left_travel);
  store_calibration_single(setup_parameter<float>(setup, 0x9a),
                           static_cast<long double>(rear_travel_delta) *
                               rear_roll_scale);
  const auto rear_mean_travel = calibration_single(
      (static_cast<long double>(rear_right_travel) + rear_left_travel) * 0.5L);
  const auto rear_travel_shift = static_cast<long double>(rear_travel_delta) *
                                 replay_field<float>(config, 0x40) *
                                 rear_deflection_scale;
  travel[2] = calibration_single(rear_mean_travel - rear_travel_shift);
  travel[3] = calibration_single(rear_travel_shift + rear_mean_travel);

  for (Word axle = 0; axle < 2; ++axle) {
    const auto right =
        replay_field<Word>(calibration_bank(config, 2 * axle + 1));
    const auto left = replay_field<Word>(calibration_bank(config, 2 * axle));
    store_calibration_single(setup_parameter<float>(setup, 0x41 + axle),
                             static_cast<long double>(as_float(right)) -
                                 as_float(left));
  }

  // Main 00721FAC / Server 00720FAC: clearance when config +9C bit 0 is clear.
  constexpr float default_clearance[]{0.1524f, 0.1524f, 0.1778f, 0.1778f};
  for (Word wheel = 0; wheel < 4; ++wheel) {
    const auto axle_clearance =
        replay_field<Word>(config, wheel < 2 ? 0x60 : 0x64);
    const auto clearance = setup_parameter<Word>(setup, 0x24 + wheel);
    const auto travel_angle_scale =
        replay_field<Word>(config, 0x7c + 4 * (wheel < 2 ? wheel : 2));
    const auto angle_index = 0x20 + wheel;
    const auto cosine = calibration_single(
        core::binding_cos(setup_parameter<float>(setup, angle_index)));
    const auto sine = calibration_single(__builtin_fabsl(
        core::binding_sin(setup_parameter<float>(setup, angle_index))));
    const auto radial = replay_field<Word>(calibration_bank(config, wheel), 4);
    const auto transverse =
        replay_field<float>(calibration_bank(config, wheel), 8);
    const auto projection =
        calibration_single(static_cast<long double>(transverse) * sine +
                           static_cast<long double>(as_float(radial)) * cosine);
    long double curvature =
        replay_field<float>(calibration_bank(config, wheel), 0x1c);
    if (wheel & 1u) {
      curvature =
          replay_field<float>(calibration_bank(config, wheel - 1), 0x1c);
      curvature += setup_parameter<float>(setup, 0x41 + wheel / 2);
    }
    const auto radius =
        calibration_single(curvature * cosine * cosine + projection);
    const auto pressure = setup_parameter<Word>(setup, wheel);
    const auto load = calibration_single(
        static_cast<long double>(wheel < 2 ? front_mass : rear_mass) *
            force_scale * 0.5L +
        wheel_force[wheel]);
    const auto tire_deflection =
        calibrated_tire_deflection(setup, load, pressure, wheel);
    const auto effective_radius =
        calibration_single(static_cast<long double>(radius) - tire_deflection);
    store_calibration_single(setup_parameter<float>(setup, 0x91 + wheel),
                             static_cast<long double>(as_float(clearance)) +
                                 as_float(axle_clearance) - travel[wheel] -
                                 effective_radius);
    const auto reference = (replay_field<Byte>(config, 0x9c) & 1)
                               ? as_float(clearance)
                               : default_clearance[wheel];
    store_calibration_single(setup_parameter<float>(setup, 0xad + wheel),
                             static_cast<long double>(reference) -
                                 travel[wheel]);
    setup_parameter(setup, 0xb2 + wheel) =
        __builtin_bit_cast(Word, travel[wheel]);
    const auto travel_angle = -(
        static_cast<long double>(as_float(travel_angle_scale)) * travel[wheel]);
    store_calibration_single(
        setup_parameter<float>(setup, 0x8d + wheel),
        static_cast<long double>(setup_parameter<float>(setup, angle_index)) -
            travel_angle);
    const auto correction = calibration_single(
        -(static_cast<long double>(setup_parameter<float>(setup, 0x9e)) /
          replay_field<float>(config, 0x40)));
    if (wheel == 0)
      store_calibration_single(setup_parameter<float>(setup, 0x8d),
                               static_cast<long double>(correction) +
                                   setup_parameter<float>(setup, 0x8d));
    else if (wheel == 1)
      store_calibration_single(
          setup_parameter<float>(setup, 0x8e),
          static_cast<long double>(setup_parameter<float>(setup, 0x8e)) -
              correction);
  }

  if (replay_field<Byte>(config, 0x9c) & 1) {
    setup_parameter(setup, 0xb1) = 0;
  } else {
    const auto front = ((static_cast<long double>(default_clearance[1]) -
                         setup_parameter<float>(setup, 0x25)) +
                        (static_cast<long double>(default_clearance[0]) -
                         setup_parameter<float>(setup, 0x24))) *
                       0.5L;
    const auto rear = ((static_cast<long double>(default_clearance[2]) -
                        setup_parameter<float>(setup, 0x26)) +
                       (static_cast<long double>(default_clearance[3]) -
                        setup_parameter<float>(setup, 0x27))) *
                      0.5L;
    store_calibration_single(
        setup_parameter<float>(setup, 0xb1),
        core::binding_atan((front - rear) / replay_field<float>(config, 0x38),
                           1.0L));
  }

  // 0042531D/00425383 index these words without a bounds check.
  const auto angle_option = setup_parameter(setup, 0x3a);
  store_calibration_single(
      setup_parameter<float>(setup, 0x9f),
      core::binding_cos(
          static_cast<long double>(setup_angle_word(angle_option * 8u)) *
          radians));
  store_calibration_single(setup_parameter<float>(setup, 0xa1),
                           static_cast<long double>(0.05f) * 4.0L);
  store_calibration_single(
      setup_parameter<float>(setup, 0xa3),
      static_cast<long double>(setup_parameter<float>(setup, 0xa1)) *
          setup_parameter<float>(setup, 0x9f));
  store_calibration_single(
      setup_parameter<float>(setup, 0xa0),
      core::binding_cos(
          static_cast<long double>(setup_angle_word(angle_option * 8u + 4u)) *
          radians));
  store_calibration_single(setup_parameter<float>(setup, 0xa2),
                           static_cast<long double>(0.05f) * 4.0L);
  store_calibration_single(
      setup_parameter<float>(setup, 0xa4),
      static_cast<long double>(setup_parameter<float>(setup, 0xa2)) *
          setup_parameter<float>(setup, 0xa0));

  const auto slope = calibration_single(
      (static_cast<long double>(setup_parameter<float>(setup, 0x2e)) -
       setup_parameter<float>(setup, 0x2d)) /
      (static_cast<long double>(distance_scale) * 45.0L));
  const auto width = static_cast<long double>(distance_scale) * 40.0L;
  const auto ratio = calibration_single(
      ((width - static_cast<long double>(distance_scale) * 12.0L) * 0.5L /
       (static_cast<long double>(distance_scale) * 52.0L)) *
      -2.0L / width);
  store_calibration_single(setup_parameter<float>(setup, 0x9b),
                           static_cast<long double>(distance_scale) * 45.0L *
                               ratio * slope * -0.5L);
  store_calibration_single(setup_parameter<float>(setup, 0x9c),
                           -(static_cast<long double>(ratio) * slope));
  store_calibration_single(
      setup_parameter<float>(setup, 0x9d),
      static_cast<long double>(rear_mean_travel) *
              setup_parameter<float>(setup, 0x9c) +
          static_cast<long double>(setup_parameter<float>(setup, 0x9a)) *
              setup_parameter<float>(setup, 0x9b));
  return setup + 4u * 0x9c;
}

// 004254D0–00425669 in both images (followed by the jump table at 0042566C).
Byte *__cdecl update_setup_calibration_004254d0(Byte *setup) {
  const auto *const configuration = calibration_configuration(setup);
  const long double limit = replay_field<float>(configuration, 0x24);
  volatile float single;
  store_calibration_single(single, limit * model_limit_scale + 0.1f);
  core::binding_store_rounded_integer(
      static_cast<volatile ParameterDescriptor &>(model_limit_descriptor)
          .maximum,
      single);
  store_calibration_single(setup_parameter<float>(setup, 0x31),
                           replay_field<float>(configuration, 0x24));

  setup_parameter(setup, 0x65) =
      replay_field<Word>(calibration_controller(), 0x444);
  for (Word gear = 0; gear != 9; ++gear) {
    setup_parameter(setup, 0x66 + gear) =
        replay_field<Word>(calibration_controller(), 0x448 + gear * 4);
  }
  setup_parameter(setup, 0x6e) =
      replay_field<Word>(calibration_controller(), 0x468);

  constexpr long double zero = 0.0L;
  for (Word gear = 0; gear != 9; ++gear) {
    if (gear == 1)
      continue;
    auto best = first_gear_ratio[gear];
    volatile float best_distance = -1.0f;
    for (auto i = best; i <= last_gear_ratio[gear]; ++i) {
      const auto target =
          __builtin_fabsl(setup_parameter<float>(setup, 0x66 + gear));
      const long double numerator =
          gear_ratio_word(i, offsetof(GearRatio, numerator));
      const long double denominator =
          gear_ratio_word(i, offsetof(GearRatio, denominator));
      const auto distance =
          __builtin_fabsl(target - __builtin_fabsl(numerator / denominator));
      if (distance < best_distance || best_distance < zero) {
        store_calibration_single(best_distance, distance);
        best = i;
      }
    }
    setup_parameter(setup, gear_selection[gear]) = best;
  }
  // The last word accessor leaves this address in EAX; callers ignore it.
  return setup + 4u * gear_selection[8];
}

// 00425AD0–00425C19 in both images. EAX passes through from 00424860.
Byte *__cdecl apply_setup_calibration_00425ad0(Byte *setup) {
  const auto *const configuration = calibration_configuration(setup);
  long double power =
      replay_field<float>(replay_cell(calibration_scale_address));
  power *= model_limit_scale;
  power *= 0.001f;
  power *= replay_field<float>(configuration, 0x1c0);
  if (power > 0.0L) {
    store_calibration_single(setup_parameter<float>(setup, 0x5b), 1.0L / power);
  } else {
    setup_parameter(setup, 0x5b) = 0;
  }
  store_calibration_single(
      setup_parameter<float>(setup, 0x5c),
      model_limit_scale *
          static_cast<long double>(setup_parameter<float>(setup, 0x31)));

  for (Word wheel = 0; wheel != 4; ++wheel) {
    const Word temperature = 0x4b + 3 * wheel;
    setup_parameter(setup, temperature) = 0x4393afa5;
    setup_parameter(setup, temperature + 1) = 0x4393afa5;
    setup_parameter(setup, temperature + 2) = 0x4393afa5;
    setup_parameter(setup, 0x47 + wheel) = setup_parameter(setup, wheel);
    setup_parameter(setup, 0x57 + wheel) = 0;
  }

  long double weight = replay_field<float>(configuration, 8);
  weight += setup_parameter<float>(setup, 0x31);
  store_calibration_single(setup_parameter<float>(setup, 0x62),
                           (weight + 90.0f) * inverse_mass_scale);
  apply_selected_gear_ratios(setup);
  apply_spring_balance(setup);
  apply_damper_rates(setup);
  apply_quantized_clearance(setup);
  return finish_setup_calibration_00424860(setup);
}

// 00425C20–00425E1E, both PEs: only rel32 calls and image addresses differ.
// The live snapshot tail is Main 00559830 / Server 00559340. Calibration
// (00425AD0) runs separately before this overlay; it also serves the track
// snapshot. The four bank records are initialized by CRT slot 2421 (Main
// 0054BDD0 / Server 0054B8E0); both profiles also depend on the selected
// model's controller.
Word __cdecl refresh_live_setup_00425c20(Byte *setup) {
  static_cast<void>(
      calibration_configuration(setup)); // 00425C2F, unused map result
  const auto *const recorder = replay_recorder();
  if (!replay_field<Byte>(recorder, 0x43e)) { // Main 00541100 / Server 00540C10
    // The accessor overwrites only AL of the recorder pointer in EAX.
    return static_cast<Word>(reinterpret_cast<std::uintptr_t>(recorder)) &
           ~0xffu;
  }

  // 00425C4E–7E: controller+540 is captured before the x87 live-load ratio.
  // Main/Server 006ED7AC/006EC7AC contain 3EB46DC6 (model_limit_scale).
  const auto controller_scale =
      replay_field<Word>(calibration_controller(), 0x540);
  const float limit_scale = __builtin_bit_cast(float, model_limit_scale);
  const float controller_scale_f = __builtin_bit_cast(float, controller_scale);
  const long double ratio =
      static_cast<long double>(
          replay_field<float>(replay_cell(refresh_numerator_address))) /
      static_cast<long double>(
          replay_field<float>(replay_cell(calibration_scale_address)));
  const long double denom =
      static_cast<long double>(limit_scale) *
      static_cast<long double>(controller_scale_f);
  setup_parameter<float>(setup, 0x5b) = static_cast<float>(ratio / denom);

  // 00425C80 reselects the controller, takes +50C's lock and decodes a double.
  auto *const controller = const_cast<Byte *>(calibration_controller());
  const auto decoded =
      read_protected_setup_sample<std::uint64_t>(controller + 0x50c);
  setup_parameter<float>(setup, 0x5c) = static_cast<float>(
      static_cast<long double>(__builtin_bit_cast(double, decoded)) *
      static_cast<long double>(limit_scale));

  auto *bank = replay_cell(refresh_wheel_banks_address);
  for (Word wheel = 0; wheel != 4; ++wheel, bank += 0xa39) {
    const auto slot = 0x4b + 3 * wheel;
    // 00425CDB–00425DC6: each of the three words has its own lock.
    setup_parameter(setup, slot) =
        read_protected_setup_sample<Word>(bank + 0x23c);
    setup_parameter(setup, slot + 1) =
        read_protected_setup_sample<Word>(bank + 0x210);
    const auto third = read_protected_setup_sample<Word>(bank + 0x1e4);
    const auto plain = replay_field<Word>(bank, 0x2a0);
    setup_parameter(setup, slot + 2) = third;
    setup_parameter(setup, 0x47 + wheel) = plain;

    // 00425DC8–00425E09: inline XOR under +80, then an x87 single copy.
    auto *const lock = bank + 0x80;
    lock_setup_sample(lock);
    const auto *const key = replay_field<const void *>(bank, 0x7c);
    const auto *const data = replay_field<const void *>(bank, 0x74);
    const auto encoded = replay_field<Word>(data);
    const auto bits = encoded ^ replay_field<Word>(key);
    unlock_setup_sample(lock);
    setup_parameter<float>(setup, 0x57 + wheel) = __builtin_bit_cast(float, bits);
  }
  return 4; // EAX at the native loop exit.
}

// Live reset of one constructed lane: Main 00550F10 / Server 00550A20.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __cdecl reset_recorded_bank_00550a20(Word index) {
  constexpr Word weather_address = 0x00e0a8a4;
  constexpr auto store_sample = store_protected_float_0051bf00;
  constexpr auto timestamp = rdtsc_005cf80c;
  constexpr auto refill_key = refill_key_004f63d0;
  constexpr auto relocate = relocate_protected_0051c0e0;
  const auto *const mask = protected_values::mask();
  auto &fault = *protected_values::fault();
  // 0055A1A0 reads the unchecked row; 0055A240 is the signed stage.
  const auto mode =
      replay_field<std::uint16_t>(replay_cell(0xc05a05), 8u * session_index());
  const bool warmer =
      mode == 7u && replay_field<std::int32_t>(replay_cell(0xc05850)) < 4;
#else
__declspec(noinline) void __cdecl reset_recorded_bank_00550f10(Word index) {
  constexpr Word weather_address = 0x00e0b834;
  constexpr auto store_sample = network::store_protected_float_0051c3f0;
  constexpr auto timestamp = rdtsc_005cfcfc;
  constexpr auto refill_key = network::refill_key_004f68c0;
  constexpr auto relocate = network::relocate_protected_0051c5d0;
  const auto *const mask = &network::protected_mask_00f72118;
  volatile auto &fault = network::protected_fault_00f7212c;
  const bool warmer = static_cast<std::uint16_t>(
                          network::selected_double_mode_0055a690()) == 7u &&
                      network::record_controller_stage_0055a730() < 4;
#endif
  Word scratch = replay_field<Word>(replay_cell(weather_address));
  const auto setup_word = setup_parameter(replay_cell(active_setup), index);
  auto *const bank =
      reinterpret_cast<Byte *>(reinterpret_cast<std::uintptr_t>(
                                   replay_cell(refresh_wheel_banks_address)) +
                               index * 0xa39u);
  static constexpr float weather_offsets[]{11.0f, 22.0f};
  static constexpr Word kelvin_bias = 0x43889333;
  const float sample_value = static_cast<float>(
      static_cast<long double>(__builtin_bit_cast(float, scratch)) +
      static_cast<long double>(weather_offsets[warmer]) +
      static_cast<long double>(__builtin_bit_cast(float, kelvin_bias)));

  const auto *const sample = &sample_value;
  auto *const first = bank + 0x160;
  if (warmer) {
    store_sample(first, nullptr, sample);
  } else {
    // 005510DD / 00550BED: the inline transaction uses the byte refill, not the
    // setter's rekey.
    using network::xor_bytes_00425e80;
    auto *const lock = first + 0xc;
    lock_setup_sample(lock);
    const auto *const check = replay_field<const void *>(first, 4);
    xor_bytes_00425e80(first, nullptr, &scratch, check, mask, 4);
    const auto *const old_data = replay_field<const void *>(first);
    const auto decoded = replay_field<Word>(&scratch);
    if (decoded != replay_field<Word>(old_data)) {
      Word stamp;
      do {
        stamp = static_cast<Word>(timestamp());
        fault = stamp;
      } while (stamp == 0);
    }
    if ((static_cast<Word>(timestamp()) & 0x3fu) == 0)
      refill_key(first, nullptr, replay_field<void *>(first, 8), 4);

    const auto *const key = replay_field<const void *>(first, 8);
    auto *const data = replay_field<void *>(first);
    xor_bytes_00425e80(first, nullptr, data, sample, key, 4);
    const auto *const current = replay_field<const void *>(first);
    auto *const new_check = replay_field<void *>(first, 4);
    xor_bytes_00425e80(first, nullptr, new_check, mask, current, 4);

    if ((static_cast<Word>(timestamp()) & 0x3ffu) == 0)
      replay_field<void *>(first, 8) =
          relocate(first, nullptr, replay_field<void *>(first, 8));
    if ((static_cast<Word>(timestamp()) & 0x1ffu) == 0)
      replay_field<void *>(first) =
          relocate(first, nullptr, replay_field<void *>(first));
    if ((static_cast<Word>(timestamp()) & 0x7ffu) == 0)
      replay_field<void *>(first, 4) =
          relocate(first, nullptr, replay_field<void *>(first, 4));
    unlock_setup_sample(lock);
  }
  store_sample(bank + 0x18c, nullptr, sample);
  store_sample(bank + 0x1b8, nullptr, sample);
  store_sample(bank + 0x1e4, nullptr, sample);
  store_sample(bank + 0x210, nullptr, sample);
  store_sample(bank + 0x23c, nullptr, sample);
  replay_field<Word>(bank) = setup_word;
  replay_field<Word>(&scratch) = 0;
  store_sample(bank + 0x74, nullptr, reinterpret_cast<const float *>(&scratch));

  replay_field<Word>(bank, 0xcc) = 0x3f800000;
  replay_field<Word>(bank, 0xd0) = 0x3f800000;
  replay_field<Byte>(bank, 0xa38) = 0;
  replay_field<Word>(bank, 0x2cc) = 0;
  replay_field<Word>(bank, 0x2e0) = 0;
  replay_field<Word>(bank, 0x2dc) = 0;
  replay_field<Word>(bank, 0x2d8) = 0;
  replay_field<Word>(bank, 0x2e4) = 0;
  replay_field<Word>(bank, 0x2e8) = 0;
  replay_field<Word>(bank, 0x2ec) = 0;
  replay_field<Word>(bank, 0x2f0) = 0;
  replay_field<Word>(bank, 0x2c8) = 0;
  replay_field<Word>(bank, 0x2ac) = 0;
  replay_field<Word>(bank, 0x2b0) = 0;
  replay_field<Word>(bank, 0x2b4) = 0;
  replay_field<Word>(bank, 0x2b8) = 0;
  replay_field<Word>(bank, 0x2d0) = 0;
  replay_field<Word>(bank, 0x2d4) = 0;
  replay_field<Word>(bank, 0x2bc) = 0;
  replay_field<Word>(bank, 0x2c0) = 0;
#if defined(NR2003_SERVER_FOREGROUND)
  reinterpret_cast<ModelFrameCarRow *>(bank)->refresh_0054d120();
#else
  reinterpret_cast<network::ModelFrameCarRow *>(bank)->refresh_0054d610();
#endif
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl reset_recorded_banks_00550de0() {
  constexpr auto reset_lane = reset_recorded_bank_00550a20;
#else
void __cdecl reset_recorded_banks_005512d0() {
  constexpr auto reset_lane = reset_recorded_bank_00550f10;
#endif
  for (Word lane = 0; lane != 4; ++lane) {
    reset_lane(lane);
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl prepare_phase_four_setup_00550750() {
#else
void __cdecl prepare_phase_four_setup_00550c40() {
#endif
  // 00559AD0 / 005595E0 only forward ECX as the stack argument. The next
  // selector takes no input; its result replaces ECX for the initializer.
  prepare_setup_geometry_00424570(replay_cell(active_setup));
  auto *const controller = const_cast<Byte *>(calibration_controller());
#if defined(NR2003_SERVER_FOREGROUND)
  reinterpret_cast<TrackInitialController *>(controller)
      ->initialize_00519b30(0x41200000u);
#else
  reinterpret_cast<TrackInitialController *>(controller)
      ->initialize_0051a020(0x41200000u);
#endif
}

// Main 005402B0 / Server 0053FDC0.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::int32_t __fastcall
phase_four_provider_0053fdc0(void *outer, void *, std::int32_t *status) {
#else
__declspec(noinline) std::int32_t __fastcall
phase_four_provider_005402b0(void *outer, void *, std::int32_t *status) {
#endif
  auto *const recorder = static_cast<Byte *>(outer);
  auto *const setup = replay_cell(active_setup);
  const auto length = replay_field<Word>(recorder, 0x224);
  // Keep both codec calls out of line and pass the decoder the caller's slot.
  Word decoded;
  [[clang::noinline]] decoded = decode_setup(
      setup, nullptr, length, recorder + 0x24, reinterpret_cast<Word *>(status));
  if (decoded == 0)
    return 0;
  auto *const payload = recorder + 0x228;
  auto *const encoded_length = reinterpret_cast<Word *>(recorder + 0x428);
  [[clang::noinline]] encode_setup(setup, nullptr, 0x200, payload,
                                   encoded_length);
  insert_setup(recorder, nullptr, 1, payload,
               replay_field<Word>(encoded_length), 0);
  return 1;
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl reset_local_replay_setup_0055a570() {
  constexpr auto restore_setup = phase_four_provider_0053fdc0;
#else
void __cdecl reset_local_replay_setup_0055aa60() {
  constexpr auto restore_setup = phase_four_provider_005402b0;
#endif
  const auto address = reinterpret_cast<std::uintptr_t>(selected_model());
  const auto *const source = reinterpret_cast<const Byte *>(address + 0x58e);
  apply_model_setup(replay_cell(active_setup), source);
  apply_model_setup(replay_cell(track_setup), source);
  load_replay_setup_presets();
  if ((replay_field<Byte>(configuration(), 0x64) & 1u) &&
      replay_field<Byte>(replay_cell(use_recorder)) &&
      replay_field<Byte>(replay_cell(recorder_pending))) {
    std::int32_t status;
    (void)restore_setup(replay_recorder(), nullptr, &status);
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
std::uint8_t *__cdecl reset_local_replay_parameters_00559380() {
#else
std::uint8_t *__cdecl reset_local_replay_parameters_00559870() {
#endif
  const auto *const config = configuration();
  bool select_preset = true;
  bool qualifying_matches = true;
  if (config) {
    select_preset = (replay_field<Byte>(config, 0x64) & 1u) == 0;
    qualifying_matches = qualifying_before_race(config, session_index());
  }
  auto *const setup = replay_cell(active_setup);
  if (select_preset) {
    Word source = default_setup;
    switch (session_kind()) {
    case 1:
    case 2:
    case 3:
      break;
    case 4:
      if (has_preset_name(race_setup) && qualifying_matches)
        source = race_setup;
      break;
    case 5:
    case 6:
      if (has_preset_name(qualifying_setup))
        source = qualifying_setup;
      break;
    case 7:
      if (has_preset_name(race_setup))
        source = race_setup;
      break;
    default:
      source = 0;
      break;
    }
    if (source)
      std::memcpy(setup, replay_cell(source), setup_size);
  }
  const ParameterDescriptor *const descriptor =
      static_cast<volatile ParameterEntry *>(
          parameter_entries())[maximum_replay_parameter]
          .descriptor;
  set_setup_parameter(setup, maximum_replay_parameter, descriptor->maximum);
  return initialize_double();
}

// Main 00558770 / Server 00558280.
#if defined(NR2003_SERVER_FOREGROUND)
Byte *__fastcall finish_session_setup_calibration_00558280(Byte *setup) {
#else
Byte *__fastcall finish_session_setup_calibration_00558770(Byte *setup) {
#endif
  return finish_setup_calibration_00424860(setup);
}

#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __fastcall
unpack_track_settings_words_00558340(Byte *settings, void *, int direction,
                                     unsigned long version, void *data,
                                     std::uint32_t) {
  return transfer_track_settings_words(settings, direction, version, data);
}
std::uint32_t __fastcall normalize_track_settings_005588b0(Byte *settings) {
  return normalize_track_setting_words(settings);
}

// Server 005585B0..00558695.
std::uint32_t __thiscall TrackSettings::load_005585b0(const char *name) {
  return read_track_settings(reinterpret_cast<Byte *>(this), name);
}
#else
std::int32_t __fastcall
unpack_track_settings_words_00558830(Byte *settings, void *, int direction,
                                     unsigned long version, void *data,
                                     std::uint32_t) {
  return transfer_track_settings_words(settings, direction, version, data);
}
std::uint32_t __fastcall normalize_track_settings_00558da0(Byte *settings) {
  return normalize_track_setting_words(settings);
}

// Main 00558AA0..00558B85.
std::uint32_t __fastcall load_track_setup_00558aa0(Byte *settings, void *,
                                                   const char *name) {
  return read_track_settings(settings, name);
}
#endif

// Main 005591F0 / Server 00558D00: read Qualify/Race/Default preset names
// from <home>\players\<player>\setups\<track>\<settings + 0x2ec>.
#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __fastcall read_replay_preset_names_00558d00(
    Byte *setup, void *, const char *player, const char *track,
    char *qualify_out, char *race_out, char *default_out) {
#else
std::uint32_t __fastcall read_replay_preset_names_005591f0(
    Byte *setup, void *, const char *player, const char *track,
    char *qualify_out, char *race_out, char *default_out) {
#endif
  char list[3][257]{};
  if (!read_replay_preset_list(setup, player, track, list))
    return 0;
  if (qualify_out)
    copy_request_text(qualify_out, list[0]);
  if (race_out)
    copy_request_text(race_out, list[1]);
  if (default_out)
    copy_request_text(default_out, list[2]);
  return 1;
}

// Main 005592B0 / Server 00558DC0: save Qualify/Race/Default preset names
// to <home>\players\<player>\setups\<track>\<settings + 0x2ec>.
#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __fastcall save_replay_preset_names_00558dc0(
    Byte *setup, void *, const char *player, const char *track,
    const char *qualify_name, const char *race_name, const char *default_name) {
#else
std::uint32_t __fastcall save_replay_preset_names_005592b0(
    Byte *setup, void *, const char *player, const char *track,
    const char *qualify_name, const char *race_name, const char *default_name) {
#endif
  char list[3][257]{};
  (void)read_replay_preset_list(setup, player, track, list);
  auto copy_slot = [](char (&dst)[257], const char *src) {
    std::size_t i = 0;
    for (; i + 1u < sizeof(dst) && src[i] != '\0'; ++i)
      dst[i] = src[i];
    dst[i] = '\0';
  };
  if (qualify_name)
    copy_slot(list[0], qualify_name);
  if (race_name)
    copy_slot(list[1], race_name);
  if (default_name)
    copy_slot(list[2], default_name);
  return write_replay_preset_list(setup, player, track, list) ? 1u : 0u;
}

// Main 00559470 / Server 00558F80.
#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __fastcall load_replay_preset_setups_00558f80(Byte *setup, void *,
                                                            const char *player,
                                                            void *track) {
#else
std::uint32_t __fastcall load_replay_preset_setups_00559470(Byte *setup, void *,
                                                            const char *player,
                                                            void *track) {
#endif
  return load_replay_presets(setup, player, static_cast<const char *>(track));
}

// Main 00558E70 / Server 00558980.
#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __fastcall encode_replay_setup_00558980(Byte *settings, void *,
                                                      Word capacity, Byte *data,
                                                      Word *size) {
#else
std::uint32_t __fastcall encode_replay_setup_00558e70(Byte *settings, void *,
                                                      Word capacity, Byte *data,
                                                      Word *size) {
#endif
  constexpr Word header_size = 6, version = 14;
  auto *const payload = data + header_size;
  const auto used = unpack_track_settings(settings, nullptr, 1, version,
                                          payload, capacity - header_size);
  replay_field<Word>(size) = static_cast<Word>(used);
  if (used <= 0)
    return 0;

  const auto checksum =
      network::crc16_005f7610(payload, static_cast<Word>(used), 0xffffu);
  replay_field<std::uint16_t>(data) = checksum;
  replay_field<Word>(data, 2) = version;
  replay_field<Word>(size) = replay_field<Word>(size) + header_size;
  return 1;
}

// Main 00558ED0 / Server 005589E0.
#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __fastcall decode_replay_setup_005589e0(Byte *settings, void *,
                                                      Word size,
                                                      const Byte *data,
                                                      Word *status) {
#else
std::uint32_t __fastcall decode_replay_setup_00558ed0(Byte *settings, void *,
                                                      Word size,
                                                      const Byte *data,
                                                      Word *status) {
#endif
  constexpr Word header_size = 6, latest_version = 14;
  const auto *const payload = data + header_size;
  const auto payload_size = size - header_size;
  replay_field<std::uint16_t>(settings, 0x4ed) =
      replay_field<std::uint16_t>(data);
  const auto checksum = network::crc16_005f7610(payload, payload_size, 0xffffu);
  replay_field<std::uint16_t>(settings, 0x4ef) = checksum;
  const auto version = replay_field<Word>(data, 2);
  auto &result = replay_field<Word>(status);
  if (as_integer(version) > as_integer(latest_version)) {
    result = 0x853;
    return 0;
  }
  if (size <= header_size ||
      replay_field<std::uint16_t>(settings, 0x4ed) != checksum) {
    result = 0x854;
    return 0;
  }
  const auto used = unpack_track_settings(
      settings, nullptr, 0, version, const_cast<Byte *>(payload), payload_size);
  if (static_cast<Word>(used) != payload_size ||
      !normalize_track_settings(settings)) {
    result = 0x855;
    return 0;
  }
  initialize_double();
  apply_setup_calibration_00425ad0(settings);
  result = 0;
  return 1;
}

#if defined(NR2003_SERVER_FOREGROUND)
void *__fastcall construct_vehicle_setup_005577c0(void *setup) {
#else
void *__fastcall construct_vehicle_setup_00557cb0(void *setup) {
#endif
  auto *const bytes = static_cast<std::uint8_t *>(setup);
  std::memset(bytes + 0xef1, 0, 12);
  std::memset(bytes + 0x6f1, 0, 0x800);
  std::memset(bytes + 0x4f1, 0, 0x100);
  std::memset(bytes + 0x5f1, 0, 0x100);
  auto &ready =
      *static_cast<volatile std::uint8_t *>(state + (ready_address - base));
  auto *const entries = parameter_entries();
  if (!ready) {
    initialize_parameter_entries_004233f0(entries);
    ready = 1;
  }
  reset_setup_words(setup, entries);
  return setup;
}
#if defined(NR2003_SERVER_FOREGROUND)
// Server CRT slot 3027, 0071CF4C.
void __cdecl cpp_initializer_0059d4b0() {
  construct_vehicle_setup_005577c0(state + (0x00dabf89 - base));
  construct_vehicle_setup_005577c0(state + (0x00dace86 - base));
}
#else
// Main CRT slot 3027, 0071DF4C.
void __cdecl cpp_initializer_0059d9a0() {
  construct_vehicle_setup_00557cb0(state + (0x00dacf19 - base));
  construct_vehicle_setup_00557cb0(state + (0x00dade16 - base));
}
#endif

} // namespace nr2003::{core, server}
