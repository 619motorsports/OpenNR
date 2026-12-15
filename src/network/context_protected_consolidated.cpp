#include "../platform/ptr32.h"
#include "context_protected.h"
#include "context_protocol_internal.h"
#include "core/game_main.h"
#include <intrin.h>
#include "core/crt_startup.h"
#include "context_protected_startup.h"

// === src/network/context_protected_initialize.cpp ===
namespace nr2003::network {

void __fastcall initialize_context_record_005c2610(std::uint8_t* context) {
    auto* protected_record = context + 0x5A;
    context[0] = 0;
    for (std::size_t offset = 1; offset <= 0x1D; offset += 4)
        context_store(context, offset, std::uint32_t{0});
    for (std::size_t offset = 0x21; offset <= 0x25; ++offset) context[offset] = 0;
    for (std::size_t offset = 0x26; offset <= 0x36; offset += 4)
        context_store(context, offset, std::uint32_t{0});
    for (std::size_t offset = 0x42; offset <= 0x56; offset += 4)
        context_store(context, offset, std::uint32_t{0});
    auto* lock = context + 0x66;
    lock_protected_005f5890(lock);
    auto* encoded = context_load<std::uint32_t*>(context, 0x5E);
    const auto mask = protected_mask_00f72118;
    auto* plain = context_load<std::uint32_t*>(context, 0x5A);
    const auto decoded = *encoded ^ mask;
    if (decoded != *plain) {
        std::uint32_t stamp;
        do {
            stamp = static_cast<std::uint32_t>(core::rdtsc_005cfcfc());
            protected_fault_00f7212c = stamp;
        } while (stamp == 0);
    }
    if ((core::rdtsc_005cfcfc() & 0x3FULL) == 0) {
        const auto bits = static_cast<std::uint32_t>(core::rdtsc_005cfcfc());
        *context_load<std::uint32_t*>(context, 0x62) = bits;
    }
    auto* raw = context_load<std::uint32_t*>(context, 0x62);
    const auto current_mask = protected_mask_00f72118;
    const auto value = *raw;
    *plain = value;
    *context_load<std::uint32_t*>(context, 0x5E) = value ^ current_mask;
    if ((core::rdtsc_005cfcfc() & 0x3FFULL) == 0) {
        if (protected_pool_ready_00f7212a == 0) {
            initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr,
                protected_pool_storage_00f70918, 0x1800, 5);
            protected_pool_ready_00f7212a = 1;
            refill_key_004f68c0(protected_record, nullptr, &protected_mask_00f72118, 4);
        }
        const auto saved = *raw;
        auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, raw);
        context_store(context, 0x62, replacement);
        *replacement = saved;
    }
    if ((core::rdtsc_005cfcfc() & 0x1FFULL) == 0) {
        plain = context_load<std::uint32_t*>(context, 0x5A);
        if (protected_pool_ready_00f7212a == 0) {
            initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr,
                protected_pool_storage_00f70918, 0x1800, 5);
            protected_pool_ready_00f7212a = 1;
            refill_key_004f68c0(protected_record, nullptr, &protected_mask_00f72118, 4);
        }
        const auto saved = *plain;
        auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, plain);
        context_store(context, 0x5A, replacement);
        *replacement = saved;
    }
    if ((core::rdtsc_005cfcfc() & 0x7FFULL) == 0) {
        encoded = context_load<std::uint32_t*>(context, 0x5E);
        initialize_protected_storage_004f67d0(protected_record);
        const auto saved = *encoded;
        auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, encoded);
        context_store(context, 0x5E, replacement);
        *replacement = saved;
    }
    unlock_protected_005f58a0(lock);
    for (std::size_t word = 0; word < 0x45A; ++word)
        context_store(context, 0xA2 + word * 4, std::uint32_t{0});
    context_store(context, 0x120A, std::uint16_t{0});
    context[0x120C] = 0;
    for (std::size_t word = 0; word < 0x1F; ++word)
        context_store(context, 0x120D + word * 4, std::uint32_t{0});
    context_store(context, 0x1289, std::uint32_t{0});
}

}

// === src/network/context_protected_lock.cpp ===
namespace nr2003::network {

void __cdecl lock_protected_005f5890(void* lock) {
    EnterCriticalSection(static_cast<CRITICAL_SECTION*>(lock));
}

void __cdecl unlock_protected_005f58a0(void* lock) {
    LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(lock));
}

}

// === src/network/context_protected_pool_initialize.cpp ===
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered initializer requires MSVC x86.
#endif

namespace nr2003::network {

// Main 004F6A80, 168 bytes. Read the backing home after the initial pool stores.
__declspec(noinline) std::uint32_t __fastcall initialize_protected_pool_004f6a80(
    ProtectedPool* pool,void*,void* backing_ptr,std::int32_t size,std::int32_t bucket_count) {
#ifndef _WIN32
    return lp64_protected_pool::init(pool, backing_ptr, size, bucket_count, 4);
#else
    using U=std::uint32_t;
    const U bytes=static_cast<U>(size);
    const U buckets=static_cast<U>(bucket_count);
    const U header_bytes=buckets*12u;
    const U remaining=bytes-header_bytes;
    auto* state=static_cast<volatile ProtectedPool*>(pool);
    state->cell_width=4;
    state->bucket_count=0;
    state->buckets=nullptr;
    if(static_cast<std::int32_t>(remaining)<=0)return remaining;
    const U backing=nr::platform::ptr_to_u32(backing_ptr);
    state->buckets=reinterpret_cast<ProtectedPoolBucket*>(backing);
    U cursor=backing+header_bytes;
    state->bucket_count=static_cast<std::int32_t>(buckets);
    U index=0;
    if(static_cast<std::int32_t>(buckets)>0) {
        U offset=0;
        std::int32_t count;
        do {
            U base=nr::platform::ptr_to_u32(state->buckets);
            ++index;
            *reinterpret_cast<volatile U*>(base+offset)=0xffffffffu;
            base=nr::platform::ptr_to_u32(state->buckets);
            *reinterpret_cast<volatile U*>(base+offset+8u)=0;
            base=nr::platform::ptr_to_u32(state->buckets);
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
        U base=nr::platform::ptr_to_u32(state->buckets);
        const U offset=index*12u;
        const U next=*reinterpret_cast<const volatile U*>(base+offset+8u);
        *reinterpret_cast<volatile U*>(cursor)=next;
        base=nr::platform::ptr_to_u32(state->buckets);
        *reinterpret_cast<volatile U*>(base+offset+8u)=cursor;
        base=nr::platform::ptr_to_u32(state->buckets);
        const U count=*reinterpret_cast<const volatile U*>(base+offset+4u)+1u;
        *reinterpret_cast<volatile U*>(base+offset+4u)=count;
        const U step=static_cast<U>(state->cell_width);
        cursor+=step;
        const U limit=static_cast<U>(state->bucket_count);
        ++index;
        if(index==limit)index=0;
    }
    return end;
#endif
}

}

// === src/network/context_protected_exit.cpp ===
namespace nr2003::network {

using nr2003::core::register_exit_006c4f40;

// Main 005C21A0..005C21AB registers the original cleanup entry.
__declspec(noinline) void __cdecl register_protected_context_exit_005c21a0() {
    register_exit_006c4f40(reinterpret_cast<core::ExitFunction>(&destroy_protected_contexts_005c21b0));
}

}

// === src/network/context_protected_startup.cpp ===
namespace nr2003::network {
// Main 005C2050, 10 bytes; CRT slot 0071E48C.
void __cdecl initialize_protected_context_startup_005c2050() {
    initialize_protected_contexts_005c2060();
    register_protected_context_exit_005c21a0();
}
}

// === src/network/context_protected_xor.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// Main 00425E80, 88 bytes. Retain ordered DWORD and byte XOR copies.
__declspec(noinline) void* __fastcall xor_bytes_00425e80(void*,void*,void* out_arg,const void* left_arg,const void* right_arg,std::uint32_t count_arg) {
#ifndef _WIN32
    auto* out = static_cast<std::uint8_t*>(out_arg);
    const auto* left = static_cast<const std::uint8_t*>(left_arg);
    const auto* right = static_cast<const std::uint8_t*>(right_arg);
    for (std::uint32_t i = 0; i < count_arg; ++i) {
        out[i] = static_cast<std::uint8_t>(left[i] ^ right[i]);
    }
    return out + count_arg;
#else
    (void)out_arg; (void)left_arg; (void)right_arg; (void)count_arg;
    auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    volatile auto right=homes[2];
    volatile auto left=homes[1];
    volatile auto remaining=homes[3];
    volatile auto output=homes[0];
    if (static_cast<std::int32_t>(remaining)>=4) {
        auto words=remaining>>2;
        remaining=remaining-words*4u;
        do {
            const auto a=*reinterpret_cast<volatile std::uint32_t*>(left);
            const auto b=*reinterpret_cast<volatile std::uint32_t*>(right);
            left=left+4u;
            *reinterpret_cast<volatile std::uint32_t*>(output)=a^b;
            output=output+4u;
            right=right+4u;
        } while (--words);
    }
    while (remaining) {
        const auto a=*reinterpret_cast<volatile std::uint8_t*>(left);
        const auto b=*reinterpret_cast<volatile std::uint8_t*>(right);
        *reinterpret_cast<volatile std::uint8_t*>(output)=a^b;
        output=output+1u;
        right=right+1u;
        left=left+1u;
        remaining=remaining-1u;
    }
    return reinterpret_cast<void*>(output);
#endif
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/context_protected_lock_lifetime.cpp ===
namespace nr2003::network {

// Main 005F5870..005F587B reads only the first cdecl word.
void __cdecl initialize_protected_lock_005f5870(void* lock, ...) {
    InitializeCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

// Main 005F5880..005F588B, 12 bytes. The caller owns the argument.
void __cdecl destroy_protected_lock_005f5880(void* lock) {
    DeleteCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

}
