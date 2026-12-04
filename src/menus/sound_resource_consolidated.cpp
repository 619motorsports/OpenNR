#include "sound_resource_startup.h"
#include "../core/task_thread.h"
#include <cstring>

// === src/menus/sound_resource_load.cpp ===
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

// === src/menus/sound_resource_data.cpp ===
namespace nr2003::menus {

const SoundResourceDescriptor sound_resource_descriptors_006f6b28[41] = {
    {sound_resource_name_007509dc, 0, 0x3dcccccdu},
    {sound_resource_name_007509e8, 0, 0x3f800000u},
    {sound_resource_name_007509f0, 0, 0x3f800000u},
    {sound_resource_name_007509fc, 0, 0x3f800000u},
    {sound_resource_name_00750a08, 1, 0x3f800000u},
    {sound_resource_name_00750a14, 1, 0x3f800000u},
    {sound_resource_name_00750a20, 1, 0x3d4ccccdu},
    {sound_resource_name_00750a28, 1, 0x3dcccccdu},
    {sound_resource_name_00750a30, 0, 0x3dcccccdu},
    {sound_resource_name_00750a3c, 1, 0x3f800000u},
    {sound_resource_name_00750a44, 1, 0x3f800000u},
    {sound_resource_empty_00d8c400, 1, 0x00000000u},
    {sound_resource_name_00750a4c, 0, 0x3e4ccccdu},
    {sound_resource_name_00750a58, 0, 0x3e99999au},
    {sound_resource_name_00750a60, 0, 0x3e19999au},
    {sound_resource_name_00750a68, 0, 0x3e19999au},
    {sound_resource_name_00750a70, 0, 0x3db851ecu},
    {sound_resource_name_00750a78, 0, 0x3f800000u},
    {sound_resource_name_00750a80, 0, 0x3f800000u},
    {sound_resource_name_00750a8c, 0, 0x3f800000u},
    {sound_resource_name_00750a98, 0, 0x3f800000u},
    {sound_resource_name_00750aa0, 0, 0x3f800000u},
    {sound_resource_name_00750aa8, 0, 0x3f800000u},
    {sound_resource_name_00750ab0, 0, 0x3f800000u},
    {sound_resource_name_00750ab8, 0, 0x3f800000u},
    {sound_resource_name_00750ac0, 0, 0x3f800000u},
    {sound_resource_name_00750ac8, 0, 0x3f800000u},
    {sound_resource_name_00750ad0, 0, 0x3f800000u},
    {sound_resource_name_00750ad8, 0, 0x3f800000u},
    {sound_resource_name_00750ae0, 0, 0x3f800000u},
    {sound_resource_name_00750ae8, 0, 0x3f800000u},
    {sound_resource_name_00750af0, 0, 0x3f800000u},
    {sound_resource_name_00750af8, 0, 0x3f800000u},
    {sound_resource_name_00750b04, 0, 0x3f800000u},
    {sound_resource_name_00750b10, 0, 0x3f800000u},
    {sound_resource_name_00750b1c, 0, 0x3f800000u},
    {sound_resource_name_00750b28, 0, 0x3f800000u},
    {sound_resource_name_00750b38, 0, 0x3f800000u},
    {sound_resource_name_00750b48, 0, 0x3f800000u},
    {sound_resource_name_00750b58, 0, 0x3f800000u},
    {sound_resource_name_00750b68, 1, 0x3f800000u},
};

}

// === src/menus/sound_resource_strings.cpp ===
namespace nr2003::menus {

char sound_resource_name_007509dc[9] = "hit_hard";
char sound_resource_name_007509e8[8] = "hit_med";
char sound_resource_name_007509f0[9] = "hit_soft";
char sound_resource_name_007509fc[9] = "hit_fenc";
char sound_resource_name_00750a08[9] = "scr_pave";
char sound_resource_name_00750a14[9] = "scr_rail";
char sound_resource_name_00750a20[5] = "wind";
char sound_resource_name_00750a28[5] = "fire";
char sound_resource_name_00750a30[9] = "gearshft";
char sound_resource_name_00750a3c[7] = "static";
char sound_resource_name_00750a44[6] = "crowd";
char sound_resource_name_00750a4c[9] = "tirejack";
char sound_resource_name_00750a58[8] = "airwrch";
char sound_resource_name_00750a60[7] = "cartap";
char sound_resource_name_00750a68[7] = "hammer";
char sound_resource_name_00750a70[7] = "jigsaw";
char sound_resource_name_00750a78[8] = "tire_on";
char sound_resource_name_00750a80[9] = "tire_off";
char sound_resource_name_00750a8c[9] = "reminder";
char sound_resource_name_00750a98[6] = "gsye1";
char sound_resource_name_00750aa0[6] = "gsye2";
char sound_resource_name_00750aa8[6] = "gsye3";
char sound_resource_name_00750ab0[6] = "gsye4";
char sound_resource_name_00750ab8[6] = "gsye5";
char sound_resource_name_00750ac0[6] = "gsye6";
char sound_resource_name_00750ac8[6] = "gsye7";
char sound_resource_name_00750ad0[6] = "gsye8";
char sound_resource_name_00750ad8[6] = "gsye9";
char sound_resource_name_00750ae0[7] = "gsye10";
char sound_resource_name_00750ae8[7] = "gsye11";
char sound_resource_name_00750af0[7] = "gsye12";
char sound_resource_name_00750af8[9] = "backfire";
char sound_resource_name_00750b04[10] = "backfire2";
char sound_resource_name_00750b10[10] = "backfire3";
char sound_resource_name_00750b1c[10] = "backfire4";
char sound_resource_name_00750b28[13] = "backfire_ext";
char sound_resource_name_00750b38[14] = "backfire2_ext";
char sound_resource_name_00750b48[14] = "backfire3_ext";
char sound_resource_name_00750b58[14] = "backfire4_ext";
char sound_resource_name_00750b68[10] = "blimp_cam";
char sound_resource_name_00750b90[6] = "SOUND";
char sound_resource_name_00750b98[5] = ".wav";
char sound_resource_name_00750ba0[6] = "GSYEK";
char sound_resource_name_00750ba8[6] = "GSYER";
char sound_resource_name_00750bb0[6] = "GSYEA";
char sound_resource_name_00750bb8[5] = ".ogg";
char sound_resource_name_00750bc0[6] = "GSYEB";
char sound_resource_name_00750bc8[6] = "GSYEJ";
char sound_resource_name_00750bd0[9] = "gsye.wav";

}
