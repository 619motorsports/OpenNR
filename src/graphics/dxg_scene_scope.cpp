#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"
#include "dxg_scene_effect.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <intrin.h>
#include <new>

#pragma STDC FENV_ACCESS ON

NR_ASSERT_X87_80();

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr::graphics {

using Byte = std::uint8_t;
using Word = std::uint32_t;

// The wrappers retain their existing link signature. Traversal uses a different native object.
void __fastcall traverse_dxg_scene_10055d50(DxgSceneEffect*, void*, Word, Word);
extern const void* const scene_base_methods_1009abb0[5];
struct TextureConfig;
struct DeviceConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern volatile DeviceConfig dxg_device_config_100b6138;
extern void* volatile dxg_scene_render_state_100aaf3c;
extern void* volatile dxg_active_appearance_100b6bd8;
extern volatile Word dxg_appearance_pass_100aac9c;
extern volatile Word dxg_vertex_packed_color_100aaca0;
extern volatile Byte dxg_scene_vertex_mode_100b6be0;
extern void* volatile dxg_active_scene_100c5894;
extern volatile DxgSceneEffect dxg_scene_effect_100c57b8;
extern volatile Word dxg_draw_mask_100b6bd0;
extern volatile Word dxg_scene_draw_mask_100b6bd4;

void __fastcall dxg_scene_set_settings_10038ca0(DxgSceneEffect*, void*, const Byte*);
void __fastcall dxg_scene_prepare_10038d00(DxgSceneEffect*);
void __fastcall dxg_scene_compute_strength_10038fc0(DxgSceneEffect*, void*, const DxgSceneVector*);
void __fastcall dxg_scene_measure_1003a390(DxgSceneEffect*);
void __fastcall dxg_scene_draw_1003ad50(DxgSceneEffect*);
void __fastcall dxg_scene_draw_mask_1003a100(DxgSceneEffect*);
void __cdecl set_dxg_clock_rate_10026f40(Word);
std::int32_t __cdecl dxg_configured_stage_limit_100b5c20();
Byte __fastcall portal_bounds_visible_10053b60(const void*, void*, const Byte*);
void __fastcall push_dxg_scene_scope_100544c0(void*, void*, const float*, const float*);
void __fastcall pop_dxg_scene_scope_10054510(void*);
std::int32_t __fastcall get_dxg_transform_1000bc40(DxgRenderer*, void*, Word, float*);
std::int32_t __fastcall set_dxg_transform_1000bcba(DxgRenderer*, void*, Word, const float*);
std::int32_t __fastcall multiply_dxg_transform_1000bd55(DxgRenderer*, void*, Word, const float*);
std::int64_t __cdecl truncate_10085ce4(long double);
std::int32_t __cdecl dxg_crt_atexit_10085ca3(void (__cdecl*)());
void __cdecl dxg_empty_exit_callback_10027a00();
void __cdecl reset_dxg_texture_binding_1003bd60(int);
void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, Word, Word);
void __cdecl cache_dxg_texture_address_1003bec0(Word, Word, Word);
void __cdecl dxg_scene_rotation_matrix_100609c0(float*, float, float, float);
extern void* volatile dxg_device_buffers_100b6ac4[4];
extern volatile Byte dxg_vertex_projection_override_100b6bbc;
extern volatile Word dxg_bump_env_map_technique_100aaab4;
Byte __cdecl lock_dxg_batch_vertices_10052e90(Word, Word, Byte, Word);
Byte __cdecl lock_dxg_batch_indices_10052fd0(Word);
Byte __cdecl draw_dxg_batch_indexed_100530c0(Word, Word, Word);
extern Byte* dxg_device_cache_head_100c56ac;
extern Byte* dxg_device_cache_head_100c4e88;
extern Byte* dxg_batch_vertex_data_100c4e84;
extern Byte* dxg_batch_index_data_100c4e8c;
extern Word dxg_batch_vertex_count_100c3270;
extern Word dxg_batch_index_count_100c56a8;

#pragma pack(push, 1)
struct DxgTraversalLink {
    Word color;
    DxgTraversalLink* parent;
    DxgTraversalLink* left;
    DxgTraversalLink* right;
};
struct DxgTraversalNode {
    DxgTraversalLink link;
    Byte* item;
};
struct DxgTraversalQueue {
    Word count;
    DxgTraversalLink end;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(DxgTraversalNode) == 0x14 && sizeof(DxgTraversalQueue) == 0x14), "");

constexpr Word kTraversalPoolStorageBytes = 0x14000u; // 4096 nodes (4x stock 0x5000 = 1024)

struct DxgTraversalPool {
    alignas(16) Byte storage[kTraversalPoolStorageBytes];
    DxgTraversalNode* volatile free;
    Byte* start;
    Word size, stride;
};
NR_ASSERT_LAYOUT_32((offsetof(DxgTraversalPool, free) == kTraversalPoolStorageBytes), "");

// Direct native boundaries. The unused fastcall register is not a stack word.
void __fastcall dxg_traversal_lighting_1005a2d0(Byte*, void*, float*, volatile float*, volatile float*);
void __fastcall dxg_traversal_update_time_1005d530(Byte*);
void __fastcall dxg_traversal_update_view_1005d360(Byte*);
DxgTraversalLink* __fastcall dxg_traversal_leftmost_10013ca0(DxgTraversalLink*);
DxgTraversalLink* __fastcall dxg_traversal_next_10007440(DxgTraversalLink*);
Byte* __cdecl dxg_traversal_pool_storage_100600b0();
DxgTraversalNode* __fastcall dxg_traversal_take_node_10014060(DxgTraversalNode* volatile*, void*, Word, Word,
                                                           const char*);
DxgTraversalNode* __fastcall dxg_traversal_init_node_10007730(DxgTraversalNode*);
void __fastcall dxg_traversal_rotate_left_1005d8d0(DxgTraversalLink*);
void __fastcall dxg_traversal_rotate_right_1005d910(DxgTraversalLink*);
DxgTraversalLink** __fastcall dxg_traversal_queue_end_100282c0(DxgTraversalQueue*, void*, DxgTraversalLink**);
Byte __fastcall dxg_traversal_test_split_10053cb0(void*, void*, const Byte*, Byte*);
void __fastcall dxg_traversal_queue_1005a0d0(DxgTraversalQueue*, void*, Byte*);
void __fastcall dxg_traversal_split_1005fc10(Byte*, void*, DxgTraversalQueue*);
void __fastcall dxg_traversal_queue_10059ec0(DxgTraversalQueue*, void*, Byte*);
void __fastcall dxg_traversal_split_1005fce0(Byte*, void*, DxgTraversalQueue*);
void __fastcall dxg_traversal_prepare_item_1005a4f0(Byte*, void*, Byte*);
Byte __fastcall dxg_traversal_begin_top_view_100581e0(Byte*);
std::int32_t __fastcall dxg_traversal_begin_target_1000d5c2(DxgRenderer*);
void __fastcall dxg_traversal_target_primary_10055b50(Byte*, void*, Byte, float*, Byte**, Byte**);
void __fastcall dxg_traversal_target_queue_100557c0(Byte*, void*, DxgTraversalQueue*, Byte, float*, Byte**, Byte**);
std::int32_t __fastcall dxg_traversal_end_target_1000d5fd(DxgRenderer*);
void __fastcall dxg_traversal_prepare_visibility_10027340(Byte*, void*, Byte*);
void __fastcall dxg_traversal_draw_first_10027210(Byte*);
void __fastcall dxg_traversal_draw_second_10027150(Byte*);
void __fastcall dxg_traversal_effect_enter_10022320(Byte*, void*, void*);
void __fastcall dxg_traversal_effect_leave_100223b0(Byte*);
void __fastcall dxg_traversal_draw_primary_10055430(Byte*, void*, Byte, Byte, Byte, float, float);
void __cdecl dxg_traversal_set_pass_10051410(Byte);
void __fastcall dxg_traversal_draw_item_10051460(Byte*);
void __cdecl dxg_traversal_flush_1004d1f0(Word, Byte);
// Geometry and CPU-dispatched math boundaries, identified by native entry VA.
void __cdecl dxg_traversal_draw_bump_vertices_10051e40(Byte*, Word);
void __cdecl dxg_traversal_draw_bump_vertices_10052760(Byte*, Word);
void __cdecl dxg_traversal_finish_materials_100509b0(Word, Word, Byte);
void __stdcall dxg_traversal_multiply_matrix_10062724(float*, const float*, const float*);
void __cdecl dxg_scene_transform_direction_100607c0(DxgSceneVector*, const float*, const DxgSceneVector*);
void __stdcall dxg_traversal_roll_matrix_10063220(float*, float);
void __fastcall dxg_traversal_save_projection_10059e40(Byte*, void*, float);
void __fastcall dxg_traversal_prepare_extra_100592b0(Byte*);
void __cdecl dxg_traversal_begin_split_10051a40();
void __fastcall dxg_traversal_draw_split_10051b50(Byte*);
void __fastcall dxg_traversal_split_1005fdb0(Byte*, void*, Byte*);
void __cdecl dxg_traversal_begin_split_10051c40();
void __fastcall dxg_traversal_draw_split_10051d50(Byte*);
void __fastcall dxg_traversal_split_1005fe70(Byte*, void*, Byte*);
void __fastcall dxg_traversal_draw_extra_100342c0(Byte*);
void __fastcall dxg_traversal_extra_queue_100593f0(Byte*, void*, float*, volatile float*, volatile float*,
                                                DxgTraversalQueue*, Word);
void __fastcall dxg_traversal_restore_projection_10059ea0(Byte*);
void __cdecl dxg_traversal_finish_lighting_10054e50();
void __fastcall dxg_traversal_draw_queue_10054ed0(Byte*, void*, DxgTraversalQueue*, Byte);
void __fastcall dxg_traversal_draw_detail_10054fc0(Byte*, void*, Byte);
void __fastcall dxg_traversal_draw_item_100515d0(Byte*);
void __fastcall dxg_traversal_draw_queue_10055130(Byte*, void*, DxgTraversalQueue*, Byte, Byte, Byte);
DxgTraversalLink* __fastcall dxg_traversal_rightmost_1005d8b0(DxgTraversalLink*);
DxgTraversalLink* __fastcall dxg_traversal_previous_1004a650(DxgTraversalLink*);
void __fastcall dxg_traversal_draw_item_100518f0(Byte*);
Byte __cdecl dxg_traversal_capability_10006400();
void __fastcall dxg_traversal_draw_overlay_100556e0(Byte*, void*, DxgTraversalQueue*, Byte);
void __fastcall dxg_traversal_draw_overlay_10055a90(Byte*, void*, Byte);
void __fastcall dxg_traversal_prepare_final_100117a0(Byte*);
void __fastcall dxg_traversal_draw_final_100119a0(Byte*, void*, Byte*);
void __fastcall dxg_final_draw_leaf_10011dd0(Byte*);
void __fastcall dxg_final_draw_sorted_10012830(Byte*, void*, DxgTraversalQueue*);
void __fastcall dxg_final_draw_records_10012e30(Byte*, void*, Byte*, const Byte*);
void __fastcall dxg_traversal_free_branch_1005f8e0(DxgTraversalQueue*, void*, DxgTraversalLink*);
void __fastcall dxg_traversal_free_branch_1005f630(DxgTraversalQueue*, void*, DxgTraversalLink*);
void __fastcall dxg_traversal_free_branch_1005f740(DxgTraversalQueue*, void*, DxgTraversalLink*);
Byte* __fastcall dxg_traversal_init_pool_100141b0(Byte*);
DxgTraversalNode* volatile* __fastcall dxg_traversal_init_pool_10060380(DxgTraversalNode* volatile*, void*, Byte*,
                                                                       Word);
void __cdecl dxg_traversal_finish_top_view_1004c620();
void __cdecl dxg_traversal_appearance_callback_10054cf0();

void* volatile dxg_scene_view_100c589c;
void* volatile dxg_scene_scope_100c58a4;
volatile std::uint8_t dxg_scene_scope_flag_100c58a8;
volatile float dxg_traversal_distance_scale_100ab14c = 1.f;
volatile float dxg_traversal_depth_scale_100ab150 = 1.f;
volatile Byte dxg_traversal_distance_enabled_100ab154 = 1;
volatile Byte dxg_related_instance_lighting_100ab158 = 1;
volatile Byte dxg_traversal_light_enabled_100ab159 = 1;
volatile float dxg_traversal_light_color_100ab15c[3]{1.f, 1.f, 1.f};
volatile Byte dxg_traversal_scene_light_100ab168 = 1;
volatile float dxg_traversal_fog_color_100ab184[3]{1.f, 1.f, 1.f};
volatile Byte dxg_traversal_transition_guard_100ab190 = 1;
volatile Byte dxg_traversal_extra_enabled_100ab191 = 1;
void (__cdecl* volatile dxg_traversal_appearance_callback_100b6bdc)();
volatile Word dxg_traversal_vertex_phase_100b6be4;
volatile float dxg_traversal_light_100c56d0[3];
alignas(4) volatile Word dxg_directional_light_100c56f0[26];
volatile float dxg_traversal_light_100c5758[3];
Byte dxg_traversal_effect_settings_100c576c[33];
Byte dxg_traversal_pending_settings_100c5790[33];
volatile Byte dxg_traversal_effect_dirty_100c5898;
volatile Byte dxg_traversal_effect_mask_100c5899;
volatile float dxg_traversal_view_threshold_100c58ac;
volatile Byte dxg_traversal_primary_mode_100c58b0;
volatile Word dxg_traversal_pass_100c58b4;
volatile Byte dxg_traversal_pass_flag_100c58b8;
volatile Word dxg_saved_light_color_100ab16c[3]{0x3f800000, 0x3f800000, 0x3f800000};
volatile Word dxg_saved_self_light_color_100ab178[3]{0x3f800000, 0x3f800000, 0x3f800000};
Byte* volatile dxg_traversal_child_packet_100b6bf0;
volatile Word dxg_saved_light_100c56e0[3];
volatile Word dxg_saved_draw_mask_100c57b4;
volatile Word dxg_saved_light_100c587c[3];

volatile Byte dxg_traversal_bump_enabled_100ab140 = 1;
float dxg_traversal_bump_rotation_100ba0f0[9];
volatile Word dxg_traversal_material_cache_100c3218;
Byte* volatile dxg_traversal_plain_head_100c321c;
Byte* volatile dxg_traversal_plain_tail_100c3220;
Byte* volatile dxg_traversal_texture_head_100c3224;
volatile Byte dxg_traversal_rotation_ready_100c322c;
volatile Word dxg_traversal_bump_cache_100c3230;
Byte* volatile dxg_traversal_bump_texture_100c3234;
Byte* volatile dxg_traversal_bump_texture_100c3238;
volatile Word dxg_traversal_bump_batch_100c323c;
volatile Word dxg_traversal_bump_count_100c3240;
volatile Word dxg_traversal_bump_count_100c3244;
volatile Word dxg_traversal_bump_cache_100c3248;
volatile Word dxg_traversal_bump_cache_100c324c;
Byte* volatile dxg_traversal_bump_material_100c3250;
volatile Byte dxg_traversal_bump_effect_active_100c3254;

// Shared by the strip and deferred material draws, including the bump paths.
alignas(16) Byte dxg_traversal_material_vertices_100bc330[192 * 0x2c];
alignas(4) std::uint16_t dxg_traversal_material_indices_100c2b98[448];
Word dxg_traversal_material_weights_100c2f18[192];
Word dxg_traversal_material_lane_100ab148 = 0x20;
const Byte* dxg_traversal_front_polygons_100c2998[128];
const Byte* dxg_traversal_front_passes_100b9ce8[128];
const Byte* dxg_traversal_back_polygons_100ba118[128];
const Byte* dxg_traversal_back_passes_100b9ee8[128];

Byte* volatile dxg_view_cache_slots_100ba320[2048];
volatile std::int32_t dxg_view_cache_count_100bc320;

volatile Byte dxg_traversal_pool_guard_100cd10d;
volatile Byte dxg_traversal_pool_guard_100d2130;
volatile Byte dxg_traversal_pool_guard_100d7150;
DxgTraversalPool dxg_traversal_pool_100cd120;
DxgTraversalPool dxg_traversal_pool_100d2140;
DxgTraversalPool dxg_traversal_pool_100d7160;
volatile Byte dxg_final_pool_guard_100dc496;
DxgTraversalPool dxg_final_pool_100dc4a0;

volatile float dxg_final_scale_x_100a7c30 = 1.f;
volatile float dxg_final_scale_y_100a7c34 = 1.f;
volatile float dxg_final_width_100a7c38 = 1.f;
volatile float dxg_final_height_100a7c3c = 1.f;
volatile float dxg_final_half_width_100a7c40 = 1.f;
volatile float dxg_final_half_height_100a7c44 = 1.f;
volatile float dxg_final_near_100a7c48 = 0.5f;
volatile float dxg_final_far_100a7c4c = 1.f;
volatile float dxg_final_left_100b5bdc;
volatile float dxg_final_top_100b5be0;
const Byte* volatile dxg_final_matrix_100b5be4;

struct DxgFinalScreenVertex {
    float x, y, z, rhw;
    Word diffuse, specular;
    float u, v;
};
NR_ASSERT_LAYOUT_32((sizeof(DxgFinalScreenVertex) == 0x20), "");
DxgFinalScreenVertex dxg_final_screen_vertices_100b5ae0[4];

struct DxgFinalWorldVertex { float x, y, z; Word diffuse; float u, v; };
NR_ASSERT_LAYOUT_32((sizeof(DxgFinalWorldVertex) == 0x18), "");
struct DxgFinalBatchScratch {
    Word unused;
    std::uint16_t indices[6];
    Word padding;
    DxgFinalWorldVertex vertices[4];
};
NR_ASSERT_LAYOUT_32((offsetof(DxgFinalBatchScratch, vertices) == 0x14), "");
DxgFinalBatchScratch dxg_final_batch_100b5b64;

namespace {

using Table = const void* const*;
float savedProjection_100c5838[16];

struct SceneScope {
    alignas(4) Byte storage[0x20b4];
};

NR_ASSERT_LAYOUT_32((sizeof(SceneScope) == 0x20b4), "");

template<class T>
T read(const Byte* source) {
    T value;
    std::memcpy(&value, source, sizeof(value));
    return value;
}

template<class T>
void write(Byte* destination, T value) {
    std::memcpy(destination, &value, sizeof(value));
}

void stamp_planes(Byte* destination, unsigned count, Table table) {
    for (unsigned i = 0; i < count; ++i) write(destination + i * 0x14, table);
}

// 1005D880. Leave the plane coefficients for the caller.
void initialize_tile_1005d880(Byte* tile) {
    stamp_planes(tile + 0x60, 6, scene_base_methods_1009abb0 + 2);
    stamp_planes(tile + 0xd8, 2, scene_base_methods_1009abb0 + 3);
}

void initialize_scope_tiles(SceneScope& scope) {
    stamp_planes(scope.storage + 4, 2, scene_base_methods_1009abb0 + 3);
    for (unsigned i = 0; i < 32; ++i) initialize_tile_1005d880(scope.storage + 0x32 + i * 0x100);
}

void initialize_scope_planes(SceneScope& scope) {
    stamp_planes(scope.storage + 0x2036, 6, scene_base_methods_1009abb0 + 2);
    write(scope.storage + 0x2032, Word{0});
}

void finish_scope_header(SceneScope& scope) {
    write(scope.storage + 0x20ae, std::uint16_t{0xffff});
    scope.storage[0x20b0] = 0;
    write(scope.storage, scene_base_methods_1009abb0 + 1);
}

void draw_scope(DxgSceneEffect* scene, void* view_owner) {
    SceneScope scope;
    initialize_scope_tiles(scope);
    initialize_scope_planes(scope);
    dxg_scene_scope_100c58a4 = scope.storage;
    finish_scope_header(scope);
    dxg_scene_view_100c589c = view_owner ? static_cast<Byte*>(view_owner) + 4 : nullptr;
    dxg_scene_scope_flag_100c58a8 = 1;
    traverse_dxg_scene_10055d50(scene, nullptr, 0, 1);
    dxg_scene_scope_flag_100c58a8 = 0;
    dxg_scene_view_100c589c = nullptr;
    dxg_scene_scope_100c58a4 = nullptr;
}

long double product(const Byte* first, const Byte* second) {
    return static_cast<long double>(read<float>(first)) * read<float>(second);
}

// 10060860. Use a temporary only when output and input start at the same address.
void transform_plane_normal_10060860(Byte* output, const Byte* basis, const Byte* input) {
    Byte temporary[12];
    auto* destination = output == input ? temporary : output;
    const auto z0 = product(basis + 24, input + 8);
    const auto y0 = product(basis + 12, input + 4);
    const auto yz0 = z0 + y0;
    const auto x0 = product(basis, input);
    write(destination, static_cast<float>(yz0 + x0));
    for (unsigned lane = 4; lane <= 8; lane += 4) {
        const auto x = product(basis + lane, input);
        const auto z = product(basis + lane + 24, input + 8);
        const auto xz = x + z;
        const auto y = product(basis + lane + 12, input + 4);
        write(destination + lane, static_cast<float>(xz + y));
    }
    if (output == input) std::memcpy(output, temporary, sizeof(temporary));
}

void transform_plane(Byte* output, const Byte* input, const Byte* transform) {
    transform_plane_normal_10060860(output + 4, transform, input + 4);
    const auto z = product(transform + 0x2c, input + 0x0c);
    const auto y = product(transform + 0x28, input + 8);
    const auto yz = z + y;
    const auto x = product(transform + 0x24, input + 4);
    write(output + 0x10, static_cast<float>((yz + x) + read<float>(input + 0x10)));
}

// 10054680 calls 100605F0 and 100607C0 for each of the two transforms.
void compose_tile_transform(Byte* output, const Byte* parent, const Byte* rotation, const Byte* translation) {
    Byte temporary[0x24];
    auto* const basis = output == parent || output == rotation ? temporary : output;
    for (unsigned row = 0; row != 0x24; row += 0x0c) {
        for (unsigned column = 0; column != 0x0c; column += 4) {
            const auto z = product(parent + row + 8, rotation + column + 0x18);
            const auto y = product(parent + row + 4, rotation + column + 0x0c);
            const auto zy = z + y;
            const auto x = product(parent + row, rotation + column);
            write(basis + row + column, static_cast<float>(zy + x));
        }
    }
    if (basis != output) std::memcpy(output, basis, sizeof(temporary));

    const auto x = [&](unsigned row) { return product(parent + row, translation); };
    const auto y = [&](unsigned row) { return product(parent + row + 4, translation + 4); };
    const auto z = [&](unsigned row) { return product(parent + row + 8, translation + 8); };
    const auto x_y = y(0);
    const auto x_z = z(0);
    const auto x_yz = x_y + x_z;
    const auto move_x = static_cast<float>(x_yz + x(0));
    const auto move = [&](unsigned row) {
        const auto a = y(row);
        const auto b = x(row);
        const auto ab = a + b;
        return static_cast<float>(ab + z(row));
    };
    const auto move_y = move(0x0c);
    const auto move_z = move(0x18);
    const auto out_x = static_cast<long double>(move_x) + read<float>(parent + 0x24);
    const auto out_y = static_cast<long double>(move_y) + read<float>(parent + 0x28);
    const auto out_z = static_cast<long double>(move_z) + read<float>(parent + 0x2c);
    write(output + 0x24, static_cast<float>(out_x));
    write(output + 0x28, static_cast<float>(out_y));
    write(output + 0x2c, static_cast<float>(out_z));
}

void call_tile_plane(Byte* receiver, unsigned slot, const Byte* input, const Byte* tile) {
    using Method = void (__thiscall*)(Byte*, const Byte*, const Byte*);
    const auto method = read<Method>(reinterpret_cast<const Byte*>(read<Table>(receiver)) + slot);
    method(receiver, input, tile);
}

Byte* scope_tile(Byte* scope) {
    const auto depth = read<std::int16_t>(scope + 0x20ae);
    return reinterpret_cast<Byte*>(reinterpret_cast<std::uintptr_t>(scope) + 0x32 + depth * 0x100);
}

using SignedWord = std::int32_t;

// The traversal receiver is not the flare effect, nor an individual compiled Scene.
struct TraversalScene {
    Byte* bytes;

    template<class T> T field(unsigned offset) const { return read<T>(bytes + offset); }
    Byte* branch(unsigned offset) const { return field<Byte*>(offset); }
    Byte lighting() const { return bytes[0x24039]; }
    DxgTraversalQueue* queue(unsigned offset) const {
        return reinterpret_cast<DxgTraversalQueue*>(bytes + offset);
    }
};

struct TraversalQueues {
    DxgTraversalQueue* primary;
    DxgTraversalQueue* secondary;
    DxgTraversalQueue* late;
};

template<class Result, class... Args>
auto member(void* receiver, unsigned slot) {
    using Call = Result (__thiscall*)(void*, Args...);
    return read<Call>(read<const Byte*>(static_cast<const Byte*>(receiver)) + slot);
}

template<class Result = void, class... Args>
Result call_member(void* receiver, unsigned slot, Args... args) {
    return member<Result, Args...>(receiver, slot)(receiver, args...);
}

void set_render_state(Word state, Word value) {
    call_member<SignedWord>(dxg_scene_render_state_100aaf3c, 8, state, value);
}

void set_render_light(Word value) {
    call_member<SignedWord>(dxg_scene_render_state_100aaf3c, 0x18, value);
}

struct ClearRect { Word left, top, right, bottom; };

void clear_device(Word count, const ClearRect* rect, Word flags, Word color, float depth) {
    const auto* renderer = reinterpret_cast<const Byte*>(dxg_active_renderer_100b5aa0);
    const auto* context = read<const Byte*>(renderer + 0x96a4);
    auto* device = context ? read<Byte*>(context + 0x32) : nullptr;
    using Clear = SignedWord (__stdcall*)(void*, Word, const ClearRect*, Word, Word, float, Word);
    const auto clear = read<Clear>(read<const Byte*>(device) + 0x90);
    clear(device, count, rect, flags, color, depth, 0);
}

void clear_view(Word flags, float depth) {
    const auto* source = call_member<const Byte*>(dxg_scene_view_100c589c, 0x40);
    const ClearRect rect{read<Word>(source), read<Word>(source + 4),
                         read<Word>(source + 8) + 1u, read<Word>(source + 12) + 1u};
    clear_device(1, &rect, flags, 0, depth);
}

template<class Config>
Byte config_byte(const volatile Config& config, unsigned offset) {
    return reinterpret_cast<const volatile Byte*>(&config)[offset];
}

template<class T, class Config>
T config_word(const volatile Config& config, unsigned offset) {
#pragma pack(push, 1)
    struct PackedWord { T value; };
#pragma pack(pop)
    const auto* bytes = reinterpret_cast<const volatile Byte*>(&config);
    return reinterpret_cast<const volatile PackedWord*>(bytes + offset)->value;
}

Word texture_pass_word() {
    return config_word<Word>(dxg_texture_config_100b5c14, 0x32);
}

bool has_texture_stencil() { return config_byte(dxg_texture_config_100b5c14, 0x36) != 0; }
Byte device_option(unsigned offset) { return config_byte(dxg_device_config_100b6138, offset); }

const Byte* renderer_bytes() {
    return reinterpret_cast<const Byte*>(dxg_active_renderer_100b5aa0);
}

void flush_stage_state(Word stage, Word state, Word value) {
    call_member<SignedWord>(dxg_scene_render_state_100aaf3c, 0x0c, stage, state, value);
}

bool flush_uses_anisotropy() {
    return config_word<Word>(dxg_device_config_100b6138, 0x46) == 2 &&
           config_word<Word>(dxg_device_config_100b6138, 0x2c) > 1;
}

void flush_bump_filters() {
    if (!flush_uses_anisotropy()) return;
    flush_stage_state(0, 0x10, config_word<Word>(dxg_device_config_100b6138, 0x1c));
    flush_stage_state(0, 0x11, config_word<Word>(dxg_device_config_100b6138, 0x20));
}

void flush_wrap_stage(Word stage) {
    flush_stage_state(stage, 0x0d, 1);
    flush_stage_state(stage, 0x0e, 1);
    cache_dxg_texture_address_1003bec0(stage, 1, 1);
}

template<class... Args>
SignedWord flush_bump_effect(unsigned slot, Args... args) {
    auto* effect = dxg_device_buffers_100b6ac4[1];
    using Call = SignedWord (__stdcall*)(void*, Args...);
    return read<Call>(read<const Byte*>(static_cast<const Byte*>(effect)) + slot)(effect, args...);
}

// rend_dxg.dll [10028DA0, 10028F0E).
void upload_flush_bump_constants() {
    if (!dxg_device_buffers_100b6ac4[1]) return;
    float projection[16], world[16], view[16], world_view[16], world_view_project[16], view_project[16];
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, world);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 2, view);
    dxg_traversal_multiply_matrix_10062724(world_view, world, view);
    dxg_traversal_multiply_matrix_10062724(world_view_project, world_view, projection);
    dxg_traversal_multiply_matrix_10062724(view_project, view, projection);
    flush_bump_effect(0x4c, "matViewProject", view_project);
    flush_bump_effect(0x4c, "matWorldView", world_view);
    flush_bump_effect(0x4c, "matWorldViewProject", world_view_project);
    const auto* position = call_member<const float*>(dxg_scene_view_100c589c, 0x20);
    float eye[4]{position[0], position[1], position[2], 1.f};
    flush_bump_effect(0x44, "vecPosition", eye);
    flush_bump_effect(0x4c, "matWorld", world);
    float rotation[16];
    dxg_traversal_roll_matrix_10063220(rotation, read<float>(renderer_bytes() + 0x11));
    flush_bump_effect(0x4c, "envRotate", rotation);
}
}

// rend_dxg.dll [10028C80, 10028D92). A failed Begin does not call End.
Byte __cdecl dxg_begin_item_bump_effect_10028c80(Word no_luminance) {
    if (!dxg_device_buffers_100b6ac4[1]) return 0;
    upload_flush_bump_constants();
    flush_stage_state(0, 0x0d, 1);
    flush_stage_state(0, 0x0e, 1);
    flush_stage_state(1, 0x0d, 1);
    flush_stage_state(1, 0x0e, 1);
    cache_dxg_texture_address_1003bec0(0, 1, 1);
    cache_dxg_texture_address_1003bec0(1, 1, 1);
    flush_bump_filters();
    if (dxg_bump_env_map_technique_100aaab4 != no_luminance) {
        flush_bump_effect(0x2c, no_luminance ? "EMBMNoLum_OnePass" : "EMBMLum_OnePass");
        dxg_bump_env_map_technique_100aaab4 = no_luminance;
    }
    Word passes;
    if (flush_bump_effect(0x7c, &passes, Word{1}) < 0) {
        if (flush_uses_anisotropy()) {
            flush_stage_state(0, 0x10, 3);
            flush_stage_state(0, 0x11, 3);
            flush_stage_state(0, 0x15, config_word<Word>(dxg_device_config_100b6138, 0x2c));
        }
        return 0;
    }
    flush_bump_effect(0x80, Word{0});
    write(reinterpret_cast<Byte*>(dxg_active_renderer_100b5aa0) + 0x35, Word{0});
    return 1;
}

// rend_dxg.dll [10028F10, 10028F6C).
void __cdecl dxg_end_item_bump_effect_10028f10() {
    if (!dxg_device_buffers_100b6ac4[1]) return;
    flush_bump_effect(0x84);
    if (flush_uses_anisotropy()) {
        flush_stage_state(0, 0x10, 3);
        flush_stage_state(0, 0x11, 3);
        flush_stage_state(0, 0x15, config_word<Word>(dxg_device_config_100b6138, 0x2c));
    }
}

namespace {

// rend_dxg.dll [10050180, 1005025B).
void draw_flush_bump_materials(Byte* entry, Word pass) {
    dxg_traversal_bump_batch_100c323c = 0;
    dxg_traversal_bump_count_100c3240 = 0;
    dxg_traversal_bump_count_100c3244 = 0;
    dxg_traversal_bump_cache_100c3248 = 0;
    dxg_traversal_bump_cache_100c3230 = 0;
    dxg_traversal_bump_cache_100c324c = 0;
    bool previous_plain = true;
    if (entry) {
        do {
            auto* const material = read<Byte*>(entry);
            dxg_traversal_bump_material_100c3250 = material;
            auto* const first = read<Byte*>(material + 0x50);
            auto* const second = read<Byte*>(material + 0x38);
            dxg_traversal_bump_texture_100c3234 = first;
            dxg_traversal_bump_texture_100c3238 = second;
            if (first && second) {
                const bool plain = *read<const Byte*>(entry + 0x28) == 0;
                if (plain != previous_plain) {
                    dxg_traversal_bump_cache_100c324c = 0;
                    dxg_traversal_bump_cache_100c3230 = 0;
                }
                previous_plain = plain;
                if (plain) dxg_traversal_draw_bump_vertices_10051e40(entry, pass);
                else dxg_traversal_draw_bump_vertices_10052760(entry, pass);
            }
            entry = read<Byte*>(entry + 0x1c);
        } while (entry);
        if (dxg_traversal_bump_batch_100c323c) draw_dxg_batch_indexed_100530c0(4, 0, ~Word{0});
    }
    const Word second = dxg_traversal_bump_count_100c3244;
    const Word first = dxg_traversal_bump_count_100c3240;
    if (first + second) dxg_traversal_finish_materials_100509b0(first, second, 1);
}

void upload_directional_light(const Byte* renderer, const volatile Word* packet) {
    const auto* context = read<const Byte*>(renderer + 0x96a4);
    auto* device = context ? read<Byte*>(context + 0x32) : nullptr;
    using SetLight = SignedWord (__stdcall*)(void*, Word, const volatile Word*);
    read<SetLight>(read<const Byte*>(device) + 0xb0)(device, 0, packet);
}

void upload_directional_light() {
    upload_directional_light(renderer_bytes(), dxg_directional_light_100c56f0);
}

Byte* queued_item(const DxgTraversalLink* node) {
    return reinterpret_cast<const DxgTraversalNode*>(node)->item;
}

DxgTraversalLink* queue_begin(DxgTraversalQueue* queue) {
    auto* root = queue->end.left;
    return root ? dxg_traversal_leftmost_10013ca0(root) : &queue->end;
}

DxgTraversalLink* leftmost_inline(DxgTraversalLink* node) {
    while (node->left) node = node->left;
    return node;
}

DxgTraversalLink* next_inline(DxgTraversalLink* node) {
    if (node->right) return leftmost_inline(node->right);
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

constexpr unsigned x87_c0 = 0x0100, x87_c2 = 0x0400, x87_c3 = 0x4000;

bool final_depth_precedes(const Byte* item, const Byte* other) {
    const auto depth = static_cast<long double>(read<float>(item + 0x38));
    const auto previous = static_cast<long double>(read<float>(other + 0x38));
    const auto difference = __builtin_fabsl(depth - previous);
    constexpr double close_depth = 0.05000000074505806;
    if (!(difference < close_depth)) {
        float other_depth;
        std::memcpy(&other_depth, other + 0x38, sizeof(other_depth));
        return depth > static_cast<long double>(other_depth);
    }
    return read<Word>(item + 0x3c) > read<Word>(other + 0x3c);
}

void link_traversal_node(DxgTraversalQueue* queue, DxgTraversalLink* link,
                         DxgTraversalLink* parent, bool left) {
    link->parent = parent;
    (left ? parent->left : parent->right) = link;
    link->color = 1;
    while ((parent = link->parent) != &queue->end && parent->color == 1) {
        auto* const grandparent = parent->parent;
        const bool parent_left = parent == grandparent->left;
        auto* const uncle = parent_left ? grandparent->right : grandparent->left;
        if (uncle && uncle->color == 1) {
            parent->color = 0;
            uncle->color = 0;
            link = grandparent;
            link->color = 1;
            continue;
        }
        if (link == (parent_left ? parent->right : parent->left)) {
            link = parent;
            if (parent_left) dxg_traversal_rotate_left_1005d8d0(link);
            else dxg_traversal_rotate_right_1005d910(link);
        }
        link->parent->color = 0;
        auto* const pivot = link->parent->parent;
        pivot->color = 1;
        if (parent_left) dxg_traversal_rotate_right_1005d910(pivot);
        else dxg_traversal_rotate_left_1005d8d0(pivot);
        break;
    }
    queue->end.left->color = 0;
    ++queue->count;
}

} // namespace

namespace {

volatile Byte track_event_allocator_guard_100dc1ad;

void initialize_track_event_allocator_1004aa40() {
    if (!(track_event_allocator_guard_100dc1ad & 1)) {
        track_event_allocator_guard_100dc1ad |= 1;
        dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
    }
}

} // namespace

// 1004A780. Events with equal keys enter the right branch.
void** __fastcall insert_dxg_track_event_1004a780(void* tree, void*, void** output, const void* payload) {
    auto* const queue = static_cast<DxgTraversalQueue*>(tree);
    initialize_track_event_allocator_1004aa40();
    void* storage;
    if (!::_memAlloc(&storage, 0x1c) || !storage) {
        *output = &queue->end;
        return output;
    }
    auto* const link = ::new (storage) DxgTraversalLink{};
    std::memcpy(static_cast<Byte*>(storage) + 0x10, payload, 0xc);
    const auto key = read<double>(static_cast<const Byte*>(payload));
    auto* parent = &queue->end;
    bool left = true;
    for (auto* node = parent->left; node; node = left ? node->left : node->right) {
        parent = node;
        left = key < read<double>(reinterpret_cast<const Byte*>(node) + 0x10);
    }
    link_traversal_node(queue, link, parent, left);
    *output = link;
    return output;
}

// 1004A9B0. The caller clears the tree's root after releasing it.
void __fastcall release_dxg_track_event_tree_1004a9b0(void* tree, void*, void* root) {
    if (!root) return;
    auto* const link = static_cast<DxgTraversalLink*>(root);
    release_dxg_track_event_tree_1004a9b0(tree, nullptr, link->left);
    link->left = nullptr;
    release_dxg_track_event_tree_1004a9b0(tree, nullptr, link->right);
    link->right = nullptr;
    initialize_track_event_allocator_1004aa40();
    ::_memFree(link);
    --static_cast<DxgTraversalQueue*>(tree)->count;
}

namespace {

template<unsigned Depth>
void insert_depth_item(DxgTraversalQueue* queue, Byte* item, Byte* pool) {
    auto* free = reinterpret_cast<DxgTraversalNode* volatile*>(pool + kTraversalPoolStorageBytes);
    static constexpr char node_name[] = "Node";
    auto* node = dxg_traversal_take_node_10014060(free, nullptr, 0x14, 1, node_name);
    if (!node) {
        DxgTraversalLink* end;
        dxg_traversal_queue_end_100282c0(queue, nullptr, &end);
        return;
    }

    dxg_traversal_init_node_10007730(node);
    node->item = item;
    auto* parent = &queue->end;
    bool left = true;
    if (auto* current = queue->end.left) {
        [[maybe_unused]] const auto depth = [](const Byte* record) {
            if constexpr (Depth == 0x38) return 0.L; // The final comparator loads both keys per node.
            else if constexpr (Depth == 0x7c) return read<float>(record + Depth);
            else return static_cast<long double>(read<float>(record + Depth));
        }(item);
        do {
            parent = current;
            if constexpr (Depth == 0x7c) {
                left = depth < read<float>(queued_item(current) + Depth);
            } else if constexpr (Depth == 0x38) {
                left = final_depth_precedes(item, queued_item(current));
            } else {
                const auto* next = queued_item(current) + Depth;
                float next_depth;
                std::memcpy(&next_depth, next, sizeof(next_depth));
                left = depth < static_cast<long double>(next_depth);
            }
            current = left ? current->left : current->right;
        } while (current);
    }
    link_traversal_node(queue, &node->link, parent, left);
}

void insert_visible_scene(DxgTraversalQueue* queue, Byte* item) {
    insert_depth_item<0x7c>(queue, item, dxg_traversal_pool_storage_100600b0());
}

Byte* depth_queue_pool(DxgTraversalPool& pool, volatile Byte& guard) {
    const Byte old = guard;
    if (!(old & 1)) {
        guard = old | 1;
        dxg_traversal_init_pool_100141b0(pool.storage);
        dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
    }
    return pool.storage;
}

void store_view_depth(Byte* destination, const Byte* point) {
    const auto* position = call_member<const Byte*>(dxg_scene_view_100c589c, 0x20);
    const auto delta = [&](unsigned offset) {
        return static_cast<float>(static_cast<long double>(read<float>(point + offset)) - read<float>(position + offset));
    };
    volatile float x = delta(0);
    auto* const view = dxg_scene_view_100c589c;
    const auto axes = member<const Byte*>(view, 0x10);
    volatile float y = delta(4);
    volatile float z = delta(8);
    const auto* basis = axes(view);
    const long double zy = static_cast<long double>(z) * read<float>(basis + 0x18) +
                           static_cast<long double>(y) * read<float>(basis + 0x0c);
    const long double depth = zy + static_cast<long double>(x) * read<float>(basis);
    write(destination, static_cast<float>(depth));
}

void remove_primary_duplicate(DxgTraversalQueue* queue, const Byte* primary) {
    auto* current = queue->end.left;
    DxgTraversalLink* match = nullptr;
    if (current) {
        const float depth = read<float>(primary + 0x7c);
        do {
            if (depth > read<float>(queued_item(current) + 0x7c)) {
                current = current->right;
            } else {
                match = current;
                current = current->left;
            }
        } while (current);
        if (match && depth < read<float>(queued_item(match) + 0x7c)) match = nullptr;
    }
    if (!match || !queue->count) return;
    --queue->count;
    reinterpret_cast<RBNodeBase*>(&queue->end)->Remove(reinterpret_cast<RBNodeBase*>(match));
    match->left = nullptr;
    match->right = nullptr;
    match->parent = nullptr;
    dxg_traversal_pool_storage_100600b0();
    auto* pool = dxg_traversal_pool_storage_100600b0();
    auto* free = reinterpret_cast<DxgTraversalNode* volatile*>(pool + kTraversalPoolStorageBytes);
    match->color = reinterpret_cast<std::uintptr_t>(*free);
    *free = reinterpret_cast<DxgTraversalNode*>(match);
}

void collect_visible_scenes(TraversalScene scene, DxgTraversalQueue* queue, DxgTraversalLink* root) {
    auto* source = scene.queue(0x23ff1);
    for (auto* node = root ? dxg_traversal_leftmost_10013ca0(root) : &source->end; node != &source->end;) {
        auto* const next = dxg_traversal_next_10007440(node);
        auto* const item = queued_item(node);
        auto* attachment = read<Byte*>(item + 0x4ac);
        push_dxg_scene_scope_100544c0(dxg_scene_scope_100c58a4, nullptr,
            reinterpret_cast<const float*>(attachment + 0x44), reinterpret_cast<const float*>(attachment + 0x50));
        attachment = read<Byte*>(item + 0x4ac);
        if (portal_bounds_visible_10053b60(dxg_scene_scope_100c58a4, nullptr,
                                         read<const Byte*>(attachment + 0x40) + 0x10)) {
            attachment = read<Byte*>(item + 0x4ac);
            const auto* translation = attachment + 0x44;
            const auto* position = call_member<const Byte*>(dxg_scene_view_100c589c, 0x20);
            float offset[3];
            for (unsigned j = 0; j != 3; ++j)
                offset[j] = static_cast<float>(static_cast<long double>(read<float>(translation + j * 4)) -
                                              read<float>(position + j * 4));
            const auto* basis = call_member<const Byte*>(dxg_scene_view_100c589c, 0x10);
            transform_plane_normal_10060860(item + 0x7c, basis, reinterpret_cast<const Byte*>(offset));
            insert_visible_scene(queue, item);
        }
        pop_dxg_scene_scope_10054510(dxg_scene_scope_100c58a4);
        node = next;
    }
    if (const auto* primary = scene.branch(0x14)) remove_primary_duplicate(queue, primary);
}

void set_scope_bypass(void* scope, Byte value) {
    static_cast<Byte*>(scope)[0x20b0] = value;
}

template<class Draw, class Split>
void visit_split(Byte* branch, Draw draw, Split split) {
    Byte saved_bypass = 0;
    auto* scope = dxg_scene_scope_100c58a4;
    if (dxg_traversal_test_split_10053cb0(scope, nullptr, branch + 4, &saved_bypass)) {
        const Byte leaf = branch[0x3c];
        auto* child = read<Byte*>(branch + 0x40);
        if (!leaf) split(child);
        else if (child) draw(child);
    }
    scope = dxg_scene_scope_100c58a4;
    set_scope_bypass(scope, saved_bypass);
    if (dxg_traversal_test_split_10053cb0(scope, nullptr, branch + 0x20, &saved_bypass)) {
        const Byte leaf = branch[0x3d];
        auto* child = read<Byte*>(branch + 0x44);
        if (!leaf) split(child);
        else if (child) draw(child);
    }
    set_scope_bypass(dxg_scene_scope_100c58a4, saved_bypass);
}

template<void (__fastcall* Draw)(Byte*)>
void draw_split_branch(Byte* branch) {
    visit_split(branch, Draw, draw_split_branch<Draw>);
}

void finish_lit_pass(Byte lighting) {
    if (!lighting) return;
    dxg_traversal_finish_lighting_10054e50();
    dxg_appearance_pass_100aac9c = 0xffffffffu;
    dxg_active_appearance_100b6bd8 = nullptr;
}

void publish_pass(Word value, Byte flag) {
    dxg_traversal_pass_100c58b4 = value;
    dxg_traversal_pass_flag_100c58b8 = flag;
}

bool alternate_target_available() {
    return read<Word>(renderer_bytes() + 0x9d9a) && device_option(0x45);
}

bool overlay_available() {
    const auto* renderer = renderer_bytes();
    return (renderer[0x9da2] && read<Word>(renderer + 0x9d9a) && device_option(0x45)) ||
           dxg_traversal_capability_10006400();
}

void copy_attachment_words(Byte* target, const Byte* source, unsigned offset, unsigned count) {
    for (unsigned i = 0; i < count; ++i, offset += 4) write(target + offset, read<Word>(source + offset));
}

void draw_instance_pass(Byte* item, Word flags, unsigned slot) {
    const auto attachment = [](Byte* node) { return read<Byte*>(node + 0x4ac); };
    if (read<Word>(attachment(item) + 0xc) & flags) {
        call_member(read<void*>(item + 0x4a8), 8, item);
        call_member(attachment(item), slot);
    }
    auto* related = read<Byte*>(item + 0x10);
    if (!related) return;
    auto* const target = attachment(related);
    if (!(read<Word>(target + 0xc) & flags)) return;

    const auto* const source = attachment(item);
    copy_attachment_words(target, source, 0x44, 3);
    copy_attachment_words(target, source, 0x74, 16);
    const Byte previous = dxg_related_instance_lighting_100ab158;
    copy_attachment_words(target, source, 0x50, 9);
    auto* const adapter = read<void*>(item + 0x4a8);
    dxg_related_instance_lighting_100ab158 = 0;
    if (call_member<Byte>(adapter, 0x10, related))
        call_member(attachment(read<Byte*>(item + 0x10)), slot);
    dxg_related_instance_lighting_100ab158 = previous;
}

void draw_attachment_effect(Byte* item) {
    auto* attachment = read<Byte*>(item + 0x4ac);
    if (!(read<Word>(attachment + 0xc) & 0x20u)) return;
    call_member(read<void*>(item + 0x4a8), 8, item);
    attachment = read<Byte*>(item + 0x4ac);
    call_member(attachment, 0x20);
}

void draw_scene_effect_list(TraversalScene scene) {
    auto* end = scene.bytes + 0x24066;
    for (auto* entry = read<Byte*>(end + 4); entry != end;) {
        auto* next = read<Byte*>(entry + 4);
        auto* effect = read<Byte*>(entry + 8);
        dxg_traversal_effect_enter_10022320(effect, nullptr, read<void*>(effect + 0x44));
        call_member(read<void*>(effect + 0x30), 0x20);
        dxg_traversal_effect_leave_100223b0(effect);
        entry = next;
    }
}

void draw_effect_attachments(TraversalScene scene, bool native_iterator) {
    auto* queue = scene.queue(0x24005);
    auto* root = queue->end.left;
    auto* node = root ? (native_iterator ? dxg_traversal_leftmost_10013ca0(root) : leftmost_inline(root))
                      : &queue->end;
    while (node != &queue->end) {
        auto* next = native_iterator ? dxg_traversal_next_10007440(node) : next_inline(node);
        draw_attachment_effect(queued_item(node));
        node = next;
    }
    draw_scene_effect_list(scene);
}

DxgSceneEffect* traversal_effect() { return const_cast<DxgSceneEffect*>(&dxg_scene_effect_100c57b8); }

void prepare_traversal_lighting(TraversalScene scene, float* light) {
    const auto lighting = scene.lighting();
    auto* const color = dxg_traversal_light_color_100ab15c;
    color[0] = 1.f;
    color[1] = 1.f;
    color[2] = 1.f;
    dxg_traversal_scene_light_100ab168 = lighting;
    dxg_traversal_light_enabled_100ab159 = lighting;
    dxg_traversal_pass_flag_100c58b8 = 0;

    auto* const first = dxg_traversal_light_100c5758;
    auto* const second = dxg_traversal_light_100c56d0;
    if (!lighting) {
        second[2] = 1.f;
        second[1] = 1.f;
        second[0] = 1.f;
        first[2] = 1.f;
        first[1] = 1.f;
        first[0] = 1.f;
        return;
    }
    dxg_traversal_lighting_1005a2d0(scene.bytes, nullptr, light, first, second);
    set_render_state(0x8b, 0xff000000u);
    const long double red = static_cast<long double>(first[0]) + second[0];
    color[0] = static_cast<float>(red);
    color[1] = static_cast<float>(static_cast<long double>(first[1]) + second[1]);
    color[2] = static_cast<float>(static_cast<long double>(first[2]) + second[2]);
    if (red > 1.0L) color[0] = 1.f;
    if (color[1] > 1.f) color[1] = 1.f;
    if (color[2] > 1.f) color[2] = 1.f;
}

void update_top_scene(TraversalScene scene) {
    dxg_traversal_update_time_1005d530(scene.bytes);
    dxg_traversal_update_view_1005d360(scene.bytes);
    const Word first = scene.field<Word>(0x2414a);
    const Word second = scene.field<Word>(0x2414e);
    write(scene.bytes + 0x24152, first);
    write(scene.bytes + 0x24156, second);
}

// 1001DD10 uses a different filter set than 1001DBF0.
void __fastcall set_traversal_filters_1001dd10(volatile DeviceConfig* config) {
    const auto field = [config](unsigned offset) { return config_word<Word>(*config, offset); };
    const bool aniso = field(0x46) == 2 && field(0x2c) > 1;
    const Word max_aniso = aniso ? field(0x2c) : 0u;
    const Word mag_filter = aniso ? 3u : field(0x30);
    const Word min_filter = aniso ? 3u : field(0x34);
    const Word mip_filter = field(0x38);
    const Word mip_bias = field(0x28);
    const SignedWord stage_limit = config_word<SignedWord>(dxg_texture_config_100b5c14, 0x0c);
    const SignedWord stage_count = stage_limit > 4 ? 4 : (stage_limit > 1 ? stage_limit : 1);
    for (SignedWord i = 0; i < stage_count; ++i) {
        const auto set = [i](Word state, Word value) {
            call_member<SignedWord>(dxg_scene_render_state_100aaf3c, 0x0c, i, state, value);
        };
        set(0x10, mag_filter);
        set(0x11, min_filter);
        if (aniso) set(0x15, max_aniso);
        set(0x12, mip_filter);
        set(0x13, mip_bias);
    }
}

void __fastcall clear_traversal_renderer_flag_10009ce0(DxgRenderer* renderer) {
    reinterpret_cast<volatile Byte*>(renderer)[0x7b] = 0;
}

volatile Word& fog_float_bits(volatile float& value) {
    struct [[gnu::may_alias]] FloatWord { Word bits; };
    return reinterpret_cast<volatile FloatWord&>(value).bits;
}

bool top_view_fog_enabled() {
    if (!call_member<Byte>(dxg_active_renderer_100b5aa0, 0x21c)) return false;
    return dxg_traversal_view_threshold_100c58ac > 0.f;
}

std::uint16_t compare_x87(long double left, float right) {
    const long double rhs = static_cast<long double>(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}

long double peak_rgb(volatile float* rgb) {
    const auto green = fog_float_bits(rgb[1]);
    const long double red = rgb[0];
    const auto green_value = __builtin_bit_cast(float, green);
    const long double first = (compare_x87(red, green_value) & (x87_c0 | x87_c3)) == 0 ? red : green_value;
    const auto blue = fog_float_bits(rgb[2]);
    const auto blue_value = __builtin_bit_cast(float, blue);
    return (compare_x87(first, blue_value) & (x87_c0 | x87_c3)) == 0 ? first : blue_value;
}

// 10059920 selects the later lane on a tie or unordered comparison.
long double extra_pass_ratio_10059920(volatile float* first, volatile float* second) {
    constexpr double minimum_sum = 0x1.a36e2eb1c432dp-14; // 1009A7B0
    const auto numerator = peak_rgb(first);
    const auto sum = peak_rgb(second) + numerator;
    if (sum < minimum_sum) return 1.0L;
    const auto ratio = numerator / sum;
    if ((compare_x87(ratio, 0.0f) & (x87_c0 | x87_c2)) == x87_c0) return 0.0L;
    if ((compare_x87(ratio, 1.0f) & (x87_c0 | x87_c3)) == 0) return 1.0L;
    return ratio;
}

void set_extra_pass_cull(bool second) {
    const auto orientation = call_member<Word>(dxg_scene_view_100c589c, 0x30);
    const Word mode = ((orientation == 2) != second) ? 3u : 2u;
    set_dxg_cull_mode_1000c278(dxg_active_renderer_100b5aa0, nullptr, mode);
}

void draw_stencil_attachment(Byte* item) {
    auto* target = read<Byte*>(item + 0xc);
    const bool related = target != nullptr;
    if (related) {
        auto* const attachment = read<Byte*>(target + 0x4ac);
        const auto* const source = read<const Byte*>(item + 0x4ac);
        copy_attachment_words(attachment, source, 0x44, 3);
        copy_attachment_words(attachment, source, 0x74, 16);
        copy_attachment_words(attachment, source, 0x50, 9);
    } else {
        target = item;
    }
    if (!call_member<Byte>(read<void*>(item + 0x4a8), 0xc, target)) return;
    if (related) target = read<Byte*>(item + 0xc);
    call_member(read<void*>(target + 0x4ac), 0x1c);
}

TraversalQueues choose_traversal_queues(TraversalScene scene, Byte nested, Byte& view_flag) {
    if (!nested) {
        if (dxg_traversal_effect_dirty_100c5898) {
            std::memcpy(dxg_traversal_effect_settings_100c576c, dxg_traversal_pending_settings_100c5790, 32);
            dxg_traversal_effect_dirty_100c5898 = 0;
            dxg_traversal_effect_settings_100c576c[32] = dxg_traversal_pending_settings_100c5790[32];
            dxg_scene_set_settings_10038ca0(traversal_effect(), nullptr, dxg_traversal_effect_settings_100c576c);
            dxg_scene_prepare_10038d00(traversal_effect());
        }
        set_dxg_clock_rate_10026f40(scene.field<Word>(0x23fd9));
        return {scene.queue(0x240a6), scene.queue(0x240ce), scene.queue(0x240f6)};
    }
    const TraversalQueues queues{scene.queue(0x240ba), scene.queue(0x240e2), scene.queue(0x2410a)};
    view_flag = call_member<Byte>(dxg_active_renderer_100b5aa0, 0x21c) &&
                dxg_traversal_view_threshold_100c58ac > 1e-4f;
    return queues;
}

void prepare_primary_items(TraversalScene scene, DxgTraversalQueue* primary) {
    if (scene.lighting()) return;
    for (auto* node = queue_begin(primary); node != &primary->end;) {
        auto* next = dxg_traversal_next_10007440(node);
        dxg_traversal_prepare_item_1005a4f0(scene.bytes, nullptr, queued_item(node));
        node = next;
    }
    if (auto* item = scene.branch(0x14)) dxg_traversal_prepare_item_1005a4f0(scene.bytes, nullptr, item);
}

void prepare_top_target(TraversalScene scene, DxgTraversalQueue* primary, Byte& view_flag,
                        float* light, float* saved_matrix) {
    view_flag = dxg_traversal_begin_top_view_100581e0(scene.bytes);
    if (alternate_target_available()) {
        auto* const saved_view = dxg_scene_view_100c589c;
        get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, saved_matrix);
        if (dxg_traversal_begin_target_1000d5c2(dxg_active_renderer_100b5aa0) >= 0) {
            Byte* first = nullptr;
            Byte* second = nullptr;
            scene.bytes[0x2416f] = 1;
            clear_device(0, nullptr, 1, 0xffffffffu, 0.f);
            auto* item = scene.branch(0x14);
            if (item && item[0x50a] && renderer_bytes()[0x9da2])
                dxg_traversal_target_primary_10055b50(scene.bytes, nullptr, scene.lighting(), light, &first, &second);
            dxg_traversal_target_queue_100557c0(scene.bytes, nullptr, primary, scene.lighting(), light, &first, &second);
            dxg_traversal_end_target_1000d5fd(dxg_active_renderer_100b5aa0);
            const auto view_begin = member<void>(saved_view, 0x0c);
            dxg_scene_view_100c589c = saved_view;
            view_begin(saved_view);
            set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 0x100, saved_matrix);
            call_member(dxg_scene_view_100c589c, 0x3c);
            scene.bytes[0x2416f] = 0;
        }
    }
    clear_view(2, 1.f);
}

void prepare_visible_items(TraversalScene scene, DxgTraversalQueue* primary) {
    for (auto* node = queue_begin(primary); node != &primary->end;) {
        auto* next = dxg_traversal_next_10007440(node);
        auto* item = queued_item(node);
        auto* resource = read<void*>(item + 0xc);
        if (!resource || !call_member<Byte>(resource, 0x40) || !has_texture_stencil() ||
            !call_member<Byte>(dxg_active_renderer_100b5aa0, 0x1e8))
            dxg_traversal_prepare_visibility_10027340(item, nullptr, scene.branch(0x10));
        node = next;
    }
}

Word packed_scene_color(const volatile float* color) {
    const auto channel = [&](unsigned index) {
        return static_cast<Word>(truncate_10085ce4(static_cast<long double>(color[index]) * 255.f)) & 0xffu;
    };
    const Word red = channel(0);
    const Word green = channel(1);
    return 0xff000000u | (red << 16) | (green << 8) | channel(2);
}

void draw_view_objects(TraversalScene scene, Byte view_flag, float* saved_matrix) {
    if (!scene.branch(0x23fc1) && !scene.branch(0x23fc5)) return;
    if (auto* follow = scene.branch(0x23fc5)) {
        void* position_target = nullptr;
        if (call_member<Word>(follow, 0x1c, Word{0}, &position_target) == 1) {
            const auto* position = call_member<const Byte*>(dxg_scene_view_100c589c, 0x20);
            call_member(position_target, 0, read<Word>(position), read<Word>(position + 4),
                        read<Word>(position + 8));
        }
    }
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 3, saved_matrix);
    call_member(dxg_scene_view_100c589c, 0x48, 15.f, 600000.f);
    set_scope_bypass(dxg_scene_scope_100c58a4, 1);
    dxg_appearance_pass_100aac9c = 0xffffffffu;
    dxg_active_appearance_100b6bd8 = nullptr;
    dxg_traversal_appearance_callback_100b6bdc = dxg_traversal_appearance_callback_10054cf0;
    set_render_state(0x1c, 0);
    if (scene.lighting()) set_render_light(0);
    if (auto* follow = scene.branch(0x23fc5)) dxg_traversal_draw_first_10027210(follow);

    if (scene.lighting()) {
        auto* frame = dxg_scene_render_state_100aaf3c;
        const auto set_state = member<SignedWord, Word, Word>(frame, 8);
        const Word color = packed_scene_color(dxg_traversal_light_color_100ab15c);
        set_state(frame, 0x8b, color);
    }
    if (auto* object = scene.branch(0x23fc1)) {
        dxg_traversal_draw_first_10027210(object);
        dxg_traversal_draw_second_10027150(scene.branch(0x23fc1));
    }
    if (scene.lighting()) {
        set_render_state(0x8b, 0xff000000u);
        set_render_light(1);
    }
    set_scope_bypass(dxg_scene_scope_100c58a4, 0);
    dxg_traversal_appearance_callback_100b6bdc = nullptr;
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, saved_matrix);
    set_render_state(0x1c, view_flag);
}

void draw_extended_pass(TraversalScene scene, DxgTraversalQueue* primary, float* light) {
    dxg_traversal_save_projection_10059e40(scene.bytes, nullptr, 0.3f);
    dxg_traversal_prepare_extra_100592b0(scene.bytes);
    if (device_option(0x3e) && scene.branch(0x2409a)) {
        dxg_traversal_begin_split_10051a40();
        dxg_traversal_split_1005fdb0(scene.branch(0x2409a), nullptr, nullptr);
        // 10051B40 is a bare RET.
    }
    if (device_option(0x3f) && scene.branch(0x2409e)) {
        dxg_traversal_begin_split_10051c40();
        dxg_traversal_split_1005fe70(scene.branch(0x2409e), nullptr, nullptr);
        // 10051D40 is a bare RET.
    }
    dxg_traversal_draw_extra_100342c0(scene.bytes + 0xe8);
    if (device_option(0x3c))
        dxg_traversal_extra_queue_100593f0(scene.bytes, nullptr, light, dxg_traversal_light_100c56d0,
                                          dxg_traversal_light_100c5758, primary, 0);
    dxg_traversal_restore_projection_10059ea0(scene.bytes);
}

using TraversalDrawItem = void (__fastcall*)(Byte*);

void draw_forward(DxgTraversalQueue* queue, DxgTraversalLink* node, TraversalDrawItem draw) {
    while (node != &queue->end) {
        auto* next = dxg_traversal_next_10007440(node);
        draw(queued_item(node));
        node = next;
    }
}

DxgTraversalLink* previous_inline(DxgTraversalLink* node) {
    if (node->left) return dxg_traversal_rightmost_1005d8b0(node->left);
    auto* parent = node->parent;
    while (node == parent->left) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

void draw_reverse(DxgTraversalQueue* queue, Byte pass_flag, bool native_iterator) {
    auto* root = queue->end.left;
    auto* first = root ? dxg_traversal_leftmost_10013ca0(root) : &queue->end;
    if (first == &queue->end) return;
    auto* node = root ? dxg_traversal_rightmost_1005d8b0(root) : &queue->end;
    while (node != first) {
        auto* previous = native_iterator ? dxg_traversal_previous_1004a650(node) : previous_inline(node);
        dxg_traversal_draw_item_100518f0(queued_item(node));
        node = previous;
    }
    dxg_traversal_draw_item_100518f0(queued_item(node));
    dxg_traversal_flush_1004d1f0(0, pass_flag);
}

void draw_late_queue(TraversalScene scene, DxgTraversalQueue* late, Byte enabled) {
    dxg_traversal_draw_queue_10054ed0(scene.bytes, nullptr, late, enabled);
    dxg_traversal_draw_detail_10054fc0(scene.bytes, nullptr, enabled);
}

bool primary_casts_shadow(Byte* item) {
    if (!item) return false;
    if (read<Word>(read<const Byte*>(item + 0x4ac) + 0xc) & 0x10u) return true;
    auto* child = read<const Byte*>(item + 0x10);
    return child && (read<Word>(read<const Byte*>(child + 0x4ac) + 0xc) & 0x10u);
}

void draw_top_overlays(TraversalScene scene, DxgTraversalQueue* primary, Byte nested, Byte view_flag) {
    if (!nested && (alternate_target_available() || dxg_traversal_capability_10006400()))
        dxg_traversal_draw_overlay_100556e0(scene.bytes, nullptr, primary, scene.lighting());

    if (!dxg_traversal_primary_mode_100c58b0) return;
    if (primary_casts_shadow(scene.branch(0x14)) && !nested)
        dxg_traversal_draw_primary_10055430(scene.bytes, nullptr, scene.lighting(), view_flag, 0, 0.2f, 120000.f);
    if (!dxg_traversal_primary_mode_100c58b0) return;
    auto* item = scene.branch(0x14);
    if (item && item[0x50a] && !nested && overlay_available())
        dxg_traversal_draw_overlay_10055a90(scene.bytes, nullptr, scene.lighting());
}

void draw_final_region(TraversalScene scene, Byte view_flag) {
    set_render_state(0x16, 1);
    auto* region = scene.bytes + 0x23efc;
    dxg_traversal_prepare_final_100117a0(region);
    set_render_state(0x1c, 0);
    dxg_traversal_draw_final_100119a0(region, nullptr, scene.bytes);
    set_render_state(0x1c, view_flag);
    const auto set_state = member<SignedWord, Word, Word>(dxg_scene_render_state_100aaf3c, 8);
    const Word mode = call_member<Word>(dxg_scene_view_100c589c, 0x30);
    set_state(dxg_scene_render_state_100aaf3c, 0x16, mode);
}

void draw_primary_final(TraversalScene scene, Byte nested, Byte view_flag, float* saved_matrix) {
    if (dxg_traversal_primary_mode_100c58b0 || !scene.branch(0x14)) return;
    float near_range = 0.3f;
    float far_range = 100000.f;
    if (!nested) {
        clear_view(2, 1.f);
        draw_effect_attachments(scene, false);
        get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 3, saved_matrix);
        near_range = 0.15f;
        far_range = 5.f;
    }
    dxg_traversal_draw_primary_10055430(scene.bytes, nullptr, scene.lighting(), view_flag, 1, near_range, far_range);
    dxg_traversal_draw_primary_10055430(scene.bytes, nullptr, scene.lighting(), view_flag, 0, near_range, far_range);
    if (!nested && scene.branch(0x14)[0x50a] && overlay_available())
        dxg_traversal_draw_overlay_10055a90(scene.bytes, nullptr, scene.lighting());
    finish_lit_pass(scene.lighting());
    publish_pass(0, 0);
    set_render_state(0x1c, view_flag);
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, saved_matrix);
}

void draw_traversal_flare(TraversalScene scene) {
    if (scene.lighting()) set_render_light(0);
    const auto* basis = call_member<const Byte*>(dxg_scene_view_100c589c, 0x10);
    const DxgSceneVector axis{read<float>(basis), read<float>(basis + 0xc), read<float>(basis + 0x18)};
    auto* effect = traversal_effect();
    dxg_scene_compute_strength_10038fc0(effect, nullptr, &axis);
    dxg_scene_measure_1003a390(effect);
    dxg_scene_draw_1003ad50(effect);
    if (dxg_traversal_effect_mask_100c5899) dxg_scene_draw_mask_1003a100(effect);
    if (scene.lighting()) set_render_light(1);
}

template<bool InitializeWithStride = false>
void recycle_node(DxgTraversalQueue* queue, DxgTraversalLink* root, volatile Byte& guard, DxgTraversalPool& pool) {
    Byte state = guard;
    root->right = nullptr;
    if (!(state & 1)) {
        guard = state | 1;
        dxg_traversal_init_pool_100141b0(pool.storage);
        dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
        state = guard;
        if (!(state & 1)) {
            guard = state | 1;
            if constexpr (InitializeWithStride)
                dxg_traversal_init_pool_10060380(&pool.free, nullptr, pool.storage, 0x14);
            else
                dxg_traversal_init_pool_100141b0(pool.storage);
            dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
        }
    }
    root->color = reinterpret_cast<std::uintptr_t>(pool.free);
    pool.free = reinterpret_cast<DxgTraversalNode*>(root);
    --queue->count;
}

void free_subtree(DxgTraversalQueue* queue, DxgTraversalLink* node, volatile Byte& guard, DxgTraversalPool& pool) {
    if (!node) return;
    free_subtree(queue, node->left, guard, pool);
    auto* right = node->right;
    node->left = nullptr;
    free_subtree(queue, right, guard, pool);
    recycle_node(queue, node, guard, pool);
}

template<bool InitializeWithStride = false, class FreeBranch>
void clear_queue(DxgTraversalQueue* queue, volatile Byte& guard, DxgTraversalPool& pool, FreeBranch free_branch) {
    if (auto* root = queue->end.left) {
        if (root->left) free_branch(queue, nullptr, root->left);
        auto* right = root->right;
        root->left = nullptr;
        if (right) free_branch(queue, nullptr, right);
        recycle_node<InitializeWithStride>(queue, root, guard, pool);
    }
    queue->end.left = nullptr;
}

Byte* write_pool_links(Byte* storage, Word size, Word stride) {
    auto* end = storage + size;
    while (storage < end) {
        auto* next = storage + stride;
        write(storage, next);
        storage = next;
    }
    return storage - stride;
}

void draw_initial_queues(TraversalScene scene, TraversalQueues queues, Byte lighting_mask, int passes,
                         Byte extended, Byte unlit_flag, float* light) {
    publish_pass(1, unlit_flag);
    for (int i = 0; i < passes; ++i) {
        dxg_appearance_pass_100aac9c = static_cast<Word>(i);
        dxg_active_appearance_100b6bd8 = nullptr;
        auto* first = queue_begin(queues.secondary);
        dxg_traversal_set_pass_10051410(1);
        draw_forward(queues.secondary, first, dxg_traversal_draw_item_10051460);
        dxg_traversal_flush_1004d1f0(static_cast<Word>(i), lighting_mask);
        dxg_traversal_set_pass_10051410(0);
        if (i == 0 && extended) {
            draw_extended_pass(scene, queues.primary, light);
            publish_pass(1, unlit_flag);
        }
    }
    finish_lit_pass(scene.lighting());

    publish_pass(0, 0);
    draw_late_queue(scene, queues.late, 1);

    publish_pass(1, unlit_flag);
    for (int i = 0; i < passes; ++i) {
        dxg_appearance_pass_100aac9c = static_cast<Word>(i);
        dxg_active_appearance_100b6bd8 = nullptr;
        draw_forward(queues.secondary, queue_begin(queues.secondary), dxg_traversal_draw_item_100515d0);
        dxg_traversal_flush_1004d1f0(static_cast<Word>(i), lighting_mask);
    }
    finish_lit_pass(scene.lighting());
    publish_pass(0, 0);
}

void draw_final_queues(TraversalScene scene, TraversalQueues queues, Byte nested, Byte extended,
                       Byte lighting_mask, Byte unlit_flag, Byte view_flag) {
    dxg_traversal_draw_queue_10055130(scene.bytes, nullptr, queues.primary, scene.lighting(), view_flag, 1);
    dxg_traversal_vertex_phase_100b6be4 = 5;
    const Byte reverse_after_region = call_member<Byte>(dxg_scene_view_100c589c, 0x6c);

    if (extended) {
        draw_late_queue(scene, queues.late, 0);
        if (!reverse_after_region) {
            dxg_traversal_pass_flag_100c58b8 = unlit_flag;
            dxg_traversal_pass_100c58b4 = 1;
            dxg_appearance_pass_100aac9c = 0;
            dxg_active_appearance_100b6bd8 = nullptr;
            draw_reverse(queues.secondary, lighting_mask, true);
            finish_lit_pass(scene.lighting());
            publish_pass(0, 0);
        }
    }

    dxg_traversal_draw_queue_10055130(scene.bytes, nullptr, queues.primary, scene.lighting(), view_flag, 0);
    draw_top_overlays(scene, queues.primary, nested, view_flag);

    if (extended) {
        draw_final_region(scene, view_flag);
        if (reverse_after_region) {
            dxg_appearance_pass_100aac9c = 0;
            dxg_active_appearance_100b6bd8 = nullptr;
            dxg_traversal_pass_flag_100c58b8 = unlit_flag;
            dxg_traversal_pass_100c58b4 = 1;
            draw_reverse(queues.secondary, lighting_mask, false);
            finish_lit_pass(scene.lighting());
            publish_pass(0, 0);
        }
    }
}

void finish_traversal(TraversalQueues queues, Byte nested, Byte saved_renderer_flag) {
    dxg_traversal_vertex_phase_100b6be4 = 0;
    clear_queue(queues.primary, dxg_traversal_pool_guard_100cd10d, dxg_traversal_pool_100cd120,
                dxg_traversal_free_branch_1005f8e0);
    clear_queue(queues.secondary, dxg_traversal_pool_guard_100d2130, dxg_traversal_pool_100d2140,
                dxg_traversal_free_branch_1005f630);
    clear_queue<true>(queues.late, dxg_traversal_pool_guard_100d7150, dxg_traversal_pool_100d7160,
                      dxg_traversal_free_branch_1005f740);
    dxg_active_appearance_100b6bd8 = nullptr;
    dxg_appearance_pass_100aac9c = 0xffffffffu;
    if (!nested) {
        dxg_traversal_finish_top_view_1004c620();
        reset_dxg_renderer_states_10009a30(dxg_active_renderer_100b5aa0);
    }
    reinterpret_cast<Byte*>(dxg_active_renderer_100b5aa0)[0x9cb5] = saved_renderer_flag;
}

void set_final_stage(Word state, Word value) {
    call_member<SignedWord>(dxg_scene_render_state_100aaf3c, 0xc, Word{0}, state, value);
}

Byte* next_final_record(Byte* record) {
    do {
        record = read<Byte*>(record + 0x24);
    } while (record && !record[0x2b]);
    return record;
}

bool lock_final_batch(Word stride, Word format) {
    return lock_dxg_batch_vertices_10052e90(stride, format, 1, 0x800) &&
           lock_dxg_batch_indices_10052fd0(0x1800);
}

void append_final_vertices(const void* vertices, Word count) {
    auto* const row = dxg_device_cache_head_100c56ac;
    const Word stride = read<Word>(row);
    auto& used = dxg_batch_vertex_count_100c3270;
    std::memcpy(dxg_batch_vertex_data_100c4e84 + used * stride, vertices, stride * count);
    used += count;
    write(row + 0xc, read<Word>(row + 0xc) + count);
}

void append_final_indices(const std::uint16_t* indices, Word count) {
    auto* const row = dxg_device_cache_head_100c4e88;
    auto& used = dxg_batch_index_count_100c56a8;
    std::memcpy(dxg_batch_index_data_100c4e8c + 2 * used, indices, count * sizeof(*indices));
    used += count;
    write(row + 4, read<Word>(row + 4) + count);
}

void append_batch_strip_indices(Word count) {
    auto& used = dxg_batch_index_count_100c56a8;
    auto* const indices = dxg_batch_index_data_100c4e8c + 2 * used;
    for (SignedWord i = 0; i < static_cast<SignedWord>(count); ++i)
        write(indices + 2 * i, static_cast<std::uint16_t>(i));
    auto* const row = dxg_device_cache_head_100c4e88;
    write(row + 4, read<Word>(row + 4) + count);
    used += count;
}

} // namespace

// 10051940. Copy each visible strip and generate its local indices.
Byte __fastcall dxg_traversal_draw_extra_strip_10051940(Byte* strip) {
    if (!portal_bounds_visible_10053b60(dxg_scene_scope_100c58a4, nullptr, strip + 0xc)) return 0;
    dxg_scene_apply_record_1003bd90(read<void*>(strip + 0x28), nullptr, 0, 0);
    const Word count = read<Word>(strip + 0x30);
    if (count < 3u) return 0;
    const Word v_reserve = count > 0x800u ? count : 0x800u;
    const Word i_reserve = count > 0x1800u ? count : 0x1800u;
    if (!lock_dxg_batch_vertices_10052e90(0x24, 0x152, 1, v_reserve) ||
        !lock_dxg_batch_indices_10052fd0(i_reserve)) return 0;
    append_final_vertices(read<const void*>(strip + 0x2c), count);
    append_batch_strip_indices(count);
    draw_dxg_batch_indexed_100530c0(5, 0, 0xffffffffu);
    return 1;
}

namespace {

// 10061824 computes the cross product at binary32 precision. 100610E0 only
// changes the vector when its length is greater than the native threshold.
void final_ribbon_offset(float (&offset)[3], const float (&delta)[3], const float* view_axis) {
    for (unsigned i = 0; i != 3; ++i) {
        const unsigned j = (i + 1) % 3, k = (i + 2) % 3;
        offset[i] = static_cast<float>(static_cast<long double>(delta[j]) * view_axis[k] -
                                       static_cast<long double>(delta[k]) * view_axis[j]);
    }
    const auto x = static_cast<long double>(offset[0]);
    const auto y = static_cast<long double>(offset[1]);
    const auto z = static_cast<long double>(offset[2]);
    const auto length = __builtin_sqrtl((x * x + y * y) + z * z);
    constexpr double minimum = 1e-7;
    if (!(length > minimum)) return;
    const auto inverse = 1.L / length;
    for (auto& lane : offset) lane = static_cast<float>(lane * inverse);
}

// 10013380. The UVs are shared with the triangle pass and survive failed locks.
void prepare_final_ribbons(Byte* region, const float* view_axis) {
    auto& scratch = dxg_final_batch_100b5b64;
    auto& vertices = scratch.vertices;
    vertices[0].u = vertices[3].u = 0.125f;
    vertices[1].u = vertices[2].u = 0.875f;
    vertices[0].v = vertices[1].v = 0.375f;
    vertices[2].v = vertices[3].v = 0.75f;
    for (auto& vertex : vertices) vertex.diffuse = 0xffffffffu;
    auto* record = read<Byte*>(region + 0xa9);
    if (!record) return;
    std::uint16_t base = 0;
    for (; record; record = next_final_record(record)) {
        float first[3], last[3], delta[3], offset[3];
        bool finite = true;
        for (unsigned i = 0; i != 3; ++i) {
            first[i] = read<float>(record + 4 + 4 * i);
            last[i] = read<float>(record + 0x14 + 4 * i);
            if (!std::isfinite(first[i]) || !std::isfinite(last[i])) finite = false;
            delta[i] = static_cast<float>(static_cast<long double>(last[i]) - first[i]);
        }
        if (!finite) continue;
        final_ribbon_offset(offset, delta, view_axis);
        float outer_first[3], outer_last[3];
        for (unsigned i = 0; i != 3; ++i) {
            auto across = static_cast<long double>(offset[i]) * 0.03f;
            if (i == 2) across = static_cast<float>(across);
            outer_first[i] = static_cast<float>(first[i] + across);
            outer_last[i] = static_cast<float>(last[i] + across);
        }
        const float* const points[]{first, last, outer_last, outer_first};
        for (unsigned i = 0; i != 4; ++i) {
            vertices[i].x = points[i][0];
            vertices[i].y = points[i][1];
            vertices[i].z = points[i][2];
        }
        if (base + 4u > 0x800u) {
            draw_dxg_batch_indexed_100530c0(4, 0, 0xffffffffu);
            base = 0;
        }
        if (!base && !lock_final_batch(0x18, 0x142)) return;
        scratch.indices[0] = scratch.indices[3] = base;
        scratch.indices[1] = scratch.indices[5] = base + 2;
        scratch.indices[2] = base + 1;
        scratch.indices[4] = base + 3;
        append_final_vertices(vertices, 4);
        append_final_indices(scratch.indices, 6);
        base += 4;
    }
    if (base) draw_dxg_batch_indexed_100530c0(4, 0, 0xffffffffu);
}

// 10013650. This pass changes position and color, not the retained UVs.
void prepare_final_triangles(Byte* region, const float* up, const float* side) {
    auto* record = read<Byte*>(region + 0xad);
    if (!record) return;
    auto& scratch = dxg_final_batch_100b5b64;
    auto& vertices = scratch.vertices;
    const long double left_x = -0.5L * up[0], left_y = -0.5L * up[1];
    const float left_z = static_cast<float>(-0.5L * up[2]);
    float right[3], offset[3];
    for (unsigned i = 0; i != 3; ++i) {
        right[i] = static_cast<float>(0.5L * up[i]);
        offset[i] = static_cast<float>(0.5L * side[i]);
    }
    std::uint16_t base = 0;
    do {
        const float fx = read<float>(record + 4);
        const float fy = read<float>(record + 8);
        const float fz = read<float>(record + 0xc);
        if (std::isfinite(fx) && std::isfinite(fy) && std::isfinite(fz)) {
            const auto x = static_cast<long double>(fx);
            const auto y = static_cast<long double>(fy);
            const auto z = static_cast<long double>(fz);
            vertices[0].x = static_cast<float>(x + left_x);
            vertices[0].y = static_cast<float>(y + left_y);
            vertices[0].z = static_cast<float>(z + left_z);
            vertices[1].x = static_cast<float>(x + offset[0]);
            vertices[1].y = static_cast<float>(y + offset[1]);
            vertices[1].z = static_cast<float>(z + offset[2]);
            vertices[2].x = static_cast<float>(x + right[0]);
            vertices[2].y = static_cast<float>(y + right[1]);
            vertices[2].z = static_cast<float>(z + right[2]);
            const Word color = 0xff000000u | (Word{record[0x28]} << 16) |
                               (Word{record[0x29]} << 8) | record[0x2a];
            if (base + 3u > 0x800u) {
                draw_dxg_batch_indexed_100530c0(4, 0, 0xffffffffu);
                base = 0;
            }
            if (!base && !lock_final_batch(0x18, 0x142)) return;
            for (unsigned i = 0; i != 3; ++i) {
                vertices[i].diffuse = color;
                scratch.indices[i] = base + i;
            }
            append_final_vertices(vertices, 3);
            append_final_indices(scratch.indices, 3);
            base += 3;
        }
        record = next_final_record(record);
    } while (record);
    if (base) draw_dxg_batch_indexed_100530c0(4, 0, 0xffffffffu);
}

void final_projection() {
    const auto* projection = call_member<const Byte*>(dxg_scene_view_100c589c, 0x34);
    const auto* rect = call_member<const Byte*>(dxg_scene_view_100c589c, 0x40);
    dxg_final_matrix_100b5be4 = call_member<const Byte*>(dxg_scene_view_100c589c, 0x14);
    const auto left = read<Word>(rect);
    const auto top = read<Word>(rect + 4);
    dxg_final_width_100a7c38 = static_cast<SignedWord>(read<Word>(rect + 8) - left + 1u);
    fog_float_bits(dxg_final_near_100a7c48) = read<Word>(projection);
    fog_float_bits(dxg_final_far_100a7c4c) = read<Word>(projection + 4);
    dxg_final_height_100a7c3c = static_cast<SignedWord>(read<Word>(rect + 0xc) - top + 1u);
    dxg_final_half_width_100a7c40 = 0.5f * dxg_final_width_100a7c38;
    dxg_final_half_height_100a7c44 = 0.5f * dxg_final_height_100a7c3c;
    dxg_final_left_100b5bdc = static_cast<SignedWord>(left);
    dxg_final_top_100b5be0 = static_cast<SignedWord>(top);
    const auto width = static_cast<long double>(dxg_final_width_100a7c38) * read<float>(projection);
    const auto span_x = static_cast<long double>(read<float>(projection + 0xc)) - read<float>(projection + 8);
    dxg_final_scale_x_100a7c30 = static_cast<float>(width / span_x);
    const auto height = static_cast<long double>(dxg_final_height_100a7c3c) * read<float>(projection);
    const auto span_y = static_cast<long double>(read<float>(projection + 0x14)) - read<float>(projection + 0x10);
    dxg_final_scale_y_100a7c34 = static_cast<float>(height / span_y);
}

void final_branch(Byte* branch) {
    visit_split(branch, dxg_final_draw_leaf_10011dd0, final_branch);
}

void collect_final_records(DxgTraversalQueue* queue, Byte* record, Word group) {
    if (!record) return;
    auto* view_matrix = dxg_final_matrix_100b5be4;
    for (; record; record = next_final_record(record)) {
        const auto* matrix = view_matrix + 0x30;
        const auto dot = (product(matrix + 0xc, record + 0x10) + product(matrix + 8, record + 0xc)) +
                         product(matrix + 4, record + 8);
        const auto depth = dot + product(matrix, record + 4);
        if (!(depth > static_cast<long double>(dxg_final_near_100a7c48))) continue;
        if (!(depth < static_cast<long double>(dxg_final_far_100a7c4c))) continue;
        write(record + 0x38, static_cast<float>(depth));
        write(record + 0x34, group);
        auto* pool = depth_queue_pool(dxg_final_pool_100dc4a0, dxg_final_pool_guard_100dc496);
        insert_depth_item<0x38>(queue, record, pool);
        view_matrix = dxg_final_matrix_100b5be4;
    }
}

void clear_final_records(DxgTraversalQueue* queue) {
    auto& pool = dxg_final_pool_100dc4a0;
    auto& guard = dxg_final_pool_guard_100dc496;
    free_subtree(queue, queue->end.left, guard, pool);
    queue->end.left = nullptr;
}

void set_final_modulation(Word operation) {
    set_final_stage(1, operation);
    set_final_stage(4, operation);
}

std::uint16_t final_compare(long double value, const volatile float& boundary) {
    const long double rhs = static_cast<long double>(boundary);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

bool final_less(long double value, const volatile float& boundary) {
    return (final_compare(value, boundary) & (x87_c0 | x87_c2)) == x87_c0;
}

bool final_greater(long double value, const volatile float& boundary) {
    return !(final_compare(value, boundary) & (x87_c0 | x87_c3));
}

struct FinalScreenRect {
    float left, top, right, bottom;

    bool visible() const {
        constexpr float zero = 0;
        return final_greater(right, zero) && final_greater(bottom, zero) &&
               final_less(left, dxg_final_width_100a7c38) && final_less(top, dxg_final_height_100a7c3c);
    }
};

// The low-edge texture coordinate is rounded before the high edge uses it.
// The high Y coordinate stays extended until it goes into each vertex.
float clip_final_low(float& low, float high) {
    constexpr float zero = 0;
    if (!final_less(low, zero)) return 0.f;
    const auto fraction = -static_cast<long double>(low) / (static_cast<long double>(high) - low);
    low = 0.f;
    return static_cast<float>(fraction);
}

long double clip_final_high(float low, float& high, const volatile float& limit, float start) {
    if (final_compare(high, limit) & x87_c0) return 1.L;
    const auto numerator = static_cast<long double>(limit) - low;
    const auto fraction = numerator / (static_cast<long double>(high) - low);
    const auto end = fraction * (1.L - start) + start;
    high = static_cast<float>(static_cast<long double>(limit) - 1.L);
    return end;
}

void fill_final_screen_quad(FinalScreenRect rect, float z, float reciprocal) {
    const float u0 = clip_final_low(rect.left, rect.right);
    const float v0 = clip_final_low(rect.top, rect.bottom);
    const float u1 = static_cast<float>(clip_final_high(rect.left, rect.right, dxg_final_width_100a7c38, u0));
    const float v1 = static_cast<float>(clip_final_high(rect.top, rect.bottom, dxg_final_height_100a7c3c, v0));
    const float left = static_cast<float>(static_cast<long double>(dxg_final_left_100b5bdc) + rect.left);
    const float right = static_cast<float>(static_cast<long double>(dxg_final_left_100b5bdc) + rect.right);
    const float top = static_cast<float>(static_cast<long double>(dxg_final_top_100b5be0) + rect.top);
    const float bottom = static_cast<float>(static_cast<long double>(dxg_final_top_100b5be0) + rect.bottom);
    auto& quad = dxg_final_screen_vertices_100b5ae0;
    quad[0].x = quad[3].x = left;
    quad[1].x = quad[2].x = right;
    quad[0].y = quad[1].y = bottom;
    quad[2].y = quad[3].y = top;
    quad[0].u = quad[3].u = u0;
    quad[1].u = quad[2].u = u1;
    quad[0].v = quad[1].v = v1;
    quad[2].v = quad[3].v = v0;
    for (auto& vertex : quad) {
        vertex.z = z;
        vertex.rhw = reciprocal;
    }
}

long double final_leaf_dot(const Byte* row, const Byte* point) {
    const auto zy = product(row + 8, point + 8) + product(row + 4, point + 4);
    return (zy + product(row, point)) + read<float>(row + 0xc);
}

long double final_sorted_dot(const Byte* row, const Byte* record) {
    const auto zy = product(row + 8, record + 0xc) + product(row + 4, record + 8);
    return (zy + product(row + 0xc, record + 0x10)) + product(row, record + 4);
}

long double final_textured_dot(const Byte* row, const Byte* record, bool first_row) {
    const auto w = product(row + 0xc, record + 0x10);
    if (first_row) {
        return ((w + product(row + 8, record + 0xc)) + product(row + 4, record + 8)) +
               product(row, record + 4);
    }
    return ((w + product(row, record + 4)) + product(row + 8, record + 0xc)) +
           product(row + 4, record + 8);
}

long double final_distance(long double square) {
    // Use the rounded word only for the integer seed. Both refinements use
    // the original x87 square, not that rounded value.
    const auto bits = __builtin_bit_cast(Word, static_cast<float>(square));
    const auto seed = static_cast<long double>(__builtin_bit_cast(float, (0xbe7ffffdu - bits) >> 1));
    const auto half = 0.5L * square;
    const auto first = (1.5L - (seed * seed) * half) * seed;
    const auto second = (1.5L - (first * first) * half) * first;
    return square * second;
}

void append_final_screen_quad(std::uint16_t base) {
    auto& indices = dxg_final_batch_100b5b64.indices;
    indices[0] = indices[3] = base;
    indices[1] = indices[5] = base + 2;
    indices[2] = base + 1;
    indices[4] = base + 3;
    append_final_vertices(dxg_final_screen_vertices_100b5ae0, 4);
    append_final_indices(indices, 6);
}

constexpr Word material_vertex_stride = 0x2c;
constexpr Word material_vertex_format = 0x252;

Byte* material_vertex(Word index) {
    return dxg_traversal_material_vertices_100bc330 + index * material_vertex_stride;
}

void copy_material_vector(Byte* destination, const Byte* source) {
    std::memcpy(destination, source, 3 * sizeof(Word));
}

#pragma pack(push, 1)
struct MaterialFloat { float value; };
#pragma pack(pop)

void copy_material_float_x87(Byte* destination, const Byte* source) {
    std::memcpy(destination, source, sizeof(float));
}

long double load_material_float_x87(const Byte* source) {
    float value;
    std::memcpy(&value, source, sizeof(value));
    return static_cast<long double>(value);
}

void store_material_float_x87(Byte* destination, long double value) {
    const float rounded = static_cast<float>(value);
    std::memcpy(destination, &rounded, sizeof(rounded));
}

// rend_dxg.dll [10050B40, 10050D53). The front list reverses each polygon.
void append_material_polygon(const Byte* polygon, const Byte* pass, Word& vertex_count,
                             Word& index_count, bool reverse, Word color) {
    const Byte* uv = nullptr;
    const bool textured = read<SignedWord>(pass + 4) > 0;
    if (textured) uv = read<const Byte*>(polygon + 0x14 + 4 * read<Word>(pass + 0xc));
    const Word count = read<Word>(polygon);
    const bool has_vertices = reverse ? static_cast<SignedWord>(count - 1) >= 0
                                      : static_cast<SignedWord>(count) > 0;
    if (has_vertices) {
        const auto* const positions = read<const Byte*>(polygon + 4);
        const auto* const normals = read<const Byte*>(polygon + 8);
        auto* destination = material_vertex(vertex_count);
        for (Word i = 0; i < count; ++i, destination += material_vertex_stride) {
            const Word vertex = reverse ? count - 1 - i : i;
            const auto* const position = read<const Byte*>(positions + 4 * vertex);
            const auto* const normal = normals + 0xc * vertex;
            write(destination + 0x18, color);
            for (Word axis = 0; axis < 0xc; axis += 4)
                copy_material_float_x87(destination + axis, position + axis);
            copy_material_float_x87(destination + 0xc, normal);
            copy_material_float_x87(destination + 0x10, normal + 4);
            if (textured) write(destination + 0x1c, read<Word>(uv + 8 * vertex));
            copy_material_float_x87(destination + 0x14, normal + 8);
            if (textured) write(destination + 0x20, read<Word>(uv + 8 * vertex + 4));
        }
    }
    const Word triangles = count - 2;
    for (SignedWord i = 0; i < static_cast<SignedWord>(triangles); ++i) {
        auto* const indices = dxg_traversal_material_indices_100c2b98 + index_count + 3 * i;
        indices[0] = static_cast<std::uint16_t>(vertex_count);
        indices[1] = static_cast<std::uint16_t>(vertex_count + i + 1);
        indices[2] = static_cast<std::uint16_t>(vertex_count + i + 2);
    }
    vertex_count += count;
    index_count += 3 * triangles;
}

} // namespace

void write_material_strip_uv(Word lane, SignedWord count, const Byte* coefficients) {
    // The two-pair path retains the first two coefficients in x87. The
    // general path spills all four, even if the strip has no vertices.
    const volatile float u_offset = static_cast<float>(load_material_float_x87(coefficients));
    const volatile float u_scale = static_cast<float>(load_material_float_x87(coefficients + 4));
    const volatile float v_offset = static_cast<float>(load_material_float_x87(coefficients + 8));
    const volatile float v_scale = static_cast<float>(load_material_float_x87(coefficients + 0xc));
    for (SignedWord i = 0; i < count; ++i, lane += 2) {
        auto* const vertex = material_vertex(lane);
        const auto weight = __builtin_bit_cast(float, dxg_traversal_material_weights_100c2f18[lane]);
        write(vertex + 0x1c, static_cast<float>(static_cast<long double>(u_scale) * weight + u_offset));
        write(vertex + 0x20, static_cast<float>(static_cast<long double>(v_scale) * weight + v_offset));
    }
}

void write_material_pair_uv(Word lane, const Byte* coefficients) {
    const long double u_offset = load_material_float_x87(coefficients);
    const long double u_scale = load_material_float_x87(coefficients + 4);
    const volatile float v_offset = static_cast<float>(load_material_float_x87(coefficients + 8));
    const volatile float v_scale = static_cast<float>(load_material_float_x87(coefficients + 0xc));
    for (unsigned i = 0; i != 2; ++i, lane += 2) {
        auto* const vertex = material_vertex(lane);
        const auto weight = __builtin_bit_cast(float, dxg_traversal_material_weights_100c2f18[lane]);
        write(vertex + 0x1c, static_cast<float>(u_scale * weight + u_offset));
        write(vertex + 0x20, static_cast<float>(static_cast<long double>(v_scale) * weight + v_offset));
    }
}

void write_material_strip_position(Word lane, const Byte* positions, const Byte* weight) {
    auto* const vertex = material_vertex(lane);
    copy_material_vector(vertex, positions);
    write(vertex + 0x18, ~Word{0});
    dxg_traversal_material_weights_100c2f18[lane] = read<Word>(weight);
}

namespace {

Word prepare_material_strip(const Byte* near_section, const Byte* far_section, const Byte* near_positions,
                            const Byte* far_positions, const Byte* near_weights, const Byte* far_weights,
                            const Byte* normals, const Byte* pass, SignedWord count, bool decreasing) {
    const auto far_key = reinterpret_cast<Word>(far_section);
    const bool reset = dxg_traversal_material_cache_100c3218 != far_key;
    if (reset) dxg_traversal_material_lane_100ab148 = 0x20;
    const Word far_lane = dxg_traversal_material_lane_100ab148;
    const Word near_lane = decreasing ? far_lane - 1 : far_lane + 1;
    if (count == 2) {
        if (reset) {
            write_material_strip_position(far_lane, far_positions, far_weights);
            write_material_strip_position(far_lane + 2, far_positions + 0xc, far_weights + 4);
        }
        write_material_strip_position(near_lane, near_positions, near_weights);
        write_material_strip_position(near_lane + 2, near_positions + 0xc, near_weights + 4);
        for (Word i = 0; i != 2; ++i)
            copy_material_vector(material_vertex(far_lane + 2 * i) + 0xc, normals + 0xc * i);
        for (Word i = 0; i != 2; ++i)
            copy_material_vector(material_vertex(near_lane + 2 * i) + 0xc, normals + 0x18 + 0xc * i);
    } else {
        if (reset) {
            for (SignedWord i = 0; i < count; ++i)
                write_material_strip_position(far_lane + 2 * i, far_positions + 0xc * i, far_weights + 4 * i);
        }
        for (SignedWord i = 0; i < count; ++i) {
            copy_material_vector(material_vertex(far_lane + 2 * i) + 0xc, normals + 0xc * i);
            copy_material_vector(material_vertex(near_lane + 2 * i) + 0xc, normals + 0xc * (count + i));
            write_material_strip_position(near_lane + 2 * i, near_positions + 0xc * i, near_weights + 4 * i);
        }
    }
    if (read<SignedWord>(pass + 4) > 0) {
        const Word stage = 0x20 * read<Word>(pass + 0xc);
        if (count == 2) {
            write_material_pair_uv(far_lane, far_section + 0x54 + stage);
            write_material_pair_uv(near_lane, near_section + 0x64 + stage);
        } else {
            write_material_strip_uv(far_lane, count, far_section + 0x54 + stage);
            write_material_strip_uv(near_lane, count, near_section + 0x64 + stage);
        }
    }
    return near_lane;
}

} // namespace

void append_material_triangles(Word first, Word count) {
    auto* indices = dxg_traversal_material_indices_100c2b98;
    Word written = 0;
    for (Word i = 0; i < count - 2; i += 2, written += 6) {
        indices[written] = static_cast<std::uint16_t>(first + i);
        indices[written + 1] = static_cast<std::uint16_t>(first + i + 1);
        indices[written + 2] = static_cast<std::uint16_t>(first + i + 2);
        indices[written + 3] = static_cast<std::uint16_t>(first + i + 1);
        indices[written + 4] = static_cast<std::uint16_t>(first + i + 3);
        indices[written + 5] = static_cast<std::uint16_t>(first + i + 2);
    }
    append_final_indices(indices, written);
}

void dxg_append_item_vertices(const void* vertices, Word count) {
    append_final_vertices(vertices, count);
}

void dxg_append_item_strip_indices(Word count) {
    append_batch_strip_indices(count);
}

// rend_dxg.dll [1004E030, 1004E21E). Reflect through the bump rotation into UV1.
void __cdecl dxg_traversal_reflect_materials_1004e030(Byte* vertices, Word count) {
    const auto* const position = call_member<const float*>(dxg_scene_view_100c589c, 0x20);
    const DxgSceneVector eye{position[0], position[1], position[2]};
    for (; count; --count, vertices += material_vertex_stride) {
        const long double x = static_cast<long double>(read<float>(vertices)) - eye.x;
        const long double y = static_cast<long double>(read<float>(vertices + 4)) - eye.y;
        const long double z = static_cast<long double>(read<float>(vertices + 8)) - eye.z;
        const volatile float z32 = static_cast<float>(z);
        const volatile float square = static_cast<float>(((z * z32 + y * y) + x * x) + 1e-7f);
        const auto seed_bits = (0xbe7ffffdu - __builtin_bit_cast(Word, static_cast<float>(square))) >> 1;
        const long double seed = __builtin_bit_cast(float, seed_bits);
        const long double half_square = static_cast<long double>(square) * 0.5f;
        const long double step = (1.5f - (seed * seed) * half_square) * seed;
        const volatile float inverse = static_cast<float>((1.5f - (step * step) * half_square) * step);
        const volatile float unit_x = static_cast<float>(static_cast<long double>(inverse) * x);
        const long double unit_y = static_cast<long double>(inverse) * y;
        const long double unit_z = static_cast<long double>(inverse) * z32;
        const long double nx = read<float>(vertices + 0xc);
        const long double ny = read<float>(vertices + 0x10);
        const long double nz = read<float>(vertices + 0x14);
        const long double scale = ((unit_z * nz + unit_x * nx) + unit_y * ny) * -2.0f;
        const DxgSceneVector reflection{static_cast<float>(scale * nx + unit_x),
                                       static_cast<float>(scale * ny + unit_y),
                                       static_cast<float>(scale * nz + unit_z)};
        DxgSceneVector rotated;
        dxg_scene_transform_direction_100607c0(&rotated, dxg_traversal_bump_rotation_100ba0f0, &reflection);
        const long double reciprocal = 1.0f / (static_cast<long double>(rotated.z) + 1.01f);
        const long double center = (static_cast<long double>(rotated.z) + 1.0f) * 0.5f;
        const volatile float u = static_cast<float>((static_cast<long double>(rotated.x) * 0.4f + center) * reciprocal);
        store_material_float_x87(vertices + 0x24, u);
        const long double v = (static_cast<long double>(rotated.y) * 0.4f + center) * reciprocal;
        store_material_float_x87(vertices + 0x28, v);
        // FCOM treats unordered like an upper clamp; U compares the spilled
        // value, while V compares its still-extended expression.
        const long double u_capped = (compare_x87(u, 1.f) & 0x0500u) == 0x0100u ? u : 1.f;
        const auto u_floor = compare_x87(u_capped, 0.f);
        store_material_float_x87(vertices + 0x24, u_capped);
        store_material_float_x87(vertices + 0x24, u_floor & 0x4100u ? 0.f : u_capped);
        const long double v_capped = (compare_x87(v, 1.f) & 0x0500u) == 0x0100u ? v : 1.f;
        store_material_float_x87(vertices + 0x28, v_capped);
        store_material_float_x87(vertices + 0x28, compare_x87(v_capped, 0.f) & 0x4100u ? 0.f : v_capped);
    }
}

// rend_dxg.dll [100509B0, 10050B35).
void __cdecl dxg_traversal_finish_materials_100509b0(Word front, Word back, Byte bump) {
    Word vertices = 0, indices = 0;
    const Word color = bump ? 0 : ~Word{0};
    for (SignedWord i = 0; i < static_cast<SignedWord>(front); ++i)
        append_material_polygon(dxg_traversal_front_polygons_100c2998[i],
                                dxg_traversal_front_passes_100b9ce8[i], vertices, indices, true, color);
    for (SignedWord i = 0; i < static_cast<SignedWord>(back); ++i)
        append_material_polygon(dxg_traversal_back_polygons_100ba118[i],
                                dxg_traversal_back_passes_100b9ee8[i], vertices, indices, false, color);
    if (bump && dxg_traversal_rotation_ready_100c322c)
        dxg_traversal_reflect_materials_1004e030(dxg_traversal_material_vertices_100bc330, vertices);
    const Byte bind_format = !bump || dxg_traversal_rotation_ready_100c322c;
    if (lock_dxg_batch_vertices_10052e90(material_vertex_stride, material_vertex_format, bind_format, vertices) &&
        lock_dxg_batch_indices_10052fd0(indices)) {
        append_final_vertices(dxg_traversal_material_vertices_100bc330, vertices);
        append_final_indices(dxg_traversal_material_indices_100c2b98, indices);
        draw_dxg_batch_indexed_100530c0(4, 0, ~Word{0});
    }
}

// rend_dxg.dll [1004E220, 1004EB2E).
void __cdecl dxg_traversal_draw_materials_1004e220(Byte* entry, Word pass) {
    Word pending_vertices = 0, front = 0, back = 0;
    for (; entry; entry = read<Byte*>(entry + 0x1c)) {
        const auto* const material = read<const Byte*>(entry);
        const auto* const pass_record = read<const Byte*>(material + 0x5c) + 0x24 + 0x1c * pass;
        if (read<Word>(pass_record) == 2 && !device_option(0x45)) continue;

        const auto* const geometry = read<const Byte*>(entry + 0x14);
        const auto* const far_section = read<const Byte*>(entry + 8);
        const auto* const near_section = read<const Byte*>(entry + 4);
        const Word pitch = read<std::uint16_t>(geometry + 0x14);
        const Word far_index = read<std::uint16_t>(far_section + 0x176);
        const Word near_index = read<std::uint16_t>(near_section + 0x176);
        const auto* const positions = read<const Byte*>(geometry + 4);
        const auto* const weights = read<const Byte*>(geometry + 8);
        const auto* const far_positions = positions + 0xc * pitch * far_index;
        const auto* const near_positions = positions + 0xc * pitch * near_index;
        const auto* const far_weights = weights + 4 * pitch * far_index;
        const auto* const near_weights = weights + 4 * pitch * near_index;
        const auto count = read<SignedWord>(read<const Byte*>(geometry + 0xc) + 4 * far_index);
        const auto* const normals = read<const Byte*>(geometry) + 0x18 * pitch * read<std::uint16_t>(entry + 0xc);
        const bool decreasing = entry[0xe] || !dxg_traversal_distance_enabled_100ab154;

        const auto appearance = [&] {
            return read<void*>(read<const Byte*>(material + 0x5c) + 8 + 4 * dxg_appearance_pass_100aac9c);
        };
        if (dxg_active_appearance_100b6bd8 != appearance()) {
            if (pending_vertices) {
                draw_dxg_batch_indexed_100530c0(4, 0, ~Word{0});
                pending_vertices = 0;
            }
            if (front + back) {
                dxg_traversal_finish_materials_100509b0(front, back, 0);
                front = back = 0;
                dxg_traversal_material_cache_100c3218 = 0;
            }
            auto* const next = appearance();
            if (dxg_active_appearance_100b6bd8 != next) {
                call_member(next, 0xc);
                dxg_active_appearance_100b6bd8 = next;
            }
        }
        const Word near_lane = prepare_material_strip(near_section, far_section, near_positions, far_positions,
                                                     near_weights, far_weights, normals, pass_record, count,
                                                     decreasing);
        const Word first_lane = decreasing ? near_lane : near_lane - 1;
        if (const auto* const polygon = read<const Byte*>(entry + 0x30)) {
            if (front >= 128u) {
                if (pending_vertices) {
                    draw_dxg_batch_indexed_100530c0(4, 0, ~Word{0});
                    pending_vertices = 0;
                }
                dxg_traversal_finish_materials_100509b0(front, back, 0);
                front = back = 0;
                dxg_traversal_material_cache_100c3218 = 0;
            }
            dxg_traversal_front_polygons_100c2998[front] = polygon;
            dxg_traversal_front_passes_100b9ce8[front++] = pass_record;
        }
        if (const auto* const polygon = read<const Byte*>(entry + 0x34)) {
            if (back >= 128u) {
                if (pending_vertices) {
                    draw_dxg_batch_indexed_100530c0(4, 0, ~Word{0});
                    pending_vertices = 0;
                }
                dxg_traversal_finish_materials_100509b0(front, back, 0);
                front = back = 0;
                dxg_traversal_material_cache_100c3218 = 0;
            }
            dxg_traversal_back_polygons_100ba118[back] = polygon;
            dxg_traversal_back_passes_100b9ee8[back++] = pass_record;
        }
        const Word strip_vertices = 2 * static_cast<Word>(count);
        if (static_cast<SignedWord>(strip_vertices) > 2) {
            if (strip_vertices < 10 && pending_vertices + strip_vertices <= 0x800u) {
                if (!pending_vertices && !lock_final_batch(material_vertex_stride, material_vertex_format)) break;
                append_final_vertices(material_vertex(first_lane), strip_vertices);
                append_material_triangles(pending_vertices, strip_vertices);
                pending_vertices += strip_vertices;
            } else {
                if (pending_vertices) {
                    draw_dxg_batch_indexed_100530c0(4, 0, ~Word{0});
                    pending_vertices = 0;
                }
                if (!lock_final_batch(material_vertex_stride, material_vertex_format)) break;
                append_final_vertices(material_vertex(first_lane), strip_vertices);
                append_batch_strip_indices(strip_vertices);
                draw_dxg_batch_indexed_100530c0(5, 0, ~Word{0});
            }
        }
        dxg_traversal_material_lane_100ab148 = near_lane;
        dxg_traversal_material_cache_100c3218 = reinterpret_cast<Word>(near_section);
    }
    if (pending_vertices) draw_dxg_batch_indexed_100530c0(4, 0, ~Word{0});
    if (front + back) dxg_traversal_finish_materials_100509b0(front, back, 0);
}

// rend_dxg.dll [1004D1F0, 1004D4E8).
void __cdecl dxg_traversal_flush_1004d1f0(Word pass, Byte lighting) {
    const Byte bump_enabled = dxg_traversal_bump_enabled_100ab140;
    const auto* const renderer = renderer_bytes();
    dxg_traversal_material_cache_100c3218 = 0;
    const bool allow_bump = bump_enabled && renderer[0x2a] && renderer[0x29] && texture_pass_word();
    const Byte override = dxg_vertex_projection_override_100b6bbc;
    auto* texture = dxg_traversal_texture_head_100c3224;
    const bool allow_effect = !override && !read<Word>(renderer + 0x25) && dxg_device_buffers_100b6ac4[1];
    dxg_traversal_bump_effect_active_100c3254 = 0;
    bool render_light = true;
    bool try_effect = true;
    const Word pass_offset = pass * 0x1c;
    for (; texture; texture = read<Byte*>(texture + 0x40)) {
        auto* const material = read<Byte*>(read<Byte*>(texture + 0x38));
        const auto* const record = read<const Byte*>(material + 0x5c) + pass_offset + 0x24;
        const bool bump = read<Word>(record) == 4 && read<SignedWord>(record + 4) > 1;
        if (!bump || allow_bump) {
            if (lighting && !allow_effect && render_light == bump) {
                render_light = !bump;
                set_render_light(render_light);
            }
            dxg_scene_apply_record_1003bd90(texture, nullptr, 0, 0);
            if (bump) {
                flush_wrap_stage(0);
                flush_bump_filters();
                if (try_effect) {
                    try_effect = false;
                    if (allow_effect) {
                        const auto* const entry = read<const Byte*>(texture + 0x38);
                        const auto* const current = entry ? read<const Byte*>(entry) : nullptr;
                        auto* const overlay = current ? read<Byte*>(current + 0x50) : nullptr;
                        if (overlay) {
                            dxg_scene_apply_record_1003bd90(overlay, nullptr, 1, 1);
                            flush_wrap_stage(1);
                        }
                        dxg_traversal_bump_effect_active_100c3254 =
                            dxg_begin_item_bump_effect_10028c80(texture_pass_word() == 1);
                    }
                }
                if (!dxg_traversal_bump_effect_active_100c3254 && !dxg_traversal_rotation_ready_100c322c) {
                    dxg_scene_rotation_matrix_100609c0(dxg_traversal_bump_rotation_100ba0f0,
                                                       read<float>(renderer_bytes() + 0x11), 0.f, 0.f);
                    dxg_traversal_rotation_ready_100c322c = 1;
                }
                draw_flush_bump_materials(read<Byte*>(texture + 0x38), pass);
            } else {
                if (dxg_traversal_bump_effect_active_100c3254) {
                    try_effect = true;
                    dxg_end_item_bump_effect_10028f10();
                    dxg_traversal_bump_effect_active_100c3254 = 0;
                }
                dxg_traversal_draw_materials_1004e220(read<Byte*>(texture + 0x38), pass);
            }
        }
        write<Byte*>(texture + 0x38, nullptr);
        write<Byte*>(texture + 0x3c, nullptr);
    }
    dxg_traversal_rotation_ready_100c322c = 0;
    if (lighting && !render_light) set_render_light(1);
    if (dxg_traversal_bump_effect_active_100c3254) {
        dxg_end_item_bump_effect_10028f10();
        dxg_traversal_bump_effect_active_100c3254 = 0;
    }
    auto* const plain = dxg_traversal_plain_head_100c321c;
    dxg_traversal_texture_head_100c3224 = nullptr;
    if (plain) {
        reset_dxg_texture_binding_1003bd60(0);
        reset_dxg_texture_binding_1003bd60(1);
        dxg_traversal_draw_materials_1004e220(dxg_traversal_plain_head_100c321c, pass);
        dxg_traversal_plain_head_100c321c = nullptr;
        dxg_traversal_plain_tail_100c3220 = nullptr;
    }
}

// rend_dxg.dll [100117A0, 10011999).
void __fastcall dxg_traversal_prepare_final_100117a0(Byte* region) {
    if (!region[0xc]) return;
    const auto* basis = call_member<const Byte*>(dxg_scene_view_100c589c, 0x10);
    call_member(dxg_active_renderer_100b5aa0, 0x180);
    constexpr Word states[][2]{{0x0e, 0}, {0x17, 4}, {0x2f, 0}, {0x13, 5},
                               {0x14, 6}, {0x1b, 1}, {0x0f, 1}, {0x18, 1}};
    for (const auto& state : states) set_render_state(state[0], state[1]);
    constexpr Word stage_values[]{2, 2, 0, 2, 2, 0};
    for (Word i = 0; i != 6; ++i) set_final_stage(i + 1, stage_values[i]);
    set_render_state(0x89, 0);
    if (read<Byte*>(region + 0xa9)) {
        const float forward[]{read<float>(basis), read<float>(basis + 0xc), read<float>(basis + 0x18)};
        dxg_scene_apply_record_1003bd90(read<void*>(region + 0x15), nullptr, 0, 0);
        prepare_final_ribbons(region, forward);
    }
    if (!read<Byte*>(region + 0xad)) return;
    set_render_state(0x1b, 0);
    set_render_state(0x0f, 0);
    set_final_stage(1, 4);
    reset_dxg_texture_binding_1003bd60(0);
    const float up[]{read<float>(basis + 4), read<float>(basis + 0x10), read<float>(basis + 0x1c)};
    const float side[]{read<float>(basis + 8), read<float>(basis + 0x14), read<float>(basis + 0x20)};
    prepare_final_triangles(region, up, side);
    set_render_state(0x1b, 1);
    set_render_state(0x0f, 1);
}

// rend_dxg.dll [100119A0, 10011DCF).
void __fastcall dxg_traversal_draw_final_100119a0(Byte* region, void*, Byte* scene) {
    if (!region[0xc]) return;
    final_projection();
    if (auto* branch = read<Byte*>(scene + 0x24132)) {
        const auto* caps = call_member<const Byte*>(dxg_active_renderer_100b5aa0, 0xac);
        if (read<SignedWord>(caps + 0x10) > 0) {
            set_final_modulation(2);
            dxg_scene_apply_record_1003bd90(read<void*>(region + 0xd), nullptr, 0, 0);
            for (auto& vertex : dxg_final_screen_vertices_100b5ae0) vertex.diffuse = 0xffffffffu;
            set_render_state(0x0f, 0);
            set_render_state(0x13, 2);
            set_render_state(0x14, 2);
            final_branch(branch);
            set_render_state(0x13, 5);
            set_render_state(0x14, 6);
            set_render_state(0x0f, 1);
        }
    }
    dxg_scene_apply_record_1003bd90(read<void*>(region + 0x11), nullptr, 0, 0);
    set_final_modulation(4);
    auto* queue = reinterpret_cast<DxgTraversalQueue*>(region + 0xb1);
    clear_final_records(queue);
    collect_final_records(queue, read<Byte*>(region + 0x95), read<Word>(region));
    collect_final_records(queue, read<Byte*>(region + 0x99), read<Word>(region + 4));
    collect_final_records(queue, read<Byte*>(region + 0x9d), read<Word>(region + 8));
    dxg_final_draw_sorted_10012830(region, nullptr, queue);
    clear_final_records(queue);
    set_final_modulation(2);
    dxg_final_draw_records_10012e30(region, nullptr, read<Byte*>(region + 0xa1), region + 0x55);
    dxg_final_draw_records_10012e30(region, nullptr, read<Byte*>(region + 0xa5), region + 0x19);
}

// 10011DD0. Each visible leaf submits a separate, clipped triangle fan.
void __fastcall dxg_final_draw_leaf_10011dd0(Byte* leaf) {
    constexpr float minimum = 1e-6f;
    const auto radius_status = final_compare(read<float>(leaf + 0x58), minimum) & (x87_c0 | x87_c3);
    if (radius_status == x87_c0 || radius_status == x87_c3) return;
    const auto* matrix = dxg_final_matrix_100b5be4;
    const auto* point = leaf + 0x48;
    const float clip_x = static_cast<float>(final_leaf_dot(matrix, point));
    const float clip_y = static_cast<float>(final_leaf_dot(matrix + 0x10, point));
    const float clip_z = static_cast<float>(final_leaf_dot(matrix + 0x20, point));
    const auto w = final_leaf_dot(matrix + 0x30, point);
    if (final_less(w, minimum)) return;
    const float inv_w = static_cast<float>(1.L / w);
    const float x = static_cast<float>(static_cast<long double>(clip_x) * inv_w);
    const float y = static_cast<float>(static_cast<long double>(clip_y) * inv_w);
    const float z = static_cast<float>(static_cast<long double>(clip_z) * inv_w);
    const auto* eye = call_member<const Byte*>(dxg_scene_view_100c589c, 0x20);
    const auto dx = static_cast<long double>(read<float>(eye)) - x;
    const auto dy = static_cast<long double>(read<float>(eye + 4)) - y;
    const auto size = (final_distance(final_distance(dy * dy + dx * dx)) *
                       (static_cast<long double>(read<float>(leaf + 0x58)) * 0.25L)) *
                      (static_cast<long double>(inv_w) * 0.5L);
    const auto span_x = dxg_final_scale_x_100a7c30 * size;
    const float span_y = static_cast<float>(dxg_final_scale_y_100a7c34 * size);
    const auto center_x = static_cast<long double>(dxg_final_half_width_100a7c40) * x +
                          dxg_final_half_width_100a7c40;
    const float center_y = static_cast<float>(-(static_cast<long double>(dxg_final_half_height_100a7c44) * y) +
                                              dxg_final_half_height_100a7c44);
    const FinalScreenRect rect{static_cast<float>(center_x - span_x),
                               static_cast<float>(static_cast<long double>(center_y) - span_y),
                               static_cast<float>(span_x + center_x),
                               static_cast<float>(static_cast<long double>(span_y) + center_y)};
    if (!rect.visible()) return;
    fill_final_screen_quad(rect, z, inv_w);
    if (!lock_final_batch(0x20, 0x1c4)) return;
    append_final_vertices(dxg_final_screen_vertices_100b5ae0, 4);
    constexpr std::uint16_t indices[]{0, 1, 2, 3};
    append_final_indices(indices, 4);
    draw_dxg_batch_indexed_100530c0(6, 0, 0xffffffffu);
}

// 10012830. Color comes from the sorted record. Lock only when a quad survives clipping.
void __fastcall dxg_final_draw_sorted_10012830(Byte*, void*, DxgTraversalQueue* queue) {
    if (!queue) return;
    auto* node = queue_begin(queue);
    const float scale_x = 0.5f * dxg_final_scale_x_100a7c30;
    const float scale_up = -0.75f * dxg_final_scale_y_100a7c34;
    const float scale_down = 0.25f * dxg_final_scale_y_100a7c34;
    if (node == &queue->end) return;
    auto* matrix = dxg_final_matrix_100b5be4;
    std::uint16_t base = 0;
    for (; node != &queue->end; node = next_inline(node)) {
        auto* record = queued_item(node);
        const auto x = final_sorted_dot(matrix, record);
        const auto y = final_sorted_dot(matrix + 0x10, record);
        const auto z = final_sorted_dot(matrix + 0x20, record);
        const auto w_dot = final_sorted_dot(matrix + 0x30, record);
        if (!(w_dot > 1e-6L) || !std::isfinite(static_cast<double>(w_dot))) continue;
        const float inv_w = static_cast<float>(1.L / w_dot);
        const float depth = static_cast<float>(z * inv_w);
        const float center_x = static_cast<float>((x * inv_w) * dxg_final_half_width_100a7c40 +
                                                  dxg_final_half_width_100a7c40);
        const auto center_y = -((y * inv_w) * dxg_final_half_height_100a7c44) + dxg_final_half_height_100a7c44;
        const auto extent = static_cast<long double>(read<float>(record + 0x20)) * inv_w;
        const auto span_x = scale_x * extent;
        const FinalScreenRect rect{static_cast<float>(static_cast<long double>(center_x) - span_x),
                                   static_cast<float>(scale_up * extent + center_y),
                                   static_cast<float>(span_x + center_x),
                                   static_cast<float>(extent * scale_down + center_y)};
        if (!std::isfinite(rect.left) || !std::isfinite(rect.top) ||
            !std::isfinite(rect.right) || !std::isfinite(rect.bottom) ||
            !std::isfinite(depth) || !std::isfinite(inv_w)) continue;
        if (!rect.visible()) continue;
        record[0x37] = record[0x28];
        const auto color = read<Word>(record + 0x34);
        for (auto& vertex : dxg_final_screen_vertices_100b5ae0) vertex.diffuse = color;
        fill_final_screen_quad(rect, depth, inv_w);
        if (base + 4u > 0x800u) {
            draw_dxg_batch_indexed_100530c0(4, 0, 0xffffffffu);
            base = 0;
        }
        if (!base) {
            if (!lock_final_batch(0x20, 0x1c4)) return;
            matrix = dxg_final_matrix_100b5be4;
        }
        append_final_screen_quad(base);
        base += 4;
    }
    if (base) draw_dxg_batch_indexed_100530c0(4, 0, 0xffffffffu);
}

// 10012E30. The texture list starts at the supplied region field. Flush on
// a texture change, not on each record.
void __fastcall dxg_final_draw_records_10012e30(Byte*, void*, Byte* record, const Byte* textures) {
    if (!record) return;
    const float scale_x = 0.5f * dxg_final_scale_x_100a7c30;
    const float scale_y = 0.5f * dxg_final_scale_y_100a7c34;
    for (auto& vertex : dxg_final_screen_vertices_100b5ae0) vertex.diffuse = 0xffffffffu;
    void* bound = nullptr;
    std::uint16_t base = 0;
    for (; record; record = next_final_record(record)) {
        const auto* matrix = dxg_final_matrix_100b5be4;
        const float x = static_cast<float>(final_textured_dot(matrix, record, true));
        const float y = static_cast<float>(final_textured_dot(matrix + 0x10, record, false));
        const float z = static_cast<float>(final_textured_dot(matrix + 0x20, record, false));
        const auto w_extended = final_textured_dot(matrix + 0x30, record, false);
        const float w = static_cast<float>(w_extended);
        if (!final_greater(w_extended, dxg_final_near_100a7c48) || !final_less(w, dxg_final_far_100a7c4c)) continue;
        const float inv_w = static_cast<float>(1.L / w);
        const float depth = static_cast<float>(static_cast<long double>(z) * inv_w);
        const auto center_x = (static_cast<long double>(x) * inv_w) * dxg_final_half_width_100a7c40 +
                              dxg_final_half_width_100a7c40;
        const auto center_y = -((static_cast<long double>(y) * inv_w) * dxg_final_half_height_100a7c44) +
                              dxg_final_half_height_100a7c44;
        const auto extent = static_cast<long double>(read<float>(record + 0x20)) * inv_w;
        const auto span_x = scale_x * extent;
        const float span_y = static_cast<float>(extent * scale_y);
        const FinalScreenRect rect{static_cast<float>(center_x - span_x),
                                   static_cast<float>(center_y - span_y),
                                   static_cast<float>(center_x + span_x),
                                   static_cast<float>(static_cast<long double>(span_y) + center_y)};
        if (!std::isfinite(rect.left) || !std::isfinite(rect.top) ||
            !std::isfinite(rect.right) || !std::isfinite(rect.bottom) ||
            !std::isfinite(depth) || !std::isfinite(inv_w)) continue;
        if (!rect.visible()) continue;
        fill_final_screen_quad(rect, depth, inv_w);
        auto* texture = read<void*>(textures + 4 * record[0x29]);
        if (texture != bound) {
            if (base) draw_dxg_batch_indexed_100530c0(4, 0, 0xffffffffu);
            base = 0;
            dxg_scene_apply_record_1003bd90(texture, nullptr, 0, 0);
            bound = texture;
        }
        if (base + 4u > 0x800u) {
            draw_dxg_batch_indexed_100530c0(4, 0, 0xffffffffu);
            base = 0;
        }
        if (!base && !lock_final_batch(0x20, 0x1c4)) return;
        append_final_screen_quad(base);
        base += 4;
    }
    if (base) draw_dxg_batch_indexed_100530c0(4, 0, 0xffffffffu);
}

// 10053A20 maps the negated camera origin through the current scope basis.
void __fastcall get_dxg_scope_camera_direction_10053a20(void* scope, void*, float* direction) {
    const auto* basis = read<const Byte*>(static_cast<const Byte*>(scope) + 0x2032);
    for (unsigned lane = 0; lane < 3; ++lane)
        nr2003::core::binding_store_float(direction + lane, -static_cast<long double>(read<float>(basis + 0x24 + lane * 4)));
    auto* bytes = reinterpret_cast<Byte*>(direction);
    transform_plane_normal_10060860(bytes, basis, bytes);
}

// 1002EA20 returns the projected radius and publishes the direction length as binary32.
long double __fastcall measure_dxg_plain_vertex_projection_1002ea20(
    const void* vertices, void*, float* length_output, float* direction) {
    const auto* bounds = static_cast<const Byte*>(vertices) + 0x10;
    volatile float span[3];
    for (unsigned lane = 0; lane < 3; ++lane) {
        const auto* cell = bounds + lane * 4;
        span[lane] = static_cast<float>(static_cast<long double>(read<float>(cell + 0xc)) - read<float>(cell));
    }

    const auto* planes = call_member<const Byte*>(dxg_scene_view_100c589c, 0x34);
    const long double edge = read<float>(planes);
    const auto depth = static_cast<long double>(read<float>(planes + 0xc)) - read<float>(planes + 8);
    volatile float scale = static_cast<float>((edge + edge) / depth);
    get_dxg_scope_camera_direction_10053a20(dxg_scene_scope_100c58a4, nullptr, direction);

    const long double x = direction[0], y = direction[1], z = direction[2];
    const auto direction_length = __builtin_elementwise_sqrt((x * x + y * y) + z * z);
    *static_cast<volatile float*>(length_output) = static_cast<float>(direction_length);
    const long double size_x = span[0], size_y = span[1], size_z = span[2];
    constexpr long double quarter = 0.25L;
    const auto radius = __builtin_elementwise_sqrt(
        (size_x * size_x * quarter + size_y * size_y * quarter) + size_z * size_z * quarter);
    return (radius / direction_length) * scale;
}

// 100549F0 stores these four binary32 words without floating-point conversion.
void __fastcall set_dxg_traversal_fog_100549f0(void*, void*, const Byte* color, Word threshold) {
    fog_float_bits(dxg_traversal_fog_color_100ab184[0]) = read<Word>(color);
    const Word green = read<Word>(color + 4);
    fog_float_bits(dxg_traversal_view_threshold_100c58ac) = threshold;
    fog_float_bits(dxg_traversal_fog_color_100ab184[1]) = green;
    fog_float_bits(dxg_traversal_fog_color_100ab184[2]) = read<Word>(color + 8);
}

namespace {

// 100591B0. The native matrix rounds Z and W before adding the diagonal.
void extra_pass_matrix(float* matrix, const Byte* plane, const float* light) {
    const long double facing[]{-static_cast<long double>(light[0]), -static_cast<long double>(light[1]),
                               -static_cast<long double>(light[2]), 0.0L};
    float coefficients[4];
    std::memcpy(coefficients, plane, sizeof coefficients);
    const auto product = [&](unsigned row, unsigned column) { return facing[column] * coefficients[row]; };
    const auto x = product(0, 0);
    const auto y = product(1, 1);
    const float z = static_cast<float>(product(2, 2));
    const auto w = product(3, 3);
    const float rounded_w = static_cast<float>(w);
    const float diagonal = static_cast<float>(-(((w + z) + y) + x));
    const long double products[]{x, y, z, rounded_w};
    for (unsigned row = 0; row != 4; ++row) {
        for (unsigned column = 0; column != 4; ++column) {
            const auto value = row == column ? products[row] + diagonal : product(row, column);
            nr2003::core::binding_store_float(matrix + 4 * row + column, value);
        }
    }
}

void apply_extra_clip_planes(const Byte* item, const Byte* indices, SignedWord count) {
    for (SignedWord plane = 0; plane < count; ++plane, indices += 4) {
        const Word bits = read<Word>(indices);
        const bool reverse = (bits & 0x80000000u) != 0;
        const Word index = reverse ? 0u - bits : bits;
        float coefficients[4];
        std::memcpy(coefficients, item + 0x158 + 16 * index, sizeof coefficients);
        if (reverse) {
            for (unsigned i = 0; i != 3; ++i) coefficients[i] = -coefficients[i];
            coefficients[3] = static_cast<float>(static_cast<long double>(0.01f) - coefficients[3]);
        }
        const auto* const context = read<const Byte*>(renderer_bytes() + 0x96a4);
        auto* const device = context ? read<Byte*>(context + 0x32) : nullptr;
        using SetClipPlane = SignedWord (__stdcall*)(void*, Word, const float*);
        read<SetClipPlane>(read<const Byte*>(device) + 0xc0)(device, static_cast<Word>(plane), coefficients);
    }
    if (count > 0) set_render_state(0x98, (Word{1} << (count & 31)) - 1);
}

} // namespace

// 100593F0. Items that can use the stencil pass are left for 100599E0.
void __fastcall dxg_traversal_extra_queue_100593f0(
        Byte* scene, void*, float* light, volatile float* first, volatile float* second,
        DxgTraversalQueue* source, Word kind) {
    float facing[4];
    std::memcpy(facing, light, sizeof facing);
    call_member(dxg_active_renderer_100b5aa0, 0x180);
    constexpr Word states[][2]{{0xf, 0}, {0xe, 0}, {0x17, 4}, {0x2f, 0},
                                {0x1b, 1}, {0x13, 9}, {0x14, 1}, {0x89, 0}};
    for (const auto& state : states) set_render_state(state[0], state[1]);
    flush_stage_state(0, 1, 4);
    flush_stage_state(0, 2, 2);
    flush_stage_state(0, 3, 0);
    set_render_light(0);
    dxg_scene_vertex_mode_100b6be0 = 1;

    float world[16];
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, world);
    const auto opacity = read<Word>(scene + 0x2404e) ? extra_pass_ratio_10059920(first, second) : 0.0L;
    const Word gray = static_cast<Word>(truncate_10085ce4(opacity * 255.0L)) & 0xffu;
    dxg_vertex_packed_color_100aaca0 = 0xff000000u | gray * 0x010101u;
    for (auto* node = queue_begin(source); node != &source->end;) {
        auto* const item = queued_item(node);
        node = next_inline(node);
        auto* const related = read<Byte*>(item + 0xc);
        if (related && call_member<Byte>(related, 0x40) && has_texture_stencil() &&
            call_member<Byte>(dxg_active_renderer_100b5aa0, 0x1e8)) continue;

        if (!scene[0x24039]) {
            for (unsigned lane = 0; lane != 3; ++lane) facing[lane] = -read<float>(item + 0x54 + lane * 4);
            facing[3] = 0.0f;
        }
        dxg_active_scene_100c5894 = item;
        const auto count = read<SignedWord>(item + 0x4a0);
        for (SignedWord i = 0; i < count; ++i) {
            if (read<Word>(item + 0x130 + 4 * i) != kind) continue;
            const auto* const plane = item + 0x90 + 16 * i;
            const auto dot = (static_cast<long double>(read<float>(plane + 8)) * facing[2] +
                              static_cast<long double>(read<float>(plane + 4)) * facing[1]) +
                              static_cast<long double>(read<float>(plane)) * facing[0];
            if (dot < 0.0L) continue;

            float projection[16];
            extra_pass_matrix(projection, plane, facing);
            const auto clip_count = read<SignedWord>(item + 0x478 + 4 * i);
            const auto clip_limit = config_word<SignedWord>(dxg_texture_config_100b5c14, 0x2e);
            apply_extra_clip_planes(item, item + 0x3d8 + 16 * i, clip_count < clip_limit ? clip_count : clip_limit);
            multiply_dxg_transform_1000bd55(dxg_active_renderer_100b5aa0, nullptr, 0x100, projection);
            auto* const target = read<Byte*>(item + 0xc);
            if (target) {
                auto* const destination = read<Byte*>(target + 0x4ac);
                const auto* const attachment = read<const Byte*>(item + 0x4ac);
                copy_attachment_words(destination, attachment, 0x44, 3);
                copy_attachment_words(destination, attachment, 0x74, 16);
                copy_attachment_words(destination, attachment, 0x50, 9);
            }
            if (call_member<Byte>(read<void*>(item + 0x4a8), 0xc, target ? target : item)) {
                auto* const receiver = target ? read<Byte*>(item + 0xc) : item;
                call_member(read<void*>(receiver + 0x4ac), 0x18);
            }
            call_member(dxg_active_renderer_100b5aa0, 0x158, Word{0});
            set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 0x100, world);
            set_render_state(0x98, 0);
        }
    }
    dxg_active_scene_100c5894 = nullptr;
    set_render_light(1);
}

// 100599E0..10059E33. Neither the scene receiver nor its light-vector argument is read.
void __fastcall dxg_traversal_extra_queue_100599e0(Byte*, void*, float*, DxgTraversalQueue* source,
                                                volatile float* first, volatile float* second) {
    const long double ratio = extra_pass_ratio_10059920(first, second);
    auto* const renderer = dxg_active_renderer_100b5aa0;
    float opacity;
    nr2003::core::binding_store_float(&opacity, ratio);
    call_member(renderer, 0x180);
    if (!has_texture_stencil() || !call_member<Byte>(dxg_active_renderer_100b5aa0, 0x1e8)) return;

    set_render_state(0xf, 0);
    set_render_state(0x1b, 1);
    set_render_state(0x13, 1);
    set_render_state(0x14, 2);
    bool drew_stencil = false;
    for (auto* node = queue_begin(source); node != &source->end;) {
        auto* const next = next_inline(node);
        auto* const item = queued_item(node);
        auto* const resource = read<void*>(item + 0xc);
        if (resource && call_member<Byte>(resource, 0x40)) {
            drew_stencil = true;
            set_render_state(0x34, 1);
            set_render_state(0x35, 1);
            set_render_state(0x3a, 0xffffffffu);
            set_render_state(0x3b, 0xffffffffu);
            set_render_state(0xe, 0);
            set_render_state(9, 1);
            set_render_state(0x38, 8);
            set_extra_pass_cull(false);
            set_render_state(0x36, 7);
            set_render_state(0x37, 1);
            set_render_state(0x2f, 0);
            draw_stencil_attachment(item);

            set_extra_pass_cull(true);
            set_render_state(0x36, 8);
            set_render_state(0x37, 1);
            draw_stencil_attachment(item);
        }
        node = next;
    }
    if (drew_stencil) {
        set_render_state(7, 0);
        set_render_state(0x1c, 0);
        set_render_state(0x36, 1);
        set_render_state(0x37, 1);
        set_render_state(0x39, 1);
        set_render_state(0x38, 4);
        const auto* rect = call_member<const Byte*>(dxg_scene_view_100c589c, 0x40);
        set_render_state(0x1b, 1);
        set_render_state(0x13, 9);
        set_render_state(0x14, 1);
        flush_stage_state(0, 1, 2);
        flush_stage_state(0, 2, 0);
        set_dxg_cull_mode_1000c278(dxg_active_renderer_100b5aa0, nullptr, 1);

        const Word gray = static_cast<Word>(truncate_10085ce4(static_cast<long double>(opacity) * 255.f)) & 0xffu;
        const Word color = 0xff000000u | gray * 0x010101u;
        const Word x = read<Word>(rect);
        const Word y = read<Word>(rect + 4);
        const Word width = read<Word>(rect + 8) - x + 1u;
        const Word height = read<Word>(rect + 0xc) - y + 1u;
        // rect is already in absolute backbuffer coordinates; suppress the 2D scissor origin
        // offset in fill_dxg_integer_rectangle_1000aa70 so small viewports are not double-shifted.
        auto* const renderer_mem = reinterpret_cast<Byte*>(dxg_active_renderer_100b5aa0);
        const Word saved_origin_x = read<Word>(renderer_mem + 0x63);
        const Word saved_origin_y = read<Word>(renderer_mem + 0x67);
        write(renderer_mem + 0x63, Word{0});
        write(renderer_mem + 0x67, Word{0});
        call_member(dxg_active_renderer_100b5aa0, 0x84, static_cast<SignedWord>(x), static_cast<SignedWord>(y),
                    static_cast<SignedWord>(width), static_cast<SignedWord>(height), static_cast<const void*>(&color));
        write(renderer_mem + 0x63, saved_origin_x);
        write(renderer_mem + 0x67, saved_origin_y);

        const Word view_cull = call_member<Word>(dxg_scene_view_100c589c, 0x30);
        set_dxg_cull_mode_1000c278(dxg_active_renderer_100b5aa0, nullptr, view_cull);
        set_render_state(0x34, 0);
        set_render_state(7, 1);
        set_render_state(0xe, 1);
        set_render_state(9, 2);
        if (top_view_fog_enabled()) set_render_state(0x1c, 1);
        set_traversal_filters_1001dd10(&dxg_device_config_100b6138);
    }
    set_render_state(0x1b, 0);
}

// 100581E0 does not read the scene receiver.
Byte __fastcall dxg_traversal_begin_top_view_100581e0(Byte*) {
    constexpr Word initial[][2]{{0x19, 7}, {8, 3}, {9, 2}, {0x17, 4}, {0x2f, 0},
                                {0x0e, 1}, {7, 1}, {0x1b, 0}, {0x1d, 1}, {0x1c, 0}};
    for (const auto& state : initial) set_render_state(state[0], state[1]);
    set_traversal_filters_1001dd10(&dxg_device_config_100b6138);
    clear_traversal_renderer_flag_10009ce0(dxg_active_renderer_100b5aa0);
    constexpr Word after_filters[][2]{{0x88, 1}, {0x91, 0}, {0x93, 0},
                                      {0x92, 0}, {0x94, 0}, {0x8d, 1}};
    for (const auto& state : after_filters) set_render_state(state[0], state[1]);
    if (!top_view_fog_enabled()) return 0;

    set_render_state(0x1c, 1);
    set_render_state(0x8c, 1);
    auto* const density_frame = dxg_scene_render_state_100aaf3c;
    const Word density = fog_float_bits(dxg_traversal_view_threshold_100c58ac);
    call_member<SignedWord>(density_frame, 8, Word{0x26}, density);

    const long double red = dxg_traversal_fog_color_100ab184[0];
    auto* const frame = dxg_scene_render_state_100aaf3c;
    const auto set = member<SignedWord, Word, Word>(frame, 8);
    const auto channel = [](long double value) {
        return static_cast<Word>(truncate_10085ce4(value * 255.f));
    };
    // Only red is reduced to a byte. Green and blue can set bits in higher lanes.
    const Word red_word = (channel(red) | 0xffffff00u) << 8;
    const Word green_word = (red_word | channel(dxg_traversal_fog_color_100ab184[1])) << 8;
    set(frame, 0x22, green_word | channel(dxg_traversal_fog_color_100ab184[2]));

    if (config_byte(dxg_texture_config_100b5c14, 0x2d)) {
        const auto* context = read<const Byte*>(renderer_bytes() + 0x96a4);
        auto* device = context ? read<Byte*>(context + 0x32) : nullptr;
        // The native dispatch requires a device when this option is set.
        using SetState = SignedWord (__stdcall*)(void*, Word, Word);
        const auto method = read<SetState>(read<const Byte*>(device) + 0xc8);
        method(device, 0x30, 1);
    }
    return 1;
}

namespace {
using VisibilityReal = long double;
using nr2003::core::binding_sincos;
using nr2003::core::binding_store_float;

constexpr SignedWord geometry_stride = 0x4d0;
constexpr SignedWord band_stride = 0x40;

struct [[gnu::packed, gnu::may_alias]] VisibilityWord { Word value; };

volatile VisibilityWord& visibility_word(Byte* address) {
    return *reinterpret_cast<volatile VisibilityWord*>(address);
}

float visibility_round(VisibilityReal value) {
    const volatile float stored = static_cast<float>(value);
    return stored;
}

unsigned visibility_compare(VisibilityReal left, float right) {
    const auto rhs = static_cast<VisibilityReal>(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}

bool visibility_less(unsigned status) {
    return (status & (x87_c0 | x87_c2)) == x87_c0;
}

const Byte* visibility_band(const Byte* geometry, SignedWord band) {
    return geometry + 0x50 + band * band_stride;
}

VisibilityReal visibility_edge(const Byte* band, VisibilityReal phase) {
    return phase * read<float>(band + 4) + read<float>(band);
}

SignedWord visibility_find_band(const Byte* geometry, SignedWord seed, float phase, float target) {
    auto* band = visibility_band(geometry, seed);
    while (visibility_less(visibility_compare(visibility_edge(band, phase), target))) {
        band += band_stride;
        ++seed;
    }
    do {
        band -= band_stride;
        --seed;
    } while (!(visibility_compare(visibility_edge(band, phase), target) & (x87_c0 | x87_c3)));
    return seed;
}

VisibilityReal visibility_cubic(const Byte* terms, VisibilityReal phase) {
    return ((phase * read<float>(terms) + read<float>(terms + 4)) * phase +
            read<float>(terms + 8)) * phase + read<float>(terms + 12);
}

VisibilityReal visibility_rate(const Byte* geometry, bool straight, float across) {
    if (straight) return read<float>(geometry + 0x0c);
    const auto radius = static_cast<VisibilityReal>(read<float>(geometry + 0x3c)) - across;
    return 1.0L / (radius * read<float>(geometry + 0x48));
}

} // namespace

// 10060510. The threshold test is ordered and strict.
void normalize_scene_direction_10060510(Byte* normal) {
    const auto z = static_cast<VisibilityReal>(read<float>(normal + 8));
    const auto y = static_cast<VisibilityReal>(read<float>(normal + 4));
    const auto x = static_cast<VisibilityReal>(read<float>(normal));
    const auto length = __builtin_sqrtl((x * x + y * y) + z * z);
    const auto magnitude = __builtin_fabsl(length);
    constexpr VisibilityReal minimum = 0x1.79ca1p-67f;
    if (minimum > magnitude) {
        visibility_word(normal).value = 0x3f800000;
        visibility_word(normal + 4).value = 0;
        visibility_word(normal + 8).value = 0;
        return;
    }
    const auto reciprocal = 1.0L / length;
    binding_store_float(normal, reciprocal * read<float>(normal));
    binding_store_float(normal + 4, reciprocal * read<float>(normal + 4));
    binding_store_float(normal + 8, reciprocal * read<float>(normal + 8));
}

namespace {

struct VisibilityBasis {
    float sine, cosine;
    float center_x = 0.0f, center_y = 0.0f;
};

void write_visibility_clip(const Byte* geometry, bool straight, const Byte* band, float left,
                           const VisibilityBasis& basis, Byte* clip, Byte* indices,
                           Byte* count, Word plane) {
    float boundary_x, boundary_y;
    if (straight) {
        boundary_x = visibility_round(static_cast<VisibilityReal>(left) * read<float>(geometry + 0x38) +
                                      basis.center_x);
        boundary_y = visibility_round(static_cast<VisibilityReal>(left) * read<float>(geometry + 0x3c) +
                                      basis.center_y);
    } else {
        const auto radius = static_cast<VisibilityReal>(read<float>(geometry + 0x3c)) - left;
        boundary_x = visibility_round(static_cast<VisibilityReal>(basis.sine) * radius +
                                      read<float>(geometry + 0x28));
        boundary_y = visibility_round(static_cast<VisibilityReal>(read<float>(geometry + 0x2c)) -
                                      radius * basis.cosine);
    }
    const auto edge_slope = visibility_rate(geometry, straight, left) * read<float>(band + 4);
    const auto scaled_cosine = static_cast<VisibilityReal>(basis.cosine) * edge_slope;
    visibility_word(clip + 8).value = 0;
    binding_store_float(clip, -scaled_cosine - basis.sine);
    binding_store_float(clip + 4, static_cast<VisibilityReal>(basis.cosine) - edge_slope * basis.sine);
    normalize_scene_direction_10060510(clip);

    auto& previous_count = visibility_word(count - 4);
    const Word preceding = previous_count.value;
    const Word previous_index = 4u * (plane - 1u) + preceding;
    const auto y = static_cast<VisibilityReal>(boundary_y) * read<float>(clip + 4);
    const auto x = static_cast<VisibilityReal>(boundary_x) * read<float>(clip);
    visibility_word(indices + 4u * previous_index).value = 0u - plane;
    const Word next_previous_count = previous_count.value + 1u;
    auto& current_count = visibility_word(count);
    const Word current = current_count.value;
    previous_count.value = next_previous_count;
    const auto distance = y + x;
    visibility_word(indices + 4u * (4u * plane + current)).value = plane;
    const Word next_current_count = current_count.value + 1u;
    binding_store_float(clip + 0x0c, -distance);
    current_count.value = next_current_count;
}

// 10049C00..1004A1CA. The first clip plane and unused output lanes stay untouched.
Word __fastcall sample_visibility_10049c00(const Byte* track, void*, Byte* planes, Byte* clips,
        Byte* indices, Byte* counts, Byte* skip, float along, float across, float radius,
        float world_x, float world_y, Byte* cache) {
    const auto count = read<SignedWord>(track + 0x1c);
    const Word saved = visibility_word(cache).value;
    const auto cached_band = static_cast<SignedWord>(static_cast<const volatile Byte*>(cache)[2]);
    SignedWord segment = static_cast<SignedWord>(saved & 0x7fff);
    if (segment >= count) segment = 0;
    const auto last = static_cast<SignedWord>(Word(count) - 1u);
    auto* geometry = read<const Byte*>(track + 0x30) + Word(segment) * geometry_stride;
    auto comparison = visibility_compare(along, read<float>(geometry + 4));
    while (visibility_less(comparison) && segment > 0) {
        geometry -= geometry_stride;
        --segment;
        comparison = visibility_compare(along, read<float>(geometry + 4));
    }
    while (segment < last && !(visibility_compare(along, read<float>(geometry + geometry_stride + 4)) & x87_c0)) {
        geometry += geometry_stride;
        ++segment;
    }

    const bool straight = read<Word>(geometry) == 1;
    const auto station = static_cast<VisibilityReal>(along) - read<float>(geometry + 4);
    VisibilityBasis basis;
    if (straight) basis.sine = visibility_round(-static_cast<VisibilityReal>(read<float>(geometry + 0x38)));
    const auto normalized = station * read<float>(geometry + 0x0c);
    const float phase = visibility_round(normalized);
    if (straight) {
        basis.center_x = visibility_round(station * read<float>(geometry + 0x3c) + read<float>(geometry + 0x28));
        basis.center_y = visibility_round(static_cast<VisibilityReal>(read<float>(geometry + 0x2c)) -
                                          station * read<float>(geometry + 0x38));
        basis.cosine = read<float>(geometry + 0x3c);
    } else {
        // FSINCOS receives a float angle derived from the unrounded phase.
        const float heading = visibility_round(normalized * read<float>(geometry + 0x48) +
                                               read<float>(geometry + 0x44));
        binding_sincos(heading, basis.cosine, basis.sine);
    }

    const auto max_seed = read<SignedWord>(geometry + 0x4c);
    const auto seed = cached_band > max_seed ? max_seed : cached_band;
    const auto first = visibility_find_band(geometry, seed, phase,
                                            visibility_round(static_cast<VisibilityReal>(across) - radius));
    const auto last_band = visibility_find_band(geometry, seed, phase,
                                                visibility_round(static_cast<VisibilityReal>(across) + radius));
    Word used = 0;
    for (auto band_index = first; band_index <= last_band && used < 10; ++band_index, ++used) {
        const auto* band = visibility_band(geometry, band_index);
        const auto* next = band + band_stride;
        const float left = visibility_round(visibility_edge(band, phase));
        const float right = visibility_round(visibility_edge(next, phase));
        const auto inverse_width = 1.0L / (static_cast<VisibilityReal>(phase) * read<float>(band + 0x0c) +
                                           read<float>(band + 8));
        const float fraction = visibility_round((static_cast<VisibilityReal>(across) - left) * inverse_width);
        const auto delta = visibility_cubic(band + 0x28, phase);
        const auto height_base = visibility_cubic(band + 0x10, phase);
        const float height = visibility_round(height_base + delta * fraction);
        const float across_slope = visibility_round(-(delta * inverse_width));

        const auto* tangent = band;
        float tangent_across, tangent_fraction;
        if (!(visibility_compare(across, right) & x87_c0)) {
            tangent = next;
            tangent_across = right;
            tangent_fraction = 0.0f;
        } else {
            const unsigned left_status = visibility_compare(across, left) & (x87_c0 | x87_c3);
            const bool interior = left_status == 0 || left_status == (x87_c0 | x87_c3);
            tangent_across = interior ? across : left;
            tangent_fraction = interior ? fraction : 0.0f;
        }

        const bool band_straight = read<Word>(geometry) == 1;
        const auto scale = visibility_rate(geometry, band_straight, tangent_across);
        const auto delta_tangent = ((static_cast<VisibilityReal>(phase) * read<float>(tangent + 0x38) +
                                     read<float>(tangent + 0x3c)) * phase + read<float>(tangent + 0x30)) *
                                   tangent_fraction;
        const auto height_tangent = (static_cast<VisibilityReal>(phase) * read<float>(tangent + 0x20) +
                                     read<float>(tangent + 0x24)) * phase + read<float>(tangent + 0x18);
        const auto edge_tangent = static_cast<VisibilityReal>(tangent_fraction) * read<float>(tangent + 0x0c) +
                                  read<float>(tangent + 4);
        const auto coupled = edge_tangent * across_slope;

        auto* output = planes + 0x10 * used;
        auto* clip_count = counts + 4 * used;
        visibility_word(output + 8).value = 0x3f800000;
        visibility_word(clip_count).value = 0;
        const auto slope = (delta_tangent + height_tangent) + coupled;
        visibility_word(skip + 4 * used).value = 0;
        const auto along_slope = -(scale * slope);
        const auto normal_x = static_cast<VisibilityReal>(basis.cosine) * along_slope -
                              static_cast<VisibilityReal>(across_slope) * basis.sine;
        binding_store_float(output, normal_x);
        const auto normal_y = along_slope * basis.sine + static_cast<VisibilityReal>(across_slope) * basis.cosine;
        binding_store_float(output + 4, normal_y);
        const auto y = normal_y * world_y;
        const auto x = normal_x * world_x;
        binding_store_float(output + 0x0c, -((y + x) + height));

        if (used) write_visibility_clip(geometry, band_straight, band, left, basis, clips + 0x10 * used,
                                        indices, clip_count, used);
    }
    visibility_word(cache).value = (Word(first) << 16) | Word(segment);
    return used;
}
} // namespace

namespace {

const VisibilityWord& light_operand(const Byte* address) {
    return *reinterpret_cast<const VisibilityWord*>(address);
}

unsigned compare_light_float(const VisibilityWord& left, const VisibilityWord& right) {
    float a, b;
    std::memcpy(&a, &left, sizeof(a));
    std::memcpy(&b, &right, sizeof(b));
    if (a > b) return 0x0000u;
    if (a < b) return 0x0100u;
    if (a == b) return 0x4000u;
    return 0x4500u;
}

bool light_bounds_contain(const Byte* bounds, const Byte* position) {
    for (unsigned axis = 0; axis != 8; axis += 4) {
        const auto& point = light_operand(position + axis);
        if (compare_light_float(point, light_operand(bounds + axis)) & x87_c0) return false;
        const auto upper = compare_light_float(point, light_operand(bounds + 0x0c + axis));
        const auto side = upper & (x87_c0 | x87_c3);
        if (side != x87_c0 && side != x87_c3) return false;
    }
    return true;
}

const Byte* point_light_red_or_green(const Byte* light) {
    float red, green;
    std::memcpy(&red, light + 0x30, sizeof(red));
    std::memcpy(&green, light + 0x34, sizeof(green));
    return light + (green < red ? 0x30 : 0x34);
}

const Byte* point_light_peak(const Byte* light) {
    const auto* candidate = point_light_red_or_green(light);
    float cand, blue;
    std::memcpy(&cand, candidate, sizeof(cand));
    std::memcpy(&blue, light + 0x38, sizeof(blue));
    return cand > blue ? candidate : light + 0x38;
}

void add_light_float(float& sum, const Byte* source) {
    float addend;
    std::memcpy(&addend, source, sizeof(addend));
    sum += addend;
}

void add_weighted_light_float(float& sum, const Byte* source, long double weight) {
    float addend;
    std::memcpy(&addend, source, sizeof(addend));
    sum = static_cast<float>(weight * static_cast<long double>(addend) + static_cast<long double>(sum));
}

} // namespace

Byte __fastcall dxg_light_bounds_contain_1005db90(const Byte* bounds, void*, const Byte* position) {
    return light_bounds_contain(bounds, position);
}

const Byte* __fastcall dxg_find_point_light_leaf_1005e800(const Byte* split, void*, const Byte* position, Word depth) {
    for (;;) {
        ++depth;
        if (light_bounds_contain(split + 4, position)) {
            const auto* first = read<const Byte*>(split + 0x40);
            if (split[0x3c]) return first;
            const auto* leaf = dxg_find_point_light_leaf_1005e800(first, nullptr, position, depth);
            if (leaf || __builtin_bit_cast(SignedWord, depth) >= 3) return leaf;
        }
        if (!split[0x38] || !light_bounds_contain(split + 0x20, position)) return nullptr;
        const auto* second = read<const Byte*>(split + 0x44);
        if (split[0x3d]) return second;
        split = second;
    }
}

long double __fastcall dxg_sample_point_light_100173e0(const Byte* light, void*, float* direction, const Byte* position) {
    float delta[3];
    const auto difference = [&](unsigned axis) {
        return static_cast<long double>(read<float>(position + axis)) - read<float>(light + 0x48 + axis);
    };
    binding_store_float(delta, difference(0));
    binding_store_float(delta + 1, difference(4));
    const auto z = difference(8);
    binding_store_float(delta + 2, z);
    // The z product uses both the extended subtraction and its stored float.
    const auto zz = z * delta[2];
    const auto yy = static_cast<long double>(delta[1]) * delta[1];
    const auto xx = static_cast<long double>(delta[0]) * delta[0];
    float attenuation;
    binding_store_float(&attenuation, 1.0L / (((zz + yy) + xx) + 0x1.5798eep-27f));
    normalize_scene_direction_10060510(reinterpret_cast<Byte*>(delta));

    const auto scale = static_cast<long double>(read<float>(point_light_peak(light))) * attenuation;
    for (unsigned axis = 0; axis != 3; ++axis)
        binding_store_float(direction + axis, static_cast<long double>(delta[axis]) * scale + direction[axis]);
    return attenuation;
}

namespace {

const Byte* find_item_light_leaf(const Byte* split, const Byte* position) {
    if (!split) return nullptr;
    if (dxg_light_bounds_contain_1005db90(split + 4, nullptr, position)) {
        const auto* first = read<const Byte*>(split + 0x40);
        if (split[0x3c]) return first;
        if (const auto* leaf = dxg_find_point_light_leaf_1005e800(first, nullptr, position, 1)) return leaf;
    }
    if (!split[0x38] || !dxg_light_bounds_contain_1005db90(split + 0x20, nullptr, position)) return nullptr;
    const auto* second = read<const Byte*>(split + 0x44);
    return split[0x3d] ? second : dxg_find_point_light_leaf_1005e800(second, nullptr, position, 1);
}

void write_item_light(Byte* packet, const float* ambient, const float* diffuse, const float* direction) {
    constexpr VisibilityWord one{0x3f800000};
    const auto cap = [&](const float* color) {
        const auto& value = light_operand(reinterpret_cast<const Byte*>(color));
        return (compare_light_float(value, one) & (x87_c0 | x87_c3)) == 0 ? one.value : value.value;
    };
    const Word ambient_red = cap(ambient);
    const Word ambient_green = cap(ambient + 1);
    const Word ambient_blue = cap(ambient + 2);
    const Word diffuse_red = cap(diffuse);
    const Word diffuse_green = cap(diffuse + 1);
    const Word diffuse_blue = cap(diffuse + 2);
    const auto store = [packet](unsigned offset, Word bits) { visibility_word(packet + offset).value = bits; };
    store(0, 0);
    store(0x04, diffuse_red);
    store(0x0c, diffuse_blue);
    store(0x14, diffuse_red);
    store(0x1c, diffuse_blue);
    store(0x08, diffuse_green);
    store(0x18, diffuse_green);
    store(0x2c, ambient_blue);
    store(0x10, one.value);
    store(0x20, one.value);
    store(0x24, ambient_red);
    store(0x30, one.value);
    store(0x28, ambient_green);
    store(0x40, __builtin_bit_cast(Word, direction[0]));
    store(0, 3);
    store(0x44, __builtin_bit_cast(Word, direction[1]));
    store(0x48, __builtin_bit_cast(Word, direction[2]));
}

} // namespace

// The scene and split leaf both lend their existing light lists.
void __fastcall dxg_traversal_prepare_item_1005a4f0(Byte* scene_bytes, void*, Byte* item) {
    const TraversalScene scene{scene_bytes};
    if (scene.lighting()) return;
    const auto* attachment = read<const Byte*>(item + 0x4ac);
    if (!(attachment[0x0c] & 1)) return;
    const auto* position = attachment + 0x44;

    float ambient[3]{};
    float diffuse[3]{};
    float direction[3]{0.f, 0.f, -2.f};
    Word count = scene.field<Word>(0x24019);
    if (count) {
        auto* entries = scene.field<const Byte*>(0x24025);
        if (const auto* leaf = find_item_light_leaf(scene.branch(0x24096), position)) {
            entries = read<const Byte*>(leaf + 0x6c);
            count = read<Word>(leaf + 0x60);
        }
        for (; count; --count, entries += sizeof(void*)) {
            const auto* light = read<const Byte*>(entries);
            const auto weight = dxg_sample_point_light_100173e0(light, nullptr, direction, position);
            for (unsigned lane = 0; lane != 3; ++lane)
                add_weighted_light_float(diffuse[lane], light + 0x30 + lane * 4, weight);
            for (unsigned lane = 0; lane != 3; ++lane)
                add_weighted_light_float(ambient[lane], light + 0x3c + lane * 4, weight);
        }
        for (unsigned lane = 0; lane != 3; ++lane)
            add_light_float(ambient[lane], scene_bytes + 0x2403a + lane * 4);
    } else {
        const auto* entries = scene.field<const Byte*>(0x24035);
        for (Word left = scene.field<Word>(0x24029); left; --left, entries += sizeof(void*)) {
            const auto* light = read<const Byte*>(entries);
            for (unsigned lane = 0; lane != 3; ++lane)
                add_light_float(direction[lane], light + 0x24 + lane * 4);
            for (unsigned lane = 0; lane != 3; ++lane)
                add_light_float(diffuse[lane], light + 0x0c + lane * 4);
            for (unsigned lane = 0; lane != 3; ++lane)
                add_light_float(ambient[lane], light + 0x18 + lane * 4);
        }
    }

    normalize_scene_direction_10060510(reinterpret_cast<Byte*>(direction));
    write_item_light(item + 0x14, ambient, diffuse, direction);
}

// 10027340..100273F0.
void __fastcall dxg_traversal_prepare_visibility_10027340(Byte* item, void*, Byte* track) {
    auto* profile = read<Byte*>(item + 0x4ac);
    const Word along = visibility_word(profile + 0x38).value;
    const Word across = visibility_word(profile + 0x3c).value;
    if (track) {
        const Word y = visibility_word(profile + 0x48).value;
        const Word x = visibility_word(profile + 0x44).value;
        const Word count = sample_visibility_10049c00(track, nullptr, item + 0x90, item + 0x158,
            item + 0x3d8, item + 0x478, item + 0x130, __builtin_bit_cast(float, along),
            __builtin_bit_cast(float, across), 4.0f, __builtin_bit_cast(float, x),
            __builtin_bit_cast(float, y), item + 0x88);
        visibility_word(item + 0x4a0).value = count;
        return;
    }
    visibility_word(item + 0x90).value = 0;
    visibility_word(item + 0x94).value = 0;
    visibility_word(item + 0x98).value = 0x3f800000;
    visibility_word(item + 0x9c).value = 0;
    visibility_word(item + 0x130).value = 0;
    visibility_word(item + 0x478).value = 0;
    visibility_word(item + 0x4a0).value = 1;
}

// 10022320 and 100223B0 set and reset the effect's timed scalar inputs.
void __fastcall dxg_traversal_effect_enter_10022320(Byte* effect, void*, void* time) {
    if (!time || !read<const Byte*>(effect + 0x3c)) return;
    using SetScalar = void (__thiscall*)(void*, float);
    for (SignedWord i = 0; i < read<SignedWord>(effect + 0x40); ++i) {
        const auto* const row = read<const Byte*>(effect + 0x3c) + Word(i) * 0xc;
        if (auto* const receiver = read<Byte*>(row)) {
            const auto setter = read<SetScalar>(read<const Byte*>(receiver));
            const auto ticks = static_cast<SignedWord>(truncate_10085ce4(
                static_cast<long double>(read<float>(row + 8)) * read<double>(static_cast<const Byte*>(time))));
            setter(receiver, static_cast<float>(ticks % read<SignedWord>(row + 4)));
        }
    }
}

void __fastcall dxg_traversal_effect_leave_100223b0(Byte* effect) {
    if (!read<const Byte*>(effect + 0x3c)) return;
    for (SignedWord i = 0; i < read<SignedWord>(effect + 0x40); ++i) {
        const auto* const row = read<const Byte*>(effect + 0x3c) + Word(i) * 0xc;
        if (auto* const receiver = read<Byte*>(row)) call_member<void>(receiver, 0, 0.0f);
    }
}

// 10059E40 and 10059EA0 bracket a temporary near-plane adjustment.
void __fastcall dxg_traversal_save_projection_10059e40(Byte*, void*, float scale) {
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 3, savedProjection_100c5838);
    const auto* const clip = call_member<const Byte*>(dxg_scene_view_100c589c, 0x34);
    auto shift = static_cast<long double>(scale) * read<float>(clip);
    if (shift > 1.0L) shift = 1.0L;
    auto* const view = dxg_scene_view_100c589c;
    const float farDepth = read<float>(clip + 4);
    const auto nearDepth = static_cast<float>(shift + read<float>(clip));
    call_member(view, 0x48, nearDepth, farDepth);
}

void __fastcall dxg_traversal_restore_projection_10059ea0(Byte*) {
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, savedProjection_100c5838);
}

namespace {
bool outside_split_plane(const Byte* bounds, const Byte* plane, unsigned opposite) {
    const auto sign = [plane](unsigned offset) { return read<Word>(plane + offset) >> 31; };
    const unsigned corner = ((sign(0) << 2) | (sign(4) << 1) | sign(8)) ^ opposite;
    const auto product = [&](unsigned axis, unsigned high) {
        return static_cast<long double>(read<float>(bounds + 4 * (axis + 3 * high))) *
               read<float>(plane + 4 * axis);
    };
    const auto y = product(1, (corner >> 1) & 1u);
    const auto z = product(2, corner & 1u);
    const auto yz = (corner & 3u) == 2 ? y + z : z + y;
    const auto dot = yz + product(0, corner >> 2);
    return dot > -static_cast<long double>(read<float>(plane + 12));
}
}

// 10053CB0 distinguishes a rejected, intersecting, or fully contained box.
Byte __fastcall dxg_traversal_test_split_10053cb0(void* scope, void*, const Byte* bounds, Byte* saved) {
    auto* const bytes = static_cast<Byte*>(scope);
    auto& inside = bytes[0x20b0];
    const Byte previous = inside;
    *saved = previous;
    if (!bounds[0x18] || previous) return 1;

    const auto* const planes = read<const Byte*>(bytes + 0x2032) + 0x64;
    for (unsigned i = 0; i != 6; ++i) {
        if (outside_split_plane(bounds, planes + i * 0x14, 0)) {
            inside = 0;
            return 0;
        }
    }
    for (unsigned i = 0; i != 6; ++i) {
        if (outside_split_plane(bounds, planes + i * 0x14, 7)) {
            inside = 0;
            return 1;
        }
    }
    inside = 1;
    return 1;
}

// The stack word in 1005FDB0 and 1005FE70 is only forwarded to recursion.
void __fastcall dxg_traversal_split_1005fdb0(Byte* branch, void*, Byte*) {
    draw_split_branch<dxg_traversal_draw_split_10051b50>(branch);
}

void __fastcall dxg_traversal_split_1005fe70(Byte* branch, void*, Byte*) {
    draw_split_branch<dxg_traversal_draw_split_10051d50>(branch);
}

// The two split queues store their keys at different offsets.
void __fastcall dxg_traversal_queue_10059ec0(DxgTraversalQueue* queue, void*, Byte* item) {
    store_view_depth(item + 0x1cd, item + 0x1c1);
    insert_depth_item<0x1cd>(queue, item,
        depth_queue_pool(dxg_traversal_pool_100d2140, dxg_traversal_pool_guard_100d2130));
}

void __fastcall dxg_traversal_queue_1005a0d0(DxgTraversalQueue* queue, void*, Byte* item) {
    store_view_depth(item + 0x48, read<Byte*>(item + 0x30) + 0x44);
    insert_depth_item<0x48>(queue, item,
        depth_queue_pool(dxg_traversal_pool_100d7160, dxg_traversal_pool_guard_100d7150));
}

void __fastcall dxg_traversal_split_1005fc10(Byte* branch, void*, DxgTraversalQueue* queue) {
    visit_split(branch,
        [queue](Byte* child) { dxg_traversal_queue_1005a0d0(queue, nullptr, child); },
        [queue](Byte* child) { dxg_traversal_split_1005fc10(child, nullptr, queue); });
}

void __fastcall dxg_traversal_split_1005fce0(Byte* branch, void*, DxgTraversalQueue* queue) {
    visit_split(branch,
        [queue](Byte* child) { dxg_traversal_queue_10059ec0(queue, nullptr, child); },
        [queue](Byte* child) { dxg_traversal_split_1005fce0(child, nullptr, queue); });
}

// 1005D360 refreshes the attached position and both basis layouts.
void __fastcall dxg_traversal_update_view_1005d360(Byte* scene) {
    struct Pose { Word position[3]; Word basis[9]; };
    for (auto* node = read<Byte*>(scene + 0x2413a); node; node = read<Byte*>(node + 4)) {
        auto* const source = read<Byte*>(read<Byte*>(node) + 0x38);
        if (!source) continue;
        Pose pose;
        call_member(source, 0x14, pose.position, pose.basis);
        auto* const attachment = read<Byte*>(read<Byte*>(node) + 0x30);
        if (!attachment) continue;
        call_member(attachment + 0x2c, 0, pose.position[0], pose.position[1], pose.position[2]);
        for (unsigned i = 0; i != 9; ++i) write(attachment + 0x50 + i * sizeof(Word), pose.basis[i]);

        const auto row1x = read<Word>(attachment + 0x5c);
        const auto row2x = read<Word>(attachment + 0x68);
        const auto row0x = read<Word>(attachment + 0x50);
        write(attachment + 0x78, row1x);
        const auto row1y = read<Word>(attachment + 0x60);
        write(attachment + 0x7c, row2x);
        const auto row2y = read<Word>(attachment + 0x6c);
        write(attachment + 0x88, row1y);
        const auto row0z = read<Word>(attachment + 0x58);
        write(attachment + 0x74, row0x);
        write(attachment + 0x8c, row2y);
        const auto row1z = read<Word>(attachment + 0x64);
        write(attachment + 0x94, row0z);
        const auto row2z = read<Word>(attachment + 0x70);
        write(attachment + 0x98, row1z);
        write(attachment + 0x80, Word{0});
        write(attachment + 0x90, Word{0});
        write(attachment + 0x9c, row2z);
        write(attachment + 0xa0, Word{0});
    }
}

// 1005A2D0 sets light zero. The device direction and returned vector use opposite signs.
__declspec(noinline) void __fastcall dxg_traversal_lighting_1005a2d0(
        Byte* scene, void*, float* facing, volatile float* diffuse_out, volatile float* ambient_out) {
    auto* const list = read<const Byte*>(scene + 0x24035);
    const auto* const light = read<const Byte*>(list);
    Word diffuse[3]{read<Word>(light + 0x0c), read<Word>(light + 0x10), read<Word>(light + 0x14)};
    const auto* axis = reinterpret_cast<const float*>(light + 0x24);
    const float x = axis[0];
    const float y = axis[1];
    const Word z = read<Word>(light + 0x2c);
    Word ambient[3]{read<Word>(light + 0x18), read<Word>(light + 0x1c), read<Word>(light + 0x20)};
    const auto clamp = [](Word bits) {
        float value;
        std::memcpy(&value, &bits, sizeof(value));
        return value > 1.0f ? Word{0x3f800000} : bits;
    };
    for (auto& color : ambient) color = clamp(color);
    for (auto& color : diffuse) color = clamp(color);

    nr2003::core::binding_store_float(facing, -x);
    fog_float_bits(facing[3]) = 0;
    nr2003::core::binding_store_float(facing + 1, -y);
    nr2003::core::binding_store_float(facing + 2, -static_cast<long double>(__builtin_bit_cast(float, z)));

    auto& packet = dxg_directional_light_100c56f0;
    for (auto& word : packet) word = 0;
    Word wx, wy;
    std::memcpy(&wx, &x, sizeof(wx));
    std::memcpy(&wy, &y, sizeof(wy));
    packet[16] = wx;
    packet[17] = wy;
    for (unsigned i = 0; i != 3; ++i) {
        packet[1 + i] = diffuse[i];
        packet[5 + i] = diffuse[i];
        packet[9 + i] = ambient[i];
    }
    packet[0] = 3;
    packet[4] = packet[8] = packet[12] = 0x3f800000;
    packet[18] = z;

    upload_directional_light();
    set_render_light(1);

    if (ambient_out)
        for (unsigned i = 0; i != 3; ++i) fog_float_bits(ambient_out[i]) = ambient[i];
    if (diffuse_out)
        for (unsigned i = 0; i != 3; ++i) fog_float_bits(diffuse_out[i]) = diffuse[i];
}

// 1005D530 sends the dirty scene vector's heading and length to its receivers.
void __fastcall dxg_traversal_update_time_1005d530(Byte* scene) {
    if (!scene[0x2416a]) return;
    const auto x = static_cast<long double>(read<float>(scene + 0x2415e));
    const bool nonzeroX = x != 0.0L;
    scene[0x2416a] = 0;
    const auto y = static_cast<long double>(read<float>(scene + 0x24162));
    float heading = 0.0f;
    if (nonzeroX || y != 0.0L) heading = static_cast<float>(nr2003::core::binding_atan(y, x));

    const auto z = static_cast<long double>(read<float>(scene + 0x24166));
    const float length = static_cast<float>(__builtin_sqrtl((x * x + y * y) + z * z));
    for (auto* node = read<Byte*>(scene + 0x2415a); node; node = read<Byte*>(node + 8)) {
        auto* const object = read<Byte*>(node);
        if (!object) continue;
        if (auto* const attachment = read<Byte*>(object + 0x30))
            call_member(attachment + 0x2c, 8, heading, 0.0f, 0.0f);
        if (auto* const scalar = read<void*>(node + 4)) call_member(scalar, 0, length);
    }
}

void __fastcall dxg_traversal_draw_first_10027210(Byte* item) { draw_instance_pass(item, 8, 0x10); }
void __fastcall dxg_traversal_draw_second_10027150(Byte* item) { draw_instance_pass(item, 0x10, 0x0c); }

Byte __cdecl dxg_traversal_capability_10006400() {
    return renderer_bytes()[0x9dc4] &&
        config_word<SignedWord>(dxg_texture_config_100b5c14, 0x15) >= 0x101 &&
        dxg_configured_stage_limit_100b5c20() >= 4;
}

void __cdecl dxg_traversal_set_pass_10051410(Byte flag) {
    dxg_traversal_distance_enabled_100ab154 = flag;
    const auto initial_lod = read<float>(renderer_bytes() + 0x9694);
    const auto view_scale = call_member<long double>(dxg_scene_view_100c589c, 0x24);
    dxg_traversal_distance_scale_100ab14c = static_cast<float>(view_scale / initial_lod);
    const auto live_lod = read<float>(renderer_bytes() + 0x9694);
    dxg_traversal_depth_scale_100ab150 = static_cast<float>(0.5L / live_lod + 0.5L);
}

void __cdecl dxg_traversal_appearance_callback_10054cf0() {
    set_render_state(0x0e, 0);
    set_render_state(0x17, 4);
    dxg_appearance_pass_100aac9c = 0xffffffffu;
    dxg_active_appearance_100b6bd8 = nullptr;
}

// 10054D70..10054E4C
void __cdecl dxg_traversal_begin_ambient_10054d70() {
    if (dxg_traversal_light_enabled_100ab159) {
        if (dxg_traversal_transition_guard_100ab190) {
            const Word pass = dxg_traversal_pass_100c58b4;
            if (pass != 1 && pass != 2 && pass != 4) return;
        }
        set_render_state(0x89, 1);
        auto* const frame = dxg_scene_render_state_100aaf3c;
        const auto set_state = member<SignedWord, Word, Word>(frame, 8);
        const Word ambient = packed_scene_color(dxg_traversal_light_color_100ab15c);
        set_state(frame, 0x8b, ambient);
        set_render_light(0);
    } else {
        set_render_state(0x89, 0);
    }
    dxg_traversal_pass_100c58b4 = 3;
}

namespace {

void draw_late_effect(Byte* effect, Byte enabled) {
    dxg_traversal_effect_enter_10022320(effect, nullptr, read<void*>(effect + 0x44));
    call_member(read<void*>(effect + 0x30), enabled ? 0x10 : 0x0c);
    dxg_traversal_effect_leave_100223b0(effect);
}

void finish_late_effect_lighting() {
    if (!dxg_traversal_light_enabled_100ab159) return;
    dxg_traversal_finish_lighting_10054e50();
    dxg_appearance_pass_100aac9c = 0xffffffffu;
    dxg_active_appearance_100b6bd8 = nullptr;
}

} // namespace

// 10054E50..10054ECD
void __cdecl dxg_traversal_finish_lighting_10054e50() {
    if (dxg_traversal_transition_guard_100ab190) {
        const Word pass = dxg_traversal_pass_100c58b4;
        if (pass != 1 && pass != 2 && pass != 3) return;
    }
    if (dxg_traversal_pass_flag_100c58b8) {
        dxg_traversal_begin_ambient_10054d70();
    } else {
        set_render_state(0x89, 1);
        set_render_state(0x8b, 0xff000000u);
        if (dxg_traversal_light_enabled_100ab159) set_render_light(1);
    }
    dxg_traversal_pass_100c58b4 = 4;
}

// 10055A90. Keep the original packet but reload its receiver after changing the view.
void __fastcall dxg_traversal_draw_overlay_10055a90(Byte* scene, void*, Byte lighting) {
    auto* const packet = read<Byte*>(scene + 0x14) + 0x4b0;
    if (!packet[0x58]) return;
    float projection[16];
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
    call_member(dxg_scene_view_100c589c, 0x48, 0.15f, 5.f);
    auto* const item = read<Byte*>(scene + 0x14);
    dxg_traversal_pass_100c58b4 = 1;
    packet[0x59] = 1;
    dxg_appearance_pass_100aac9c = 0xffffffffu;
    dxg_active_appearance_100b6bd8 = nullptr;
    dxg_traversal_pass_flag_100c58b8 = 0;
    call_member(item, 0x48, packet);
    finish_lit_pass(lighting);
    dxg_traversal_pass_100c58b4 = 0;
    auto* const renderer = dxg_active_renderer_100b5aa0;
    dxg_traversal_pass_flag_100c58b8 = 0;
    set_dxg_transform_1000bcba(renderer, nullptr, 3, projection);
}

// 100592B0. Draw the reverse strip list between renderer state resets.
void __fastcall dxg_traversal_prepare_extra_100592b0(Byte* scene) {
    call_member(dxg_active_renderer_100b5aa0, 0x180);
    constexpr Word render_states[][2]{{0xe, 0}, {0x17, 4}, {0x2f, 0}, {0x1b, 1},
                                      {0x13, 5}, {0x14, 6}, {0xf, 1}};
    for (const auto& entry : render_states)
        call_member<SignedWord>(dxg_scene_render_state_100aaf3c, 8, entry[0], entry[1]);
    constexpr Word stages[]{4, 2, 0, 4, 2, 0};
    for (Word i = 0; i < 6; ++i) set_final_stage(i + 1, stages[i]);
    auto* const end = scene + 0x24076;
    for (auto* link = read<Byte*>(end + 4); link != end; link = read<Byte*>(link + 4))
        dxg_traversal_draw_extra_strip_10051940(read<Byte*>(link + 8));
    call_member(dxg_active_renderer_100b5aa0, 0x180);
}

// 100556E0. Fetch the previous link after drawing; callbacks can change the tree.
void __fastcall dxg_traversal_draw_overlay_100556e0(Byte*, void*, DxgTraversalQueue* queue, Byte lighting) {
    auto* const root = queue->end.left;
    if (!root) return;
    auto* const first = dxg_traversal_leftmost_10013ca0(root);
    if (first == &queue->end) return;
    auto* node = dxg_traversal_rightmost_1005d8b0(root);

    dxg_traversal_pass_flag_100c58b8 = 0;
    dxg_traversal_pass_100c58b4 = 1;
    for (;;) {
        auto* const item = queued_item(node);
        if (item[0x508]) {
            item[0x509] = 0;
            call_member(item, 0x48, item + 0x4b0);
            call_member(dxg_active_renderer_100b5aa0, 0x158, Word{0});
        }
        if (node == first) break;
        node = previous_inline(node);
    }
    if (lighting) {
        dxg_traversal_finish_lighting_10054e50();
        dxg_appearance_pass_100aac9c = 0xffffffffu;
        dxg_active_appearance_100b6bd8 = nullptr;
    }
    publish_pass(0, 0);
}

// 1004C530. Resizing a listed row keeps its place even if allocation fails.
Byte __fastcall dxg_allocate_view_cache_1004c530(Byte* row, void*, Word generation, Word faces, Word indices) {
    auto* const prior = read<void*>(row);
    if (prior) ::_memFree(prior);
    void* buffer = nullptr;
    const auto bytes = ((indices * 4 + faces * 6) * generation + indices) * 4;
    if (!::_memAlloc(&buffer, bytes)) buffer = nullptr;
    write(row, buffer);
    if (!buffer) return 0;

    if (!prior) {
        const auto count = dxg_view_cache_count_100bc320;
        dxg_view_cache_slots_100ba320[count] = row;
        dxg_view_cache_count_100bc320 = count + 1;
    }
    const auto tag = static_cast<std::uint16_t>(static_cast<Byte>(generation));
    write(row + 0x14, tag);
    write(row + 0x10, static_cast<std::uint16_t>(indices));
    write(row + 0x12, static_cast<std::uint16_t>(faces));
    const auto first = reinterpret_cast<std::uintptr_t>(buffer) + faces * tag * 24;
    const auto second = first + indices * tag * 12;
    write(row + 4, first);
    write(row + 8, second);
    write(row + 0xc, second + indices * tag * 4);
    row[0x16] = 1;
    return 1;
}

// 1004C620. A used row survives this sweep. Check the swapped row next.
void __cdecl dxg_traversal_finish_top_view_1004c620() {
    auto count = dxg_view_cache_count_100bc320;
    for (SignedWord index = 0; index < count;) {
        auto* const row = dxg_view_cache_slots_100ba320[index];
        if (row[0x16]) {
            row[0x16] = 0;
            ++index;
            continue;
        }
        auto* const buffer = read<void*>(row);
        write(row + 0x14, std::uint16_t{0});
        if (buffer) {
            ::_memFree(buffer);
            count = dxg_view_cache_count_100bc320;
        }
        dxg_view_cache_slots_100ba320[index] = dxg_view_cache_slots_100ba320[count - 1];
        write(row, static_cast<void*>(nullptr));
        dxg_view_cache_count_100bc320 = --count;
    }
}

namespace {

Byte* resolve_view_cache(Byte* geometry, unsigned selector, Byte* rebuilt) {
    const Word generation = read<Word>(geometry + selector) + 1;
    *rebuilt = 0;
    auto* const first = geometry + 0x191;
    auto* const second = geometry + 0x1a9;
    const auto matches = [generation](Byte* row) {
        const bool current = read<std::uint16_t>(row + 0x14) == generation;
        row[0x16] |= static_cast<Byte>(current);
        return current;
    };
    if (matches(first)) return first;
    if (matches(second)) return second;

    auto* const row = first[0x16] ? second : first;
    const Word faces = read<Word>(geometry + 0x1c) + read<Word>(geometry + 0x24) + read<Word>(geometry + 0x2c);
    dxg_allocate_view_cache_1004c530(row, nullptr, generation, faces, read<Word>(geometry + 0x14));
    *rebuilt = 1;
    return row;
}

} // namespace

Byte* __fastcall dxg_resolve_view_cache_first_1004c680(Byte* geometry, void*, Byte* rebuilt) {
    return resolve_view_cache(geometry, 0x84, rebuilt);
}

Byte* __fastcall dxg_resolve_view_cache_second_1004c700(Byte* geometry, void*, Byte* rebuilt) {
    return resolve_view_cache(geometry, 0x88, rebuilt);
}

// 10054ED0..10054FBC
void __fastcall dxg_traversal_draw_queue_10054ed0(Byte*, void*, DxgTraversalQueue* queue, Byte enabled) {
    dxg_appearance_pass_100aac9c = 0xffffffffu;
    dxg_active_appearance_100b6bd8 = nullptr;
    auto* const first = queue_begin(queue);
    if (first == &queue->end) return;

    dxg_traversal_pass_flag_100c58b8 = 0;
    dxg_traversal_pass_100c58b4 = 1;
    auto* const root = queue->end.left;
    for (auto* node = root ? dxg_traversal_rightmost_1005d8b0(root) : &queue->end;;) {
        draw_late_effect(queued_item(node), enabled);
        if (node == first) break;
        node = previous_inline(node);
    }
    finish_late_effect_lighting();
    publish_pass(0, 0);
}

// 10054FC0..1005512C
void __fastcall dxg_traversal_draw_detail_10054fc0(Byte* scene, void*, Byte enabled) {
    auto* entry = read<Byte*>(scene + 0x2413a);
    if (!entry) return;

    Word planes[6];
    std::memcpy(planes, call_member<const Byte*>(dxg_scene_view_100c589c, 0x34), sizeof(planes));
    const auto* const plane_bytes = reinterpret_cast<const Byte*>(planes);
    const auto near_depth = read<float>(plane_bytes);
    float extent;
    nr2003::core::binding_store_float(&extent,
        static_cast<long double>(read<float>(plane_bytes + 4)) - near_depth);
    const auto widened_far = [&] {
        Word bits;
        nr2003::core::binding_store_float(&bits, static_cast<long double>(extent) * 5.0f + near_depth);
        return bits;
    };

    const Word far = widened_far();
    call_member<Word>(dxg_scene_view_100c589c, 0x38, planes[0], far, planes[2], planes[3], planes[4], planes[5]);
    call_member(dxg_scene_view_100c589c, 0x3c);
    float saved_matrix[16];
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 3, saved_matrix);
    const Word draw_far = widened_far();
    call_member(dxg_scene_view_100c589c, 0x48, planes[0], draw_far);

    dxg_traversal_pass_flag_100c58b8 = 0;
    dxg_traversal_pass_100c58b4 = 1;
    do {
        draw_late_effect(read<Byte*>(entry), enabled);
        entry = read<Byte*>(entry + 4);
    } while (entry);
    finish_late_effect_lighting();

    auto* const view = dxg_scene_view_100c589c;
    const auto set_planes = member<Word, Word, Word, Word, Word, Word, Word>(view, 0x38);
    publish_pass(0, 0);
    set_planes(view, planes[0], planes[1], planes[2], planes[3], planes[4], planes[5]);
    call_member(dxg_scene_view_100c589c, 0x3c);
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, saved_matrix);
}

// 1005CC90 saves the three color vectors without converting their float bits.
void __fastcall dxg_traversal_save_lighting_1005cc90(Byte*) {
    const auto save = [](volatile Word* destination, volatile float* source) {
        for (unsigned i = 0; i != 3; ++i) destination[i] = fog_float_bits(source[i]);
    };
    save(dxg_saved_light_100c587c, dxg_traversal_light_100c56d0);
    save(dxg_saved_light_100c56e0, dxg_traversal_light_100c5758);
    save(dxg_saved_light_color_100ab16c, dxg_traversal_light_color_100ab15c);
}

// 10009450 reads the renderer's existing, unaligned child field.
void* __fastcall get_dxg_reset_child_10009450(DxgRenderer* renderer) {
    return read<void*>(reinterpret_cast<const Byte*>(renderer) + 0x9d92);
}

// 1005CD00 replaces light zero only for a scene without its own light.
void __fastcall dxg_traversal_select_lighting_1005cd00(Byte* scene, void*, const Byte* item) {
    if (TraversalScene{scene}.lighting()) return;
    auto& packet = dxg_directional_light_100c56f0;
    for (unsigned i = 0; i != 26; ++i) packet[i] = read<Word>(item + 0x14 + i * sizeof(Word));

    const auto sum = [&](unsigned lane) {
        const Word wa = packet[1 + lane];
        const Word wb = packet[9 + lane];
        float a, b;
        std::memcpy(&a, &wa, sizeof(a));
        std::memcpy(&b, &wb, sizeof(b));
        return static_cast<long double>(a) + static_cast<long double>(b);
    };
    const auto above_one = [](long double value) {
        return (visibility_compare(value, 1.f) & (x87_c0 | x87_c3)) == 0;
    };
    auto* const color = dxg_traversal_light_color_100ab15c;
    color[0] = static_cast<float>(sum(0));
    const auto green = sum(1);
    color[1] = static_cast<float>(green);
    const auto blue = sum(2);
    dxg_traversal_light_enabled_100ab159 = 1;
    color[2] = static_cast<float>(blue);
    // Green is still extended in the native comparison.
    if (above_one(color[0])) color[0] = 1.f;
    if (above_one(green)) color[1] = 1.f;
    if (above_one(color[2])) color[2] = 1.f;
    upload_directional_light();
}

// 1005CE00 disables the temporary light before reading the saved colors.
void __fastcall dxg_traversal_restore_lighting_1005ce00(Byte* scene) {
    if (!TraversalScene{scene}.lighting()) {
        set_render_light(0);
        dxg_traversal_light_enabled_100ab159 = 0;
    }
    const auto restore = [](volatile float* destination, const volatile Word* source) {
        for (unsigned i = 0; i != 3; ++i) fog_float_bits(destination[i]) = source[i];
    };
    restore(dxg_traversal_light_100c56d0, dxg_saved_light_100c587c);
    restore(dxg_traversal_light_100c5758, dxg_saved_light_100c56e0);
    restore(dxg_traversal_light_color_100ab15c, dxg_saved_light_color_100ab16c);
}

void __cdecl push_dxg_self_lighting_1005ce90(const void* diffuse, const void* specular,
                                             const void* ambient) {
    Word packet[26];
    for (unsigned i = 0; i != 26; ++i) packet[i] = dxg_directional_light_100c56f0[i];

    const auto override_rgb = [](Word* destination, const void* source) {
        if (const auto* bytes = static_cast<const Byte*>(source)) {
            for (unsigned i = 0; i != 3; ++i) destination[i] = read<Word>(bytes + i * sizeof(Word));
        }
    };
    override_rgb(packet + 1, diffuse);
    override_rgb(packet + 5, specular);
    override_rgb(packet + 9, ambient);

    const auto sum = [&](unsigned lane) {
        return static_cast<long double>(__builtin_bit_cast(float, packet[9 + lane])) +
               __builtin_bit_cast(float, packet[1 + lane]);
    };
    auto* const color = dxg_traversal_light_color_100ab15c;
    const auto red = sum(0);
    const Word old_red = fog_float_bits(color[0]);
    const Word old_green = fog_float_bits(color[1]);
    const Word old_blue = fog_float_bits(color[2]);
    auto& saved = dxg_saved_self_light_color_100ab178;
    saved[0] = old_red;
    saved[2] = old_blue;
    saved[1] = old_green;
    color[0] = static_cast<float>(red);
    const auto green = sum(1);
    color[1] = static_cast<float>(green);
    color[2] = static_cast<float>(sum(2));

    // Only Green is compared before rounding to binary32.
    const auto above_one = [](long double value) {
        return (visibility_compare(value, 1.f) & (x87_c0 | x87_c3)) == 0;
    };
    if (above_one(color[0])) fog_float_bits(color[0]) = 0x3f800000;
    if (above_one(green)) fog_float_bits(color[1]) = 0x3f800000;
    if (above_one(color[2])) fog_float_bits(color[2]) = 0x3f800000;

    const auto* renderer = renderer_bytes();
    dxg_traversal_pass_100c58b4 = 1;
    upload_directional_light(renderer, packet);
}

void __cdecl pop_dxg_self_lighting_1005cff0() {
    const auto& saved = dxg_saved_self_light_color_100ab178;
    const Word red = saved[0];
    const Word green = saved[1];
    const Word blue = saved[2];
    auto* const color = dxg_traversal_light_color_100ab15c;
    fog_float_bits(color[0]) = red;
    const auto* renderer = renderer_bytes();
    fog_float_bits(color[1]) = green;
    fog_float_bits(color[2]) = blue;
    dxg_traversal_pass_100c58b4 = 1;
    upload_directional_light(renderer, dxg_directional_light_100c56f0);
}

namespace {

void prepare_queue_child(Byte* item) {
    const Byte active = item[0x508];
    auto* const packet = item + 0x4b0;
    dxg_traversal_child_packet_100b6bf0 = packet;
    if (active) {
        item[0x509] = 0;
        call_member(read<void*>(packet), 0x18, Word{0});
        return;
    }

    auto* const child = get_dxg_reset_child_10009450(dxg_active_renderer_100b5aa0);
    write(packet, child);
    if (child) call_member(child, 0x18, Word{1});
    write(packet + 4, Word{0});
    write(packet + 8, Word{0});
    write(packet + 0xc, Word{1});
    write(packet + 0x10, Word{1});
    write(packet + 0x14, 1000.f);
    write(packet + 0x1c, Word{0});
    write(packet + 0x20, Word{0});
    write(packet + 0x24, Word{0});
    const auto* const translation = read<const Byte*>(item + 0x4ac) + 0x44;
    for (unsigned i = 0; i != 12; i += 4) write(packet + 0x28 + i, read<Word>(translation + i));
    std::memset(packet + 0x34, 0, 9 * sizeof(Word));
    write(packet + 0x34, 1.f);
    write(packet + 0x44, 1.f);
    write(packet + 0x54, 1.f);
}

} // namespace

// 10055130..10055422. The view byte is unused.
void __fastcall dxg_traversal_draw_queue_10055130(
        Byte* scene, void*, DxgTraversalQueue* queue, Byte lighting, Byte, Byte forward) {
    publish_pass(1, 0);
    dxg_active_appearance_100b6bd8 = nullptr;
    dxg_appearance_pass_100aac9c = 0xffffffffu;

    const Word saved_mask = dxg_draw_mask_100b6bd0;
    dxg_saved_draw_mask_100c57b4 = saved_mask;
    dxg_draw_mask_100b6bd0 = dxg_scene_draw_mask_100b6bd4;

    auto* const end = &queue->end;
    auto* const root = end->left;
    auto* const first = root ? dxg_traversal_leftmost_10013ca0(root) : end;
    if (forward) {
        dxg_traversal_save_lighting_1005cc90(scene);
        for (auto* node = first; node != end;) {
            auto* const next = dxg_traversal_next_10007440(node);
            auto* const item = queued_item(node);
            if (dxg_traversal_capability_10006400()) prepare_queue_child(item);
            dxg_traversal_select_lighting_1005cd00(scene, nullptr, item);
            dxg_traversal_draw_first_10027210(item);
            call_member(dxg_active_renderer_100b5aa0, 0x158, Word{0});
            node = next;
        }
        finish_lit_pass(lighting);
        publish_pass(0, 0);
        dxg_traversal_restore_lighting_1005ce00(scene);
    } else {
        if (first != end) {
            auto* node = dxg_traversal_rightmost_1005d8b0(root);
            dxg_traversal_save_lighting_1005cc90(scene);
            for (;;) {
                auto* const item = queued_item(node);
                dxg_traversal_select_lighting_1005cd00(scene, nullptr, item);
                dxg_traversal_draw_second_10027150(item);
                call_member(dxg_active_renderer_100b5aa0, 0x158, Word{0});
                if (node == first) break;
                node = previous_inline(node);
            }
            dxg_traversal_restore_lighting_1005ce00(scene);
        }
        finish_lit_pass(lighting);
        publish_pass(0, 0);
    }

    dxg_draw_mask_100b6bd0 = dxg_saved_draw_mask_100c57b4;
    auto* const frame = dxg_scene_render_state_100aaf3c;
    const auto set_state = member<SignedWord, Word, Word>(frame, 8);
    const Word fog = packed_scene_color(dxg_traversal_fog_color_100ab184);
    set_state(frame, 0x22, fog);
}

// 10055430. The near pass publishes a child packet; the far pass does not.
void __fastcall dxg_traversal_draw_primary_10055430(
        Byte* scene, void*, Byte lighting, Byte view_flag, Byte near_pass, float near_distance, float far_distance) {
    float projection[16];
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
    call_member(dxg_scene_view_100c589c, 0x48, near_distance, far_distance);
    dxg_appearance_pass_100aac9c = 0xffffffffu;
    dxg_active_appearance_100b6bd8 = nullptr;
    dxg_traversal_save_lighting_1005cc90(scene);
    dxg_traversal_select_lighting_1005cd00(scene, nullptr, read<const Byte*>(scene + 0x14));
    set_render_state(0x1c, 0);
    dxg_traversal_pass_flag_100c58b8 = 0;
    dxg_traversal_pass_100c58b4 = 1;
    if (near_pass) {
        auto* const packet = read<Byte*>(scene + 0x14) + 0x4b0;
        dxg_traversal_child_packet_100b6bf0 = packet;
        const Byte capable = dxg_traversal_capability_10006400();
        auto* const renderer = dxg_active_renderer_100b5aa0;
        const auto* const renderer_data = reinterpret_cast<const Byte*>(renderer);
        if (capable || (read<const Byte*>(scene + 0x14)[0x50a] && renderer_data[0x9da2] &&
                        read<Word>(renderer_data + 0x9d9a) && device_option(0x45))) {
            const Byte existing = packet[0x58];
            packet[0x59] = 1;
            if (existing) {
                call_member(read<void*>(packet), 0x18, Word{0});
            } else {
                auto* const child = get_dxg_reset_child_10009450(renderer);
                write(packet, child);
                call_member(child, 0x18, Word{1});
            }
        }
        dxg_traversal_draw_first_10027210(read<Byte*>(scene + 0x14));
    } else {
        dxg_traversal_draw_second_10027150(read<Byte*>(scene + 0x14));
    }
    finish_lit_pass(lighting);
    dxg_traversal_pass_flag_100c58b8 = 0;
    dxg_traversal_pass_100c58b4 = 0;
    dxg_traversal_restore_lighting_1005ce00(scene);
    set_render_state(0x1c, view_flag);
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
}

DxgTraversalLink* __fastcall dxg_traversal_leftmost_10013ca0(DxgTraversalLink* node) {
    while (node->left) node = node->left;
    return node;
}

DxgTraversalLink* __fastcall dxg_traversal_rightmost_1005d8b0(DxgTraversalLink* node) {
    while (node->right) node = node->right;
    return node;
}

DxgTraversalLink* __fastcall dxg_traversal_next_10007440(DxgTraversalLink* node) {
    if (node->right) return dxg_traversal_leftmost_10013ca0(node->right);
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = node->parent;
    }
    return parent;
}

DxgTraversalLink* __fastcall dxg_traversal_previous_1004a650(DxgTraversalLink* node) {
    if (node->left) return dxg_traversal_rightmost_1005d8b0(node->left);
    auto* parent = node->parent;
    while (node == parent->left) {
        node = parent;
        parent = node->parent;
    }
    return parent;
}

DxgTraversalLink** __fastcall dxg_traversal_queue_end_100282c0(
        DxgTraversalQueue* queue, void*, DxgTraversalLink** output) {
    *output = &queue->end;
    return output;
}

DxgTraversalNode* __fastcall dxg_traversal_init_node_10007730(DxgTraversalNode* node) {
    node->link = {};
    return node;
}

void __fastcall dxg_traversal_rotate_left_1005d8d0(DxgTraversalLink* node) {
    auto* next = node->right;
    node->right = next->left;
    if (node->right) node->right->parent = node;
    auto* parent = node->parent;
    next->parent = parent;
    (parent->left == node ? parent->left : parent->right) = next;
    next->left = node;
    node->parent = next;
}

void __fastcall dxg_traversal_rotate_right_1005d910(DxgTraversalLink* node) {
    auto* next = node->left;
    node->left = next->right;
    if (node->left) node->left->parent = node;
    auto* parent = node->parent;
    next->parent = parent;
    (parent->left == node ? parent->left : parent->right) = next;
    next->right = node;
    node->parent = next;
}

DxgTraversalNode* __fastcall dxg_traversal_take_node_10014060(
        DxgTraversalNode* volatile* free, void*, Word, Word, const char*) {
    auto* node = *free;
    if (node) *free = reinterpret_cast<DxgTraversalNode*>(node->link.color);
    return node;
}

Byte* __fastcall dxg_traversal_init_pool_100141b0(Byte* storage) {
    auto& pool = *reinterpret_cast<DxgTraversalPool*>(storage);
    pool.start = storage;
    pool.size = kTraversalPoolStorageBytes;
    pool.stride = 0x14;
    write(write_pool_links(storage, pool.size, pool.stride), Word{0});
    pool.free = reinterpret_cast<DxgTraversalNode*>(pool.start);
    return storage;
}

DxgTraversalNode* volatile* __fastcall dxg_traversal_init_pool_10060380(
        DxgTraversalNode* volatile* free, void*, Byte* storage, Word stride) {
    auto* fields = reinterpret_cast<Byte*>(const_cast<DxgTraversalNode**>(free));
    const Word size = stride << 12;
    write(fields + 8, size);
    write(fields + 4, storage);
    write(fields + 12, stride);
    auto* last = write_pool_links(storage, size, stride);
    *free = reinterpret_cast<DxgTraversalNode*>(storage);
    write(last, Word{0});
    return free;
}

Byte* __cdecl dxg_traversal_pool_storage_100600b0() {
    auto& pool = dxg_traversal_pool_100cd120;
    const Byte state = dxg_traversal_pool_guard_100cd10d;
    if (!(state & 1)) {
        dxg_traversal_pool_guard_100cd10d = state | 1;
        dxg_traversal_init_pool_100141b0(pool.storage);
        dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
    }
    return pool.storage;
}

void __fastcall dxg_traversal_free_branch_1005f8e0(DxgTraversalQueue* queue, void*, DxgTraversalLink* node) {
    free_subtree(queue, node, dxg_traversal_pool_guard_100cd10d, dxg_traversal_pool_100cd120);
}

void __fastcall dxg_traversal_free_branch_1005f630(DxgTraversalQueue* queue, void*, DxgTraversalLink* node) {
    free_subtree(queue, node, dxg_traversal_pool_guard_100d2130, dxg_traversal_pool_100d2140);
}

void __fastcall dxg_traversal_free_branch_1005f740(DxgTraversalQueue* queue, void*, DxgTraversalLink* node) {
    free_subtree(queue, node, dxg_traversal_pool_guard_100d7150, dxg_traversal_pool_100d7160);
}

// 10055D50..100577E1. Only the low byte of each stack argument is used.
void __fastcall traverse_dxg_scene_10055d50(DxgSceneEffect* receiver, void*, Word nested_arg, Word flags_arg) {
    const TraversalScene scene{reinterpret_cast<Byte*>(receiver)};
    const Byte nested = static_cast<Byte>(nested_arg);
    const Byte extended = static_cast<Byte>(flags_arg);

    // Native leaves these scratch records unwritten until a path supplies their contents.
    float light[4];
    float saved_matrix[16];
    Byte view_flag = 0;
    prepare_traversal_lighting(scene, light);
    call_member(dxg_active_renderer_100b5aa0, 0x158, Word{0});
    const auto saved_renderer_flag = call_member<Byte>(dxg_active_renderer_100b5aa0, 0x188);
    reinterpret_cast<Byte*>(dxg_active_renderer_100b5aa0)[0x9cb5] = nested;
    if (!nested) update_top_scene(scene);

    const bool extra_pass = texture_pass_word() && dxg_traversal_extra_enabled_100ab191;
    const Byte lighting_mask = renderer_bytes()[0x29] & scene.lighting();
    const int passes = 1 + static_cast<int>(device_option(0x45) != 0) + static_cast<int>(extra_pass);
    call_member(dxg_scene_view_100c589c, 0x0c);
    // Clear stencil after the view installs its D3D9 viewport so Clear is not clipped to a prior smaller viewport.
    if (has_texture_stencil() && call_member<Byte>(dxg_active_renderer_100b5aa0, 0x1e8)) clear_view(4, 0.f);
    call_member(dxg_scene_view_100c589c, 0x3c);
    const auto queues = choose_traversal_queues(scene, nested, view_flag);

    auto* source = scene.queue(0x23ff1);
    auto* const root = source->end.left;
    dxg_traversal_vertex_phase_100b6be4 = 0;
    collect_visible_scenes(scene, queues.primary, root);
    if (extended) {
        if (auto* branch = scene.branch(0x240a2))
            dxg_traversal_split_1005fc10(branch, nullptr, queues.late);
    }
    if (auto* branch = scene.branch(0x24096))
        dxg_traversal_split_1005fce0(branch, nullptr, queues.secondary);
    prepare_primary_items(scene, queues.primary);
    if (!nested) prepare_top_target(scene, queues.primary, view_flag, light, saved_matrix);
    if (extended && device_option(0x3c)) prepare_visible_items(scene, queues.primary);

    draw_view_objects(scene, view_flag, saved_matrix);
    if (dxg_traversal_primary_mode_100c58b0) {
        if (!nested) draw_effect_attachments(scene, true);
        if (dxg_traversal_primary_mode_100c58b0 && scene.branch(0x14) && !nested)
            dxg_traversal_draw_primary_10055430(scene.bytes, nullptr, scene.lighting(), view_flag, 1, 0.2f, 120000.f);
    }

    const Byte unlit_flag = lighting_mask == 0;
    draw_initial_queues(scene, queues, lighting_mask, passes, extended, unlit_flag, light);
    if (device_option(0x3c))
        dxg_traversal_extra_queue_100599e0(scene.bytes, nullptr, light, source,
                                          dxg_traversal_light_100c56d0, dxg_traversal_light_100c5758);
    draw_final_queues(scene, queues, nested, extended, lighting_mask, unlit_flag, view_flag);
    draw_primary_final(scene, nested, view_flag, saved_matrix);
    if (!nested) draw_traversal_flare(scene);
    finish_traversal(queues, nested, saved_renderer_flag);
}

void __fastcall initialize_dxg_scene_tile_10054680(Byte* tile, void*, const Byte* parent,
                                                 const float* rotation, const float* translation) {
    const auto* const basis = reinterpret_cast<const Byte*>(rotation);
    const auto* const origin = reinterpret_cast<const Byte*>(translation);
    compose_tile_transform(tile, parent, basis, origin);
    compose_tile_transform(tile + 0x30, parent + 0x30, basis, origin);

    constexpr unsigned planes[]{0x2086, 0x209a, 0x204a, 0x2036, 0x205e, 0x2072};
    for (unsigned i = 0; i != 6; ++i) {
        const auto* const active = static_cast<const Byte*>(dxg_scene_scope_100c58a4);
        call_tile_plane(tile + 0x60 + i * 0x14, 0, active + planes[i], tile);
    }

    auto* active = static_cast<const Byte*>(dxg_scene_scope_100c58a4);
    if (read<std::int32_t>(active + 0x2e) <= 0) return;
    for (unsigned i = 0; i != 2; ++i) {
        if (active[0x2c + i]) {
            call_tile_plane(tile + 0xd8 + i * 0x14, 4, active + 4 + i * 0x14, tile);
            active = static_cast<const Byte*>(dxg_scene_scope_100c58a4);
        }
    }
}

void __fastcall push_dxg_scene_scope_100544c0(void* receiver, void*, const float* translation,
                                            const float* rotation) {
    auto* const scope = static_cast<Byte*>(receiver);
    const auto depth = read<std::uint16_t>(scope + 0x20ae);
    write(scope + 0x20ae, static_cast<std::uint16_t>(depth + 1));
    const auto* const parent = read<const Byte*>(scope + 0x2032);
    initialize_dxg_scene_tile_10054680(scope_tile(scope), nullptr, parent, rotation, translation);
    // Plane callbacks can change the depth before the current tile is published.
    write(scope + 0x2032, scope_tile(scope));
}

void __fastcall pop_dxg_scene_scope_10054510(void* receiver) {
    auto* const scope = static_cast<Byte*>(receiver);
    const auto depth = read<std::uint16_t>(scope + 0x20ae);
    write(scope + 0x20ae, static_cast<std::uint16_t>(depth - 1));
    write(scope + 0x2032, scope_tile(scope));
}

// 100545E0 and 10054630 select the forward or inverse basis in the same transform.
void __fastcall transform_plane_forward_100545e0(Byte* out, void*, const Byte* plane, const Byte* transform) {
    transform_plane(out, plane, transform);
}

void __fastcall transform_plane_inverse_10054630(Byte* out, void*, const Byte* plane, const Byte* transform) {
    transform_plane(out, plane, transform + 0x30);
}

void __fastcall draw_dxg_scene_scope_10054a40(DxgSceneEffect* scene, void*, void* view_owner) {
    draw_scope(scene, view_owner);
}

void __fastcall draw_dxg_scene_scope_10054b30(DxgSceneEffect* scene, void*, void* view_owner) {
    draw_scope(scene, view_owner);
}

// 10054C20 leaves the caller's view published for the next Portal pass.
void __fastcall draw_dxg_scene_view_scope_10054c20(DxgSceneEffect* scene, void*, void* view, Word flags) {
    SceneScope scope;
    initialize_scope_tiles(scope);
    dxg_scene_view_100c589c = view;
    initialize_scope_planes(scope);
    finish_scope_header(scope);
    dxg_scene_scope_100c58a4 = scope.storage;
    traverse_dxg_scene_10055d50(scene, nullptr, 1, flags);
    dxg_scene_scope_100c58a4 = nullptr;
}

// Scene resource (renderer slot 71). The packed scene and its +4 reference view
// share ownership; the reader at +0x10 is a separate, counted compiled graph.
extern void* volatile dxg_world_archive_100b6aa0;
extern void* volatile dxg_light_scene_100c58a0;
void* __cdecl acquire_dxg_resource_reader_10007060(void*, Word, Word);
void __cdecl clear_dxg_scene_reader_cache_10058486();
Byte __cdecl release_node_100073d0(void*);
void __cdecl pure_call_10085c1c();
void __fastcall default_two_words_10033440(void*, void*, Word, Word);
void __fastcall retain_dxg_renderer_child_10009500(DxgRenderer*);
void __fastcall release_dxg_renderer_child_10009520(DxgRenderer*);
void __fastcall rebuild_dxg_reset_child_10008f80(void*);
void __fastcall release_dxg_reset_child_10009170(void*);
void __cdecl rebuild_dxg_device_resources_10029330(void*);
void __cdecl reset_dxg_device_resources_10029470();
void __cdecl retain_dxg_device_caches_10053630();
bool __cdecl release_dxg_device_caches_10053620(); // Identical body at 10053640.
void __fastcall dxg_scene_retain_10038f70(DxgSceneEffect*);
void __fastcall dxg_scene_release_10038f90(DxgSceneEffect*);
void __fastcall dxg_scene_set_flares_10038cf0(DxgSceneEffect*, void*, Byte);
void __fastcall dxg_scene_set_glow_10038ce0(DxgSceneEffect*, void*, Byte);
void __fastcall dxg_scene_set_mode_10038fb0(DxgSceneEffect*, void*, Byte);
float __fastcall dxg_scene_get_intensity_10039080(DxgSceneEffect*);
using SceneAppCallback = void (__cdecl*)(const void*, Word);
void __fastcall set_dxg_app_callback_1005d750(void*, void*, std::int32_t, SceneAppCallback);
extern volatile Word dxg_d3d_textures_100b7c28[];
extern const void* const world_base_table_10096f50[3];
char* __cdecl copy_bounded_10086000(char*, const volatile char*, Word);

// Scene construction reuses the compiled track and texture owners.
Word __fastcall rebuild_dxg_track_hierarchy_1005b860(Byte*);
void __fastcall free_dxg_scene_named_state_branch_10028580(Byte*, void*, Byte*);
// The portal hierarchy is independent of the post-adoption attachment rebuild.
Word __fastcall finalize_dxg_scene_graph_1005aea0(Byte*);
Word __fastcall rebuild_dxg_scene_portal_hierarchy_1005b3c0(Byte*);
extern const DxgRendererDispatch<1> dxg_texture_record_table_10097010;
Word __fastcall load_dxg_texture_record_10018840(void*, void*, const char*, PapyFile*, Byte, Byte, Byte);
void __fastcall update_dxg_scene_skidmarks_10033d40(Byte*, void*, const Byte*);
void __fastcall draw_dxg_scene_skidmarks_10034080(Byte*, void*, const Byte*);

namespace {

using SceneReference = void (__thiscall*)(void*);
using SceneDelete = void* (__thiscall*)(void*, Word);
constexpr unsigned scene_bytes = 0x24171;
constexpr unsigned renderer_reset_child = 0x9d92;

template<class Call>
Call scene_method(const void* object, unsigned slot) {
    return read<Call>(read<const Byte*>(static_cast<const Byte*>(object)) + slot * sizeof(Call));
}

void scene_release(void* object) {
    scene_method<SceneReference>(object, 1)(object);
}

void scene_delete(void* object) {
    scene_method<SceneDelete>(object, 0)(object, 1);
}

constexpr void* no_scene_pointer = nullptr;

void register_scene_pool(volatile Byte& guard) {
    const auto state = guard;
    if (!(state & 1u)) {
        guard = static_cast<Byte>(state | 1u);
        dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
    }
}

// The particle and skidmark loaders both bind the same inline texture-record shape.
Byte* allocate_scene_texture() {
    void* storage;
    if (!::_memAlloc(&storage, 0x42) || !storage) return nullptr;
    auto* const record = static_cast<Byte*>(storage);
    write(record + 4, Word{1});
    std::memset(record + 8, 0, 0x14);
    write(record + 0x24, Word{0x00010001});
    write(record + 0x28, Word{0});
    write(record + 0x30, Word{0});
    std::memset(record + 0x34, 0, 5);
    std::memset(record + 0x3d, 0, 5);
    write(record, &dxg_texture_record_table_10097010);
    return record;
}

bool bind_scene_texture(Byte* record, const char* name, Byte* cell) {
    PapyFile* file;
    if (!::libfileOpenRead(&file, name)) return false;
    bool bound = false;
    if (load_dxg_texture_record_10018840(record, nullptr, name, file, 0, 0, 1)) {
        auto* const renderer = dxg_active_renderer_100b5aa0;
        void* reference = nullptr;
        using Bind = Word (__thiscall*)(DxgRenderer*, void**, void*, Word);
        if (scene_method<Bind>(renderer, 0xf4 / 4)(renderer, &reference, record, 1)) {
            write(cell, reference ? static_cast<Byte*>(reference) - 0x34 : nullptr);
            bound = true;
        }
    }
    ::fileClose(file);
    return bound;
}

void release_scene_texture_record(Byte* record) {
    const auto remaining = read<Word>(record + 4) - 1;
    write(record + 4, remaining);
    if (static_cast<std::int32_t>(remaining) <= 0) scene_delete(record);
}

// 10034640.
Word load_dxg_scene_skidmark_texture_10034640(Byte* section) {
    auto* const cell = section + 0x1d000;
    if (::fileChDir(::fileGetHomeDir()) && ::fileChDir("effects")) {
        if (auto* record = allocate_scene_texture()) {
            const bool bound = bind_scene_texture(record, "skidmark.mip", cell);
            release_scene_texture_record(record);
            if (bound) return 1;
        }
    }
    write(cell, no_scene_pointer);
    return 0;
}

// 1000DE50, 1000CD6C, 1000D9A0 and 10008F60.
extern const void* const reset_child_base_10096fd8[7];
extern const void* const reset_child_methods_10096ff4[7];

void* __fastcall delete_scene_reset_child_base_1000d970(Byte* child, void*, Word flags) {
    write(child, reset_child_base_10096fd8 + 0);
    if (flags & 1u) ::_memFree(child);
    return child;
}

void* __fastcall delete_scene_reset_child_1000d9a0(Byte* child, void*, Word flags) {
    write(child, reset_child_methods_10096ff4 + 0);
    release_dxg_reset_child_10009170(child);
    write(child, reset_child_base_10096fd8 + 0);
    if (flags & 1u) ::_memFree(child);
    return child;
}

std::int32_t __fastcall reset_child_begin_100091a0(Byte* child) {
    auto* const target = read<Byte*>(child + 8);
    if (!target) return static_cast<std::int32_t>(0x8876086cu);
    auto* const surface = read<void*>(child + 0xc);
    if (!surface) return static_cast<std::int32_t>(0x8876086cu);
    using Begin = std::int32_t (__stdcall*)(void*, void*, const void*);
    return scene_method<Begin>(target, 5)(target, surface, nullptr);
}

std::int32_t __fastcall reset_child_end_100091c0(Byte* child) {
    auto* const target = read<Byte*>(child + 8);
    if (!target || !read<void*>(child + 0xc)) return static_cast<std::int32_t>(0x8876086cu);
    using End = std::int32_t (__stdcall*)(void*);
    return scene_method<End>(target, 6)(target);
}

void __fastcall apply_reset_child_100091e0(Byte* child, void*, Word first, Word second) {
    auto* texture = read<void*>(child + 4);
    if (child[0x10])
        texture = read<void*>(reinterpret_cast<const Byte*>(dxg_active_renderer_100b5aa0) + 0x96a8);
    if (texture) dxg_scene_apply_record_1003bd90(texture, nullptr, first, second);
}

Word __fastcall get_reset_child_texture_10009210(Byte* child) {
    const auto* const texture = read<const Byte*>(child + 4);
    if (!texture) return 0;
    const auto index = read<Word>(texture + 0x8e);
    return index < 0x800u ? dxg_d3d_textures_100b7c28[index] : 0;
}

// 100090C0 forwards the bound texture to 1003DF50, which clears each surface.
void __fastcall clear_reset_child_texture_100090c0(Byte* child) {
    const auto* const record = read<const Byte*>(child + 4);
    if (!record || !read<void*>(record + 0x92)) return;
    for (std::int32_t level = 0; level < read<std::int32_t>(record + 0x74); ++level) {
        auto* const texture = read<void*>(record + 0x92);
        void* surface = nullptr;
        using GetLevel = std::int32_t (__stdcall*)(void*, std::int32_t, void**);
        if (scene_method<GetLevel>(texture, 15)(texture, level, &surface) < 0) continue;
        struct Locked { std::int32_t pitch; void* bits; } locked;
        Word description[8];
        description[0] = 0;
        using Lock = std::int32_t (__stdcall*)(void*, Locked*, const void*, Word);
        using GetDesc = std::int32_t (__stdcall*)(void*, Word*);
        using SurfaceCall = Word (__stdcall*)(void*);
        scene_method<Lock>(surface, 9)(surface, &locked, nullptr, 0);
        scene_method<GetDesc>(surface, 8)(surface, description);
        std::memset(locked.bits, 0xff, description[4]);
        scene_method<SurfaceCall>(surface, 10)(surface);
        scene_method<SurfaceCall>(surface, 2)(surface);
    }
}

void __fastcall set_reset_child_fallback_1000d990(Byte* child, void*, Byte value) {
    child[0x10] = value;
}

#define SCENE_METHOD(m) reinterpret_cast<const void*>(m)
const void* const reset_child_base_10096fd8[]{
    SCENE_METHOD(delete_scene_reset_child_base_1000d970), SCENE_METHOD(pure_call_10085c1c),
    SCENE_METHOD(pure_call_10085c1c),
    SCENE_METHOD(pure_call_10085c1c), SCENE_METHOD(pure_call_10085c1c), SCENE_METHOD(pure_call_10085c1c),
    SCENE_METHOD(pure_call_10085c1c),
};
const void* const reset_child_methods_10096ff4[]{
    SCENE_METHOD(delete_scene_reset_child_1000d9a0), SCENE_METHOD(reset_child_begin_100091a0),
    SCENE_METHOD(reset_child_end_100091c0), SCENE_METHOD(apply_reset_child_100091e0),
    SCENE_METHOD(get_reset_child_texture_10009210), SCENE_METHOD(clear_reset_child_texture_100090c0),
    SCENE_METHOD(set_reset_child_fallback_1000d990),
};

void retain_scene_reset_child(DxgRenderer* renderer) {
    auto* const field = reinterpret_cast<Byte*>(renderer) + renderer_reset_child;
    if (!read<void*>(field)) {
        void* memory;
        auto* const child = ::_memAlloc(&memory, 0x11) ? static_cast<Byte*>(memory) : nullptr;
        if (child) {
            std::memset(child + 4, 0, 0xd);
            write(child, reset_child_methods_10096ff4 + 0);
        }
        write(field, child);
    }
    if (auto* child = read<void*>(field)) rebuild_dxg_reset_child_10008f80(child);
    retain_dxg_renderer_child_10009500(renderer);
}

// The 128 scene-owned records are not zero-filled as complete objects.
void reset_scene_skidmark_pool(Byte* section) {
    write(section + 0x23e10, Word{0});
    std::memset(section + 0x23a04, 0, 0x400);
    write(section + 0x23e0c, no_scene_pointer);
    Byte* free = nullptr;
    for (unsigned i = 0; i < 0x80; ++i) {
        auto* const entry = section + 0x1d004 + i * 0xd4;
        write(entry + 0x2c, Word{0});
        write(entry + 0x30, Word{0});
        write(entry + 4, Word{0});
        entry[0x20] = 0;
        write(entry, free);
        free = entry;
        write(section + 0x23e0c, free);
    }
    auto* const end = section + 0x23e04;
    write(end + 4, end);
    write(end, end);
}

void initialize_scene_tree(Byte* tree) {
    std::memset(tree, 0, 0x14);
    write(tree + 8, tree + 4);
}

void initialize_scene_link(Byte* end, volatile Byte& guard, Byte* pool) {
    write(end, end);
    write(end + 4, end);
    write(end + 8, Word{0});
    register_scene_pool(guard);
    write(end + 0xc, pool);
}

void initialize_scene_array(Byte* array) {
    write(array, Word{0});
    write(array + 4, Word{4});
    write(array + 8, Word{4});
    // Passing the actual field preserves the allocator's publication.
    if (!::_memAlloc(reinterpret_cast<void**>(array + 0xc), 0x10))
        write(array + 0xc, no_scene_pointer);
}

volatile Byte scene_list_guard_100cd0d0;
volatile Byte scene_list_guard_100cd0d1;
volatile Byte scene_list_guard_100cd0fd;
alignas(16) Byte scene_list_pool_100cd0e0[0x10];
alignas(16) Byte scene_list_pool_100cd0f0[0x0d];
alignas(16) Byte scene_list_pool_100cd100[0x0d];

extern const void* const scene_resource_methods_1009abd0[59];
extern const void* const scene_resource_reference_1009abc4[3];
extern const void* const scene_resource_base_1009acc0[57];

Byte* construct_scene_resource_10058580(Byte* scene) {
    write(scene, scene_resource_base_1009acc0 + 0);
    write(scene + 8, Word{1});
    write(scene + 4, world_base_table_10096f50 + 0);
    std::memset(scene + 0xc, 0, 0x10);
    write(scene + 0x1c, 0.25f);
    write(scene + 0x20, 2500.0f);
    auto* const marks = scene + 0xe8;
    write(marks - 4, Word{0});
    write(marks + 0x1d000, no_scene_pointer);
    for (unsigned i = 0; i < 0x80; ++i) {
        auto* const entry = marks + 0x1d004 + i * 0xd4;
        std::memset(entry, 0, 0x21);
        write(entry + 0x2c, Word{0});
        write(entry + 0x30, Word{0});
    }
    std::memset(marks + 0x23e04, 0, 0x10);
    reset_scene_skidmark_pool(marks);
    std::memset(marks + 0x4000, 0, 0x18000);
    for (unsigned i = 0; i < 0x1000; ++i) {
        auto* const uv = marks + 0x4010 + 0x18 * i;
        write(uv, i & 1u ? 0.0f : 1.0f);
        write(uv + 4, 0.5f);
    }
    write(scene + 0x23efc, Word{0xe0e0f0});
    write(scene + 0x23f00, Word{0x606070});
    write(scene + 0x23f04, Word{0xd0b090});
    std::memset(scene + 0x23f08, 0, 0xd);
    std::memset(scene + 0x23f91, 0, 0x1c);
    initialize_scene_tree(scene + 0x23fad);
    std::memset(scene + 0x23f15, 0, 0x7c);
    std::memset(scene + 0x23fc1, 0, 0x20);
    for (unsigned offset : {0x23fe1u, 0x23ff5u, 0x24009u}) {
        auto* const links = scene + offset;
        std::memset(links, 0, 0x10);
        write(links + 4, links);
        write(links + 0x10, Word{0});
    }
    initialize_scene_array(scene + 0x24019);
    initialize_scene_array(scene + 0x24029);
    scene[0x24039] = 0;
    initialize_scene_link(scene + 0x24046, scene_list_guard_100cd0d0, scene_list_pool_100cd0e0);
    initialize_scene_link(scene + 0x24056, scene_list_guard_100cd0d1, scene_list_pool_100cd0f0);
    initialize_scene_link(scene + 0x24066, scene_list_guard_100cd0d1, scene_list_pool_100cd0f0);
    initialize_scene_link(scene + 0x24076, scene_list_guard_100cd0fd, scene_list_pool_100cd100);
    initialize_scene_link(scene + 0x24086, scene_list_guard_100cd0fd, scene_list_pool_100cd100);
    std::memset(scene + 0x24096, 0, 0x10);
    for (unsigned i = 0; i < 7; ++i) initialize_scene_tree(scene + 0x240a6 + 0x14 * i);

    auto* renderer = dxg_active_renderer_100b5aa0;
    std::memset(scene + 0x24132, 0, 0x20);
    write(scene + 0x2415a, Word{0});
    std::memset(scene + 0x2416a, 0, 7);
    write(scene, scene_resource_methods_1009abd0 + 0);
    write(scene + 4, scene_resource_reference_1009abc4 + 0);
    std::memset(scene + 0x2403a, 0, 0xc);
    write(scene + 0x2415e, 1.0f);
    write(scene + 0x24162, Word{0});
    write(scene + 0x24166, Word{0});
    const auto* const context = read<const Byte*>(reinterpret_cast<const Byte*>(renderer) + 0x96a4);
    rebuild_dxg_device_resources_10029330(context ? read<void*>(context + 0x32) : nullptr);
    retain_scene_reset_child(dxg_active_renderer_100b5aa0);
    renderer = dxg_active_renderer_100b5aa0;
    using CreateView = Word (__thiscall*)(DxgRenderer*, void**);
    scene_method<CreateView>(renderer, 134)(renderer, reinterpret_cast<void**>(scene + 0xc));
    retain_dxg_device_caches_10053630();
    return scene;
}

// 1005E080: remove the current list node and return its successor.
Byte* erase_scene_list_node(Byte* end, Byte* node) {
    if (node == end || !read<Word>(end + 8)) return node;
    auto* const next = read<Byte*>(node + 4);
    auto* const previous = read<Byte*>(node);
    write(node + 4, no_scene_pointer);
    write(previous + 4, next);
    write(next, previous);
    write(node, no_scene_pointer);
    ::_memFree(node);
    write(end + 8, read<Word>(end + 8) - 1);
    return next;
}

void clear_scene_list(Byte* end, bool release) {
    if (release) {
        for (auto* node = read<Byte*>(end + 4); node != end;) {
            auto* const value = read<void*>(node + 8);
            erase_scene_list_node(end, node);
            node = read<Byte*>(end + 4);
            release_node_100073d0(value);
        }
    } else {
        for (auto* node = read<Byte*>(end + 4); node != end;)
            node = erase_scene_list_node(end, node);
    }
}

void delete_scene_field(Byte* cell) {
    if (auto* object = read<void*>(cell)) scene_delete(object);
    write(cell, no_scene_pointer);
}

void release_scene_field(Byte* cell) {
    if (auto* object = read<void*>(cell)) scene_release(object);
    write(cell, no_scene_pointer);
}

void free_scene_chain(Byte* cell, unsigned next_offset, bool has_buffer = false) {
    for (auto* node = read<Byte*>(cell); node;) {
        auto* const next = read<Byte*>(node + next_offset);
        if (has_buffer) {
            if (auto* buffer = read<Byte*>(node + 0x20)) {
                if (auto* data = read<void*>(buffer + 4)) {
                    ::_memFree(data);
                    write(buffer + 4, no_scene_pointer);
                }
                write(buffer, Word{0});
                ::_memFree(buffer);
            }
        }
        ::_memFree(node);
        node = next;
    }
    write(cell, no_scene_pointer);
}

// 10013BC0: each retained texture exposes its reference view at +8.
void release_scene_particle_textures(Byte* particles) {
    particles[0xc] = 0;
    const auto release_texture = [](Byte* cell) {
        if (auto* record = read<Byte*>(cell)) {
            scene_release(record + 8);
            write(cell, no_scene_pointer);
        }
    };
    for (unsigned offset : {0xdu, 0x11u, 0x15u}) release_texture(particles + offset);
    for (unsigned i = 0; i < 16; ++i) release_texture(particles + 0x91 - i * 4);
    for (unsigned i = 0; i < 15; ++i) release_texture(particles + 0x51 - i * 4);
}

// 10013A00 is called only for the four numbered particle image sequences below.
bool load_scene_particle_sequence(const char* prefix, Byte* cells, std::int32_t count) {
    if (!::fileChDir(::fileGetHomeDir()) || !::fileChDir("effects")) return false;
    char name[16];
    const auto length = std::strlen(prefix);
    std::memcpy(name, prefix, length);
    std::memcpy(name + length + 2, ".mip", 5);
    for (std::int32_t index = 0; index < count; ++index) {
        bool bound = false;
        if (auto* record = allocate_scene_texture()) {
            const auto number = index + 1;
            name[length] = static_cast<char>('0' + number / 10);
            name[length + 1] = static_cast<char>('0' + number % 10);
            bound = bind_scene_texture(record, name, cells + 4 * index);
            release_scene_texture_record(record);
        }
        if (bound) continue;
        // The inner failure loop starts two slots behind the failed index.
        // The outer loader releases all remaining slots.
        for (auto prior = index - 2; prior >= 0; --prior) {
            auto* const cell = cells + 4 * prior;
            if (auto* texture = read<Byte*>(cell)) {
                scene_release(texture + 8);
                write(cell, no_scene_pointer);
            }
        }
        return false;
    }
    return true;
}

// 10013950.
Word load_dxg_scene_particle_textures_10013950(Byte* particles) {
    for (auto& vertex : dxg_final_screen_vertices_100b5ae0) vertex.specular = 0;
    if (::fileChDir(::fileGetHomeDir()) && ::fileChDir("effects") &&
        load_scene_particle_sequence("dirt", particles + 0x55, 16) &&
        load_scene_particle_sequence("spark", particles + 0x15, 1) &&
        load_scene_particle_sequence("smoke", particles + 0x11, 1) &&
        load_scene_particle_sequence("glow", particles + 0xd, 1)) {
        particles[0xc] = 1;
        return 1;
    }
    release_scene_particle_textures(particles);
    return 0;
}

void release_scene_array_entries(Byte* array) {
    for (;;) {
        auto* const storage = read<Byte*>(array + 0xc);
        const auto count = read<Word>(array);
        if (!count) return;
        auto* const entry = read<void*>(storage);
        std::memmove(storage, storage + 4, (count - 1) * sizeof(void*));
        write(array, count - 1);
        scene_release(entry);
    }
}

void free_scene_array(Byte* array) {
    if (auto* const storage = read<void*>(array + 0xc)) {
        ::_memFree(storage);
        write(array + 0xc, no_scene_pointer);
        write(array, Word{0});
        write(array + 4, Word{0});
    }
}

using ClearSceneBranch = void (__fastcall*)(Byte*, void*, Byte*);
void destroy_scene_tree(Byte* tree, ClearSceneBranch clear) {
    if (auto* root = read<Byte*>(tree + 0xc)) clear(tree, nullptr, root);
    write(tree + 0xc, no_scene_pointer);
    write(tree, Word{0});
}

void __fastcall free_scene_branch_1005f8e0(Byte* tree, void*, Byte* root) {
    dxg_traversal_free_branch_1005f8e0(reinterpret_cast<DxgTraversalQueue*>(tree), nullptr,
                                      reinterpret_cast<DxgTraversalLink*>(root));
}

// 1005DC00 and 1005DCB0 use the same free lists as traversal. Their root
// pool initialization has the explicit-stride fallback.
void clear_scene_pooled_tree(Byte* tree, bool second_pool) {
    auto* const queue = reinterpret_cast<DxgTraversalQueue*>(tree);
    if (second_pool) {
        clear_queue<true>(queue, dxg_traversal_pool_guard_100d7150, dxg_traversal_pool_100d7160,
                          dxg_traversal_free_branch_1005f740);
    } else {
        clear_queue<true>(queue, dxg_traversal_pool_guard_100d2130, dxg_traversal_pool_100d2140,
                          dxg_traversal_free_branch_1005f630);
    }
    queue->count = 0;
}

volatile Byte scene_tree_guard_100c80b5;
volatile Byte scene_tree_guard_100c80b6;
DxgTraversalPool scene_tree_pool_100c80c0;

DxgTraversalLink* insert_scene_key(DxgTraversalQueue* queue, Byte* key) {
    depth_queue_pool(scene_tree_pool_100c80c0, scene_tree_guard_100c80b6);
    auto* const node = dxg_traversal_take_node_10014060(
        &scene_tree_pool_100c80c0.free, nullptr, 0x14, 1, "Node");
    if (!node) return nullptr;
    dxg_traversal_init_node_10007730(node);
    node->item = key;
    const auto address = reinterpret_cast<std::uintptr_t>(key);
    auto* parent = &queue->end;
    bool left = true;
    for (auto* current = parent->left; current;) {
        parent = current;
        left = address < reinterpret_cast<std::uintptr_t>(queued_item(current));
        current = left ? current->left : current->right;
    }
    link_traversal_node(queue, &node->link, parent, left);
    return &node->link;
}

DxgTraversalLink* find_scene_key(DxgTraversalQueue* queue, Byte* key) {
    const auto address = reinterpret_cast<std::uintptr_t>(key);
    DxgTraversalLink* match = nullptr;
    for (auto* current = queue->end.left; current;) {
        if (reinterpret_cast<std::uintptr_t>(queued_item(current)) < address) {
            current = current->right;
        } else {
            match = current;
            current = current->left;
        }
    }
    return match && queued_item(match) == key ? match : nullptr;
}

void erase_scene_key(DxgTraversalQueue* queue, DxgTraversalLink* node, bool rollback) {
    if (!queue->count) return;
    --queue->count;
    reinterpret_cast<RBNodeBase*>(&queue->end)->Remove(reinterpret_cast<RBNodeBase*>(node));
    node->left = nullptr;
    node->right = nullptr;
    node->parent = nullptr;
    auto& pool = scene_tree_pool_100c80c0;
    auto& guard = scene_tree_guard_100c80b6;
    if (rollback) {
        const auto state = guard;
        if (!(state & 1)) {
            guard = state | 1;
            dxg_traversal_init_pool_10060380(&pool.free, nullptr, pool.storage, 0x14);
            dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
            depth_queue_pool(pool, guard);
        }
    } else {
        depth_queue_pool(pool, guard);
        depth_queue_pool(pool, guard);
    }
    node->color = reinterpret_cast<std::uintptr_t>(pool.free);
    pool.free = reinterpret_cast<DxgTraversalNode*>(node);
}

bool scene_key_uses_second_tree(const Byte* key) {
    return (read<Word>(read<const Byte*>(key + 0x4ac) + 0xc) & 0x20) != 0;
}

// 1005C1F0 / 1005DD60. A full secondary tree rolls back the primary insert.
Word __fastcall insert_dxg_scene_key_1005c1f0(Byte* scene, void*, Byte* key) {
    auto* const primary = reinterpret_cast<DxgTraversalQueue*>(scene + 0x23ff1);
    auto* const node = insert_scene_key(primary, key);
    if (!node) return 0;
    auto* const secondary = reinterpret_cast<DxgTraversalQueue*>(scene + 0x24005);
    if (!scene_key_uses_second_tree(key) || insert_scene_key(secondary, key)) return 1;
    erase_scene_key(primary, node, true);
    return 0;
}

// 1005C3E0 removes the first matching node, from each applicable tree.
Word __fastcall remove_dxg_scene_key_1005c3e0(Byte* scene, void*, Byte* key) {
    auto* const primary = reinterpret_cast<DxgTraversalQueue*>(scene + 0x23ff1);
    auto* const node = find_scene_key(primary, key);
    if (!node) return 0;
    erase_scene_key(primary, node, false);
    if (!scene_key_uses_second_tree(key)) return 1;
    auto* const secondary = reinterpret_cast<DxgTraversalQueue*>(scene + 0x24005);
    auto* const second_node = find_scene_key(secondary, key);
    if (!second_node) return 0;
    erase_scene_key(secondary, second_node, false);
    return 1;
}

void __fastcall free_scene_branch_100601e0(Byte* tree, void*, Byte* root) {
    free_subtree(reinterpret_cast<DxgTraversalQueue*>(tree), reinterpret_cast<DxgTraversalLink*>(root),
                 scene_tree_guard_100c80b6, scene_tree_pool_100c80c0);
}

void __fastcall free_scene_branch_10013f50(Byte* tree, void*, Byte* root) {
    free_subtree(reinterpret_cast<DxgTraversalQueue*>(tree), reinterpret_cast<DxgTraversalLink*>(root),
                 dxg_final_pool_guard_100dc496, dxg_final_pool_100dc4a0);
}

void __fastcall free_scene_branch_1005fb40(Byte* tree, void*, Byte* root) {
    if (auto* left = read<Byte*>(root + 8)) free_scene_branch_1005fb40(tree, nullptr, left);
    auto* const right = read<Byte*>(root + 0xc);
    write(root + 8, no_scene_pointer);
    if (right) free_scene_branch_1005fb40(tree, nullptr, right);
    const auto guard = scene_tree_guard_100c80b5;
    write(root + 0xc, no_scene_pointer);
    if (!(guard & 1u)) {
        register_scene_pool(scene_tree_guard_100c80b5);
        register_scene_pool(scene_tree_guard_100c80b5);
    }
    ::_memFree(root);
    write(tree, read<Word>(tree) - 1);
}

// 1005F870: each scene list node is separately allocated by RTS.
bool insert_scene_reader(Byte* end, Byte* reader) {
    void* memory;
    if (!::_memAlloc(&memory, 0xc) || !memory) return false;
    auto* const node = static_cast<Byte*>(memory);
    write(node, no_scene_pointer);
    write(node + 4, no_scene_pointer);
    write(node + 8, reader);
    auto* const previous = read<Byte*>(end);
    write(node + 4, end);
    write(end, node);
    write(node, previous);
    write(previous + 4, node);
    write(end + 8, read<Word>(end + 8) + 1);
    return true;
}

void retain_scene_reader(Byte* reader) {
    write(reader + 4, read<Word>(reader + 4) + 1);
}

// 1005A860 adopts the acquired reader even if a subsequent step fails. The
// scene destructor owns any list entries already published on that path.
Word build_dxg_scene_graph_1005a860(Byte* scene, Byte* reader) {
    write(scene + 0x10, reader);
    for (std::int32_t i = 0, count = read<std::int32_t>(reader + 0x1c); i < count; ++i) {
        const auto* const tracks = read<const Byte*>(read<const Byte*>(scene + 0x10) + 0x18);
        auto* const track = read<Byte*>(tracks + 4 * i);
        if (!insert_scene_reader(scene + 0x24046, track)) return 0;
        retain_scene_reader(track);
    }
    const auto portal_count = read<std::int32_t>(read<const Byte*>(scene + 0x10) + 0x24);
    for (std::int32_t i = 0; i < portal_count; ++i) {
        const auto* const portals = read<const Byte*>(read<const Byte*>(scene + 0x10) + 0x20);
        auto* const portal = read<Byte*>(portals + 4 * i);
        if (!insert_scene_reader(scene + 0x24056, portal)) return 0;
        if ((read<Word>(read<const Byte*>(portal + 0x30) + 0xc) & 0x20u) &&
            !insert_scene_reader(scene + 0x24066, portal))
            return 0;
        retain_scene_reader(portal);
    }
    const auto object_count = read<std::int32_t>(read<const Byte*>(scene + 0x10) + 0x2c);
    for (std::int32_t i = 0; i < object_count; ++i) {
        const auto* const objects = read<const Byte*>(read<const Byte*>(scene + 0x10) + 0x28);
        auto* const object = read<Byte*>(objects + 4 * i);
        if (!insert_scene_reader(scene + 0x24076, object)) return 0;
        retain_scene_reader(object);
        if (read<const Byte*>(object + 0x28)[0xbe] & 1u) {
            if (!insert_scene_reader(scene + 0x24086, object)) return 0;
            retain_scene_reader(object);
        }
    }
    return rebuild_dxg_track_hierarchy_1005b860(scene) == 1 &&
           rebuild_dxg_scene_portal_hierarchy_1005b3c0(scene) == 1;
}

// 100589C0 takes the reference subobject, not the complete scene.
void destroy_scene_resource_100589c0(Byte* reference) {
    auto* const scene = reference - 4;
    write(scene, scene_resource_methods_1009abd0 + 0);
    write(reference, scene_resource_reference_1009abc4 + 0);
    scene_release(read<void*>(scene + 0xc));
    release_dxg_renderer_child_10009520(dxg_active_renderer_100b5aa0);
    reset_dxg_device_resources_10029470();
    free_scene_chain(scene + 0x2416b, 0x24);
    free_scene_chain(scene + 0x2415a, 8);
    free_scene_chain(scene + 0x24136, 0x24, true);
    free_scene_chain(scene + 0x2413a, 4);
    free_scene_chain(scene + 0x24146, 4);
    delete_scene_field(scene + 0x23fd1);
    delete_scene_field(scene + 0x23fd5);
    for (unsigned offset : {0x23fc1u, 0x23fc5u, 0x23fc9u, 0x23fcdu}) release_scene_field(scene + offset);
    if (scene[0x24170]) {
        scene[0x24170] = 0;
        dxg_scene_release_10038f90(const_cast<DxgSceneEffect*>(&dxg_scene_effect_100c57b8));
    }
    for (std::int32_t i = 0; i < dxg_view_cache_count_100bc320; ++i) {
        auto* const view = dxg_view_cache_slots_100ba320[i];
        auto* const storage = read<void*>(view);
        write(view + 0x14, std::uint16_t{0});
        if (storage) ::_memFree(storage);
        write(view, no_scene_pointer);
    }
    dxg_view_cache_count_100bc320 = 0;
    release_dxg_device_caches_10053620();
    if (auto* texture = read<Byte*>(scene + 0x1d0e8)) scene_release(texture + 8);
    write(scene + 0x1d0e8, no_scene_pointer);
    release_scene_particle_textures(scene + 0x23efc);
    for (unsigned offset : {0x24096u, 0x240a2u, 0x24132u, 0x2409au, 0x2409eu})
        delete_scene_field(scene + offset);

    release_scene_array_entries(scene + 0x24019);
    clear_scene_list(scene + 0x24046, true);
    clear_scene_list(scene + 0x24066, false);
    clear_scene_list(scene + 0x24056, true);
    clear_scene_list(scene + 0x24076, true);
    clear_scene_list(scene + 0x24086, true);
    dxg_scene_view_100c589c = nullptr;
    if (auto* reader = read<void*>(scene + 0x10)) release_node_100073d0(reader);
    write(scene + 0x10, no_scene_pointer);

    destroy_scene_tree(scene + 0x2411e, free_dxg_scene_named_state_branch_10028580);
    for (unsigned offset : {0x2410au, 0x240f6u, 0x240e2u, 0x240ceu})
        clear_scene_pooled_tree(scene + offset, offset >= 0x240f6);
    destroy_scene_tree(scene + 0x240ba, free_scene_branch_1005f8e0);
    destroy_scene_tree(scene + 0x240a6, free_scene_branch_1005f8e0);
    for (unsigned offset : {0x24076u, 0x24086u, 0x24066u, 0x24056u, 0x24046u})
        clear_scene_list(scene + offset, false);
    free_scene_array(scene + 0x24029);
    free_scene_array(scene + 0x24019);
    destroy_scene_tree(scene + 0x24005, free_scene_branch_100601e0);
    destroy_scene_tree(scene + 0x23ff1, free_scene_branch_100601e0);
    destroy_scene_tree(scene + 0x23fdd, free_scene_branch_1005fb40);
    destroy_scene_tree(scene + 0x23fad, free_scene_branch_10013f50);
    write(reference, world_base_table_10096f50 + 0);
}

void* __fastcall delete_scene_resource_1005db60(Byte* reference, void*, Word flags) {
    destroy_scene_resource_100589c0(reference);
    auto* const scene = reference - 4;
    if (flags & 1u) ::_memFree(scene);
    return scene;
}

void __fastcall retain_scene_reference_10006210(Byte* reference) {
    write(reference + 4, read<Word>(reference + 4) + 1);
}

Byte __fastcall release_scene_reference_10006220(Byte* reference) {
    const auto remaining = read<Word>(reference + 4) - 1;
    write(reference + 4, remaining);
    if (static_cast<std::int32_t>(remaining) > 0) return 0;
    scene_method<SceneDelete>(reference, 2)(reference, 1);
    return 1;
}

void __fastcall retain_scene_primary_1005da00(Byte* scene) {
    retain_scene_reference_10006210(scene + 4);
}

Byte __fastcall release_scene_primary_1005da10(Byte* scene) {
    return release_scene_reference_10006220(scene + 4);
}

const void* const scene_resource_reference_1009abc4[]{
    SCENE_METHOD(retain_scene_reference_10006210), SCENE_METHOD(release_scene_reference_10006220),
    SCENE_METHOD(delete_scene_resource_1005db60),
};

Word __fastcall accept_scene_word_1005d950(Byte*, void*, Word) { return 1; }
#define SCENE_PURE SCENE_METHOD(pure_call_10085c1c)
#define SCENE_PURE_8 SCENE_PURE, SCENE_PURE, SCENE_PURE, SCENE_PURE, SCENE_PURE, SCENE_PURE, SCENE_PURE, SCENE_PURE
const void* const scene_resource_base_1009acc0[]{
    SCENE_PURE_8, SCENE_PURE, SCENE_METHOD(accept_scene_word_1005d950), SCENE_PURE, SCENE_PURE,
    SCENE_PURE, SCENE_PURE, SCENE_PURE, SCENE_PURE,
    SCENE_PURE_8, SCENE_PURE_8, SCENE_PURE_8, SCENE_PURE_8, SCENE_PURE_8, SCENE_PURE,
};
#undef SCENE_PURE_8
#undef SCENE_PURE

template<unsigned Offset>
void __fastcall set_scene_word(Byte* scene, void*, Word value) {
    write(scene + Offset, value);
}

template<unsigned Offset>
Word __fastcall replace_scene_reference(Byte* scene, void*, void* replacement) {
    if (replacement) scene_method<SceneReference>(replacement, 0)(replacement);
    if (auto* prior = read<void*>(scene + Offset)) scene_release(prior);
    write(scene + Offset, replacement);
    return 1;
}

template<class... Words>
Word __fastcall scene_false(Byte*, void*, Words...) { return 0; }

template<class... Words>
void __fastcall scene_ignore(Byte*, void*, Words...) {}

Word __fastcall configure_scene_ranges_1005c5d0(Byte* scene, void*, Word a, Word b, Word c, Word d) {
    write(scene + 0x14, a);
    write(scene + 0x18, b);
    write(scene + 0x1c, c);
    write(scene + 0x20, d);
    return 1;
}

void __fastcall configure_scene_particles_1005daa0(Byte* scene) {
    std::memset(scene + 0x23f91, 0, 0x1c);
}

void __fastcall update_scene_skidmarks_1005dab0(Byte* scene, void*, const Byte* input) {
    update_dxg_scene_skidmarks_10033d40(scene + 0xe8, nullptr, input);
}

void __fastcall draw_scene_skidmarks_1005dac0(Byte* scene, void*, const Byte* input) {
    draw_dxg_scene_skidmarks_10034080(scene + 0xe8, nullptr, input);
}

void __fastcall reset_scene_skidmarks_1005dad0(Byte* scene) { reset_scene_skidmark_pool(scene + 0xe8); }
void __fastcall set_scene_particle_scale_1005db40(Byte* scene, void*, double value) {
    write(scene + 0x23fd9, static_cast<float>(value));
}

void __fastcall forward_scene_attachment_1005c1b0(Byte*, void*, void* attachment, Word a, Word b, Word c) {
    if (!attachment) return;
    using Notify = void (__thiscall*)(void*, Word, Word, Word);
    scene_method<Notify>(attachment, 17)(attachment, a, b, c);
}

void __fastcall set_scene_effect_settings_1005d060(Byte*, void*, Word a, Word b, Word c, Word d, Word e,
                                                 Word f, Byte g, Word h, Word i) {
    const Word fields[]{a, b, d, e, f, c, h, i};
    std::memcpy(dxg_traversal_pending_settings_100c5790, fields, sizeof fields);
    dxg_traversal_pending_settings_100c5790[32] = g;
    dxg_traversal_effect_dirty_100c5898 = 1;
}

DxgSceneEffect* scene_effect() { return const_cast<DxgSceneEffect*>(&dxg_scene_effect_100c57b8); }

void __fastcall set_scene_flares_1005d0d0(Byte*, void*, Byte value) {
    dxg_scene_set_flares_10038cf0(scene_effect(), nullptr, value);
}
void __fastcall set_scene_glow_1005d0f0(Byte*, void*, Byte value) {
    dxg_scene_set_glow_10038ce0(scene_effect(), nullptr, value);
}
void __fastcall set_scene_effect_mask_1005d110(Byte*, void*, Byte value) {
    dxg_traversal_effect_mask_100c5899 = value;
}
float __fastcall get_scene_intensity_1005d120(Byte*) {
    return dxg_scene_get_intensity_10039080(scene_effect());
}
void __fastcall get_scene_effect_strengths_1005d130(Byte*, void*, float* flare, float* glow) {
    if (flare) *flare = dxg_scene_effect_100c57b8.flare_strength;
    if (glow) *glow = dxg_scene_effect_100c57b8.glow_strength;
}
void __fastcall set_scene_effect_mode_1005d160(Byte*, void*, Byte value) {
    dxg_scene_set_mode_10038fb0(scene_effect(), nullptr, value);
}
void __fastcall set_scene_words_1005d460(Byte* scene, void*, Word first, Word second) {
    write(scene + 0x2414a, first);
    write(scene + 0x2414e, second);
}

using TrackMaterialLookup = void* (__cdecl*)(std::int32_t);

// 100456C0 / 10045740 walk the three material groups in the same order.
template<class Visit>
void visit_track_materials(Byte* track, Visit visit) {
    for (unsigned offset : {0x1cu, 0x24u, 0x2cu}) {
        const auto count = read<std::int32_t>(track + offset);
        const auto* const rows = read<const Byte* const*>(track + offset + 4);
        for (std::int32_t i = 0; i < count; ++i) visit(read<Byte*>(rows[i]));
    }
}

// 10045700 notifies each material through its primary interface.
void notify_dxg_scene_item_10045700(Byte* track, Word arg) {
    using Notify = void (__thiscall*)(void*, Word, Word, Word);
    visit_track_materials(track, [arg](Byte* material) {
        scene_method<Notify>(material, 11)(material, 0, 0, arg);
    });
}

// 10045770 / 1002DB70 replace only the materials whose IDs resolve.
void update_dxg_scene_item_10045770(Byte* track, TrackMaterialLookup lookup) {
    using Replace = void (__thiscall*)(void*, void*, Word);
    visit_track_materials(track, [lookup](Byte* material) {
        const auto id = read<std::int32_t>(read<const Byte*>(material + 0x5c) + 0xf0);
        if (id < 0) return;
        if (auto* const source = lookup(id)) {
            auto* const receiver = material + 0x34;
            scene_method<Replace>(receiver, 2)(receiver, source, 0);
        }
    });
}

void __fastcall forward_scene_draw_1005d7a0(Byte* scene, void*, Word first, Word second) {
    auto* const end = scene + 0x24056;
    using Draw = void (__thiscall*)(void*, Word, Word, Word);
    for (auto* node = read<Byte*>(end + 4); node != end; node = read<Byte*>(node + 4)) {
        auto* object = read<void*>(node + 8);
        scene_method<Draw>(object, 11)(object, first, second, 0);
    }
}

void __fastcall forward_scene_update_1005d7e0(Byte* scene, void*, TrackMaterialLookup lookup) {
    auto* const end = scene + 0x24046;
    for (auto* node = read<Byte*>(end + 4); node != end;) {
        auto* const object = read<Byte*>(node + 8);
        node = read<Byte*>(node + 4);
        update_dxg_scene_item_10045770(object, lookup);
    }
}

void __fastcall notify_dxg_scene_items_1005ca90(Byte* scene, void*, Word arg) {
    auto* end = scene + 0x24046;
    for (auto* node = read<Byte*>(end + 4); node != end;) {
        auto* const item = read<Byte*>(node + 8);
        node = read<Byte*>(node + 4);
        notify_dxg_scene_item_10045700(item, arg);
    }
    end = scene + 0x24056;
    using Notify = void (__thiscall*)(void*, Word, Word, Word);
    for (auto* node = read<Byte*>(end + 4); node != end;) {
        auto* const item = read<void*>(node + 8);
        node = read<Byte*>(node + 4);
        scene_method<Notify>(item, 11)(item, 0, 0, arg);
    }
}

// 1005CAF0 / 1005CBC0 use the same named-state tree with distinct type tags.
template<Word Type>
Word __fastcall lookup_scene_named_state(Byte* scene, void*, const char* name, void** result) {
    char key[32];
    copy_bounded_10086000(key, name, sizeof key);
    const auto* const tree = scene + 0x2411e;
    if (read<Word>(tree)) {
        const Byte* candidate = nullptr;
        for (auto* node = read<const Byte*>(tree + 0xc); node;) {
            if (std::strncmp(reinterpret_cast<const char*>(node + 0x10), key, sizeof key) < 0) {
                node = read<const Byte*>(node + 0xc);
            } else {
                candidate = node;
                node = read<const Byte*>(node + 8);
            }
        }
        if (candidate && std::strncmp(key, reinterpret_cast<const char*>(candidate + 0x10), sizeof key) >= 0) {
            const auto state = read<std::uintptr_t>(candidate + 0x30);
            if (read<Word>(reinterpret_cast<const Byte*>(state) + 4) == Type) {
                *result = state == 0x2c ? nullptr : reinterpret_cast<void*>(state + 8);
                return 1;
            }
        }
    }
    *result = nullptr;
    return 0;
}

float __fastcall get_scene_graph_scalar_1005db50(Byte* scene) {
    return read<float>(read<const Byte*>(scene + 0x10) + 0x40);
}

bool append_scene_array(Byte* array, void* item) {
    auto count = read<std::int32_t>(array);
    const auto capacity = read<std::int32_t>(array + 4);
    if (count >= capacity) {
        const auto growth = read<Word>(array + 8);
        void* storage = nullptr;
        if (!::_memAlloc(&storage, (static_cast<Word>(capacity) + growth) * 4)) return false;
        write(array + 4, read<Word>(array + 4) + read<Word>(array + 8));
        count = read<std::int32_t>(array);
        auto* const old = read<Byte*>(array + 0xc);
        if (storage && count > 0) std::memcpy(storage, old, static_cast<Word>(count) * 4);
        if (old) ::_memFree(old);
        write(array + 0xc, storage);
        count = read<std::int32_t>(array);
    }
    const auto tail = read<std::uintptr_t>(array + 0xc) + 4 * static_cast<Word>(count);
    if (tail) write(reinterpret_cast<Byte*>(tail), item);
    write(array, static_cast<Word>(count) + 1);
    return true;
}

using SceneItemPosition = void (__thiscall*)(void*, float*);

void* allocate_scene_graph_storage(Word bytes) {
    void* storage;
    return ::_memAlloc(&storage, bytes) ? storage : nullptr;
}

// 10060120 / 1005F220. This queue's allocator uses RTS storage per node;
// it must not take nodes from the fixed draw queues.
volatile Byte scene_distance_queue_guard_100c8088;

void insert_scene_distance(DxgTraversalQueue& queue, Byte* item) {
    register_scene_pool(scene_distance_queue_guard_100c8088);
    auto* const node = static_cast<DxgTraversalNode*>(allocate_scene_graph_storage(sizeof(DxgTraversalNode)));
    if (!node) return;
    dxg_traversal_init_node_10007730(node);
    node->item = item;
    auto* parent = &queue.end;
    bool left = true;
    const float distance = read<float>(item + 0x54);
    for (auto* current = parent->left; current;) {
        parent = current;
        left = read<float>(queued_item(current) + 0x54) > distance;
        current = left ? current->left : current->right;
    }
    link_traversal_node(&queue, &node->link, parent, left);
}

// 10060150 / 100602F0. Return the nodes in left/right/root order.
void free_scene_distance_branch(DxgTraversalQueue& queue, DxgTraversalLink* node) {
    if (!node) return;
    free_scene_distance_branch(queue, node->left);
    auto* const right = node->right;
    node->left = nullptr;
    free_scene_distance_branch(queue, right);
    node->right = nullptr;
    if (!(scene_distance_queue_guard_100c8088 & 1u)) {
        register_scene_pool(scene_distance_queue_guard_100c8088);
        register_scene_pool(scene_distance_queue_guard_100c8088);
    }
    ::_memFree(node);
    --queue.count;
}

void rebuild_track_attachments(Byte* track, const Byte* items) {
    auto* const array = track + 0x60;
    if (auto* storage = read<void*>(array + 0xc)) {
        default_two_words_10033440(array, nullptr, reinterpret_cast<Word>(storage), read<Word>(array));
        free_scene_array(array);
    }

    const auto radius = read<float>(track + 0x70);
    const auto start = read<std::uintptr_t>(items + 0xc);
    const auto end = start + 4u * read<Word>(items);
    DxgTraversalQueue queue{0, {0, &queue.end, nullptr, nullptr}};
    for (auto cell = start; cell != end; cell += 4) {
        auto* const item = read<Byte*>(reinterpret_cast<const Byte*>(cell));
        float position[3];
        scene_method<SceneItemPosition>(item, 5)(item, position);
        const auto x = static_cast<long double>(position[0]) - read<float>(track + 0x1c1);
        const auto y = static_cast<long double>(position[1]) - read<float>(track + 0x1c5);
        write(item + 0x54, static_cast<float>(y * y + x * x));
        insert_scene_distance(queue, item);
    }

    const auto distance = 150.0L + static_cast<long double>(radius) * 0.6f;
    const float limit = static_cast<float>(distance * distance);
    auto* link = queue.end.left ? leftmost_inline(queue.end.left) : &queue.end;
    for (int rank = 0; link != &queue.end; ++rank) {
        auto* const item = queued_item(link);
        link = next_inline(link);
        if ((rank >= 5 && read<float>(item + 0x54) > limit) || rank > 90) break;
        // A failed growth consumes this rank, but does not stop the rebuild.
        append_scene_array(array, item);
    }
    free_scene_distance_branch(queue, queue.end.left);
}

constexpr Word attachment_bounds_bytes = 0x1c;

// 1005F5D0. A clear leaf flag makes the slot an owned branch, not a child object.
extern const void* const scene_attachment_methods_1009adb0[1];
void* __fastcall delete_scene_attachment_branch_1005f5d0(Byte* branch, void*, Word flags) {
    write(branch, scene_attachment_methods_1009adb0 + 0);
    for (unsigned side = 0; side < 2; ++side) {
        auto* const child = branch + 0x40 + 4 * side;
        if (!branch[0x3c + side])
            if (auto* object = read<void*>(child)) scene_delete(object);
        branch[0x3c + side] = 1;
        write(child, no_scene_pointer);
    }
    if (flags & 1) ::_memFree(branch);
    return branch;
}

const void* const scene_attachment_methods_1009adb0[]{
    reinterpret_cast<const void*>(delete_scene_attachment_branch_1005f5d0),
};

void initialize_attachment_bounds(Byte* bounds) {
    // The three padding bytes are neither initialized nor used as state.
    std::memset(bounds, 0, 0x19);
}

Byte* allocate_scene_attachment_branch() {
    auto* const branch = static_cast<Byte*>(allocate_scene_graph_storage(0x48));
    if (!branch) return nullptr;
    initialize_attachment_bounds(branch + 4);
    initialize_attachment_bounds(branch + 0x20);
    branch[0x3c] = 1;
    branch[0x3d] = 1;
    write(branch, scene_attachment_methods_1009adb0 + 0);
    write(branch + 0x40, no_scene_pointer);
    write(branch + 0x44, no_scene_pointer);
    return branch;
}

// 10026A40 / 10026970: ordered comparisons, leaving an existing equal value unchanged.
void include_attachment_point(Byte* bounds, const float (&point)[3]) {
    const bool valid = bounds[0x18] != 0;
    if (!valid) bounds[0x18] = 1;
    for (unsigned axis = 0; axis < 3; ++axis) {
        const auto offset = 4 * axis;
        if (!valid || point[axis] > read<float>(bounds + 0xc + offset))
            write(bounds + 0xc + offset, point[axis]);
        if (!valid || point[axis] < read<float>(bounds + offset))
            write(bounds + offset, point[axis]);
    }
}

void merge_attachment_bounds(Byte* bounds, const Byte* source) {
    if (!bounds[0x18]) {
        bounds[0x18] = source[0x18];
        if (source[0x18]) std::memcpy(bounds, source, 0x18);
        return;
    }
    if (!source[0x18]) return;
    for (unsigned offset = 0; offset < 0xc; offset += 4)
        if (read<float>(source + offset) < read<float>(bounds + offset))
            write(bounds + offset, read<Word>(source + offset));
    for (unsigned offset = 0xc; offset < 0x18; offset += 4)
        if (read<float>(source + offset) > read<float>(bounds + offset))
            write(bounds + offset, read<Word>(source + offset));
}

extern const void* const scene_portal_hierarchy_methods_1009adb4[1];

// 1005F450: only branch slots own their targets; leaves borrow list entries.
void* __fastcall delete_scene_portal_hierarchy_1005f450(Byte* branch, void*, Word flags) {
    write(branch, scene_portal_hierarchy_methods_1009adb4 + 0);
    for (unsigned side = 0; side < 2; ++side) {
        auto* const slot = branch + 0x40 + 4 * side;
        if (!branch[0x3c + side])
            if (auto* child = read<void*>(slot)) scene_delete(child);
        branch[0x3c + side] = 1;
        write(slot, no_scene_pointer);
    }
    if (flags & 1) ::_memFree(branch);
    return branch;
}

const void* const scene_portal_hierarchy_methods_1009adb4[]{
    reinterpret_cast<const void*>(delete_scene_portal_hierarchy_1005f450),
};

// 1005E0E0, also inlined after the raw 0x48-byte allocations.
Byte* allocate_portal_hierarchy_node() {
    auto* const branch = static_cast<Byte*>(allocate_scene_graph_storage(0x48));
    if (!branch) return nullptr;
    initialize_attachment_bounds(branch + 4);
    initialize_attachment_bounds(branch + 0x20);
    branch[0x3c] = 1;
    branch[0x3d] = 1;
    write(branch, scene_portal_hierarchy_methods_1009adb4 + 0);
    write(branch + 0x40, no_scene_pointer);
    write(branch + 0x44, no_scene_pointer);
    return branch;
}

// 10026B00 / 100607C0: round the rotated components before translation,
// then expand a fresh box over the eight corners in native order.
void transform_portal_bounds(Byte* bounds, const Byte* transform) {
    if (!bounds[0x18]) return;
    float extrema[2][3];
    std::memcpy(extrema, bounds, sizeof(extrema));
    bounds[0x18] = 0;
    for (unsigned corner = 0; corner < 8; ++corner) {
        const long double x = extrema[corner & 1][0];
        const long double y = extrema[(corner >> 1) & 1][1];
        const long double z = extrema[(corner >> 2) & 1][2];
        const auto* const basis = transform + 0x50;
        const float rotated[3]{
            static_cast<float>(y * read<float>(basis + 4) + z * read<float>(basis + 8) +
                               x * read<float>(basis)),
            static_cast<float>(y * read<float>(basis + 0x10) + x * read<float>(basis + 0xc) +
                               z * read<float>(basis + 0x14)),
            static_cast<float>(y * read<float>(basis + 0x1c) + x * read<float>(basis + 0x18) +
                               z * read<float>(basis + 0x20)),
        };
        float point[3];
        for (unsigned axis = 0; axis < 3; ++axis)
            point[axis] = static_cast<float>(static_cast<long double>(rotated[axis]) +
                                             read<float>(transform + 0x44 + 4 * axis));
        include_attachment_point(bounds, point);
    }
}

// 1005F9F0, inlined in 1005E130. Ties keep the earliest candidate.
std::int32_t partition_portal_hierarchy(std::int32_t count, Byte* const* items,
                                       Byte* const* bounds, Byte** sorted_items,
                                       Byte** sorted_bounds, Word depth) {
    const auto axis = depth & 1 ? 0u : 4u;
    float split = 0;
    std::int32_t best = -1;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto candidate = read<float>(bounds[i] + axis);
        std::int32_t lower = 0;
        for (std::int32_t j = 0; j < count; ++j)
            if (read<float>(bounds[j] + axis) <= candidate) ++lower;
        const auto distance = std::abs(count / 2 - lower);
        if (best < 0 || distance < best) {
            best = distance;
            split = candidate;
        }
    }

    std::int32_t lower = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        if (!(read<float>(bounds[i] + axis) <= split)) continue;
        sorted_bounds[lower] = bounds[i];
        sorted_items[lower++] = items[i];
    }
    auto upper = lower;
    for (std::int32_t i = 0; i < count; ++i) {
        if (!(read<float>(bounds[i] + axis) > split)) continue;
        sorted_bounds[upper] = bounds[i];
        sorted_items[upper++] = items[i];
    }
    return lower;
}

// 1005E130 and the inlined root builder. 10001020 (used only by the root
// builder) discards its allocation metadata and calls the same RTS allocator.
Word build_portal_hierarchy(Byte* branch, std::int32_t count, Byte* const* items,
                            Byte* const* bounds, Word depth) {
    branch[0x1c] = 0;
    branch[0x38] = 0;
    const Word bytes = 4u * static_cast<Word>(count);
    auto** const sorted_items = static_cast<Byte**>(allocate_scene_graph_storage(bytes));
    auto** const sorted_bounds = static_cast<Byte**>(allocate_scene_graph_storage(bytes));
    if (!sorted_items || !sorted_bounds) {
        if (sorted_items) ::_memFree(sorted_items);
        if (sorted_bounds) ::_memFree(sorted_bounds);
        return 0;
    }

    auto left = partition_portal_hierarchy(count, items, bounds, sorted_items, sorted_bounds, depth);
    if (left == count && count > 1) left = count / 2;
    // Including count == 0: stock takes the first-leaf path and reads the
    // unwritten scratch entries if both zero-byte allocations succeeded.
    if (!left) left = 1;
    Word result = 1;
    for (unsigned side = 0; side < 2; ++side) {
        const auto start = side ? left : 0;
        const auto size = side ? count - left : left;
        auto* const box = branch + 4 + attachment_bounds_bytes * side;
        auto* const slot = branch + 0x40 + 4 * side;
        auto& leaf = branch[0x3c + side];
        if (size > 1) {
            leaf = 0;
            auto* const child = allocate_portal_hierarchy_node();
            write(slot, child);
            // Direct child allocation failure leaks this level's scratch.
            if (!child) return 0;
            if (build_portal_hierarchy(child, size, sorted_items + start, sorted_bounds + start,
                                       depth + 1) != 1) {
                result = 0;
                break;
            }
            merge_attachment_bounds(box, child + 4);
            merge_attachment_bounds(box, child + 0x20);
        } else {
            if (!side) leaf = 1;
            if (!side || count > 1) {
                std::memcpy(box, sorted_bounds[start], attachment_bounds_bytes);
                write(slot, sorted_items[start]);
            } else {
                write(slot, no_scene_pointer);
            }
            if (side) leaf = 1;
        }
    }
    ::_memFree(sorted_items);
    ::_memFree(sorted_bounds);
    return result;
}

Word rebuild_portal_hierarchy(Byte* scene) {
    auto* const root_slot = scene + 0x240a2;
    if (auto* old = read<void*>(root_slot)) scene_delete(old);
    const auto count = read<std::int32_t>(scene + 0x2405e);
    write(root_slot, no_scene_pointer);
    if (count <= 0) return 1;

    auto* const root = allocate_portal_hierarchy_node();
    write(root_slot, root);
    if (!root) return 0;

    const Word pointer_bytes = 4u * static_cast<Word>(count);
    auto** const items = static_cast<Byte**>(allocate_scene_graph_storage(pointer_bytes));
    auto* const boxes = static_cast<Byte*>(
        allocate_scene_graph_storage(attachment_bounds_bytes * static_cast<Word>(count)));
    if (boxes)
        for (std::int32_t i = 0; i < count; ++i)
            initialize_attachment_bounds(boxes + attachment_bounds_bytes * i);
    auto** const bounds = static_cast<Byte**>(allocate_scene_graph_storage(pointer_bytes));

    Word result = 0;
    if (items && bounds && boxes) {
        auto* node = read<Byte*>(scene + 0x2405a);
        std::int32_t qualified = 0;
        for (std::int32_t i = 0; i < count; ++i) {
            auto* const portal = read<Byte*>(node + 8);
            node = read<Byte*>(node + 4);
            if (read<Word>(portal + 0x38)) continue; // 100224A0 is a field getter.
            auto* const box = boxes + attachment_bounds_bytes * qualified;
            box[0x18] = 0;
            const auto* const transform = read<const Byte*>(portal + 0x30);
            merge_attachment_bounds(box, read<const Byte*>(transform + 0x40) + 0x10);
            transform_portal_bounds(box, transform);
            items[qualified] = portal;
            bounds[qualified++] = box;
        }
        result = build_portal_hierarchy(read<Byte*>(root_slot), qualified, items, bounds, 0);
    }
    if (items) ::_memFree(items);
    if (bounds) ::_memFree(bounds);
    if (boxes) ::_memFree(boxes);
    if (result != 1) {
        if (auto* partial = read<void*>(root_slot)) scene_delete(partial);
        write(root_slot, no_scene_pointer);
    }
    return result;
}

// 1005EDD0. Select a split from the input minima, preserving source order
// on each side. Even a single leaf goes through both scratch allocations.
Word build_scene_attachment_branch(Byte* branch, std::int32_t count, Byte* const* items,
                                   Byte* const* input_bounds, Word depth) {
    branch[0x1c] = 0;
    branch[0x38] = 0;
    const Word bytes = 4u * static_cast<Word>(count);
    auto** const sorted_items = static_cast<Byte**>(allocate_scene_graph_storage(bytes));
    auto** const sorted_bounds = static_cast<Byte**>(allocate_scene_graph_storage(bytes));
    if (!sorted_items || !sorted_bounds) {
        if (sorted_items) ::_memFree(sorted_items);
        if (sorted_bounds) ::_memFree(sorted_bounds);
        return 0;
    }

    const unsigned axis_offset = depth & 1 ? 0 : 4;
    float split = 0;
    std::int32_t best = -1;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto candidate = read<float>(input_bounds[i] + axis_offset);
        std::int32_t lower = 0;
        for (std::int32_t j = 0; j < count; ++j)
            if (read<float>(input_bounds[j] + axis_offset) <= candidate) ++lower;
        const auto difference = std::abs(count / 2 - lower);
        if (best == -1 || difference < best) {
            best = difference;
            split = candidate;
        }
    }
    std::int32_t left_count = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        if (!(read<float>(input_bounds[i] + axis_offset) <= split)) continue;
        sorted_items[left_count] = items[i];
        sorted_bounds[left_count++] = input_bounds[i];
    }
    auto upper = left_count;
    for (std::int32_t i = 0; i < count; ++i) {
        if (!(read<float>(input_bounds[i] + axis_offset) > split)) continue;
        sorted_items[upper] = items[i];
        sorted_bounds[upper++] = input_bounds[i];
    }
    if (left_count == count && count > 1) left_count = count / 2;
    if (!left_count) left_count = 1;

    Word result = 1;
    for (unsigned side = 0; side < 2; ++side) {
        const auto begin = side ? left_count : 0;
        const auto size = side ? count - left_count : left_count;
        auto* const bounds = branch + 4 + attachment_bounds_bytes * side;
        auto* const child_slot = branch + 0x40 + 4 * side;
        auto& leaf = branch[0x3c + side];
        if (size > 1) {
            leaf = 0;
            auto* const child = allocate_scene_attachment_branch();
            write(child_slot, child);
            // The native direct allocation failure bypasses the scratch frees.
            if (!child) return 0;
            if (build_scene_attachment_branch(child, size, sorted_items + begin, sorted_bounds + begin,
                                              depth + 1) != 1) {
                result = 0;
                break;
            }
            merge_attachment_bounds(bounds, child + 4);
            merge_attachment_bounds(bounds, child + 0x20);
        } else {
            if (!side) leaf = 1;
            if (size) {
                std::memcpy(bounds, sorted_bounds[begin], attachment_bounds_bytes);
                write(child_slot, sorted_items[begin]);
            } else {
                write(child_slot, no_scene_pointer);
            }
            if (side) leaf = 1;
        }
    }
    ::_memFree(sorted_items);
    ::_memFree(sorted_bounds);
    return result;
}

// 1005B0E0. Publish before gathering positions, then tear down a failed
// partial hierarchy only after freeing the available input scratch.
Word rebuild_scene_attachments(Byte* scene) {
    auto* const root_slot = scene + 0x24132;
    if (auto* old = read<void*>(root_slot)) scene_delete(old);
    const auto count = read<std::int32_t>(scene + 0x24019);
    write(root_slot, no_scene_pointer);
    if (count <= 0) return 1;

    auto* const root = allocate_scene_attachment_branch();
    write(root_slot, root);
    if (!root) return 0;
    const Word pointer_bytes = 4u * static_cast<Word>(count);
    auto** const copied_items = static_cast<Byte**>(allocate_scene_graph_storage(pointer_bytes));
    auto* const bounds = static_cast<Byte*>(
        allocate_scene_graph_storage(attachment_bounds_bytes * static_cast<Word>(count)));
    if (bounds)
        for (std::int32_t i = 0; i < count; ++i)
            initialize_attachment_bounds(bounds + attachment_bounds_bytes * i);
    auto** const input_bounds = static_cast<Byte**>(allocate_scene_graph_storage(pointer_bytes));
    Word result = 0;
    if (copied_items && bounds && input_bounds) {
        const auto* const items = read<const Byte*>(scene + 0x24025);
        for (std::int32_t i = 0; i < count; ++i) {
            auto* const item = read<Byte*>(items + 4 * i);
            float position[3];
            scene_method<SceneItemPosition>(item, 5)(item, position);
            auto* const box = bounds + attachment_bounds_bytes * i;
            box[0x18] = 0;
            float corner[3];
            for (int axis = 2; axis >= 0; --axis)
                corner[axis] = static_cast<float>(static_cast<long double>(position[axis]) - 8.0L);
            include_attachment_point(box, corner);
            for (int axis = 2; axis >= 0; --axis)
                corner[axis] = static_cast<float>(static_cast<long double>(position[axis]) + 8.0L);
            include_attachment_point(box, corner);
            input_bounds[i] = box;
            copied_items[i] = item;
        }
        result = build_scene_attachment_branch(read<Byte*>(root_slot), count, copied_items, input_bounds, 0);
    }
    if (copied_items) ::_memFree(copied_items);
    if (input_bounds) ::_memFree(input_bounds);
    if (bounds) ::_memFree(bounds);
    if (result != 1) {
        if (auto* partial = read<void*>(root_slot)) scene_delete(partial);
        write(root_slot, no_scene_pointer);
    }
    return result;
}

bool remove_scene_array(Byte* array, const void* item) {
    const auto count = read<std::int32_t>(array);
    auto* const storage = read<Byte*>(array + 0xc);
    for (std::int32_t i = 0; i < count; ++i) {
        auto* const cell = storage + i * 4;
        if (read<const void*>(cell) != item) continue;
        if (const auto tail = count - i - 1) std::memmove(cell, cell + 4, tail * 4);
        write(array, static_cast<Word>(count - 1));
        return true;
    }
    return false;
}

void update_scene_single_item_flag(Byte* scene) {
    if (!read<Word>(scene + 0x24019) && read<Word>(scene + 0x24029) == 1) scene[0x24039] = 1;
}

Word __fastcall add_dxg_scene_item_1005c710(Byte* scene, void*, void* item) {
    if (!append_scene_array(scene + 0x24019, item)) return 0;
    scene[0x24039] = 0;
    return 1;
}

Word __fastcall add_dxg_scene_item_1005c600(Byte* scene, void*, void* item) {
    if (!add_dxg_scene_item_1005c710(scene, nullptr, item)) return 0;
    finalize_dxg_scene_graph_1005aea0(scene);
    return 1;
}

Word __fastcall add_dxg_scene_item_1005c8c0(Byte* scene, void*, void* item) {
    if (!append_scene_array(scene + 0x24029, item)) return 0;
    update_scene_single_item_flag(scene);
    return 1;
}

Word __fastcall remove_dxg_scene_item_1005c810(Byte* scene, void*, void* item) {
    if (!remove_scene_array(scene + 0x24019, item)) return 0;
    update_scene_single_item_flag(scene);
    finalize_dxg_scene_graph_1005aea0(scene);
    return 1;
}

Word __fastcall remove_dxg_scene_item_1005c9d0(Byte* scene, void*, void* item) {
    if (!remove_scene_array(scene + 0x24029, item)) return 0;
    update_scene_single_item_flag(scene);
    return 1;
}

void __fastcall configure_dxg_scene_1005d2f0(Byte* scene, void*, double value) {
    write(scene + 0x2413e, value);
    using Setter = void (__thiscall*)(void*, float);
    for (auto* node = read<const Byte*>(scene + 0x2413a); node; node = read<const Byte*>(node + 4)) {
        if (auto* attachment = read<void*>(read<const Byte*>(node) + 0x38))
            scene_method<Setter>(attachment, 3)(attachment, static_cast<float>(value));
    }
}

void __fastcall notify_dxg_scene_items_1005d430(Byte* scene) {
    for (auto* node = read<const Byte*>(scene + 0x2413a); node; node = read<const Byte*>(node + 4)) {
        if (auto* attachment = read<void*>(read<const Byte*>(node) + 0x38))
            scene_method<SceneReference>(attachment, 4)(attachment);
    }
}

void __fastcall configure_dxg_scene_1005d4d0(Byte* scene, void*, const Byte* direction) {
    constexpr double threshold = 0.0001;
    if (direction && (std::fabs(static_cast<long double>(read<float>(direction)) -
                                read<float>(scene + 0x2415e)) > threshold ||
                      std::fabs(static_cast<long double>(read<float>(direction + 4)) -
                                read<float>(scene + 0x24162)) > threshold)) {
        scene[0x2416a] = 1;
        std::memcpy(scene + 0x2415e, direction, 3 * sizeof(float));
    }
}

using SceneEntryCallback = void (__cdecl*)(void*, void*, const char*);

void __fastcall update_dxg_scene_resource_1005d6b0(Byte* scene, void*, SceneEntryCallback callback) {
    if (!callback) return;
    for (auto* node = read<const Byte*>(scene + 0x2416b); node; node = read<const Byte*>(node + 0x24)) {
        if (read<void*>(node) && node[4])
            callback(nullptr, nullptr, reinterpret_cast<const char*>(node + 4));
    }
}

void __fastcall query_dxg_scene_resource_1005d6f0(Byte* scene, void*, SceneEntryCallback callback) {
    if (!callback) return;
    using Test = Byte (__thiscall*)(void*);
    for (auto* node = read<const Byte*>(scene + 0x2416b); node; node = read<const Byte*>(node + 0x24)) {
        auto* reader = read<Byte*>(node);
        if (!reader || !node[4] || !scene_method<Test>(reader, 16)(reader)) continue;
        reader = read<Byte*>(node);
        if (auto* child = read<Byte*>(reader + 0x30))
            callback(child + 0x2c, reader ? reader + 0x2c : nullptr,
                     reinterpret_cast<const char*>(node + 4));
    }
}

// 10059190 retains the scene effect before marking the scene as a user.
Word initialize_scene_resource_10059190(Byte* scene) {
    dxg_scene_retain_10038f70(scene_effect());
    scene[0x24170] = 1;
    return 1;
}

const void* const scene_resource_methods_1009abd0[]{
    SCENE_METHOD(retain_scene_primary_1005da00), SCENE_METHOD(release_scene_primary_1005da10),
    SCENE_METHOD(draw_dxg_scene_scope_10054b30), SCENE_METHOD(draw_dxg_scene_scope_10054a40),
    SCENE_METHOD(lookup_scene_named_state<1>), SCENE_METHOD(lookup_scene_named_state<3>),
    SCENE_METHOD(configure_scene_ranges_1005c5d0),
    SCENE_METHOD(replace_scene_reference<0x23fc1>), SCENE_METHOD(replace_scene_reference<0x23fc5>),
    SCENE_METHOD(replace_scene_reference<0x23fcd>), SCENE_METHOD(scene_false<Word>),
    SCENE_METHOD(add_dxg_scene_item_1005c8c0), SCENE_METHOD(add_dxg_scene_item_1005c600),
    SCENE_METHOD(insert_dxg_scene_key_1005c1f0), SCENE_METHOD(scene_false<Word>),
    SCENE_METHOD(remove_dxg_scene_item_1005c9d0), SCENE_METHOD(remove_dxg_scene_item_1005c810),
    SCENE_METHOD(remove_dxg_scene_key_1005c3e0), SCENE_METHOD(set_scene_word<0x23f91>),
    SCENE_METHOD(set_scene_word<0x23f95>), SCENE_METHOD(set_scene_word<0x23f99>),
    SCENE_METHOD(set_scene_word<0x23fa1>), SCENE_METHOD(set_scene_word<0x23f9d>),
    SCENE_METHOD(set_scene_word<0x23fa5>), SCENE_METHOD(set_scene_word<0x23fa9>),
    SCENE_METHOD(configure_scene_particles_1005daa0), SCENE_METHOD(update_scene_skidmarks_1005dab0),
    SCENE_METHOD(draw_scene_skidmarks_1005dac0), SCENE_METHOD(reset_scene_skidmarks_1005dad0),
    SCENE_METHOD((scene_false<Word, Word>)), SCENE_METHOD(set_scene_particle_scale_1005db40),
    SCENE_METHOD(default_two_words_10033440), SCENE_METHOD(default_two_words_10033440),
    SCENE_METHOD(default_two_words_10033440), SCENE_METHOD(scene_false<Word>),
    SCENE_METHOD((scene_false<Word, Word, Word>)), SCENE_METHOD(notify_dxg_scene_items_1005ca90),
    SCENE_METHOD(forward_scene_attachment_1005c1b0), SCENE_METHOD((scene_ignore<Word, Word, Word>)),
    SCENE_METHOD(set_scene_effect_settings_1005d060), SCENE_METHOD(set_scene_flares_1005d0d0),
    SCENE_METHOD(set_scene_glow_1005d0f0), SCENE_METHOD(set_scene_effect_mask_1005d110),
    SCENE_METHOD(get_scene_intensity_1005d120), SCENE_METHOD(get_scene_effect_strengths_1005d130),
    SCENE_METHOD(set_scene_effect_mode_1005d160), SCENE_METHOD(configure_dxg_scene_1005d2f0),
    SCENE_METHOD(notify_dxg_scene_items_1005d430), SCENE_METHOD(set_scene_words_1005d460),
    SCENE_METHOD(configure_dxg_scene_1005d4d0), SCENE_METHOD(update_dxg_scene_resource_1005d6b0),
    SCENE_METHOD(query_dxg_scene_resource_1005d6f0), SCENE_METHOD(set_dxg_app_callback_1005d750),
    SCENE_METHOD(set_dxg_traversal_fog_100549f0), SCENE_METHOD(forward_scene_draw_1005d7a0),
    SCENE_METHOD(forward_scene_update_1005d7e0), SCENE_METHOD(get_scene_graph_scalar_1005db50),
    SCENE_METHOD(add_dxg_scene_item_1005c710), SCENE_METHOD(default_two_words_10033440),
};
#undef SCENE_METHOD

} // namespace

// 1005B3C0.
Word __fastcall rebuild_dxg_scene_portal_hierarchy_1005b3c0(Byte* scene) {
    return rebuild_portal_hierarchy(scene);
}

// 1005AEA0. The reader's track list is already published, including on
// graph-adoption failures where Slot 71 still invokes this finalizer.
Word __fastcall finalize_dxg_scene_graph_1005aea0(Byte* scene) {
    auto* const end = scene + 0x24046;
    for (auto* node = read<Byte*>(end + 4); node != end;) {
        auto* const next = read<Byte*>(node + 4);
        rebuild_track_attachments(read<Byte*>(node + 8), scene + 0x24019);
        node = next;
    }
    return rebuild_scene_attachments(scene);
}

Word __fastcall create_dxg_scene_resource_10058400(DxgRenderer* renderer, void*, void** output, void* descriptor) {
    *output = nullptr;
    void* storage;
    if (!::_memAlloc(&storage, scene_bytes) || !storage) {
        reset_dxg_renderer_states_10009a30(renderer);
        return 0;
    }
    auto* const scene = construct_scene_resource_10058580(static_cast<Byte*>(storage));
    if (!descriptor) {
        *output = scene;
        reset_dxg_renderer_states_10009a30(renderer);
        return 1;
    }

    dxg_world_archive_100b6aa0 = scene + 0x2411e;
    dxg_light_scene_100c58a0 = scene;
    auto* const reader = static_cast<Byte*>(acquire_dxg_resource_reader_10007060(descriptor, 1, 0));
    clear_dxg_scene_reader_cache_10058486();
    dxg_world_archive_100b6aa0 = nullptr;
    if (reader) {
        std::memcpy(scene + 0x2403a, reader + 0xc, 0xc);
        const auto built = build_dxg_scene_graph_1005a860(scene, reader);
        finalize_dxg_scene_graph_1005aea0(scene);
        if (built == 1) {
            *output = scene;
            load_dxg_scene_particle_textures_10013950(scene + 0x23efc);
            load_dxg_scene_skidmark_texture_10034640(scene + 0xe8);
            initialize_scene_resource_10059190(scene);
            reset_dxg_renderer_states_10009a30(renderer);
            return 1;
        }
    }
    scene_release(scene);
    reset_dxg_renderer_states_10009a30(renderer);
    return 0;
}

// Shape resource and both native archive views.
extern const void* const dxg_compiled_root_table_10097670[2];
extern const void* const dxg_abstract_archive_table_10097730[2];
extern volatile SignedWord dxg_material_pass_index_100b6bc8;
extern const Byte* volatile dxg_material_pass_record_100b6bcc;
extern volatile Word dxg_env_map_technique_100aaab0;
void* __fastcall construct_dxg_compiled_node_10017710(void*);
void* __fastcall construct_dxg_shape_material_reference_1001a030(void*);
void* __cdecl acquire_dxg_alternate_reader_10007180(void*, Word);
void __fastcall retain_node_archive_1004a690(Byte*);
Byte __fastcall release_node_archive_1004a6a0(Byte*);
Byte __fastcall default_true_10005ef0(void*);
void __fastcall default_one_word_10027a10(void*, void*, Word);
void __cdecl project_dxg_group_bounds_100298a0(void*, const void*);

void __cdecl setup_dxg_projected_shape_shader_100296f0();
void __cdecl setup_dxg_mega_shader_100065e0(Byte*);
volatile Byte dxg_mega_shader_active_100b589c;
void __cdecl upload_dxg_shape_lightmap_constants_10028fc0(Byte*);
extern volatile float dxg_inv_viewport_u_100aaabc;
extern volatile float dxg_inv_viewport_v_100aaac0;
void __fastcall transform_dxg_shape_point_10053a70(void*, void*, float*, const void*);
void __fastcall transform_dxg_shape_basis_10053ac0(void*, void*, float*, const void*);

namespace {

struct ShapeBounds {
    Word coordinates[6];
    Byte valid;
    Byte padding[3];
};

struct CompiledShape {
    Table volatile methods;
    SignedWord references;
    Table volatile archive;
    Word flags;
    ShapeBounds bounds;
    Byte* volatile appearance;
    Byte* volatile geometry;
};

NR_ASSERT_LAYOUT_32((sizeof(ShapeBounds) == 0x1c && sizeof(CompiledShape) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledShape, archive) == 8 && offsetof(CompiledShape, bounds) == 0x10 &&
              offsetof(CompiledShape, appearance) == 0x2c && offsetof(CompiledShape, geometry) == 0x30), "");

extern const void* const shape_methods_10099e68[19];
extern const void* const shape_car_methods_10099ec0[19];
const void* const shape_archive_10099e60[2]{
    reinterpret_cast<const void*>(retain_node_archive_1004a690),
    reinterpret_cast<const void*>(release_node_archive_1004a6a0),
};
const void* const shape_car_archive_10099eb4[3]{
    reinterpret_cast<const void*>(retain_node_archive_1004a690),
    reinterpret_cast<const void*>(release_node_archive_1004a6a0), nullptr,
};

const char* __fastcall shape_name_10032f80(void*) { return "CompiledShape"; }
const char* __fastcall shape_car_name_10033000(void*) { return "CompiledShapeCarMegaShader"; }

// 10032F90, inlined by the factories except for the car path's shared base.
CompiledShape* allocate_shape(bool car, void* storage) {
    if (!::_memAlloc(&storage, sizeof(CompiledShape)) || !storage) return nullptr;
    auto* const shape = ::new (storage) CompiledShape;
    if (car) {
        shape->references = 1;
        shape->archive = dxg_abstract_archive_table_10097730;
        shape->flags = 0;
        for (auto& coordinate : shape->bounds.coordinates) coordinate = 0;
        shape->bounds.valid = 0;
    } else {
        construct_dxg_compiled_node_10017710(shape);
    }
    shape->appearance = nullptr;
    shape->geometry = nullptr;
    shape->methods = shape_methods_10099e68;
    shape->archive = shape_archive_10099e60;
    if (car) {
        shape->methods = shape_car_methods_10099ec0;
        shape->archive = shape_car_archive_10099eb4;
    }
    return shape;
}

// 1002B710, then the scalar-deleting wrapper.
void* __fastcall delete_shape_10032fd0(CompiledShape* shape, void*, Word flags) {
    auto* const appearance = shape->appearance;
    shape->methods = shape_methods_10099e68;
    shape->archive = shape_archive_10099e60;
    release_node_100073d0(appearance);
    release_node_100073d0(shape->geometry);
    shape->appearance = nullptr;
    shape->geometry = nullptr;
    shape->methods = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(shape);
    return shape;
}

void* __fastcall finalize_shape_10019db0(CompiledShape* shape) {
    void* storage = shape;
    if (!::_memAlloc(&storage, 0x3c) || !storage) return nullptr;
    auto* const reference = static_cast<Byte*>(construct_dxg_shape_material_reference_1001a030(storage));
    if (!reference) return nullptr;

    // Adopt the shape, but retain its appearance through the archive's own slot.
    write(reference + 0x30, shape);
    std::memcpy(reference + 0x10, &shape->bounds, sizeof shape->bounds);
    const Word flags = shape->flags;
    auto* const appearance = shape->appearance;
    write(reference + 0x0c, flags);
    write(reference + 0x2c, appearance);
    call_member(appearance + 8, 0);
    return reference;
}

template<unsigned Offset, bool Geometry, class... Args>
void forward_shape(CompiledShape* shape, Args... args) {
    auto* const child = Geometry ? shape->geometry : shape->appearance;
    if (child) call_member(child, Offset, args...);
}

void __fastcall forward_shape_appearance_10032f20(CompiledShape* shape, void*, Word a, Word b, Word c) {
    forward_shape<0x2c, false>(shape, a, b, c);
}

void __fastcall forward_shape_geometry_10032f40(CompiledShape* shape, void*, Word a, Word b, Word c) {
    forward_shape<0x30, true>(shape, a, b, c);
}

void __fastcall forward_shape_geometry_10032f50(CompiledShape* shape, void*, Word a, Word b) {
    forward_shape<0x34, true>(shape, a, b);
}

void __fastcall forward_shape_appearance_10032f60(CompiledShape* shape) {
    forward_shape<0x38, false>(shape);
}

void __fastcall forward_shape_appearance_10032f70(CompiledShape* shape) {
    forward_shape<0x3c, false>(shape);
}

bool shape_visible(const ShapeBounds& bounds) {
    return portal_bounds_visible_10053b60(dxg_scene_scope_100c58a4, nullptr,
                                        reinterpret_cast<const Byte*>(&bounds)) != 0;
}

Byte* shape_vertices(const CompiledShape& shape) { return read<Byte*>(shape.geometry + 0x30); }

// 10032060 goes directly to the geometry's primitive, not its root draw slot.
void draw_shape_primitive(const CompiledShape& shape) {
    call_member(read<void*>(shape.geometry + 0x2c), 0x48);
}

void draw_shape_geometry(const CompiledShape& shape, Byte project, Byte bind_format) {
    call_member(shape_vertices(shape), 0x48, project, bind_format);
    draw_shape_primitive(shape);
}

bool shape_has_texture(const CompiledShape& shape) {
    const auto pass = dxg_material_pass_index_100b6bc8;
    const auto* const passes = read<const Byte*>(shape.appearance + 0x5c);
    return read<Word>(read<const Byte*>(passes + 8 + 4 * pass) + 0x0c) != 0;
}

void bind_shape_texture(const CompiledShape& shape, Word lane, Word stage) {
    const auto coordinates = read<Word>(shape_vertices(shape) + 0x34 + 4 * lane);
    auto* const texture = read<void*>(shape.appearance + 0x38 + 4 * lane);
    dxg_scene_apply_record_1003bd90(texture, nullptr, stage, coordinates);
}

template<unsigned Index, class... Args>
SignedWord shape_effect(unsigned slot, Args... args) {
    auto* const effect = dxg_device_buffers_100b6ac4[Index];
    using Call = SignedWord (__stdcall*)(void*, Args...);
    return read<Call>(read<const Byte*>(static_cast<const Byte*>(effect)) + slot)(effect, args...);
}

// 100288A0 sets fadeRange before its first matrix multiply.
void upload_shape_environment_constants() {
    if (!dxg_device_buffers_100b6ac4[0]) return;
    float projection[16], world[16], view[16], view_project[16], world_view[16], world_view_project[16];
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, world);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 2, view);
    shape_effect<0>(0x3c, "fadeRange", __builtin_bit_cast(float, Word{0x40a00001}));
    dxg_traversal_multiply_matrix_10062724(view_project, view, projection);
    shape_effect<0>(0x4c, "matViewProject", view_project);
    dxg_traversal_multiply_matrix_10062724(world_view, world, view);
    dxg_traversal_multiply_matrix_10062724(world_view_project, world_view, projection);
    shape_effect<0>(0x4c, "matWorldView", world_view);
    shape_effect<0>(0x4c, "matWorldViewProject", world_view_project);
    const auto* const position = call_member<const float*>(dxg_scene_view_100c589c, 0x20);
    float eye[4]{position[0], position[1], position[2], 1.f};
    shape_effect<0>(0x44, "vecPosition", eye);
    shape_effect<0>(0x4c, "matWorld", world);
    float rotation[16];
    dxg_traversal_roll_matrix_10063220(rotation, read<float>(renderer_bytes() + 0x11));
    shape_effect<0>(0x4c, "envRotate", rotation);
}

// 100287C0 uses neither the bump effect nor its anisotropic filter changes.
bool begin_shape_environment_effect(bool shiny) {
    if (!dxg_device_buffers_100b6ac4[0]) return false;
    upload_shape_environment_constants();
    if (dxg_env_map_technique_100aaab0 != static_cast<Word>(shiny)) {
        shape_effect<0>(0x2c, shiny ? "EMAndShinyMap_OnePass" : "EMOnly_OnePass");
        dxg_env_map_technique_100aaab0 = shiny;
    }
    for (Word stage = 0; stage != 2; ++stage) {
        flush_stage_state(stage, 0x0d, 1);
        flush_stage_state(stage, 0x0e, 1);
    }
    cache_dxg_texture_address_1003bec0(0, 1, 1);
    cache_dxg_texture_address_1003bec0(1, 1, 1);
    Word passes;
    if (shape_effect<0>(0x7c, &passes, Word{1}) < 0) return false;
    shape_effect<0>(0x80, Word{0});
    write(reinterpret_cast<Byte*>(dxg_active_renderer_100b5aa0) + 0x35, Word{0});
    return true;
}

// 10028A30 and 10029310 are identical apart from the effect object.
template<unsigned Index>
void end_shape_effect() {
    if (dxg_device_buffers_100b6ac4[Index]) shape_effect<Index>(0x84);
}

bool shape_shader_version_matches(const Byte* renderer) {
    return read<Word>(read<const Byte*>(renderer + 0x96a4) + 0x8e) == 0x40;
}

bool can_use_shape_environment_effect() {
    if (!dxg_device_buffers_100b6ac4[0] || dxg_vertex_projection_override_100b6bbc) return false;
    const auto* const renderer = renderer_bytes();
    return !read<Word>(renderer + 0x25) && shape_shader_version_matches(renderer);
}

bool can_use_shape_lightmap_effect() {
    if (!dxg_device_buffers_100b6ac4[2]) return false;
    const auto* const renderer = renderer_bytes();
    return !renderer[0x9db7] && shape_shader_version_matches(renderer);
}

// 1002AF70. The effect candidate is selected before texture binding; the
// software projection flag follows the lanes actually bound.
void draw_shape_material(CompiledShape* shape) {
    bool try_environment = false;
    bool environment_lane = false;
    if (shape_has_texture(*shape)) {
        const auto* pass = dxg_material_pass_record_100b6bcc;
        const Word first = read<Word>(pass + 0x0c);
        environment_lane = first == 6;
        try_environment = environment_lane || (read<SignedWord>(pass + 4) > 1 && read<Word>(pass + 0x10) == 6);
        bind_shape_texture(*shape, first, 0);
        pass = dxg_material_pass_record_100b6bcc;
        if (read<SignedWord>(pass + 4) > 1) {
            const Word second = read<Word>(pass + 0x10);
            environment_lane |= second == 6;
            bind_shape_texture(*shape, second, 1);
        }
    } else {
        flush_stage_state(0, 1, 1);
    }

    bool effect = false;
    if (can_use_shape_environment_effect() && try_environment)
        effect = begin_shape_environment_effect(read<SignedWord>(dxg_material_pass_record_100b6bcc + 4) > 1);
    draw_shape_geometry(*shape, environment_lane && !effect, !effect);
    if (effect) end_shape_effect<0>();
}

void __fastcall draw_shape_primary_1002b3a0(CompiledShape* shape) {
    if (shape_visible(shape->bounds) && (shape->flags & 0x10)) draw_shape_material(shape);
}

void __fastcall draw_shape_secondary_1002b220(CompiledShape* shape) {
    if (shape_visible(shape->bounds) && (shape->flags & 8)) draw_shape_material(shape);
}

// 1002B0D0 and 1002B250: this draw is not culled and always returns true.
Byte __fastcall draw_shape_mask_1002b250(CompiledShape* shape) {
    if (shape_has_texture(*shape)) {
        bind_shape_texture(*shape, read<Word>(dxg_material_pass_record_100b6bcc + 0x0c), 0);
        flush_stage_state(0, 1, 4);
        flush_stage_state(0, 2, 2);
        flush_stage_state(0, 3, 0);
    } else {
        flush_stage_state(0, 1, 2);
        flush_stage_state(0, 2, 0);
        reset_dxg_texture_binding_1003bd60(0);
    }
    draw_shape_geometry(*shape, 0, 1);
    return 1;
}

// 1002B260 and 1002B380.
void __fastcall draw_visible_shape_1002b260(CompiledShape* shape) {
    if (shape_visible(shape->bounds)) draw_shape_geometry(*shape, 0, 1);
}

// 1002B280 and 1002B340. 10029890, the trailing return, is a single RET.
void __fastcall draw_projected_shape_1002b280(CompiledShape* shape) {
    ShapeBounds projected;
    for (auto& coordinate : projected.coordinates) coordinate = 0;
    projected.valid = 0;
    project_dxg_group_bounds_100298a0(&projected, &shape->bounds);
    if (!(shape->flags & 0x100) || !shape_visible(projected)) return;
    const auto* const geometry = shape->geometry;
    if (!read<void*>(geometry + 0x2c) || !read<void*>(geometry + 0x30)) return;
    setup_dxg_projected_shape_shader_100296f0();
    call_member(shape->geometry, 0x48);
    draw_shape_primitive(*shape);
}

// 10028F70 overwrites its own packet argument with the Begin pass count.
void begin_shape_lightmap_effect(Byte* packet) {
    if (!dxg_device_buffers_100b6ac4[2]) return;
    upload_dxg_shape_lightmap_constants_10028fc0(packet);
    Word passes = reinterpret_cast<Word>(packet);
    if (shape_effect<2>(0x7c, &passes, Word{1}) < 0) return;
    shape_effect<2>(0x80, Word{0});
    write(reinterpret_cast<Byte*>(dxg_active_renderer_100b5aa0) + 0x35, Word{0});
}

// 1002B300 and 1002B190: the call to Begin does not control bind_format or End.
void __fastcall draw_shape_lightmap_1002b300(CompiledShape* shape, void*, Byte* packet) {
    if (!shape_visible(shape->bounds) || !(shape->flags & 0x80) || !packet || device_option(0x42)) return;
    auto* const binding = read<void*>(packet);
    if (!binding) return;
    call_member(binding, 0x0c, Word{0}, read<Word>(shape_vertices(*shape) + 0x54));
    const bool effect = can_use_shape_lightmap_effect();
    if (effect) begin_shape_lightmap_effect(packet);
    call_member(shape_vertices(*shape), 0x4c, packet, static_cast<Byte>(!effect));
    draw_shape_primitive(*shape);
    if (effect) end_shape_effect<2>();
}

// 10006E10 shares the active byte with 100065E0 and restores native filters.
void finish_dxg_mega_shader_10006e10() {
    if (!dxg_mega_shader_active_100b589c) return;
    const auto* const context = read<const Byte*>(renderer_bytes() + 0x96a4);
    auto* const device = context ? read<void*>(context + 0x32) : nullptr;
    using SetShader = SignedWord (__stdcall*)(void*, Word);
    const auto set_shader = read<SetShader>(read<const Byte*>(static_cast<const Byte*>(device)) + 0x160);
    set_shader(device, 0);
    dxg_mega_shader_active_100b589c = 0;
    set_traversal_filters_1001dd10(&dxg_device_config_100b6138);
}

// 1002B3D0 and 1002B430. Only lane 8 is skipped; the stage counter is packed.
void __fastcall draw_shape_car_1002b3d0(CompiledShape* shape) {
    if (!shape_visible(shape->bounds) || !(shape->flags & 8)) return;
    Word stage = 0;
    for (unsigned offset = 0x0c; offset != 0x1c; offset += 4) {
        const Word lane = read<Word>(dxg_material_pass_record_100b6bcc + offset);
        if (lane != 8) bind_shape_texture(*shape, lane, stage++);
    }
    auto* const packet = dxg_traversal_child_packet_100b6bf0;
    auto* const binding = packet ? read<void*>(packet) : nullptr;
    if (binding) {
        call_member(binding, 0x0c, Word{3}, read<Word>(shape_vertices(*shape) + 0x54));
        setup_dxg_mega_shader_100065e0(packet);
    }
    draw_shape_geometry(*shape, 0, 0);
    if (binding) finish_dxg_mega_shader_10006e10();
}

#define SHAPE_SLOT(method) reinterpret_cast<const void*>(method)
#define SHAPE_SHARED_TAIL \
    SHAPE_SLOT(default_true_10005ef0), SHAPE_SLOT(forward_shape_appearance_10032f20), \
    SHAPE_SLOT(forward_shape_geometry_10032f40), SHAPE_SLOT(forward_shape_geometry_10032f50), \
    SHAPE_SLOT(forward_shape_appearance_10032f60), SHAPE_SLOT(forward_shape_appearance_10032f70), \
    SHAPE_SLOT(default_true_10005ef0), SHAPE_SLOT(dxg_empty_exit_callback_10027a00), \
    SHAPE_SLOT(dxg_empty_exit_callback_10027a00)

const void* const shape_methods_10099e68[19]{
    SHAPE_SLOT(shape_name_10032f80), SHAPE_SLOT(delete_shape_10032fd0), SHAPE_SLOT(finalize_shape_10019db0),
    SHAPE_SLOT(draw_shape_primary_1002b3a0), SHAPE_SLOT(draw_shape_secondary_1002b220),
    SHAPE_SLOT(draw_shape_mask_1002b250), SHAPE_SLOT(draw_visible_shape_1002b260),
    SHAPE_SLOT(draw_projected_shape_1002b280), SHAPE_SLOT(dxg_empty_exit_callback_10027a00),
    SHAPE_SLOT(draw_shape_lightmap_1002b300), SHAPE_SHARED_TAIL,
};

void __fastcall draw_shape_car_primary_1002b400(void*) {}
Byte __fastcall shape_car_mask_1002b410(void*) { return 0; }
void __fastcall draw_shape_car_lightmap_1002b420(void*, void*, Word) {}

const void* const shape_car_methods_10099ec0[19]{
    SHAPE_SLOT(shape_car_name_10033000), SHAPE_SLOT(delete_shape_10032fd0), SHAPE_SLOT(finalize_shape_10019db0),
    SHAPE_SLOT(draw_shape_car_primary_1002b400), SHAPE_SLOT(draw_shape_car_1002b3d0), SHAPE_SLOT(shape_car_mask_1002b410),
    SHAPE_SLOT(draw_visible_shape_1002b260), SHAPE_SLOT(draw_projected_shape_1002b280),
    SHAPE_SLOT(dxg_empty_exit_callback_10027a00), SHAPE_SLOT(draw_shape_car_lightmap_1002b420), SHAPE_SHARED_TAIL,
};
#undef SHAPE_SHARED_TAIL
#undef SHAPE_SLOT

Word shape_appearance_mode(const Byte* appearance) {
    const auto* const passes = read<const Byte*>(appearance + 0x5c);
    return config_word<Word>(*passes, 0x24);
}

template<bool Alternate>
CompiledShape* finish_shape(Byte* appearance, Byte* geometry, bool car, void* allocation_word) {
    auto* const shape = allocate_shape(car, allocation_word);
    if (!shape) return nullptr;
    const Word flags = read<Word>(geometry + 0x0c) | read<Word>(appearance + 0x0c) | shape->flags;
    if constexpr (Alternate) {
        shape->geometry = geometry;
        shape->appearance = appearance;
    } else {
        shape->appearance = appearance;
        shape->geometry = geometry;
    }
    // The seventh word copies the validity byte and all three padding bytes.
    std::memcpy(&shape->bounds, geometry + 0x10, sizeof shape->bounds);
    shape->flags = flags;
    return shape;
}

bool configure_shape_lane(Byte* geometry, Word projection) {
    auto* const vertices = read<Byte*>(geometry + 0x30);
    return read<Word>(vertices + 0x4c) != 0xffffffffu ||
           call_member<SignedWord>(vertices, 0x54, Word{6}, projection) == 1;
}

} // namespace

// 10028FC0. The packet starts with the binding, then the atlas rectangle and
// physical spans. Position and the three basis rows begin at +0x28 and +0x34.
void __cdecl upload_dxg_shape_lightmap_constants_10028fc0(Byte* packet) {
    if (!dxg_device_buffers_100b6ac4[2]) return;

    float projection[16], world[16], view[16], world_view[16], world_view_projection[16];
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, world);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 2, view);
    dxg_traversal_multiply_matrix_10062724(world_view, world, view);
    dxg_traversal_multiply_matrix_10062724(world_view_projection, world_view, projection);
    shape_effect<2>(0x4c, "matWorldView", world_view);
    shape_effect<2>(0x4c, "matWorldViewProject", world_view_projection);

    float point[3], basis[9];
    transform_dxg_shape_point_10053a70(dxg_scene_scope_100c58a4, nullptr, point, packet + 0x28);
    transform_dxg_shape_basis_10053ac0(dxg_scene_scope_100c58a4, nullptr, basis, packet + 0x34);
    const float orientation[16]{
        basis[0], basis[1], basis[2], 0.f,
        basis[3], basis[4], basis[5], 0.f,
        basis[6], basis[7], basis[8], 0.f,
        0.f,      0.f,      0.f,      0.f,
    };
    shape_effect<2>(0x4c, "matLightmapOrientationT", orientation);
    float position[4];
    for (unsigned i = 0; i != 3; ++i) position[i] = -point[i];
    position[3] = 1.f;
    shape_effect<2>(0x44, "lightmapPos", position);

    // Read the live atlas dimensions after SetVector, but normalize the entire
    // rectangle before any SetFloat. Both cache stores follow their setter.
    const auto* const renderer = renderer_bytes();
    const auto width = read<Word>(renderer + 0x9dab);
    const auto height = read<Word>(renderer + 0x9daf);
    const auto normalize = [](Word coordinate, Word extent) {
        float result;
        binding_store_float(&result, static_cast<long double>(coordinate) / extent);
        return result;
    };
    const float start_u = normalize(read<Word>(packet + 0x04), width);
    const float start_v = normalize(read<Word>(packet + 0x08), height);
    const float viewport_u = normalize(read<Word>(packet + 0x0c), width);
    const float viewport_v = normalize(read<Word>(packet + 0x10), height);
    const auto upload_viewport = [](const char* key, float value, volatile float& cache) {
        if (value != cache) {
            shape_effect<2>(0x3c, key, value);
            cache = value;
        }
    };
    upload_viewport("invViewportSizeU", viewport_u, dxg_inv_viewport_u_100aaabc);
    upload_viewport("invViewportSizeV", viewport_v, dxg_inv_viewport_v_100aaac0);

    // The viewport callbacks can change the spans. Read both before startU.
    const auto inverse_span = [](const Byte* address) {
        constexpr VisibilityWord zero{0};
        const auto& span = light_operand(address);
        if (compare_light_float(span, zero) & (x87_c0 | x87_c3))
            return __builtin_bit_cast(float, Word{0x358637bd});
        return 1.0f / __builtin_bit_cast(float, span.value);
    };
    const float inverse_u = inverse_span(packet + 0x14);
    const float inverse_v = inverse_span(packet + 0x18);
    shape_effect<2>(0x3c, "startU", start_u);
    shape_effect<2>(0x3c, "startV", start_v);
    shape_effect<2>(0x3c, "invTexSizeU", inverse_u);
    shape_effect<2>(0x3c, "invTexSizeV", inverse_v);
}

void* __cdecl build_dxg_descriptor_1002b4b0(void* source, Word first, Word second) {
    const auto* const descriptor = static_cast<const Byte*>(source);
    auto* const appearance = static_cast<Byte*>(acquire_dxg_resource_reader_10007060(
        read<void*>(descriptor + 0x0c), first, second));
    if (!appearance) return nullptr;
    auto* const geometry = static_cast<Byte*>(acquire_dxg_resource_reader_10007060(
        read<void*>(descriptor + 0x10), first, second));
    // The mode load precedes the geometry failure check in the primary route.
    const Word mode = shape_appearance_mode(appearance);
    if (geometry) {
        // SETZ replaces only AL. The second request still runs if the first fails.
        const bool first_lane = !read<Word>(appearance + 0x50) ||
                                configure_shape_lane(geometry, (mode & ~0xffu) | (mode == 0x80));
        if ((!read<Word>(appearance + 0x38) || configure_shape_lane(geometry, 0)) && first_lane) {
            const bool car = shape_appearance_mode(appearance) == 0x80;
            if (auto* shape = finish_shape<false>(appearance, geometry, car,
                                                car ? source : reinterpret_cast<void*>(second))) return shape;
        }
        release_node_100073d0(geometry);
    }
    release_node_100073d0(appearance);
    return nullptr;
}

void* __cdecl build_dxg_alternate_1002b610(void* source, Word context) {
    const auto* const descriptor = static_cast<const Byte*>(source);
    auto* const appearance = static_cast<Byte*>(acquire_dxg_alternate_reader_10007180(
        read<void*>(descriptor + 0x0c), context));
    if (appearance) {
        auto* const geometry = static_cast<Byte*>(acquire_dxg_alternate_reader_10007180(
            read<void*>(descriptor + 0x10), context));
        if (geometry) {
            const bool car = shape_appearance_mode(appearance) == 0x80;
            if (auto* shape = finish_shape<true>(appearance, geometry, car,
                                               car ? source : reinterpret_cast<void*>(context))) return shape;
            release_node_100073d0(geometry);
        }
    }
    release_node_100073d0(appearance);
    return nullptr;
}

} // namespace nr::graphics
