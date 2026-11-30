#include "view_registry_update.h"
#include "core/game_main.h"

namespace nr2003::menus {

// Main .data 0075651D and 0075651E; corresponding Server witnesses 00755585 and 00755586.
std::uint8_t registry_secondary_recursion_0075651d[1] = {1};
std::uint8_t registry_identity_recursion_0075651e[1] = {1};

using RegistryQuery = std::uint8_t (__thiscall*)(void*);
using RegistryReset = void (__thiscall*)(void*);
using RegistryUpdate = std::uint8_t (__thiscall*)(void*, std::uint32_t);

std::uint8_t __fastcall update_registry_secondary_006110e0(ViewRegistry* registry, void*,
    std::uint32_t elapsed, std::uint32_t initial) {
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    auto first_pass = *reinterpret_cast<volatile std::uint8_t*>(&initial);
    if (first_pass) {
        auto count = fields->secondary_count;
        auto slot = reinterpret_cast<std::uintptr_t>(registry) + 0xc15;
        while (count > 0) {
            bool process = true;
            if (*static_cast<volatile std::uint8_t*>(&core::task_flag_00f728fc)) {
                auto* probe = *reinterpret_cast<void* volatile*>(slot);
                if (registry_resource_method<RegistryQuery>(probe, 18)(probe) &&
                    !registry_resource_method<RegistryQuery>(probe, 17)(probe)) process = false;
            }
            if (process) {
                auto* resource = *reinterpret_cast<void* volatile*>(slot);
                registry_resource_method<RegistryReset>(resource, 14)(resource);
                registry_resource_method<RegistryReset>(resource, 11)(resource);
            }
            slot += 4;
            --count;
        }
    }
    auto count = fields->secondary_count;
    auto elapsed_value = *static_cast<volatile std::uint32_t*>(&elapsed);
    std::uint8_t changed = 0;
    auto slot = reinterpret_cast<std::uintptr_t>(registry) + 0xc15;
    while (count > 0) {
        bool process = true;
        if (*static_cast<volatile std::uint8_t*>(&core::task_flag_00f728fc)) {
            auto* probe = *reinterpret_cast<void* volatile*>(slot);
            if (registry_resource_method<RegistryQuery>(probe, 18)(probe) &&
                !registry_resource_method<RegistryQuery>(probe, 17)(probe)) process = false;
        }
        if (process) {
            auto* resource = *reinterpret_cast<void* volatile*>(slot);
            if (*reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(resource) + 0x18)) {
                changed |= registry_resource_method<RegistryUpdate>(resource, 16)(resource, elapsed_value);
                changed |= registry_resource_method<RegistryUpdate>(resource, 13)(resource, elapsed_value);
            }
        }
        slot += 4;
        --count;
    }
    if (*static_cast<volatile std::uint8_t*>(registry_secondary_recursion_0075651d)) {
        auto* array = *static_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0);
        *static_cast<volatile std::uint8_t*>(registry_secondary_recursion_0075651d) = 0;
        if (array) {
            auto cursor = reinterpret_cast<std::uintptr_t>(static_cast<volatile ViewRegistryArray*>(array)->values);
            auto end = cursor + static_cast<volatile ViewRegistryArray*>(array)->count * 4;
            while (cursor != end) {
                auto initial_value = *static_cast<volatile std::uint32_t*>(&initial);
                auto* child = *reinterpret_cast<ViewRegistry* volatile*>(cursor);
                changed |= update_registry_secondary_006110e0(child, nullptr, elapsed_value, initial_value);
                cursor += 4;
                if (cursor != end) elapsed_value = *static_cast<volatile std::uint32_t*>(&elapsed);
            }
        }
        *static_cast<volatile std::uint8_t*>(registry_secondary_recursion_0075651d) = 1;
    }
    return changed;
}

std::uint8_t __fastcall update_registry_identities_00611210(ViewRegistry* registry, void*, std::uint32_t elapsed) {
    auto count = static_cast<volatile ViewRegistry*>(registry)->identity_count;
    auto elapsed_value = *static_cast<volatile std::uint32_t*>(&elapsed);
    std::uint8_t changed = 0;
    auto slot = reinterpret_cast<std::uintptr_t>(registry) + 0x1819;
    while (count > 0) {
        auto* identity = *reinterpret_cast<void* volatile*>(slot);
        changed |= registry_resource_method<RegistryUpdate>(identity, 24)(identity, elapsed_value);
        slot += 4;
        --count;
    }
    if (*static_cast<volatile std::uint8_t*>(registry_identity_recursion_0075651e)) {
        auto* array = *static_cast<ViewRegistryArray* volatile*>(&view_registry_array_00f728d0);
        *static_cast<volatile std::uint8_t*>(registry_identity_recursion_0075651e) = 0;
        if (array) {
            auto cursor = reinterpret_cast<std::uintptr_t>(static_cast<volatile ViewRegistryArray*>(array)->values);
            auto end = cursor + static_cast<volatile ViewRegistryArray*>(array)->count * 4;
            while (cursor != end) {
                auto* child = *reinterpret_cast<ViewRegistry* volatile*>(cursor);
                changed |= update_registry_identities_00611210(child, nullptr, elapsed_value);
                cursor += 4;
            }
        }
        *static_cast<volatile std::uint8_t*>(registry_identity_recursion_0075651e) = 1;
    }
    return changed;
}

}
