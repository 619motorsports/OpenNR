#pragma once

#include "context_protected.h"

namespace nr2003::network {

void check_context_protected_values();

}

namespace nr2003::server {

void* __fastcall relocate_protected_0051c0e0(void*, void*, void*);
double __fastcall store_protected_float_0051bf00(void*, void*, const float*);

#if defined(NR2003_SERVER_FOREGROUND)
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace protected_values {
inline auto* pool() {
    // 00F6DB6C: width +0, bucket count +4, bucket pointer +8.
    return reinterpret_cast<network::ProtectedPool*>(server_zero_state_00760000 + 0x80db6c);
}
inline auto* storage() { return server_zero_state_00760000 + 0x80f988; } // 00F6F988, 0x1800 bytes
inline auto* mask() {
    return reinterpret_cast<std::uint32_t*>(server_zero_state_00760000 + 0x811188); // 00F71188
}
inline auto* ready() { return server_zero_state_00760000 + 0x81119a; } // 00F7119A
inline auto* fault() {
    return reinterpret_cast<volatile std::uint32_t*>(server_zero_state_00760000 + 0x81119c); // 00F7119C
}
}
#endif

}
