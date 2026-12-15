#include "../platform/ptr32.h"
#include "protected_integer_pool.h"
#include "protected_integer_lifecycle_internal.h"
#include "game_main.h"
#include <intrin.h>
#include "protected_integer_lifecycle.h"
#include "network/context_protocol.h"

// === src/core/protected_integer_pool.cpp ===
#pragma optimize("", off)
namespace nr2003::core {
namespace {
using U=std::uint32_t;
using integer_lifecycle_detail::word;
using integer_lifecycle_detail::acquire;
using integer_lifecycle_detail::release;
}

// Main 005A5BF0, 62 bytes. Capture both public words before the clock calls.
__declspec(noinline) void __stdcall refill_integer_key_005a5bf0(void* destination,U remaining) {
    auto* out = static_cast<std::uint8_t*>(destination);
    if (static_cast<std::int32_t>(remaining)>=4) {
        U count=remaining>>2;
        remaining-=count*4;
        do {
            word(out)=static_cast<U>(rdtsc_005cfcfc());
            out+=4;
        } while (--count);
    }
    while (remaining) {
        word<std::uint8_t>(out)=static_cast<std::uint8_t>(rdtsc_005cfcfc());
        out+=1;
        --remaining;
    }
}

// Main 005A5C30, 156 bytes.
std::uint32_t* __fastcall allocate_integer_cell_005a5c30(IntegerPool* pool) {
#ifndef _WIN32
    return network::lp64_protected_pool::alloc(pool);
#else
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
#endif
}

// Main 005A5CD0, 224 bytes. The native tail overwrites its public pointer word.
__declspec(noinline) U* __fastcall free_integer_cell_005a5cd0(IntegerPool* pool,void*,U* cell_ptr) {
#ifndef _WIN32
    network::lp64_protected_pool::free_cell(pool, cell_ptr);
    return nullptr;
#else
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
    const U cell=nr::platform::ptr_to_u32(cell_ptr);
    word(reinterpret_cast<void*>(cell))=head;
    base=reinterpret_cast<void*>(word<U>(pool,8));
    word(base,offset+8)=cell;
    base=reinterpret_cast<void*>(word<U>(pool,8));
    word(base,offset+4)=word<U>(base,offset+4)+1;
    const U bucket=word<U>(pool,8)+offset;
    release(reinterpret_cast<void*>(bucket),nullptr);
    return reinterpret_cast<U*>(bucket);
#endif
}

// Main 005A5DB0, 168 bytes. Read the storage word after the initial receiver writes.
__declspec(noinline) U __fastcall initialize_integer_pool_005a5db0(IntegerPool* pool,void*,void* storage,std::int32_t size,std::int32_t bucket_count) {
#ifndef _WIN32
    return network::lp64_protected_pool::init(pool, storage, size, bucket_count, 4);
#else
    U available=static_cast<U>(size);const U buckets=static_cast<U>(bucket_count);const U header=buckets*12;
    available-=header;
    word(pool)=4;word(pool,4)=0;word(pool,8)=0;
    if (static_cast<std::int32_t>(available)<=0) return available;
    U cursor=nr::platform::ptr_to_u32(storage);word(pool,8)=cursor;cursor+=header;word(pool,4)=buckets;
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
#endif
}
}
#pragma optimize("", on)

// === src/core/protected_integer_lifecycle.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "protected_integer_lifecycle_internal.h"
#include "game_main.h"
#include "network/context_protocol.h"
#include <intrin.h>

namespace nr2003::core {
using namespace integer_lifecycle_detail;

// Main 005A5110, 564 bytes. Keep the observed second lock-call word.
void* __fastcall initialize_integer_record_005a5110(void* object) {
    if (!*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129)) {
        initialize_integer_pool_005a5db0(&integer_pool_00f6eaf0,nullptr,integer_pool_storage_00f6eb08,0x600,5);
        integer_pool_ready_00f72129=1;
        integer_mask_00f7211c=static_cast<U>(rdtsc_005cfcfc());
    }
    auto* pool=&integer_pool_00f6eaf0;
    auto count=word<std::int32_t>(pool,4);
    store_cell(object,8,allocate_cell(pool,count));
    count=word<std::int32_t>(pool,4);
    store_cell(object,0,allocate_cell(pool,count));
    count=word<std::int32_t>(pool,4);
    auto* check=allocate_cell(pool,count);
    auto* key=load_cell(object,8);
    store_cell(object,4,check);
    word(key)=static_cast<U>(rdtsc_005cfcfc());
    key=load_cell(object,8);
    auto* encoded=load_cell(object,0);
    word(encoded)=word<U>(key);
    encoded=load_cell(object,0);
    const U mask=*static_cast<volatile U*>(&integer_mask_00f7211c);
    check=load_cell(object,4);
    const U value=word<U>(encoded);
    auto* lock_address=reinterpret_cast<std::uint8_t*>(object)+0xc;
    const U secondary=value^mask;
    word(check)=secondary;
    network::initialize_protected_lock_005f5870(lock_address,0x20u);
    return object;
}

// Main 005A5350, 717 bytes. Each returned cell can change the next receiver field.
void __fastcall destroy_integer_record_005a5350(void* object) {
    auto* pool=&integer_pool_00f6eaf0;
    auto count=word<std::int32_t>(pool,4);
    auto* cell=load_cell(object,8);
    free_cell(pool,cell,0x180,count);
    count=word<std::int32_t>(pool,4);
    cell=load_cell(object,0);
    free_cell(pool,cell,0x180,count);
    count=word<std::int32_t>(pool,4);
    cell=load_cell(object,4);
    free_cell(pool,cell,0x180,count);
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0xc);
}

// Main 005A5880, 226 bytes. Publish readiness before the clock query.
void __cdecl initialize_integer_storage_005a5880() {
    if (*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129)) return;
    initialize_inline_pool();
    integer_pool_ready_00f72129=1;
    integer_mask_00f7211c=static_cast<U>(rdtsc_005cfcfc());
}

// Main 005A5970, 634 bytes. All atomic addresses reuse the actual public argument word.
__declspec(noinline) void* __fastcall relocate_integer_cell_005a5970(void*,void*,void* old_arg) {
#ifndef _WIN32
    if (!*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129)) {
        initialize_inline_pool();
        integer_pool_ready_00f72129=1;
        refill_integer_key_005a5bf0(&integer_mask_00f7211c,4);
    }
    auto* cell=static_cast<U*>(old_arg);
    const U value=word<U>(cell);
    auto* pool=&integer_pool_00f6eaf0;
    auto* replacement=network::lp64_protected_pool::alloc(pool);
    network::lp64_protected_pool::free_cell(pool,cell);
    word(replacement)=value;
    return replacement;
#else
    (void)old_arg;
    auto* home=static_cast<volatile U*>(_AddressOfReturnAddress())+1;
    if (!*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129)) {
        initialize_inline_pool();
        integer_pool_ready_00f72129=1;
        refill_integer_key_005a5bf0(&integer_mask_00f7211c,4);
    }
    auto* cell=reinterpret_cast<U*>(*home);
    const U value=word<U>(cell);
    auto* pool=&integer_pool_00f6eaf0;
    auto count=word<std::int32_t>(pool,4);
    auto* replacement=allocate_cell(pool,count,home);
    count=word<std::int32_t>(pool,4);
    free_cell(pool,cell,0x180,count,home);
    word(replacement)=value;
    return replacement;
#endif
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/protected_integer_get.cpp ===
namespace nr2003::core {
// Main 005A57F0, 38 bytes. Capture the complete decoded word before unlocking.
__declspec(noinline) std::uint32_t __fastcall load_integer_record_005a57f0(void* record) {
    auto* lock_address=static_cast<std::uint8_t*>(record)+12;
    network::lock_protected_005f5890(lock_address);
    auto* key=integer_lifecycle_detail::load_cell(record,8);
    auto* encoded=integer_lifecycle_detail::load_cell(record,0);
    const auto encoded_word=*reinterpret_cast<const volatile std::uint32_t*>(encoded);
    const auto key_word=*reinterpret_cast<const volatile std::uint32_t*>(key);
    const auto decoded=encoded_word^key_word;
    network::unlock_protected_005f58a0(lock_address);
    return decoded;
}
}

// === src/core/protected_integer_fields_release.cpp ===
#pragma optimize("", off)
#include "protected_integer_lifecycle_internal.h"

namespace nr2003::core {
using namespace integer_lifecycle_detail;

// Main 005A4EB0, 595 bytes. Release fields in native order before destroying each lock.
void __fastcall destroy_session_protected_fields_005a4eb0(void* object) {
    auto* floats=&network::protected_pool_00f6eafc;
    auto* integers=&integer_pool_00f6eaf0;
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,0xe4));
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,0xdc));
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,0xe0));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0xe8);
    free_integer_cell_005a5cd0(integers,nullptr,load_cell(object,0xb8));
    free_integer_cell_005a5cd0(integers,nullptr,load_cell(object,0xb0));
    free_integer_cell_005a5cd0(integers,nullptr,load_cell(object,0xb4));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0xbc);
    free_integer_cell_005a5cd0(integers,nullptr,load_cell(object,0x8c));
    free_integer_cell_005a5cd0(integers,nullptr,load_cell(object,0x84));
    free_integer_cell_005a5cd0(integers,nullptr,load_cell(object,0x88));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0x90);
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,0x60));
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,0x58));
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,0x5c));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0x64);
    const auto count=word<std::int32_t>(floats,4);
    auto* cell=load_cell(object,0x34);
    free_cell(floats,cell,0x600,count);
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,0x2c));
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,0x30));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0x38);
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,8));
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,0));
    network::free_protected_cell_004f69a0(floats,nullptr,load_cell(object,4));
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0xc);
}
}
#pragma optimize("", on)
