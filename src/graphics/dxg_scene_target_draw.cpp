#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"

#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {

using Byte = std::uint8_t;
using Word = std::uint32_t;

struct DxgTraversalLink;
struct DxgTraversalQueue;

extern void* volatile dxg_scene_view_100c589c;
extern void* volatile dxg_active_appearance_100b6bd8;
extern volatile Word dxg_appearance_pass_100aac9c;
extern volatile Word dxg_traversal_pass_100c58b4;
extern volatile Byte dxg_traversal_pass_flag_100c58b8;
Byte* volatile dxg_shadow_batch_head_100c3228;

std::int32_t __fastcall get_dxg_transform_1000bc40(DxgRenderer*, void*, Word, float*);
std::int32_t __fastcall set_dxg_transform_1000bcba(DxgRenderer*, void*, Word, const float*);
DxgTraversalLink* __fastcall dxg_traversal_leftmost_10013ca0(DxgTraversalLink*);
void __cdecl dxg_traversal_finish_lighting_10054e50();
void __fastcall dxg_traversal_select_lighting_1005cd00(Byte*, void*, const Byte*);
Byte __fastcall dxg_traversal_render_shadow_tile_1000cfa4(DxgRenderer*, void*, Byte*, Byte*, Byte*);
std::int32_t __fastcall dxg_traversal_shadow_records_100273f0(Byte*, void*, Byte*, Word, Word, Byte***);
void __fastcall dxg_traversal_draw_item_10051610(Byte*, void*, Byte);
void __fastcall dxg_traversal_draw_item_10051790(Byte*, void*, Byte);

namespace {

constexpr unsigned packet_offset = 0x4b0;
constexpr unsigned packet_size = 0x5a;
constexpr unsigned tile_valid = 0x58;

// Native packets and scene objects include unaligned fields.
template<class T> T read(const void* address, unsigned offset = 0) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(address) + offset, sizeof value);
    return value;
}

template<class T> void store(void* address, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(address) + offset, &value, sizeof value);
}

template<class... Args>
void invoke(void* object, unsigned slot, Args... args) {
    using Method = void (__thiscall*)(void*, Args...);
    read<Method>(read<const Byte*>(object), slot)(object, args...);
}

struct Direction {
    float x, y, z;
};

// 10055600. Store the first two axes as floats before deriving the third.
void write_light_basis(Byte* packet, Direction light) {
    store(packet, 0x4c, light.z);
    store(packet, 0x34, light.x);
    store(packet, 0x40, light.y);
    const auto length = __builtin_sqrtl(static_cast<long double>(light.x) * light.x +
                                        static_cast<long double>(light.y) * light.y);
    constexpr double minimum_length = 1e-5;
    float right_x = 0.f;
    float right_y = 1.f;
    if (!(length < minimum_length)) {
        const auto inverse = 1.L / length;
        right_x = static_cast<float>(-(inverse * light.y));
        right_y = static_cast<float>(inverse * light.x);
    }
    store(packet, 0x38, right_x);
    store(packet, 0x44, right_y);
    store(packet, 0x50, 0.f);

    // Keep the zero products: they participate in signed-zero and NaN propagation.
    constexpr long double zero = 0.L;
    store(packet, 0x3c, static_cast<float>(light.y * zero - static_cast<long double>(right_y) * light.z));
    store(packet, 0x48, static_cast<float>(static_cast<long double>(right_x) * light.z - light.x * zero));
    store(packet, 0x54, static_cast<float>(static_cast<long double>(right_y) * light.x -
                                          static_cast<long double>(right_x) * light.y));
}

Direction item_light(const Byte* item) {
    return {-read<float>(item, 0x54), -read<float>(item, 0x58), -read<float>(item, 0x5c)};
}

void reset_appearance() {
    dxg_appearance_pass_100aac9c = 0xffffffffu;
    dxg_active_appearance_100b6bd8 = nullptr;
}

void finish_lighting(Byte lighting) {
    if (lighting) {
        dxg_traversal_finish_lighting_10054e50();
        reset_appearance();
    }
    dxg_traversal_pass_100c58b4 = 0;
    dxg_traversal_pass_flag_100c58b8 = 0;
}

// 1004D060. Unlink the records and reset each owner's pending chain.
void clear_shadow_batches() {
    for (auto* owner = dxg_shadow_batch_head_100c3228; owner; owner = read<Byte*>(owner, 0x4c)) {
        for (auto* record = read<Byte*>(owner, 0x44); record;) {
            auto* const next = read<Byte*>(record, 0x20);
            store<Byte*>(record, 0x20, nullptr);
            record = next;
        }
        store<Byte*>(owner, 0x44, nullptr);
        store<Byte*>(owner, 0x48, nullptr);
    }
    dxg_shadow_batch_head_100c3228 = nullptr;
}

unsigned shadow_record_mode(const DxgRenderer* renderer) {
    const auto mode = read<Word>(renderer, 0x9d9a);
    if (mode == 1 && (read<Byte>(renderer, 0x9d9e) & 4)) return 1;
    return mode == 2 ? 2 : 0;
}

// 100578E0 and 10057930 differ only in the record callback and its pass byte.
void draw_shadow_records(Byte* scene, Byte* item, unsigned mode) {
    if (!mode || !item) return;
    auto* const provider = read<Byte*>(scene, 0x10);
    if (!provider) return;
    Byte** records = nullptr;
    const auto count = dxg_traversal_shadow_records_100273f0(item, nullptr, provider, 2, 2, &records);
    dxg_shadow_batch_head_100c3228 = nullptr; // 1004D050
    if (mode == 1) {
        for (std::int32_t i = 0; i < count; ++i) dxg_traversal_draw_item_10051610(records[i], nullptr, 1);
    } else {
        for (std::int32_t i = 0; i < count; ++i) dxg_traversal_draw_item_10051790(records[i], nullptr, 2);
    }
}

// The existing caller carries the native 32-bit tile indices in pointer slots.
NR_ASSERT_LAYOUT_32((sizeof(Byte*) == sizeof(Word)), "");
void write_tile_rect(Byte* packet, Word tile_size, Byte** column, Byte** row) {
    store(packet, 4, read<Word>(column) * tile_size);
    store(packet, 8, read<Word>(row) * tile_size);
    store(packet, 0xc, tile_size);
    store(packet, 0x10, tile_size);
}

void advance_tile(Byte** column, Byte** row, Word columns) {
    const Word next = read<Word>(column) + 1;
    store(column, 0, next);
    if (next == columns) {
        store(column, 0, Word{0});
        store(row, 0, read<Word>(row) + 1);
    }
}

DxgTraversalLink* next_in_queue(DxgTraversalLink* node) {
    if (auto* right = read<DxgTraversalLink*>(node, 0xc)) {
        while (auto* left = read<DxgTraversalLink*>(right, 8)) right = left;
        return right;
    }
    auto* parent = read<DxgTraversalLink*>(node, 4);
    while (node == read<DxgTraversalLink*>(parent, 0xc)) {
        node = parent;
        parent = read<DxgTraversalLink*>(parent, 4);
    }
    return parent;
}

} // namespace

// 10055B50. The primary item uses its own packet and only consumes a tile on success.
void __fastcall dxg_traversal_target_primary_10055b50(Byte* scene, void*, Byte lighting, float* light,
                                                      Byte** column, Byte** row) {
    auto* renderer = dxg_active_renderer_100b5aa0;
    const auto tile_size = read<Word>(renderer, 0x9db3);
    const auto columns = read<Word>(renderer, 0x9dab) / tile_size;
    auto* const packet = read<Byte*>(scene, 0x14) + packet_offset;
    packet[tile_valid] = 0;
    const auto rows = read<Word>(renderer, 0x9daf) / tile_size;
    if (read<Word>(row) >= rows) return;

    float projection[16];
    get_dxg_transform_1000bc40(renderer, nullptr, 3, projection);
    invoke(dxg_scene_view_100c589c, 0x48, 0.2f, 120000.f);
    renderer = dxg_active_renderer_100b5aa0;
    reset_appearance();
    const auto mode = shadow_record_mode(renderer);
    if (lighting) {
        write_light_basis(packet, read<Direction>(light));
    } else {
        dxg_traversal_select_lighting_1005cd00(scene, nullptr, read<Byte*>(scene, 0x14));
        write_light_basis(packet, item_light(read<Byte*>(scene, 0x14)));
    }
    dxg_traversal_pass_flag_100c58b8 = 0;
    dxg_traversal_pass_100c58b4 = 1;
    if (mode) draw_shadow_records(scene, read<Byte*>(scene, 0x14), mode);

    write_tile_rect(packet, tile_size, column, row);
    if (dxg_traversal_render_shadow_tile_1000cfa4(dxg_active_renderer_100b5aa0, nullptr,
                                                  read<Byte*>(scene, 0x14), scene, packet)) {
        packet[tile_valid] = 1;
        advance_tile(column, row, columns);
    }
    if (mode) clear_shadow_batches();
    finish_lighting(lighting);
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 3, projection);
}

// 100557C0. The queue reuses one scratch packet and consumes a tile on every attempt.
void __fastcall dxg_traversal_target_queue_100557c0(Byte* scene, void*, DxgTraversalQueue* queue,
                                                     Byte lighting, float* light, Byte** column, Byte** row) {
    auto* const end = reinterpret_cast<DxgTraversalLink*>(reinterpret_cast<Byte*>(queue) + 4);
    auto* const root = read<DxgTraversalLink*>(end, 8);
    auto* node = root ? dxg_traversal_leftmost_10013ca0(root) : end;
    if (node == end) return;

    alignas(4) Byte packet[packet_size];
    if (lighting) write_light_basis(packet, read<Direction>(light));
    auto* const renderer = dxg_active_renderer_100b5aa0;
    dxg_traversal_pass_flag_100c58b8 = 0;
    dxg_traversal_pass_100c58b4 = 1;
    const auto mode = shadow_record_mode(renderer);
    const auto tile_size = read<Word>(renderer, 0x9db3);
    const auto columns = read<Word>(renderer, 0x9dab) / tile_size;
    const auto rows = read<Word>(renderer, 0x9daf) / tile_size;
    for (; read<Word>(row) < rows && node != end; node = next_in_queue(node)) {
        auto* const item = read<Byte*>(node, 0x10);
        if (!item[0x50a]) continue;
        auto* const item_packet = item + packet_offset;
        item_packet[tile_valid] = 0;
        if (!lighting) write_light_basis(packet, item_light(item));
        if (mode) draw_shadow_records(scene, item, mode);

        write_tile_rect(packet, tile_size, column, row);
        if (dxg_traversal_render_shadow_tile_1000cfa4(dxg_active_renderer_100b5aa0, nullptr, item, scene, packet)) {
            std::memcpy(item_packet, packet, packet_size);
            item_packet[tile_valid] = 1;
        }
        advance_tile(column, row, columns);
        if (mode) clear_shadow_batches();
        invoke(dxg_active_renderer_100b5aa0, 0x158, Word{0});
    }
    finish_lighting(lighting);
    for (; node != end; node = next_in_queue(node)) read<Byte*>(node, 0x10)[0x508] = 0;
}

} // namespace nr::graphics
