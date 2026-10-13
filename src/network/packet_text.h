#pragma once

#include <cstdint>

namespace nr2003 {
namespace network {

extern std::uint32_t text_locale_00f9f3a8;
extern volatile long text_locale_writers_00faec8c;
extern volatile long text_locale_readers_00faec90;

int __cdecl compare_packet_text_006d8090(const std::uint8_t*, const char*, std::uint32_t);
std::uint32_t __cdecl lowercase_text_006c62c3(std::uint32_t);
void __cdecl lock_text_locale_006d0236(int);
void __cdecl unlock_text_locale_006d0297(int);

}
}
