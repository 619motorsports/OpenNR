#include "../platform/ptr32.h"
#include "network/protocol_cipher_key.h"
#include "core/native_protocol_key_string.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
using namespace nr2003::network;
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::core {
// Main 0062E5B0, 66 bytes: VC6 basic_string::_Tidy for protocol key strings.
std::uint32_t __fastcall reset_protocol_key_string_0062e5b0(
    void *object, void *, std::uint32_t release) {
  auto *const base = static_cast<std::uint8_t *>(object);
  auto &data_slot = *reinterpret_cast<char **>(base + 0x04);
  auto &length_slot = *reinterpret_cast<std::uint32_t *>(base + 0x08);
  auto &capacity_slot = *reinterpret_cast<std::uint32_t *>(base + 0x0c);
  if (static_cast<std::uint8_t>(release) != 0 && data_slot != nullptr) {
    auto *const header = reinterpret_cast<std::uint8_t *>(data_slot - 1);
    if (*header != 0)
      --(*header);
    else
      delete_no_track_object_00401cf0(header);
  }
  data_slot = nullptr;
  length_slot = 0;
  capacity_slot = 0;
  return 0;
}
// Main 00631160, 231 bytes: VC6 basic_string::_Copy for protocol key strings.
std::uint32_t __fastcall grow_protocol_key_string_00631160(
    void *object, void *, std::uint32_t requested) {
  auto *const base = static_cast<std::uint8_t *>(object);
  auto &data_slot = *reinterpret_cast<char **>(base + 0x04);
  const auto length = *reinterpret_cast<const std::uint32_t *>(base + 0x08);
  auto &capacity_slot = *reinterpret_cast<std::uint32_t *>(base + 0x0c);

  std::uint32_t capacity = requested | 0x1fu;
  if (capacity > 0xfffffffdu)
    capacity = requested;

  char *raw = nullptr;
  try {
    const auto alloc_size = static_cast<std::int32_t>(capacity + 2u);
    raw = static_cast<char *>(
        allocate_no_track_object_00401d10(alloc_size >= 0 ? alloc_size : 0));
  } catch (...) {
    capacity = requested;
    const auto alloc_size = static_cast<std::int32_t>(capacity + 2u);
    raw = static_cast<char *>(
        allocate_no_track_object_00401d10(alloc_size >= 0 ? alloc_size : 0));
  }

  if (length > 0) {
    const char *src = data_slot;
    char *dst = raw + 1;
    for (std::uint32_t i = 0; i < length; ++i)
      dst[i] = src[i];
  }

  if (data_slot != nullptr) {
    auto *const header = reinterpret_cast<std::uint8_t *>(data_slot - 1);
    if (*header != 0)
      --(*header);
    else
      delete_no_track_object_00401cf0(header);
  }

  capacity_slot = capacity;
  char *const next_data = raw + 1;
  data_slot = next_data;
  next_data[-1] = 0;
  next_data[length] = '\0';
  return nr::platform::ptr_to_u32(next_data);
}
}
#pragma runtime_checks("", restore)
