#pragma once

#include "rts_product_version.h"

namespace nr2003::network {

extern char rts_product_name_query_1002bc28[37];
extern char rts_product_version_query_1002bc50[40];
extern char rts_product_version_separator_1002bc4e[2];
extern std::uint8_t rts_product_startup_receiver_10058b2c[];

void* __fastcall initialize_product_version_100146d0(void*);
void* __cdecl start_product_version_10014870();
void* __cdecl start_product_version_jump_10014860();
std::int32_t __cdecl product_atoi_10016db7(const char*);
std::int32_t __cdecl product_atol_10016d2c(const char*);

}
