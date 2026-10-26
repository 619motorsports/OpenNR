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
    const U mask=*static_cast<volatile U*>(&integer_mask_00f7211c);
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

// Main 005A5350, 717 bytes. Each returned cell can change the next receiver field.
void __fastcall destroy_integer_record_005a5350(void* object) {
    auto* pool=&integer_pool_00f6eaf0;
    auto count=word<std::int32_t>(pool,4);
    auto* cell=reinterpret_cast<U*>(word<U>(object,8));
    free_cell(pool,cell,0x180,count);
    count=word<std::int32_t>(pool,4);
    cell=reinterpret_cast<U*>(word<U>(object));
    free_cell(pool,cell,0x180,count);
    count=word<std::int32_t>(pool,4);
    cell=reinterpret_cast<U*>(word<U>(object,4));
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
__declspec(noinline) void* __fastcall relocate_integer_cell_005a5970(void*,void*,void*) {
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
}
}
