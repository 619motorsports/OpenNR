#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "network/recording_playback_reset.h"
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts.h"

namespace nr2003::server {
bool __cdecl in_background_005f8380();
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void *,
                                                void *);
} // namespace nr2003::server

#define GRID_ARCHIVE_ENTRY read_recorded_grid_00544180
#define GRID_ARCHIVE_ACTION read_recorded_grid_action_005441e0
#define GRID_ARCHIVE_BODY read_recorded_grid_body_005440f0
#define GRID_ARCHIVE_CHUNK_BODY read_recorded_grid_chunk_body_00544200
#define GRID_ARCHIVE_NOINLINE __declspec(noinline) __declspec(safebuffers)

namespace nr2003::network {
void __cdecl GRID_ARCHIVE_ACTION(void *, void *);
void __fastcall GRID_ARCHIVE_BODY(void *, void *, void *, void *);
std::uint32_t __fastcall GRID_ARCHIVE_CHUNK_BODY(void *, void *, std::uint32_t,
                                                 std::uint32_t, std::int32_t,
                                                 void *);
int __cdecl read_recorded_grid_chunk_005442a0(void *, unsigned long,
                                              unsigned long, long,
                                              ::PapyFile *);

// Server 0074B8C4: one writable LPRO parse entry.
static piffParseList recorded_grid_parse_table_0074b8c4[1]{
    {0x4C50524Fu, read_recorded_grid_chunk_005442a0}};
NR_ASSERT_LAYOUT_32((sizeof(recorded_grid_parse_table_0074b8c4) == 8), "");
} // namespace nr2003::network
#else
#include "core/background_configuration_file.h"
#include "core/game_background.h"
#include "core/game_server_configuration.h"
#include "core/game_server_model_updates.h"
#include "core/game_server_session_configure.h"
#include "core/game_server_session_step.h"
#include "core/player_directory.h"
#include "core/profile_series.h"
#include "core/series_flag.h"
#include "core/task_scheduler.h"
#include "graphics/main_model_render_update.h"
#include "network/communication.h"
#include "network/record_controller_finish.h"
#include "network/recording_result_state.h"
#include "network/session_activation.h"
#include "network/session_transfer_external.h"
#include "physics/model_damage_totals.h"
#include "physics/rts_piff_read.h"
#include "physics/rts_piff_read_chunk.h"
#include "physics/track_path_file.h"

#define GRID_ARCHIVE_ENTRY read_recorded_grid_00544670
#define GRID_ARCHIVE_ACTION read_recorded_grid_action_005446d0
#define GRID_ARCHIVE_BODY read_recorded_grid_body_005445e0
#define GRID_ARCHIVE_CHUNK_BODY read_recorded_grid_chunk_body_005446f0
#define GRID_ARCHIVE_NOINLINE __declspec(noinline)

namespace nr2003::network {
std::uint32_t __cdecl read_recorded_grid_chunk_00544790(void *, std::uint32_t,
                                                        std::uint32_t,
                                                        std::int32_t, void *);

// Main 0074C85C: one writable LPRO parse entry.
static nr::physics::RtsPiffParseEntry recorded_grid_parse_table_0074c85c[1]{
    {0x4C50524Fu, read_recorded_grid_chunk_00544790}};
NR_ASSERT_LAYOUT_32((sizeof(recorded_grid_parse_table_0074c85c) == 8), "");
} // namespace nr2003::network
#endif

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
using GridArchiveFile = ::PapyFile;
using GridArchiveWord = unsigned long;
using GridArchiveSize = long;
#else
using GridArchiveFile = void;
using GridArchiveWord = std::uint32_t;
using GridArchiveSize = std::int32_t;
#endif
} // namespace

#pragma runtime_checks("", off)

// Main 00544670 / Server 00544180. Foreground uses the home address; background
// copies its value.
namespace nr2003::network {
#if defined(NR2003_SERVER_FOREGROUND)
#pragma optimize("gty", on)
#else
#pragma optimize("", off)
#endif
GRID_ARCHIVE_NOINLINE std::uint32_t __fastcall
GRID_ARCHIVE_ENTRY(void *object, void *, void *) {
  using Word = std::uint32_t;
  auto *const home =
      reinterpret_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  Word packet[3];
#if defined(NR2003_SERVER_FOREGROUND)
  if (server::in_background_005f8380()) {
#else
  if (core::in_background_005f8870()) {
#endif
    const Word input = home[0];
#if defined(NR2003_SERVER_FOREGROUND)
    static_cast<volatile Word *>(packet)[2] = nr::platform::ptr_to_u32(object);
    static_cast<volatile Word *>(packet)[1] = input;
    server::request_foreground_action_005f74b0(GRID_ARCHIVE_ACTION, packet,
                                               packet + 1);
#else
    packet[2] = nr::platform::ptr_to_u32(object);
    packet[1] = input;
    core::request_foreground_action_005f79a0(GRID_ARCHIVE_ACTION, packet,
                                             packet + 1);
#endif
  } else {
    GRID_ARCHIVE_BODY(object, nullptr, packet, const_cast<Word *>(home));
  }
  return *reinterpret_cast<const volatile Word *>(packet);
}
#pragma optimize("", on)
} // namespace nr2003::network

// Main 005446D0 / Server 005441E0. Read second home before first, then both
// payload words.
namespace nr2003::network {
#if defined(NR2003_SERVER_FOREGROUND)
#pragma optimize("gty", on)
#else
#pragma optimize("", off)
#endif
GRID_ARCHIVE_NOINLINE void __cdecl GRID_ARCHIVE_ACTION(void *, void *) {
  using Word = std::uint32_t;
  const auto *homes =
      reinterpret_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word payload = homes[1];
  const Word output = homes[0];
  const Word input = *reinterpret_cast<const volatile Word *>(payload);
  const Word object = *reinterpret_cast<const volatile Word *>(payload + 4u);
  GRID_ARCHIVE_BODY(
      reinterpret_cast<void *>(object), reinterpret_cast<void *>(output),
      reinterpret_cast<void *>(output), reinterpret_cast<void *>(input));
}
#pragma optimize("", on)
} // namespace nr2003::network

// Main 005445E0 / Server 005440F0. Reload the original output home after all
// callbacks.
namespace nr2003::network {
#if defined(NR2003_SERVER_FOREGROUND)
#pragma optimize("gty", on)
#else
#pragma optimize("", off)
#endif
GRID_ARCHIVE_NOINLINE void __fastcall GRID_ARCHIVE_BODY(void *object, void *,
                                                        void *, void *) {
  using Word = std::uint32_t;
  auto *const homes =
      reinterpret_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  auto *const view = static_cast<RecordedGridView *>(object);
  view->reset_00544240();
  const Word file_cell = homes[1];
  volatile GridArchiveWord header[3];
  const Word file = *reinterpret_cast<const volatile Word *>(file_cell);
#if defined(NR2003_SERVER_FOREGROUND)
  if (::piffPeekChunkHeader(
#else
  if (nr::physics::rts_piff_peek_1000d4c0(
#endif
          const_cast<GridArchiveWord *>(header),
          const_cast<GridArchiveWord *>(header + 2),
          reinterpret_cast<GridArchiveSize *>(
              const_cast<GridArchiveWord *>(header + 1)),
          reinterpret_cast<GridArchiveFile *>(file)) != 0 &&
      header[0] == 0x4C505442u) {
    view->clear_00543410();
    const Word current_file =
        *reinterpret_cast<const volatile Word *>(file_cell);
#if defined(NR2003_SERVER_FOREGROUND)
    if (::piffParseContainer(view, recorded_grid_parse_table_0074b8c4, 1,
                             reinterpret_cast<::PapyFile *>(current_file)) !=
        0) {
#else
    if (nr::physics::rts_piff_parse_1000d630(
            view, recorded_grid_parse_table_0074c85c, 1,
            reinterpret_cast<void *>(current_file)) != 0) {
#endif
      view->recompute_005442c0();
      const Word output = homes[0];
      *reinterpret_cast<volatile Word *>(output) = 1;
      return;
    }
  }
  const Word output = homes[0];
  *reinterpret_cast<volatile Word *>(output) = 0;
}
#pragma optimize("", on)
} // namespace nr2003::network

// Main 00544790 / Server 005442A0. Retain the native callback homes.
namespace nr2003::network {
#if defined(NR2003_SERVER_FOREGROUND)
int __cdecl
read_recorded_grid_chunk_005442a0(void *object, unsigned long arg1,
                                  unsigned long arg2, long arg3,
                                  ::PapyFile *file) {
  return static_cast<int>(GRID_ARCHIVE_CHUNK_BODY(
      object, nullptr, static_cast<std::uint32_t>(arg1),
      static_cast<std::uint32_t>(arg2), static_cast<std::int32_t>(arg3), file));
}
#else
std::uint32_t __cdecl
read_recorded_grid_chunk_00544790(void *object, std::uint32_t arg1,
                                  std::uint32_t arg2, std::int32_t arg3,
                                  void *file) {
  return GRID_ARCHIVE_CHUNK_BODY(object, nullptr, arg1, arg2, arg3, file);
}
#endif
} // namespace nr2003::network

// Main 005446F0 / Server 00544200. The four original homes are backend output
// cells.
namespace nr2003::network {
#if defined(NR2003_SERVER_FOREGROUND)
#pragma optimize("gty", on)
#else
#pragma optimize("", off)
#endif
GRID_ARCHIVE_NOINLINE std::uint32_t __fastcall
GRID_ARCHIVE_CHUNK_BODY(void *object, void *, std::uint32_t, std::uint32_t,
                        std::int32_t, void *) {
  using Word = GridArchiveWord;
  auto *const homes =
      reinterpret_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  auto *const file = reinterpret_cast<GridArchiveFile *>(homes[3]);
  const Word self = nr::platform::ptr_to_u32(object);
  const Word row_bytes = *reinterpret_cast<const volatile Word *>(self + 4u)
                         << 2;
#if defined(NR2003_SERVER_FOREGROUND)
  if (::piffReadChunkHeader(
#else
  if (nr::physics::rts_piff_header_1000d530(
#endif
          const_cast<Word *>(homes), const_cast<Word *>(homes + 1),
          reinterpret_cast<GridArchiveSize *>(const_cast<Word *>(homes + 2)),
          file) == 0)
    return 0;
#if defined(NR2003_SERVER_FOREGROUND)
  if (::_fileReadInt32(
          file, reinterpret_cast<long *>(const_cast<Word *>(homes + 3))) == 0)
#else
  if (nr::physics::rts_file_read_int32_10006780(
          file, const_cast<Word *>(homes + 3)) == 0)
#endif
    return 0;
  const Word payload = homes[2];
  const Word index = homes[3];
  const Word count = *reinterpret_cast<const volatile Word *>(self);
  const Word remaining = payload - 4u;
  homes[2] = remaining;
  if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(count))
    return 0;
  const Word bytes = static_cast<std::int32_t>(remaining) <
                             static_cast<std::int32_t>(row_bytes)
                         ? remaining
                         : row_bytes;
  const Word stride = *reinterpret_cast<const volatile Word *>(self + 4u);
  const Word base = *reinterpret_cast<const volatile Word *>(self + 12u);
  const Word destination = base + 4u * (stride * index);
#if defined(NR2003_SERVER_FOREGROUND)
  if (::_fileReadExact(file, reinterpret_cast<void *>(destination), bytes) == 0)
    return 0;
#else
  if (core::file_read_exact_005cfdb6(reinterpret_cast<core::PapyFile *>(file),
                                     reinterpret_cast<void *>(destination),
                                     bytes) == 0)
    return 0;
#endif
  const Word unread = homes[2];
  if (static_cast<std::int32_t>(unread) >
          static_cast<std::int32_t>(row_bytes) &&
#if defined(NR2003_SERVER_FOREGROUND)
      ::fileSeekFromCurrent(file, static_cast<long>(unread - row_bytes)) == 0)
    return 0;
#else
      nr::physics::rts_file_seek_current_10006800(
          file, static_cast<std::int32_t>(unread - row_bytes)) == 0)
    return 0;
#endif
  return 1;
}
#pragma optimize("", on)
} // namespace nr2003::network

#pragma runtime_checks("", restore)

#undef GRID_ARCHIVE_ENTRY
#undef GRID_ARCHIVE_ACTION
#undef GRID_ARCHIVE_BODY
#undef GRID_ARCHIVE_CHUNK_BODY
#undef GRID_ARCHIVE_NOINLINE
