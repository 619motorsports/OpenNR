#include "server_renderer_vertex_lists_internal.h"

#include "runtime/rts.h"

#include <cstring>

namespace nr2003::server {
using namespace vertex_lists_detail;

// NR2003_Server.exe 0x005e3a20.
void __fastcall dispose_region_morph_record_005e3a20(void *record) {
  if (auto *name = pointer(word(record)))
    _memFree(name);
  for (U offset = 0x14; offset != record_size; offset += 4)
    if (auto *column = pointer(word(record, offset)))
      _memFree(column);
  if (auto *indices = pointer(word(record, 0x10)))
    _memFree(indices);
  for (U offset = 0x10; offset != record_size; offset += 4)
    word(record, offset) = 0;
  word(record, 0xc) = 0;
}

namespace vertex_lists_detail {
U __cdecl initialize_records(void *allocation, U count) {
  word(allocation) = count;
  const auto records = address(allocation) + 4u;
  if (static_cast<std::int32_t>(count - 1u) >= 0) {
    auto cursor = records;
    do {
      for (U offset = 0; offset != record_size; offset += 4)
        word(pointer(cursor), offset) = 0;
      cursor += record_size;
    } while (--count);
  }
  return records;
}

namespace {
bool copy_record_header(void *target, void *source) {
  if (const auto *name = static_cast<const char *>(pointer(word(source)))) {
    const auto length = static_cast<U>(std::strlen(name) + 1);
    void *allocation = nullptr;
    const auto status = _memAlloc(&allocation, length);
    auto *published = status != 0 ? static_cast<char *>(allocation) : nullptr;
    word(target) = address(published);
    if (published == nullptr)
      return false;
    const auto *src_name = static_cast<const char *>(pointer(word(source)));
    std::memcpy(published, src_name, std::strlen(src_name) + 1);
  }
  word(target, 4) = word(source, 4);
  word(target, 8) = word(source, 8);
  return true;
}

using MapIndexFn = U(__fastcall *)(void *, void *, U, U *, U);

U call_mapper(void *mapper, U index, U *mapped_indices, U capacity) {
  const auto vtable = word(mapper);
  const auto fn = reinterpret_cast<MapIndexFn>(word(pointer(vtable), 0x10));
  return fn(mapper, nullptr, index, mapped_indices, capacity);
}
} // namespace

// NR2003_Server.exe 0x005dc920.
U __fastcall copy_region_record_005dc920(void *target, void *, void *source) {
  if (!copy_record_header(target, source))
    return 0;

  const U count = word(source, 0x0c);
  if (!positive(count))
    return 1;

  auto *const indices = allocate_vertex_indices_005ddcf0(count);
  word(target, 0x10) = address(indices);
  if (indices == nullptr)
    return 0;

  const U index_count = word(source, 0x0c);
  word(target, 0x0c) = index_count;
  forward_words(address(indices), word(source, 0x10), index_count);

  for (U offset = 0x14; offset != record_size; offset += 4) {
    if (word(source, offset) == 0)
      continue;
    auto *const column = allocate_vertex_channel_005d9b20(word(target, 0x0c));
    word(target, offset) = address(column);
    if (column == nullptr)
      return 0;
    const U words = (word(target, 0x0c) * 8u) / 4u;
    forward_words(address(column), word(source, offset), words);
  }
  return 1;
}

// NR2003_Server.exe 0x005dc700.
U __fastcall remap_region_record_005dc700(void *target, void *, void *source,
                                          void *mapper) {
  if (!copy_record_header(target, source))
    return 0;

  if (!positive(word(source, 0x0c)))
    return 1;

  word(target, 0x0c) = 0;
  U mapped_indices[0x20];
  for (U i = 0;
       static_cast<std::int32_t>(i) < static_cast<std::int32_t>(word(source, 0x0c));
       ++i) {
    const U src_index = word(pointer(word(source, 0x10)), i * 4u);
    const U mapped = call_mapper(mapper, src_index, mapped_indices, 0x20u);
    word(target, 0x0c) = word(target, 0x0c) + mapped;
  }

  auto *const indices = allocate_vertex_indices_005ddcf0(word(target, 0x0c));
  word(target, 0x10) = address(indices);
  if (indices == nullptr) {
    word(target, 0x0c) = 0;
    return 0;
  }

  for (U offset = 0x14; offset != 0x20; offset += 4) {
    if (word(source, offset) == 0)
      continue;
    auto *const column = allocate_vertex_channel_005d9b20(word(target, 0x0c));
    word(target, offset) = address(column);
    if (column == nullptr)
      return 0;
  }

  if (!positive(word(source, 0x0c)))
    return 1;

  U out_cursor = 0;
  for (U i = 0;
       static_cast<std::int32_t>(i) < static_cast<std::int32_t>(word(source, 0x0c));
       ++i) {
    const U src_index = word(pointer(word(source, 0x10)), i * 4u);
    const U mapped = call_mapper(mapper, src_index, mapped_indices, 0x20u);
    forward_words(word(target, 0x10) + out_cursor * 4u, address(mapped_indices),
                  mapped);
    if (word(target, 0x14) && word(target, 0x18) && word(target, 0x1c) &&
        positive(mapped)) {
      U byte_cursor = out_cursor * 8u;
      for (U copy = 0; copy != mapped; ++copy, byte_cursor += 8u) {
        for (U offset = 0x14; offset != 0x20; offset += 4) {
          const auto to = word(target, offset);
          const auto from = word(source, offset);
          word(pointer(to), byte_cursor) = word(pointer(from), i * 8u);
          word(pointer(to), byte_cursor + 4u) = word(pointer(from), i * 8u + 4u);
        }
      }
    }
    out_cursor += mapped;
  }
  return 1;
}
} // namespace vertex_lists_detail
} // namespace nr2003::server
