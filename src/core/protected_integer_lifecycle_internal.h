#pragma once
#include "protected_integer_lifecycle.h"

namespace nr2003::core::integer_lifecycle_detail {
using U=std::uint32_t;
template<class T=U> volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<U>(p)+offset);
}
inline bool acquire(void* address,volatile U* home) {
    if (home) {*home=reinterpret_cast<U>(address);address=reinterpret_cast<void*>(*home);}
    unsigned char zero;
    __asm {
        mov eax,address
        _emit 0f0h
        inc dword ptr [eax]
        setz zero
    }
    return zero!=0;
}
inline void release(void* address,volatile U* home) {
    if (home) {*home=reinterpret_cast<U>(address);address=reinterpret_cast<void*>(*home);}
    __asm {
        mov eax,address
        _emit 0f0h
        dec dword ptr [eax]
    }
}
// The native inline copies keep the post-increment base through the empty-bucket path.
inline U* allocate_cell(IntegerPool* pool,std::int32_t count,volatile U* home=nullptr) {
    U index=0,offset=0;
    while (static_cast<std::int32_t>(index)<count) {
        const bool locked=acquire(reinterpret_cast<void*>(word<U>(pool,8)+offset),home);
        auto* base=reinterpret_cast<void*>(word<U>(pool,8));
        if (locked&&word<U>(base,offset+8)!=0) {
            offset=index*12;
            auto* result=reinterpret_cast<U*>(word<U>(base,offset+8));
            auto* current=reinterpret_cast<void*>(word<U>(base,offset+8));
            const U next=word(current);
            word(base,offset+8)=next;
            base=reinterpret_cast<void*>(word<U>(pool,8));
            const U remaining=word<U>(base,offset+4)-1;
            word(base,offset+4)=remaining;
            release(reinterpret_cast<void*>(word<U>(pool,8)+offset),home);
            return result;
        }
        release(reinterpret_cast<void*>(reinterpret_cast<U>(base)+offset),home);
        count=word<std::int32_t>(pool,4);++index;offset+=12;
    }
    return nullptr;
}
inline void free_cell(IntegerPool* pool,U* cell,std::int32_t minimum,
                     std::int32_t count,volatile U* home=nullptr) {
    U index=0,offset=0,chosen=0;
    while (static_cast<std::int32_t>(index)<count) {
        const bool locked=acquire(reinterpret_cast<void*>(word<U>(pool,8)+offset),home);
        auto* base=reinterpret_cast<void*>(word<U>(pool,8));
        if (locked&&word<std::int32_t>(base,offset+4)<minimum) {
            minimum=word<std::int32_t>(base,offset+4);chosen=index;
        }
        release(reinterpret_cast<void*>(reinterpret_cast<U>(base)+offset),home);
        count=word<std::int32_t>(pool,4);++index;offset+=12;
    }
    for (;;) {
        offset=chosen*12;
        if (acquire(reinterpret_cast<void*>(word<U>(pool,8)+offset),home)) break;
        release(reinterpret_cast<void*>(word<U>(pool,8)+offset),home);
        chosen=static_cast<std::int32_t>(chosen+1)%word<std::int32_t>(pool,4);
    }
    offset=chosen*12;
    auto* base=reinterpret_cast<void*>(word<U>(pool,8));
    const U next=word<U>(base,offset+8);
    word(cell)=next;
    word(reinterpret_cast<void*>(word<U>(pool,8)),offset+8)=reinterpret_cast<U>(cell);
    base=reinterpret_cast<void*>(word<U>(pool,8));
    const U increased=word<U>(base,offset+4)+1;
    word(base,offset+4)=increased;
    release(reinterpret_cast<void*>(word<U>(pool,8)+offset),home);
}
inline void initialize_inline_pool() {
    auto* pool=&integer_pool_00f6eaf0;
    word(pool)=4;
    word(pool,8)=reinterpret_cast<U>(integer_pool_storage_00f6eb08);
    word(pool,4)=5;
    U cursor=reinterpret_cast<U>(integer_pool_storage_00f6eb08)+0x3c;
    U index=0,offset=0;
    do {
        ++index;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset)=0xffffffff;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+8)=0;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+4)=0;
        const auto count=word<std::int32_t>(pool,4);
        offset+=12;
        if (static_cast<std::int32_t>(index)>=count) break;
    } while (true);
    const auto width=word<std::int32_t>(pool);
    const U end=cursor+static_cast<U>(0x5c4/width)*static_cast<U>(width);
    index=0;
    while (cursor<end) {
        offset=index*12;
        const U next=word<U>(reinterpret_cast<void*>(word<U>(pool,8)),offset+8);
        word(reinterpret_cast<void*>(cursor))=next;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+8)=cursor;
        auto* count=reinterpret_cast<void*>(word<U>(pool,8)+offset+4);
        word(count)=word(count)+1;
        const U advance=word<U>(pool);
        const U buckets=word<U>(pool,4);
        cursor+=advance;
        if (++index==buckets) index=0;
    }
}
}
