#include "task_state_exchange.h"

#include <intrin.h>

namespace {

#pragma pack(push, 1)
template <class T> struct NewspaperWord {
  T value;
};
#pragma pack(pop)

template <class T> volatile T &newspaper_word(std::uint8_t *bytes) {
  return reinterpret_cast<volatile NewspaperWord<T> *>(bytes)->value;
}

template <class T> T read_newspaper_word(const std::uint8_t *bytes) {
  return reinterpret_cast<const volatile NewspaperWord<T> *>(bytes)->value;
}

template <class Sources>
void publish_session_standings(std::uint8_t *newspaper,
                               std::uint8_t *missing_row_words) {
  constexpr unsigned rows = 48;
  constexpr unsigned row_bytes = 0xaf;
  constexpr unsigned result_bytes = 0x208;
  constexpr unsigned results_offset = 5 + rows * row_bytes;
  auto &valid = newspaper_word<std::uint8_t>(newspaper);
  const auto phase = Sources::phase();
  if (phase != 4 && phase != 5) {
    valid = 0;
    return;
  }

  const auto session = Sources::session();
  if (session !=
          read_newspaper_word<std::uint32_t>(Sources::configuration() + 0x67) -
              1u ||
      !Sources::flag(session)) {
    valid = 0;
    return;
  }

  std::uint32_t count = 0;
  for (unsigned index = 0; index != rows; ++index) {
    const auto offset = index * row_bytes;
    auto *const destination = newspaper + 5 + offset;
    if (const auto *packet = Sources::driver(index)) {
      __movsd(reinterpret_cast<unsigned long *>(destination),
              reinterpret_cast<const unsigned long *>(packet), 43);
      __movsw(reinterpret_cast<unsigned short *>(destination + 172),
              reinterpret_cast<const unsigned short *>(packet + 172), 1);
      newspaper_word<std::uint8_t>(destination + 174) =
          read_newspaper_word<std::uint8_t>(packet + 174);
      ++count;
    } else {
      // The sentinel belongs to the other table, not the cleared row.
      newspaper_word<std::uint32_t>(missing_row_words + offset) = 0xffffffffu;
      __stosd(reinterpret_cast<unsigned long *>(destination), 0, 43);
      newspaper_word<std::uint16_t>(destination + 172) = 0;
      newspaper_word<std::uint8_t>(destination + 174) = 0;
    }
  }
  newspaper_word<std::uint32_t>(newspaper + 1) = count;

  auto *const results = newspaper + results_offset;
  const auto *const overall = Sources::overall_result();
  if (!overall) {
    valid = 0;
    return;
  }
  __movsd(reinterpret_cast<unsigned long *>(results),
          reinterpret_cast<const unsigned long *>(overall), result_bytes / 4);
  const auto *const row = Sources::session_result(session);
  if (!row) {
    valid = 0;
    return;
  }
  __movsd(reinterpret_cast<unsigned long *>(results + result_bytes),
          reinterpret_cast<const unsigned long *>(row), result_bytes / 4);

  auto *const details = results + 2 * result_bytes;
  const auto kind_address =
      reinterpret_cast<std::uintptr_t>(Sources::configuration()) + 0x6du +
      session * 8u;
  newspaper_word<std::int32_t>(details) = read_newspaper_word<std::int16_t>(
      reinterpret_cast<const std::uint8_t *>(kind_address));
  const auto *name =
      static_cast<const volatile std::uint8_t *>(Sources::configuration());
  auto *name_out = static_cast<volatile std::uint8_t *>(details + 24);
  std::uint8_t byte;
  do {
    byte = *name++;
    *name_out++ = byte;
  } while (byte != 0);

  newspaper_word<std::uint32_t>(details + 4) = Sources::selected_driver();
  const auto model = read_newspaper_word<std::uint8_t>(row + 9);
  auto *const model_words = details + 8;
  std::uint32_t last_word = 0;
  if (model != 0xff) {
    const auto *const source =
        static_cast<const std::uint8_t *>(Sources::model(model)) + 0x1493;
    newspaper_word<std::uint32_t>(model_words) =
        read_newspaper_word<std::uint32_t>(source);
    newspaper_word<std::uint32_t>(model_words + 4) =
        read_newspaper_word<std::uint32_t>(source + 4);
    newspaper_word<std::uint32_t>(model_words + 8) =
        read_newspaper_word<std::uint32_t>(source + 8);
    last_word = read_newspaper_word<std::uint32_t>(source + 12);
  } else {
    newspaper_word<std::uint32_t>(model_words) = 0;
    newspaper_word<std::uint32_t>(model_words + 4) = 0;
    newspaper_word<std::uint32_t>(model_words + 8) = 0;
  }
  valid = 1;
  newspaper_word<std::uint32_t>(model_words + 12) = last_word;
}

void reset_newspaper(std::uint8_t *newspaper) {
  constexpr std::size_t dword_count = 0x947;
  __stosd(reinterpret_cast<unsigned long *>(newspaper), 0, dword_count);
  auto *const bytes = static_cast<volatile std::uint8_t *>(newspaper);
  bytes[dword_count * sizeof(std::uint32_t)] = 0;
  bytes[0] = 0;
}

} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
#include "../graphics/main_model_render_selection.h"
#include "../network/context_protected.h"
#include "../network/context_status_ratio.h"
#include "../network/recording_playback_reset.h"
#include "game_background.h"

#include <cstring>

namespace nr2003::server {

bool __cdecl background_running_005f77a0();
extern std::uint8_t server_zero_state_00760000[0x84f000];
struct StartupRecords;
extern StartupRecords *volatile records_interface_00bdfea8;
struct StartupBackground;
struct StartupInterface86aea0;
extern StartupBackground *volatile background_interface_00bdfeb0;
extern StartupInterface86aea0 *volatile startup_slot_00bdfeb4;
std::int32_t __cdecl context_mode_005c2830(void *);
bool __cdecl is_socket_context_005c2800(const void *);
std::int32_t __cdecl context_state_005c2850(const void *);
std::int32_t __cdecl game_background_phase_0055a0b0();

extern std::uint8_t foreground_entry_list_00e06bb8[];
extern std::uint8_t foreground_connection_quality_00e09d28[];
extern std::uint8_t foreground_results_00dae230[];
extern std::uint8_t foreground_replay_results_00db0e10[];
extern std::uint8_t foreground_starting_grid_00dd52e0[];
extern std::uint8_t foreground_replay_laps_00dd54f0[];
extern std::uint8_t foreground_current_laps_00dee060[];
extern std::uint8_t foreground_player_laps_00e08cd0[];
extern std::int32_t foreground_replay_lap_keys_00dee038[];
extern std::int32_t foreground_current_lap_keys_00e06ba4[];
extern std::uint8_t foreground_track_info_00dabf7c[];
extern std::uint8_t foreground_weather_00dae440[];

void __cdecl read_current_view_00599590(void **, std::uint32_t);
void __cdecl read_session_info_0059da40(void **, std::uint32_t);
void __cdecl read_nearby_opponents_0059e120(void **, std::uint32_t);
void __cdecl read_replay_state_0059e3e0(void **, std::uint32_t);
void __cdecl read_control_mapping_0059e470(void **, std::uint32_t);
void __cdecl read_car_telemetry_0059e930(void **, std::uint32_t);
void __cdecl read_car_setup_0059e8e0(void **, std::uint32_t);
void __cdecl read_out_of_car_info_0059ea40(void **, std::uint32_t);
void __cdecl read_audio_levels_0059ed10(void **, std::uint32_t);
void __cdecl read_track_inspection_0059e9c0(void **, std::uint32_t);
void __cdecl read_spcc_text_0059e5d0(void **, std::uint32_t);
void __cdecl read_black_box_0059e610(void **, std::uint32_t);
void __cdecl read_penalty_log_0059e8a0(void **, std::uint32_t);
void __cdecl read_replay_edits_005086f0(void **, std::uint32_t);
void __cdecl release_replay_edits_005089f0(void *, std::uint32_t);
void __cdecl read_ejected_players_0059d820(void **, std::uint32_t);

namespace {

std::uint8_t *server_state(std::uint32_t address) {
  return server_zero_state_00760000 + (address - 0x760000);
}

#pragma pack(push, 1)
template <class T> struct PackedStateWord {
  T value;
};
#pragma pack(pop)

template <class T> volatile T &server_state_word(const std::uint8_t *bytes) {
  return reinterpret_cast<volatile PackedStateWord<T> *>(
             const_cast<std::uint8_t *>(bytes))
      ->value;
}

template <class T> T read_server_state(const std::uint8_t *bytes) {
  return server_state_word<T>(bytes);
}

bool live_results_phase(std::int32_t phase) { return phase == 4 || phase == 5; }

bool replay_results_phase(std::int32_t phase) {
  return phase == 1 || live_results_phase(phase);
}

const std::uint8_t *background_context() {
  return read_server_state<const std::uint8_t *>(server_state(0xc07204));
}

std::uint32_t selected_player() {
  return read_server_state<std::uint32_t>(server_state(0xc05996));
}

const std::uint8_t *entry_row(std::uint32_t index) {
  return server_state(0xc717a0 + 206u * index);
}

const std::uint8_t *entry_packet(const std::uint8_t *row) {
  const auto *flags = static_cast<const volatile std::uint8_t *>(row);
  return flags[0] || flags[1] ? row + 7 : nullptr;
}

// 0055A760 always returns the source table, even if it cannot refresh the local
// row.
const std::uint8_t *refresh_connection_quality() {
  auto *const table = server_state(0xc05dae);
  const auto index = selected_player();
  if (index < 48 && is_socket_context_005c2800(background_context()) &&
      context_state_005c2850(background_context()) == 2) {
    const auto *const context = background_context();
    auto *const row = table + 4 + index * 9;
    server_state_word<std::uint8_t>(row) = 1;
    // Consume ST0 directly. Do not round through the MSVC double type.
    __asm {
            push context
            call context_latency_005c2de0
            mov eax, row
            fadd st(0), st(0)
            fstp dword ptr [eax + 1]
            add esp, 4
    }
    const auto *const updated_context = background_context();
    __asm {
            push updated_context
            call context_status_ratio_005c2e30
            mov eax, row
            fstp dword ptr [eax + 5]
            add esp, 4
    }
  }
  return table;
}

std::int32_t selected_session() {
  return read_server_state<std::int32_t>(server_state(0xc05848));
}

std::int32_t result_session(std::uint32_t argument) {
  return argument ? read_server_state<std::int32_t>(
                        reinterpret_cast<const std::uint8_t *>(argument))
                  : selected_session();
}

void copy_state_words(std::uint8_t *target, const std::uint8_t *source,
                      unsigned count) {
  __movsd(reinterpret_cast<unsigned long *>(target),
          reinterpret_cast<const unsigned long *>(source), count);
}

constexpr unsigned result_bytes = 0x208;
using LapTable = network::RecordedGridView;

LapTable *current_lap_table(StartupRecords *records) {
  using Read = LapTable *(__thiscall *)(StartupRecords *);
  const auto *table = *reinterpret_cast<const std::uint8_t *const *>(records);
  return (*reinterpret_cast<const Read *>(table + 0x30))(records);
}

void initialize_lap_view(std::uint8_t *view, std::int32_t rows) {
  auto *const storage = view + 0x44;
  auto *const stamps = storage + rows * 512 * 4;
  reinterpret_cast<LapTable *>(view)->initialize_005433c0(
      storage, stamps, stamps + rows * 16, rows, 512);
}

std::int32_t game_background_subphase_0055a0d0() {
  return read_server_state<std::int32_t>(server_state(0xc05844));
}

} // namespace

const std::uint8_t *__cdecl background_configuration_0055a190() {
  return server_state(0xc0599a);
}

namespace {

// 0055A610 supplies the row index and 00573E80 tests its two flags.
const void *__cdecl active_background_player_packet_0055a650() {
  return entry_packet(entry_row(selected_player()));
}

} // namespace

// 0056E1C0 copies 43 words and the final byte.
void __cdecl copy_weekend_configuration_0056e1c0(std::uint8_t *target,
                                                 const std::uint8_t *source) {
  for (unsigned offset = 0; offset != 172; offset += 4) {
    std::uint32_t word;
    std::memcpy(&word, source + offset, sizeof(word));
    std::memcpy(target + offset, &word, sizeof(word));
  }
  target[172] = source[172];
}

// Server CRT 0059D3D0, 0059D410 and 0059D450 initialize the three published
// tables.
void __cdecl cpp_initializer_0059d3d0() {
  initialize_lap_view(foreground_player_laps_00e08cd0, 1);
}
void __cdecl cpp_initializer_0059d410() {
  initialize_lap_view(foreground_current_laps_00dee060, 48);
}
void __cdecl cpp_initializer_0059d450() {
  initialize_lap_view(foreground_replay_laps_00dd54f0, 48);
}

// 0059DC70 publishes the previous snapshot when the entry directory is not
// dirty.
void __cdecl read_entry_list_0059dc70(void **output, std::uint32_t) {
  const auto phase = game_background_phase_0055a0b0();
  if (phase != 1 && (phase < 3 || phase > 5)) {
    *output = nullptr;
    return;
  }
  auto *const target = foreground_entry_list_00e06bb8;
  auto &dirty = server_state_word<std::uint8_t>(server_state(0xc73e40));
  if (dirty) {
    constexpr unsigned row_bytes = 175;
    constexpr unsigned rows = 48;
    auto *const flags = target + 12 + rows * row_bytes;
    server_state_word<std::uint32_t>(target + 4) = selected_player();
    std::uint32_t count = 0;
    for (unsigned index = 0; index < rows; ++index) {
      const auto *const row = entry_row(index);
      auto *const destination = target + 12 + index * row_bytes;
      if (const auto *packet = entry_packet(row)) {
        copy_state_words(destination, packet, 43);
        __movsw(reinterpret_cast<unsigned short *>(destination + 172),
                reinterpret_cast<const unsigned short *>(packet + 172), 1);
        destination[174] = packet[174];
        flags[index] = read_server_state<std::uint8_t>(row);
        ++count;
      } else {
        __stosd(reinterpret_cast<unsigned long *>(destination), 0, 43);
        server_state_word<std::uint16_t>(destination + 172) = 0;
        destination[174] = 0;
        server_state_word<std::uint32_t>(destination + 0xa4) = 0xffffffffu;
        flags[index] = 0;
      }
    }
    server_state_word<std::uint32_t>(target + 8) = count;
    dirty = 0;
    auto &generation = server_state_word<std::uint32_t>(target);
    generation = generation + 1;
  }
  *output = target;
}

// Server 0059ADD0 clears the lock before the 00574680 drain.
void __cdecl release_current_view_0059add0(void *, std::uint32_t) {
  server_state_word<std::uint8_t>(server_state(0x00da28b0)) = 0;

  auto &count = server_state_word<std::int32_t>(server_state(0x00c73e78));
  auto *request = server_state(0x00c71260);
  auto limit = count;
  for (std::int32_t i = 0; i < limit; ++i, request += 0x1c) {
    for (unsigned offset = 0; offset != 0x18; offset += 4)
      core::background_detail::release_foreground_object(
          read_server_state<void *>(request + offset));
    const auto index = read_server_state<std::uint32_t>(request + 0x18);
    for (unsigned offset = 0; offset != 0x18; offset += 4)
      server_state_word<void *>(request + offset) = nullptr;

    const auto *const row = entry_row(index);
    server_state_word<std::uint8_t>(row + 2) = 1;
    bool has_value = false;
    if (entry_packet(row)) {
      const auto packet = reinterpret_cast<std::uintptr_t>(entry_packet(row));
      has_value =
          read_server_state<std::uint32_t>(
              reinterpret_cast<const std::uint8_t *>(packet + 0x94)) != 0;
    }
    server_state_word<std::uint8_t>(row + 3) = has_value;
    limit = count;
    server_state_word<std::uint8_t>(row + 4) = 0;
    server_state_word<std::uint8_t>(row + 5) = 0;
  }
  count = 0;
}

// 0059DD40 refreshes the source first, then compares the cache's generation.
void __cdecl read_connection_quality_0059dd40(void **output, std::uint32_t) {
  if (!is_socket_context_005c2800(background_context()) ||
      context_state_005c2850(background_context()) != 2) {
    *output = nullptr;
    return;
  }
  const auto *const source = refresh_connection_quality();
  auto *const target = foreground_connection_quality_00e09d28;
  const auto generation = read_server_state<std::uint32_t>(target);
  if (generation != read_server_state<std::uint32_t>(source))
    copy_state_words(target, source, 0x6d);
  *output = target;
}

// 0059DDB0 reads the records slot again after copying the result.
void __cdecl read_results_0059ddb0(void **output, std::uint32_t argument) {
  *output = nullptr;
  if (!live_results_phase(game_background_phase_0055a0b0()))
    return;

  const auto session = result_session(argument);
  const auto *source = reinterpret_cast<const std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(records_interface_00bdfea8) + 0x2c +
      static_cast<std::uint32_t>(session) * result_bytes);
  if (!source)
    return;
  auto *const target = foreground_results_00dae230;
  copy_state_words(target, source, result_bytes / 4);
  const auto records =
      reinterpret_cast<std::uintptr_t>(records_interface_00bdfea8);
  target[result_bytes] =
      read_server_state<std::uint8_t>(reinterpret_cast<const std::uint8_t *>(
          records + 0x1274 + static_cast<std::uint32_t>(session)));
  *output = target;
}

// 0059DE20 calls 005A9EC0, which returns the fixed recording result address.
void __cdecl read_replay_results_0059de20(void **output, std::uint32_t) {
  *output = nullptr;
  if (!replay_results_phase(game_background_phase_0055a0b0()))
    return;

  auto *const target = foreground_replay_results_00db0e10;
  copy_state_words(target, server_state(0xe6e8dc), result_bytes / 4);
  target[result_bytes] = 0;
  *output = target;
}

// 0059DE70 compares all three recorded keys before honoring a forced copy.
void __cdecl read_replay_laps_0059de70(void **output, std::uint32_t argument) {
  const bool force_copy =
      argument && read_server_state<std::uint8_t>(
                      reinterpret_cast<const std::uint8_t *>(argument)) != 0;
  *output = nullptr;
  if (!replay_results_phase(game_background_phase_0055a0b0()))
    return;

  const auto session = read_server_state<std::int32_t>(server_state(0xe55d80));
  const auto row = read_server_state<std::int32_t>(server_state(0xe55d84));
  const auto key = read_server_state<std::int32_t>(server_state(0xe55d8c));
  volatile auto *const keys = foreground_replay_lap_keys_00dee038;
  auto *const source = reinterpret_cast<LapTable *>(server_state(0xe55d98));
  auto *const target =
      reinterpret_cast<LapTable *>(foreground_replay_laps_00dd54f0);
  if (keys[0] == session && keys[1] == row && keys[2] == key && !force_copy) {
    target->merge_rows_00543500(source);
  } else {
    keys[0] = session;
    keys[1] = row;
    keys[2] = key;
    target->copy_rows_00543470(source, 0);
  }
  *output = target;
}

// 0059DF20 appends the period dword and the records flag byte.
void __cdecl read_starting_grid_0059df20(void **output, std::uint32_t) {
  if (!live_results_phase(game_background_phase_0055a0b0())) {
    *output = nullptr;
    return;
  }
  const auto *source = reinterpret_cast<const std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(records_interface_00bdfea8) + 0x106c);
  const auto *const configuration = background_configuration_0055a190();
  if (!source) {
    *output = nullptr;
    return;
  }
  auto *const target = foreground_starting_grid_00dd52e0;
  copy_state_words(target, source, result_bytes / 4);
  const auto period =
      (read_server_state<std::uint32_t>(configuration + 0x4c) >> 12) & 0xf;
  server_state_word<std::uint32_t>(target + result_bytes) = period;
  target[result_bytes + 4] = reinterpret_cast<const volatile std::uint8_t *>(
      records_interface_00bdfea8)[0x127c];
  *output = target;
}

// 0059DFA0 uses the player row for the live table and row zero for a past
// session.
void __cdecl read_player_laps_0059dfa0(void **output, std::uint32_t argument) {
  if (!live_results_phase(game_background_phase_0055a0b0())) {
    *output = nullptr;
    return;
  }
  const auto session = result_session(argument);
  auto *const target =
      reinterpret_cast<LapTable *>(foreground_player_laps_00e08cd0);
  if (session == selected_session()) {
    auto *const records = records_interface_00bdfea8;
    const auto row = selected_player();
    target->copy_rows_00543470(current_lap_table(records), row);
  } else if (session >= 0 && session < selected_session()) {
    const auto records =
        reinterpret_cast<std::uintptr_t>(records_interface_00bdfea8);
    // 0053A640 returns null outside the eight saved sessions.
    auto *const source =
        session < 8
            ? reinterpret_cast<LapTable *>(records + 0xa46c0 + session * 0x1054)
            : nullptr;
    target->copy_rows_00543470(source, 0);
  } else {
    *output = nullptr;
    return;
  }
  *output = target;
}

// 0059E050 sign-extends the 16-bit session kind before checking the cached key.
void __cdecl read_current_laps_0059e050(void **output, std::uint32_t) {
  if (!live_results_phase(game_background_phase_0055a0b0())) {
    *output = nullptr;
    return;
  }
  const auto track = background_track_key_0055a200();
  const auto session = selected_session();
  const auto row = read_server_state<std::int32_t>(server_state(0xc0584c));
  const auto kind = read_server_state<std::int16_t>(server_state(
      0xc05a05 + 8u * static_cast<std::uint32_t>(selected_session())));
  volatile auto *const keys = foreground_current_lap_keys_00e06ba4;
  auto *const target =
      reinterpret_cast<LapTable *>(foreground_current_laps_00dee060);
  if (keys[0] == track && keys[1] == session && keys[2] == row &&
      keys[3] == kind) {
    target->merge_rows_00543500(current_lap_table(records_interface_00bdfea8));
  } else {
    keys[0] = track;
    keys[1] = session;
    keys[2] = row;
    keys[3] = kind;
    target->copy_rows_00543470(current_lap_table(records_interface_00bdfea8),
                               0);
  }
  *output = target;
}

// 0059E2D0 widens the track length using x87 and publishes the configured
// period.
void __cdecl read_track_info_0059e2d0(void **output, std::uint32_t) {
  const auto phase = game_background_phase_0055a0b0();
  const auto *const configuration = background_configuration_0055a190();
  if (!replay_results_phase(phase)) {
    *output = nullptr;
    return;
  }
  auto *const target = foreground_track_info_00dabf7c;
  const auto *const track_length = server_state(0xbac988);
  __asm {
        mov eax, track_length
        fld dword ptr [eax]
        mov ecx, target
        fstp qword ptr [ecx]
  }
  server_state_word<std::uint32_t>(target + 8) =
      (read_server_state<std::uint32_t>(configuration + 0x4c) >> 12) & 0xf;
  *output = target;
}

// 0059E330 reads four floats before acquiring the protected weather word.
void __cdecl read_weather_0059e330(void **output, std::uint32_t) {
  if (!live_results_phase(game_background_phase_0055a0b0())) {
    *output = nullptr;
    return;
  }
  auto *const target = foreground_weather_00dae440;
  const auto *const source = server_state(0xe0a8a0);
  __asm {
        mov eax, source
        mov ecx, target
        fld dword ptr [eax]
        fstp dword ptr [ecx]
        fld dword ptr [eax + 4]
        fstp dword ptr [ecx + 4]
        fld dword ptr [eax + 8]
        fstp dword ptr [ecx + 8]
        fld dword ptr [eax + 12]
        fstp dword ptr [ecx + 12]
  }
  auto *const lock = server_state(0xe0a854);
  lock_protected_005f53a0(lock);
  const auto *const data =
      read_server_state<const std::uint8_t *>(server_state(0xe0a850));
  const auto *const key =
      read_server_state<const std::uint8_t *>(server_state(0xe0a848));
  const auto key_word = read_server_state<std::uint32_t>(key);
  const auto weather_word = key_word ^ read_server_state<std::uint32_t>(data);
  unlock_protected_005f53b0(lock);
  server_state_word<std::uint32_t>(target + 28) = weather_word;
  server_state_word<std::uint32_t>(target + 16) = 0x420c0000;
  server_state_word<std::uint32_t>(target + 20) = 0x41ef5c29;
  server_state_word<std::uint32_t>(target + 24) = 0x3cf5c28f;
  *output = target;
}

namespace {

// 00538610 reads the current session; 00539350 and 00539360 read its status
// bytes.
const volatile std::uint8_t *current_save_session() {
  return reinterpret_cast<const volatile std::uint8_t *>(
      records_interface_00bdfea8);
}

struct NewspaperSources {
  static constexpr auto phase = game_background_phase_0055a0b0;
  static constexpr auto configuration = background_configuration_0055a190;
  static constexpr auto selected_driver = selected_player;
  static constexpr auto model = model_render_record_00562a80;

  static std::uint32_t session() {
    return static_cast<std::uint32_t>(selected_session());
  }

  static const std::uint8_t *driver(std::uint32_t index) {
    return entry_packet(entry_row(index)); // 00573E80
  }

  static std::uint8_t flag(std::uint32_t session) {
    const auto records =
        reinterpret_cast<std::uintptr_t>(current_save_session());
    return *reinterpret_cast<const volatile std::uint8_t *>(
        records + 0x1274u + session); // 00539350
  }

  static const std::uint8_t *overall_result() {
    const auto records =
        reinterpret_cast<std::uintptr_t>(current_save_session());
    return reinterpret_cast<const std::uint8_t *>(records +
                                                  0x106cu); // 00539390
  }

  static const std::uint8_t *session_result(std::uint32_t session) {
    const auto records =
        reinterpret_cast<std::uintptr_t>(current_save_session());
    return reinterpret_cast<const std::uint8_t *>(
        records + 0x2cu + session * result_bytes); // 00539370
  }
};

std::uint32_t __cdecl query_save_game_info_0059c380(std::int32_t *completed) {
  if (completed)
    *completed = 0;
  if (game_background_phase_0055a0b0() != 4 &&
      game_background_phase_0055a0b0() != 5)
    return 0;
  auto count = read_server_state<std::int32_t>(server_state(0xc05848));
  if (current_save_session()[0x1274 + count])
    count = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 1);
  if (count <= 0)
    return 0;
  if (count >= read_server_state<std::int32_t>(server_state(0xc05a01)))
    return 1;
  for (std::int32_t row = 0; row < count; ++row)
    if (!current_save_session()[0x1274 + row])
      return 2;
  if (count < read_server_state<std::int32_t>(server_state(0xc05a01)) &&
      read_server_state<std::uint16_t>(background_configuration_0055a190() +
                                       0x6b + count * 8) == 7 &&
      !current_save_session()[0x127c])
    return 2;
  if (completed)
    *completed = count;
  return 3;
}

std::int32_t background_stage_00566df0() {
  return read_server_state<std::int32_t>(server_state(0xc05850));
}

// 00540AB0 checks the current background object and driver.
bool background_driver_available_00540ab0(const std::uint8_t *background) {
  if (game_background_phase_0055a0b0() != 4 ||
      game_background_subphase_0055a0d0() != 0 ||
      background_stage_00566df0() <= 0 || background_stage_00566df0() >= 5 ||
      read_server_state<std::int32_t>(background + 0x438) != 0 ||
      read_server_state<std::uint8_t>(background + 0x43f) != 0 ||
      read_server_state<std::int32_t>(background + 0x96d) !=
          read_server_state<std::int32_t>(background_configuration_0055a190() +
                                          0x40))
    return false;
  const auto index = read_server_state<std::int32_t>(server_state(0xc05996));
  if (index < 0)
    return false;
  auto *const driver =
      server_state(0xc110a0 + 556u * static_cast<std::uint32_t>(index));
  const auto table = *reinterpret_cast<const std::uintptr_t *const *>(driver);
  const auto fields =
      reinterpret_cast<const std::uint8_t *(__thiscall *)(void *)>(table[1])(
          driver);
  if (read_server_state<std::uint8_t>(fields + 0xd) & 0xfc)
    return false;
  const auto *const settings =
      reinterpret_cast<const std::uint8_t *>(startup_slot_00bdfeb4);
  return !(read_server_state<std::uint8_t>(settings + 0x137 + index) & 2);
}

#pragma pack(push, 1)
struct BackgroundSnapshot {
  std::int32_t phase, subphase, context_mode, session_state;
  std::uint8_t phase_flag, control_flag, driver_available;
  std::int32_t driver_state;
  std::uint8_t driver_flag, has_position;
};
#pragma pack(pop)
static_assert(sizeof(BackgroundSnapshot) == 25 &&
              offsetof(BackgroundSnapshot, driver_state) == 19);

// Server 0059D8D0 refreshes the interface pointer before each field read.
void __cdecl read_background_state_0059d8d0(void **output, std::uint32_t) {
  if (!background_running_005f77a0()) {
    *output = nullptr;
    return;
  }
  auto &snapshot =
      *reinterpret_cast<volatile BackgroundSnapshot *>(server_state(0xe0a608));
  snapshot.phase = game_background_phase_0055a0b0();
  snapshot.subphase = game_background_subphase_0055a0d0();
  const auto phase = snapshot.phase;
  snapshot.phase_flag =
      phase >= 3 && phase <= 5
          ? read_server_state<std::uint8_t>(server_state(0xc05da0))
          : 0;
  const auto *context =
      reinterpret_cast<void *volatile *>(server_state(0xc07204));
  snapshot.context_mode = is_socket_context_005c2800(*context)
                              ? context_mode_005c2830(*context)
                              : 0;
  snapshot.session_state =
      read_server_state<std::int32_t>(server_state(0xd3a098));
  snapshot.control_flag =
      read_server_state<std::uint8_t>(server_state(0xbf5e74));
  snapshot.driver_available = background_driver_available_00540ab0(
      reinterpret_cast<const std::uint8_t *>(background_interface_00bdfeb0));
  snapshot.driver_state = read_server_state<std::int32_t>(
      reinterpret_cast<const std::uint8_t *>(background_interface_00bdfeb0) +
      0x438);
  snapshot.driver_flag = read_server_state<std::uint8_t>(
      reinterpret_cast<const std::uint8_t *>(background_interface_00bdfeb0) +
      0x43d);
  snapshot.has_position =
      read_server_state<std::uint32_t>(reinterpret_cast<const std::uint8_t *>(
                                           background_interface_00bdfeb0) +
                                       0x42c) != 0xc3fa0000u;
  *output = const_cast<BackgroundSnapshot *>(&snapshot);
}

void __cdecl read_weekend_info_0059d9c0(void **output, std::uint32_t) {
  if (!background_running_005f77a0()) {
    *output = nullptr;
    return;
  }
  auto *const weekend = server_state(0xdae180);
  copy_weekend_configuration_0056e1c0(weekend,
                                      background_configuration_0055a190());
  *output = read_server_state<std::int32_t>(weekend + 0x40) ? weekend : nullptr;
}

void __cdecl read_player_info_0059da00(void **output, std::uint32_t) {
  const auto phase = game_background_phase_0055a0b0();
  if (phase < 3 || phase > 5) {
    *output = nullptr;
    return;
  }
  auto *const player = server_state(0xdd4050);
  std::memcpy(player, active_background_player_packet_0055a650(), 175);
  *output = player;
}

void __cdecl read_saved_game_info_0059e5a0(void **output, std::uint32_t) {
  auto *const saved =
      reinterpret_cast<volatile std::uint32_t *>(server_state(0xdae43c));
  *saved = query_save_game_info_0059c380(nullptr);
  *output = const_cast<std::uint32_t *>(saved);
}

void __cdecl read_newspaper_0059e5c0(void **output, std::uint32_t) {
  *output = server_state(0xdae460);
}

struct Registration {
  const char *name;
  core::TaskStateRead read;
  core::TaskStateRelease release = nullptr;
};

constexpr Registration gameStates[]{
    {"lockedstBGState", read_background_state_0059d8d0},
    {"lockedstNowView", read_current_view_00599590,
     release_current_view_0059add0},
    {"lockedstWeekendInfo", read_weekend_info_0059d9c0},
    {"lockedstPlayerInfo", read_player_info_0059da00},
    {"lockedstSessionInfo", read_session_info_0059da40},
    {"lockedstEntryList", read_entry_list_0059dc70},
    {"lockedstCommQuality", read_connection_quality_0059dd40},
    {"lockedstResults", read_results_0059ddb0},
    {"lockedstReplayWorldResults", read_replay_results_0059de20},
    {"lockedstStartingGrid", read_starting_grid_0059df20},
    {"lockedstPlayerLapTable", read_player_laps_0059dfa0},
    {"lockedstCurrentLapTable", read_current_laps_0059e050},
    {"lockedstReplayWorldLapTable", read_replay_laps_0059de70},
    {"lockedstOppsRelToPlayer", read_nearby_opponents_0059e120},
    {"lockedstWeatherInfo", read_weather_0059e330},
    {"lockedstTrackInfo", read_track_info_0059e2d0},
    {"lockedstReplayStateInfo", read_replay_state_0059e3e0},
    {"lockedstCtrlMapInfo", read_control_mapping_0059e470},
    {"lockedstSaveGameInfo", read_saved_game_info_0059e5a0},
    {"lockedstNewspaperInfo", read_newspaper_0059e5c0},
    {"lockedstCarTelemetry", read_car_telemetry_0059e930},
    // Slot 21 publishes calibrated setup snapshots; the live overlay uses CRT
    // row 2421.
    {"lockedstCarSetup", read_car_setup_0059e8e0},
    {"lockedstOutOfCarInfo", read_out_of_car_info_0059ea40},
    {"lockedstLevelMeters", read_audio_levels_0059ed10},
    {"lockedstTrackTechInspection", read_track_inspection_0059e9c0},
    {"lockedstSpccText", read_spcc_text_0059e5d0},
    {"lockedstBlackBoxInfo", read_black_box_0059e610},
    {"lockedstPenaltyLogInfo", read_penalty_log_0059e8a0},
    {"lockedstReplayActiveEditItems", read_replay_edits_005086f0,
     release_replay_edits_005089f0},
    {"lockedstNewlyEjectedPlayers", read_ejected_players_0059d820},
};
static_assert(sizeof(gameStates) / sizeof(gameStates[0]) == 30);

} // namespace

// 0059F0A0 writes the same newspaper record that 0059E5C0 publishes.
void __cdecl update_session_standings_0059f0a0() {
  publish_session_standings<NewspaperSources>(server_state(0x00dae460),
                                              server_state(0x00e06c68));
}

// 0059F250 clears the Server newspaper, including its final byte.
void __cdecl reset_foreground_newspaper_0059f250() {
  reset_newspaper(server_state(0x00dae460));
}

void __cdecl initialize_game_states_0059d4e0() {
  initialize_task_states_005f8620();
  std::uint32_t index = 0;
  for (const auto &state : gameStates)
    register_task_state_005f8660(index++, state.name, state.read,
                                 state.release);
}

} // namespace nr2003::server

#else

#include "../network/context_protocol.h"
#include "../network/recording_playback_reset.h"
#include "../network/recording_playback_results.h"
#include "../network/recording_session_results.h"
#include "../network/session_chat.h"
#include "../network/session_protected_double.h"
#include "../network/socket_startup.h"
#include "../physics/track_frame.h"
#include "background_snapshot_compare.h"
#include "game_background.h"
#include "game_server_model_prepare.h"
#include "game_server_session_transition.h"
#include "game_server_track_providers.h"

namespace nr2003::core {

extern std::uint8_t main_zero_state_00761000[0x84f000];

extern std::uint8_t foreground_newspaper_00daf3f0[];
extern std::uint8_t foreground_weekend_00daf110[];
extern std::uint8_t foreground_player_00dd4fe0[];
extern std::uint32_t foreground_saved_game_00daf3cc;
extern std::uint8_t foreground_results_00daf1c0[];
extern std::uint8_t foreground_replay_results_00db1da0[];
extern std::uint8_t foreground_starting_grid_00dd6270[];
extern std::uint8_t foreground_replay_laps_00dd6480[];
extern std::int32_t foreground_replay_lap_keys_00deefc8[];
extern std::uint8_t foreground_current_laps_00deeff0[];
extern std::int32_t foreground_current_lap_keys_00e07b34[];
extern std::uint8_t foreground_player_laps_00e09c60[];

extern volatile std::int32_t background_session_row_value_00c067dc;
std::int32_t __cdecl background_session_row_0055a6b0() {
  return background_session_row_value_00c067dc;
}
struct BackgroundSessionLaps {
  network::RecordedGridView *__thiscall table_0053ab30(std::int32_t session) {
    if (static_cast<std::uint32_t>(session) >= 8)
      return nullptr;
    return reinterpret_cast<network::RecordedGridView *>(
        reinterpret_cast<std::uint8_t *>(this) + 0xa46c0 + session * 0x1054);
  }
};

std::uint32_t __cdecl query_save_game_info_0059c870(void *);
bool __cdecl background_running_005f7c90();
void __cdecl read_background_state_0059ddc0(void **, std::uint32_t);
void __cdecl read_current_view_00599a80(void **, std::uint32_t);
void __cdecl release_current_view_0059b2c0(void *, std::uint32_t);
void __cdecl read_session_info_0059df30(void **, std::uint32_t);
void __cdecl read_entry_list_0059e160(void **, std::uint32_t);
void __cdecl read_connection_quality_0059e230(void **, std::uint32_t);
void __cdecl read_nearby_opponents_0059e610(void **, std::uint32_t);
void __cdecl read_weather_0059e820(void **, std::uint32_t);
void __cdecl read_track_info_0059e7c0(void **, std::uint32_t);
void __cdecl read_replay_state_0059e8d0(void **, std::uint32_t);
void __cdecl read_control_mapping_0059e960(void **, std::uint32_t);
void __cdecl read_car_telemetry_0059ee20(void **, std::uint32_t);
void __cdecl read_car_setup_0059edd0(void **, std::uint32_t);
void __cdecl read_out_of_car_info_0059ef30(void **, std::uint32_t);
void __cdecl read_audio_levels_0059f200(void **, std::uint32_t);
void __cdecl read_track_inspection_0059eeb0(void **, std::uint32_t);
void __cdecl read_spcc_text_0059eac0(void **, std::uint32_t);
void __cdecl read_black_box_0059eb00(void **, std::uint32_t);
void __cdecl read_penalty_log_0059ed90(void **, std::uint32_t);
void __cdecl read_replay_edits_00508be0(void **, std::uint32_t);
void __cdecl release_replay_edits_00508ee0(void *, std::uint32_t);
void __cdecl read_ejected_players_0059dd10(void **, std::uint32_t);

void __cdecl reset_foreground_newspaper_0059f740() {
  reset_newspaper(foreground_newspaper_00daf3f0);
}

namespace {

// 0059DEB0. A zero field in the copy suppresses publication.
void __cdecl read_weekend_info_0059deb0(void **output, std::uint32_t) {
  if (!background_running_005f7c90()) {
    *output = nullptr;
    return;
  }
  copy_weekend_configuration_0056e6b0(foreground_weekend_00daf110,
                                      background_configuration_0055a680());
  const auto present = *reinterpret_cast<const volatile std::uint32_t *>(
      foreground_weekend_00daf110 + 0x40);
  *output = present ? foreground_weekend_00daf110 : nullptr;
}

// 0059DEF0. Publish a local copy only in phases 3 through 5.
void __cdecl read_player_info_0059def0(void **output, std::uint32_t) {
  const auto phase = game_background_phase_0055a5a0();
  if (phase < 3 || phase > 5) {
    *output = nullptr;
    return;
  }
  const auto *source = static_cast<const std::uint8_t *>(
      active_background_player_packet_0055ab40());
  auto *target = foreground_player_00dd4fe0;
  __movsd(reinterpret_cast<unsigned long *>(target),
          reinterpret_cast<const unsigned long *>(source), 43);
  __movsw(reinterpret_cast<unsigned short *>(target + 172),
          reinterpret_cast<const unsigned short *>(source + 172), 1);
  target[174] = source[174];
  *output = target;
}

// 0059EA90. The save check owns the value, not the returned cell.
void __cdecl read_saved_game_info_0059ea90(void **output, std::uint32_t) {
  foreground_saved_game_00daf3cc = query_save_game_info_0059c870(nullptr);
  *output = &foreground_saved_game_00daf3cc;
}

// 0059EAB0 publishes the existing newspaper record.
void __cdecl read_newspaper_0059eab0(void **output, std::uint32_t) {
  *output = foreground_newspaper_00daf3f0;
}

constexpr std::size_t result_bytes = 0x208;

#pragma pack(push, 1)
struct PackedResultWord {
  std::int32_t value;
};
#pragma pack(pop)

constexpr auto main_state(std::uint32_t address) {
  return main_zero_state_00761000 + (address - 0x00761000);
}

bool live_results_phase(std::int32_t phase) { return phase == 4 || phase == 5; }

std::int32_t result_session(std::uint32_t argument) {
  if (argument != 0)
    return reinterpret_cast<const volatile PackedResultWord *>(argument)->value;
  return static_cast<std::int32_t>(
      network::selected_session_mode_index_0055a6a0());
}

void copy_result(std::uint8_t *target, const void *source) {
  __movsd(reinterpret_cast<unsigned long *>(target),
          static_cast<const unsigned long *>(source), result_bytes / 4);
}

network::RecordedGridView *current_laps(BackgroundFirstObject *object) {
  using Read =
      network::RecordedGridView *(__thiscall *)(BackgroundFirstObject *);
  const auto *table = *reinterpret_cast<const std::uint8_t *const *>(object);
  return (*reinterpret_cast<const Read *>(table + 0x30))(object);
}

struct NewspaperSources {
  static constexpr auto phase = game_background_phase_0055a5a0;
  static constexpr auto session = network::selected_session_mode_index_0055a6a0;
  static constexpr auto configuration = background_configuration_0055a680;
  static constexpr auto driver = network::client_model_record_00574370;
  static constexpr auto selected_driver = selected_server_model_0055ab00;
  static constexpr auto model = server_model_interface_00562f70;

  static std::uint8_t flag(std::uint32_t session) {
    return reinterpret_cast<ServerModelStatus *>(
               background_first_object_00538b00())
        ->session_flag_00539840(static_cast<std::int32_t>(session));
  }

  static const std::uint8_t *overall_result() {
    return reinterpret_cast<ModelPrepareInterface *>(
               background_first_object_00538b00())
        ->rows_00539880();
  }

  static const std::uint8_t *session_result(std::uint32_t session) {
    return static_cast<const std::uint8_t *>(
        reinterpret_cast<network::SessionResults *>(
            background_first_object_00538b00())
            ->row_00539860(session));
  }
};

} // namespace

// 0059F590 writes the same newspaper record that 0059EAB0 publishes.
void __cdecl update_session_standings_0059f590() {
  publish_session_standings<NewspaperSources>(foreground_newspaper_00daf3f0,
                                              main_state(0x00e07bf8));
}

// 0055A6F0. This key sits inside the packed track configuration.
std::int32_t __cdecl background_track_key_0055a6f0() {
  return reinterpret_cast<const volatile PackedResultWord *>(
             background_track_configuration_00c0692a + 0x40)
      ->value;
}

// Main 0059C870. The optional index is written only for return code 3.
std::uint32_t __cdecl query_save_game_info_0059c870(void *output) {
  auto *const saved_index = static_cast<volatile std::int32_t *>(output);
  if (saved_index)
    *saved_index = 0;
  if (game_background_phase_0055a5a0() != 4 &&
      game_background_phase_0055a5a0() != 5)
    return 0;

  const auto status = [] {
    return reinterpret_cast<ServerModelStatus *>(
        background_first_object_00538b00());
  };
  auto session = network::selected_recorded_session_00567260();
  session +=
      status()->session_flag_00539840(static_cast<std::int32_t>(session)) != 0;
  const auto next = static_cast<std::int32_t>(session);
  if (next <= 0)
    return 0;
  if (next >= network::recorded_session_count_005672a0())
    return 1;
  for (std::int32_t index = 0; index < next; ++index)
    if (!status()->session_flag_00539840(index))
      return 2;

  if (next < network::recorded_session_count_005672a0()) {
    const auto *configuration = background_configuration_0055a680();
    if (*reinterpret_cast<const volatile std::int16_t *>(configuration + 0x6b +
                                                         session * 8u) == 7 &&
        !status()->flag_00539850())
      return 2;
  }
  if (saved_index)
    *saved_index = next;
  return 3;
}

// Main 0059DD10/0059DDA0. An unchanged count leaves the output slot untouched.
void __cdecl read_ejected_players_0059dd10(void **output,
                                           std::uint32_t argument) {
  struct QueueView {
    const unsigned long *rows;
    std::int32_t count;
  };
  static_assert(sizeof(QueueView) == 8);
  const auto clear = *reinterpret_cast<const volatile std::uint8_t *>(argument);
  QueueView view;
  game_background_bind_queue_0074daf8(5, &view);
  auto &count = background_detail::background_field<std::int32_t>(
      main_state(0x00dd4fd8), 0);
  if (view.count != count) {
    count = view.count;
    if (view.count > 0x400)
      count = view.count = 0x400;
    auto *const target = main_state(0x00db1fd8);
    const auto bytes = static_cast<std::uint32_t>(view.count) * 140u;
    __movsd(reinterpret_cast<unsigned long *>(target), view.rows, bytes / 4);
    *output = target;
  }
  if (clear) {
    count = 0;
    game_background_bind_queue_0074daf8(6, nullptr);
  }
}

// Main 0059E160 retains the prior snapshot until the client directory is dirty.
void __cdecl read_entry_list_0059e160(void **output, std::uint32_t) {
  const auto phase = game_background_phase_0055a5a0();
  if (phase != 1 && (phase < 3 || phase > 5)) {
    *output = nullptr;
    return;
  }
  auto *const target = main_state(0x00e07b48);
  if (network::client_entries_dirty_005743d0()) {
    using background_detail::background_field;
    constexpr unsigned row_bytes = 175;
    constexpr unsigned rows = 48;
    auto *const flags = target + 12 + rows * row_bytes;
    background_field<std::int32_t>(target, 4) =
        selected_server_model_0055ab00();
    std::uint32_t count = 0;
    for (unsigned index = 0; index != rows; ++index) {
      auto *const destination = target + 12 + index * row_bytes;
      if (const auto *packet = network::client_model_record_00574370(index)) {
        __movsd(reinterpret_cast<unsigned long *>(destination),
                reinterpret_cast<const unsigned long *>(packet), 43);
        __movsw(reinterpret_cast<unsigned short *>(destination + 172),
                reinterpret_cast<const unsigned short *>(packet + 172), 1);
        destination[174] = packet[174];
        flags[index] = network::client_entry_local_005743b0(index);
        ++count;
      } else {
        __stosd(reinterpret_cast<unsigned long *>(destination), 0, 43);
        background_field<std::uint16_t>(destination, 172) = 0;
        destination[174] = 0;
        background_field<std::uint32_t>(destination, 0xa4) = 0xffffffffu;
        flags[index] = 0;
      }
    }
    background_field<std::uint32_t>(target, 8) = count;
    network::clear_client_entries_dirty_005743e0();
    auto &generation = background_field<std::uint32_t>(target, 0);
    generation = generation + 1;
  }
  *output = target;
}

// Main 0059E230 refreshes the source before comparing its generation to the
// cache.
void __cdecl read_connection_quality_0059e230(void **output, std::uint32_t) {
  if (!network::valid_context_005c2cf0(game_background_context_00c08194) ||
      network::context_state_005c2d40(game_background_context_00c08194) != 2) {
    *output = nullptr;
    return;
  }
  auto *const source = refresh_connection_quality_0055ac50();
  if (!source) {
    *output = nullptr;
    return;
  }
  auto *const target = main_state(0x00e0acb8);
  using background_detail::background_field;
  const auto generation = background_field<std::uint32_t>(target, 0);
  if (generation != background_field<std::uint32_t>(source, 0))
    __movsd(reinterpret_cast<unsigned long *>(target),
            reinterpret_cast<const unsigned long *>(source), 0x6d);
  *output = target;
}

// Main 0059E7C0 publishes the track length and the configured four-bit period.
void __cdecl read_track_info_0059e7c0(void **output, std::uint32_t) {
  const auto phase = game_background_phase_0055a5a0();
  const auto *const configuration = background_configuration_0055a680();
  if ((phase != 1 && !live_results_phase(phase)) || !configuration) {
    *output = nullptr;
    return;
  }
  auto *const target = main_state(0x00dacf0c);
  const auto *const track_length = &nr::physics::track_length_value_00bad918;
  __asm {
        mov eax, track_length
        fld dword ptr [eax]
        mov ecx, target
        fstp qword ptr [ecx]
  }
  const auto flags =
      reinterpret_cast<const volatile PackedResultWord *>(configuration + 0x4c)
          ->value;
  background_detail::background_field<std::uint32_t>(target, 8) =
      (static_cast<std::uint32_t>(flags) >> 12) & 0xf;
  *output = target;
}

// Main 0059E820 copies the four x87 values before it locks the protected
// weather word.
void __cdecl read_weather_0059e820(void **output, std::uint32_t) {
  if (!live_results_phase(game_background_phase_0055a5a0())) {
    *output = nullptr;
    return;
  }
  auto *const target = main_state(0x00daf3d0);
  const auto *const source = main_state(0x00e0b830);
  __asm {
        mov eax, source
        mov ecx, target
        fld dword ptr [eax]
        fstp dword ptr [ecx]
        fld dword ptr [eax + 4]
        fstp dword ptr [ecx + 4]
        fld dword ptr [eax + 8]
        fstp dword ptr [ecx + 8]
        fld dword ptr [eax + 12]
        fstp dword ptr [ecx + 12]
  }
  using background_detail::background_field;
  auto *const lock = main_state(0x00e0b7e4);
  network::lock_protected_005f5890(lock);
  auto *const data =
      background_field<std::uint8_t *>(main_state(0x00e0b7e0), 0);
  auto *const key = background_field<std::uint8_t *>(main_state(0x00e0b7d8), 0);
  const auto key_word = background_field<std::uint32_t>(key, 0);
  const auto weather_word = key_word ^ background_field<std::uint32_t>(data, 0);
  network::unlock_protected_005f58a0(lock);
  background_field<std::uint32_t>(target, 28) = weather_word;
  background_field<std::uint32_t>(target, 16) = 0x420c0000;
  background_field<std::uint32_t>(target, 20) = 0x41ef5c29;
  background_field<std::uint32_t>(target, 24) = 0x3cf5c28f;
  *output = target;
}

namespace {
void initialize_lap_view(std::uint8_t *view, int rows) {
  auto *storage = view + 0x44;
  auto *stamps = storage + rows * 512 * 4;
  reinterpret_cast<network::RecordedGridView *>(view)->initialize_005433c0(
      storage, stamps, stamps + rows * 16, rows, 512);
}
} // namespace

// 0059D8C0, 0059D900, 0059D940. The Main CRT calls these before registration.
void __cdecl begin_player_laps_0059d8c0() {
  initialize_lap_view(foreground_player_laps_00e09c60, 1);
}
void __cdecl begin_current_laps_0059d900() {
  initialize_lap_view(foreground_current_laps_00deeff0, 48);
}
void __cdecl begin_replay_laps_0059d940() {
  initialize_lap_view(foreground_replay_laps_00dd6480, 48);
}

// 0059E2A0. Copy the selected result and append its byte flag.
void __cdecl read_results_0059e2a0(void **output, std::uint32_t argument) {
  *output = nullptr;
  if (!live_results_phase(game_background_phase_0055a5a0()))
    return;

  const auto session = result_session(argument);
  auto *object = reinterpret_cast<network::SessionResults *>(
      background_first_object_00538b00());
  const auto *source =
      object->row_00539860(static_cast<std::uint32_t>(session));
  if (!source)
    return;
  copy_result(foreground_results_00daf1c0, source);
  auto *status =
      reinterpret_cast<ServerModelStatus *>(background_first_object_00538b00());
  foreground_results_00daf1c0[result_bytes] =
      status->session_flag_00539840(session);
  *output = foreground_results_00daf1c0;
}

// 0059E310. Replay results also publish in phase 1.
void __cdecl read_replay_results_0059e310(void **output, std::uint32_t) {
  *output = nullptr;
  const auto phase = game_background_phase_0055a5a0();
  if (phase != 1 && !live_results_phase(phase))
    return;

  const auto *source = network::recorded_result_packet_005aa3b0();
  if (!source)
    return;
  copy_result(foreground_replay_results_00db1da0, source);
  foreground_replay_results_00db1da0[result_bytes] = 0;
  *output = foreground_replay_results_00db1da0;
}

// 0059E360. A nonzero request byte forces a full copy even when the keys match.
void __cdecl read_replay_laps_0059e360(void **output, std::uint32_t argument) {
  const bool force_copy =
      argument != 0 &&
      *reinterpret_cast<const volatile std::uint8_t *>(argument) != 0;
  *output = nullptr;
  const auto phase = game_background_phase_0055a5a0();
  if (phase != 1 && !live_results_phase(phase))
    return;

  const auto session = network::recorded_session_index_005aa800();
  const auto row = network::recorded_session_row_005aa810();
  const auto key = network::recorded_lap_key_005aa860();
  volatile auto *keys = foreground_replay_lap_keys_00deefc8;
  const bool merge =
      keys[0] == session && keys[1] == row && keys[2] == key && !force_copy;
  if (!merge) {
    keys[0] = session;
    keys[1] = row;
    keys[2] = key;
  }
  auto *source = network::recorded_lap_table_005aa380();
  auto *target = foreground_replay_laps_00dd6480;
  if (merge)
    reinterpret_cast<network::RecordedGridView *>(target)->merge_rows_00543500(
        source);
  else
    reinterpret_cast<network::RecordedGridView *>(target)->copy_rows_00543470(
        source, 0);
  *output = target;
}

// 0059E410. The period is a dword. Only the next byte receives the grid flag.
void __cdecl read_starting_grid_0059e410(void **output, std::uint32_t) {
  if (!live_results_phase(game_background_phase_0055a5a0())) {
    *output = nullptr;
    return;
  }

  auto *object = reinterpret_cast<ModelPrepareInterface *>(
      background_first_object_00538b00());
  const auto *source = object->rows_00539880();
  const auto *configuration = background_configuration_0055a680();
  if (!source || !configuration) {
    *output = nullptr;
    return;
  }
  auto *target = foreground_starting_grid_00dd6270;
  copy_result(target, source);
  const auto flags =
      reinterpret_cast<const volatile PackedResultWord *>(configuration + 0x4c)
          ->value;
  *reinterpret_cast<std::uint32_t *>(target + result_bytes) =
      (static_cast<std::uint32_t>(flags) >> 12) & 0xf;
  auto *status =
      reinterpret_cast<ServerModelStatus *>(background_first_object_00538b00());
  target[result_bytes + 4] = status->flag_00539850();
  *output = target;
}

// 0059E490. The pending stack word at the virtual call is the copy's row index.
void __cdecl read_player_laps_0059e490(void **output, std::uint32_t argument) {
  if (!live_results_phase(game_background_phase_0055a5a0())) {
    *output = nullptr;
    return;
  }

  const auto session = result_session(argument);
  const auto current = static_cast<std::int32_t>(
      network::selected_session_mode_index_0055a6a0());
  auto *target = reinterpret_cast<network::RecordedGridView *>(
      foreground_player_laps_00e09c60);
  if (session == current) {
    auto *object = background_first_object_00538b00();
    const auto row = selected_server_model_0055ab00();
    target->copy_rows_00543470(current_laps(object),
                               static_cast<std::uint32_t>(row));
  } else if (session >= 0 &&
             session < static_cast<std::int32_t>(
                           network::selected_session_mode_index_0055a6a0())) {
    auto *object = reinterpret_cast<BackgroundSessionLaps *>(
        background_first_object_00538b00());
    target->copy_rows_00543470(object->table_0053ab30(session), 0);
  } else {
    *output = nullptr;
    return;
  }
  *output = target;
}

// 0059E540. The last cache key is the signed AX result of 0055A690.
void __cdecl read_current_laps_0059e540(void **output, std::uint32_t) {
  if (!live_results_phase(game_background_phase_0055a5a0())) {
    *output = nullptr;
    return;
  }

  const auto track = background_track_key_0055a6f0();
  const auto session = static_cast<std::int32_t>(
      network::selected_session_mode_index_0055a6a0());
  const auto row = background_session_row_0055a6b0();
  const auto kind =
      static_cast<std::int16_t>(network::selected_double_mode_0055a690());
  volatile auto *keys = foreground_current_lap_keys_00e07b34;
  const bool merge = keys[0] == track && keys[1] == session && keys[2] == row &&
                     keys[3] == kind;
  if (!merge) {
    keys[0] = track;
    keys[1] = session;
    keys[2] = row;
    keys[3] = kind;
  }
  auto *source = current_laps(background_first_object_00538b00());
  auto *target = foreground_current_laps_00deeff0;
  if (merge)
    reinterpret_cast<network::RecordedGridView *>(target)->merge_rows_00543500(
        source);
  else
    reinterpret_cast<network::RecordedGridView *>(target)->copy_rows_00543470(
        source, 0);
  *output = target;
}

namespace {

struct Registration {
  const char *name;
  TaskStateRead read;
  TaskStateRelease release = nullptr;
};

// 007513B8..00751655. Only states 1 and 28 have release callbacks.
constexpr Registration gameStates[]{
    {"lockedstBGState", read_background_state_0059ddc0},
    {"lockedstNowView", read_current_view_00599a80,
     release_current_view_0059b2c0},
    {"lockedstWeekendInfo", read_weekend_info_0059deb0},
    {"lockedstPlayerInfo", read_player_info_0059def0},
    {"lockedstSessionInfo", read_session_info_0059df30},
    {"lockedstEntryList", read_entry_list_0059e160},
    {"lockedstCommQuality", read_connection_quality_0059e230},
    {"lockedstResults", read_results_0059e2a0},
    {"lockedstReplayWorldResults", read_replay_results_0059e310},
    {"lockedstStartingGrid", read_starting_grid_0059e410},
    {"lockedstPlayerLapTable", read_player_laps_0059e490},
    {"lockedstCurrentLapTable", read_current_laps_0059e540},
    {"lockedstReplayWorldLapTable", read_replay_laps_0059e360},
    {"lockedstOppsRelToPlayer", read_nearby_opponents_0059e610},
    {"lockedstWeatherInfo", read_weather_0059e820},
    {"lockedstTrackInfo", read_track_info_0059e7c0},
    {"lockedstReplayStateInfo", read_replay_state_0059e8d0},
    {"lockedstCtrlMapInfo", read_control_mapping_0059e960},
    {"lockedstSaveGameInfo", read_saved_game_info_0059ea90},
    {"lockedstNewspaperInfo", read_newspaper_0059eab0},
    {"lockedstCarTelemetry", read_car_telemetry_0059ee20},
    // Slot 21 publishes calibrated setup snapshots; the live overlay uses CRT
    // row 2421.
    {"lockedstCarSetup", read_car_setup_0059edd0},
    {"lockedstOutOfCarInfo", read_out_of_car_info_0059ef30},
    {"lockedstLevelMeters", read_audio_levels_0059f200},
    {"lockedstTrackTechInspection", read_track_inspection_0059eeb0},
    {"lockedstSpccText", read_spcc_text_0059eac0},
    {"lockedstBlackBoxInfo", read_black_box_0059eb00},
    {"lockedstPenaltyLogInfo", read_penalty_log_0059ed90},
    {"lockedstReplayActiveEditItems", read_replay_edits_00508be0,
     release_replay_edits_00508ee0},
    {"lockedstNewlyEjectedPlayers", read_ejected_players_0059dd10},
};
static_assert(sizeof(gameStates) / sizeof(gameStates[0]) == 30);

} // namespace

// 0059D9D0. Reset all 64 rows before publishing the 30 game states.
void __cdecl initialize_game_states_0059d9d0() {
  initialize_task_states_005f8b10();
  std::uint32_t index = 0;
  for (const auto &state : gameStates)
    register_task_state_005f8b50(index++, state.name, state.read,
                                 state.release);
}

// Main 0059DC30..0059DD0C. State 29 follows states 28 through zero.
void __cdecl destroy_game_states_0059dc30() {
  for (std::int32_t index = 28; index >= 0; --index)
    unregister_task_state_005f8b80(static_cast<std::uint32_t>(index));
  unregister_task_state_005f8b80(29);
}
} // namespace nr2003::core

#endif
