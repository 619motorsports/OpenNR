#include "view_registry.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_view_registry() {
    ViewRegistry registry{};
    int tokens[4]{};
    assert(!registry_has_resource_00611050(&registry, nullptr, &tokens[0]));
    ViewRegistry unchanged = registry;
    remove_registry_resource_00610f50(&registry, nullptr, &tokens[0]);
    assert(std::memcmp(&registry, &unchanged, sizeof(registry)) == 0);
    registry.resource_count = 3;
    for (int i = 0; i < 3; ++i) registry.resources[i] = &tokens[i];
    for (int i = 0; i < 3; ++i) assert(registry_has_resource_00611050(&registry, nullptr, &tokens[i]));
    assert(!registry_has_resource_00611050(&registry, nullptr, &tokens[3]));
    unchanged = registry;
    remove_registry_resource_00610f50(&registry, nullptr, &tokens[3]);
    assert(std::memcmp(&registry, &unchanged, sizeof(registry)) == 0);
    registry.flag_241d = 0xA5;
    registry.unknown_241e = 0x5A;
    registry.flag_241f = 0xFF;
    registry.value_2420 = 0xDEADBEEF;
    clear_registry_flag_00611080(&registry, nullptr);
    assert(registry.flag_241f == 0 && registry.flag_241d == 0xA5 && registry.unknown_241e == 0x5A);
    assert(registry.value_2420 == 0xDEADBEEF);
}

}
