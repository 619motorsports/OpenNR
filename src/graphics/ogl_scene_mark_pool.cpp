#include "../platform/msvc_alias.h"
#include "ogl_renderer_module.h"

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
NR_ASSERT_LAYOUT_32((sizeof(void*) == sizeof(Word)), "");

constexpr Word ring_size = 0x1000;
constexpr Word ring_mask = ring_size - 1;
constexpr Word positions = 0x4000;
constexpr Word intensities = 0x18000;
constexpr Word groups = 0x28a04;
constexpr Word active = 0x28e04;
constexpr Word oldest = active + 4;
constexpr Word free_head = 0x28e0c;
constexpr Word cursor = 0x28e10;
constexpr Word group = 0x24;
constexpr Word retired = 0x2c;
constexpr Word count = 0x30;
constexpr Word indices = 0x34;

// The aging cadence belongs to the renderer, not to an individual scene.
Word mark_aging_counter;

Word index_offset(Word index) { return indices + index * 4; }
Word position_offset(Word index) { return positions + index * 12; }
Word group_offset(Word key) { return groups + key * 4; }

// 1000DB20: clear just the still-live suffix of the owner's index list.
void __fastcall clear_live_indices(void* owner, void*, void* pool) {
    const auto end = ogl_module_field<Word>(owner, count);
    for (auto i = ogl_module_field<Word>(owner, retired); i < end; ++i) {
        const auto index = ogl_module_field<Word>(owner, index_offset(i));
        ogl_module_store(pool, index * 4, Word{0});
    }
}

// 1000DB50: the caller retires the entire owner when fewer than four remain.
bool __fastcall retire_index(void* owner, void*, Word index, void* pool) {
    ogl_module_store(pool, index * 4, Word{0});
    const auto next = ogl_module_field<Word>(owner, retired) + 1;
    ogl_module_store(owner, retired, next);
    return ogl_module_field<Word>(owner, count) - next < 4;
}

// 1000DB80
void __fastcall recycle_owner(void* pool, void*, void* owner) {
    clear_live_indices(owner, nullptr, pool);
    const auto slot = group_offset(ogl_module_field<Word>(owner, group));
    if (ogl_module_field<void*>(pool, slot) == owner)
        ogl_module_store(pool, slot, Word{0});

    auto* const previous = ogl_module_field<void*>(owner, 4);
    ogl_module_store(previous, 0, ogl_module_field<void*>(owner, 0));
    auto* const next = ogl_module_field<void*>(owner, 0);
    ogl_module_store(next, 4, ogl_module_field<void*>(owner, 4));

    auto* const free = ogl_module_field<void*>(pool, free_head);
    ogl_module_store(pool, free_head, owner);
    ogl_module_store(owner, retired, Word{0});
    ogl_module_store(owner, count, Word{0});
    ogl_module_store(owner, 0x20, Byte{0});
    ogl_module_store(owner, 0, free);
    ogl_module_store(owner, 4, Word{0});
}

// 1000DBE0: return the original cursor, not the wrapped ring index.
Word __fastcall reserve_indices(void* pool, void*, std::int32_t amount) {
    const auto start = ogl_module_field<Word>(pool, cursor);
    for (; amount > 0; --amount) {
        const auto current = ogl_module_field<Word>(pool, cursor);
        if (current >= ring_size) {
            const auto index = current & ring_mask;
            auto* const owner = ogl_module_field<void*>(pool, index * 4);
            if (owner && retire_index(owner, nullptr, index, pool))
                recycle_owner(pool, nullptr, owner);

            if ((++mark_aging_counter & 0xf) == 0) {
                for (Word ahead = 1; ahead <= 0x100; ++ahead) {
                    const auto offset = intensities + ((current + ahead) & ring_mask);
                    const auto intensity = ogl_module_field<Byte>(pool, offset);
                    ogl_module_store(pool, offset, static_cast<Byte>(intensity < 0x10 ? 0 : intensity - 0x10));
                }
            }
        }
        ogl_module_store(pool, cursor, current + 1);
    }
    return start;
}

void copy_position(void* pool, Word index, const void* record, Word source) {
    const auto dest = position_offset(index);
    ogl_module_store(pool, dest, ogl_module_field<Word>(record, source));
    ogl_module_store(pool, dest + 4, ogl_module_field<Word>(record, source + 4));
    ogl_module_store(pool, dest + 8, ogl_module_field<Word>(record, source + 8));
}

void append_vertex(void* owner, void* pool, Word index, const void* record, Word source, Word intensity) {
    const auto size = ogl_module_field<Word>(owner, count);
    ogl_module_store(owner, index_offset(size), index);
    ogl_module_store(pool, index * 4, owner);
    ogl_module_store(pool, intensities + index, ogl_module_field<Byte>(record, intensity));
    ogl_module_store(owner, count, size + 1);
    copy_position(pool, index, record, source);
}

// x87 loads quiet a signaling NaN before storing an initial bound.
Word bound_word(Word bits) {
    if ((bits & 0x7fffffff) > 0x7f800000) bits |= 0x00400000;
    return bits;
}

void update_bound_axis(void* owner, Word axis, Word bits, bool initialized) {
    const auto upper = 0x14 + axis * 4;
    const auto lower = 0x08 + axis * 4;
    if (!initialized) {
        const auto initial = bound_word(bits);
        ogl_module_store(owner, upper, initial);
        ogl_module_store(owner, lower, initial);
        return;
    }
    const auto value = ogl_module_field<float>(&bits, 0);
    if (value > ogl_module_field<float>(owner, upper)) ogl_module_store(owner, upper, bits);
    if (value < ogl_module_field<float>(owner, lower)) ogl_module_store(owner, lower, bits);
}

void expand_bounds(void* owner, const void* record, Word source) {
    const auto z = ogl_module_field<Word>(record, source + 8);
    const auto y = ogl_module_field<Word>(record, source + 4);
    const auto x = ogl_module_field<Word>(record, source);
    const bool initialized = ogl_module_field<Byte>(owner, 0x20) != 0;
    update_bound_axis(owner, 0, x, initialized);
    if (!initialized) ogl_module_store(owner, 0x20, Byte{1});
    update_bound_axis(owner, 1, y, initialized);
    update_bound_axis(owner, 2, z, initialized);
}

// 1000D3F0: the join checks only ordered X/Y equality, not Z or intensity.
bool __fastcall try_extend_owner(void* owner, void*, const void* record, void* pool) {
    const auto size = ogl_module_field<Word>(owner, count);
    if (size + 2 > 0x50) return false;
    const auto last = position_offset(ogl_module_field<Word>(owner, index_offset(size - 1)));
    if (!(ogl_module_field<float>(pool, last) == ogl_module_field<float>(record, 0x0c)) ||
        !(ogl_module_field<float>(pool, last + 4) == ogl_module_field<float>(record, 0x10)))
        return false;

    const auto start = reserve_indices(pool, nullptr, 2);
    append_vertex(owner, pool, start & ring_mask, record, 0x24, 0x33);
    append_vertex(owner, pool, (start + 1) & ring_mask, record, 0x18, 0x32);
    expand_bounds(owner, record, 0x24);
    expand_bounds(owner, record, 0x18);
    return true;
}

// 1000D600
void __fastcall start_owner(void* owner, void*, const void* record, void* pool) {
    const auto start = reserve_indices(pool, nullptr, 4);
    append_vertex(owner, pool, start & ring_mask, record, 0x00, 0x30);
    append_vertex(owner, pool, (start + 1) & ring_mask, record, 0x0c, 0x31);
    append_vertex(owner, pool, (start + 2) & ring_mask, record, 0x24, 0x33);
    append_vertex(owner, pool, (start + 3) & ring_mask, record, 0x18, 0x32);
    expand_bounds(owner, record, 0x00);
    expand_bounds(owner, record, 0x0c);
    expand_bounds(owner, record, 0x18);
    expand_bounds(owner, record, 0x24);
}

// 1000D980: replace the final pair in place; neither release nor shrink it.
void __fastcall replace_owner_end(void* owner, void*, const void* record, void* pool) {
    const auto size = ogl_module_field<Word>(owner, count);
    const auto first = ogl_module_field<Word>(owner, index_offset(size - 2));
    ogl_module_store(pool, intensities + first, ogl_module_field<Byte>(record, 0x33));
    copy_position(pool, first, record, 0x24);
    const auto last = ogl_module_field<Word>(owner, index_offset(size - 1));
    ogl_module_store(pool, intensities + last, ogl_module_field<Byte>(record, 0x32));
    copy_position(pool, last, record, 0x18);
    expand_bounds(owner, record, 0x24);
    expand_bounds(owner, record, 0x18);
}
} // namespace

void __fastcall insert_ogl_scene_pool_record_1000d370(void* pool, void*, void* record) {
    const auto slot = group_offset(ogl_module_field<Byte>(record, 0x34));
    if (auto* owner = ogl_module_field<void*>(pool, slot)) {
        if (try_extend_owner(owner, nullptr, record, pool)) return;
    }
    if (!ogl_module_field<void*>(pool, free_head))
        recycle_owner(pool, nullptr, ogl_module_field<void*>(pool, oldest));

    auto* const owner = ogl_module_field<void*>(pool, free_head);
    auto* const sentinel = static_cast<Byte*>(pool) + active;
    auto* const remaining = ogl_module_field<void*>(owner, 0);
    ogl_module_store(owner, 4, sentinel);
    ogl_module_store(pool, free_head, remaining);
    auto* const next = ogl_module_field<void*>(sentinel, 0);
    ogl_module_store(sentinel, 0, owner);
    ogl_module_store(owner, 0, next);
    ogl_module_store(next, 4, owner);
    const Word key = ogl_module_field<Byte>(record, 0x34);
    ogl_module_store(owner, group, key);
    ogl_module_store(pool, group_offset(key), owner);
    start_owner(owner, nullptr, record, pool);
}

void __fastcall remove_ogl_scene_pool_record_1000d960(void* pool, void*, void* record) {
    const auto slot = group_offset(ogl_module_field<Byte>(record, 0x34));
    if (auto* owner = ogl_module_field<void*>(pool, slot))
        replace_owner_end(owner, nullptr, record, pool);
}
} // namespace nr::graphics
