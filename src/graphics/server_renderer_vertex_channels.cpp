#include "../platform/msvc_alias.h"
#include "server_renderer_vertex_channels.h"

#include "physics/rts_persistent_fields.h"
#include "runtime/rts.h"

#include <cstddef>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__))
#error Server VertexChannels requires Win32 MSVC.
#endif

namespace nr2003::server {
namespace {
using nr::physics::persistent_detail::word;
using DeleteChannel = decltype(&destroy_vertex_channels_005e38f0);
const DeleteChannel vertex_channels_table_006f7710[1]{
    destroy_vertex_channels_005e38f0};
struct VertexChannels {
  const DeleteChannel *table;
  void *slots[24];
};
NR_ASSERT_LAYOUT_32((sizeof(VertexChannels) == 0x64), "");
NR_ASSERT_LAYOUT_32((offsetof(VertexChannels, slots) == 4), "");

void *__fastcall initialize_channel_fields(void *object) {
  auto &channels = *static_cast<volatile VertexChannels *>(object);
  for (auto &slot : channels.slots)
    slot = nullptr;
  channels.table = vertex_channels_table_006f7710;
  return object;
}

std::uint32_t __fastcall archive_channels_body(void *object, void *,
                                               Archive *archive,
                                               std::uint32_t count,
                                               std::int32_t *version) {
  *version = 3;
  if (!archive->transferBytes(version, 4))
    return 0;
  if (word(archive, 5) == 0 && *version > 3)
    return 0;
  auto &channels = *static_cast<VertexChannels *>(object);
  const auto size = count * 8u;
  for (unsigned i = 0; i != 4; ++i) {
    if (!archive->transferPointer(&channels.slots[i], size))
      return 0;
  }
  const auto first = (*version < 3 && word(archive, 5) == 0) ? 8u : 4u;
  for (unsigned i = first; i != 24; ++i) {
    if (!archive->transferPointer(&channels.slots[i], size))
      return 0;
  }
  return 1;
}
} // namespace

// NR2003_Server.exe 0x005d9b90.
void *__fastcall initialize_vertex_channels_005d9b90(void *object) {
  return initialize_channel_fields(object);
}

// NR2003_Server.exe 0x005d9bf0.
void __fastcall dispose_vertex_channels_005d9bf0(void *object) {
  auto &channels = *static_cast<volatile VertexChannels *>(object);
  auto *first = channels.slots[0];
  channels.table = vertex_channels_table_006f7710;
  if (first)
    _memFree(first);
  for (unsigned i = 1; i != 24; ++i) {
    if (auto *allocation = channels.slots[i])
      _memFree(allocation);
  }
  for (auto &slot : channels.slots)
    slot = nullptr;
}

// NR2003_Server.exe 0x005e38f0.
void *__fastcall destroy_vertex_channels_005e38f0(void *object, void *,
                                                  volatile std::uint32_t flags) {
  dispose_vertex_channels_005d9bf0(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

// NR2003_Server.exe 0x005d9dd0.
bool __fastcall copy_vertex_channels_005d9dd0(void *object, void *,
                                              void *destination, void *,
                                              std::uint32_t count) {
  auto &source = *static_cast<volatile VertexChannels *>(object);
  auto &target = *static_cast<volatile VertexChannels *>(destination);
  bool ok = true;
  for (unsigned i = 0; i != 24; ++i) {
    if (source.slots[i] == nullptr)
      continue;
    const std::uint32_t bytes = count * 8u;
    void *allocation = nullptr;
    const auto status = _memAlloc(&allocation, bytes);
    void *published = status != 0 ? allocation : nullptr;
    target.slots[i] = published;
    if (published == nullptr) {
      if (i == 23)
        return false;
      ok = false;
      continue;
    }
    const auto *from = static_cast<const volatile std::uint32_t *>(source.slots[i]);
    auto *to = static_cast<volatile std::uint32_t *>(published);
    for (std::uint32_t words = bytes / 4u; words != 0; --words)
      *to++ = *from++;
  }
  return ok;
}

// NR2003_Server.exe 0x005e0750.
std::uint32_t __fastcall archive_vertex_channels_005e0750(void *object,
                                                          void *edx,
                                                          Archive *archive,
                                                          std::uint32_t count) {
  std::int32_t version = 0;
  return archive_channels_body(object, edx, archive, count, &version);
}
} // namespace nr2003::server
