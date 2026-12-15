#include "rts_deferred_loader.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#include <cstring>
#endif

namespace nr::physics {
namespace {

std::int32_t file_id(RtsProfileValue* value) {
    return *reinterpret_cast<const volatile std::int32_t*>(reinterpret_cast<std::uintptr_t>(value) + 4);
}

const char* name(RtsProfileValue* value, std::uint32_t offset) {
#ifndef _WIN32
    std::uint32_t token = 0;
    std::memcpy(&token, reinterpret_cast<const std::uint8_t*>(value) + offset, sizeof(token));
    return nr::platform::u32_to_ptr<const char>(token);
#else
    return *reinterpret_cast<const char* volatile*>(reinterpret_cast<std::uintptr_t>(value) + offset);
#endif
}

RtsProfileValue* next(RtsProfileValue* value) {
#ifndef _WIN32
    std::uint32_t token = 0;
    std::memcpy(&token, reinterpret_cast<const std::uint8_t*>(value) + 0x1e, sizeof(token));
    return nr::platform::u32_to_ptr<RtsProfileValue>(token);
#else
    return *reinterpret_cast<RtsProfileValue* volatile*>(reinterpret_cast<std::uintptr_t>(value) + 0x1e);
#endif
}

}

// rts.dll 0x10011070, 41 bytes. The list is ordered by signed file identifier.
RtsProfileValue* __cdecl rts_find_deferred_file_10011070(RtsProfileValue* value, std::int32_t wanted) {
    while (value != nullptr) {
        const auto id = file_id(value);
        if (id == wanted) return value;
        if (id > wanted) return nullptr;
        value = next(value);
    }
    return nullptr;
}

// rts.dll 0x100110a0, 75 bytes. Retain the native early stop at a greater section name.
RtsProfileValue* __cdecl rts_find_deferred_section_100110a0(
    RtsProfileValue* value, std::int32_t wanted, const char* section) {
    while (value != nullptr) {
        const auto id = file_id(value);
        if (id > wanted) return nullptr;
        if (id == wanted) {
            const auto compared = rts_compare_profile_names_100180e0(name(value, 8), section);
            if (compared == 0) return value;
            if (compared > 0) return nullptr;
        }
        value = next(value);
    }
    return nullptr;
}

// rts.dll 0x10011310, 98 bytes. Preserve both ordered name comparisons and the packed next field.
RtsProfileValue* __cdecl rts_find_deferred_value_10011310(
    RtsProfileValue* value, std::int32_t wanted, const char* section, const char* key) {
    while (value != nullptr) {
        const auto id = file_id(value);
        if (id > wanted) return nullptr;
        if (id == wanted) {
            const auto compared = rts_compare_profile_names_100180e0(name(value, 8), section);
            if (compared > 0) return nullptr;
            if (compared == 0) {
                const auto key_compared = rts_compare_profile_names_100180e0(name(value, 12), key);
                if (key_compared == 0) return value;
                if (key_compared > 0) return nullptr;
            }
        }
        value = next(value);
    }
    return nullptr;
}

}
