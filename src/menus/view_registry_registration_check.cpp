#include "view_registry_registration.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_view_registry_registration_guards() {
    ViewRegistry registry{};
    int tokens[2]{};
    registry.flag_10 = 0xA5;
    registry.flag_241d = 0x5A;
    registry.value_2424 = 0xDEADBEEF;
    registry.resource_count = 1;
    registry.resources[0] = &tokens[0];
    auto unchanged = registry;
    assert(insert_registry_resource_00610e50(&registry, nullptr, &tokens[0]));
    assert(std::memcmp(&registry, &unchanged, sizeof(registry)) == 0);
    registry.resources[0] = nullptr;
    unchanged = registry;
    assert(insert_registry_resource_00610e50(&registry, nullptr, nullptr));
    assert(std::memcmp(&registry, &unchanged, sizeof(registry)) == 0);
    registry.resource_count = 768;
    for (auto& value : registry.resources) value = &tokens[0];
    unchanged = registry;
    assert(insert_registry_resource_00610e50(&registry, nullptr, &tokens[0]));
    assert(!insert_registry_resource_00610e50(&registry, nullptr, &tokens[1]));
    assert(!bind_registry_resource_00610e20(&registry, nullptr, &tokens[1], &tokens[0]));
    assert(!bind_registry_identity_00610da0(&registry, nullptr, &tokens[1], &tokens[0]));
    assert(std::memcmp(&registry, &unchanged, sizeof(registry)) == 0);
}

}
