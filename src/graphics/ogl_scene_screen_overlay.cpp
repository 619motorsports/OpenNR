#include "../platform/msvc_alias.h"
#include "ogl_depth_atlas.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_white_resource.h"

#include <GL/gl.h>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Wide = long double;
NR_ASSERT_X87_80();

constexpr unsigned overlay_enabled = 0x2fdc;
constexpr unsigned texture_coordinates = 0xff0;
constexpr unsigned sorted_tree = 0x3081;
constexpr unsigned tree_root = 0xc;
constexpr unsigned quad_capacity = 255;

struct Quad {
    float left, bottom, right, top, z, w;
};
struct Vec3 {
    float x, y, z;
};
struct PoolHeader {
    void* volatile head;
    Byte* volatile base;
    volatile Word bytes;
    volatile Word stride;
};
struct alignas(16) OverlayPool {
    Byte records[0x5000];
    PoolHeader header;
};
NR_ASSERT_LAYOUT_32((offsetof(OverlayPool, header) == 0x5000 && sizeof(PoolHeader) == 0x10), "");

alignas(16) float overlay_vertices_10075e00[quad_capacity * 16];
NR_ASSERT_LAYOUT_32((sizeof(overlay_vertices_10075e00) == 0x3fc0), "");
static_assert(quad_capacity * 16 == texture_coordinates);
static_assert(texture_coordinates + quad_capacity * 32 == 0x2fd0);
const float* volatile overlay_transform_10079dc0;
volatile float horizontal_scale_1006ec54 = 1.0f;
volatile float vertical_scale_1006ec58 = 1.0f;
volatile float near_depth_1006ec5c = 0.5f;
volatile float far_depth_1006ec60 = 1.0f;
OverlayPool overlay_pool_1018f100;
volatile Byte overlay_pool_guard_1018f0f6;

Byte* at(void* object, unsigned offset) { return static_cast<Byte*>(object) + offset; }

template<class T> volatile T& cell(void* object, unsigned offset) {
    return ogl_frame_field<T>(object, offset);
}

float number(const void* object, unsigned offset) {
    return *reinterpret_cast<const volatile float*>(static_cast<const Byte*>(object) + offset);
}

template<class Result> Result dispatch(void* receiver, unsigned slot) {
    using Method = Result (__thiscall*)(void*);
    return cell<Method>(cell<void*>(receiver, 0), slot)(receiver);
}

void* view() { return cell<void*>(ogl_material_draw_view_1017a90c, 0); }
void* renderer() { return cell<void*>(&ogl_renderer_interface_10079e64, 0); }
void* frustum() { return cell<void*>(&ogl_frustum_plane_manager_1017a914, 0); }

GLuint texture_name(void* texture) {
    return ogl_texture_names_1016d9d0[cell<Word>(texture, 0x8c)];
}

void* next_visible(void* entry) {
    do {
        entry = cell<void*>(entry, 0x24);
    } while (entry && !cell<Byte>(entry, 0x2b));
    return entry;
}

void set_coordinates(void* overlay, unsigned quad, float u0, float v0, float u1, float v1) {
    const unsigned offset = texture_coordinates + quad * 32;
    cell<float>(overlay, offset) = u0;
    cell<float>(overlay, offset + 4) = v0;
    cell<float>(overlay, offset + 8) = u1;
    cell<float>(overlay, offset + 12) = v0;
    cell<float>(overlay, offset + 16) = u1;
    cell<float>(overlay, offset + 20) = v1;
    cell<float>(overlay, offset + 24) = u0;
    cell<float>(overlay, offset + 28) = v1;
}

void write_quad(unsigned slot, const Quad& q) {
    float* v = overlay_vertices_10075e00 + slot * 16;
    v[0] = q.left;  v[1] = q.bottom;  v[2] = q.z;  v[3] = q.w;
    v[4] = q.right; v[5] = q.bottom;  v[6] = q.z;  v[7] = q.w;
    v[8] = q.right; v[9] = q.top;     v[10] = q.z; v[11] = q.w;
    v[12] = q.left; v[13] = q.top;    v[14] = q.z; v[15] = q.w;
}

bool overlaps_view(const Quad& q) {
    return -q.w < q.right && q.left < q.w && -q.w < q.top && q.bottom < q.w;
}

Wide transform_row(const float* m, Wide x, Wide y, Wide z, Wide w) {
    return ((m[3] * w + m[2] * z) + m[1] * y) + m[0] * x;
}

// 1000C600 uses the XYZ view and puts four vertices in scratch per record.
// The draw count is nevertheless the number of records, not vertices.
void draw_ribbons(void* overlay, const Vec3& axis) {
    constexpr float width = 0.03f; // 1006582C
    unsigned count = 0;
    for (auto* item = cell<void*>(overlay, 0x3079); item; item = next_visible(item)) {
        const Vec3 start{number(item, 4), number(item, 8), number(item, 12)};
        const Vec3 end{number(item, 0x14), number(item, 0x18), number(item, 0x1c)};
        const Vec3 d{static_cast<float>(static_cast<Wide>(end.x) - start.x),
                     static_cast<float>(static_cast<Wide>(end.y) - start.y),
                     static_cast<float>(static_cast<Wide>(end.z) - start.z)};
        // 10059164: cross the segment direction with the first basis column.
        Vec3 normal{
            static_cast<float>(static_cast<Wide>(d.y) * axis.z - static_cast<Wide>(d.z) * axis.y),
            static_cast<float>(static_cast<Wide>(d.z) * axis.x - static_cast<Wide>(d.x) * axis.z),
            static_cast<float>(static_cast<Wide>(d.x) * axis.y - static_cast<Wide>(d.y) * axis.x)};
        normalize_ogl_material_vector_10058a20(&normal, nullptr);
        const Wide dx = static_cast<Wide>(normal.x) * width;
        const float dy = static_cast<Wide>(normal.y) * width;
        const float dz = static_cast<Wide>(normal.z) * width;
        float* v = overlay_vertices_10075e00 + count * 12;
        v[0] = start.x; v[1] = start.y; v[2] = start.z;
        v[3] = end.x; v[4] = end.y; v[5] = end.z;
        v[6] = end.x + dx; v[7] = static_cast<Wide>(end.y) + dy; v[8] = static_cast<Wide>(end.z) + dz;
        v[9] = start.x + dx; v[10] = static_cast<Wide>(start.y) + dy; v[11] = static_cast<Wide>(start.z) + dz;
        set_coordinates(overlay, count, 0.125f, 0.375f, 0.875f, 0.75f);
        ++count;
    }
    glDrawArrays(GL_QUADS, 0, count);
}

// 1000C7D0 has a separate list and draws three immediate vertices per record.
void draw_markers(void* overlay, const Vec3& lateral, const Vec3& up) {
    for (auto* item = cell<void*>(overlay, 0x307d); item; item = next_visible(item)) {
        const Wide x = number(item, 4), y = number(item, 8), z = number(item, 12);
        const Vec3 a{static_cast<float>(x - 0.5L * lateral.x),
                     static_cast<float>(y - 0.5L * lateral.y),
                     static_cast<float>(z + static_cast<float>(-0.5L * lateral.z))};
        const Vec3 c{static_cast<float>(x + 0.5L * lateral.x),
                     static_cast<float>(y + 0.5L * lateral.y),
                     static_cast<float>(z + static_cast<float>(0.5L * lateral.z))};
        const Vec3 b{static_cast<float>(x + 0.5L * up.x),
                     static_cast<float>(y + static_cast<float>(0.5L * up.y)),
                     static_cast<float>(z + static_cast<float>(0.5L * up.z))};
        const Byte red = cell<Byte>(item, 0x28), blue = cell<Byte>(item, 0x2a), green = cell<Byte>(item, 0x29);
        glColor3ub(red, green, blue);
        glBegin(GL_POLYGON);
        glVertex3f(a.x, a.y, a.z);
        glVertex3f(b.x, b.y, b.z);
        glVertex3f(c.x, c.y, c.z);
        glEnd();
    }
}

// 1000BB00 does two reciprocal-square-root refinements for each of two roots.
// The seed reads a rounded float, but both refinements keep the wide input.
Wide approximate_root(Wide value) {
    float rounded = value;
    Word bits;
    std::memcpy(&bits, &rounded, sizeof(bits));
    bits = (0xbe7ffffdu - bits) >> 1;
    std::memcpy(&rounded, &bits, sizeof(rounded));
    const Wide half = 0.5L * value;
    const Wide seed = rounded;
    const Wide first = (1.5L - (seed * seed) * half) * seed;
    return ((1.5L - (first * first) * half) * first) * value;
}

float transform_point_row(const float* row, Wide x, Wide y, Wide z) {
    return ((row[2] * z + row[1] * y) + row[0] * x) + row[3];
}

void draw_additive_leaf(void* item) {
    constexpr float minimum = 1.0e-6f; // 1006581C
    if (number(item, 0x58) < minimum) return;
    const auto* m = overlay_transform_10079dc0;
    const Wide x = number(item, 0x48), y = number(item, 0x4c), z = number(item, 0x50);
    const float clip_x = transform_point_row(m, x, y, z);
    const float clip_y = transform_point_row(m + 4, x, y, z);
    const float clip_z = transform_point_row(m + 8, x, y, z);
    const float clip_w = transform_point_row(m + 12, x, y, z);
    if (clip_w < minimum) return;
    const float inverse_w = 1.0L / clip_w;
    const float* position = dispatch<const float*>(view(), 0x18);
    const Wide dx = position[0] - static_cast<Wide>(clip_x) * inverse_w;
    const Wide dy = position[1] - static_cast<Wide>(clip_y) * inverse_w;
    const Wide distance = approximate_root(approximate_root(dy * dy + dx * dx));
    const Wide scale = ((static_cast<Wide>(number(item, 0x58)) * 0.25L) * distance) * 0.5L;
    const float half_x = horizontal_scale_1006ec54 * scale;
    const float half_y = vertical_scale_1006ec58 * scale;
    write_quad(0, {static_cast<float>(static_cast<Wide>(clip_x) - half_x),
                   static_cast<float>(static_cast<Wide>(clip_y) - half_y),
                   static_cast<float>(static_cast<Wide>(clip_x) + half_x),
                   static_cast<float>(static_cast<Wide>(clip_y) + half_y), clip_z, clip_w});
    glDrawArrays(GL_QUADS, 0, 4);
}

// 1000D100 and the draw entry visit the same two children. The native
// recursion only forwards its 10075DE8 argument. It never uses its contents.
void draw_additive_tree(void* node) {
    Byte saved_inside = 0;
    auto* manager = frustum();
    for (unsigned child = 0; child != 2; ++child) {
        if (track_ogl_atlas_bounds_1004b7c0(manager, nullptr, at(node, 4 + child * 0x1c), &saved_inside)) {
            const auto is_leaf = cell<Byte>(node, 0x3c + child);
            auto* target = cell<void*>(node, 0x40 + child * 4);
            if (!is_leaf) draw_additive_tree(target);
            else if (target) draw_additive_leaf(target);
        }
        manager = frustum();
        cell<Byte>(manager, 0x186a) = saved_inside;
    }
}

// 1000D1C0 and 10057C70 clear the last link before publishing the head.
// The 1000D230 rebuild publishes the head first.
void link_pool(bool publish_first) {
    auto& h = overlay_pool_1018f100.header;
    auto* const base = h.base;
    auto* const end = base + h.bytes;
    auto* record = base;
    while (record < end) {
        auto* const next = record + h.stride;
        cell<void*>(record, 0) = next;
        record = next;
    }
    if (publish_first) h.head = base;
    cell<void*>(record - h.stride, 0) = nullptr;
    if (!publish_first) h.head = h.base;
    register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
}

void initialize_pool(bool rebuild = false) {
    const Byte guard = overlay_pool_guard_1018f0f6;
    if (guard & 1) return;
    auto& h = overlay_pool_1018f100.header;
    if (rebuild) h.base = overlay_pool_1018f100.records;
    overlay_pool_guard_1018f0f6 = guard | 1;
    if (!rebuild) h.base = overlay_pool_1018f100.records;
    h.bytes = sizeof(overlay_pool_1018f100.records);
    h.stride = 0x14;
    link_pool(rebuild);
}

void release_branch(void* tree, void* node);

void release_children(void* tree, void* node) {
    if (auto* left = cell<void*>(node, 8)) release_branch(tree, left);
    auto* const right = cell<void*>(node, 12);
    cell<void*>(node, 8) = nullptr;
    if (right) release_branch(tree, right);
}

void release_branch(void* tree, void* node) {
    release_children(tree, node);
    const Byte guard = overlay_pool_guard_1018f0f6;
    cell<void*>(node, 12) = nullptr;
    if (!(guard & 1)) {
        initialize_pool(true);
        initialize_pool();
    }
    auto& h = overlay_pool_1018f100.header;
    cell<void*>(node, 0) = h.head;
    h.head = node;
    cell<Word>(tree, 0) = cell<Word>(tree, 0) - 1;
}

void clear_tree(void* tree, bool before_draw) {
    if (auto* root = cell<void*>(tree, tree_root)) {
        release_children(tree, root);
        const Byte guard = overlay_pool_guard_1018f0f6;
        cell<void*>(root, 12) = nullptr;
        auto& h = overlay_pool_1018f100.header;
        if (before_draw) {
            initialize_pool();
            initialize_pool();
            const Word count = cell<Word>(tree, 0);
            cell<void*>(root, 0) = h.head;
            h.head = root;
            cell<Word>(tree, 0) = count - 1;
        } else {
            if (!(guard & 1)) {
                initialize_pool();
                initialize_pool();
            }
            auto* const head = h.head;
            h.head = root;
            cell<void*>(root, 0) = head;
            cell<Word>(tree, 0) = cell<Word>(tree, 0) - 1;
        }
    }
    cell<void*>(tree, tree_root) = nullptr;
}

// 1000CF80: farthest first, then larger sequence number for near-equal depth.
bool sort_before(void* entry, void* other) {
    const Wide a = number(entry, 0x38), b = number(other, 0x38);
    const Wide difference = a - b;
    if ((difference < 0.0L ? -difference : difference) < static_cast<double>(0.05f)) {
        return cell<Word>(entry, 0x3c) > cell<Word>(other, 0x3c);
    }
    return a > b;
}

void rotate(void* node, unsigned branch) {
    const unsigned opposite = 20 - branch;
    auto* const pivot = cell<void*>(node, branch);
    auto* const moved = cell<void*>(pivot, opposite);
    cell<void*>(node, branch) = moved;
    if (moved) cell<void*>(moved, 4) = node;
    auto* const parent = cell<void*>(node, 4);
    cell<void*>(pivot, 4) = parent;
    cell<void*>(parent, node == cell<void*>(parent, 8) ? 8 : 12) = pivot;
    cell<void*>(pivot, opposite) = node;
    cell<void*>(node, 4) = pivot;
}

void repair_tree(void* sentinel, void* node) {
    for (;;) {
        auto* parent = cell<void*>(node, 4);
        if (parent == sentinel || cell<Word>(parent, 0) != 1) return;
        auto* grandparent = cell<void*>(parent, 4);
        const unsigned branch = parent == cell<void*>(grandparent, 8) ? 8 : 12;
        const unsigned opposite = 20 - branch;
        auto* uncle = cell<void*>(grandparent, opposite);
        if (uncle && cell<Word>(uncle, 0) == 1) {
            cell<Word>(parent, 0) = 0;
            cell<Word>(uncle, 0) = 0;
            cell<Word>(grandparent, 0) = 1;
            node = grandparent;
            continue;
        }
        if (node == cell<void*>(parent, opposite)) {
            node = parent;
            rotate(node, opposite);
            parent = cell<void*>(node, 4);
        }
        cell<Word>(parent, 0) = 0;
        grandparent = cell<void*>(parent, 4);
        cell<Word>(grandparent, 0) = 1;
        rotate(grandparent, branch);
    }
}

// 1000CD40's output iterator overwrites only the caller's unused local.
void insert_entry(void* tree, void* entry) {
    initialize_pool();
    auto* node = take_ogl_scene_tree_node_1000d0e0(&overlay_pool_1018f100.header, nullptr,
                                                 0x14, 1, ogl_node_label_1006a434);
    if (!node) return;
    initialize_ogl_texture_node_10006410(node);
    auto* const sentinel = at(tree, 4);
    void* parent = sentinel;
    unsigned branch = 8;
    auto* cursor = cell<void*>(tree, tree_root);
    cell<void*>(node, 0x10) = entry;
    while (cursor) {
        parent = cursor;
        branch = sort_before(entry, cell<void*>(cursor, 0x10)) ? 8 : 12;
        cursor = cell<void*>(cursor, branch);
    }
    cell<void*>(node, 4) = parent;
    cell<void*>(parent, branch) = node;
    cell<Word>(node, 0) = 1;
    repair_tree(sentinel, node);
    cell<Word>(cell<void*>(tree, tree_root), 0) = 0;
    cell<Word>(tree, 0) = cell<Word>(tree, 0) + 1;
}

// 1000C2F0 compares wide W against the two float bounds before storing depth.
void collect_entries(void* tree, void* entry, void* color) {
    if (!entry) return;
    auto* m = overlay_transform_10079dc0;
    do {
        const Wide depth = transform_row(m + 12, number(entry, 4), number(entry, 8),
                                         number(entry, 12), number(entry, 16));
        if (near_depth_1006ec5c < depth && depth < far_depth_1006ec60) {
            cell<float>(entry, 0x38) = depth;
            cell<Word>(entry, 0x34) = cell<Word>(color, 0);
            insert_entry(tree, entry);
            m = overlay_transform_10079dc0;
        }
        entry = next_visible(entry);
    } while (entry);
}

// 1000C000 batches projected quads in the tree's in-order sequence.
void draw_sorted_entries(void* overlay, void* tree) {
    void* cursor;
    if (auto* root = cell<void*>(tree, tree_root)) cursor = leftmost_ogl_node_10011cc0(root);
    else end_ogl_texture_cache_10006140(tree, nullptr, &cursor);
    auto* const end = at(tree, 4);
    const float x_scale = static_cast<Wide>(horizontal_scale_1006ec54) * 0.5L;
    const float top_scale = static_cast<Wide>(vertical_scale_1006ec58) * 0.75L;
    const float bottom_scale = static_cast<Wide>(vertical_scale_1006ec58) * -0.25L;
    if (cursor == end) return;
    const auto* m = overlay_transform_10079dc0;
    unsigned count = 0;
    do {
        auto* item = cell<void*>(cursor, 0x10);
        const Wide x = number(item, 4), y = number(item, 8), z = number(item, 12), w = number(item, 16);
        const Wide cx = transform_row(m, x, y, z, w);
        const Wide cy = ((w * m[7] + x * m[4]) + z * m[6]) + y * m[5];
        const float cz = ((x * m[8] + z * m[10]) + y * m[9]) + w * m[11];
        const float cw = ((w * m[15] + x * m[12]) + z * m[14]) + y * m[13];
        const Wide size = number(item, 0x20);
        const Wide dx = size * x_scale;
        const Quad q{static_cast<float>(cx - dx), static_cast<float>(cy + size * bottom_scale),
                     static_cast<float>(cx + dx), static_cast<float>(cy + size * top_scale), cz, cw};
        if (overlaps_view(q)) {
            write_quad(count, q);
            set_coordinates(overlay, count, 0, 1, 1, 0);
            cell<Byte>(item, 0x37) = cell<Byte>(item, 0x28);
            for (unsigned vertex = 0; vertex != 4; ++vertex) {
                cell<Word>(overlay, count * 16 + vertex * 4) = cell<Word>(item, 0x34);
            }
            ++count;
        }
        cursor = next_ogl_named_node_1002ddc0(cursor);
    } while (cursor != end);
    if (count) glDrawArrays(GL_QUADS, 0, count * 4);
}

// 1000C3A0 advances scratch but draws the first four vertices each time.
void draw_textured_entries(void* entry, void* textures) {
    if (!entry) return;
    const float x_scale = static_cast<Wide>(horizontal_scale_1006ec54) * 0.5L;
    const float y_scale = static_cast<Wide>(vertical_scale_1006ec58) * 0.5L;
    auto* m = overlay_transform_10079dc0;
    GLuint bound = 0xffffffffu;
    unsigned slot = 0;
    do {
        const Wide x = number(entry, 4), y = number(entry, 8), z = number(entry, 12), w = number(entry, 16);
        const float cx = transform_row(m, x, y, z, w);
        const float cy = transform_row(m + 4, x, y, z, w);
        const float cz = transform_row(m + 8, x, y, z, w);
        const float cw = transform_row(m + 12, x, y, z, w);
        if (0.0f < cz && cz < cw) {
            const Wide size = number(entry, 0x20);
            const Wide dx = size * x_scale, dy = size * y_scale;
            const Quad q{static_cast<float>(cx - dx), static_cast<float>(cy - dy),
                         static_cast<float>(cx + dx), static_cast<float>(cy + dy), cz, cw};
            if (overlaps_view(q)) {
                write_quad(slot++, q);
                const GLuint name = texture_name(cell<void*>(textures, 4 * cell<Byte>(entry, 0x29)));
                if (name != bound) glBindTexture(GL_TEXTURE_2D, name);
                bound = name;
                glDrawArrays(GL_QUADS, 0, 4);
                m = overlay_transform_10079dc0;
            }
        }
        entry = next_visible(entry);
    } while (entry);
}
} // namespace

void __fastcall clear_ogl_scene_overlay_branch_1000cfd0(void* tree, void*, void* node) {
    if (node) release_branch(tree, node);
}

void __fastcall prepare_ogl_scene_overlay_1000b520(void* overlay) {
    if (!cell<Byte>(overlay, overlay_enabled)) return;
    const auto* basis = dispatch<const float*>(view(), 0x10);
    dispatch<void>(renderer(), 0x180);
    glDisable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LESS);
    glEnable(GL_ALPHA_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glAlphaFunc(GL_GEQUAL, 0x1.020408p-8f); // 1000B59B: 3B810204
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_COLOR_ARRAY);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glVertexPointer(3, GL_FLOAT, 12, overlay_vertices_10075e00);
    glTexCoordPointer(2, GL_FLOAT, 8, at(overlay, texture_coordinates));
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    if (cell<void*>(overlay, 0x3079)) {
        const Vec3 axis{basis[0], basis[3], basis[6]};
        glBindTexture(GL_TEXTURE_2D, texture_name(cell<void*>(overlay, 0x2fe5)));
        draw_ribbons(overlay, axis);
    }
    if (cell<void*>(overlay, 0x307d)) {
        glDisable(GL_BLEND);
        glDisable(GL_ALPHA_TEST);
        glDisable(GL_TEXTURE_2D);
        glDisableClientState(GL_VERTEX_ARRAY);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        const Vec3 lateral{basis[1], basis[4], basis[7]};
        const Vec3 up{basis[2], basis[5], basis[8]};
        draw_markers(overlay, lateral, up);
        glEnable(GL_BLEND);
        glEnable(GL_ALPHA_TEST);
        glEnable(GL_TEXTURE_2D);
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    }
}

void __fastcall draw_ogl_scene_overlay_1000b710(void* overlay, void*, void* scene) {
    if (!cell<Byte>(overlay, overlay_enabled)) return;
    const auto* depth = dispatch<const float*>(view(), 0x34);
    near_depth_1006ec5c = depth[0];
    far_depth_1006ec60 = depth[1];
    const auto* transform = dispatch<const float*>(view(), 0x28);
    const Wide numerator = static_cast<Wide>(depth[0]) * 2.0L;
    const Wide horizontal_span = static_cast<Wide>(depth[3]) - depth[2];
    overlay_transform_10079dc0 = transform;
    horizontal_scale_1006ec54 = numerator / horizontal_span;
    vertical_scale_1006ec58 = numerator / (static_cast<Wide>(depth[5]) - depth[4]);
    glVertexPointer(4, GL_FLOAT, 16, overlay_vertices_10075e00);
    cell<float>(overlay, texture_coordinates) = 0;
    cell<float>(overlay, texture_coordinates + 4) = 1;
    auto* branches = cell<void*>(scene, 0x2c042);
    cell<float>(overlay, texture_coordinates + 8) = 1;
    cell<float>(overlay, texture_coordinates + 12) = 1;
    cell<float>(overlay, texture_coordinates + 16) = 1;
    cell<float>(overlay, texture_coordinates + 20) = 0;
    cell<float>(overlay, texture_coordinates + 24) = 0;
    cell<float>(overlay, texture_coordinates + 28) = 0;
    if (branches && cell<std::int32_t>(dispatch<void*>(renderer(), 0xac), 0x10) > 0) {
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
        glBindTexture(GL_TEXTURE_2D, texture_name(cell<void*>(overlay, 0x2fdd)));
        glDisable(GL_ALPHA_TEST);
        glBlendFunc(GL_ONE, GL_ONE);
        draw_additive_tree(branches);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_ALPHA_TEST);
    }
    glBindTexture(GL_TEXTURE_2D, texture_name(cell<void*>(overlay, 0x2fe1)));
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    if (cell<Byte>(ogl_capabilities_10075d60, 0x10)) {
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, 4, overlay);
    } else {
        glColor3ub(200, 200, 200);
    }
    auto* tree = at(overlay, sorted_tree);
    clear_tree(tree, true);
    collect_entries(tree, cell<void*>(overlay, 0x3065), at(overlay, 0x2fd0));
    collect_entries(tree, cell<void*>(overlay, 0x3069), at(overlay, 0x2fd4));
    collect_entries(tree, cell<void*>(overlay, 0x306d), at(overlay, 0x2fd8));
    draw_sorted_entries(overlay, tree);
    clear_tree(tree, false);
    glDisableClientState(GL_COLOR_ARRAY);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    draw_textured_entries(cell<void*>(overlay, 0x3071), at(overlay, 0x3025));
    draw_textured_entries(cell<void*>(overlay, 0x3075), at(overlay, 0x2fe9));
}
} // namespace nr::graphics
