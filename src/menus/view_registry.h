#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::menus {

#pragma pack(push, 1)
struct ViewRegistry {
    std::int32_t rectangle[4];
    std::uint8_t flag_10;
    void* resources[768];
    std::int32_t resource_count;
    void* secondary[768];
    std::int32_t secondary_count;
    void* identities[768];
    std::int32_t identity_count;
    std::uint8_t flag_241d, unknown_241e, flag_241f;
    std::uint32_t value_2420, value_2424;
};
#pragma pack(pop)
struct ViewRegistryArray {
    std::uint32_t count, capacity, growth;
    void** values;
};
NR_ASSERT_LAYOUT_32((sizeof(ViewRegistry) == 0x2428), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewRegistry, resources) == 0x11), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewRegistry, resource_count) == 0xC11), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewRegistry, secondary) == 0xC15), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewRegistry, secondary_count) == 0x1815), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewRegistry, identities) == 0x1819), "");
NR_ASSERT_LAYOUT_32((offsetof(ViewRegistry, identity_count) == 0x2419), "");
NR_ASSERT_LAYOUT_32((sizeof(ViewRegistryArray) == 16), "");

template <auto Allocate>
ViewRegistry* initialize_registry_fields(ViewRegistry* registry, ViewRegistryArray*& array) {
    registry->rectangle[2] = 0;
    registry->flag_241d = 1;
    registry->flag_10 = 1;
    registry->rectangle[0] = registry->rectangle[1] = registry->rectangle[3] = 0;
    registry->flag_241f = 0;
    registry->value_2424 = 0;
    registry->resource_count = registry->secondary_count = registry->identity_count = 0;

    void* allocation;
    if (static_cast<int>(Allocate(&allocation, sizeof(ViewRegistryArray))) == 0 || !allocation) {
        array = nullptr;
        return registry;
    }
    auto* entries = static_cast<ViewRegistryArray*>(allocation);
    entries->count = 0;
    entries->capacity = entries->growth = 4;
    if (static_cast<int>(Allocate(reinterpret_cast<void**>(&entries->values), 4 * sizeof(void*))) == 0)
        entries->values = nullptr;
    array = entries;
    return registry;
}

template <auto Allocate>
ViewRegistry* load_registry(ViewRegistry*& owner, ViewRegistryArray*& array) {
    if (!owner) {
        void* allocation;
        const auto status = Allocate(&allocation, sizeof(ViewRegistry));
        owner = static_cast<int>(status) == 0 || !allocation ? nullptr
            : initialize_registry_fields<Allocate>(static_cast<ViewRegistry*>(allocation), array);
    }
    return owner;
}

extern ViewRegistry* view_registry_00f728a4;
extern ViewRegistryArray* view_registry_array_00f728d0;
ViewRegistry* __cdecl get_view_registry_00610890();
ViewRegistry* __fastcall initialize_view_registry_00610b90(ViewRegistry*, void*);
void __fastcall remove_registry_resource_00610f50(ViewRegistry*, void*, void*);
bool __fastcall registry_has_resource_00611050(ViewRegistry*, void*, void*);
void __fastcall clear_registry_flag_00611080(ViewRegistry*, void*);
void check_view_registry();

}
