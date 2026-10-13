#pragma once

#include <cstdint>

namespace nr2003 {
namespace network {

struct IcmpTextBuffers {
    char protocol[8];
    char redirect[8];
    char parameter[8];
    char type[8];
    char unreachable[8];
    char time[8];
    char code[8];
};

extern IcmpTextBuffers icmp_text_buffers_00f5c94c;
extern char icmp_numeric_codes_00fae580[11][8];

void __cdecl icmp_text_005cf740(const char**, const char**, std::uint32_t, std::uint32_t);
const char* __cdecl unreachable_text_005cfa90(std::uint8_t);
const char* __cdecl redirect_text_005cfb60(std::uint8_t);
const char* __cdecl time_text_005cfbc0(std::uint8_t);
const char* __cdecl parameter_text_005cfc00(std::uint8_t);
const char* __cdecl protocol_text_005cfc40(std::uint8_t);
void check_icmp_text();

}
}
