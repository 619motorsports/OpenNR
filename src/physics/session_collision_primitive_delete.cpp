#include "session_collision_primitive_delete.h"
#include "core/background_state_release.h"
#include "core/protected_integer_lifecycle_internal.h"

namespace nr2003::physics {
using U=std::uint32_t;
using core::integer_lifecycle_detail::word;

// Main 005798A0, 32 bytes. Capture the delete flag before publishing the base table.
void* __fastcall delete_collision_normal_005798a0(void* object,void*,U flags) {
    void* volatile self=object;volatile U mode=flags;
    word(self)=reinterpret_cast<U>(collision_base_table_006ee630);
    if(mode&1u)core::memory_free_005cfccc(self);
    return self;
}

// Main 005798C0, 32 bytes.
void* __fastcall delete_collision_variant_a_005798c0(void* object,void*,U flags) {
    void* volatile self=object;volatile U mode=flags;
    word(self)=reinterpret_cast<U>(collision_base_table_006ee630);
    if(mode&1u)core::memory_free_005cfccc(self);
    return self;
}

// Main 005798E0, 32 bytes.
void* __fastcall delete_collision_variant_b_005798e0(void* object,void*,U flags) {
    void* volatile self=object;volatile U mode=flags;
    word(self)=reinterpret_cast<U>(collision_base_table_006ee630);
    if(mode&1u)core::memory_free_005cfccc(self);
    return self;
}

// Main 00579960, 32 bytes.
void* __fastcall delete_collision_bounds_00579960(void* object,void*,U flags) {
    void* volatile self=object;volatile U mode=flags;
    word(self)=reinterpret_cast<U>(collision_base_table_006ee630);
    if(mode&1u)core::memory_free_005cfccc(self);
    return self;
}
}
