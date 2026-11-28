#include "../core/x87_trig.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace nr::graphics {

using Initializer = void (__cdecl*)();
extern "C" {
void __cdecl rendserv_initialize_module_1002971f(const volatile Initializer*, const volatile Initializer*);
void __cdecl rendserv_descriptor_cache_init_10005010();
void __cdecl rendserv_descriptor_cache_noop_init_100052a0();
void __cdecl rendserv_init_draw_color_100064a0();
void __cdecl rendserv_init_gdi_state_1000a4b0();
void __cdecl rendserv_register_infinite_light_descriptor_1000c360();
void __cdecl rendserv_register_point_light_descriptor_1000c3a0();
void __cdecl rendserv_startup_name_tree_init_1000cb40();
void __cdecl rendserv_initialize_exit_guard_1000e070();
void __cdecl rendserv_register_portal_descriptor_1000f5f0();
void __cdecl rendserv_device_init_1000f9e0();
void __cdecl rendserv_frame_history_init_1000fa20();
void __cdecl rendserv_register_group_descriptor_10010160();
void __cdecl rendserv_register_transform_descriptor_100101a0();
void __cdecl rendserv_register_lod_switch_descriptor_100101e0();
void __cdecl rendserv_register_state_switch_descriptor_10010220();
void __cdecl rendserv_register_tso_descriptor_10010260();
void __cdecl rendserv_register_tso_reference_descriptor_100102a0();
void __cdecl rendserv_register_animated_transform_descriptor_100102e0();
void __cdecl rendserv_register_billboard_descriptor_10010320();
void __cdecl rendserv_register_self_lighting_descriptor_10010360();
void __cdecl rendserv_register_app_node_descriptor_100103a0();
void __cdecl rendserv_initialize_lod_switch_cache_100103e0();
void __cdecl rendserv_initialize_state_switch_cache_10010440();
void __cdecl rendserv_default_provider_init_100104a0();
void __cdecl rendserv_register_scene_exit_10013fb0();
void __cdecl rendserv_register_shape_descriptor_10014bc0();
void __cdecl rendserv_register_appearance_descriptor_10014c00();
void __cdecl rendserv_register_plain_vertex_list_descriptor_10014c40();
void __cdecl rendserv_register_spanning_vertex_list_descriptor_10014c80();
void __cdecl rendserv_register_region_morph_vertex_list_descriptor_10014cc0();
void __cdecl rendserv_register_geometry_descriptor_10014d00();
void __cdecl rendserv_register_tri_strip_descriptor_10014d40();
void __cdecl rendserv_register_tri_fan_descriptor_10014d80();
void __cdecl rendserv_register_tri_list_descriptor_10014dc0();
void __cdecl rendserv_register_empty_descriptor_10014e00();
void __cdecl rendserv_appearance_cache_init_10014e40();
void __cdecl rendserv_empty_descriptor_init_10016ca0();
void __cdecl rendserv_pixel_assets_init_10017cc0();
void __cdecl rendserv_pixel_packet_init_10019070();
void __cdecl rendserv_sun_sample_profile_init_100199f0();
void __cdecl rendserv_rgb565_init_1001a0b0();
void __cdecl rendserv_bgra32_init_1001a0d0();
void __cdecl rendserv_xrgb1555_init_1001a0f0();
void __cdecl rendserv_bgr24_init_1001a110();
void __cdecl rendserv_texture_descriptor_init_1001a8e0();
void __cdecl rendserv_asset_init_1001a920();
void __cdecl rendserv_asset_cache_init_1001aa10();
void __cdecl rendserv_asset_key_init_1001b120();
void __cdecl rendserv_register_track_descriptor_1001bcf0();
void __cdecl rendserv_register_segment_descriptor_1001bd30();
void __cdecl rendserv_register_track_detail_descriptor_1001bd70();
void __cdecl rendserv_initialize_exit_guard_10022fc5();
void __cdecl rendserv_sun_fx_init_10025140();
void __cdecl rendserv_initialize_scene_auxiliary_10025190();
void __cdecl rendserv_register_scene_exit_10026ca0();
void __cdecl rendserv_copy_startup_word_10027ea0();
}

namespace {

// First initializer slot in each five-ratio run at 10038000.
constexpr std::uint8_t first_slots[]{2, 7, 14, 19, 25, 30, 35, 40, 46, 55, 60,
                                    66, 73, 92, 109, 114, 122, 131, 140, 149, 154, 159};
constexpr std::size_t group_count = sizeof first_slots;
constexpr std::size_t ratio_count = 5;

constexpr auto make_slot_index() {
    std::array<std::uint8_t, 168> indices{};
    for (std::size_t group = 0; group < group_count; ++group)
        for (std::size_t ratio = 0; ratio < ratio_count; ++ratio)
            indices[first_slots[group] + ratio] = static_cast<std::uint8_t>(group * ratio_count + ratio + 1);
    return indices;
}
constexpr auto ratio_slot_index = make_slot_index();

// Exact binary32 operands from the 22 native constant blocks.
constexpr float numerators[]{5280.0f, 1.0f, 1.0f, 1.0f, 1.0f};
constexpr float denominators[]{0x1.a3d70ap+1f, 0.75f, 0x1.90a3d8p+2f, 0x1.68db8cp-2f, 175.0f};

} // namespace

float rendserv_inverse_gamma_100421a8;
// The other destinations have no observed readers. Keep each store independent.
float rendserv_startup_ratios[group_count * ratio_count];

extern "C" void __cdecl rendserv_initialize_inverse_gamma_10001800() {
    const long double ratio = 1.0L / 0x1.19999ap+1f; // 100341E0
    nr2003::core::binding_store_float(&rendserv_inverse_gamma_100421a8, ratio);
}

namespace {
void store_ratio(std::size_t index) {
    const auto operand = index % ratio_count;
    const auto ratio = static_cast<long double>(numerators[operand]) / denominators[operand];
    nr2003::core::binding_store_float(&rendserv_startup_ratios[index], ratio);
}

template<std::size_t slot>
void __cdecl initialize_ratio_cell() {
    store_ratio(ratio_slot_index[slot] - 1);
}

template<std::size_t slot>
constexpr Initializer ratio_cell() {
    if constexpr (ratio_slot_index[slot]) return initialize_ratio_cell<slot>;
    return nullptr;
}

template<std::size_t... slots>
constexpr auto make_initializers(std::index_sequence<slots...>) {
    std::array<Initializer, sizeof...(slots)> cells{ratio_cell<slots>()...};
    cells[1] = rendserv_initialize_inverse_gamma_10001800;
    cells[12] = rendserv_descriptor_cache_init_10005010;
    cells[13] = rendserv_descriptor_cache_noop_init_100052a0;
    cells[24] = rendserv_init_draw_color_100064a0;
    cells[45] = rendserv_init_gdi_state_1000a4b0;
    // 1000C350 and 1000C390 jump to the light registration bodies.
    cells[51] = rendserv_register_infinite_light_descriptor_1000c360;
    cells[52] = rendserv_register_point_light_descriptor_1000c3a0;
    cells[53] = rendserv_startup_name_tree_init_1000cb40;
    cells[54] = rendserv_initialize_exit_guard_1000e070;
    cells[65] = rendserv_register_portal_descriptor_1000f5f0;
    cells[71] = rendserv_device_init_1000f9e0;
    cells[72] = rendserv_frame_history_init_1000fa20;
    cells[78] = rendserv_register_group_descriptor_10010160;
    cells[79] = rendserv_register_transform_descriptor_100101a0;
    cells[80] = rendserv_register_lod_switch_descriptor_100101e0;
    cells[81] = rendserv_register_state_switch_descriptor_10010220;
    cells[82] = rendserv_register_tso_descriptor_10010260;
    cells[83] = rendserv_register_tso_reference_descriptor_100102a0;
    cells[84] = rendserv_register_animated_transform_descriptor_100102e0;
    cells[85] = rendserv_register_billboard_descriptor_10010320;
    cells[86] = rendserv_register_self_lighting_descriptor_10010360;
    cells[87] = rendserv_register_app_node_descriptor_100103a0;
    cells[88] = rendserv_initialize_lod_switch_cache_100103e0;
    cells[89] = rendserv_initialize_state_switch_cache_10010440;
    cells[90] = rendserv_default_provider_init_100104a0;
    cells[91] = rendserv_register_scene_exit_10013fb0;
    cells[97] = rendserv_register_shape_descriptor_10014bc0;
    cells[98] = rendserv_register_appearance_descriptor_10014c00;
    cells[99] = rendserv_register_plain_vertex_list_descriptor_10014c40;
    cells[100] = rendserv_register_spanning_vertex_list_descriptor_10014c80;
    cells[101] = rendserv_register_region_morph_vertex_list_descriptor_10014cc0;
    cells[102] = rendserv_register_geometry_descriptor_10014d00;
    cells[103] = rendserv_register_tri_strip_descriptor_10014d40;
    cells[104] = rendserv_register_tri_fan_descriptor_10014d80;
    cells[105] = rendserv_register_tri_list_descriptor_10014dc0;
    cells[106] = rendserv_register_empty_descriptor_10014e00;
    cells[107] = rendserv_appearance_cache_init_10014e40;
    cells[108] = rendserv_empty_descriptor_init_10016ca0;
    cells[119] = rendserv_pixel_assets_init_10017cc0;
    cells[120] = rendserv_pixel_packet_init_10019070;
    cells[121] = rendserv_sun_sample_profile_init_100199f0;
    cells[127] = rendserv_rgb565_init_1001a0b0;
    cells[128] = rendserv_bgra32_init_1001a0d0;
    cells[129] = rendserv_xrgb1555_init_1001a0f0;
    cells[130] = rendserv_bgr24_init_1001a110;
    cells[136] = rendserv_texture_descriptor_init_1001a8e0;
    cells[137] = rendserv_asset_init_1001a920;
    cells[138] = rendserv_asset_cache_init_1001aa10;
    cells[139] = rendserv_asset_key_init_1001b120;
    cells[145] = rendserv_register_track_descriptor_1001bcf0;
    cells[146] = rendserv_register_segment_descriptor_1001bd30;
    cells[147] = rendserv_register_track_detail_descriptor_1001bd70;
    cells[148] = rendserv_initialize_exit_guard_10022fc5;
    cells[164] = rendserv_sun_fx_init_10025140;
    cells[165] = rendserv_initialize_scene_auxiliary_10025190;
    cells[166] = rendserv_register_scene_exit_10026ca0;
    cells[167] = rendserv_copy_startup_word_10027ea0;
    return cells;
}

constexpr auto initializers_10038000 = make_initializers(std::make_index_sequence<ratio_slot_index.size()>{});
static_assert([] {
    if (initializers_10038000.front()) return false;
    for (std::size_t i = 1; i < initializers_10038000.size(); ++i)
        if (!initializers_10038000[i]) return false;
    return true;
}());
} // namespace

extern "C" void __cdecl rendserv_initialize_full_module() {
    const auto* first = initializers_10038000.data();
    rendserv_initialize_module_1002971f(first, first + initializers_10038000.size());
}

// Only handles the recovered ratio entries, not the other initializer slots.
extern "C" bool __cdecl rendserv_initialize_startup_ratio(std::uint32_t slot) {
    if (slot == 1) {
        rendserv_initialize_inverse_gamma_10001800();
        return true;
    }
    if (slot >= ratio_slot_index.size()) return false;
    const auto index = ratio_slot_index[slot];
    if (!index) return false;
    store_ratio(index - 1);
    return true;
}

} // namespace nr::graphics
