#include "crt_startup.h"
#include "platform_input.h"

namespace nr2003::core {
namespace {
volatile std::uint32_t &word(std::uintptr_t base, unsigned offset) {
  return *reinterpret_cast<volatile std::uint32_t *>(base + offset);
}

void __cdecl dispose_input_driver_005d1b50() {
  input_device_00f5d500.destroy_006c38d2();
}
} // namespace

// CRT row 3424 constructs the device before registering its cleanup.
void __cdecl cpp_initializer_005d1b20() {
  input_device_00f5d500.construct_006c38cc();
  register_exit_006c4f40(dispose_input_driver_005d1b50);
}

// NR2003.exe 005D2320, 48 bytes. The original initializes eight device table
// fields, not the remaining device bytes.
PlatformInputContext *__thiscall PlatformInputContext::initialize_005d2320() {
  const auto base = reinterpret_cast<std::uintptr_t>(this);
  for (unsigned index = 0; index < 8; ++index)
    word(base, 4 + index * 0x262) =
        reinterpret_cast<std::uintptr_t>(input_device_table_006f85cc);
  word(base, 0) =
      reinterpret_cast<std::uintptr_t>(input_context_table_006f85c8);
  word(base, 0x1314) = 0;
  word(base, 0x1318) = 0;
  return this;
}

// NR2003.exe 005D2350, 32 bytes. The table writes run backward and leave the
// counts and device state unchanged.
void __thiscall PlatformInputContext::dispose_005d2350() {
  const auto base = reinterpret_cast<std::uintptr_t>(this);
  word(base, 0) =
      reinterpret_cast<std::uintptr_t>(input_context_table_006f85c8);
  for (unsigned index = 8; index != 0;)
    word(base, 4 + --index * 0x262) =
        reinterpret_cast<std::uintptr_t>(input_device_table_006f85cc);
}

// NR2003.exe 005D1B70 and 005D1B90, ten bytes each.
PlatformInputContext *__cdecl initialize_input_context_005d1b70() {
  return input_context_00f5d508.initialize_005d2320();
}
void __cdecl dispose_input_context_005d1b90() {
  input_context_00f5d508.dispose_005d2350();
}

// NR2003.exe 005D1B80, twelve bytes; 005D1B60, ten bytes. Retain the genuine
// exit-registration result.
std::int32_t __cdecl register_input_context_exit_005d1b80() {
  return register_exit_006c4f40(dispose_input_context_005d1b90);
}
std::int32_t __cdecl start_input_context_005d1b60() {
  initialize_input_context_005d1b70();
  return register_input_context_exit_005d1b80();
}

} // namespace nr2003::core
