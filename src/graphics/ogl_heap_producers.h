#pragma once
#include "../platform/msvc_alias.h"

#include "ogl_crt_tls.h"

namespace nr::graphics {

struct OglLegacyPair { volatile std::uint32_t first; volatile std::uint32_t second; };
struct OglLegacyRegion {
    OglLegacyRegion* volatile next;
    OglLegacyRegion* volatile previous;
    OglLegacyPair* volatile cursor;
    OglLegacyPair* volatile hint;
    std::uint8_t* volatile base;
    std::uint8_t* volatile end;
    OglLegacyPair pairs[1024];
    std::uint8_t tail_2018[8];
};
NR_ASSERT_LAYOUT_32((sizeof(OglLegacyPair) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(OglLegacyRegion) == 0x2020), "");
NR_ASSERT_LAYOUT_32((offsetof(OglLegacyRegion, hint) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(OglLegacyRegion, base) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(OglLegacyRegion, pairs) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(OglLegacyRegion, tail_2018) == 0x2018), "");
extern OglLegacyRegion ogl_legacy_region_10072f00;
extern OglLegacyRegion* volatile ogl_legacy_current_10074f20;
extern volatile std::uint32_t ogl_legacy_committed_1017ab54;
extern volatile std::uint32_t ogl_small_capacity_101943c8;
extern std::uint8_t* volatile ogl_small_current_101943d0;
extern volatile std::uint32_t ogl_small_field_101943d4;
extern volatile std::int32_t ogl_small_count_101943d8;
extern std::uint8_t* volatile ogl_small_headers_101943dc;
void __cdecl terminate_ogl_heap_1005f480();
void __cdecl release_ogl_legacy_region_10060fe9(OglLegacyRegion*);
void __cdecl decommit_ogl_legacy_pages_1006103f(std::int32_t);

template<class T> inline volatile T& ogl_heap_field(void* pointer, unsigned offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(pointer) + offset);
}

}
