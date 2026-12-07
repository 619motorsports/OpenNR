#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"
#include "dxg_scene_effect.h"
#include "core/x87_trig.h"
#include "renderer_track_projection.h"
#include "runtime/rts.h"
#include "runtime/rts_timestamp_import.h"
#include "runtime/rts_startup.h"

#include <cfloat>
#include <cmath>
#include <cstring>
#include <limits>
#include <new>
#include <windows.h>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
NR_ASSERT_X87_80();

__declspec(dllimport) success __cdecl fileCreate(PapyFile**, const char*);
__declspec(dllimport) success __cdecl fileWriteUint8(PapyFile*, unsigned char);
__declspec(dllimport) success __cdecl fileWriteUint16(PapyFile*, unsigned short);

namespace nr::graphics {
using Byte = std::uint8_t;
using Int = std::int32_t;
using Word = std::uint32_t;

struct TextureConfig;
struct DeviceConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern volatile DeviceConfig dxg_device_config_100b6138;
extern volatile Byte dxg_default_color_100b5970[4];
extern void* volatile dxg_scene_render_state_100aaf3c;
extern void* volatile dxg_scene_view_100c589c;
extern void* volatile dxg_scene_scope_100c58a4;
extern volatile Word dxg_directional_light_100c56f0[26];
extern volatile Word dxg_main_vertex_shader_100b5894;
extern volatile Word dxg_main_pixel_shader_100b5898;
extern volatile Byte dxg_mega_shader_active_100b589c;

Int __fastcall get_dxg_transform_1000bc40(DxgRenderer*, void*, Word, float*);
void __stdcall dxg_traversal_multiply_matrix_10062724(float*, const float*, const float*);
void __stdcall dxg_traversal_roll_matrix_10063220(float*, float);
void __stdcall transpose_dxg_projection_1006296d(float*, const float*);
void __fastcall transform_dxg_shape_point_10053a70(void*, void*, float*, const void*);
void __fastcall transform_dxg_shape_basis_10053ac0(void*, void*, float*, const void*);

void __cdecl reset_dxg_texture_binding_1003bd60(int stage);
void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, Word, Word);
std::int64_t __cdecl truncate_10085ce4(long double);
Byte __cdecl release_node_100073d0(void*);
long double __cdecl dxg_crt_sine_10086260(long double);
long double __cdecl dxg_crt_cosine_10086310(long double);
long double __cdecl dxg_crt_square_root_100863c0(long double);
Word __fastcall dxg_scene_suspend_device_10008c60(void*);
Word __fastcall dxg_scene_resume_device_10008c10(void*);

void __cdecl dxg_empty_exit_callback_10027a00();
void __cdecl pure_call_10085c1c();
Byte __fastcall default_false_10005eb0(void*);
Byte __fastcall default_true_10005ef0(void*);
void __fastcall default_two_words_10033440(void*, void*, Word, Word);
void __fastcall default_three_words_1001d570(void*, void*, Word, Word, Word);
void __fastcall retain_node_archive_1004a690(Byte*);
Byte __fastcall release_node_archive_1004a6a0(Byte*);
void* __fastcall construct_dxg_scene_attachment_100243f0(void*);
Int __fastcall create_dxg_point_light_10017110(void*, void*, void**);
Word __fastcall lookup_dxg_world_switch_10026660(void*, void*, const char*, void**);
void __cdecl dxg_scene_transform_direction_100607c0(DxgSceneVector*, const float*, const DxgSceneVector*);
extern void* volatile dxg_light_scene_100c58a0;
char* __cdecl copy_bounded_10086000(char*, const volatile char*, Word);
Int __cdecl dxg_crt_compare_case_10087be0(const char*, const char*);
Int __cdecl dxg_crt_isalnum_100861dd(Int);
int __cdecl dxg_crt_sscanf_100860fe(const char*, const char*, ...);

extern volatile Int dxg_crt_fast_math_100c7d08;
extern volatile Int dxg_crt_fdiv_bug_100c7d0c;
long double __cdecl finish_dxg_position_math_error(unsigned, unsigned, std::uint64_t, std::uint64_t,
                                                  std::uint16_t, long double);
void __cdecl dxg_scene_rotation_matrix_100609c0(float*, float, float, float);
void* __fastcall construct_dxg_tso_position_1001a180(void*, void*, const void*, Word);
void* __fastcall construct_dxg_tso_position_1001b100(void*, void*, const void*, Word);
void* __cdecl acquire_dxg_resource_reader_10007060(void*, Word, Word);
void __cdecl clear_dxg_world_reader_cache();
void __cdecl clear_dxg_failed_world_reader_cache();
void __fastcall merge_dxg_bounds_10026970(void*, void*, const void*);
// Track mesh compiler; also required by the TrackDescriptor reader at 1003FAD0.
Word __fastcall compile_dxg_track_mesh_10044970(void* track, void*, void* descriptor);
extern const void* const dxg_compiled_root_table_10097670[2];
extern const void* const dxg_abstract_archive_table_10097730[2];
volatile Word dxg_immediate_color_100b5a98;
volatile Byte dxg_line_first_flag_100b5ab4;
volatile Byte dxg_line_second_flag_100b5ab5;
volatile Byte dxg_line_list_active_100b5ab6;

volatile float dxg_lod_factor_100a9ea0 = 1.0f;
volatile float dxg_lod_scale_100a9ea4 = 1.0f;
volatile float dxg_lod_bias_100a9ea8 = 1.0f;
volatile double dxg_texture_budget_scale_100a9eb0 = -1.0;
volatile float dxg_surface_rate_100aac98 = 30.0f;
using ResourceFilter = Byte (__cdecl*)(Word);
ResourceFilter volatile dxg_resource_filter_100b6bf4;
void* volatile dxg_world_archive_100b6aa0;
volatile Word dxg_draw_mask_100b6bd0;
volatile Word dxg_scene_draw_mask_100b6bd4;

namespace {

template<class T>
T load(const void* object, unsigned offset = 0) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof(value));
    return value;
}

template<class T>
void store(void* object, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof(value));
}

// These cells require one access of the native width, even when unaligned.
template<class T>
struct [[gnu::packed, gnu::may_alias]] Cell { T value; };

template<class T>
volatile Cell<T>& packed_cell(volatile void* object, unsigned offset = 0) {
    return *reinterpret_cast<volatile Cell<T>*>(static_cast<volatile Byte*>(object) + offset);
}

template<class R, class... Args>
R method(void* object, unsigned offset, Args... args) {
    using Fn = R (__thiscall*)(void*, Args...);
    return load<Fn>(load<const void*>(object), offset)(object, args...);
}

template<class R, class... Args>
R device_method(void* object, unsigned offset, Args... args) {
    using Fn = R (__stdcall*)(void*, Args...);
    return load<Fn>(load<const void*>(object), offset)(object, args...);
}

void* renderer_device(DxgRenderer* renderer) {
    const auto* context = load<const DxgRenderContext*>(renderer, 0x96a4);
    return context ? load<void*>(context, 0x32) : nullptr;
}

struct Viewport {
    Word x, y, width, height;
    float minDepth, maxDepth;
};
NR_ASSERT_LAYOUT_32((sizeof(Viewport) == 0x18), "");

// 1000C20B saves the viewport only when the device returns exactly zero.
Int set_viewport(DxgRenderer* renderer, const Viewport& viewport) {
    const auto result = device_method<Int>(renderer_device(renderer), 0xa0, &viewport);
    if (result == 0) store(renderer, 0x9d76, viewport);
    return result;
}

void set_transform(DxgRenderer* renderer, Word state, const float (&matrix)[16]) {
    if (device_method<Int>(renderer_device(renderer), 0x94, state, &matrix[0]) != 0) return;
    const unsigned offset = state == 2 ? 0x9cb6 : state == 3 ? 0x9cf6 : 0x9d36;
    std::memcpy(reinterpret_cast<Byte*>(renderer) + offset, matrix, sizeof(matrix));
}

void set_frame_state(Word state, Word value) {
    method<Int>(dxg_scene_render_state_100aaf3c, 0x08, state, value);
}

void set_stage_state(Word stage, Word state, Word value) {
    method<Int>(dxg_scene_render_state_100aaf3c, 0x0c, stage, state, value);
}

void set_mega_shader_filters() {
    const auto field = [](unsigned offset) {
        return packed_cell<Word>(&dxg_device_config_100b6138, offset).value;
    };
    const bool aniso = field(0x46) == 2 && field(0x2c) > 1;
    const Word maxAniso = aniso ? field(0x2c) : 0u;
    const Word magFilter = aniso ? 3u : field(0x30);
    const Word minFilter = aniso ? 3u : field(0x34);
    const Word mipFilter = field(0x38);
    const Word mipBias = field(0x28);
    for (Word stage = 0; stage != 4; ++stage) {
        set_stage_state(stage, 0x10, magFilter);
        set_stage_state(stage, 0x11, minFilter);
        if (aniso) set_stage_state(stage, 0x15, maxAniso);
        set_stage_state(stage, 0x12, mipFilter);
        set_stage_state(stage, 0x13, mipBias);
    }
}

float inverse_mega_shader_texture_size(Byte* packet, unsigned offset) {
    const float size = packed_cell<float>(packet, offset).value;
    if (!(size > 0.0f)) return 1.0e-6f;
    return 1.0f / size;
}

// 1001DBF0. Hoist config fields outside the stage loop.
void set_default_filters(volatile DeviceConfig* config) {
    const auto read = [config](unsigned offset) { return packed_cell<Word>(config, offset).value; };
    const bool aniso = read(0x46) == 2 && read(0x2c) > 1;
    const Word maxAniso = aniso ? read(0x2c) : 0u;
    const Word magFilter = aniso ? 3u : read(0x1c);
    const Word minFilter = aniso ? 3u : read(0x20);
    const Word mipFilter = read(0x24);
    const Word mipBias = read(0x28);
    const Int stageLimit = packed_cell<Int>(&dxg_texture_config_100b5c14, 0x0c).value;
    const Int stageCount = stageLimit > 4 ? 4 : (stageLimit > 1 ? stageLimit : 1);
    for (Int i = 0; i < stageCount; ++i) {
        const auto index = static_cast<Word>(i);
        set_stage_state(index, 0x10, magFilter);
        set_stage_state(index, 0x11, minFilter);
        if (aniso) set_stage_state(index, 0x15, maxAniso);
        set_stage_state(index, 0x12, mipFilter);
        set_stage_state(index, 0x13, mipBias);
    }
}

Word floor_power_of_two(Word size, Word defaultSize) {
    return size ? Word{1} << (31 - __builtin_clz(size)) : defaultSize;
}

void* offset_interface(void* object, unsigned offset) {
    return object ? reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) - offset) : nullptr;
}

constexpr unsigned previousLink = 0;
constexpr unsigned nextLink = 4;
constexpr unsigned linkValue = 8;
constexpr unsigned linkSize = 0x0c;

void* find_scene_link(void* list, const void* node) {
    auto* link = load<void*>(list, nextLink);
    while (link != list && load<void*>(link, linkValue) != node) link = load<void*>(link, nextLink);
    return link;
}

void erase_scene_link(void* list, void* link) {
    if (load<Word>(list, 8)) {
        auto* previous = load<void*>(link, previousLink);
        auto* next = load<void*>(link, nextLink);
        store(link, nextLink, static_cast<void*>(nullptr));
        store(previous, nextLink, next);
        store(next, previousLink, previous);
        store(link, previousLink, static_cast<void*>(nullptr));
        ::_memFree(link);
        store(list, 8, load<Word>(list, 8) - 1u);
    }
}

bool remove_scene_link(void* list, void* node) {
    auto* link = find_scene_link(list, node);
    if (link == list) return false;
    erase_scene_link(list, link);
    release_node_100073d0(node);
    return true;
}

bool insert_scene_link_before(void* list, void* next, void* node) {
    void* link = nullptr;
    if (::_memAlloc(&link, linkSize) == 0 || !link) return false;
    store(link, linkValue, node);
    store(link, nextLink, next);
    auto* previous = load<void*>(next, previousLink);
    store(next, previousLink, link);
    store(link, previousLink, previous);
    store(previous, nextLink, link);
    store(list, 8, load<Word>(list, 8) + 1u);
    return true;
}

bool insert_scene_link(void* list, void* node) {
    return insert_scene_link_before(list, load<void*>(list, nextLink), node);
}

constexpr unsigned trackList = 0x24046;
constexpr unsigned trackHierarchy = 0x24096;
constexpr unsigned trackView = 0x0c;
constexpr unsigned trackBounds = 0x44;

extern const void* const track_hierarchy_table_1009adb8[1];

// 1005F4B0: leaf payloads belong to the list; only child branches are deleted here.
void* __fastcall delete_dxg_track_branch_1005f4b0(Byte* branch, void*, Word flags) {
    store(branch, 0, &track_hierarchy_table_1009adb8[0]);
    for (unsigned side = 0; side != 2; ++side) {
        if (!branch[0x3c + side]) {
            if (auto* child = load<void*>(branch, 0x40 + 4 * side))
                method<void*>(child, 0, Word{1});
        }
        branch[0x3c + side] = 1;
        store(branch, 0x40 + 4 * side, static_cast<void*>(nullptr));
    }
    if (flags & 1) ::_memFree(branch);
    return branch;
}

// This is the track specialization at 1009ADB8, not the adjacent sibling tables.
const void* const track_hierarchy_table_1009adb8[]{
    reinterpret_cast<const void*>(&delete_dxg_track_branch_1005f4b0),
};

// RTS allocation followed by the 1005E580 constructor.
Byte* allocate_dxg_track_branch() {
    void* storage = nullptr;
    if (!::_memAlloc(&storage, 0x48) || !storage) return nullptr;
    auto* branch = static_cast<Byte*>(storage);
    store(branch, 0, &track_hierarchy_table_1009adb8[0]);
    std::memset(branch + 4, 0, 0x19);
    std::memset(branch + 0x20, 0, 0x19);
    branch[0x3c] = branch[0x3d] = 1;
    store(branch, 0x40, static_cast<void*>(nullptr));
    store(branch, 0x44, static_cast<void*>(nullptr));
    return branch;
}

// 1005E5D0: split the input in list order, not by sorting its bounds.
Word __fastcall build_dxg_track_branch_1005e5d0(Byte* branch, void*, Int count,
                                                Byte* const* tracks, Byte* const* bounds) {
    branch[0x1c] = branch[0x38] = 0;
    const auto build_side = [&](unsigned side, Int start, Int size) {
        auto* output = branch + 4 + 0x1c * side;
        const auto slot = 0x40 + 4 * side;
        if (size <= 1) {
            branch[0x3c + side] = 1;
            if (side == 0 || count > 1) {
                std::memcpy(output, bounds[start], 0x1c);
                store(branch, slot, tracks[start]);
            } else {
                store(branch, slot, static_cast<Byte*>(nullptr));
            }
            return true;
        }
        branch[0x3c + side] = 0;
        auto* child = allocate_dxg_track_branch();
        store(branch, slot, child);
        if (!child || build_dxg_track_branch_1005e5d0(child, nullptr, size, tracks + start, bounds + start) != 1)
            return false;
        merge_dxg_bounds_10026970(output, nullptr, child + 4);
        merge_dxg_bounds_10026970(output, nullptr, child + 0x20);
        return true;
    };
    const auto half = count >> 1;
    return build_side(0, 0, half) && build_side(1, half, count - half);
}

void clear_dxg_track_hierarchy(Byte* scene) {
    if (auto* branch = load<void*>(scene, trackHierarchy))
        method<void*>(branch, 0, Word{1});
    store(scene, trackHierarchy, static_cast<Byte*>(nullptr));
}

using InstanceTable = const void* const*;

struct TimedTsoInput {
    void* scalar;
    Int ticks;
    Word rate_bits;
};
NR_ASSERT_LAYOUT_32((sizeof(TimedTsoInput) == 0x0c), "");

struct CompiledTsoInstance {
    InstanceTable methods;
    Word references;
    InstanceTable archive;
    Word flags;
    Word bounds[6];
    Byte bounds_valid;
    InstanceTable position_methods;
    void* attachment;
    void* resource;
    void* position_source;
    TimedTsoInput* timed_inputs;
    Int timed_count;
    const double* scene_time;
    Word untouched_48;
};
NR_ASSERT_LAYOUT_32((sizeof(CompiledTsoInstance) == 0x4c &&
              offsetof(CompiledTsoInstance, archive) == 0x08 &&
              offsetof(CompiledTsoInstance, position_methods) == 0x2c &&
              offsetof(CompiledTsoInstance, attachment) == 0x30 &&
              offsetof(CompiledTsoInstance, resource) == 0x34 &&
              offsetof(CompiledTsoInstance, position_source) == 0x38 &&
              offsetof(CompiledTsoInstance, timed_inputs) == 0x3c &&
              offsetof(CompiledTsoInstance, scene_time) == 0x44), "");

struct InstanceTables {
    const void* position[1];
    const void* archive[3];
    const void* methods[20];
};
NR_ASSERT_LAYOUT_32((offsetof(InstanceTables, archive) == 0x04 &&
              offsetof(InstanceTables, methods) == 0x10 && sizeof(InstanceTables) == 0x60), "");
extern const InstanceTables instance_tables_10097aa8;

void publish_instance_tables(volatile CompiledTsoInstance& instance) {
    instance.methods = instance_tables_10097aa8.methods;
    instance.archive = instance_tables_10097aa8.archive;
    instance.position_methods = instance_tables_10097aa8.position;
}

// 10022410. Both owned nodes are released before their fields are cleared.
void dispose_instance_10022410(CompiledTsoInstance* instance) {
    auto& fields = *static_cast<volatile CompiledTsoInstance*>(instance);
    auto* const attachment = fields.attachment;
    publish_instance_tables(fields);
    release_node_100073d0(attachment);
    release_node_100073d0(fields.resource);
    auto* const position_source = fields.position_source;
    fields.attachment = nullptr;
    fields.resource = nullptr;
    if (position_source) {
        method<void>(position_source, 4);
        fields.position_source = nullptr;
    }
    if (auto* inputs = fields.timed_inputs) {
        ::_memFree(inputs);
        fields.timed_inputs = nullptr;
    }
    fields.methods = dxg_compiled_root_table_10097670;
}

__declspec(noinline) void* __fastcall delete_instance_10027d10(CompiledTsoInstance* instance, void*, Word) {
    dispose_instance_10022410(instance);
    auto* const flag = static_cast<const volatile Byte*>(__builtin_frame_address(0)) + 8;
    if ((*flag & 1) && instance) ::_memFree(instance);
    return instance;
}

const char* __fastcall instance_name_10027d00(void*) { return "CompiledTSO"; }
void* __fastcall finish_instance_10019f00(void* instance) { return instance; }

void* __fastcall instance_position_100223f0(void* position, void*, void* output) {
    if (auto* source = load<void*>(position, 0x0c)) return method<void*>(source, 0x20, output);
    packed_cell<Word>(output, 8).value = 0;
    packed_cell<Word>(output, 4).value = 0;
    packed_cell<Word>(output, 0).value = 0;
    return output;
}

void __fastcall dispatch_instance_10027cc0(CompiledTsoInstance* instance, void*, void* argument) {
    method<void>(instance->attachment, 0x24, argument);
}
void __fastcall dispatch_instance_10027cd0(CompiledTsoInstance* instance, void*, Word first, Word second, Word third) {
    method<void>(instance->attachment, 0x2c, first, second, third);
}
void __fastcall dispatch_instance_10027ce0(CompiledTsoInstance* instance) { method<void>(instance->attachment, 0x38); }
void __fastcall dispatch_instance_10027cf0(CompiledTsoInstance* instance) { method<void>(instance->attachment, 0x3c); }
Byte __fastcall test_instance_1001a0c0(CompiledTsoInstance* instance) {
    if (auto* child = instance->attachment) return method<Byte>(child, 0x40);
    return 1;
}

#define INSTANCE_SLOT(method) reinterpret_cast<const void*>(method)
const InstanceTables instance_tables_10097aa8{
    {INSTANCE_SLOT(instance_position_100223f0)},
    {INSTANCE_SLOT(retain_node_archive_1004a690), INSTANCE_SLOT(release_node_archive_1004a6a0), nullptr},
    {INSTANCE_SLOT(instance_name_10027d00), INSTANCE_SLOT(delete_instance_10027d10), INSTANCE_SLOT(finish_instance_10019f00),
     INSTANCE_SLOT(dxg_empty_exit_callback_10027a00), INSTANCE_SLOT(dxg_empty_exit_callback_10027a00),
     INSTANCE_SLOT(default_false_10005eb0), INSTANCE_SLOT(dxg_empty_exit_callback_10027a00),
     INSTANCE_SLOT(dxg_empty_exit_callback_10027a00), INSTANCE_SLOT(dxg_empty_exit_callback_10027a00),
     INSTANCE_SLOT(dispatch_instance_10027cc0), INSTANCE_SLOT(default_true_10005ef0),
     INSTANCE_SLOT(dispatch_instance_10027cd0), INSTANCE_SLOT(default_three_words_1001d570),
     INSTANCE_SLOT(default_two_words_10033440), INSTANCE_SLOT(dxg_empty_exit_callback_10027a00),
     INSTANCE_SLOT(dxg_empty_exit_callback_10027a00), INSTANCE_SLOT(test_instance_1001a0c0),
     INSTANCE_SLOT(dxg_empty_exit_callback_10027a00), INSTANCE_SLOT(dispatch_instance_10027ce0), INSTANCE_SLOT(dispatch_instance_10027cf0)}
};
const void* const abstract_position_10097b08[]{INSTANCE_SLOT(pure_call_10085c1c)};
#undef INSTANCE_SLOT

// 10021DD0. The byte following the bounds is not a whole word.
CompiledTsoInstance* construct_instance_10021dd0(void* storage) {
    auto* const instance = ::new (storage) CompiledTsoInstance;
    auto& fields = *static_cast<volatile CompiledTsoInstance*>(instance);
    fields.references = 1;
    fields.archive = dxg_abstract_archive_table_10097730;
    fields.flags = 0;
    for (auto& coordinate : fields.bounds) coordinate = 0;
    fields.bounds_valid = 0;
    fields.position_methods = abstract_position_10097b08;
    fields.attachment = nullptr;
    fields.resource = nullptr;
    fields.position_source = nullptr;
    fields.timed_inputs = nullptr;
    fields.timed_count = 0;
    fields.scene_time = nullptr;
    publish_instance_tables(fields);
    return instance;
}

struct TsoPositionPath {
    Int count;
    float (*keys)[5];
};
struct TsoPositionCacheEntry {
    char name[32];
    TsoPositionPath* path;
    TsoPositionCacheEntry* next;
};
NR_ASSERT_LAYOUT_32((sizeof(TsoPositionPath) == 8 && sizeof(TsoPositionCacheEntry) == 0x28), "");

template<class T>
T* allocate_tso_storage(Word size = sizeof(T)) {
    void* storage;
    return ::_memAlloc(&storage, size) ? static_cast<T*>(storage) : nullptr;
}

// 1001C5D0. The scanner starts at the first alphanumeric byte or minus sign.
const char* next_tso_path_line(const char* text, Int& cursor, Int length) {
    while (cursor < length && !dxg_crt_isalnum_100861dd(static_cast<signed char>(text[cursor])) &&
           text[cursor] != '-') ++cursor;
    if (cursor >= length) return nullptr;
    const auto start = cursor;
    const auto eol = [](char value) { return value == '\r' || value == '\n'; };
    while (cursor < length && !eol(text[cursor])) ++cursor;
    while (cursor < length && eol(text[cursor])) ++cursor;
    return text + start;
}

// 1001C660. EOF after the headers does not change the status; a bad row does.
bool read_tso_position_path(TsoPositionPath& path, PapyFile* file) {
    const Word size = ::fileSize(file);
    auto* const text = size ? allocate_tso_storage<char>(size) : nullptr;
    if (!text) return false;
    ::_fileReadExact(file, text, size);
    Int cursor = 0;
    const auto limit = static_cast<Int>(size);
    const auto read_keys = [&] {
        const auto* header = next_tso_path_line(text, cursor, limit);
        if (!header) return false;
        Int version = 0;
        Int count = 0;
        dxg_crt_sscanf_100860fe(header, "%d", &version);
        header = next_tso_path_line(text, cursor, limit);
        if (!header) return false;
        dxg_crt_sscanf_100860fe(header, "%d", &count);
        if (count > 1000) count = 1000;
        if (count <= 0) return false;
        auto* const keys = allocate_tso_storage<float[5]>(count * sizeof(*path.keys));
        if (!keys) return false;
        path.keys = keys;
        path.count = count;
        bool complete = true;
        for (Int i = 0; i < count; ++i) {
            const auto* line = next_tso_path_line(text, cursor, limit);
            if (!line) break;
            float row[5]{};
            if (dxg_crt_sscanf_100860fe(line, "%f %f %f %f %f", row, row + 1, row + 2,
                                       row + 4, row + 3) == 5) {
                std::memcpy(keys[i], row, sizeof(row));
            } else {
                complete = false;
            }
        }
        return complete;
    };
    const bool complete = read_keys();
    ::_memFree(text);
    return complete;
}

// 1005D180. Only a successful load is inserted; the scene owns the cache.
TsoPositionPath* get_tso_position_path(Byte* scene, const char* name) {
    auto& head = packed_cell<TsoPositionCacheEntry*>(scene, 0x24136).value;
    for (auto* entry = head; entry; entry = entry->next)
        if (!dxg_crt_compare_case_10087be0(entry->name, name)) return entry->path;

    PapyFile* file;
    if (!::libfileOpenRead(&file, name)) return nullptr;
    TsoPositionPath* result = nullptr;
    if (auto* entry = allocate_tso_storage<TsoPositionCacheEntry>()) {
        if (auto* path = allocate_tso_storage<TsoPositionPath>()) {
            ::new (path) TsoPositionPath{};
            if (read_tso_position_path(*path, file)) {
                copy_bounded_10086000(entry->name, name, sizeof(entry->name));
                entry->path = path;
                entry->next = head;
                head = entry;
                result = path;
            } else {
                if (path->keys) ::_memFree(path->keys);
                ::_memFree(path);
            }
        }
        if (!result) ::_memFree(entry);
    }
    ::fileClose(file);
    return result;
}

// DXG 1001A180..1001B100 and 1001B100..1001C450 match the OGL solver
// instructions after mapping branches, calls and constants to the DXG image.
using PositionWide = long double;
using nr2003::core::binding_atan;
using nr2003::core::binding_cos;
using nr2003::core::binding_store_float;

float round_position_float(PositionWide value) {
    float result;
    binding_store_float(&result, value);
    return result;
}

PositionWide position_square(PositionWide value) { return value * value; }

PositionWide position_sqrt(PositionWide value) { return __builtin_sqrtl(value); }

std::uint16_t position_control() {
    const unsigned cw = _control87(0u, 0u);
    std::uint16_t word = 0;
    if (cw & _EM_INVALID) word |= 0x0001u;
    if (cw & _EM_DENORMAL) word |= 0x0002u;
    if (cw & _EM_ZERODIVIDE) word |= 0x0004u;
    if (cw & _EM_OVERFLOW) word |= 0x0008u;
    if (cw & _EM_UNDERFLOW) word |= 0x0010u;
    if (cw & _EM_INEXACT) word |= 0x0020u;
    switch (cw & _MCW_PC) {
    case _PC_24: break;
    case _PC_53: word |= 0x0200u; break;
    default: word |= 0x0300u; break;
    }
    switch (cw & _MCW_RC) {
    case _RC_DOWN: word |= 0x0400u; break;
    case _RC_UP: word |= 0x0800u; break;
    case _RC_CHOP: word |= 0x0c00u; break;
    default: break;
    }
    return word;
}

void set_position_control(std::uint16_t control) {
    unsigned cw = 0;
    if (control & 0x0001u) cw |= _EM_INVALID;
    if (control & 0x0002u) cw |= _EM_DENORMAL;
    if (control & 0x0004u) cw |= _EM_ZERODIVIDE;
    if (control & 0x0008u) cw |= _EM_OVERFLOW;
    if (control & 0x0010u) cw |= _EM_UNDERFLOW;
    if (control & 0x0020u) cw |= _EM_INEXACT;
    switch (control & 0x0300u) {
    case 0x0000u: cw |= _PC_24; break;
    case 0x0200u: cw |= _PC_53; break;
    default: cw |= _PC_64; break;
    }
    switch (control & 0x0c00u) {
    case 0x0400u: cw |= _RC_DOWN; break;
    case 0x0800u: cw |= _RC_UP; break;
    case 0x0c00u: cw |= _RC_CHOP; break;
    default: cw |= _RC_NEAR; break;
    }
    _control87(cw, _MCW_EM | _MCW_PC | _MCW_RC);
}

unsigned position_status() {
    const unsigned sw = _status87();
    unsigned word = 0;
    if (sw & _SW_INVALID) word |= 0x0001u;
    if (sw & _SW_DENORMAL) word |= 0x0002u;
    if (sw & _SW_ZERODIVIDE) word |= 0x0004u;
    if (sw & _SW_OVERFLOW) word |= 0x0008u;
    if (sw & _SW_UNDERFLOW) word |= 0x0010u;
    if (sw & _SW_INEXACT) word |= 0x0020u;
    return word;
}

std::uint64_t position_double_home(PositionWide value) {
    const double rounded = static_cast<double>(value);
    std::uint64_t word;
    std::memcpy(&word, &rounded, sizeof(word));
    return word;
}

PositionWide position_indefinite() {
    return -std::numeric_limits<PositionWide>::quiet_NaN();
}

// 10086950: classify the binary64 home, then use the live extended operand.
PositionWide dxg_crt_asin_10086950(PositionWide value) {
    constexpr auto default_control = 0x027fu;
    constexpr auto one = 0x3ff0000000000000ull;
    constexpr auto infinity = 0x7ff0000000000000ull;
    const auto argument = position_double_home(value);
    const auto control = position_control();
    const auto magnitude = argument & 0x7fffffffffffffffull;
    const bool finite = magnitude < infinity;
    if (finite && control != default_control)
        set_position_control(static_cast<std::uint16_t>((control & 0x0300u) | 0x007fu));

    unsigned error = 0;
    if (magnitude < one) {
        value = binding_atan(value, position_sqrt((1.0L + value) * (1.0L - value)));
    } else if (magnitude == one) {
        constexpr PositionWide half_pi = 0x1.921fb54442d1846ap+0L;
        value = argument >> 63 ? -half_pi : half_pi;
    } else if (magnitude > infinity) {
        if (argument & 0x0008000000000000ull) {
            error = 7;
        } else {
            value += 1.0L;
            error = 1;
        }
    } else {
        value = position_indefinite();
        error = 1;
    }

    if (!dxg_crt_fast_math_100c7d08) {
        if (!error && control != default_control && !(control & 0x20u) && (position_status() & 0x20u))
            error = 8;
        if (error) return finish_dxg_position_math_error(0x0e, error, argument, 0, control, value);
    }
    if (control != default_control) set_position_control(control);
    return value;
}

enum class PositionRemainderClass { normal, zero, infinity, quiet_nan, signaling_nan };

PositionRemainderClass classify_position_remainder(const PositionWide& value) {
    const auto exponent = load<std::uint16_t>(&value, 8) & 0x7fffu;
    if (!exponent) return PositionRemainderClass::zero;
    if (exponent != 0x7fffu) return PositionRemainderClass::normal;
    const auto significand = load<std::uint64_t>(&value);
    if (significand == 0x8000000000000000ull) return PositionRemainderClass::infinity;
    return significand & 0x4000000000000000ull ? PositionRemainderClass::quiet_nan
                                              : PositionRemainderClass::signaling_nan;
}

PositionWide position_with_exponent(PositionWide value, unsigned exponent) {
    const auto sign = load<std::uint16_t>(&value, 8) & 0x8000u;
    store(&value, 8, static_cast<std::uint16_t>(sign | exponent));
    return value;
}

PositionWide position_fprem_step(PositionWide value, PositionWide divisor, std::uint16_t& status) {
    status = 0;
    return static_cast<PositionWide>(std::fmod(static_cast<double>(value), static_cast<double>(divisor)));
}

// 1008C36C -> 1008C166: use the Pentium FDIV guard on flagged processors only.
PositionWide guarded_position_fprem(PositionWide value, PositionWide divisor, std::uint16_t& status) {
    const auto leading = load<std::uint16_t>(&divisor, 6);
    const auto bucket = (leading >> 11) & 15u;
    const auto divisor_exponent = load<std::uint16_t>(&divisor, 8) & 0x7fffu;
    if ((leading & 0x700u) != 0x700u || !(0x2492u & (1u << bucket)) ||
        !(load<std::uint16_t>(&value, 6) & 0x8000u) || !(leading & 0x8000u))
        return position_fprem_step(value, divisor, status);

    for (;;) {
        const auto word = load<std::uint16_t>(&value, 8);
        const auto exponent = word & 0x7fffu;
        const auto distance = static_cast<Int>(exponent) - static_cast<Int>(divisor_exponent);
        if (distance < 10) return position_fprem_step(value, divisor, status);
        if (distance <= 63) {
            const auto scaled = position_with_exponent(divisor, exponent - ((distance & 7u) | 4u));
            value = position_fprem_step(value, scaled, status);
            continue;
        }

        const auto saved = position_control();
        set_position_control(static_cast<std::uint16_t>(saved | 0x033fu));
        auto modulus = __builtin_fabsl(position_with_exponent(divisor, exponent));
        auto remainder = __builtin_fabsl(value);
        for (auto steps = ((distance & 63u) | 32u) + 1u; steps; --steps) {
            if (remainder >= modulus) remainder -= modulus;
            modulus *= 0.5L;
        }
        const auto signed_remainder = word & 0x8000u ? -remainder : remainder;
        position_fprem_step(0x1.fffep+16383L, divisor, status); // Set the partial-step status.
        set_position_control(saved);
        return signed_remainder;
    }
}

// 1008691A -> 1008B6F0. Both call sites supply binary32 operands or their wide sum.
PositionWide dxg_crt_tso_remainder_1008691a(PositionWide value, PositionWide divisor) {
    const auto control = position_control();
    set_position_control(0x133fu);
    using Class = PositionRemainderClass;
    const auto numerator = classify_position_remainder(value);
    const auto modulus = classify_position_remainder(divisor);
    const bool signaling = numerator == Class::signaling_nan || modulus == Class::signaling_nan;
    unsigned error = 0;
    PositionWide result;
    if (signaling || numerator == Class::quiet_nan || modulus == Class::quiet_nan) {
        result = value + divisor;
        error = signaling ? 1 : 7;
    } else if (numerator == Class::infinity || modulus == Class::infinity || modulus == Class::zero) {
        result = position_indefinite();
        error = 1;
    } else if (numerator == Class::zero) {
        result = 0.0L;
    } else {
        std::uint16_t status;
        result = value;
        do {
            result = dxg_crt_fdiv_bug_100c7d0c == 1 ? guarded_position_fprem(result, divisor, status)
                                                    : position_fprem_step(result, divisor, status);
        } while (status & 0x0400u);
    }

    if (!dxg_crt_fast_math_100c7d08) {
        (void)position_double_home(result);
        if (!error && !(control & 0x20u) && (position_status() & 0x20u)) error = 8;
        if (error) {
            // With 100B4DE8 nonzero, stock leaves the exception packet's operands
            // indeterminate. Pass the actual operands rather than reading uninitialized homes.
            const auto first = position_double_home(value);
            const auto second = position_double_home(divisor);
            result = finish_dxg_position_math_error(0x16, error, first, second, control, result);
        }
    }
    set_position_control(control);
    return result;
}

// Both variants share the first 0x5C bytes of an unaligned segment.
#pragma pack(push, 1)
struct PositionVector {
    Cell<float> axes[3];

    float operator[](unsigned axis) const { return axes[axis].value; }
    void set(unsigned axis, PositionWide value) { binding_store_float(&axes[axis], value); }
};
NR_ASSERT_LAYOUT_32((sizeof(PositionVector) == 12 && alignof(PositionVector) == 1), "");
constexpr PositionVector default_position_heading{{{1.0f}, {0.0f}, {0.0f}}};

struct PositionKey {
    PositionVector coordinate;
    float pause;
    float radius;
};
NR_ASSERT_LAYOUT_32((sizeof(PositionKey) == 0x14), "");

struct PositionLeg {
    PositionKey key;
    PositionVector inbound;
    PositionVector outbound;
    PositionVector backward;
    PositionVector arriving_heading;
    PositionVector departing_heading;
    float straight_end;
    float end;
    float acceleration;
};

struct PlanarPositionRow {
    PositionLeg leg;
    float acceleration_time;
    float start;
    Byte pauses;
};

struct BankingPositionRow {
    PositionLeg leg;
    float horizontal_acceleration;
    float acceleration_time;
    float horizontal_outbound;
    float start;
    Byte pauses;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(PlanarPositionRow) == 0x65 && offsetof(PlanarPositionRow, start) == 0x60), "");
NR_ASSERT_LAYOUT_32((sizeof(BankingPositionRow) == 0x6d && offsetof(BankingPositionRow, start) == 0x68), "");
NR_ASSERT_LAYOUT_32((offsetof(PositionLeg, straight_end) == 0x50), "");

template<class T>
volatile T& position_field(void* object, unsigned offset) {
    return packed_cell<T>(object, offset).value;
}

Byte* position_bytes(void* object, unsigned offset) {
    return static_cast<Byte*>(object) + offset;
}

void copy_position_words(void* output, const void* input, unsigned words) {
    for (unsigned i = 0; i < 4 * words; i += 4)
        position_field<Word>(output, i) = packed_cell<Word>(const_cast<void*>(input), i).value;
}

template<class Segment>
Segment* position_rows(void* object) {
    return position_field<Segment*>(object, 0x8c);
}

// 10060510, shared by both solvers. The reciprocal remains in ST(0).
void normalize_position_vector(PositionVector& vector) {
    const PositionWide x = vector[0];
    const PositionWide y = vector[1];
    const PositionWide z = vector[2];
    const auto length = position_sqrt((position_square(x) + position_square(y)) + position_square(z));
    if (__builtin_fabsl(length) < 0x1.79ca10p-67f) {
        vector = default_position_heading;
        return;
    }
    const auto reciprocal = 1.0L / length;
    vector.set(0, reciprocal * x);
    vector.set(1, reciprocal * y);
    vector.set(2, reciprocal * z);
}

const float* position_key(const TsoPositionPath& path, Int index) {
    return path.keys && index >= 0 && index < path.count ? path.keys[index] : nullptr;
}

void subtract_points(PositionVector& result, const PositionVector& a, const PositionVector& b) {
    for (unsigned i = 0; i < 3; ++i) result.set(i, static_cast<PositionWide>(a[i]) - b[i]);
}

bool has_horizontal_direction(const PositionVector& direction) {
    return !(__builtin_fabsl(direction[0]) < 0.001) || !(__builtin_fabsl(direction[1]) < 0.001);
}

void normalize_horizontal(PositionVector& vector) {
    vector.axes[2].value = 0.0f;
    normalize_position_vector(vector);
}

// 1001A3A0 / 1001B320: compile one cyclic leg from the neighboring file rows.
template<class Segment>
void compile_segment(void* object, int index, float start) {
    constexpr bool banking = sizeof(Segment) == sizeof(BankingPositionRow);
    auto* const rows = position_rows<Segment>(object);
    const auto count = position_field<int>(object, 0x90);
    auto& row = rows[index];
    auto& leg = row.leg;
    const auto previous = [count](int i) { return (count - 1 + i) % count; };
    const auto next = [count](int i) { return (i + 1) % count; };
    const auto& before = rows[previous(index)].leg.key;
    const auto& after = rows[next(index)].leg.key;
    const auto& point = leg.key.coordinate;
    row.start = start;

    subtract_points(leg.inbound, point, before.coordinate);
    normalize_position_vector(leg.inbound);
    subtract_points(leg.outbound, after.coordinate, point);
    normalize_position_vector(leg.outbound);
    if constexpr (banking)
        row.horizontal_outbound = round_position_float(position_sqrt(position_square(leg.outbound[1]) + position_square(leg.outbound[0])));
    subtract_points(leg.backward, before.coordinate, point);
    normalize_position_vector(leg.backward);

    bool back_heading_found = false;
    for (int from = index, to = previous(index);; from = to, to = previous(to)) {
        subtract_points(leg.arriving_heading, rows[from].leg.key.coordinate, rows[to].leg.key.coordinate);
        if (has_horizontal_direction(leg.arriving_heading)) {
            normalize_horizontal(leg.arriving_heading);
            back_heading_found = true;
            break;
        }
        if (previous(to) == previous(index)) {
            leg.arriving_heading = default_position_heading;
            break;
        }
    }
    for (int from = index, to = next(index);; from = to, to = next(to)) {
        subtract_points(leg.departing_heading, rows[to].leg.key.coordinate, rows[from].leg.key.coordinate);
        if (has_horizontal_direction(leg.departing_heading)) {
            normalize_horizontal(leg.departing_heading);
            break;
        }
        // The forward search does not advance if the backward search found a heading.
        if (back_heading_found) break;
        if (next(to) == next(index)) {
            leg.departing_heading = default_position_heading;
            break;
        }
    }

    const PositionWide speed = position_field<float>(object, 4);
    row.pauses = !(leg.key.pause < 0.001);
    if (row.pauses) {
        const PositionWide duration = (static_cast<PositionWide>(leg.key.radius) + leg.key.radius) / speed;
        row.acceleration_time = round_position_float(duration);
        const PositionWide acceleration = speed / duration;
        leg.acceleration = round_position_float(acceleration);
        if constexpr (banking)
            row.horizontal_acceleration = round_position_float(
                position_sqrt(position_square(leg.outbound[1]) + position_square(leg.outbound[0])) * acceleration);
    } else if constexpr (banking) {
        row.horizontal_acceleration = 0.0f;
    }

    PositionVector difference;
    subtract_points(difference, point, after.coordinate);
    const PositionWide reciprocal = 1.0L / speed;
    if (row.pauses) {
        const PositionWide sum = banking ? position_square(difference[2]) + position_square(difference[1])
                                 : position_square(difference[2]) + position_square(difference[0]);
        const PositionWide length = position_sqrt(sum + position_square(difference[banking ? 0 : 1]));
        leg.straight_end = round_position_float((length - leg.key.radius - after.radius) * reciprocal +
                                   row.acceleration_time + leg.key.pause);
    } else {
        const PositionWide length = position_sqrt(position_square(difference[2]) + position_square(difference[1]) + position_square(difference[0]));
        leg.straight_end = round_position_float((length - after.radius) * reciprocal);
    }
    const PositionWide arrival_distance = static_cast<PositionWide>(after.radius) * (after.pause < 0.001 ? 1 : 2);
    leg.end = round_position_float(reciprocal * arrival_distance + leg.straight_end);
}

// 1001A290 / 1001B210: the instance owns this derived copy, not the file keys.
template<class Segment>
void compile_position(void* object, const TsoPositionPath* source) {
    if (!source || source->count <= 0) return;
    auto& count = position_field<int>(object, 0x90);
    count = source->count;
    void* allocation = object;
    const bool allocated = ::_memAlloc(&allocation, static_cast<Word>(count) * sizeof(Segment)) != 0;
    auto* rows = static_cast<Segment*>(allocated ? allocation : nullptr);
    position_field<Segment*>(object, 0x8c) = rows;
    // Both stock setup paths proceed after a failed derived-row allocation.
    for (int i = 0; i < count; ++i) {
        if (const auto* key = position_key(*source, i)) {
            auto& row = rows[i].leg.key;
            copy_position_words(&row, key, 5);
            if (row.radius < 0.01f) row.radius = 0.01f;
        }
    }
    auto& duration = position_field<float>(object, 0x94);
    duration = 0.0f;
    for (int i = 0; i < count; ++i) {
        compile_segment<Segment>(object, i, duration);
        duration = round_position_float(static_cast<PositionWide>(position_rows<Segment>(object)[i].leg.end) + duration);
    }
}

void __attribute__((thiscall)) release_position(void* object) {
    if (object) method<void*>(object, 0, Word{1});
}

template<class Segment>
void __attribute__((thiscall)) set_position_start(void* object, int index) {
    if (index <= 0 || index >= position_field<int>(object, 0x90)) return;
    constexpr auto index_offset = sizeof(Segment) == sizeof(BankingPositionRow) ? 0x7c : 0x3c;
    position_field<int>(object, index_offset) = index;
    const auto* const row = position_rows<Segment>(object) + index;
    position_field<Word>(object, 8) = load<Word>(row, offsetof(Segment, start));
}

template<unsigned Offset>
void* __attribute__((thiscall)) get_position_pose(void* object, void* position, void* matrix) {
    if (position) copy_position_words(position, position_bytes(object, Offset), 3);
    if (matrix) copy_position_words(matrix, position_bytes(object, Offset + 0x0c), 9);
    return position;
}

template<unsigned Offset>
void* __attribute__((thiscall)) get_position_velocity(void* object, void* velocity) {
    if (velocity) copy_position_words(velocity, position_bytes(object, Offset), 3);
    return velocity;
}

void __attribute__((thiscall)) publish_position_pose(void* object) {
    copy_position_words(position_bytes(object, 0x4c), position_bytes(object, 0x0c), 12);
    copy_position_words(position_bytes(object, 0x80), position_bytes(object, 0x40), 3);
    position_field<Word>(object, 0x7c) = position_field<Word>(object, 0x3c);
}

extern const void* const position_base_table[9];
extern const void* const position_planar_table[9];
extern const void* const position_banking_table[9];

void* __attribute__((thiscall)) delete_base_position(void* object, Word flags) {
    position_field<const void*>(object, 0) = position_base_table;
    if (flags & 1) ::_memFree(object);
    return object;
}

template<class Segment>
const void* position_table() {
    if constexpr (sizeof(Segment) == sizeof(BankingPositionRow)) return position_banking_table;
    else return position_planar_table;
}

template<class Segment>
void* __attribute__((thiscall)) delete_position(void* object, Word flags) {
    position_field<const void*>(object, 0) = position_table<Segment>();
    if (auto* const rows = position_rows<Segment>(object)) {
        ::_memFree(rows);
        position_field<Segment*>(object, 0x8c) = nullptr;
    }
    position_field<const void*>(object, 0) = position_base_table;
    if ((flags & 1) && object) ::_memFree(object);
    return object;
}

template<class Segment>
void* construct_position(void* object, const TsoPositionPath* source, Word speed) {
    position_field<Word>(object, 4) = speed;
    position_field<Word>(object, 8) = 0;
    position_field<Word>(object, 0x3c) = 0;
    position_field<Word>(object, 0x7c) = 0;
    position_field<Segment*>(object, 0x8c) = nullptr;
    position_field<Word>(object, 0x94) = 0;
    position_field<const void*>(object, 0) = position_table<Segment>();
    if (source) {
        if (const auto* const first = position_key(*source, 0)) {
            copy_position_words(position_bytes(object, 0x4c), first, 3);
            copy_position_words(position_bytes(object, 0x0c), first, 3);
        }
    }
    compile_position<Segment>(object, source);
    for (unsigned component = 12; component; component -= 4)
        position_field<Word>(object, 0x7c + component) = 0;
    for (unsigned component = 12; component; component -= 4)
        position_field<Word>(object, 0x3c + component) = 0;
    return object;
}


inline bool not_above(PositionWide first, PositionWide second) { return !(first > second); }

template<class Segment>
int select_position_segment(void* object, const Segment* rows, int count, PositionWide phase) {
    auto& selected = position_field<int>(object, 0x3c);
    const auto end = [&](int index) {
        return index + 1 < count ? rows[index + 1].start : position_field<float>(object, 0x94);
    };
    // The first two tests treat unordered comparisons like "too early".
    const auto in_range = [&](int index) {
        return phase >= rows[index].start && phase <= end(index);
    };
    if (in_range(selected)) return selected;
    selected = selected + 1 < count ? selected + 1 : 0;
    if (in_range(selected)) return selected;

    for (int lower = 0, upper = count - 1; lower <= upper;) {
        const int middle = (lower + upper) / 2;
        selected = middle;
        if (middle < 0 || middle >= position_field<int>(object, 0x90)) break;
        const auto end_time = end(middle);
        if (!(phase >= rows[middle].start)) {
            if (phase > end_time) lower = middle + 1;
            else upper = middle - 1;
        } else {
            if (phase <= end_time) return middle;
            lower = middle + 1;
        }
    }
    selected = 0;
    return 0;
}

void update_position_vector(void* destination, const PositionVector& direction, PositionWide scale) {
    for (unsigned i = 0; i != 3; ++i)
        binding_store_float(position_bytes(destination, i * 4), scale * direction[i]);
}

void set_position_along_leg(void* object, const PositionLeg& leg, const PositionVector& direction,
                            PositionWide distance) {
    for (unsigned i = 0; i != 3; ++i)
        binding_store_float(position_bytes(object, 0x0c + i * 4), distance * direction[i] + leg.key.coordinate[i]);
}

void blend_position_heading(PositionVector& heading, const PositionLeg& leg, float distance) {
    const PositionWide remaining = 1.0L - static_cast<PositionWide>(distance) / leg.key.radius;
    const PositionWide outgoing = 1.0L - position_square(remaining);
    const PositionWide incoming = 1.0L - outgoing;
    for (unsigned i = 0; i != 3; ++i) {
        const auto before = round_position_float(leg.arriving_heading[i] * incoming);
        const auto after = round_position_float(leg.departing_heading[i] * outgoing);
        heading.set(i, static_cast<PositionWide>(before) + after);
    }
    normalize_position_vector(heading);
}

// Smooth a turn through the current or next control point. Stock tests the
// Y component twice, so a turn with a tiny Y tangent uses the fallback.
template<bool Banking, bool Entering>
bool curve_position_turn(void* object, const PositionLeg& corner,
                          const PositionLeg& current, float fraction, PositionVector& heading) {
    PositionVector tangent;
    const PositionWide t = fraction;
    const PositionWide u = 1.0L - t;
    const PositionWide tt = position_square(t);
    const float middle_weight = round_position_float(1.0L - (t + t));
    const PositionWide first_weight = t - 1.0L;
    const float stored_first_weight = round_position_float(first_weight);
    for (unsigned i = 0; i != 3; ++i) {
        const PositionWide center = corner.key.coordinate[i];
        const auto a = corner.key.radius * static_cast<PositionWide>(corner.backward[i]) + center;
        const auto b = corner.key.radius * static_cast<PositionWide>(corner.outbound[i]) + center;
        // Inbound Z and outbound Y/Z spill to binary32. The other endpoints stay wide.
        const PositionWide first = i == 2 ? round_position_float(a) : a;
        const PositionWide last = i != 0 ? round_position_float(b) : b;
        const auto weighted_center = center * t;
        binding_store_float(position_bytes(object, 0x0c + i * 4),
                            (first * u + (weighted_center + weighted_center)) * u + tt * last);
        const PositionWide center_term = static_cast<PositionWide>(middle_weight) * center;
        const PositionWide last_term = t * last;
        const PositionWide first_term = (Banking && !Entering && i == 0 ? first_weight : stored_first_weight) * first;
        const PositionWide d = Banking && !Entering ? (first_term + last_term) + center_term
                                             : (center_term + first_term) + last_term;
        tangent.set(i, d + d);
    }
    normalize_position_vector(tangent);
    const bool curved = !(__builtin_fabsl(tangent[1]) < 1e-5);
    if (curved) {
        copy_position_words(&heading, &tangent, 2);
        normalize_horizontal(heading);
    } else {
        heading = current.departing_heading;
    }
    update_position_vector(position_bytes(object, 0x40), curved ? tangent : current.outbound,
                            position_field<float>(object, 4));
    return curved;
}

float position_bank(const PositionLeg& corner, float speed, float fraction, bool entering) {
    const PositionWide doubled_time = (2.0L / speed) * corner.key.radius;
    float roll = 0.0f;
    if (not_above(doubled_time, 20.0f)) {
        PositionVector cross;
        cross.set(0, static_cast<PositionWide>(corner.outbound[1]) * corner.inbound[2] -
                     static_cast<PositionWide>(corner.inbound[1]) * corner.outbound[2]);
        cross.set(1, static_cast<PositionWide>(corner.inbound[0]) * corner.outbound[2] -
                     static_cast<PositionWide>(corner.outbound[0]) * corner.inbound[2]);
        cross.set(2, static_cast<PositionWide>(corner.inbound[1]) * corner.outbound[0] -
                     static_cast<PositionWide>(corner.outbound[0]) * corner.inbound[1]);
        const PositionWide dot = static_cast<PositionWide>(corner.inbound[2]) * corner.outbound[2] +
                         static_cast<PositionWide>(corner.inbound[1]) * corner.outbound[1] +
                         static_cast<PositionWide>(corner.inbound[0]) * corner.outbound[0];
        if (dot < 0) normalize_position_vector(cross);
        const auto time = round_position_float(doubled_time);
        roll = round_position_float((1.0L - static_cast<PositionWide>(time) * 0.05f) * dxg_crt_asin_10086950(cross[2]));
    }
    if (entering && fraction < 0.3f)
        roll = round_position_float((1.0L - position_square(1.0L - static_cast<PositionWide>(fraction) * 3.33333325f)) * roll);
    else if (!entering && fraction > 0.7f)
        roll = round_position_float(position_square(1.0L - (static_cast<PositionWide>(fraction) - 0.7f) * 3.33333325f) * roll);
    return roll;
}

// 1001A720 / 1001B700: sample the cyclic path, including dwell and turn intervals.
template<class Segment>
void __attribute__((thiscall)) update_position(void* object, float time) {
    constexpr bool banking = sizeof(Segment) == sizeof(BankingPositionRow);
    const auto* const rows = position_rows<Segment>(object);
    const int count = position_field<int>(object, 0x90);
    if (!rows || count < 1) return;

    const auto speed = position_field<float>(object, 4);
    const auto phase = dxg_crt_tso_remainder_1008691a(static_cast<PositionWide>(time) + position_field<float>(object, 8),
                                             position_field<float>(object, 0x94));
    const int current = select_position_segment(object, rows, count, phase);
    const auto& segment = rows[current];
    const auto& next = rows[(current + 1) % count];
    const auto& leg = segment.leg;
    auto* const velocity = position_bytes(object, 0x40);
    const float elapsed = round_position_float(phase - segment.start);
    PositionVector heading;
    float roll = 0.0f;
    float pitch = 0.0f;
    if (elapsed > leg.straight_end) {
        const PositionWide remaining = static_cast<PositionWide>(leg.end) - elapsed;
        if (next.pauses) {
            const PositionWide distance = position_square(remaining) * next.leg.acceleration * 0.5L;
            heading = leg.departing_heading;
            set_position_along_leg(object, next.leg, next.leg.backward, distance);
            update_position_vector(velocity, leg.outbound, remaining * next.leg.acceleration);
            if constexpr (banking) {
                const PositionWide progress = distance / next.leg.key.radius;
                const auto ratio = round_position_float(not_above(progress, 1.0L) ? progress : 1.0L);
                const PositionWide amplitude = not_above(next.horizontal_acceleration, 25.0f)
                    ? static_cast<PositionWide>(next.horizontal_acceleration) * 0.04f * -0.523598790f
                    : -0.523598790f;
                const PositionWide envelope = not_above(ratio, 0.7f)
                    ? (0.7f - static_cast<PositionWide>(ratio)) * 1.42857146f
                    : (static_cast<PositionWide>(ratio) - 0.7f) * 3.33333325f;
                pitch = round_position_float((binding_cos((2.0L - envelope) * 3.14159265) + 1.0L) * 0.5L * amplitude);
            }
        } else {
            const float fraction = round_position_float((1.0L - remaining * speed / next.leg.key.radius) * 0.5L);
            const bool curved = curve_position_turn<banking, true>(object, next.leg, leg, fraction, heading);
            if constexpr (banking) {
                if (curved) roll = position_bank(next.leg, speed, fraction, true);
            } else {
                (void)curved;
            }
        }
    } else if (segment.pauses) {
        if (elapsed < leg.key.pause) {
            copy_position_words(position_bytes(object, 0x0c), &leg.key.coordinate, 3);
            heading = leg.arriving_heading;
            for (unsigned i = 0; i != 12; i += 4) position_field<Word>(velocity, i) = 0;
        } else {
            const PositionWide active = static_cast<PositionWide>(elapsed) - leg.key.pause;
            const float active_time = round_position_float(active);
            const PositionWide traveled = active * leg.acceleration * active_time * 0.5L;
            const auto distance = round_position_float(traveled);
            if (traveled < leg.key.radius) {
                blend_position_heading(heading, leg, distance);
                update_position_vector(velocity, leg.outbound, static_cast<PositionWide>(active_time) * leg.acceleration);
                set_position_along_leg(object, leg, leg.outbound, distance);
                if constexpr (banking) {
                    const PositionWide amplitude = not_above(segment.horizontal_acceleration, 25.0f)
                        ? static_cast<PositionWide>(segment.horizontal_acceleration) * 0.04f * 0.523598790f
                        : 0.523598790f;
                    // The forward acceleration branch keeps its initial ratio at 1.
                    pitch = round_position_float((binding_cos(3.14159265) + 1.0L) * 0.5L * amplitude);
                }
            } else {
                heading = leg.departing_heading;
                update_position_vector(velocity, leg.outbound, speed);
                const PositionWide offset = (static_cast<PositionWide>(active_time) - segment.acceleration_time) * speed + leg.key.radius;
                set_position_along_leg(object, leg, leg.outbound, offset);
            }
        }
    } else {
        const PositionWide traveled = static_cast<PositionWide>(elapsed) * speed;
        if (traveled < leg.key.radius) {
            const float fraction = round_position_float(static_cast<PositionWide>(round_position_float(traveled)) /
                                           (static_cast<PositionWide>(leg.key.radius) + leg.key.radius) + 0.5L);
            const bool curved = curve_position_turn<banking, false>(object, leg, leg, fraction, heading);
            if constexpr (banking) {
                if (curved) roll = position_bank(leg, speed, fraction, false);
            } else {
                (void)curved;
            }
        } else {
            heading = leg.departing_heading;
            set_position_along_leg(object, leg, leg.outbound, traveled);
            update_position_vector(velocity, leg.outbound, speed);
        }
    }

    auto* const matrix = position_bytes(object, 0x18);
    if constexpr (banking) {
        dxg_scene_rotation_matrix_100609c0(reinterpret_cast<float*>(matrix), round_position_float(binding_atan(heading[1], heading[0])), pitch, roll);
    } else {
        position_field<Word>(matrix, 0) = __builtin_bit_cast(Word, heading[0]);
        position_field<Word>(matrix, 0x0c) = __builtin_bit_cast(Word, heading[1]);
        position_field<Word>(matrix, 0x18) = __builtin_bit_cast(Word, heading[2]);
        position_field<Word>(matrix, 0x08) = 0;
        position_field<Word>(matrix, 0x14) = 0;
        position_field<Word>(matrix, 0x20) = 0x3f800000;
        binding_store_float(matrix + 4, static_cast<PositionWide>(heading[2]) * 0.0L - heading[1]);
        binding_store_float(matrix + 0x10, static_cast<PositionWide>(heading[0]) - round_position_float(static_cast<PositionWide>(heading[2]) * 0.0L));
        binding_store_float(matrix + 0x1c, static_cast<PositionWide>(heading[1]) * 0.0L -
                                           static_cast<PositionWide>(heading[0]) * 0.0L);
    }
}

const void* const position_base_table[9] = { // 10097830
    reinterpret_cast<const void*>(&delete_base_position),
    reinterpret_cast<const void*>(&pure_call_10085c1c), reinterpret_cast<const void*>(&pure_call_10085c1c),
    reinterpret_cast<const void*>(&pure_call_10085c1c), reinterpret_cast<const void*>(&pure_call_10085c1c),
    reinterpret_cast<const void*>(&pure_call_10085c1c), reinterpret_cast<const void*>(&pure_call_10085c1c),
    reinterpret_cast<const void*>(&pure_call_10085c1c), reinterpret_cast<const void*>(&pure_call_10085c1c),
};
const void* const position_planar_table[9] = { // 1009780C
    reinterpret_cast<const void*>(&delete_position<PlanarPositionRow>),
    reinterpret_cast<const void*>(&release_position),
    reinterpret_cast<const void*>(&set_position_start<PlanarPositionRow>),
    reinterpret_cast<const void*>(&update_position<PlanarPositionRow>),
    reinterpret_cast<const void*>(&publish_position_pose),
    reinterpret_cast<const void*>(&get_position_pose<0x4c>),
    reinterpret_cast<const void*>(&get_position_velocity<0x80>),
    reinterpret_cast<const void*>(&get_position_pose<0x0c>),
    reinterpret_cast<const void*>(&get_position_velocity<0x40>),
};
const void* const position_banking_table[9] = { // 10097868
    reinterpret_cast<const void*>(&delete_position<BankingPositionRow>),
    reinterpret_cast<const void*>(&release_position),
    reinterpret_cast<const void*>(&set_position_start<BankingPositionRow>),
    reinterpret_cast<const void*>(&update_position<BankingPositionRow>),
    reinterpret_cast<const void*>(&publish_position_pose),
    reinterpret_cast<const void*>(&get_position_pose<0x4c>),
    reinterpret_cast<const void*>(&get_position_velocity<0x80>),
    reinterpret_cast<const void*>(&get_position_pose<0x0c>),
    reinterpret_cast<const void*>(&get_position_velocity<0x40>),
};

// 1001C560 selects by path type. 10022470 transfers the created position source.
void* make_tso_position_source(const TsoPositionPath& path, Word option, Word type) {
    if (type != 0 && type != 1) return nullptr;
    void* storage = reinterpret_cast<void*>(static_cast<std::uintptr_t>(type));
    if (!::_memAlloc(&storage, 0x98) || !storage) return nullptr;
    return type == 0 ? construct_dxg_tso_position_1001a180(storage, nullptr, &path, option)
                     : construct_dxg_tso_position_1001b100(storage, nullptr, &path, option);
}

void set_tso_position_source(CompiledTsoInstance& instance, void* source) {
    if (auto* previous = instance.position_source) method<void>(previous, 4);
    instance.position_source = source;
}

// 1005D2B0, 1005D480, 1005D600 and 1005D650 take borrowed scene-list entries.
struct TsoSceneLink {
    CompiledTsoInstance* instance;
    TsoSceneLink* next;
};
struct TsoWindLink {
    CompiledTsoInstance* instance;
    void* scalar;
    TsoWindLink* next;
};
struct TsoNamedLink {
    CompiledTsoInstance* instance;
    char name[32];
    TsoNamedLink* next;
};
NR_ASSERT_LAYOUT_32((sizeof(TsoSceneLink) == 0x08 && sizeof(TsoWindLink) == 0x0c && sizeof(TsoNamedLink) == 0x28), "");

template<class Link, class Initialize>
void prepend_tso_scene_link(Byte* scene, unsigned offset, CompiledTsoInstance* instance, Initialize initialize) {
    if (auto* link = allocate_tso_storage<Link>()) {
        link->instance = instance;
        initialize(*link);
        auto& head = packed_cell<Link*>(scene, offset).value;
        link->next = head;
        head = link;
    }
}

void install_tso_timed_inputs(CompiledTsoInstance& instance, const double* time, Int count) {
    // 10022290 writes the count and borrowed timer before attempting allocation.
    instance.timed_count = count;
    instance.scene_time = time;
    instance.timed_inputs = allocate_tso_storage<TimedTsoInput>(static_cast<Word>(count) * sizeof(TimedTsoInput));
}

void set_tso_timed_input(CompiledTsoInstance& instance, Int index, TimedTsoInput input) {
    // 100222E0 can be called even when allocation failed.
    if (auto* rows = instance.timed_inputs; rows && index >= 0 && index < instance.timed_count) {
        auto& row = static_cast<volatile TimedTsoInput*>(rows)[index];
        row.scalar = input.scalar;
        row.ticks = input.ticks;
        row.rate_bits = input.rate_bits;
    }
}

void set_tso_attachment_pose(Byte* attachment, const void* descriptor, unsigned offset, unsigned slot) {
    using nr2003::core::binding_store_float;
    float x, y, z;
    binding_store_float(&z, load<double>(descriptor, offset + 0x10));
    binding_store_float(&y, load<double>(descriptor, offset + 0x08));
    binding_store_float(&x, load<double>(descriptor, offset));
    method<void>(attachment + 0x2c, slot, x, y, z);
}

bool place_tso_point_lights(const Byte* attachment, const void* bundle) {
    auto* it = load<void* const*>(bundle, 0x2c);
    const auto* const end = it + load<Int>(bundle, 0x20);
    bool complete = true;
    for (; it != end; ++it) {
        auto* const source = static_cast<const Byte*>(*it);
        void* output;
        if (!create_dxg_point_light_10017110(nullptr, nullptr, &output)) {
            complete = false;
            continue;
        }
        auto* const light = static_cast<Byte*>(output);
        // 10022115..100221A6: complete PointLight at +0, compiled root at +4.
        std::memcpy(light + 0x30, source + 0x30, 0x2c);
        DxgSceneVector origin, rotated;
        method<void>(light, 0x14, &origin);
        dxg_scene_transform_direction_100607c0(&rotated, reinterpret_cast<const float*>(attachment + 0x50), &origin);
        using nr2003::core::binding_store_float;
        binding_store_float(&origin.x, static_cast<long double>(rotated.x) + load<float>(attachment, 0x44));
        binding_store_float(&origin.y, static_cast<long double>(rotated.y) + load<float>(attachment, 0x48));
        binding_store_float(&origin.z, static_cast<long double>(rotated.z) + load<float>(attachment, 0x4c));
        method<void>(light, 0x08, origin.x, origin.y, origin.z);
        method<Word>(dxg_light_scene_100c58a0, 0xe4, light);
    }
    return complete;
}

} // namespace

float __cdecl reduce_dxg_switch_state_1008691a(float value, float period) {
    return round_position_float(dxg_crt_tso_remainder_1008691a(value, period));
}

// 1001A180 and 1001B100: the concrete objects both occupy 0x98 bytes.
void* __fastcall construct_dxg_tso_position_1001a180(void* storage, void*, const void* path, Word speed) {
    return construct_position<PlanarPositionRow>(storage, static_cast<const TsoPositionPath*>(path), speed);
}

void* __fastcall construct_dxg_tso_position_1001b100(void* storage, void*, const void* path, Word speed) {
    return construct_position<BankingPositionRow>(storage, static_cast<const TsoPositionPath*>(path), speed);
}

// 10021E30. The registered builder returns the complete root, not its +8 archive view.
void* __cdecl build_dxg_descriptor_10021e30(void* descriptor, Word first, Word second) {
    auto* const resource = acquire_dxg_resource_reader_10007060(load<void*>(descriptor, 0x50), first, second);
    if (!resource) return nullptr;
    auto* const storage = allocate_tso_storage<CompiledTsoInstance>();
    if (!storage) {
        release_node_100073d0(resource);
        return nullptr;
    }
    auto* const instance = construct_instance_10021dd0(storage);
    auto* const attachment_storage = allocate_tso_storage<Byte>(0xb4);
    if (!attachment_storage) {
        release_node_100073d0(instance);
        release_node_100073d0(resource);
        return nullptr;
    }
    auto* const attachment = static_cast<Byte*>(construct_dxg_scene_attachment_100243f0(attachment_storage));
    const auto bundle = [&] { return load<void*>(resource, 0x2c); };
    auto* const child = load<Byte*>(bundle(), 8);
    store(attachment, 0x40, child);
    retain_node_archive_1004a690(child + 8);
    store(attachment, 0x0c, load<Word>(load<const void*>(bundle(), 8), 0x0c));
    set_tso_attachment_pose(attachment, descriptor, 0x0c, 0);
    set_tso_attachment_pose(attachment, descriptor, 0x24, 8);
    instance->attachment = attachment;
    instance->resource = resource;

    auto* scene = static_cast<Byte*>(dxg_light_scene_100c58a0);
    if (scene) {
        if (const auto* settings = load<const Byte*>(descriptor, 0x3c); settings && *settings) {
            if (const auto* path = get_tso_position_path(scene, reinterpret_cast<const char*>(settings))) {
                settings = load<const Byte*>(descriptor, 0x3c);
                if (auto* source = make_tso_position_source(*path, load<Word>(settings, 0x24),
                                                           load<Word>(settings, 0x28))) {
                    method<void>(source, 8, load<Word>(load<const void*>(descriptor, 0x3c), 0x20));
                    set_tso_position_source(*instance, source);
                    prepend_tso_scene_link<TsoSceneLink>(static_cast<Byte*>(dxg_light_scene_100c58a0),
                                                       0x2413a, instance, [](auto&) {});
                }
            }
            scene = static_cast<Byte*>(dxg_light_scene_100c58a0);
        }
    }
    if (scene && bundle() && load<const Byte*>(descriptor, 0x44)) {
        if (const auto count = load<Int>(descriptor, 0x48); count > 0) {
            install_tso_timed_inputs(*instance, reinterpret_cast<const double*>(scene + 0x24152), count);
            for (Int index = 0; index < load<Int>(descriptor, 0x48); ++index) {
                const auto offset = static_cast<Word>(index) * 0x28;
                void* scalar = nullptr;
                const auto* const name = load<const char*>(descriptor, 0x44) + offset;
                if (lookup_dxg_world_switch_10026660(bundle(), nullptr, name, &scalar) == 1) {
                    const auto* const row = load<const Byte*>(descriptor, 0x44) + offset;
                    set_tso_timed_input(*instance, index, {scalar, load<Int>(row, 0x20), load<Word>(row, 0x24)});
                } else {
                    set_tso_timed_input(*instance, index, {});
                }
            }
            prepend_tso_scene_link<TsoSceneLink>(static_cast<Byte*>(dxg_light_scene_100c58a0),
                                               0x24146, instance, [](auto&) {});
            scene = static_cast<Byte*>(dxg_light_scene_100c58a0);
        }
    }
    if (scene && load<Word>(descriptor, 0x40) == 1) {
        void* scalar = nullptr;
        lookup_dxg_world_switch_10026660(bundle(), nullptr, "wind_speed", &scalar);
        prepend_tso_scene_link<TsoWindLink>(static_cast<Byte*>(dxg_light_scene_100c58a0), 0x2415a, instance,
                                          [scalar](auto& link) { link.scalar = scalar; });
        scene = static_cast<Byte*>(dxg_light_scene_100c58a0);
    }
    if (scene) {
        if (const auto* name = load<const char*>(descriptor, 0x4c); name && *name) {
            prepend_tso_scene_link<TsoNamedLink>(scene, 0x2416b, instance, [name](auto& link) {
                copy_bounded_10086000(link.name, name, sizeof(link.name));
                link.name[31] = '\0';
            });
            scene = static_cast<Byte*>(dxg_light_scene_100c58a0);
        }
    }
    if (scene) {
        if (const auto* world = bundle(); world && !place_tso_point_lights(attachment, world)) {
            // Native releases both the root and the original acquisition on this path.
            release_node_100073d0(instance);
            release_node_100073d0(resource);
            return nullptr;
        }
    }
    return instance;
}

// 100065E0 uploads the main car shader registers, then tail-calls 10006D70.
void __cdecl setup_dxg_mega_shader_100065e0(std::uint8_t* packet) {
    auto* const renderer = dxg_active_renderer_100b5aa0;
    auto* const device = renderer_device(renderer);
    if (!device || !packet || !dxg_main_vertex_shader_100b5894 || !dxg_main_pixel_shader_100b5898)
        return;

    const auto upload = [device](Word first, const float* data, Word count) {
        device_method<Int>(device, 0x13c, first, data, count);
    };

    // Pack contiguous c0..c37 (38 float4s) and c60..c61 (2 float4s) into two bulk uploads
    // instead of 22 individual SetVertexShaderConstant COM calls per car sub-mesh.
    float c0_37[38 * 4]{};
    auto set_scalar = [&c0_37](unsigned reg, float value) {
        c0_37[reg * 4] = value;
    };

    store(renderer, 0x35, Word{0});
    float projection[16], world[16], view[16];
    float world_view[16], view_projection[16], world_view_projection[16];
    get_dxg_transform_1000bc40(renderer, nullptr, 3, projection);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, world);
    get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 2, view);
    dxg_traversal_multiply_matrix_10062724(world_view, world, view);
    dxg_traversal_multiply_matrix_10062724(view_projection, view, projection);
    dxg_traversal_multiply_matrix_10062724(world_view_projection, world_view, projection);
    transpose_dxg_projection_1006296d(&c0_37[0 * 4], world);
    transpose_dxg_projection_1006296d(&c0_37[4 * 4], world_view);
    transpose_dxg_projection_1006296d(&c0_37[8 * 4], view_projection);
    transpose_dxg_projection_1006296d(&c0_37[12 * 4], world_view_projection);

    const auto& light = dxg_directional_light_100c56f0;
    for (unsigned i = 0; i != 3; ++i) c0_37[16 * 4 + i] = -light[16 + i];
    c0_37[16 * 4 + 3] = 1.0f;
    for (unsigned i = 0; i != 3; ++i) c0_37[17 * 4 + i] = light[9 + i];
    c0_37[17 * 4 + 3] = 1.0f;
    for (unsigned i = 0; i != 3; ++i) c0_37[18 * 4 + i] = light[1 + i];
    c0_37[18 * 4 + 3] = 1.0f;

    const auto* const eye = method<const void*>(dxg_scene_view_100c589c, 0x20);
    std::memcpy(&c0_37[19 * 4], eye, 3 * sizeof(float));
    c0_37[19 * 4 + 3] = 1.0f;
    // Native sets only c20.x; the embedded shader never reads c20.yzw.
    set_scalar(20, 0x1.400002p+2f);

    float environment_rotation[16];
    const float roll = packed_cell<float>(dxg_active_renderer_100b5aa0, 0x11).value;
    dxg_traversal_roll_matrix_10063220(environment_rotation, roll);
    transpose_dxg_projection_1006296d(&c0_37[21 * 4], environment_rotation);

    float lightmap_origin[3], basis[9];
    transform_dxg_shape_point_10053a70(dxg_scene_scope_100c58a4, nullptr, lightmap_origin, packet + 0x28);
    transform_dxg_shape_basis_10053ac0(dxg_scene_scope_100c58a4, nullptr, basis, packet + 0x34);
    float lightmap_orientation[16]{};
    for (unsigned row = 0; row != 3; ++row)
        std::memcpy(lightmap_orientation + 4 * row, basis + 3 * row, 3 * sizeof(float));
    transpose_dxg_projection_1006296d(&c0_37[25 * 4], lightmap_orientation);
    for (unsigned i = 0; i != 3; ++i) c0_37[29 * 4 + i] = -lightmap_origin[i];
    c0_37[29 * 4 + 3] = 1.0f;
    set_scalar(30, 0.1f);
    set_scalar(31, 10.0f);

    const auto* const dimensions = dxg_active_renderer_100b5aa0;
    const auto extended_word = [](const void* object, unsigned offset) {
        return static_cast<long double>(static_cast<std::int64_t>(load<Word>(object, offset)));
    };
    const auto viewport_width = extended_word(dimensions, 0x9dab);
    const auto viewport_height = extended_word(dimensions, 0x9daf);
    set_scalar(32, static_cast<float>(extended_word(packet, 0x04) / viewport_width));
    set_scalar(33, static_cast<float>(extended_word(packet, 0x08) / viewport_height));
    set_scalar(34, inverse_mega_shader_texture_size(packet, 0x14));
    set_scalar(35, inverse_mega_shader_texture_size(packet, 0x18));
    set_scalar(36, static_cast<float>(extended_word(packet, 0x0c) / viewport_width));
    set_scalar(37, static_cast<float>(extended_word(packet, 0x10) / viewport_height));

    upload(0, c0_37, 38);
    const float c60_61[2 * 4]{
        1.01f, 0.0f, 0.8f, -2.0f,
        0.4f, 0.5f, 1.0f, -1.0f,
    };
    upload(60, c60_61, 2);
    device_method<Int>(device, 0x130, static_cast<Word>(dxg_main_vertex_shader_100b5894));
    const Word pixel_shader = dxg_main_pixel_shader_100b5898;
    using SetPixelShader = Int (__stdcall*)(void*, Word);
    const auto set_pixel_shader = load<SetPixelShader>(load<const void*>(device), 0x160);
    dxg_mega_shader_active_100b589c = 1;
    set_pixel_shader(device, pixel_shader);
    set_mega_shader_filters();
}

// 10009D20 forwards the published device configuration, not the receiver.
void __fastcall reset_dxg_default_filters_10009d20(DxgRenderer*) {
    set_default_filters(&dxg_device_config_100b6138);
}

// 1000C278 updates the cull cache only on an exact zero frame result.
Int __fastcall set_dxg_cull_mode_1000c278(DxgRenderer* renderer, void*, Word mode) {
    using Set = Int (__thiscall*)(void*, Word, Word);
    const auto setter = load<Set>(load<const void*>(dxg_scene_render_state_100aaf3c, 0), 8);
    const auto result = setter(dxg_scene_render_state_100aaf3c, 0x16, mode);
    if (result == 0) store(renderer, 0x9d8e, mode);
    return result;
}

// 10009A30. The receiver can differ from the published device owner.
void __fastcall reset_dxg_renderer_states_10009a30(DxgRenderer* renderer) {
    method<void>(renderer, 0x180);
    store(renderer, 0x35, Word{0x40});
    const float identity[16]{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    set_transform(dxg_active_renderer_100b5aa0, 3, identity);
    set_transform(dxg_active_renderer_100b5aa0, 0x100, identity);
    set_transform(dxg_active_renderer_100b5aa0, 2, identity);
    const Word right = load<Word>(renderer, 0x5b);
    const Word x = load<Word>(renderer, 0x53);
    const Word y = load<Word>(renderer, 0x57);
    const Word bottom = load<Word>(renderer, 0x5f);
    set_viewport(dxg_active_renderer_100b5aa0, {x, y, right - x, bottom - y, 0.0f, 1.0f});
    auto* const cullOwner = dxg_active_renderer_100b5aa0;
    if (method<Int>(dxg_scene_render_state_100aaf3c, 0x08, 0x16u, 1u) == 0)
        store(cullOwner, 0x9d8e, Word{1});

    constexpr Word renderDefaults[][2]{{7, 0}, {0x17, 8}, {0x0e, 0}, {0x2f, 0},
                                       {0x18, 1}, {0x19, 7}, {0x1d, 0}, {0x1a, 1},
                                       {0x1c, 0}, {0x28, 0}, {8, 3}, {9, 2},
                                       {0x0f, 1}, {0x1b, 1}, {0x13, 5}, {0x14, 6}};
    for (const auto& setting : renderDefaults) set_frame_state(setting[0], setting[1]);
    constexpr Word stageDefaults[]{4, 2, 0, 4, 2, 0};
    for (Word state = 0; state < 6; ++state) set_stage_state(0, state + 1, stageDefaults[state]);
    const Word material[17]{};
    method<Int>(dxg_scene_render_state_100aaf3c, 0x10, &material[0]);
    set_frame_state(0x89, 0);
    set_frame_state(0x88, 1);
    set_default_filters(&dxg_device_config_100b6138);
    if (method<Byte>(renderer, 0x15c))
        device_method<void>(renderer_device(dxg_active_renderer_100b5aa0), 0x4c,
                            reinterpret_cast<Byte*>(renderer) + 0x96b4);
    store(dxg_active_renderer_100b5aa0, 0x7b, Byte{1});
}

Int __fastcall set_dxg_viewport_1000a0d0(DxgRenderer* renderer, void*, Word x, Word y, Word width, Word height) {
    store(renderer, 0x57, y);
    store(renderer, 0x5f, y + height);
    store(renderer, 0x53, x);
    store(renderer, 0x5b, x + width);
    return set_viewport(dxg_active_renderer_100b5aa0, {x, y, width, height, 0.0f, 1.0f});
}

void __fastcall get_dxg_viewport_1000a140(DxgRenderer* renderer, void*, Word* x, Word* y, Word* width, Word* height) {
    const auto left = load<Word>(renderer, 0x53);
    store(x, 0, left);
    const auto top = load<Word>(renderer, 0x57);
    store(y, 0, top);
    const auto right = load<Word>(renderer, 0x5b);
    const auto bottom = load<Word>(renderer, 0x5f);
    store(width, 0, right - left);
    store(height, 0, bottom - top);
}

void __fastcall set_dxg_scissor_origin_1000a170(DxgRenderer* renderer, void*, Word x, Word y) {
    store(renderer, 0x63, x);
    store(renderer, 0x67, y);
}

void __fastcall get_dxg_scissor_origin_1000a190(DxgRenderer* renderer, void*, void* origin) {
    const auto x = load<Word>(renderer, 0x63);
    const auto y = load<Word>(renderer, 0x67);
    store(origin, 0, x);
    store(origin, 4, y);
}

Int __fastcall is_dxg_current_context_100097f0(DxgRenderer* renderer, void*, DxgRenderContext* context) {
    return load<DxgRenderContext*>(renderer, 0x96a4) == context;
}

DxgRenderContext* __fastcall get_dxg_current_context_10009810(DxgRenderer* renderer) {
    return load<DxgRenderContext*>(renderer, 0x96a4);
}

Int __fastcall dxg_context_has_window_10009820(DxgRenderer*, void*, DxgRenderContext* context, void* window) {
    return context && load<void*>(context, 0x1a) == window;
}

Int __fastcall dispatch_dxg_context_window_10009840(DxgRenderer*, void*, DxgRenderContext* context, void* window) {
    return method<Int>(context, 0, window);
}

void __fastcall configure_dxg_window_1000baab(DxgRenderer* renderer, void*, Byte retry, void* window, Word adapter,
                                            Word width, Word height, Word depth, Byte messageThread, Byte fullscreen) {
    store(renderer, 0x45, window);
    store(renderer, 0x52, retry);
    store(renderer, 0x10, messageThread);
    store(renderer, 0x51, fullscreen);
    store(renderer, 0x39, width);
    store(renderer, 0x3d, height);
    store(renderer, 0x41, depth);
    store(renderer, 0x4d, adapter);
}

void __fastcall set_dxg_renderer_callbacks_1000da40(DxgRenderer* renderer, void*, DxgRendererSlot first,
                                                   DxgRendererSlot second, DxgRendererSlot third) {
    store(renderer, 4, first);
    store(renderer, 8, second);
    store(renderer, 0x0c, third);
}

Int __fastcall request_dxg_display_state_1000bb77(DxgRenderer* renderer) {
    if (load<void*>(renderer, 0x96a4) && load<Byte>(dxg_active_renderer_100b5aa0, 0x52))
        method<void>(renderer, 0x160);
    return 1;
}

Int __fastcall clear_dxg_buffers_10009e80(DxgRenderer* renderer, void*, Byte flags, const void* rgba, float depth) {
    const auto height = load<Word>(renderer, 0x3d);
    const auto width = load<Word>(renderer, 0x39);
    set_viewport(dxg_active_renderer_100b5aa0, {0, 0, width, height, 0.0f, 1.0f});
    // The low three bits gate Clear, but the native call always passes 1.
    if (!(flags & 7u)) return 0;
    auto* device = load<void*>(load<const DxgRenderContext*>(renderer, 0x96a4), 0x32);
    return device_method<Int>(device, 0x90, 0u, static_cast<void*>(nullptr), 1u, load<Word>(rgba), depth, 0u);
}

void __fastcall set_dxg_scissor_1000a1b0(DxgRenderer* renderer, void*, Word x, Word y, Word width, Word height) {
    store(renderer, 0x6b, x);
    store(renderer, 0x6f, y);
    store(renderer, 0x73, width);
    store(renderer, 0x77, height);
    store(dxg_active_renderer_100b5aa0, 0x7b, Byte{1});
}

void __fastcall get_dxg_scissor_1000a1e0(DxgRenderer* renderer, void*, Word* x, Word* y, Word* width, Word* height) {
    store(x, 0, load<Word>(renderer, 0x6b));
    store(y, 0, load<Word>(renderer, 0x6f));
    store(width, 0, load<Word>(renderer, 0x73));
    store(height, 0, load<Word>(renderer, 0x77));
}

void __fastcall set_dxg_immediate_color_1000a240(DxgRenderer*, void*, const void* color) {
    const auto rgba = load<Word>(color);
    packed_cell<Word>(dxg_default_color_100b5970).value = rgba;
    const auto high = packed_cell<std::uint16_t>(dxg_default_color_100b5970, 2).value;
    dxg_immediate_color_100b5a98 = (Word(high) << 16) | (rgba & 0xffff);
}

void __fastcall draw_dxg_loop3_1000a570(DxgRenderer* renderer, void*, Int count, const void* vertices) {
    method<void>(renderer, 0x5c, count, static_cast<const void*>(nullptr), vertices);
}

void __fastcall draw_dxg_loop2_1000a590(DxgRenderer* renderer, void*, Int count, const void* vertices) {
    method<void>(renderer, 0x60, count, static_cast<const void*>(nullptr), vertices);
}

void __fastcall begin_dxg_lines_1000a710(DxgRenderer*, void*, Byte first, Byte second) {
    dxg_line_first_flag_100b5ab4 = first;
    dxg_line_second_flag_100b5ab5 = second;
    dxg_line_list_active_100b5ab6 = 1;
    reset_dxg_texture_binding_1003bd60(0);
    set_dxg_immediate_filters_10009cf0(dxg_active_renderer_100b5aa0, nullptr, 1, 1);
    const auto color = dxg_immediate_color_100b5a98;
    for (auto& vertex : dxg_line_vertices_100b5948) {
        vertex.diffuse = color;
        vertex.z = 0.5f;
        vertex.reciprocalW = 1.0f;
    }
}

// Native 1000A770 and 1000A8A0 return without touching caller data.
void __fastcall end_dxg_lines_1000a770(DxgRenderer*) {}
void __fastcall draw_dxg_textured_quads_1000a8a0(DxgRenderer*, void*, Int, const void*, const void*, const void*) {}

Int __fastcall create_dxg_convex_region_1000ba9c(DxgRenderer*, void*, void**) { return 0; }

void* __fastcall get_dxg_draw_settings_1001d7a0(DxgRenderer*) {
    return const_cast<Byte*>(reinterpret_cast<volatile Byte*>(&dxg_device_config_100b6138) + 0x3c);
}

void __fastcall set_dxg_texture_budget_1001d7b0(DxgRenderer*, void*, double fraction) {
    const bool useBase = fraction == -1.0;
    Word bits[2];
    std::memcpy(bits, &fraction, sizeof(bits));
    packed_cell<Word>(&dxg_texture_budget_scale_100a9eb0).value = bits[0];
    auto* const config = &dxg_device_config_100b6138;
    auto* const bytes = reinterpret_cast<volatile Byte*>(config);
    auto* const base = reinterpret_cast<volatile Word*>(bytes + 0x64);
    auto* const scaled = reinterpret_cast<volatile Word*>(bytes + 0x68);
    packed_cell<volatile Word*>(config, 0x60).value = base;
    packed_cell<Word>(&dxg_texture_budget_scale_100a9eb0, 4).value = bits[1];
    if (useBase || !(fraction >= 0.0 && fraction <= 1.0)) return;
    constexpr Word minimum = 0x800000;
    const auto available = *base;
    if (available <= minimum) return;
    const auto requested = static_cast<Word>(truncate_10085ce4(static_cast<long double>(available) * fraction));
    *scaled = requested < minimum ? minimum : requested;
    packed_cell<volatile Word*>(config, 0x60).value = scaled;
}

double __fastcall get_dxg_texture_budget_1001d850(DxgRenderer*) {
    if (dxg_texture_budget_scale_100a9eb0 > 1.0) return 1.0;
    if (dxg_texture_budget_scale_100a9eb0 < 0.0) return 0.0;
    if (dxg_texture_budget_scale_100a9eb0 > 1.0) return 1.0;
    return dxg_texture_budget_scale_100a9eb0;
}

double __fastcall query_dxg_texture_budget_1001d8b0(DxgRenderer* renderer) {
    return method<double>(renderer, 0xb4);
}

void __fastcall set_dxg_lod_1001d8c0(DxgRenderer*, void*, double factor) {
    dxg_lod_factor_100a9ea0 = static_cast<float>(factor);
    dxg_lod_scale_100a9ea4 = static_cast<float>(3.0L * factor + 1.0L);
    dxg_lod_bias_100a9ea8 = static_cast<float>(0.75L * factor + 0.25L);
}

float __fastcall get_dxg_lod_1001d900(DxgRenderer*) { return dxg_lod_factor_100a9ea0; }

Word __fastcall get_dxg_texture_budget_kib_1001d910(DxgRenderer*) {
    return *packed_cell<volatile Word*>(&dxg_device_config_100b6138, 0x60).value >> 10;
}

#define TEXTURE_QUERY(type, name, offset) \
    type __fastcall name(DxgRenderer*) { return packed_cell<type>(&dxg_texture_config_100b5c14, offset).value; }
TEXTURE_QUERY(Word, dxg_texture_stages_1001d920, 8)
TEXTURE_QUERY(Word, dxg_texture_stage_limit_1001d930, 0x0c)
TEXTURE_QUERY(Word, dxg_texture_capability_flags_1001d940, 0x19)
TEXTURE_QUERY(Byte, dxg_texture_capability_1001d950, 0x12)
TEXTURE_QUERY(Byte, dxg_texture_capability_1001d960, 0x13)
TEXTURE_QUERY(Word, dxg_texture_operation_flags_1001d970, 0x15)
TEXTURE_QUERY(Byte, dxg_texture_capability_1001d980, 0x14)
TEXTURE_QUERY(Word, dxg_texture_bump_format_1000cd57, 0x32)
TEXTURE_QUERY(Byte, dxg_texture_depth_capability_1000d720, 0x36)
#undef TEXTURE_QUERY

// 10021840 creates a scene-owned attachment and returns the archive view.
Word __fastcall create_dxg_resource_instance_10021840(DxgRenderer*, void*, void* scene, void* resource, void** output) {
    auto* const root = static_cast<Byte*>(offset_interface(resource, 8));
    void* storage;
    if (::_memAlloc(&storage, sizeof(CompiledTsoInstance)) && storage) {
        auto* const instance = construct_instance_10021dd0(storage);
        if (::_memAlloc(&storage, 0xb4) && storage) {
            auto* const attachment = construct_dxg_scene_attachment_100243f0(storage);
            auto* const child = load<Byte*>(load<const void*>(root, 0x2c), 8);
            store(attachment, 0x40, child);
            retain_node_archive_1004a690(child + 8);
            instance->attachment = attachment;
            instance->resource = root;
            store(attachment, 0xc, load<Word>(load<const void*>(load<const void*>(root, 0x2c), 8), 0xc));
            retain_node_archive_1004a690(root + 8);
            if (insert_scene_link(static_cast<Byte*>(scene) + 0x24056, instance)) {
                retain_node_archive_1004a690(reinterpret_cast<Byte*>(instance) + 8);
                *output = &instance->archive;
                return 1;
            }
        }
        release_node_100073d0(instance);
    }
    *output = nullptr;
    return 0;
}

Int __fastcall detach_dxg_resource_instance_10021920(DxgRenderer*, void*, Byte* scene, void* instance) {
    return remove_scene_link(scene + 0x24056, offset_interface(instance, 8));
}

// 10021950 leaves the output untouched on a type mismatch.
Word __fastcall open_dxg_track_detail_10021950(DxgRenderer* renderer, void*, void* descriptor, void** output, Byte compile) {
    constexpr char kind[] = "TrackDetailDescriptor";
    auto* name = method<const char*>(descriptor, 4);
    for (const char character : kind) {
        if (*name++ != character) return 0;
    }

    auto* const detail = static_cast<Byte*>(acquire_dxg_resource_reader_10007060(descriptor, 1, 0));
    if (compile) clear_dxg_failed_world_reader_cache();
    reset_dxg_renderer_states_10009a30(renderer);
    *output = detail ? detail + 8 : nullptr;
    return detail != nullptr;
}

void* __fastcall get_dxg_resource_child_view_10021a70(DxgRenderer*, void*, void* instance) {
    auto* node = offset_interface(instance, 8);
    if (!node) return nullptr;
    auto* child = load<Byte*>(node, 0x30);
    return child ? child + 0x2c : nullptr;
}

Int __fastcall find_dxg_resource_child_10021aa0(DxgRenderer*, void*, void* instance, const char* name, void** result) {
    auto* node = offset_interface(instance, 8);
    if (!node) return 0;
    auto* archive = load<Byte*>(node, 0x2c);
    char key[32];
    unsigned length = 0;
    while (length < sizeof(key) && name[length]) {
        key[length] = name[length];
        ++length;
    }
    std::memset(key + length, 0, sizeof(key) - length);
    auto* tree = dxg_world_archive_100b6aa0;
    if (!tree) tree = archive + 0x0c;

    // 100282D0 searches for the first name not less than the key.
    const Byte* candidate = nullptr;
    if (load<Word>(tree)) {
        auto* entry = load<const Byte*>(tree, 0x0c);
        while (entry) {
            const auto* entryName = reinterpret_cast<const char*>(entry + 0x10);
            if (std::strncmp(entryName, key, sizeof(key)) < 0) {
                entry = load<const Byte*>(entry, 0x0c);
            } else {
                candidate = entry;
                entry = load<const Byte*>(entry, 0x08);
            }
        }
    }
    if (candidate && std::strncmp(key, reinterpret_cast<const char*>(candidate + 0x10), sizeof(key)) >= 0) {
        auto* texture = load<void*>(candidate, 0x30);
        if (load<Word>(texture, 4) == 1) {
            auto* base = offset_interface(texture, 0x2c);
            *result = base ? static_cast<Byte*>(base) + 0x34 : nullptr;
            return 1;
        }
    }
    *result = nullptr;
    return 0;
}

Int __fastcall get_dxg_resource_bounds_10021ad0(DxgRenderer*, void*, void* instance, void* outputs) {
    auto* node = offset_interface(instance, 8);
    if (!node) return 0;
    auto* child = load<Byte*>(node, 0x30);
    auto* bounds = load<Byte*>(child, 0x40);
    struct Bounds {
        float lower[3], upper[3];
        Byte valid, padding[3];
    };
    const auto snapshot = load<Bounds>(bounds, 0x10);
    if (!snapshot.valid || !child) return 0;

    const auto product = [](const Byte* row, unsigned column, float value) {
        return static_cast<long double>(load<float>(row, 4 * column)) * value;
    };
    constexpr unsigned corners[]{0, 2, 3, 1, 4, 6, 7, 5};
    for (unsigned index = 0; index < 8; ++index) {
        const unsigned corner = corners[index];
        const float x = corner & 1u ? snapshot.upper[0] : snapshot.lower[0];
        const float y = corner & 2u ? snapshot.upper[1] : snapshot.lower[1];
        const float z = corner & 4u ? snapshot.upper[2] : snapshot.lower[2];
        const float rotated[]{
            static_cast<float>((product(child + 0x50, 1, y) + product(child + 0x50, 2, z)) +
                               product(child + 0x50, 0, x)),
            static_cast<float>((product(child + 0x5c, 1, y) + product(child + 0x5c, 0, x)) +
                               product(child + 0x5c, 2, z)),
            static_cast<float>((product(child + 0x68, 1, y) + product(child + 0x68, 0, x)) +
                               product(child + 0x68, 2, z)),
        };
        float point[3];
        for (unsigned component = 0; component < 3; ++component)
            point[component] = static_cast<float>(static_cast<long double>(rotated[component]) +
                                                   load<float>(child, 0x44 + 4 * component));
        auto* output = load<void*>(outputs, index * sizeof(void*));
        for (unsigned component = 0; component < 3; ++component)
            store(output, component * sizeof(double), static_cast<double>(point[component]));
    }
    return 1;
}

Int __fastcall attach_dxg_scene_resource_10021ca0(DxgRenderer*, void*, Byte* scene, void* resource) {
    auto* node = offset_interface(resource, 8);
    if (!insert_scene_link(scene + 0x24076, node)) return 0;
    store(node, 4, load<Word>(node, 4) + 1u);
    if (!(load<Byte>(load<void*>(node, 0x28), 0xbe) & 1u)) return 1;
    if (!insert_scene_link(scene + 0x24086, node)) return 0;
    store(node, 4, load<Word>(node, 4) + 1u);
    return 1;
}

Int __fastcall detach_dxg_scene_resource_10021cd0(DxgRenderer*, void*, Byte* scene, void* resource) {
    auto* node = offset_interface(resource, 8);
    if (!remove_scene_link(scene + 0x24076, node)) return 0;
    remove_scene_link(scene + 0x24086, node);
    return 1;
}

// 1005B860 discards the old hierarchy first, even if rebuilding fails.
Word __fastcall rebuild_dxg_track_hierarchy_1005b860(Byte* scene) {
    clear_dxg_track_hierarchy(scene);
    auto* list = scene + trackList;
    const auto count = load<Int>(list, linkValue);
    if (count <= 0) return 1;

    auto* root = allocate_dxg_track_branch();
    store(scene, trackHierarchy, root);
    if (!root) return 0;

    const auto bytes = static_cast<Word>(count) * sizeof(Byte*);
    void* tracks = nullptr;
    void* bounds = nullptr;
    if (!::_memAlloc(&tracks, bytes)) tracks = nullptr;
    if (!::_memAlloc(&bounds, bytes)) bounds = nullptr;
    Word result = 0;
    if (tracks && bounds) {
        auto* trackEntries = static_cast<Byte**>(tracks);
        auto* boundEntries = static_cast<Byte**>(bounds);
        auto* link = load<void*>(list, nextLink);
        for (Int i = 0; i < count; ++i) {
            auto* track = load<Byte*>(link, linkValue);
            trackEntries[i] = track;
            boundEntries[i] = track + trackBounds;
            link = load<void*>(link, nextLink);
        }
        result = build_dxg_track_branch_1005e5d0(root, nullptr, count, trackEntries, boundEntries);
    }
    if (tracks) ::_memFree(tracks);
    if (bounds) ::_memFree(bounds);
    if (result != 1) clear_dxg_track_hierarchy(scene);
    return result;
}

// 1005AA20 takes the scene scope in ECX. A nonnull anchor means insert after it.
void* __fastcall prepare_dxg_compiled_track_1005aa20(Byte* scene, void*, void* descriptor, Word tag, void* previous) {
    clear_dxg_world_reader_cache();
    auto* track = static_cast<Byte*>(acquire_dxg_resource_reader_10007060(descriptor, 1, 0));
    clear_dxg_world_reader_cache();
    if (!track) return nullptr;

    store(track, 0x10, tag);
    compile_dxg_track_mesh_10044970(track, nullptr, descriptor);
    auto* list = scene + trackList;
    auto* anchor = previous ? find_scene_link(list, offset_interface(previous, trackView)) : list;
    if ((!previous || anchor != list) &&
        insert_scene_link_before(list, previous ? load<void*>(anchor, nextLink) : list, track)) {
        store(track, 4, load<Word>(track, 4) + 1u);
        if (rebuild_dxg_track_hierarchy_1005b860(scene) == 1) {
            clear_dxg_world_reader_cache();
            return track + trackView;
        }
        // The inserted node and its reference survive a failed rebuild.
    }
    release_node_100073d0(track);
    clear_dxg_world_reader_cache();
    return nullptr;
}

// 1005AB70 leaves the sentinel address in EAX on a miss, not a boolean.
Word __fastcall unlink_dxg_compiled_track_1005ab70(Byte* scene, void*, void* view) {
    auto* list = scene + trackList;
    auto* track = offset_interface(view, trackView);
    auto* link = find_scene_link(list, track);
    if (link == list) return reinterpret_cast<Word>(list);
    erase_scene_link(list, link);
    release_node_100073d0(track);
    return rebuild_dxg_track_hierarchy_1005b860(scene);
}

// 1000AC30/1000B454: renderer ECX is ignored; the scene is the first stack word.
void* __stdcall create_dxg_compiled_track_1000ac30(Byte* scene, void* descriptor, Word tag, void* previous) {
    return prepare_dxg_compiled_track_1005aa20(scene, nullptr, descriptor, tag, previous);
}

Word __stdcall detach_dxg_compiled_track_1000b454(Byte* scene, void* view) {
    return unlink_dxg_compiled_track_1005ab70(scene, nullptr, view);
}

// 1000D5C2 and 1000D5FD switch the receiver's target on the active device.
Int __fastcall dxg_traversal_begin_target_1000d5c2(DxgRenderer* renderer) {
    dxg_scene_suspend_device_10008c60(method<void*>(dxg_active_renderer_100b5aa0, 0x24));
    return method<Int>(load<void*>(renderer, 0x9d92), 4);
}

Int __fastcall dxg_traversal_end_target_1000d5fd(DxgRenderer* renderer) {
    const Int result = method<Int>(load<void*>(renderer, 0x9d92), 8);
    dxg_scene_resume_device_10008c10(method<void*>(dxg_active_renderer_100b5aa0, 0x24));
    return result;
}

namespace {
struct LockedScreenshot {
    Int pitch;
    const Byte* pixels;
};
struct ScreenshotDescription {
    Word deviceFields[6];
    Int width;
    Int height;
};
NR_ASSERT_LAYOUT_32((sizeof(LockedScreenshot) == 8 && sizeof(ScreenshotDescription) == 32), "");

void write_screenshot_header(PapyFile* file, Int width, Int height) {
    fileWriteUint8(file, 0);
    fileWriteUint8(file, 0);
    fileWriteUint8(file, 2);
    fileWriteUint16(file, 0);
    fileWriteUint16(file, 0);
    fileWriteUint8(file, 0);
    fileWriteUint16(file, 0);
    fileWriteUint16(file, 0);
    fileWriteUint16(file, static_cast<unsigned short>(width));
    fileWriteUint16(file, static_cast<unsigned short>(height));
    fileWriteUint8(file, 24);
    fileWriteUint8(file, 0x20);
}

bool copy_screenshot_row(Byte* output, const Byte* pixels, Int width, Word format, Word stride) {
    switch (format) {
    case 3: // RGB565 expands to BGR without repeating the low bits.
        for (Int x = 0; x < width; ++x) {
            const auto pixel = load<std::uint16_t>(pixels, Word(x) * 2);
            *output++ = static_cast<Byte>((pixel & 0x1f) << 3);
            *output++ = static_cast<Byte>(((pixel >> 5) & 0x3f) << 2);
            *output++ = static_cast<Byte>((pixel >> 11) << 3);
        }
        return true;
    case 6:
        if (width > 0) std::memcpy(output, pixels, stride);
        return true;
    case 7:
        for (Int x = 0; x < width; ++x) {
            const auto pixel = load<Word>(pixels, Word(x) * 4);
            *output++ = static_cast<Byte>(pixel);
            *output++ = static_cast<Byte>(pixel >> 8);
            *output++ = static_cast<Byte>(pixel >> 16);
        }
        return true;
    default:
        std::memset(output, 0x7f, stride);
        return false;
    }
}
}

// 1000C55A reads the published device and suspends the receiver's scene.
Word __fastcall save_dxg_screenshot_1000c55a(DxgRenderer* renderer, void*, const char* path) {
    if (!load<void*>(renderer, 0x96a4)) return 0;

    void* surface;
    auto* const device = renderer_device(dxg_active_renderer_100b5aa0);
    if (device_method<Int>(device, 0x40, 0u, 0u, &surface) < 0 || !surface) return 0;
    dxg_scene_suspend_device_10008c60(load<void*>(renderer, 0x96a4));

    Word saved = 0;
    LockedScreenshot lock{};
    ScreenshotDescription desc{};
    if (device_method<Int>(surface, 0x24, &lock, static_cast<const RECT*>(nullptr), 0x810u) >= 0 &&
        device_method<Int>(surface, 0x20, &desc) >= 0) {
        const Word stride = static_cast<Word>(desc.width) * 3u;
        void* row;
        if (::_memAlloc(&row, stride) && row) {
            PapyFile* file;
            if (fileCreate(&file, path)) {
                write_screenshot_header(file, desc.width, desc.height);
                const auto format = load<Word>(load<void*>(renderer, 0x96a4), 0x5e);
                Int y = 0;
                for (; y < desc.height; ++y) {
                    const auto address = reinterpret_cast<Word>(lock.pixels) + Word(lock.pitch) * Word(y);
                    if (!copy_screenshot_row(static_cast<Byte*>(row), reinterpret_cast<const Byte*>(address),
                        desc.width, format, stride) || !fileWrite(file, row, stride)) break;
                }
                fileClose(file);
                saved = y >= desc.height;
            }
            ::_memFree(row);
        }
        device_method<Int>(surface, 0x28);
    }
    dxg_scene_resume_device_10008c10(load<void*>(renderer, 0x96a4));
    return saved;
}

void __fastcall dxg_apply_pass_1000b49f(DxgRenderer*, void*, Byte* pass) {
    method<void>(pass + 4, 0x0c);
}

// 1000CCD3. The profile's middle tier needs texture mode 2.
Byte __fastcall dxg_supports_draw_profile_1000ccd3(DxgRenderer*) {
    return packed_cell<Word>(&dxg_texture_config_100b5c14, 0x25).value == 2;
}

// 1001E9A0. A capability callback can change the input selector.
void __fastcall import_dxg_draw_profile_1001e9a0(volatile DeviceConfig* config, void*, const void* profile) {
    const auto selector = packed_cell<Word>(const_cast<void*>(profile), 0x0a).value;
    for (unsigned i = 0; i < 28; i += 4) {
        packed_cell<Word>(config, 0x3c + i).value = load<Word>(profile, i);
    }
    Word high = 2, low = 1;
    if (selector == 2 && method<Byte>(dxg_active_renderer_100b5aa0, 0x18c)) {
        high = 3;
        low = 2;
    } else if (packed_cell<Word>(const_cast<void*>(profile), 0x0a).value == 1 &&
               dxg_supports_draw_profile_1000ccd3(dxg_active_renderer_100b5aa0)) {
        low = 2;
    }
    packed_cell<Word>(config, 0x38).value = low;
    packed_cell<Word>(config, 0x34).value = high;
    packed_cell<Word>(config, 0x30).value = high;
}

// 1001D720. Draw and scene masks share bit 3 but use separate bit 2 switches.
void __fastcall apply_dxg_draw_settings_1001d720(DxgRenderer* renderer, void*, const void* profile) {
    auto* config = &dxg_device_config_100b6138;
    import_dxg_draw_profile_1001e9a0(config, nullptr, profile);
    set_default_filters(config);
    const auto drawFlag = packed_cell<Byte>(config, 0x3d).value;
    Word mask = 0;
    dxg_draw_mask_100b6bd0 = mask;
    if (!drawFlag) dxg_draw_mask_100b6bd0 = (mask = 8);
    if (!packed_cell<Byte>(config, 0x40).value) dxg_draw_mask_100b6bd0 = (mask |= 4);
    dxg_scene_draw_mask_100b6bd4 = mask & ~4u;
    if (!packed_cell<Byte>(config, 0x41).value) {
        const auto sceneMask = dxg_scene_draw_mask_100b6bd4 | 4;
        store(renderer, 0x9cb4, packed_cell<Byte>(config, 0x43).value);
        dxg_scene_draw_mask_100b6bd4 = sceneMask;
    } else {
        store(renderer, 0x9cb4, packed_cell<Byte>(config, 0x43).value);
    }
}

void __fastcall dxg_apply_pass_1000b47b(DxgRenderer*, void*, Byte* pass) {
    method<void>(pass + 4, 0x0c);
}

// 10020BF0. The two rolling sums drop and then add one sample.
void __fastcall update_dxg_frame_timing_10020bf0(volatile Word* timing) {
    constexpr Word sampleCount = 120;
    static std::uint64_t cachedFrequency = 0;
    static bool frequencyQueried = false;
    if (!frequencyQueried) {
        LARGE_INTEGER frequency{};
        if (QueryPerformanceFrequency(&frequency) && frequency.QuadPart > 0)
            cachedFrequency = static_cast<std::uint64_t>(frequency.QuadPart);
        frequencyQueried = true;
    }
    LARGE_INTEGER counter;
    const auto milliseconds = cachedFrequency && QueryPerformanceCounter(&counter)
        ? static_cast<Word>(static_cast<std::uint64_t>(counter.QuadPart) * 1000 / cachedFrequency)
        : GetTickCount();
    const auto stamp = ::rdtsc();
    const auto readCycles = [timing](unsigned offset) {
        const auto low = timing[offset / 4], high = timing[offset / 4 + 1];
        return (std::uint64_t{high} << 32) | low;
    };
    const auto writeCycles = [timing](unsigned offset, std::uint64_t value) {
        timing[offset / 4] = static_cast<Word>(value);
        timing[offset / 4 + 1] = static_cast<Word>(value >> 32);
    };

    auto& indexCell = timing[0x5b8 / 4];
    auto& lastMs = timing[0x5bc / 4];
    std::uint64_t cycles = 0;
    long double seconds = 0;
    if (indexCell == 0xffffffffu) indexCell = 0;
    else {
        const std::int64_t elapsed = static_cast<Word>(milliseconds - lastMs);
        seconds = static_cast<long double>(elapsed) * 0.001f;
        cycles = stamp - readCycles(0x5c0);
    }

    auto& secondsSum = packed_cell<float>(timing, 0x1e4).value;
    const auto oldSum = secondsSum;
    timing[0x5c0 / 4] = static_cast<Word>(stamp);
    const auto index = indexCell;
    lastMs = milliseconds;
    const auto priorCycleLow = timing[0x5b0 / 4];
    timing[0x5c4 / 4] = static_cast<Word>(stamp >> 32);
    auto& slot = packed_cell<float>(timing, 4 + 4 * index).value;
    const auto cycleSlot = 0x1f0 + 8 * index;
    secondsSum = static_cast<float>(static_cast<long double>(oldSum) - slot);
    const auto removedCycleLow = timing[cycleSlot / 4];
    timing[0x5b0 / 4] = priorCycleLow - removedCycleLow;
    const auto removedCycleHigh = timing[cycleSlot / 4 + 1];
    auto retainedHigh = timing[0x5b4 / 4] - removedCycleHigh - (priorCycleLow < removedCycleLow);
    const auto retainedLow = timing[0x5b0 / 4];
    const auto sum = static_cast<long double>(secondsSum) + seconds;
    timing[0x5b4 / 4] = retainedHigh;
    const auto addedLow = retainedLow + static_cast<Word>(cycles);
    retainedHigh += static_cast<Word>(cycles >> 32) + (addedLow < retainedLow);
    timing[0x5b0 / 4] = addedLow;
    timing[0x5b4 / 4] = retainedHigh;
    secondsSum = static_cast<float>(sum);
    writeCycles(cycleSlot, cycles);
    packed_cell<float>(timing, 4 + 4 * indexCell).value = static_cast<float>(seconds);

    const Word next = indexCell + 1;
    indexCell = next;
    auto& wrapped = packed_cell<Byte>(timing, 0x5c8).value;
    if (static_cast<Int>(next) >= static_cast<Int>(sampleCount)) {
        wrapped = 1;
        indexCell = 0;
    }
    const bool full = wrapped != 0;
    packed_cell<float>(timing).value =
        full && secondsSum > 0.000001f ? static_cast<float>(120.0L / secondsSum) : 0.0f;
    if (!full) {
        store(dxg_active_renderer_100b5aa0, 0x9694, 1.0f);
        return;
    }
    const auto totalHigh = timing[0x5b4 / 4], totalLow = timing[0x5b0 / 4];
    writeCycles(0x1e8, ((std::uint64_t{totalHigh} << 32) | totalLow) / sampleCount);
    auto lod = static_cast<long double>(method<float>(dxg_active_renderer_100b5aa0, 0xc0));
    if (lod >= 0.5L) lod = ((lod > 1.0L ? 1.0L : lod) - 0.5L) * 6.0L + 1.0L;
    else lod = (lod < 0 ? 0 : lod) * 1.5L + 0.25L;
    store(dxg_active_renderer_100b5aa0, 0x9694, static_cast<float>(lod));
}

// 1000E190. Each byte addresses one tile in a 16 by 16 glyph atlas.
void __fastcall draw_dxg_bitmap_text_1000e190(DxgRenderer* renderer, void*, Int x, Int y,
                                              const Byte* text, Word color, Word) {
    constexpr unsigned fontOffset = 0x96ac;
    constexpr float size = 8.0f, tile = 1.0f / 16.0f;
    constexpr Word vertexFormat = 0x144;
    if (!load<void*>(renderer, fontOffset)) return;
    set_dxg_immediate_filters_10009cf0(dxg_active_renderer_100b5aa0, nullptr, 1, 1);
    dxg_scene_apply_record_1003bd90(load<void*>(renderer, fontOffset), nullptr, 0, 0);

    const auto glyph_view = [renderer]() {
        return load<Byte*>(renderer, fontOffset) + 0x34;
    };
    const auto scaleU = packed_cell<float>(&dxg_device_config_100b6138, 0x10).value;
    const auto width = method<Int>(glyph_view(), 0x10);
    const auto scaleV = packed_cell<float>(&dxg_device_config_100b6138, 0x14).value;
    const auto biasU = static_cast<float>((1.0L / width) * scaleU);
    const auto height = method<Int>(glyph_view(), 0x14);
    const auto biasV = static_cast<float>((1.0L / height) * scaleV);
    float left = static_cast<float>(static_cast<long double>(load<Int>(renderer, 0x63)) + x);
    const auto top = static_cast<float>(static_cast<long double>(load<Int>(renderer, 0x67)) + y);
    if (!text) return;

    struct Vertex { DxgImmediateVertex position; float u, v; };
    NR_ASSERT_LAYOUT_32((sizeof(Vertex) == 0x1c), "");
    if (!*text) return;

    auto* active = dxg_active_renderer_100b5aa0;
    if (load<Word>(active, 0x35) != vertexFormat) {
        device_method<Int>(renderer_device(active), 0x130, vertexFormat);
        store(active, 0x35, vertexFormat);
        active = dxg_active_renderer_100b5aa0;
    }
    auto* const device = renderer_device(active);

    constexpr Word maxBatchGlyphs = 64;
    Vertex batch[maxBatchGlyphs * 6];
    Word batchGlyphs = 0;
    const auto bottom = static_cast<float>(static_cast<long double>(top) + size);
    const auto flushBatch = [&]() {
        if (!batchGlyphs) return;
        device_method<Int>(device, 0x120, 4u, batchGlyphs * 2u, &batch[0], Word{sizeof(Vertex)});
        batchGlyphs = 0;
    };

    for (; *text; ++text) {
        const auto glyph = *text;
        const auto v = (glyph >> 4) * static_cast<long double>(tile) + biasV;
        const auto u = static_cast<float>((glyph & 15) * static_cast<long double>(tile) + biasU);
        const auto right = static_cast<float>(static_cast<long double>(left) + size);
        const auto u1 = static_cast<float>(static_cast<long double>(u) + tile);
        const auto v0 = static_cast<float>(v);
        const auto v1 = static_cast<float>(v + tile);

        const Vertex vtx0{{left, bottom, 0.5f, 1.0f, color}, u, v1};
        const Vertex vtx1{{left, top, 0.5f, 1.0f, color}, u, v0};
        const Vertex vtx2{{right, top, 0.5f, 1.0f, color}, u1, v0};
        const Vertex vtx3{{right, bottom, 0.5f, 1.0f, color}, u1, v1};

        Vertex* const dst = &batch[batchGlyphs * 6];
        dst[0] = vtx0;
        dst[1] = vtx1;
        dst[2] = vtx2;
        dst[3] = vtx0;
        dst[4] = vtx2;
        dst[5] = vtx3;
        ++batchGlyphs;
        if (batchGlyphs == maxBatchGlyphs) flushBatch();
        left = static_cast<float>(static_cast<long double>(left) + size);
    }
    flushBatch();
}

Byte __fastcall dxg_supports_gamma_1000ca9a(DxgRenderer* renderer) {
    return packed_cell<Byte>(&dxg_texture_config_100b5c14, 0x2c).value & load<Byte>(renderer, 0x52);
}

Byte __fastcall dxg_has_multiple_anisotropy_levels_1000ccb4(DxgRenderer*) {
    return packed_cell<Int>(&dxg_texture_config_100b5c14, 0x19).value > 1;
}

float __fastcall get_dxg_renderer_rate_1000ccf2(DxgRenderer*) {
    return packed_cell<float>(&dxg_device_config_100b6138, 0x59).value;
}

long double __fastcall sample_dxg_path_1000ac50(DxgRenderer*, void*, const void* segment, float distance, void* sample) {
    Word start_bits;
    std::memcpy(&start_bits, &distance, sizeof(start_bits));
    return track_projection::build(segment, start_bits, sample,
        dxg_crt_square_root_100863c0, dxg_crt_cosine_10086310, dxg_crt_sine_10086260);
}

// 1000CD07. Keep the four CRT calls and their float stores in native order.
void __fastcall set_dxg_renderer_angle_1000cd07(DxgRenderer* renderer, void*, Word bits) {
    store(renderer, 0x11, bits);
    float angle;
    std::memcpy(&angle, &bits, sizeof angle);
    store(renderer, 0x15, static_cast<float>(dxg_crt_cosine_10086310(angle)));
    store(renderer, 0x1d, static_cast<float>(-dxg_crt_sine_10086260(angle)));
    store(renderer, 0x19, static_cast<float>(dxg_crt_sine_10086260(angle)));
    store(renderer, 0x21, static_cast<float>(dxg_crt_cosine_10086310(angle)));
}

void __fastcall set_dxg_child_mode_1000d640(DxgRenderer* renderer, void*, Word value) {
    store(renderer, 0x9d9a, value);
    if (auto* child = load<void*>(renderer, 0x9d92); child && !value) method<void>(child, 0x14);
}

void __fastcall set_dxg_texture_dimensions_1000d3e5(DxgRenderer* renderer, void*, Word width, Word height) {
    const auto dimension = [](Word size) { return floor_power_of_two(size < 64 ? 64 : size > 1024 ? 1024 : size, 128); };
    const auto w = dimension(width);
    const auto h = dimension(height);
    store(renderer, 0x9dab, w);
    store(renderer, 0x9daf, h);
    const auto quantum = load<Word>(renderer, 0x9db3);
    if (quantum > w) store(renderer, 0x9db3, w);
    if (load<Word>(renderer, 0x9db3) > h) store(renderer, 0x9db3, h);
}

void __fastcall set_dxg_texture_quantum_1000d528(DxgRenderer* renderer, void*, Word quantum) {
    const auto width = load<Word>(renderer, 0x9dab);
    const auto height = load<Word>(renderer, 0x9daf);
    if (quantum > width) quantum = width;
    if (quantum > height) quantum = height;
    store(renderer, 0x9db3, floor_power_of_two(quantum, 64));
}

Int __fastcall dxg_supports_four_texture_stages_1000d684(DxgRenderer*) {
    return load<Byte>(dxg_active_renderer_100b5aa0, 0x9dc4) &&
           packed_cell<Int>(&dxg_texture_config_100b5c14, 0x15).value >= 0x101 &&
           packed_cell<Int>(&dxg_texture_config_100b5c14, 0x0c).value >= 4;
}

void __fastcall set_dxg_resource_filter_1000d735(DxgRenderer*, void*, ResourceFilter filter) {
    dxg_resource_filter_100b6bf4 = filter;
}

void __fastcall set_dxg_surface_rate_1000d74e(DxgRenderer*, void*, Word value) {
    packed_cell<Word>(&dxg_surface_rate_100aac98).value = value;
}
float __fastcall get_dxg_surface_rate_1000d763(DxgRenderer*) { return dxg_surface_rate_100aac98; }

#define FIELD_READ(type, name, offset) \
    type __fastcall name(DxgRenderer* renderer) { return load<type>(renderer, offset); }
FIELD_READ(Byte, get_dxg_window_flag_1000da80, 0x34)
FIELD_READ(Word, get_dxg_renderer_atlas_1000dba0, 0x9698)
FIELD_READ(float, get_dxg_gamma_1000dbc0, 0x969c)
FIELD_READ(float, get_dxg_brightness_1000dbf0, 0x96a0)
FIELD_READ(Byte, get_dxg_renderer_flag_1000da90, 0x9cb5)
FIELD_READ(Byte, get_dxg_renderer_flag_1000db80, 0x9dc5)
FIELD_READ(float, get_dxg_projection_1000d78d, 0x9dd2)
FIELD_READ(DxgRenderContext*, get_dxg_scissor_context_1000da30, 0x96a4)
FIELD_READ(Byte, get_dxg_renderer_flag_1000da60, 0x9cb4)
#undef FIELD_READ

#define FIELD_WRITE(type, name, offset) \
    void __fastcall name(DxgRenderer* renderer, void*, type value) { store(renderer, offset, value); }
FIELD_WRITE(Byte, set_dxg_window_flag_1000da70, 0x34)
FIELD_WRITE(Word, set_dxg_renderer_atlas_1000dbb0, 0x9698)
FIELD_WRITE(Byte, set_dxg_renderer_flag_1000daa0, 0x2f)
FIELD_WRITE(Byte, set_dxg_renderer_flag_1000dab0, 0x29)
FIELD_WRITE(Word, set_dxg_renderer_word_1000dac0, 0x25)
FIELD_WRITE(Byte, set_dxg_renderer_flag_1000dad0, 0x2a)
FIELD_WRITE(Word, set_dxg_renderer_word_1000dae0, 0x2b)
FIELD_WRITE(Word, set_dxg_renderer_word_1000daf0, 0x9d9e)
FIELD_WRITE(Byte, set_dxg_renderer_flag_1000db00, 0x9da2)
FIELD_WRITE(Word, set_dxg_renderer_word_1000db10, 0x9da3)
FIELD_WRITE(Word, set_dxg_renderer_word_1000db20, 0x9da7)
FIELD_WRITE(Byte, set_dxg_renderer_flag_1000db30, 0x9db7)
FIELD_WRITE(Word, set_dxg_renderer_word_1000db40, 0x9db8)
FIELD_WRITE(Word, set_dxg_renderer_word_1000db50, 0x9dbc)
FIELD_WRITE(Word, set_dxg_renderer_word_1000db60, 0x9dc0)
FIELD_WRITE(Byte, set_dxg_renderer_flag_1000db70, 0x9dc4)
FIELD_WRITE(Byte, set_dxg_renderer_flag_1000db90, 0x9dc5)
FIELD_WRITE(Word, set_dxg_renderer_word_1000d694, 0x9dc6)
FIELD_WRITE(Word, set_dxg_renderer_word_1000d6ad, 0x9dca)
FIELD_WRITE(Word, set_dxg_projection_1000d774, 0x9dd2)
#undef FIELD_WRITE

} // namespace nr::graphics
