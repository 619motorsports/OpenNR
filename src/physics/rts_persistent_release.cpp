#include "rts_persistent_archive_lifecycle.h"
#include "rts_persistent_fields.h"
#include "rts_profile.h"
#include <intrin.h>

namespace nr::physics {

void* __fastcall rts_persistent_delete_100018a0(void*, void*, std::uint8_t);

extern const void* const rts_persistent_base_table_100251dc[3] = {
    reinterpret_cast<const void*>(&rts_profile_purecall_10016732),
    reinterpret_cast<const void*>(&rts_profile_purecall_10016732),
    reinterpret_cast<const void*>(&rts_persistent_delete_100018a0),
};

// RTS 10001870, 10001880, 10001890, and deleting destructor at 100018A0.
void* __fastcall rts_persistent_construct_10001870(void* object, void*) {
    persistent_detail::word(object, 4) = 0;
    persistent_detail::word(object) = persistent_detail::address(rts_persistent_base_table_100251dc);
    return object;
}

void __fastcall rts_persistent_add_ref_10001880(void* object, void*) {
    auto& count = persistent_detail::word(object, 4);
    count = count + 1u;
}

void __fastcall rts_persistent_destroy_10001890(void* object, void*) {
    persistent_detail::word(object) = persistent_detail::address(rts_persistent_base_table_100251dc);
}

void* __fastcall rts_persistent_delete_100018a0(void* object, void*, std::uint8_t flags) {
    rts_persistent_destroy_10001890(object, nullptr);
    if (flags & 1) rts_memory_free_1000c5b0(object);
    return object;
}

// RTS 10001AD0: the exported bool result occupies AL.
bool __cdecl release_persistent_10001ad0(void*) {
    using namespace persistent_detail;
    const auto* home = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const object = pointer(home[0]);
    if (object == nullptr)
        return true;
    const auto remaining = word(object, 4) - 1u;
    word(object, 4) = remaining;
    if (remaining != 0)
        return false;
    const auto table = word(object);
    const auto destroy = word(pointer(table), 8);
    reinterpret_cast<void* (__thiscall*)(void*, std::uint32_t)>(destroy)(object, 1u);
    return true;
}
}
