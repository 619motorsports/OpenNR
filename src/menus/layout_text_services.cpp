#include "../platform/ptr32.h"
#include "../core/application.h"
#include "../core/series_profiles.h"
#include "layout_controls.h"

#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
HINSTANCE __cdecl application_instance_005f4bd0();
extern std::uint8_t layout_missing_text_enabled_00f71805[];
namespace {
constexpr char layout_missing_text_00754e54[] = "(!)";
}
#else
namespace nr2003::menus {
using pump_detail::field;

const char layout_font_directory_007565bc[] = "font";
const std::uint32_t layout_font_suffix_007565c4[] = {0x6666622eu};
const std::uint8_t layout_font_suffix_tail_007565c8[] = {0};
const char layout_missing_text_00755dec[] = "(!)";

// NR2003.exe 00612040..006120D5.
__declspec(noinline) void *__fastcall
load_layout_font_00612040(ResourceManager *manager, void *, const char *name) {
  struct Capture {
    ResourceManager *manager;
    const char *name;
    void *resource;
    std::uint32_t length;
  };
  volatile Capture saved;
  saved.manager = manager;
  saved.name = name;
  if (!saved.name || !*reinterpret_cast<const volatile char *>(saved.name))
    return nullptr;
  char buffer[256];
  buffer[0] = 0;
  auto address = nr::platform::ptr_to_u32(saved.name);
  std::uint32_t remaining = 0xFFFFFFFFu;
  while (remaining) {
    auto value = *reinterpret_cast<const volatile char *>(address);
    --remaining;
    ++address;
    if (!value)
      break;
  }
  saved.length = ~remaining;
  address -= saved.length;
  auto destination = nr::platform::ptr_to_u32(buffer);
  remaining = 0xFFFFFFFFu;
  while (remaining) {
    auto value = *reinterpret_cast<volatile char *>(destination);
    --remaining;
    ++destination;
    if (!value)
      break;
  }
  --destination;
  for (std::uint32_t count = saved.length >> 2; count; --count) {
    auto word = *reinterpret_cast<const volatile std::uint32_t *>(address);
    *reinterpret_cast<volatile std::uint32_t *>(destination) = word;
    address += 4u;
    destination += 4u;
  }
  for (std::uint32_t count = saved.length & 3u; count; --count) {
    auto value = *reinterpret_cast<const volatile std::uint8_t *>(address);
    *reinterpret_cast<volatile std::uint8_t *>(destination) = value;
    ++address;
    ++destination;
  }
  destination = nr::platform::ptr_to_u32(buffer);
  remaining = 0xFFFFFFFFu;
  while (remaining) {
    auto value = *reinterpret_cast<volatile char *>(destination);
    --remaining;
    ++destination;
    if (!value)
      break;
  }
  auto suffix = *reinterpret_cast<const volatile std::uint32_t *>(
      layout_font_suffix_007565c4);
  auto tail = *reinterpret_cast<const volatile std::uint8_t *>(
      layout_font_suffix_tail_007565c8);
  --destination;
  *reinterpret_cast<volatile std::uint32_t *>(destination) = suffix;
  *reinterpret_cast<volatile std::uint8_t *>(destination + 4u) = tail;
  saved.resource =
      saved.manager->load_00612160(layout_font_directory_007565bc, buffer);
  if (!saved.resource || field<std::uint32_t>(saved.resource, 8) == 2)
    return saved.resource;
  saved.manager->release_00612950(saved.resource);
  return nullptr;
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005F9240..005F931C.
std::uint32_t __fastcall
translate_layout_text_005f9240(void *, void *, std::uint32_t identifier,
                               std::uint16_t *output, std::uint32_t capacity) {
  const auto application_instance = application_instance_005f4bd0;
  const auto *const missing_enabled = layout_missing_text_enabled_00f71805;
  const auto &missing_text = layout_missing_text_00754e54;
#else
// Main 005F9730..005F9810.
std::uint32_t __fastcall
translate_layout_text_005f9730(void *, void *, std::uint32_t identifier,
                               std::uint16_t *output, std::uint32_t capacity) {
  const auto application_instance = core::application_instance_005f50c0;
  const auto *const missing_enabled = layout_missing_text_enabled_00f72795;
  const auto &missing_text = layout_missing_text_00755dec;
#endif
  if (!output)
    return 0;
  if (!identifier) {
    output[0] = 0;
    return 1;
  }

  char buffer[0x1100];
  auto loaded = LoadStringA(application_instance(), identifier, buffer,
                            static_cast<int>(capacity));
  if (!loaded &&
      *reinterpret_cast<const volatile std::uint8_t *>(missing_enabled)) {
    std::memcpy(buffer, missing_text, sizeof(missing_text));
    loaded = sizeof(missing_text) - 1;
  }
  if (loaded > 0) {
    const auto length = static_cast<int>(std::strlen(buffer));
    const auto converted = MultiByteToWideChar(
        CP_ACP, 0, buffer, length, reinterpret_cast<wchar_t *>(output),
        static_cast<int>(capacity - 1u));
    if (converted) {
      output[converted] = 0;
      return 1;
    }
  }
  output[0] = 0;
  return 0;
}
}
