#include "session_collision_helpers.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma optimize("", off)

namespace nr2003::physics {
using U=CollisionWord;

// Main 00575810, 61 bytes. Keep the original seventh word live across the base call.
__declspec(noinline) void* __fastcall initialize_collision_variant_a_00575810(void* object,void*,U,U,U,U,U,U,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const self=object;
    const U sixth=home[5];
    const U radius=home[3];
    const U fifth=home[4];
    const U z=home[2];
    const U y=home[1];
    const U x=home[0];
    initialize_collision_normal_00575780(self,nullptr,x,y,z,radius,0,fifth,sixth);
    const U value=home[6];
    *reinterpret_cast<volatile U*>(self)=reinterpret_cast<U>(collision_variant_a_table_006f60b4);
    *reinterpret_cast<volatile U*>(static_cast<std::uint8_t*>(self)+0x41)=value;
    return self;
}

// Main 00575850, 61 bytes.
__declspec(noinline) void* __fastcall initialize_collision_variant_b_00575850(void* object,void*,U,U,U,U,U,U,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const self=object;
    const U sixth=home[5];
    const U radius=home[3];
    const U fifth=home[4];
    const U z=home[2];
    const U y=home[1];
    const U x=home[0];
    initialize_collision_normal_00575780(self,nullptr,x,y,z,radius,0,fifth,sixth);
    const U value=home[6];
    *reinterpret_cast<volatile U*>(self)=reinterpret_cast<U>(collision_variant_b_table_006f60cc);
    *reinterpret_cast<volatile U*>(static_cast<std::uint8_t*>(self)+0x41)=value;
    return self;
}
}

#pragma optimize("", on)
