#include "../platform/msvc_alias.h"
#include "rendserv_control_services.h"
#include "rendserv_renderer_state.h"
#include "../runtime/rts_startup.h"
#include "../core/x87_trig.h"

#include <cstring>
#include <initializer_list>
#include <new>

namespace nr::graphics {

extern "C" {
void __fastcall rendserv_clear_scene_named_tree_10014980(void*);
void __fastcall rendserv_clear_scene_heap_tree_100273b0(void*);
void __fastcall rendserv_clear_scene_tail_pooled_trees_10025790(void*);
void __fastcall rendserv_clear_scene_early_pooled_trees_10025790(void*);
std::uint32_t __fastcall rendserv_scene_insert_object_10026160(void*, void*, void*);
std::uint32_t __fastcall rendserv_scene_remove_object_10026350(void*, void*, void*);
void __fastcall rendserv_scene_submit_scratch_10026ea0(void*, void*, const void*);
void __fastcall rendserv_scene_update_scratch_10026eb0(void*, void*, const void*);
void __fastcall rendserv_scene_set_glare_10026c10(void*, void*, std::uint32_t);
void __fastcall rendserv_scene_set_flare_10026c30(void*, void*, std::uint32_t);
void __fastcall rendserv_ignore_word_10026f50(void*, void*, std::uint32_t);
void __cdecl rendserv_pure_call_10029160();
void __cdecl rendserv_noop_10004e10();
using SceneExit = void (__cdecl*)();
SceneExit __cdecl rendserv_append_exit_10029169(SceneExit);
}

namespace {

using Word = std::uint32_t;

#pragma pack(push, 1)
struct ScratchSample {
    Word zero[4];
    volatile float alternating, half;
};

struct ScratchRecord {
    ScratchRecord* volatile free_next;
    volatile Word word_04;
    volatile Word constructor_zero[6];
    volatile std::uint8_t flag_20;
    std::byte untouched_21[0x0b];
    volatile Word word_2c, word_30;
    std::byte untouched_34[0xa0];
};

struct SceneLink {
    SceneLink* volatile previous;
    SceneLink* volatile next;
};

struct SceneScratch {
    std::byte untouched_0[0x4000];
    ScratchSample samples[0x1000];
    std::byte untouched_1c000[0x1000];
    volatile Word word_1d000;
    ScratchRecord records[0x80];
    std::byte buckets[0x400];
    SceneLink active;
    ScratchRecord* volatile free_head;
    volatile Word word_23e10;
};

struct SceneTreeLink {
    volatile Word color;
    SceneTreeLink* volatile parent;
    SceneTreeLink* volatile left;
    SceneTreeLink* volatile right;
};

struct SceneTree {
    volatile Word count;
    SceneTreeLink end;
};

struct SceneAttachment {
    const void* const* table;
};

struct SceneArray {
    volatile Word count, capacity, growth;
    void* volatile storage;

    SceneAttachment** entries() const { return static_cast<SceneAttachment**>(storage); }
};

struct SceneArrays {
    SceneArray owned, other;
    volatile std::uint8_t flag_20;
};
struct PackedAttachment {
    SceneAttachment* volatile pointer;
};


struct SceneReferenceNode {
    SceneLink link;
    RendservRefCounted* root;
};

struct SceneList {
    SceneLink end;
    volatile Word count;
    void* allocator;
};

using Table = const void* const*;

struct PreviewPlane {
    Table volatile table;
    volatile float normal[3], offset;
};

struct PreviewRecord {
    std::byte untouched_00[0x60];
    PreviewPlane primary[6], alternate[2];
};

struct PreviewScratch {
    Table volatile table;
    PreviewPlane outside[2];
    std::byte untouched_2c[6];
    PreviewRecord records[32];
    volatile Word word_2032;
    PreviewPlane boundaries[6];
    volatile std::uint16_t index;
    volatile std::uint8_t flag;
};

struct PreviewViewport {
    volatile Word left, top, right, bottom;
};

struct SceneHeader {
    Table volatile table;
    ServiceRef refs;
    RendservRefCounted* volatile tracked;
    volatile Word view_words[4];
    volatile Word word_20;
};

struct SceneObject {
    SceneHeader header;
    std::byte contents[0x24042 - sizeof(SceneHeader)];
};

struct PackedWord {
    volatile Word value;
};

struct SceneNameNode {
    SceneTreeLink link;
    char key[0x20];
    const void* item;
};

struct SceneSendNode {
    SceneTreeLink link;
    SceneAttachment* object;
};

struct SceneSendGroup {
    std::int32_t volatile count;
    SceneAttachment*** volatile entries;
};

#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(ScratchSample) == 0x18 && offsetof(ScratchSample, alternating) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(ScratchRecord) == 0xd4 && offsetof(ScratchRecord, flag_20) == 0x20 &&
              offsetof(ScratchRecord, word_2c) == 0x2c), "");
NR_ASSERT_LAYOUT_32((sizeof(SceneScratch) == 0x23e14 && offsetof(SceneScratch, samples) == 0x4000 &&
              offsetof(SceneScratch, word_1d000) == 0x1d000 && offsetof(SceneScratch, records) == 0x1d004 &&
              offsetof(SceneScratch, buckets) == 0x23a04 && offsetof(SceneScratch, active) == 0x23e04 &&
              offsetof(SceneScratch, free_head) == 0x23e0c && offsetof(SceneScratch, word_23e10) == 0x23e10), "");
NR_ASSERT_LAYOUT_32((sizeof(SceneTree) == 0x14 && offsetof(SceneTree, end) == 4 &&
              offsetof(SceneTreeLink, parent) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(SceneLink) == 8 && offsetof(SceneLink, next) == 4 &&
              sizeof(SceneReferenceNode) == 0x0c && offsetof(SceneReferenceNode, root) == 8 &&
              sizeof(SceneList) == 0x10 && offsetof(SceneList, count) == 8 && offsetof(SceneList, allocator) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(SceneArray) == 0x10 && offsetof(SceneArray, storage) == 0x0c &&
              offsetof(SceneArrays, other) == 0x10 && offsetof(SceneArrays, flag_20) == 0x20), "");
NR_ASSERT_LAYOUT_32((sizeof(PreviewPlane) == 0x14 && sizeof(PreviewRecord) == 0x100 &&
              offsetof(PreviewRecord, primary) == 0x60 && offsetof(PreviewRecord, alternate) == 0xd8), "");
NR_ASSERT_LAYOUT_32((sizeof(PreviewScratch) == 0x20b1 && offsetof(PreviewScratch, records) == 0x32 &&
              offsetof(PreviewScratch, word_2032) == 0x2032 && offsetof(PreviewScratch, boundaries) == 0x2036 &&
              offsetof(PreviewScratch, index) == 0x20ae), "");
NR_ASSERT_LAYOUT_32((sizeof(SceneHeader) == 0x24 && sizeof(SceneObject) == 0x24042 &&
              offsetof(SceneHeader, refs) == 4 && offsetof(SceneHeader, view_words) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(SceneNameNode, item) == 0x30 && offsetof(SceneSendNode, object) == 0x10 &&
              sizeof(SceneSendGroup) == 8), "");


void reset_scratch(SceneScratch& scratch) {
    scratch.word_23e10 = 0;
    std::memset(scratch.buckets, 0, sizeof(scratch.buckets));
    scratch.free_head = nullptr;
    for (auto& record : scratch.records) {
        record.word_2c = 0;
        record.word_30 = 0;
        record.word_04 = 0;
        record.free_next = nullptr;
        record.flag_20 = 0;
        record.free_next = scratch.free_head;
        scratch.free_head = &record;
    }
    scratch.active.next = &scratch.active;
    scratch.active.previous = &scratch.active;
}

SceneArrays& scene_arrays(void* scene) {
    return *reinterpret_cast<SceneArrays*>(static_cast<std::byte*>(scene) + 0x23f39);
}

void initialize_array(SceneArray& array) {
    array.count = 0;
    array.capacity = 4;
    array.growth = 4;
    // The Win32 allocator accepts the 4-byte result cell inside this packed array.
    const auto status = ::_memAlloc(const_cast<void**>(&array.storage), 4 * sizeof(SceneAttachment*));
    if (static_cast<int>(status) == 0) array.storage = nullptr;
}

void free_array(SceneArray& array) {
    auto* const entries = array.entries();
    if (entries == nullptr) return;
    ::_memFree(entries);
    array.storage = nullptr;
    array.count = 0;
    array.capacity = 0;
}

SceneAttachment** array_end(const SceneArray& array) {
    auto* const entries = array.entries();
    const auto count = array.count;
    return count == 0 ? entries : entries + count;
}
SceneAttachment** array_slot(void* storage, Word index) {
    return reinterpret_cast<SceneAttachment**>(reinterpret_cast<std::uintptr_t>(storage) +
                                               index * sizeof(SceneAttachment*));
}

bool append_scene_pointer(SceneArray& array, SceneAttachment* entry) {
    const auto capacity = array.capacity;
    if (static_cast<std::int32_t>(array.count) >= static_cast<std::int32_t>(capacity)) {
        void* replacement = nullptr;
        if (static_cast<int>(::_memAlloc(&replacement, (capacity + array.growth) * sizeof(entry))) == 0)
            return false;
        array.capacity = array.capacity + array.growth;
        const auto count = static_cast<std::int32_t>(array.count);
        for (std::int32_t i = 0; i < count; ++i)
            if (auto* cell = array_slot(replacement, static_cast<Word>(i))) *cell = array.entries()[i];
        if (auto* old = array.storage) ::_memFree(old);
        array.storage = replacement;
    }
    const auto count = array.count;
    if (auto* cell = array_slot(array.storage, count)) *cell = entry;
    array.count = count + 1;
    return true;
}

void remove_scene_pointer_at(SceneArray& array, SceneAttachment** found) {
    const auto count = array.count;
    if (!count) return;
    auto* const last = array_end(array);
    for (auto* p = found + 1; p != last; ++p) p[-1] = *p;
    array.count = count - 1;
}

bool remove_scene_pointer(SceneArray& array, SceneAttachment* entry) {
    const auto count = static_cast<std::int32_t>(array.count);
    auto* const first = array.entries();
    for (std::int32_t i = 0; i < count; ++i) {
        if (first[i] != entry) continue;
        remove_scene_pointer_at(array, first + i);
        return true;
    }
    return false;
}

template<class... Args>
void call_attachment(SceneAttachment* attachment, unsigned slot, Args... args) {
    using Method = void (__thiscall*)(SceneAttachment*, Args...);
    reinterpret_cast<Method>(const_cast<void*>(attachment->table[slot]))(attachment, args...);
}

SceneAttachment* volatile& attachment_at(void* scene, std::size_t offset) {
    return reinterpret_cast<PackedAttachment*>(static_cast<std::byte*>(scene) + offset)->pointer;
}

// 10026080 -> 10026090. Clear the field after deleting, not before.
void invalidate_scene_cache(void* scene) {
    auto& cache = attachment_at(scene, 0x2403e);
    if (auto* entry = cache) call_attachment(entry, 0, Word{1});
    cache = nullptr;
}

Word replace_scene_attachment(void* scene, std::size_t offset, SceneAttachment* next) {
    auto& slot = attachment_at(scene, offset);
    if (next) call_attachment(next, 0);
    if (auto* old = slot) call_attachment(old, 1);
    slot = next;
    return 1;
}

void mark_single_other(SceneArrays& arrays) {
    if (!arrays.owned.count && arrays.other.count == 1) arrays.flag_20 = 1;
}

template<class T>
T& scene_field(void* scene, std::size_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::byte*>(scene) + offset);
}

template<unsigned Tag>
Word __fastcall find_scene_name(void* scene, void*, const char* name, void** output) {
    char key[32];
    rendserv_copy_cache_key_10029540(key, name);
    auto& tree = scene_field<SceneTree>(scene, 0x2402a);
    if (tree.count) {
        const auto* const node = rendserv_find_cache_node_1001b660(&tree, key);
        if (node != &tree.end) {
            const auto* item = static_cast<const SceneNameNode*>(node)->item;
            const auto address = reinterpret_cast<std::uintptr_t>(item);
            if (*reinterpret_cast<const Word*>(address + 4) == Tag) {
                *output = address == 0x2c ? nullptr : reinterpret_cast<void*>(address + 8);
                return 1;
            }
        }
    }
    *output = nullptr;
    return 0;
}

template<std::size_t Offset>
void __fastcall store_scene_word(void* scene, void*, Word word) {
    scene_field<PackedWord>(scene, Offset).value = word;
}

void __fastcall clear_scene_embedded_words_10026e90(void* scene) {
    constexpr std::size_t fields[]{0x95, 0x99, 0x9d, 0xad, 0xa9, 0xa1, 0xa5};
    for (const auto offset : fields) scene_field<PackedWord>(scene, 0x23e38 + offset).value = 0;
}

void __fastcall set_scene_float_10026f30(void* scene, void*, double value) {
    nr2003::core::binding_store_float(static_cast<std::byte*>(scene) + 0x23ef9, value);
}

SceneTreeLink* first_scene_tree_node(SceneTreeLink* root) {
    while (auto* left = root->left) root = left;
    return root;
}

SceneTreeLink* next_scene_tree_node(SceneTreeLink* node) {
    if (auto* right = node->right) return first_scene_tree_node(right);
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

// 1001F820 / 1001F7F0. Each group forwards a word to its children.
void reset_scene_group(RendservRefCounted* object) {
    for (unsigned group = 0; group < 3; ++group) {
        auto& values = scene_field<SceneSendGroup>(object, 0x18 + group * sizeof(SceneSendGroup));
        const auto count = values.count;
        if (count <= 0) continue;
        auto* const entries = values.entries;
        for (std::int32_t i = 0; i < count; ++i) call_attachment(*entries[i], 7, Word{0});
    }
}

void __fastcall reset_scene_objects_100269d0(void* scene, void*, Word skip) {
    if (static_cast<std::uint8_t>(skip)) return;
    auto& tree = scene_field<SceneTree>(scene, 0x23f11);
    auto* const root = tree.end.left;
    auto* node = root ? first_scene_tree_node(root) : &tree.end;
    while (node != &tree.end) {
        auto* const object = reinterpret_cast<SceneSendNode*>(node)->object;
        node = next_scene_tree_node(node);
        call_attachment(object, 15, Word{0});
    }
    auto& list = scene_field<SceneList>(scene, 0x23f66);
    for (auto* link = list.end.next; link != &list.end; ) {
        auto* const object = reinterpret_cast<SceneReferenceNode*>(link)->root;
        link = link->next;
        reset_scene_group(object);
    }
}

volatile std::uint8_t scene_flag_10042dc1;

void __fastcall set_scene_flag_10026c50(void*, void*, Word value) { scene_flag_10042dc1 = static_cast<std::uint8_t>(value); }

template<class... Words>
void __fastcall ignore_scene_words(void*, void*, Words...) {}

template<class... Words>
Word __fastcall zero_scene_words(void*, void*, Words...) { return 0; }

Word __fastcall one_scene_word_10026d40(void*, void*, Word) { return 1; }
float __fastcall scene_zero_distance_10026f60() { return 0.0f; }

std::byte list_allocator_10057220, list_allocator_10057230, list_allocator_100481a0;
volatile std::uint8_t list_guard_10057210, list_guard_10057211, list_guard_10048190;

void initialize_scene_list(SceneList& list, void* allocator, volatile std::uint8_t& guard) {
    list.end.previous = &list.end;
    list.end.next = &list.end;
    list.count = 0;
    const auto before = guard;
    if (!(before & 1)) {
        guard = static_cast<std::uint8_t>(before | 1);
        rendserv_append_exit_10029169(rendserv_noop_10004e10);
    }
    list.allocator = allocator;
}

// 10027300. This list owns its nodes but not their payloads.
void free_scene_list_nodes(SceneList& list) {
    auto* link = list.end.next;
    while (link != &list.end && list.count) {
        auto* const next = link->next;
        link->previous->next = next;
        next->previous = link->previous;
        link->next = nullptr;
        link->previous = nullptr;
        ::_memFree(link);
        list.count = list.count - 1;
        link = next;
    }
}

void clear_scene_attachment(void* scene, std::size_t offset, bool owned) {
    auto& member = attachment_at(scene, offset);
    if (auto* entry = member) {
        if (owned) call_attachment(entry, 0, Word{1});
        else call_attachment(entry, 1);
    }
    member = nullptr;
}

// 10028210. Only an exact in-place transform gets a scratch copy.
void transpose_transform(volatile float* output, const volatile float* matrix, const volatile float* input) {
    float scratch[3];
    auto* const result = output == input ? scratch : output;
    using nr2003::core::binding_store_float;
    const auto row0_zy = static_cast<long double>(matrix[6]) * input[2] +
                         static_cast<long double>(matrix[3]) * input[1];
    binding_store_float(const_cast<float*>(&result[0]), row0_zy + static_cast<long double>(matrix[0]) * input[0]);
    for (unsigned i = 1; i < 3; ++i) {
        const auto row_xz = static_cast<long double>(matrix[i]) * input[0] +
                            static_cast<long double>(matrix[6 + i]) * input[2];
        binding_store_float(const_cast<float*>(&result[i]), row_xz + static_cast<long double>(matrix[3 + i]) * input[1]);
    }
    if (result != output) std::memcpy(const_cast<float*>(output), scratch, sizeof scratch);
}

template<unsigned MatrixOffset>
void __fastcall transform_plane(PreviewPlane* out, void*, const PreviewPlane* in, const volatile float* transform) {
    const auto* const matrix = transform + MatrixOffset;
    transpose_transform(out->normal, matrix, in->normal);
    const auto z = static_cast<long double>(matrix[11]) * in->normal[2];
    const auto y = static_cast<long double>(matrix[10]) * in->normal[1];
    const auto xyz = (z + y) + static_cast<long double>(matrix[9]) * in->normal[0];
    nr2003::core::binding_store_float(const_cast<float*>(&out->offset), xyz + in->offset);
}

const void* const preview_plane_table_100354ac[]{reinterpret_cast<const void*>(transform_plane<0>)};
const void* const preview_plane_table_100354b0[]{
    reinterpret_cast<const void*>(transform_plane<0>),
    reinterpret_cast<const void*>(transform_plane<12>),
};

extern const void* const preview_scratch_table_100354a8[1];

PreviewScratch* __fastcall delete_preview_10026cf0(PreviewScratch* scratch, void*, Word flags) {
    scratch->table = preview_scratch_table_100354a8;
    if (flags & 1u) ::_memFree(scratch);
    return scratch;
}

const void* const preview_scratch_table_100354a8[]{reinterpret_cast<const void*>(delete_preview_10026cf0)};

template<class Result>
Result call_camera_view(void* camera, unsigned slot) {
    const auto table = *static_cast<Table volatile*>(camera);
    return reinterpret_cast<Result (__thiscall*)(void*)>(const_cast<void*>(table[slot]))(camera);
}

} // namespace

extern "C" {
void* volatile rendserv_scene_camera_view_10042dc4;
void* volatile rendserv_scene_preview_scratch_10042dcc;
volatile std::uint8_t rendserv_scene_preview_active_10042dd0;
}

namespace {

void draw_preview_message_10025300() {
    auto* const camera = rendserv_scene_camera_view_10042dc4;
    if (!camera) return;
    call_camera_view<Word>(camera, 3);
    const auto* viewport = call_camera_view<const PreviewViewport*>(rendserv_scene_camera_view_10042dc4, 14);
    rendserv_notify_active_100061c0(rendserv_active_renderer_10042244);
    rendserv_active_renderer_10042244->flag_5d = 0;

    const std::uint8_t gray[]{0x40, 0x40, 0x40, 0xff};
    const Word top = viewport->top, left = viewport->left;
    auto* renderer = rendserv_active_renderer_10042244;
    using Fill = void (__thiscall*)(RendservRenderer*, Word, Word, Word, Word, const std::uint8_t*);
    const auto fill = reinterpret_cast<Fill>(const_cast<void*>(renderer->table[33]));
    const auto height = viewport->bottom - top + 1u;
    const auto width = viewport->right - left + 1u;
    fill(renderer, left, top, width, height, gray);

    using Text = void (__thiscall*)(RendservRenderer*, Word, Word, const char*, Word, Word);
    auto print = [viewport](Word y_offset, const char* message) {
        const auto table = rendserv_active_renderer_10042244->table;
        const auto y = viewport->top + y_offset;
        const auto x = viewport->left + 10u;
        const auto method = reinterpret_cast<Text>(const_cast<void*>(table[35]));
        method(rendserv_active_renderer_10042244, x, y, message, 0xffffffffu, 0);
    };
    print(10, "The dedicated server renderer"); // 1003EA00
    print(24, "does not draw 3D scenes."); // 1003EA20
    rendserv_notify_active_100061c0(rendserv_active_renderer_10042244);
}

} // namespace

// 100254DA..1002555F. The receiver points to Scene+0x24, not to the object view.
extern "C" void __fastcall rendserv_initialize_scene_scratch_100254a0(void* storage) {
    auto& scratch = *static_cast<SceneScratch*>(storage);
    scratch.word_1d000 = 0;
    for (auto& record : scratch.records) {
        record.free_next = nullptr;
        record.word_04 = 0;
        for (std::size_t i = 0; i < 6; ++i) record.constructor_zero[i] = 0;
        record.flag_20 = 0;
        record.word_2c = 0;
        record.word_30 = 0;
    }
    scratch.active.previous = nullptr;
    scratch.active.next = nullptr;
    scratch.free_head = nullptr;
    scratch.word_23e10 = 0;
    reset_scratch(scratch);
    std::memset(scratch.samples, 0, sizeof(scratch.samples));
    for (std::size_t i = 0; i < 0x1000; ++i) {
        scratch.samples[i].alternating = (i & 1) == 0 ? 1.0f : 0.0f;
        scratch.samples[i].half = 0.5f;
    }
}

// 100251E0 publishes scratch only for the synchronous preview.
extern "C" void __fastcall rendserv_draw_scene_preview_100251e0(void*, void*, void* camera) {
    PreviewScratch scratch;
    for (auto& plane : scratch.outside) plane.table = preview_plane_table_100354b0;
    for (auto& record : scratch.records) {
        for (auto& plane : record.primary) plane.table = preview_plane_table_100354ac;
        for (auto& plane : record.alternate) plane.table = preview_plane_table_100354b0;
    }
    for (auto& plane : scratch.boundaries) plane.table = preview_plane_table_100354ac;
    scratch.word_2032 = 0;
    rendserv_scene_preview_scratch_10042dcc = &scratch;
    scratch.index = 0xffff;
    scratch.flag = 0;
    scratch.table = preview_scratch_table_100354a8;
    rendserv_scene_camera_view_10042dc4 = camera ? static_cast<std::byte*>(camera) + 4 : nullptr;
    rendserv_scene_preview_active_10042dd0 = 1;
    draw_preview_message_10025300();
    rendserv_scene_preview_active_10042dd0 = 0;
    rendserv_scene_camera_view_10042dc4 = nullptr;
    rendserv_scene_preview_scratch_10042dcc = nullptr;
}

extern "C" Word __fastcall rendserv_scene_set_attachment_10026490(void* scene, void*, void* entry) {
    return replace_scene_attachment(scene, 0x23ee9, static_cast<SceneAttachment*>(entry));
}

extern "C" Word __fastcall rendserv_scene_set_attachment_100264d0(void* scene, void*, void* entry) {
    return replace_scene_attachment(scene, 0x23eed, static_cast<SceneAttachment*>(entry));
}

extern "C" Word __fastcall rendserv_scene_set_view_words_10026510(void* scene, void*, Word a, Word b, Word c, Word d) {
    auto* fields = reinterpret_cast<PreviewViewport*>(static_cast<std::byte*>(scene) + 0x10);
    fields->left = a;
    fields->top = b;
    fields->right = c;
    fields->bottom = d;
    return 1;
}

extern "C" Word __fastcall rendserv_scene_add_owned_10026540(void* scene, void*, void* entry) {
    auto& arrays = scene_arrays(scene);
    if (!append_scene_pointer(arrays.owned, static_cast<SceneAttachment*>(entry))) return 0;
    arrays.flag_20 = 0;
    invalidate_scene_cache(scene);
    return 1;
}

extern "C" Word __fastcall rendserv_scene_add_owned_10026650(void* scene, void*, void* entry) {
    auto& arrays = scene_arrays(scene);
    if (!append_scene_pointer(arrays.owned, static_cast<SceneAttachment*>(entry))) return 0;
    arrays.flag_20 = 0;
    return 1;
}

extern "C" Word __fastcall rendserv_scene_remove_owned_10026750(void* scene, void*, void* entry) {
    auto& arrays = scene_arrays(scene);
    if (!remove_scene_pointer(arrays.owned, static_cast<SceneAttachment*>(entry))) return 0;
    mark_single_other(arrays);
    invalidate_scene_cache(scene);
    return 1;
}

extern "C" Word __fastcall rendserv_scene_add_other_10026800(void* scene, void*, void* entry) {
    auto& arrays = scene_arrays(scene);
    if (!append_scene_pointer(arrays.other, static_cast<SceneAttachment*>(entry))) return 0;
    mark_single_other(arrays);
    return 1;
}

extern "C" Word __fastcall rendserv_scene_remove_other_10026910(void* scene, void*, void* entry) {
    auto& arrays = scene_arrays(scene);
    if (!remove_scene_pointer(arrays.other, static_cast<SceneAttachment*>(entry))) return 0;
    mark_single_other(arrays);
    return 1;
}

// 10026D80 only clears the fields that belong to the scratch reset.
extern "C" void __fastcall rendserv_reset_scene_scratch_10026d80(void* storage) {
    reset_scratch(*static_cast<SceneScratch*>(storage));
}

// 10026FB0. The sentinel points to itself through its parent link.
extern "C" void* __fastcall rendserv_initialize_scene_tree_10026fb0(void* storage) {
    auto& tree = *static_cast<SceneTree*>(storage);
    tree.count = 0;
    tree.end.color = 0;
    tree.end.parent = nullptr;
    tree.end.left = nullptr;
    tree.end.right = nullptr;
    tree.end.parent = &tree.end;
    return storage;
}

// 1002560A..10025672. Each array keeps its own allocation result.
extern "C" void __fastcall rendserv_initialize_scene_arrays_100254a0(void* scene) {
    auto& arrays = scene_arrays(scene);
    initialize_array(arrays.owned);
    initialize_array(arrays.other);
    arrays.flag_20 = 0;
}

// 10025862..100258D1. Remove the front entry before calling its release method.
extern "C" void __fastcall rendserv_release_scene_array_entries_10025790(void* scene) {
    auto& array = scene_arrays(scene).owned;
    auto* first = array.entries();
    while (first != array_end(array)) {
        auto* const entry = *first;
        remove_scene_pointer_at(array, first);
        first = array.entries();
        call_attachment(entry, 1);
    }
}

// 10025B8B..10025BEB. The owned entries must already have been released.
extern "C" void __fastcall rendserv_free_scene_arrays_10025790(void* scene) {
    auto& arrays = scene_arrays(scene);
    free_array(arrays.other);
    free_array(arrays.owned);
}

// 100258D1, 1002595A and 100259B2. Pass one of the three lists of owned references.
extern "C" void __fastcall rendserv_drain_scene_reference_list_10025790(void* storage) {
    auto& list = *static_cast<SceneList*>(storage);
    auto* link = list.end.next;
    while (link != &list.end) {
        auto* const root = reinterpret_cast<SceneReferenceNode*>(link)->root;
        if (list.count != 0) {
            auto* const previous = link->previous;
            auto* const next = link->next;
            link->next = nullptr;
            previous->next = next;
            next->previous = previous;
            link->previous = nullptr;
            ::_memFree(link);
            list.count = list.count - 1;
        }
        link = list.end.next;
        rendserv_ref_release_10005260(root);
    }
}

namespace {

extern const void* const scene_table_100354c8[];
extern const void* const scene_lifetime_table_100354b8[];

void __fastcall reset_scene_scratch_10026ec0(void* scene) {
    rendserv_reset_scene_scratch_10026d80(static_cast<std::byte*>(scene) + 0x24);
}

// 10025790 takes the +4 view. 10026F80 owns the final free.
void* __fastcall delete_scene_10026f80(ServiceRef* refs, void*, Word flags) {
    auto* const scene = reinterpret_cast<std::byte*>(refs) - 4;
    auto& header = *reinterpret_cast<SceneHeader*>(scene);
    auto* const owned = attachment_at(scene, 0x23ef5);
    header.table = scene_table_100354c8;
    refs->table = scene_lifetime_table_100354b8;
    if (owned) call_attachment(owned, 0, Word{1});
    attachment_at(scene, 0x23ef5) = nullptr;
    for (const auto offset : {0x23ee9u, 0x23eedu, 0x23ef1u})
        clear_scene_attachment(scene, offset, false);
    for (const auto offset : {0x23fa6u, 0x23faeu, 0x2403eu, 0x23faau})
        clear_scene_attachment(scene, offset, true);
    rendserv_release_scene_array_entries_10025790(scene);
    rendserv_drain_scene_reference_list_10025790(scene + 0x23f66);
    free_scene_list_nodes(scene_field<SceneList>(scene, 0x23f86));
    rendserv_drain_scene_reference_list_10025790(scene + 0x23f76);
    rendserv_drain_scene_reference_list_10025790(scene + 0x23f96);
    auto* const tracked = header.tracked;
    rendserv_scene_camera_view_10042dc4 = nullptr;
    if (tracked) rendserv_ref_release_10005260(tracked);
    header.tracked = nullptr;
    rendserv_clear_scene_named_tree_10014980(scene + 0x2402a);
    rendserv_clear_scene_tail_pooled_trees_10025790(scene);
    for (const auto offset : {0x23f96u, 0x23f86u, 0x23f76u, 0x23f66u})
        free_scene_list_nodes(scene_field<SceneList>(scene, offset));
    rendserv_free_scene_arrays_10025790(scene);
    rendserv_clear_scene_early_pooled_trees_10025790(scene);
    rendserv_clear_scene_heap_tree_100273b0(scene + 0x23efd);
    refs->table = rendserv_ref_base_10034430;
    if (flags & 1) ::_memFree(scene);
    return scene;
}

#define METHOD(function) reinterpret_cast<const void*>(function)
const void* const scene_lifetime_table_100354b8[]{
    METHOD(add_gdi_ref_10027d90), METHOD(release_gdi_ref_10027da0), METHOD(delete_scene_10026f80),
};

const void* const scene_table_100354c8[]{
    METHOD(add_service_ref_10004c60),
    METHOD(release_service_ref_10004c70),
    METHOD(rendserv_ignore_word_10026f50), // 100252D0
    METHOD(rendserv_draw_scene_preview_100251e0),
    METHOD(find_scene_name<1>), // 10026A60
    METHOD(find_scene_name<3>), // 10026B30
    METHOD(rendserv_scene_set_view_words_10026510),
    METHOD(rendserv_scene_set_attachment_10026490),
    METHOD(rendserv_scene_set_attachment_100264d0),
    METHOD(one_scene_word_10026d40),
    METHOD(zero_scene_words<Word>), // 100269B0
    METHOD(rendserv_scene_add_other_10026800),
    METHOD(rendserv_scene_add_owned_10026540),
    METHOD(rendserv_scene_insert_object_10026160),
    METHOD(zero_scene_words<Word>), // 100269C0
    METHOD(rendserv_scene_remove_other_10026910),
    METHOD(rendserv_scene_remove_owned_10026750),
    METHOD(rendserv_scene_remove_object_10026350),
    METHOD(store_scene_word<0x23ecd>), // 10026E20
    METHOD(store_scene_word<0x23ed1>), // 10026E30
    METHOD(store_scene_word<0x23ed5>), // 10026E40
    METHOD(store_scene_word<0x23edd>), // 10026E50
    METHOD(store_scene_word<0x23ed9>), // 10026E60
    METHOD(store_scene_word<0x23ee1>), // 10026E70
    METHOD(store_scene_word<0x23ee5>), // 10026E80
    METHOD(clear_scene_embedded_words_10026e90),
    METHOD(rendserv_scene_submit_scratch_10026ea0),
    METHOD(rendserv_scene_update_scratch_10026eb0),
    METHOD(reset_scene_scratch_10026ec0),
    reinterpret_cast<const void*>(zero_scene_words<Word, Word>), // 10026DF0
    METHOD(set_scene_float_10026f30),
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>), // 10026F70
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>),
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>),
    METHOD(zero_scene_words<Word>), // 10026E00
    reinterpret_cast<const void*>(zero_scene_words<Word, Word, Word>), // 10026E10
    METHOD(reset_scene_objects_100269d0),
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word, Word, Word>), // 10026150
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word, Word>), // 10026F40
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word, Word, Word, Word, Word, Word, Word, Word>), // 10026C00
    METHOD(rendserv_scene_set_glare_10026c10),
    METHOD(rendserv_scene_set_flare_10026c30),
    METHOD(set_scene_flag_10026c50),
    METHOD(scene_zero_distance_10026f60), // 10026C60
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>), // 10026C70
    METHOD(rendserv_ignore_word_10026f50), // 10026C80
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>),
    METHOD(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>),
    METHOD(rendserv_ignore_word_10026f50),
    METHOD(rendserv_ignore_word_10026f50),
    METHOD(rendserv_ignore_word_10026f50),
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>), // 10026C90
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>),
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>),
    METHOD(rendserv_ignore_word_10026f50),
    METHOD(scene_zero_distance_10026f60),
    METHOD(rendserv_scene_add_owned_10026650),
    reinterpret_cast<const void*>(ignore_scene_words<Word, Word>),
};

#define PURE METHOD(rendserv_pure_call_10029160)
const void* const scene_base_table_100355b8[]{
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE, METHOD(one_scene_word_10026d40),
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE, PURE,
    PURE, PURE, PURE, PURE, PURE, PURE, PURE,
};
#undef PURE
#undef METHOD

NR_ASSERT_LAYOUT_32((sizeof scene_base_table_100355b8 / sizeof(void*) == 57), "");
NR_ASSERT_LAYOUT_32((sizeof scene_table_100354c8 / sizeof(void*) == 59), "");
NR_ASSERT_LAYOUT_32((sizeof scene_lifetime_table_100354b8 / sizeof(void*) == 3), "");

void* initialize_scene_100254a0(void* allocation) {
    auto& header = (::new (allocation) SceneObject)->header;
    auto* const scene = static_cast<std::byte*>(allocation);
    header.table = scene_base_table_100355b8;
    header.refs.count = 1;
    header.refs.table = rendserv_ref_base_10034430;
    header.tracked = nullptr;
    header.view_words[0] = 0;
    header.view_words[1] = 0;
    header.view_words[2] = 0x3e800000;
    header.view_words[3] = 0x451c4000;
    header.word_20 = 0;
    rendserv_initialize_scene_scratch_100254a0(scene + 0x24);
    std::memset(scene + 0x23e44, 0, 0x23f01 - 0x23e44);
    for (const auto offset : {0x23efdu, 0x23f11u, 0x23f25u})
        rendserv_initialize_scene_tree_10026fb0(scene + offset);
    rendserv_initialize_scene_arrays_100254a0(scene);
    initialize_scene_list(scene_field<SceneList>(scene, 0x23f66), &list_allocator_10057220, list_guard_10057210);
    initialize_scene_list(scene_field<SceneList>(scene, 0x23f76), &list_allocator_10057230, list_guard_10057211);
    initialize_scene_list(scene_field<SceneList>(scene, 0x23f86), &list_allocator_10057230, list_guard_10057211);
    initialize_scene_list(scene_field<SceneList>(scene, 0x23f96), &list_allocator_100481a0, list_guard_10048190);
    for (const auto offset : {0x23fa6u, 0x23faau, 0x23faeu}) attachment_at(scene, offset) = nullptr;
    for (std::size_t offset = 0x23fb2; offset <= 0x2402a; offset += sizeof(SceneTree))
        rendserv_initialize_scene_tree_10026fb0(scene + offset);
    attachment_at(scene, 0x2403e) = nullptr;
    header.table = scene_table_100354c8;
    header.refs.table = scene_lifetime_table_100354b8;
    for (const auto offset : {0x23f62u, 0x23f5eu, 0x23f5au}) scene_field<PackedWord>(scene, offset).value = 0;
    return scene;
}

} // namespace

extern "C" Word __fastcall rendserv_create_scene_10025440(RendservRenderer* renderer, void*, void** output, Word) {
    void* volatile* const published = output;
    *published = nullptr;
    void* allocation = output;
    Word result = 0;
    if (static_cast<int>(::_memAlloc(&allocation, sizeof(SceneObject))) != 0 && allocation) {
        *published = initialize_scene_100254a0(allocation);
        result = 1;
    }
    rendserv_notify_active_100061c0(renderer);
    return result;
}

} // namespace nr::graphics
