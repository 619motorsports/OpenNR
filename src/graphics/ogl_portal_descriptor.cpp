#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_first_context.h"
#include "ogl_material_draw.h"
#include "ogl_point_light.h"
#include "ogl_resource_reader_cache.h"

#include <GL/gl.h>
#include <cstddef>
#include <cstdint>
#include <intrin.h>
#include <new>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)

namespace nr::graphics {
extern char ogl_value_name_10070fe8[];
extern const float ogl_region_offset_scale_10065558;
volatile std::uint32_t* __cdecl copy_ogl_primitive_indices_1002d120(
    std::uint32_t, const volatile std::uint32_t*);
void __fastcall render_ogl_scene_frame_1004d440(void*, void*, std::uint32_t, std::uint32_t);
extern const void* const inner_scene_frame_table_100671a8[1];

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Count = std::int32_t;
using Table = const void* const*;

struct Bounds {
    float low[3], high[3];
    Byte valid, padding[3];
};
struct Rect {
    Count left, top, right, bottom;
};
struct Viewport {
    Count x, y, width, height;
};
struct Portal {
    Table volatile methods;
    Word references;
    Table volatile archive;
    Word pass_flags;
    Bounds base_bounds;
    Table volatile delete_view;
    Word type;
    Table volatile render_view;
    void* volatile vertices;
    Word index_count;
    volatile Word* indices;
    Bounds draw_bounds;
    Word mode;
    Viewport viewport;
    float matrix[16];
    void* volatile view;
    void* volatile target;
};
static_assert(sizeof(Bounds) == 0x1c && offsetof(Bounds, valid) == 0x18);
static_assert(sizeof(Portal) == 0xbc && offsetof(Portal, delete_view) == 0x2c &&
              offsetof(Portal, render_view) == 0x34 && offsetof(Portal, draw_bounds) == 0x44 &&
              offsetof(Portal, mode) == 0x60 && offsetof(Portal, matrix) == 0x74 &&
              offsetof(Portal, view) == 0xb4 && offsetof(Portal, target) == 0xb8);

extern const void* const portal_methods_100660e8[17];
extern const void* const portal_archive_100660e0[2];
extern const void* const portal_delete_view_100660dc[1];
extern const void* const portal_render_view_100660d0[3];

const void* const portal_base_render_view_1006612c[3]{
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
};

template<class Result, class... Args>
Result call(void* object, unsigned offset, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    const auto table = ogl_module_field<Table>(object, 0);
    return ogl_module_field<Method>(table, offset)(object, args...);
}

void set_portal_tables(Portal& object) {
    object.methods = portal_methods_100660e8;
    object.archive = portal_archive_100660e0;
    object.delete_view = portal_delete_view_100660dc;
    object.render_view = portal_render_view_100660d0;
}

void clear_bounds(Bounds& bounds) {
    for (auto& low : bounds.low) low = 0;
    for (auto& high : bounds.high) high = 0;
    bounds.valid = 0;
}

Portal* construct_portal_1001a0a0(void* storage) {
    auto* object = ::new (storage) Portal;
    object->references = 1;
    object->archive = ogl_pool_table_1006597c;
    object->pass_flags = 0;
    clear_bounds(object->base_bounds);
    object->methods = ogl_light_reference_base_table_10065938;
    object->archive = ogl_light_archive_base_table_1006592c;
    object->type = 4;
    object->delete_view = ogl_pool_table_10065ef4;
    object->render_view = portal_base_render_view_1006612c;
    object->vertices = nullptr;
    object->index_count = 0;
    object->indices = nullptr;
    clear_bounds(object->draw_bounds);
    object->mode = 2;
    object->viewport = {};
    for (Word i = 0; i != 16; ++i) object->matrix[i] = i % 5 == 0 ? 1.0f : 0.0f;
    object->view = nullptr;
    object->target = nullptr;
    set_portal_tables(*object);
    object->draw_bounds.valid = 0;
    return object;
}

Portal& portal_owner(void* render_view) {
    return *reinterpret_cast<Portal*>(static_cast<Byte*>(render_view) - 0x34);
}

void __fastcall set_portal_views_1001a170(void* receiver, void*, void* view, void* target) {
    if (view) call<void>(view, 0);
    if (target) call<void>(target, 0);
    auto& object = portal_owner(receiver);
    if (auto* old = object.view) call<void>(old, 4);
    object.view = nullptr;
    if (auto* old = object.target) call<void>(old, 4);
    object.target = nullptr;
    if (view) object.view = static_cast<Byte*>(view) + 4;
    if (target) object.target = target;
}

void __fastcall set_portal_mode_1001a160(void* receiver, void*, Word mode) {
    portal_owner(receiver).mode = mode;
}

void destroy_portal_1001a000(Portal& object) {
    auto* view = object.view;
    set_portal_tables(object);
    if (view) call<void>(view, 4);
    if (auto* target = object.target) call<void>(target, 4);
    release_ogl_object_100060a0(object.vertices);
    if (auto* indices = object.indices) ogl_mem_free_10057d08(const_cast<Word*>(indices));
    object.view = nullptr;
    object.vertices = nullptr;
    object.indices = nullptr;
    object.delete_view = ogl_pool_table_10065ef4;
    object.methods = ogl_pool_table_100658bc;
}

void* __fastcall delete_portal_1001a1f0(Portal* object, void*, Word flags) {
    destroy_portal_1001a000(*object);
    if ((flags & 1u) && object) ogl_mem_free_10057d08(object);
    return object;
}

void* __fastcall delete_portal_view_1001a220(void* receiver, void* edx, Word flags) {
    auto* object = reinterpret_cast<Portal*>(static_cast<Byte*>(receiver) - 0x2c);
    return delete_portal_1001a1f0(object, edx, flags);
}

const char* __fastcall portal_name_1001a1e0(void*) { return ogl_value_name_10070fe8; }
void* __fastcall portal_identity_10016b50(void* object) { return object; }

Count trunc_screen_coordinate(float value) {
    Word low, high;
    __asm__ volatile("call *%2" : "=&a"(low), "=&d"(high)
                     : "r"(&truncate_ogl_x87_10059614), "t"(static_cast<long double>(value))
                     : "ecx", "cc", "memory", "st");
    return static_cast<Count>(low);
}

Count subtract(Count a, Count b) { return static_cast<Count>(Word(a) - Word(b)); }
Count extent(Count minimum, Count maximum) { return static_cast<Count>(Word(maximum) - Word(minimum) + 1u); }

// 10019B40. Round the homogeneous coordinates before the viewport transform.
Word project_portal_10019b40(Portal& object) {
    auto* view = ogl_module_field<void*>(ogl_material_draw_view_1017a90c, 0);
    float transform[16];
    call<void>(view, 0x2c, transform);
    const auto* rect = call<const Rect*>(view, 0x3c);
    const auto half_width = static_cast<long double>(extent(rect->left, rect->right)) * ogl_region_offset_scale_10065558;
    const auto half_height = static_cast<long double>(extent(rect->top, rect->bottom)) * ogl_region_offset_scale_10065558;
    const auto middle_x = rect->left + half_width;
    const auto middle_y = rect->top + half_height;
    Count left, right, top, bottom;
    constexpr Byte corners[]{0, 1, 3, 2, 4, 5, 7, 6};
    for (Byte corner : corners) {
        const auto x = static_cast<long double>((corner & 1) ? object.draw_bounds.high[0] : object.draw_bounds.low[0]);
        const auto y = static_cast<long double>((corner & 2) ? object.draw_bounds.high[1] : object.draw_bounds.low[1]);
        const auto z = static_cast<long double>((corner & 4) ? object.draw_bounds.high[2] : object.draw_bounds.low[2]);
        const auto project = [=](const float* row) {
            return static_cast<float>(((z * row[2] + x * row[0]) + row[3]) + y * row[1]);
        };
        const auto u = project(transform);
        const auto v = project(transform + 4);
        const volatile float za = project(transform + 8);
        (void)za;
        const auto w = project(transform + 12);
        const auto inverse = 1.0L / w;
        const auto px = trunc_screen_coordinate(static_cast<float>((u * inverse) * half_width + middle_x));
        const auto py = trunc_screen_coordinate(static_cast<float>(-((v * inverse) * half_height) + middle_y));
        if (!corner) {
            left = right = px;
            top = bottom = py;
        } else {
            if (px < left) left = px;
            else if (px > right) right = px;
            if (py < top) top = py;
            else if (py > bottom) bottom = py;
        }
    }
    object.viewport = {subtract(left, 1), subtract(top, 1), extent(subtract(left, 1), right), extent(subtract(top, 1), bottom)};
    if (object.viewport.width <= 0 || object.viewport.height <= 0) return 0;
    rect = call<const Rect*>(view, 0x3c);
    const auto clipped = call<Word>(object.view, 0x58, object.viewport.x, object.viewport.y,
        object.viewport.width, object.viewport.height, rect->left, rect->top,
        static_cast<Count>(Word(rect->right) + 1u), static_cast<Count>(Word(rect->bottom) + 1u));
    if (clipped == 1) {
        rect = call<const Rect*>(object.view, 0x3c);
        object.viewport = {rect->left, rect->top, extent(rect->left, rect->right), extent(rect->top, rect->bottom)};
    }
    return clipped;
}

void begin_portal_mask_10019980() {
    call<void>(ogl_renderer_interface_10079e64, 0x180);
    glColorMask(0, 0, 0, 0);
    glDisable(GL_LIGHTING);
    glDisable(GL_BLEND);
    glDisable(GL_ALPHA_TEST);
    glDisable(GL_TEXTURE_2D);
    glColor4ub(255, 0, 0, 255);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_ALWAYS);
}

void end_portal_mask_100199f0() {
    glColorMask(1, 1, 1, 1);
    glDepthRange(0, 1);
    glDepthFunc(GL_LEQUAL);
    glDisable(GL_SCISSOR_TEST);
    glEnable(GL_LIGHTING);
    glColor4ub(255, 255, 255, 255);
}

void draw_portal_surface_10019a50(Portal& object, double near_depth, double far_depth) {
    glDepthRange(near_depth, far_depth);
    glColor4ub(0, 255, 0, 255);
    call<void>(object.vertices, 0x44);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(object.index_count), GL_UNSIGNED_INT,
                   const_cast<const Word*>(object.indices));
}

void clear_portal_depth_10019ab0(Portal& object, double depth) {
    const auto* state = call<const Byte*>(ogl_renderer_interface_10079e64, 0x210);
    const auto* rect = call<const Rect*>(object.view, 0x3c);
    const auto y = subtract(ogl_module_field<Count>(state, 0x20), rect->bottom);
    glScissor(rect->left, y, extent(rect->left, rect->right), extent(rect->top, rect->bottom));
    glEnable(GL_SCISSOR_TEST);
    glClearDepth(depth);
    glDepthMask(GL_TRUE);
    glClear(GL_DEPTH_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);
}

void* __fastcall delete_inner_scene_frame_10055250(void* frame, void*, Word flags) {
    ogl_module_store(frame, 0, inner_scene_frame_table_100671a8);
    if (flags & 1u) ogl_mem_free_10057d08(frame);
    return frame;
}

void draw_portal_target_1004c730(void* target, void* view, Word mode) {
    alignas(4) Byte frame[0x186c];
    ogl_frustum_plane_manager_1017a914 = frame;
    ogl_module_store<void*>(frame, 0x1804, nullptr);
    ogl_module_store(frame, 0x1868, std::uint16_t{0xffff});
    ogl_module_store(frame, 0x186a, Byte{0});
    ogl_module_store(frame, 0, inner_scene_frame_table_100671a8);
    ogl_module_store(ogl_material_draw_view_1017a90c, 0, view);
    render_ogl_scene_frame_1004d440(target, nullptr, 1, mode);
    ogl_frustum_plane_manager_1017a914 = nullptr;
}

void __fastcall draw_portal_10019820(Portal* object) {
    if (!object->mode || !test_ogl_atlas_bounds_1004b670(ogl_frustum_plane_manager_1017a914, nullptr,
        &object->draw_bounds) || !object->view || !object->target) return;
    auto* const view = ogl_module_field<void*>(ogl_material_draw_view_1017a90c, 0);
    auto* const manager = ogl_frustum_plane_manager_1017a914;
    if (!project_portal_10019b40(*object)) return;
    float depth_range[2];
    glGetFloatv(GL_DEPTH_RANGE, depth_range);
    begin_portal_mask_10019980();
    clear_portal_depth_10019ab0(*object, 0);
    draw_portal_surface_10019a50(*object, 1, 1);
    end_portal_mask_100199f0();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    draw_portal_target_1004c730(object->target, object->view, object->mode == 2);
    ogl_module_store(ogl_material_draw_view_1017a90c, 0, view);
    ogl_frustum_plane_manager_1017a914 = manager;
    call<void>(view, 0xc);
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glDepthRange(depth_range[0], depth_range[1]);
    begin_portal_mask_10019980();
    clear_portal_depth_10019ab0(*object, 1);
    draw_portal_surface_10019a50(*object, 0, 1);
    end_portal_mask_100199f0();
    glDepthRange(depth_range[0], depth_range[1]);
}

#define SLOT(method) reinterpret_cast<const void*>(method)
const void* const portal_render_view_100660d0[3]{SLOT(set_portal_views_1001a170), SLOT(set_portal_views_1001a170), SLOT(set_portal_mode_1001a160)};
const void* const portal_delete_view_100660dc[1]{SLOT(delete_portal_view_1001a220)};
const void* const portal_archive_100660e0[2]{SLOT(add_reference_ogl_archive_10023040), SLOT(release_ogl_archive_10023050)};
const void* const portal_methods_100660e8[17]{
    SLOT(portal_name_1001a1e0), SLOT(delete_portal_1001a1f0), SLOT(portal_identity_10016b50),
    SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_default_false_10005b00),
    SLOT(ogl_empty_one_word_10005bf0), SLOT(ogl_default_false_10005b00), SLOT(ogl_shared_exit_callback_10057a30),
    SLOT(draw_portal_10019820), SLOT(ogl_empty_three_words_10005bd0), SLOT(ogl_empty_three_words_10005bd0),
    SLOT(ogl_empty_two_words_10005c80), SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_shared_exit_callback_10057a30),
    SLOT(ogl_default_true_10005a30), SLOT(ogl_shared_exit_callback_10057a30),
};
#undef SLOT
} // namespace

const void* const inner_scene_frame_table_100671a8[1]{reinterpret_cast<const void*>(delete_inner_scene_frame_10055250)};

void* __cdecl create_ogl_portal_descriptor_1001a080(void* descriptor, Word first, Word second) {
    if (ogl_module_field<Count>(descriptor, 0xc) <= 0 || !ogl_module_field<void*>(descriptor, 0x14)) return nullptr;
    void* storage = descriptor;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(Portal)) || !storage) return nullptr;
    auto* object = construct_portal_1001a0a0(storage);
    auto* name = ogl_module_field<const char*>(descriptor, 8);
    if (!name || find_ogl_shader_100213e0(name, const_cast<Table*>(&object->delete_view)) == 1) {
        auto* vertices = acquire_ogl_resource_reader_10005f70(ogl_module_field<void*>(descriptor, 0x14), first, second);
        object->vertices = vertices;
        if (vertices) {
            object->index_count = ogl_module_field<Word>(descriptor, 0xc);
            object->indices = copy_ogl_primitive_indices_1002d120(object->index_count,
                ogl_module_field<const volatile Word*>(descriptor, 0x10));
            if (object->indices) {
                __movsd(reinterpret_cast<unsigned long*>(&object->draw_bounds),
                        reinterpret_cast<const unsigned long*>(static_cast<Byte*>(vertices) + 0x10), 7);
                object->pass_flags |= 0x20u;
                if (object->draw_bounds.valid) return object;
            }
        }
    }
    release_ogl_object_100060a0(object);
    return nullptr;
}
} // namespace nr::graphics
