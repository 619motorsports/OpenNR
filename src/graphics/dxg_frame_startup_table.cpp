#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Result = std::int32_t;

struct DxgRenderer;
extern DxgRenderer* volatile dxg_active_renderer_100b5aa0;
struct TextureConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern volatile float dxg_startup_ratio_100b7c24;
std::int32_t __cdecl dxg_configured_stage_limit_100b5c20();
std::int64_t __cdecl truncate_10085ce4(long double);
Word __cdecl dxg_d3d_texture_format_10008580(Word);
Word __fastcall dxg_select_texture_format_1003d170(void*, void*, Word*, Word*);
Word __fastcall dxg_upload_texture_level_1003c6b0(void*, void*, Result, Result, Result, Result, Word, const void*);
Word __cdecl dxg_texture_level_bytes_1003c740(void*, Result);
Result __stdcall dxg_load_surface_from_surface_10065478(void*, const void*, const void*, void*,
                                                       const void*, const void*, Word, Word);

namespace {
constexpr unsigned render_values = 0x04;
constexpr unsigned stage_values = 0x2bc;
constexpr unsigned textures = 0x48c;
constexpr unsigned material = 0x49c;
constexpr unsigned light_enabled = 0x4e0;
constexpr unsigned render_flags = 0x4e1;
constexpr unsigned stage_flags = 0x58f;
constexpr unsigned render_count = 174;
constexpr unsigned stage_state_count = 29;
constexpr int cached_stages = 4;
constexpr unsigned stage_stride = 0x74;
constexpr unsigned material_size = 0x44;
constexpr Result invalid_call = static_cast<Result>(0x8876086cu);
constexpr Word unset = 0xffffffffu;
constexpr Word texture_slots = 0x800;

// memcpy permits the unaligned fields in the native records.
template<class T>
T load(const void* source) {
    T value;
    std::memcpy(&value, source, sizeof(value));
    return value;
}

template<class T>
void store(void* target, T value) {
    std::memcpy(target, &value, sizeof(value));
}

void copy_words(Byte* out, const Byte* in, unsigned size) {
    for (unsigned offset = 0; offset < size; offset += sizeof(Word))
        store(out + offset, load<Word>(in + offset));
}

std::ptrdiff_t stage_offset(int stage, Word state) {
    return static_cast<std::int32_t>(stage_values + stage_stride * Word(stage) + sizeof(Word) * state);
}

std::ptrdiff_t word_offset(unsigned base, Word index) {
    return static_cast<std::int32_t>(base + sizeof(Word) * index);
}

int limit_cached_stages(int count) { return count < cached_stages ? count : cached_stages; }

void* device_from(DxgRenderer* renderer) {
    auto* context = load<const Byte*>(reinterpret_cast<const Byte*>(renderer) + 0x96a4);
    return context ? load<void*>(context + 0x32) : nullptr;
}

void* active_device() {
    auto* renderer = dxg_active_renderer_100b5aa0;
    return renderer ? device_from(renderer) : nullptr;
}

template<unsigned Offset, class... Args>
Result call_device(void* device, Args... args) {
    using Method = Result (__stdcall*)(void*, Args...);
    return load<Method>(load<const Byte*>(device) + Offset)(device, args...);
}
} // namespace

alignas(4) Byte dxg_frame_state_100b7618[stage_flags + stage_state_count];
NR_ASSERT_LAYOUT_32((sizeof(dxg_frame_state_100b7618) == 0x5ac), "");
void* volatile dxg_scene_render_state_100aaf3c = dxg_frame_state_100b7618;
alignas(4) Byte dxg_frame_snapshots_100b6c50[2][0x4dd];
volatile Word dxg_texture_bindings_100b9c50[8];
volatile Word dxg_texture_address_u_100ab038[8]{unset, unset, unset, unset, unset, unset, unset, unset};
volatile Word dxg_texture_address_v_100ab058[8]{unset, unset, unset, unset, unset, unset, unset, unset};
volatile Word dxg_texture_coord_index_100ab078[8]{unset, unset, unset, unset, unset, unset, unset, unset};

volatile Word dxg_texture_pool_100ab098 = 1;
volatile Word dxg_d3d_textures_100b7c28[texture_slots];
volatile Word dxg_texture_bytes_100b9c70;
volatile Word dxg_texture_priority_100b9c7c;

namespace {
Word next_texture_slot_hint = 0;

struct TextureProbeCacheEntry {
    Word pool;
    Word format;
    Result width;
    Result height;
    Byte occupied;
};

constexpr std::size_t kTextureProbeCacheCap = 256;
void* texture_probe_cache_device = nullptr;
TextureProbeCacheEntry texture_probe_cache[kTextureProbeCacheCap];
std::size_t texture_probe_cache_count = 0;

void invalidate_texture_probe_cache() {
    if (texture_probe_cache_count != 0) {
        std::memset(texture_probe_cache, 0, sizeof(texture_probe_cache));
        texture_probe_cache_count = 0;
    }
}

std::uint32_t hash_texture_probe(Word pool, Word format, Result width, Result height) {
    std::uint32_t h = 2166136261u;
    auto mix = [&](std::uint32_t v) {
        h ^= v;
        h *= 16777619u;
    };
    mix(pool);
    mix(format);
    mix(static_cast<std::uint32_t>(width));
    mix(static_cast<std::uint32_t>(height));
    h ^= h >> 16;
    return h;
}

bool texture_probe_cache_lookup(void* device, Word pool, Word format, Result width, Result height) {
    if (device != texture_probe_cache_device) {
        invalidate_texture_probe_cache();
        texture_probe_cache_device = device;
        return false;
    }
    if (texture_probe_cache_count == 0) return false;
    constexpr std::size_t mask = kTextureProbeCacheCap - 1;
    std::size_t idx = hash_texture_probe(pool, format, width, height) & mask;
    while (texture_probe_cache[idx].occupied) {
        const auto& e = texture_probe_cache[idx];
        if (e.pool == pool && e.format == format && e.width == width && e.height == height)
            return true;
        idx = (idx + 1) & mask;
    }
    return false;
}

void texture_probe_cache_insert(void* device, Word pool, Word format, Result width, Result height) {
    if (device != texture_probe_cache_device) {
        invalidate_texture_probe_cache();
        texture_probe_cache_device = device;
    }
    if (texture_probe_cache_count >= 192) invalidate_texture_probe_cache();
    constexpr std::size_t mask = kTextureProbeCacheCap - 1;
    std::size_t idx = hash_texture_probe(pool, format, width, height) & mask;
    while (texture_probe_cache[idx].occupied) {
        const auto& e = texture_probe_cache[idx];
        if (e.pool == pool && e.format == format && e.width == width && e.height == height)
            return;
        idx = (idx + 1) & mask;
    }
    texture_probe_cache[idx] = {pool, format, width, height, 1};
    ++texture_probe_cache_count;
}
} // namespace

void __cdecl reset_dxg_texture_binding_1003bd60(int stage);

namespace {
// 10038660. The native method is a bare RET.
void __fastcall frame_no_action_10038660(Byte*) {}

// 10038670. Replay only the marked states, in native order.
Result __fastcall apply_frame_10038670(Byte* frame) {
    auto* device = device_from(dxg_active_renderer_100b5aa0);
    for (Word state = 0; state < render_count; ++state)
        if (frame[render_flags + state])
            call_device<0xc8>(device, state, load<Word>(frame + word_offset(render_values, state)));

    int stages = dxg_configured_stage_limit_100b5c20();
    const int stages_to_reset = limit_cached_stages(stages);
    if (stages_to_reset > 0) {
        for (int stage = 0; stage < stages_to_reset; ++stage)
            reset_dxg_texture_binding_1003bd60(stage);
        stages = dxg_configured_stage_limit_100b5c20();
    }

    for (Word state = 0; state < stage_state_count; ++state) {
        if (!frame[stage_flags + state]) continue;
        const int stages_to_apply = limit_cached_stages(stages);
        if (stages_to_apply <= 0) continue;
        for (int stage = 0; stage < stages_to_apply; ++stage)
            call_device<0xfc>(device, stage, state, load<Word>(frame + stage_offset(stage, state)));
        stages = dxg_configured_stage_limit_100b5c20();
    }

    call_device<0xa8>(device, static_cast<const Byte*>(frame + material));
    return call_device<0xb8>(device, 0, Word(frame[light_enabled]));
}

// 10038790. The flag selects whether to cache and suppress duplicate writes.
Result __fastcall set_render_state_10038790(Byte* frame, void*, Word state, Word value) {
    auto* device = active_device();
    if (!device) return invalid_call;
    if (frame[render_flags + state]) {
        auto* field = frame + word_offset(render_values, state);
        if (load<Word>(field) == value) return 0;
        store(field, value);
    }
    return call_device<0xc8>(device, state, value);
}

// 10038810. Out-of-cache stage numbers still reach the device.
Result __fastcall set_stage_state_10038810(Byte* frame, void*, int stage, Word state, Word value) {
    auto* device = active_device();
    if (!device) return invalid_call;
    if (frame[stage_flags + state] && stage < cached_stages) {
        auto* field = frame + stage_offset(stage, state);
        if (load<Word>(field) == value) return 0;
        store(field, value);
    }
    return call_device<0xfc>(device, stage, state, value);
}

// 100388F0. Compare all 17 words before changing the cached material.
Result __fastcall set_material_100388f0(Byte* frame, void*, const Byte* value) {
    auto* device = active_device();
    if (!device) return invalid_call;
    if (std::memcmp(frame + material, value, material_size) == 0) return 0;
    copy_words(frame + material, value, material_size);
    return call_device<0xa8>(device, value);
}

// 10038980. The cached value is the native texture pointer word.
Result __fastcall set_texture_10038980(Byte* frame, void*, int stage, Word value) {
    auto* device = active_device();
    if (!device) return invalid_call;
    if (stage < cached_stages) {
        auto* field = frame + word_offset(textures, stage);
        if (load<Word>(field) == value) return 0;
        store(field, value);
    }
    return call_device<0xf4>(device, stage, value);
}

// 10038A10. Compare and forward only the low byte, for light zero.
Result __fastcall set_light_10038a10(Byte* frame, void*, Word value) {
    auto* device = device_from(dxg_active_renderer_100b5aa0);
    if (!device) return invalid_call;
    const auto enabled = static_cast<Byte>(value);
    if (frame[light_enabled] == enabled) return 0;
    frame[light_enabled] = enabled;
    return call_device<0xb8>(device, 0, Word(enabled));
}

// 100387F0, 100388B0, 10038960, and 100389E0 update only local state.
Result __fastcall cache_render_state_100387f0(Byte* frame, void*, Word state, Word value) {
    store(frame + word_offset(render_values, state), value);
    return 0;
}

Result __fastcall cache_stage_state_100388b0(Byte* frame, void*, int stage, Word state, Word value) {
    if (stage >= cached_stages) return invalid_call;
    store(frame + stage_offset(stage, state), value);
    return 0;
}

Result __fastcall cache_material_10038960(Byte* frame, void*, const Byte* value) {
    copy_words(frame + material, value, material_size);
    return 0;
}

Result __fastcall cache_texture_100389e0(Byte* frame, void*, int stage, Word value) {
    if (stage >= cached_stages) return invalid_call;
    store(frame + word_offset(textures, stage), value);
    return 0;
}

// 10038B90. Return the cached material through the caller's buffer.
void __fastcall get_material_10038b90(Byte* frame, void*, Byte* out) {
    copy_words(out, frame + material, material_size);
}

// These native entries either preserve EAX or write zero. Keep each slot.
void __fastcall frame_no_action_10038a60(Byte*) {}
Result __fastcall frame_zero_10038a70(Byte*, void*, Word, Word, Word) { return 0; }
Result __fastcall frame_zero_10038a80(Byte*, void*, Word, Word, Word) { return 0; }
Result __fastcall frame_zero_10038a90(Byte*, void*, Word, Word) { return 0; }
Result __fastcall frame_zero_10038aa0(Byte*) { return 0; }
Result __fastcall frame_zero_10038ab0(Byte*) { return 0; }
void __fastcall frame_no_action_10038ac0(Byte*) {}
void __fastcall frame_no_action_10038ad0(Byte*) {}
Result __fastcall frame_zero_10038ae0(Byte*) { return 0; }
Result __fastcall frame_zero_10038af0(Byte*) { return 0; }

// 10038B00. Save the value area through the light byte, without the flags.
void __fastcall save_frame_10038b00(Byte* frame, void*, int index) {
    Byte* snapshot = dxg_frame_snapshots_100b6c50[index];
    copy_words(snapshot, frame + render_values, light_enabled - render_values);
    snapshot[light_enabled - render_values] = frame[light_enabled];
}

// 10038B80 is another bare RET.
void __fastcall frame_no_action_10038b80(Byte*) {}

} // namespace

struct FrameMethods {
    decltype(&frame_no_action_10038660) no_action;
    decltype(&apply_frame_10038670) apply;
    decltype(&set_render_state_10038790) set_render_state;
    decltype(&set_stage_state_10038810) set_stage_state;
    decltype(&set_material_100388f0) set_material;
    decltype(&set_texture_10038980) set_texture;
    decltype(&set_light_10038a10) set_light;
    decltype(&cache_render_state_100387f0) cache_render_state;
    decltype(&cache_stage_state_100388b0) cache_stage_state;
    decltype(&cache_material_10038960) cache_material;
    decltype(&cache_texture_100389e0) cache_texture;
    decltype(&get_material_10038b90) get_material;
    decltype(&frame_no_action_10038a60) no_action_12;
    decltype(&frame_zero_10038a70) zero_13;
    decltype(&frame_zero_10038a80) zero_14;
    decltype(&frame_zero_10038a90) zero_15;
    decltype(&frame_zero_10038aa0) zero_16;
    decltype(&frame_zero_10038ab0) zero_17;
    decltype(&frame_no_action_10038ac0) no_action_18;
    decltype(&frame_no_action_10038ad0) no_action_19;
    decltype(&frame_zero_10038ae0) zero_20;
    decltype(&frame_zero_10038af0) zero_21;
    decltype(&save_frame_10038b00) save;
    decltype(&frame_no_action_10038b80) no_action_23;
};
NR_ASSERT_LAYOUT_32((sizeof(FrameMethods) == 0x60), "");
NR_ASSERT_LAYOUT_32((offsetof(FrameMethods, set_stage_state) == 0x0c && offsetof(FrameMethods, set_texture) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(FrameMethods, cache_stage_state) == 0x20 && offsetof(FrameMethods, cache_texture) == 0x28), "");

extern const FrameMethods dxg_frame_methods_1009a708{
    frame_no_action_10038660, apply_frame_10038670, set_render_state_10038790,
    set_stage_state_10038810, set_material_100388f0, set_texture_10038980,
    set_light_10038a10, cache_render_state_100387f0, cache_stage_state_100388b0,
    cache_material_10038960, cache_texture_100389e0, get_material_10038b90,
    frame_no_action_10038a60, frame_zero_10038a70, frame_zero_10038a80,
    frame_zero_10038a90, frame_zero_10038aa0, frame_zero_10038ab0,
    frame_no_action_10038ac0, frame_no_action_10038ad0, frame_zero_10038ae0,
    frame_zero_10038af0, save_frame_10038b00, frame_no_action_10038b80,
};

namespace {
template<auto Member, class... Args>
void scene_frame_call(Args... args) {
    auto* frame = static_cast<Byte*>(dxg_scene_render_state_100aaf3c);
    (load<const FrameMethods*>(frame)->*Member)(frame, nullptr, args...);
}

template<unsigned Offset, class Return, class... Args>
Return renderer_call(DxgRenderer* renderer, Args... args) {
    using Method = Return (__thiscall*)(DxgRenderer*, Args...);
    return load<Method>(load<const Byte*>(renderer) + Offset)(renderer, args...);
}

Word read_texture_slot(Word index) {
    if (index == unset || index >= texture_slots) return 0;
    return dxg_d3d_textures_100b7c28[index];
}

void write_texture_slot(Word index, Word texture) {
    if (index != unset && index < texture_slots) dxg_d3d_textures_100b7c28[index] = texture;
}
} // namespace

// 1003BD60. Clear a recorded binding through slot 5, then clear the record.
void __cdecl reset_dxg_texture_binding_1003bd60(int stage) {
    auto& binding = dxg_texture_bindings_100b9c50[stage];
    if (binding) {
        auto* frame = static_cast<Byte*>(dxg_scene_render_state_100aaf3c);
        load<const FrameMethods*>(frame)->set_texture(frame, nullptr, stage, 0);
    }
    binding = 0;
}

// 1003BD90. Texture/coordinate and U/V are independently gated pairs.
void __fastcall dxg_scene_apply_record_1003bd90(void* record, void*, Word stage, Word coord_index) {
    const auto* bytes = static_cast<const Byte*>(record);
    const auto texture = read_texture_slot(load<Word>(bytes + 0x8e));
    if (dxg_texture_bindings_100b9c50[stage] != texture || dxg_texture_coord_index_100ab078[stage] != coord_index) {
        scene_frame_call<&FrameMethods::set_texture>(static_cast<int>(stage), texture);
        scene_frame_call<&FrameMethods::set_stage_state>(static_cast<int>(stage), 0x0bu, coord_index);
    }

    const Word u = load<std::uint16_t>(bytes + 0x68) ? 3 : 1;
    const Word v = load<std::uint16_t>(bytes + 0x6a) ? 3 : 1;
    if (dxg_texture_address_u_100ab038[stage] != u || dxg_texture_address_v_100ab058[stage] != v) {
        scene_frame_call<&FrameMethods::set_stage_state>(static_cast<int>(stage), 0x0du, u);
        scene_frame_call<&FrameMethods::set_stage_state>(static_cast<int>(stage), 0x0eu, v);
    }

    // A frame callback can change the record's index or replace the table entry.
    const Word published_index = load<Word>(bytes + 0x8e);
    dxg_texture_address_u_100ab038[stage] = u;
    dxg_texture_address_v_100ab058[stage] = v;
    const Word published_texture = read_texture_slot(published_index);
    dxg_texture_coord_index_100ab078[stage] = coord_index;
    dxg_texture_bindings_100b9c50[stage] = published_texture;
}

// 1003BE70 invalidates local state without setting device state.
void __cdecl invalidate_dxg_texture_stage_1003be70(int stage) {
    scene_frame_call<&FrameMethods::cache_texture>(stage, unset);
    scene_frame_call<&FrameMethods::cache_stage_state>(stage, 0x0bu, unset);
    dxg_texture_bindings_100b9c50[stage] = unset;
    dxg_texture_coord_index_100ab078[stage] = unset;
    dxg_texture_address_u_100ab038[stage] = unset;
    dxg_texture_address_v_100ab058[stage] = unset;
}

// 1003BEC0 updates only the two address caches.
void __cdecl cache_dxg_texture_address_1003bec0(Word stage, Word u, Word v) {
    dxg_texture_address_u_100ab038[stage] = u;
    dxg_texture_address_v_100ab058[stage] = v;
}

// 10035CA0 replaces the complete stage-zero packet.
void __fastcall dxg_set_stage_zero_texture_10035ca0(void*, void*, Word texture, Byte wrap) {
    const Word address = wrap ? 1 : 3;
    scene_frame_call<&FrameMethods::set_texture>(0, texture);
    scene_frame_call<&FrameMethods::set_stage_state>(0, 0x0bu, 0u);
    scene_frame_call<&FrameMethods::set_stage_state>(0, 0x0du, address);
    scene_frame_call<&FrameMethods::set_stage_state>(0, 0x0eu, address);
    dxg_texture_bindings_100b9c50[0] = texture;
    dxg_texture_address_u_100ab038[0] = address;
    dxg_texture_address_v_100ab058[0] = address;
    dxg_texture_coord_index_100ab078[0] = 0;
}

// 100099E0 (renderer slot +0x180) uses +8, not the frame replay limit at +0xc.
void __fastcall dxg_reset_scene_stages_100099e0(DxgRenderer*) {
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
    const auto& count = *reinterpret_cast<const volatile Result*>(config + 8);
    const int stages = count;
    for (int stage = 0; stage < stages; ++stage) reset_dxg_texture_binding_1003bd60(stage);
    if (count > 1) {
        scene_frame_call<&FrameMethods::set_stage_state>(1, 1u, 1u);
        scene_frame_call<&FrameMethods::set_stage_state>(1, 4u, 1u);
    }
}

// 100099B0 (renderer slot +0x17c) resets through the receiver's own table.
Word __fastcall dxg_bind_scene_texture_100099b0(DxgRenderer* renderer, void*, void* texture_interface) {
    renderer_call<0x180, void>(renderer);
    if (texture_interface)
        dxg_scene_apply_record_1003bd90(static_cast<Byte*>(texture_interface) - 0x34, nullptr, 0, 0);
    return 1;
}

// 100091E0 falls back to the active renderer's white texture when required.
void __fastcall dxg_apply_texture_or_white_100091e0(void* object, void*, Word stage, Word coord_index) {
    const auto* bytes = static_cast<const Byte*>(object);
    void* record;
    if (bytes[0x10])
        record = load<void*>(reinterpret_cast<const Byte*>(dxg_active_renderer_100b5aa0) + 0x96a8);
    else
        record = load<void*>(bytes + 4);
    if (record) dxg_scene_apply_record_1003bd90(record, nullptr, stage, coord_index);
}

// 1003D8C0 and 1003D8E0 share the upload priority cell.
void __fastcall dxg_set_texture_priority_1003d8c0(DxgRenderer* renderer, void*, Word priority_bits, Byte mode) {
    reinterpret_cast<Byte*>(renderer)[0x31] = mode;
    dxg_texture_priority_100b9c7c = priority_bits;
}

float __fastcall dxg_texture_priority_1003d8e0(DxgRenderer*) {
    return __builtin_bit_cast(float, static_cast<Word>(dxg_texture_priority_100b9c7c));
}

// 1003C640 releases the table's reference before clearing the reread index.
void __fastcall dxg_release_texture_upload_1003c640(void* record) {
    auto* bytes = static_cast<Byte*>(record);
    const Word record_bytes = load<Word>(bytes + 0x84);
    const Word remaining = dxg_texture_bytes_100b9c70 >= record_bytes
        ? dxg_texture_bytes_100b9c70 - record_bytes : 0u;
    const Word index = load<Word>(bytes + 0x8e);
    dxg_texture_bytes_100b9c70 = remaining;
    if (index != unset) {
        call_device<0x08>(reinterpret_cast<void*>(read_texture_slot(index)));
        const Word current_index = load<Word>(bytes + 0x8e);
        auto* texture = load<void*>(bytes + 0x92);
        write_texture_slot(current_index, 0);
        if (current_index < next_texture_slot_hint) next_texture_slot_hint = current_index;
        if (texture) call_device<0x08>(texture);
        store(bytes + 0x92, Word{0});
    }
    store(bytes + 0x74, Word{0});
    store(bytes + 0x84, Word{0});
    store(bytes + 0x8e, unset);
}

namespace {
// 1003D330. Try a single level in the configured pool.
void* probe_dxg_texture_1003d330(Word format, Result width, Result height) {
    void* texture = nullptr;
    const auto native_format = dxg_d3d_texture_format_10008580(format);
    auto* const device = active_device();
    const auto pool = dxg_texture_pool_100ab098;
    const Word usage = pool == 1 ? 0 : 0x200;
    if (call_device<0x50>(device, width, height, 1u, usage, native_format, pool, &texture) < 0) return nullptr;
    return texture;
}

bool probe_dxg_texture_supported(Word format, Result width, Result height) {
    auto* const device = active_device();
    const auto pool = dxg_texture_pool_100ab098;
    if (device && texture_probe_cache_lookup(device, pool, format, width, height)) return true;
    auto* const texture = probe_dxg_texture_1003d330(format, width, height);
    if (!texture) return false;
    call_device<0x08>(texture);
    if (device) texture_probe_cache_insert(device, pool, format, width, height);
    return true;
}
}

// 1003D3A0. Try the rectangle and its enclosing square before dropping a level.
Result __fastcall dxg_minimum_texture_skip_1003d3a0(void* record, void*, Word format) {
    const auto* bytes = static_cast<const Byte*>(record);
    auto width = load<Result>(bytes + 0x60);
    auto height = load<Result>(bytes + 0x64);
    auto square = width >= height ? width : height;
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
    const auto& extent = *reinterpret_cast<const volatile Result*>(config + 4);
    auto limit = extent;
    for (Result skip = 0;;) {
        if (width <= limit && height <= limit) {
            if (probe_dxg_texture_supported(format, width, height) ||
                probe_dxg_texture_supported(format, square, square)) {
                return skip;
            }
            limit = extent;
        }
        if (width > 1) width >>= 1;
        if (height > 1) height >>= 1;
        square >>= 1;
        if (++skip >= load<Result>(bytes + 0x74)) return -1;
    }
}

// 1003D450. Try the original dimensions, then double the shorter side.
Word __fastcall dxg_texture_scale_1003d450(void*, void*, Word format, Result width, Result height,
                                          void* vertical_scale, void* horizontal_scale) {
    auto* const y = static_cast<Byte*>(vertical_scale);
    auto* const x = static_cast<Byte*>(horizontal_scale);
    store(y, 1u);
    store(x, 1u);
    for (;;) {
        if (probe_dxg_texture_supported(format, width, height)) {
            return 1;
        }
        if (width == height) return 0;
        if (width < height) {
            width = static_cast<Result>(static_cast<Word>(width) * 2u);
            store(x, load<Word>(x) * 2u);
        } else {
            height = static_cast<Result>(static_cast<Word>(height) * 2u);
            store(y, load<Word>(y) * 2u);
        }
    }
}

// 1003C0B0. Create the D3D texture, publish a table reference, then upload its levels.
Word __fastcall dxg_upload_scene_texture_1003c0b0(void* record, void*, const void* source, Byte requested) {
    NR_ASSERT_X87_80();
    auto* bytes = static_cast<Byte*>(record);
    const auto* input = static_cast<const Byte*>(source);
    const Byte upload = renderer_call<0x104, Byte>(dxg_active_renderer_100b5aa0) ? requested : 1;
    bytes[0x8b] |= upload;
    bytes[0x8a] |= upload;
    store(bytes + 0x60, load<Word>(input + 0x1c));
    store(bytes + 0x68, load<std::uint16_t>(input + 0x24));
    store(bytes + 0x64, load<Word>(input + 0x20));
    const auto source_levels = load<Result>(input + 0x28);
    store(bytes + 0x74, source_levels);
    store(bytes + 0x70, source_levels);
    store(bytes + 0x6a, load<std::uint16_t>(input + 0x26));
    store(bytes + 0x6c, load<Word>(*load<const void* const*>(input + 0x30)));
    store(bytes + 0x7c, load<Result>(input + 0x3d));
    store(bytes + 0x78, load<Word>(input + 0x35));
    bytes[0xbe] = input[0x41];

    Word format, source_format;
    if (dxg_select_texture_format_1003d170(record, nullptr, &format, &source_format) != 1) return 0;
    Result skip = dxg_minimum_texture_skip_1003d3a0(record, nullptr, format);
    if (skip < 0) return 0;

    const auto base_skip = load<Result>(bytes + 0x7c);
    const long double difference = static_cast<long double>(
        __builtin_bit_cast(float, static_cast<Word>(dxg_texture_priority_100b9c7c))) -
        (static_cast<long double>(base_skip) + load<float>(bytes + 0x78));
    if (difference > skip) {
        skip = static_cast<Result>(truncate_10085ce4(difference + 1.0L));
        const auto retained = load<Result>(bytes + 0x74);
        if (skip >= retained) skip = static_cast<Result>(Word(retained) - 1u);
    }
    const auto full_width = load<Result>(bytes + 0x60);
    const auto full_height = load<Result>(bytes + 0x64);
    Result width, height;
    for (;;) {
        const Word shift = static_cast<Word>(skip) & 31;
        width = full_width >> shift;
        height = full_height >> shift;
        if (skip <= 0 || (width >= 4 && height >= 4)) break;
        --skip;
    }
    if (width < 1) width = 1;
    if (height < 1) height = 1;
    store(bytes + 0x9e, width);
    store(bytes + 0xa2, height);
    store(bytes + 0xb2, Result{1});
    store(bytes + 0xb6, Result{1});
    store(bytes + 0x7c, Word(base_skip) + Word(skip));

    if (dxg_texture_scale_1003d450(record, nullptr, format, width, height, bytes + 0xb2, bytes + 0xb6) != 1)
        return 0;
    const auto width_scale = load<Result>(bytes + 0xb6);
    const auto height_scale = load<Result>(bytes + 0xb2);
    store(bytes + 0x9e, load<Word>(bytes + 0x9e) * Word(width_scale));
    store(bytes + 0xa2, load<Word>(bytes + 0xa2) * Word(height_scale));
    if (width_scale > 1 || height_scale > 1) {
        const auto* formats = renderer_call<0x210, const Byte*>(dxg_active_renderer_100b5aa0);
        if (format == 0xb) format = load<Word>(formats + (bytes[0x88] ? 8 : 4));
        else if (format == 0xc) format = load<Word>(formats + 8);
    }

    const Word levels = static_cast<Result>(load<Word>(bytes + 0x70) - Word(skip)) > 1 ? 0 : 1;
    const Word d3d_format = dxg_d3d_texture_format_10008580(format);
    auto* device = device_from(dxg_active_renderer_100b5aa0);
    const Word pool = dxg_texture_pool_100ab098;
    if (call_device<0x50>(device, load<Word>(bytes + 0x9e), load<Word>(bytes + 0xa2), levels,
                          pool ? 0u : 0x200u, d3d_format, pool, bytes + 0x92) < 0) {
        invalidate_texture_probe_cache();
        return 0;
    }
    const Result device_levels = call_device<0x34>(load<void*>(bytes + 0x92));
    const Result max_levels = device_levels < 1 ? 1 : device_levels;

    Word index = unset;
    const Word start = next_texture_slot_hint < texture_slots ? next_texture_slot_hint : 0u;
    for (Word offset = 0; offset < texture_slots; ++offset) {
        const Word candidate = (start + offset) & (texture_slots - 1u);
        if (!dxg_d3d_textures_100b7c28[candidate]) {
            index = candidate;
            next_texture_slot_hint = (candidate + 1u) & (texture_slots - 1u);
            break;
        }
    }
    auto* texture = load<void*>(bytes + 0x92);
    store(bytes + 0x8e, index);
    write_texture_slot(index, reinterpret_cast<Word>(texture));
    call_device<0x04>(texture);

    width = load<Result>(bytes + 0x9e);
    height = load<Result>(bytes + 0xa2);
    auto x_scale = load<Result>(bytes + 0xb6);
    auto y_scale = load<Result>(bytes + 0xb2);
    store(bytes + 0x74, Result{0});
    for (Result level = 0; skip < load<Result>(bytes + 0x70); ++level, ++skip) {
        if (dxg_upload_texture_level_1003c6b0(record, nullptr, level, skip, x_scale, y_scale, format, source) != 1)
            return 0;
        const Result current = static_cast<Result>(load<Word>(bytes + 0x74) + 1u);
        store(bytes + 0x74, current);
        if (current >= max_levels) break;
        width >>= 1;
        height >>= 1;
        if (width < x_scale && x_scale > 1) x_scale >>= 1;
        if (height < y_scale && y_scale > 1) y_scale >>= 1;
    }
    if (load<Result>(bytes + 0x74) <= 0) return 0;

    const Word base_bytes = dxg_texture_level_bytes_1003c740(load<void*>(bytes + 0x92), 0);
    store(bytes + 0x80, base_bytes);
    store(bytes + 0x84, base_bytes);
    for (Result level = 1; level < load<Result>(bytes + 0x74); ++level) {
        const Word size = dxg_texture_level_bytes_1003c740(load<void*>(bytes + 0x92), level);
        store(bytes + 0x84, load<Word>(bytes + 0x84) + size);
    }
    dxg_texture_bytes_100b9c70 = dxg_texture_bytes_100b9c70 + load<Word>(bytes + 0x84);
    return 1;
}

namespace {

// 1003D840. Both surfaces must provide a description before the copy.
bool copy_texture_surface_1003d840(void* destination, void* source) {
    Word destination_desc[8]{}, source_desc[8]{};
    if (call_device<0x20>(destination, destination_desc) < 0 ||
        call_device<0x20>(source, source_desc) < 0) return false;
    return dxg_load_surface_from_surface_10065478(destination, nullptr, nullptr, source,
                                                 nullptr, nullptr, 0xffffffffu, 0) >= 0;
}

} // namespace

// 1003D680. Drop the largest mip only after the smaller texture has every level.
Word __fastcall shrink_dxg_texture_1003d680(void* record) {
    auto* const bytes = static_cast<Byte*>(record);
    renderer_call<0x180, void>(dxg_active_renderer_100b5aa0);

    Word desc[8]{};
    call_device<0x38>(load<void*>(bytes + 0x92), 0u, desc);
    auto* const device = device_from(dxg_active_renderer_100b5aa0);
    const Word pool = dxg_texture_pool_100ab098;
    void* replacement = nullptr;
    if (call_device<0x50>(device, desc[6] >> 1, desc[7] >> 1, load<Word>(bytes + 0x74) - 1,
                          pool == 1 ? 0u : 0x200u, desc[0], pool, &replacement) < 0) return 0;

    for (Result level = 1; level < load<Result>(bytes + 0x74); ++level) {
        void* source = nullptr;
        if (call_device<0x3c>(load<void*>(bytes + 0x92), level, &source) < 0) {
            call_device<0x08>(replacement);
            return 0;
        }
        void* destination = nullptr;
        bool copied = false;
        if (call_device<0x3c>(replacement, level - 1, &destination) >= 0) {
            copied = copy_texture_surface_1003d840(destination, source);
            call_device<0x08>(destination);
        }
        call_device<0x08>(source);
        if (!copied) {
            call_device<0x08>(replacement);
            return 0;
        }
    }

    call_device<0x08>(reinterpret_cast<void*>(read_texture_slot(load<Word>(bytes + 0x8e))));
    call_device<0x08>(load<void*>(bytes + 0x92));
    write_texture_slot(load<Word>(bytes + 0x8e), reinterpret_cast<Word>(replacement));
    call_device<0x04>(replacement);

    const auto levels = load<Word>(bytes + 0x74) - 1u;
    const auto dropped = load<Word>(bytes + 0x80);
    const auto total = dxg_texture_bytes_100b9c70 >= dropped ? dxg_texture_bytes_100b9c70 - dropped : 0u;
    const auto old_retained = load<Word>(bytes + 0x84);
    const auto retained = old_retained >= dropped ? old_retained - dropped : 0u;
    store(bytes + 0x92, replacement);
    store(bytes + 0x74, levels);
    dxg_texture_bytes_100b9c70 = total;
    store(bytes + 0x84, retained);
    store(bytes + 0x80, dxg_texture_level_bytes_1003c740(replacement, 0));
    store(bytes + 0x7c, load<Word>(bytes + 0x7c) + 1u);
    return 1;
}

// 100382B0. Leave all bytes outside the native stores alone on reentry.
Byte* __fastcall construct_dxg_frame_100382b0(Byte* frame) {
    store(frame, &dxg_frame_methods_1009a708);
    std::memset(frame + render_flags, 0, render_count);
    std::memset(frame + stage_flags, 0, stage_state_count);
    std::memset(frame + textures, 0, cached_stages * sizeof(Word));

    store(frame + 0x98, Word{0x3f800000});
    for (auto offset : {0x24, 0x5c}) store(frame + offset, Word{3});
    store(frame + 0x60, Word{4});
    for (auto offset : {0x20, 0x3c, 0x54, 0x224, 0x228, 0x238, 0x248}) store(frame + offset, Word{1});
    for (auto offset : {0x28, 0x50, 0x78, 0x24c, 0x250}) store(frame + offset, Word{2});
    for (auto offset : {0x234, 0x254}) store(frame + offset, Word{0});
    for (auto offset : {0x4e8, 0x4e9, 0x4ea, 0x4ef, 0x4f0, 0x4f4, 0x4f5, 0x4f7, 0x4f8,
                        0x4f9, 0x4fa, 0x4fb, 0x4fc, 0x4fd, 0x4fe, 0x503, 0x505, 0x506, 0x509,
                        0x510, 0x511, 0x569, 0x56a, 0x56c, 0x56d, 0x56e, 0x572, 0x573, 0x574,
                        0x575, 0x579, 0x590, 0x591, 0x592, 0x593, 0x594, 0x595, 0x596, 0x597,
                        0x598, 0x599, 0x59a, 0x59c, 0x59d, 0x59f, 0x5a0, 0x5a1, 0x5a2, 0x5a4,
                        0x5a5, 0x5a6}) frame[offset] = 1;

    for (int stage = 0; stage < cached_stages; ++stage) {
        auto* row = frame + stage * stage_stride;
        store(row + 0x2c0, Word{4});
        for (auto offset : {0x2c4, 0x2cc, 0x2d0}) store(row + offset, Word{2});
        for (auto offset : {0x2c8, 0x2d4, 0x2f0, 0x2f4, 0x2fc, 0x300, 0x310}) store(row + offset, Word{1});
        for (auto offset : {0x2d8, 0x2dc, 0x2e0, 0x2e4, 0x304, 0x314, 0x318}) store(row + offset, Word{0});
    }
    frame[light_enabled] = 0;
    return frame;
}

// 10038290 -> 100382A0 -> 100382B0.
void __cdecl dxg_cpp_init_10038290() { construct_dxg_frame_100382b0(dxg_frame_state_100b7618); }
} // namespace nr::graphics
