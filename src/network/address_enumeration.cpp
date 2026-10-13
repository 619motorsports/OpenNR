#include "address_enumeration.h"
#include "packet_text.h"

#include <cstring>

namespace nr2003::network {

NetworkIpv4Record ipv4_records_00f48490[6]{};
NetworkIpxRecord ipx_records_00f48b98[2]{};
std::int32_t ipv4_count_00f542d0{};
std::int32_t ipx_count_00f542d8{};
std::uint8_t ipv4_disabled_00f542e3{};
std::uint8_t ipx_disabled_00f542e4{};

namespace {

#pragma pack(push, 4)
struct RasConnection {
    DWORD size;
    HANDLE connection;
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

static_assert(sizeof(RasConnection) == 0x19C);
static_assert(offsetof(RasConnection, entry_name) == 8);
static_assert(sizeof(RasIpv4Projection) == 0x28);
static_assert(offsetof(RasIpv4Projection, address) == 8);
static_assert(sizeof(RasIpxProjection) == 0x20);
static_assert(offsetof(RasIpxProjection, node) == 0x11);

using EnumerateRas = DWORD (WINAPI*)(RasConnection*, DWORD*, DWORD*);
using ProjectRas = DWORD (WINAPI*)(HANDLE, DWORD, void*, DWORD*);

}

int __cdecl enumerate_network_addresses_005c7390() {
    if (ipv4_disabled_00f542e3 == 0) enumerate_ipv4_005c7720();
    if (ipx_disabled_00f542e4 == 0) enumerate_ipx_005c7b90();
    if ((ipv4_disabled_00f542e3 == 0 || ipx_disabled_00f542e4 == 0) &&
        ras_enum_connections_00f542c4 != nullptr && ras_projection_info_00f542c8 != nullptr) {
        RasConnection connections[16];
        std::memset(connections, 0, sizeof(connections));
        connections[0].size = 0x19C;
        DWORD bytes = 0x19C0;
        DWORD count = 0;
        const auto enumerate = reinterpret_cast<EnumerateRas>(ras_enum_connections_00f542c4);
        const auto project = reinterpret_cast<ProjectRas>(ras_projection_info_00f542c8);
        if (enumerate(connections, &bytes, &count) == 0 && static_cast<std::int32_t>(count) > 0) {
            for (std::int32_t index = 0; index < static_cast<std::int32_t>(count); ++index) {
                auto& connection = connections[index];
                RasIpv4Projection ipv4;
                std::memset(&ipv4, 0, sizeof(ipv4));
                ipv4.size = 0x28;
                bytes = 0x28;
                if (project(connection.connection, 0x8021, &ipv4, &bytes) == 0) {
                    std::int32_t entry = 0;
                    for (; entry < ipv4_count_00f542d0; ++entry) {
                        auto& record = ipv4_records_00f48490[entry];
                        if (std::strcmp(record.address_text, ipv4.address) == 0) {
                            record.ras = 1;
                            std::strncpy(record.name, connection.entry_name, 0x101);
                            break;
                        }
                    }
                    if (entry == ipv4_count_00f542d0 && entry < 6) {
                        auto& record = ipv4_records_00f48490[entry];
                        if (parse_ipv4_005c8050(&record.address, ipv4.address, nullptr) != 0) {
                            record.ras = 1;
                            std::strncpy(record.address_text, ipv4.address, 0x10);
                            std::strncpy(record.name, connection.entry_name, 0x101);
                            ++ipv4_count_00f542d0;
                        }
                    }
                }
                RasIpxProjection ipx;
                std::memset(&ipx, 0, sizeof(ipx));
                ipx.size = 0x20;
                bytes = 0x20;
                if (project(connection.connection, 0x802B, &ipx, &bytes) == 0) {
                    std::int32_t entry = 0;
                    for (; entry < ipx_count_00f542d8; ++entry) {
                        auto& record = ipx_records_00f48b98[entry];
                        if (compare_packet_text_006d8090(reinterpret_cast<const std::uint8_t*>(record.network_text), ipx.network, 8) == 0 &&
                            compare_packet_text_006d8090(reinterpret_cast<const std::uint8_t*>(record.node_text), ipx.node, 12) == 0) {
                            record.ras = 1;
                            std::strncpy(record.name, connection.entry_name, 0x101);
                            break;
                        }
                    }
                    if (entry == ipx_count_00f542d8 && entry < 2) {
                        ipx.network[8] = '\0';
                        auto& record = ipx_records_00f48b98[entry];
                        if (parse_ipx_005c8160(record.address, ipx.network, ipx.node) != 0) {
                            record.ras = 1;
                            std::strncpy(record.network_text, ipx.network, 12);
                            std::strncpy(record.node_text, ipx.node, 16);
                            std::strncpy(record.name, connection.entry_name, 0x101);
                            ++ipx_count_00f542d8;
                        }
                    }
                }
            }
        }
    }
    if (ipv4_count_00f542d0 > 0) ipv4_ready_00f542cd = 1;
    if (ipx_count_00f542d8 > 0) ipx_ready_00f542d4 = 1;
    return ipv4_count_00f542d0 > 0 || ipx_count_00f542d8 > 0 ? 1 : 0;
}

}
