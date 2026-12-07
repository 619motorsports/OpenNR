#include "../platform/msvc_alias.h"
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include "address_enumeration.h"
#include "adapter_discovery.h"
#include "packet_text.h"
#include "runtime/rts.h"

#include <cstdio>
#include <cstring>
#include <process.h>

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint8_t* __cdecl socket_profile_storage_007521d4();
std::uint32_t __cdecl interrupt_count_005f77e0();

namespace {

constexpr std::uint8_t* image_bytes(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}

template<class T>
volatile T& image_value(std::uint32_t address) {
    return *reinterpret_cast<volatile T*>(image_bytes(address));
}

template<class T>
volatile T& profile_value(std::uint32_t address) {
    return *reinterpret_cast<volatile T*>(socket_profile_storage_007521d4() + (address - 0x007521d4));
}

using network::NetworkIpv4Record;
using network::NetworkIpxRecord;
using network::NetworkPacketConfig;

NetworkIpv4Record& ipv4_record(std::int32_t index) {
    return *reinterpret_cast<NetworkIpv4Record*>(image_bytes(0x00f47500) + index * sizeof(NetworkIpv4Record));
}

NetworkIpxRecord& ipx_record(std::int32_t index) {
    return *reinterpret_cast<NetworkIpxRecord*>(image_bytes(0x00f47c08) + index * sizeof(NetworkIpxRecord));
}

#pragma pack(push, 4)
struct RasConnection {
    DWORD size;
    HANDLE handle;
    char entry_name[257];
    char device_type[17];
    char device_name[129];
};
struct RasIpv4Projection {
    DWORD size;
    DWORD error;
    char address[16];
    char server[16];
};
struct RasIpxProjection {
    DWORD size;
    DWORD error;
    char network[9];
    char node[13];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(RasConnection) == 0x19c && offsetof(RasConnection, entry_name) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(RasIpv4Projection) == 0x28 && offsetof(RasIpv4Projection, address) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(RasIpxProjection) == 0x20 && offsetof(RasIpxProjection, node) == 0x11), "");

using EnumerateRas = DWORD (WINAPI*)(RasConnection*, DWORD*, DWORD*);
using ProjectRas = DWORD (WINAPI*)(HANDLE, DWORD, void*, DWORD*);

void set_local_ipv4_origin(NetworkIpv4Record& record) {
    const bool forced_modem = profile_value<std::uint8_t>(0x007521f4) != 0;
    record.ras = forced_modem;
    if (forced_modem) std::memcpy(record.name, "core.ini says mdm", sizeof "core.ini says mdm");
    else std::memcpy(record.name, "<lan>", sizeof "<lan>");
}

void __cdecl resolve_host_addresses_005c7640(void* result) {
    auto* name = reinterpret_cast<char*>(image_bytes(0x00f530a0));
    if (::gethostname(name, 64) != 0) return;
    const auto* host = ::gethostbyname(name);
    if (!host || !host->h_addr_list) return;
    auto* words = static_cast<volatile std::uint32_t*>(result);
    unsigned count = 0;
    for (; count < 6 && host->h_addr_list[count]; ++count) {
        std::uint32_t address;
        std::memcpy(&address, host->h_addr_list[count], sizeof address);
        words[1 + count] = ntohl(address);
    }
    words[0] = count;
}

std::int32_t resolve_hostname_005c75f0() {
    image_value<std::uint8_t>(0x00f530a0) = 0;
    auto& count = image_value<std::int32_t>(0x00f47f0c);
    count = 0;
    const auto thread = _beginthread(resolve_host_addresses_005c7640, 0, image_bytes(0x00f47f0c));
    if (thread != static_cast<std::uintptr_t>(-1)) {
        const auto timeout = static_cast<std::uint32_t>(profile_value<std::int32_t>(0x007521f8)) * 1000u;
        // _beginthread owns its handle and closes it when the callback returns.
        WaitForSingleObject(reinterpret_cast<HANDLE>(thread), timeout);
    }
    return count;
}

} // namespace

void __cdecl disable_network_005c4530() {
    image_value<std::uint8_t>(0x00f53352) = 1;
}

void __cdecl enable_network_005c4540() {
    image_value<std::uint8_t>(0x00f53352) = 0;
}

void __cdecl set_hostname_discovery_005c4570(std::uint8_t enabled) {
    image_value<std::uint8_t>(0x00f5306c) = enabled;
}

std::uint8_t __cdecl hostname_discovery_005c4580() {
    return image_value<std::uint8_t>(0x00f5306c);
}

// Server 005C4EC0/005C6830/005C69D0/005C69E0. The last socket closes the listener list.
void __cdecl close_tcp_race_socket_005c4ec0(void* socket) {
    void* transport;
    std::memcpy(&transport, static_cast<const std::uint8_t*>(socket) + 8, sizeof transport);
    static_cast<volatile std::uint8_t*>(transport)[0xf4] = 0;
    for (std::uint32_t slot = 0x00f4801c; slot < 0x00f52fd2; slot += 0x42f) {
        if (image_value<std::uint8_t>(slot) != 0) return;
    }
    auto& count = image_value<std::int32_t>(0x00f47bc8);
    for (std::int32_t i = 0; i < count; ++i) {
        auto& listener = image_value<SOCKET>(0x00f47bd0 + i * sizeof(SOCKET));
        ::closesocket(listener);
        listener = INVALID_SOCKET;
    }
    count = 0;
}

void __cdecl normalize_network_config_005c4650() {
    auto* packet = reinterpret_cast<volatile NetworkPacketConfig*>(socket_profile_storage_007521d4());
    for (unsigned index = 0; index < 4; ++index) {
        if (packet[index].count < 1) packet[index].count = 1;
        const auto bytes = packet[index].bytes;
        if (bytes < 0x14u) packet[index].bytes = 0x14;
        else if (bytes > 0x304u) packet[index].bytes = 0x304;
    }

    const auto port_override = image_value<std::uint32_t>(0x00f53358);
    auto& port_ready = image_value<std::uint8_t>(0x00f5334c);
    port_ready = 0;
    image_value<std::uint8_t>(0x00f53344) = 0;
    image_value<std::uint8_t>(0x00f5333d) = 0;
    if (port_override != 0) {
        port_ready = 1;
        image_value<std::uint16_t>(0x00f5334e) = static_cast<std::uint16_t>(port_override);
    }
}

std::int32_t __cdecl load_ras_005c4730() {
    auto& module = image_value<HMODULE>(0x00f53330);
    auto& enumerate = image_value<FARPROC>(0x00f53334);
    auto& project = image_value<FARPROC>(0x00f53338);
    enumerate = nullptr;
    project = nullptr;
    if (image_value<std::uint8_t>(0x00f53351) == 0) {
        const auto library = LoadLibraryA("rasapi32");
        module = library;
        if (library) {
            enumerate = GetProcAddress(library, "RasEnumConnectionsA");
            project = GetProcAddress(library, "RasGetProjectionInfoA");
        }
    }
    return 1; // RAS is optional; the stock loader attempts it and returns 1 either way.
}

void __cdecl unload_ras_005c4790() {
    auto& module = image_value<HMODULE>(0x00f53330);
    if (const auto library = module) {
        image_value<FARPROC>(0x00f53338) = nullptr;
        image_value<FARPROC>(0x00f53334) = nullptr;
        FreeLibrary(library);
        module = nullptr;
    }
}

std::int32_t __cdecl initialize_socket_port_005c77d0() {
    auto& ready = image_value<std::uint8_t>(0x00f5334c);
    if (ready != 0) return 1;
    if (image_value<std::uint8_t>(0x00f53352) != 0) return 0;
    const auto* service = ::getservbyname("papy_mpy_ip", "udp");
    image_value<std::uint16_t>(0x00f5334e) = service ? ntohs(static_cast<u_short>(service->s_port)) : 0x7ffe;
    ready = 1;
    return 1;
}

std::uint16_t __cdecl socket_port_005c7b00() {
    if (image_value<std::uint8_t>(0x00f5333c) == 0 || image_value<std::uint8_t>(0x00f5334c) == 0) return 0;
    return image_value<std::uint16_t>(0x00f5334e);
}

// Server counterpart of Main's address parser. The disable byte belongs to Server.
std::int32_t __cdecl parse_ipv4_005c7b60(std::uint32_t* output, const char* text, std::uint16_t* port) {
    if (image_value<std::uint8_t>(0x00f53352) == 0) {
        if (port) *port = 0;
        std::uint32_t address = 0;
        unsigned count = 0;
        for (;;) {
            std::uint32_t octet = 0;
            unsigned digits = 0;
            char separator;
            while ((separator = *text) != '.' && separator != '\0' && separator != ':') {
                if (separator < '0' || separator > '9') {
                    *output = 0;
                    return 0;
                }
                octet = octet * 10 + static_cast<std::uint32_t>(separator - '0');
                ++digits;
                ++text;
            }
            if (octet > 255) break;
            address = (address << 8) | octet;
            ++count;
            if (separator == '.') {
                ++text;
                continue;
            }
            if (count == 4 && digits != 0) {
                *output = address;
                if (port && separator == ':') {
                    for (++text; *text >= '0' && *text <= '9'; ++text) {
                        *port = static_cast<std::uint16_t>(*port * 10 + (*text - '0'));
                    }
                }
                return 1;
            }
            break;
        }
    }
    *output = 0;
    return 0;
}

std::int32_t __cdecl enumerate_ipv4_005c7230() {
    auto& ready = image_value<std::uint8_t>(0x00f5333d);
    auto& count = image_value<std::int32_t>(0x00f53340);
    if (ready != 0) return 1;
    std::int32_t written = 0;
    if (image_value<std::uint8_t>(0x00f53352) == 0 && image_value<std::uint8_t>(0x00f53353) == 0) {
        if (hostname_discovery_005c4580() != 0) {
            const auto resolved = resolve_hostname_005c75f0();
            for (; written < resolved; ++written) {
                auto& record = ipv4_record(written);
                const auto ip = image_value<std::uint32_t>(0x00f47f10 + 4 * written);
                record.address = ip;
                set_local_ipv4_origin(record);
                std::snprintf(record.address_text, sizeof record.address_text, "%u.%u.%u.%u", ip >> 24,
                    (ip >> 16) & 255u, (ip >> 8) & 255u, ip & 255u);
            }
        } else {
            HKEY adapters = HKEY_LOCAL_MACHINE;
            bool opened = false;
            if (::versionGetWindowsVersion() >= 3) {
                opened = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
                    "SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters\\Interfaces", 0, KEY_ENUMERATE_SUB_KEYS,
                    &adapters) == ERROR_SUCCESS;
            }
            if (!opened && ::versionGetWindowsVersion() < 3) {
                opened = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
                    "System\\CurrentControlSet\\Services\\Class\\NetTrans", 0, KEY_ENUMERATE_SUB_KEYS,
                    &adapters) == ERROR_SUCCESS;
            }
            if (opened) {
                char key_name[128];
                DWORD length = sizeof key_name;
                FILETIME modified;
                RegEnumKeyExA(adapters, 0, key_name, &length, nullptr, nullptr, nullptr, &modified);
                for (DWORD index = 0; index < 32; ++index) {
                    length = sizeof key_name;
                    std::memset(key_name, 0, sizeof key_name);
                    if (RegEnumKeyExA(adapters, index, key_name, &length, nullptr, nullptr, nullptr,
                            &modified) != ERROR_SUCCESS) break;
                    HKEY adapter;
                    if (RegOpenKeyExA(adapters, key_name, 0, KEY_QUERY_VALUE, &adapter) != ERROR_SUCCESS) continue;
                    BYTE value[128]{};
                    DWORD value_length = sizeof value;
                    DWORD type;
                    if (RegQueryValueExA(adapter, "IPAddress", nullptr, &type, value, &value_length) == ERROR_SUCCESS &&
                        std::memcmp(value, "0.0.0.0", 8) != 0 && std::memcmp(value, "255.255.255.255", 16) != 0) {
                        // The stock registry walk is bounded by keys, not by the hostname path's six records.
                        auto& record = ipv4_record(written);
                        const auto* text = reinterpret_cast<const char*>(value);
                        std::uint32_t ip;
                        const auto parsed = parse_ipv4_005c7b60(&ip, text, nullptr);
                        record.address = ip;
                        if (parsed != 0) {
                            set_local_ipv4_origin(record);
                            std::strncpy(record.address_text, text, sizeof record.address_text);
                            ++written;
                        }
                    }
                    RegCloseKey(adapter);
                }
                RegCloseKey(adapters);
            }
        }
    }
    count = written;
    if (written <= 0) return 0;
    ready = 1;
    return 1;
}

std::int32_t __cdecl enumerate_ipx_005c76a0() {
    auto& ready = image_value<std::uint8_t>(0x00f53344);
    auto& count = image_value<std::int32_t>(0x00f53348);
    if (ready != 0) return 1;
    bool found = false;
    if (image_value<std::uint8_t>(0x00f53352) == 0 && image_value<std::uint8_t>(0x00f53354) == 0) {
        const auto handle = ::socket(AF_IPX, SOCK_DGRAM, 1000);
        if (handle != INVALID_SOCKET) {
            sockaddr address;
            std::memset(&address, 0, 14);
            address.sa_family = AF_IPX;
            if (::bind(handle, &address, 14) == 0) {
#ifdef _WIN32
                int length = 14;
#else
                socklen_t length = 14;
#endif
                if (::getsockname(handle, &address, &length) != SOCKET_ERROR) {
                    auto& record = ipx_record(0);
                    std::memcpy(record.address, address.sa_data, sizeof record.address);
                    record.ras = 0;
                    std::strncpy(record.name, "<lan>", sizeof record.name);
                    if (network::format_ipx_005c8320(record.network_text, record.node_text, record.address) != 0) {
                        ready = 1;
                        count = 1;
                        found = true;
                    }
                }
            }
            ::closesocket(handle);
            if (found) return 1;
        }
    }
    count = 0;
    return 0;
}

namespace {

void merge_ras_ipv4(const RasConnection& connection, ProjectRas project) {
    RasIpv4Projection address{};
    address.size = sizeof address;
    DWORD bytes = sizeof address;
    if (project(connection.handle, 0x8021, &address, &bytes) != ERROR_SUCCESS) return;
    auto& count = image_value<std::int32_t>(0x00f53340);
    std::int32_t index = 0;
    for (; index < count; ++index) {
        auto& record = ipv4_record(index);
        if (std::strcmp(record.address_text, address.address) == 0) {
            record.ras = 1;
            std::strncpy(record.name, connection.entry_name, sizeof record.name);
            return;
        }
    }
    if (index != count || index >= 6) return;
    auto& record = ipv4_record(index);
    std::uint32_t ip;
    const auto parsed = parse_ipv4_005c7b60(&ip, address.address, nullptr);
    record.address = ip;
    if (parsed == 0) return;
    record.ras = 1;
    std::strncpy(record.address_text, address.address, sizeof record.address_text);
    std::strncpy(record.name, connection.entry_name, sizeof record.name);
    count = count + 1;
}

void merge_ras_ipx(const RasConnection& connection, ProjectRas project) {
    RasIpxProjection address{};
    address.size = sizeof address;
    DWORD bytes = sizeof address;
    if (project(connection.handle, 0x802b, &address, &bytes) != ERROR_SUCCESS) return;
    auto& count = image_value<std::int32_t>(0x00f53348);
    std::int32_t index = 0;
    for (; index < count; ++index) {
        auto& record = ipx_record(index);
        if (network::compare_packet_text_006d8090(reinterpret_cast<const std::uint8_t*>(record.network_text), address.network, 8) == 0 &&
            network::compare_packet_text_006d8090(reinterpret_cast<const std::uint8_t*>(record.node_text), address.node, 12) == 0) {
            record.ras = 1;
            std::strncpy(record.name, connection.entry_name, sizeof record.name);
            return;
        }
    }
    if (index != count || index >= 2) return;
    auto& record = ipx_record(index);
    address.network[8] = '\0';
    if (network::parse_ipx_005c8160(record.address, address.network, address.node) == 0) return;
    record.ras = 1;
    std::strncpy(record.network_text, address.network, sizeof record.network_text);
    std::strncpy(record.node_text, address.node, sizeof record.node_text);
    std::strncpy(record.name, connection.entry_name, sizeof record.name);
    count = count + 1;
}

} // namespace

std::int32_t __cdecl enumerate_network_addresses_005c6ea0() {
    if (image_value<std::uint8_t>(0x00f53353) == 0) enumerate_ipv4_005c7230();
    if (image_value<std::uint8_t>(0x00f53354) == 0) enumerate_ipx_005c76a0();
    if (image_value<std::uint8_t>(0x00f53353) == 0 || image_value<std::uint8_t>(0x00f53354) == 0) {
        const auto enumerate = reinterpret_cast<EnumerateRas>(image_value<FARPROC>(0x00f53334));
        if (enumerate && image_value<FARPROC>(0x00f53338)) {
            RasConnection connections[16]{};
            connections[0].size = sizeof(RasConnection);
            DWORD bytes = sizeof connections;
            DWORD count = 0;
            if (enumerate(connections, &bytes, &count) == ERROR_SUCCESS) {
                for (std::int32_t index = 0; index < static_cast<std::int32_t>(count); ++index) {
                    merge_ras_ipv4(connections[index], reinterpret_cast<ProjectRas>(image_value<FARPROC>(0x00f53338)));
                    merge_ras_ipx(connections[index], reinterpret_cast<ProjectRas>(image_value<FARPROC>(0x00f53338)));
                }
            }
        }
    }
    const bool ipv4 = image_value<std::int32_t>(0x00f53340) > 0;
    if (ipv4) image_value<std::uint8_t>(0x00f5333d) = 1;
    const bool ipx = image_value<std::int32_t>(0x00f53348) > 0;
    if (ipx) image_value<std::uint8_t>(0x00f53344) = 1;
    return ipv4 || ipx;
}

std::int32_t __cdecl begin_network_005c4590() {
    normalize_network_config_005c4650();
    if (image_value<std::uint8_t>(0x00f53352) != 0 || load_ras_005c4730() == 0) return 0;
    WSADATA data;
    if (::WSAStartup(2, &data) == 0) {
        auto& winsock2 = image_value<std::uint8_t>(0x00f53350);
        winsock2 = static_cast<std::uint8_t>(data.wVersion) > 1;
        if (winsock2 && profile_value<std::uint8_t>(0x007521fe) != 0) winsock2 = 0;
        if (enumerate_network_addresses_005c6ea0() != 0 && initialize_socket_port_005c77d0() != 0) {
            image_value<std::uint32_t>(0x00f47bc8) = 0;
            image_value<std::uint32_t>(0x00f47bcc) = interrupt_count_005f77e0() - 1u;
            image_value<std::uint32_t>(0x00f47c04) = 0;
            std::memset(image_bytes(0x00f53030), 0, 14 * sizeof(std::uint32_t));
            image_value<std::uint32_t>(0x00f47f08) = 0;
            image_value<std::uint8_t>(0x00f5333c) = 1;
            return 1;
        }
        ::WSACleanup();
    }
    unload_ras_005c4790();
    return 0;
}

void __cdecl end_network_005c47c0() {
    auto& started = image_value<std::uint8_t>(0x00f5333c);
    if (image_value<std::uint8_t>(0x00f53352) == 0 && started != 0) ::WSACleanup();
    unload_ras_005c4790();
    started = 0;
}

} // namespace nr2003::server
