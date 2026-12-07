#include "../platform/msvc_alias.h"
#include "ogl_resource_constructor.h"
#include "ogl_crt_error.h"
#include "ogl_depth_atlas.h"
#include "ogl_frustum_planes.h"
#include "ogl_material_draw.h"
#include "ogl_material_light.h"
#include "ogl_named_resource_runtime.h"
#include "ogl_named_resource_virtuals.h"
#include "ogl_renderer_factories.h"

#include <cmath>
#include <cstddef>
#include <cstring>
#include <initializer_list>

namespace nr::graphics {
using SceneWord = std::uint32_t;
using SceneAppCallback = void (__cdecl*)(const void*, SceneWord);
using SceneNameCallback = void (__cdecl*)(void*, void*, const char*);

void __fastcall stage_ogl_scene_settings_10054a50(void*, void*, SceneWord, SceneWord,
    SceneWord, SceneWord, SceneWord, SceneWord, SceneWord, SceneWord, SceneWord);
void __fastcall set_ogl_scene_shared_occlusion_10054b00(void*, void*, SceneWord);
void __fastcall set_ogl_tso_auxiliary_time_10054ce0(void*, void*, SceneWord, SceneWord);
void __fastcall publish_ogl_tso_auxiliary_list_10054e40(void*);
SceneWord __fastcall accept_ogl_tso_reference_light_10054470(void*, void*, void*);
void __fastcall set_ogl_app_callback_10055160(void*, void*, std::int32_t, SceneAppCallback);
SceneWord __stdcall ogl_constant_word_100547d0(SceneWord);
SceneWord __stdcall ogl_constant_word_100547e0(SceneWord);
SceneWord __stdcall ogl_constant_word_100547f0(SceneWord, SceneWord);
SceneWord __stdcall ogl_constant_word_100549d0(SceneWord);
SceneWord __stdcall ogl_constant_word_100549e0(SceneWord, SceneWord, SceneWord);

extern const void* const inner_scene_frame_table_100671a8[1];
void __fastcall render_ogl_scene_frame_1004d440(void*, void*, SceneWord, SceneWord);
void finalize_ogl_scene_resource_10052c10(void*);
void __attribute__((thiscall)) set_ogl_scene_shared_flag_100318f0(void*, std::uint8_t);
void __attribute__((thiscall)) set_ogl_scene_shared_flag_10031900(void*, std::uint8_t);
void __attribute__((thiscall)) set_ogl_scene_shared_flag_10031bc0(void*, std::uint8_t);
float __fastcall get_ogl_scene_shared_intensity_10031c70(void*);
float __fastcall get_ogl_scene_shared_intensity_10031c80(void*);

// Strong boundaries for bodies not recovered with these tables.
void __fastcall destroy_ogl_scene_resource_secondary_10050840(void*);
SceneWord __fastcall insert_ogl_scene_resource_record_10054040(void*, void*, void*);
SceneWord __fastcall remove_ogl_scene_resource_record_10054230(void*, void*, SceneWord);
void __fastcall insert_ogl_scene_pool_record_1000d370(void*, void*, void*);
void __fastcall remove_ogl_scene_pool_record_1000d960(void*, void*, void*);

namespace {
using Byte = std::uint8_t;
using Word = SceneWord;
using Table = const void* const*;

Byte* at(void* object, std::size_t offset) { return static_cast<Byte*>(object) + offset; }

template<class Method>
Method method_at(const void* object, std::size_t offset) {
    return reinterpret_cast<Method>(const_cast<void*>(ogl_module_field<Table>(object, 0)[offset / 4]));
}

using RefMethod = void (__thiscall*)(void*);
using EntryMethod = void (__thiscall*)(void*, Word, Word, Word);
using EntryValueLookup = void* (__cdecl*)(std::int32_t);

void update_entry_child_1002b2b0(void* child, EntryValueLookup lookup) {
    const auto* state = ogl_module_field<void*>(child, 0x5c);
    const auto index = ogl_module_field<std::int32_t>(state, 0xf0);
    if (index < 0) return;
    if (auto* value = lookup(index)) {
        auto* receiver = at(child, 0x34);
        using Setter = void (__thiscall*)(void*, void*, Word);
        method_at<Setter>(receiver, 8)(receiver, value, 0);
    }
}

// 10039420 / 100394A0: snapshot each child array before dispatching it.
template<class Visit>
void visit_entry_children(void* entry, Visit visit) {
    for (std::size_t offset : {0x1cu, 0x24u, 0x2cu}) {
        const auto count = ogl_module_field<std::int32_t>(entry, offset);
        auto* const children = ogl_module_field<void* const*>(entry, offset + 4);
        for (std::int32_t i = 0; i < count; ++i)
            visit(ogl_module_field<void*>(children[i], 0));
    }
}

void render_with_scene_frame(void* scene, void* view) {
    alignas(4) Byte frame[0x186c];
    ogl_frustum_plane_manager_1017a914 = frame;
    ogl_module_store<void*>(frame, 0x1804, nullptr);
    ogl_module_store(frame, 0x1868, std::uint16_t{0xffff});
    ogl_module_store(frame, 0x186a, Byte{0});
    ogl_module_store(frame, 0, inner_scene_frame_table_100671a8);
    ogl_module_store<void*>(ogl_material_draw_view_1017a90c, 0, view ? at(view, 4) : nullptr);
    render_ogl_scene_frame_1004d440(scene, nullptr, 0, 1);
    ogl_module_store<void*>(ogl_material_draw_view_1017a90c, 0, nullptr);
    ogl_frustum_plane_manager_1017a914 = nullptr;
}

Word replace_reference(void* scene, std::size_t offset, void* replacement) {
    if (replacement) method_at<RefMethod>(replacement, 0)(replacement);
    if (auto* current = ogl_module_field<void*>(scene, offset))
        method_at<RefMethod>(current, 4)(current);
    ogl_module_store(scene, offset, replacement);
    return 1;
}

Word find_named_view(void* scene, const char* input, void** output, Word type) {
    char name[32];
    ogl_strncpy_10059c00(name, input, 32);
    auto* const tree = at(scene, 0x2c02e);
    void* node_home;
    void* iterator;
    if (ogl_module_field<Word>(tree, 0)) {
        struct Key { char name[32]; void* value; } key;
        NR_ASSERT_LAYOUT_32((sizeof(Key) == 36), "");
        auto* const root = ogl_module_field<void*>(tree, 0x0c);
        ogl_strncpy_10059c00(key.name, name, 32);
        key.value = ogl_module_field<void*>(root, 0x30);
        iterator = find_ogl_scalar_registry_10023150(tree, nullptr, &node_home, &key);
    } else {
        iterator = end_ogl_texture_cache_10006140(tree, nullptr, &node_home);
    }
    auto* const node = ogl_module_field<void*>(iterator, 0);
    if (node != at(tree, 4)) {
        auto* const entry = ogl_module_field<void*>(node, 0x30);
        if (ogl_module_field<Word>(entry, 4) == type) {
            const auto owner = reinterpret_cast<std::uintptr_t>(entry) - 0x2c;
            *output = owner ? reinterpret_cast<void*>(owner + 0x34) : nullptr;
            return 1;
        }
    }
    *output = nullptr;
    return 0;
}

constexpr std::size_t first_vector = 0x2bf29;
constexpr std::size_t second_vector = 0x2bf39;

bool append_reference(void* scene, std::size_t offset, void* value) {
    auto count = ogl_module_field<std::int32_t>(scene, offset);
    const auto capacity = ogl_module_field<Word>(scene, offset + 4);
    auto* array = ogl_module_field<void**>(scene, offset + 0x0c);
    if (count >= static_cast<std::int32_t>(capacity)) {
        const auto grown = capacity + ogl_module_field<Word>(scene, offset + 8);
        void* storage = nullptr;
        if (!ogl_mem_allocate_10057d0e(&storage, grown * 4u)) return false;
        ogl_module_store(scene, offset + 4, grown);
        count = ogl_module_field<std::int32_t>(scene, offset);
        array = ogl_module_field<void**>(scene, offset + 0x0c);
        auto* replacement = static_cast<void**>(storage);
        const auto start = reinterpret_cast<std::uintptr_t>(replacement);
        for (std::int32_t i = 0; i < count; ++i) {
            const auto address = start + static_cast<Word>(i) * 4u;
            if (address) *reinterpret_cast<void**>(address) = array[i];
        }
        if (array) ogl_mem_free_10057d08(array);
        array = replacement;
        ogl_module_store(scene, offset + 0x0c, array);
        count = ogl_module_field<std::int32_t>(scene, offset);
    }
    const auto address = reinterpret_cast<std::uintptr_t>(array) + static_cast<Word>(count) * 4u;
    if (address) *reinterpret_cast<void**>(address) = value;
    ogl_module_store(scene, offset, static_cast<Word>(count) + 1u);
    return true;
}

bool remove_reference(void* scene, std::size_t offset, void* value) {
    const auto count = ogl_module_field<std::int32_t>(scene, offset);
    if (count <= 0) return false;
    auto** const array = ogl_module_field<void**>(scene, offset + 0x0c);
    std::int32_t i = 0;
    while (i < count && array[i] != value) ++i;
    if (i == count) return false;
    while (++i < count) array[i - 1] = array[i];
    ogl_module_store(scene, offset, static_cast<Word>(count) - 1u);
    return true;
}

void mark_single_secondary_reference(void* scene) {
    if (ogl_module_field<Word>(scene, first_vector) == 0 &&
        ogl_module_field<Word>(scene, second_vector) == 1)
        ogl_module_store(scene, 0x2bf49, Byte{1});
}
} // namespace

// 10055560 takes the alternate receiver (allocation + 4), not the primary receiver.
void* __fastcall delete_ogl_scene_resource_secondary_10055560(void* secondary, void*, volatile std::uint8_t flags) {
    destroy_ogl_scene_resource_secondary_10050840(secondary);
    auto* const allocation = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(secondary) - 4u);
    if ((flags & 1u) && allocation) ogl_mem_free_10057d08(allocation);
    return allocation;
}

void __fastcall render_ogl_scene_resource_1004c6c0(void* scene, void*, void* view) {
    render_with_scene_frame(scene, view);
}

void __fastcall render_ogl_scene_resource_1004c650(void* scene, void*, void* view) {
    render_with_scene_frame(scene, view);
}

SceneWord __fastcall find_ogl_scene_type_one_10054830(void* scene, void*, const char* name, void** output) {
    return find_named_view(scene, name, output, 1);
}

SceneWord __fastcall find_ogl_scene_type_three_10054900(void* scene, void*, const char* name, void** output) {
    return find_named_view(scene, name, output, 3);
}

SceneWord __fastcall set_ogl_scene_range_10053fd0(void* scene, void*, SceneWord a, SceneWord b, SceneWord c, SceneWord d) {
    ogl_module_store(scene, 0x14, a);
    ogl_module_store(scene, 0x18, b);
    ogl_module_store(scene, 0x1c, c);
    ogl_module_store(scene, 0x20, d);
    return 1;
}

SceneWord __fastcall set_ogl_scene_reference_10052540(void* scene, void*, void* value) {
    return replace_reference(scene, 0x28, value);
}
SceneWord __fastcall set_ogl_scene_reference_10052570(void* scene, void*, void* value) {
    return replace_reference(scene, 0x2c, value);
}
SceneWord __fastcall set_ogl_scene_reference_100525a0(void* scene, void*, void* value) {
    return replace_reference(scene, 0x34, value);
}

SceneWord __fastcall add_ogl_scene_reference_10054360(void* scene, void*, void* value) {
    if (!append_reference(scene, first_vector, value)) return 0;
    ogl_module_store(scene, 0x2bf49, Byte{0});
    finalize_ogl_scene_resource_10052c10(scene);
    return 1;
}
SceneWord __fastcall add_ogl_scene_reference_10054620(void* scene, void*, void* value) {
    if (!append_reference(scene, second_vector, value)) return 0;
    mark_single_secondary_reference(scene);
    return 1;
}
SceneWord __fastcall remove_ogl_scene_reference_10054730(void* scene, void*, void* value) {
    if (!remove_reference(scene, second_vector, value)) return 0;
    mark_single_secondary_reference(scene);
    return 1;
}
SceneWord __fastcall remove_ogl_scene_reference_10054570(void* scene, void*, void* value) {
    if (!remove_reference(scene, first_vector, value)) return 0;
    mark_single_secondary_reference(scene);
    finalize_ogl_scene_resource_10052c10(scene);
    return 1;
}

#define OGL_SCENE_STORE(address, offset) \
    void __fastcall set_ogl_scene_word_##address(void* scene, void*, SceneWord value) { \
        ogl_module_store(scene, offset, value); \
    }
OGL_SCENE_STORE(10055430, 0x309d)
OGL_SCENE_STORE(10055440, 0x30a1)
OGL_SCENE_STORE(10055450, 0x30a5)
OGL_SCENE_STORE(10055460, 0x30ad)
OGL_SCENE_STORE(10055470, 0x30a9)
OGL_SCENE_STORE(10055480, 0x30b1)
OGL_SCENE_STORE(10055490, 0x30b5)
#undef OGL_SCENE_STORE

// 100554A0 adjusts by 0x38, then 1000C970 clears these words.
void __fastcall clear_ogl_scene_words_100554a0(void* scene) {
    for (std::size_t offset : {0x309du, 0x30a1u, 0x30a5u, 0x30b5u, 0x30b1u, 0x30a9u, 0x30adu})
        ogl_module_store(scene, offset, Word{0});
}
void __fastcall insert_ogl_scene_pool_record_100554b0(void* scene, void*, void* value) {
    insert_ogl_scene_pool_record_1000d370(at(scene, 0x30cd), nullptr, value);
}
void __fastcall remove_ogl_scene_pool_record_100554c0(void* scene, void*, void* value) {
    remove_ogl_scene_pool_record_1000d960(at(scene, 0x30cd), nullptr, value);
}

void __fastcall reset_ogl_scene_slots_100554d0(void* scene) {
    ogl_module_store<void*>(scene, 0x2bedd, nullptr);
    std::memset(at(scene, 0x2bad1), 0, 0x400);
    ogl_module_store<void*>(scene, 0x2bed9, nullptr);
    for (Word index = 0; index != 128; ++index) {
        auto* const slot = at(scene, 0x200d1 + index * 0x174);
        ogl_module_store(slot, 0x2c, Word{0});
        ogl_module_store(slot, 0x30, Word{0});
        ogl_module_store(slot, 0x04, Word{0});
        ogl_module_store(slot, 0x20, Byte{0});
        ogl_module_store(slot, 0, ogl_module_field<void*>(scene, 0x2bed9));
        ogl_module_store(scene, 0x2bed9, slot);
    }
    auto* const head = at(scene, 0x2bed1);
    ogl_module_store(scene, 0x2bed5, head);
    ogl_module_store(head, 0, head);
}

void __fastcall set_ogl_scene_scale_10055540(void* scene, void*, double value) {
    ogl_module_store(scene, 0x2bee9, static_cast<float>(value));
}

// These five native bodies contain only RET with the corresponding stack pop.
void __fastcall ogl_empty_scene_10054800(void*, void*, SceneWord, SceneWord) {}
void __fastcall ogl_empty_scene_10054810(void*, void*, SceneWord, SceneWord) {}
void __fastcall ogl_empty_scene_10054820(void*, void*, SceneWord, SceneWord) {}
void __fastcall ogl_empty_scene_10054020(void*, void*, SceneWord, SceneWord, SceneWord) {}
void __fastcall ogl_empty_scene_10054030(void*, void*, SceneWord, SceneWord) {}

// 10039460 and 100394D0 pass the same three child groups to different methods.
void __fastcall apply_ogl_scene_entry_value_10039460(void* entry, void*, SceneWord value) {
    visit_entry_children(entry, [value](void* child) {
        method_at<EntryMethod>(child, 0x28)(child, 0, 0, value);
    });
}

void __fastcall update_ogl_scene_entry_value_100394d0(void* entry, void*, SceneWord value) {
    const auto lookup = reinterpret_cast<EntryValueLookup>(value);
    visit_entry_children(entry, [lookup](void* child) { update_entry_child_1002b2b0(child, lookup); });
}

void __fastcall broadcast_ogl_scene_value_100549f0(void* scene, void*, SceneWord value) {
    auto* const first = at(scene, 0x2bf56);
    for (auto* node = ogl_module_field<void*>(first, 4); node != first;) {
        auto* const entry = ogl_module_field<void*>(node, 8);
        node = ogl_module_field<void*>(node, 4);
        apply_ogl_scene_entry_value_10039460(entry, nullptr, value);
    }
    auto* const second = at(scene, 0x2bf66);
    for (auto* node = ogl_module_field<void*>(second, 4); node != second;) {
        auto* const entry = ogl_module_field<void*>(node, 8);
        node = ogl_module_field<void*>(node, 4);
        method_at<EntryMethod>(entry, 0x28)(entry, 0, 0, value);
    }
}

void __fastcall dispatch_ogl_scene_argument_10054000(void*, void*, void* object, SceneWord a, SceneWord b, SceneWord c) {
    if (object) method_at<EntryMethod>(object, 0x3c)(object, a, b, c);
}

void __fastcall set_ogl_scene_shared_flag_10054ac0(void*, void*, SceneWord value) {
    set_ogl_scene_shared_flag_10031900(ogl_scene_shared_object_1017a788, static_cast<Byte>(value));
}
void __fastcall set_ogl_scene_shared_flag_10054ae0(void*, void*, SceneWord value) {
    set_ogl_scene_shared_flag_100318f0(ogl_scene_shared_object_1017a788, static_cast<Byte>(value));
}
float __fastcall get_ogl_scene_shared_value_10054b10(void*) {
    return get_ogl_scene_shared_value_10031c90(ogl_scene_shared_object_1017a788);
}
void __fastcall get_ogl_scene_shared_intensities_10054b20(void*, void*, float* first, float* second) {
    if (first) *first = get_ogl_scene_shared_intensity_10031c70(ogl_scene_shared_object_1017a788);
    if (second) *second = get_ogl_scene_shared_intensity_10031c80(ogl_scene_shared_object_1017a788);
}
void __fastcall set_ogl_scene_shared_flag_10054b50(void*, void*, SceneWord value) {
    set_ogl_scene_shared_flag_10031bc0(ogl_scene_shared_object_1017a788, static_cast<Byte>(value));
}

void __fastcall set_ogl_scene_clock_10054e70(void* scene, void*, SceneWord low, SceneWord high) {
    ogl_module_store(scene, 0x2c05a, low);
    ogl_module_store(scene, 0x2c05e, high);
}

void __fastcall set_ogl_scene_vector_10054ee0(void* scene, void*, const float* input) {
    if (!input) return;
    constexpr double threshold = 0.0001;
    if (std::abs(static_cast<double>(input[0]) - ogl_module_field<float>(scene, 0x2c06e)) > threshold ||
        std::abs(static_cast<double>(input[1]) - ogl_module_field<float>(scene, 0x2c072)) > threshold) {
        const auto x = ogl_module_field<Word>(input, 0);
        ogl_module_store(scene, 0x2c07a, Byte{1});
        ogl_module_store(scene, 0x2c06e, x);
        const auto y = ogl_module_field<Word>(input, 4);
        const auto z = ogl_module_field<Word>(input, 8);
        ogl_module_store(scene, 0x2c072, y);
        ogl_module_store(scene, 0x2c076, z);
    }
}

void __fastcall visit_ogl_scene_names_100550c0(void* scene, void*, SceneNameCallback callback) {
    if (!callback) return;
    for (auto* node = ogl_module_field<void*>(scene, 0x2c07b); node; node = ogl_module_field<void*>(node, 0x24)) {
        const auto* const name = reinterpret_cast<const char*>(at(node, 4));
        if (ogl_module_field<void*>(node, 0) && *name) callback(nullptr, nullptr, name);
    }
}

void __fastcall visit_ogl_scene_pairs_10055100(void* scene, void*, SceneNameCallback callback) {
    if (!callback) return;
    using Enabled = Byte (__thiscall*)(void*);
    for (auto* node = ogl_module_field<void*>(scene, 0x2c07b); node; node = ogl_module_field<void*>(node, 0x24)) {
        auto* const entry = ogl_module_field<void*>(node, 0);
        const auto* const name = reinterpret_cast<const char*>(at(node, 4));
        if (!entry || !*name || !method_at<Enabled>(entry, 0x3c)(entry)) continue;
        auto* const current = ogl_module_field<void*>(node, 0);
        if (auto* const peer = ogl_module_field<void*>(current, 0x30))
            callback(at(peer, 0x2c), current ? at(current, 0x2c) : nullptr, name);
    }
}

void __fastcall set_ogl_scene_fog_1004c5d0(void*, void*, const float* color, float density) {
    ogl_module_store(ogl_lighting_inputs_10072430, 0x38, Word{0x3f800000});
    const auto red = ogl_module_field<Word>(color, 0);
    const auto green = ogl_module_field<Word>(color, 4);
    const auto blue = ogl_module_field<Word>(color, 8);
    ogl_module_store(ogl_lighting_inputs_10072430, 0x2c, red);
    ogl_module_store(ogl_lighting_inputs_10072430, 0x30, green);
    ogl_module_store(ogl_lighting_inputs_10072430, 0x34, blue);
    ogl_module_store(ogl_depth_atlas_view_1017a918, 0, density);
}

void __fastcall broadcast_ogl_scene_pair_100551b0(void* scene, void*, SceneWord first, SceneWord second) {
    auto* const list = at(scene, 0x2bf66);
    for (auto* node = ogl_module_field<void*>(list, 4); node != list; node = ogl_module_field<void*>(node, 4)) {
        auto* const entry = ogl_module_field<void*>(node, 8);
        method_at<EntryMethod>(entry, 0x28)(entry, second, first, 0);
    }
}
void __fastcall update_ogl_scene_entries_100551f0(void* scene, void*, SceneWord value) {
    auto* const list = at(scene, 0x2bf56);
    for (auto* node = ogl_module_field<void*>(list, 4); node != list;) {
        auto* const entry = ogl_module_field<void*>(node, 8);
        node = ogl_module_field<void*>(node, 4);
        update_ogl_scene_entry_value_100394d0(entry, nullptr, value);
    }
}
float __fastcall get_ogl_scene_reader_value_10055550(void* scene) {
    return ogl_module_field<float>(ogl_module_field<void*>(scene, 0x10), 0x40);
}

// Preserve each pointer type while keeping each native word in one ordered list.
#define OGL_SCENE_ALTERNATE_SLOTS(X) \
    X(0, retain_ogl_named_secondary_100317b0) \
    X(1, release_ogl_named_secondary_10057d00) \
    X(2, delete_ogl_scene_resource_secondary_10055560)

#define OGL_SCENE_PRIMARY_SLOTS(X) \
    X(0, retain_ogl_named_resource_10055410) \
    X(1, release_ogl_named_resource_10055420) \
    X(2, render_ogl_scene_resource_1004c6c0) \
    X(3, render_ogl_scene_resource_1004c650) \
    X(4, find_ogl_scene_type_one_10054830) \
    X(5, find_ogl_scene_type_three_10054900) \
    X(6, set_ogl_scene_range_10053fd0) \
    X(7, set_ogl_scene_reference_10052540) \
    X(8, set_ogl_scene_reference_10052570) \
    X(9, set_ogl_scene_reference_100525a0) \
    X(10, ogl_constant_word_100547d0) \
    X(11, add_ogl_scene_reference_10054620) \
    X(12, add_ogl_scene_reference_10054360) \
    X(13, insert_ogl_scene_resource_record_10054040) \
    X(14, ogl_constant_word_100547e0) \
    X(15, remove_ogl_scene_reference_10054730) \
    X(16, remove_ogl_scene_reference_10054570) \
    X(17, remove_ogl_scene_resource_record_10054230) \
    X(18, set_ogl_scene_word_10055430) \
    X(19, set_ogl_scene_word_10055440) \
    X(20, set_ogl_scene_word_10055450) \
    X(21, set_ogl_scene_word_10055460) \
    X(22, set_ogl_scene_word_10055470) \
    X(23, set_ogl_scene_word_10055480) \
    X(24, set_ogl_scene_word_10055490) \
    X(25, clear_ogl_scene_words_100554a0) \
    X(26, insert_ogl_scene_pool_record_100554b0) \
    X(27, remove_ogl_scene_pool_record_100554c0) \
    X(28, reset_ogl_scene_slots_100554d0) \
    X(29, ogl_constant_word_100547f0) \
    X(30, set_ogl_scene_scale_10055540) \
    X(31, ogl_empty_scene_10054800) \
    X(32, ogl_empty_scene_10054810) \
    X(33, ogl_empty_scene_10054820) \
    X(34, ogl_constant_word_100549d0) \
    X(35, ogl_constant_word_100549e0) \
    X(36, broadcast_ogl_scene_value_100549f0) \
    X(37, dispatch_ogl_scene_argument_10054000) \
    X(38, ogl_empty_scene_10054020) \
    X(39, stage_ogl_scene_settings_10054a50) \
    X(40, set_ogl_scene_shared_flag_10054ac0) \
    X(41, set_ogl_scene_shared_flag_10054ae0) \
    X(42, set_ogl_scene_shared_occlusion_10054b00) \
    X(43, get_ogl_scene_shared_value_10054b10) \
    X(44, get_ogl_scene_shared_intensities_10054b20) \
    X(45, set_ogl_scene_shared_flag_10054b50) \
    X(46, set_ogl_tso_auxiliary_time_10054ce0) \
    X(47, publish_ogl_tso_auxiliary_list_10054e40) \
    X(48, set_ogl_scene_clock_10054e70) \
    X(49, set_ogl_scene_vector_10054ee0) \
    X(50, visit_ogl_scene_names_100550c0) \
    X(51, visit_ogl_scene_pairs_10055100) \
    X(52, set_ogl_app_callback_10055160) \
    X(53, set_ogl_scene_fog_1004c5d0) \
    X(54, broadcast_ogl_scene_pair_100551b0) \
    X(55, update_ogl_scene_entries_100551f0) \
    X(56, get_ogl_scene_reader_value_10055550) \
    X(57, accept_ogl_tso_reference_light_10054470) \
    X(58, ogl_empty_scene_10054030)

#define OGL_DECLARE_SLOT(index, method) decltype(&method) method##_slot;
struct OglSceneAlternateTable {
    OGL_SCENE_ALTERNATE_SLOTS(OGL_DECLARE_SLOT)
    SceneWord padding;
};
struct OglScenePrimaryTable {
    OGL_SCENE_PRIMARY_SLOTS(OGL_DECLARE_SLOT)
    SceneWord padding;
};
#undef OGL_DECLARE_SLOT

#define OGL_ASSERT_ALTERNATE_SLOT(index, method) NR_ASSERT_LAYOUT_32((offsetof(OglSceneAlternateTable, method##_slot) == index * 4), "");
#define OGL_ASSERT_PRIMARY_SLOT(index, method) NR_ASSERT_LAYOUT_32((offsetof(OglScenePrimaryTable, method##_slot) == index * 4), "");
OGL_SCENE_ALTERNATE_SLOTS(OGL_ASSERT_ALTERNATE_SLOT)
OGL_SCENE_PRIMARY_SLOTS(OGL_ASSERT_PRIMARY_SLOT)
#undef OGL_ASSERT_ALTERNATE_SLOT
#undef OGL_ASSERT_PRIMARY_SLOT
NR_ASSERT_LAYOUT_32((offsetof(OglSceneAlternateTable, padding) == 0x0c && sizeof(OglSceneAlternateTable) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(OglScenePrimaryTable, padding) == 0xec && sizeof(OglScenePrimaryTable) == 0xf0), "");

// rend_ogl.dll 100671B0..100671BF and 100671C0..100672AF, including the zero words.
#define OGL_BIND_SLOT(index, method) &method,
constexpr OglSceneAlternateTable ogl_resource_table_100671b0{
    OGL_SCENE_ALTERNATE_SLOTS(OGL_BIND_SLOT)
    0,
};
constexpr OglScenePrimaryTable ogl_resource_table_100671c0{
    OGL_SCENE_PRIMARY_SLOTS(OGL_BIND_SLOT)
    0,
};
#undef OGL_BIND_SLOT
#undef OGL_SCENE_PRIMARY_SLOTS
#undef OGL_SCENE_ALTERNATE_SLOTS
} // namespace nr::graphics
