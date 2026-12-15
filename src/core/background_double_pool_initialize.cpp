#include "../platform/ptr32.h"
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "background_double_initialize.h"

namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& field(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(nr::platform::ptr_to_u32(p)+offset);
}
}
namespace double_initialize_detail {
void __cdecl initialize_from_home(network::ProtectedPool* pool,volatile U* home,U bytes,U buckets) {
    field(pool)=8;
    field(pool,4)=0;
    const U header=buckets*12u;
    const U remaining=bytes-header;
    field(pool,8)=0;
    if (static_cast<std::int32_t>(remaining)<=0) return;
    const U storage=home[0];
    field(pool,4)=buckets;
    field(pool,8)=storage;
    U cursor=storage+header;
    if (static_cast<std::int32_t>(buckets)>0) {
        U bucket=field(pool,8),count=buckets;
        do {
            field(reinterpret_cast<void*>(bucket))=0xffffffffu;
            field(reinterpret_cast<void*>(bucket),8)=0;
            field(reinterpret_cast<void*>(bucket),4)=0;
            bucket+=12;
        } while (--count);
    }
    const U end=cursor+(remaining>>3u)*8u;
    if (cursor>=end) return;
    const U base=field(pool,8);
    U index=0;
    do {
        const U bucket=base+index*12u;
        const U head=field(reinterpret_cast<void*>(bucket),8);
        field(reinterpret_cast<void*>(cursor))=head;
        field(reinterpret_cast<void*>(bucket),8)=cursor;
        const U count=field(reinterpret_cast<void*>(bucket),4);
        cursor+=8;
        ++index;
        field(reinterpret_cast<void*>(bucket),4)=count+1u;
        if (index==buckets) index=0;
    } while (cursor<end);
}
}
// Keep the native field-write order in the shared helper.
void __fastcall initialize_background_double_pool_0040c1f0(
    network::ProtectedPool* pool,void*,void* home,U bytes,U buckets) {
#ifndef _WIN32
    network::lp64_protected_pool::init(pool, home, static_cast<std::int32_t>(bytes),
                                       static_cast<std::int32_t>(buckets), 8);
#else
    double_initialize_detail::initialize_from_home(
        pool,reinterpret_cast<volatile U*>(&home),bytes,buckets);
#endif
}
}
