#include "../platform/ptr32.h"
#include "session_collision_link_lifetime.h"
#include "session_collision_helpers.h"
#include "session_collision_primitive_delete.h"
#include "core/game_server_session_transition.h"
#include "core/physical_model_contact_pass.h"
#include "core/session_model_geometry.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma optimize("", off)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::physics {
#endif
using U=std::uint32_t;
namespace {
volatile U& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile U*>(reinterpret_cast<std::uintptr_t>(p)+offset);
}
using Delete=void* (__fastcall*)(void*,void*,U);
}

// Main 00577C30 / Server 00577740. The second owner and tag are fresh callback epochs.
__declspec(noinline) void __fastcall
SESSION_MODEL_PROFILE(release_collision_link_00577c30, release_collision_link_00577740)(void* object,void*) {
    void* const self=object;
    void* const left=reinterpret_cast<void*>(word(self,4));
    word(self)=nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(&collision_link_table_006f6118, physics::server_collision_link_table_006f5118));
    if(left) {
        if(word(self,0x40)) {
            const U table=word(left);
            reinterpret_cast<Delete>(word(reinterpret_cast<void*>(table)))(left,nullptr,1);
        }
        word(self,4)=0;
    }
    void* const right=reinterpret_cast<void*>(word(self,8));
    if(right) {
        if(word(self,0x40)) {
            const U table=word(right);
            reinterpret_cast<Delete>(word(reinterpret_cast<void*>(table)))(right,nullptr,1);
        }
        word(self,8)=0;
    }
}

// Main 00577CA0 / Server 005777B0. Capture the pool before the public node word.
__declspec(noinline) void* __cdecl
SESSION_MODEL_PROFILE(return_collision_link_00577ca0, return_collision_link_005777b0)(void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
#if defined(NR2003_SERVER_FOREGROUND)
    void* const pool=reinterpret_cast<void*>(word(server_zero_state_00760000,0x00c7d7f8-0x00760000));
#else
    void* const pool=reinterpret_cast<void*>(word(core::server_model_bank_00c74e20,0x9968));
#endif
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=nr::platform::ptr_to_u32(node);
    return pool;
}

// Main 00579980 / Server 00579490. Reread the original delete word after callbacks.
__declspec(noinline) void* __fastcall
SESSION_MODEL_PROFILE(delete_collision_link_00579980, delete_collision_link_00579490)(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const self=object;
    SESSION_MODEL_PROFILE(release_collision_link_00577c30, release_collision_link_00577740)(self,nullptr);
    if(home[0]&1u)SESSION_MODEL_PROFILE(return_collision_link_00577ca0, return_collision_link_005777b0)(self);
    return self;
}
}

#if !defined(NR2003_SERVER_FOREGROUND)
#pragma runtime_checks("", off)
namespace nr2003::physics {

// Main 00517C4A, 16 bytes. Capture the descriptor before the public node word.
void* __cdecl return_collision_query_record_00517c4a(void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const pool=reinterpret_cast<void*>(word(collision_query_pool_00bb3f58));
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=nr::platform::ptr_to_u32(node);
    return pool;
}

// Main 00517E2A, 16 bytes. Capture the descriptor before the public node word.
void* __cdecl return_collision_query_record_00517e2a(void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const pool=reinterpret_cast<void*>(word(collision_query_pool_00bc4ba8));
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=nr::platform::ptr_to_u32(node);
    return pool;
}

// Main 0051717A, 16 bytes. Capture the descriptor before the public node word.
void* __cdecl return_collision_query_record_0051717a(void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const pool=reinterpret_cast<void*>(word(collision_query_pool_00bad930));
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=nr::platform::ptr_to_u32(node);
    return pool;
}

// Main 0051721A, 16 bytes. Capture the descriptor before the public node word.
void* __cdecl return_collision_query_record_0051721a(void*,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const pool=reinterpret_cast<void*>(word(collision_query_pool_00bba5ac));
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=nr::platform::ptr_to_u32(node);
    return pool;
}

// Main 005173FA, 16 bytes. Capture the descriptor before the public node word.
void* __cdecl return_collision_query_record_005173fa(void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const pool=reinterpret_cast<void*>(word(collision_query_pool_00bc4ba4));
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=nr::platform::ptr_to_u32(node);
    return pool;
}

// Main 005174CA, 16 bytes. Capture the descriptor before the public node word.
void* __cdecl return_collision_query_record_005174ca(void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const pool=reinterpret_cast<void*>(word(collision_query_pool_00ba71c0));
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=nr::platform::ptr_to_u32(node);
    return pool;
}

// Main 0051759A, 16 bytes. Capture the descriptor before the public node word.
void* __cdecl return_collision_query_record_0051759a(void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const pool=reinterpret_cast<void*>(word(collision_query_pool_00bcf6f4));
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=nr::platform::ptr_to_u32(node);
    return pool;
}

// Main 0051766A, 16 bytes. Capture the descriptor before the public node word.
void* __cdecl return_collision_query_record_0051766a(void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const pool=reinterpret_cast<void*>(word(collision_query_pool_00bb3f50));
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=nr::platform::ptr_to_u32(node);
    return pool;
}

// Main 0051767A, 80 bytes. Reload the first chain through its captured anchor after deletion.
void __fastcall release_collision_query_group_0051767a(void* object,void*) {
    void* const self=object;
    void* cursor=reinterpret_cast<void*>(word(self,12));
    word(self)=nr::platform::ptr_to_u32(core::contact_group_table_006f4660);
    while(cursor) {
        void* const anchor=reinterpret_cast<void*>(word(cursor,8));
        const U table=word(cursor);
        reinterpret_cast<Delete>(word(reinterpret_cast<void*>(table)))(cursor,nullptr,1);
        cursor=reinterpret_cast<void*>(word(anchor,8));
    }
    cursor=reinterpret_cast<void*>(word(self,16));
    word(self,12)=0;
    while(cursor) {
        void* const current=cursor;
        cursor=reinterpret_cast<void*>(word(current,24));
        const U table=word(current);
        reinterpret_cast<Delete>(word(reinterpret_cast<void*>(table)))(current,nullptr,1);
    }
    word(self,16)=0;
    word(self)=nr::platform::ptr_to_u32(collision_base_table_006ee630);
}

// Main 00517C5A, 80 bytes. Reload the first chain through its captured anchor after deletion.
void __fastcall release_collision_query_group_00517c5a(void* object,void*) {
    void* const self=object;
    void* cursor=reinterpret_cast<void*>(word(self,12));
    word(self)=nr::platform::ptr_to_u32(core::contact_group_table_006f4678);
    while(cursor) {
        void* const anchor=reinterpret_cast<void*>(word(cursor,8));
        const U table=word(cursor);
        reinterpret_cast<Delete>(word(reinterpret_cast<void*>(table)))(cursor,nullptr,1);
        cursor=reinterpret_cast<void*>(word(anchor,8));
    }
    cursor=reinterpret_cast<void*>(word(self,16));
    word(self,12)=0;
    while(cursor) {
        void* const current=cursor;
        cursor=reinterpret_cast<void*>(word(current,24));
        const U table=word(current);
        reinterpret_cast<Delete>(word(reinterpret_cast<void*>(table)))(current,nullptr,1);
    }
    word(self,16)=0;
    word(self)=nr::platform::ptr_to_u32(collision_base_table_006ee630);
}

// Main 00519620, 30 bytes. Read the delete byte after both child chains.
void* __fastcall delete_collision_query_group_00519620(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    void* const self=object;
    release_collision_query_group_0051767a(self,nullptr);
    if(*home&1u)return_collision_query_record_00517c4a(self);
    return self;
}

// Main 00519640, 30 bytes. Read the delete byte after both child chains.
void* __fastcall delete_collision_query_group_00519640(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    void* const self=object;
    release_collision_query_group_00517c5a(self,nullptr);
    if(*home&1u)return_collision_query_record_00517e2a(self);
    return self;
}

// Main 00519700, 32 bytes. Capture the delete byte before table publication.
void* __fastcall delete_collision_query_part_00519700(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    const std::uint8_t flags=*home;
    void* const self=object;
    word(self)=nr::platform::ptr_to_u32(collision_part_base_table_006ee620);
    if(flags&1u)return_collision_query_record_0051717a(self);
    return self;
}

// Main 00519720, 34 bytes. Capture the delete byte before table publication.
void* __fastcall delete_collision_query_part_00519720(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    const std::uint8_t flags=*home;
    void* const self=object;
    word(self)=nr::platform::ptr_to_u32(collision_part_base_table_006ee620);
    if(flags&1u)return_collision_query_record_0051721a(self,0x4c);
    return self;
}

// Main 00519760, 32 bytes. Capture the delete byte before table publication.
void* __fastcall delete_collision_query_part_00519760(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    const std::uint8_t flags=*home;
    void* const self=object;
    word(self)=nr::platform::ptr_to_u32(collision_part_base_table_006ee620);
    if(flags&1u)return_collision_query_record_005173fa(self);
    return self;
}

// Main 00519780, 32 bytes. Capture the delete byte before table publication.
void* __fastcall delete_collision_query_part_00519780(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    const std::uint8_t flags=*home;
    void* const self=object;
    word(self)=nr::platform::ptr_to_u32(collision_part_base_table_006ee620);
    if(flags&1u)return_collision_query_record_005174ca(self);
    return self;
}

// Main 005197A0, 32 bytes. Capture the delete byte before table publication.
void* __fastcall delete_collision_query_part_005197a0(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    const std::uint8_t flags=*home;
    void* const self=object;
    word(self)=nr::platform::ptr_to_u32(collision_part_base_table_006ee620);
    if(flags&1u)return_collision_query_record_0051759a(self);
    return self;
}

// Main 005197D0, 32 bytes. Capture the delete byte before table publication.
void* __fastcall delete_collision_query_part_005197d0(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    const std::uint8_t flags=*home;
    void* const self=object;
    word(self)=nr::platform::ptr_to_u32(collision_part_base_table_006ee620);
    if(flags&1u)return_collision_query_record_0051766a(self);
    return self;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#endif
