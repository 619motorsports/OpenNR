#pragma once
#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#endif

#include <cstddef>
#include <cstdint>

namespace nr2003 {
namespace core {

struct ReferenceResource;
struct PapyFile;

#ifndef _WIN32
template <class T>
struct ProfileCarPtr32 {
  std::uint32_t raw;

  ProfileCarPtr32() = default;
  ProfileCarPtr32(T ptr) : raw(nr::platform::ptr_to_u32(ptr)) {}
  ProfileCarPtr32 &operator=(T ptr) {
    raw = nr::platform::ptr_to_u32(ptr);
    return *this;
  }
  ProfileCarPtr32 &operator=(std::nullptr_t) {
    raw = 0u;
    return *this;
  }
  void operator=(T ptr) volatile {
    raw = nr::platform::ptr_to_u32(ptr);
  }
  void operator=(std::nullptr_t) volatile {
    raw = 0u;
  }
  T get() const { return nr::platform::u32_to_ptr<std::remove_pointer_t<T>>(raw); }
  T get() const volatile {
    return nr::platform::u32_to_ptr<std::remove_pointer_t<T>>(raw);
  }
  operator T() const { return get(); }
  operator T() const volatile { return get(); }
  explicit operator bool() const { return raw != 0u; }
  explicit operator bool() const volatile { return raw != 0u; }
  bool operator==(std::nullptr_t) const { return raw == 0u; }
  bool operator!=(std::nullptr_t) const { return raw != 0u; }
  bool operator==(std::nullptr_t) const volatile { return raw == 0u; }
  bool operator!=(std::nullptr_t) const volatile { return raw != 0u; }
};
template <class T>
using ProfileCarFieldPtr = ProfileCarPtr32<T>;
#else
template <class T>
using ProfileCarFieldPtr = T;
#endif

#pragma pack(push, 1)
struct ProfileCar {
  char filename[0x20];
  std::uint32_t loaded_mask;
  std::int32_t category;
  std::uint8_t available;
  std::uint8_t data_29[0xA8];
  std::uint32_t value_d1;
  std::int32_t class_d5;
  char text_d9[4];
  std::int32_t value_dd;
  std::uint8_t data_e1[0x38];
  std::uint32_t value_119;
  float scale_11d[15];
  std::uint32_t data_159[15];
  std::uint32_t value_195;
  ProfileCarFieldPtr<void *> allocation_199;
  ProfileCarFieldPtr<ReferenceResource *> resource_19d;
  ProfileCarFieldPtr<ReferenceResource *> resource_1a1;
  ProfileCarFieldPtr<ReferenceResource *> resource_1a5;
  std::uint8_t byte_1a9;
  std::uint8_t byte_1aa;

  void __thiscall clear_004fe420(std::uint8_t mask);
  void __thiscall reset_metadata_004fef00();
  void __thiscall clear_004fdf30(std::uint8_t mask);
  void __thiscall reset_metadata_004fea10();
  float __thiscall profile_car_ai_mean_004fe6f0(std::int32_t index) const;
  float __thiscall profile_car_ai_deviation_004fe740(std::int32_t index) const;
  std::int32_t __thiscall load_004fe280(const char *filename,
                                        std::uint32_t mask,
                                        std::int32_t argument_3,
                                        std::int32_t argument_4);
  std::int32_t __thiscall parse_004fe330(PapyFile *file, std::uint32_t mask,
                                         std::int32_t argument_3,
                                         std::int32_t argument_4);
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(ProfileCar) == 0x1AB), "Profile car size");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, loaded_mask) == 0x20), "Car mask offset");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, category) == 0x24), "Car category offset");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, data_29) == 0x29), "Car metadata offset");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, class_d5) == 0xD5), "Car class offset");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, scale_11d) == 0x11D), "Car scale offset");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, allocation_199) == 0x199), "Car allocation offset");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, resource_1a5) == 0x1A5), "Car resource offset");

extern ProfileCar profile_car_00897918;
extern ProfileCar profile_car_00897ac3;
extern char profile_series_directory_00897230[0x20];
const char *__cdecl profile_series_directory_00445140();
const char *__cdecl cars_directory_004fe250();
const char *__cdecl profile_car_filename_00445590(std::int32_t slot,
                                                  std::int32_t index);
void __cdecl select_fallback_cars_004453a0();
char *__cdecl file_home_directory_005cfd1a();
std::int32_t __cdecl file_change_directory_005cfd14(const char *directory);

} // namespace core

namespace menus {

void __cdecl change_profile_series_00445150(const char *directory);

}
} // namespace nr2003
