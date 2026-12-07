#include "../platform/msvc_alias.h"
#include "../runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>

namespace nr::graphics {

using ExitCallback = void (__cdecl*)();
extern "C" ExitCallback __cdecl rendserv_append_exit_10029169(ExitCallback);
extern "C" void __cdecl rendserv_noop_10004e10();

// This callback returns without changing state.
extern "C" void __cdecl rendserv_noop_10023f00() {}

struct RendservStartupNameLink {
    std::uint32_t color;
    RendservStartupNameLink* parent;
    RendservStartupNameLink* left;
    RendservStartupNameLink* right;
};

struct RendservStartupNameTree {
    std::uint32_t count;
    RendservStartupNameLink end;
};

NR_ASSERT_LAYOUT_32((sizeof(RendservStartupNameTree) == 0x14 && offsetof(RendservStartupNameTree, end) == 4), "");
extern "C" {
RendservStartupNameTree rendserv_startup_name_tree_10042320;
}

namespace {

volatile std::uint8_t exit_guard_1005723d;
volatile std::uint8_t exit_guard_100573f7;
volatile std::uint8_t scene_exit_guard_100573bb;
volatile std::uint8_t name_tree_exit_guard_10042334, name_tree_node_guard_10057515;
volatile std::uint32_t startup_word_10042dd4;
volatile std::uint32_t startup_word_10042dd8;

struct SceneAuxiliary;
using DeleteSceneAuxiliary = SceneAuxiliary* (__fastcall*)(SceneAuxiliary*, void*, std::uint32_t);

struct SceneAuxiliary {
    const DeleteSceneAuxiliary* volatile table;
    void* volatile source;
};

NR_ASSERT_LAYOUT_32((sizeof(SceneAuxiliary) == 8 && offsetof(SceneAuxiliary, source) == 4), "");

SceneAuxiliary scene_auxiliary_10042db8;
SceneAuxiliary* __fastcall delete_scene_auxiliary_10026cd0(SceneAuxiliary*, void*, std::uint32_t);
const DeleteSceneAuxiliary scene_auxiliary_table_100354a4[]{delete_scene_auxiliary_10026cd0};

SceneAuxiliary* __fastcall delete_scene_auxiliary_10026cd0(
    SceneAuxiliary* object, void*, std::uint32_t flags) {
    object->table = scene_auxiliary_table_100354a4;
    if (flags & 1u) ::_memFree(object);
    return object;
}

void __cdecl reset_scene_auxiliary_table_100251d0() {
    scene_auxiliary_10042db8.table = scene_auxiliary_table_100354a4;
}

// Bit zero guards the write, not the exit registration.
void register_guarded_exit(volatile std::uint8_t& guard, ExitCallback callback) {
    const auto saved = guard;
    if ((saved & 1u) == 0) guard = static_cast<std::uint8_t>(saved | 1u);
    rendserv_append_exit_10029169(callback);
}

void clear_named_branch_1000e4a0(RendservStartupNameLink* node, bool is_root) {
    if (!node) return;
    clear_named_branch_1000e4a0(node->left, false);
    auto* const right = node->right;
    node->left = nullptr;
    clear_named_branch_1000e4a0(right, false);
    node->right = nullptr;
    if (!(name_tree_node_guard_10057515 & 1u)) {
        register_guarded_exit(name_tree_node_guard_10057515, rendserv_noop_10004e10);
        if (!(name_tree_node_guard_10057515 & 1u))
            register_guarded_exit(name_tree_node_guard_10057515, rendserv_noop_10004e10);
    }
    ::_memFree(node);
    if (!is_root) --rendserv_startup_name_tree_10042320.count;
}

void __cdecl clear_startup_name_tree_1000cb90() {
    const auto saved = name_tree_exit_guard_10042334;
    if (saved & 1u) return;
    name_tree_exit_guard_10042334 = static_cast<std::uint8_t>(saved | 1u);
    auto& tree = rendserv_startup_name_tree_10042320;
    clear_named_branch_1000e4a0(tree.end.left, true);
    tree.end.left = nullptr;
    tree.count = 0;
}

} // namespace

extern "C" void __cdecl rendserv_startup_name_tree_init_1000cb40() {
    auto& tree = rendserv_startup_name_tree_10042320;
    tree.end.parent = &tree.end;
    tree.count = 0;
    tree.end.color = 0;
    tree.end.left = nullptr;
    tree.end.right = nullptr;
    rendserv_append_exit_10029169(clear_startup_name_tree_1000cb90);
}

extern "C" void __cdecl rendserv_initialize_exit_guard_1000e070() {
    register_guarded_exit(exit_guard_100573f7, rendserv_noop_10004e10);
}

extern "C" void __cdecl rendserv_register_scene_exit_10013fb0() {
    register_guarded_exit(scene_exit_guard_100573bb, rendserv_noop_10004e10);
}

extern "C" void __cdecl rendserv_initialize_exit_guard_10022fc5() {
    register_guarded_exit(exit_guard_1005723d, rendserv_noop_10023f00);
}

extern "C" void __cdecl rendserv_initialize_scene_auxiliary_10025190() {
    scene_auxiliary_10042db8.source = nullptr;
    scene_auxiliary_10042db8.table = scene_auxiliary_table_100354a4;
    rendserv_append_exit_10029169(reset_scene_auxiliary_table_100251d0);
}

extern "C" void* __cdecl rendserv_scene_auxiliary_source_10042dbc() {
    return scene_auxiliary_10042db8.source;
}

extern "C" void __cdecl rendserv_register_scene_exit_10026ca0() {
    register_guarded_exit(scene_exit_guard_100573bb, rendserv_noop_10004e10);
}

extern "C" void __cdecl rendserv_copy_startup_word_10027ea0() {
    startup_word_10042dd4 = startup_word_10042dd8;
}

} // namespace nr::graphics
