#include "context_protected.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered initializer requires MSVC x86.
#endif

namespace nr2003::network {

// Main 004F6A80, 168 bytes. Read the backing home after the initial pool stores.
__declspec(noinline) std::uint32_t __fastcall initialize_protected_pool_004f6a80(
    ProtectedPool* pool,void*,void*,std::int32_t,std::int32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<const volatile U*>(_AddressOfReturnAddress())+1;
    const U bytes=home[1];
    const U buckets=home[2];
    const U header_bytes=buckets*12u;
    const U remaining=bytes-header_bytes;
    auto* state=static_cast<volatile ProtectedPool*>(pool);
    state->cell_width=4;
    state->bucket_count=0;
    state->buckets=nullptr;
    if(static_cast<std::int32_t>(remaining)<=0)return remaining;
    const U backing=home[0];
    state->buckets=reinterpret_cast<ProtectedPoolBucket*>(backing);
    U cursor=backing+header_bytes;
    state->bucket_count=static_cast<std::int32_t>(buckets);
    U index=0;
    if(static_cast<std::int32_t>(buckets)>0) {
        U offset=0;
        std::int32_t count;
        do {
            U base=reinterpret_cast<U>(state->buckets);
            ++index;
            *reinterpret_cast<volatile U*>(base+offset)=0xffffffffu;
            base=reinterpret_cast<U>(state->buckets);
            *reinterpret_cast<volatile U*>(base+offset+8u)=0;
            base=reinterpret_cast<U>(state->buckets);
            *reinterpret_cast<volatile U*>(base+offset+4u)=0;
            count=state->bucket_count;
            offset+=12u;
        } while(static_cast<std::int32_t>(index)<count);
    }
    const std::int32_t width=state->cell_width;
    const U quotient=static_cast<U>(static_cast<std::int32_t>(remaining)/width);
    const U end=cursor+quotient*static_cast<U>(width);
    index=0;
    while(cursor<end) {
        U base=reinterpret_cast<U>(state->buckets);
        const U offset=index*12u;
        const U next=*reinterpret_cast<const volatile U*>(base+offset+8u);
        *reinterpret_cast<volatile U*>(cursor)=next;
        base=reinterpret_cast<U>(state->buckets);
        *reinterpret_cast<volatile U*>(base+offset+8u)=cursor;
        base=reinterpret_cast<U>(state->buckets);
        const U count=*reinterpret_cast<const volatile U*>(base+offset+4u)+1u;
        *reinterpret_cast<volatile U*>(base+offset+4u)=count;
        const U step=static_cast<U>(state->cell_width);
        cursor+=step;
        const U limit=static_cast<U>(state->bucket_count);
        ++index;
        if(index==limit)index=0;
    }
    return end;
}

}
