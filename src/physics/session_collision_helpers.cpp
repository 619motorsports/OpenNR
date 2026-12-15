#include "../platform/ptr32.h"
#include "session_collision_helpers.h"
#include "session_collision_primitive_delete.h"
#include "core/game_server_session_transition.h"
#include "core/session_model_geometry.h"
#include <cmath>
#include <cstring>
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma optimize("", off)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::physics {
#endif
using U=CollisionWord;
namespace {
template<class T=U> __forceinline volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p)+offset);
}
}

// Main 00577520 / Server 00577030. Read each public word at its native store epoch.
__declspec(noinline) void* __fastcall
SESSION_MODEL_PROFILE(initialize_collision_bounds_00577520, initialize_collision_bounds_00577030)
    (void* object,void*,U,U,U,U,U,U,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U owner=home[6],x=home[0];
    word(object,4)=owner;
    word(object,8)=0;
    word(object,12)=0;
    auto* values=reinterpret_cast<std::uint8_t*>(object)+0x10;
    word(object,0x28)=x;
    word(object)=nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(collision_bounds_table_006f6100, physics::server_collision_bounds_table_006f5100));
    word(object,0x40)=nr::platform::ptr_to_u32(values);
    word(values)=x;
    U value=home[1];word(object,0x2c)=value;word(object,0x14)=value;
    value=home[2];word(object,0x30)=value;word(object,0x18)=value;
    value=home[3];word(object,0x34)=value;word(object,0x1c)=value;
    value=home[4];word(object,0x38)=value;word(object,0x20)=value;
    value=home[5];word(object,0x3c)=value;word(object,0x24)=value;
    return object;
}

// Main 00577580 / Server 00577090. EAX retains the captured fifth word.
__declspec(noinline) U __fastcall
SESSION_MODEL_PROFILE(set_collision_bounds_00577580, set_collision_bounds_00577090)
    (void* object,void*,U,U,U,U,U,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    U first=home[0],second=home[1];
    word(object,0x28)=first;
    first=home[2];word(object,0x2c)=second;
    second=home[3];word(object,0x30)=first;
    first=home[4];word(object,0x34)=second;
    second=home[5];word(object,0x38)=first;
    word(object,0x3c)=second;
    return first;
}

// Main 00577B80 / Server 00577690. Optional vectors copy with ordered, fresh reads.
__declspec(noinline) void* __fastcall
SESSION_MODEL_PROFILE(initialize_collision_link_00577b80, initialize_collision_link_00577690)
    (void* object,void*,void*,void*,const void*,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U right=home[1],left=home[0];
    word(object,8)=right;
    const U tag=home[3]&0xffu;
    word(object,4)=left;
    word(object,0x40)=tag;
    word(object,0x3c)=0;
    word(object)=nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(&collision_link_table_006f6118, physics::server_collision_link_table_006f5118));
    word<std::uint8_t>(object,0x58)=0;
    word<std::uint8_t>(object,0x59)=0;
    word<std::uint8_t>(object,0x5a)=0;
    word(object,0x50)=0;word(object,0x54)=0;
    word(object,0x18)=0;word(object,0x1c)=0;word(object,0x20)=0;word(object,0x24)=0;
    word(object,0x28)=0;word(object,0x2c)=0;word(object,0x30)=0;word(object,0x34)=0;word(object,0x38)=0;
    U owner=word(object,4);
    word(object,0x10)=0;
    if (owner) owner=word(reinterpret_cast<void*>(owner),4);
    if (!owner) {
        owner=word(object,8);
        if (owner) owner=word(reinterpret_cast<void*>(owner),4);
    }
    word(object,12)=owner;
    const U vector=home[2];
    U copied=0;
    if (vector) {
        const U first=word(reinterpret_cast<void*>(vector));
        copied=nr::platform::ptr_to_u32(object)+0x44;
        word(reinterpret_cast<void*>(copied))=first;
        const U second=word(reinterpret_cast<void*>(vector),4);
        word(reinterpret_cast<void*>(copied),4)=second;
        const U third=word(reinterpret_cast<void*>(vector),8);
        word(reinterpret_cast<void*>(copied),8)=third;
    }
    word(object,0x14)=copied;
    return object;
}

// Main 00577C80 / Server 00577790. The descriptor pointer is inside the bank.
__declspec(noinline) void* __cdecl
SESSION_MODEL_PROFILE(take_collision_link_00577c80, take_collision_link_00577790)(U) {
#if defined(NR2003_SERVER_FOREGROUND)
    auto* pool=word<void*>(server_zero_state_00760000,0x00c7d7f8-0x00760000);
#else
    auto* pool=word<void*>(core::server_model_bank_00c74e20,0x9968);
#endif
    const U result=word(pool);
    if (result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

#if defined(NR2003_SERVER_FOREGROUND)
using physics::server_collision_normal_table_006f509c;

// Server 00575290. Initialize collision normal object and precompute 1/|n| and r^2.
__declspec(noinline) void* __fastcall initialize_collision_normal_00575290(
    void* object, void*, U nx, U ny, U nz, U radius, U arg4, U arg5, U arg6) {
    auto* const bytes = static_cast<std::uint8_t*>(object);
    *reinterpret_cast<const void* const**>(bytes) = server_collision_normal_table_006f509c;
    *reinterpret_cast<U*>(bytes + 0x04) = arg5;
    *reinterpret_cast<U*>(bytes + 0x08) = 0u;
    *reinterpret_cast<U*>(bytes + 0x0c) = 0u;
    *reinterpret_cast<U*>(bytes + 0x10) = arg6;
    *reinterpret_cast<U*>(bytes + 0x14) = nx;
    *reinterpret_cast<U*>(bytes + 0x18) = ny;
    *reinterpret_cast<U*>(bytes + 0x1c) = nz;
    *reinterpret_cast<U*>(bytes + 0x24) = nx;
    *reinterpret_cast<U*>(bytes + 0x28) = ny;
    *reinterpret_cast<U*>(bytes + 0x2c) = nz;
    *reinterpret_cast<U*>(bytes + 0x30) = radius;
    *reinterpret_cast<U*>(bytes + 0x38) = arg4;
    *reinterpret_cast<U*>(bytes + 0x3c) = 0u;
    bytes[0x40] = 0u;
    float fx{}, fy{}, fz{}, fr{};
    std::memcpy(&fx, &nx, sizeof(fx));
    std::memcpy(&fy, &ny, sizeof(fy));
    std::memcpy(&fz, &nz, sizeof(fz));
    std::memcpy(&fr, &radius, sizeof(fr));
    const float inv_len = 1.0f / std::sqrt(fx * fx + fy * fy + fz * fz);
    const float r_sq = fr * fr;
    std::memcpy(bytes + 0x20, &inv_len, sizeof(inv_len));
    std::memcpy(bytes + 0x34, &r_sq, sizeof(r_sq));
    return object;
}
#else
// Main 00517C2A, 20 bytes. The native size argument is unused.
void* __cdecl take_collision_query_record_00517c2a(U) {
    auto* pool=word<void*>(collision_query_pool_00bb3f58);
    const U result=word(pool);
    if(result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

// Main 0051715A, 20 bytes. The descriptor has no new storage owner.
void* __cdecl take_collision_query_record_0051715a(U) {
    auto* pool=word<void*>(collision_query_pool_00bad930);
    const U result=word(pool);
    if(result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

// Main 005171FA, 20 bytes. The descriptor has no new storage owner.
void* __cdecl take_collision_query_record_005171fa(U) {
    auto* pool=word<void*>(collision_query_pool_00bba5ac);
    const U result=word(pool);
    if(result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

// Main 00517E0A, 20 bytes. The descriptor has no new storage owner.
void* __cdecl take_collision_query_record_00517e0a(U) {
    auto* pool=word<void*>(collision_query_pool_00bc4ba8);
    const U result=word(pool);
    if(result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

// Main 005173DA, 20 bytes. The descriptor has no new storage owner.
void* __cdecl take_collision_query_record_005173da(U) {
    auto* pool=word<void*>(collision_query_pool_00bc4ba4);
    const U result=word(pool);
    if(result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

// Main 005174AA, 20 bytes. The descriptor has no new storage owner.
void* __cdecl take_collision_query_record_005174aa(U) {
    auto* pool=word<void*>(collision_query_pool_00ba71c0);
    const U result=word(pool);
    if(result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

// Main 0051757A, 20 bytes. The descriptor has no new storage owner.
void* __cdecl take_collision_query_record_0051757a(U) {
    auto* pool=word<void*>(collision_query_pool_00bcf6f4);
    const U result=word(pool);
    if(result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

// Main 0051764A, 20 bytes. The descriptor has no new storage owner.
void* __cdecl take_collision_query_record_0051764a(U) {
    auto* pool=word<void*>(collision_query_pool_00bb3f50);
    const U result=word(pool);
    if(result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

// Main 00519690, 26 bytes. Publish the base table after the owner and zero fields.
void* __fastcall initialize_collision_record_00519690(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    word(object,4)=home[0];
    word(object,8)=0;
    word(object,12)=0;
    word(object)=nr::platform::ptr_to_u32(collision_base_table_006ee630);
    return object;
}
#endif

}
#pragma optimize("", on)
