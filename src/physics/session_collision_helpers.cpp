#include "session_collision_helpers.h"
#include "session_collision_primitive_delete.h"
#include "track_coordinates.h"
#include "core/game_server_session_transition.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma optimize("", off)

namespace nr2003::physics {
using U=CollisionWord;
using nr::physics::track_one_006e97d8;
namespace {
template<class T=U> __forceinline volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<U>(p)+offset);
}
}

// Main 00575780, 136 bytes. Keep unrounded x87 intermediates and late public reads.
__declspec(noinline) void* __fastcall initialize_collision_normal_00575780(void* object,void*,U,U,U,U,U,U,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U x=home[0],owner=home[5];
    word(object,0x24)=x;
    word(object,0x14)=x;
    const U y=home[1];
    word(object,4)=owner;
    word(object,0x28)=y;
    word(object,0x18)=y;
    const U z=home[2];
    word(object,8)=0;
    word(object,12)=0;
    word<std::uint8_t>(object,0x40)=0;
    word(object)=reinterpret_cast<U>(collision_normal_table_006f609c);
    word(object,0x2c)=z;
    word(object,0x1c)=z;
    __asm {
        mov eax,object
        mov esi,home
        fld dword ptr [eax+1ch]
        fld dword ptr [eax+18h]
        fld dword ptr [eax+14h]
        fld st(0)
        fmul st,st(1)
        fld st(2)
        fmul st,st(3)
        mov edx,[esi+0ch]
        mov dword ptr [eax+3ch],0
        mov [eax+30h],edx
        mov edx,[esi+18h]
        faddp st(1),st
        fld st(3)
        fmul st,st(4)
        mov [eax+10h],edx
        mov edx,[esi+10h]
        mov [eax+38h],edx
        faddp st(1),st
        fsqrt
        fstp st(3)
        fstp st(0)
        fstp st(0)
        fdivr dword ptr [track_one_006e97d8]
        fstp dword ptr [eax+20h]
        fld dword ptr [esi+0ch]
        fmul dword ptr [esi+0ch]
        fstp dword ptr [eax+34h]
    }
    return object;
}

// Main 00577520, 91 bytes. Read each public word at its native store epoch.
__declspec(noinline) void* __fastcall initialize_collision_bounds_00577520(void* object,void*,U,U,U,U,U,U,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U owner=home[6],x=home[0];
    word(object,4)=owner;
    word(object,8)=0;
    word(object,12)=0;
    auto* values=reinterpret_cast<std::uint8_t*>(object)+0x10;
    word(object,0x28)=x;
    word(object)=reinterpret_cast<U>(collision_bounds_table_006f6100);
    word(object,0x40)=reinterpret_cast<U>(values);
    word(values)=x;
    U value=home[1];word(object,0x2c)=value;word(object,0x14)=value;
    value=home[2];word(object,0x30)=value;word(object,0x18)=value;
    value=home[3];word(object,0x34)=value;word(object,0x1c)=value;
    value=home[4];word(object,0x38)=value;word(object,0x20)=value;
    value=home[5];word(object,0x3c)=value;word(object,0x24)=value;
    return object;
}

// Main 00577580, 45 bytes. EAX retains the captured fifth word.
__declspec(noinline) U __fastcall set_collision_bounds_00577580(void* object,void*,U,U,U,U,U,U) {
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

// Main 00577B80, 168 bytes. Optional vector copies use ordered, fresh word reads.
__declspec(noinline) void* __fastcall initialize_collision_link_00577b80(void* object,void*,void*,void*,const void*,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U right=home[1],left=home[0];
    word(object,8)=right;
    const U tag=home[3]&0xffu;
    word(object,4)=left;
    word(object,0x40)=tag;
    word(object,0x3c)=0;
    word(object)=reinterpret_cast<U>(collision_link_table_006f6118);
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
        copied=reinterpret_cast<U>(object)+0x44;
        word(reinterpret_cast<void*>(copied))=first;
        const U second=word(reinterpret_cast<void*>(vector),4);
        word(reinterpret_cast<void*>(copied),4)=second;
        const U third=word(reinterpret_cast<void*>(vector),8);
        word(reinterpret_cast<void*>(copied),8)=third;
    }
    word(object,0x14)=copied;
    return object;
}

// Main 00577C80, 20 bytes. The descriptor pointer is an existing bank interior.
__declspec(noinline) void* __cdecl take_collision_link_00577c80(U) {
    auto* pool=word<void*>(core::server_model_bank_00c74e20,0x9968);
    const U result=word(pool);
    if (result) {
        const U next=word(reinterpret_cast<void*>(result));
        word(pool)=next;
    }
    return reinterpret_cast<void*>(result);
}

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
    word(object)=reinterpret_cast<U>(collision_base_table_006ee630);
    return object;
}

// Main 005F5FA0, 119 bytes. Each reciprocal rereads its original public float word.
__declspec(noinline) void* __cdecl initialize_model_reciprocals_005f5fa0(void*,U,U,U,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* result;
    __asm {
        mov esi,home
        fld dword ptr [track_one_006e97d8]
        fdiv dword ptr [esi+4]
        mov eax,[esi]
        mov ecx,[esi+4]
        mov edx,[esi+8]
        mov [eax+178h],ecx
        mov ecx,[esi+0ch]
        mov [eax+17ch],edx
        mov edx,[esi+10h]
        mov dword ptr [eax+1a0h],1
        mov [eax+180h],ecx
        mov [eax+184h],edx
        fstp dword ptr [eax+188h]
        fld dword ptr [track_one_006e97d8]
        fdiv dword ptr [esi+8]
        fstp dword ptr [eax+18ch]
        fld dword ptr [track_one_006e97d8]
        fdiv dword ptr [esi+0ch]
        fstp dword ptr [eax+190h]
        fld dword ptr [track_one_006e97d8]
        fdiv dword ptr [esi+10h]
        fstp dword ptr [eax+194h]
        mov result,eax
    }
    return result;
}
}
#pragma optimize("", on)
