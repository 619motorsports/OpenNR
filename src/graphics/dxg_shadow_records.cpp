#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

extern Byte* volatile dxg_shadow_batch_head_100c3228;

Byte* __fastcall dxg_resolve_view_cache_second_1004c700(Byte*, void*, Byte*);
Int dxg_traversal_item_subdivisions(const Byte*);
void dxg_traversal_sample_cache_rows(Byte*, Byte*, Word, float);
void dxg_traversal_sample_cache_normals(Byte*, Byte*, Word, float);

namespace {

template<class T> T read(const void* address, unsigned offset = 0) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(address) + offset, sizeof value);
    return value;
}

template<class T> void store(void* address, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(address) + offset, &value, sizeof value);
}

constexpr unsigned sector_stride = 0x4d0;
constexpr Int sector_limit = 8;
Byte* shadow_sectors_100b9cc0[sector_limit];

// rend_dxg.dll 1004A1D0..1004A2E2. Borrowed records: selected, forward, then backward.
Int select_shadow_sectors(Byte* provider, const Byte* state, Word before, Word after, Byte* hint, Byte*** output) {
    const auto count = read<Word>(provider, 0x1c);
    const auto last = static_cast<Int>(count - 1);
    if (!state || !output) return 0;

    const auto phase = static_cast<long double>(read<float>(state, 0x38));
    *output = shadow_sectors_100b9cc0;
    auto index = static_cast<Int>(read<Word>(hint) & 0x7fff);
    if (index >= static_cast<Int>(count)) index = 0;
    auto* sector = read<const Byte*>(provider, 0x30) + sector_stride * index;
    while (phase < read<float>(sector, 4) && index > 0) {
        sector -= sector_stride;
        --index;
    }
    while (index < last && phase >= read<float>(sector, sector_stride + 4)) {
        sector += sector_stride;
        ++index;
    }

    const auto selected = index;
    auto* const records = read<Byte* const*>(provider, 0x18);
    shadow_sectors_100b9cc0[0] = records[index];
    Int used = 1;
    for (; after && used < sector_limit; --after) {
        index = index < last ? index + 1 : 0;
        shadow_sectors_100b9cc0[used++] = records[index];
    }
    index = selected;
    for (; before && used < sector_limit; --before) {
        index = index ? index - 1 : last;
        shadow_sectors_100b9cc0[used++] = records[index];
    }
    store(hint, 0, selected);
    return used;
}

// rend_dxg.dll 1004D0A0..1004D1EC.
void queue_shadow_strips(Byte* item, Byte* const* strips, Int count, Word pass_mask) {
    if (!count) return;
    const auto subdivisions = read<Int>(item, 0x88);
    const auto reciprocal = subdivisions > 1 ? static_cast<float>(1.L / subdivisions) : 1.f;
    Byte rebuilt;
    auto* const cache = dxg_resolve_view_cache_second_1004c700(item, nullptr, &rebuilt);
    if (rebuilt) {
        dxg_traversal_sample_cache_rows(item, cache, read<Word>(item, 0x88), reciprocal);
        dxg_traversal_sample_cache_normals(item, cache, read<Word>(item, 0x88), reciprocal);
    }
    const auto cached_subdivisions = read<Word>(item, 0x88);
    for (Int i = 0; i < count; ++i) {
        auto* const strip = strips[i];
        const auto* const material = read<const Byte*>(strip);
        const auto* const passes = read<const Byte*>(material, 0x5c);
        const auto pass_count = read<Int>(passes, 0x1c);
        auto* pass = passes + 0x24;
        Int j = 0;
        for (; j < pass_count; ++j, pass += 0x1c) {
            if ((read<Word>(pass) & pass_mask) && read<Int>(pass, 4) < 2) break;
        }
        const bool selected = j < pass_count;
        const auto stage = selected ? read<Word>(pass, 0xc) : 0;

        store(strip, 0x18, reciprocal);
        store(strip, 0x10, cached_subdivisions);
        store<Byte*>(strip, 0x1c, nullptr);
        store(strip, 0x14, cache);
        if (!selected) continue;

        auto* const owner = read<Byte*>(material, 0x38 + 4 * stage);
        if (owner[0xbe] & 2) continue;
        if (read<Byte*>(owner, 0x44)) {
            store(read<Byte*>(owner, 0x48), 0x20, strip);
        } else {
            store(owner, 0x44, strip);
            store(owner, 0x4c, dxg_shadow_batch_head_100c3228);
            dxg_shadow_batch_head_100c3228 = owner;
        }
        store(owner, 0x48, strip);
    }
}

} // namespace

// rend_dxg.dll 100273F0..1002742A.
Int __fastcall dxg_traversal_shadow_records_100273f0(Byte* item, void*, Byte* provider, Word before, Word after,
                                                     Byte*** output) {
    if (!provider) return 0;
    const auto* const state = read<const Byte*>(item, 0x4ac);
    if (!state) return 0;
    return select_shadow_sectors(provider, state, before, after, item + 0x8c, output);
}

// rend_dxg.dll 10051610..10051781.
void __fastcall dxg_traversal_draw_item_10051610(Byte* item, void*, Byte pass_mask) {
    store(item, 0x88, dxg_traversal_item_subdivisions(item));
    queue_shadow_strips(item, read<Byte* const*>(item, 0x28), read<Int>(item, 0x24), pass_mask);
    queue_shadow_strips(item, read<Byte* const*>(item, 0x30), read<Int>(item, 0x2c), pass_mask);
}

// rend_dxg.dll 10051790..100518EF.
void __fastcall dxg_traversal_draw_item_10051790(Byte* item, void*, Byte pass_mask) {
    store(item, 0x88, dxg_traversal_item_subdivisions(item));
    queue_shadow_strips(item, read<Byte* const*>(item, 0x20), read<Int>(item, 0x1c), pass_mask);
}

} // namespace nr::graphics
