#include "rts_product_version_queries.h"

static_assert(sizeof(void*) == 4 && sizeof(int) == 4 && sizeof(std::int32_t) == 4);

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// rts.dll 100149E0..100149E5. The four-DWORD owner already exists.
int __cdecl productMiniVersion() {
    return nr2003::network::rts_product_version_numbers_10058b30[2];
}

// rts.dll 100149F0..100149F5.
int __cdecl productMicroVersion() {
    return nr2003::network::rts_product_version_numbers_10058b30[3];
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
