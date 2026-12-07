#pragma once
#include "../platform/msvc_alias.h"

#include "socket_startup.h"

namespace nr2003::network {

#pragma pack(push, 1)
struct NetworkIpv4Record {
    std::uint32_t address;
    std::uint32_t ras;
    char address_text[16];
    char name[257];
};

struct NetworkIpxRecord {
    std::uint8_t address[10];
    std::uint32_t ras;
    char network_text[12];
    char node_text[16];
    char name[257];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(NetworkIpv4Record) == 0x119), "");
NR_ASSERT_LAYOUT_32((offsetof(NetworkIpv4Record, address_text) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(NetworkIpv4Record, name) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(NetworkIpxRecord) == 0x12B), "");
NR_ASSERT_LAYOUT_32((offsetof(NetworkIpxRecord, ras) == 0xA), "");
NR_ASSERT_LAYOUT_32((offsetof(NetworkIpxRecord, network_text) == 0xE), "");
NR_ASSERT_LAYOUT_32((offsetof(NetworkIpxRecord, node_text) == 0x1A), "");
NR_ASSERT_LAYOUT_32((offsetof(NetworkIpxRecord, name) == 0x2A), "");

extern NetworkIpv4Record ipv4_records_00f48490[6];
extern NetworkIpxRecord ipx_records_00f48b98[2];
extern std::int32_t ipv4_count_00f542d0;
extern std::int32_t ipx_count_00f542d8;
extern std::uint8_t ipv4_disabled_00f542e3;
extern std::uint8_t ipx_disabled_00f542e4;

int __cdecl enumerate_ipv4_005c7720();
int __cdecl enumerate_ipx_005c7b90();
int __cdecl parse_ipv4_005c8050(std::uint32_t*, const char*, std::uint16_t*);
int __cdecl parse_ipx_005c8160(void*, const char*, const char*);
int __cdecl parse_hex_bytes_005c81b0(std::uint8_t*, const char*, std::int32_t);
int __cdecl parse_hex_digit_005c8220(std::int32_t*, char);
void check_network_address_parsers();

}
