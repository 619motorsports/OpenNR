#include "../platform/ptr32.h"
#include "protected_integer_pool.h"
#include "game_main.h"
#include "network/context_protocol.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(nr::platform::ptr_to_u32(p)+offset);
}
void __fastcall store_integer_body(void* object,volatile U* input) {
    auto* check=reinterpret_cast<void*>(word<U>(object,4));
    const U mask=*static_cast<volatile U*>(&integer_mask_00f7211c);
    auto* actual=reinterpret_cast<void*>(word<U>(object));
    volatile U decoded=word(check)^mask;
    if (decoded!=word<U>(actual)) {
        U stamp;
        do {
            stamp=static_cast<U>(rdtsc_005cfcfc());
            network::protected_fault_00f7212c=stamp;
        } while (stamp==0);
    }
    if ((static_cast<U>(rdtsc_005cfcfc())&0x3f)==0) {
        auto* key=reinterpret_cast<void*>(word<U>(object,8));
        word(key)=static_cast<U>(rdtsc_005cfcfc());
    }
    auto* key=reinterpret_cast<void*>(word<U>(object,8));
    actual=reinterpret_cast<void*>(word<U>(object));
    U value=word(key);
    auto* source=reinterpret_cast<void*>(*input);
    value^=word<U>(source);
    word(actual)=value;
    actual=reinterpret_cast<void*>(word<U>(object));
    const U current_mask=*static_cast<volatile U*>(&integer_mask_00f7211c);
    check=reinterpret_cast<void*>(word<U>(object,4));
    value=word(actual)^current_mask;
    word(check)=value;
    if ((static_cast<U>(rdtsc_005cfcfc())&0x3ff)==0) {
        const auto ready=*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129);
        auto* old=reinterpret_cast<U*>(word<U>(object,8));
        if (!ready) {
            initialize_integer_pool_005a5db0(&integer_pool_00f6eaf0,nullptr,integer_pool_storage_00f6eb08,0x600,5);
            integer_pool_ready_00f72129=1;
            refill_integer_key_005a5bf0(&integer_mask_00f7211c,4);
        }
        const U saved=word(old);
        auto* replacement=allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
        free_integer_cell_005a5cd0(&integer_pool_00f6eaf0,nullptr,old);
        word(replacement)=saved;word<U*>(object,8)=replacement;
    }
    if ((static_cast<U>(rdtsc_005cfcfc())&0x1ff)==0) {
        const auto ready=*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129);
        auto* old=reinterpret_cast<U*>(word<U>(object));
        if (!ready) {
            initialize_integer_pool_005a5db0(&integer_pool_00f6eaf0,nullptr,integer_pool_storage_00f6eb08,0x600,5);
            integer_pool_ready_00f72129=1;
            refill_integer_key_005a5bf0(&integer_mask_00f7211c,4);
        }
        const U saved=word(old);
        auto* replacement=allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
        free_integer_cell_005a5cd0(&integer_pool_00f6eaf0,nullptr,old);
        word(replacement)=saved;word<U*>(object)=replacement;
    }
    if ((static_cast<U>(rdtsc_005cfcfc())&0x7ff)==0) {
        const auto ready=*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129);
        auto* old=reinterpret_cast<U*>(word<U>(object,4));
        if (!ready) {
            initialize_integer_pool_005a5db0(&integer_pool_00f6eaf0,nullptr,integer_pool_storage_00f6eb08,0x600,5);
            integer_pool_ready_00f72129=1;
            integer_mask_00f7211c=static_cast<U>(rdtsc_005cfcfc());
        }
        const U saved=word(old);
        auto* replacement=allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
        free_integer_cell_005a5cd0(&integer_pool_00f6eaf0,nullptr,old);
        word(replacement)=saved;word<U*>(object,4)=replacement;
    }
}
}

// Main 005A5620, 453 bytes. Read the public input pointer again after unlocking.
__declspec(noinline) U __thiscall SessionEngineInteger::store_005a5620(const U* input_arg) {
#ifndef _WIN32
    auto* lock_address=reinterpret_cast<std::uint8_t*>(this)+12;
    network::lock_protected_005f5890(lock_address);
    auto load_c = [&](U off) {
        return nr::platform::u32_to_ptr<U>(*reinterpret_cast<volatile U*>(reinterpret_cast<std::uint8_t*>(this)+off));
    };
    auto store_c = [&](U off, U* p) {
        *reinterpret_cast<volatile U*>(reinterpret_cast<std::uint8_t*>(this)+off) = nr::platform::ptr_to_u32(p);
    };
    auto* check = load_c(4);
    const U mask = *static_cast<volatile U*>(&integer_mask_00f7211c);
    auto* actual = load_c(0);
    if ((*check ^ mask) != *actual) {
        U stamp;
        do {
            stamp = static_cast<U>(rdtsc_005cfcfc());
            network::protected_fault_00f7212c = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<U>(rdtsc_005cfcfc()) & 0x3fu) == 0) {
        *load_c(8) = static_cast<U>(rdtsc_005cfcfc());
    }
    auto* key = load_c(8);
    actual = load_c(0);
    *actual = (*key) ^ (*input_arg);
    const U current_mask = *static_cast<volatile U*>(&integer_mask_00f7211c);
    check = load_c(4);
    *check = (*actual) ^ current_mask;
    auto relocate_slot = [&](U off, bool use_refill) {
        auto* old_cell = load_c(off);
        if (!*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129)) {
            initialize_integer_pool_005a5db0(&integer_pool_00f6eaf0,nullptr,integer_pool_storage_00f6eb08,0x600,5);
            integer_pool_ready_00f72129=1;
            if (use_refill) refill_integer_key_005a5bf0(&integer_mask_00f7211c,4);
            else integer_mask_00f7211c=static_cast<U>(rdtsc_005cfcfc());
        }
        const U saved = *old_cell;
        auto* replacement = allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
        free_integer_cell_005a5cd0(&integer_pool_00f6eaf0,nullptr,old_cell);
        *replacement = saved;
        store_c(off, replacement);
    };
    if ((static_cast<U>(rdtsc_005cfcfc()) & 0x3ffu) == 0) relocate_slot(8, true);
    if ((static_cast<U>(rdtsc_005cfcfc()) & 0x1ffu) == 0) relocate_slot(0, true);
    if ((static_cast<U>(rdtsc_005cfcfc()) & 0x7ffu) == 0) relocate_slot(4, false);
    network::unlock_protected_005f58a0(lock_address);
    return *input_arg;
#else
    (void)input_arg;
    auto* input=static_cast<volatile U*>(_AddressOfReturnAddress())+1;
    auto* lock_address=reinterpret_cast<std::uint8_t*>(this)+12;
    network::lock_protected_005f5890(lock_address);
    store_integer_body(this,input);
    network::unlock_protected_005f58a0(lock_address);
    auto* source=reinterpret_cast<void*>(*input);
    return word<U>(source);
#endif
}
}
