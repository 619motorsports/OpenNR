#include "../platform/msvc_alias.h"
#include "ogl_depth_atlas.h"
#include "ogl_first_context.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_renderer_factories.h"
#include "ogl_renderer_module.h"
#include "ogl_scene_lighting.h"
#include "ogl_smaa_postfx.h"
#include "ogl_white_resource.h"

#include <GL/gl.h>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

NR_ASSERT_X87_80();

namespace nr::graphics {
using FrameByte = std::uint8_t;
using FrameWord = std::uint32_t;

// These providers belong to the scene, material, and overlay draw paths.
void __fastcall update_ogl_instance_lighting_10051cf0(void*, void*, void*);
void __fastcall prepare_ogl_instance_shadows_10022050(void*, void*, void*);
void __fastcall draw_ogl_instance_pass8_100223e0(void*);
void __fastcall draw_ogl_instance_pass16_10022310(void*);
void __fastcall save_ogl_instance_lighting_10051fd0(void*);
void __fastcall apply_ogl_instance_lighting_10052060(void*, void*, void*);
void __fastcall restore_ogl_instance_lighting_10052190(void*);
void __fastcall queue_ogl_object_pass8_10049f30(void*);
void __fastcall queue_ogl_object_pass16_1004a0c0(void*);
void __fastcall queue_ogl_object_reverse_pass_1004a3b0(void*);
void __fastcall draw_ogl_track_details_10051000(void*);
void __fastcall draw_ogl_scene_track_marks_1000dc90(void*);
void __fastcall draw_ogl_scene_instance_shadows_10051190(void*, void*, float*, void*, void*, void*);
void __fastcall prepare_ogl_scene_overlay_1000b520(void*);
void __fastcall draw_ogl_scene_overlay_1000b710(void*, void*, void*);

void __attribute__((thiscall)) set_ogl_scene_shared_settings_100318b0(void*, const void*);
void __fastcall rebuild_ogl_scene_shared_samples_10031910(void*);
void __attribute__((thiscall)) update_ogl_scene_shared_intensity_10031bd0(void*, const float*);
void __fastcall measure_ogl_scene_shared_occlusion_10032f50(void*);
void __fastcall draw_ogl_scene_shared_overlay_10033930(void*);
void __fastcall draw_ogl_scene_shared_occlusion_10032c90(void*);
extern void (__cdecl* volatile ogl_material_ref_hook_1016d96c)();
void __cdecl reset_ogl_material_ref_pass_1004c7a0();

volatile FrameByte ogl_frame_settings_pending_1017a908;
volatile FrameByte ogl_frame_shared_occlusion_1017a909;
alignas(4) FrameByte ogl_frame_pending_settings_1017a860[0x21];
volatile FrameByte ogl_frame_draw_current_early_1017a921;
extern volatile std::int32_t ogl_frame_transient_count_101706c8;
extern void* volatile ogl_frame_transient_entries_101706d0[];

namespace {
using Byte = FrameByte;
using Word = FrameWord;
constexpr Word all_stages = 0xffffffffu;
constexpr unsigned light_mode = 0x2bf49;
constexpr unsigned instance_state = 0x474;
constexpr unsigned frustum_bounds_state = 0x186a;

Byte frame_settings_1017a83c[0x21];
volatile Word saved_mask_1017a884;

Byte* at(void* object, unsigned offset) { return static_cast<Byte*>(object) + offset; }

template<class T> volatile T& cell(void* object, unsigned offset) {
    return ogl_frame_field<T>(object, offset);
}

template<class Result = void, class... Args>
Result dispatch(void* receiver, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    return cell<Method>(cell<void*>(receiver, 0), slot)(receiver, args...);
}

void* renderer() { return cell<void*>(&ogl_renderer_interface_10079e64, 0); }
void* view() { return cell<void*>(ogl_material_draw_view_1017a90c, 0); }
void* manager() { return cell<void*>(&ogl_frustum_plane_manager_1017a914, 0); }
void* current_instance(void* scene) { return cell<void*>(scene, 0x14); }
bool directional(void* scene) { return cell<Byte>(scene, light_mode) != 0; }
bool configuration(unsigned offset) { return cell<Byte>(ogl_configuration_10079ed0, offset) != 0; }
void frustum_state(Byte value) { cell<Byte>(manager(), frustum_bounds_state) = value; }

void set_stage(Word stage) { cell<Word>(ogl_material_draw_view_10071aa0, 0) = stage; }
void clear_material_binding() { cell<Word>(ogl_configuration_masks_1016d960, 8) = 0; }
void reset_material_stage() { set_stage(all_stages); clear_material_binding(); }
void draw_active(Word enabled) { cell<Word>(ogl_depth_atlas_view_1017a91c, 0) = enabled; }
void draw_mode(Byte mode) { cell<Byte>(ogl_depth_atlas_view_1017a920, 0) = mode; }
void finish_draw() { draw_active(0); draw_mode(0); }

void publish_light_colors(const float* ambient, const float* diffuse) {
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, diffuse);
}

void publish_light_colors() {
    publish_light_colors(reinterpret_cast<const float*>(ogl_stored_ambient_1017a82c),
                         reinterpret_cast<const float*>(ogl_stored_diffuse_1017a804));
}

std::uint16_t compare_x87(long double value, float limit) {
    const long double rhs = static_cast<long double>(limit);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

bool greater_x87(long double value, float limit) {
    return (compare_x87(value, limit) & 0x4100u) == 0;
}

void update_directional_light(void* scene, float* light) {
    update_ogl_directional_light_10051a70(scene, nullptr, light, ogl_stored_diffuse_1017a804,
                                         ogl_stored_ambient_1017a82c);
}

void prepare_light_colors(void* scene, float* light) {
    const auto enabled = cell<Byte>(scene, light_mode);
    draw_mode(0);
    cell<Byte>(ogl_lighting_inputs_10072430, 0x10) = enabled;
    cell<Byte>(ogl_lighting_inputs_10072430, 0x11) = enabled;
    if (!enabled) {
        for (unsigned i = 0; i != 16; i += 4) cell<float>(ogl_stored_ambient_1017a82c, i) = 1.0f;
        for (unsigned i = 0; i != 16; i += 4) cell<float>(ogl_stored_diffuse_1017a804, i) = 1.0f;
        return;
    }
    update_directional_light(scene, light);
    const auto sum = [](unsigned i) {
        return static_cast<long double>(cell<float>(ogl_stored_ambient_1017a82c, i)) +
               cell<float>(ogl_stored_diffuse_1017a804, i);
    };
    const auto red = sum(0);
    cell<float>(ogl_lighting_inputs_10072430, 4) = static_cast<float>(red);
    cell<float>(ogl_lighting_inputs_10072430, 8) = static_cast<float>(sum(4));
    cell<float>(ogl_lighting_inputs_10072430, 12) = static_cast<float>(sum(8));
    if (greater_x87(red, 1.0f)) cell<float>(ogl_lighting_inputs_10072430, 4) = 1.0f;
    for (unsigned i = 8; i <= 12; i += 4) {
        if (greater_x87(cell<float>(ogl_lighting_inputs_10072430, i), 1.0f))
            cell<float>(ogl_lighting_inputs_10072430, i) = 1.0f;
    }
}

void refresh_shared_settings(void* scene) {
    if (ogl_frame_settings_pending_1017a908) {
        for (unsigned offset = 0; offset != 0x20; offset += 4)
            cell<Word>(frame_settings_1017a83c, offset) = cell<Word>(ogl_frame_pending_settings_1017a860, offset);
        ogl_frame_settings_pending_1017a908 = 0;
        cell<Byte>(frame_settings_1017a83c, 0x20) = cell<Byte>(ogl_frame_pending_settings_1017a860, 0x20);
        set_ogl_scene_shared_settings_100318b0(ogl_scene_shared_object_1017a788, frame_settings_1017a83c);
        rebuild_ogl_scene_shared_samples_10031910(ogl_scene_shared_object_1017a788);
    }
    set_ogl_pool_parameter_10021e40(cell<float>(scene, 0x2bee9));
}

void* begin_tree(void* tree) {
    auto* root = cell<void*>(tree, 12);
    if (root) return leftmost_ogl_node_10011cc0(root);
    void* end;
    end_ogl_texture_cache_10006140(tree, nullptr, &end);
    return end;
}

void* first_node(void* root, void* end) { return root ? leftmost_ogl_node_10011cc0(root) : end; }

void* previous_node(void* node) {
    if (auto* child = cell<void*>(node, 8)) return rightmost_ogl_atlas_node_10055270(child);
    auto* parent = cell<void*>(node, 4);
    while (node == cell<void*>(parent, 8)) {
        node = parent;
        parent = cell<void*>(parent, 4);
    }
    return parent;
}

void* payload(void* node) { return cell<void*>(node, 16); }

template<class Function>
void forward_nodes(void* node, void* end, Function visit) {
    while (node != end) {
        auto* next = next_ogl_named_node_1002ddc0(node);
        visit(payload(node));
        node = next;
    }
}

void collect_visible_instances(void* scene, void* tree) {
    forward_nodes(first_node(cell<void*>(scene, 0x2bf0d), at(scene, 0x2bf05)), at(scene, 0x2bf05),
        [&](void* instance) {
            auto* state = cell<void*>(instance, instance_state);
            push_ogl_frustum_frame_1004c020(manager(), nullptr, at(state, 0x44), at(state, 0x60));
            state = cell<void*>(instance, instance_state);
            if (test_ogl_atlas_bounds_1004b670(manager(), nullptr, at(cell<void*>(state, 0x40), 0x10))) {
                auto* position = at(cell<void*>(instance, instance_state), 0x44);
                const auto* origin = dispatch<const float*>(view(), 0x18);
                const auto x = static_cast<long double>(cell<float>(position, 0)) - origin[0];
                auto* const camera = view();
                const float delta[]{static_cast<float>(x),
                    static_cast<float>(static_cast<long double>(cell<float>(position, 4)) - origin[1]),
                    static_cast<float>(static_cast<long double>(cell<float>(position, 8)) - origin[2])};
                const auto* matrix = dispatch<const float*>(camera, 0x10);
                transform_ogl_transposed_vector_100581a0(at(instance, 0x44), matrix, delta);
                insert_ogl_frame_instance(tree, instance);
            }
            pop_ogl_frustum_frame_1004c070(manager());
        });
    if (auto* instance = current_instance(scene)) remove_ogl_frame_current_instance(tree, instance);
}

template<class Branch, class Leaf>
void visit_visible_children(void* node, Branch branch, Leaf leaf) {
    Byte saved = 0;
    for (unsigned child = 0; child != 2; ++child) {
        if (track_ogl_atlas_bounds_1004b7c0(manager(), nullptr, at(node, 4 + 0x1c * child), &saved)) {
            const auto is_leaf = cell<Byte>(node, 0x3c + child);
            auto* target = cell<void*>(node, 0x40 + 4 * child);
            if (!is_leaf) branch(target);
            else if (target) leaf(target);
        }
        frustum_state(saved);
    }
}

// 1004A990 and 1004AAD0 use the same strip state.
void begin_strip_pass() {
    dispatch(renderer(), 0x180);
    glDisableClientState(GL_NORMAL_ARRAY);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    if (cell<Byte>(ogl_capabilities_10075d60, 0x10)) glEnableClientState(GL_COLOR_ARRAY);
    disable_ogl_lighting_1004c7d0();
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_BLEND);
    glEnable(GL_ALPHA_TEST);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
}

// 1004AA40 and 1004AB80 use the same packed strip layout.
void draw_strip(void* strip) {
    const auto index = cell<Word>(cell<void*>(strip, 0x34), 0x8c);
    glBindTexture(GL_TEXTURE_2D, ogl_texture_names_1016d9d0[index]);
    glVertexPointer(3, GL_FLOAT, 12, cell<void*>(strip, 0x24));
    glTexCoordPointer(2, GL_FLOAT, 8, cell<void*>(strip, 0x2c));
    if (cell<Byte>(ogl_capabilities_10075d60, 0x10))
        glColorPointer(4, GL_UNSIGNED_BYTE, 4, cell<void*>(strip, 0x28));
    else
        glColor4ub(0, 0, 0, 100);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, cell<GLsizei>(strip, 0x20));
}

// 10057690 and 10057750 only forward their extra word to themselves.
void draw_strip_branches(void* branch) {
    visit_visible_children(branch, draw_strip_branches, draw_strip);
}

void draw_strip_tree(void* scene, unsigned setting, unsigned root_offset) {
    if (!configuration(setting) || !cell<void*>(scene, root_offset)) return;
    begin_strip_pass();
    draw_strip_branches(cell<void*>(scene, root_offset));
    glDisableClientState(GL_COLOR_ARRAY);
}

void collect_regions(void* scene, void* tree) {
    if (auto* root = cell<void*>(scene, 0x2bfb2)) {
        visit_visible_children(root,
            [&](void* node) { submit_ogl_scene_region_branches_100574f0(node, nullptr, tree); },
            [&](void* node) { sort_ogl_scene_region_10051870(tree, nullptr, node); });
    } else {
        auto* const end = at(scene, 0x2bf66);
        for (auto* node = cell<void*>(scene, 0x2bf6a); node != end;) {
            auto* const next = cell<void*>(node, 4);
            insert_ogl_frame_region_list_entry(tree, node);
            node = next;
        }
    }
}

void collect_objects(void* scene, void* tree) {
    if (auto* root = cell<void*>(scene, 0x2bfa6)) {
        visit_visible_children(root,
            [&](void* node) { submit_ogl_scene_object_branches_100575c0(node, nullptr, tree); },
            [&](void* node) { sort_ogl_scene_object_10051660(tree, nullptr, node); });
    }
}

const float* fog_color() { return reinterpret_cast<const float*>(ogl_lighting_inputs_10072430 + 0x2c); }

// 10052440 uses a binary64 limit. The secondary frame uses the binary32 limit.
bool initialize_frame_gl(void* scene) {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glShadeModel(GL_SMOOTH);
    glPolygonMode(GL_FRONT, GL_FILL);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_TEXTURE_GEN_S);
    glDisable(GL_TEXTURE_GEN_T);
    if (directional(scene)) glEnable(GL_LIGHTING);
    if (!dispatch<Byte>(renderer(), 0x218)) return false;
    const double limit = 0.0001;
    const auto density = static_cast<long double>(cell<float>(ogl_depth_atlas_view_1017a918, 0));
    if (!(density > static_cast<long double>(limit))) return false;
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_EXP);
    glFogf(GL_FOG_DENSITY, cell<float>(ogl_depth_atlas_view_1017a918, 0));
    glFogfv(GL_FOG_COLOR, fog_color());
    glHint(GL_FOG_HINT, GL_DONT_CARE);
    return true;
}

void clear_depth() {
    glClearDepth(1.0);
    glDepthMask(GL_TRUE);
    glClear(GL_DEPTH_BUFFER_BIT);
}

bool atlas_available() {
    return cell<Byte>(ogl_capabilities_10075d60, 0x83) && cell<void*>(renderer(), 0x6c9) && configuration(0x29);
}

bool current_has_atlas(void* scene) {
    auto* instance = current_instance(scene);
    return instance && cell<Byte>(instance, 0x4d2) && cell<Byte>(renderer(), 0x6d1);
}

bool current_atlas_available(void* instance) {
    if (!cell<Byte>(instance, 0x4d2) || !cell<Byte>(ogl_capabilities_10075d60, 0x83))
        return false;
    auto* const context = renderer();
    return cell<Byte>(context, 0x6d1) && cell<void*>(context, 0x6c9) && configuration(0x29);
}

void allocate_atlas(void* scene, void* instances, float* light) {
    if (!atlas_available()) return;
    auto* const main_view = view();
    if (!dispatch<Byte>(cell<void*>(renderer(), 0x6c1), 4)) return;
    ogl_smaa::set_primary_scene_active(false);
    auto* const target = renderer();
    const auto height = cell<GLsizei>(target, 0x6de);
    const auto width = cell<GLsizei>(target, 0x6da);
    glViewport(0, 0, width, height);
    cell<Byte>(scene, 0x2c07f) = 1;
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Word row = 0;
    Word column = 0;
    if (current_has_atlas(scene))
        allocate_ogl_current_atlas_tile_1004d220(scene, nullptr, cell<Byte>(scene, light_mode), light, &row, &column);
    allocate_ogl_tree_atlas_tiles_1004ce40(scene, nullptr, instances, cell<Byte>(scene, light_mode), light, &row, &column);
    dispatch<Byte>(cell<void*>(renderer(), 0x6c1), 8);
    cell<void*>(ogl_material_draw_view_1017a90c, 0) = main_view;
    ogl_smaa::set_primary_scene_active(true);
    dispatch(main_view, 0xc);
    dispatch(view(), 0x38);
    cell<Byte>(scene, 0x2c07f) = 0;
}

void set_view_depth(Word near_word, Word far_word) { dispatch(view(), 0x44, near_word, far_word); }

void draw_environment(void* scene, bool restore_fog) {
    if (!cell<void*>(scene, 0x28) && !cell<void*>(scene, 0x2c)) return;
    cell<Byte>(ogl_lighting_inputs_10072430, 0) = 0;
    if (auto* instance = cell<void*>(scene, 0x2c)) {
        void* location = nullptr;
        if (dispatch<Word>(instance, 0x1c, Word{0}, &location) == 1) {
            const auto* position = dispatch<const Word*>(view(), 0x18);
            dispatch(location, 0, position[0], position[1], position[2]);
        }
    }
    set_view_depth(0x41700000, 0x46ea6000);
    frustum_state(1);
    reset_material_stage();
    ogl_material_ref_hook_1016d96c = reset_ogl_material_ref_pass_1004c7a0;
    publish_light_colors();
    draw_mode(0);
    draw_active(1);
    const float off[]{0, 0, 0, 0};
    if (directional(scene)) {
        const float white[]{1, 1, 1, 1};
        publish_light_colors(white, off);
    }
    glDisable(GL_FOG);
    if (auto* instance = cell<void*>(scene, 0x2c)) draw_ogl_instance_pass8_100223e0(instance);
    if (directional(scene)) {
        const float ambient[]{cell<float>(ogl_lighting_inputs_10072430, 4),
            cell<float>(ogl_lighting_inputs_10072430, 8), cell<float>(ogl_lighting_inputs_10072430, 12), 1};
        publish_light_colors(ambient, off);
    }
    cell<Byte>(ogl_lighting_inputs_10072430, 0) = 1;
    if (auto* instance = cell<void*>(scene, 0x28)) {
        draw_ogl_instance_pass8_100223e0(instance);
        draw_ogl_instance_pass16_10022310(cell<void*>(scene, 0x28));
    }
    ogl_material_ref_hook_1016d96c = nullptr;
    if (directional(scene)) {
        apply_ogl_stored_lighting_1004c900();
        reset_material_stage();
    }
    finish_draw();
    frustum_state(0);
    dispatch(view(), 0x48);
    if (directional(scene)) publish_light_colors();
    if (restore_fog) glEnable(GL_FOG);
}

bool instance_pass(void* instance, Word mask) {
    return (cell<Word>(cell<void*>(instance, instance_state), 0xc) & mask) != 0;
}

void draw_instance_specials(void* scene, float* light) {
    forward_nodes(first_node(cell<void*>(scene, 0x2bf21), at(scene, 0x2bf19)), at(scene, 0x2bf19),
        [](void* instance) {
            if (instance_pass(instance, 0x20)) {
                dispatch(cell<void*>(instance, 0x470), 8, instance);
                dispatch(cell<void*>(instance, instance_state), 0x24);
            }
        });
    auto* const end = at(scene, 0x2bf76);
    for (auto* node = cell<void*>(scene, 0x2bf7a); node != end;) {
        auto* const next = cell<void*>(node, 4);
        auto* const instance = cell<void*>(node, 8);
        update_ogl_instance_scalars_1001e330(instance, nullptr, cell<const double*>(instance, 0x44));
        dispatch(cell<void*>(instance, 0x30), 0x24);
        reset_ogl_instance_scalars_1001e3c0(instance);
        node = next;
    }
    if (directional(scene)) update_directional_light(scene, light);
}

void begin_current_draw(void* scene) {
    reset_material_stage();
    save_ogl_instance_lighting_10051fd0(scene);
    apply_ogl_instance_lighting_10052060(scene, nullptr, current_instance(scene));
    publish_light_colors();
    draw_mode(0);
    draw_active(1);
}

void finish_instance_lighting(void* scene) {
    if (directional(scene)) {
        apply_ogl_stored_lighting_1004c900();
        reset_material_stage();
    }
}

void draw_current_early(void* scene, bool primary, bool restore_fog, float* light) {
    if (!ogl_frame_draw_current_early_1017a921 || !primary) return;
    draw_instance_specials(scene, light);
    if (!ogl_frame_draw_current_early_1017a921 || !current_instance(scene)) return;
    set_view_depth(0x3e4ccccd, 0x47ea6000);
    glDisable(GL_FOG);
    begin_current_draw(scene);
    draw_ogl_instance_pass8_100223e0(current_instance(scene));
    finish_instance_lighting(scene);
    finish_draw();
    restore_ogl_instance_lighting_10052190(scene);
    if (restore_fog) glEnable(GL_FOG);
    dispatch(view(), 0x48);
}

void select_client_texture(Word index) {
    if (cell<std::int32_t>(ogl_capabilities_10075d60, 0x19) <= 1) return;
    if (auto select = cell<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f))
        select(cell<Word>(ogl_capabilities_10075d60, 0x27) + index);
}

void disable_client_arrays() {
    select_client_texture(1);
    glDisableClientState(GL_COLOR_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
    select_client_texture(0);
    glDisableClientState(GL_COLOR_ARRAY);
}

// 10051600 leaves the near-plane adjustment extended until the argument store.
void adjust_near_plane() {
    const auto* planes = dispatch<const volatile float*>(view(), 0x34);
    const auto delta = static_cast<long double>(0.3f) * planes[0];
    auto* const camera = view();
    const auto far_word = reinterpret_cast<const volatile Word*>(planes)[1];
    const auto near_plane = static_cast<float>((greater_x87(delta, 1.0f) ? 1.0L : delta) + planes[0]);
    dispatch(camera, 0x44, near_plane, far_word);
}

void draw_primary_stage_extras(void* scene, void* instances, float* light, Byte object_draw_mode) {
    adjust_near_plane();
    draw_ogl_track_details_10051000(scene);
    draw_strip_tree(scene, 0x22, 0x2bfaa);
    draw_strip_tree(scene, 0x23, 0x2bfae);
    draw_ogl_scene_track_marks_1000dc90(at(scene, 0x30cd));
    if (configuration(0x20)) {
        draw_ogl_scene_instance_shadows_10051190(scene, nullptr, light, ogl_stored_ambient_1017a82c,
                                                 ogl_stored_diffuse_1017a804, instances);
    }
    dispatch(view(), 0x48);
    publish_light_colors();
    draw_mode(object_draw_mode);
    draw_active(1);
}

void draw_object_stages(void* scene, void* objects, void* regions, void* instances, float* light,
                        Word count, bool extended, Byte object_draw_mode) {
    publish_light_colors();
    draw_mode(object_draw_mode);
    draw_active(1);
    for (Word stage = 0; stage < count; ++stage) {
        clear_material_binding();
        set_stage(stage);
        auto* const end = at(objects, 4);
        auto* const first = first_node(cell<void*>(objects, 12), end);
        set_ogl_atlas_projection_10049ee0(1);
        reset_ogl_material_arrays_1004a3f0();
        forward_nodes(first, end, queue_ogl_object_pass8_10049f30);
        flush_ogl_material_queue_10046180(stage);
        disable_client_arrays();
        set_ogl_atlas_projection_10049ee0(0);
        if (stage == 0 && extended) draw_primary_stage_extras(scene, instances, light, object_draw_mode);
    }
    finish_instance_lighting(scene);
    finish_draw();
    if (extended) {
        draw_ogl_atlas_ordered_tree_1004c990(regions, 1);
        draw_ogl_atlas_far_list_1004cad0(scene, nullptr, 1);
    }
    reset_ogl_material_arrays_1004a3f0();
    reset_material_stage();
    publish_light_colors();
    draw_mode(object_draw_mode);
    draw_active(1);
    for (Word stage = 0; stage < count; ++stage) {
        set_stage(stage);
        clear_material_binding();
        forward_nodes(begin_tree(objects), at(objects, 4), queue_ogl_object_pass16_1004a0c0);
        flush_ogl_material_queue_10046180(stage);
    }
    disable_client_arrays();
    if (directional(scene)) apply_ogl_stored_lighting_1004c900();
    finish_draw();
    clear_material_binding();
    set_stage(all_stages);
}

void draw_objects_reverse(void* scene, void* objects, Byte object_draw_mode) {
    reset_ogl_material_arrays_1004a3f0();
    publish_light_colors();
    set_stage(0);
    clear_material_binding();
    auto* const root = cell<void*>(objects, 12);
    auto* const end = at(objects, 4);
    draw_active(1);
    draw_mode(object_draw_mode);
    auto* const first = first_node(root, end);
    if (first != end) {
        auto* node = rightmost_ogl_atlas_node_10055270(root);
        while (node != first) {
            auto* const previous = previous_node(node);
            queue_ogl_object_reverse_pass_1004a3b0(payload(node));
            node = previous;
        }
        queue_ogl_object_reverse_pass_1004a3b0(payload(node));
        flush_ogl_material_queue_10046180(0);
    }
    disable_client_arrays();
    finish_instance_lighting(scene);
    finish_draw();
}

void activate_instance_mask() {
    const auto mask = cell<Word>(ogl_configuration_masks_1016d960, 4);
    saved_mask_1017a884 = cell<Word>(ogl_configuration_masks_1016d960, 0);
    cell<Word>(ogl_configuration_masks_1016d960, 0) = mask;
}

void finish_instance_tree(void* scene) {
    finish_instance_lighting(scene);
    finish_draw();
    cell<Word>(ogl_configuration_masks_1016d960, 0) = saved_mask_1017a884;
    glFogfv(GL_FOG_COLOR, fog_color());
}

void draw_instances_forward(void* scene, void* instances) {
    activate_instance_mask();
    publish_light_colors();
    draw_active(1);
    draw_mode(0);
    auto* const end = at(instances, 4);
    auto* const first = first_node(cell<void*>(instances, 12), end);
    save_ogl_instance_lighting_10051fd0(scene);
    forward_nodes(first, end, [&](void* instance) {
        apply_ogl_instance_lighting_10052060(scene, nullptr, instance);
        draw_ogl_instance_pass8_100223e0(instance);
        dispatch(renderer(), 0x158, Word{0});
    });
    restore_ogl_instance_lighting_10052190(scene);
    finish_instance_tree(scene);
}

void draw_instances_reverse(void* scene, void* instances) {
    publish_light_colors();
    draw_mode(0);
    auto* const root = cell<void*>(instances, 12);
    draw_active(1);
    activate_instance_mask();
    reset_material_stage();
    auto* const end = at(instances, 4);
    auto* const first = first_node(root, end);
    if (first != end) {
        auto* node = rightmost_ogl_atlas_node_10055270(root);
        save_ogl_instance_lighting_10051fd0(scene);
        for (;;) {
            auto* instance = payload(node);
            apply_ogl_instance_lighting_10052060(scene, nullptr, instance);
            draw_ogl_instance_pass16_10022310(instance);
            dispatch(renderer(), 0x158, Word{0});
            if (node == first) break;
            node = previous_node(node);
        }
        restore_ogl_instance_lighting_10052190(scene);
    }
    finish_instance_tree(scene);
}

void draw_current_reverse_early(void* scene, bool primary) {
    if (!ogl_frame_draw_current_early_1017a921) return;
    if (primary) {
        if (auto* current = current_instance(scene)) {
            const auto child_pass = [&] {
                auto* const child = cell<void*>(current, 0x10);
                return child && instance_pass(child, 0x10);
            };
            if (instance_pass(current, 0x10) || child_pass()) {
                set_view_depth(0x3e4ccccd, 0x47ea6000);
                begin_current_draw(scene);
                draw_ogl_instance_pass16_10022310(current_instance(scene));
                finish_instance_lighting(scene);
                finish_draw();
                restore_ogl_instance_lighting_10052190(scene);
                dispatch(view(), 0x48);
            }
        }
        if (ogl_frame_draw_current_early_1017a921) {
            auto* const current = current_instance(scene);
            if (current && current_atlas_available(current))
                capture_ogl_atlas_current_1004d150(scene, nullptr, cell<Byte>(scene, light_mode));
        }
    }
}

void draw_screen_overlay(void* scene, bool restore_fog) {
    glDisable(GL_CULL_FACE);
    auto* const overlay = at(scene, 0x38);
    prepare_ogl_scene_overlay_1000b520(overlay);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_FOG);
    draw_ogl_scene_overlay_1000b710(overlay, nullptr, scene);
    if (restore_fog) glEnable(GL_FOG);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glEnable(GL_CULL_FACE);
}

void draw_current_late(void* scene, bool primary, bool restore_fog, float* light) {
    if (ogl_frame_draw_current_early_1017a921 || !current_instance(scene)) return;
    if (primary) {
        clear_depth();
        draw_instance_specials(scene, light);
        set_view_depth(0x3e19999a, 0x40a00000);
    } else {
        set_view_depth(0x3e99999a, 0x47c35000);
    }
    glDisable(GL_FOG);
    begin_current_draw(scene);
    draw_ogl_instance_pass8_100223e0(current_instance(scene));
    reset_material_stage();
    draw_ogl_instance_pass16_10022310(current_instance(scene));
    restore_ogl_instance_lighting_10052190(scene);
    if (primary && current_atlas_available(current_instance(scene)))
        capture_ogl_atlas_current_1004d150(scene, nullptr, cell<Byte>(scene, light_mode));
    finish_instance_lighting(scene);
    finish_draw();
    if (restore_fog) glEnable(GL_FOG);
    if (primary) dispatch(view(), 0x48);
}

void draw_shared_overlay(void* scene) {
    const auto* basis = dispatch<const Word*>(view(), 0x10);
    const Word direction[]{basis[0], basis[3], basis[6]};
    if (directional(scene)) glDisable(GL_LIGHT0);
    update_ogl_scene_shared_intensity_10031bd0(ogl_scene_shared_object_1017a788, reinterpret_cast<const float*>(direction));
    measure_ogl_scene_shared_occlusion_10032f50(ogl_scene_shared_object_1017a788);
    draw_ogl_scene_shared_overlay_10033930(ogl_scene_shared_object_1017a788);
    if (ogl_frame_shared_occlusion_1017a909) draw_ogl_scene_shared_occlusion_10032c90(ogl_scene_shared_object_1017a788);
    if (directional(scene)) glEnable(GL_LIGHT0);
}

void release_unused_transients() {
    auto count = ogl_frame_transient_count_101706c8;
    for (std::int32_t index = 0; index < count;) {
        auto* entry = ogl_frame_transient_entries_101706d0[index];
        const auto used = cell<Byte>(entry, 0xa);
        cell<Byte>(entry, 0xb) = 0;
        if (used) {
            cell<Byte>(entry, 0xa) = 0;
            ++index;
        } else {
            auto* const allocation = cell<void*>(entry, 0);
            cell<Word>(entry, 4) = 0;
            if (allocation) {
                ogl_mem_free_10057d08(allocation);
                count = ogl_frame_transient_count_101706c8;
            }
            ogl_frame_transient_entries_101706d0[index] = ogl_frame_transient_entries_101706d0[--count];
            cell<void*>(entry, 0) = nullptr;
            ogl_frame_transient_count_101706c8 = count;
        }
    }
}
} // namespace

// 10054A50 publishes the pending byte last.
void __fastcall stage_ogl_scene_settings_10054a50(void*, void*, FrameWord a, FrameWord b,
    FrameWord f, FrameWord c, FrameWord d, FrameWord e, FrameWord enabled, FrameWord g, FrameWord h) {
    auto* const pending = ogl_frame_pending_settings_1017a860;
    cell<FrameWord>(pending, 0x00) = a;
    cell<FrameWord>(pending, 0x04) = b;
    cell<FrameWord>(pending, 0x14) = f;
    cell<FrameWord>(pending, 0x08) = c;
    cell<FrameWord>(pending, 0x0c) = d;
    cell<FrameWord>(pending, 0x10) = e;
    cell<FrameByte>(pending, 0x20) = static_cast<FrameByte>(enabled);
    cell<FrameWord>(pending, 0x18) = g;
    cell<FrameWord>(pending, 0x1c) = h;
    ogl_frame_settings_pending_1017a908 = 1;
}

void __fastcall set_ogl_scene_shared_occlusion_10054b00(void*, void*, FrameWord enabled) {
    ogl_frame_shared_occlusion_1017a909 = static_cast<FrameByte>(enabled);
}

// 1000DC90 and 1000DF10: fade each visible tire mark before drawing its strip.
void __fastcall draw_ogl_scene_track_marks_1000dc90(void* marks) {
    if (!cell<void*>(marks, 0x1d000)) return;
    dispatch(renderer(), 0x180);
    glDisable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 12, at(marks, 0x4000));
    if (cell<Byte>(ogl_capabilities_10075d60, 0x10)) {
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 4, at(marks, 0x19000));
    } else {
        glColor4ub(0, 0, 0, 200);
    }
    glDisableClientState(GL_NORMAL_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glTexCoordPointer(2, GL_FLOAT, 8, at(marks, 0x10000));
    glEnable(GL_BLEND);
    glEnable(GL_ALPHA_TEST);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    const auto texture_index = cell<Word>(cell<void*>(marks, 0x1d000), 0x8c);
    glBindTexture(GL_TEXTURE_2D, ogl_texture_names_1016d9d0[texture_index]);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    const auto* position = dispatch<const volatile float*>(view(), 0x18);
    void* const end = at(marks, 0x28e04);
    auto* node = cell<void*>(end, 0);
    const float view_scale = cell<float>(view(), 8);
    for (; node != end; node = cell<void*>(node, 0)) {
        if (!test_ogl_atlas_bounds_1004b670(manager(), nullptr, at(node, 8))) continue;
        const auto min_x = cell<float>(node, 8);
        const bool before_x = greater_x87(min_x, position[0]);
        const auto min_y = cell<float>(node, 0xc);
        const auto max_x = cell<float>(node, 0x14);
        const auto max_y = cell<float>(node, 0x18);
        const volatile float dx = before_x ? static_cast<float>(static_cast<long double>(min_x) - position[0])
            : greater_x87(position[0], max_x) ? static_cast<float>(static_cast<long double>(position[0]) - max_x) : 0.0f;
        long double dy = 0;
        if (greater_x87(min_y, position[1])) dy = static_cast<long double>(min_y) - position[1];
        else if (greater_x87(position[1], max_y)) dy = static_cast<long double>(position[1]) - max_y;
        const auto distance = (greater_x87(dy, dx) ? dy : dx) * view_scale;
        constexpr float fade_limit = 82.0f; // 10065860
        if ((compare_x87(distance, fade_limit) & 0x4500u) != 0x0100u) continue;

        constexpr float inverse_limit = __builtin_bit_cast(float, 0x3c47ce0cu); // 1006585C
        const long double fade = ((fade_limit - distance) * inverse_limit) * 65536.0f;
        const auto low = static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::int64_t>(fade)));
        const auto alpha = static_cast<Word>(low > 0x10000 ? 0x10000 : low);
        cell<Word>(node, 0x28) = alpha;
        const auto start = cell<Word>(node, 0x2c);
        const auto finish = cell<Word>(node, 0x30);
        for (Word index = start; index < finish; ++index) {
            const auto vertex = cell<Word>(node, 0x34 + index * 4u);
            const auto opacity = cell<Byte>(marks, 0x18000 + vertex) * alpha;
            cell<Byte>(marks, 0x19003 + vertex * 4u) = static_cast<Byte>(opacity >> 16);
        }
        const auto first = cell<Word>(node, 0x2c);
        glDrawElements(GL_TRIANGLE_STRIP, static_cast<GLsizei>(finish - first), GL_UNSIGNED_INT,
                       at(node, 0x34 + 4u * first));
    }
    if (cell<Byte>(ogl_capabilities_10075d60, 0x10)) glDisableClientState(GL_COLOR_ARRAY);
}

// rend_ogl.dll 1004D440: both native branches return with RET 8.
void __fastcall render_ogl_scene_frame_1004d440(void* scene, void*, std::uint32_t pass_mode, std::uint32_t flags) {
    const auto mode = static_cast<Byte>(pass_mode);
    const bool primary = mode == 0;
    const bool extended = static_cast<Byte>(flags) != 0;
    cell<float>(ogl_lighting_inputs_10072430, 4) = 1.0f;
    cell<float>(ogl_lighting_inputs_10072430, 8) = 1.0f;
    cell<float>(ogl_lighting_inputs_10072430, 12) = 1.0f;
    const float model_ambient[]{0, 0, 0, 1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, model_ambient);
    dispatch(renderer(), 0x158, Word{0});
    const auto previous_mode = dispatch<Byte>(renderer(), 0x188);
    cell<Byte>(renderer(), 0x6c0) = mode;
    if (primary) {
        update_ogl_wind_lights_10054f40(scene, nullptr);
        update_ogl_attached_lights_10054d50(scene, nullptr);
        const auto a = cell<Word>(scene, 0x2c05a);
        const auto b = cell<Word>(scene, 0x2c05e);
        cell<Word>(scene, 0x2c062) = a;
        cell<Word>(scene, 0x2c066) = b;
    }
    const bool extra_stage = cell<Word>(ogl_capabilities_10075d60, 0x7f) && cell<Byte>(ogl_lighting_inputs_10072430, 0x3d);
    const auto renderer_mode = cell<Byte>(renderer(), 0x48);
    const auto scene_mode = cell<Byte>(scene, light_mode);
    const Word stages = 1u + static_cast<Word>(configuration(0x29)) + static_cast<Word>(extra_stage);
    const auto object_draw_mode = static_cast<Byte>((renderer_mode & scene_mode) == 0);
    if (primary) ogl_smaa::set_primary_scene_active(true);
    dispatch(view(), 0xc);
    dispatch(view(), 0x38);
    float light[4];
    prepare_light_colors(scene, light);

    auto* const instances = at(scene, primary ? 0x2bfb6 : 0x2bfca);
    auto* const objects = at(scene, primary ? 0x2bfde : 0x2bff2);
    auto* const regions = at(scene, primary ? 0x2c006 : 0x2c01a);
    bool restore_fog = false;
    if (primary) refresh_shared_settings(scene);
    else if (dispatch<Byte>(renderer(), 0x218))
        restore_fog = greater_x87(cell<float>(ogl_depth_atlas_view_1017a918, 0), 0.0001f);

    collect_visible_instances(scene, instances);
    if (extended) collect_regions(scene, regions);
    collect_objects(scene, objects);
    if (!directional(scene)) {
        forward_nodes(begin_tree(instances), at(instances, 4),
                      [&](void* instance) { update_ogl_instance_lighting_10051cf0(scene, nullptr, instance); });
        if (auto* instance = current_instance(scene)) update_ogl_instance_lighting_10051cf0(scene, nullptr, instance);
    }
    if (primary) {
        restore_fog = initialize_frame_gl(scene);
        allocate_atlas(scene, instances, light);
        clear_depth();
    }
    if (extended && configuration(0x20)) {
        forward_nodes(begin_tree(instances), at(instances, 4), [&](void* instance) {
            prepare_ogl_instance_shadows_10022050(instance, nullptr, cell<void*>(scene, 0x10));
        });
    }
    if (directional(scene)) glEnable(GL_LIGHT0);
    else glDisable(GL_LIGHT0);
    draw_environment(scene, restore_fog);
    draw_current_early(scene, primary, restore_fog, light);
    draw_object_stages(scene, objects, regions, instances, light, stages, extended, object_draw_mode);
    draw_instances_forward(scene, instances);

    const auto overlay_first = dispatch<Byte>(view(), 0x60);
    if (extended) {
        draw_ogl_atlas_ordered_tree_1004c990(regions, 0);
        draw_ogl_atlas_far_list_1004cad0(scene, nullptr, 0);
        if (!overlay_first) draw_objects_reverse(scene, objects, object_draw_mode);
    }
    draw_instances_reverse(scene, instances);
    if (primary && atlas_available()) capture_ogl_atlas_tree_1004cd30(instances, cell<Byte>(scene, light_mode));
    draw_current_reverse_early(scene, primary);
    if (extended) {
        draw_screen_overlay(scene, restore_fog);
        if (overlay_first) draw_objects_reverse(scene, objects, object_draw_mode);
    }
    draw_current_late(scene, primary, restore_fog, light);
    if (primary) {
        draw_shared_overlay(scene);
        ogl_smaa::set_primary_scene_active(false);
        ogl_smaa::execute_postfx();
    }

    clear_ogl_frame_trees(instances, objects, regions);
    reset_material_stage();
    if (primary) {
        release_unused_transients();
        initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(renderer()));
    }
    cell<Byte>(renderer(), 0x6c0) = previous_mode;
}
} // namespace nr::graphics
