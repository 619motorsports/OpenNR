#include "server_renderer_vertex_lists_internal.h"

#include "renderer_clone_methods.h"
#include "runtime/rts.h"
#include "server_renderer_vertex_channels.h"

namespace nr2003::server::vertex_lists_detail {
namespace {
bool copy_column(void *object, void *destination, U offset) {
  auto *const allocated = allocate_vertex_channel_005d9b20(word(object, 0x70));
  word(destination, offset) = address(allocated);
  if (allocated == nullptr)
    return false;
  const U words = (word(object, 0x70) * 8u) / 4u;
  forward_words(address(allocated), word(object, offset), words);
  return true;
}
} // namespace

// NR2003_Server.exe 0x005da870.
bool __fastcall copy_plain_vertices_data_005da870(void *object, void *edx,
                                                 void *destination,
                                                 void *context) {
  if (!copy_renderer_object_data_005d8800(object, edx, destination, context))
    return false;
  word(destination, 0x70) = word(object, 0x70);
  bool ok = copy_vertex_channels_005d9dd0(add(object, 0x0c), nullptr,
                                          add(destination, 0x0c), context,
                                          word(object, 0x70));
  for (U offset = 0x74; offset <= 0x88; offset += 4) {
    if (word(object, offset) != 0 && ok) {
      if (!copy_column(object, destination, offset))
        ok = false;
    }
  }
  if (word(object, 0x8c) != 0 && ok) {
    if (!copy_column(object, destination, 0x8c))
      return false;
  }
  return ok;
}

// NR2003_Server.exe 0x005dcbb0.
bool __fastcall copy_region_morph_data_005dcbb0(void *object, void *edx,
                                                void *destination,
                                                void *context) {
  if (!copy_renderer_object_data_005d8800(object, edx, destination, context))
    return false;
  word(destination, 0x70) = word(object, 0x70);
  bool ok = copy_vertex_channels_005d9dd0(add(object, 0x0c), nullptr,
                                          add(destination, 0x0c), context,
                                          word(object, 0x70));
  for (U offset = 0x74; offset <= 0x90; offset += 4) {
    if (word(object, offset) != 0 && ok) {
      if (!copy_column(object, destination, offset))
        ok = false;
    }
  }
  word(destination, 0x94) = 0;
  const U record_count = word(object, 0x94);
  if (!positive(record_count) || !ok)
    return ok;

  void *allocation = nullptr;
  const auto bytes = record_count * record_size + 4u;
  U records = 0;
  if (_memAlloc(&allocation, bytes) != 0 && allocation != nullptr)
    records = initialize_records(allocation, record_count);
  word(destination, 0x98) = records;
  if (records == 0)
    return false;

  if (!positive(word(object, 0x94)))
    return ok;

  U byte_offset = 0;
  for (U i = 0;
       static_cast<std::int32_t>(i) < static_cast<std::int32_t>(word(object, 0x94));
       ++i, byte_offset += record_size) {
    if (copy_region_record_005dc920(pointer(word(destination, 0x98) + byte_offset),
                                    nullptr,
                                    pointer(word(object, 0x98) + byte_offset)) != 1u)
      return false;
    word(destination, 0x94) = word(destination, 0x94) + 1u;
  }
  return ok;
}
} // namespace nr2003::server::vertex_lists_detail
