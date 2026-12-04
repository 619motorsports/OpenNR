#include "server_renderer_vertex_lists_internal.h"

#include "renderer_clone_methods.h"
#include "runtime/rts.h"
#include "server_renderer_vertex_channels.h"

namespace nr2003::server::vertex_lists_detail {
namespace {
U archive_records(Archive *archive, void *object) {
  if (!positive(word(object, 0x94)))
    return 1;
  U index = 0;
  U record_offset = 0;
  do {
    const auto base = word(object, 0x98);
    auto *record = pointer(base + record_offset);
    if (!archive->transferString(static_cast<char **>(record)))
      return 0;
    for (U offset = 4; offset <= 0xc; offset += 4) {
      if (!archive->transferBytes(add(record, offset), 4u))
        return 0;
    }
    for (U offset = 0x14; offset != record_size; offset += 4) {
      const auto bytes = word(record, 0xc) * 8u;
      if (!archive->transferPointer(static_cast<void **>(add(record, offset)),
                                    bytes))
        return 0;
    }
    if (!archive->transferPointer(static_cast<void **>(add(record, 0x10)),
                                  word(record, 0xc) * 4u))
      return 0;
    ++index;
    record_offset += record_size;
    const auto count = word(object, 0x94);
    if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(count))
      return 1;
  } while (true);
}
} // namespace

// NR2003_Server.exe 0x005e0d00.
U __fastcall archive_plain_vertices_005e0d00(void *object, void *,
                                             Archive *archive) {
  if (archive_vertex_list_005e06f0(object, nullptr, archive) != 1u)
    return 0;
  std::int32_t version = 1;
  if (!archive->transferBytes(&version, 4))
    return 0;
  if (word(archive, 5) == 0 && version != 1)
    return 0;
  if (!archive->transferBytes(add(object, 0x70), 4))
    return 0;
  if (static_cast<std::int32_t>(word(object, 0x70)) > 0x4098)
    return 0;
  for (U offset = 0x74; offset <= 0x8c; offset += 4) {
    const auto bytes = word(object, 0x70) * 8u;
    if (!archive->transferPointer(static_cast<void **>(add(object, offset)),
                                  bytes))
      return 0;
  }
  return archive_vertex_channels_005e0750(add(object, 0x0c), nullptr, archive,
                                          word(object, 0x70)) == 1u
             ? 1u
             : 0u;
}

// NR2003_Server.exe 0x005e0e60.
U __fastcall archive_region_morph_005e0e60(void *object, void *,
                                           Archive *archive) {
  if (archive_vertex_list_005e06f0(object, nullptr, archive) != 1u)
    return 0;
  std::int32_t version = 1;
  if (!archive->transferBytes(&version, 4))
    return 0;
  if (word(archive, 5) == 0 && version != 1)
    return 0;
  if (!archive->transferBytes(add(object, 0x70), 4))
    return 0;
  if (static_cast<std::int32_t>(word(object, 0x70)) > 0x4098)
    return 0;
  for (U offset = 0x74; offset <= 0x90; offset += 4) {
    const auto bytes = word(object, 0x70) * 8u;
    if (!archive->transferPointer(static_cast<void **>(add(object, offset)),
                                  bytes))
      return 0;
  }
  if (archive_vertex_channels_005e0750(add(object, 0x0c), nullptr, archive,
                                       word(object, 0x70)) != 1u)
    return 0;
  if (!archive->transferBytes(add(object, 0x94), 4))
    return 0;
  if (word(archive, 5) == 0) {
    const U count = word(object, 0x94);
    if (!positive(count)) {
      word(object, 0x98) = 0;
    } else {
      void *allocation = nullptr;
      const auto bytes = count * record_size + 4u;
      if (_memAlloc(&allocation, bytes) == 0 || allocation == nullptr) {
        word(object, 0x98) = 0;
        return 0;
      }
      const U records = initialize_records(allocation, count);
      word(object, 0x98) = records;
      if (records == 0)
        return 0;
    }
  }
  return archive_records(archive, object);
}
} // namespace nr2003::server::vertex_lists_detail
