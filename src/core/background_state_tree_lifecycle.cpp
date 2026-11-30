#include "background_state_tree_lifecycle.h"
#include "../menus/startup_audio.h"
#include "crt_startup.h"
#include "series_selection.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {
template <class T> volatile T &field(void *base, std::uint32_t offset) {
  return *reinterpret_cast<volatile T *>(
      reinterpret_cast<std::uintptr_t>(base) + offset);
}
} // namespace

// Main 0059D4B0 and 0059D4C0: distinct native one-byte callbacks.
#pragma optimize("gty", on)
__declspec(noinline) void __cdecl background_tree_exit_0059d4b0() {}
__declspec(noinline) void __cdecl background_tree_exit_0059d4c0() {}
#pragma optimize("", off)

// Main 0059D450, 41 bytes.
void *__cdecl background_tree_pool_0059d450() {
  const auto guard = background_tree_guard_00fa9bd6;
  if ((guard & 1u) == 0) {
    background_tree_guard_00fa9bd6 = guard | 1u;
    register_exit_006c4f40(background_tree_exit_0059d4c0);
  }
  return background_tree_pool_00fa9bc0;
}

// Main 0059D480, 41 bytes.
void *__cdecl background_tree_pool_0059d480() {
  const auto guard = background_tree_guard_00fa9bd5;
  if ((guard & 1u) == 0) {
    background_tree_guard_00fa9bd5 = guard | 1u;
    register_exit_006c4f40(background_tree_exit_0059d4b0);
  }
  return background_tree_pool_00fa9ba0;
}

// Main 0059D4D0, 139 bytes. Capture the right child before clearing the left.
void __thiscall BackgroundTreeLifecycle::destroy_0059d4d0(void *argument) {
  void *volatile node = argument;
  if (node == nullptr)
    return;
  auto *left = field<void *>(node, 8);
  if (left != nullptr)
    destroy_0059d4d0(left);
  auto *right = field<void *>(node, 12);
  field<std::uint32_t>(node, 8) = 0;
  if (right != nullptr)
    destroy_0059d4d0(right);
  field<std::uint32_t>(node, 12) = 0;
  const auto first = background_tree_guard_00fa9bd6;
  if ((first & 1u) == 0) {
    background_tree_guard_00fa9bd6 = first | 1u;
    register_exit_006c4f40(background_tree_exit_0059d4c0);
    const auto second = background_tree_guard_00fa9bd6;
    if ((second & 1u) == 0) {
      background_tree_guard_00fa9bd6 = second | 1u;
      register_exit_006c4f40(background_tree_exit_0059d4c0);
    }
  }
  memory_free_005cfccc(node);
  field<std::uint32_t>(this, 0) = field<std::uint32_t>(this, 0) - 1u;
}

// Main 0059D560, 139 bytes.
void __thiscall BackgroundTreeLifecycle::destroy_0059d560(void *argument) {
  void *volatile node = argument;
  if (node == nullptr)
    return;
  auto *left = field<void *>(node, 8);
  if (left != nullptr)
    destroy_0059d560(left);
  auto *right = field<void *>(node, 12);
  field<std::uint32_t>(node, 8) = 0;
  if (right != nullptr)
    destroy_0059d560(right);
  field<std::uint32_t>(node, 12) = 0;
  const auto first = background_tree_guard_00fa9bd5;
  if ((first & 1u) == 0) {
    background_tree_guard_00fa9bd5 = first | 1u;
    register_exit_006c4f40(background_tree_exit_0059d4b0);
    const auto second = background_tree_guard_00fa9bd5;
    if ((second & 1u) == 0) {
      background_tree_guard_00fa9bd5 = second | 1u;
      register_exit_006c4f40(background_tree_exit_0059d4b0);
    }
  }
  memory_free_005cfccc(node);
  field<std::uint32_t>(this, 0) = field<std::uint32_t>(this, 0) - 1u;
}

// Main 0059B6D0, 199 bytes. The second tree is read after the first tree is
// freed.
void __thiscall BackgroundStateReleaseView::release_contents_0059b6d0() {
  auto *second = reinterpret_cast<std::uint8_t *>(this) + 0x23;
  auto *root = field<void *>(second, 12);
  if (root != nullptr) {
    auto *left = field<void *>(root, 8);
    if (left != nullptr)
      reinterpret_cast<BackgroundTreeLifecycle *>(second)->destroy_0059d560(
          left);
    auto *right = field<void *>(root, 12);
    field<std::uint32_t>(root, 8) = 0;
    if (right != nullptr)
      reinterpret_cast<BackgroundTreeLifecycle *>(second)->destroy_0059d560(
          right);
    field<std::uint32_t>(root, 12) = 0;
    background_tree_pool_0059d480();
    background_tree_pool_0059d480();
    memory_free_005cfccc(root);
    const auto count = field<std::uint32_t>(second, 0) - 1u;
    field<std::uint32_t>(second, 12) = 0;
    field<std::uint32_t>(second, 0) = count;
  }
  auto *first = reinterpret_cast<std::uint8_t *>(this) + 0x0F;
  field<std::uint32_t>(second, 12) = 0;
  field<std::uint32_t>(second, 0) = 0;
  root = field<void *>(first, 12);
  if (root != nullptr) {
    auto *left = field<void *>(root, 8);
    if (left != nullptr)
      reinterpret_cast<BackgroundTreeLifecycle *>(first)->destroy_0059d4d0(
          left);
    auto *right = field<void *>(root, 12);
    field<std::uint32_t>(root, 8) = 0;
    if (right != nullptr)
      reinterpret_cast<BackgroundTreeLifecycle *>(first)->destroy_0059d4d0(
          right);
    field<std::uint32_t>(root, 12) = 0;
    background_tree_pool_0059d450();
    const auto guard = background_tree_guard_00fa9bd6;
    if ((guard & 1u) == 0) {
      background_tree_guard_00fa9bd6 = guard | 1u;
      register_exit_006c4f40(background_tree_exit_0059d4c0);
    }
    memory_free_005cfccc(root);
    const auto count = field<std::uint32_t>(first, 0) - 1u;
    field<std::uint32_t>(first, 12) = 0;
    field<std::uint32_t>(first, 0) = count;
  }
  field<std::uint32_t>(first, 12) = 0;
  field<std::uint32_t>(first, 0) = 0;
}

namespace {
using namespace background_detail;

TrackSceneSound *__fastcall
delete_track_scene_sound_005ae7c0(TrackSceneSound *, void *, std::uint32_t);
const TrackSceneSoundMethods track_scene_sound_methods_006f71b4{
    delete_track_scene_sound_005ae7c0};

TrackSceneSound *__fastcall
delete_track_scene_sound_005ae7c0(TrackSceneSound *sound, void *,
                                  std::uint32_t flags) {
  return destroy_track_scene_sound<memory_free_005cfccc>(
      sound, track_scene_sound_methods_006f71b4, flags);
}

// 005AEB20 is the stock one-byte return registered by 005AEAF0.
__declspec(noinline) void __cdecl finish_scene_effect_allocator_005aeb20() {}

#pragma optimize("gty", on)
SceneEffectTree &scene_effect_tree() {
  return *reinterpret_cast<SceneEffectTree *>(main_zero_state_00761000 +
                                              (0xe7b670 - 0x761000));
}

void __cdecl finish_scene_effect_tree_005ae090() {
  clear_scene_effect_tree_at_exit(scene_effect_tree());
}
} // namespace

// Main 005AE040 initializes the sentinel before registering 005AE090.
void __cdecl cpp_initializer_005ae040() {
  initialize_scene_effect_tree(scene_effect_tree());
  register_exit_006c4f40(finish_scene_effect_tree_005ae090);
}
#pragma optimize("", off)

// 005AE210 releases effects in key order before freeing the current tree.
void __cdecl release_scene_effect_tree_005ae210() {
  auto &tree = scene_effect_tree();
  auto &guard = static_cast<volatile std::uint8_t &>(
      main_zero_state_00761000[0xfa8d75 - 0x761000]);
  release_scene_effect_tree(tree, [&](menus::ResourceNodeBase *node) {
    guard_scene_effect_exit(guard, register_exit_006c4f40,
                            finish_scene_effect_allocator_005aeb20);
    memory_free_005cfccc(node);
  });
}
} // namespace nr2003::core

namespace nr2003::core::background_detail {
menus::ResourceNodeBase *
    *__thiscall SceneEffectTree::insert_track_scene_sound_005ae800(
        menus::ResourceNodeBase **volatile output,
        TrackSceneSound *const *volatile record) {
  auto &guard = static_cast<volatile std::uint8_t &>(
      main_zero_state_00761000[0xfa8d75 - 0x761000]);
  return insert_scene_effect<compare_strings_006c6530, register_exit_006c4f40>(
      *this, output, record, guard, finish_scene_effect_allocator_005aeb20);
}
} // namespace nr2003::core::background_detail

namespace nr::physics {

// 005AE0F0 receives a filename from the renderer's scene slot +0xC8.
void __cdecl register_track_scene_sound_005ae0f0(void *, void *,
                                                 const char *filename) {
  namespace core = nr2003::core;
  using namespace core::background_detail;
  register_track_scene_sound<
      core::compare_strings_006c6530,
      &SceneEffectTree::insert_track_scene_sound_005ae800,
      nr2003::menus::create_sound_sample_resource_004ed320>(
      core::scene_effect_tree(), core::track_scene_sound_methods_006f71b4,
      filename);
}

void __cdecl register_track_scene_sounds_005ae0a0(void *scene) {
  nr2003::core::background_detail::enumerate_track_scene_sounds(
      scene, register_track_scene_sound_005ae0f0);
}

} // namespace nr::physics
#pragma optimize("", on)
#pragma runtime_checks("", restore)
