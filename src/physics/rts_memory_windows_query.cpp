#include "rts_ptr32_compat.h"
#include "../platform/msvc_alias.h"
#include "rts_custom_memory.h"
#include "rts_loading_head.h"
#include "rts_persistent_fields.h"
#include "../network/rts_message_format.h"
#include <intrin.h>

#ifdef _WIN32
extern "C" decltype(&::GetLastError) volatile rts_driver_get_last_error_import;
#pragma comment(linker, "/alternatename:_rts_driver_get_last_error_import=__imp__GetLastError@0")
extern "C" decltype(&::CloseHandle) volatile rts_driver_close_handle_import;
#pragma comment(linker, "/alternatename:_rts_driver_close_handle_import=__imp__CloseHandle@4")
extern "C" decltype(&::GetTickCount) volatile rts_driver_get_tick_count_import;
#pragma comment(linker, "/alternatename:_rts_driver_get_tick_count_import=__imp__GetTickCount@0")
extern "C" decltype(&::SetLastError) volatile rts_driver_set_last_error_import;
#pragma comment(linker, "/alternatename:_rts_driver_set_last_error_import=__imp__SetLastError@4")
extern "C" decltype(&::ReleaseMutex) volatile rts_driver_release_mutex_import;
#pragma comment(linker, "/alternatename:_rts_driver_release_mutex_import=__imp__ReleaseMutex@4")
extern "C" decltype(&::DeviceIoControl) volatile rts_driver_device_io_import;
#pragma comment(linker, "/alternatename:_rts_driver_device_io_import=__imp__DeviceIoControl@32")
extern "C" decltype(&::GetVersion) volatile rts_driver_get_version_import;
#pragma comment(linker, "/alternatename:_rts_driver_get_version_import=__imp__GetVersion@0")
extern "C" decltype(&::WaitForSingleObject) volatile rts_driver_wait_import;
#pragma comment(linker, "/alternatename:_rts_driver_wait_import=__imp__WaitForSingleObject@8")
extern "C" decltype(&::CreateMutexA) volatile rts_driver_create_mutex_import;
#pragma comment(linker, "/alternatename:_rts_driver_create_mutex_import=__imp__CreateMutexA@12")
extern "C" decltype(&::CreateFileA) volatile rts_driver_create_file_import;
#pragma comment(linker, "/alternatename:_rts_driver_create_file_import=__imp__CreateFileA@28")
#else
static constexpr decltype(&::GetLastError) rts_driver_get_last_error_import = &::GetLastError;
static constexpr decltype(&::CloseHandle) rts_driver_close_handle_import = &::CloseHandle;
static constexpr decltype(&::GetTickCount) rts_driver_get_tick_count_import = &::GetTickCount;
static constexpr decltype(&::SetLastError) rts_driver_set_last_error_import = &::SetLastError;
static constexpr decltype(&::ReleaseMutex) rts_driver_release_mutex_import = &::ReleaseMutex;
static constexpr decltype(&::DeviceIoControl) rts_driver_device_io_import = &::DeviceIoControl;
static constexpr decltype(&::GetVersion) rts_driver_get_version_import = &::GetVersion;
static constexpr decltype(&::WaitForSingleObject) rts_driver_wait_import = &::WaitForSingleObject;
static constexpr decltype(&::CreateMutexA) rts_driver_create_mutex_import = &::CreateMutexA;
static constexpr decltype(&::CreateFileA) rts_driver_create_file_import = &::CreateFileA;
#endif

namespace nr::physics {

// rts.dll 10014B60, 97 bytes. The native result is a version category, not a Boolean.
std::uint32_t __cdecl rts_memory_windows_version_10014b60() {
    OSVERSIONINFOA version{};
    NR_ASSERT_LAYOUT_32((sizeof(version) == 0x94), "");
    version.dwOSVersionInfoSize = 0x94;
    if (!::GetVersionExA(&version)) return 0;
    if (version.dwPlatformId == 1) return version.dwMinorVersion != 0 ? 2 : 1;
    return version.dwPlatformId == 2 ? 3 : 0;
}

// rts.dll 1000C830, 178 bytes. The native walker advances before each VirtualQuery call.
void __cdecl rts_memory_query_regions_1000c830(std::uint32_t* output, void* records,
    std::int32_t* count, std::uint32_t limit, std::int32_t capacity,
    const void* begin, const void* end) {
    auto* limit_slot = reinterpret_cast<volatile std::uint32_t*>(&limit);
    if (*limit_slot == 0) *limit_slot = 0x7fffffff;
    auto* counter = *reinterpret_cast<std::int32_t* volatile*>(&count);
    MEMORY_BASIC_INFORMATION information{};
    NR_ASSERT_LAYOUT_32((sizeof(information) == 0x1c), "");
    if (counter != nullptr) *reinterpret_cast<volatile std::int32_t*>(counter) = 0;
    auto position = nr::physics::rts_ptr_to_u32(*reinterpret_cast<const void* volatile*>(&begin));
    const auto initial_end = nr::physics::rts_ptr_to_u32(*reinterpret_cast<const void* volatile*>(&end));
    std::uint32_t total = 0;
    if (position < initial_end) {
        auto* entries = *reinterpret_cast<void* volatile*>(&records);
        do {
            const auto previous = *reinterpret_cast<volatile std::uint32_t*>(&information.RegionSize);
            if (total >= *limit_slot) break;
            position += previous;
            if (::VirtualQuery(reinterpret_cast<void*>(position), &information, 0x1c) != 0x1c) break;
            const auto state = *reinterpret_cast<volatile std::uint32_t*>(&information.State);
            const auto span = *reinterpret_cast<volatile std::uint32_t*>(&information.RegionSize);
            if (state == 0x1000) {
                const auto protection = *reinterpret_cast<volatile std::uint32_t*>(&information.Protect);
                if (protection == 2 || protection == 4) {
                    if (counter != nullptr && entries != nullptr) {
                        const auto index = *reinterpret_cast<volatile std::int32_t*>(counter);
                        const auto maximum = *reinterpret_cast<volatile std::int32_t*>(&capacity);
                        if (index < maximum) {
                            auto* record = reinterpret_cast<volatile std::uint32_t*>(
                                nr::physics::rts_ptr_to_u32(entries) + static_cast<std::uint32_t>(index) * 8u);
                            record[0] = position;
                            record[1] = span;
                            *reinterpret_cast<volatile std::uint32_t*>(counter) = static_cast<std::uint32_t>(index) + 1;
                        }
                    }
                    total += span;
                }
            }
        } while (position < nr::physics::rts_ptr_to_u32(*reinterpret_cast<const void* volatile*>(&end)));
    }
    auto* target = *reinterpret_cast<std::uint32_t* volatile*>(&output);
    if (target != nullptr) *reinterpret_cast<volatile std::uint32_t*>(target) = total;
}

namespace driver_detail {
// Native addresses name views within the one shared mapping, not new owners.
constexpr std::uint32_t initialized = 0x1002b110;
constexpr std::uint32_t device = 0x1002b114;
constexpr std::uint32_t access_denied = 0x1002b118;
constexpr std::uint32_t tick_mode = 0x1002b11c;
constexpr std::uint32_t reply = 0x1002fd58;
constexpr std::uint32_t error = 0x1002fd5c;
constexpr std::uint32_t request = 0x1002fd60;
constexpr std::uint32_t security = 0x1002fd70;
constexpr std::uint32_t second_mutex = 0x1002fd7c;
constexpr std::uint32_t family = 0x1002fd80;
constexpr std::uint32_t missing = 0x1002fd84;
constexpr std::uint32_t mutex = 0x1002fd88;

inline void* at(std::uint32_t native_address) {
    return persistent_detail::add(rts_loading_abort_state_1002fd8c, native_address - 0x1002fd8cu);
}
inline volatile std::uint32_t& state(std::uint32_t native_address) {
    return persistent_detail::word(at(native_address));
}
// Keep the full volatile target load when a caller uses only the low sixteen bits.
__declspec(noinline) std::uint32_t load_word(const volatile void* address) {
    return persistent_detail::word(const_cast<const void*>(address));
}
inline HANDLE handle(std::uint32_t native_address) {
    return reinterpret_cast<HANDLE>(state(native_address));
}
inline std::uint32_t tick_product() {
    const std::uint32_t first = rts_driver_get_tick_count_import();
    const std::uint32_t second = rts_driver_get_tick_count_import();
    return ~first * second;
}
}

// RTS 10001010..1000102B, 28 bytes. This closes the driver, not either mutex.
std::uint32_t __cdecl rts_driver_close_10001010() {
    using namespace driver_detail;
    const auto current = state(device);
    if (current == 0xffffffffu) return current;
    const auto result = rts_driver_close_handle_import(reinterpret_cast<HANDLE>(current));
    state(device) = 0xffffffffu;
    return static_cast<std::uint32_t>(result);
}

// RTS 100014E0..10001611, 306 bytes. Version rejection returns one after closing.
__declspec(noinline) std::uint32_t __cdecl rts_driver_open_100014e0(
    const char*, void*, void*, std::uint32_t) {
    using namespace driver_detail;
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto attributes = homes[3];
    const auto filename = homes[0];
    const auto opened = rts_driver_create_file_import(reinterpret_cast<const char*>(filename),
        0xc0000000u, 3, nullptr, 3, attributes, nullptr);
    state(device) = nr::physics::rts_ptr_to_u32(opened);
    if (opened == INVALID_HANDLE_VALUE) {
        const auto output = homes[2];
        const auto last_error = rts_driver_get_last_error_import();
        persistent_detail::word(reinterpret_cast<void*>(output), 4) = last_error;
        rts_driver_set_last_error_import(last_error);
        return 0;
    }

    const auto first_code = state(family) << 16;
    DWORD transferred;
    const auto output = homes[2];
    const auto input = homes[1];
    const auto first_handle = handle(device);
    const auto device_io = rts_driver_device_io_import;
    state(missing) = 0;
    const auto queried = device_io(first_handle, first_code, reinterpret_cast<void*>(input), 16,
        reinterpret_cast<void*>(output), 8, &transferred, nullptr);
    const auto queried_family = state(family);
    const auto minimum_version = queried_family == 0x22u ? 0x501u : 0x405u;
    bool version_supported = false;
    if (queried != 0) {
        const auto version_word = load_word(reinterpret_cast<const void*>(output));
        version_supported = (version_word & 0xffffu) >= minimum_version;
    }
    if (version_supported) {
        const auto command = (state(family) << 16) | 0x10u;
        const auto current = handle(device);
        const auto result = device_io(current, command, reinterpret_cast<void*>(input), 16,
            reinterpret_cast<void*>(output), 8, &transferred, nullptr);
        if (result == 0) {
            const auto last_error = rts_driver_get_last_error_import();
            persistent_detail::word(reinterpret_cast<void*>(output), 4) = last_error;
        } else if (persistent_detail::word(reinterpret_cast<void*>(output), 4) == 0) {
            return 1;
        }
        const auto closing = handle(device);
        rts_driver_close_handle_import(closing);
        state(device) = 0xffffffffu;
        return 0;
    }
    persistent_detail::word(reinterpret_cast<void*>(output), 4) = 0x20000002u;
    const auto closing = handle(device);
    rts_driver_close_handle_import(closing);
    state(device) = 0xffffffffu;
    return 1;
}

// RTS 10001030..100014D2, 1187 bytes. Retain partial initialization and late reads.
__declspec(noinline) std::uint32_t __cdecl rts_driver_request_10001030(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    using namespace driver_detail;
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    rts_driver_set_last_error_import(0);
    if (state(initialized) == 0) {
        const auto create_mutex = rts_driver_create_mutex_import;
        state(security + 8) = 1;
        state(security) = 12;
        state(security + 4) = 0;
        const auto attributes = static_cast<SECURITY_ATTRIBUTES*>(at(security));
        const auto first = create_mutex(attributes, FALSE, nullptr);
        state(mutex) = nr::physics::rts_ptr_to_u32(first);
        const auto second = create_mutex(attributes, FALSE, nullptr);
        state(second_mutex) = nr::physics::rts_ptr_to_u32(second);
        state(initialized) = 1;
    }
    const auto waiting = handle(mutex);
    rts_driver_wait_import(waiting, INFINITE);
    const auto operation = load_word(homes) & 0xffffu;
    const auto argument_1 = load_word(homes + 1) & 0xffffu;
    const auto argument_2 = load_word(homes + 2) & 0xffffu;
    const auto argument_3 = load_word(homes + 3) & 0xffffu;
    state(request) = operation;
    state(request + 4) = argument_1;
    state(request + 8) = argument_2;
    state(request + 12) = argument_3;
    const auto version = rts_driver_get_version_import();
    if (state(device) != 0xffffffffu) {
        if (operation == 0xffffu) {
            const auto closing = handle(device);
            rts_driver_close_handle_import(closing);
            state(device) = 0xffffffffu;
        } else {
            const auto command = (state(family) << 16) | 0x10u;
            DWORD transferred;
            const auto current = handle(device);
            const auto result = rts_driver_device_io_import(current, command, at(request), 16,
                at(reply), 8, &transferred, nullptr);
            if (result != 0 && state(reply) != 0xffa00000u) {
                const auto last_error = state(error);
                rts_driver_set_last_error_import(last_error);
                const auto releasing = handle(mutex);
                rts_driver_release_mutex_import(releasing);
                return state(reply);
            }
            const auto last_error = state(error);
            rts_driver_set_last_error_import(last_error);
            const auto closing = handle(device);
            rts_driver_close_handle_import(closing);
            state(device) = 0xffffffffu;
        }
    } else if (state(tick_mode) != 0) {
        if (operation != 0xffffu) {
            const auto releasing = handle(mutex);
            rts_driver_release_mutex_import(releasing);
            return tick_product();
        }
        state(tick_mode) = 0;
    } else {
        state(access_denied) = 0;
        state(missing) = 1;
        // Native compares the already masked DWORD with FFFFFFFF, not FFFF.
        if (operation != 0xffffffffu) {
            if ((version & 0x80000000u) == 0) {
                char filename[260];
                for (std::uint32_t kind = 1; kind <= 2; ++kind) {
                    const auto source = kind == 1 ? 0x1002b154u : 0x1002b140u;
                    nr2003::network::rts_format_buffer_100166e0(filename,
                        static_cast<const char*>(at(0x1002b150)), static_cast<const char*>(at(source)));
                    state(family) = kind == 1 ? 0x22u : 0x16u;
                    auto cursor = nr::physics::rts_ptr_to_u32(filename);
                    std::uint32_t remaining = 0xffffffffu;
                    do {
                        if (remaining == 0) break;
                        --remaining;
                    } while (*reinterpret_cast<const volatile std::uint8_t*>(cursor++) != 0);
                    const auto last_character = nr::physics::rts_ptr_to_u32(filename) + ~remaining - 2u;
                    for (std::uint32_t number = 1; number <= 3; ++number) {
                        *reinterpret_cast<volatile std::uint8_t*>(last_character) =
                            static_cast<std::uint8_t>(number + (kind == 1 ? 0xffffffffu : 0u) + 0x30u);
                        if (rts_driver_open_100014e0(filename, at(request), at(reply), 0x80) != 0) {
                            state(missing) = 0;
                            const auto last_error = state(error);
                            rts_driver_set_last_error_import(last_error);
                            const auto releasing = handle(mutex);
                            rts_driver_release_mutex_import(releasing);
                            return state(reply);
                        }
                        if (state(error) == 5) {
                            state(missing) = 0;
                            state(access_denied) = 1;
                        }
                        if (state(error) == 2) break;
                    }
                }
            } else if ((version & 0xffu) < 4) {
                const auto result = tick_product();
                if (result != 0) {
                    state(tick_mode) = 1;
                    const auto releasing = handle(mutex);
                    rts_driver_release_mutex_import(releasing);
                    return result;
                }
            } else {
                for (std::uint32_t kind = 1; kind <= 2; ++kind) {
                    state(family) = kind == 1 ? 0x22u : 0x16u;
                    const auto source = kind == 1 ? 0x1002b154u : 0x1002b12cu;
                    if (rts_driver_open_100014e0(static_cast<const char*>(at(source)),
                        at(request), at(reply), 0x04000000) != 0) {
                        state(missing) = 0;
                        const auto last_error = state(error);
                        rts_driver_set_last_error_import(last_error);
                        const auto releasing = handle(mutex);
                        rts_driver_release_mutex_import(releasing);
                        return state(reply);
                    }
                }
                if (state(error) == 5) {
                    state(missing) = 0;
                    state(access_denied) = 1;
                }
                if (state(error) == 2) {
                    const auto result = tick_product();
                    if (result != 0) {
                        rts_driver_set_last_error_import(0);
                        state(tick_mode) = 1;
                        const auto releasing = handle(mutex);
                        rts_driver_release_mutex_import(releasing);
                        return result;
                    }
                }
            }
            const auto last_error = state(missing) != 0 ? 2u :
                state(access_denied) == 0 ? 0x20000001u : 5u;
            rts_driver_set_last_error_import(last_error);
        }
    }
    const auto releasing = handle(mutex);
    rts_driver_release_mutex_import(releasing);
    if (rts_driver_get_last_error_import() == 0x120u) rts_driver_set_last_error_import(0);
    return tick_product();
}

}
