#include "renderer_appearance.h"

#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require the MSVC x86 ABI.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using menus::RendererAppearance;
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
namespace nr2003::menus {
#endif

namespace {
using AppearanceCallback = void(__cdecl *)(void *);

#pragma pack(push, 1)
struct ArchiveMode {
  unsigned char prefix[5];
  std::uint32_t mode;
};
#pragma pack(pop)
} // namespace

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
// server.exe 005E2900.
__declspec(noinline) std::uint32_t __fastcall
archive_appearance_005e2900(void *object, void *inherited_edx, Archive *) {
  constexpr auto archive_base = archive_renderer_object_005dfe10;
#else
// NR2003.exe 005E2DF0.
__declspec(noinline) std::uint32_t __fastcall
archive_appearance_005e2df0(void *object, void *inherited_edx, Archive *) {
  constexpr auto archive_base = archive_renderer_object_005e0300;
#endif
  // The one stack argument is also the version home, after the base call.
  auto *const version =
      static_cast<volatile std::int32_t *>(_AddressOfReturnAddress()) + 1;
  auto *const archive = reinterpret_cast<Archive *>(
      *reinterpret_cast<const volatile std::uintptr_t *>(version));
  if (archive_base(object, inherited_edx, archive) != 1)
    return 0;

  *version = 2;
  if (!archive->transferBytes(const_cast<std::int32_t *>(version),
                              sizeof(*version)))
    return 0;

  auto *const mode = reinterpret_cast<const volatile ArchiveMode *>(archive);
  if (mode->mode == 0 && *version > 2)
    return 0;

  auto *const appearance = static_cast<RendererAppearance *>(object);
  const auto transfer_object = [archive](void *&field) {
    return archive->transferPersistentObject(
        reinterpret_cast<PersistentObject **>(&field));
  };
  if (!transfer_object(appearance->base_texture) ||
      !transfer_object(appearance->detail_texture) ||
      !transfer_object(appearance->light_map) ||
      !transfer_object(appearance->bump_map) ||
      !transfer_object(appearance->environment_map) ||
      !transfer_object(appearance->specular_map))
    return 0;

  if (mode->mode == 0 && *version < 2)
    appearance->morph_texture = nullptr;
  else if (!transfer_object(appearance->morph_texture))
    return 0;

  if (!archive->transferBytes(appearance->ambient,
                              sizeof(appearance->ambient)) ||
      !archive->transferBytes(appearance->diffuse,
                              sizeof(appearance->diffuse)) ||
      !archive->transferBytes(appearance->specular,
                              sizeof(appearance->specular)) ||
      !archive->transferBytes(&appearance->shininess,
                              sizeof(appearance->shininess)) ||
      !archive->transferBytes(&appearance->reflectivity,
                              sizeof(appearance->reflectivity)) ||
      !archive->transferBytes(&appearance->opacity,
                              sizeof(appearance->opacity)) ||
      !archive->transferBytes(&appearance->unknown_88,
                              sizeof(appearance->unknown_88)))
    return 0;

  appearance->environment_index = -1;
#if defined(NR2003_SERVER_FOREGROUND)
  constexpr auto callback_offset = 0x00f6d450u - 0x00760000u;
  const auto callback = *reinterpret_cast<AppearanceCallback const volatile *>(
      server_zero_state_00760000 + callback_offset);
#else
  // COFF view of main_zero_state_00761000 + (00F6E3E0 - 00761000).
  const auto callback = reinterpret_cast<AppearanceCallback>(
      static_cast<void *volatile &>(appearance_archive_callback_00f6e3e0));
#endif
  if (callback)
    callback(object);
  return 1;
}
#pragma runtime_checks("", restore)

} // namespace nr2003::<edition>
