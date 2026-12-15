#include "../platform/msvc_alias.h"
#include "car_resources.h"

#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "../runtime/rts_startup.h"
#include "task_thread.h"
#else
#include "../graphics/main_image.h"
#include "../graphics/renderer_texture_callers.h"
#include "../network/comm_frame.h"
#include "../physics/coefficient_loader.h"
#include "../runtime/rts.h"
#include "season_profile_fields.h"
#include "task_thread.h"

extern "C" std::int32_t __cdecl
car_profile_load_from_memory_005cfec4(std::int32_t, const char *);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_car_profile_load_from_memory_005cfec4=?LoadFromMemory@ProfileManager@@SA?AW4success@@HQBD@Z")
#endif

namespace nr2003 {
#if defined(NR2003_SERVER_FOREGROUND)
namespace server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {

bool release_resource(core::ReferenceResource *resource) {
  const auto remaining = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(resource->references) - 1u);
  resource->references = remaining;
  if (remaining > 0)
    return false;

  // Slot zero returns this in EAX and pops the four-byte flags argument.
  // The stock photo and texture tables point to 004E88F0 and 005D4E70.
  using DeletingDestructor = core::ReferenceResource *(
      __thiscall *)(core::ReferenceResource *, std::uint32_t);
  reinterpret_cast<DeletingDestructor>(resource->table[0])(resource, 1);
  return true;
}

template <std::uint32_t Address, class T> T &zero_cell() {
  NR_ASSERT_LAYOUT_32((Address >= 0x00760000 &&
                Address - 0x00760000 + sizeof(T) <=
                    sizeof(server_zero_state_00760000)), "");
  return *reinterpret_cast<T *>(server_zero_state_00760000 +
                                (Address - 0x00760000));
}

} // namespace

// Server 005D3970..005D398A and 005D39A0..005D39BA have identical code.
__declspec(noinline) bool __cdecl
release_resource_005d3970(core::ReferenceResource *resource) {
  return release_resource(resource);
}

__declspec(noinline) bool __cdecl
release_resource_005d39a0(core::ReferenceResource *resource) {
  return release_resource(resource);
}
} // namespace server
#endif

namespace core {
namespace {

// Main 004FE420..004FE4FD and Server 004FDF30..004FE00D differ only in callees.
template <auto ResetMetadata, auto ReleasePhoto, auto ReleaseTexture,
          class Free>
void clear_car_resources(ProfileCar &car, std::uint8_t mask, Free free_memory) {
  if ((mask & 1) != 0) {
    car.category = 0;
    car.available = 0;
    car.loaded_mask &= ~1u;
  }
  if ((mask & 2) != 0) {
    (car.*ResetMetadata)();
    car.loaded_mask &= ~2u;
  }
  if ((mask & 4) != 0) {
    if (void *allocation = car.allocation_199) {
      free_memory(allocation);
    }
    car.allocation_199 = nullptr;
    car.loaded_mask &= ~4u;
  }
  if ((mask & 8) != 0) {
    if (ReferenceResource *resource = car.resource_19d) {
      ReleasePhoto(resource);
      car.resource_19d = nullptr;
    }
    car.loaded_mask &= ~8u;
  }
  if ((mask & 0x10) != 0) {
    if (ReferenceResource *resource = car.resource_1a1) {
      ReleaseTexture(resource);
      car.resource_1a1 = nullptr;
    }
    car.loaded_mask &= ~0x10u;
  }
  if ((mask & 0x20) != 0) {
    if (ReferenceResource *resource = car.resource_1a5) {
      ReleaseTexture(resource);
      car.resource_1a5 = nullptr;
    }
    car.loaded_mask &= ~0x20u;
  }
}

// Main 004FEF00..004FEFD8 and Server 004FEA10..004FEAE8 use separate metadata
// cells.
template <class CopyText>
void reset_car_metadata(ProfileCar &car, std::uint32_t &metadata_value,
                        std::uint32_t &metadata_class, char (&metadata_text)[8],
                        CopyText copy_text) {
  std::memset(car.data_29, 0, sizeof(car.data_29));
  car.value_d1 = 0;
  car.class_d5 = 0;
  std::memset(car.text_d9, 0, sizeof(car.text_d9));
  car.value_dd = -1;
  metadata_value = car.value_d1;
  metadata_class = static_cast<std::uint32_t>(car.class_d5);
  std::memset(metadata_text, 0, sizeof(metadata_text));
  copy_text(metadata_text, car.text_d9, 7);
  std::memset(car.data_e1, 0, sizeof(car.data_e1));
  for (std::size_t index = 0; index < 15; ++index) {
    car.scale_11d[index] = 1.0f;
    car.data_159[index] = 0;
  }
}

} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
void __thiscall ProfileCar::clear_004fdf30(std::uint8_t mask) {
  clear_car_resources<&ProfileCar::reset_metadata_004fea10,
                      server::release_resource_005d39a0,
                      server::release_resource_005d3970>(
      *this, mask, [](void *memory) { ::_memFree(memory); });
}

__declspec(noinline) void __thiscall ProfileCar::reset_metadata_004fea10() {
  // 006C4610 has the same bytes as Main 006C4B00.
  reset_car_metadata(
      *this, server::zero_cell<0x00b6da38, std::uint32_t>(),
      server::zero_cell<0x00b6e4c0, std::uint32_t>(),
      server::zero_cell<0x00b6da6c, char[8]>(),
      [](char *destination, const char *source, std::size_t count) {
        copy_n_006c4b00(destination, source, count);
      });
}
#else
extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {

// Main CRT rows 2016–2027 construct the descriptors in this image region.
template <class T, std::uint32_t Address> T &main_car_state() {
  constexpr auto base = 0x00761000u;
  NR_ASSERT_LAYOUT_32((Address >= base &&
                Address - base + sizeof(T) <= sizeof(main_zero_state_00761000)), "");
  return *reinterpret_cast<T *>(main_zero_state_00761000 + (Address - base));
}

constexpr std::int32_t car_profile_file = 0xc8;
constexpr std::int32_t no_save = 2;

constexpr unsigned long carf = 0x43415246;
constexpr unsigned long ctyp = 0x43545950;
constexpr unsigned long cini = 0x43494e49;
constexpr unsigned long cbio = 0x4342494f;
constexpr unsigned long phot = 0x50484f54;
constexpr unsigned long ctex = 0x43544558;
constexpr unsigned long crew = 0x43524557;

volatile std::uint32_t &pending_chunks() {
  return main_car_state<volatile std::uint32_t, 0x00b6f3e4>();
}

constexpr std::uint32_t first_name_record = 0x00b6ee28;
constexpr std::uint32_t last_name_record = 0x00b6edd8;
constexpr std::uint32_t team_record = 0x00b6eaa8;
constexpr std::uint32_t sponsor_record = 0x00b6f3e8;
constexpr std::uint32_t home_record = 0x00b6e960;
constexpr std::uint32_t birth_record = 0x00b6ea08;
constexpr std::uint32_t make_record = 0x00b6e9cc;
constexpr std::uint32_t class_record = 0x00b6f12c;
constexpr std::uint32_t number_record = 0x00b6ea70;
constexpr std::uint32_t driver_records[] = {
    first_name_record, last_name_record, team_record,
    sponsor_record,    home_record,      birth_record,
    make_record,       class_record,     number_record,
};
using FloatProfile = nr::physics::PhysicsFloatProfile;
using StatsBank = SeriesIntegerProfile[2][7];
using AiBank = FloatProfile[15];
constexpr std::uint32_t stats_records = 0x00b6f160;
constexpr std::uint32_t mean_records = 0x00b6ee78;
constexpr std::uint32_t deviation_records = 0x00b6eb20;
NR_ASSERT_LAYOUT_32((stats_records + sizeof(StatsBank) == 0x00b6f3e4), "");
NR_ASSERT_LAYOUT_32((mean_records + sizeof(AiBank) == 0x00b6f12a), "");
NR_ASSERT_LAYOUT_32((deviation_records + sizeof(AiBank) == 0x00b6edd2), "");
NR_ASSERT_LAYOUT_32((sizeof(BoundedStringProfile<8>) == 0x36 &&
              sizeof(BoundedStringProfile<16>) == 0x46 &&
              sizeof(BoundedStringProfile<20>) == 0x4e &&
              sizeof(BoundedStringProfile<32>) == 0x66 &&
              sizeof(BoundedStringProfile<36>) == 0x6e), "");
NR_ASSERT_LAYOUT_32((offsetof(BoundedStringProfile<8>, destination) == 0x22 &&
              offsetof(BoundedStringProfile<8>, default_value) == 0x26 &&
              offsetof(BoundedStringProfile<8>, current_value) == 0x2e), "");

// Main 006F3ED0 / 006F3ED8 and 006F3E94.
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

void register_car_field(SeriesProfileValue &field, const char *section,
                        const char *key) {
  field.initialize_005cfcc6(car_profile_file, section, key, nullptr, no_save,
                            no_save);
}

template <std::size_t Width, std::uint32_t Address>
void register_car_string(const char *key, char *destination) {
  auto &field = main_car_state<BoundedStringProfile<Width>, Address>();
  register_car_field(field.value, "Driver", key);
  field.destination = destination;
  copy_n_006c4b00(field.default_value, destination, Width);
  copy_n_006c4b00(field.current_value, field.default_value, Width);
}

template <class Scalar> void seed_car_scalar(Scalar &field, void *destination) {
  std::uint32_t bits;
  std::memcpy(&bits, destination, sizeof(bits));
  field.destination = static_cast<decltype(field.default_value) *>(destination);
  std::memcpy(&field.default_value, &bits, sizeof(bits));
  std::memcpy(&field.current_value, &bits, sizeof(bits));
}

void register_car_ai(AiBank &fields, const char *section,
                     std::uint8_t *destination) {
  for (std::size_t i = 0; i < 15; ++i) {
    register_car_field(fields[i].base, section, ai_keys[i]);
    seed_car_scalar(fields[i], destination + i * 4);
  }
}

// Main 004FEFE0. RTS registration precedes seeding each existing descriptor.
void register_metadata_004fefe0(ProfileCar &car) {
  auto *bytes = reinterpret_cast<char *>(&car);
  register_car_string<16, first_name_record>("first_name", bytes + 0x29);
  register_car_string<20, last_name_record>("last_name", bytes + 0x39);
  register_car_string<36, team_record>("team_name", bytes + 0x4d);
  register_car_string<32, sponsor_record>("sponsor", bytes + 0x71);
  register_car_string<32, home_record>("home_town", bytes + 0x91);
  register_car_string<32, birth_record>("birth_date", bytes + 0xb1);
  auto &make = main_car_state<SeriesIntegerProfile, make_record>();
  register_car_field(make.value, "Driver", "car_make");
  seed_car_scalar(make, &metadata_value_00b6e9c8);
  auto &cls = main_car_state<SeriesIntegerProfile, class_record>();
  register_car_field(cls.value, "Driver", "car_class");
  seed_car_scalar(cls, &metadata_class_00b6f450);
  register_car_string<8, number_record>("car_number", metadata_text_00b6e9fc);

  auto &stats = main_car_state<StatsBank, stats_records>();
  auto *destination = car.data_e1;
  for (std::size_t group = 0; group < 2; ++group) {
    for (std::size_t i = 0; i < 7; ++i, destination += 4) {
      register_car_field(stats[group][i].value, stats_sections[group],
                         stats_keys[i]);
      seed_car_scalar(stats[group][i], destination);
    }
  }
  auto *raw = reinterpret_cast<std::uint8_t *>(&car);
  register_car_ai(main_car_state<AiBank, mean_records>(), "AIParamMean",
                  raw + offsetof(ProfileCar, scale_11d));
  register_car_ai(main_car_state<AiBank, deviation_records>(),
                  "AIParamDeviation", raw + offsetof(ProfileCar, data_159));
}

// Main 004FF360. The same order is used for unregistration, not destruction.
void unregister_metadata_004ff360() {
  for (auto record : driver_records) {
    auto *field = reinterpret_cast<SeriesProfileValue *>(
        main_zero_state_00761000 + (record - 0x00761000));
    field->uninitialize_005cfcc0();
  }
  for (auto &group : main_car_state<StatsBank, stats_records>()) {
    for (auto &field : group)
      field.value.uninitialize_005cfcc0();
  }
  for (auto &field : main_car_state<AiBank, mean_records>())
    field.base.uninitialize_005cfcc0();
  for (auto &field : main_car_state<AiBank, deviation_records>())
    field.base.uninitialize_005cfcc0();
}

// Main 004FF54E..004FF60F.
void apply_car_number(ProfileCar &car) {
  const auto is_digit = [](char c) { return c >= '0' && c <= '9'; };
  const char *cursor = metadata_text_00b6e9fc;
  while (*cursor && !is_digit(*cursor))
    ++cursor;
  const auto *first = cursor;
  std::uint32_t number = 0;
  while (is_digit(*cursor))
    number = number * 10u + static_cast<unsigned>(*cursor++ - '0');
  const auto count = cursor - first;
  if (*cursor || count < 1 || count > 3) {
    car.value_dd = -1;
    std::memset(car.text_d9, 0, sizeof(car.text_d9));
    return;
  }
  const auto width =
      ((count == 2 && number <= 9) || (count == 3 && number <= 99)) ? count : 0;
  constexpr const char *formats[] = {"%3d", "  %01d", " %02d", "%03d"};
  car.value_dd = static_cast<std::int32_t>(number + 1000u * width);
  std::memset(car.text_d9, 0, sizeof(car.text_d9));
  format_006c4f81(car.text_d9, formats[width], static_cast<int>(number));
}

// Main 004FF490. Only the nonempty success path marks CINI here, after cleanup.
int load_metadata_004ff490(::PapyFile *file, unsigned long size,
                           ProfileCar &car) {
  car.reset_metadata_004fef00();
  if (!size)
    return 1;
  register_metadata_004fefe0(car);
  const auto bytes = size + 1;
  void *allocation;
  if (::_memAlloc(&allocation, bytes) == 0 || !allocation) {
    unregister_metadata_004ff360();
    return 0;
  }
  auto *text = static_cast<char *>(allocation);
  bool loaded = false;
  if (::_fileReadExact(file, text, size) != 0) {
    text[size] = '\0';
    car.value_119 = network::crc16_005f7610(
        reinterpret_cast<const std::uint8_t *>(text), bytes, 0xffff);
    if (car_profile_load_from_memory_005cfec4(car_profile_file, text) != 0) {
      car.value_d1 = metadata_value_00b6e9c8;
      car.class_d5 = static_cast<std::int32_t>(metadata_class_00b6f450);
      apply_car_number(car);
      loaded = true;
    }
  }
  memory_free_005cfccc(text);
  unregister_metadata_004ff360();
  if (loaded)
    car.loaded_mask |= 2u;
  return loaded;
}

struct CarChunkHeader {
  unsigned long id, version;
  long size;

  bool read(::PapyFile *file, unsigned long expected) {
    return ::piffReadChunkHeader(&id, &version, &size, file) != 0 &&
           id == expected;
  }
};

int complete_car_chunk(ProfileCar &car, std::uint32_t bit) {
  static_cast<volatile std::uint32_t &>(car.loaded_mask) |= bit;
  pending_chunks() &= ~bit;
  return 1;
}

// Main 004FF660; identifier zero is the RTS wildcard.
int __cdecl skip_chunk_004ff660(void *, unsigned long, unsigned long, long,
                                ::PapyFile *file) {
  CarChunkHeader header;
  if (::piffReadChunkHeader(&header.id, &header.version, &header.size, file) ==
      0)
    return 0;
  return ::fileSeekFromCurrent(file, header.size);
}

// Main 004FF6A0. Doubling then shifting arithmetically sign-extends the low 31
// bits.
int __cdecl parse_ctyp_004ff6a0(void *context, unsigned long, unsigned long,
                                long, ::PapyFile *file) {
  CarChunkHeader header;
  std::uint32_t type;
  if (!header.read(file, ctyp) || header.size != 4 ||
      ::_fileReadExact(file, &type, 4) == 0)
    return 0;
  const auto category = type & 0x7fffffffu;
  if (category >= 3)
    return 0;
  auto &car = *static_cast<ProfileCar *>(context);
  static_cast<volatile std::int32_t &>(car.category) =
      static_cast<std::int32_t>(category);
  static_cast<volatile std::uint8_t &>(car.available) =
      category != 0 ||
      main_car_state<volatile std::uint8_t, 0x00b6f45d>() != 0 ||
      (type >> 31) != 0;
  return complete_car_chunk(car, 1);
}

// Main 004FF740.
int __cdecl parse_cini_004ff740(void *context, unsigned long, unsigned long,
                                long, ::PapyFile *file) {
  auto &car = *static_cast<ProfileCar *>(context);
  car.clear_004fe420(2);
  CarChunkHeader header;
  if (!header.read(file, cini) ||
      !load_metadata_004ff490(file, static_cast<unsigned long>(header.size),
                              car))
    return 0;
  return complete_car_chunk(car, 2);
}

// Main 004FF7B0.
int __cdecl parse_cbio_004ff7b0(void *context, unsigned long, unsigned long,
                                long, ::PapyFile *file) {
  auto &car = *static_cast<ProfileCar *>(context);
  car.clear_004fe420(4);
  CarChunkHeader header;
  if (!header.read(file, cbio))
    return 0;
  const auto size = static_cast<unsigned long>(header.size);
  void *allocation;
  car.allocation_199 =
      ::_memAlloc(&allocation, size) != 0 ? allocation : nullptr;
  if (!car.allocation_199)
    return 0;
  if (::_fileReadExact(file, car.allocation_199, size) == 0) {
    if (void *memory = car.allocation_199)
      memory_free_005cfccc(memory);
    car.allocation_199 = nullptr;
    return 0;
  }
  return complete_car_chunk(car, 4);
}

// Main 004FF870.
int __cdecl parse_phot_004ff870(void *context, unsigned long, unsigned long,
                                long, ::PapyFile *file) {
  auto &car = *static_cast<ProfileCar *>(context);
  car.clear_004fe420(8);
  CarChunkHeader header;
  if (!header.read(file, phot))
    return 0;
  void *image;
  if (menus::load_stp_005d3ad0(reinterpret_cast<menus::PapyFile *>(file),
                               &image) == 0)
    return 0;
  static_cast<volatile ProfileCar &>(car).resource_19d =
      static_cast<ReferenceResource *>(image);
  return complete_car_chunk(car, 8);
}

// Main 004FF8F0.
int __cdecl parse_ctex_004ff8f0(void *context, unsigned long, unsigned long,
                                long, ::PapyFile *file) {
  auto &car = *static_cast<ProfileCar *>(context);
  car.clear_004fe420(0x10);
  CarChunkHeader header;
  if (!header.read(file, ctex))
    return 0;
  void *image;
  if (menus::load_texture_file_005d3bb0(
          reinterpret_cast<menus::PapyFile *>(file), &image, car.byte_1a9, 1,
          1) == 0)
    return 0;
  static_cast<volatile ProfileCar &>(car).resource_1a1 =
      static_cast<ReferenceResource *>(image);
  return complete_car_chunk(car, 0x10);
}

// Main 004FF980.
int __cdecl parse_crew_004ff980(void *context, unsigned long, unsigned long,
                                long, ::PapyFile *file) {
  auto &car = *static_cast<ProfileCar *>(context);
  car.clear_004fe420(0x20);
  CarChunkHeader header;
  if (!header.read(file, crew))
    return 0;
  void *image;
  const auto &appearance =
      static_cast<const volatile std::uint8_t &>(car.byte_1aa);
  const auto current_appearance = appearance;
  if (menus::load_texture_file_005d3bb0(
          reinterpret_cast<menus::PapyFile *>(file), &image, car.byte_1a9, 1,
          current_appearance) == 0)
    return 0;
  if (!appearance) {
    // Main 005D4F80 stores binary32 zero through x87 at image+0x35.
    *reinterpret_cast<volatile float *>(static_cast<std::uint8_t *>(image) +
                                        0x35) = 0.0f;
  }
  static_cast<volatile ProfileCar &>(car).resource_1a5 =
      static_cast<ReferenceResource *>(image);
  return complete_car_chunk(car, 0x20);
}

// Main 00748A00: request bit, PIFF tag, callback.
constexpr struct {
  std::uint32_t bit;
  piffParseList entry;
} car_chunks[] = {
    {1, {ctyp, parse_ctyp_004ff6a0}},    {2, {cini, parse_cini_004ff740}},
    {4, {cbio, parse_cbio_004ff7b0}},    {8, {phot, parse_phot_004ff870}},
    {0x10, {ctex, parse_ctex_004ff8f0}}, {0x20, {crew, parse_crew_004ff980}},
};
constexpr int car_chunk_count = sizeof(car_chunks) / sizeof(car_chunks[0]);

} // namespace

// Main 004FE330.
__declspec(noinline) std::int32_t __thiscall ProfileCar::parse_004fe330(
    PapyFile *file, std::uint32_t mask, std::int32_t option,
    std::int32_t appearance) {
  if ((mask & 0x3fu & ~loaded_mask) == 0)
    return 1;
  auto *input = reinterpret_cast<::PapyFile *>(file);
  CarChunkHeader header;
  if (::piffPeekChunkHeader(&header.id, &header.version, &header.size, input) ==
          0 ||
      header.id != carf || header.version != 0)
    return 0;

  pending_chunks() = mask & ~loaded_mask;
  piffParseList list[car_chunk_count];
  for (int i = 0; i < car_chunk_count; ++i) {
    list[i] = (mask & car_chunks[i].bit)
                  ? car_chunks[i].entry
                  : piffParseList{0, skip_chunk_004ff660};
  }
  byte_1a9 = static_cast<std::uint8_t>(option);
  byte_1aa = static_cast<std::uint8_t>(appearance);
  return ::piffParseContainer(this, list, car_chunk_count, input) != 0 &&
         pending_chunks() == 0;
}

void __thiscall ProfileCar::clear_004fe420(std::uint8_t mask) {
  clear_car_resources<&ProfileCar::reset_metadata_004fef00,
                      release_resource_005d3e90, release_resource_005d3e60>(
      *this, mask, [](void *memory) { memory_free_005cfccc(memory); });
}

void __thiscall ProfileCar::reset_metadata_004fef00() {
  reset_car_metadata(*this, metadata_value_00b6e9c8, metadata_class_00b6f450,
                     metadata_text_00b6e9fc, copy_n_006c4b00);
}

std::int32_t __thiscall ProfileCar::load_004fe280(const char *name,
                                                  std::uint32_t mask,
                                                  std::int32_t argument_3,
                                                  std::int32_t argument_4) {
  if (((mask & 0x3F) | loaded_mask) == loaded_mask) {
    return 1;
  }
  PapyFile *file;
  if (std::strlen(name) < 0x20 && file_open_read_005cfd0e(&file, name) != 0) {
    if (parse_004fe330(file, ~loaded_mask & mask, argument_3, argument_4) !=
        0) {
      if (name != filename) {
        char *destination = filename;
        char byte;
        do {
          byte = *name++;
          *destination++ = byte;
        } while (byte != '\0');
      }
      file_close_005cfd08(file);
      return 1;
    }
    file_close_005cfd08(file);
  }
  return 0;
}
#endif

} // namespace core
} // namespace nr2003
