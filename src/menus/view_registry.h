#pragma once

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
static_assert(sizeof(ViewRegistry) == 0x2428);
static_assert(offsetof(ViewRegistry, resources) == 0x11);
static_assert(offsetof(ViewRegistry, resource_count) == 0xC11);
static_assert(offsetof(ViewRegistry, secondary) == 0xC15);
static_assert(offsetof(ViewRegistry, secondary_count) == 0x1815);
static_assert(offsetof(ViewRegistry, identities) == 0x1819);
static_assert(offsetof(ViewRegistry, identity_count) == 0x2419);
static_assert(sizeof(ViewRegistryArray) == 16);

extern ViewRegistry* view_registry_00f728a4;
extern ViewRegistryArray* view_registry_array_00f728d0;
ViewRegistry* __cdecl get_view_registry_00610890();
ViewRegistry* __fastcall initialize_view_registry_00610b90(ViewRegistry*, void*);
void __fastcall remove_registry_resource_00610f50(ViewRegistry*, void*, void*);
bool __fastcall registry_has_resource_00611050(ViewRegistry*, void*, void*);
void __fastcall clear_registry_flag_00611080(ViewRegistry*, void*);
void check_view_registry();

}
