#include "../platform/msvc_alias.h"
#include "dxg_scene_effect.h"

#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr::graphics {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using SignedWord = std::int32_t;
using Methods = DxgSceneMethods;

struct DxgRenderer;
extern DxgRenderer* volatile dxg_active_renderer_100b5aa0;
extern void* volatile dxg_scene_render_state_100aaf3c;
extern void* volatile dxg_scene_view_100c589c;

alignas(4) volatile DxgSceneEffect dxg_scene_effect_100c57b8;

// The large renderer and resource bodies remain strong dependencies.
void __fastcall dxg_scene_prepare_10038d00(DxgSceneEffect*);
void __fastcall dxg_scene_draw_mask_1003a100(DxgSceneEffect*);
void __fastcall dxg_scene_measure_1003a390(DxgSceneEffect*);
void __fastcall dxg_scene_load_effects_100392c0(DxgSceneEffect*);
void __fastcall dxg_scene_draw_flares_1003ad90(DxgSceneEffect*);
void __fastcall dxg_scene_draw_glow_1003af60(DxgSceneEffect*);
void __fastcall dxg_scene_draw_effect_record_10039ad0(DxgSceneEffectRecord*, void*, const void*, float, float, float,
                                                     const DxgSceneVector*);
void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, Word, Word);
int __cdecl dxg_crt_sscanf_100860fe(const char*, const char*, ...);
std::int32_t __cdecl dxg_crt_isalnum_100861dd(std::int32_t);
std::int32_t __cdecl dxg_crt_compare_case_10087be0(const char*, const char*);

namespace {
template<class T> T read_at(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}
template<std::size_t Offset, class Result = void, class... Args>
Result method(void* object, Args... args) {
    using Call = Result (__thiscall*)(void*, Args...);
    return read_at<Call>(read_at<Methods>(object, 0), Offset)(object, args...);
}
template<std::size_t Offset, class... Args>
SignedWord com_status(void* object, Args... args) {
    using Call = SignedWord (__stdcall*)(void*, Args...);
    return read_at<Call>(read_at<Methods>(object, 0), Offset)(object, args...);
}
void set_render_state(Word key, Word value) {
    method<8>(dxg_scene_render_state_100aaf3c, key, value);
}

DxgScenePoint* allocate_points(SignedWord count) {
    void* storage;
    if (!::_memAlloc(&storage, static_cast<Word>(count) << 4) || !storage) return nullptr;
    auto* points = static_cast<DxgScenePoint*>(storage);
    // Native tests the signed value of count minus one before entering the loop.
    const auto last = static_cast<SignedWord>(static_cast<Word>(count) - 1);
    for (Word i = 0; i <= static_cast<Word>(last) && last >= 0; ++i)
        points[i] = {0.f, 0.f, 0.f, 1.f};
    return points;
}
}

// 10038F70, 10038F90: the virtual callbacks see the native counter state.
void __fastcall dxg_scene_retain_10038f70(DxgSceneEffect* object) {
    if (++object->users == 1) method<0x48>(object);
}
void __fastcall dxg_scene_release_10038f90(DxgSceneEffect* object) {
    const auto users = static_cast<SignedWord>(object->users);
    if (users <= 0) return;
    if (users == 1) {
        method<0x2c>(object);
        method<0x4c>(object);
    }
    --object->users;
}

// 10038CA0, 10038CC0: exactly 33 bytes, with a null check on the external buffer.
void __fastcall dxg_scene_set_settings_10038ca0(DxgSceneEffect* object, void*, const Byte* source) {
    if (source) std::memcpy(object->settings, source, sizeof object->settings);
}
void __fastcall dxg_scene_get_settings_10038cc0(DxgSceneEffect* object, void*, Byte* target) {
    if (target) std::memcpy(target, object->settings, sizeof object->settings);
}

// 10038FB0, 10038CF0, 10038CE0: store the low byte of the stack argument.
void __fastcall dxg_scene_set_mode_10038fb0(DxgSceneEffect* object, void*, Byte mode) { object->mode = mode; }
void __fastcall dxg_scene_set_flares_10038cf0(DxgSceneEffect* object, void*, Byte enabled) { object->use_flares = enabled; }
void __fastcall dxg_scene_set_glow_10038ce0(DxgSceneEffect* object, void*, Byte enabled) { object->use_glow = enabled; }

// 10038FC0: the renderer flag at +2F gates both strengths.
void __fastcall dxg_scene_compute_strength_10038fc0(DxgSceneEffect* object, void*, const DxgSceneVector* vector) {
    const double dot = vector ? static_cast<double>(object->direction.z) * vector->z +
                                static_cast<double>(object->direction.y) * vector->y +
                                static_cast<double>(object->direction.x) * vector->x : 0.0;
    const double shifted = dot - 0.2f;
    auto* const renderer = dxg_active_renderer_100b5aa0;
    const float scale = static_cast<float>((shifted < 0.0 ? 0.0 : shifted) * 1.25f *
                                          read_at<float>(object, 0x20));
    object->flare_strength = object->use_flares && read_at<Byte>(renderer, 0x2f)
                           ? static_cast<float>(static_cast<double>(scale) * scale) : 0.f;
    object->glow_strength = object->use_glow && read_at<Byte>(renderer, 0x2f)
                          ? static_cast<float>(static_cast<double>(scale) * object->flare_strength * 0.8f) : 0.f;
}

// 10039060, 10039070, 10039080: return a float in ST(0).
float __fastcall dxg_scene_get_flare_strength_10039060(DxgSceneEffect* object) { return object->flare_strength; }
float __fastcall dxg_scene_get_glow_strength_10039070(DxgSceneEffect* object) { return object->glow_strength; }
float __fastcall dxg_scene_get_intensity_10039080(DxgSceneEffect* object) { return object->intensity; }

// 10039850 and 10039770: the two buffers form one allocation operation.
void __fastcall dxg_scene_free_points_10039850(DxgScenePoints* points) {
    if (points->samples) {
        ::_memFree(points->samples);
        points->samples = nullptr;
    }
    if (points->projected) {
        ::_memFree(points->projected);
        points->projected = nullptr;
    }
}
Word __fastcall dxg_scene_allocate_points_10039770(DxgScenePoints* points, void*, SignedWord count) {
    dxg_scene_free_points_10039850(points);
    points->sample_count = count;
    points->samples = allocate_points(count);
    if (!points->samples) return 0;
    points->projected = allocate_points(points->sample_count);
    if (points->projected) return 1;
    dxg_scene_free_points_10039850(points);
    return 0;
}

// 1003A020 and 10039FE0: adjust ECX by +5D before calling the buffer helper.
void __fastcall dxg_scene_release_points_1003a020(DxgSceneEffect* object) {
    dxg_scene_free_points_10039850(&object->points);
}
Word __fastcall dxg_scene_reserve_points_10039fe0(DxgSceneEffect* object, void*, SignedWord count) {
    return dxg_scene_allocate_points_10039770(&object->points, nullptr, count);
}

// 10039FF0: index a 16-byte point and append homogeneous w = 1.
void __fastcall dxg_scene_set_point_10039ff0(DxgSceneEffect* object, void*, Word index, const DxgSceneVector* source) {
    if (auto* const samples = object->points.samples) {
        auto* const target = reinterpret_cast<DxgScenePoint*>(reinterpret_cast<std::uintptr_t>(samples) + (index << 4));
        target->x = source->x;
        target->y = source->y;
        target->z = source->z;
        target->w = 1.f;
    }
}

// 10039660: release the resource through its secondary interface.
void __fastcall dxg_scene_release_record_10039660(DxgSceneEffectRecord* record) {
    if (record->resource) {
        method<4>(static_cast<Byte*>(record->resource) + 8);
        record->resource = nullptr;
    }
}

// 10039490: release each record before calling the virtual array deallocator.
void __fastcall dxg_scene_release_records_10039490(DxgSceneEffect* object) {
    if (!object->records) return;
    for (SignedWord i = 0; i < object->record_count; ++i)
        dxg_scene_release_record_10039660(&object->records[i]);
    method<0x54>(object);
    object->record_count = 0;
}

// 10039AB0: apply the group head at most once per draw pass.
void __fastcall dxg_scene_apply_group_10039ab0(DxgSceneEffectRecord* record) {
    if (record->group_head && !record->applied) {
        record->applied = 1;
        dxg_scene_apply_record_1003bd90(record->resource, nullptr, 0, 0);
    }
}

extern const void* const dxg_scene_effect_record_table_1009a824[2]{
    reinterpret_cast<const void*>(dxg_scene_draw_effect_record_10039ad0),
    reinterpret_cast<const void*>(dxg_scene_apply_group_10039ab0),
};

// 1003ACC0 and 1003AD30: allocate or free packed 0x6F-byte records.
void __fastcall dxg_scene_allocate_records_1003acc0(DxgSceneEffect* object) {
    const SignedWord count = object->record_count;
    void* storage;
    if (!::_memAlloc(&storage, static_cast<Word>(count) * 0x6f) || !storage) {
        object->records = nullptr;
        return;
    }
    auto* const records = static_cast<DxgSceneEffectRecord*>(storage);
    const auto last = static_cast<SignedWord>(static_cast<Word>(count) - 1);
    for (Word i = 0; i <= static_cast<Word>(last) && last >= 0; ++i) {
        auto& record = records[i];
        record.resource = nullptr;
        record.group_head = 0;
        record.group = nullptr;
        record.applied = 0;
        record.next = nullptr;
        record.methods = dxg_scene_effect_record_table_1009a824;
    }
    object->records = records;
}
void __fastcall dxg_scene_free_records_1003ad30(DxgSceneEffect* object) {
    if (object->records) {
        ::_memFree(object->records);
        object->records = nullptr;
    }
}

// 1003B330: restore render state, then restore the saved view if present.
void __fastcall dxg_scene_restore_draw_1003b330(DxgSceneEffect* object) {
    if (object->draw_state) {
        object->draw_state = 0;
        set_render_state(7, 1);
        set_render_state(14, 1);
        set_render_state(30, 1);
        set_render_state(136, 1);
        auto* const view = dxg_scene_view_100c589c;
        auto* const state = dxg_scene_render_state_100aaf3c;
        using SetState = void (__thiscall*)(void*, Word, Word);
        const auto set_state = read_at<SetState>(read_at<Methods>(state, 0), 8);
        const auto mode = method<0x30, Word>(view);
        set_state(dxg_scene_render_state_100aaf3c, 22, mode);
        set_render_state(19, 5);
        set_render_state(20, 6);
        set_render_state(15, 1);
        set_render_state(28, 1);
    }
    if (object->saved_view) {
        auto* const view = static_cast<Byte*>(dxg_scene_view_100c589c);
        object->saved_view = 0;
        auto* const base = view ? view - 4 : nullptr;
        const auto& saved = object->saved_position;
        method<8>(base, saved.x, saved.y, saved.z);
        method<0xc>(base + 4);
    }
}

// 1003AD50: only the order of the two draw calls changes.
void __fastcall dxg_scene_draw_1003ad50(DxgSceneEffect* object) {
    if (object->reverse_draw_order) {
        dxg_scene_draw_glow_1003af60(object);
        dxg_scene_draw_flares_1003ad90(object);
    } else {
        dxg_scene_draw_flares_1003ad90(object);
        dxg_scene_draw_glow_1003af60(object);
    }
    dxg_scene_restore_draw_1003b330(object);
}

// 10007EA0: return the dimensions interface within the renderer resource.
void* __fastcall dxg_scene_get_dimensions_10007ea0(void* resource) {
    return static_cast<Byte*>(resource) + 0x62;
}

// 10008C10 and 10008C60: resume or suspend the device scene.
Word __fastcall dxg_scene_resume_device_10008c10(void* renderer) {
    if (!renderer) return 0;
    auto& active = static_cast<Byte*>(renderer)[0x53];
    auto* const device = read_at<void*>(renderer, 0x32);
    if (active || !device || com_status<0xc>(device) < 0) return 0;
    const auto status = com_status<0x88>(device);
    if (dxg_scene_render_state_100aaf3c) method<0>(dxg_scene_render_state_100aaf3c);
    if (status < 0) return 0;
    active = 1;
    return 1;
}
Word __fastcall dxg_scene_suspend_device_10008c60(void* renderer) {
    if (!renderer) return 0;
    auto& active = static_cast<Byte*>(renderer)[0x53];
    if (!active) return 0;
    active = 0;
    auto* const device = read_at<void*>(renderer, 0x32);
    if (!device) return 0;
    const auto status = com_status<0x8c>(device);
    return status >= 0;
}

// 10039170: skip to an alphanumeric character, then consume one line.
char* __fastcall dxg_scene_read_effect_line_10039170(void*, void*, char* text, SignedWord* cursor, SignedWord length) {
    while (*cursor < length && !dxg_crt_isalnum_100861dd(static_cast<signed char>(text[*cursor]))) ++*cursor;
    if (*cursor >= length) return nullptr;
    char* const start = text + *cursor;
    const auto newline = [](char ch) { return ch == '\r' || ch == '\n'; };
    while (*cursor < length && !newline(text[*cursor])) ++*cursor;
    while (*cursor < length && newline(text[*cursor])) ++*cursor;
    return start;
}

// 100394D0: native scan format. Input names must fit the 64-byte field.
Byte __fastcall dxg_scene_parse_record_100394d0(DxgSceneEffectRecord* record, void*, const char* line) {
    int enabled = 0;
    const auto fields = dxg_crt_sscanf_100860fe(line, "%s %f %f %f %f %f %f %d %d", record->name,
                                               &record->parameters[0], &record->parameters[1], &record->parameters[2],
                                               &record->parameters[3], &record->parameters[4], &record->parameters[5],
                                               &enabled, &record->mode);
    if (fields != 9) return 0;
    record->enabled = enabled != 0;
    return 1;
}

// 10039200: group by case-insensitive name and reverse the nonmatching list each pass.
void __fastcall dxg_scene_group_records_10039200(DxgSceneEffect* object) {
    const auto count = object->record_count;
    auto* head = object->records;
    for (SignedWord i = 1; i < count; ++i) head[i - 1].next = &head[i];
    // Native assumes valid storage, even when count is zero.
    const auto end = reinterpret_cast<std::uintptr_t>(head) + static_cast<Word>(count) * 0x6f;
    std::memset(reinterpret_cast<void*>(end - 4), 0, 4);
    auto* rest = head->next;
    head->next = nullptr;
    for (;;) {
        DxgSceneEffectRecord* different = nullptr;
        while (rest) {
            auto* const next = rest->next;
            if (dxg_crt_compare_case_10087be0(rest->name, head->name) == 0) {
                rest->next = head;
                head = rest;
            } else {
                rest->next = different;
                different = rest;
            }
            rest = next;
        }
        head->group_head = 1;
        for (auto* member = head->next; member && !member->group_head; member = member->next)
            member->group = head;
        if (!different) break;
        rest = different->next;
        different->next = head;
        head = different;
    }
    object->first_record = head;
}

extern const void* const dxg_scene_effect_methods_1009ab58[22]{
    reinterpret_cast<const void*>(dxg_scene_retain_10038f70),
    reinterpret_cast<const void*>(dxg_scene_release_10038f90),
    reinterpret_cast<const void*>(dxg_scene_prepare_10038d00),
    reinterpret_cast<const void*>(dxg_scene_set_settings_10038ca0),
    reinterpret_cast<const void*>(dxg_scene_get_settings_10038cc0),
    reinterpret_cast<const void*>(dxg_scene_compute_strength_10038fc0),
    reinterpret_cast<const void*>(dxg_scene_get_flare_strength_10039060),
    reinterpret_cast<const void*>(dxg_scene_get_glow_strength_10039070),
    reinterpret_cast<const void*>(dxg_scene_set_glow_10038ce0),
    reinterpret_cast<const void*>(dxg_scene_set_flares_10038cf0),
    reinterpret_cast<const void*>(dxg_scene_set_mode_10038fb0),
    reinterpret_cast<const void*>(dxg_scene_release_points_1003a020),
    reinterpret_cast<const void*>(dxg_scene_reserve_points_10039fe0),
    reinterpret_cast<const void*>(dxg_scene_set_point_10039ff0),
    reinterpret_cast<const void*>(dxg_scene_draw_mask_1003a100),
    reinterpret_cast<const void*>(dxg_scene_measure_1003a390),
    reinterpret_cast<const void*>(dxg_scene_get_intensity_10039080),
    reinterpret_cast<const void*>(dxg_scene_draw_1003ad50),
    reinterpret_cast<const void*>(dxg_scene_load_effects_100392c0),
    reinterpret_cast<const void*>(dxg_scene_release_records_10039490),
    reinterpret_cast<const void*>(dxg_scene_allocate_records_1003acc0),
    reinterpret_cast<const void*>(dxg_scene_free_records_1003ad30),
};
NR_ASSERT_LAYOUT_32((sizeof dxg_scene_effect_methods_1009ab58 == 0x58), "");

// 10054910 jumps to 10054920. The table store is last. Slot 199 owns a separate object.
void __cdecl dxg_cpp_init_10054910() {
    auto& effect = dxg_scene_effect_100c57b8;
    effect.users = 0;
    effect.reverse_draw_order = 0;
    effect.use_flares = 1;
    effect.use_glow = 1;
    effect.mode = 0;
    effect.intensity = 0.f;
    effect.flare_strength = 0.f;
    effect.glow_strength = 0.f;
    effect.target_intensity = 0.f;
    effect.frame_key = 0;
    effect.frame_age = 0.f;
    effect.records = nullptr;
    effect.record_count = 0;
    effect.first_record = nullptr;
    effect.settings[32] = 0;
    effect.points.sample_count = 0;
    effect.points.visible_count = 0;
    effect.points.samples = nullptr;
    effect.points.projected = nullptr;
    effect.draw_state = 0;
    effect.saved_view = 0;
    effect.methods = dxg_scene_effect_methods_1009ab58;
}

} // namespace nr::graphics
