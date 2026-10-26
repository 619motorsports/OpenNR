#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_initialize.h"
#include "protected_integer_lifecycle_internal.h"
#include "game_main.h"
#include "network/context_protocol.h"

namespace nr2003::core {
using namespace integer_lifecycle_detail;

// Main 004F6320, 564 bytes. Keep the observed second lock-call word.
void* __fastcall initialize_session_float_record_004f6320(void* object) {
    if (!*static_cast<volatile std::uint8_t*>(&network::protected_pool_ready_00f7212a)) {
        network::initialize_protected_pool_004f6a80(&network::protected_pool_00f6eafc,nullptr,network::protected_pool_storage_00f70918,0x1800,5);
        network::protected_pool_ready_00f7212a=1;
        network::protected_mask_00f72118=static_cast<U>(rdtsc_005cfcfc());
    }
    auto* pool=&network::protected_pool_00f6eafc;
    auto count=word<std::int32_t>(pool,4);
    word<U*>(object,8)=allocate_cell(pool,count);
    count=word<std::int32_t>(pool,4);
    word<U*>(object)=allocate_cell(pool,count);
    count=word<std::int32_t>(pool,4);
    auto* check=allocate_cell(pool,count);
    auto* key=reinterpret_cast<void*>(word<U>(object,8));
    word<U*>(object,4)=check;
    word(key)=static_cast<U>(rdtsc_005cfcfc());
    key=reinterpret_cast<void*>(word<U>(object,8));
    auto* encoded=reinterpret_cast<void*>(word<U>(object));
    word(encoded)=word<U>(key);
    encoded=reinterpret_cast<void*>(word<U>(object));
    const U mask=*static_cast<volatile U*>(&network::protected_mask_00f72118);
    check=reinterpret_cast<U*>(word<U>(object,4));
    const U value=word<U>(encoded);
    auto* lock_address=reinterpret_cast<std::uint8_t*>(object)+0xc;
    const U secondary=value^mask;
    word(check)=secondary;
    using InitializeLock=void (__cdecl*)(void*,U);
    reinterpret_cast<InitializeLock>(reinterpret_cast<std::uintptr_t>(
        &network::initialize_protected_lock_005f5870))(lock_address,0x20u);
    return object;
}

}
