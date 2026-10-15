#include "sound_resource_startup.h"
#include "../core/task_thread.h"

#include <cstring>

namespace nr2003::menus {

std::int32_t __cdecl load_sound_resource_00593ad0(std::int32_t index) {
    const auto offset = static_cast<std::uint32_t>(index);
    auto* entry = reinterpret_cast<const volatile SoundResourceDescriptor*>(
        reinterpret_cast<std::uintptr_t>(sound_resource_descriptors_006f6b28) + offset * 9);
    auto* slot = reinterpret_cast<void* volatile*>(
        reinterpret_cast<std::uintptr_t>(sound_resources_00d8c358) + offset * 4);
    if (!std::strlen(entry->name)) {
        *slot = nullptr;
        return 1;
    }
    if (!nr2003::graphics::startup_chdir_005cfd14(nr2003::graphics::startup_home_005cfd1a())) return 0;
    if (!nr2003::graphics::startup_chdir_005cfd14(sound_resource_name_00750b90)) return 0;
    char filename[256]{};
    const char* suffix = sound_resource_name_00750b98;
    const char* name;
    if (index >= 20 && index <= 31) {
        const auto variant = *static_cast<volatile std::int32_t*>(&sound_resource_variant_00d8c3fc);
        switch (variant) {
        case 0x801e: name = sound_resource_name_00750ba0; break;
        case 0x1c20: name = sound_resource_name_00750ba8; break;
        case 0xcea0: name = sound_resource_name_00750bb0; break;
        case 0x18eb4: name = sound_resource_name_00750bc0; break;
        case 0x118bc: name = sound_resource_name_00750bc8; break;
        default: name = entry->name; suffix = sound_resource_name_00750bb8; break;
        }
    } else {
        name = entry->name;
    }
    nr2003::core::copy_n_006c4b00(filename, name, 251);
    const auto suffix_bytes = std::strlen(suffix) + 1;
    const auto name_bytes = std::strlen(filename);
    std::memcpy(filename + name_bytes, suffix, suffix_bytes);
    const auto option = entry->option;
    auto bits = entry->scale_bits;
    float scale;
    std::memcpy(&scale, &bits, 4);
    auto* resource = create_sound_sample_resource_004ed320(filename, scale, option);
    *slot = resource;
    if (resource) {
        *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(resource) + 4) = 0;
    } else if (index >= 20 && index <= 31) {
        const auto fallback_option = entry->option;
        bits = entry->scale_bits;
        std::memcpy(&scale, &bits, 4);
        *slot = create_sound_sample_resource_004ed320(sound_resource_name_00750bd0, scale, fallback_option);
    }
    return *slot != nullptr;
}

void __cdecl release_sound_resource_00593cc0(std::int32_t index) {
    auto* slot = reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(sound_resources_00d8c358)
        + static_cast<std::uint32_t>(index) * 4);
    auto* resource = *slot;
    if (resource) {
        auto** table = *static_cast<void** const volatile*>(resource);
        using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
        reinterpret_cast<Destroy>(table[0])(resource, nullptr, 1);
    }
    *slot = nullptr;
}

}
