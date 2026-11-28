#include "rendserv_control_services.h"
#include "../core/x87_trig.h"
#include "../runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

using nr::graphics::RendservRefCounted;
using nr::graphics::rendserv_ref_release_10005260;

using ExitCallback = void (__cdecl*)();
extern "C" ExitCallback __cdecl rendserv_append_exit_10029169(ExitCallback);

namespace {

struct SegmentPairHead {
    RendservRefCounted* first;
    RendservRefCounted* second;
    std::uint32_t words[4];
};

struct Boundary {
    std::byte prefix[0x2c];
    float edge[5];
};

struct WallMesh {
    std::uint32_t count;
    void* vertices;
    std::byte untouched[8];
    void* strips[8];
};

struct SegmentWall {
    RendservRefCounted* appearance;
    Boundary* left;
    Boundary* right;
    std::uint32_t right_extent_not_less;
    std::uint32_t word_10;
    std::byte untouched_14[4];
    std::uint32_t word_18;
    WallMesh* meshes[2];
};

struct ExtentCurves {
    std::uint32_t prefix;
    float coefficients[4][5];
};

struct ListLinks {
    ListLinks* previous;
    ListLinks* next;
};

struct ListNode {
    ListLinks links;
    void* value;
};

struct List {
    ListLinks end;
    std::uint32_t count;
    void* allocator;
};

struct TreeLinks {
    std::uint32_t red;
    TreeLinks* parent;
    TreeLinks* left;
    TreeLinks* right;
};

#pragma pack(push, 4)
struct TreeValue {
    double key;
    void* payload;
};
#pragma pack(pop)

struct TreeNode {
    TreeLinks links;
    TreeValue value;
};

struct Tree {
    std::uint32_t count;
    TreeLinks end;
};

static_assert(sizeof(SegmentPairHead) == 0x18 && offsetof(SegmentPairHead, words) == 8);
static_assert(offsetof(Boundary, edge) == 0x2c);
static_assert(sizeof(SegmentWall) == 0x24 && offsetof(SegmentWall, meshes) == 0x1c &&
              offsetof(SegmentWall, untouched_14) == 0x14 && offsetof(WallMesh, strips) == 0x10);
static_assert(offsetof(ExtentCurves, coefficients) == 4 && sizeof(ExtentCurves) == 0x54);
static_assert(sizeof(List) == 0x10 && offsetof(List, allocator) == 0x0c &&
              sizeof(ListNode) == 0x0c && offsetof(ListNode, value) == 8);
static_assert(sizeof(Tree) == 0x14 && offsetof(Tree, end) == 4 &&
              sizeof(TreeNode) == 0x1c && offsetof(TreeNode, value) == 0x10 &&
              sizeof(TreeValue) == 0xc && offsetof(TreeValue, payload) == 8);

std::byte node_allocator_token_10057280[0x1c];
volatile std::uint8_t node_allocator_guard_1005726d;

void __cdecl node_allocator_exit_10023f00() {}

void* allocate_node(unsigned long size) {
    void* storage = nullptr;
    return static_cast<int>(::_memAlloc(&storage, size)) != 0 ? storage : nullptr;
}

void erase_list_node(List& list, ListLinks* links) {
    links->previous->next = links->next;
    links->next->previous = links->previous;
    links->next = nullptr;
    links->previous = nullptr;
    ::_memFree(links);
    --list.count;
}

TreeLinks* leftmost(TreeLinks* links) {
    while (links->left) links = links->left;
    return links;
}

TreeLinks* rightmost(TreeLinks* links) {
    while (links->right) links = links->right;
    return links;
}

void rotate_left(TreeLinks* node) {
    auto* const pivot = node->right;
    auto* const parent = node->parent;
    node->right = pivot->left;
    if (node->right) node->right->parent = node;
    pivot->parent = parent;
    (parent->left == node ? parent->left : parent->right) = pivot;
    pivot->left = node;
    node->parent = pivot;
}

void rotate_right(TreeLinks* node) {
    auto* const pivot = node->left;
    auto* const parent = node->parent;
    node->left = pivot->right;
    if (node->left) node->left->parent = node;
    pivot->parent = parent;
    (parent->left == node ? parent->left : parent->right) = pivot;
    pivot->right = node;
    node->parent = pivot;
}

void rebalance(Tree& tree, TreeLinks* node) {
    while (node->parent != &tree.end && node->parent->red == 1) {
        auto* parent = node->parent;
        auto* const grandparent = parent->parent;
        const bool on_left = parent == grandparent->left;
        auto* const uncle = on_left ? grandparent->right : grandparent->left;
        if (uncle && uncle->red == 1) {
            parent->red = 0;
            uncle->red = 0;
            grandparent->red = 1;
            node = grandparent;
        } else {
            if (node == (on_left ? parent->right : parent->left)) {
                node = parent;
                if (on_left) rotate_left(node); else rotate_right(node);
                parent = node->parent;
            }
            parent->red = 0;
            grandparent->red = 1;
            if (on_left) rotate_right(grandparent); else rotate_left(grandparent);
        }
    }
    tree.end.left->red = 0;
}

bool key_less(const double& key, const double& other) {
    std::uint16_t status;
    asm volatile("fldl %1\n\tfcompl %2\n\tfnstsw %%ax" : "=a"(status) : "m"(key), "m"(other));
    return (status & 0x0500u) == 0x0100u;
}

std::uint16_t compare_x87(long double first, long double second) {
    std::uint16_t status;
    asm volatile("fcompp\n\tfnstsw %%ax" : "=a"(status) : "t"(first), "u"(second) : "st", "st(1)");
    return status;
}

bool ordered_greater(long double first, long double second) {
    return (compare_x87(first, second) & 0x4100u) == 0;
}

bool exceeds_tolerance(long double error, float tolerance) {
    const auto order = compare_x87(error, tolerance) & 0x4100u;
    return order == 0 || order == 0x4100u;
}

float round_to_float(long double value) {
    float rounded;
    nr2003::core::binding_store_float(&rounded, value);
    return rounded;
}

long double polynomial(const float* coeff, long double x) {
    return (((x * coeff[0] + coeff[1]) * x + coeff[2]) * x + coeff[3]) * x + coeff[4];
}

struct CurveSample {
    float numerator;
    float denominator;
};

CurveSample sample_curve(long double x, const float* numerator, const float* denominator) {
    return {round_to_float(polynomial(numerator, x)), round_to_float(polynomial(denominator, x))};
}

long double sample_value(CurveSample sample) {
    return (1.0L / sample.denominator) * sample.numerator;
}

// Native stack arguments 3, 5 and 7 are forwarded but never read by the math.
std::uint32_t refine_extent_1001f860(float start, float end, float tolerance, const float* numerator,
                                    const float* denominator, float& max_error) {
    const auto start_numerator = polynomial(numerator, start);
    const auto start_denominator = polynomial(denominator, start);
    const auto end_sample = sample_curve(end, numerator, denominator);
    const auto width = static_cast<long double>(end) - start;
    const auto quarter_sample = sample_curve(width * 0.25L + start, numerator, denominator);
    const auto half_sample = sample_curve(width * 0.5L + start, numerator, denominator);
    const auto three_quarters_sample = sample_curve(width * 0.75L + start, numerator, denominator);
    const auto left = (1.0L / start_denominator) * start_numerator;
    const auto right = sample_value(end_sample);
    const auto rise = right - left;
    const float quarter = round_to_float(__builtin_fabsl((rise * 0.25L + left) - sample_value(quarter_sample)));
    const float half = round_to_float(__builtin_fabsl((rise * 0.5L + left) - sample_value(half_sample)));
    const auto three_quarters = __builtin_fabsl((rise * 0.75L + left) - sample_value(three_quarters_sample));

    auto largest = ordered_greater(half, three_quarters) ? static_cast<long double>(half) : three_quarters;
    if (ordered_greater(quarter, largest)) largest = quarter;
    if (ordered_greater(max_error, largest)) largest = max_error;
    nr2003::core::binding_store_float(&max_error, largest);

    if (!exceeds_tolerance(quarter, tolerance) && !exceeds_tolerance(half, tolerance) &&
        !exceeds_tolerance(three_quarters, tolerance))
        return 1;

    const float middle = round_to_float((static_cast<long double>(start) + end) * 0.5L);
    const auto left_count = refine_extent_1001f860(start, middle, tolerance, numerator, denominator, max_error);
    return left_count + refine_extent_1001f860(middle, end, tolerance, numerator, denominator, max_error);
}

long double wall_edge_sum(const Boundary& boundary, float other_end) {
    const auto& e = boundary.edge;
    return (((static_cast<long double>(e[3]) + e[2]) + e[1]) + e[0]) + e[4] + other_end;
}

} // namespace

extern "C" void __cdecl rendserv_destroy_segment_pair_1001e780(void* object) {
    auto& pair = *static_cast<SegmentPairHead*>(object);
    rendserv_ref_release_10005260(pair.first);
    auto* const second = pair.second;
    pair.first = nullptr;
    rendserv_ref_release_10005260(second);
    pair.second = nullptr;
    for (auto& word : pair.words) word = 0;
}

extern "C" void* __cdecl rendserv_init_segment_wall_1001fb80(
    void* storage, RendservRefCounted* appearance, void* right, void* left) {
    auto* const wall = ::new (storage) SegmentWall;
    wall->appearance = appearance;
    wall->left = static_cast<Boundary*>(left);
    wall->right = static_cast<Boundary*>(right);
    wall->right_extent_not_less = 1;
    wall->word_10 = 0;
    wall->word_18 = 0;
    wall->meshes[0] = wall->meshes[1] = nullptr;
    const auto left_extent = wall_edge_sum(*wall->left, wall->right->edge[4]);
    const auto right_extent = wall_edge_sum(*wall->right, wall->left->edge[4]);
    if ((compare_x87(right_extent, left_extent) & 0x0500u) == 0x0100u)
        wall->right_extent_not_less = 0;
    return wall;
}

extern "C" void __cdecl rendserv_destroy_segment_wall_1001fbf0(void* object) {
    auto& wall = *static_cast<SegmentWall*>(object);
    rendserv_ref_release_10005260(wall.appearance);
    wall.appearance = nullptr;
    wall.right = nullptr;
    wall.left = nullptr;
    for (auto*& mesh : wall.meshes) {
        if (mesh) {
            if (mesh->vertices) ::_memFree(mesh->vertices);
            for (auto*& strip : mesh->strips) {
                if (strip) ::_memFree(strip);
                strip = nullptr;
            }
            mesh->count = 0;
            mesh->vertices = nullptr;
            ::_memFree(mesh);
        }
        mesh = nullptr;
    }
}

extern "C" int __cdecl rendserv_segment_refine_extent_1001fb40(
    void* boundary, float, float tolerance, float* max_error) {
    const auto& curves = static_cast<const ExtentCurves*>(boundary)->coefficients;
    const auto count = refine_extent_1001f860(0.0f, 1.0f, tolerance, curves[1], curves[3], *max_error);
    return static_cast<std::int32_t>(count) >= 63 ? 62 : static_cast<std::int32_t>(count);
}

extern "C" void** __fastcall rendserv_segment_list_end_100233b0(void* object, void*, void** out) {
    *out = &static_cast<List*>(object)->end;
    return out;
}

extern "C" void** __fastcall rendserv_segment_list_erase_100233d0(
    void* object, void*, void** out, void* iterator) {
    auto& list = *static_cast<List*>(object);
    auto* node = static_cast<ListLinks*>(iterator);
    if (node != &list.end && list.count) {
        auto* const next = node->next;
        erase_list_node(list, node);
        node = next;
    }
    *out = node;
    return out;
}

extern "C" void** __fastcall rendserv_segment_list_begin_10023620(void* object, void*, void** out) {
    *out = static_cast<List*>(object)->end.next;
    return out;
}

extern "C" void** __fastcall rendserv_segment_list_insert_10023690(
    void* object, void*, void** out, void* const* before, void* const* value) {
    auto& list = *static_cast<List*>(object);
    if (auto* const storage = allocate_node(sizeof(ListNode))) {
        auto* const position = static_cast<ListLinks*>(*before);
        auto* const node = ::new (storage) ListNode{{position->previous, position}, *value};
        position->previous->next = &node->links;
        position->previous = &node->links;
        ++list.count;
        *out = &node->links;
    } else {
        *out = &list.end;
    }
    return out;
}

extern "C" void** __fastcall rendserv_segment_tree_begin_10023780(void* object, void*, void** out) {
    auto& end = static_cast<Tree*>(object)->end;
    *out = end.left ? leftmost(end.left) : &end;
    return out;
}

extern "C" void** __fastcall rendserv_segment_tree_end_100237e0(void* object, void*, void** out) {
    *out = &static_cast<Tree*>(object)->end;
    return out;
}

extern "C" void* __cdecl rendserv_segment_node_allocator_10023eb0() {
    const auto guard = node_allocator_guard_1005726d;
    if ((guard & 1u) == 0) {
        node_allocator_guard_1005726d = static_cast<std::uint8_t>(guard | 1u);
        rendserv_append_exit_10029169(node_allocator_exit_10023f00);
    }
    return node_allocator_token_10057280;
}

extern "C" void** __fastcall rendserv_segment_tree_insert_10023810(
    void* object, void*, void** out, const void* packed_value) {
    auto& tree = *static_cast<Tree*>(object);
    rendserv_segment_node_allocator_10023eb0();
    auto* const storage = allocate_node(sizeof(TreeNode));
    if (!storage) {
        *out = &tree.end;
        return out;
    }
    auto* const node = ::new (storage) TreeNode;
    node->links = {};
    std::memcpy(&node->value, packed_value, sizeof(TreeValue));
    auto* parent = &tree.end;
    auto** link = &parent->left;
    while (*link) {
        parent = *link;
        const auto& other = reinterpret_cast<TreeNode*>(parent)->value;
        link = key_less(node->value.key, other.key) ? &parent->left : &parent->right;
    }
    node->links.parent = parent;
    *link = &node->links;
    node->links.red = 1;
    rebalance(tree, &node->links);
    ++tree.count;
    *out = &node->links;
    return out;
}

extern "C" void* __fastcall rendserv_segment_tree_initialize_10023c00(void* storage, void*) {
    auto* const tree = ::new (storage) Tree{};
    tree->end.parent = &tree->end;
    return tree;
}

extern "C" void __fastcall rendserv_segment_tree_free_branch_10023c40(void* object, void*, void* branch) {
    auto& tree = *static_cast<Tree*>(object);
    auto* const node = static_cast<TreeLinks*>(branch);
    if (!node) return;
    if (node->left) rendserv_segment_tree_free_branch_10023c40(object, nullptr, node->left);
    node->left = nullptr;
    if (node->right) rendserv_segment_tree_free_branch_10023c40(object, nullptr, node->right);
    node->right = nullptr;
    rendserv_segment_node_allocator_10023eb0();
    ::_memFree(node);
    --tree.count;
}

extern "C" void* __fastcall rendserv_segment_tree_value_10023d40(
    void* storage, void*, const void* key, void* const* payload) {
    auto* const value = ::new (storage) TreeValue;
    std::memcpy(&value->key, key, sizeof(value->key));
    value->payload = *payload;
    return value;
}

extern "C" void __fastcall rendserv_segment_list_clear_10023d70(void* object, void*) {
    auto& list = *static_cast<List*>(object);
    for (auto* node = list.end.next; node != &list.end;) {
        auto* const next = node->next;
        if (list.count) erase_list_node(list, node);
        node = next;
    }
}

extern "C" void* __fastcall rendserv_segment_list_node_10023e80(
    void* storage, void*, void* const* value, void* previous, void* next) {
    return ::new (storage) ListNode{{static_cast<ListLinks*>(previous), static_cast<ListLinks*>(next)}, *value};
}

extern "C" void* __fastcall rendserv_segment_tree_leftmost_1000e480(void* node, void*) {
    return leftmost(static_cast<TreeLinks*>(node));
}

extern "C" void* __fastcall rendserv_segment_tree_rightmost_10023180(void* node, void*) {
    return rightmost(static_cast<TreeLinks*>(node));
}

extern "C" void* __fastcall rendserv_segment_tree_next_10016ea0(void* object, void*) {
    auto* node = static_cast<TreeLinks*>(object);
    if (node->right) return leftmost(node->right);
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

extern "C" void* __fastcall rendserv_segment_tree_previous_10023150(void* object, void*) {
    auto* node = static_cast<TreeLinks*>(object);
    if (node->left) return rightmost(node->left);
    auto* parent = node->parent;
    while (node == parent->left) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}
