#include "protected_integer_pool.h"
#include "protected_integer_lifecycle_internal.h"
#include "game_main.h"
#include <intrin.h>

#pragma optimize("", off)
namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<U>(p)+offset);
}
using integer_lifecycle_detail::acquire;
using integer_lifecycle_detail::release;
}

// Main 005A5BF0, 62 bytes. Capture both public words before the clock calls.
__declspec(noinline) void __stdcall refill_integer_key_005a5bf0(void*,U) {
    auto* homes=static_cast<volatile U*>(_AddressOfReturnAddress())+1;
    U remaining=homes[1];
    auto* destination=reinterpret_cast<void*>(homes[0]);
    if (static_cast<std::int32_t>(remaining)>=4) {
        U count=remaining>>2;
        remaining-=count*4;
        do {
            word(destination)=static_cast<U>(rdtsc_005cfcfc());
            destination=reinterpret_cast<void*>(reinterpret_cast<U>(destination)+4);
        } while (--count);
    }
    while (remaining) {
        word<std::uint8_t>(destination)=static_cast<std::uint8_t>(rdtsc_005cfcfc());
        destination=reinterpret_cast<void*>(reinterpret_cast<U>(destination)+1);
        --remaining;
    }
}

// Main 005A5C30, 156 bytes.
std::uint32_t* __fastcall allocate_integer_cell_005a5c30(IntegerPool* pool) {
    U index=0,offset=0;
    auto bucket_count=word<std::int32_t>(pool,4);
    while (static_cast<std::int32_t>(index)<bucket_count) {
        auto* bucket=reinterpret_cast<void*>(word<U>(pool,8)+offset);
        if (acquire(bucket,nullptr)) {
            auto head=word<U>(reinterpret_cast<void*>(word<U>(pool,8)),offset+8);
            if (head) {
                offset=index*12;
                auto* base=reinterpret_cast<void*>(word<U>(pool,8));
                auto* result=reinterpret_cast<U*>(word<U>(base,offset+8));
                auto* current=reinterpret_cast<void*>(word<U>(base,offset+8));
                const U next=word(current);
                word(base,offset+8)=next;
                base=reinterpret_cast<void*>(word<U>(pool,8));
                word(base,offset+4)=word<U>(base,offset+4)-1;
                release(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr);
                return result;
            }
        }
        release(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr);
        bucket_count=word<std::int32_t>(pool,4);
        ++index;offset+=12;
    }
    return nullptr;
}

// Main 005A5CD0, 224 bytes. The native tail overwrites its public pointer word.
__declspec(noinline) U* __fastcall free_integer_cell_005a5cd0(IntegerPool* pool,void*,U*) {
    auto* home=static_cast<volatile U*>(_AddressOfReturnAddress())+1;
    U chosen=0,index=0,offset=0;
    std::int32_t minimum=0x180;
    auto bucket_count=word<std::int32_t>(pool,4);
    while (static_cast<std::int32_t>(index)<bucket_count) {
        const bool acquired=acquire(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr);
        if (acquired) {
            auto* count=reinterpret_cast<void*>(word<U>(pool,8)+offset+4);
            if (word<std::int32_t>(count)<minimum) {
                minimum=word<std::int32_t>(count);chosen=index;
            }
        }
        release(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr);
        bucket_count=word<std::int32_t>(pool,4);
        ++index;offset+=12;
    }
    for (;;) {
        offset=chosen*12;
        if (acquire(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr)) break;
        release(reinterpret_cast<void*>(word<U>(pool,8)+offset),nullptr);
        chosen=static_cast<std::int32_t>(chosen+1)%word<std::int32_t>(pool,4);
    }
    offset=chosen*12;
    auto* base=reinterpret_cast<void*>(word<U>(pool,8));
    const U head=word<U>(base,offset+8);
    const U cell=*home;
    word(reinterpret_cast<void*>(cell))=head;
    base=reinterpret_cast<void*>(word<U>(pool,8));
    word(base,offset+8)=cell;
    base=reinterpret_cast<void*>(word<U>(pool,8));
    word(base,offset+4)=word<U>(base,offset+4)+1;
    const U bucket=word<U>(pool,8)+offset;
    *home=bucket;
    const U released=*home;
    release(reinterpret_cast<void*>(released),nullptr);
    return reinterpret_cast<U*>(released);
}

// Main 005A5DB0, 168 bytes. Read the storage word after the initial receiver writes.
__declspec(noinline) U __fastcall initialize_integer_pool_005a5db0(IntegerPool* pool,void*,void*,std::int32_t,std::int32_t) {
    auto* homes=static_cast<volatile U*>(_AddressOfReturnAddress())+1;
    U available=homes[1];const U buckets=homes[2];const U header=buckets*12;
    available-=header;
    word(pool)=4;word(pool,4)=0;word(pool,8)=0;
    if (static_cast<std::int32_t>(available)<=0) return available;
    U cursor=homes[0];word(pool,8)=cursor;cursor+=header;word(pool,4)=buckets;
    U index=0,offset=0;
    if (static_cast<std::int32_t>(buckets)>0) do {
        ++index;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset)=0xffffffff;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+8)=0;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+4)=0;
        offset+=12;
    } while (static_cast<std::int32_t>(index)<word<std::int32_t>(pool,4));
    const auto width=word<std::int32_t>(pool);
    const U end=cursor+static_cast<U>(static_cast<std::int32_t>(available)/width)*static_cast<U>(width);
    index=0;
    while (cursor<end) {
        offset=index*12;
        const U head=word<U>(reinterpret_cast<void*>(word<U>(pool,8)),offset+8);
        word(reinterpret_cast<void*>(cursor))=head;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+8)=cursor;
        auto* count=reinterpret_cast<void*>(word<U>(pool,8)+offset+4);
        word(count)=word(count)+1;
        cursor+=word<U>(pool);
        const U count_buckets=word<U>(pool,4);
        if (++index==count_buckets) index=0;
    }
    return end;
}
}
