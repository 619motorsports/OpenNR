#include "../platform/msvc_alias.h"
#include "rendserv_renderer_state.h"
#include "surface_allocation.h"
#include "runtime/rts.h"

#include <cstdio>
#include <cstring>
#include <new>

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr::graphics {
extern "C" void __cdecl rendserv_pure_call_10029160();
extern "C" void __cdecl rendserv_noop_10004e10();
using ExitCallback = void (__cdecl*)();
extern "C" ExitCallback __cdecl rendserv_append_exit_10029169(ExitCallback);

namespace {
using Word = std::uint32_t;
using Int = std::int32_t;
using Byte = std::uint8_t;
using Table = const void* const*;

struct ImageFrame {
    std::int16_t x, y, width, height, origin_x, origin_y;
};

struct ImagePacket {
    Table volatile table;
    Int references;
    ImageFrame* frames;
    PixelSurface* surface;
    char* name;
    Int frame_count;
};

#pragma pack(push, 1)
struct PixelAsset {
    Table volatile table;
    ServiceRef refs;
    char name[128];
    Word state;
    ImagePacket* packet;
    Byte flag;
};
#pragma pack(pop)

struct TreeLinks {
    Word color;
    TreeLinks* parent;
    TreeLinks* left;
    TreeLinks* right;
};

struct AssetNode {
    TreeLinks links;
    char name[128];
    PixelAsset* asset;
};

NR_ASSERT_LAYOUT_32((sizeof(ImageFrame) == 12 && sizeof(ImagePacket) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(ImagePacket, references) == 4 && offsetof(ImagePacket, surface) == 0xc &&
              offsetof(ImagePacket, name) == 0x10 && offsetof(ImagePacket, frame_count) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(PixelAsset) == 0x95 && offsetof(PixelAsset, refs) == 4 &&
              offsetof(PixelAsset, name) == 0xc && offsetof(PixelAsset, state) == 0x8c &&
              offsetof(PixelAsset, packet) == 0x90 && offsetof(PixelAsset, flag) == 0x94), "");
NR_ASSERT_LAYOUT_32((sizeof(TreeLinks) == 0x10 && sizeof(AssetNode) == 0x94 &&
              offsetof(AssetNode, name) == 0x10 && offsetof(AssetNode, asset) == 0x90), "");

struct AssetCache {
    Word count;
    TreeLinks end;
};
AssetCache cache{0, {0, &cache.end, nullptr, nullptr}};
Byte exit_flags;
Byte node_exit_guard;
volatile Byte packet_exit_guard_100572ff;
std::uint16_t unnamed_image_sequence;

extern const void* const packet_table[1];
extern const void* const asset_ref_table[3];
extern const void* const asset_table[8];
extern const void* const asset_base_ref_table[3];
extern const void* const asset_base_table[8];
extern const void* const asset_root_table[8];

Int signed_word(Word value) { return static_cast<Int>(value); }
Int add(Int a, Int b) { return signed_word(Word(a) + Word(b)); }
Int subtract(Int a, Int b) { return signed_word(Word(a) - Word(b)); }

void* allocate(std::size_t size) {
    void* storage = nullptr;
    return static_cast<int>(::_memAlloc(&storage, size)) != 0 ? storage : nullptr;
}

AssetNode* node_data(TreeLinks* node) { return reinterpret_cast<AssetNode*>(node); }

// 10029540 fills the rest of the fixed key with zeroes after its first NUL.
void copy_name(char (&destination)[128], const char* source) {
    std::size_t i = 0;
    for (; i < sizeof destination; ++i) {
        if ((destination[i] = source[i]) == '\0') break;
    }
    if (i < sizeof destination) std::memset(destination + i + 1, 0, sizeof destination - i - 1);
}

// 10019510 registers the empty node-data destructor on first use.
void register_node_data_exit() {
    if ((node_exit_guard & 1) == 0) {
        node_exit_guard |= 1;
        rendserv_append_exit_10029169(rendserv_noop_10004e10);
    }
}

TreeLinks* find_asset_node(const char (&name)[128]) {
    if (cache.count == 0) return &cache.end;
    TreeLinks* candidate = nullptr;
    for (auto* cursor = cache.end.left; cursor != nullptr;) {
        if (std::strncmp(node_data(cursor)->name, name, sizeof name) < 0) {
            cursor = cursor->right;
        } else {
            candidate = cursor;
            cursor = cursor->left;
        }
    }
    if (candidate != nullptr && std::strncmp(name, node_data(candidate)->name, sizeof name) >= 0)
        return candidate;
    return &cache.end;
}

void rotate_left(TreeLinks& node) {
    auto* next = node.right;
    node.right = next->left;
    if (node.right != nullptr) node.right->parent = &node;
    auto* parent = node.parent;
    next->parent = parent;
    (parent->left == &node ? parent->left : parent->right) = next;
    next->left = &node;
    node.parent = next;
}

void rotate_right(TreeLinks& node) {
    auto* next = node.left;
    node.left = next->right;
    if (node.left != nullptr) node.left->parent = &node;
    auto* parent = node.parent;
    next->parent = parent;
    (parent->left == &node ? parent->left : parent->right) = next;
    next->right = &node;
    node.parent = next;
}

void restore_insert_colors(TreeLinks* node) {
    node->color = 1;
    while (node->parent != &cache.end && node->parent->color == 1) {
        auto* parent = node->parent;
        auto* grandparent = parent->parent;
        const bool left = parent == grandparent->left;
        auto* uncle = left ? grandparent->right : grandparent->left;
        if (uncle != nullptr && uncle->color == 1) {
            parent->color = 0;
            uncle->color = 0;
            grandparent->color = 1;
            node = grandparent;
            continue;
        }
        if (node == (left ? parent->right : parent->left)) {
            node = parent;
            if (left) rotate_left(*node); else rotate_right(*node);
            parent = node->parent;
        }
        parent->color = 0;
        grandparent->color = 1;
        if (left) rotate_right(*grandparent); else rotate_left(*grandparent);
    }
    cache.end.left->color = 0;
}

bool insert_asset_node(const char (&name)[128], PixelAsset* asset) {
    register_node_data_exit();
    void* storage = allocate(sizeof(AssetNode));
    if (storage == nullptr) return false;
    auto* node = ::new (storage) AssetNode;
    node->links = {0, nullptr, nullptr, nullptr};
    std::memcpy(node->name, name, sizeof node->name);
    node->asset = asset;
    auto* parent = &cache.end;
    bool left = true;
    for (auto* cursor = cache.end.left; cursor != nullptr;) {
        parent = cursor;
        left = std::strncmp(name, node_data(cursor)->name, sizeof name) < 0;
        cursor = left ? cursor->left : cursor->right;
    }
    node->links.parent = parent;
    (left ? parent->left : parent->right) = &node->links;
    restore_insert_colors(&node->links);
    ++cache.count;
    return true;
}

void erase_asset_node(TreeLinks* node) {
    --cache.count;
    reinterpret_cast<RBNodeBase*>(&cache.end)->Remove(reinterpret_cast<RBNodeBase*>(node));
    node->left = node->right = node->parent = nullptr;
    register_node_data_exit();
    ::_memFree(node);
}

// Exit clears the cache nodes only. The entries are weak pointers.
void clear_branch(TreeLinks* node) {
    if (node == nullptr) return;
    clear_branch(node->left);
    node->left = nullptr;
    clear_branch(node->right);
    node->right = nullptr;
    register_node_data_exit();
    ::_memFree(node);
    --cache.count;
}

void __cdecl clear_cache_10017d10() {
    if ((exit_flags & 1) != 0) return;
    exit_flags |= 1;
    if (auto* root = cache.end.left) {
        clear_branch(root->left);
        root->left = nullptr;
        clear_branch(root->right);
        root->right = nullptr;
        register_node_data_exit();
        ::_memFree(root);
    }
    cache.end.left = nullptr;
    cache.count = 0;
}

ImagePacket* __fastcall delete_packet_100190a0(ImagePacket* packet, void*, Word flags) {
    packet->table = packet_table;
    if (packet->frames != nullptr) ::_memFree(packet->frames);
    packet->frames = nullptr;
    if (packet->surface != nullptr) release_surface(packet->surface);
    packet->surface = nullptr;
    if (packet->name != nullptr) ::_memFree(packet->name);
    packet->name = nullptr;
    packet->frame_count = 0;
    if ((flags & 1) != 0) ::_memFree(packet);
    return packet;
}

const void* const packet_table[] = {reinterpret_cast<const void*>(&delete_packet_100190a0)};

void release_packet(ImagePacket* packet) {
    packet->references = subtract(packet->references, 1);
    if (packet->references <= 0) {
        using Delete = void (__thiscall*)(ImagePacket*, Word);
        reinterpret_cast<Delete>(const_cast<void*>(packet->table[0]))(packet, 1);
    }
}

Int assign_packet_10019960(ImagePacket& packet, PixelSurface* surface,
                            Int count, ImageFrame* frames) {
    if (packet.surface != nullptr || packet.frame_count > 0 || count < 1 || surface == nullptr)
        return 0;
    packet.surface = surface;
    packet.frame_count = count;
    packet.name = static_cast<char*>(allocate(16));
    if (packet.name == nullptr) return 0;
    const auto id = unnamed_image_sequence++;
    const auto cycles = static_cast<unsigned>(::rdtsc());
    std::snprintf(packet.name, 16, "%08x_%u", cycles, static_cast<unsigned>(id));
    packet.frames = frames;
    return 1;
}

PixelAsset* asset_from_ref(ServiceRef* refs) {
    return reinterpret_cast<PixelAsset*>(reinterpret_cast<std::byte*>(refs) - 4);
}

void __fastcall retain_asset_10004c60(PixelAsset* asset) {
    rendserv_service_ref_retain_100050f0(&asset->refs);
}

bool __fastcall release_asset_10004c70(PixelAsset* asset) {
    return rendserv_service_ref_release_10005100(&asset->refs);
}

void __fastcall retain_asset_secondary_10027d90(ServiceRef* refs) {
    rendserv_service_ref_retain_100050f0(refs);
}

bool __fastcall release_asset_secondary_10027da0(ServiceRef* refs) {
    return rendserv_service_ref_release_10005100(refs);
}

void destroy_asset_base_100180c0(PixelAsset* asset) {
    asset->table = asset_base_table;
    asset->refs.table = asset_base_ref_table;
    if (cache.count != 0) {
        auto* node = find_asset_node(asset->name);
        if (node != &cache.end && cache.count != 0) erase_asset_node(node);
    }
    asset->state = 0;
    asset->refs.table = rendserv_ref_base_10034430;
}

PixelAsset* __fastcall delete_asset_base_10019130(ServiceRef* refs, void*, Word flags) {
    auto* asset = asset_from_ref(refs);
    destroy_asset_base_100180c0(asset);
    if ((flags & 1) != 0 && asset != nullptr) ::_memFree(asset);
    return asset;
}

PixelAsset* __fastcall delete_asset_10019160(ServiceRef* refs, void*, Word flags) {
    auto* asset = asset_from_ref(refs);
    asset->table = asset_table;
    asset->refs.table = asset_ref_table;
    if (asset->packet != nullptr) release_packet(asset->packet);
    asset->packet = nullptr;
    destroy_asset_base_100180c0(asset);
    if ((flags & 1) != 0 && asset != nullptr) ::_memFree(asset);
    return asset;
}

Int __fastcall attach_packet_10018190(PixelAsset* asset, void*, ImagePacket* packet) {
    asset->packet = packet;
    packet->references = add(packet->references, 1);
    return 1;
}

Word __fastcall get_asset_state_100180b0(const PixelAsset* asset) { return asset->state; }

Int __fastcall get_frame_width_10018ff0(const PixelAsset* asset, void*, Int index) {
    return asset->packet->frames[index].width;
}

Int __fastcall get_frame_height_10019010(const PixelAsset* asset, void*, Int index) {
    return asset->packet->frames[index].height;
}

Int __fastcall set_asset_base_pixels_10019120(PixelAsset*, void*, Int, Int, Int, Int, Int, const Byte*) {
    return 0;
}

Int __fastcall write_asset_pixels_100181b0(PixelAsset* asset, void*, Int x, Int y,
    Int width, Int height, Int row_bytes, const Byte* input) {
    auto* surface = asset->packet->surface;
    const auto end_x = add(x, width);
    const auto end_y = add(y, height);
    for (; y < end_y; ++y, input += row_bytes) {
        auto* source = input;
        for (auto column = x; column < end_x; ++column, source += 4) {
            Word color;
            std::memcpy(&color, source, sizeof color);
            surface->write_color(color, column, y);
        }
    }
    return 1;
}

struct DrawArea {
    Int source_x, source_y;
    Int x, y, width, height;
};

const RendservGdiSurface* draw_target() {
    auto* renderer = rendserv_active_renderer_10042244;
    using Select = void* (__thiscall*)(RendservRenderer*);
    auto* selection = static_cast<GdiSelection*>(
        reinterpret_cast<Select>(const_cast<void*>(renderer->table[132]))(renderer));
    return selection != nullptr ? selection->surface : nullptr;
}

void clip_draw_area(DrawArea& draw, const RendservGdiSurface& target) {
    Int left = 0, top = 0, right = target.width, bottom = target.height;
    auto* renderer = rendserv_active_renderer_10042244;
    if (renderer->flag_5d != 0) {
        const auto x = signed_word(renderer->word_4d);
        const auto y = signed_word(renderer->word_51);
        const auto end_x = add(x, signed_word(renderer->word_55));
        const auto end_y = add(y, signed_word(renderer->word_59));
        if (x > left) left = x;
        if (y > top) top = y;
        if (end_x < right) right = end_x;
        if (end_y < bottom) bottom = end_y;
    }
    if (draw.x < left) {
        const auto skipped = subtract(left, draw.x);
        draw.source_x = add(draw.source_x, skipped);
        draw.width = subtract(draw.width, skipped);
        draw.x = left;
    }
    if (right < add(draw.x, draw.width)) draw.width = subtract(right, draw.x);
    if (draw.y < top) {
        const auto skipped = subtract(top, draw.y);
        draw.source_y = add(draw.source_y, skipped);
        draw.height = subtract(draw.height, skipped);
        draw.y = top;
    }
    if (bottom < add(draw.y, draw.height)) draw.height = subtract(bottom, draw.y);
}

Int truncate_x87(long double value) {
    // The native helper truncates to a signed 64-bit integer and callers keep EAX.
    if (!(value >= -0x1p63L && value < 0x1p63L)) return 0;
    return signed_word(static_cast<Word>(static_cast<std::int64_t>(value)));
}

void blend_pixel(Byte* destination, const Byte* source, Word tint, unsigned low, unsigned high) {
    const unsigned alpha = source[3];
    if (alpha <= low) return;
    for (unsigned channel = 0; channel < 3; ++channel, tint >>= 8) {
        const unsigned product = (tint & 0xff) * source[channel];
        destination[channel] = static_cast<Byte>(alpha >= high ? product >> 8 :
            (product * alpha >> 16) + (destination[channel] * (255 - alpha) >> 8));
    }
}

const ImageFrame* draw_frame(const PixelAsset* asset, Int index) {
    return reinterpret_cast<const ImageFrame*>(reinterpret_cast<std::uintptr_t>(asset->packet->frames)
        + Word(index) * sizeof(ImageFrame));
}

void draw_pixels(const PixelAsset* asset, Int index, float x, float y, Word tint,
    float scale_x, float scale_y, Word flags, Int override_width, bool scaled) {
    const auto* frame = draw_frame(asset, index);
    if (frame == nullptr) return;
    const auto* target = draw_target();
    if (target == nullptr) return;

    const auto origin_x = scaled
        ? truncate_x87(frame->origin_x * static_cast<long double>(scale_x)) : frame->origin_x;
    const auto origin_y = scaled
        ? truncate_x87(frame->origin_y * static_cast<long double>(scale_y)) : frame->origin_y;
    DrawArea draw{frame->x, frame->y, subtract(truncate_x87(x), origin_x),
        subtract(truncate_x87(y), origin_y),
        scaled ? truncate_x87(frame->width * static_cast<long double>(scale_x)) : frame->width,
        scaled ? truncate_x87(frame->height * static_cast<long double>(scale_y)) : frame->height};
    if ((flags & 4) != 0) draw.width = override_width;
    clip_draw_area(draw, *target);
    if (draw.width <= 0 || draw.height <= 0) return;

    const auto* source = asset->packet->surface;
    auto* output = reinterpret_cast<Byte*>(reinterpret_cast<std::uintptr_t>(target->pixels) +
        Word(draw.y) * Word(target->row_bytes) + Word(draw.x) * 3);
    const Word step_x = scaled ? Word(truncate_x87(65536.0L / scale_x)) : 1;
    const Word step_y = scaled ? Word(truncate_x87(65536.0L / scale_y)) : 1;
    const unsigned shift = scaled ? 16 : 0;
    const unsigned low = scaled ? 0x31 : 0x1f;
    const unsigned high = scaled ? 0xc9 : 0xe1;
    const auto start_x = scaled ? draw.x : draw.source_x;
    const auto stop_x = add(start_x, draw.width);
    const Int end_y = scaled ? add(draw.y, draw.height) : add(draw.source_y, draw.height);
    Int row = scaled ? draw.y : draw.source_y;
    Word sample_y = Word(draw.source_y) << shift;
    for (; row < end_y; ++row, sample_y += step_y, output += target->row_bytes) {
        auto* destination = output;
        Word sample_x = Word(draw.source_x) << shift;
        for (auto column = start_x; column < stop_x; ++column, sample_x += step_x, destination += 3) {
            Byte color[4];
            source->read_color(color, signed_word(sample_x >> shift) % frame->width,
                                      signed_word(sample_y >> shift));
            blend_pixel(destination, color, tint, low, high);
        }
    }
}

void __fastcall draw_asset_10018420(const PixelAsset* asset, void*, Int index,
    float x, float y, Word tint, float scale_x, float scale_y, Word, Word flags,
    Word, Int override_width, Word) {
    if (asset->packet == nullptr) return;
    constexpr float low = 0x1.ff7ceep-1f; // 0x3f7fbe77
    constexpr float high = 0x1.00418ap+0f; // 0x3f8020c5
    const bool scaled = scale_x < low || scale_x > high || scale_y < low || scale_y > high;
    draw_pixels(asset, index, x, y, tint, scale_x, scale_y, flags, override_width, scaled);
}

const void* const asset_ref_table[] = {
    reinterpret_cast<const void*>(&retain_asset_secondary_10027d90),
    reinterpret_cast<const void*>(&release_asset_secondary_10027da0),
    reinterpret_cast<const void*>(&delete_asset_10019160),
};
const void* const asset_table[] = {
    reinterpret_cast<const void*>(&retain_asset_10004c60),
    reinterpret_cast<const void*>(&release_asset_10004c70),
    reinterpret_cast<const void*>(&draw_asset_10018420),
    reinterpret_cast<const void*>(&get_frame_width_10018ff0),
    reinterpret_cast<const void*>(&get_frame_height_10019010),
    reinterpret_cast<const void*>(&get_asset_state_100180b0),
    reinterpret_cast<const void*>(&write_asset_pixels_100181b0),
    reinterpret_cast<const void*>(&attach_packet_10018190),
};
const void* const asset_base_ref_table[] = {
    reinterpret_cast<const void*>(&retain_asset_secondary_10027d90),
    reinterpret_cast<const void*>(&release_asset_secondary_10027da0),
    reinterpret_cast<const void*>(&delete_asset_base_10019130),
};
const void* const asset_base_table[] = {
    reinterpret_cast<const void*>(&retain_asset_10004c60),
    reinterpret_cast<const void*>(&release_asset_10004c70),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&get_asset_state_100180b0),
    reinterpret_cast<const void*>(&set_asset_base_pixels_10019120),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
};
const void* const asset_root_table[] = {
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
};

// The second native stack word selects no behavior in 10017F40.
PixelAsset* __cdecl open_asset_10017f40(ImagePacket* packet, Word) {
    char name[128];
    copy_name(name, packet->name);
    if (auto* node = find_asset_node(name); node != &cache.end) {
        auto* asset = node_data(node)->asset;
        using Retain = void (__thiscall*)(PixelAsset*);
        reinterpret_cast<Retain>(const_cast<void*>(asset->table[0]))(asset);
        return asset;
    }

    void* storage = allocate(sizeof(PixelAsset));
    if (storage == nullptr) return nullptr;
    auto* asset = ::new (storage) PixelAsset;
    asset->table = asset_root_table;
    asset->refs.count = 1;
    asset->refs.table = rendserv_ref_base_10034430;
    std::memcpy(asset->name, name, sizeof asset->name);
    asset->state = 0;
    asset->table = asset_base_table;
    asset->refs.table = asset_base_ref_table;
    asset->packet = nullptr;
    asset->flag = 0;
    asset->table = asset_table;
    asset->refs.table = asset_ref_table;
    using Attach = Int (__thiscall*)(PixelAsset*, ImagePacket*);
    if (reinterpret_cast<Attach>(const_cast<void*>(asset->table[7]))(asset, packet) == 1 &&
        insert_asset_node(name, asset)) {
        return asset;
    }
    using Release = void (__thiscall*)(PixelAsset*);
    reinterpret_cast<Release>(const_cast<void*>(asset->table[1]))(asset);
    return nullptr;
}

Word open_and_notify(RendservRenderer* renderer, void** output, void* packet, Word selector) {
    void* volatile* const published = output;
    *published = open_asset_10017f40(static_cast<ImagePacket*>(packet), selector);
    rendserv_notify_active_100061c0(renderer);
    return *published != nullptr;
}
} // namespace

extern "C" void __cdecl rendserv_pixel_assets_init_10017cc0() {
    cache = {0, {0, &cache.end, nullptr, nullptr}};
    rendserv_append_exit_10029169(clear_cache_10017d10);
}

extern "C" void __cdecl rendserv_pixel_packet_init_10019070() {
    const auto before = packet_exit_guard_100572ff;
    if (!(before & 1)) packet_exit_guard_100572ff = static_cast<Byte>(before | 1);
    rendserv_append_exit_10029169(rendserv_noop_10004e10);
}

extern "C" Word __fastcall rendserv_open_pixel_asset_10017da0(
    RendservRenderer* renderer, void*, void** output, void* packet) {
    return open_and_notify(renderer, output, packet, 0);
}

extern "C" Word __fastcall rendserv_open_pixel_asset_10017f10(
    RendservRenderer* renderer, void*, void** output, void* packet) {
    return open_and_notify(renderer, output, packet, 1);
}

extern "C" Word __fastcall rendserv_create_pixel_asset_10017dd0(
    RendservRenderer* renderer, void*, Int width, Int height, void*, void* output) {
    PixelSurface* surface = nullptr;
    if (!create_surface(&surface, 7, width, height)) return 0;

    void* packet_storage = allocate(sizeof(ImagePacket));
    auto* packet = packet_storage != nullptr ? ::new (packet_storage) ImagePacket{
        packet_table, 1, nullptr, nullptr, nullptr, 0} : nullptr;
    void* frame_storage = allocate(sizeof(ImageFrame));
    auto* frame = frame_storage != nullptr ? ::new (frame_storage) ImageFrame : nullptr;
    if (packet != nullptr && frame != nullptr) {
        *frame = {0, 0, static_cast<std::int16_t>(surface->width),
                       static_cast<std::int16_t>(surface->height), 0, 0};
        if (assign_packet_10019960(*packet, surface, 1, frame) != 0) {
            using Open = Word (__thiscall*)(RendservRenderer*, void*, ImagePacket*);
            auto open = reinterpret_cast<Open>(const_cast<void*>(renderer->table[68]));
            const auto opened = open(renderer, output, packet);
            release_packet(packet);
            if (opened == 1) return 1;
            // Native code clears this local after the transfer and still calls its unchecked release.
            release_surface(nullptr);
            return 0;
        }
    }
    if (packet != nullptr) release_packet(packet);
    if (frame != nullptr) ::_memFree(frame);
    release_surface(surface);
    return 0;
}
} // namespace nr::graphics
