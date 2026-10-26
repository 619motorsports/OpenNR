#include "rts_memory_profiles.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"
#include <intrin.h>

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 1000CC10: 54 bytes.
__declspec(noinline) void __fastcall rts_unsigned_set_1000cc10(RtsUnsignedProfile* value, void*, char*, bool) {
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto input = homes[0];
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    auto* destination = view->destination;
    if (rts_sscanf_10016938(reinterpret_cast<const char*>(input), rts_unsigned_format_1002b60c, destination) != 1) {
        const std::uint32_t fallback = view->default_value;
        *static_cast<volatile std::uint32_t*>(destination) = fallback;
    }
    const auto parsed = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
    if (parsed != 0) {
        const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
        view->current_value = current;
    }
}

// RTS 1000CC50: 9 bytes.
__declspec(noinline) void* __fastcall rts_unsigned_restore_1000cc50(RtsUnsignedProfile* value, void*) {
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    auto* destination = view->destination;
    const std::uint32_t current = view->default_value;
    *static_cast<volatile std::uint32_t*>(destination) = current;
    return destination;
}

// RTS 1000CC60: 18 bytes.
__declspec(noinline) std::uint32_t __fastcall rts_unsigned_equals_default_1000cc60(RtsUnsignedProfile* value, void*) {
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    auto* destination = view->destination;
    const std::uint32_t expected = view->default_value;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    return current == expected;
}

// RTS 1000CC80: 43 bytes.
__declspec(noinline) const char* __fastcall rts_unsigned_value_string_1000cc80(RtsUnsignedProfile* value, void*, char*, std::uint32_t) {
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    auto* destination = view->destination;
    const auto output = homes[0];
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_unsigned_format_1002b60c, static_cast<long>(current));
    return reinterpret_cast<const char*>(output);
}

// RTS 1000CCB0: 41 bytes.
__declspec(noinline) const char* __fastcall rts_unsigned_default_string_1000ccb0(RtsUnsignedProfile* value, void*, char*, std::uint32_t) {
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    const std::uint32_t current = view->default_value;
    const auto output = homes[0];
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_unsigned_format_1002b60c, static_cast<long>(current));
    return reinterpret_cast<const char*>(output);
}

// RTS 1000CCE0: 41 bytes.
__declspec(noinline) const char* __fastcall rts_unsigned_parsed_string_1000cce0(RtsUnsignedProfile* value, void*, char*, std::uint32_t) {
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    const std::uint32_t current = view->current_value;
    const auto output = homes[0];
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_unsigned_format_1002b60c, static_cast<long>(current));
    return reinterpret_cast<const char*>(output);
}

// RTS 1000CD40: 34 bytes.
__declspec(naked) RtsUnsignedProfile* __fastcall rts_unsigned_delete_1000cd40(RtsUnsignedProfile*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call SeriesProfileValue::destroy_rts_10012810
        test byte ptr [esp + 8h], 1h
        je branch_cd5c
        test esi, esi
        je branch_cd5c
        push esi
        call rts_memory_free_1000c5b0
        add esp, 4h
    branch_cd5c:
        mov eax, esi
        pop esi
        ret 4h
    }
}

// RTS 1000CBC0: 59 bytes.
__declspec(noinline) void __fastcall rts_unsigned_initialize_1000cbc0(RtsUnsignedProfile* value, void*, std::int32_t,
    const char*, const char*, const char*, std::uint32_t*, std::int32_t, std::int32_t) {
    using U = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U last = homes[6];
    const U description = homes[3];
    const U first = homes[5];
    const U key = homes[2];
    const U section = homes[1];
    const U file = homes[0];
    reinterpret_cast<SeriesProfileValue*>(value)->initialize_rts_100127b0(static_cast<std::int32_t>(file),
        reinterpret_cast<const char*>(section), reinterpret_cast<const char*>(key), reinterpret_cast<const char*>(description),
        static_cast<std::int32_t>(first), static_cast<std::int32_t>(last));
    const U destination = homes[4];
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    view->destination = reinterpret_cast<U*>(destination);
    const U current = *reinterpret_cast<const volatile U*>(destination);
    view->default_value = current;
    view->current_value = current;
}

// RTS 1000CC00: 9 bytes.
__declspec(noinline) void* __fastcall rts_unsigned_reset_default_1000cc00(RtsUnsignedProfile* value, void*) {
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    auto* destination = view->destination;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    view->default_value = current;
    return destination;
}
}

