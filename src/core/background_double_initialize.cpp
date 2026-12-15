#include "../platform/ptr32.h"
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "background_double_initialize.h"
#include "game_main.h"
#include <intrin.h>

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& field(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(nr::platform::ptr_to_u32(p)+offset);
}
bool acquire(U address) {
    return _InterlockedIncrement(reinterpret_cast<volatile long*>(address)) == 0;
}
void release(U address) {
    _InterlockedDecrement(reinterpret_cast<volatile long*>(address));
}
U allocate_cell() {
    auto* pool=&network::protected_double_pool_00f6f108;
    if (field<std::int32_t>(pool,4)<=0) return 0;
    U index=0,offset=0;
    do {
        const bool held=acquire(field(pool,8)+offset);
        U base=field(pool,8);
        if (held && field(reinterpret_cast<void*>(base),offset+8)) {
            offset=index*12u;
            const U result=field(reinterpret_cast<void*>(base),offset+8);
            const U node=field(reinterpret_cast<void*>(base),offset+8);
            const U next=field(reinterpret_cast<void*>(node));
            field(reinterpret_cast<void*>(base),offset+8)=next;
            base=field(pool,8);
            const U count=field(reinterpret_cast<void*>(base),offset+4);
            field(reinterpret_cast<void*>(base),offset+4)=count-1u;
            release(field(pool,8)+offset);
            return result;
        }
        release(base+offset);
        const auto count=field<std::int32_t>(pool,4);
        ++index;
        offset+=12;
        if (static_cast<std::int32_t>(index)>=count) break;
    } while (true);
    return 0;
}
U read_cycles(volatile U* frame) {
    const auto cycles=rdtsc_005cfcfc();
    frame[-3]=static_cast<U>(cycles);
    frame[-2]=static_cast<U>(cycles>>32u);
    return frame[-3];
}
void* __cdecl construct_double_body(void* record,volatile U* frame) {
    if (!*static_cast<volatile std::uint8_t*>(&network::protected_double_ready_00f7212b)) {
        frame[-1]=5;
        frame[-2]=0x1800;
        frame[-3]=nr::platform::ptr_to_u32(network::protected_double_storage_00f6f118);
        const U bytes=frame[-2];
        const U buckets=frame[-1];
        double_initialize_detail::initialize_from_home(&network::protected_double_pool_00f6f108,frame-3,bytes,buckets);
        *static_cast<volatile std::uint8_t*>(&network::protected_double_ready_00f7212b)=1;
        for (U i=0;i<2;++i) field(network::protected_double_mask_00f72120,i*4u)=read_cycles(frame);
    }
    field(record,8)=allocate_cell();
    field(record)=allocate_cell();
    const U check=allocate_cell();
    const U key=field(record,8);
    field(record,4)=check;
    U destination=key;
    for (U i=0;i<2;++i,destination+=4) field(reinterpret_cast<void*>(destination))=read_cycles(frame);
    const U key_now=field(record,8);
    const U encoded=field(record);
    field(reinterpret_cast<void*>(encoded))=field(reinterpret_cast<void*>(key_now));
    field(reinterpret_cast<void*>(encoded),4)=field(reinterpret_cast<void*>(key_now),4);
    const U input=field(record);
    const U output=field(record,4);
    for (U i=0;i<2;++i) {
        const U value=field(reinterpret_cast<void*>(input),i*4u);
        const U mask=field(network::protected_double_mask_00f72120,i*4u);
        field(reinterpret_cast<void*>(output),i*4u)=value^mask;
    }
    return static_cast<std::uint8_t*>(record)+12;
}
}
// Main 004F6560, 616 bytes. B=S-24 keeps the native init packet above helpers.
void* __fastcall construct_protected_double_record_004f6560(void* record) {
#ifndef _WIN32
    auto* pool = &network::protected_double_pool_00f6f108;
    if (!*static_cast<volatile std::uint8_t*>(&network::protected_double_ready_00f7212b)) {
        network::lp64_protected_pool::init(pool, network::protected_double_storage_00f6f118, 0x1800, 5, 8);
        *static_cast<volatile std::uint8_t*>(&network::protected_double_ready_00f7212b) = 1;
        auto* mask = reinterpret_cast<volatile U*>(network::protected_double_mask_00f72120);
        mask[0] = static_cast<U>(rdtsc_005cfcfc());
        mask[1] = static_cast<U>(rdtsc_005cfcfc());
    }
    auto* key = network::lp64_protected_pool::alloc(pool);
    auto* encoded = network::lp64_protected_pool::alloc(pool);
    auto* check = network::lp64_protected_pool::alloc(pool);
    auto* rec = reinterpret_cast<volatile U*>(record);
    rec[2] = nr::platform::ptr_to_u32(key);
    rec[0] = nr::platform::ptr_to_u32(encoded);
    rec[1] = nr::platform::ptr_to_u32(check);
    key[0] = static_cast<U>(rdtsc_005cfcfc());
    key[1] = static_cast<U>(rdtsc_005cfcfc());
    encoded[0] = key[0];
    encoded[1] = key[1];
    auto* mask = reinterpret_cast<const volatile U*>(network::protected_double_mask_00f72120);
    check[0] = encoded[0] ^ mask[0];
    check[1] = encoded[1] ^ mask[1];
    network::initialize_protected_lock_005f5870(static_cast<std::uint8_t*>(record) + 12, 0x20u);
    return record;
#else
    volatile U scratch[4] = {};
    void* lock_ptr = construct_double_body(record, scratch + 3);
    network::initialize_protected_lock_005f5870(lock_ptr, 0x20u);
    return record;
#endif
}
}
