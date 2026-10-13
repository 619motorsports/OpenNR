#include "adapter_ipv4.h"
#include "core/task_thread.h"
#include "core/series_profiles.h"
#include "runtime/rts.h"

#include <cstring>

namespace nr2003::network {

int __cdecl enumerate_ipv4_005c7720() {
    if (ipv4_ready_00f542cd != 0) return 1;
    if (port_disabled_00f542e2 == 0 && ipv4_disabled_00f542e3 == 0) {
        if (hostname_discovery_00f53ffc != 0) {
            const auto count = resolve_hostname_005c7ae0();
            if (count > 0) {
                std::int32_t written = 0;
                while (written < count) {
                    auto& record = ipv4_records_00f48490[written];
                    const bool forced = force_modem_0075318c != 0;
                    const auto address = host_addresses_00f48e9c.addresses[written];
                    record.address = address;
                    record.ras = forced;
                    const char* name = forced ? "core.ini says mdm" : "<lan>";
                    char* destination = record.name;
                    do { *destination++ = *name; } while (*name++ != 0);
                    core::format_006c4f81(record.address_text, "%d.%d.%d.%d", address >> 24,
                        (address >> 16) & 255, (address >> 8) & 255, address & 255);
                    ++written;
                }
                ipv4_count_00f542d0 = written;
                ipv4_ready_00f542cd = 1;
                return 1;
            }
        } else {
            HKEY key = HKEY_LOCAL_MACHINE;
            bool opened = false;
            if (::versionGetWindowsVersion() >= 3) {
                opened = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
                    "SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters\\Interfaces", 0, 8, &key) == ERROR_SUCCESS;
            }
            if (!opened) {
                if (::versionGetWindowsVersion() < 3) {
                    opened = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
                        "System\\CurrentControlSet\\Services\\Class\\NetTrans", 0, 8, &key) == ERROR_SUCCESS;
                }
                if (!opened) key = HKEY_LOCAL_MACHINE;
            }
            char key_name[128];
            FILETIME modified;
            if (opened) {
                DWORD length = 128;
                // The original discards this first enumeration result.
                RegEnumKeyExA(key, 0, key_name, &length, nullptr, nullptr, nullptr, &modified);
            }
            std::uint32_t index = 0;
            std::int32_t written = 0;
            if (key != HKEY_LOCAL_MACHINE) {
                while (static_cast<std::int32_t>(index) < 32 && key != HKEY_LOCAL_MACHINE) {
                    std::memset(key_name, 0, 128);
                    DWORD length = 128;
                    if (RegEnumKeyExA(key, index, key_name, &length, nullptr, nullptr, nullptr, &modified) != ERROR_SUCCESS) break;
                    HKEY subkey;
                    if (RegOpenKeyExA(key, key_name, 0, 1, &subkey) == ERROR_SUCCESS) {
                        BYTE value[128];
                        std::memset(value, 0, 128);
                        DWORD value_length = 128;
                        DWORD type;
                        if (RegQueryValueExA(subkey, "IPAddress", nullptr, &type, value, &value_length) == ERROR_SUCCESS
                            && std::memcmp(value, "0.0.0.0", 8) != 0 && std::memcmp(value, "255.255.255.255", 16) != 0) {
                            // The original registry path has no six-record capacity check.
                            auto* record = reinterpret_cast<NetworkIpv4Record*>(reinterpret_cast<std::uintptr_t>(ipv4_records_00f48490)
                                + static_cast<std::uint32_t>(written) * 0x119);
                            if (parse_ipv4_005c8050(&record->address, reinterpret_cast<const char*>(value), nullptr) != 0) {
                                const bool forced = force_modem_0075318c != 0;
                                record->ras = forced;
                                const char* name = forced ? "core.ini says mdm" : "<lan>";
                                char* destination = record->name;
                                do { *destination++ = *name; } while (*name++ != 0);
                                core::copy_n_006c4b00(record->address_text, reinterpret_cast<const char*>(value), 16);
                                ++written;
                            }
                        }
                        RegCloseKey(subkey);
                    }
                    ++index;
                }
                if (key != HKEY_LOCAL_MACHINE) RegCloseKey(key);
                if (written > 0) {
                    ipv4_count_00f542d0 = written;
                    ipv4_ready_00f542cd = 1;
                    return 1;
                }
            }
        }
    }
    ipv4_count_00f542d0 = 0;
    return 0;
}

}
