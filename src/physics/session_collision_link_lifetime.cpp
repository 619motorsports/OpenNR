#include "session_collision_link_lifetime.h"
#include "session_collision_helpers.h"
#include "session_collision_primitive_delete.h"
#include "core/game_server_session_transition.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma optimize("", off)

namespace nr2003::physics {
using U=std::uint32_t;
namespace {
volatile U& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile U*>(reinterpret_cast<U>(p)+offset);
}
using Delete=void* (__fastcall*)(void*,void*,U);
}

// Main 00577C30, 73 bytes. The second owner and tag are fresh callback epochs.
__declspec(noinline) void __fastcall release_collision_link_00577c30(void* object,void*) {
    void* const self=object;
    void* const left=reinterpret_cast<void*>(word(self,4));
    word(self)=reinterpret_cast<U>(collision_link_table_006f6118);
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

// Main 00577CA0, sixteen bytes. Capture the pool before the public node word.
__declspec(noinline) void* __cdecl return_collision_link_00577ca0(void*) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const pool=reinterpret_cast<void*>(word(core::server_model_bank_00c74e20,0x9968));
    void* const node=reinterpret_cast<void*>(home[0]);
    const U head=word(pool);
    word(node)=head;
    word(pool)=reinterpret_cast<U>(node);
    return pool;
}

// Main 00579980, thirty bytes. Reread the original delete word after callbacks.
__declspec(noinline) void* __fastcall delete_collision_link_00579980(void* object,void*,U) {
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    void* const self=object;
    release_collision_link_00577c30(self,nullptr);
    if(home[0]&1u)return_collision_link_00577ca0(self);
    return self;
}
}

#pragma optimize("", on)
