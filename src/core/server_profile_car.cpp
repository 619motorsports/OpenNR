#include "../platform/msvc_alias.h"
#include "../graphics/renderer_texture_callers.h"
#include "../graphics/server_startup_image.h"
#include "../network/comm_frame.h"
#include "../runtime/rts.h"
#include "car_resources.h"
#include "season_profile_fields.h"
#include "task_thread.h"

#include <cstring>

extern "C" void __fastcall
server_season_initialize_005cf7d6(nr2003::core::SeriesProfileValue *, void *,
                                  std::int32_t, const char *, const char *,
                                  const char *, std::int32_t, std::int32_t);
extern "C" void __fastcall
server_season_uninitialize_005cf7d0(nr2003::core::SeriesProfileValue *, void *);
extern "C" std::int32_t __cdecl
car_profile_load_from_memory_005cf9d4(std::int32_t, const char *);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_car_profile_load_from_memory_005cf9d4=?LoadFromMemory@ProfileManager@@SA?AW4success@@HQBD@Z")

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);

namespace {

using core::BoundedStringProfile;
using core::ProfileCar;
using core::ReferenceResource;
using core::SeriesProfileValue;

constexpr unsigned long carf = 0x43415246;
constexpr unsigned long ctyp = 0x43545950;
constexpr unsigned long cini = 0x43494e49;
constexpr unsigned long cbio = 0x4342494f;
constexpr unsigned long phot = 0x50484f54;
constexpr unsigned long ctex = 0x43544558;
constexpr unsigned long crew = 0x43524557;
constexpr std::int32_t profile_file = 0xc8;
constexpr std::int32_t no_save = 2;

// These are the original CRT profile objects; their startup slots own their
// vtables.
template <class T, std::uint32_t Address> T &car_state() {
  NR_ASSERT_LAYOUT_32((Address >= 0x760000 && Address - 0x760000 + sizeof(T) <=
                                           sizeof(server_zero_state_00760000)), "");
  return *reinterpret_cast<T *>(server_zero_state_00760000 +
                                (Address - 0x760000));
}

std::uint32_t &pending_chunks() { return car_state<std::uint32_t, 0xb6e454>(); }
std::uint32_t &metadata_make() { return car_state<std::uint32_t, 0xb6da38>(); }
std::int32_t &metadata_class() { return car_state<std::int32_t, 0xb6e4c0>(); }
char (&metadata_number())[8] { return car_state<char[8], 0xb6da6c>(); }

#pragma pack(push, 1)
// Integer and float profile descriptors store the same four-byte cells at
// +22/+26/+2a.
struct ScalarProfile {
  SeriesProfileValue value;
  void *destination;
  std::uint32_t saved;
  std::uint32_t current;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ScalarProfile) == 0x2e &&
              offsetof(ScalarProfile, saved) == 0x26), "");

constexpr const char *stats_sections[] = {"CurrentYearStats", "CareerStats"};
constexpr const char *stats_keys[] = {
    "NumChampionships", "NumStarts", "NumWins",  "NumTop5",
    "NumTop10",         "NumDNF",    "Winnings",
};
constexpr const char *ai_keys[] = {
    "aiParamDriverAggression",   "aiParamDriverConsistency",
    "aiParamDriverFinishing",    "aiParamDriverQualifying",
    "aiParamDriverRoadCourse",   "aiParamDriverShortTrack",
    "aiParamDriverSpeedway",     "aiParamDriverSuperspeedway",
    "aiParamVehicleAero",        "aiParamVehicleEngine",
    "aiParamVehicleChassis",     "aiParamVehicleReliability",
    "aiParamPitcrewConsistency", "aiParamPitcrewSpeed",
    "aiParamPitcrewStrategy",
};

void register_field(SeriesProfileValue &value, const char *section,
                    const char *key) {
  server_season_initialize_005cf7d6(&value, nullptr, profile_file, section, key,
                                    nullptr, no_save, no_save);
}

template <std::size_t Width, std::uint32_t Address>
void register_driver_string(const char *key, char *destination) {
  auto &field = car_state<BoundedStringProfile<Width>, Address>();
  register_field(field.value, "Driver", key);
  field.destination = destination;
  core::copy_n_006c4b00(field.default_value, destination, Width);
  core::copy_n_006c4b00(field.current_value, field.default_value, Width);
}

void register_scalar(ScalarProfile &field, const char *section, const char *key,
                     void *destination) {
  register_field(field.value, section, key);
  std::uint32_t seed;
  std::memcpy(&seed, destination, sizeof(seed));
  field.destination = destination;
  field.saved = seed;
  field.current = seed;
}

// Server 004FEAF0. Registration order matches the native RTS profile list
// operations.
void register_metadata(ProfileCar &car) {
  auto *bytes = reinterpret_cast<char *>(&car);
  register_driver_string<16, 0xb6de98>("first_name", bytes + 0x29);
  register_driver_string<20, 0xb6de48>("last_name", bytes + 0x39);
  register_driver_string<36, 0xb6db18>("team_name", bytes + 0x4d);
  register_driver_string<32, 0xb6e458>("sponsor", bytes + 0x71);
  register_driver_string<32, 0xb6d9d0>("home_town", bytes + 0x91);
  register_driver_string<32, 0xb6da78>("birth_date", bytes + 0xb1);
  register_scalar(car_state<ScalarProfile, 0xb6da3c>(), "Driver", "car_make",
                  &metadata_make());
  register_scalar(car_state<ScalarProfile, 0xb6e19c>(), "Driver", "car_class",
                  &metadata_class());
  register_driver_string<8, 0xb6dae0>("car_number", metadata_number());

  auto &stats = car_state<ScalarProfile[2][7], 0xb6e1d0>();
  auto *destination = car.data_e1;
  for (std::size_t group = 0; group < 2; ++group) {
    for (std::size_t i = 0; i < 7; ++i, destination += 4) {
      register_scalar(stats[group][i], stats_sections[group], stats_keys[i],
                      destination);
    }
  }
  auto &means = car_state<ScalarProfile[15], 0xb6dee8>();
  for (std::size_t i = 0; i < 15; ++i) {
    register_scalar(means[i], "AIParamMean", ai_keys[i],
                    bytes + offsetof(ProfileCar, scale_11d) + i * 4);
  }
  auto &deviations = car_state<ScalarProfile[15], 0xb6db90>();
  for (std::size_t i = 0; i < 15; ++i) {
    register_scalar(deviations[i], "AIParamDeviation", ai_keys[i],
                    bytes + offsetof(ProfileCar, data_159) + i * 4);
  }
}

// Server 004FEE70. Uninitializing does not destroy the static descriptors.
void unregister_metadata() {
  constexpr std::uint32_t driver_records[] = {
      0xb6de98, 0xb6de48, 0xb6db18, 0xb6e458, 0xb6d9d0,
      0xb6da78, 0xb6da3c, 0xb6e19c, 0xb6dae0,
  };
  for (auto record : driver_records) {
    auto *base = reinterpret_cast<SeriesProfileValue *>(
        server_zero_state_00760000 + (record - 0x760000));
    server_season_uninitialize_005cf7d0(base, nullptr);
  }
  for (auto &field : car_state<ScalarProfile[14], 0xb6e1d0>()) {
    server_season_uninitialize_005cf7d0(&field.value, nullptr);
  }
  for (auto &field : car_state<ScalarProfile[15], 0xb6dee8>()) {
    server_season_uninitialize_005cf7d0(&field.value, nullptr);
  }
  for (auto &field : car_state<ScalarProfile[15], 0xb6db90>()) {
    server_season_uninitialize_005cf7d0(&field.value, nullptr);
  }
}

void apply_car_number(ProfileCar &car) {
  const auto is_digit = [](char c) { return c >= '0' && c <= '9'; };
  const char *cursor = metadata_number();
  while (*cursor && !is_digit(*cursor))
    ++cursor;
  auto *first = cursor;
  std::uint32_t number = 0;
  while (is_digit(*cursor)) {
    number = number * 10u + static_cast<unsigned>(*cursor++ - '0');
  }
  const auto count = cursor - first;
  std::memset(car.text_d9, 0, sizeof(car.text_d9));
  if (*cursor || count < 1 || count > 3) {
    car.value_dd = -1;
    return;
  }
  const auto padded_width =
      (count == 2 && number <= 9) || (count == 3 && number <= 99) ? count : 0;
  constexpr const char *formats[] = {"%3d", "  %01d", " %02d", "%03d"};
  car.value_dd = static_cast<std::int32_t>(number + 1000u * padded_width);
  format_006c4a91(car.text_d9, formats[padded_width], static_cast<int>(number));
}

// Server 004FEFA0. 005F7120 and the entire CRC table are the relocated Main
// pair.
bool load_car_metadata(::PapyFile *file, unsigned long size, ProfileCar &car) {
  car.reset_metadata_004fea10();
  if (!size)
    return true;

  register_metadata(car);
  const unsigned long bytes = size + 1;
  void *allocation;
  if (::_memAlloc(&allocation, bytes) == 0 || !allocation) {
    unregister_metadata();
    return false;
  }
  auto *text = static_cast<char *>(allocation);
  bool loaded = false;
  if (::_fileReadExact(file, text, size) != 0) {
    text[size] = '\0';
    car.value_119 = network::crc16_005f7610(
        reinterpret_cast<const std::uint8_t *>(text), bytes, 0xffff);
    if (car_profile_load_from_memory_005cf9d4(profile_file, text) != 0) {
      car.value_d1 = metadata_make();
      car.class_d5 = metadata_class();
      apply_car_number(car);
      loaded = true;
    }
  }
  ::_memFree(text);
  unregister_metadata();
  if (loaded)
    car.loaded_mask |= 2u;
  return loaded;
}

struct ChunkHeader {
  unsigned long id;
  unsigned long version;
  long size;

  bool read(::PapyFile *file, unsigned long expected) {
    return ::piffReadChunkHeader(&id, &version, &size, file) != 0 &&
           id == expected;
  }
};

int complete_chunk(ProfileCar &car, std::uint32_t bit) {
  car.loaded_mask |= bit;
  pending_chunks() &= ~bit;
  return 1;
}

// Server 004FF170. Identifier zero is the RTS wildcard, not a chunk tag.
int __cdecl skip_chunk(void *, unsigned long, unsigned long, long,
                       ::PapyFile *file) {
  ChunkHeader header;
  if (::piffReadChunkHeader(&header.id, &header.version, &header.size, file) ==
      0)
    return 0;
  return ::fileSeekFromCurrent(file, header.size);
}

// Server 004FF1B0. The top bit is an availability flag, not part of the
// category.
int __cdecl parse_type(void *context, unsigned long, unsigned long, long,
                       ::PapyFile *file) {
  ChunkHeader header;
  std::uint32_t type;
  if (!header.read(file, ctyp) || header.size != 4 ||
      ::_fileReadExact(file, &type, 4) == 0)
    return 0;
  const auto category = type & 0x7fffffffu;
  if (category >= 3)
    return 0;
  auto &car = *static_cast<ProfileCar *>(context);
  car.category = static_cast<std::int32_t>(category);
  car.available = category != 0 || car_state<std::uint8_t, 0xb6e4cd>() != 0 ||
                  (type >> 31) != 0;
  return complete_chunk(car, 1);
}

// Server 004FF250.
int __cdecl parse_ini(void *context, unsigned long, unsigned long, long,
                      ::PapyFile *file) {
  auto &car = *static_cast<ProfileCar *>(context);
  car.clear_004fdf30(2);
  ChunkHeader header;
  if (!header.read(file, cini) ||
      !load_car_metadata(file, static_cast<unsigned long>(header.size), car))
    return 0;
  return complete_chunk(car, 2);
}

// Server 004FF2C0.
int __cdecl parse_bio(void *context, unsigned long, unsigned long, long,
                      ::PapyFile *file) {
  auto &car = *static_cast<ProfileCar *>(context);
  car.clear_004fdf30(4);
  ChunkHeader header;
  if (!header.read(file, cbio))
    return 0;
  const auto bytes = static_cast<unsigned long>(header.size);
  void *allocation;
  car.allocation_199 =
      ::_memAlloc(&allocation, bytes) != 0 ? allocation : nullptr;
  if (!car.allocation_199)
    return 0;
  if (::_fileReadExact(file, car.allocation_199, bytes) == 0) {
    ::_memFree(car.allocation_199);
    car.allocation_199 = nullptr;
    return 0;
  }
  return complete_chunk(car, 4);
}

// Server 004FF380.
int __cdecl parse_photo(void *context, unsigned long, unsigned long, long,
                        ::PapyFile *file) {
  auto &car = *static_cast<ProfileCar *>(context);
  car.clear_004fdf30(8);
  ChunkHeader header;
  if (!header.read(file, phot))
    return 0;
  StartupImage *image;
  if (load_startup_image_file_005d35e0(file, &image) == 0)
    return 0;
  car.resource_19d = reinterpret_cast<ReferenceResource *>(image);
  return complete_chunk(car, 8);
}

// Server 004FF400 and 004FF490; only CREW uses the appearance byte.
template <bool Crew>
int __cdecl parse_texture(void *context, unsigned long, unsigned long, long,
                          ::PapyFile *file) {
  constexpr std::uint8_t bit = Crew ? 0x20 : 0x10;
  auto &car = *static_cast<ProfileCar *>(context);
  car.clear_004fdf30(bit);
  ChunkHeader header;
  if (!header.read(file, Crew ? crew : ctex))
    return 0;
  void *image;
  if (load_texture_file_005d36c0(file, &image, car.byte_1a9, 1,
                                 Crew ? car.byte_1aa : 1u) == 0)
    return 0;
  if constexpr (Crew) {
    // 005D4A90 (Main 005D4F80) writes the float at image+35.
    if (!car.byte_1aa) {
      constexpr float zero = 0.0f;
      std::memcpy(static_cast<std::uint8_t *>(image) + 0x35, &zero,
                  sizeof(zero));
    }
    car.resource_1a5 = static_cast<ReferenceResource *>(image);
  } else {
    car.resource_1a1 = static_cast<ReferenceResource *>(image);
  }
  return complete_chunk(car, bit);
}

// Server 00747A68, Main 00748A00: bit, tag, and callback, in dispatch order.
struct CarChunk {
  std::uint32_t bit;
  piffParseList entry;
};
constexpr CarChunk chunks[] = {
    {1, {ctyp, parse_type}},
    {2, {cini, parse_ini}},
    {4, {cbio, parse_bio}},
    {8, {phot, parse_photo}},
    {0x10, {ctex, parse_texture<false>}},
    {0x20, {crew, parse_texture<true>}},
};
constexpr int chunk_count =
    static_cast<int>(sizeof(chunks) / sizeof(chunks[0]));

} // namespace

// Server 004FDE40, corresponding to Main 004FE330.
std::int32_t __fastcall parse_profile_car_004fde40(ProfileCar *car, void *,
                                                   ::PapyFile *file,
                                                   std::uint32_t mask,
                                                   std::int32_t option,
                                                   std::int32_t appearance) {
  if ((mask & 0x3fu & ~car->loaded_mask) == 0)
    return 1;
  ChunkHeader header;
  if (::piffPeekChunkHeader(&header.id, &header.version, &header.size, file) ==
          0 ||
      header.id != carf || header.version != 0)
    return 0;

  pending_chunks() = mask & ~car->loaded_mask;
  piffParseList list[chunk_count];
  for (int i = 0; i < chunk_count; ++i) {
    list[i] = (mask & chunks[i].bit) != 0 ? chunks[i].entry
                                          : piffParseList{0, skip_chunk};
  }
  car->byte_1a9 = static_cast<std::uint8_t>(option);
  car->byte_1aa = static_cast<std::uint8_t>(appearance);
  return ::piffParseContainer(car, list, chunk_count, file) != 0 &&
         pending_chunks() == 0;
}

__declspec(noinline) std::int32_t __fastcall
load_profile_car_004fdd90(core::ProfileCar *car, void *, const char *name,
                          std::uint32_t mask, std::int32_t option,
                          std::int32_t appearance) {
  if (((mask & 0x3f) | car->loaded_mask) == car->loaded_mask)
    return 1;
  PapyFile *file;
  if (std::strlen(name) >= 0x20 || !::libfileOpenRead(&file, name))
    return 0;
  const auto result = parse_profile_car_004fde40(
      car, nullptr, file, ~car->loaded_mask & mask, option, appearance);
  if (result && name != car->filename) {
    char *destination = car->filename;
    char byte;
    do {
      byte = *name++;
      *destination++ = byte;
    } while (byte != '\0');
  }
  ::fileClose(file);
  return result != 0;
}

} // namespace nr2003::server

namespace nr2003::core {
namespace {
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, scale_11d) == 0x11d &&
              sizeof(ProfileCar::scale_11d) == 15 * 4), "");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, data_159) == 0x159 &&
              sizeof(ProfileCar::data_159) == 15 * 4), "");

const float ai_mean_default = 1.0f;      // Server 006E87D8
const float ai_deviation_default = 0.0f; // Server 006E9454
} // namespace

// Server 004FE6F0.
float __thiscall ProfileCar::profile_car_ai_mean_004fe6f0(
    std::int32_t index) const {
  if (index < 0 || index >= 15)
    return ai_mean_default;
  float value;
  std::memcpy(&value, reinterpret_cast<const std::uint8_t *>(this) + 0x11du +
                          static_cast<std::size_t>(index) * 4u,
              sizeof(value));
  return value;
}

// Server 004FE740.
float __thiscall ProfileCar::profile_car_ai_deviation_004fe740(
    std::int32_t index) const {
  if (index < 0 || index >= 15)
    return ai_deviation_default;
  float value;
  std::memcpy(&value, reinterpret_cast<const std::uint8_t *>(this) + 0x159u +
                          static_cast<std::size_t>(index) * 4u,
              sizeof(value));
  return value;
}

} // namespace nr2003::core
