#include "platform_input.h"
#include "application.h"
#include "crt_startup.h"

// === src/core/platform_input_enumeration.cpp ===
namespace nr2003::core {
namespace {
void** table(void* interface) { return *reinterpret_cast<void** volatile*>(interface); }
}

// NR2003.exe 005D1DB0, 496 bytes. The native not-found result is accepted for each range update.
std::uint32_t __cdecl configure_input_device_005d1db0(void* interface) {
    auto* const first_table = table(interface);
    const auto window = main_window_005f50b0();
    using Cooperative = HRESULT (__stdcall*)(void*, HWND, DWORD);
    // Try stock 0x15 (DISCL_EXCLUSIVE | DISCL_FOREGROUND | DISCL_NOWINKEY) first; fall back
    // gracefully on modern Windows if DISCL_NOWINKEY or exclusive mode is rejected for a device.
    HRESULT coop = reinterpret_cast<Cooperative>(first_table[13])(interface, window, 0x15);
    if (coop != 0) coop = reinterpret_cast<Cooperative>(table(interface)[13])(interface, window, 0x05);
    if (coop != 0) coop = reinterpret_cast<Cooperative>(table(interface)[13])(interface, window, 0x06);
    if (coop != 0) coop = reinterpret_cast<Cooperative>(table(interface)[13])(interface, window, 0x0a);
    if (coop != 0) return 0;
    using Format = HRESULT (__stdcall*)(void*, const void*);
    if (reinterpret_cast<Format>(table(interface)[11])(interface, &input_joystick_format_0061bb00) != 0) return 0;
    using Unacquire = HRESULT (__stdcall*)(void*);
    reinterpret_cast<Unacquire>(table(interface)[8])(interface);
    std::uint32_t range[6] = {0x18, 0x10, 0, 1, 0x3e8, 0x61a8};
    using Property = HRESULT (__stdcall*)(void*, std::uintptr_t, const void*);
    for (unsigned offset = 0; offset < 32; offset += 4) {
        range[2] = offset;
        const auto result = reinterpret_cast<Property>(table(interface)[6])(interface, 4, range);
        if (result < 0 && static_cast<std::uint32_t>(result) != 0x80070002u) return 0;
    }
    const std::uint32_t mode[5] = {0x14, 0x10, 0, 0, 1};
    if (reinterpret_cast<Property>(table(interface)[6])(interface, 10, mode) < 0) return 0;
    using Acquire = HRESULT (__stdcall*)(void*);
    const auto acq = reinterpret_cast<Acquire>(table(interface)[7])(interface);
    // Accept S_OK (0), S_FALSE (1, already acquired), and E_ACCESSDENIED (0x80070005, window not
    // yet foreground at startup; poll_005d2a20 will acquire automatically once focused).
    return (acq == 0 || acq == 1 || static_cast<std::uint32_t>(acq) == 0x80070005u) ? 1 : 0;
}

// NR2003.exe 005D1CF0, 187 bytes. Keep the original QueryInterface ownership and release conditions.
BOOL __stdcall input_enumeration_005d1cf0(const void* object, void*) {
    if (!object) return 1;
    GUID instance;
    auto* const destination = reinterpret_cast<volatile std::uint32_t*>(&instance);
    auto* const source = reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + 4);
    for (unsigned index = 0; index < 4; ++index) destination[index] = source[index];
    auto* const input = input_direct_interface_00f5e848;
    void* device = nullptr;
    using Create = HRESULT (__stdcall*)(void*, const GUID*, void**, void*);
    if (reinterpret_cast<Create>(table(input)[3])(input, &instance, &device, nullptr) != 0) return 1;
    void* extended = nullptr;
    using Query = HRESULT (__stdcall*)(void*, const GUID*, void**);
    if (reinterpret_cast<Query>(table(device)[0])(device, &input_device_iid_006fb700, &extended) == 0) {
        if (configure_input_device_005d1db0(extended) != 1 || input_context_00f5d508.add_device_005d2450(extended) == 0) {
            using Release = ULONG (__stdcall*)(void*);
            reinterpret_cast<Release>(table(extended)[2])(extended);
            extended = nullptr;
        }
    }
    if (device) {
        using Release = ULONG (__stdcall*)(void*);
        reinterpret_cast<Release>(table(device)[2])(device);
    }
    return 1;
}

}

// === src/core/platform_input_lifetime.cpp ===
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
