#pragma once
#include <cstdint>

namespace nr2003::network {
extern volatile std::int32_t rts_product_version_numbers_10058b30[4];
}

int __cdecl productMiniVersion();
int __cdecl productMicroVersion();
