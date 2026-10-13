#include "view_registry.h"

#include <cstring>

namespace nr2003::menus {

static std::int32_t preceding_count(std::int32_t count) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1);
}

static void shift_registry_array(void** values, std::int32_t& count, std::int32_t index) {
    while (index < preceding_count(count)) {
        values[index] = values[index + 1];
        ++index;
    }
    count = preceding_count(count);
}

void __fastcall remove_registry_resource_00610f50(ViewRegistry* registry, void*, void* resource) {
    std::int32_t index = 0;
    while (index < registry->resource_count && registry->resources[index] != resource) ++index;
    if (index == registry->resource_count) return;
    shift_registry_array(registry->resources, registry->resource_count, index);
    using Action = void (__thiscall*)(void*, std::uint32_t);
    reinterpret_cast<Action>((*static_cast<void***>(resource))[23])(resource, 0);
    index = 0;
    while (index < registry->secondary_count && registry->secondary[index] != resource) ++index;
    if (index != registry->secondary_count)
        shift_registry_array(registry->secondary, registry->secondary_count, index);
    index = 0;
    const auto count = registry->identity_count;
    if (count > 0) {
        void* identity;
        std::memcpy(&identity, static_cast<std::uint8_t*>(resource) + 0x43, sizeof(identity));
        while (index < count && (!identity || registry->identities[index] != identity)) ++index;
    }
    if (index != count) shift_registry_array(registry->identities, registry->identity_count, index);
}

bool __fastcall registry_has_resource_00611050(ViewRegistry* registry, void*, void* resource) {
    for (std::int32_t i = 0; i < registry->resource_count; ++i)
        if (registry->resources[i] == resource) return true;
    return false;
}

void __fastcall clear_registry_flag_00611080(ViewRegistry* registry, void*) { registry->flag_241f = 0; }

}
