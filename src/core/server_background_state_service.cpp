#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "../menus/bff_tree.h"
#include "../network/rts_ring.h"
#include "../physics/track_material_profile.h"
#include "../runtime/rts.h"
#include "background_state_acquire.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

__declspec(dllimport) success __cdecl fileOpenRead(PapyFile **, const char *);

namespace nr2003::network {
std::uint32_t __fastcall read_recorded_grid_00544180(void *, void *, void *);
}

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
const std::uint8_t *__cdecl background_configuration_0055a190();
char *__cdecl player_profile_name_jump_00411960();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());

extern std::uint8_t rule_model_records_00acbaa0[];
void *__cdecl create_background_track_005bee30();
void *__cdecl create_background_session_005bef50();
void *__cdecl create_background_car_005bea70();

// Server 0059CFC0: shared secondary-pool exit callback.
__declspec(noinline) void __cdecl second_service_pool_exit_0059cfc0() {}

namespace {
template <class T>
const volatile T &read_field(const void *base, std::size_t offset) {
  return *reinterpret_cast<const volatile T *>(
      static_cast<const std::uint8_t *>(base) + offset);
}
template <class T> volatile T &field(void *base, std::size_t offset) {
  return *reinterpret_cast<volatile T *>(static_cast<std::uint8_t *>(base) +
                                         offset);
}

std::uint8_t *server_cell(std::uint32_t address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}
std::uint8_t *background_context() {
  return read_field<std::uint8_t *>(server_cell(0x00c07204), 0);
}

#pragma pack(push, 1)
struct ArchiveTree {
  volatile std::uint32_t count;
  void *sentinel_parent;
  void *sentinel_left;
  void *volatile root;
  void *sentinel_extra;
};
struct PhaseArchive {
  PersistentObject *pending;
  std::uint32_t stream;
  std::uint8_t direction;
  std::uint32_t state;
  std::uint8_t open;
  std::uint8_t owns_file;
  std::uint32_t next_key;
  std::uint32_t hash[0x1000];
  ArchiveTree first;
  ArchiveTree second;
};
#pragma pack(pop)
// Server 0059B340: after stack probing and saved registers, pending is ESP+C,
// archive ESP+10, hash ESP+1F, first tree ESP+401F and second tree ESP+4033.
NR_ASSERT_LAYOUT_32((offsetof(PhaseArchive, stream) == 4 &&
              offsetof(PhaseArchive, open) == 0xD), "");
NR_ASSERT_LAYOUT_32((offsetof(PhaseArchive, hash) == 0x13 &&
              offsetof(PhaseArchive, first) == 0x4013), "");
NR_ASSERT_LAYOUT_32((offsetof(PhaseArchive, second) == 0x4027 &&
              sizeof(PhaseArchive) == 0x403B), "");
NR_ASSERT_LAYOUT_32((sizeof(ArchiveTree) == 0x14 &&
              offsetof(ArchiveTree, root) == 0xC), "");

// 0059CE90 / 0059CF40.
void initialize_tree(ArchiveTree &tree) {
  tree.count = 0;
  tree.sentinel_parent = nullptr;
  tree.sentinel_left = &tree.sentinel_parent;
  tree.root = nullptr;
  tree.sentinel_extra = nullptr;
}

// Both native atexit targets contain only RET. Registration still updates the
// corresponding native guard and uses the dedicated CRT's exit stack.
void __cdecl archive_first_exit_00402c60() {}
void __cdecl archive_second_exit_00402c50() {}
using ExitCallback = void(__cdecl *)();

void destroy_archive_node(ArchiveTree &tree, void *node,
                          std::uint32_t subtree_guard, std::uint32_t node_guard,
                          ExitCallback callback, bool detach_root) {
  if (auto *left = read_field<void *>(node, 8))
    destroy_archive_node(tree, left, subtree_guard, subtree_guard, callback,
                         false);
  auto *right = read_field<void *>(node, 12);
  field<void *>(node, 8) = nullptr;
  if (right)
    destroy_archive_node(tree, right, subtree_guard, subtree_guard, callback,
                         false);
  field<void *>(node, 12) = nullptr;
  auto &guard = field<std::uint8_t>(server_cell(node_guard), 0);
  if ((guard & 1u) == 0) {
    guard = guard | 1u;
    register_exit_006c4a50(callback);
    if ((guard & 1u) == 0) {
      guard = guard | 1u;
      register_exit_006c4a50(callback);
    }
  }
  ::_memFree(node);
  const auto count = tree.count;
  if (detach_root)
    tree.root = nullptr;
  tree.count = count - 1u;
}

// 0056E320, 0056E3F0 and 0056E570. The two session words are integers;
// the trailing value is compared as a float, not by its serialized bits.
bool track_matches_0056e320(const std::uint8_t *actual,
                            const std::uint8_t *expected) {
  if (std::strcmp(reinterpret_cast<const char *>(actual),
                  reinterpret_cast<const char *>(expected)) != 0 ||
      std::strcmp(reinterpret_cast<const char *>(actual + 0x20),
                  reinterpret_cast<const char *>(expected + 0x20)) != 0)
    return false;
  const auto same_word = [actual, expected](std::size_t offset,
                                            std::uint32_t mask) {
    return ((read_field<std::uint32_t>(actual, offset) ^
             read_field<std::uint32_t>(expected, offset)) &
            mask) == 0;
  };
  if (!same_word(0x44, 0xffffffffu) || !same_word(0x48, 0x3fffffffU) ||
      !same_word(0x4c, 0x22ffffffu) || !same_word(0x54, 0xffffffffu) ||
      !same_word(0x58, 0xffffffffu))
    return false;
  if (read_field<std::int32_t>(actual, 0x67) !=
      read_field<std::int32_t>(expected, 0x67))
    return false;
  for (std::int32_t i = 0; i < read_field<std::int32_t>(actual, 0x67); ++i) {
    const std::size_t offset = 0x6B + 8u * i;
    if (read_field<std::uint16_t>(actual, offset) !=
            read_field<std::uint16_t>(expected, offset) ||
        read_field<std::uint16_t>(actual, offset + 2) !=
            read_field<std::uint16_t>(expected, offset + 2) ||
        read_field<float>(actual, offset + 4) !=
            read_field<float>(expected, offset + 4))
      return false;
  }
  return true;
}

// Server 005C3300; this caller consumes only AL and has no payload filter.
bool has_background_request_005c3300(std::uint8_t *context,
                                     std::uint8_t identifier) {
  auto *queue = context + 0xB6;
  for (int i = 0; auto *record = ::ringbufPeekNFromTail(queue, i); ++i) {
    if (read_field<std::uint8_t>(record, 0x21) == identifier)
      return true;
  }
  return false;
}

// Server 005C3270 (external) and the zero-payload case of 005C33C0
// (internal).
bool submit_empty_transfer(std::uint8_t *context, std::uint8_t identifier,
                           bool internal) {
  auto *queue = context + 0xB6;
  auto *record = ::ringbufHead(queue);
  if (!record)
    return false;
  if (internal)
    field<void *>(record, 0x14) = nullptr;
  for (std::size_t offset = 0; offset != 0x14; offset += 4)
    field<std::uint32_t>(record, offset) = 0;
  if (!internal)
    field<void *>(record, 0x14) = nullptr;
  field<std::uint32_t>(record, 0x18) = 0;
  field<std::uint32_t>(record, 0x1C) = interrupt_count_005f77e0();
  field<std::uint8_t>(record, 0x20) = 0;
  field<std::uint8_t>(record, 0x21) = identifier;
  const auto tag =
      static_cast<std::uint8_t>(read_field<std::uint8_t>(context, 0x5DE) + 1u);
  field<std::uint8_t>(context, 0x5DE) = tag;
  field<std::uint8_t>(record, 0x22) = tag;
  const auto pending = read_field<std::int32_t>(context, 0x2A);
  field<std::uint8_t>(record, 0x23) = internal;
  if (pending <= 0)
    field<std::int32_t>(context, 0x2A) = 1;
  ::ringbufAdvanceHead(queue, 1);
  return true;
}

// Server 0059CFD0 is the separate primary-pool callback.
void __cdecl first_service_pool_exit_0059cfd0() {}

void touch_service_pool(std::uint32_t address, ExitCallback callback) {
  auto &guard = field<std::uint8_t>(server_cell(address), 0);
  if ((guard & 1u) == 0) {
    guard = guard | 1u;
    register_exit_006c4a50(callback);
  }
}

void clear_service_tree(core::BackgroundStateServicePrefix *service,
                        std::size_t offset, std::uint32_t guard,
                        ExitCallback callback) {
  auto &count = field<std::int32_t>(service, offset);
  auto *sentinel = reinterpret_cast<menus::ResourceNodeBase *>(
      reinterpret_cast<std::uint8_t *>(service) + offset + 4);
  while (count > 0) {
    auto *root = read_field<menus::ResourceNodeBase *>(service, offset + 12);
    auto *node = root ? menus::bff_minimum_0045b2b0(root) : sentinel;
    PersistentObject::release(read_field<PersistentObject *>(node, 0x10));
    if (count == 0)
      break;
    menus::bff_successor_0045b280(node);
    count = static_cast<std::uint32_t>(count) - 1u;
    sentinel->remove_10012af0(node);
    field<void *>(node, 8) = nullptr;
    field<void *>(node, 12) = nullptr;
    field<void *>(node, 4) = nullptr;
    touch_service_pool(guard, callback);
    touch_service_pool(guard, callback);
    ::_memFree(node);
  }
}

struct SnapshotWriter {
  void __thiscall write_background_snapshots_0059b760(void *archive);
};

void __thiscall SnapshotWriter::write_background_snapshots_0059b760(
    void *archive_bytes) {
  auto *const archive = static_cast<Archive *>(archive_bytes);
  // ECX carries the service; the archive is the single stack argument.
  auto write_snapshot = [this, archive](std::size_t offset, void *snapshot) {
    field<void *>(this, offset) = snapshot;
    auto *pending = static_cast<PersistentObject *>(snapshot);
    if (!pending || archive->transferPersistentObject(&pending) != 0)
      return true;
    PersistentObject::release(read_field<PersistentObject *>(this, offset));
    field<void *>(this, offset) = nullptr;
    return false;
  };
  if (!write_snapshot(7, create_background_track_005bee30()) ||
      !write_snapshot(11, create_background_session_005bef50()))
    return;

  // 005BEBD0 copies the record and normalizes its reference at +4.
  for (unsigned lane = 0; lane != 48; ++lane) {
    const auto *record = rule_model_records_00acbaa0 + 0x2214u * lane;
    if (!read_field<std::uint8_t>(record, 0x59A) ||
        !read_field<std::uint8_t>(record, 0x59B))
      continue;
    auto *snapshot =
        static_cast<std::uint8_t *>(create_background_car_005bea70());
    if (!snapshot)
      return;
    std::memcpy(snapshot + 8, record, 0x2214);
    field<std::uint8_t>(snapshot, 0x221C) =
        read_field<std::uint32_t>(record, 4) != 0;
    auto *pending = reinterpret_cast<PersistentObject *>(snapshot);
    if (archive->transferPersistentObject(&pending) == 0) {
      PersistentObject::release(reinterpret_cast<PersistentObject *>(snapshot));
      return;
    }
  }
}
} // namespace

#pragma runtime_checks("", off)
namespace {
using Word = std::uint32_t;

// Separate native owners: prefix, then interior views at +10, +12 and +16.
alignas(4) const char background_file_name_literals_007503f4[] = "players\\"
                                                                 "\0\0.\0.svg";
alignas(4) const
    char background_replay_name_literals_00750408[] = "players\\"
                                                      "\0\0.\0.svg";
NR_ASSERT_LAYOUT_32((sizeof(background_file_name_literals_007503f4) == 17 &&
              sizeof(background_replay_name_literals_00750408) == 17), "");

Word terminated_name_bytes(Word source) {
  Word remaining = 0xffffffffu;
  do {
    const auto value = *reinterpret_cast<const volatile std::uint8_t *>(source);
    ++source;
    --remaining;
    if (value == 0)
      break;
  } while (remaining != 0);
  return 0xffffffffu - remaining;
}

void copy_terminated_name(Word destination, Word source) {
  std::uint8_t value;
  do {
    value = *reinterpret_cast<const volatile std::uint8_t *>(source);
    *reinterpret_cast<volatile std::uint8_t *>(destination) = value;
    ++source;
    ++destination;
  } while (value != 0);
}

void append_counted_name(Word destination, Word source) {
  const Word size = terminated_name_bytes(source);
  const Word end = destination + terminated_name_bytes(destination) - 1u;
  const Word whole_bytes = size & ~3u;
  __movsd(reinterpret_cast<unsigned long *>(end),
          reinterpret_cast<const unsigned long *>(source), size >> 2u);
  __movsb(reinterpret_cast<std::uint8_t *>(end + whole_bytes),
          reinterpret_cast<const std::uint8_t *>(source + whole_bytes),
          size & 3u);
}

__declspec(noinline) void build_background_names(const volatile Word *homes,
                                                 const char *literals) {
  const Word directory = homes[0];
  const Word filename = homes[1];
  field<std::uint8_t>(reinterpret_cast<void *>(directory), 0) = 0;
  field<std::uint8_t>(reinterpret_cast<void *>(filename), 0) = 0;

  const Word profile =
      nr::platform::ptr_to_u32(player_profile_name_jump_00411960());
  if (profile != 0) {
    const Word required = terminated_name_bytes(profile) + 7u;
    const Word capacity = homes[2] - 1u;
    if (static_cast<std::int32_t>(required) <
        static_cast<std::int32_t>(capacity)) {
      copy_terminated_name(directory, nr::platform::ptr_to_u32(literals));
      append_counted_name(directory, profile);
    }
  }

  const Word path = homes[4];
  const Word required = terminated_name_bytes(path) + 4u;
  const Word capacity = homes[3];
  if (static_cast<std::int32_t>(required) >=
      static_cast<std::int32_t>(capacity))
    return;

  copy_terminated_name(filename, path);
  const Word separator_at = filename + terminated_name_bytes(filename) - 1u;
  const auto separator = read_field<std::uint16_t>(literals, 10);
  field<std::uint16_t>(reinterpret_cast<void *>(separator_at), 0) = separator;
  const Word category =
      nr::platform::ptr_to_u32(series_category_name_0056bc00(-1));
  append_counted_name(filename, category);
  const Word extension_at = filename + terminated_name_bytes(filename) - 1u;
  const auto suffix = read_field<Word>(literals, 12);
  field<Word>(reinterpret_cast<void *>(extension_at), 0) = suffix;
  const auto tail = read_field<std::uint8_t>(literals, 16);
  field<std::uint8_t>(reinterpret_cast<void *>(extension_at + 4u), 0) = tail;
}
} // namespace

#pragma optimize("", off)
// Server 0059C4A0 and 0059C5A0 use the caller's original argument homes.
__declspec(noinline) void __cdecl
build_background_file_names_0059c4a0(char *, char *, std::int32_t, std::int32_t,
                                     const char *) {
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  build_background_names(homes, background_file_name_literals_007503f4);
}

__declspec(noinline) void __cdecl
build_background_replay_names_0059c5a0(char *, char *, std::int32_t,
                                       std::int32_t, const char *) {
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  build_background_names(homes, background_replay_name_literals_00750408);
}
#pragma optimize("", on)

// Server 0059C8E0: fill the borrowed header before publishing its pointer and
// size.
__declspec(noinline) std::uintptr_t __cdecl
local_background_header_0059c8e0(void **, std::uint32_t *) {
  using Word = std::uint32_t;
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  auto *const header = server_cell(0x00DA28C0);
  auto *const blob = server_cell(0x00DA8B48);
  const Word players = read_field<Word>(blob, 4);
  const Word flags = read_field<Word>(blob, 0);
  field<Word>(header, 4) = players;
  const Word drivers = read_field<Word>(blob, 12);
  const Word opponents = read_field<Word>(blob, 8);
  field<Word>(header, 0) = flags;
  field<Word>(header, 12) = drivers;
  const Word output = homes[0];
  field<Word>(header, 8) = opponents;
  const Word size_output = homes[1];
  field<Word>(header, 16) = nr::platform::ptr_to_u32(blob + 0x10);
  const Word rows = nr::platform::ptr_to_u32(blob + 189);
  field<Word>(header, 20) = rows;
  const Word driver_end = rows + 175u * drivers;
  field<Word>(header, 24) = driver_end;
  field<Word>(reinterpret_cast<void *>(output), 0) =
      nr::platform::ptr_to_u32(header);
  field<Word>(reinterpret_cast<void *>(size_output), 0) = 28;
  return driver_end;
}

// Server 0059C950: publish the borrowed blob before reading its counts.
__declspec(noinline) std::uintptr_t __cdecl
local_background_file_data_0059c950(void **, std::uint32_t *) {
  using Word = std::uint32_t;
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  auto *const blob = server_cell(0x00DA8B48);
  const Word output = homes[0];
  field<Word>(reinterpret_cast<void *>(output), 0) =
      nr::platform::ptr_to_u32(blob);
  const Word players = read_field<Word>(blob, 4);
  const Word drivers = read_field<Word>(blob, 12);
  const Word driver_bytes = 175u * drivers;
  const Word size = 189u + 520u * players + driver_bytes;
  const Word size_output = homes[1];
  field<Word>(reinterpret_cast<void *>(size_output), 0) = size;
  return driver_bytes;
}

bool __cdecl in_background_005f8380();
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void *,
                                                void *);
void __cdecl read_background_driver_action_00574be0(void *, void *);
int __cdecl read_background_driver_chunk_00574c50(void *, unsigned long,
                                                  unsigned long, long,
                                                  PapyFile *);
std::uint32_t __cdecl read_opponent_names_0048d890(void *, std::int32_t,
                                                   std::uint32_t);

// Server 0074E688. Writable RTS parse table.
static piffParseList driver_parse_table_0074e688[1]{
    {0x44524E54u, read_background_driver_chunk_00574c50}};
NR_ASSERT_LAYOUT_32((sizeof(driver_parse_table_0074e688) == 8), "");

// Server 00574B60. Write the count before reloading the status home.
__declspec(noinline) __declspec(safebuffers) std::uint32_t __cdecl
read_background_driver_list_00574b60(std::uint32_t *, void *, std::uint32_t,
                                     void *) {
  using Word = std::uint32_t;
  auto *homes = static_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word destination = homes[1];
  const Word capacity = homes[2];
  const Word file = homes[3];
  Word packet[4]{0, destination, capacity, file};
  auto *status = const_cast<Word *>(homes + 1);
  if (in_background_005f8380()) {
    request_foreground_action_005f74b0(read_background_driver_action_00574be0,
                                       status, packet);
  } else {
    read_background_driver_action_00574be0(status, packet);
  }
  const Word output = homes[0];
  const Word count = packet[0];
  *reinterpret_cast<volatile Word *>(output) = count;
  return homes[1];
}

// Server 00574BE0. Peek overwrites the second home, not the saved packet.
__declspec(noinline) __declspec(safebuffers) void __cdecl
read_background_driver_action_00574be0(void *, void *) {
  using Word = std::uint32_t;
  auto *homes =
      static_cast<volatile unsigned long *>(_AddressOfReturnAddress()) + 1;
  const Word packet = homes[1];
  const Word file = *reinterpret_cast<const volatile Word *>(packet + 12u);
  long size;
  unsigned long version;
  const auto peeked =
      ::piffPeekChunkHeader(const_cast<unsigned long *>(homes + 1), &version,
                            &size, reinterpret_cast<PapyFile *>(file));
  Word status = 0;
  if (peeked != 0 && homes[1] == 0x44524C53u) {
    const Word current_file =
        *reinterpret_cast<const volatile Word *>(packet + 12u);
    status = ::piffParseContainer(
                 reinterpret_cast<void *>(packet), driver_parse_table_0074e688,
                 1, reinterpret_cast<PapyFile *>(current_file)) != 0
                 ? 1u
                 : 0u;
  }
  const Word output = homes[0];
  *reinterpret_cast<volatile Word *>(output) = status;
}

// Server 00574C50. Header outputs alias three actual homes.
__declspec(noinline) __declspec(safebuffers) int __cdecl
read_background_driver_chunk_00574c50(void *, unsigned long, unsigned long,
                                      long, PapyFile *) {
  using Word = std::uint32_t;
  auto *homes =
      static_cast<volatile unsigned long *>(_AddressOfReturnAddress()) + 1;
  auto *file = reinterpret_cast<PapyFile *>(homes[4]);
  const auto header = ::piffReadChunkHeader(
      const_cast<unsigned long *>(homes + 1),
      const_cast<unsigned long *>(homes + 2),
      reinterpret_cast<long *>(const_cast<unsigned long *>(homes + 3)), file);
  if (header == 0 || homes[1] != 0x44524E54u || homes[3] != 175u)
    return 0;
  alignas(4) std::uint8_t record[175];
  if (::_fileReadExact(file, record, 175u) == 0)
    return 0;
  const auto index =
      *reinterpret_cast<const volatile std::int32_t *>(record + 168u);
  if (index < 0 || index >= 48)
    return 0;
  const Word packet = homes[0];
  const Word count = *reinterpret_cast<const volatile Word *>(packet);
  const Word capacity = *reinterpret_cast<const volatile Word *>(packet + 8u);
  if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity))
    return 0;
  const Word base = *reinterpret_cast<const volatile Word *>(packet + 4u);
  const Word output = base + count * 175u;
  __movsd(reinterpret_cast<unsigned long *>(output),
          reinterpret_cast<const unsigned long *>(record), 43u);
  const auto tail =
      *reinterpret_cast<const volatile std::uint16_t *>(record + 172u);
  *reinterpret_cast<volatile std::uint16_t *>(output + 172u) = tail;
  const auto last =
      *reinterpret_cast<const volatile std::uint8_t *>(record + 174u);
  *reinterpret_cast<volatile std::uint8_t *>(output + 174u) = last;
  const Word current_count = *reinterpret_cast<const volatile Word *>(packet);
  *reinterpret_cast<volatile Word *>(packet) = current_count + 1u;
  return 1;
}

// Server 00594CA0. Normalize the full RTS status to 0 or 1.
__declspec(noinline) std::uint32_t __cdecl
read_player_result_record_00594ca0(void *, void *) {
  const auto *homes =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  auto *file = reinterpret_cast<PapyFile *>(homes[1]);
  auto *output = reinterpret_cast<void *>(homes[0]);
  return ::piffReadChunk(output, 0x52455320ul, 0, 0x208, file) != 0;
}

// Server 0048D890. Read the low option byte only after the counted records.
__declspec(noinline) std::uint32_t __cdecl
read_opponent_names_0048d890(void *, std::int32_t, std::uint32_t) {
  using Word = std::uint32_t;
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const auto count = static_cast<std::int32_t>(homes[1]);
  auto *file = reinterpret_cast<void *>(homes[0]);
  std::int32_t index = 0;
  if (count > 0) {
    Word record = nr::platform::ptr_to_u32(server_zero_state_00760000 +
                                         (0x008c9d30u - 0x00760000u));
    do {
      if (read_player_result_record_00594ca0(reinterpret_cast<void *>(record),
                                             file) == 0)
        return 0;
      ++index;
      record += 0x209u;
    } while (index < count);
  }
  const auto optional =
      *reinterpret_cast<const volatile std::uint8_t *>(homes + 2);
  if (optional != 0 &&
      read_player_result_record_00594ca0(
          server_zero_state_00760000 + (0x008c9728u - 0x00760000u), file) == 0)
    return 0;
  return 1;
}

// Server 0048D820. Forward the original homes after a full-word store.
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __cdecl
read_background_opponent_names_0048d820(void *file, std::int32_t count,
                                        std::uint32_t optional) {
  auto *home = static_cast<volatile std::uint32_t *>(&optional);
  const auto flag = *home;
  *home = flag;
  return read_opponent_names_0048d890(file, count, optional);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// Server 0059C6D0: read the save header from the open file.
__declspec(noinline) std::uint32_t __cdecl
read_background_header_0059c6d0(void *, PapyFile *) {
  auto *const homes =
      static_cast<void *const volatile *>(_AddressOfReturnAddress()) + 1;
  auto *const file = static_cast<PapyFile *>(homes[1]);
  auto *const output = homes[0];
  return ::piffReadChunk(output, 0x5356474d, 0, 0x30, file) != 0;
}

// Server 0059C770..0059C7E4. Reread the file for each record and both homes for
// the optional tail.
__declspec(noinline) std::uint32_t __cdecl
read_background_player_records_0059c770(void *, std::int32_t, void *, void *) {
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  auto *const header = reinterpret_cast<const void *>(homes[2]);
  auto count = read_field<std::int32_t>(header, 0x28);
  Word index = 0;
  if (count > 0) {
    Word record = homes[0];
    const auto limit = static_cast<std::int32_t>(homes[1]);
    do {
      if (static_cast<std::int32_t>(index) >= limit)
        break;
      auto *const file = reinterpret_cast<void *>(homes[3]);
      if (read_player_result_record_00594ca0(reinterpret_cast<void *>(record),
                                             file) == 0)
        return 0;
      count = read_field<std::int32_t>(header, 0x28);
      ++index;
      record += 0x208u;
    } while (static_cast<std::int32_t>(index) < count);
  }
  if (read_field<Word>(header, 0x2C) != 0) {
    auto *const file = reinterpret_cast<void *>(homes[3]);
    const Word records = homes[0];
    if (read_player_result_record_00594ca0(
            reinterpret_cast<void *>(records + index * 0x208u), file) == 0)
      return 0;
  }
  return 1;
}

// Server 0059C840..0059C88C. Save the file once but reread the signed limit.
__declspec(noinline) std::uint32_t __cdecl
read_background_result_records_0059c840(void *, std::int32_t, void *, void *) {
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  auto *const header = reinterpret_cast<const void *>(homes[2]);
  auto count = read_field<std::int32_t>(header, 0x28);
  Word index = 0;
  if (count > 0) {
    Word record = homes[0];
    auto *const file = reinterpret_cast<void *>(homes[3]);
    record += 4u;
    do {
      if (static_cast<std::int32_t>(index) >=
          static_cast<std::int32_t>(homes[1]))
        break;
      if (network::read_recorded_grid_00544180(reinterpret_cast<void *>(record),
                                               nullptr, file) == 0)
        return 0;
      count = read_field<std::int32_t>(header, 0x28);
      ++index;
      record += 0x1054u;
    } while (static_cast<std::int32_t>(index) < count);
  }
  return 1;
}

// Server 0056E210: the peek writes the chunk tag into the incoming file slot.
__declspec(noinline) std::uint32_t __cdecl
read_weekend_configuration_0056e210(void *, PapyFile *) {
  auto *const homes =
      static_cast<volatile unsigned long *>(_AddressOfReturnAddress()) + 1;
  unsigned long version;
  long size;
  auto *const file = reinterpret_cast<PapyFile *>(homes[1]);
  if (::piffPeekChunkHeader(const_cast<unsigned long *>(homes + 1), &version,
                            &size, file) != 1 ||
      homes[1] != 0x574b4e46 || version != 0 || size != 0xad)
    return 0;
  auto *const output = reinterpret_cast<void *>(homes[0]);
  field<std::uint8_t>(output, 0xab) = 0;
  field<std::uint8_t>(output, 0xac) = 1;
  return ::piffReadChunk(output, 0x574b4e46, 0, 0xad, file) != 0;
}

namespace {
alignas(4) char background_savegame_directory_007503e8[] = "savegame";

struct NamedBackgroundRead {
  Word status;
  char directory[64];
  char filename[64];
  void *volatile configuration;
};
NR_ASSERT_LAYOUT_32((sizeof(NamedBackgroundRead) == 0x88 &&
              offsetof(NamedBackgroundRead, status) == 0 &&
              offsetof(NamedBackgroundRead, directory) == 4 &&
              offsetof(NamedBackgroundRead, filename) == 0x44 &&
              offsetof(NamedBackgroundRead, configuration) == 0x84), "");
} // namespace

#pragma runtime_checks("", off)
// Server 0059C140. Only failures after open take the cleanup close.
__declspec(noinline) __declspec(safebuffers) void __cdecl
read_background_file_action_0059c140(void *, void *) {
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  Word directory;
  PapyFile *volatile file;
  Word status = 0;
  if (::fileChDir(::fileGetHomeDir()) == 0)
    goto write_status;
  directory = homes[1];
  if (::fileChDir(reinterpret_cast<const char *>(directory)) == 0 ||
      ::fileChDir(background_savegame_directory_007503e8) == 0)
    goto write_status;
  if (::fileOpenRead(const_cast<PapyFile **>(&file),
                     reinterpret_cast<const char *>(directory + 0x40u)) == 0)
    goto write_status;

  {
    auto *const header = server_cell(0x00DA28DC);
    if (read_background_header_0059c6d0(header, file) == 0 ||
        read_weekend_configuration_0056e210(server_cell(0x00DA8B58), file) == 0)
      goto close_failed_read;

    auto *const driver_count =
        reinterpret_cast<Word *>(server_cell(0x00DA8B54));
    auto *const driver_records = server_cell(0x00DA8C05);
    if (read_background_driver_list_00574b60(driver_count, driver_records,
                                             0x3318u, file) == 0)
      goto close_failed_read;
    const Word drivers = *static_cast<volatile Word *>(driver_count);
    auto *const player_file = file;
    const Word players =
        nr::platform::ptr_to_u32(driver_records) + 175u * drivers;
    if (read_background_player_records_0059c770(
            reinterpret_cast<void *>(players), 9, header, player_file) == 0)
      goto close_failed_read;

    const Word optional = read_field<Word>(server_cell(0x00DA2908), 0);
    const auto count = read_field<std::int32_t>(server_cell(0x00DA2904), 0);
    auto *const opponent_file = file;
    if (read_background_opponent_names_0048d820(opponent_file, count,
                                                optional != 0) == 0)
      goto close_failed_read;

    auto *const result_file = file;
    auto *const result_home =
        reinterpret_cast<Word *const volatile *>(directory + 0x80u);
    if (read_background_result_records_0059c840(*result_home, 9, header,
                                                result_file) == 0)
      goto close_failed_read;

    const Word flags = read_field<Word>(server_cell(0x00DA8BA4), 0);
    const Word opponents = read_field<Word>(server_cell(0x00DA2908), 0);
    field<Word>(server_cell(0x00DA8B50), 0) = opponents;
    field<Word>(server_cell(0x00DA8BA4), 0) = flags | 0x800u;
    const Word configuration = read_field<Word>(server_cell(0x00DA2900), 0);
    field<Word>(server_cell(0x00DA8B48), 0) = configuration;
    const Word player_count = read_field<Word>(server_cell(0x00DA2904), 0);
    field<Word>(server_cell(0x00DA8B4C), 0) = player_count;
    *static_cast<volatile Word *>(*result_home) = player_count;
    if (::fileClose(file) != 0) {
      status = 1;
      goto write_status;
    }
  }
close_failed_read:
  ::fileClose(file);
write_status:
  *reinterpret_cast<volatile Word *>(homes[0]) = status;
}

// Server 0059C2E0 and 0059C330. The callback borrows the whole selector frame.
__declspec(noinline) __declspec(safebuffers) std::uint32_t __cdecl
prepare_named_background_file_0059c2e0(const char *) {
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const auto *path = reinterpret_cast<const char *>(homes[0]);
  NamedBackgroundRead packet;
  build_background_file_names_0059c4a0(packet.directory, packet.filename, 64,
                                       64, path);
  packet.configuration = server_cell(0x00DA2918);
  request_foreground_action_005f74b0(read_background_file_action_0059c140,
                                     &packet.status, packet.directory);
  return static_cast<const volatile Word &>(packet.status);
}

__declspec(noinline) __declspec(safebuffers) std::uint32_t __cdecl
prepare_named_background_replay_0059c330(const char *) {
  const auto *homes =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const auto *path = reinterpret_cast<const char *>(homes[0]);
  NamedBackgroundRead packet;
  build_background_replay_names_0059c5a0(packet.directory, packet.filename, 64,
                                         64, path);
  packet.configuration = server_cell(0x00DA2918);
  request_foreground_action_005f74b0(read_background_file_action_0059c140,
                                     &packet.status, packet.directory);
  return static_cast<const volatile Word &>(packet.status);
}
#pragma runtime_checks("", restore)

void __fastcall
clear_background_state_0059b5f0(core::BackgroundStateServicePrefix *service) {
  const unsigned offsets[] = {7, 11, 0x37, 0x3B};
  for (const auto offset : offsets) {
    if (auto *snapshot = read_field<void *>(service, offset)) {
      PersistentObject::release(static_cast<PersistentObject *>(snapshot));
      field<void *>(service, offset) = nullptr;
    }
  }
  clear_service_tree(service, 0xF, 0x00fa8c36,
                     first_service_pool_exit_0059cfd0);
  clear_service_tree(service, 0x23, 0x00fa8c35,
                     second_service_pool_exit_0059cfc0);
  if (auto *name = read_field<void *>(service, 3)) {
    ::_memFree(name);
    field<void *>(service, 3) = nullptr;
  }
  field<std::uint8_t>(service, 0) = 0;
  field<std::uint8_t>(service, 1) = 0;
  field<std::uint8_t>(service, 2) = 0;
  submit_empty_transfer(background_context(), 8, true);
}

// Dedicated 0059B340..0059B52A. Its caller already gates on background phase
// five.
void __fastcall update_background_state_phase_five_0059b340(
    core::BackgroundStateServicePrefix *service) {
  const bool writing = read_field<std::uint8_t>(service, 0) != 0;
  if (!writing && (read_field<std::uint8_t>(service, 1) == 0 ||
                   read_field<std::uint8_t>(service, 2) != 0))
    return;
  if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0)
    return;

  PhaseArchive packet;
  packet.stream = 0;
  packet.direction = 0;
  packet.state = 0;
  packet.open = 0;
  packet.owns_file = 1;
  packet.next_key = 1;
  std::memset(packet.hash, 0, sizeof(packet.hash));
  initialize_tree(packet.first);
  initialize_tree(packet.second);
  auto *archive = reinterpret_cast<Archive *>(&packet.stream);
  if (archive->OpenArchive(read_field<const char *>(service, 3),
                           writing ? Archive::write : Archive::read) == 1) {
    bool clear = true;
    if (writing) {
      reinterpret_cast<SnapshotWriter *>(service)
          ->write_background_snapshots_0059b760(archive);
      archive->CloseArchive();
    } else {
      do {
        packet.pending = nullptr;
      } while (archive->transferPersistentObject(&packet.pending) == 1);
      field<std::uint8_t>(service, 2) = 1;
      archive->CloseArchive();
      if (auto *track = read_field<const std::uint8_t *>(service, 7)) {
        if (track_matches_0056e320(track + 8,
                                   background_configuration_0055a190()) &&
            !has_background_request_005c3300(background_context(), 0xD3)) {
          clear = !submit_empty_transfer(background_context(), 0xD3, false);
        }
      }
    }
    if (clear)
      clear_background_state_0059b5f0(service);
  }
  if (read_field<std::uint8_t>(archive, 9) != 0)
    archive->CloseArchive();
  reinterpret_cast<ArchiveHashTable *>(packet.hash)->freeTable();
  if (auto *root = packet.second.root) {
    destroy_archive_node(packet.second, root, 0x00fa19b5, 0x00fa192b,
                         archive_second_exit_00402c50, false);
    packet.second.root = nullptr;
  }
  packet.second.count = 0;
  packet.second.root = nullptr;
  if (auto *root = packet.first.root)
    destroy_archive_node(packet.first, root, 0x00fa19b6, 0x00fa192c,
                         archive_first_exit_00402c60, true);
  packet.first.root = nullptr;
  packet.first.count = 0;
}
} // namespace nr2003::server
