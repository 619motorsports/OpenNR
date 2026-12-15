#include "../platform/ptr32.h"
#include "context_protected.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered allocator requires MSVC x86 intrinsics.
#endif

namespace nr2003::network {

// Main 004F6900, 156 bytes. Reload the bucket base at each native access epoch.
__declspec(noinline) std::uint32_t* __fastcall allocate_protected_cell_004f6900(ProtectedPool* pool) {
#ifndef _WIN32
    return lp64_protected_pool::alloc(pool);
#else
    using U=std::uint32_t;
    auto* state=static_cast<volatile ProtectedPool*>(pool);
    U index=0,offset=0;
    std::int32_t count=state->bucket_count;
    if(count<=0)return nullptr;
    do {
        const U lock=nr::platform::ptr_to_u32(state->buckets)+offset;
        if(_InterlockedIncrement(reinterpret_cast<volatile long*>(lock))==0) {
            const U tested_base=nr::platform::ptr_to_u32(state->buckets);
            if(*reinterpret_cast<const volatile U*>(tested_base+offset+8u)) {
                const U base=nr::platform::ptr_to_u32(state->buckets);
                offset=index*12u;
                const U result=*reinterpret_cast<const volatile U*>(base+offset+8u);
                const U current=*reinterpret_cast<const volatile U*>(base+offset+8u);
                const U next=*reinterpret_cast<const volatile U*>(current);
                *reinterpret_cast<volatile U*>(base+offset+8u)=next;
                const U count_base=nr::platform::ptr_to_u32(state->buckets);
                const U remaining=*reinterpret_cast<const volatile U*>(count_base+offset+4u)-1u;
                *reinterpret_cast<volatile U*>(count_base+offset+4u)=remaining;
                const U release=nr::platform::ptr_to_u32(state->buckets)+offset;
                _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
                return reinterpret_cast<U*>(result);
            }
        }
        const U release=nr::platform::ptr_to_u32(state->buckets)+offset;
        _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
        count=state->bucket_count;
        ++index;offset+=12u;
    } while(static_cast<std::int32_t>(index)<count);
    return nullptr;
#endif
}

}
