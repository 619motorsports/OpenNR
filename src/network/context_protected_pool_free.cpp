#include "../platform/ptr32.h"
#include "context_protected.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered provider requires MSVC x86 intrinsics.
#endif

namespace nr2003::network {

// Main 004F69A0, 224 bytes. The public cell home is read late and reused for release.
__declspec(noinline) std::uint32_t __fastcall free_protected_cell_004f69a0(
    ProtectedPool* pool,void*,std::uint32_t* cell_arg) {
#ifndef _WIN32
    lp64_protected_pool::free_cell(pool, cell_arg);
    return 0;
#else
    (void)cell_arg;
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    auto* state=static_cast<volatile ProtectedPool*>(pool);
    U index=0,selected=0,offset=0;
    std::int32_t best=0x600;
    std::int32_t count=state->bucket_count;
    if(count>0) {
        do {
            const U lock=nr::platform::ptr_to_u32(state->buckets)+offset;
            if(_InterlockedIncrement(reinterpret_cast<volatile long*>(lock))==0) {
                const U base=nr::platform::ptr_to_u32(state->buckets);
                auto* score=reinterpret_cast<const volatile std::int32_t*>(base+offset+4u);
                if(*score<best) {
                    best=*score;
                    selected=index;
                }
            }
            const U release=nr::platform::ptr_to_u32(state->buckets)+offset;
            _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
            count=state->bucket_count;
            ++index;offset+=12u;
        } while(static_cast<std::int32_t>(index)<count);
    }
    for(;;) {
        const U base=nr::platform::ptr_to_u32(state->buckets);
        offset=selected*12u;
        if(_InterlockedIncrement(reinterpret_cast<volatile long*>(base+offset))==0)break;
        const U release=nr::platform::ptr_to_u32(state->buckets)+offset;
        _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
        selected=static_cast<U>(static_cast<std::int32_t>(selected+1u)%state->bucket_count);
    }
    offset=selected*12u;
    const U base=nr::platform::ptr_to_u32(state->buckets);
    const U head=*reinterpret_cast<const volatile U*>(base+offset+8u);
    const U cell=home[0];
    *reinterpret_cast<volatile U*>(cell)=head;
    const U insert_base=nr::platform::ptr_to_u32(state->buckets);
    *reinterpret_cast<volatile U*>(insert_base+offset+8u)=cell;
    const U count_base=nr::platform::ptr_to_u32(state->buckets);
    const U next_count=*reinterpret_cast<const volatile U*>(count_base+offset+4u)+1u;
    *reinterpret_cast<volatile U*>(count_base+offset+4u)=next_count;
    const U release=nr::platform::ptr_to_u32(state->buckets)+offset;
    home[0]=release;
    const U result=home[0];
    _InterlockedDecrement(reinterpret_cast<volatile long*>(result));
    return result;
#endif
}

}
