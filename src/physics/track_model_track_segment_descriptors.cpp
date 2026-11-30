#include "../core/crt_x87_acos.h"
#include "../graphics/renderer_clone_methods.h"
#include "../runtime/rts.h"
#include "../runtime/rts_startup.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"

#if !defined(NR2003_SERVER_FOREGROUND)
#include "track_initialization.h"
#endif

#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const double track_constant_006e8808;
extern const double game_expiration_threshold_006e94b0;
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
namespace nr::physics {
#endif

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::address;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto initialize_track_base = initialize_renderer_object_005d8710;
constexpr auto dispose_track_base = dispose_renderer_object_005d8730;
constexpr auto describe_track_base = describe_renderer_object_005d87d0;
constexpr auto query_track_base = query_renderer_object_005d87f0;
constexpr auto copy_track_base = copy_renderer_object_data_005d8800;
constexpr auto archive_track_base = archive_renderer_object_005dfe10;
#else
constexpr auto initialize_track_base =
    nr2003::menus::initialize_renderer_object_005d8c00;
constexpr auto dispose_track_base =
    nr2003::menus::dispose_renderer_object_005d8c20;
constexpr auto describe_track_base =
    nr2003::menus::describe_renderer_object_005d8cc0;
constexpr auto query_track_base = nr2003::menus::query_renderer_object_005d8ce0;
constexpr auto copy_track_base =
    nr2003::menus::copy_renderer_object_data_005d8cf0;
constexpr auto archive_track_base =
    nr2003::menus::archive_renderer_object_005e0300;
#endif

using CloneChild = void *(__fastcall *)(void *, void *, void *);
using PublishCopy = void(__fastcall *)(void *, void *, void *, void *);
struct TrackMethods {
  decltype(archive_track_base) archive;
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, std::uint8_t);
  decltype(describe_track_base) describe;
  decltype(query_track_base) query;
  CloneChild clone;
};
static_assert(sizeof(TrackMethods) == 0x18);
extern const TrackMethods track_methods;

// Registry: 0075521C / 00754284. Method: 007552EC / 00754354.
const struct {
  char registration[sizeof("TrackDescriptor")];
  char method[sizeof("TrackDescriptor")];
} track_names{"TrackDescriptor", "TrackDescriptor"};

constexpr Word track_size = 0x51;
constexpr Word track_row_size = 0x30;

volatile std::uint8_t &track_byte(const void *object, Word offset) {
  return *static_cast<volatile std::uint8_t *>(add(object, offset));
}

std::int32_t track_count(const void *field) {
  return static_cast<std::int32_t>(word(field));
}

// Main 005E4ED0 / Server 005E49E0. +0x2C is not initialized here.
__declspec(noinline) void *__fastcall construct_track_descriptor(void *object) {
  initialize_track_base(object);
  for (Word offset = 0x0c; offset != 0x2c; offset += 4)
    word(object, offset) = 0;
  track_byte(object, 0x30) = 0;
  for (Word offset = 0x31; offset != 0x51; offset += 8)
    word(object, offset) = 0;
  word(object, 0x4d) = 0;
  word(object, 0x35) = 0x3ff00000;
  word(object, 0x3d) = 0x3ff00000;
  word(object, 0x45) = 0x3ff00000;
  word(object) = address(&track_methods);
  return object;
}

// Main 005E4A50 / Server 005E4560.
__declspec(noinline) void *__cdecl create_track_descriptor() {
  void *storage;
  if (!_memAlloc(&storage, track_size) || !storage)
    return nullptr;
  auto *const object = construct_track_descriptor(storage);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

void release_track_children(void *object, Word initial_array, Word array_offset,
                            Word count_offset) {
  if (initial_array) {
    for (std::int32_t i = 0; i < track_count(add(object, count_offset)); ++i) {
      const Word child = word(pointer(word(object, array_offset)), 4u * i);
      PersistentObject::release(reinterpret_cast<PersistentObject *>(child));
    }
  }
  if (auto *const array = pointer(word(object, array_offset)))
    _memFree(array);
}

// Main 005E4FB0 / Server 005E4AC0.
__declspec(noinline) void __fastcall dispose_track_descriptor(void *object) {
  auto array = word(object, 0x0c);
  word(object) = address(&track_methods);
  release_track_children(object, array, 0x0c, 0x10);
  array = word(object, 0x18);
  word(object, 0x0c) = 0;
  word(object, 0x10) = 0;
  release_track_children(object, array, 0x18, 0x14);
  array = word(object, 0x20);
  word(object, 0x18) = 0;
  word(object, 0x14) = 0;
  release_track_children(object, array, 0x20, 0x1c);
  auto *child = reinterpret_cast<PersistentObject *>(word(object, 0x24));
  word(object, 0x20) = 0;
  word(object, 0x1c) = 0;
  if (child) {
    PersistentObject::release(child);
    word(object, 0x24) = 0;
  }
  if ((child = reinterpret_cast<PersistentObject *>(word(object, 0x28)))) {
    PersistentObject::release(child);
    word(object, 0x28) = 0;
  }
  if (auto *const rows = pointer(word(object, 0x4d)))
    _memFree(rows);
  word(object, 0x4d) = 0;
  word(object, 0x49) = 0;
  dispose_track_base(object);
}

// Main 005E8D90 / Server 005E88A0.
void *__fastcall destroy_track_descriptor(void *object, void *, std::uint8_t) {
  auto *const flags =
      static_cast<const volatile std::uint8_t *>(_AddressOfReturnAddress()) +
      sizeof(Word);
  dispose_track_descriptor(object);
  if ((*flags & 1u) && object)
    _memFree(object);
  return object;
}

// Main 005E8D80 / Server 005E8890.
const char *__fastcall track_descriptor_name(void *) {
  return track_names.method;
}

// Main 005E4F20/50/80 / Server 005E4A30/60/90. Each helper overwrites its
// own incoming count DWORD. EDX:EAX exposes the allocator's live EDX to the
// EAX-dispatched child even when an allocated array has no children to clone.
template <Word count_field>
__declspec(noinline) std::uint64_t __fastcall
allocate_track_children(void *, void *, Word) {
  auto *const home =
      static_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word count = *home;
  const Word bytes = 4u * count;
  Word allocated;
  Word live_edx;
  __asm {
    mov eax, count
    mov ecx, bytes
    mov edx, home
    push ecx
    push edx
    call _memAlloc
    add esp, 8
    mov allocated, eax
    mov live_edx, edx
  }
  const Word output = *home;
  return (static_cast<std::uint64_t>(live_edx) << 32) |
         (allocated ? output : 0);
}

// Main 005E5860 / Server 005E5370. The byte count wraps in a DWORD.
__declspec(noinline) void *__fastcall allocate_track_rows(void *, void *,
                                                          Word) {
  auto *const home =
      static_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word bytes = track_row_size * *home;
  const auto allocated =
      _memAlloc(reinterpret_cast<void **>(const_cast<Word *>(home)), bytes);
  const Word output = *home;
  return allocated ? pointer(output) : nullptr;
}

__declspec(naked) void *__fastcall clone_track_child_eax(void *, void *,
                                                         void *) {
  __asm {
    mov eax, [ecx]
    jmp dword ptr [eax + 14h]
  }
}

__declspec(naked) void *__fastcall clone_track_child_edx(void *, void *,
                                                         void *) {
  __asm {
    mov edx, [ecx]
    jmp dword ptr [edx + 14h]
  }
}

// Main 005E50C0 / Server 005E4BD0. Save the graph before reusing the low byte
// of its incoming stack DWORD for this method's AL result.
__declspec(noinline) bool __fastcall
copy_track_descriptor(void *source, void *edx, void *destination, void *) {
  auto *const graph_home =
      static_cast<void *const volatile *>(_AddressOfReturnAddress()) + 2;
  auto *const graph = *graph_home;
  auto *const result = reinterpret_cast<volatile std::uint8_t *>(
      const_cast<void **>(graph_home));
  const bool base_copied = copy_track_base(source, edx, destination, graph);
  *result = base_copied;
  if (!base_copied)
    return false;

  word(destination, 0x10) = word(source, 0x10);
  word(destination, 0x14) = word(source, 0x14);
  word(destination, 0x1c) = word(source, 0x1c);
  word(destination, 0x49) = word(source, 0x49);
  track_byte(destination, 0x30) = track_byte(source, 0x30);
  for (Word offset = 0x31; offset != 0x49; offset += 4)
    word(destination, offset) = word(source, offset);
  Word child_edx = word(source, 0x2c);
  word(destination, 0x2c) = child_edx;

  const auto copy_children = [&](auto allocate, Word array_offset,
                                 Word count_offset) {
    const auto registers =
        allocate(source, pointer(child_edx), word(source, count_offset));
    const Word output = static_cast<Word>(registers);
    child_edx = static_cast<Word>(registers >> 32);
    word(destination, array_offset) = output;
    if (!output) {
      *result = 0;
      return;
    }
    for (std::int32_t i = 0; i < track_count(add(source, count_offset)); ++i) {
      const Word offset = 4u * i;
      auto *const child =
          pointer(word(pointer(word(source, array_offset)), offset));
      auto *const copy = clone_track_child_edx(child, nullptr, graph);
      word(pointer(word(destination, array_offset)), offset) = address(copy);
      child_edx = word(destination, array_offset);
      if (!word(pointer(child_edx), offset)) {
        *result = 0;
        return;
      }
    }
  };
  if (word(source, 0x0c))
    copy_children(allocate_track_children<0x10>, 0x0c, 0x10);
  if (word(source, 0x18) && *result)
    copy_children(allocate_track_children<0x14>, 0x18, 0x14);
  if (word(source, 0x20) && *result)
    copy_children(allocate_track_children<0x1c>, 0x20, 0x1c);

  if (auto *const child = pointer(word(source, 0x24)); child && *result) {
    auto *const copy = clone_track_child_eax(child, pointer(child_edx), graph);
    word(destination, 0x24) = address(copy);
    if (!copy)
      *result = 0;
  }
  if (auto *const child = pointer(word(source, 0x28)); child && *result) {
    auto *const copy = clone_track_child_edx(child, nullptr, graph);
    word(destination, 0x28) = address(copy);
    if (!copy)
      *result = 0;
  }

  // The row block still copies after a child failure. Reload both bases
  // for each row and check the fresh count after each forward DWORD copy.
  if (word(source, 0x4d)) {
    auto *const rows = allocate_track_rows(source, nullptr, word(source, 0x49));
    word(destination, 0x4d) = address(rows);
    if (!rows)
      return false;
    Word row = 0;
    for (std::int32_t i = 0; i < track_count(add(source, 0x49));
         ++i, row += track_row_size) {
      auto *const input = add(pointer(word(source, 0x4d)), row);
      auto *const output = add(pointer(word(destination, 0x4d)), row);
      for (Word offset = 0; offset != track_row_size; offset += 4)
        word(output, offset) = word(input, offset);
    }
  }
  return *result != 0;
}

struct alignas(8) TrackArchiveHomes {
  volatile std::int32_t version;
  PersistentObject *child;
  alignas(8) std::uint8_t discard[8];
};
static_assert(offsetof(TrackArchiveHomes, child) == 4);
static_assert(offsetof(TrackArchiveHomes, discard) == 8);

// Main 005E52C0 / Server 005E4DD0. Archive mode is the packed DWORD at +5;
// the track flag at +0x30 is a separate one-byte transfer.
Word __fastcall archive_track_descriptor(void *object, void *edx,
                                         Archive *archive) {
  if (archive_track_base(object, edx, archive) != 1)
    return 0;
  TrackArchiveHomes homes;
  homes.version = 8;
  if (!archive->transferBytes(const_cast<std::int32_t *>(&homes.version), 4) ||
      (!word(archive, 5) && homes.version > 8) ||
      !archive->transferBytes(add(object, 0x10), 4))
    return 0;

  const auto transfer_settings = [&] {
    return archive->transferBytes(add(object, 0x31), 8) &&
           archive->transferBytes(add(object, 0x39), 8) &&
           archive->transferBytes(add(object, 0x41), 8) &&
           archive->transferBytes(add(object, 0x2c), 4);
  };
  const auto discard_doubles = [&](int count) {
    for (int i = 0; i < count; ++i)
      if (!archive->transferBytes(&homes.discard, 8))
        return false;
    return true;
  };

  std::int32_t version;
  if (word(archive, 5)) {
    if (!archive->transferBytes(add(object, 0x30), 1) || !transfer_settings())
      return 0;
    version = homes.version;
  } else {
    word(object, 0x3d) = 0x3fc99999;
    word(object, 0x45) = 0x3fc99999;
    word(object, 0x35) = 0x3fc99999;
    version = homes.version;
    word(object, 0x31) = 0xa0000000;
    word(object, 0x39) = 0xa0000000;
    track_byte(object, 0x30) = 0;
    word(object, 0x41) = 0xa0000000;
    word(object, 0x2c) = 0;
    if (version >= 3) {
      if (!archive->transferBytes(add(object, 0x30), 1))
        return 0;
      if (homes.version >= 8) {
        if (!transfer_settings())
          return 0;
      } else {
        if (!discard_doubles(5))
          return 0;
        if (homes.version >= 5) {
          if (!discard_doubles(8))
            return 0;
          if (homes.version >= 6 && !discard_doubles(8))
            return 0;
        }
      }
      version = homes.version;
    }
  }

  if (!word(archive, 5) && version < 7) {
    word(object, 0x49) = 0;
    word(object, 0x4d) = 0;
  } else {
    auto *const count = add(object, 0x49);
    if (!archive->transferBytes(count, 4))
      return 0;
    const auto rows = track_count(count);
    if (rows > 0) {
      if (!archive->transferPointerButNotData(
              static_cast<void **>(add(object, 0x4d)), track_row_size * rows))
        return 0;
      auto *const data = pointer(word(object, 0x4d));
      if (!data || !archive->transferBytes(data, track_row_size * word(count)))
        return 0;
    }
    version = homes.version;
  }

  if (version == 2 || version >= 4) {
    homes.child = reinterpret_cast<PersistentObject *>(word(object, 0x24));
    if (!archive->transferPersistentObject(&homes.child))
      return 0;
    version = homes.version;
    word(object, 0x24) = address(homes.child);
  }

  // Every persistent transfer uses one shadow and publishes only on success.
  const auto transfer_children = [&](Word array_offset, auto current_count) {
    bool transferred = true;
    for (std::int32_t i = 0; i < current_count(); ++i) {
      if (!transferred)
        return false;
      const Word offset = 4u * i;
      homes.child = reinterpret_cast<PersistentObject *>(
          word(pointer(word(object, array_offset)), offset));
      transferred = archive->transferPersistentObject(&homes.child) != 0;
      if (transferred)
        word(pointer(word(object, array_offset)), offset) =
            address(homes.child);
    }
    return transferred;
  };

  if (version == 2 || version >= 4) {
    auto *const count = add(object, 0x1c);
    if (!archive->transferBytes(count, 4))
      return 0;
    const auto children = track_count(count);
    if (children > 0) {
      if (!archive->transferPointerButNotData(
              static_cast<void **>(add(object, 0x20)), 4u * children))
        return 0;
      // Unlike the other two arrays, a successful null result is allowed.
      if (word(object, 0x20) &&
          !transfer_children(0x20, [&] { return track_count(count); }))
        return 0;
    }
  }

  auto *const second_count = add(object, 0x14);
  if (!archive->transferBytes(second_count, 4))
    return 0;
  const auto second_children = track_count(second_count);
  if (second_children > 0 &&
      (!archive->transferPointerButNotData(
           static_cast<void **>(add(object, 0x18)), 4u * second_children) ||
       !word(object, 0x18) ||
       !transfer_children(0x18, [&] { return track_count(second_count); })))
    return 0;

  // The first-array loop reuses the legacy discard home for its count address.
  auto *const first_count = add(object, 0x10);
  word(&homes.discard) = address(first_count);
  const auto first_children = track_count(first_count);
  if (first_children <= 0 ||
      !archive->transferPointerButNotData(
          static_cast<void **>(add(object, 0x0c)), 4u * first_children) ||
      !word(object, 0x0c))
    return 0;
  return transfer_children(
      0x0c, [&] { return track_count(pointer(word(&homes.discard))); });
}

__declspec(naked) void *__fastcall find_track_copy(void *, void *, void *) {
  __asm {
    mov eax, [ecx]
    jmp dword ptr [eax + 0ch]
  }
}

// Main 005E5890 / Server 005E53A0. Graph lookup carries the table in EAX;
// publication reloads that table and carries it in EDX.
void *__fastcall clone_track_descriptor(void *object, void *edx, void *graph) {
  if (auto *const cached = find_track_copy(graph, edx, object))
    return cached;
  void *copy;
  void *factory_edx;
  __asm {
    call create_track_descriptor
    mov copy, eax
    mov factory_edx, edx
  }
  if (!copy) return nullptr;
  if (!copy_track_descriptor(object, factory_edx, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const table = pointer(word(graph));
  reinterpret_cast<PublishCopy>(word(table, 8))(graph, table, object, copy);
  return copy;
}

// Main 006F89C0 / Server 006F79C0.
#pragma section(".rdata$track_descriptor", read)
__declspec(allocate(
    ".rdata$track_descriptor")) constexpr TrackMethods track_methods{
    archive_track_descriptor, track_descriptor_name, destroy_track_descriptor,
    describe_track_base,      query_track_base,      clone_track_descriptor,
};

extern const TrackMethods segment_methods;

// Registry: 0075522C / 00754294. Method: 007552FC / 00754364.
const struct {
  char registration[sizeof("SegmentDescriptor")];
  char method[sizeof("SegmentDescriptor")];
} segment_names{"SegmentDescriptor", "SegmentDescriptor"};

constexpr Word segment_size = 0x6a;

// Main 005E58E0 / Server 005E53F0.
__declspec(noinline) void *__fastcall
construct_segment_descriptor(void *object) {
  initialize_track_base(object);
  word(object, 0x0c) = 0xffffffffu;
  for (Word offset = 0x10; offset != 0x40; offset += 4)
    word(object, offset) = 0;
  track_byte(object, 0x40) = 0;
  track_byte(object, 0x41) = 0;
  for (Word offset = 0x42; offset != segment_size; offset += 4)
    word(object, offset) = 0;
  word(object) = address(&segment_methods);
  return object;
}

// Main 005E4AC0 / Server 005E45D0.
__declspec(noinline) void *__cdecl create_segment_descriptor() {
  void *storage;
  if (!_memAlloc(&storage, segment_size) || !storage)
    return nullptr;
  auto *const object = construct_segment_descriptor(storage);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// Main 005E5950/005E5980/005E59B0 / Server 005E5460/005E5490/005E54C0
// allocate at width 4; 005E59E0/005E5A10 / 005E54F0/005E5520 at 0xC/0x10.
// The allocator writes into this helper's incoming count DWORD.
template <Word width>
__declspec(noinline) void *__fastcall allocate_segment_array(void *, void *,
                                                             Word) {
  auto *const home =
      static_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word bytes = width * *home;
  const auto allocated =
      _memAlloc(reinterpret_cast<void **>(const_cast<Word *>(home)), bytes);
  const Word output = *home;
  return allocated ? pointer(output) : nullptr;
}

// Main 005E5A40 / Server 005E5550. Read each next carrier before the
// preceding pair is cleared; the final two carriers need only raw frees.
__declspec(noinline) void __fastcall dispose_segment_descriptor(void *object) {
  auto array = word(object, 0x4e);
  word(object) = address(&segment_methods);
  release_track_children(object, array, 0x4e, 0x42);
  array = word(object, 0x52);
  word(object, 0x4e) = 0;
  word(object, 0x42) = 0;
  release_track_children(object, array, 0x52, 0x46);
  array = word(object, 0x56);
  word(object, 0x52) = 0;
  word(object, 0x46) = 0;
  release_track_children(object, array, 0x56, 0x4a);
  array = word(object, 0x62);
  word(object, 0x56) = 0;
  word(object, 0x4a) = 0;
  if (array)
    _memFree(pointer(array));
  array = word(object, 0x66);
  word(object, 0x62) = 0;
  word(object, 0x5a) = 0;
  if (array)
    _memFree(pointer(array));
  word(object, 0x66) = 0;
  word(object, 0x5e) = 0;
  dispose_track_base(object);
}

// Main 005E8DC0 / Server 005E88D0.
const char *__fastcall segment_descriptor_name(void *) {
  return segment_names.method;
}

// Main 005E8DD0 / Server 005E88E0.
void *__fastcall destroy_segment_descriptor(void *object, void *,
                                            std::uint8_t) {
  auto *const flags =
      static_cast<const volatile std::uint8_t *>(_AddressOfReturnAddress()) +
      sizeof(Word);
  dispose_segment_descriptor(object);
  if ((*flags & 1u) && object)
    _memFree(object);
  return object;
}

template <Word array_offset, Word count_offset, CloneChild clone_child>
bool copy_segment_children(void *source, void *destination, void *graph) {
  if (!word(source, array_offset))
    return true;
  auto *const count = add(source, count_offset);
  auto *const output = allocate_segment_array<4>(source, nullptr, word(count));
  word(destination, array_offset) = address(output);
  if (!output)
    return false;
  for (std::int32_t i = 0; i < track_count(count); ++i) {
    const Word offset = 4u * i;
    auto *const input = pointer(word(source, array_offset));
    auto *const child = pointer(word(input, offset));
    // The EAX dispatcher leaves the array base in EDX.
    auto *const copy = clone_child(child, input, graph);
    word(pointer(word(destination, array_offset)), offset) = address(copy);
    if (!word(pointer(word(destination, array_offset)), offset))
      return false;
  }
  return true;
}

template <Word array_offset, Word count_offset, Word width>
bool copy_segment_rows(void *source, void *destination) {
  if (!word(source, array_offset))
    return true;
  auto *const count = add(source, count_offset);
  auto *const storage =
      allocate_segment_array<width>(source, nullptr, word(count));
  word(destination, array_offset) = address(storage);
  if (!storage)
    return false;
  Word row = 0;
  for (std::int32_t i = 0; i < track_count(count); ++i, row += width) {
    auto *const input = add(pointer(word(source, array_offset)), row);
    auto *const output = add(pointer(word(destination, array_offset)), row);
    for (Word offset = 0; offset != width; offset += 4)
      word(output, offset) = word(input, offset);
  }
  return true;
}

// Main 005E6000 / Server 005E5B10. The low byte of the incoming graph
// DWORD holds AL; clone dispatch still gets the original graph pointer.
__declspec(noinline) bool __fastcall
copy_segment_descriptor(void *source, void *edx, void *destination, void *) {
  auto *const graph_home =
      static_cast<void *const volatile *>(_AddressOfReturnAddress()) + 2;
  auto *const graph = *graph_home;
  auto *const result = reinterpret_cast<volatile std::uint8_t *>(
      const_cast<void **>(graph_home));
  const bool base_copied = copy_track_base(source, edx, destination, graph);
  *result = base_copied;
  if (!base_copied)
    return false;

  for (Word offset = 0x10; offset != 0x40; offset += 4)
    word(destination, offset) = word(source, offset);
  track_byte(destination, 0x40) = track_byte(source, 0x40);
  track_byte(destination, 0x41) = track_byte(source, 0x41);
  word(destination, 0x42) = word(source, 0x42);
  word(destination, 0x46) = word(source, 0x46);
  word(destination, 0x4a) = word(source, 0x4a);
  word(destination, 0x5a) = word(source, 0x5a);
  word(destination, 0x5e) = word(source, 0x5e);

  if (!copy_segment_children<0x4e, 0x42, clone_track_child_eax>(
          source, destination, graph))
    *result = 0;
  if (!copy_segment_children<0x52, 0x46, clone_track_child_edx>(
          source, destination, graph))
    *result = 0;
  if (!copy_segment_children<0x56, 0x4a, clone_track_child_edx>(
          source, destination, graph))
    *result = 0;

  if (!copy_segment_rows<0x62, 0x5a, 0x0c>(source, destination))
    *result = 0;
  if (!copy_segment_rows<0x66, 0x5e, 0x10>(source, destination))
    return false; // This last failure returns AL=0 without rewriting its home.
  return *result != 0;
}

struct alignas(8) SegmentArchiveHomes {
  std::uint8_t padding[3];
  volatile std::uint8_t transferred;
  volatile std::int32_t version;
  union {
    PersistentObject *child;
    double chord_y;
  };
  double chord_x;
};
static_assert(offsetof(SegmentArchiveHomes, transferred) == 3);
static_assert(offsetof(SegmentArchiveHomes, version) == 4);
static_assert(offsetof(SegmentArchiveHomes, child) == 8);
static_assert(offsetof(SegmentArchiveHomes, chord_x) == 16);

// 006F89B8 / 006F79B8 (401921FB54441C5F),
// 006F89F0 / 006F79F0 (3F81DF46A2529155).
alignas(8) constexpr double segment_angle_limit = 0x1.921fb54441c5fp+2;
alignas(8) constexpr double segment_acos_limit = 0x1.1df46a2529155p-7;

// Main 005E5DBD..005E5DDF and 005E5EDF..005E5F03;
// Server 005E58CD..005E58EF and 005E59EF..005E5A13.
// FCOMP zero rejects negative or unordered; the parity test requires
// ordered less for the upper limit. The operand is loaded twice.
bool segment_angle_in_range(const void *angle) {
  bool valid;
  __asm {
    mov ecx, angle
    fld qword ptr [ecx]
#if defined(NR2003_SERVER_FOREGROUND)
    fcomp qword ptr [game_expiration_threshold_006e94b0]
#else
    fcomp qword ptr [track_constant_006ea4b0]
#endif
    fnstsw ax
    and eax, 100h
    jne segment_range_fail
    fld qword ptr [ecx]
    fcomp qword ptr [segment_angle_limit]
    fnstsw ax
    test ah, 41h
    jp segment_range_fail
    mov al, 1
    jmp segment_range_result
  segment_range_fail:
    xor al, al
  segment_range_result:
    mov valid, al
  }
  return valid;
}

#if !defined(NR2003_SERVER_FOREGROUND)
using nr2003::core::crt_x87_acos_006c72b0;
#endif

// Main 005E5E59..005E5ED9 / Server 005E5969..005E59E9.
// Keep the original ST stack and two binary64 stores. The second store
// reuses the persistent-child shadow; both comparisons reload those qwords.
__declspec(noinline) bool segment_chord_angles(const void *object,
                                               SegmentArchiveHomes *homes) {
  bool valid;
  __asm {
    mov ebx, object
    mov esi, homes
    fld qword ptr [ebx + 28h]
    fsub qword ptr [ebx + 10h]
    fld qword ptr [ebx + 30h]
    fsub qword ptr [ebx + 18h]
    fld st(0)
    fmul st(0), st(1)
    fld st(2)
    fmul st(0), st(3)
    faddp st(1), st(0)
    fsqrt
#if defined(NR2003_SERVER_FOREGROUND)
    fdivr qword ptr [track_constant_006e8808]
#else
    fdivr qword ptr [track_constant_006e9808]
#endif
    fld st(0)
    fmul st(0), st(3)
    fstp qword ptr [esi + 10h]
    fmul st(0), st(1)
    fstp qword ptr [esi + 8]
    fstp st(0)
    fstp st(0)
    fld qword ptr [ebx + 20h]
    fsin
    fmul qword ptr [esi + 8]
    fld qword ptr [ebx + 20h]
    fcos
    fmul qword ptr [esi + 10h]
    faddp st(1), st(0)
#if defined(NR2003_SERVER_FOREGROUND)
    call crt_x87_acos_006c6dc0
#else
    call crt_x87_acos_006c72b0
#endif
    fcomp qword ptr [segment_acos_limit]
    fnstsw ax
    and eax, 4100h
    je segment_chord_fail
    fld qword ptr [ebx + 38h]
    fsin
    fmul qword ptr [esi + 8]
    fld qword ptr [ebx + 38h]
    fcos
    fmul qword ptr [esi + 10h]
    faddp st(1), st(0)
#if defined(NR2003_SERVER_FOREGROUND)
    call crt_x87_acos_006c6dc0
#else
    call crt_x87_acos_006c72b0
#endif
    fcomp qword ptr [segment_acos_limit]
    fnstsw ax
    and eax, 4100h
    je segment_chord_fail
    mov al, 1
    jmp segment_chord_result
  segment_chord_fail:
    xor al, al
  segment_chord_result:
    mov valid, al
  }
  return valid;
}

// Main 005E5B40 / Server 005E5650.
Word __fastcall archive_segment_descriptor(void *object, void *edx,
                                           Archive *archive) {
  if (archive_track_base(object, edx, archive) != 1)
    return 0;
  SegmentArchiveHomes homes;
  homes.version = 2;
  if (!archive->transferBytes(const_cast<std::int32_t *>(&homes.version), 4))
    return 0;
  if (!word(archive, 5)) {
    const auto version = homes.version;
    if (version < 1 || version > 2)
      return 0;
  }

  const auto transfer_children = [&](Word count_offset, Word array_offset) {
    auto *const count = add(object, count_offset);
    if (!archive->transferBytes(count, 4))
      return false;
    auto end = track_count(count);
    if (end <= 0)
      return true;
    if (!archive->transferPointerButNotData(
            static_cast<void **>(add(object, array_offset)), 4u * end) ||
        !word(object, array_offset))
      return false;
    end = track_count(count);
    homes.transferred = 1;
    if (end <= 0)
      return true;
    std::int32_t i = 0;
    do {
      if (!homes.transferred)
        return false;
      const Word offset = 4u * i;
      homes.child = reinterpret_cast<PersistentObject *>(
          word(pointer(word(object, array_offset)), offset));
      if (archive->transferPersistentObject(&homes.child)) {
        auto *const array = pointer(word(object, array_offset));
        word(array, offset) = address(homes.child);
      } else {
        homes.transferred = 0;
      }
      end = track_count(count);
    } while (++i < end);
    return homes.transferred != 0;
  };
  if (!transfer_children(0x42, 0x4e) || !transfer_children(0x46, 0x52) ||
      !transfer_children(0x4a, 0x56))
    return 0;

  if (!archive->transferBytes(add(object, 0x0c), 4) ||
      word(object, 0x0c) == 0xffffffffu ||
      !archive->transferBytes(add(object, 0x10), 8) ||
      !archive->transferBytes(add(object, 0x18), 8) ||
      !archive->transferBytes(add(object, 0x20), 8) ||
      !segment_angle_in_range(add(object, 0x20)) ||
      !archive->transferBytes(add(object, 0x28), 8) ||
      !archive->transferBytes(add(object, 0x30), 8) ||
      !archive->transferBytes(add(object, 0x38), 8) ||
      !archive->transferBytes(add(object, 0x40), 1) ||
      !archive->transferBytes(add(object, 0x41), 1) ||
      (!word(object, 0x0c) && !segment_chord_angles(object, &homes)) ||
      !segment_angle_in_range(add(object, 0x38)))
    return 0;

  const auto transfer_rows = [&](Word count_offset, Word array_offset,
                                 Word width) {
    if (!word(archive, 5) && homes.version < 2) {
      word(object, count_offset) = 0;
      word(object, array_offset) = 0;
      return true;
    }
    auto *const count = add(object, count_offset);
    if (!archive->transferBytes(count, 4))
      return false;
    const auto rows = track_count(count);
    if (rows <= 0)
      return true;
    if (!archive->transferPointerButNotData(
            static_cast<void **>(add(object, array_offset)), width * rows))
      return false;
    auto *const data = pointer(word(object, array_offset));
    return data && archive->transferBytes(data, width * word(count));
  };
  return transfer_rows(0x5a, 0x62, 0x0c) && transfer_rows(0x5e, 0x66, 0x10);
}

__declspec(naked) void __fastcall publish_segment_copy(void *, void *, void *,
                                                       void *) {
  __asm {
    mov edx, [ecx]
    jmp dword ptr [edx + 8]
  }
}

// Main 005E6230 / Server 005E5D40. Lookup keeps incoming EDX and dispatches
// via EAX; publication reloads the graph table and dispatches via EDX.
void *__fastcall clone_segment_descriptor(void *object, void *edx,
                                          void *graph) {
  if (auto *const found = find_track_copy(graph, edx, object))
    return found;
  void *copy;
  void *factory_edx;
  __asm {
    call create_segment_descriptor
    mov copy, eax
    mov factory_edx, edx
  }
  if (!copy) return nullptr;
  if (!copy_segment_descriptor(object, factory_edx, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  publish_segment_copy(graph, nullptr, object, copy);
  return copy;
}

// Main 006F89D8 / Server 006F79D8; describe/query are the renderer base slots.
#pragma section(".rdata$segment_descriptor", read)
__declspec(allocate(
    ".rdata$segment_descriptor")) constexpr TrackMethods segment_methods{
    archive_segment_descriptor, segment_descriptor_name,
    destroy_segment_descriptor, describe_track_base,
    query_track_base,           clone_segment_descriptor};
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E45A0, registration record 00F6D4A4.
__declspec(noinline) void __cdecl register_track_descriptor_005e45a0() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f6d4a4 - 0x00760000));
#else
// Main 005E4A90, registration record 00F6E434.
__declspec(noinline) void __cdecl register_track_descriptor_005e4a90() {
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e434 - 0x00761000));
#endif
  record->name = track_names.registration;
  record->factory = create_track_descriptor;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = pointer(word(head));
  word(head) = address(record);
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E4610, registration record 00F6D4C8.
__declspec(noinline) void __cdecl register_segment_descriptor_005e4610() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f6d4c8 - 0x00760000));
#else
// Main 005E4B00, registration record 00F6E458.
__declspec(noinline) void __cdecl register_segment_descriptor_005e4b00() {
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e458 - 0x00761000));
#endif
  record->name = segment_names.registration;
  record->factory = create_segment_descriptor;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = pointer(word(head));
  word(head) = address(record);
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl cpp_initializer_005e4590() {
  register_track_descriptor_005e45a0();
}
// Server 005E4600.
void __cdecl cpp_initializer_005e4600() {
  register_segment_descriptor_005e4610();
}
} // namespace nr2003::server
#else
} // namespace nr::physics

namespace nr2003::core {
void __cdecl cpp_initializer_005e4a80() {
  nr::physics::register_track_descriptor_005e4a90();
}
// Main 005E4AF0.
void __cdecl cpp_initializer_005e4af0() {
  nr::physics::register_segment_descriptor_005e4b00();
}
} // namespace nr2003::core
#endif
