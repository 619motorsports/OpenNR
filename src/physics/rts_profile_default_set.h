#pragma once
#include "../platform/msvc_alias.h"

#include "menus/rts_profile_defaults.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#include <cstddef>
#include <cstdint>
#include <type_traits>
#endif

namespace nr::physics {
#ifndef _WIN32
template<class T>
struct DefaultSetPtr32 {
    std::uint32_t token;
    T get() const volatile {
        return nr::platform::u32_to_ptr<std::remove_pointer_t<T>>(token);
    }
    operator T() const volatile { return get(); }
    void operator=(T value) volatile {
        token = nr::platform::ptr_to_u32(value);
    }
    void operator=(std::nullptr_t) volatile {
        token = 0u;
    }
};
struct RtsProfileDefaultSet {
    DefaultSetPtr32<void* const*> table;
    DefaultSetPtr32<RtsProfileDefaultSet*> next;
};
#else
struct RtsProfileDefaultSet {
    void* const* table;
    RtsProfileDefaultSet* next;
};
#endif
NR_ASSERT_LAYOUT_32((sizeof(RtsProfileDefaultSet) == 8), "");
extern void* const rts_default_set_table_10025424[2];
RtsProfileDefaultSet* __fastcall rts_construct_default_set_10012820(RtsProfileDefaultSet*, void*);
void __fastcall rts_destroy_default_set_10012840(RtsProfileDefaultSet*, void*);
RtsProfileDefaultSet* __fastcall rts_delete_default_set_10012850(RtsProfileDefaultSet*, void*, std::uint8_t);
}
