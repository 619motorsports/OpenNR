#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "../platform/msvc_alias.h"

#include "../platform/ptr32.h"
#include "crt_startup.h"
#include "game_current_view_rate.h"
#include "runtime/rts.h"
#include "runtime/rts_startup.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "network/context_protected.h"
#include "session_model_geometry.h"
#else
#include "car_resources.h"
#include "game_background.h"
#include "game_main.h"
#include "game_server_command_registry.h"
#include "game_server_track_providers.h"
#include "game_session_lifecycle.h"
#include "graphics/main_image.h"
#include "graphics/ogl_configuration_filter.h"
#include "graphics/ogl_perspective_view.h"
#include "graphics/particle_system_runtime.h"
#include "graphics/renderer_texture_callers.h"
#include "menus/application_profile.h"
#include "menus/layout_column_byte_text.h"
#include "menus/layout_column_row_insert.h"
#include "menus/layout_column_row_selection.h"
#include "menus/layout_column_selection.h"
#include "menus/layout_file_list_lifecycle.h"
#include "menus/layout_file_list_selection.h"
#include "menus/layout_multiline.h"
#include "menus/layout_radio_group.h"
#include "menus/layout_row_append.h"
#include "menus/layout_selection_group.h"
#include "menus/profile_layout.h"
#include "menus/resource_manager.h"
#include "menus/session_renderer_queries.h"
#include "menus/window_dialogs.h"
#include "menus/window_dialog_virtual.h"
#include "network/recording_playback.h"
#include "network/socket_startup.h"
#include "physics/coefficient_table.h"
#include "physics/pit_lane_query.h"
#include "physics/track_model_resources.h"
#include "game_server_track_initialize.h"
#include "player_directory.h"
#include "profile_series.h"
#include <cmath>
#include "series_flag.h"
#include "series_profiles.h"
#include "series_selection.h"
#include "task_update_drain.h"
#endif

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#define HIGH_NS nr2003::server
#define HIGH_IMAGE(main_v, srv_v) srv_v
#else
#define HIGH_NS nr2003::core
#define HIGH_IMAGE(main_v, srv_v) main_v
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr::physics {
float __cdecl track_length_00516e1a();
bool __cdecl compare_track_path_range_0052f2c0(float, float, float);
} // namespace nr::physics
namespace nr2003::network {
void *__cdecl recorded_model_at_005aa360(std::uint32_t);
std::uint32_t __cdecl selected_session_mode_index_0055a6a0();
std::uint8_t *__cdecl selected_session_mode_record_0055a700();
} // namespace nr2003::network
namespace nr2003::menus {
void __fastcall set_layout_text_control_predicate_00600600(void *, void *,
                                                           std::uint32_t);
} // namespace nr2003::menus
#endif

namespace nr2003::core {
#if !defined(NR2003_SERVER_FOREGROUND)
extern std::uint8_t main_zero_state_00761000[0x84f000];
extern volatile std::uint32_t last_race_type_0073bab8;
std::uint8_t *__cdecl select_pit_path_00526400(std::uint8_t *);
void __cdecl cap_stall_approach_speed_00528260(std::uint8_t *, float *,
                                               std::uint8_t);
using CarSortKey = const char *(__fastcall *)(const ProfileCar *);
std::int32_t __cdecl enter_series_cars_directory_0056c1e0();
std::int32_t __cdecl load_series_cars_0056c230(std::int32_t mode,
                                               const char *name,
                                               std::uint32_t mask);
std::int32_t __cdecl series_car_count_0056c940(std::int32_t category);
ProfileCar *__cdecl series_car_0056c9f0(std::int32_t index);
std::int32_t __cdecl sort_series_cars_0056ca90(CarSortKey key,
                                               std::int32_t direction);
void *__fastcall bind_profile_paint_004fee00(ProfileCar *car, void *);
std::int32_t __cdecl selected_server_model_0055ab00();
std::int32_t __cdecl game_background_request_0055a5c0();
std::uint8_t *__cdecl server_model_interface_00562f70(std::uint32_t);
void *__cdecl write_track_quaternion_matrix_005f6e40(void *, const void *);
std::uint32_t __cdecl extract_track_frame_angles_005f74c0(void *, void *,
                                                         void *, const void *);
void update_track_scene_switches_00588c00();
void __cdecl begin_render_pose_frame_0055bfd0();
void __cdecl begin_replay_render_pose_frame_0055bfd0();
void __cdecl end_render_pose_frame_0055bfd0();
std::int32_t attach_active_cars_to_scene_00588450(
    void *live_scene, std::int32_t cockpit_slot, void **out_attached,
    std::int32_t max_attached, void **out_cockpit_drv = nullptr,
    std::uint8_t **out_cockpit_view = nullptr);
void detach_active_cars_from_scene_005891d7(void *live_scene,
                                            void *const *attached,
                                            std::int32_t count);
std::int32_t attach_active_pit_crews_to_scene_00588dc0(
    void *live_scene, void **out_attached, std::int32_t max_attached);
void detach_active_pit_crews_from_scene_0058914b(void *live_scene,
                                                 void *const *attached,
                                                 std::int32_t count);
struct StockCameraPose {
  float x;
  float y;
  float z;
  float qx;
  float qy;
  float qz;
  float qw;
  float yaw;
  float pitch;
  float roll;
  float fov_rad;
  float near_plane;
  float shift_x;
  float shift_y;
  bool is_cockpit;
  bool used_pit_fallback;
  std::int32_t resolved_car_idx;
};
bool evaluate_stock_camera_pose(std::int32_t stock_kind,
                                std::int32_t focus_car_idx,
                                bool replay_active,
                                StockCameraPose *out_pose,
                                float *chopper_pos_xyz = nullptr,
                                float *chopper_vel_xyz = nullptr,
                                bool *chopper_valid = nullptr,
                                float dt_sec = 0.016f);
#else
std::uint32_t *__fastcall allocate_background_double_cell_0040c090(
    network::ProtectedPool *);
void *__stdcall read_protected_words_0040e980(void *, const void *,
                                             const void *, std::uint32_t);
#endif
} // namespace nr2003::core

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::menus {
extern void *renderer_00f5e874;
} // namespace nr2003::menus
#endif

namespace HIGH_NS {

#if defined(NR2003_SERVER_FOREGROUND)
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
std::uint64_t __cdecl rdtsc_005cf80c();
void **__fastcall clear_replay_voice_holder_004ecbd0(void **);
void __fastcall release_replay_voice_holder_004ecc70(void **);
void __stdcall destroy_object_array_00401f80(void *, std::uint32_t,
                                             std::uint32_t, void *);
std::uint32_t __fastcall initialize_protected_pool_004f6590(
    network::ProtectedPool *, void *, void *, std::int32_t, std::int32_t);
std::uint32_t *__fastcall allocate_protected_cell_004f6410(
    network::ProtectedPool *);
std::uint32_t __fastcall free_protected_cell_004f64b0(network::ProtectedPool *,
                                                      void *, std::uint32_t *);
void *__fastcall xor_bytes_00425e80(void *, void *, void *, const void *,
                                    const void *, std::uint32_t);
void __fastcall refill_key_004f63d0(void *, void *, void *, std::uint32_t);
void __cdecl initialize_protected_lock_005f5380(void *, ...);
void __cdecl destroy_protected_lock_005f5390(void *);
#endif

namespace {

using Word = std::uint32_t;

#pragma pack(push, 1)
template <class T> struct Packed {
  T value;
};
#pragma pack(pop)

constexpr Word zero_base = HIGH_IMAGE(0x00761000u, 0x00760000u);

inline std::uint8_t *cell(Word va) {
  return HIGH_IMAGE(nr2003::core::main_zero_state_00761000,
                    nr2003::server::server_zero_state_00760000) +
         (va - zero_base);
}

template <class T = Word>
inline volatile T &field(void *base, std::uintptr_t offset = 0) {
  return reinterpret_cast<volatile Packed<T> *>(
             reinterpret_cast<std::uintptr_t>(base) + offset)
      ->value;
}

inline void register_atexit(void(__cdecl *fn)()) {
#if defined(NR2003_SERVER_FOREGROUND)
  register_exit_006c4a50(fn);
#else
  register_exit_006c4f40(fn);
#endif
}

inline void free_block(void *ptr) {
  if (ptr)
    ::_memFree(ptr);
}

struct LoadingInfoAccess : ::PersistentLoadingInfo {
  using ::PersistentLoadingInfo::getHead;
};

// Exact __fastcall (= __thiscall) vtable stubs preserving x86 ret N cleanup.
std::uint32_t __fastcall vtbl_ret0(void *, void *) { return 0; }
std::uint32_t __fastcall vtbl_ret0_one(void *, void *) { return 1; }
std::uint32_t __fastcall vtbl_ret4(void *, void *, std::uint32_t) { return 0; }
std::uint32_t __fastcall vtbl_ret8(void *, void *, std::uint32_t,
                                   std::uint32_t) {
  return 0;
}
std::uint32_t __fastcall vtbl_ret12(void *, void *, std::uint32_t,
                                    std::uint32_t, std::uint32_t) {
  return 0;
}
std::uint32_t __fastcall vtbl_ret16(void *, void *, std::uint32_t,
                                    std::uint32_t, std::uint32_t,
                                    std::uint32_t) {
  return 0;
}
std::uint32_t __fastcall vtbl_ret20(void *, void *, std::uint32_t,
                                    std::uint32_t, std::uint32_t,
                                    std::uint32_t, std::uint32_t) {
  return 0;
}
std::uint32_t __fastcall vtbl_ret24(void *, void *, std::uint32_t,
                                    std::uint32_t, std::uint32_t,
                                    std::uint32_t, std::uint32_t,
                                    std::uint32_t) {
  return 0;
}

void *__fastcall deleting_dtor_ret4(void *self, void *, std::uint32_t flags) {
  if ((flags & 1u) && self)
    free_block(self);
  return self;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server UIView/ApplicationProfile 42-slot vtable (exact ret N per slot).
const void *const server_application_profile_vtable[42] = {
    reinterpret_cast<const void *>(&vtbl_ret0),     // 0  (+0x00)
    reinterpret_cast<const void *>(&vtbl_ret16),    // 1  (+0x04)
    reinterpret_cast<const void *>(&vtbl_ret4),     // 2  (+0x08)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 3  (+0x0c)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 4  (+0x10)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 5  (+0x14)
    reinterpret_cast<const void *>(&vtbl_ret4),     // 6  (+0x18)
    reinterpret_cast<const void *>(&deleting_dtor_ret4), // 7 (+0x1c)
    reinterpret_cast<const void *>(&vtbl_ret0_one), // 8  (+0x20) onOpen
    reinterpret_cast<const void *>(&vtbl_ret0),     // 9  (+0x24) onClose
    reinterpret_cast<const void *>(&vtbl_ret0),     // 10 (+0x28) onUpdate
    reinterpret_cast<const void *>(&vtbl_ret0),     // 11 (+0x2c)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 12 (+0x30)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 13 (+0x34)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 14 (+0x38)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 15 (+0x3c)
    reinterpret_cast<const void *>(&vtbl_ret4),     // 16 (+0x40)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 17 (+0x44)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 18 (+0x48)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 19 (+0x4c)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 20 (+0x50)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 21 (+0x54)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 22 (+0x58)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 23 (+0x5c)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 24 (+0x60)
    reinterpret_cast<const void *>(&vtbl_ret20),    // 25 (+0x64)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 26 (+0x68)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 27 (+0x6c)
    reinterpret_cast<const void *>(&vtbl_ret0_one), // 28 (+0x70) canActivate
    reinterpret_cast<const void *>(&vtbl_ret0),     // 29 (+0x74)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 30 (+0x78)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 31 (+0x7c)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 32 (+0x80)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 33 (+0x84)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 34 (+0x88)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 35 (+0x8c)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 36 (+0x90)
    reinterpret_cast<const void *>(&vtbl_ret4),     // 37 (+0x94)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 38 (+0x98)
    reinterpret_cast<const void *>(&vtbl_ret4),     // 39 (+0x9c)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 40 (+0xa0)
    reinterpret_cast<const void *>(&vtbl_ret0),     // 41 (+0xa4)
};
#else
struct ProfileControlEntry {
  const char *name;
  Word mask;
  Word kind;
  void *extra;
  const void *callback;
  Word id;
};
NR_ASSERT_LAYOUT_32((sizeof(ProfileControlEntry) == 24), "");

struct ProfileCacheDescriptor {
  const char *win_file;
  void *loaded_header;
  const ProfileControlEntry *controls;
  const char *lyt_file;
  void *extra;
  std::uint32_t(__cdecl *on_activate)();
  void(__cdecl *on_deactivate)();
};
NR_ASSERT_LAYOUT_32((sizeof(ProfileCacheDescriptor) == 28), "");

void __fastcall ui_screen_pop_0(void *self, void *) {
  menus::pop_application_view_005fb000(self, nullptr);
}

void __fastcall ui_screen_pop_4(void *self, void *, Word) {
  menus::pop_application_view_005fb000(self, nullptr);
}

void __fastcall ui_screen_noop_0(void *, void *) {}
void __fastcall ui_screen_noop_4(void *, void *, Word) {}

// NR2003.exe 004C1AB0 / 004C1AC0: dispatch btnBack (+0x80) / btnAdvance (+0x88).
void __fastcall upper_screen_back_dispatch_004c1ab0(void *self, void *) {
  if (!self)
    return;
  auto *const vtbl = field<void *const *>(self, 0);
  if (vtbl && vtbl[32])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[32])(self,
                                                                   nullptr);
}

void __fastcall upper_screen_advance_dispatch_004c1ac0(void *self, void *) {
  if (!self)
    return;
  auto *const vtbl = field<void *const *>(self, 0);
  if (vtbl && vtbl[34])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[34])(self,
                                                                   nullptr);
}

// NR2003.exe 004C1960: handle ESC key (0x0b0d / 0x6c) -> back.
void __fastcall upper_screen_on_event_004c1960(void *self, void *,
                                               const Word *event) {
  if (event && event[0] == 0x0b0du && event[1] == 0x6cu)
    upper_screen_back_dispatch_004c1ab0(self, nullptr);
}

// Shared layout control lookup (matches NR2003.exe 005FBDD0..005FC350).
void *find_layout_control(void *self, const char *name) {
  if (!self || !name)
    return nullptr;
  void *const session = field<void *>(self, 0x20);
  if (!session)
    return nullptr;
  void *const root = field<void *>(session, 0x29);
  if (!root)
    return nullptr;
  void *const rec = menus::find_layout_record_0060e070(root, name);
  return rec ? field<void *>(rec, 0x46d) : nullptr;
}

void *find_layout_control_kind(void *self, const char *name, Word kind) {
  void *const ctrl = find_layout_control(self, name);
  if (!ctrl)
    return nullptr;
  return (menus::layout_control_kind_00609e80(ctrl, nullptr) == kind) ? ctrl
                                                                      : nullptr;
}

// Kind 9 = full stamp control (36-slot vtable; safe for slots 32/34 at +0x80/+0x88).
// Do NOT accept kind 0x19 (layout_bitmap_observer_table_006fa978, only 29 slots).
void *find_layout_control_stamp(void *self, const char *name) {
  return find_layout_control_kind(self, name, 9u);
}

// Bind standard btnBack -> btnRed and btnAdvance -> btnGreen (NR2003.exe 004C1290).
void bind_standard_back_button(void *self) {
  void *const session = field<void *>(self, 0x20);
  if (!session)
    return;
  void *btn_back = nullptr;
  if (menus::find_dialog_button_005fbdd0(session, nullptr, &btn_back,
                                         "btnBack") &&
      btn_back) {
    auto *const vtbl = field<void *const *>(btn_back, 0);
    if (vtbl && vtbl[0x50 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x50 / 4])(
          btn_back, nullptr);
    const menus::WindowDialogBinding binding = {
        "btnRed", 0x0aaa0000u, 2u, nullptr,
        reinterpret_cast<void *>(&upper_screen_back_dispatch_004c1ab0), 0u};
    menus::register_resource_event_0060e140(btn_back, &binding);
  }
  void *btn_advance = nullptr;
  if (menus::find_dialog_button_005fbdd0(session, nullptr, &btn_advance,
                                         "btnAdvance") &&
      btn_advance) {
    const menus::WindowDialogBinding binding = {
        "btnGreen", 0x0aaa0000u, 2u, nullptr,
        reinterpret_cast<void *>(&upper_screen_advance_dispatch_004c1ac0), 0u};
    menus::register_resource_event_0060e140(btn_advance, &binding);
  }
  // NR2003.exe 004C12DF..004C14B8: hide btnChat unless online (race_type == 3),
  // and always hide the fxRect transition overlay on screen open.
  if (void *const root = field<void *>(session, 0x29)) {
    if (core::last_race_type_0073bab8 != 3u) {
      if (void *const rec = menus::find_layout_record_0060e070(root, "btnChat")) {
        if (void *const ctrl = field<void *>(rec, 0x46d)) {
          auto *const cvt = field<void *const *>(ctrl, 0);
          if (cvt && cvt[0x4c / 4])
            reinterpret_cast<void(__fastcall *)(void *, void *)>(cvt[0x4c / 4])(
                ctrl, nullptr);
        }
      }
    }
    if (void *const rec = menus::find_layout_record_0060e070(root, "fxRect")) {
      if (void *const ctrl = field<void *>(rec, 0x46d)) {
        auto *const cvt = field<void *const *>(ctrl, 0);
        if (cvt && cvt[0x4c / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *)>(cvt[0x4c / 4])(
              ctrl, nullptr);
      }
    }
  }
}

void append_ascii_to_file_list(void *list_ctrl, const char *text) {
  if (!list_ctrl || !text)
    return;
  std::uint16_t wide[128] = {};
  std::size_t i = 0;
  for (; i + 1 < 128 && text[i] != '\0'; ++i)
    wide[i] = static_cast<std::uint8_t>(text[i]);
  wide[i] = 0;
  menus::append_file_list_text_00606460(list_ctrl, nullptr, wide);
}

void set_control_visible(void *ctrl, bool show) {
  if (!ctrl)
    return;
  auto *const vtbl = field<void *const *>(ctrl, 0);
  const std::size_t slot = show ? (0x50u / 4u) : (0x4cu / 4u);
  if (vtbl && vtbl[slot])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[slot])(ctrl,
                                                                     nullptr);
}

// NR2003.exe 004C97B4 (enable, vtbl+0x44) / 004C97FA (disable, vtbl+0x48).
void set_control_enabled(void *ctrl, bool enabled) {
  if (!ctrl)
    return;
  auto *const vtbl = field<void *const *>(ctrl, 0);
  const std::size_t slot = enabled ? (0x44u / 4u) : (0x48u / 4u);
  if (vtbl && vtbl[slot])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[slot])(ctrl,
                                                                     nullptr);
}

void set_label_ascii(void *label_ctrl, const char *text) {
  if (!label_ctrl || !text)
    return;
  void *const *holder = field<void *const *>(label_ctrl, 0x1ae);
  if (!holder || !holder[0])
    return;
  void *const text_obj = holder[0];
  auto *const vtbl = field<void *const *>(text_obj, 0);
  if (vtbl && vtbl[0x6c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
        vtbl[0x6c / 4])(text_obj, nullptr, text);
}

void set_label_wide(void *label_ctrl, const std::uint16_t *text) {
  if (!label_ctrl || !text)
    return;
  void *const *holder = field<void *const *>(label_ctrl, 0x1ae);
  if (!holder || !holder[0])
    return;
  void *const text_obj = holder[0];
  auto *const vtbl = field<void *const *>(text_obj, 0);
  if (vtbl && vtbl[0x68 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, const std::uint16_t *)>(
        vtbl[0x68 / 4])(text_obj, nullptr, text);
}

// NR2003.exe 005FCE80 + 005FD0A0: populate kind-6 multiline text controls
// (e.g., txtTrackName / txtPgTwoTrackName in weekend.win, looked up via 005FC020).
void set_multiline_message_ascii(void *ctrl, const char *text) {
  if (!ctrl)
    return;
  const Word kind = menus::layout_control_kind_00609e80(ctrl, nullptr);
  if (kind == 5u) {
    set_label_ascii(ctrl, text ? text : "");
    return;
  }
  menus::clear_dialog_message_005fce80(ctrl, nullptr);
  menus::set_dialog_message_005fd0a0(
      ctrl, nullptr,
      reinterpret_cast<const std::uint8_t *>(text ? text : ""));
}

void release_ref_obj(void *obj) {
  if (!obj)
    return;
  auto *const vtbl = field<void *const *>(obj, 0);
  if (vtbl && vtbl[1])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[1])(obj, nullptr);
}

void addref_obj(void *obj) {
  if (!obj)
    return;
  auto *const vtbl = field<void *const *>(obj, 0);
  if (vtbl && vtbl[0])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0])(obj, nullptr);
}

// ===========================================================================
// Player Info (player.win, 008CF128, stock vtable 006F1670)
// ===========================================================================

// NR2003.exe 00427A90 / 00722920: large manufacturer chassis logo STP path.
const char *chassis_logo_stp_00427a90(std::int32_t car_class,
                                      std::uint32_t car_make) {
  if (car_class == 0)
    return car_make == 0 ? "art\\logo_mfg_lg_ford.stp" : nullptr;
  static const char *const kLogos[4] = {
      "art\\logo_mfg_lg_chevrolet.stp",
      "art\\logo_mfg_lg_dodge.stp",
      "art\\logo_mfg_lg_ford.stp",
      "art\\logo_mfg_lg_pontiac.stp",
  };
  return (car_make < 4u) ? kLogos[car_make] : nullptr;
}

// NR2003.exe 005D3900: create renderer 3D scene via renderer_00f5e874 +0x11c.
bool create_renderer_scene_005d3900(void **out_scene) {
  void *const r = menus::renderer_00f5e874;
  if (!r || !out_scene)
    return false;
  auto *const vtbl = field<void *const *>(r, 0);
  if (!vtbl || !vtbl[0x11c / 4])
    return false;
  return reinterpret_cast<std::int32_t(__fastcall *)(void *, void *, void **,
                                                     std::int32_t)>(
             vtbl[0x11c / 4])(r, nullptr, out_scene, 0) != 0;
}

// NR2003.exe 005D4050: create renderer directional light via +0xa0.
bool create_renderer_light_005d4050(void **out_light) {
  void *const r = menus::renderer_00f5e874;
  if (!r || !out_light)
    return false;
  auto *const vtbl = field<void *const *>(r, 0);
  if (!vtbl || !vtbl[0xa0 / 4])
    return false;
  return reinterpret_cast<std::int32_t(__fastcall *)(void *, void *, void **)>(
             vtbl[0xa0 / 4])(r, nullptr, out_light) == 1;
}

// NR2003.exe 00427C60 (ret 0xc): 3D spinning car preview render callback.
void __fastcall player_car_viewer_render_00427c60(void *self, void *,
                                                  const std::int32_t *origin,
                                                  const std::int32_t *rect,
                                                  Word) {
  if (!self || !origin || !rect)
    return;
  constexpr float kDegToRad = 0.0174532998f;
  constexpr float kTwoPi = 6.28318548f;
  constexpr float kHalfPi = 1.57079637f;

  const std::int32_t vx = origin[0] + rect[0];
  const std::int32_t vy = origin[1] + rect[1];
  const std::int32_t vw = rect[2] - rect[0] + 1;
  const std::int32_t vh = rect[3] - rect[1] + 1;
  const std::int32_t now = network::interrupt_count_005f7cd0();

  if (void *const light = field<void *>(self, 0x66)) {
    auto *const lvt = field<void *const *>(light, 0);
    float diffuse[3] = {153.0f, 153.0f, 153.0f};
    float ambient[3] = {102.0f, 102.0f, 102.0f};
    if (lvt && lvt[0x08 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          lvt[0x08 / 4])(light, nullptr, 0.0f, 0.71f, -0.7f);
    if (lvt && lvt[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
          lvt[0x0c / 4])(light, nullptr, diffuse);
    if (lvt && lvt[0x10 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
          lvt[0x10 / 4])(light, nullptr, ambient);
  }

  const std::int32_t dt = now - field<std::int32_t>(self, 0x28);
  const bool spin = field<std::uint8_t>(self, 0x2c) != 0;

  if (void *const cam = field<void *>(self, 0x62)) {
    float cam_angle = field<float>(self, 0x04);
    if (spin) {
      cam_angle += static_cast<float>(dt) * kDegToRad * (-0.6f);
      while (cam_angle >= kTwoPi)
        cam_angle -= kTwoPi;
      while (cam_angle < 0.0f)
        cam_angle += kTwoPi;
      field<float>(self, 0x04) = cam_angle;
    }
    const float dist = field<float>(self, 0x1c);
    const float height = field<float>(self, 0x0c);
    const float look_h = field<float>(self, 0x20);
    auto *const cvt = field<void *const *>(cam, 0);
    if (cvt && cvt[0x08 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          cvt[0x08 / 4])(cam, nullptr, dist * std::sin(cam_angle),
                         dist * std::cos(cam_angle), height);
    float yaw = -cam_angle - kHalfPi;
    while (yaw >= kTwoPi)
      yaw -= kTwoPi;
    while (yaw < 0.0f)
      yaw += kTwoPi;
    const float pitch = std::atan2(height - look_h, dist);
    if (cvt && cvt[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          cvt[0x0c / 4])(cam, nullptr, yaw, pitch, 0.0f);
    if (cvt && cvt[0x18 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                          std::int32_t, std::int32_t,
                                          std::int32_t)>(cvt[0x18 / 4])(
          cam, nullptr, vx, vy, vw, vh);
    if (cvt && cvt[0x1c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
          cvt[0x1c / 4])(cam, nullptr, 78.0f * kDegToRad);
    if (cvt && cvt[0x24 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
          cvt[0x24 / 4])(cam, nullptr, 1.0f, 100.0f);
  }

  if (void *const model = field<void *>(self, 0x56)) {
    auto *const mvt = field<void *const *>(model, 0);
    void *const paint_tex = field<void *>(self, 0x5a);
    void *const env_tex = field<void *>(self, 0x5e);
    const bool flat = field<std::uint8_t>(self, 0x2d) != 0;

    if (mvt && mvt[0x28 / 4]) {
      void *mat = nullptr;
      if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                      const char *, void **)>(
              mvt[0x28 / 4])(model, nullptr, "paintjob", &mat) &&
          mat) {
        auto *const matvt = field<void *const *>(mat, 0);
        if (paint_tex && matvt && matvt[0])
          reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
              matvt[0])(mat, nullptr, paint_tex);
        if (env_tex && !flat && matvt && matvt[0x08 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, void *,
                                              std::int32_t)>(matvt[0x08 / 4])(
              mat, nullptr, env_tex, 0);
      }
      if (!flat && env_tex) {
        void *win_mat = nullptr;
        if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                        const char *, void **)>(
                mvt[0x28 / 4])(model, nullptr, "windows", &win_mat) &&
            win_mat) {
          auto *const matvt = field<void *const *>(win_mat, 0);
          if (matvt && matvt[0x08 / 4])
            reinterpret_cast<void(__fastcall *)(void *, void *, void *,
                                                std::int32_t)>(matvt[0x08 / 4])(
                win_mat, nullptr, env_tex, 0);
        }
      }
    }

    if (mvt && mvt[0x1c / 4]) {
      void *root_node = nullptr;
      if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                      const char *, void **)>(
              mvt[0x1c / 4])(model, nullptr, nullptr, &root_node) &&
          root_node) {
        float car_angle = field<float>(self, 0x08);
        if (spin) {
          car_angle += static_cast<float>(dt) * kDegToRad;
          while (car_angle >= kTwoPi)
            car_angle -= kTwoPi;
          while (car_angle < 0.0f)
            car_angle += kTwoPi;
          field<float>(self, 0x08) = car_angle;
        }
        auto *const nvt = field<void *const *>(root_node, 0);
        if (nvt && nvt[0x08 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                              float)>(nvt[0x08 / 4])(
              root_node, nullptr, -car_angle, 0.0f, 0.0f);
        const float s = std::sin(-car_angle);
        const float c = std::cos(-car_angle);
        const float off = field<float>(self, 0x24);
        const float tx = field<float>(self, 0x10);
        const float ty = field<float>(self, 0x14);
        const float tz = field<float>(self, 0x18);
        const float px = c * off - (c * tx - s * ty);
        const float py = s * off - (s * tx + c * ty);
        if (nvt && nvt[0])
          reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                              float)>(nvt[0])(root_node,
                                                              nullptr, px, py,
                                                              tz);
      }
      static const char *const kWheels[4] = {"lfwheel", "rfwheel", "lrwheel",
                                             "rrwheel"};
      for (const char *wname : kWheels) {
        void *wnode = nullptr;
        if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                        const char *, void **)>(
                mvt[0x1c / 4])(model, nullptr, wname, &wnode) == 1 &&
            wnode) {
          auto *const wvt = field<void *const *>(wnode, 0);
          float w0 = 0.0f, w1 = 0.0f, w2 = 0.0f;
          if (wvt && wvt[0x10 / 4])
            reinterpret_cast<void(__fastcall *)(void *, void *, float *,
                                                float *, float *)>(
                wvt[0x10 / 4])(wnode, nullptr, &w0, &w1, &w2);
          if (wvt && wvt[0x08 / 4])
            reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                                float)>(wvt[0x08 / 4])(
                wnode, nullptr, 1.570795f, w1, w2);
        }
      }
    }
  }

  void *const scene = field<void *>(self, 0x52);
  void *const cam = field<void *>(self, 0x62);
  if (scene && cam) {
    auto *const svt = field<void *const *>(scene, 0);
    if (svt && svt[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          svt[0x0c / 4])(scene, nullptr, cam);
  }
  field<std::int32_t>(self, 0x28) = now;
}

// NR2003.exe 004281B0 (ret 4): dispose 3D car preview viewer.
void *__fastcall player_car_viewer_delete_004281b0(void *self, void *,
                                                   Word flags) {
  if (!self)
    return nullptr;
  void *const scene = field<void *>(self, 0x52);
  void *const model = field<void *>(self, 0x56);
  if (model && scene) {
    auto *const svt = field<void *const *>(scene, 0);
    if (svt && svt[0x44 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          svt[0x44 / 4])(scene, nullptr, model);
  }
  release_ref_obj(model);
  field<void *>(self, 0x56) = nullptr;
  void *const light = field<void *>(self, 0x66);
  if (light && scene) {
    auto *const svt = field<void *const *>(scene, 0);
    if (svt && svt[0x3c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          svt[0x3c / 4])(scene, nullptr, light);
  }
  release_ref_obj(light);
  field<void *>(self, 0x66) = nullptr;
  release_ref_obj(field<void *>(self, 0x5a));
  field<void *>(self, 0x5a) = nullptr;
  release_ref_obj(field<void *>(self, 0x5e));
  field<void *>(self, 0x5e) = nullptr;
  release_ref_obj(field<void *>(self, 0x62));
  field<void *>(self, 0x62) = nullptr;
  release_ref_obj(scene);
  field<void *>(self, 0x52) = nullptr;
  if ((flags & 1u) != 0)
    free_block(self);
  return self;
}

const void *const player_car_viewer_vtable_006ee48c[2] = {
    reinterpret_cast<const void *>(&player_car_viewer_render_00427c60),
    reinterpret_cast<const void *>(&player_car_viewer_delete_004281b0),
};

// Local NR2003.exe 00445F60: default car sort key (returns filename).
const char *__fastcall local_car_sort_key_00445f60(const ProfileCar *car) {
  return car ? car->filename : "";
}

// Local NR2003.exe 0056CA20: find loaded series car by filename.
ProfileCar *find_series_car_by_name_0056ca20(const char *name) {
  if (!name || name[0] == '\0')
    return nullptr;
  const std::int32_t total = series_car_count_0056c940(3);
  for (std::int32_t i = 0; i < total; ++i) {
    ProfileCar *const car = series_car_0056c9f0(i);
    if (car && ::_stricmp(car->filename, name) == 0)
      return car;
  }
  return nullptr;
}

// Local NR2003.exe 004455E0: save selected car filename into profile bank 00896D98.
void store_profile_car_004455e0(std::int32_t slot, const char *name,
                                std::int32_t index) {
  if (!name)
    return;
  const std::int32_t series_idx =
      (index < 0) ? selected_series_0056c040() : index;
  if (slot < 0 || slot > 1 || series_idx < 0 || series_idx >= 16)
    return;
  const std::uint32_t row_off =
      (static_cast<std::uint32_t>(slot) * 16u +
       static_cast<std::uint32_t>(series_idx)) *
      0x20u;
  auto *const dst = reinterpret_cast<char *>(cell(0x00896d98u + row_off));
  std::strncpy(dst, name, 0x1fu);
  dst[0x1fu] = '\0';
}

constexpr std::size_t kMaxPlayers = 128;
constexpr std::size_t kMaxCars = 512;

struct PlayerEntry {
  char dir_name[64];
  char first_name[20];
  char last_name[24];
  char display_name[48];
};

struct PlayerScreenState {
  PlayerEntry players[kMaxPlayers];
  std::int32_t player_count;
  std::int32_t player_idx;
  char car_filenames[kMaxCars][0x20];
  std::int32_t car_count;
  std::int32_t car_idx;
  std::int32_t vehicle_slot; // 0 = single race, 1 = multiplayer
  void *lst_player;
  void *lst_series;
  void *grp_series;
  void *lst_cars;
  void *rad_vehicle;
  void *inp_fname;
  void *inp_lname;
  void *stp_chassis;
  void *gfx_portal;
  void *car_viewer;
  void *cached_model;
  char cached_model_name[0x108];
};

PlayerScreenState g_player_screen_state = {};

// NR2003.exe 00614480 / 006144A0: bind viewer object to gfxPortal.
void bind_gfx_portal_viewer(void *portal, void *viewer, Word enabled) {
  if (!portal)
    return;
  void *const inner = field<void *>(portal, 0x12);
  if (!inner)
    return;
  field<void *>(inner, 0x47) = viewer;
  field<Word>(inner, 0x4b) = enabled;
  auto *const pvt = field<void *const *>(portal, 0);
  if (pvt && pvt[0x78 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(pvt[0x78 / 4])(
        portal, nullptr);
}

// NR2003.exe 004AFE20: load selected .car paintjob, 3D model, and chassis STP.
void player_apply_selected_car_004afe20() {
  auto &st = g_player_screen_state;
  if (st.car_idx < 0 || st.car_idx >= st.car_count) {
    set_control_visible(st.stp_chassis, false);
    return;
  }
  const char *const car_file = st.car_filenames[st.car_idx];
  ProfileCar *const car = find_series_car_by_name_0056ca20(car_file);
  if (!car) {
    set_control_visible(st.stp_chassis, false);
    return;
  }

  store_profile_car_004455e0(st.vehicle_slot, car->filename, -1);
  if (st.lst_cars)
    menus::set_file_list_selection_00606850(
        st.lst_cars, nullptr, static_cast<std::uint32_t>(st.car_idx));

  if (enter_series_cars_directory_0056c1e0() &&
      car->load_004fe280(car->filename, 0x12u, 0, 1)) {
    if (!mode_0056e2b0() && st.car_viewer) {
      ClassModelRequest req{};
      req.context = 0;
      req.slot = static_cast<std::int32_t>(car->value_d1);
      req.car_class = car->class_d5;
      char model_file[0x105] = {};
      if (car->class_d5 >= 0 && car->class_d5 < 5 && car->value_d1 < 4u &&
          build_class_model_ui_filename_00428710(&req, model_file,
                                                 sizeof(model_file)) == 1) {
        if (!st.cached_model ||
            ::_stricmp(st.cached_model_name, model_file) != 0) {
          release_ref_obj(st.cached_model);
          st.cached_model = nullptr;
          st.cached_model_name[0] = '\0';
          void *volatile loaded = nullptr;
          if (load_selected_series_model_004287a0(&loaded, model_file) == 1 &&
              loaded) {
            st.cached_model = const_cast<void *>(loaded);
            std::strncpy(st.cached_model_name, model_file,
                         sizeof(st.cached_model_name) - 1);
            st.cached_model_name[sizeof(st.cached_model_name) - 1] = '\0';
          }
        }
      } else {
        release_ref_obj(st.cached_model);
        st.cached_model = nullptr;
        st.cached_model_name[0] = '\0';
      }

      void *const viewer = st.car_viewer;
      void *const scene = field<void *>(viewer, 0x52);
      void *const prev_model = field<void *>(viewer, 0x56);
      if (prev_model && scene) {
        auto *const svt = field<void *const *>(scene, 0);
        if (svt && svt[0x44 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
              svt[0x44 / 4])(scene, nullptr, prev_model);
      }

      if (st.cached_model) {
        auto *const mvt = field<void *const *>(st.cached_model, 0);
        if (mvt && mvt[0x24 / 4]) {
          void *make_param = nullptr;
          if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                          const char *,
                                                          void **)>(
                  mvt[0x24 / 4])(st.cached_model, nullptr, "carMakeIdx",
                                 &make_param) == 1 &&
              make_param) {
            auto *const pvt = field<void *const *>(make_param, 0);
            if (pvt && pvt[0])
              reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
                  pvt[0])(make_param, nullptr,
                          static_cast<float>(car->value_d1));
          }
        }
        addref_obj(st.cached_model);
        if (scene) {
          auto *const svt = field<void *const *>(scene, 0);
          if (svt && svt[0x34 / 4])
            reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
                svt[0x34 / 4])(scene, nullptr, st.cached_model);
        }
      }
      release_ref_obj(prev_model);
      field<void *>(viewer, 0x56) = st.cached_model;

      // Environment reflection map (layout\penviron.mip).
      if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) &&
          file_change_directory_005cfd14("layout")) {
        void *env_tex = nullptr;
        if (menus::bind_texture_path_005d3d80("penviron.mip", &env_tex) &&
            env_tex) {
          addref_obj(env_tex);
          release_ref_obj(field<void *>(viewer, 0x5e));
          field<void *>(viewer, 0x5e) = env_tex;
          release_ref_obj(env_tex);
        }
      }

      // Car paintjob texture.
      if (void *const paint = bind_profile_paint_004fee00(car, nullptr)) {
        addref_obj(paint);
        release_ref_obj(field<void *>(viewer, 0x5a));
        field<void *>(viewer, 0x5a) = paint;
        release_ref_obj(paint);
      }
    }
    car->clear_004fe420(0x10u);
  }

  // Manufacturer chassis logo (stpChassis).
  if (st.stp_chassis) {
    bool loaded_logo = false;
    if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) &&
        file_change_directory_005cfd14(series_root_0056c020()) &&
        file_change_directory_005cfd14(series_directory_0056c0c0(-1))) {
      if (const char *stp_path =
              chassis_logo_stp_00427a90(car->class_d5, car->value_d1)) {
        void *stp_res = nullptr;
        if (menus::load_named_stp_005d3a80(stp_path, &stp_res) && stp_res) {
          void *bmp = nullptr;
          if (menus::bind_bitmap_005d3930(stp_res, &bmp) && bmp) {
            auto *const svt = field<void *const *>(st.stp_chassis, 0);
            if (svt && svt[0x88 / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
                  svt[0x88 / 4])(st.stp_chassis, nullptr, bmp);
            set_control_visible(st.stp_chassis, true);
            release_ref_obj(bmp);
            loaded_logo = true;
          }
          // Note: bind_bitmap_005d3930 already releases stp_res on both paths.
        }
      }
    }
    if (!loaded_logo)
      set_control_visible(st.stp_chassis, false);
  }
}

// NR2003.exe 004B0280 / 004B0320: populate lstCarFileSelection & select car.
void player_populate_cars_004b0280() {
  auto &st = g_player_screen_state;
  st.car_count = 0;
  st.car_idx = -1;
  if (st.lst_cars)
    menus::clear_file_list_control_006063b0(st.lst_cars, nullptr);

  const std::int32_t total = series_car_count_0056c940(3);
  for (std::int32_t i = 0;
       i < total && st.car_count < static_cast<std::int32_t>(kMaxCars); ++i) {
    ProfileCar *const car = series_car_0056c9f0(i);
    if (!car)
      continue;
    if (st.vehicle_slot == 1 && !car->available)
      continue;
    std::strncpy(st.car_filenames[st.car_count], car->filename, 0x1fu);
    st.car_filenames[st.car_count][0x1fu] = '\0';
    ++st.car_count;

    char label[0x24] = {};
    std::strncpy(label, car->filename, 0x20);
    label[0x20] = '\0';
    for (int strip = 0; strip < 2; ++strip) {
      if (char *dot = std::strrchr(label, '.'))
        *dot = '\0';
    }
    append_ascii_to_file_list(st.lst_cars, label);
  }

  if (st.car_count == 0) {
    set_control_visible(st.stp_chassis, false);
    return;
  }

  const std::int32_t cur_series = selected_series_0056c040();
  const char *saved = profile_car_filename_00445590(st.vehicle_slot, cur_series);
  std::int32_t match = -1;
  if (saved && saved[0] != '\0') {
    for (std::int32_t i = 0; i < st.car_count; ++i) {
      if (::_stricmp(st.car_filenames[i], saved) == 0) {
        match = i;
        break;
      }
    }
  }
  st.car_idx = (match >= 0) ? match : 0;
  player_apply_selected_car_004afe20();
}

// NR2003.exe 004AFB60 / 004AFC70: refresh name inputs, series, car list & 3D.
void player_refresh_ui_004afb60(std::int32_t requested_series = -1) {
  auto &st = g_player_screen_state;
  if (st.inp_fname) {
    auto *const ivt = field<void *const *>(st.inp_fname, 0);
    if (ivt && ivt[0x80 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
          ivt[0x80 / 4])(st.inp_fname, nullptr, player_first_name_00897f3c);
  }
  if (st.inp_lname) {
    auto *const ivt = field<void *const *>(st.inp_lname, 0);
    if (ivt && ivt[0x80 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
          ivt[0x80 / 4])(st.inp_lname, nullptr, player_last_name_00897f4c);
  }
  if (st.rad_vehicle)
    menus::select_radio_group_index_0060a670(st.rad_vehicle, nullptr,
                                             st.vehicle_slot);

  clear_cars_0056c870();
  std::int32_t s_idx = requested_series;
  const std::int32_t s_count = series_count_0056c030();
  if (s_idx < 0 || s_idx >= s_count) {
    std::int32_t found_idx = 0;
    if (find_series_directory_0056c190(profile_series_directory_00445140(),
                                       &found_idx))
      s_idx = found_idx;
    else
      s_idx = 0;
  }
  if (s_count > 0) {
    select_series_0056c050(s_idx);
    if (const char *s_dir = series_directory_0056c0c0(s_idx))
      menus::change_profile_series_00445150(s_dir);
    if (st.lst_series && s_count > 1)
      menus::set_file_list_selection_00606850(
          st.lst_series, nullptr, static_cast<std::uint32_t>(s_idx));
  }
  if (load_series_cars_0056c230(2, nullptr, 3u) &&
      series_car_count_0056c940(3) > 1)
    sort_series_cars_0056ca90(&local_car_sort_key_00445f60, 1);

  player_populate_cars_004b0280();

  if (menus::renderer_00f5e874) {
    if (const std::uint32_t *cur_settings =
            menus::get_renderer_draw_settings_005d44c0()) {
      std::uint32_t settings[7] = {};
      std::memcpy(settings, cur_settings, sizeof(settings));
      settings[5] = 0;
      menus::apply_renderer_draw_settings_005d44a0(settings);
    }
  }
}

void player_select_index_004af010(std::int32_t idx, bool reload_ini = true) {
  auto &st = g_player_screen_state;
  if (idx < 0 || idx >= st.player_count)
    return;
  st.player_idx = idx;
  const auto &entry = st.players[idx];
  if (reload_ini &&
      file_change_directory_005cfd14(file_home_directory_005cfd1a()) &&
      file_change_directory_005cfd14("players") &&
      file_change_directory_005cfd14(entry.dir_name)) {
    load_profile_005cfd26(20, "player.ini");
    file_change_directory_005cfd14(file_home_directory_005cfd1a());
  }
  // Keep app.ini [Player] lastPlayer (0x0073B6B0) in sync with active player.
  if (entry.dir_name[0] != '\0') {
    char *const last_player = reinterpret_cast<char *>(cell(0x0073b6b0u));
    std::strncpy(last_player, entry.dir_name, 0x404u);
    last_player[0x404u] = '\0';
  }
  if (player_first_name_00897f3c[0] == '\0' &&
      player_last_name_00897f4c[0] == '\0') {
    std::strncpy(player_first_name_00897f3c, entry.first_name, 15);
    player_first_name_00897f3c[15] = '\0';
    std::strncpy(player_last_name_00897f4c, entry.last_name, 19);
    player_last_name_00897f4c[19] = '\0';
  }
  if (st.lst_player)
    menus::set_file_list_selection_00606850(
        st.lst_player, nullptr, static_cast<std::uint32_t>(idx));
  player_refresh_ui_004afb60(-1);
}

void player_save_name_inputs() {
  auto &st = g_player_screen_state;
  if (st.inp_fname) {
    auto *const ivt = field<void *const *>(st.inp_fname, 0);
    if (ivt && ivt[0x78 / 4]) {
      if (const char *txt = reinterpret_cast<const char *(__fastcall *)(
              void *, void *)>(ivt[0x78 / 4])(st.inp_fname, nullptr)) {
        if (txt[0] != '\0') {
          std::strncpy(player_first_name_00897f3c, txt, 15);
          player_first_name_00897f3c[15] = '\0';
          trim_player_name_00425ee0(player_first_name_00897f3c, 16);
        }
      }
    }
  }
  if (st.inp_lname) {
    auto *const ivt = field<void *const *>(st.inp_lname, 0);
    if (ivt && ivt[0x78 / 4]) {
      if (const char *txt = reinterpret_cast<const char *(__fastcall *)(
              void *, void *)>(ivt[0x78 / 4])(st.inp_lname, nullptr)) {
        if (txt[0] != '\0') {
          std::strncpy(player_last_name_00897f4c, txt, 19);
          player_last_name_00897f4c[19] = '\0';
          trim_player_name_00425ee0(player_last_name_00897f4c, 20);
        }
      }
    }
  }
  save_session_player_00444fc0();
}

// NR2003.exe 004AE1C0: Player Info onOpen.
Word __fastcall player_on_open_004ae1c0(void *self, void *) {
  bind_standard_back_button(self);

  auto &st = g_player_screen_state;
  st.player_count = 0;
  st.car_count = 0;
  st.player_idx = -1;
  st.car_idx = -1;
  st.vehicle_slot = 0;

  st.lst_player = find_layout_control_kind(self, "lstPlayer", 0x10u);
  st.grp_series = find_layout_control_kind(self, "grpActiveSeries", 0x16u);
  st.lst_series = find_layout_control_kind(self, "lstSeriesSelection", 0x10u);
  st.lst_cars = find_layout_control_kind(self, "lstCarFileSelection", 0x10u);
  st.rad_vehicle = find_layout_control_kind(self, "radVehicleSelection", 0x12u);
  st.inp_fname = find_layout_control_kind(self, "inpPlayerFName", 4u);
  st.inp_lname = find_layout_control_kind(self, "inpPlayerLName", 4u);
  st.stp_chassis = find_layout_control_stamp(self, "stpChassis");
  st.gfx_portal = find_layout_control_kind(self, "gfxPortal", 0x0bu);

  field<void *>(self, 0x59) = st.lst_player;
  field<void *>(self, 0x6d) = st.lst_cars;
  field<void *>(self, 0x71) = st.rad_vehicle;
  field<void *>(self, 0x79) = st.stp_chassis;
  field<void *>(self, 0x7d) = st.gfx_portal;

  // Populate series dropdown (hide if <= 1 series, matching stock 004AE34F).
  if (st.lst_series) {
    const std::int32_t sc = series_count_0056c030();
    const bool multi_series = sc > 1;
    if (multi_series) {
      menus::clear_file_list_control_006063b0(st.lst_series, nullptr);
      for (std::int32_t i = 0; i < sc; ++i) {
        if (const char *sdir = series_directory_0056c0c0(i))
          append_ascii_to_file_list(st.lst_series, sdir);
      }
    }
    set_control_visible(st.grp_series, multi_series);
    set_control_visible(st.lst_series, multi_series);
  }

  // Allocate and initialize 3D spinning car preview viewer (004AE452..004AE525).
  if (!st.car_viewer && !mode_0056e2b0() && st.gfx_portal &&
      menus::renderer_00f5e874) {
    void *viewer = nullptr;
    if (menus::mem_allocate_005cfce4(&viewer, 0x6au) && viewer) {
      std::memset(viewer, 0, 0x6au);
      field<const void *>(viewer, 0x00) = player_car_viewer_vtable_006ee48c;
      field<float>(viewer, 0x0c) = 2.5f;
      field<float>(viewer, 0x18) = 0.4623f;
      field<float>(viewer, 0x1c) = 5.0f;
      field<float>(viewer, 0x24) = 0.4f;
      field<std::uint8_t>(viewer, 0x2c) = 1u;
      field<std::uint8_t>(viewer, 0x2e) = 1u;
      field<std::uint8_t>(viewer, 0x2f) = 1u;
      field<std::uint8_t>(viewer, 0x30) = 1u;
      field<std::uint8_t>(viewer, 0x31) = 1u;
      field<std::uint8_t>(viewer, 0x32) = 1u;
      field<std::uint8_t>(viewer, 0x33) = 1u;
      field<std::uint8_t>(viewer, 0x35) = 1u;
      field<std::uint8_t>(viewer, 0x36) = 1u;
      field<std::uint8_t>(viewer, 0x37) = 1u;
      field<std::uint8_t>(viewer, 0x3c) = 1u;
      field<std::uint8_t>(viewer, 0x3d) = 1u;
      field<Word>(viewer, 0x3e) = 1u;
      field<Word>(viewer, 0x46) = 1u;

      void *scene = nullptr;
      void *cam = nullptr;
      void *light = nullptr;
      if (create_renderer_scene_005d3900(&scene) && scene &&
          menus::create_renderer_perspective_view_005d4010(&cam) == 1 && cam &&
          create_renderer_light_005d4050(&light) && light) {
        field<void *>(viewer, 0x52) = scene;
        field<void *>(viewer, 0x62) = cam;
        field<void *>(viewer, 0x66) = light;
        auto *const svt = field<void *const *>(scene, 0);
        if (svt && svt[0x2c / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
              svt[0x2c / 4])(scene, nullptr, light);
        field<std::int32_t>(viewer, 0x28) = network::interrupt_count_005f7cd0();
        st.car_viewer = viewer;
        field<void *>(self, 0x81) = viewer;
        bind_gfx_portal_viewer(st.gfx_portal, viewer, 1u);
      } else {
        release_ref_obj(light);
        release_ref_obj(cam);
        release_ref_obj(scene);
        free_block(viewer);
      }
    }
  }

  // Enumerate players\* directories (NR2003.exe 004AEBC0).
  if (st.lst_player)
    menus::clear_file_list_control_006063b0(st.lst_player, nullptr);

  const char *home = file_home_directory_005cfd1a();
  if (home && file_change_directory_005cfd14(home) &&
      file_change_directory_005cfd14("players")) {
    char dir_buf[0x405] = {};
    if (file_find_first_directory_005cfd3e(dir_buf, "*") == 1) {
      do {
        if (st.player_count < static_cast<std::int32_t>(kMaxPlayers) &&
            std::strcmp(dir_buf, ".") != 0 && std::strcmp(dir_buf, "..") != 0) {
          char ini_path[MAX_PATH] = {};
          std::snprintf(ini_path, sizeof(ini_path), "%s\\players\\%s\\player.ini",
                        home, dir_buf);
          char fn[20] = {};
          char ln[24] = {};
          ::GetPrivateProfileStringA("Personal Information", "firstName", "", fn,
                                     16, ini_path);
          ::GetPrivateProfileStringA("Personal Information", "lastName", "", ln,
                                     20, ini_path);
          trim_player_name_00425ee0(fn, 16);
          trim_player_name_00425ee0(ln, 20);
          if (fn[0] != '\0' || ln[0] != '\0') {
            auto &entry = st.players[st.player_count++];
            std::strncpy(entry.dir_name, dir_buf, sizeof(entry.dir_name) - 1);
            entry.dir_name[sizeof(entry.dir_name) - 1] = '\0';
            std::strncpy(entry.first_name, fn, sizeof(entry.first_name) - 1);
            entry.first_name[sizeof(entry.first_name) - 1] = '\0';
            std::strncpy(entry.last_name, ln, sizeof(entry.last_name) - 1);
            entry.last_name[sizeof(entry.last_name) - 1] = '\0';
            std::snprintf(entry.display_name, sizeof(entry.display_name),
                          "%s%s%s", entry.first_name,
                          (entry.first_name[0] && entry.last_name[0]) ? " "
                                                                      : "",
                          entry.last_name);
          }
        }
      } while (file_find_next_directory_005cfd38(dir_buf) == 1);
      file_find_done_005cfd32();
    }
  }

  std::sort(st.players, st.players + st.player_count,
            [](const PlayerEntry &a, const PlayerEntry &b) {
              const int c = ::_stricmp(a.last_name, b.last_name);
              if (c != 0)
                return c < 0;
              return ::_stricmp(a.first_name, b.first_name) < 0;
            });

  for (std::int32_t i = 0; i < st.player_count; ++i)
    append_ascii_to_file_list(st.lst_player, st.players[i].display_name);

  std::int32_t match = -1;
  for (std::int32_t i = 0; i < st.player_count; ++i) {
    if (::_stricmp(st.players[i].first_name, player_first_name_00897f3c) == 0 &&
        ::_stricmp(st.players[i].last_name, player_last_name_00897f4c) == 0) {
      match = i;
      break;
    }
  }
  if (match >= 0) {
    player_select_index_004af010(match, false);
  } else if (st.player_count > 0) {
    player_select_index_004af010(0, true);
  } else {
    player_refresh_ui_004afb60(-1);
  }
  return 1u;
}

// NR2003.exe 004AE540: Player Info onClose.
Word __fastcall player_on_close_004ae540(void *self, void *) {
  auto &st = g_player_screen_state;
  player_save_name_inputs();
  if (st.gfx_portal)
    bind_gfx_portal_viewer(st.gfx_portal, nullptr, 0u);
  if (st.lst_cars)
    menus::clear_file_list_control_006063b0(st.lst_cars, nullptr);
  if (st.lst_player)
    menus::clear_file_list_control_006063b0(st.lst_player, nullptr);
  if (st.cached_model) {
    release_ref_obj(st.cached_model);
    st.cached_model = nullptr;
    st.cached_model_name[0] = '\0';
  }
  if (st.car_viewer) {
    player_car_viewer_delete_004281b0(st.car_viewer, nullptr, 1u);
    st.car_viewer = nullptr;
  }
  field<void *>(self, 0x81) = nullptr;
  field<void *>(self, 0x85) = nullptr;
  st.lst_player = nullptr;
  st.lst_series = nullptr;
  st.grp_series = nullptr;
  st.lst_cars = nullptr;
  st.rad_vehicle = nullptr;
  st.inp_fname = nullptr;
  st.inp_lname = nullptr;
  st.stp_chassis = nullptr;
  st.gfx_portal = nullptr;
  clear_cars_0056c870();
  return 0u;
}

// NR2003.exe 004AF530 (player.win vtable slot 33 / btnAdvance->btnGreen "Done"):
// Save active player name & selected car (updating profile_car_00897918),
// persist player.ini, and pop back to Main Menu.
void __fastcall player_on_done_004af530(void *self, void *) {
  auto &st = g_player_screen_state;
  player_save_name_inputs();
  if (st.car_idx >= 0 && st.car_idx < st.car_count) {
    const char *const car_file = st.car_filenames[st.car_idx];
    if (ProfileCar *const car = find_series_car_by_name_0056ca20(car_file)) {
      store_profile_car_004455e0(st.vehicle_slot, car->filename, -1);
      if (st.vehicle_slot == 0) {
        if (enter_series_cars_directory_0056c1e0())
          core::profile_car_00897918.load_004fe280(car->filename, 0x12u, 0, 1);
        std::strncpy(core::profile_car_00897918.filename, car->filename,
                     sizeof(core::profile_car_00897918.filename) - 1);
        core::profile_car_00897918
            .filename[sizeof(core::profile_car_00897918.filename) - 1] = '\0';
        core::profile_car_00897918.value_d1 = car->value_d1;
        core::profile_car_00897918.class_d5 = car->class_d5;
        core::profile_car_00897918.value_dd = car->value_dd;
      }
    }
  }
  save_session_player_00444fc0();
  menus::pop_application_view_005fb000(self, nullptr);
}

// NR2003.exe 004AE660 (slot 13): invalidate gfxPortal every frame to spin car.
Word __fastcall player_on_tick_004ae660(void *, void *) {
  auto &st = g_player_screen_state;
  if (st.gfx_portal && !mode_0056e2b0()) {
    auto *const pvt = field<void *const *>(st.gfx_portal, 0);
    if (pvt && pvt[0x78 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvt[0x78 / 4])(
          st.gfx_portal, nullptr);
  }
  return 0u;
}

void __fastcall player_btn_prev_player_004af630(void *, void *) {
  auto &st = g_player_screen_state;
  if (st.player_count <= 1)
    return;
  player_save_name_inputs();
  const std::int32_t next =
      (st.player_idx <= 0) ? (st.player_count - 1) : (st.player_idx - 1);
  player_select_index_004af010(next);
}

void __fastcall player_btn_next_player_004af710(void *, void *) {
  auto &st = g_player_screen_state;
  if (st.player_count <= 1)
    return;
  player_save_name_inputs();
  const std::int32_t next =
      (st.player_idx + 1 >= st.player_count) ? 0 : (st.player_idx + 1);
  player_select_index_004af010(next);
}

void __fastcall player_lst_player_004af7c0(void *, void *) {
  auto &st = g_player_screen_state;
  if (!st.lst_player)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(st.lst_player, nullptr);
  if (sel >= 0 && sel < st.player_count && sel != st.player_idx) {
    player_save_name_inputs();
    player_select_index_004af010(sel);
  }
}

void __fastcall player_btn_prev_car_004afac0(void *, void *) {
  auto &st = g_player_screen_state;
  if (st.car_count <= 0)
    return;
  st.car_idx = (st.car_idx <= 0) ? (st.car_count - 1) : (st.car_idx - 1);
  player_apply_selected_car_004afe20();
}

void __fastcall player_btn_next_car_004afb20(void *, void *) {
  auto &st = g_player_screen_state;
  if (st.car_count <= 0)
    return;
  st.car_idx = (st.car_idx + 1 >= st.car_count) ? 0 : (st.car_idx + 1);
  player_apply_selected_car_004afe20();
}

void __fastcall player_lst_car_004afaf0(void *, void *) {
  auto &st = g_player_screen_state;
  if (!st.lst_cars)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(st.lst_cars, nullptr);
  if (sel >= 0 && sel < st.car_count && sel != st.car_idx) {
    st.car_idx = sel;
    player_apply_selected_car_004afe20();
  }
}

void __fastcall player_rad_vehicle_004b03d0(void *, void *, Word slot) {
  auto &st = g_player_screen_state;
  st.vehicle_slot = (slot != 0) ? 1 : 0;
  player_populate_cars_004b0280();
}

void __fastcall player_lst_series_004b03f0(void *, void *) {
  auto &st = g_player_screen_state;
  if (!st.lst_series)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(st.lst_series, nullptr);
  if (sel >= 0 && sel < series_count_0056c030())
    player_refresh_ui_004afb60(sel);
}

void __fastcall player_btn_view_records_004af940(void *, void *) {
  auto *const bestlaps = cell(0x008b1af0u);
  menus::push_application_view_005fafa0(bestlaps, nullptr);
}

// NR2003.exe 004AF960 (btnNewPlayer): create a new player directory + player.ini
// and switch selection to the new profile.
void __fastcall player_btn_new_player_004af960(void *, void *) {
  auto &st = g_player_screen_state;
  if (st.player_count >= static_cast<std::int32_t>(kMaxPlayers))
    return;
  player_save_name_inputs();
  const char *const home = file_home_directory_005cfd1a();
  if (!home || home[0] == '\0')
    return;

  char players_root[MAX_PATH] = {};
  std::snprintf(players_root, sizeof(players_root), "%s\\players", home);
  ::CreateDirectoryA(players_root, nullptr);

  char dir_name[64] = {};
  char dir_path[MAX_PATH] = {};
  for (int n = 1; n <= 999; ++n) {
    std::snprintf(dir_name, sizeof(dir_name), "Player_%d", n);
    std::snprintf(dir_path, sizeof(dir_path), "%s\\%s", players_root, dir_name);
    if (::GetFileAttributesA(dir_path) == INVALID_FILE_ATTRIBUTES)
      break;
  }
  if (!::CreateDirectoryA(dir_path, nullptr) &&
      ::GetLastError() != ERROR_ALREADY_EXISTS) {
    return;
  }

  char ini_path[MAX_PATH] = {};
  std::snprintf(ini_path, sizeof(ini_path), "%s\\player.ini", dir_path);
  ::WritePrivateProfileStringA("Personal Information", "firstName", "New",
                               ini_path);
  ::WritePrivateProfileStringA("Personal Information", "lastName", "Driver",
                               ini_path);

  const std::int32_t idx = st.player_count++;
  auto &entry = st.players[idx];
  std::memset(&entry, 0, sizeof(entry));
  std::strncpy(entry.dir_name, dir_name, sizeof(entry.dir_name) - 1);
  std::strncpy(entry.first_name, "New", sizeof(entry.first_name) - 1);
  std::strncpy(entry.last_name, "Driver", sizeof(entry.last_name) - 1);
  std::snprintf(entry.display_name, sizeof(entry.display_name), "New Driver");
  if (st.lst_player)
    append_ascii_to_file_list(st.lst_player, entry.display_name);
  player_select_index_004af010(idx);
}

// NR2003.exe 004AF9D0 (btnDeletePlayer): remove the selected player profile
// directory (keeping at least one profile) and refresh lstPlayer.
void __fastcall player_btn_delete_player_004af9d0(void *, void *) {
  auto &st = g_player_screen_state;
  if (st.player_count <= 1 || st.player_idx < 0 ||
      st.player_idx >= st.player_count) {
    return;
  }
  const char *const home = file_home_directory_005cfd1a();
  if (!home || home[0] == '\0')
    return;

  char dir_path[MAX_PATH] = {};
  std::snprintf(dir_path, sizeof(dir_path), "%s\\players\\%s", home,
                st.players[st.player_idx].dir_name);
  char search_pat[MAX_PATH] = {};
  std::snprintf(search_pat, sizeof(search_pat), "%s\\*", dir_path);
  WIN32_FIND_DATAA fd = {};
  HANDLE hFind = ::FindFirstFileA(search_pat, &fd);
  if (hFind != INVALID_HANDLE_VALUE) {
    do {
      if (std::strcmp(fd.cFileName, ".") != 0 &&
          std::strcmp(fd.cFileName, "..") != 0 &&
          (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
        char file_path[MAX_PATH] = {};
        std::snprintf(file_path, sizeof(file_path), "%s\\%s", dir_path,
                      fd.cFileName);
        ::DeleteFileA(file_path);
      }
    } while (::FindNextFileA(hFind, &fd));
    ::FindClose(hFind);
  }
  ::RemoveDirectoryA(dir_path);

  const std::int32_t removed = st.player_idx;
  for (std::int32_t i = removed; i + 1 < st.player_count; ++i)
    st.players[i] = st.players[i + 1];
  --st.player_count;

  if (st.lst_player) {
    menus::clear_file_list_control_006063b0(st.lst_player, nullptr);
    for (std::int32_t i = 0; i < st.player_count; ++i)
      append_ascii_to_file_list(st.lst_player, st.players[i].display_name);
  }
  const std::int32_t next_idx =
      (removed < st.player_count) ? removed : (st.player_count - 1);
  player_select_index_004af010(next_idx);
}

// ===========================================================================
// Track Select (trksel_*.win, shared by all 6 Track Select singletons)
// ===========================================================================

constexpr std::size_t kMaxTracks = 128;

struct TrackEntry {
  std::int32_t config_index;
  char dir_name[32];
  char short_name[32];
  char full_name[64];
  char city[64];
  char state[64];
  float length_meters;
};

struct TrackSelectConfig {
  bool initialized;
  std::int32_t mode; // 0=Testing, 1=Single Race, 2=Championship
  char track_dir[64];
  bool quick_race;
  std::int32_t pract_length_min;  // 0..90, step 5 (stored in seconds at +0x6f)
  std::int32_t warmup_length_min; // 0..60, step 5 (stored in seconds at +0x7f)
  std::int32_t race_length_pct;   // 5..100, step 5 (stored at +0x64)
  std::int32_t pit_stop_freq;     // 0=1x, 1=2x, 2=3x, 3=4x (+0x50 bits 0..1)
  bool comp_opponents;            // +0x66
  std::int32_t roster_idx;
  char roster_name[64];
  std::int32_t num_opponents;     // 0..42 (+0xab)
  std::int32_t opp_strength;      // 70..110 (+0x5f)
  bool adaptive_speed;            // +0x4c bit 30
  std::int32_t ai_strength_mode;  // 0=Auto (+0x50 bit 2 set), 1=Manual (+0x50 bit 2 clear)
  bool full_pace_lap;             // +0x4c bit 24
  bool yellow_flags;              // +0x4c bit 20
  bool double_file_restarts;      // +0x4c bits 17..18
  bool fixed_setup;               // +0x64 bit 0
  std::int32_t fixed_setup_idx;
  char fixed_setup_name[64];
  std::int32_t driving_mode;      // 0=Arcade (+0x4c bit 25 set), 1=Simulation (+0x4c bit 25 clear)
  std::int32_t damage_level;      // 0=None, 1=Moderate, 2=Realistic (+0x4c bits 22..23)
  bool mech_failures;             // +0x4c bit 21
  bool hardcore_mode;             // +0x4c bits 19, 29
  std::int32_t hardcore_level;    // 0..2
  bool dynamic_weather;           // +0x54 (0=Realistic, 1=Custom)
  std::int32_t weather_conditions;// 0=Clear, 1=Partly Cloudy, 2=Overcast
  std::int32_t temperature_f;     // 40..110 (+0x5c byte)
  std::int32_t wind_direction;    // 0..7 (+0x4c bits 26..28)
  std::int32_t wind_speed_mph;    // 0..30 (+0x5d byte)
};

struct TrackSelectState {
  TrackEntry tracks[kMaxTracks];
  std::int32_t track_count;
  std::int32_t selected_idx;
  void *active_screen;
  void *artwork_res;
  void *logo_res;
  void *lst_trksel;
  void *stp_artwork;
  void *stp_logo;
  void *lbl_full_name;
  void *shd_full_name;
  void *lbl_info1;
  void *shd_info1;
  void *lbl_info2;
  void *shd_info2;
  void *all_options;
  void *simple_options;
  void *grp_track_shot;
  void *btn_show_all;
  void *btn_hide_all;
  void *inp_pract_length;
  void *inp_warmup_length;
  void *inp_race_length;
  void *inp_number;
  void *inp_opp_strength;
  void *inp_temperature;
  void *inp_wind_speed;
  bool committing_numeric_input;
  bool show_all_options;
  bool pending_session_launch;
  bool pending_config_submit;
  char roster_files[64][64];
  std::int32_t roster_count;
  char setup_files[64][64];
  std::int32_t setup_count;
  TrackSelectConfig cfg;
};

TrackSelectState g_trksel_state = {};

void set_checkbox_state(void *ctrl, bool checked) {
  if (!ctrl)
    return;
  if (menus::layout_control_kind_00609e80(ctrl, nullptr) != 2u)
    return;
  auto *const vtbl = field<void *const *>(ctrl, 0);
  if (vtbl && vtbl[0x2c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, Word)>(vtbl[0x2c / 4])(
        ctrl, nullptr, checked ? 1u : 0u);
}

void set_input_or_label_ascii(void *ctrl, const char *text) {
  if (!ctrl || !text)
    return;
  const Word kind = menus::layout_control_kind_00609e80(ctrl, nullptr);
  if (kind == 4u) {
    auto *const vtbl = field<void *const *>(ctrl, 0);
    if (vtbl && vtbl[0x80 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
          vtbl[0x80 / 4])(ctrl, nullptr, text);
  } else if (kind == 5u) {
    set_label_ascii(ctrl, text);
  }
}

// Stock NR2003.exe 00601E70: set LayoutTextControl unit suffix buffer at [ctrl + 0x1c2].
void set_text_control_suffix_wide(void *ctrl, const std::uint16_t *suffix) {
  if (!ctrl)
    return;
  if (menus::layout_control_kind_00609e80(ctrl, nullptr) != 4u)
    return;
  auto *const vtbl = field<void *const *>(ctrl, 0);
  if (vtbl && vtbl[0x70 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x70 / 4])(
        ctrl, nullptr);
  auto *const buf = field<std::uint16_t *>(ctrl, 0x1c2);
  if (buf) {
    std::size_t i = 0;
    if (suffix) {
      for (; i < 16u && suffix[i] != 0; ++i)
        buf[i] = suffix[i];
    }
    buf[i] = 0;
  }
  if (vtbl && vtbl[0x70 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x70 / 4])(
        ctrl, nullptr);
}

void trksel_init_default_config(TrackSelectConfig &c) {
  if (c.initialized)
    return;
  c.initialized = true;
  c.mode = 1;
  c.track_dir[0] = '\0';
  c.quick_race = false;
  c.pract_length_min = 20;
  c.warmup_length_min = 10;
  c.race_length_pct = 10;
  c.pit_stop_freq = 0;
  c.comp_opponents = true;
  c.roster_idx = 0;
  c.roster_name[0] = '\0';
  c.num_opponents = 34;
  c.opp_strength = 90;
  c.adaptive_speed = false;
  c.ai_strength_mode = 1; // 0=Auto, 1=Manual
  c.full_pace_lap = false;
  c.yellow_flags = true;
  c.double_file_restarts = true;
  c.fixed_setup = false;
  c.fixed_setup_idx = 0;
  c.fixed_setup_name[0] = '\0';
  c.driving_mode = 1; // 0=Arcade, 1=Simulation
  c.damage_level = 2;
  c.mech_failures = true;
  c.hardcore_mode = false;
  c.hardcore_level = 0;
  c.dynamic_weather = false;
  c.weather_conditions = 0;
  c.temperature_f = 70;
  c.wind_direction = 0;
  c.wind_speed_mph = 5;
}

const char *trksel_mode_ini_section(std::int32_t mode) {
  if (mode == 0)
    return "Testing";
  if (mode == 2)
    return "World Championship";
  return "Single Race";
}

template <class T> T *trksel_profile_ptr(Word record_va) {
  return field<T *>(cell(record_va), 0x22);
}

template <class T> T trksel_profile_read(Word record_va, T fallback) {
  if (record_va != 0u) {
    if (T *const p = trksel_profile_ptr<T>(record_va))
      return *p;
  }
  return fallback;
}

template <class T> void trksel_profile_write(Word record_va, T value) {
  if (record_va != 0u) {
    if (T *const p = trksel_profile_ptr<T>(record_va))
      *p = value;
  }
}

const char *trksel_profile_read_str(Word record_va) {
  if (record_va != 0u) {
    if (char *const p = trksel_profile_ptr<char>(record_va))
      return p;
  }
  return "";
}

void trksel_profile_write_str(Word record_va, const char *value) {
  if (record_va != 0u) {
    if (char *const p = trksel_profile_ptr<char>(record_va)) {
      if (value) {
        std::strncpy(p, value, 255);
        p[255] = '\0';
      } else {
        p[0] = '\0';
      }
    }
  }
}

struct TrkselProfileRecords {
  Word track_dir;
  Word display_all;
  Word quick_race;
  Word practice_time;
  Word warmup_time;
  Word race_length;
  Word pit_freq;
  Word roster_file;
  Word num_ai;
  Word strength_ai;
  Word asc;
  Word ai_strength_type;
  Word full_pace_lap;
  Word yellow_flags;
  Word double_file;
  Word driving_mode;
  Word damage_model;
  Word weather_cond;
  Word temperature;
  Word wind_dir;
  Word wind_speed;
  Word realistic_weather;
};

// Exact stock CRT_PLAYER_OPTION record VAs (crt_initializer_rows.inc 1743..1832).
const TrkselProfileRecords &trksel_mode_profile_records(std::int32_t mode) {
  static constexpr TrkselProfileRecords kTesting = {
      0x008d6748u, 0x008d65dcu, 0u,          0u,          0u,
      0u,          0x008d6634u, 0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,
      0x008d6664u, 0x008d6714u, 0x008d6970u, 0x008d668cu, 0x008d6604u,
      0x008d66bcu, 0x008d66ecu,
  };
  static constexpr TrkselProfileRecords kSingleRace = {
      0x008d7438u, 0x008d6f80u, 0x008d7690u, 0x008d70b0u, 0x008d6f50u,
      0x008d76e8u, 0x008d7058u, 0x008d7168u, 0x008d7028u, 0x008d7660u,
      0x008d7390u, 0x008d7410u, 0x008d70e0u, 0x008d7000u, 0x008d6fd8u,
      0x008d7088u, 0x008d73e0u, 0x008d76b8u, 0x008d7108u, 0x008d6fa8u,
      0x008d7138u, 0x008d73b8u,
  };
  static constexpr TrkselProfileRecords kChampionship = {
      0u,          0x008d7d98u, 0x008d84d8u, 0x008d7ef8u, 0x008d7d68u,
      0x008d8530u, 0x008d7ea0u, 0x008d7fb0u, 0x008d7e70u, 0x008d84a8u,
      0x008d81d8u, 0x008d8480u, 0x008d7f28u, 0x008d7e48u, 0x008d7df0u,
      0x008d7ed0u, 0x008d8450u, 0x008d8500u, 0x008d7f50u, 0x008d7dc0u,
      0x008d7f80u, 0x008d8200u,
  };
  if (mode == 0)
    return kTesting;
  if (mode == 2)
    return kChampionship;
  return kSingleRace;
}

// Resolve the active player directory name using stock precedence:
//   1) build_player_directory_00445080 (firstName/lastName loaded from player.ini)
//   2) app.ini [Player] lastPlayer in memory (0x0073B6B0, CRT_NETWORK_STRING 1267)
//   3) app.ini [Player] lastPlayer (and legacy curPlayer fallback) on disk
//   4) First players\* subdirectory containing player.ini
bool trksel_resolve_player_dir(char *dir, std::size_t dir_size) {
  if (!dir || dir_size == 0)
    return false;
  dir[0] = '\0';
  build_player_directory_00445080(dir, static_cast<std::uint32_t>(dir_size));
  if (dir[0] != '\0')
    return true;

  const char *const last_mem =
      reinterpret_cast<const char *>(cell(0x0073b6b0u));
  if (last_mem && last_mem[0] != '\0') {
    std::strncpy(dir, last_mem, dir_size - 1);
    dir[dir_size - 1] = '\0';
    return true;
  }

  const char *const home = file_home_directory_005cfd1a();
  char app_ini[MAX_PATH] = {};
  if (home && home[0] != '\0')
    std::snprintf(app_ini, sizeof(app_ini), "%s\\app.ini", home);
  else
    std::snprintf(app_ini, sizeof(app_ini), ".\\app.ini");

  ::GetPrivateProfileStringA("Player", "lastPlayer", "", dir,
                             static_cast<DWORD>(dir_size), app_ini);
  if (dir[0] == '\0') {
    ::GetPrivateProfileStringA("Player", "curPlayer", "", dir,
                               static_cast<DWORD>(dir_size), app_ini);
  }
  if (dir[0] != '\0')
    return true;

  char pattern[MAX_PATH] = {};
  if (home && home[0] != '\0')
    std::snprintf(pattern, sizeof(pattern), "%s\\players\\*", home);
  else
    std::snprintf(pattern, sizeof(pattern), ".\\players\\*");
  WIN32_FIND_DATAA fd = {};
  HANDLE h = ::FindFirstFileA(pattern, &fd);
  if (h != INVALID_HANDLE_VALUE) {
    do {
      if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
        continue;
      if (std::strcmp(fd.cFileName, ".") == 0 ||
          std::strcmp(fd.cFileName, "..") == 0)
        continue;
      char probe[MAX_PATH] = {};
      if (home && home[0] != '\0')
        std::snprintf(probe, sizeof(probe), "%s\\players\\%s\\player.ini", home,
                      fd.cFileName);
      else
        std::snprintf(probe, sizeof(probe), ".\\players\\%s\\player.ini",
                      fd.cFileName);
      if (::GetFileAttributesA(probe) != INVALID_FILE_ATTRIBUTES) {
        std::strncpy(dir, fd.cFileName, dir_size - 1);
        dir[dir_size - 1] = '\0';
        break;
      }
    } while (::FindNextFileA(h, &fd));
    ::FindClose(h);
  }
  return dir[0] != '\0';
}

bool trksel_player_ini_path(char *out, std::size_t out_size) {
  if (!out || out_size == 0)
    return false;
  out[0] = '\0';
  const char *const home = file_home_directory_005cfd1a();
  char dir[0x405] = {};
  if (!trksel_resolve_player_dir(dir, sizeof(dir)))
    return false;
  if (home && home[0] != '\0')
    std::snprintf(out, out_size, "%s\\players\\%s\\player.ini", home, dir);
  else
    std::snprintf(out, out_size, ".\\players\\%s\\player.ini", dir);
  return true;
}

// Ensure group-20 player.ini ProfileValue records are loaded from the active
// player directory on first entry (stock NR2003 loads player.ini on startup via
// lastPlayer [0x0073B6B0] before any Track Select screen opens).
void trksel_ensure_player_profile_loaded() {
  if (player_first_name_00897f3c[0] != '\0' ||
      player_last_name_00897f4c[0] != '\0')
    return;
  char dir[0x405] = {};
  if (!trksel_resolve_player_dir(dir, sizeof(dir)))
    return;
  const char *const home = file_home_directory_005cfd1a();
  if (home && file_change_directory_005cfd14(home) &&
      file_change_directory_005cfd14("players") &&
      file_change_directory_005cfd14(dir)) {
    load_profile_005cfd26(20, "player.ini");
    file_change_directory_005cfd14(home);
  }
  char *const last_player = reinterpret_cast<char *>(cell(0x0073b6b0u));
  if (last_player && last_player[0] == '\0') {
    std::strncpy(last_player, dir, 0x404u);
    last_player[0x404u] = '\0';
  }
}

// NR2003.exe 004D0920 / 004D1720 / 004D2CB0: load per-mode settings from
// stock CRT_PLAYER_OPTION ProfileValue records (backed by load_profile_005cfd26)
// plus non-ProfileValue extras from players\<dir>\player.ini.
void trksel_load_profile_options(std::int32_t mode) {
  trksel_ensure_player_profile_loaded();
  auto &st = g_trksel_state;
  auto &c = st.cfg;
  c.initialized = false;
  trksel_init_default_config(c);
  c.mode = mode;

  const auto &rec = trksel_mode_profile_records(mode);
  const auto clamp_i = [](std::int32_t v, std::int32_t lo, std::int32_t hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
  };

  if (rec.track_dir != 0u) {
    const char *td = trksel_profile_read_str(rec.track_dir);
    if (td && td[0] != '\0') {
      std::strncpy(c.track_dir, td, sizeof(c.track_dir) - 1);
      c.track_dir[sizeof(c.track_dir) - 1] = '\0';
    }
  }
  st.show_all_options =
      (trksel_profile_read<std::uint8_t>(rec.display_all, 0u) != 0u);
  c.pit_stop_freq = clamp_i(
      trksel_profile_read<std::int32_t>(rec.pit_freq, c.pit_stop_freq), 0, 3);
  // Stock player.ini: DrivingMode=1 -> Arcade (radio 0), DrivingMode=0 -> Simulation (radio 1).
  c.driving_mode =
      (trksel_profile_read<std::uint8_t>(rec.driving_mode, 0u) != 0u) ? 0 : 1;
  c.damage_level = clamp_i(
      trksel_profile_read<std::int32_t>(rec.damage_model, c.damage_level), 0,
      2);
  c.dynamic_weather =
      (trksel_profile_read<std::uint8_t>(rec.realistic_weather, 0u) != 0u);
  c.weather_conditions = clamp_i(
      trksel_profile_read<std::int32_t>(rec.weather_cond, c.weather_conditions),
      0, 2);
  c.temperature_f = clamp_i(
      trksel_profile_read<std::int32_t>(rec.temperature, c.temperature_f), 40,
      110);
  c.wind_direction = clamp_i(
      trksel_profile_read<std::int32_t>(rec.wind_dir, c.wind_direction), 0, 7);
  c.wind_speed_mph = clamp_i(
      trksel_profile_read<std::int32_t>(rec.wind_speed, c.wind_speed_mph), 0,
      30);

  if (mode != 0) {
    c.quick_race =
        (trksel_profile_read<std::uint8_t>(rec.quick_race, 0u) != 0u);
    c.pract_length_min = clamp_i(
        trksel_profile_read<std::int32_t>(rec.practice_time,
                                          c.pract_length_min),
        0, 90);
    c.warmup_length_min = clamp_i(
        trksel_profile_read<std::int32_t>(rec.warmup_time, c.warmup_length_min),
        0, 60);
    c.race_length_pct = clamp_i(
        trksel_profile_read<std::int32_t>(rec.race_length, c.race_length_pct),
        5, 100);
    c.num_opponents = clamp_i(
        trksel_profile_read<std::int32_t>(rec.num_ai, c.num_opponents), 0, 42);
    c.opp_strength = clamp_i(
        trksel_profile_read<std::int32_t>(rec.strength_ai, c.opp_strength), 70,
        110);
    c.adaptive_speed = (trksel_profile_read<std::uint8_t>(rec.asc, 0u) != 0u);
    // Stock player.ini: AIStrengthType=1 -> Auto (radio 0), AIStrengthType=0 -> Manual (radio 1).
    c.ai_strength_mode =
        (trksel_profile_read<std::uint8_t>(rec.ai_strength_type, 0u) != 0u) ? 0
                                                                            : 1;
    c.full_pace_lap =
        (trksel_profile_read<std::uint8_t>(rec.full_pace_lap, 0u) != 0u);
    c.yellow_flags =
        (trksel_profile_read<std::uint8_t>(rec.yellow_flags, 0u) != 0u);
    c.double_file_restarts =
        (trksel_profile_read<std::uint8_t>(rec.double_file, 1u) != 0u);
    const char *rf = trksel_profile_read_str(rec.roster_file);
    if (rf && rf[0] != '\0') {
      std::strncpy(c.roster_name, rf, sizeof(c.roster_name) - 1);
      c.roster_name[sizeof(c.roster_name) - 1] = '\0';
    }
  }

  // Read any non-ProfileValue extras from players\<dir>\player.ini.
  char ini_path[MAX_PATH] = {};
  if (!trksel_player_ini_path(ini_path, sizeof(ini_path)))
    return;
  const char *const sec = trksel_mode_ini_section(mode);

  if (c.track_dir[0] == '\0') {
    ::GetPrivateProfileStringA(sec, "TrackDir", "", c.track_dir,
                               sizeof(c.track_dir), ini_path);
  }
  c.mech_failures =
      (::GetPrivateProfileIntA(sec, "MechFailures", c.mech_failures ? 1 : 0,
                               ini_path) != 0);
  if (mode != 0) {
    c.comp_opponents =
        (::GetPrivateProfileIntA(sec, "UseAIOption", c.comp_opponents ? 1 : 0,
                                 ini_path) != 0);
    c.fixed_setup =
        (::GetPrivateProfileIntA(sec, "FixedSetup", c.fixed_setup ? 1 : 0,
                                 ini_path) != 0);
    const int hc_mode =
        ::GetPrivateProfileIntA(sec, "hardcoreMode", 0, ini_path);
    const int hc_last =
        ::GetPrivateProfileIntA(sec, "hardcoreModeLast", 0, ini_path);
    c.hardcore_mode = (hc_mode > 0);
    c.hardcore_level =
        clamp_i((hc_mode > 0) ? (hc_mode - 1) : hc_last, 0, 2);
    ::GetPrivateProfileStringA(sec, "FixedSetupFile", "", c.fixed_setup_name,
                               sizeof(c.fixed_setup_name), ini_path);
  }
}

void trksel_save_profile_options() {
  const auto &st = g_trksel_state;
  const auto &c = st.cfg;
  const auto &rec = trksel_mode_profile_records(c.mode);

  // Sync into stock CRT_PLAYER_OPTION ProfileValue records so ProfileManager::Save(20, "player.ini")
  // preserves all per-mode settings across player saves and application exit.
  if (rec.track_dir != 0u && c.track_dir[0] != '\0')
    trksel_profile_write_str(rec.track_dir, c.track_dir);
  trksel_profile_write<std::uint8_t>(rec.display_all,
                                     st.show_all_options ? 1u : 0u);
  trksel_profile_write<std::int32_t>(rec.pit_freq, c.pit_stop_freq);
  trksel_profile_write<std::uint8_t>(rec.driving_mode,
                                     (c.driving_mode == 0) ? 1u : 0u);
  trksel_profile_write<std::int32_t>(rec.damage_model, c.damage_level);
  trksel_profile_write<std::uint8_t>(rec.realistic_weather,
                                     c.dynamic_weather ? 1u : 0u);
  trksel_profile_write<std::int32_t>(rec.weather_cond, c.weather_conditions);
  trksel_profile_write<std::int32_t>(rec.temperature, c.temperature_f);
  trksel_profile_write<std::int32_t>(rec.wind_dir, c.wind_direction);
  trksel_profile_write<std::int32_t>(rec.wind_speed, c.wind_speed_mph);

  if (c.mode != 0) {
    trksel_profile_write<std::uint8_t>(rec.quick_race, c.quick_race ? 1u : 0u);
    trksel_profile_write<std::int32_t>(rec.practice_time, c.pract_length_min);
    trksel_profile_write<std::int32_t>(rec.warmup_time, c.warmup_length_min);
    trksel_profile_write<std::int32_t>(rec.race_length, c.race_length_pct);
    trksel_profile_write<std::int32_t>(rec.num_ai, c.num_opponents);
    trksel_profile_write<std::int32_t>(rec.strength_ai, c.opp_strength);
    trksel_profile_write<std::uint8_t>(rec.asc, c.adaptive_speed ? 1u : 0u);
    trksel_profile_write<std::uint8_t>(rec.ai_strength_type,
                                       (c.ai_strength_mode == 0) ? 1u : 0u);
    trksel_profile_write<std::uint8_t>(rec.full_pace_lap,
                                       c.full_pace_lap ? 1u : 0u);
    trksel_profile_write<std::uint8_t>(rec.yellow_flags,
                                       c.yellow_flags ? 1u : 0u);
    trksel_profile_write<std::uint8_t>(rec.double_file,
                                       c.double_file_restarts ? 1u : 0u);
    trksel_profile_write_str(rec.roster_file, c.roster_name);
  }

  // Flush player.ini via stock ProfileManager::Save(20, "player.ini") first.
  // If player_first_name/last_name were not yet populated, fall back to
  // trksel_resolve_player_dir() so ProfileManager::Save still persists.
  const char *const home = file_home_directory_005cfd1a();
  if (save_session_player_00444fc0() == 0u) {
    char dir[0x405] = {};
    if (home && trksel_resolve_player_dir(dir, sizeof(dir)) &&
        file_change_directory_005cfd14(home) &&
        file_change_directory_005cfd14("players") &&
        file_change_directory_005cfd14(dir)) {
      save_profile_005cfd44(20, "player.ini");
    }
  }
  if (home && home[0] != '\0')
    file_change_directory_005cfd14(home);

  // Then persist non-ProfileValue extras to players\<dir>\player.ini.
  char ini_path[MAX_PATH] = {};
  if (!trksel_player_ini_path(ini_path, sizeof(ini_path)))
    return;
  const char *const sec = trksel_mode_ini_section(c.mode);
  const auto write_i = [&](const char *key, std::int32_t v) {
    char buf[32] = {};
    std::snprintf(buf, sizeof(buf), "%d", v);
    ::WritePrivateProfileStringA(sec, key, buf, ini_path);
  };

  if (rec.track_dir == 0u && c.track_dir[0] != '\0')
    ::WritePrivateProfileStringA(sec, "TrackDir", c.track_dir, ini_path);
  write_i("MechFailures", c.mech_failures ? 1 : 0);
  if (c.mode != 0) {
    write_i("UseAIOption", c.comp_opponents ? 1 : 0);
    write_i("FixedSetup", c.fixed_setup ? 1 : 0);
    write_i("hardcoreMode", c.hardcore_mode ? (c.hardcore_level + 1) : 0);
    write_i("hardcoreModeLast", c.hardcore_level);
    ::WritePrivateProfileStringA(sec, "FixedSetupFile", c.fixed_setup_name,
                                 ini_path);
  }
}

std::int32_t trksel_compute_session_count(const TrackSelectConfig &c) {
  if (c.mode == 0)
    return 1;
  if (c.quick_race)
    return 2;
  return (c.warmup_length_min <= 0) ? 3 : 4;
}

// NR2003.exe 00445D00 + 005709C0: start local offline loopback server/session
// via task update 0x00c6faf4 (cmd 56 -> activate_client_session_005badb0).
void trksel_ensure_offline_session_005709c0() {
  if (core::game_background_context_00c08194 != nullptr)
    return;
  if (core::game_background_phase_0055a5a0() != 0)
    return;
  if (!task_update_available_005f8da0(cell(0x00c6faf4u)))
    return;

  // Stock NR2003.exe 00445D10..00445D20: copy 36 bytes (9 dwords) from
  // 0x00897F3C = 16-byte player_first_name_00897f3c (+0x00) + 20-byte
  // player_last_name_00897f4c (+0x10).
  std::uint8_t player_cfg[0xe6] = {};
  if (player_first_name_00897f3c[0] != '\0' ||
      player_last_name_00897f4c[0] != '\0') {
    std::strncpy(reinterpret_cast<char *>(player_cfg + 0x00),
                 player_first_name_00897f3c, 15u);
    player_cfg[0x0fu] = 0u;
    std::strncpy(reinterpret_cast<char *>(player_cfg + 0x10),
                 player_last_name_00897f4c, 19u);
    player_cfg[0x23u] = 0u;
  } else {
    std::strncpy(reinterpret_cast<char *>(player_cfg + 0x00), "Player", 15u);
  }
  auto &profile_car = core::profile_car_00897918;
  const char *car_file = profile_car_filename_00445590(0, -1);
  if (!car_file || car_file[0] == '\0')
    car_file = profile_car.filename;
  if (car_file && car_file[0] != '\0') {
    if (::_stricmp(profile_car.filename, car_file) != 0) {
      if (enter_series_cars_directory_0056c1e0())
        profile_car.load_004fe280(car_file, 0x12u, 0, 1);
      std::strncpy(profile_car.filename, car_file,
                   sizeof(profile_car.filename) - 1);
      profile_car.filename[sizeof(profile_car.filename) - 1] = '\0';
      if (ProfileCar *const found =
              find_series_car_by_name_0056ca20(car_file)) {
        profile_car.value_d1 = found->value_d1;
        profile_car.class_d5 = found->class_d5;
        profile_car.value_dd = found->value_dd;
      }
    }
    std::strncpy(reinterpret_cast<char *>(player_cfg + 0x70), car_file, 0x1fu);
  }
  const char *series_dir = series_directory_0056c0c0(-1);
  if (!series_dir || series_dir[0] == '\0')
    series_dir = "cup";
  std::strncpy(reinterpret_cast<char *>(player_cfg + 0x90), series_dir, 0x1fu);

  // Stock 00445DCC..00445E15: copy car number (+0xdd -> +0xb0), chassis/make
  // (+0xd1 -> +0xb4), and class (+0xd5 -> +0xb8) from profile_car_00897918.
  // A zero or disallowed class at +0xb8 causes receive_server_model_request_004f81c0
  // to reject the loopback join with error 0x837.
  const std::int32_t car_number = profile_car.value_dd;
  const std::uint32_t car_make = profile_car.value_d1;
  std::int32_t car_class = profile_car.class_d5;
  if (car_class == 0 || !allows_class_0056c150(car_class, -1)) {
    car_class = 0;
    for (std::int32_t c = 1; c <= 4; ++c) {
      if (allows_class_0056c150(c, -1)) {
        car_class = c;
        break;
      }
    }
    if (car_class == 0)
      car_class = 1;
  }
  std::memcpy(player_cfg + 0xb0, &car_number, sizeof(car_number));
  std::memcpy(player_cfg + 0xb4, &car_make, sizeof(car_make));
  std::memcpy(player_cfg + 0xb8, &car_class, sizeof(car_class));

  const std::uint16_t rate_word =
      (mode_0056e2b0() != 0u) ? static_cast<std::uint16_t>(0x0100u)
                              : static_cast<std::uint16_t>(0x0096u);
  std::memcpy(player_cfg + 0xc2, &rate_word, sizeof(rate_word));
  player_cfg[0xe4] = 0u;
  player_cfg[0xe5] = 1u;

  field<Word>(cell(0x00c70b40u), 0) = 1u;
  std::memcpy(cell(0x00c70bd8u), player_cfg, sizeof(player_cfg));
  submit_task_update_005f8e20(cell(0x00c6faf4u));
}

// NR2003.exe 004C5470..004C5AE6 / 004D12F0 / 005712D0: mirror TrackSelectConfig
// into the exact 0xAD-byte stock session config at 0x008D3288 and optionally
// submit via 0x00C6F6A4 (cmd 88 -> transfer 0x42) when background is in phase 3.
void trksel_write_config_008d3288(bool submit_to_server,
                                  bool save_profile = true) {
  auto &st = g_trksel_state;
  const auto &c = st.cfg;
  auto *const cfg = static_cast<std::uint8_t *>(cell(0x008d3288u));
  std::memset(cfg, 0, 0xadu);

  std::uint32_t track_capacity = 43u;
  std::uint32_t base_race_laps = 50u;
  std::uint32_t qual_laps = 2u;
  std::uint32_t track_month = 1u;
  if (st.selected_idx >= 0 && st.selected_idx < st.track_count) {
    const auto &trk = st.tracks[st.selected_idx];
    std::strncpy(reinterpret_cast<char *>(cfg), trk.dir_name, 0x1fu);
    cfg[0x1f] = '\0';
    if (const std::uint8_t *row =
            configuration_track_name_00595520(trk.config_index)) {
      const Word cap = field<Word>(const_cast<std::uint8_t *>(row), 0x108);
      const Word rlaps = field<Word>(const_cast<std::uint8_t *>(row), 0x10c);
      const Word qlaps = field<Word>(const_cast<std::uint8_t *>(row), 0x110);
      const Word month = field<Word>(const_cast<std::uint8_t *>(row), 0x114);
      if (cap > 0u)
        track_capacity = cap;
      if (rlaps > 0u)
        base_race_laps = rlaps;
      if (qlaps > 0u)
        qual_laps = qlaps;
      if (month > 0u)
        track_month = month;
    }
  }

  // +0x20..0x3F: active series directory (004C5481..004C54A3).
  const char *series_dir = series_directory_0056c0c0(-1);
  if (!series_dir || series_dir[0] == '\0')
    series_dir = "cup";
  std::strncpy(reinterpret_cast<char *>(cfg + 0x20), series_dir, 0x1fu);
  cfg[0x3f] = '\0';

  // +0x40: sequence (0), +0x44: year 2000 (0x07d0), +0x46: month, +0x47: day 1.
  field<Word>(cfg, 0x40) = 0u;
  field<std::uint16_t>(cfg, 0x44) = 0x07d0u;
  cfg[0x46] = static_cast<std::uint8_t>(track_month);
  cfg[0x47] = 1u;

  // Clamp AI opponent count so active_clients (1) + opp_count <= track_capacity
  // (checked in receive_server_offer_004fa070 at 004FA1B0).
  const std::int32_t max_opps =
      (track_capacity > 1u) ? static_cast<std::int32_t>(track_capacity - 1u)
                            : 0;
  std::int32_t clamped_opps = c.num_opponents;
  if (clamped_opps < 0)
    clamped_opps = 0;
  if (clamped_opps > max_opps)
    clamped_opps = max_opps;
  const std::int32_t active_opps =
      (c.mode == 0 || !c.comp_opponents) ? 0 : clamped_opps;

  // +0x48: (opponents + 1) << 2 (004C54E2..004C5508).
  field<Word>(cfg, 0x48) =
      (static_cast<Word>(active_opps + 1) & 0x7fu) << 2u;

  // +0x4C: session flags (004C550B..004C57FD, bit 7 = 0x80 always set).
  // Verified against NR2003.exe 004C565E..004C57FD & 004C8D00:
  //   bit 17..18: double_file_restarts
  //   bit 19, 29: hardcore_mode (level 0=bit19, 1=bit29, 2=both)
  //   bit 20:     yellow_flags
  //   bit 21:     mech_failures
  //   bit 22..23: damage_level (0..2)
  //   bit 24:     full_pace_lap (004C565E..004C5674)
  //   bit 25:     Arcade driving mode (004C8D39: radio 0 = Arcade -> bit 25 SET,
  //               radio 1 = Simulation -> bit 25 CLEAR)
  //   bit 26..28: wind_direction (0..7)
  //   bit 30:     adaptive_speed
  Word flags = 0x00000080u;
  if (c.double_file_restarts)
    flags |= (1u << 17);
  if (c.yellow_flags)
    flags |= (1u << 20);
  if (c.mech_failures)
    flags |= (1u << 21);
  flags |= (static_cast<Word>(c.damage_level & 3) << 22);
  if (c.full_pace_lap)
    flags |= (1u << 24);
  if (c.driving_mode == 0)
    flags |= (1u << 25);
  flags |= (static_cast<Word>(c.wind_direction & 7) << 26);
  if (c.adaptive_speed)
    flags |= (1u << 30);
  if (c.hardcore_mode) {
    if (c.hardcore_level == 0)
      flags |= 0x00080000u;
    else if (c.hardcore_level == 1)
      flags |= 0x20000000u;
    else
      flags |= 0x20080000u;
  }
  field<Word>(cfg, 0x4c) = flags;

  // +0x50: pit stop frequency & AI strength mode (004C5643..004C584E, 004C8970).
  // Verified against 004C89A9: radio 0 = Auto -> bit 2 SET, radio 1 = Manual -> bit 2 CLEAR.
  Word flags2 = static_cast<Word>(c.pit_stop_freq & 3);
  if (c.ai_strength_mode == 0)
    flags2 |= 0x00000004u;
  field<Word>(cfg, 0x50) = flags2;

  // +0x54..0x5F: weather & opponent strength (004C57B1..004C580E).
  field<Word>(cfg, 0x54) = c.dynamic_weather ? 0u : 1u;
  field<Word>(cfg, 0x58) = static_cast<Word>(c.weather_conditions);
  cfg[0x5c] = static_cast<std::uint8_t>(c.temperature_f);
  cfg[0x5d] = static_cast<std::uint8_t>(c.wind_speed_mph);
  cfg[0x5e] = 0u;
  cfg[0x5f] = static_cast<std::uint8_t>(c.opp_strength);

  // +0x60: race length pct (004C581D); +0x64: fixed_setup bit 0 + rating << 1;
  // +0x65: track capacity (004C5836); +0x66: active AI opponent count (004C553F).
  field<Word>(cfg, 0x60) = static_cast<Word>(c.race_length_pct);
  std::int32_t clamped_rating = c.opp_strength;
  if (clamped_rating < 70)
    clamped_rating = 70;
  else if (clamped_rating > 110)
    clamped_rating = 110;
  cfg[0x64] = static_cast<std::uint8_t>((c.fixed_setup ? 1u : 0u) |
                                        ((clamped_rating & 0x7f) << 1));
  cfg[0x65] = static_cast<std::uint8_t>(track_capacity);
  cfg[0x66] = static_cast<std::uint8_t>(active_opps);

  // +0x67: session count; +0x6B..0xAA: 8-byte session entries
  // {uint16_t type, int16_t laps, float duration_sec} (004C59A1..004C5AE2, 004D12F0).
  const std::int32_t sess_count = trksel_compute_session_count(c);
  field<Word>(cfg, 0x67) = static_cast<Word>(sess_count);

  const auto write_session = [&](std::int32_t idx, std::uint16_t type,
                                 std::int16_t laps, float duration_sec) {
    const std::uintptr_t off = 0x6bu + static_cast<std::uintptr_t>(idx) * 8u;
    field<std::uint16_t>(cfg, off + 0u) = type;
    field<std::int16_t>(cfg, off + 2u) = laps;
    std::memcpy(cfg + off + 4u, &duration_sec, sizeof(duration_sec));
  };

  constexpr float kLapLimitedDuration = 604800.0f; // 0x4913A800
  const float pract_sec =
      static_cast<float>((c.pract_length_min > 0 ? c.pract_length_min : 15) *
                         60);
  const float qual_sec = static_cast<float>(5 * 60);
  const float warmup_sec =
      static_cast<float>((c.warmup_length_min > 0 ? c.warmup_length_min : 10) *
                         60);
  std::int32_t race_laps =
      static_cast<std::int32_t>((base_race_laps * static_cast<Word>(c.race_length_pct) + 50u) / 100u);
  if (race_laps < 1)
    race_laps = 1;
  if (race_laps > 32766)
    race_laps = 32766;

  if (sess_count == 1) {
    write_session(0, 2u, 0x7fff, kLapLimitedDuration);
  } else if (sess_count == 2) {
    write_session(0, 5u, static_cast<std::int16_t>(qual_laps), qual_sec);
    write_session(1, 7u, static_cast<std::int16_t>(race_laps),
                  kLapLimitedDuration);
  } else if (sess_count == 3) {
    write_session(0, 4u, 0x7fff, pract_sec);
    write_session(1, 5u, static_cast<std::int16_t>(qual_laps), qual_sec);
    write_session(2, 7u, static_cast<std::int16_t>(race_laps),
                  kLapLimitedDuration);
  } else {
    write_session(0, 4u, 0x7fff, pract_sec);
    write_session(1, 5u, static_cast<std::int16_t>(qual_laps), qual_sec);
    write_session(2, 4u, 0x7fff, warmup_sec);
    write_session(3, 7u, static_cast<std::int16_t>(race_laps),
                  kLapLimitedDuration);
  }

  // +0xAB: opponent count (004C5539); +0xAC: 0.
  cfg[0xab] = static_cast<std::uint8_t>(clamped_opps);
  cfg[0xac] = 0u;

  field<std::uint8_t>(cell(0x008d33a1u), 0) = 1u;

  // Persist per-mode player.ini options whenever config is updated.
  if (save_profile)
    trksel_save_profile_options();

  if (submit_to_server && core::game_background_phase_0055a5a0() == 3 &&
      task_update_available_005f8da0(cell(0x00c6f6a4u))) {
    std::memcpy(cell(0x00c5f518u), cfg, 0xadu);
    submit_task_update_005f8e20(cell(0x00c6f6a4u));
  }
}

// Submit pending offline session config (cmd 88) and launch packet (cmd 89)
// once the background thread reaches phase 3 (connected to loopback server).
void trksel_flush_pending_session_launch() {
  auto &st = g_trksel_state;
  if (!st.pending_session_launch)
    return;

  const std::int32_t phase = core::game_background_phase_0055a5a0();
  if (phase == 0) {
    trksel_ensure_offline_session_005709c0();
    return;
  }
  if (phase >= 4) {
    if (!st.pending_config_submit)
      st.pending_session_launch = false;
    return;
  }
  if (phase != 3)
    return;

  if (st.pending_config_submit) {
    if (!task_update_available_005f8da0(cell(0x00c6f6a4u)))
      return;
    std::memcpy(cell(0x00c5f518u), cell(0x008d3288u), 0xadu);
    submit_task_update_005f8e20(cell(0x00c6f6a4u));
    st.pending_config_submit = false;
  }

  if (task_update_available_005f8da0(cell(0x00c5f4ecu))) {
    Word packet[0x62] = {};
    packet[0] = 0u;
    std::memcpy(cell(0x00c67eb0u), packet, sizeof(packet));
    submit_task_update_005f8e20(cell(0x00c5f4ecu));
    st.pending_session_launch = false;
  }
}

void trksel_sync_settings_ui(void *self) {
  if (!self)
    return;
  const auto &c = g_trksel_state.cfg;
  char buf[32] = {};

  set_checkbox_state(find_layout_control(self, "chkQuickRace"), c.quick_race);
  set_checkbox_state(find_layout_control(self, "chkCompOpponents"),
                     c.comp_opponents);
  set_checkbox_state(find_layout_control(self, "chkAdaptiveSpeedControl"),
                     c.adaptive_speed);
  set_checkbox_state(find_layout_control(self, "chkFullPaceLap"),
                     c.full_pace_lap);
  set_checkbox_state(find_layout_control(self, "chkYellowFlags"),
                     c.yellow_flags);
  set_checkbox_state(find_layout_control(self, "chkDoubleFileRestarts"),
                     c.double_file_restarts);
  set_checkbox_state(find_layout_control(self, "chkFixedSetup"), c.fixed_setup);
  set_checkbox_state(find_layout_control(self, "chkMechFailures"),
                     c.mech_failures);
  set_checkbox_state(find_layout_control(self, "chkHardcoreMode"),
                     c.hardcore_mode);
  set_checkbox_state(find_layout_control(self, "chkDynamicWeather"),
                     c.dynamic_weather);

  if (void *rad_ai = find_layout_control_kind(self, "radAIStrength", 0x12u))
    menus::select_radio_group_index_0060a670(rad_ai, nullptr,
                                             c.ai_strength_mode);
  if (void *rad_drv = find_layout_control_kind(self, "radDrivingMode", 0x12u))
    menus::select_radio_group_index_0060a670(rad_drv, nullptr, c.driving_mode);

  // NR2003.exe 004C614C..004C6215 (inpPractLength [0x8d33b8] & inpWarmupLength
  // [0x8d33bc], PapyRes 0x2905 "%1 Minutes" with "" -> L" Minutes" via 00601E70)
  // and 004C6235..004C6278 & 004C6632..004C6675 (inpRaceLength & inpOppStrength
  // "%" via 00436460 -> 00601E70) so numeric inputs display stock units without
  // truncating typed digits.
  static constexpr std::uint16_t kSuffixMinutes[] = {
      ' ', 'M', 'i', 'n', 'u', 't', 'e', 's', 0u};
  static constexpr std::uint16_t kSuffixPercent[] = {'%', 0u};
  auto set_suffixed_input = [&](const char *ctrl_name, std::int32_t value,
                                const std::uint16_t *wide_suffix,
                                const char *ascii_suffix) {
    void *const ctrl = find_layout_control(self, ctrl_name);
    if (!ctrl)
      return;
    if (menus::layout_control_kind_00609e80(ctrl, nullptr) == 4u) {
      std::snprintf(buf, sizeof(buf), "%d", value);
      set_input_or_label_ascii(ctrl, buf);
      set_text_control_suffix_wide(ctrl, wide_suffix);
    } else {
      std::snprintf(buf, sizeof(buf), "%d%s", value, ascii_suffix);
      set_input_or_label_ascii(ctrl, buf);
    }
  };

  set_suffixed_input("inpPractLength", c.pract_length_min, kSuffixMinutes,
                     " Minutes");
  set_suffixed_input("inpWarmupLength", c.warmup_length_min, kSuffixMinutes,
                     " Minutes");
  set_suffixed_input("inpRaceLength", c.race_length_pct, kSuffixPercent, "%");

  // NR2003.exe 004C5xxx: format lap count as "%d Laps" (or "%d Lap" for 1).
  {
    const auto &st = g_trksel_state;
    Word base_race_laps = 50u;
    if (st.selected_idx >= 0 && st.selected_idx < st.track_count) {
      if (const std::uint8_t *row = configuration_track_name_00595520(
              st.tracks[st.selected_idx].config_index)) {
        const Word rlaps = field<Word>(const_cast<std::uint8_t *>(row), 0x10c);
        if (rlaps > 0u)
          base_race_laps = rlaps;
      }
    }
    std::int32_t race_laps = static_cast<std::int32_t>(
        (base_race_laps * static_cast<Word>(c.race_length_pct) + 50u) / 100u);
    if (race_laps < 1)
      race_laps = 1;
    std::snprintf(buf, sizeof(buf), (race_laps == 1) ? "%d Lap" : "%d Laps",
                  race_laps);
    void *txt_laps = find_layout_control_kind(self, "txtLaps", 5u);
    if (!txt_laps)
      txt_laps = find_layout_control(self, "txtLaps");
    set_input_or_label_ascii(txt_laps, buf);
  }

  std::snprintf(buf, sizeof(buf), "%d", c.num_opponents);
  set_input_or_label_ascii(find_layout_control(self, "inpNumber"), buf);
  set_suffixed_input("inpOppStrength", c.opp_strength, kSuffixPercent, "%");

  // NR2003.exe 004C6F3D..004C7007: numeric text + wide unit suffix (00601E70)
  // based on metric flag [0x00895C74].
  static constexpr std::uint16_t kSuffixDegF[] = {0x00B0u, 'F', 0u};
  static constexpr std::uint16_t kSuffixDegC[] = {0x00B0u, 'C', 0u};
  static constexpr std::uint16_t kSuffixMph[] = {' ', 'M', 'P', 'H', 0u};
  static constexpr std::uint16_t kSuffixKph[] = {' ', 'K', 'P', 'H', 0u};
  const bool metric = (field<std::int32_t>(cell(0x00895c74u), 0) != 0);
  void *const inp_temp = find_layout_control(self, "inpTemperature");
  if (metric) {
    const double c_raw = static_cast<double>(c.temperature_f - 32) * (5.0 / 9.0);
    const std::int32_t temp_c =
        static_cast<std::int32_t>(c_raw + ((c_raw >= 0.0) ? 0.5 : -0.5));
    std::snprintf(buf, sizeof(buf), "%d", temp_c);
  } else {
    std::snprintf(buf, sizeof(buf), "%d", c.temperature_f);
  }
  set_input_or_label_ascii(inp_temp, buf);
  set_text_control_suffix_wide(inp_temp, metric ? kSuffixDegC : kSuffixDegF);

  void *const inp_wind = find_layout_control(self, "inpWindSpeed");
  if (metric) {
    const std::int32_t wind_kph = static_cast<std::int32_t>(
        static_cast<double>(c.wind_speed_mph) * 1.609344 + 0.5);
    std::snprintf(buf, sizeof(buf), "%d", wind_kph);
  } else {
    std::snprintf(buf, sizeof(buf), "%d", c.wind_speed_mph);
  }
  set_input_or_label_ascii(inp_wind, buf);
  set_text_control_suffix_wide(inp_wind, metric ? kSuffixKph : kSuffixMph);

  // Disable/gray out dependent option controls matching stock NR2003.exe 004C7F00..004C92A0.
  const bool manual_weather = !c.dynamic_weather;
  set_control_enabled(find_layout_control(self, "ddnConditions"),
                      manual_weather);
  set_control_enabled(find_layout_control(self, "lstConditions"),
                      manual_weather);
  set_control_enabled(find_layout_control(self, "btnDnTemperature"),
                      manual_weather);
  set_control_enabled(find_layout_control(self, "btnUpTemperature"),
                      manual_weather);
  set_control_enabled(find_layout_control(self, "inpTemperature"),
                      manual_weather);
  set_control_enabled(find_layout_control(self, "ddnWindDirection"),
                      manual_weather);
  set_control_enabled(find_layout_control(self, "lstWindDirection"),
                      manual_weather);
  set_control_enabled(find_layout_control(self, "btnDnWindSpeed"),
                      manual_weather);
  set_control_enabled(find_layout_control(self, "btnUpWindSpeed"),
                      manual_weather);
  set_control_enabled(find_layout_control(self, "inpWindSpeed"),
                      manual_weather);

  const bool allow_sessions = !c.quick_race;
  set_control_enabled(find_layout_control(self, "inpPractLength"),
                      allow_sessions);
  set_control_enabled(find_layout_control(self, "btnDnPractLength"),
                      allow_sessions);
  set_control_enabled(find_layout_control(self, "btnUpPractLength"),
                      allow_sessions);
  set_control_enabled(find_layout_control(self, "inpWarmupLength"),
                      allow_sessions);
  set_control_enabled(find_layout_control(self, "btnDnWarmupLength"),
                      allow_sessions);
  set_control_enabled(find_layout_control(self, "btnUpWarmupLength"),
                      allow_sessions);

  const bool allow_ai = c.comp_opponents;
  const bool allow_manual_str = allow_ai && (c.ai_strength_mode != 0);
  set_control_enabled(find_layout_control(self, "ddnRoster"), allow_ai);
  set_control_enabled(find_layout_control(self, "lstRoster"), allow_ai);
  set_control_enabled(find_layout_control(self, "inpNumber"), allow_ai);
  set_control_enabled(find_layout_control(self, "btnDnNumber"), allow_ai);
  set_control_enabled(find_layout_control(self, "btnUpNumber"), allow_ai);
  set_control_enabled(find_layout_control(self, "radAIStrength"), allow_ai);
  set_control_enabled(find_layout_control(self, "chkAdaptiveSpeedControl"),
                      allow_ai);
  set_control_enabled(find_layout_control(self, "inpOppStrength"),
                      allow_manual_str);
  set_control_enabled(find_layout_control(self, "btnDnOppStrength"),
                      allow_manual_str);
  set_control_enabled(find_layout_control(self, "btnUpOppStrength"),
                      allow_manual_str);

  set_control_enabled(find_layout_control(self, "chkDoubleFileRestarts"),
                      c.yellow_flags);
  set_control_enabled(find_layout_control(self, "ddnFixedSetup"),
                      c.fixed_setup);
  set_control_enabled(find_layout_control(self, "lstFixedSetup"),
                      c.fixed_setup);
  set_control_enabled(find_layout_control(self, "ddnHardcoreMode"),
                      c.hardcore_mode);
  set_control_enabled(find_layout_control(self, "lstHardcoreMode"),
                      c.hardcore_mode);

  if (void *lst = find_layout_control(self, "lstPitStopFrequency"))
    menus::set_file_list_selection_00606850(
        lst, nullptr, static_cast<Word>(c.pit_stop_freq));
  if (void *lst = find_layout_control(self, "lstDamage"))
    menus::set_file_list_selection_00606850(
        lst, nullptr, static_cast<Word>(c.damage_level));
  if (void *lst = find_layout_control(self, "lstConditions"))
    menus::set_file_list_selection_00606850(
        lst, nullptr, static_cast<Word>(c.weather_conditions));
  if (void *lst = find_layout_control(self, "lstWindDirection"))
    menus::set_file_list_selection_00606850(
        lst, nullptr, static_cast<Word>(c.wind_direction));
  if (void *lst = find_layout_control(self, "lstHardcoreMode"))
    menus::set_file_list_selection_00606850(
        lst, nullptr, static_cast<Word>(c.hardcore_level));
  if (void *lst = find_layout_control(self, "lstRoster"))
    menus::set_file_list_selection_00606850(
        lst, nullptr, static_cast<Word>(c.roster_idx));
  if (void *lst = find_layout_control(self, "lstFixedSetup"))
    menus::set_file_list_selection_00606850(
        lst, nullptr, static_cast<Word>(c.fixed_setup_idx));
}

// NR2003.exe 004C2930 (invoked by 004C28F0 Enter / 004C2910 focus-lost on
// numeric LayoutTextControls 008D33B8..008D33D0): parse edited numeric text,
// clamp to valid range, persist into 008D3288 + player.ini, and refresh UI.
bool trksel_apply_numeric_input_004c2930(void *ctrl, bool sync_ui) {
  auto &st = g_trksel_state;
  if (!ctrl || !st.active_screen)
    return false;
  if (menus::layout_control_kind_00609e80(ctrl, nullptr) != 4u)
    return false;

  const char *text = nullptr;
  if (field<Word>(ctrl, 0x1c6) != 0u) {
    text = field<const char *>(ctrl, 0x1be);
  }
  if (!text) {
    auto *const vt = field<void *const *>(ctrl, 0);
    if (vt && vt[0x78 / 4]) {
      text = reinterpret_cast<const char *(__fastcall *)(void *, void *)>(
          vt[0x78 / 4])(ctrl, nullptr);
    }
  }

  auto &c = st.cfg;
  const auto clamp_i = [](std::int32_t v, std::int32_t lo, std::int32_t hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
  };
  bool changed = false;
  std::int32_t parsed = 0;
  if (text && std::sscanf(text, "%d", &parsed) == 1) {
    const bool metric = (field<std::int32_t>(cell(0x00895c74u), 0) != 0);
    if (ctrl == st.inp_pract_length) {
      const std::int32_t nv = clamp_i(parsed, 0, 90);
      if (nv != c.pract_length_min) {
        c.pract_length_min = nv;
        changed = true;
      }
    } else if (ctrl == st.inp_warmup_length) {
      const std::int32_t nv = clamp_i(parsed, 0, 60);
      if (nv != c.warmup_length_min) {
        c.warmup_length_min = nv;
        changed = true;
      }
    } else if (ctrl == st.inp_race_length) {
      const std::int32_t nv = clamp_i(parsed, 5, 100);
      if (nv != c.race_length_pct) {
        c.race_length_pct = nv;
        changed = true;
      }
    } else if (ctrl == st.inp_number) {
      const std::int32_t nv = clamp_i(parsed, 0, 42);
      if (nv != c.num_opponents) {
        c.num_opponents = nv;
        changed = true;
      }
    } else if (ctrl == st.inp_opp_strength) {
      const std::int32_t nv = clamp_i(parsed, 70, 110);
      if (nv != c.opp_strength) {
        c.opp_strength = nv;
        changed = true;
      }
    } else if (ctrl == st.inp_temperature) {
      const std::int32_t f_val =
          metric ? static_cast<std::int32_t>(
                       std::lround(static_cast<double>(parsed) * (9.0 / 5.0) +
                                   32.0))
                 : parsed;
      const std::int32_t nv = clamp_i(f_val, 40, 110);
      if (nv != c.temperature_f) {
        c.temperature_f = nv;
        changed = true;
      }
    } else if (ctrl == st.inp_wind_speed) {
      const std::int32_t mph_val =
          metric ? static_cast<std::int32_t>(
                       std::lround(static_cast<double>(parsed) / 1.609344))
                 : parsed;
      const std::int32_t nv = clamp_i(mph_val, 0, 30);
      if (nv != c.wind_speed_mph) {
        c.wind_speed_mph = nv;
        changed = true;
      }
    }
  }
  if (changed)
    trksel_write_config_008d3288(true);
  if (sync_ui)
    trksel_sync_settings_ui(st.active_screen);
  return changed;
}

// NR2003.exe 004C28F0 / 004C2910: LayoutTextControl Enter (+0x1DD) and
// focus-lost (+0x1F9) callback for Track Select numeric inputs.
void __cdecl trksel_numeric_input_commit_004c28f0(void *ctrl) {
  auto &st = g_trksel_state;
  if (!ctrl || !st.active_screen || st.committing_numeric_input)
    return;
  st.committing_numeric_input = true;
  trksel_apply_numeric_input_004c2930(ctrl, true);
  st.committing_numeric_input = false;
}

void trksel_commit_all_numeric_inputs() {
  auto &st = g_trksel_state;
  if (!st.active_screen || st.committing_numeric_input)
    return;
  st.committing_numeric_input = true;
  void *const ctrls[7] = {
      st.inp_pract_length, st.inp_warmup_length, st.inp_race_length,
      st.inp_number,       st.inp_opp_strength,  st.inp_temperature,
      st.inp_wind_speed,
  };
  for (void *ctrl : ctrls) {
    if (ctrl)
      trksel_apply_numeric_input_004c2930(ctrl, false);
  }
  st.committing_numeric_input = false;
}

void trksel_populate_dropdown(void *self, const char *lst_name,
                              const char *const *items, std::size_t count,
                              std::int32_t sel) {
  void *const lst = find_layout_control(self, lst_name);
  if (!lst)
    return;
  menus::clear_file_list_control_006063b0(lst, nullptr);
  for (std::size_t i = 0; i < count; ++i)
    append_ascii_to_file_list(lst, items[i]);
  menus::set_file_list_selection_00606850(lst, nullptr, static_cast<Word>(sel));
}

void trksel_release_artwork_004c28a0() {
  auto &st = g_trksel_state;
  auto *const rm = menus::resource_manager_00611db0();
  if (st.artwork_res) {
    if (rm)
      rm->release_00612950(st.artwork_res);
    st.artwork_res = nullptr;
  }
  if (st.logo_res) {
    if (rm)
      rm->release_00612950(st.logo_res);
    st.logo_res = nullptr;
  }
}

void trksel_apply_options_visibility_004c7de0() {
  auto &st = g_trksel_state;
  set_control_visible(st.all_options, st.show_all_options);
  set_control_visible(st.simple_options, !st.show_all_options);
  set_control_visible(st.btn_show_all, !st.show_all_options);
  set_control_visible(st.btn_hide_all, st.show_all_options);
  set_control_visible(st.grp_track_shot, !st.show_all_options);
}

// NR2003.exe 004C2800 / 004C5CF0 + 00434FB0: load trkshot.stp + trklogo.stp & labels.
void trksel_select_track_004c5cf0(std::int32_t idx, bool save_profile = true) {
  auto &st = g_trksel_state;
  if (idx < 0 || idx >= st.track_count)
    return;
  st.selected_idx = idx;
  const auto &trk = st.tracks[idx];

  // Store selected track directory name into TrackSelectConfig & stock session config at 008D3288.
  std::strncpy(st.cfg.track_dir, trk.dir_name, sizeof(st.cfg.track_dir) - 1);
  st.cfg.track_dir[sizeof(st.cfg.track_dir) - 1] = '\0';
  auto *const cfg_track = reinterpret_cast<char *>(cell(0x008d3288u));
  std::strncpy(cfg_track, trk.dir_name, 0x1fu);
  cfg_track[0x1f] = '\0';

  if (st.lst_trksel)
    menus::set_file_list_selection_00606850(
        st.lst_trksel, nullptr, static_cast<std::uint32_t>(idx));

  trksel_release_artwork_004c28a0();
  if (auto *const rm = menus::resource_manager_00611db0()) {
    char dir_path[MAX_PATH] = {};
    std::snprintf(dir_path, sizeof(dir_path), "tracks\\%s", trk.dir_name);
    st.artwork_res = rm->load_00612160(dir_path, "trkshot.stp");
    st.logo_res = rm->load_00612160(dir_path, "trklogo.stp");
  }

  if (st.stp_artwork) {
    auto *const avt = field<void *const *>(st.stp_artwork, 0);
    if (avt && avt[0x80 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          avt[0x80 / 4])(st.stp_artwork, nullptr, st.artwork_res);
  }
  if (st.stp_logo) {
    auto *const lvt = field<void *const *>(st.stp_logo, 0);
    if (lvt && lvt[0x80 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          lvt[0x80 / 4])(st.stp_logo, nullptr, st.logo_res);
  }

  const char *full = (trk.full_name[0] != '\0') ? trk.full_name : trk.short_name;
  set_label_ascii(st.lbl_full_name, full);
  set_label_ascii(st.shd_full_name, full);

  char line1_ascii[128] = {};
  if (trk.city[0] != '\0' && trk.state[0] != '\0')
    std::snprintf(line1_ascii, sizeof(line1_ascii), "%s, %s", trk.city,
                  trk.state);
  else if (trk.city[0] != '\0')
    std::snprintf(line1_ascii, sizeof(line1_ascii), "%s", trk.city);
  std::uint16_t line1_wide[128] = {};
  for (std::size_t i = 0; i + 1 < 128 && line1_ascii[i] != '\0'; ++i)
    line1_wide[i] = static_cast<std::uint8_t>(line1_ascii[i]);
  set_label_wide(st.lbl_info1, line1_wide);
  set_label_wide(st.shd_info1, line1_wide);

  // NR2003.exe 00595610 + 00434FB0: row +0x100 stores track length in meters.
  // Convert to miles (or km when metric units [00895C74] != 0).
  char line2_ascii[64] = {};
  if (trk.length_meters > 0.0f) {
    const bool metric = (field<std::int32_t>(cell(0x00895c74u), 0) != 0);
    if (metric) {
      std::snprintf(line2_ascii, sizeof(line2_ascii), "%.3f km",
                    static_cast<double>(trk.length_meters) * 0.001);
    } else {
      std::snprintf(line2_ascii, sizeof(line2_ascii), "%.3f miles",
                    static_cast<double>(trk.length_meters) *
                        0.000621371192237334);
    }
  }
  std::uint16_t line2_wide[64] = {};
  for (std::size_t i = 0; i + 1 < 64 && line2_ascii[i] != '\0'; ++i)
    line2_wide[i] = static_cast<std::uint8_t>(line2_ascii[i]);
  set_label_wide(st.lbl_info2, line2_wide);
  set_label_wide(st.shd_info2, line2_wide);

  // Enumerate track setup files (tracks\<dir>\*.sim) for lstFixedSetup.
  if (void *const lst_setup = find_layout_control(st.active_screen, "lstFixedSetup")) {
    st.setup_count = 0;
    menus::clear_file_list_control_006063b0(lst_setup, nullptr);
    char pat[MAX_PATH] = {};
    const char *const home = file_home_directory_005cfd1a();
    if (home && home[0] != '\0')
      std::snprintf(pat, sizeof(pat), "%s\\tracks\\%s\\*.sim", home, trk.dir_name);
    else
      std::snprintf(pat, sizeof(pat), "tracks\\%s\\*.sim", trk.dir_name);
    WIN32_FIND_DATAA fd = {};
    HANDLE h = ::FindFirstFileA(pat, &fd);
    if (h != INVALID_HANDLE_VALUE) {
      do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
          continue;
        if (st.setup_count >= 64)
          break;
        char *const slot = st.setup_files[st.setup_count++];
        std::strncpy(slot, fd.cFileName, 63);
        slot[63] = '\0';
        append_ascii_to_file_list(lst_setup, slot);
      } while (::FindNextFileA(h, &fd));
      ::FindClose(h);
    }
    if (st.setup_count == 0) {
      append_ascii_to_file_list(lst_setup, "fast.cup.sim");
      st.cfg.fixed_setup_idx = 0;
    } else {
      std::int32_t matched = 0;
      if (st.cfg.fixed_setup_name[0] != '\0') {
        for (std::int32_t i = 0; i < st.setup_count; ++i) {
          if (::_stricmp(st.setup_files[i], st.cfg.fixed_setup_name) == 0) {
            matched = i;
            break;
          }
        }
      }
      st.cfg.fixed_setup_idx = matched;
    }
  }

  trksel_write_config_008d3288(true, save_profile);
  trksel_sync_settings_ui(st.active_screen);
}

// NR2003.exe 004D1F00..004D2CB0: Championship Season / Schedule / Event selectors.
struct ChampEventEntry {
  char name[64];
  char track_dir[32];
  std::int32_t laps;
};

struct ChampSeasonState {
  void *lst_season;
  void *lst_schedule;
  void *lst_event;
  char seasons[32][64];
  std::int32_t season_count;
  std::int32_t season_idx;
  char schedules[32][64];
  std::int32_t schedule_count;
  std::int32_t schedule_idx;
  ChampEventEntry events[64];
  std::int32_t event_count;
  std::int32_t event_idx;
  bool has_saved_season;
};

ChampSeasonState g_champ_state = {};

void champ_trim_ascii(char *s) {
  if (!s)
    return;
  if (char *semi = std::strchr(s, ';'))
    *semi = '\0';
  std::size_t len = std::strlen(s);
  while (len > 0 &&
         (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\r' ||
          s[len - 1] == '\n'))
    s[--len] = '\0';
  char *p = s;
  while (*p == ' ' || *p == '\t')
    ++p;
  if (p != s)
    std::memmove(s, p, std::strlen(p) + 1);
}

void champ_select_event_004d2400(std::int32_t idx) {
  auto &cs = g_champ_state;
  if (idx < 0 || idx >= cs.event_count)
    return;
  cs.event_idx = idx;
  if (cs.lst_event)
    menus::set_file_list_selection_00606850(
        cs.lst_event, nullptr, static_cast<Word>(idx));
  const auto &ev = cs.events[idx];
  const auto &tst = g_trksel_state;
  for (std::int32_t i = 0; i < tst.track_count; ++i) {
    if (::_stricmp(tst.tracks[i].dir_name, ev.track_dir) == 0) {
      trksel_select_track_004c5cf0(i);
      break;
    }
  }
}

void champ_load_schedule_004d2200(const char *sched_name) {
  auto &cs = g_champ_state;
  cs.event_count = 0;
  cs.event_idx = -1;
  if (cs.lst_event)
    menus::clear_file_list_control_006063b0(cs.lst_event, nullptr);
  if (!sched_name || sched_name[0] == '\0')
    return;

  const char *home = ::fileGetHomeDir();
  const char *sdir = series_directory_0056c0c0(-1);
  if (!sdir || sdir[0] == '\0')
    sdir = "cup";
  char path[MAX_PATH] = {};
  if (home && home[0] != '\0')
    std::snprintf(path, sizeof(path), "%s\\series\\%s\\%s.ini", home, sdir,
                  sched_name);
  else
    std::snprintf(path, sizeof(path), "series\\%s\\%s.ini", sdir, sched_name);

  HANDLE h = ::CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h != INVALID_HANDLE_VALUE) {
    static char ini_buf[32768];
    DWORD read_bytes = 0;
    if (::ReadFile(h, ini_buf, sizeof(ini_buf) - 1, &read_bytes, nullptr) &&
        read_bytes > 0) {
      ini_buf[read_bytes] = '\0';
      ChampEventEntry cur = {};
      bool in_event = false;
      auto flush_event = [&]() {
        if (in_event && cur.track_dir[0] != '\0' && cs.event_count < 64) {
          if (cur.name[0] == '\0')
            std::strncpy(cur.name, cur.track_dir, sizeof(cur.name) - 1);
          cs.events[cs.event_count++] = cur;
        }
        cur = {};
      };
      char *line = ini_buf;
      while (line && *line != '\0') {
        char *eol = std::strchr(line, '\n');
        if (eol)
          *eol = '\0';
        champ_trim_ascii(line);
        if (line[0] == '[') {
          flush_event();
          in_event = (std::strstr(line, "Event") != nullptr ||
                      std::strstr(line, "event") != nullptr);
        } else if (in_event) {
          if (char *eq = std::strchr(line, '=')) {
            *eq = '\0';
            char *key = line;
            char *val = eq + 1;
            champ_trim_ascii(key);
            champ_trim_ascii(val);
            if (::_stricmp(key, "name") == 0) {
              std::strncpy(cur.name, val, sizeof(cur.name) - 1);
              cur.name[sizeof(cur.name) - 1] = '\0';
            } else if (::_stricmp(key, "trackDirectory") == 0) {
              std::strncpy(cur.track_dir, val, sizeof(cur.track_dir) - 1);
              cur.track_dir[sizeof(cur.track_dir) - 1] = '\0';
            } else if (::_stricmp(key, "numberOfLaps") == 0) {
              cur.laps = static_cast<std::int32_t>(std::strtol(val, nullptr, 10));
            }
          }
        }
        line = eol ? (eol + 1) : nullptr;
      }
      flush_event();
    }
    ::CloseHandle(h);
  }

  if (cs.event_count == 0) {
    // Fallback: list all available tracks so the event selector is never empty.
    const auto &tst = g_trksel_state;
    for (std::int32_t i = 0; i < tst.track_count && cs.event_count < 64; ++i) {
      auto &ev = cs.events[cs.event_count++];
      std::strncpy(ev.name, tst.tracks[i].short_name, sizeof(ev.name) - 1);
      std::strncpy(ev.track_dir, tst.tracks[i].dir_name,
                   sizeof(ev.track_dir) - 1);
      ev.laps = 50;
    }
  }

  if (cs.lst_event) {
    for (std::int32_t i = 0; i < cs.event_count; ++i) {
      char label[96] = {};
      std::snprintf(label, sizeof(label), "%d. %s", i + 1, cs.events[i].name);
      append_ascii_to_file_list(cs.lst_event, label);
    }
  }
  if (cs.event_count > 0)
    champ_select_event_004d2400(0);
}

void champ_init_on_open_004d1f00(void *self) {
  auto &cs = g_champ_state;
  std::memset(&cs, 0, sizeof(cs));
  cs.season_idx = -1;
  cs.schedule_idx = -1;
  cs.event_idx = -1;
  cs.lst_season = find_layout_control(self, "lstSeason");
  cs.lst_schedule = find_layout_control(self, "lstSchedule");
  cs.lst_event = find_layout_control(self, "lstEvent");

  const char *home = ::fileGetHomeDir();
  const char *sdir = series_directory_0056c0c0(-1);
  if (!sdir || sdir[0] == '\0')
    sdir = "cup";

  // Enumerate saved seasons (*.sea) in players\<active_player>\.
  const char *player_dir =
      reinterpret_cast<const char *>(cell(0x00897f3cu));
  char sea_pattern[MAX_PATH] = {};
  if (home && home[0] != '\0' && player_dir && player_dir[0] != '\0')
    std::snprintf(sea_pattern, sizeof(sea_pattern), "%s\\players\\%s\\*.sea",
                  home, player_dir);
  else
    std::snprintf(sea_pattern, sizeof(sea_pattern), "players\\*.sea");
  WIN32_FIND_DATAA fd{};
  HANDLE h = ::FindFirstFileA(sea_pattern, &fd);
  if (h != INVALID_HANDLE_VALUE) {
    do {
      if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
        continue;
      if (cs.season_count >= 32)
        break;
      char *dst = cs.seasons[cs.season_count++];
      std::strncpy(dst, fd.cFileName, 63u);
      dst[63] = '\0';
      if (char *dot = std::strrchr(dst, '.'))
        *dot = '\0';
    } while (::FindNextFileA(h, &fd));
    ::FindClose(h);
  }
  if (cs.season_count > 0) {
    cs.has_saved_season = true;
  } else {
    cs.has_saved_season = false;
    std::strncpy(cs.seasons[cs.season_count++], "2003 Season", 63u);
  }
  if (cs.lst_season) {
    menus::clear_file_list_control_006063b0(cs.lst_season, nullptr);
    for (std::int32_t i = 0; i < cs.season_count; ++i)
      append_ascii_to_file_list(cs.lst_season, cs.seasons[i]);
    cs.season_idx = 0;
    menus::set_file_list_selection_00606850(cs.lst_season, nullptr, 0u);
  }

  // Enumerate schedule .ini files in series\<series>\*.ini.
  char ini_pattern[MAX_PATH] = {};
  if (home && home[0] != '\0')
    std::snprintf(ini_pattern, sizeof(ini_pattern), "%s\\series\\%s\\*.ini",
                  home, sdir);
  else
    std::snprintf(ini_pattern, sizeof(ini_pattern), "series\\%s\\*.ini", sdir);
  h = ::FindFirstFileA(ini_pattern, &fd);
  if (h != INVALID_HANDLE_VALUE) {
    do {
      if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
        continue;
      if (cs.schedule_count >= 32)
        break;
      char *dst = cs.schedules[cs.schedule_count++];
      std::strncpy(dst, fd.cFileName, 63u);
      dst[63] = '\0';
      if (char *dot = std::strrchr(dst, '.'))
        *dot = '\0';
    } while (::FindNextFileA(h, &fd));
    ::FindClose(h);
  }
  if (cs.lst_schedule) {
    menus::clear_file_list_control_006063b0(cs.lst_schedule, nullptr);
    for (std::int32_t i = 0; i < cs.schedule_count; ++i)
      append_ascii_to_file_list(cs.lst_schedule, cs.schedules[i]);
  }
  if (cs.schedule_count > 0) {
    cs.schedule_idx = 0;
    if (cs.lst_schedule)
      menus::set_file_list_selection_00606850(cs.lst_schedule, nullptr, 0u);
    champ_load_schedule_004d2200(cs.schedules[0]);
  } else {
    champ_load_schedule_004d2200(nullptr);
  }
}

void __fastcall champ_ddn_season_004d2500(void *, void *, Word) {
  auto &cs = g_champ_state;
  if (!cs.lst_season)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(cs.lst_season, nullptr);
  if (sel >= 0 && sel < cs.season_count)
    cs.season_idx = sel;
}

void __fastcall champ_ddn_schedule_004d2550(void *, void *, Word) {
  auto &cs = g_champ_state;
  if (!cs.lst_schedule)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(cs.lst_schedule, nullptr);
  if (sel >= 0 && sel < cs.schedule_count) {
    cs.schedule_idx = sel;
    champ_load_schedule_004d2200(cs.schedules[sel]);
  }
}

void __fastcall champ_ddn_event_004d25a0(void *, void *, Word) {
  auto &cs = g_champ_state;
  if (!cs.lst_event)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(cs.lst_event, nullptr);
  if (sel >= 0 && sel < cs.event_count)
    champ_select_event_004d2400(sel);
}

void __fastcall champ_btn_updn_event_004d2600(void *, void *, Word dir) {
  auto &cs = g_champ_state;
  if (cs.event_count <= 0)
    return;
  std::int32_t next = cs.event_idx;
  if (dir == 0u)
    next = (next > 0) ? (next - 1) : (cs.event_count - 1);
  else
    next = (next + 1 < cs.event_count) ? (next + 1) : 0;
  champ_select_event_004d2400(next);
}

// NR2003.exe 004C2D70 / 004C3940 / 004C4160: Track Select onOpen.
Word __fastcall trksel_on_open_004c2d70(void *self, void *) {
  bind_standard_back_button(self);
  auto &st = g_trksel_state;
  std::int32_t mode = 1;
  if (self == cell(0x008d63b0u))
    mode = 0;
  else if (self == cell(0x008d7a68u))
    mode = 2;
  trksel_load_profile_options(mode);
  st.active_screen = self;

  // Start the local offline server/session if not yet active (005709C0).
  trksel_ensure_offline_session_005709c0();

  trksel_release_artwork_004c28a0();
  st.track_count = 0;
  st.selected_idx = -1;

  st.lst_trksel = find_layout_control(self, "lstTrkSel");
  st.stp_artwork = find_layout_control_stamp(self, "stpArtwork");
  st.stp_logo = find_layout_control_stamp(self, "stpLogo");
  st.lbl_full_name = find_layout_control(self, "lblFullTrackName");
  st.shd_full_name = find_layout_control(self, "shdFullTrackName");
  st.lbl_info1 = find_layout_control(self, "lblTrackInfoLine1");
  st.shd_info1 = find_layout_control(self, "shdTrackInfoLine1");
  st.lbl_info2 = find_layout_control(self, "lblTrackInfoLine2");
  st.shd_info2 = find_layout_control(self, "shdTrackInfoLine2");
  st.all_options = find_layout_control(self, "AllOptions");
  st.simple_options = find_layout_control(self, "SimpleOptions");
  st.grp_track_shot = find_layout_control(self, "grpTrackShot");
  st.btn_show_all = find_layout_control(self, "btnShowAllOptions");
  st.btn_hide_all = find_layout_control(self, "btnHideAllOptions");

  // NR2003.exe 004C3F69..004C4050: bind numeric predicate (0x66 -> 00600130)
  // and Enter (+0x1DD) / focus-lost (+0x1F9) commit callbacks on all 7 numeric
  // LayoutTextControls so typed values persist into 008D3288 and player.ini.
  auto bind_numeric_input = [&](const char *name) -> void * {
    void *const ctrl = find_layout_control(self, name);
    if (ctrl && menus::layout_control_kind_00609e80(ctrl, nullptr) == 4u) {
      menus::set_layout_text_control_predicate_00600600(ctrl, nullptr, 0x66u);
      field<void *>(ctrl, 0x1dd) =
          reinterpret_cast<void *>(&trksel_numeric_input_commit_004c28f0);
      field<void *>(ctrl, 0x1f9) =
          reinterpret_cast<void *>(&trksel_numeric_input_commit_004c28f0);
      return ctrl;
    }
    return nullptr;
  };
  st.inp_pract_length = bind_numeric_input("inpPractLength");
  st.inp_warmup_length = bind_numeric_input("inpWarmupLength");
  st.inp_race_length = bind_numeric_input("inpRaceLength");
  st.inp_number = bind_numeric_input("inpNumber");
  st.inp_opp_strength = bind_numeric_input("inpOppStrength");
  st.inp_temperature = bind_numeric_input("inpTemperature");
  st.inp_wind_speed = bind_numeric_input("inpWindSpeed");

  // Populate settings dropdown lists (NR2003.exe 004C4xxx).
  static const char *const kPitFreqItems[] = {"1x", "2x", "3x", "4x"};
  static const char *const kDamageItems[] = {"None", "Moderate", "Realistic"};
  static const char *const kCondItems[] = {"Clear", "Partly Cloudy", "Overcast"};
  static const char *const kWindDirItems[] = {"N", "NE", "E", "SE",
                                              "S", "SW", "W", "NW"};
  static const char *const kHardcoreItems[] = {"No Driving Aids",
                                               "No Aids / Cockpit",
                                               "Full Hardcore"};
  trksel_populate_dropdown(self, "lstPitStopFrequency", kPitFreqItems, 4,
                           st.cfg.pit_stop_freq);
  trksel_populate_dropdown(self, "lstDamage", kDamageItems, 3,
                           st.cfg.damage_level);
  trksel_populate_dropdown(self, "lstConditions", kCondItems, 3,
                           st.cfg.weather_conditions);
  trksel_populate_dropdown(self, "lstWindDirection", kWindDirItems, 8,
                           st.cfg.wind_direction);
  trksel_populate_dropdown(self, "lstHardcoreMode", kHardcoreItems, 3,
                           st.cfg.hardcore_level);

  // Enumerate series\<dir>\cars\*.lst rosters (matching NR2003.exe 004C42C0 / 004990D0).
  {
    st.roster_count = 0;
    void *const lst_roster = find_layout_control(self, "lstRoster");
    if (lst_roster)
      menus::clear_file_list_control_006063b0(lst_roster, nullptr);
    char search_path[512] = {};
    const char *const home = file_home_directory_005cfd1a();
    const char *const root = series_root_0056c020();
    const char *const sdir = series_directory_0056c0c0(-1);
    if (home && root && sdir && sdir[0] != '\0') {
      std::snprintf(search_path, sizeof(search_path), "%s\\%s\\%s\\cars\\*.lst",
                    home, root, sdir);
    } else {
      std::snprintf(search_path, sizeof(search_path), "series\\cup\\cars\\*.lst");
    }
    WIN32_FIND_DATAA fd = {};
    HANDLE h = ::FindFirstFileA(search_path, &fd);
    if (h != INVALID_HANDLE_VALUE) {
      do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
          continue;
        if (st.roster_count >= 64)
          break;
        char *const slot = st.roster_files[st.roster_count++];
        std::strncpy(slot, fd.cFileName, 63);
        slot[63] = '\0';
        char display[64] = {};
        std::strncpy(display, slot, 63);
        display[63] = '\0';
        if (char *dot = std::strrchr(display, '.')) {
          if (::_stricmp(dot, ".lst") == 0)
            *dot = '\0';
        }
        if (lst_roster)
          append_ascii_to_file_list(lst_roster, display);
      } while (::FindNextFileA(h, &fd));
      ::FindClose(h);
    }
    if (st.roster_count == 0) {
      if (lst_roster)
        append_ascii_to_file_list(lst_roster, "Active Roster");
      st.cfg.roster_idx = 0;
    } else {
      std::int32_t matched = 0;
      if (st.cfg.roster_name[0] != '\0') {
        for (std::int32_t i = 0; i < st.roster_count; ++i) {
          if (::_stricmp(st.roster_files[i], st.cfg.roster_name) == 0) {
            matched = i;
            break;
          }
        }
      }
      st.cfg.roster_idx = matched;
      std::strncpy(st.cfg.roster_name, st.roster_files[matched],
                   sizeof(st.cfg.roster_name) - 1);
      st.cfg.roster_name[sizeof(st.cfg.roster_name) - 1] = '\0';
    }
    if (lst_roster)
      menus::set_file_list_selection_00606850(
          lst_roster, nullptr, static_cast<Word>(st.cfg.roster_idx));
  }

  // Enumerate all tracks from configuration_track_rows_00d8c450 (stride 0x120).
  const std::int32_t count = configuration_track_count_005954c0();
  for (std::int32_t i = 0;
       i < count && st.track_count < static_cast<std::int32_t>(kMaxTracks);
       ++i) {
    const std::uint8_t *row = configuration_track_name_00595520(i);
    if (!row || row[0] == 0)
      continue;
    auto &entry = st.tracks[st.track_count++];
    entry.config_index = i;
    std::strncpy(entry.dir_name, reinterpret_cast<const char *>(row + 0x00),
                 sizeof(entry.dir_name) - 1);
    entry.dir_name[sizeof(entry.dir_name) - 1] = '\0';
    const char *sn = reinterpret_cast<const char *>(row + 0x20);
    std::strncpy(entry.short_name, (sn[0] != '\0') ? sn : entry.dir_name,
                 sizeof(entry.short_name) - 1);
    entry.short_name[sizeof(entry.short_name) - 1] = '\0';
    std::strncpy(entry.full_name, reinterpret_cast<const char *>(row + 0x40),
                 sizeof(entry.full_name) - 1);
    entry.full_name[sizeof(entry.full_name) - 1] = '\0';
    std::strncpy(entry.city, reinterpret_cast<const char *>(row + 0x80),
                 sizeof(entry.city) - 1);
    entry.city[sizeof(entry.city) - 1] = '\0';
    std::strncpy(entry.state, reinterpret_cast<const char *>(row + 0xc0),
                 sizeof(entry.state) - 1);
    entry.state[sizeof(entry.state) - 1] = '\0';
    std::memcpy(&entry.length_meters, row + 0x100, sizeof(float));
  }

  std::sort(st.tracks, st.tracks + st.track_count,
            [](const TrackEntry &a, const TrackEntry &b) {
              return ::_stricmp(a.short_name, b.short_name) < 0;
            });

  if (st.lst_trksel) {
    menus::clear_file_list_control_006063b0(st.lst_trksel, nullptr);
    for (std::int32_t i = 0; i < st.track_count; ++i)
      append_ascii_to_file_list(st.lst_trksel, st.tracks[i].short_name);
  }

  trksel_apply_options_visibility_004c7de0();
  trksel_sync_settings_ui(self);

  const char *prev_track =
      (st.cfg.track_dir[0] != '\0')
          ? st.cfg.track_dir
          : reinterpret_cast<const char *>(cell(0x008d3288u));
  std::int32_t match = 0;
  if (prev_track && prev_track[0] != '\0') {
    for (std::int32_t i = 0; i < st.track_count; ++i) {
      if (::_stricmp(st.tracks[i].dir_name, prev_track) == 0) {
        match = i;
        break;
      }
    }
  }
  if (st.track_count > 0)
    trksel_select_track_004c5cf0(match, false);

  if (st.cfg.mode == 2)
    champ_init_on_open_004d1f00(self);

  // Stock NR2003.exe 004C38DC: btnContinue is the sole green proceed button in
  // trksel_single.lyt / trksel_test.lyt / trksel_champ.lyt; always keep visible.
  if (void *const btn_cont = find_layout_control(self, "btnContinue"))
    set_control_visible(btn_cont, true);
  if (void *const btn_adv = find_layout_control(self, "btnAdvance"))
    set_control_visible(btn_adv, true);
  return 1u;
}

// NR2003.exe 004C2E60: Track Select onClose.
Word __fastcall trksel_on_close_004c2e60(void *, void *) {
  trksel_commit_all_numeric_inputs();
  if (task_update_available_005f8da0(cell(0x00c6fac4u))) {
    field<std::int32_t>(cell(0x00c6f904u), 0) = -1;
    field<std::int32_t>(cell(0x00c6f908u), 0) = 0;
    submit_task_update_005f8e20(cell(0x00c6fac4u));
  }
  auto &st = g_trksel_state;
  void *const num_ctrls[7] = {
      st.inp_pract_length, st.inp_warmup_length, st.inp_race_length,
      st.inp_number,       st.inp_opp_strength,  st.inp_temperature,
      st.inp_wind_speed,
  };
  for (void *ctrl : num_ctrls) {
    if (ctrl) {
      field<void *>(ctrl, 0x1dd) = nullptr;
      field<void *>(ctrl, 0x1f9) = nullptr;
    }
  }
  st.inp_pract_length = nullptr;
  st.inp_warmup_length = nullptr;
  st.inp_race_length = nullptr;
  st.inp_number = nullptr;
  st.inp_opp_strength = nullptr;
  st.inp_temperature = nullptr;
  st.inp_wind_speed = nullptr;
  if (st.stp_artwork) {
    auto *const avt = field<void *const *>(st.stp_artwork, 0);
    if (avt && avt[0x80 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          avt[0x80 / 4])(st.stp_artwork, nullptr, nullptr);
  }
  if (st.stp_logo) {
    auto *const lvt = field<void *const *>(st.stp_logo, 0);
    if (lvt && lvt[0x80 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          lvt[0x80 / 4])(st.stp_logo, nullptr, nullptr);
  }
  trksel_release_artwork_004c28a0();
  if (st.lst_trksel)
    menus::clear_file_list_control_006063b0(st.lst_trksel, nullptr);
  st.active_screen = nullptr;
  st.lst_trksel = nullptr;
  st.stp_artwork = nullptr;
  st.stp_logo = nullptr;
  st.lbl_full_name = nullptr;
  st.shd_full_name = nullptr;
  st.lbl_info1 = nullptr;
  st.shd_info1 = nullptr;
  st.lbl_info2 = nullptr;
  st.shd_info2 = nullptr;
  st.all_options = nullptr;
  st.simple_options = nullptr;
  st.grp_track_shot = nullptr;
  st.btn_show_all = nullptr;
  st.btn_hide_all = nullptr;
  return 0u;
}

// NR2003.exe 004C7830 (kind=4, ret 4): ddnTrkSel selection changed.
void __fastcall trksel_ddn_trksel_004c7830(void *, void *, Word) {
  auto &st = g_trksel_state;
  if (!st.lst_trksel)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(st.lst_trksel, nullptr);
  if (sel >= 0 && sel < st.track_count && sel != st.selected_idx)
    trksel_select_track_004c5cf0(sel);
}

// NR2003.exe 004C7AD0 (kind=3, ret 4): btnDnTrkSel (0) / btnUpTrkSel (1).
void __fastcall trksel_btn_updn_trksel_004c7ad0(void *, void *, Word dir) {
  auto &st = g_trksel_state;
  if (st.track_count <= 0)
    return;
  const std::int32_t n = st.track_count;
  std::int32_t next = st.selected_idx;
  if (dir == 0u)
    next = (next <= 0) ? (n - 1) : (next - 1);
  else
    next = (next + 1 >= n) ? 0 : (next + 1);
  trksel_select_track_004c5cf0(next);
}

// NR2003.exe 004C7EC0 / 004C7EE0: toggle AllOptions vs SimpleOptions.
void __fastcall trksel_show_all_004c7ec0(void *, void *) {
  g_trksel_state.show_all_options = true;
  trksel_apply_options_visibility_004c7de0();
  trksel_save_profile_options();
}

void __fastcall trksel_hide_all_004c7ee0(void *, void *) {
  g_trksel_state.show_all_options = false;
  trksel_apply_options_visibility_004c7de0();
  trksel_save_profile_options();
}

// NR2003.exe 004C7F00..004C92A0: Track Select settings control handlers.
void __fastcall trksel_chk_quick_race_004c7f00(void *self, void *, Word val) {
  g_trksel_state.cfg.quick_race = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_btn_pract_length_004c7f80(void *self, void *, Word dir) {
  auto &v = g_trksel_state.cfg.pract_length_min;
  if (dir == 0u)
    v = (v >= 5) ? (v - 5) : 0;
  else if (dir == 1u)
    v = (v + 5 <= 90) ? (v + 5) : 90;
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_btn_warmup_length_004c80c0(void *self, void *,
                                                  Word dir) {
  auto &v = g_trksel_state.cfg.warmup_length_min;
  if (dir == 0u)
    v = (v >= 5) ? (v - 5) : 0;
  else if (dir == 1u)
    v = (v + 5 <= 60) ? (v + 5) : 60;
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_btn_race_length_004c8210(void *self, void *, Word dir) {
  auto &v = g_trksel_state.cfg.race_length_pct;
  if (dir == 0u)
    v = (v >= 10) ? (v - 5) : 5;
  else if (dir == 1u)
    v = (v + 5 <= 100) ? (v + 5) : 100;
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_ddn_pit_stop_freq_004c8330(void *self, void *, Word) {
  if (void *lst = find_layout_control(self, "lstPitStopFrequency")) {
    const std::int32_t sel =
        menus::file_list_child_selection_00606840(lst, nullptr);
    if (sel >= 0 && sel <= 3)
      g_trksel_state.cfg.pit_stop_freq = sel;
  }
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_chk_comp_opponents_004c8410(void *self, void *,
                                                   Word val) {
  g_trksel_state.cfg.comp_opponents = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_ddn_roster_004c8550(void *self, void *, Word) {
  auto &st = g_trksel_state;
  if (void *lst = find_layout_control(self, "lstRoster")) {
    const std::int32_t sel =
        menus::file_list_child_selection_00606840(lst, nullptr);
    if (sel >= 0)
      st.cfg.roster_idx = sel;
  }
  if (st.roster_count > 0 && st.cfg.roster_idx >= 0 &&
      st.cfg.roster_idx < st.roster_count) {
    std::strncpy(st.cfg.roster_name, st.roster_files[st.cfg.roster_idx],
                 sizeof(st.cfg.roster_name) - 1);
    st.cfg.roster_name[sizeof(st.cfg.roster_name) - 1] = '\0';
    load_series_cars_0056c230(2, st.roster_files[st.cfg.roster_idx], 3u);
  }
  trksel_write_config_008d3288(true);
}

void __fastcall trksel_btn_number_004c86e0(void *self, void *, Word dir) {
  auto &v = g_trksel_state.cfg.num_opponents;
  if (dir == 0u)
    v = (v > 0) ? (v - 1) : 0;
  else if (dir == 1u)
    v = (v < 42) ? (v + 1) : 42;
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_btn_opp_strength_004c8820(void *self, void *, Word dir) {
  auto &v = g_trksel_state.cfg.opp_strength;
  if (dir == 0u)
    v = (v > 70) ? (v - 1) : 70;
  else if (dir == 1u)
    v = (v < 110) ? (v + 1) : 110;
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_chk_adaptive_speed_004c8900(void *self, void *,
                                                   Word val) {
  g_trksel_state.cfg.adaptive_speed = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_rad_ai_strength_004c8970(void *self, void *, Word val) {
  g_trksel_state.cfg.ai_strength_mode = (val != 0u) ? 1 : 0;
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_chk_full_pace_lap_004c89e0(void *self, void *,
                                                  Word val) {
  g_trksel_state.cfg.full_pace_lap = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_chk_yellow_flags_004c8aa0(void *self, void *, Word val) {
  g_trksel_state.cfg.yellow_flags = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_chk_double_file_004c8b10(void *self, void *, Word val) {
  g_trksel_state.cfg.double_file_restarts = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_chk_fixed_setup_004c8b80(void *self, void *, Word val) {
  g_trksel_state.cfg.fixed_setup = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_ddn_fixed_setup_004c8c20(void *self, void *, Word) {
  auto &st = g_trksel_state;
  if (void *lst = find_layout_control(self, "lstFixedSetup")) {
    const std::int32_t sel =
        menus::file_list_child_selection_00606840(lst, nullptr);
    if (sel >= 0)
      st.cfg.fixed_setup_idx = sel;
  }
  if (st.setup_count > 0 && st.cfg.fixed_setup_idx >= 0 &&
      st.cfg.fixed_setup_idx < st.setup_count) {
    std::strncpy(st.cfg.fixed_setup_name, st.setup_files[st.cfg.fixed_setup_idx],
                 sizeof(st.cfg.fixed_setup_name) - 1);
    st.cfg.fixed_setup_name[sizeof(st.cfg.fixed_setup_name) - 1] = '\0';
  }
  trksel_write_config_008d3288(true);
}

void __fastcall trksel_rad_driving_mode_004c8d00(void *self, void *, Word val) {
  g_trksel_state.cfg.driving_mode = (val != 0u) ? 1 : 0;
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_ddn_damage_004c8d70(void *self, void *, Word) {
  if (void *lst = find_layout_control(self, "lstDamage")) {
    const std::int32_t sel =
        menus::file_list_child_selection_00606840(lst, nullptr);
    if (sel >= 0 && sel <= 2)
      g_trksel_state.cfg.damage_level = sel;
  }
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_chk_mech_failures_004c8e50(void *self, void *,
                                                  Word val) {
  g_trksel_state.cfg.mech_failures = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_chk_hardcore_mode_004c8ec0(void *self, void *,
                                                  Word val) {
  g_trksel_state.cfg.hardcore_mode = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_ddn_hardcore_mode_004c8f80(void *self, void *, Word) {
  if (void *lst = find_layout_control(self, "lstHardcoreMode")) {
    const std::int32_t sel =
        menus::file_list_child_selection_00606840(lst, nullptr);
    if (sel >= 0 && sel <= 2)
      g_trksel_state.cfg.hardcore_level = sel;
  }
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_chk_dynamic_weather_004c9090(void *self, void *,
                                                    Word val) {
  g_trksel_state.cfg.dynamic_weather = (val != 0u);
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_ddn_conditions_004c90f0(void *self, void *, Word) {
  if (void *lst = find_layout_control(self, "lstConditions")) {
    const std::int32_t sel =
        menus::file_list_child_selection_00606840(lst, nullptr);
    if (sel >= 0 && sel <= 2)
      g_trksel_state.cfg.weather_conditions = sel;
  }
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_btn_temperature_004c9150(void *self, void *, Word dir) {
  auto &v = g_trksel_state.cfg.temperature_f;
  if (dir == 0u)
    v = (v > 40) ? (v - 1) : 40;
  else if (dir == 1u)
    v = (v < 110) ? (v + 1) : 110;
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_ddn_wind_direction_004c9230(void *self, void *, Word) {
  if (void *lst = find_layout_control(self, "lstWindDirection")) {
    const std::int32_t sel =
        menus::file_list_child_selection_00606840(lst, nullptr);
    if (sel >= 0 && sel <= 7)
      g_trksel_state.cfg.wind_direction = sel;
  }
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

void __fastcall trksel_btn_wind_speed_004c92a0(void *self, void *, Word dir) {
  auto &v = g_trksel_state.cfg.wind_speed_mph;
  if (dir == 0u)
    v = (v > 0) ? (v - 1) : 0;
  else if (dir == 1u)
    v = (v < 30) ? (v + 1) : 30;
  trksel_write_config_008d3288(true);
  trksel_sync_settings_ui(self);
}

// NR2003.exe 004C7670 / 005709C0 / 005712D0 / 00571320:
// Ensure offline server is started, build 0xAD-byte track/session config,
// queue cmd 88 + cmd 89 (flushed as soon as background reaches phase 3),
// and open weekend.win.
void __fastcall trksel_continue_handler(void *, void *) {
  trksel_commit_all_numeric_inputs();
  auto &st = g_trksel_state;
  if (st.roster_count > 0 && st.cfg.roster_idx >= 0 &&
      st.cfg.roster_idx < st.roster_count) {
    load_series_cars_0056c230(2, st.roster_files[st.cfg.roster_idx], 3u);
  } else {
    load_series_cars_0056c230(2, nullptr, 3u);
  }
  trksel_ensure_offline_session_005709c0();

  if (st.selected_idx >= 0 && st.selected_idx < st.track_count) {
    trksel_write_config_008d3288(false, true);

    // Seed weekend session count at 0x0097799F so weekend.win displays the
    // exact active session bar immediately upon opening.
    field<std::int32_t>(cell(0x0097799fu), 0) =
        trksel_compute_session_count(st.cfg);

    st.pending_config_submit = true;
    st.pending_session_launch = true;
    trksel_flush_pending_session_launch();
  } else {
    trksel_save_profile_options();
  }
  auto *const weekend = cell(0x0097b118u);
  menus::push_application_view_005fafa0(weekend, nullptr);
}

// ===========================================================================
// Weekend Screen (weekend.win, 0097B118, stock 004DE380..004DF250)
// ===========================================================================

struct WeekendPortalViewer {
  const void *const *vtable;
  void *camera;
  std::int32_t last_tick;
  float cam_angle;
  float chopper_pos[3];
  float chopper_vel[3];
  bool chopper_valid;
};

struct WeekendTrackIniInfo {
  char loaded_dir[64];
  char track_name[96];
  char length_n_type[96];
  char misc_info[4][96];
  std::int32_t default_event_laps;
  float pit_speed_mph;
  float record_lap_time;
  char record_holder[96];
};

struct WeekendScreenState {
  void *grp_tech_report;
  void *grp_sessions[4];
  void *grp_info_pg1;
  void *grp_info_pg2;
  void *grp_lap_times;
  void *grp_standings;
  void *grp_entrants;
  void *tab_modular;
  void *btn_page_left;
  void *btn_page_right;
  void *tbl_lap_times;
  void *tbl_results;
  void *tbl_entrants;
  void *scroll_lap_times;
  void *scroll_results;
  void *sli_entrants;
  void *stp_track_art;
  void *stp_track_map;
  void *track_art_res;
  void *track_map_res;
  WeekendTrackIniInfo track_info;
  void *session_progress;
  void *session_progress_size;
  void *gfx_portal;
  void *lst_camera_name;
  void *lst_camera_focus;
  WeekendPortalViewer portal_viewer;
  std::int32_t progress_rect[4];
  bool has_progress_rect;
  std::int32_t displayed_session_count;
  std::int32_t current_session_idx;
  std::int32_t pending_session_jump;
  std::int32_t pending_session_adv;
  std::int32_t session_start_tick;
  std::int32_t active_tab;
  std::int32_t tab_page[4];
  std::int32_t standings_sort_col;
  bool laps_show_speed;
  std::int32_t cam_mode;
  std::int32_t focus_car_idx;
  std::int32_t focus_car_slots[48];
  std::int32_t focus_car_count;
  std::uint64_t active_driver_mask;
  std::int32_t replay_rate;
  bool replay_live;
  bool replay_cut_open;
  bool time_accelerated;
  bool session_paused;
  bool tech_report_visible;
};

WeekendScreenState g_weekend_state = {};

constexpr std::int32_t kWeekendCameraCount = 9;
const char *const kWeekendCameraNames[kWeekendCameraCount] = {
    "TV1", "TV2", "Chase", "Far Chase", "Cockpit", "Roof", "Nose",
    "Track Orbit", "Pit Lane 1",
};
constexpr std::int32_t kWeekendCameraStockKinds[kWeekendCameraCount] = {
    19, // TV1
    20, // TV2
    4,  // Chase
    5,  // Far Chase
    1,  // Cockpit
    13, // Roof (Roll Bar)
    10, // Nose
    16, // Track Orbit (Chopper)
    17, // Pit Lane 1
};

void weekend_portal_render_004df300_impl(WeekendPortalViewer *vp,
                                         const std::int32_t *origin,
                                         const std::int32_t *portal_rect) {
  if (!vp || !vp->camera || !origin || !portal_rect)
    return;
  const std::int32_t vx = origin[0] + portal_rect[0];
  const std::int32_t vy = origin[1] + portal_rect[1];
  const std::int32_t vw = (portal_rect[2] - portal_rect[0]) + 1;
  const std::int32_t vh = (portal_rect[3] - portal_rect[1]) + 1;
  if (vw <= 0 || vh <= 0)
    return;

  // Main live track scene is camera_cell(0x00C5B2F0) = 0x00C5B2F0 + 0xF90 = 0x00C5C280.
  void *live_scene = field<void *>(cell(0x00c5c280u), 0);
  if (!live_scene)
    live_scene = field<void *>(cell(0x00c72160u), 0);
  if (!live_scene)
    return;

  // NR2003.exe 005725C0..00572638: initialize sun InfiniteLight at 0x00C72164
  // (0x00C711D4 + 0xF90) with 0..1 diffuse/ambient + day mode on live_scene.
  if (void *const sun = field<void *>(cell(0x00c72164u), 0)) {
    auto *const lvt = field<void *const *>(sun, 0);
    const float diffuse[3] = {1.0f, 1.0f, 1.0f};
    const float ambient[3] = {0.45f, 0.45f, 0.48f};
    if (lvt && lvt[0x08 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          lvt[0x08 / 4])(sun, nullptr, 0.35f, 0.55f, -0.76f);
    if (lvt && lvt[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
          lvt[0x0c / 4])(sun, nullptr, diffuse);
    if (lvt && lvt[0x10 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
          lvt[0x10 / 4])(sun, nullptr, ambient);
  }

  constexpr float kDeg2Rad = 0.017453292f;
  const std::int32_t now_tick = network::interrupt_count_005f7cd0();
  std::int32_t dt_ms = now_tick - vp->last_tick;
  if (dt_ms < 0 || dt_ms > 200)
    dt_ms = 16;
  vp->last_tick = now_tick;

  auto &wst = g_weekend_state;

  const bool replay_active =
      (core::game_background_phase_0055a5a0() == 1) ||
      ((nr::physics::check_default_model_00502460() & 0xff) != 0);
  std::int32_t focus_slot = -1;
  if (wst.focus_car_idx >= 0 && wst.focus_car_idx < wst.focus_car_count)
    focus_slot = wst.focus_car_slots[wst.focus_car_idx];
  const std::int32_t mode =
      (wst.cam_mode >= 0 && wst.cam_mode < kWeekendCameraCount) ? wst.cam_mode
                                                                : 0;
  std::int32_t stock_kind = kWeekendCameraStockKinds[mode];
  // In Driving Lesson mode (0x00B715C4 == 1), follow the lesson tape's scripted
  // camera kind and focus car stored in recording_transition_00503470().
  if (replay_active && field<Word>(cell(0x00b715c4u), 0) == 1u) {
    if (auto *const tr = network::recording_transition_00503470()) {
      const auto tr_kind = field<std::int32_t>(tr, 4);
      if (tr_kind > 0)
        stock_kind = tr_kind;
      if (auto *const cur_mdl = field<std::uint8_t *>(tr, 0x0c)) {
        const auto mdl_slot = field<std::int32_t>(cur_mdl, 0x5b2);
        if (mdl_slot >= 0 && mdl_slot < 48)
          focus_slot = mdl_slot;
      }
    }
  }
  const float dt_sec = static_cast<float>(dt_ms) * 0.001f;

  // Shared stock NR2003 camera evaluator (00567E10 / 00569B10 / 00587D20):
  // automatically falls back to Pit Lane 1 (0x00C57378) when the focused car
  // is not yet spawned on track, and tracks the car once it spawns in.
  if (replay_active)
    nr2003::core::begin_replay_render_pose_frame_0055bfd0();
  else
    nr2003::core::begin_render_pose_frame_0055bfd0();

  nr2003::core::StockCameraPose pose{};
  nr2003::core::evaluate_stock_camera_pose(
      stock_kind, focus_slot, replay_active, &pose, vp->chopper_pos,
      vp->chopper_vel, &vp->chopper_valid, dt_sec);

  auto *const cvt = field<void *const *>(vp->camera, 0);
  if (!cvt) {
    nr2003::core::end_render_pose_frame_0055bfd0();
    return;
  }
  const auto float_bits = [](float v) {
    Word bits = 0u;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
  };
  std::int32_t draw_ahead_pct =
      trksel_profile_read<std::int32_t>(0x0089574cu, 50);
  if (draw_ahead_pct < 0)
    draw_ahead_pct = 0;
  if (draw_ahead_pct > 100)
    draw_ahead_pct = 100;
  const float far_plane =
      240.0f + (static_cast<float>(draw_ahead_pct) * 0.01f) * 2000.0f;

  if (cvt[0x18 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                        std::int32_t, std::int32_t,
                                        std::int32_t)>(cvt[0x18 / 4])(
        vp->camera, nullptr, vx, vy, vw, vh);
  if (cvt[0x08 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
        cvt[0x08 / 4])(vp->camera, nullptr, pose.x, pose.y, pose.z);
  // Stock NR2003.exe 00587E49..00587E6D: set orientation quaternion via
  // vtable[+0x10] (w, x, y, z) — vtable[+0x0C] Euler is a no-op in rendserv.
  if (cvt[0x10 / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, Word, Word, Word,
                                        Word)>(cvt[0x10 / 4])(
        vp->camera, nullptr, float_bits(pose.qw), float_bits(pose.qx),
        float_bits(pose.qy), float_bits(pose.qz));
  } else if (cvt[0x0c / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
        cvt[0x0c / 4])(vp->camera, nullptr, pose.yaw, pose.pitch, pose.roll);
  }
  if (cvt[0x1c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
        cvt[0x1c / 4])(vp->camera, nullptr, pose.fov_rad);
  if (cvt[0x28 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
        cvt[0x28 / 4])(vp->camera, nullptr, pose.shift_x, pose.shift_y);
  if (cvt[0x20 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
        cvt[0x20 / 4])(vp->camera, nullptr, 1.0f);
  if (cvt[0x24 / 4]) {
    // Stock NR2003.exe 00587F1B..00587F8E: scale near/far clip planes by
    // telephoto zoom = tan(0.68062828 rad) / tan(fov_rad * 0.5), clamped to
    // <= 3.0f (near) and <= 5.0f (far). Prevents Z-buffer precision loss and
    // far-plane clipping of Z-fail shadow volume back caps on zoomed TV1/TV2
    // cameras in weekend.lyt gfxPortal.
    const float half_tan = std::tan(pose.fov_rad * 0.5f);
    const float zoom =
        (half_tan > 1e-4f) ? (std::tan(0.6806282813137551f) / half_tan) : 1.0f;
    const float near_zoom = (zoom > 3.0f) ? 3.0f : zoom;
    const float far_zoom = (zoom > 5.0f) ? 5.0f : zoom;
    reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
        cvt[0x24 / 4])(vp->camera, nullptr, pose.near_plane * near_zoom,
                       far_plane * far_zoom);
  }
  if (cvt[0x38 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, Word)>(
        cvt[0x38 / 4])(vp->camera, nullptr, 0u);

  // Stock 0058911D -> 005D3A40: reconcile deferred track/scene textures (+0xFC)
  // before drawing live_scene so every active texture is uploaded to D3D8.
  if (void *const r = menus::renderer_00f5e874) {
    auto *const rvt = field<void *const *>(r, 0);
    if (rvt && rvt[0xfc / 4])
      reinterpret_cast<Word(__fastcall *)(void *, void *, void *, std::uint8_t)>(
          rvt[0xfc / 4])(r, nullptr, live_scene, 0);
  }
  auto *const svt = field<void *const *>(live_scene, 0);
  if (svt && svt[0x90 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, Word)>(
        svt[0x90 / 4])(live_scene, nullptr, 0u);
  if (svt && svt[0x18 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float,
                                        float)>(svt[0x18 / 4])(
        live_scene, nullptr, 0.0f, 0.0f, 0.0f, 0.0f);
  nr2003::core::update_track_scene_switches_00588c00();
  void *attached_cars[48] = {};
  void *cockpit_drv = nullptr;
  const std::int32_t attached_car_count =
      nr2003::core::attach_active_cars_to_scene_00588450(
          live_scene, pose.is_cockpit ? pose.resolved_car_idx : -1,
          attached_cars, 48, &cockpit_drv);
  void *attached_pit_crews[48 * 11] = {};
  const std::int32_t attached_pit_crew_count =
      nr2003::core::attach_active_pit_crews_to_scene_00588dc0(
          live_scene, attached_pit_crews, 48 * 11);
  nr2003::core::end_render_pose_frame_0055bfd0();
  nr2003::network::build_primary_particle_render_lists_00582690();
  nr2003::network::submit_primary_particle_lists_00582f80(live_scene);
  void *attached_debris[32] = {};
  const std::int32_t attached_debris_count =
      nr2003::network::attach_debris_to_scene_00585b90(live_scene,
                                                       attached_debris, 32);
  if (cockpit_drv && svt && svt[0x18 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, void *, float, float,
                                        float)>(svt[0x18 / 4])(
        live_scene, nullptr, cockpit_drv, 0.05f, 0.1f, 1.6f);
  if (svt && svt[0x0c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
        svt[0x0c / 4])(live_scene, nullptr, vp->camera);
  if (cockpit_drv && svt && svt[0x18 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float,
                                        float)>(svt[0x18 / 4])(
        live_scene, nullptr, 0.0f, 0.0f, 0.0f, 0.0f);
  nr2003::network::detach_debris_from_scene(live_scene, attached_debris,
                                            attached_debris_count);
  nr2003::core::detach_active_pit_crews_from_scene_0058914b(
      live_scene, attached_pit_crews, attached_pit_crew_count);
  nr2003::core::detach_active_cars_from_scene_005891d7(
      live_scene, attached_cars, attached_car_count);
}

void __fastcall weekend_portal_render_004df300(
    WeekendPortalViewer *vp, void *, const std::int32_t *origin,
    const std::int32_t *portal_rect, void *) {
  weekend_portal_render_004df300_impl(vp, origin, portal_rect);
}

// LayoutEmptySprite (006139E0) calls vtable[0] with 3 stack args (ret 0x0C);
// slot 1 is the scalar deleting destructor (ret 4), matching 006EE48C.
const void *const weekend_portal_vtable[2] = {
    reinterpret_cast<const void *>(&weekend_portal_render_004df300),
    reinterpret_cast<const void *>(&vtbl_ret4),
};

void weekend_format_car_number(char *out, std::size_t cap,
                               std::uint32_t encoded,
                               std::int32_t fallback_slot) {
  if (encoded < 1000u)
    std::snprintf(out, cap, "%u", encoded);
  else if (encoded < 2000u)
    std::snprintf(out, cap, "%01u", encoded % 1000u);
  else if (encoded < 3000u)
    std::snprintf(out, cap, "%02u", encoded % 1000u);
  else if (encoded < 4000u)
    std::snprintf(out, cap, "%03u", encoded % 1000u);
  else
    std::snprintf(out, cap, "%d", fallback_slot + 1);
}

void weekend_format_driver_name(char *out, std::size_t cap,
                                const std::uint8_t *row, std::int32_t slot,
                                bool is_player) {
  const char *const first = reinterpret_cast<const char *>(row + 0x07);
  const char *const last = reinterpret_cast<const char *>(row + 0x17);
  const char *const alt = reinterpret_cast<const char *>(row + 0x2b);
  if (alt[0] != '\0')
    std::snprintf(out, cap, "%.47s", alt);
  else if (first[0] != '\0' && last[0] != '\0')
    std::snprintf(out, cap, "%.15s %.19s", first, last);
  else if (first[0] != '\0')
    std::snprintf(out, cap, "%.15s", first);
  else if (last[0] != '\0')
    std::snprintf(out, cap, "%.19s", last);
  else if (is_player)
    std::snprintf(out, cap, "Player");
  else
    std::snprintf(out, cap, "Driver #%d", slot + 1);
}

std::uint64_t weekend_compute_active_driver_mask() {
  const auto *const records =
      static_cast<const std::uint8_t *>(cell(0x00c72730u));
  std::uint64_t mask = 0u;
  for (std::int32_t i = 0; i < 48; ++i) {
    const std::uint8_t *const row =
        records + static_cast<std::size_t>(i) * 0xceu;
    if (row[0x00] != 0u && row[0xb4] != 0u)
      mask |= (std::uint64_t{1} << i);
  }
  return mask;
}

void weekend_populate_camera_and_focus_lists(void *self) {
  auto &wst = g_weekend_state;
  wst.lst_camera_name = find_layout_control(self, "lstcameraName");
  wst.lst_camera_focus = find_layout_control(self, "lstcameraFocus");

  if (wst.lst_camera_name) {
    menus::clear_file_list_control_006063b0(wst.lst_camera_name, nullptr);
    for (std::int32_t i = 0; i < kWeekendCameraCount; ++i)
      append_ascii_to_file_list(wst.lst_camera_name, kWeekendCameraNames[i]);
    if (wst.cam_mode < 0 || wst.cam_mode >= kWeekendCameraCount)
      wst.cam_mode = 0;
    menus::set_file_list_selection_00606850(wst.lst_camera_name, nullptr,
                                            static_cast<Word>(wst.cam_mode));
  }

  const std::int32_t prev_slot =
      (wst.focus_car_idx >= 0 && wst.focus_car_idx < wst.focus_car_count)
          ? wst.focus_car_slots[wst.focus_car_idx]
          : -1;
  wst.focus_car_count = 0;
  if (wst.lst_camera_focus)
    menus::clear_file_list_control_006063b0(wst.lst_camera_focus, nullptr);

  const std::int32_t player_slot = selected_server_model_0055ab00();
  const auto *const records =
      static_cast<const std::uint8_t *>(cell(0x00c72730u));
  std::uint64_t active_mask = 0u;
  for (std::int32_t i = 0; i < 48 && wst.focus_car_count < 48; ++i) {
    const std::uint8_t *const row =
        records + static_cast<std::size_t>(i) * 0xceu;
    if (row[0x00] == 0u || row[0xb4] == 0u)
      continue;
    active_mask |= (std::uint64_t{1} << i);
    std::uint32_t encoded_num = 0xffffffffu;
    std::memcpy(&encoded_num, row + 0xa3, sizeof(encoded_num));
    char num_buf[16] = {};
    char name_buf[48] = {};
    char label[64] = {};
    weekend_format_car_number(num_buf, sizeof(num_buf), encoded_num, i);
    weekend_format_driver_name(name_buf, sizeof(name_buf), row, i,
                               i == player_slot);
    std::snprintf(label, sizeof(label), "#%s %s", num_buf, name_buf);
    const std::int32_t list_idx = wst.focus_car_count;
    wst.focus_car_slots[list_idx] = i;
    ++wst.focus_car_count;
    if (wst.lst_camera_focus)
      append_ascii_to_file_list(wst.lst_camera_focus, label);
  }
  wst.active_driver_mask = active_mask;
  if (wst.focus_car_count == 0) {
    const std::int32_t fallback_slot =
        (player_slot >= 0 && player_slot < 48) ? player_slot : -1;
    wst.focus_car_slots[0] = fallback_slot;
    wst.focus_car_count = 1;
    char num_buf[16] = {};
    weekend_format_car_number(
        num_buf, sizeof(num_buf),
        static_cast<std::uint32_t>(core::profile_car_00897918.value_dd),
        (fallback_slot >= 0) ? fallback_slot : 0);
    char name_buf[48] = {};
    if (player_first_name_00897f3c[0] != '\0' &&
        player_last_name_00897f4c[0] != '\0')
      std::snprintf(name_buf, sizeof(name_buf), "%.15s %.19s",
                    player_first_name_00897f3c, player_last_name_00897f4c);
    else if (player_last_name_00897f4c[0] != '\0')
      std::snprintf(name_buf, sizeof(name_buf), "%.19s",
                    player_last_name_00897f4c);
    else if (player_first_name_00897f3c[0] != '\0')
      std::snprintf(name_buf, sizeof(name_buf), "%.15s",
                    player_first_name_00897f3c);
    else
      std::snprintf(name_buf, sizeof(name_buf), "Player");
    char label[64] = {};
    std::snprintf(label, sizeof(label), "#%s %s", num_buf, name_buf);
    if (wst.lst_camera_focus)
      append_ascii_to_file_list(wst.lst_camera_focus, label);
  }
  std::int32_t restored_idx = -1;
  if (prev_slot >= 0) {
    for (std::int32_t i = 0; i < wst.focus_car_count; ++i) {
      if (wst.focus_car_slots[i] == prev_slot) {
        restored_idx = i;
        break;
      }
    }
  } else if (player_slot >= 0) {
    for (std::int32_t i = 0; i < wst.focus_car_count; ++i) {
      if (wst.focus_car_slots[i] == player_slot) {
        restored_idx = i;
        break;
      }
    }
  }
  if (restored_idx >= 0)
    wst.focus_car_idx = restored_idx;
  else if (wst.focus_car_idx < 0 || wst.focus_car_idx >= wst.focus_car_count)
    wst.focus_car_idx = 0;
  if (wst.lst_camera_focus)
    menus::set_file_list_selection_00606850(
        wst.lst_camera_focus, nullptr, static_cast<Word>(wst.focus_car_idx));
}

void weekend_invalidate_portal() {
  auto &wst = g_weekend_state;
  if (wst.gfx_portal && wst.portal_viewer.camera &&
      field<void *>(cell(0x00c5c280u), 0) != nullptr) {
    auto *const pvt = field<void *const *>(wst.gfx_portal, 0);
    if (pvt && pvt[0x78 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvt[0x78 / 4])(
          wst.gfx_portal, nullptr);
  }
}

// NR2003.exe 004DF4E1..004DF55A: when replay is LIVE, show LIVE badge and hide
// btnffend / btncut; when rewound/paused, hide LIVE and show btnffend / btncut.
void weekend_sync_replay_live_controls(void *self) {
  auto &wst = g_weekend_state;
  set_control_visible(find_layout_control_kind(self, "LIVE", 5u),
                      wst.replay_live);
  set_control_visible(find_layout_control(self, "btnffend"), !wst.replay_live);
  set_control_visible(find_layout_control(self, "btncut"), !wst.replay_live);
  if (wst.replay_live && wst.replay_cut_open) {
    wst.replay_cut_open = false;
    set_control_visible(find_layout_control(self, "grpLeftCut"), false);
    set_control_visible(find_layout_control(self, "grpCenterCut"), false);
    set_control_visible(find_layout_control(self, "grpRightCut"), false);
  }
}

// NR2003.exe 00570930 (command 53, {0x00C70D5C, 0x00C6904C}): apply focused car
// to both weekend_portal_render_004df300_impl and recording_transition_00503470.
void weekend_apply_focus_car(void *self, std::int32_t list_idx,
                             bool sync_list) {
  auto &wst = g_weekend_state;
  if (list_idx < 0 || list_idx >= wst.focus_car_count)
    return;
  wst.focus_car_idx = list_idx;
  const std::int32_t car_slot = wst.focus_car_slots[list_idx];
  if (sync_list) {
    void *const lst = wst.lst_camera_focus
                          ? wst.lst_camera_focus
                          : find_layout_control(self, "lstcameraFocus");
    if (lst)
      menus::set_file_list_selection_00606850(
          lst, nullptr, static_cast<Word>(wst.focus_car_idx));
  }
  if (car_slot >= 0 && car_slot < 48 &&
      task_update_available_005f8da0(cell(0x00c70d5cu))) {
    field<std::uint32_t>(cell(0x00c6904cu), 0) =
        static_cast<std::uint32_t>(car_slot);
    submit_task_update_005f8e20(cell(0x00c70d5cu));
  }
  weekend_invalidate_portal();
}

// NR2003.exe command 50 ({0x00C6B550, 0x00C6FB1C}): apply camera mode.
void weekend_apply_cam_mode(void *self, std::int32_t mode, bool sync_list) {
  auto &wst = g_weekend_state;
  if (mode < 0 || mode >= kWeekendCameraCount)
    return;
  wst.cam_mode = mode;
  if (sync_list) {
    void *const lst = wst.lst_camera_name
                          ? wst.lst_camera_name
                          : find_layout_control(self, "lstcameraName");
    if (lst)
      menus::set_file_list_selection_00606850(
          lst, nullptr, static_cast<Word>(wst.cam_mode));
  }
  if (task_update_available_005f8da0(cell(0x00c6b550u))) {
    field<std::uint32_t>(cell(0x00c6fb1cu), 0) =
        static_cast<std::uint32_t>(kWeekendCameraStockKinds[wst.cam_mode]);
    submit_task_update_005f8e20(cell(0x00c6b550u));
  }
  weekend_invalidate_portal();
}

// NR2003.exe 004DEED0..004DF025: hide all 4 overlapping session bars and show
// only the active grp*Session(s) bar matching the weekend's session count.
void weekend_update_session_bars_004deed0(void *self, bool force) {
  auto &wst = g_weekend_state;
  std::int32_t count = field<std::int32_t>(cell(0x0097799fu), 0);
  if (count < 1 || count > 4)
    count = trksel_compute_session_count(g_trksel_state.cfg);
  if (!force && count == wst.displayed_session_count)
    return;
  wst.displayed_session_count = count;

  for (std::int32_t i = 0; i < 4; ++i)
    set_control_visible(wst.grp_sessions[i], (i == count - 1));

  if (count == 1) {
    set_label_ascii(find_layout_control_kind(self, "txtSession1_1", 5u),
                    "Testing");
  } else if (count == 2) {
    set_label_ascii(find_layout_control_kind(self, "txtSession1_2", 5u),
                    "Qualifying");
    set_label_ascii(find_layout_control_kind(self, "txtSession2_2", 5u),
                    "Race");
  } else if (count == 3) {
    set_label_ascii(find_layout_control_kind(self, "txtSession1_3", 5u),
                    "Practice");
    set_label_ascii(find_layout_control_kind(self, "txtSession2_3", 5u),
                    "Qualifying");
    set_label_ascii(find_layout_control_kind(self, "txtSession3_3", 5u),
                    "Race");
  } else {
    set_label_ascii(find_layout_control_kind(self, "txtSession1_4", 5u),
                    "Practice");
    set_label_ascii(find_layout_control_kind(self, "txtSession2_4", 5u),
                    "Qualifying");
    set_label_ascii(find_layout_control_kind(self, "txtSession3_4", 5u),
                    "Happy Hour");
    set_label_ascii(find_layout_control_kind(self, "txtSession4_4", 5u),
                    "Race");
  }
}

const char *weekend_session_label(std::int32_t count, std::int32_t idx) {
  if (count <= 1)
    return "Testing";
  if (count == 2)
    return (idx == 0) ? "Qualifying" : "Race";
  if (count == 3) {
    if (idx == 0)
      return "Practice";
    if (idx == 1)
      return "Qualifying";
    return "Race";
  }
  if (idx == 0)
    return "Practice";
  if (idx == 1)
    return "Qualifying";
  if (idx == 2)
    return "Happy Hour";
  return "Race";
}

// NR2003.exe 004E2480 / 0048C560 / 0048E760: number of sub-pages in the given
// ModularDisplay tab (0=Info [Event Info, Track Info], 1=Laps [per-session],
// 2=Standings [per-session], 3=Entries [Entry List]).
std::int32_t weekend_tab_page_count(std::int32_t tab_idx) {
  auto &wst = g_weekend_state;
  if (tab_idx == 0)
    return 2; // EVENT INFO (grpInfoPgOne) + TRACK INFO (grpInfoPgTwo)
  if (tab_idx == 1 || tab_idx == 2) {
    std::int32_t total = wst.displayed_session_count;
    if (total < 1 || total > 4)
      total = trksel_compute_session_count(g_trksel_state.cfg);
    std::int32_t reached = wst.current_session_idx + 1;
    if (reached < 1)
      reached = 1;
    if (reached > total)
      reached = total;
    return reached;
  }
  return 1; // ENTRY LIST (grpEntrantsList)
}

// NR2003.exe 00489CB3..00489CF6 / 004E2510 / 004E2530: sync btnpagelft and
// btnpagerite visibility to canPageLeft (page > 0) and canPageRight (page+1 < n).
void weekend_update_page_arrows_00489cb3(void *self) {
  auto &wst = g_weekend_state;
  const std::int32_t tab =
      (wst.active_tab >= 0 && wst.active_tab <= 3) ? wst.active_tab : 0;
  const std::int32_t count = weekend_tab_page_count(tab);
  if (wst.tab_page[tab] < 0)
    wst.tab_page[tab] = 0;
  if (wst.tab_page[tab] >= count)
    wst.tab_page[tab] = count - 1;
  const std::int32_t page = wst.tab_page[tab];
  void *const btn_l = wst.btn_page_left
                          ? wst.btn_page_left
                          : find_layout_control(self, "btnpagelft");
  void *const btn_r = wst.btn_page_right
                          ? wst.btn_page_right
                          : find_layout_control(self, "btnpagerite");
  set_control_visible(btn_l, page > 0);
  set_control_visible(btn_r, page + 1 < count);
}

// NR2003.exe 004E28A0 / 0048BAC6: unbind WKND_INFO_TRACK_ART & WKND_INFO_TRACK_MAP
// stamps and release trklogo.stp / trkinfo.stp resources.
void weekend_release_track_art_004e28a0() {
  auto &wst = g_weekend_state;
  if (wst.stp_track_art) {
    auto *const vt = field<void *const *>(wst.stp_track_art, 0);
    if (vt && vt[0x80 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          vt[0x80 / 4])(wst.stp_track_art, nullptr, nullptr);
  }
  if (wst.stp_track_map) {
    auto *const vt = field<void *const *>(wst.stp_track_map, 0);
    if (vt && vt[0x80 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          vt[0x80 / 4])(wst.stp_track_map, nullptr, nullptr);
  }
  auto *const rm = menus::resource_manager_00611db0();
  if (wst.track_art_res) {
    if (rm)
      rm->release_00612950(wst.track_art_res);
    wst.track_art_res = nullptr;
  }
  if (wst.track_map_res) {
    if (rm)
      rm->release_00612950(wst.track_map_res);
    wst.track_map_res = nullptr;
  }
}

// Parse tracks\<dir>\track.ini for Event Info (default_event_laps) and Track Info
// (track_name, track_length_n_type, track_misc_info_1..4, pit_lane_0 speed_limit_MPH,
// record_lap_time, record_holder) matching NR2003.exe 0048B7B0..0048BFEC.
void weekend_load_track_ini_info(const char *track_dir) {
  auto &info = g_weekend_state.track_info;
  if (!track_dir || track_dir[0] == '\0')
    return;
  if (::_stricmp(info.loaded_dir, track_dir) == 0)
    return;
  std::memset(&info, 0, sizeof(info));
  std::strncpy(info.loaded_dir, track_dir, sizeof(info.loaded_dir) - 1);
  info.default_event_laps = 200;
  info.pit_speed_mph = 55.0f;

  char path[MAX_PATH] = {};
  const char *const home = file_home_directory_005cfd1a();
  if (home && home[0] != '\0')
    std::snprintf(path, sizeof(path), "%s\\tracks\\%s\\track.ini", home,
                  track_dir);
  else
    std::snprintf(path, sizeof(path), "tracks\\%s\\track.ini", track_dir);

  std::FILE *fp = std::fopen(path, "rb");
  if (!fp) {
    std::snprintf(path, sizeof(path), "tracks\\%s\\track.ini", track_dir);
    fp = std::fopen(path, "rb");
  }
  if (!fp)
    return;

  const char *const active_series = series_directory_0056c0c0(-1);
  char section[64] = {};
  bool have_series_record = false;
  char line[512] = {};
  while (std::fgets(line, sizeof(line), fp)) {
    // Strip inline ';' comments and trailing whitespace.
    if (char *semi = std::strchr(line, ';'))
      *semi = '\0';
    champ_trim_ascii(line);
    if (line[0] == '\0')
      continue;
    if (line[0] == '[') {
      char *rb = std::strchr(line, ']');
      if (rb) {
        *rb = '\0';
        std::strncpy(section, line + 1, sizeof(section) - 1);
        section[sizeof(section) - 1] = '\0';
        champ_trim_ascii(section);
      }
      continue;
    }
    char *eq = std::strchr(line, '=');
    if (!eq)
      continue;
    *eq = '\0';
    char *key = line;
    char *val = eq + 1;
    champ_trim_ascii(key);
    champ_trim_ascii(val);
    if (::_stricmp(section, "track") == 0) {
      if (::_stricmp(key, "track_name") == 0) {
        std::strncpy(info.track_name, val, sizeof(info.track_name) - 1);
      } else if (::_stricmp(key, "track_length_n_type") == 0) {
        std::strncpy(info.length_n_type, val, sizeof(info.length_n_type) - 1);
      } else if (::_stricmp(key, "track_misc_info_1") == 0) {
        std::strncpy(info.misc_info[0], val, sizeof(info.misc_info[0]) - 1);
      } else if (::_stricmp(key, "track_misc_info_2") == 0) {
        std::strncpy(info.misc_info[1], val, sizeof(info.misc_info[1]) - 1);
      } else if (::_stricmp(key, "track_misc_info_3") == 0) {
        std::strncpy(info.misc_info[2], val, sizeof(info.misc_info[2]) - 1);
      } else if (::_stricmp(key, "track_misc_info_4") == 0) {
        std::strncpy(info.misc_info[3], val, sizeof(info.misc_info[3]) - 1);
      } else if (::_stricmp(key, "default_event_laps") == 0) {
        const int laps = std::atoi(val);
        if (laps > 0)
          info.default_event_laps = laps;
      }
    } else if (::_stricmp(section, "pit_lane_0") == 0) {
      if (::_stricmp(key, "speed_limit_MPH") == 0) {
        const float spd = static_cast<float>(std::atof(val));
        if (spd > 1.0f)
          info.pit_speed_mph = spd;
      }
    } else {
      const bool is_active =
          (active_series && active_series[0] != '\0' &&
           ::_stricmp(section, active_series) == 0);
      const bool is_cup = (::_stricmp(section, "cup") == 0);
      if (is_active || (is_cup && !have_series_record)) {
        if (::_stricmp(key, "record_lap_time") == 0) {
          const float t = static_cast<float>(std::atof(val));
          if (t > 0.0f) {
            info.record_lap_time = t;
            if (is_active)
              have_series_record = true;
          }
        } else if (::_stricmp(key, "record_holder") == 0) {
          std::strncpy(info.record_holder, val, sizeof(info.record_holder) - 1);
          if (is_active)
            have_series_record = true;
        }
      }
    }
  }
  std::fclose(fp);
}

// NR2003.exe 0048B400..0048B458: load trklogo.stp (0x8c5ecc) & trkinfo.stp (0x8c5ed4).
void weekend_load_track_art_0048b400(const char *track_dir) {
  auto &wst = g_weekend_state;
  weekend_release_track_art_004e28a0();
  if (!track_dir || track_dir[0] == '\0')
    return;
  if (auto *const rm = menus::resource_manager_00611db0()) {
    char dir_path[MAX_PATH] = {};
    std::snprintf(dir_path, sizeof(dir_path), "tracks\\%s", track_dir);
    wst.track_art_res = rm->load_00612160(dir_path, "trklogo.stp");
    wst.track_map_res = rm->load_00612160(dir_path, "trkinfo.stp");
  }
}

void weekend_populate_tab_content(void *self);
#define NR2003_HUD_WEEKEND_PART
#include "menus/hud_fkeys_laptimes.inc"
#undef NR2003_HUD_WEEKEND_PART

// NR2003.exe 0048B480 / 0048BAF0 / 0048C850 / 004E2B90 / 004E30A0:
// Populate the active Weekend ModularDisplay tab & sub-page:
//   Tab 0 (INFO):      Page 0 = Event Info (grpInfoPgOne), Page 1 = Track Info (grpInfoPgTwo)
//   Tab 1 (LAPS):      Page 0..N-1 = session lap times (grpLapTimes / tblLapTimes)
//   Tab 2 (STANDINGS): Page 0..N-1 = session standings (grpStandingsList / tblResults)
//   Tab 3 (ENTRIES):   Page 0 = Entry List (grpEntrantsList / tblEntrantsList)
void weekend_populate_tab_content(void *self) {
  auto &wst = g_weekend_state;
  const auto &tst = g_trksel_state;
  const auto &cfg = tst.cfg;
  const bool has_trk =
      (tst.selected_idx >= 0 && tst.selected_idx < tst.track_count);
  const char *trk_dir = reinterpret_cast<const char *>(cell(0x008d3288u));
  const char *trk_name = "Track";
  float trk_len_m = 4023.36f;
  const char *trk_city = "";
  const char *trk_state = "";
  if (has_trk) {
    const auto &trk = tst.tracks[tst.selected_idx];
    trk_dir = trk.dir_name;
    trk_name = (trk.full_name[0] != '\0') ? trk.full_name : trk.short_name;
    if (trk.length_meters > 10.0f)
      trk_len_m = trk.length_meters;
    trk_city = trk.city;
    trk_state = trk.state;
  }
  if (trk_dir && trk_dir[0] != '\0')
    weekend_load_track_ini_info(trk_dir);
  const auto &tinfo = wst.track_info;
  if ((!has_trk || trk_name[0] == '\0') && tinfo.track_name[0] != '\0')
    trk_name = tinfo.track_name;

  static const char *const kDamageNames[3] = {"None", "Moderate", "Realistic"};
  const char *dmg_str =
      (cfg.damage_level >= 0 && cfg.damage_level <= 2)
          ? kDamageNames[cfg.damage_level]
          : "Moderate";
  const char *drv_str = (cfg.driving_mode != 0) ? "Simulation" : "Arcade";
  const char *wx_str = cfg.dynamic_weather ? "On" : "Off";
  const bool is_testing = (cfg.mode == 0);
  const std::int32_t tab =
      (wst.active_tab >= 0 && wst.active_tab <= 3) ? wst.active_tab : 0;
  const std::int32_t page_count = weekend_tab_page_count(tab);
  if (wst.tab_page[tab] < 0)
    wst.tab_page[tab] = 0;
  if (wst.tab_page[tab] >= page_count)
    wst.tab_page[tab] = page_count - 1;
  const std::int32_t page = wst.tab_page[tab];

  std::int32_t sess_count = wst.displayed_session_count;
  if (sess_count < 1 || sess_count > 4)
    sess_count = trksel_compute_session_count(cfg);

  // Sync sub-panel group & scrollbar visibility for the active (tab, page).
  set_control_visible(wst.grp_info_pg1, tab == 0 && page == 0);
  set_control_visible(wst.grp_info_pg2, tab == 0 && page == 1);
  set_control_visible(wst.grp_lap_times, tab == 1);
  set_control_visible(wst.scroll_lap_times, tab == 1);
  set_control_visible(wst.grp_standings, tab == 2);
  set_control_visible(wst.scroll_results, tab == 2);
  set_control_visible(wst.grp_entrants, tab == 3);
  set_control_visible(wst.sli_entrants, tab == 3);
  // NR2003.exe 004E0E00: btnExport is enabled only on Laps (1) and Standings (2).
  set_control_enabled(find_layout_control(self, "btnExport"),
                      tab == 1 || tab == 2);
  weekend_update_page_arrows_00489cb3(self);

  void *const heading_ctrl = find_layout_control_kind(self, "pageHeading", 5u);
  set_control_visible(heading_ctrl, true);

  if (tab == 0 && page == 0) {
    // Stock Mod0 Page 0 (0048B480..0048BAE0 / 004E2960): Event Info.
    set_label_ascii(heading_ctrl, "EVENT INFO");
    void *const txt_trk = find_layout_control(self, "txtTrackName");
    set_multiline_message_ascii(txt_trk, trk_name);
    set_control_visible(txt_trk, true);

    if (wst.stp_track_art) {
      auto *const vt = field<void *const *>(wst.stp_track_art, 0);
      if (vt && vt[0x80 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            vt[0x80 / 4])(wst.stp_track_art, nullptr, wst.track_art_res);
      set_control_visible(wst.stp_track_art, true);
    }

    const bool has_opps = (!is_testing && cfg.comp_opponents && cfg.num_opponents > 0);
    set_control_visible(find_layout_control(self, "grpTestingOptions"),
                        is_testing);
    set_control_visible(find_layout_control(self, "grpOptions"), !is_testing);
    set_control_visible(find_layout_control(self, "grpOpponents"), has_opps);
    set_control_visible(find_layout_control(self, "grpFixedSetup"),
                        !is_testing && cfg.fixed_setup);

    char buf[96] = {};
    const std::int32_t base_laps =
        (tinfo.default_event_laps > 0) ? tinfo.default_event_laps : 200;
    std::int32_t race_laps =
        static_cast<std::int32_t>(std::lround(base_laps * cfg.race_length_pct * 0.01));
    if (race_laps < 1)
      race_laps = 1;
    std::snprintf(buf, sizeof(buf), "%d Laps", race_laps);
    set_input_or_label_ascii(find_layout_control(self, "inpRaceLength"), buf);
    if (has_opps) {
      std::snprintf(buf, sizeof(buf), "%d", cfg.num_opponents);
      set_input_or_label_ascii(find_layout_control(self, "inpNumber"), buf);
      void *const inp_opp_str = find_layout_control(self, "inpOppStrength");
      if (cfg.ai_strength_mode == 0) {
        set_input_or_label_ascii(inp_opp_str, "Auto");
        set_text_control_suffix_wide(inp_opp_str, nullptr);
      } else if (inp_opp_str &&
                 menus::layout_control_kind_00609e80(inp_opp_str, nullptr) ==
                     4u) {
        static constexpr std::uint16_t kSuffixPercent[] = {'%', 0u};
        std::snprintf(buf, sizeof(buf), "%d", cfg.opp_strength);
        set_input_or_label_ascii(inp_opp_str, buf);
        set_text_control_suffix_wide(inp_opp_str, kSuffixPercent);
      } else {
        std::snprintf(buf, sizeof(buf), "%d%%", cfg.opp_strength);
        set_input_or_label_ascii(inp_opp_str, buf);
      }
    } else {
      set_input_or_label_ascii(find_layout_control(self, "inpNumber"), "None");
    }
    set_input_or_label_ascii(find_layout_control(self, "txtYellowFlags"),
                             cfg.yellow_flags ? "On" : "Off");
    set_input_or_label_ascii(find_layout_control(self, "txtDrivingMode"),
                             drv_str);
    set_input_or_label_ascii(find_layout_control(self, "inpDamage"), dmg_str);
    set_input_or_label_ascii(find_layout_control(self, "txtRealisticWeather"),
                             wx_str);
    set_input_or_label_ascii(find_layout_control(self, "txtTestDrivingMode"),
                             drv_str);
    set_input_or_label_ascii(find_layout_control(self, "inpTestDamage"),
                             dmg_str);
    set_input_or_label_ascii(
        find_layout_control(self, "inpTestRealisticWeather"), wx_str);
    set_input_or_label_ascii(find_layout_control(self, "txtFixedSetup"),
                             cfg.fixed_setup ? "On" : "Off");
  } else if (tab == 0 && page == 1) {
    // Stock Mod0 Page 1 (0048BAF0..0048C000 / 004E29F0): Track Info.
    set_label_ascii(heading_ctrl, "TRACK INFO");
    void *const txt_trk2 = find_layout_control(self, "txtPgTwoTrackName");
    set_multiline_message_ascii(txt_trk2, trk_name);
    set_control_visible(txt_trk2, true);

    if (wst.stp_track_map) {
      auto *const vt = field<void *const *>(wst.stp_track_map, 0);
      if (vt && vt[0x80 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            vt[0x80 / 4])(wst.stp_track_map, nullptr, wst.track_map_res);
      set_control_visible(wst.stp_track_map, true);
    }

    const bool metric = (field<Word>(cell(0x00895c74u), 0) != 0u);
    const bool show_speed = (field<Word>(cell(0x00895c84u), 0) != 0u);
    char buf[128] = {};
    if (tinfo.length_n_type[0] != '\0') {
      set_label_ascii(find_layout_control(self, "txtTrackLength_N_Type"),
                      tinfo.length_n_type);
    } else {
      if (metric) {
        std::snprintf(buf, sizeof(buf), "%.2f km",
                      static_cast<double>(trk_len_m) / 1000.0);
      } else {
        std::snprintf(buf, sizeof(buf), "%.3f miles",
                      static_cast<double>(trk_len_m) / 1609.344);
      }
      set_label_ascii(find_layout_control(self, "txtTrackLength_N_Type"), buf);
    }

    const float pit_mph =
        (tinfo.pit_speed_mph > 1.0f) ? tinfo.pit_speed_mph : 55.0f;
    if (metric) {
      std::snprintf(buf, sizeof(buf), "Pit Road Speed Limit: %d KPH",
                    static_cast<int>(std::lround(pit_mph * 1.609344)));
    } else {
      std::snprintf(buf, sizeof(buf), "Pit Road Speed Limit: %d MPH",
                    static_cast<int>(std::lround(pit_mph)));
    }
    set_label_ascii(find_layout_control(self, "txtTrackInfo_Pit_Speed"), buf);

    if (tinfo.misc_info[0][0] != '\0') {
      set_label_ascii(find_layout_control(self, "txtTrackInfo_01"),
                      tinfo.misc_info[0]);
    } else {
      if (trk_city[0] != '\0' && trk_state[0] != '\0')
        std::snprintf(buf, sizeof(buf), "%s, %s", trk_city, trk_state);
      else if (trk_city[0] != '\0')
        std::snprintf(buf, sizeof(buf), "%s", trk_city);
      else
        std::snprintf(buf, sizeof(buf), "%s", trk_name);
      set_label_ascii(find_layout_control(self, "txtTrackInfo_01"), buf);
    }
    set_label_ascii(find_layout_control(self, "txtTrackInfo_02"),
                    tinfo.misc_info[1]);
    set_label_ascii(find_layout_control(self, "txtTrackInfo_03"),
                    tinfo.misc_info[2]);
    set_label_ascii(find_layout_control(self, "txtTrackInfo_04"),
                    tinfo.misc_info[3]);

    if (tinfo.record_lap_time > 0.0f) {
      char val_buf[48] = {};
      if (show_speed) {
        const double spd =
            (static_cast<double>(trk_len_m) /
             static_cast<double>(tinfo.record_lap_time)) *
            (metric ? 3.6 : 2.2369362920544);
        std::snprintf(val_buf, sizeof(val_buf), "%.3f %s", spd,
                      metric ? "KPH" : "MPH");
      } else {
        std::snprintf(val_buf, sizeof(val_buf), "%.3f sec",
                      static_cast<double>(tinfo.record_lap_time));
      }
      if (tinfo.record_holder[0] != '\0')
        std::snprintf(buf, sizeof(buf), "%s - %s", val_buf, tinfo.record_holder);
      else
        std::snprintf(buf, sizeof(buf), "%s", val_buf);
      set_label_ascii(find_layout_control(self, "txtNascarTrackRecord"), buf);
    } else {
      set_label_ascii(find_layout_control(self, "txtNascarTrackRecord"),
                      "No Record");
    }
    set_label_ascii(find_layout_control(self, "txtPlayerTrackRecord"),
                    "No Record");
  } else if (tab == 1) {
    // Tab 1 (LAPS, stock Mod2_Laps 004E2D40 / 0048C850): per-session lap table.
    const char *sess_lbl = weekend_session_label(sess_count, page);
    set_label_ascii(find_layout_control_kind(self, "pageHeading", 5u),
                    sess_lbl);
    weekend_populate_laptimes_0048c950(self, page, trk_len_m);
  } else if (tab == 2) {
    // Tab 2 (STANDINGS, stock Mod1_Standings 006F3560 / 004E2B90): per-session standings.
    const char *sess_lbl = weekend_session_label(sess_count, page);
    set_label_ascii(find_layout_control_kind(self, "pageHeading", 5u),
                    sess_lbl);
    weekend_populate_standings_004e2b90(self, page, trk_len_m);
  } else {
    // Tab 3 (ENTRIES, stock Mod3_Entrants 006F3418 / 004E30A0): Entry List.
    set_label_ascii(find_layout_control_kind(self, "pageHeading", 5u),
                    "ENTRY LIST");
    set_control_visible(find_layout_control(self, "btnMDSortByPing"), false);
    set_control_visible(find_layout_control(self, "btnMDSortByQuality"), false);
    if (wst.tbl_entrants) {
      while (menus::column_control_row_count_006090a0(wst.tbl_entrants,
                                                      nullptr) > 0) {
        menus::remove_column_control_row_00608f80(wst.tbl_entrants, nullptr, 0);
      }
      const std::int32_t player_slot = selected_server_model_0055ab00();
      const auto *const records =
          static_cast<const std::uint8_t *>(cell(0x00c72730u));
      const std::int32_t rows =
          (wst.focus_car_count > 0) ? wst.focus_car_count : 1;
      for (std::int32_t i = 0; i < rows; ++i) {
        const std::int32_t slot =
            (i < wst.focus_car_count) ? wst.focus_car_slots[i] : 0;
        const std::int32_t row =
            menus::column_control_row_count_006090a0(wst.tbl_entrants, nullptr);
        menus::append_column_control_row_00608f60(wst.tbl_entrants, nullptr);
        char c0[16], c1[48];
        const std::uint8_t *const rec =
            (slot >= 0 && slot < 48)
                ? (records + static_cast<std::size_t>(slot) * 0xceu)
                : nullptr;
        char num_buf[16] = {};
        if (rec && rec[0x00] != 0u) {
          std::uint32_t encoded_num = 0xffffffffu;
          std::memcpy(&encoded_num, rec + 0xa3, sizeof(encoded_num));
          weekend_format_car_number(num_buf, sizeof(num_buf), encoded_num,
                                    slot);
          weekend_format_driver_name(c1, sizeof(c1), rec, slot,
                                     slot == player_slot);
        } else if (slot == player_slot) {
          weekend_format_car_number(
              num_buf, sizeof(num_buf),
              static_cast<std::uint32_t>(core::profile_car_00897918.value_dd),
              slot);
          if (player_first_name_00897f3c[0] != '\0' &&
              player_last_name_00897f4c[0] != '\0')
            std::snprintf(c1, sizeof(c1), "%.15s %.19s",
                          player_first_name_00897f3c,
                          player_last_name_00897f4c);
          else if (player_last_name_00897f4c[0] != '\0')
            std::snprintf(c1, sizeof(c1), "%.19s", player_last_name_00897f4c);
          else if (player_first_name_00897f3c[0] != '\0')
            std::snprintf(c1, sizeof(c1), "%.15s", player_first_name_00897f3c);
          else
            std::snprintf(c1, sizeof(c1), "Player");
        } else {
          std::snprintf(num_buf, sizeof(num_buf), "%d", slot + 1);
          std::snprintf(c1, sizeof(c1), "AI Driver #%d", slot + 1);
        }
        std::snprintf(c0, sizeof(c0), "#%s", num_buf);
        menus::set_column_byte_text_default_00608ea0(
            wst.tbl_entrants, nullptr, row, 0,
            reinterpret_cast<const std::uint8_t *>(c0));
        menus::set_column_byte_text_default_00608ea0(
            wst.tbl_entrants, nullptr, row, 1,
            reinterpret_cast<const std::uint8_t *>(c1));
      }
    }
  }
}

// NR2003.exe 004E1DD0 -> 004E1360 -> 00489C60: switch active ModularDisplay tab
// (0=Info, 1=Laps, 2=Standings, 3=Entries). Testing mode allows 0..1 only.
void weekend_select_tab_004e1360(void *self, std::int32_t tab_idx) {
  auto &wst = g_weekend_state;
  const bool is_testing = (g_trksel_state.cfg.mode == 0);
  if (tab_idx < 0 || tab_idx > 3)
    tab_idx = 0;
  if (is_testing && tab_idx > 1)
    tab_idx = 0;
  wst.active_tab = tab_idx;

  if (wst.tab_modular)
    menus::select_radio_group_index_0060a670(wst.tab_modular, nullptr,
                                             static_cast<Word>(tab_idx));
  weekend_populate_tab_content(self);
}

// NR2003.exe 004DFB93..004DFCF0 & 004E0E00: sync grpAcceleratedTime,
// btnAccelerateTime/btnDecelerateTime, btnPause/btnContinue, and btnDrive
// directly with live background phase (0055A5A0) and subphase (0055A5C0 -> 0097791C).
// CRITICAL: grpAcceleratedTime MUST be shown BEFORE hiding btnDecelerateTime,
// because showing a 0x16 group propagates SHOW to all child buttons.
void weekend_sync_accel_and_pause_controls(void *self) {
  auto &wst = g_weekend_state;
  const std::int32_t phase = core::game_background_phase_0055a5a0();
  const std::int32_t subphase = core::game_background_request_0055a5c0();
  field<std::int32_t>(cell(0x0097791cu), 0) = subphase;

  const bool is_accel = (phase == 4) && (subphase == 1 || subphase == 2);
  const bool is_paused = (phase == 5) || (phase == 4 && subphase == 2);
  wst.time_accelerated = is_accel;
  wst.session_paused = is_paused;

  const bool allow_accel = (g_trksel_state.cfg.mode != 0) &&
                           (core::last_race_type_0073bab8 != 3u) &&
                           (phase != 1);
  void *grp_accel = find_layout_control_kind(self, "grpAcceleratedTime", 0x16u);
  if (!grp_accel)
    grp_accel = find_layout_control(self, "grpAcceleratedTime");
  void *const btn_accel = find_layout_control(self, "btnAccelerateTime");
  void *const btn_decel = find_layout_control(self, "btnDecelerateTime");
  if (!allow_accel) {
    set_control_enabled(grp_accel, false);
    set_control_visible(grp_accel, false);
  } else {
    set_control_enabled(grp_accel, true);
    set_control_visible(grp_accel, true);
    // Stock 004DFC87..004DFCED: toggle child buttons AFTER showing the group.
    set_control_visible(btn_accel, !is_accel);
    set_control_visible(btn_decel, is_accel);
  }

  // Stock 004DFB9E..004DFBF7: Pause / Continue button visibility.
  set_control_visible(find_layout_control(self, "btnPause"), !is_paused);
  set_control_visible(find_layout_control(self, "btnContinue"), is_paused);

  // Stock 004DFB93..004DFB96 -> 004E0E00: disable Drive while accelerating time.
  set_control_enabled(find_layout_control(self, "btnDrive"), !is_accel);
}

// NR2003.exe 004DF080..004DF18C & 004DF5CA..004E1240: update SessionProgress
// sprite width and live session header labels (sessionStatus, sessionTime,
// sessionLapNums, sessionWeather) from the real server/background clock.
void weekend_update_session_progress_004df080(void *self) {
  auto &wst = g_weekend_state;
  const auto &cfg = g_trksel_state.cfg;
  const std::int32_t phase = core::game_background_phase_0055a5a0();
  const std::int32_t subphase = core::game_background_request_0055a5c0();

  std::int32_t count = wst.displayed_session_count;
  if (count < 1 || count > 4)
    count = trksel_compute_session_count(cfg);

  // Sync active session index with the real background/server session index
  // (0055A6A0) so automatic transitions (e.g. Practice -> Qualifying under
  // accelerated time) and manual skips/jumps update the header, progress bar,
  // and active tab content immediately.
  bool session_changed = false;
  if (phase >= 4) {
    const std::uint32_t live_idx = network::selected_session_mode_index_0055a6a0();
    if (live_idx != 0xffffffffu && static_cast<std::int32_t>(live_idx) < count) {
      const std::int32_t idx = static_cast<std::int32_t>(live_idx);
      if (wst.current_session_idx != idx) {
        wst.current_session_idx = idx;
        wst.tab_page[1] = idx;
        wst.tab_page[2] = idx;
        field<std::int32_t>(cell(0x009779f4u), 0) = idx;
        session_changed = true;
      }
    }
  }
  if (wst.current_session_idx < 0)
    wst.current_session_idx = 0;
  if (wst.current_session_idx >= count)
    wst.current_session_idx = count - 1;
  // Stock NR2003.exe 004DF595..004DF5CA: enable btnSessionAdv only when another
  // session follows the current one.
  set_control_enabled(find_layout_control(self, "btnSessionAdv"),
                      (phase >= 4) && (wst.current_session_idx + 1 < count));
  if (session_changed)
    weekend_populate_tab_content(self);

  // Read the real live simulation clock at 0x00C067E4 (double seconds, synced
  // from server model_time_00509a20 via status packet 5 / publish_background_clock
  // during normal and accelerated time). Never fall back to a separate fake
  // local counter.
  double sim_clock = 0.0;
  if (phase >= 4) {
    sim_clock = field<double>(cell(0x00c067e4u), 0);
    if (sim_clock < 0.0)
      sim_clock = 0.0;
  }
  const std::int32_t elapsed_sec = static_cast<std::int32_t>(sim_clock);

  // Read authoritative session kind & duration from the live background session
  // record (0055A700: +0 kind, +2 laps, +4 float duration_sec), falling back to
  // TrackSelectConfig only before phase 4.
  const char *sess_name =
      weekend_session_label(count, wst.current_session_idx);
  std::int16_t live_kind = 0;
  std::int32_t total_sec = 0;
  bool has_live_rec = false;
  if (phase >= 4) {
    if (std::uint8_t *const rec = network::selected_session_mode_record_0055a700()) {
      live_kind = field<std::int16_t>(rec, 0);
      const float dur_f = field<float>(rec, 4);
      if (dur_f > 0.0f)
        total_sec = static_cast<std::int32_t>(dur_f + 0.5f);
      has_live_rec = true;
    }
  }
  if (!has_live_rec) {
    if (count == 1) {
      live_kind = 2;
      total_sec = 0;
    } else if (wst.current_session_idx == 0) {
      live_kind = 3;
      total_sec = (cfg.pract_length_min > 0) ? (cfg.pract_length_min * 60) : 900;
    } else if (wst.current_session_idx == count - 1) {
      live_kind = 7;
      total_sec = 0;
    } else if (count == 4 && wst.current_session_idx == 2) {
      live_kind = 6;
      total_sec =
          (cfg.warmup_length_min > 0) ? (cfg.warmup_length_min * 60) : 600;
    } else {
      live_kind = 4;
      total_sec = 300;
    }
  }

  // Stock 004E10C0: timed sessions (kind != 2 Testing && kind != 7 Race &&
  // duration > 0) display remaining time clamped at 0; untimed sessions
  // display elapsed simulation time.
  const bool is_timed = (live_kind != 2 && live_kind != 7 && total_sec > 0);
  std::int32_t disp_sec = 0;
  float frac = 0.02f;
  if (is_timed) {
    disp_sec = total_sec - elapsed_sec;
    if (disp_sec < 0)
      disp_sec = 0;
    frac = static_cast<float>(elapsed_sec) / static_cast<float>(total_sec);
  } else {
    disp_sec = elapsed_sec;
    frac = static_cast<float>(elapsed_sec) / 3600.0f;
  }
  if (frac < 0.02f)
    frac = 0.02f;
  if (frac > 1.0f)
    frac = 1.0f;

  // Resize SessionProgress sprite (+0x12 -> vtable[+0x24](w, h)) matching 004DF15F.
  if (wst.session_progress && wst.has_progress_rect) {
    const std::int32_t full_w =
        (wst.progress_rect[2] - wst.progress_rect[0]) + 1;
    const std::int32_t full_h =
        (wst.progress_rect[3] - wst.progress_rect[1]) + 1;
    if (full_w > 0 && full_h > 0) {
      const float overall =
          (static_cast<float>(wst.current_session_idx) + frac) /
          static_cast<float>(count);
      std::int32_t bar_w =
          static_cast<std::int32_t>(overall * static_cast<float>(full_w) + 0.5f);
      if (bar_w < 1)
        bar_w = 1;
      if (bar_w > full_w)
        bar_w = full_w;
      if (void *const sprite = field<void *>(wst.session_progress, 0x12)) {
        auto *const spvt = field<void *const *>(sprite, 0);
        if (spvt && spvt[0x24 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                              std::int32_t)>(spvt[0x24 / 4])(
              sprite, nullptr, bar_w, full_h);
      }
      set_control_visible(wst.session_progress, true);
    }
  }

  const bool is_accel = (phase == 4) && (subphase == 1 || subphase == 2);
  const bool is_paused = (phase == 5) || (phase == 4 && subphase == 2);
  char status_buf[64] = {};
  if (is_paused)
    std::snprintf(status_buf, sizeof(status_buf), "%s (Paused)", sess_name);
  else if (is_accel)
    std::snprintf(status_buf, sizeof(status_buf), "%s (Fast)", sess_name);
  else
    std::snprintf(status_buf, sizeof(status_buf), "%s", sess_name);
  set_label_ascii(find_layout_control_kind(self, "sessionStatus", 5u),
                  status_buf);

  char time_buf[32] = {};
  std::snprintf(time_buf, sizeof(time_buf), "%02d:%02d", disp_sec / 60,
                disp_sec % 60);
  set_label_ascii(find_layout_control_kind(self, "sessionTime", 5u), time_buf);

  char lap_buf[32] = {};
  if (wst.current_session_idx == count - 1 && count > 1) {
    const std::int32_t base_laps =
        (wst.track_info.default_event_laps > 0) ? wst.track_info.default_event_laps : 200;
    const std::int32_t laps = std::max<std::int32_t>(
        1, static_cast<std::int32_t>(std::lround(base_laps * cfg.race_length_pct * 0.01)));
    std::snprintf(lap_buf, sizeof(lap_buf), "%d Laps", laps);
  } else {
    std::snprintf(lap_buf, sizeof(lap_buf), "Open");
  }
  set_label_ascii(find_layout_control_kind(self, "sessionLapNums", 5u),
                  lap_buf);

  static const char *const kCond[3] = {"Clear", "Partly Cloudy", "Overcast"};
  static const char *const kDir[8] = {"N", "NE", "E", "SE",
                                      "S", "SW", "W", "NW"};
  const bool metric = (field<Word>(cell(0x00895c74u), 0) != 0u);
  const std::int32_t temp_disp =
      metric ? ((cfg.temperature_f - 32) * 5 / 9) : cfg.temperature_f;
  const std::int32_t wind_disp =
      metric ? ((cfg.wind_speed_mph * 161 + 50) / 100) : cfg.wind_speed_mph;
  char wx_buf[80] = {};
  std::snprintf(
      wx_buf, sizeof(wx_buf), "%s %d%s, Wind %s %d %s",
      kCond[(cfg.weather_conditions >= 0 && cfg.weather_conditions <= 2)
                ? cfg.weather_conditions
                : 0],
      temp_disp, metric ? "C" : "F",
      kDir[(cfg.wind_direction >= 0 && cfg.wind_direction <= 7)
               ? cfg.wind_direction
               : 0],
      wind_disp, metric ? "KPH" : "MPH");
  set_label_ascii(find_layout_control_kind(self, "sessionWeather", 5u), wx_buf);
}

// NR2003.exe 004DE380..004DECE2: hide online-only Tech Inspector Report,
// replay cut bars, and inactive session bars.
Word __fastcall weekend_on_open_004de380(void *self, void *) {
  bind_standard_back_button(self);
  auto &wst = g_weekend_state;
  wst.tech_report_visible = false;
  wst.displayed_session_count = 0;
  wst.grp_tech_report = find_layout_control_kind(self, "grpTechReport", 0x16u);
  if (!wst.grp_tech_report)
    wst.grp_tech_report = find_layout_control(self, "grpTechReport");
  wst.grp_sessions[0] = find_layout_control(self, "grp1Session");
  wst.grp_sessions[1] = find_layout_control(self, "grp2Sessions");
  wst.grp_sessions[2] = find_layout_control(self, "grp3Sessions");
  wst.grp_sessions[3] = find_layout_control(self, "grp4Sessions");

  // Bind ModularDisplay tab control, page arrows, & 5 sub-panel groups
  // (00489B40 / 00489C60 / 004E1360 / 0048C850).
  wst.tab_modular = find_layout_control(self, "tabModularDisplay");
  wst.btn_page_left = find_layout_control(self, "btnpagelft");
  wst.btn_page_right = find_layout_control(self, "btnpagerite");
  wst.grp_info_pg1 = find_layout_control(self, "grpInfoPgOne");
  wst.grp_info_pg2 = find_layout_control(self, "grpInfoPgTwo");
  wst.stp_track_art = find_layout_control_stamp(self, "WKND_INFO_TRACK_ART");
  wst.stp_track_map = find_layout_control_stamp(self, "WKND_INFO_TRACK_MAP");
  wst.grp_lap_times = find_layout_control(self, "grpLapTimes");
  wst.grp_standings = find_layout_control(self, "grpStandingsList");
  wst.grp_entrants = find_layout_control(self, "grpEntrantsList");
  wst.tbl_lap_times = find_layout_control_kind(self, "tblLapTimes", 0x13u);
  if (!wst.tbl_lap_times)
    wst.tbl_lap_times = find_layout_control(self, "tblLapTimes");
  wst.tbl_results = find_layout_control_kind(self, "tblResults", 0x13u);
  if (!wst.tbl_results)
    wst.tbl_results = find_layout_control(self, "tblResults");
  wst.tbl_entrants = find_layout_control_kind(self, "tblEntrantsList", 0x13u);
  if (!wst.tbl_entrants)
    wst.tbl_entrants = find_layout_control(self, "tblEntrantsList");
  wst.scroll_lap_times = find_layout_control(self, "scrollLapTimes");
  wst.scroll_results = find_layout_control(self, "scrollResults");
  wst.sli_entrants = find_layout_control(self, "sliEntrantslist");
  for (std::int32_t i = 0; i < 4; ++i)
    wst.tab_page[i] = 0;

  // Hide Standings/Entries tabs & toggle Wknd_Folder/Wknd_Testing_Folder in
  // Testing mode (004DDFA8..004DDFFD, 004DE35C..004DE383, 004DFC02..004DFC5B).
  const bool show_race_tabs = (g_trksel_state.cfg.mode != 0);
  set_control_visible(find_layout_control(self, "tabStandings"),
                      show_race_tabs);
  set_control_visible(find_layout_control(self, "tabEntries"), show_race_tabs);
  set_control_visible(find_layout_control(self, "Wknd_Folder"), show_race_tabs);
  set_control_visible(find_layout_control(self, "Wknd_Testing_Folder"),
                      !show_race_tabs);

  // Bind SessionProgress & capture full bounding rect from SessionProgressSize (004DE000).
  wst.session_progress = find_layout_control(self, "SessionProgress");
  wst.session_progress_size = find_layout_control(self, "SessionProgressSize");
  wst.has_progress_rect = false;
  if (wst.session_progress_size) {
    auto *const svt = field<void *const *>(wst.session_progress_size, 0);
    if (svt && svt[0x64 / 4]) {
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t *)>(
          svt[0x64 / 4])(wst.session_progress_size, nullptr, wst.progress_rect);
      wst.has_progress_rect = true;
    }
    set_control_visible(wst.session_progress_size, false);
  }
  wst.current_session_idx = 0;
  wst.pending_session_jump = -1;
  wst.pending_session_adv = -1;
  wst.session_start_tick = network::interrupt_count_005f7cd0();
  wst.time_accelerated = false;
  wst.session_paused = false;

  // Hide replay cut groups and inactive overlays (004DE3AD..004DEC10, 004DF4E1..004DFD35).
  set_control_visible(find_layout_control(self, "grpLeftCut"), false);
  set_control_visible(find_layout_control(self, "grpCenterCut"), false);
  set_control_visible(find_layout_control(self, "grpRightCut"), false);
  set_control_visible(wst.grp_tech_report, false);
  set_control_visible(find_layout_control(self, "btnDone"), false);
  set_control_visible(find_layout_control(self, "btnSaveWeekend"), false);
  set_control_visible(find_layout_control(self, "BumpTapeIndicator"), false);
  // NR2003.exe 004DFB9E..004DFCED: in Testing mode (mode == 0), hide
  // btnSessionAdv and grpAcceleratedTime; in Race/Champ mode, show
  // grpAcceleratedTime FIRST and then toggle btnAccelerateTime/btnDecelerateTime
  // so group show does not re-show btnDecelerateTime on top.
  set_control_visible(find_layout_control(self, "btnSessionAdv"),
                      show_race_tabs);
  weekend_sync_accel_and_pause_controls(self);
  // Hide online-only Entrants sort columns offline (004E30EB..004E30FF).
  if (core::last_race_type_0073bab8 != 3u) {
    set_control_visible(find_layout_control(self, "btnMDSortByPing"), false);
    set_control_visible(find_layout_control(self, "btnMDSortByQuality"), false);
  }

  // Show ONLY the active session bar for this weekend (004DEED0..004DF025).
  weekend_update_session_bars_004deed0(self, true);

  // Show active offline session controls.
  set_control_visible(find_layout_control(self, "btnCarSetup"), true);
  set_control_visible(find_layout_control(self, "btnOptions"), true);

  // Populate top session status labels and load track logo/map & track.ini info.
  const auto &tst = g_trksel_state;
  const char *track_title = "Testing";
  const char *track_dir = reinterpret_cast<const char *>(cell(0x008d3288u));
  if (tst.selected_idx >= 0 && tst.selected_idx < tst.track_count) {
    const auto &trk = tst.tracks[tst.selected_idx];
    track_dir = trk.dir_name;
    track_title = (trk.full_name[0] != '\0') ? trk.full_name : trk.short_name;
  }
  wst.track_info.loaded_dir[0] = '\0';
  if (track_dir && track_dir[0] != '\0') {
    weekend_load_track_ini_info(track_dir);
    weekend_load_track_art_0048b400(track_dir);
    if ((tst.selected_idx < 0 || tst.selected_idx >= tst.track_count) &&
        wst.track_info.track_name[0] != '\0') {
      track_title = wst.track_info.track_name;
    }
  }
  set_label_ascii(find_layout_control_kind(self, "sessionName", 5u),
                  track_title);
  set_label_ascii(find_layout_control_kind(self, "sessionStatus", 5u),
                  (tst.cfg.mode == 0) ? "Testing" : "Practice");

  // Populate Weekend camera mode & focused car dropdowns (lstcameraName / lstcameraFocus).
  wst.replay_rate = 1;
  wst.replay_live = true;
  wst.replay_cut_open = false;
  weekend_sync_replay_live_controls(self);
  weekend_populate_camera_and_focus_lists(self);
  if (wst.focus_car_idx >= 0 && wst.focus_car_idx < wst.focus_car_count)
    weekend_apply_focus_car(self, wst.focus_car_idx, false);
  if (wst.cam_mode >= 0 && wst.cam_mode < kWeekendCameraCount)
    weekend_apply_cam_mode(self, wst.cam_mode, false);

  // Activate default ModularDisplay tab (Tab 0: Event Info) & initialize SessionProgress.
  weekend_select_tab_004e1360(self, 0);
  weekend_update_session_progress_004df080(self);

  // Bind live 3D camera/replay viewport to gfxPortal (NR2003.exe 004DE546).
  wst.gfx_portal = find_layout_control_kind(self, "gfxPortal", 0x0bu);
  if (wst.gfx_portal && !mode_0056e2b0() && menus::renderer_00f5e874) {
    if (!wst.portal_viewer.camera) {
      void *cam = nullptr;
      if (menus::create_renderer_perspective_view_005d4010(&cam) == 1 && cam)
        wst.portal_viewer.camera = cam;
    }
    wst.portal_viewer.vtable = weekend_portal_vtable;
    wst.portal_viewer.last_tick = network::interrupt_count_005f7cd0();
    wst.portal_viewer.cam_angle = 0.0f;
    wst.portal_viewer.chopper_valid = false;
    if (wst.portal_viewer.camera)
      bind_gfx_portal_viewer(wst.gfx_portal, &wst.portal_viewer, 1u);
  }
  return 1u;
}

// NR2003.exe 004DF2FF..004DF33D: flush queued session jump (cmd 91 -> 00571360)
// or session advance (cmd 90 -> 00571390) once background is in phase 4 (not paused).
void weekend_flush_pending_session_commands() {
  auto &wst = g_weekend_state;
  const std::int32_t phase = core::game_background_phase_0055a5a0();
  if (phase != 4)
    return;
  if (wst.pending_session_jump >= 0) {
    if (task_update_available_005f8da0(cell(0x00c691d4u))) {
      field<std::int32_t>(cell(0x00c6f6a0u), 0) = wst.pending_session_jump;
      submit_task_update_005f8e20(cell(0x00c691d4u));
      wst.pending_session_jump = -1;
    }
  } else if (wst.pending_session_adv >= 0) {
    if (task_update_available_005f8da0(cell(0x00c6b5b4u))) {
      field<std::int32_t>(cell(0x00c69030u), 0) = wst.pending_session_adv;
      submit_task_update_005f8e20(cell(0x00c6b5b4u));
      wst.pending_session_adv = -1;
    }
  }
}

Word __fastcall weekend_on_tick_004df200(void *self, void *) {
  trksel_flush_pending_session_launch();
  weekend_flush_pending_session_commands();
  weekend_sync_accel_and_pause_controls(self);
  weekend_update_session_bars_004deed0(self, false);
  weekend_update_session_progress_004df080(self);
  auto &wst = g_weekend_state;
  const std::uint64_t active_mask = weekend_compute_active_driver_mask();
  if (active_mask != wst.active_driver_mask) {
    weekend_populate_camera_and_focus_lists(self);
    if (wst.active_tab == 2 || wst.active_tab == 3)
      weekend_populate_tab_content(self);
  }
  if (wst.lst_camera_focus && wst.focus_car_count > 0) {
    const std::int32_t sel =
        menus::file_list_child_selection_00606840(wst.lst_camera_focus, nullptr);
    if (sel >= 0 && sel < wst.focus_car_count && sel != wst.focus_car_idx)
      weekend_apply_focus_car(self, sel, false);
  }
  if (wst.lst_camera_name) {
    const std::int32_t cam_sel =
        menus::file_list_child_selection_00606840(wst.lst_camera_name, nullptr);
    if (cam_sel >= 0 && cam_sel < kWeekendCameraCount &&
        cam_sel != wst.cam_mode)
      weekend_apply_cam_mode(self, cam_sel, false);
  }
  // NR2003.exe 004DF4CA..004DF55D: keep LIVE badge / btnffend / btncut synced
  // with actual replay playback state (e.g. after scrubbing in fullrpy.win).
  const bool is_live =
      (core::game_background_phase_0055a5a0() != 1) &&
      ((nr::physics::check_default_model_00502460() & 0xff) == 0);
  if (is_live != wst.replay_live) {
    wst.replay_live = is_live;
    weekend_sync_replay_live_controls(self);
  }
  weekend_tick_refresh_laptimes_and_standings(self);
  weekend_invalidate_portal();
  return 0u;
}

Word __fastcall weekend_on_close_004def20(void *, void *) {
  auto &wst = g_weekend_state;
  if (wst.gfx_portal) {
    bind_gfx_portal_viewer(wst.gfx_portal, nullptr, 0u);
    wst.gfx_portal = nullptr;
  }
  if (wst.portal_viewer.camera) {
    release_ref_obj(wst.portal_viewer.camera);
    wst.portal_viewer.camera = nullptr;
  }
  weekend_release_track_art_004e28a0();
  wst.stp_track_art = nullptr;
  wst.stp_track_map = nullptr;
  wst.grp_tech_report = nullptr;
  wst.grp_info_pg1 = nullptr;
  wst.grp_info_pg2 = nullptr;
  wst.grp_lap_times = nullptr;
  wst.grp_standings = nullptr;
  wst.grp_entrants = nullptr;
  wst.tab_modular = nullptr;
  wst.btn_page_left = nullptr;
  wst.btn_page_right = nullptr;
  wst.tbl_lap_times = nullptr;
  wst.tbl_results = nullptr;
  wst.tbl_entrants = nullptr;
  wst.scroll_lap_times = nullptr;
  wst.scroll_results = nullptr;
  wst.sli_entrants = nullptr;
  for (std::int32_t i = 0; i < 4; ++i)
    wst.tab_page[i] = 0;
  wst.session_progress = nullptr;
  wst.session_progress_size = nullptr;
  wst.has_progress_rect = false;
  wst.lst_camera_name = nullptr;
  wst.lst_camera_focus = nullptr;
  for (std::int32_t i = 0; i < 4; ++i)
    wst.grp_sessions[i] = nullptr;
  wst.displayed_session_count = 0;
  wst.pending_session_jump = -1;
  wst.pending_session_adv = -1;
  wst.active_driver_mask = 0u;
  wst.tech_report_visible = false;
  wst.replay_cut_open = false;
  wst.time_accelerated = false;
  wst.session_paused = false;
  return 0u;
}

// Driving School (driving_school.win, 00971DB8, stock vtable 006F2FE8):
// Stock 004D8630 / 004D87B4 binds "gfxFullHires" (kind 0x0B) and calls
// 0056FBF0(0, 0) (Command 3: rate=0.0f, paused=0) to start lesson playback.
Word __fastcall driving_school_on_open_004d8400(void *self, void *) {
  bind_standard_back_button(self);
  auto &wst = g_weekend_state;
  void *portal = find_layout_control_kind(self, "gfxFullHires", 0x0bu);
  if (!portal)
    portal = find_layout_control_kind(self, "gfxPortal", 0x0bu);
  if (portal && !mode_0056e2b0() && menus::renderer_00f5e874) {
    if (!wst.portal_viewer.camera) {
      void *cam = nullptr;
      if (menus::create_renderer_perspective_view_005d4010(&cam) == 1 && cam)
        wst.portal_viewer.camera = cam;
    }
    wst.portal_viewer.vtable = weekend_portal_vtable;
    wst.portal_viewer.last_tick = network::interrupt_count_005f7cd0();
    wst.portal_viewer.cam_angle = 0.0f;
    wst.portal_viewer.chopper_valid = false;
    if (wst.portal_viewer.camera) {
      wst.gfx_portal = portal;
      bind_gfx_portal_viewer(portal, &wst.portal_viewer, 1u);
    }
  }
  // Stock NR2003.exe 004D8670 -> 0056FBF0(0, 0): unpause & begin lesson playback.
  if (task_update_available_005f8da0(cell(0x00c6a39cu))) {
    field<float>(cell(0x00c677bcu), 0) = 0.0f;
    field<std::uint8_t>(cell(0x00c677c0u), 0) = 0u;
    submit_task_update_005f8e20(cell(0x00c6a39cu));
  }
  return 1u;
}

// Stock NR2003.exe 004D8A00 / 004D8BE9..004D8C05: invalidate 3D viewport each
// frame and pop screen once replay closes (phase returns to 0).
Word __fastcall driving_school_on_tick_004d8450(void *self, void *) {
  const std::int32_t phase = core::game_background_phase_0055a5a0();
  if (phase != 1 && phase != 4 && phase != 5) {
    ui_screen_pop_0(self, nullptr);
    return 0u;
  }
  auto &wst = g_weekend_state;
  if (wst.gfx_portal && wst.portal_viewer.camera &&
      field<void *>(cell(0x00c5c280u), 0) != nullptr) {
    auto *const pvt = field<void *const *>(wst.gfx_portal, 0);
    if (pvt && pvt[0x78 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvt[0x78 / 4])(
          wst.gfx_portal, nullptr);
  }
  return 0u;
}

Word __fastcall driving_school_on_close_004d8500(void *, void *) {
  auto &wst = g_weekend_state;
  if (wst.gfx_portal) {
    bind_gfx_portal_viewer(wst.gfx_portal, nullptr, 0u);
    wst.gfx_portal = nullptr;
  }
  if (wst.portal_viewer.camera) {
    release_ref_obj(wst.portal_viewer.camera);
    wst.portal_viewer.camera = nullptr;
  }
  return 0u;
}

// Stock NR2003.exe 004D8D40 (vtable[32] / btnBack / ESC):
// Close active lesson replay (Command 2, 0x00C6B46C -> 00501410) when phase==1
// so background unloads the track/recording and returns phase to 0; pop once 0.
void __fastcall driving_school_on_back_004d8d40(void *self, void *) {
  if (core::game_background_phase_0055a5a0() == 1) {
    if (task_update_available_005f8da0(cell(0x00c6b46cu)))
      submit_task_update_005f8e20(cell(0x00c6b46cu));
    return;
  }
  ui_screen_pop_0(self, nullptr);
}

// Submit a zero-payload background task update slot if currently available.
void submit_upper_task_cmd(Word task_va) {
  if (task_update_available_005f8da0(cell(task_va)))
    submit_task_update_005f8e20(cell(task_va));
}

// Stock NR2003.exe 0056FBF0 (slot 003 -> 0x00C6A39C, payload 0x00C677BC):
// toggle replay play/pause (rate=0.0f, paused=1).
void submit_upper_replay_play_pause_cmd() {
  if (!task_update_available_005f8da0(cell(0x00c6a39cu)))
    return;
  field<float>(cell(0x00c677bcu), 0) = 0.0f;
  field<std::uint8_t>(cell(0x00c677c0u), 0) = 1u;
  submit_task_update_005f8e20(cell(0x00c6a39cu));
}

// Stock NR2003.exe slot 053 (0x00C70D5C, payload 0x00C6904C -> cb_005bbbd0):
// focus replay camera on car slot index.
void submit_upper_replay_focus_car_cmd(std::int32_t slot) {
  if (!task_update_available_005f8da0(cell(0x00c70d5cu)))
    return;
  field<Word>(cell(0x00c6904cu), 0) = static_cast<Word>(slot);
  submit_task_update_005f8e20(cell(0x00c70d5cu));
}

// NR2003.exe 0056FB70: submit replay save request (slot 0x00C5F500, path 0x00C6F750).
} // close anonymous namespace briefly for file_dialogs.inc externs
bool file_dialog_prompt_save_replay(char *, std::size_t, const char *);
bool file_dialog_prompt_export_html(char *, std::size_t, const char *);
namespace {
void submit_save_replay_cmd_0056fb70(const char *path, std::uint8_t cut_only) {
  if (!path || path[0] == '\0')
    return;
  if (!task_update_available_005f8da0(cell(0x00c5f500u)))
    return;
  char *const dst = reinterpret_cast<char *>(cell(0x00c6f750u));
  std::memset(dst, 0, 0x100u);
  std::strncpy(dst, path, 0xffu);
  field<std::uint8_t>(cell(0x00c6f850u), 0) = cut_only;
  submit_task_update_005f8e20(cell(0x00c5f500u));
}

// NR2003.exe 004D8CE0 (driving_school.win controls 00746030):
// 0=btnrwend (0056FD50), 1=btnRestartWaypoint (0056FE40),
// 2=btnplapaus (0056FBF0), 3=btnNextWaypoint (0056FE10).
void __fastcall driving_school_btn_cmd_004d8ce0(void *, void *, Word cmd) {
  switch (cmd) {
  case 0u: submit_upper_task_cmd(0x00c68ff0u); break;
  case 1u: submit_upper_task_cmd(0x00c6a36cu); break;
  case 2u: submit_upper_replay_play_pause_cmd(); break;
  case 3u: submit_upper_task_cmd(0x00c68fdcu); break;
  default: break;
  }
}

void __fastcall weekend_btn_options_004bd8f0(void *, void *) {
  auto *const options = cell(0x008ceb58u);
  menus::push_application_view_005fafa0(options, nullptr);
}

void __fastcall weekend_btn_carsetup_004bd910(void *, void *) {
  auto *const carsetup = cell(0x008be5e0u);
  menus::push_application_view_005fafa0(carsetup, nullptr);
}

void __fastcall weekend_btn_tech_report_004bd900(void *, void *) {
  auto &wst = g_weekend_state;
  wst.tech_report_visible = !wst.tech_report_visible;
  set_control_visible(wst.grp_tech_report, wst.tech_report_visible);
}

// NR2003.exe 004E096C / 004E19F0..004E1B26 (weekend.win vtable[32] & btnBack):
// Exit replay playback (0056FC60 -> 0x00C6F6CC), send leave/close session
// commands (005713C0 -> 0x00C70380 & 00570C40 -> 0x00C69194, or cmd 107
// 0x00C70D28 for standalone replay) so the background thread stops the game
// server, releases track/car/replay resources, and returns phase to 0, reset
// weekend/trksel launch state, and pop back to the previous menu.
void __fastcall weekend_on_back_004e19f0(void *self, void *) {
  // Cancel any pending session launch queued from track select.
  g_trksel_state.pending_session_launch = false;
  g_trksel_state.pending_config_submit = false;

  // Clear input profile filters (stock 004E096C -> 00570D70(-1, 0)).
  if (task_update_available_005f8da0(cell(0x00c6fac4u))) {
    field<std::int32_t>(cell(0x00c6f904u), 0) = -1;
    field<std::int32_t>(cell(0x00c6f908u), 0) = 0;
    submit_task_update_005f8e20(cell(0x00c6fac4u));
  }

  // Exit replay playback to live feed (stock 004E1B0F -> 0056FC60, cmd 5).
  submit_upper_task_cmd(0x00c6f6ccu);

  const std::int32_t phase = core::game_background_phase_0055a5a0();
  if (phase == 1) {
    // Standalone replay playback: cmd 107 (0x00C70D28 -> deactivate_recording_session_005bb2f0).
    submit_upper_task_cmd(0x00c70d28u);
  } else if (phase >= 2 || core::game_background_context_00c08194 != nullptr) {
    // Active offline/multiplayer session: send close request (cmd 92, 005713C0)
    // and close client activation context (cmd 58, 00570C40 -> close_primary_context_005c2910)
    // so background finalizes/leaves the session, stops the loopback server,
    // releases track/car/replay resources, and returns phase to 0.
    if (phase == 4 || phase == 5)
      submit_upper_task_cmd(0x00c70380u);
    submit_upper_task_cmd(0x00c69194u);
  }

  // Reset weekend session state & mark stock leave-pending flag (004E1A67).
  field<std::int32_t>(cell(0x0097799fu), 0) = 0;
  field<std::uint8_t>(cell(0x00986cadu), 0) = 1u;
  auto &wst = g_weekend_state;
  wst.current_session_idx = 0;
  wst.displayed_session_count = 0;
  wst.replay_rate = 1;
  wst.replay_live = true;
  wst.replay_cut_open = false;
  wst.time_accelerated = false;
  wst.session_paused = false;

  ui_screen_pop_0(self, nullptr);
}

void __fastcall weekend_btn_drive_advance(void *, void *) {
  trksel_flush_pending_session_launch();
  // Command 106 (0x00C70D98 -> cb_005bb280): enter driving mode (NOT command 93
  // 0x00C6B564 -> cb_005bc030, which sends transfer code 7 and pauses server).
  if (core::game_background_phase_0055a5a0() == 4 &&
      task_update_available_005f8da0(cell(0x00c70d98u))) {
    submit_task_update_005f8e20(cell(0x00c70d98u));
  }
  auto *const driving = cell(0x008b8f40u);
  menus::push_application_view_005fafa0(driving, nullptr);
}

// NR2003.exe 00488530 -> 004E1B30 (weekend_controls[0..10]): replay transport,
// cut toggle, save replay (0056FB70), and btnfull (10 -> fullrpy.win).
void __fastcall weekend_btn_replay_cmd_00488530(void *self, void *, Word cmd) {
  auto &wst = g_weekend_state;
  if (cmd == 10u) {
    // btnfull: open full-screen replay view (fullrpy.win, 0x008B96B0).
    menus::push_application_view_005fafa0(cell(0x008b96b0u), nullptr);
    return;
  }
  if (cmd == 8u) {
    // btncut: toggle replay cut controls.
    wst.replay_cut_open = !wst.replay_cut_open;
    set_control_visible(find_layout_control(self, "grpCenterCut"),
                        wst.replay_cut_open);
    return;
  }
  if (cmd == 9u) {
    // btnsave (004E1C73 / 004E1C8A -> 0056FB70): prompt wufile.win Save dialog
    // in <home>\replay\*.rpy.
    const char *trk = "session";
    if (g_trksel_state.selected_idx >= 0 &&
        g_trksel_state.selected_idx < g_trksel_state.track_count) {
      trk = g_trksel_state.tracks[g_trksel_state.selected_idx].dir_name;
    }
    char out_path[MAX_PATH] = {};
    if (nr2003::core::file_dialog_prompt_save_replay(out_path, sizeof(out_path),
                                                     trk)) {
      submit_save_replay_cmd_0056fb70(out_path, wst.replay_cut_open ? 1u : 0u);
    }
    return;
  }
  switch (cmd) {
  case 0u: // btnrwend (0056FD50 -> 0x00C68FF0)
    submit_upper_task_cmd(0x00c68ff0u);
    wst.replay_rate = -2;
    wst.replay_live = false;
    break;
  case 1u: // btnrw (0056FCC0 -> 0x00C6777C)
    submit_upper_task_cmd(0x00c6777cu);
    wst.replay_rate = -2;
    wst.replay_live = false;
    break;
  case 2u: // btnrwone (0056FD20 -> 0x00C6FB40)
    submit_upper_task_cmd(0x00c6fb40u);
    wst.replay_rate = 0;
    wst.replay_live = false;
    break;
  case 3u: // btnplapaus (0056FBF0 -> 0x00C6A39C, slot 003)
    submit_upper_replay_play_pause_cmd();
    wst.replay_rate = (wst.replay_rate == 0) ? 1 : 0;
    wst.replay_live = false;
    break;
  case 4u: // btnffone (0056FCF0 -> 0x00C6A340)
    submit_upper_task_cmd(0x00c6a340u);
    wst.replay_rate = 0;
    wst.replay_live = false;
    break;
  case 5u: // btnslomotion (0056FC30 -> 0x00C68FB0)
    submit_upper_task_cmd(0x00c68fb0u);
    wst.replay_rate = 1;
    wst.replay_live = false;
    break;
  case 6u: // btnff (0056FC90 -> 0x00C6FAD8)
    submit_upper_task_cmd(0x00c6fad8u);
    wst.replay_rate = 2;
    wst.replay_live = false;
    break;
  case 7u: // btnffend (0056FC60 -> 0x00C6F6CC, slot 005: exit replay / LIVE)
    submit_upper_task_cmd(0x00c6f6ccu);
    wst.replay_rate = 1;
    wst.replay_live = true;
    break;
  default:
    break;
  }
  weekend_sync_replay_live_controls(self);
}

// NR2003.exe 004E3300 (ddncameraName, mode=4): select camera mode from lstcameraName.
void __fastcall weekend_ddn_camera_004e3300(void *self, void *, Word payload) {
  auto &wst = g_weekend_state;
  std::int32_t sel = static_cast<std::int32_t>(payload);
  if (sel < 0 || sel >= kWeekendCameraCount) {
    void *const lst = wst.lst_camera_name
                          ? wst.lst_camera_name
                          : find_layout_control(self, "lstcameraName");
    if (!lst)
      return;
    sel = menus::file_list_child_selection_00606840(lst, nullptr);
  }
  if (sel >= 0 && sel < kWeekendCameraCount)
    weekend_apply_cam_mode(self, sel, false);
}

// NR2003.exe 004E3310 (btnCamDwn=0 / btnCamUp=1): cycle camera mode.
void __fastcall weekend_btn_cam_step_004e3310(void *self, void *, Word dir) {
  auto &wst = g_weekend_state;
  const std::int32_t next =
      (dir == 0u) ? ((wst.cam_mode + kWeekendCameraCount - 1) % kWeekendCameraCount)
                  : ((wst.cam_mode + 1) % kWeekendCameraCount);
  weekend_apply_cam_mode(self, next, true);
}

// NR2003.exe 004BD880 (ddncameraFocus, mode=4): select focused car from lstcameraFocus.
void __fastcall weekend_ddn_focus_004bd880(void *self, void *, Word payload) {
  auto &wst = g_weekend_state;
  if (wst.focus_car_count <= 0)
    weekend_populate_camera_and_focus_lists(self);
  if (wst.focus_car_count <= 0)
    return;
  std::int32_t sel = static_cast<std::int32_t>(payload);
  if (sel < 0 || sel >= wst.focus_car_count) {
    void *const lst = wst.lst_camera_focus
                          ? wst.lst_camera_focus
                          : find_layout_control(self, "lstcameraFocus");
    if (!lst)
      return;
    sel = menus::file_list_child_selection_00606840(lst, nullptr);
  }
  if (sel >= 0 && sel < wst.focus_car_count)
    weekend_apply_focus_car(self, sel, false);
}

// NR2003.exe 0047C290 (btndrvrdwn=0 / btndrvrup=1): cycle focused car.
void __fastcall weekend_btn_focus_step_0047c290(void *self, void *, Word dir) {
  auto &wst = g_weekend_state;
  if (wst.focus_car_count <= 0)
    weekend_populate_camera_and_focus_lists(self);
  if (wst.focus_car_count <= 0)
    return;
  const std::int32_t next =
      (dir == 0u) ? ((wst.focus_car_idx + wst.focus_car_count - 1) % wst.focus_car_count)
                  : ((wst.focus_car_idx + 1) % wst.focus_car_count);
  weekend_apply_focus_car(self, next, true);
}

// NR2003.exe 004B4AB0 (btnLive): seek replay to live feed (0056FC60 -> 0x00C6F6CC).
void __fastcall weekend_btn_live_004b4ab0(void *self, void *) {
  auto &wst = g_weekend_state;
  submit_upper_task_cmd(0x00c6f6ccu);
  wst.replay_live = true;
  wst.replay_rate = 1;
  weekend_sync_replay_live_controls(self);
}

// NR2003.exe 004BD8C0 / 004BD8E0 (btnIncF / btnIncB): seek next/prev replay
// incident (slot 016 = 0x00C6B58C, slot 017 = 0x00C70368).
void __fastcall weekend_btn_inc_f_004bd8c0(void *self, void *) {
  auto &wst = g_weekend_state;
  submit_upper_task_cmd(0x00c6b58cu);
  wst.replay_live = false;
  weekend_sync_replay_live_controls(self);
}

void __fastcall weekend_btn_inc_b_004bd8e0(void *self, void *) {
  auto &wst = g_weekend_state;
  submit_upper_task_cmd(0x00c70368u);
  wst.replay_live = false;
  weekend_sync_replay_live_controls(self);
}

// Stock NR2003.exe 00599610 (NASCAR 2003 points table: 175 down to 34, +5 for
// leading a lap, +5 for leading the most laps).
std::int32_t weekend_nascar_points_00599610(std::int32_t finish_pos_1based,
                                            std::int32_t laps_led,
                                            bool led_most) {
  if (finish_pos_1based < 1 || finish_pos_1based > 43)
    return 0;
  std::int32_t pts = 0;
  if (finish_pos_1based <= 6) {
    pts = 175 - (finish_pos_1based - 1) * 5;
  } else if (finish_pos_1based <= 11) {
    pts = 150 - (finish_pos_1based - 6) * 4;
  } else {
    pts = 130 - (finish_pos_1based - 11) * 3;
  }
  if (laps_led > 0)
    pts += 5;
  if (led_most)
    pts += 5;
  return pts;
}

void weekend_html_write_escaped(std::FILE *fp, const char *s) {
  if (!fp || !s)
    return;
  for (const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
       *p != 0u; ++p) {
    switch (*p) {
    case '&':
      std::fputs("&amp;", fp);
      break;
    case '<':
      std::fputs("&lt;", fp);
      break;
    case '>':
      std::fputs("&gt;", fp);
      break;
    case '"':
      std::fputs("&quot;", fp);
      break;
    default:
      std::fputc(static_cast<int>(*p), fp);
      break;
    }
  }
}

// NR2003.exe 004BD8D0 / 004E1EDE -> 00412EF0 / 0048ED70 (Mod1_Standings) &
// Mod2_Laps (0x5294) / 00413030 (btnExport on weekend.win): prompt wufile.win
// Save dialog in <home>\exports_imports\*.html and export active session
// standings (or lap times when on the Laps tab).
void __fastcall weekend_btn_export_004bd8d0(void *, void *) {
  const auto &wst = g_weekend_state;
  const auto &tst = g_trksel_state;
  const auto &cfg = tst.cfg;

  const char *trk_dir = reinterpret_cast<const char *>(cell(0x008d3288u));
  const char *trk_name = nullptr;
  float trk_len_m = 4023.36f;
  if (tst.selected_idx >= 0 && tst.selected_idx < tst.track_count) {
    const auto &trk = tst.tracks[tst.selected_idx];
    if (trk.dir_name[0] != '\0')
      trk_dir = trk.dir_name;
    if (trk.full_name[0] != '\0')
      trk_name = trk.full_name;
    else if (trk.short_name[0] != '\0')
      trk_name = trk.short_name;
    if (trk.length_meters > 10.0f)
      trk_len_m = trk.length_meters;
  }
  if (!trk_dir || trk_dir[0] == '\0')
    trk_dir = "session";
  if ((!trk_name || trk_name[0] == '\0') && wst.track_info.track_name[0] != '\0')
    trk_name = wst.track_info.track_name;
  if (!trk_name || trk_name[0] == '\0')
    trk_name = trk_dir;

  const std::int32_t tab =
      (wst.active_tab >= 0 && wst.active_tab <= 3) ? wst.active_tab : 2;
  std::int32_t sess_count = wst.displayed_session_count;
  if (sess_count < 1 || sess_count > 4)
    sess_count = trksel_compute_session_count(cfg);
  std::int32_t page = (tab == 1 || tab == 2) ? wst.tab_page[tab] : wst.current_session_idx;
  if (page < 0)
    page = 0;
  if (page >= sess_count)
    page = sess_count - 1;
  const char *const sess_lbl = weekend_session_label(sess_count, page);

  char default_stem[128] = {};
  std::snprintf(default_stem, sizeof(default_stem), "weekend_%s", trk_dir);
  char out_path[MAX_PATH] = {};
  if (!nr2003::core::file_dialog_prompt_export_html(
          out_path, sizeof(out_path), default_stem))
    return;

  std::FILE *const fp = std::fopen(out_path, "wb");
  if (!fp)
    return;

  const bool metric = (field<Word>(cell(0x00895c74u), 0) != 0u);
  const bool show_speed = (field<Word>(cell(0x00895c84u), 0) != 0u);
  const float live_len = field<float>(cell(0x00bddf2cu), 0);
  const float len_m = (live_len > 10.0f) ? live_len : trk_len_m;
  const std::int32_t player_slot = selected_server_model_0055ab00();

  SYSTEMTIME st{};
  ::GetLocalTime(&st);
  char date_buf[32] = {};
  std::snprintf(date_buf, sizeof(date_buf), "%02u/%02u/%04u",
                static_cast<unsigned>(st.wMonth),
                static_cast<unsigned>(st.wDay),
                static_cast<unsigned>(st.wYear));

  // Stock NR2003.exe 00412EF0 HTML 4.0 header.
  std::fprintf(
      fp,
      "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\"\r\n"
      "\t\"http://www.w3.org/TR/REC-html40/strict.dtd\">\r\n"
      "<HTML>\r\n"
      "<HEAD>\r\n"
      "\t<TITLE>Race Results</TITLE>\r\n"
      "\t<META name=\"author\" content=\"Papyrus Racing Games\">\r\n"
      "\t<META name=\"copyright\" content=\"&copy; 2002 Papyrus Racing Games\">\r\n"
      "</HEAD>\r\n"
      "<BODY style=\"background : white\">\r\n");

  if (tab == 1) {
    // Stock Mod2_Laps HTML export (PapyRes 0x5294 / 0x5295 / 0x5296).
    std::fprintf(fp, "<H1>NASCAR Racing 2003 Season Exported Lap Times</H1>\r\n");
    std::fputs("<H3>Track: ", fp);
    weekend_html_write_escaped(fp, trk_name);
    std::fprintf(fp, "</H3>\r\n<H3>Date: %s</H3>\r\n<BR>\r\n<H3>Session: ",
                 date_buf);
    weekend_html_write_escaped(fp, sess_lbl);
    std::fputs("</H3>\r\n<BR>\r\n", fp);

    std::int32_t lap_slot = (player_slot >= 0 && player_slot < 48) ? player_slot : 0;
    char num_buf[16] = {};
    char drv_buf[48] = {};
    hud_fkeys_detail::hud_format_driver_info(lap_slot, player_slot, num_buf,
                                             sizeof(num_buf), drv_buf,
                                             sizeof(drv_buf), false);
    std::fputs("<H3>Driver: #", fp);
    weekend_html_write_escaped(fp, num_buf);
    std::fputc(' ', fp);
    weekend_html_write_escaped(fp, drv_buf);
    std::fputs("</H3>\r\n", fp);

    const std::uint8_t *grid =
        hud_fkeys_detail::hud_session_grid_view(page, false);
    std::uint32_t row_idx = static_cast<std::uint32_t>(lap_slot);
    std::int32_t lap_count =
        grid ? hud_fkeys_detail::hud_grid_lap_count(grid, row_idx) : 0;
    if (lap_count <= 0) {
      const std::uint8_t *fin =
          hud_fkeys_detail::hud_player_finalized_grid(page);
      if (fin) {
        const std::int32_t fin_laps =
            hud_fkeys_detail::hud_grid_lap_count(fin, 0u);
        if (fin_laps > 0) {
          grid = fin;
          row_idx = 0u;
          lap_count = fin_laps;
        }
      }
    }

    std::fprintf(fp,
                 "<TABLE cellpadding=\"2\" cellspacing=\"0\" border=\"0\">\r\n"
                 "<TR><TD>LAP</TD><TD>%s</TD></TR>\r\n",
                 show_speed ? "SPEED" : "TIME");
    for (std::int32_t l = 1; l <= lap_count; ++l) {
      const double lt = hud_fkeys_detail::hud_grid_lap_time(grid, row_idx, l);
      char tbuf[32] = {};
      hud_fkeys_detail::hud_format_lap_or_speed(tbuf, sizeof(tbuf), lt, len_m,
                                                show_speed, metric);
      std::fprintf(fp, "<TR><TD>%d</TD><TD>%s</TD></TR>\r\n",
                   static_cast<int>(l), tbuf);
    }
    std::fputs("</TABLE>\r\n<BR>\r\n", fp);
  } else {
    // Stock Mod1_Standings::exportHTML (0048ED70 -> 0048EEC0 / 0048F530).
    std::fprintf(
        fp, "<H1>NASCAR Racing 2003 Season EXPORTED STANDINGS</H1>\r\n");
    std::fputs("<H3>Track: ", fp);
    weekend_html_write_escaped(fp, trk_name);
    std::fprintf(fp, "</H3>\r\n<H3>Date: %s</H3>\r\n<BR>\r\n<H3>Session: ",
                 date_buf);
    weekend_html_write_escaped(fp, sess_lbl);
    std::fputs("</H3>\r\n<BR>\r\n", fp);

    hud_fkeys_detail::HudResultEntry rows[48];
    std::int32_t sess_kind = 6;
    const std::int32_t count = hud_fkeys_detail::hud_collect_standings(
        page, false, rows, 48, &sess_kind);

    const bool is_race =
        (sess_kind == 7) || (::_stricmp(sess_lbl, "Race") == 0);

    if (is_race) {
      // Build starting grid map from Qualifying session if present.
      std::int32_t start_pos_by_slot[48];
      for (std::int32_t k = 0; k < 48; ++k)
        start_pos_by_slot[k] = 0;
      if (sess_count >= 3) {
        const std::int32_t qual_page = 1;
        hud_fkeys_detail::HudResultEntry qrows[48];
        std::int32_t qkind = 0;
        const std::int32_t qcount = hud_fkeys_detail::hud_collect_standings(
            qual_page, false, qrows, 48, &qkind);
        for (std::int32_t q = 0; q < qcount; ++q) {
          if (qrows[q].car_slot >= 0 && qrows[q].car_slot < 48)
            start_pos_by_slot[qrows[q].car_slot] = q + 1;
        }
      }

      std::int32_t max_laps_led = 0;
      for (std::int32_t i = 0; i < count; ++i) {
        if (rows[i].laps_led > max_laps_led)
          max_laps_led = rows[i].laps_led;
      }

      // Stock 0048F7B0..0048FC78: F, S, #, DRIVER, INTERVAL, LAPS, LED, POINTS, STATUS.
      std::fputs(
          "<TABLE cellpadding=\"2\" cellspacing=\"0\" border=\"0\">\r\n"
          "<TR><TD>F</TD><TD>S</TD><TD>#</TD><TD>DRIVER</TD>"
          "<TD>INTERVAL</TD><TD>LAPS</TD><TD>LED</TD>"
          "<TD>POINTS</TD><TD>STATUS</TD></TR>\r\n",
          fp);
      for (std::int32_t i = 0; i < count; ++i) {
        const auto &e = rows[i];
        const std::int32_t fin_pos = i + 1;
        const std::int32_t start_pos =
            (e.car_slot >= 0 && e.car_slot < 48 &&
             start_pos_by_slot[e.car_slot] > 0)
                ? start_pos_by_slot[e.car_slot]
                : fin_pos;
        char num_buf[16] = {};
        char drv_buf[48] = {};
        hud_fkeys_detail::hud_format_driver_info(e.car_slot, player_slot,
                                                 num_buf, sizeof(num_buf),
                                                 drv_buf, sizeof(drv_buf),
                                                 false);
        char interval_buf[32] = {};
        if (i == 0) {
          if (e.best_lap > 0.001) {
            hud_fkeys_detail::hud_format_lap_or_speed(
                interval_buf, sizeof(interval_buf), e.best_lap, len_m,
                show_speed, metric);
          } else {
            std::snprintf(interval_buf, sizeof(interval_buf), "--");
          }
        } else if (e.laps_down > 0) {
          std::snprintf(interval_buf, sizeof(interval_buf), "-%dL",
                        static_cast<int>(e.laps_down));
        } else if (e.time_val > 0.001f && e.time_val < 100000.0f) {
          std::snprintf(interval_buf, sizeof(interval_buf), "-%.2f",
                        static_cast<double>(e.time_val));
        } else {
          std::snprintf(interval_buf, sizeof(interval_buf), "--.--");
        }
        const bool led_most =
            (max_laps_led > 0 && e.laps_led == max_laps_led);
        const std::int32_t pts =
            weekend_nascar_points_00599610(fin_pos, e.laps_led, led_most);
        const char *const status =
            hud_fkeys_detail::hud_status_label(e.state);

        std::fprintf(fp, "<TR><TD>%d</TD><TD>%d</TD><TD>",
                     static_cast<int>(fin_pos), static_cast<int>(start_pos));
        weekend_html_write_escaped(fp, num_buf);
        std::fputs("</TD><TD>", fp);
        weekend_html_write_escaped(fp, drv_buf);
        std::fprintf(fp,
                     "</TD><TD>%s</TD><TD>%d</TD><TD>%d%s</TD>"
                     "<TD>%d</TD><TD>%s</TD></TR>\r\n",
                     interval_buf, static_cast<int>(e.laps_completed),
                     static_cast<int>(e.laps_led), led_most ? "*" : "",
                     static_cast<int>(pts), status);
      }
      std::fputs("</TABLE>\r\n<BR>\r\n<BR>\r\n", fp);
    } else {
      // Stock 0048F090..0048F309: Practice / Qualifying / Happy Hour / Testing:
      // P, #, DRIVER, TIME.
      std::fputs(
          "<TABLE cellpadding=\"2\" cellspacing=\"0\" border=\"0\">\r\n"
          "<TR><TD>P</TD><TD>#</TD><TD>DRIVER</TD><TD>TIME</TD></TR>\r\n",
          fp);
      for (std::int32_t i = 0; i < count; ++i) {
        const auto &e = rows[i];
        char num_buf[16] = {};
        char drv_buf[48] = {};
        char time_buf[32] = {};
        hud_fkeys_detail::hud_format_driver_info(e.car_slot, player_slot,
                                                 num_buf, sizeof(num_buf),
                                                 drv_buf, sizeof(drv_buf),
                                                 false);
        hud_fkeys_detail::hud_format_lap_or_speed(time_buf, sizeof(time_buf),
                                                  e.best_lap, len_m, show_speed,
                                                  metric);
        std::fprintf(fp, "<TR><TD>%d</TD><TD>", static_cast<int>(i + 1));
        weekend_html_write_escaped(fp, num_buf);
        std::fputs("</TD><TD>", fp);
        weekend_html_write_escaped(fp, drv_buf);
        std::fprintf(fp, "</TD><TD>%s</TD></TR>\r\n", time_buf);
      }
      std::fputs("</TABLE>\r\n<BR>\r\n<BR>\r\n", fp);
    }

    // Stock 0048F310..0048F51F (0x5274 "Weather: %1, %2, %3 %4").
    static const char *const kSkyNames[3] = {"Clear", "Cloudy", "Overcast"};
    static const char *const kWindDirs[8] = {
        "North", "Northeast", "East", "Southeast",
        "South", "Southwest", "West", "Northwest"};
    const char *const sky =
        (cfg.weather_conditions >= 0 && cfg.weather_conditions <= 2)
            ? kSkyNames[cfg.weather_conditions]
            : "Clear";
    const char *const wdir =
        (cfg.wind_direction >= 0 && cfg.wind_direction <= 7)
            ? kWindDirs[cfg.wind_direction]
            : "North";
    const std::int32_t temp_disp =
        metric ? static_cast<std::int32_t>(
                     std::lround((cfg.temperature_f - 32.0) * (5.0 / 9.0)))
               : cfg.temperature_f;
    const std::int32_t wind_disp =
        metric ? static_cast<std::int32_t>(
                     std::lround(cfg.wind_speed_mph * 1.609344))
               : cfg.wind_speed_mph;
    std::fprintf(fp, "<H3>Weather: %s, %d &deg;%c, %s %d %s</H3>\r\n<BR>\r\n",
                 sky, static_cast<int>(temp_disp), metric ? 'C' : 'F', wdir,
                 static_cast<int>(wind_disp), metric ? "kph" : "mph");
  }

  // Stock NR2003.exe 00413030 HTML footer.
  std::fputs("</BODY>\r\n</HTML>\r\n", fp);
  std::fclose(fp);
}

// NR2003.exe 0047C2A0 -> 004E1DD0 -> 004E1360 (tabModularDisplay): switch tab.
void __fastcall weekend_tab_modular_0047c2a0(void *self, void *, Word tab_idx) {
  weekend_select_tab_004e1360(self, static_cast<std::int32_t>(tab_idx));
}

// NR2003.exe 0047C2B0 -> 004E1E40 -> 00489D10 / 00489D60 (btnpagelft=0 /
// btnpagerite=1): step sub-pages within the active ModularDisplay tab
// (BaseSection::pageLeft 004E26C0 / BaseSection::pageRight 004E2700).
void __fastcall weekend_btn_page_step_0047c2b0(void *self, void *, Word dir) {
  auto &wst = g_weekend_state;
  const std::int32_t tab =
      (wst.active_tab >= 0 && wst.active_tab <= 3) ? wst.active_tab : 0;
  const std::int32_t count = weekend_tab_page_count(tab);
  if (dir == 0u) {
    if (wst.tab_page[tab] > 0)
      --wst.tab_page[tab];
  } else if (dir == 1u) {
    if (wst.tab_page[tab] + 1 < count)
      ++wst.tab_page[tab];
  }
  weekend_populate_tab_content(self);
}

// NR2003.exe 0047C2C0..0047C2F0 (btnMDSortBy*): refresh standings/entrants sort.
void __fastcall weekend_btn_sort_0047c2c0(void *self, void *) {
  auto &wst = g_weekend_state;
  wst.standings_sort_col = (wst.standings_sort_col + 1) % 4;
  weekend_populate_tab_content(self);
}

// NR2003.exe 004BD930 -> 004E2040 -> 005713F0 (btnPause).
void __fastcall weekend_btn_pause_004bd930(void *self, void *) {
  if (core::game_background_phase_0055a5a0() != 4 ||
      core::game_background_request_0055a5c0() == 2)
    return;
  if (task_update_available_005f8da0(cell(0x00c6b564u)))
    submit_task_update_005f8e20(cell(0x00c6b564u));
  weekend_sync_accel_and_pause_controls(self);
  weekend_update_session_progress_004df080(self);
}

// NR2003.exe 004BD940 -> 004E2060 -> 00571420 (btnContinue).
void __fastcall weekend_btn_continue_004bd940(void *self, void *) {
  const std::int32_t phase = core::game_background_phase_0055a5a0();
  const std::int32_t sub = core::game_background_request_0055a5c0();
  if (phase != 5 && !(phase == 4 && sub == 2))
    return;
  if (task_update_available_005f8da0(cell(0x00c6f97cu)))
    submit_task_update_005f8e20(cell(0x00c6f97cu));
  weekend_sync_accel_and_pause_controls(self);
  weekend_update_session_progress_004df080(self);
}

// NR2003.exe 004BD870 -> 004E2090 -> 00571450 / 00571480 (btnAccelerateTime).
void __fastcall weekend_btn_accel_time_004bd870(void *self, void *) {
  if (core::game_background_phase_0055a5a0() != 4)
    return;
  const std::int32_t sub = core::game_background_request_0055a5c0();
  if (sub >= 1 && sub <= 2) {
    if (task_update_available_005f8da0(cell(0x00c69078u)))
      submit_task_update_005f8e20(cell(0x00c69078u));
  } else {
    if (task_update_available_005f8da0(cell(0x00c6908cu)))
      submit_task_update_005f8e20(cell(0x00c6908cu));
  }
  weekend_sync_accel_and_pause_controls(self);
  weekend_update_session_progress_004df080(self);
}

// NR2003.exe 004BD8A0 -> 004E20B0 -> 00571450 / 00571480 (btnDecelerateTime).
void __fastcall weekend_btn_decel_time_004bd8a0(void *self, void *) {
  if (core::game_background_phase_0055a5a0() != 4)
    return;
  const std::int32_t sub = core::game_background_request_0055a5c0();
  if (sub >= 1 && sub <= 2) {
    if (task_update_available_005f8da0(cell(0x00c69078u)))
      submit_task_update_005f8e20(cell(0x00c69078u));
  } else {
    if (task_update_available_005f8da0(cell(0x00c6908cu)))
      submit_task_update_005f8e20(cell(0x00c6908cu));
  }
  weekend_sync_accel_and_pause_controls(self);
  weekend_update_session_progress_004df080(self);
}

// NR2003.exe 004BD8B0 -> 004E20D0 -> 00571390 (btnSessionAdv): advance session.
// If the weekend is paused (phase 5, where cmd 90 is masked out by
// command_flags[90] = 0x01000), unpause via cmd 94 (00571420) first and flush
// cmd 90 once phase returns to 4.
void __fastcall weekend_btn_session_adv_004bd8b0(void *self, void *) {
  auto &wst = g_weekend_state;
  const std::int32_t phase = core::game_background_phase_0055a5a0();
  if (phase < 4)
    return;
  std::int32_t count = wst.displayed_session_count;
  if (count < 1 || count > 4)
    count = trksel_compute_session_count(g_trksel_state.cfg);
  std::int32_t current = wst.current_session_idx;
  const std::uint32_t live_idx = network::selected_session_mode_index_0055a6a0();
  if (live_idx != 0xffffffffu && static_cast<std::int32_t>(live_idx) < count)
    current = static_cast<std::int32_t>(live_idx);
  if (current < 0 || current + 1 >= count)
    return;
  const std::int32_t sub = core::game_background_request_0055a5c0();
  if ((phase == 5 || (phase == 4 && sub == 2)) &&
      task_update_available_005f8da0(cell(0x00c6f97cu))) {
    submit_task_update_005f8e20(cell(0x00c6f97cu));
  }
  wst.pending_session_jump = -1;
  wst.pending_session_adv = current + 1;
  weekend_flush_pending_session_commands();
  weekend_sync_accel_and_pause_controls(self);
  weekend_update_session_progress_004df080(self);
}

// NR2003.exe 004DB3F0 -> 004DE200 -> 00571420 + 004DF2FF -> 00571360
// (btnSession1_1..btnSession4_4): jump directly to the clicked session via
// cmd 91 (0x00c691d4 / payload 0x00c6f6a0 -> transfer 0xE ->
// receive_server_mode_004fa910), unpausing first if paused.
void __fastcall weekend_btn_session_jump_004db3f0(void *self, void *,
                                                 Word target_idx) {
  auto &wst = g_weekend_state;
  const std::int32_t phase = core::game_background_phase_0055a5a0();
  if (phase < 4)
    return;
  std::int32_t count = wst.displayed_session_count;
  if (count < 1 || count > 4)
    count = trksel_compute_session_count(g_trksel_state.cfg);
  const std::int32_t idx = static_cast<std::int32_t>(target_idx);
  if (idx < 0 || idx >= count)
    return;
  if (task_update_available_005f8da0(cell(0x00c6f97cu)))
    submit_task_update_005f8e20(cell(0x00c6f97cu));
  wst.pending_session_adv = -1;
  wst.pending_session_jump = idx;
  weekend_flush_pending_session_commands();
  weekend_sync_accel_and_pause_controls(self);
  weekend_update_session_progress_004df080(self);
}

// NR2003.exe 004E2170 -> 00571360(0) (btnRestartWeekend): jump to session 0.
void __fastcall weekend_btn_restart_weekend_004e2170(void *self, void *) {
  weekend_btn_session_jump_004db3f0(self, nullptr, 0u);
}

// NR2003.exe 004E2180 -> 00571360(current) (btnRestartSession): restart current session.
void __fastcall weekend_btn_restart_session_004e2180(void *self, void *) {
  const std::int32_t phase = core::game_background_phase_0055a5a0();
  std::int32_t current = g_weekend_state.current_session_idx;
  if (phase >= 4) {
    const std::uint32_t live_idx = network::selected_session_mode_index_0055a6a0();
    if (live_idx != 0xffffffffu)
      current = static_cast<std::int32_t>(live_idx);
  }
  if (current >= 0)
    weekend_btn_session_jump_004db3f0(self, nullptr, static_cast<Word>(current));
}

void __fastcall replay_edit_handler(void *, void *) {
  auto *const editor = cell(0x008d0040u);
  menus::push_application_view_005fafa0(editor, nullptr);
}

// ===========================================================================
// Replay Studio (replay.win, 008CF768, stock 004B1110..004B4B00)
// ===========================================================================

struct ReplayEntry {
  char filename[128];
  char track[64];
  char player[64];
  char length_str[20];
  std::uint32_t length_key;
};

struct ReplayStudioState {
  void *tbl_replay;
  void *lst_player;
  void *lst_track;
  ReplayEntry entries[128];
  std::int32_t entry_count;
  std::int32_t visible[128];
  std::int32_t visible_count;
  std::int32_t selected_vis;
  char players[64][64];
  std::int32_t player_count;
  std::int32_t filter_player;
  char tracks[64][64];
  std::int32_t track_count;
  std::int32_t filter_track;
  std::int32_t sort_col;
  bool sort_asc;
};

ReplayStudioState g_replay_state = {};

void replay_add_unique(char table[][64], std::int32_t &count,
                       std::int32_t max_count, const char *val) {
  if (!val || val[0] == '\0' || count >= max_count)
    return;
  for (std::int32_t i = 0; i < count; ++i) {
    if (::_stricmp(table[i], val) == 0)
      return;
  }
  std::strncpy(table[count], val, 63u);
  table[count][63] = '\0';
  ++count;
}

void replay_rebuild_table_004b2400() {
  auto &rs = g_replay_state;
  rs.visible_count = 0;
  const char *p_filt =
      (rs.filter_player > 0 && rs.filter_player < rs.player_count)
          ? rs.players[rs.filter_player]
          : nullptr;
  const char *t_filt =
      (rs.filter_track > 0 && rs.filter_track < rs.track_count)
          ? rs.tracks[rs.filter_track]
          : nullptr;

  for (std::int32_t i = 0; i < rs.entry_count; ++i) {
    if (p_filt && ::_stricmp(rs.entries[i].player, p_filt) != 0)
      continue;
    if (t_filt && ::_stricmp(rs.entries[i].track, t_filt) != 0)
      continue;
    rs.visible[rs.visible_count++] = i;
  }

  for (std::int32_t i = 0; i < rs.visible_count; ++i) {
    for (std::int32_t j = i + 1; j < rs.visible_count; ++j) {
      const auto &a = rs.entries[rs.visible[i]];
      const auto &b = rs.entries[rs.visible[j]];
      std::int32_t cmp = 0;
      if (rs.sort_col == 0)
        cmp = ::_stricmp(a.track, b.track);
      else if (rs.sort_col == 1)
        cmp = ::_stricmp(a.player, b.player);
      else if (rs.sort_col == 2)
        cmp = ::_stricmp(a.filename, b.filename);
      else
        cmp = (a.length_key < b.length_key) ? -1
                                            : ((a.length_key > b.length_key) ? 1 : 0);
      if (cmp == 0)
        cmp = ::_stricmp(a.filename, b.filename);
      if ((rs.sort_asc && cmp > 0) || (!rs.sort_asc && cmp < 0)) {
        const std::int32_t tmp = rs.visible[i];
        rs.visible[i] = rs.visible[j];
        rs.visible[j] = tmp;
      }
    }
  }

  if (!rs.tbl_replay)
    return;
  while (menus::column_control_row_count_006090a0(rs.tbl_replay, nullptr) > 0) {
    menus::remove_column_control_row_00608f80(rs.tbl_replay, nullptr, 0);
  }
  for (std::int32_t i = 0; i < rs.visible_count; ++i) {
    const auto &e = rs.entries[rs.visible[i]];
    const std::int32_t row =
        menus::column_control_row_count_006090a0(rs.tbl_replay, nullptr);
    menus::append_column_control_row_00608f60(rs.tbl_replay, nullptr);
    menus::set_column_byte_text_default_00608ea0(
        rs.tbl_replay, nullptr, row, 0,
        reinterpret_cast<const std::uint8_t *>(e.track));
    menus::set_column_byte_text_default_00608ea0(
        rs.tbl_replay, nullptr, row, 1,
        reinterpret_cast<const std::uint8_t *>(e.player));
    menus::set_column_byte_text_default_00608ea0(
        rs.tbl_replay, nullptr, row, 2,
        reinterpret_cast<const std::uint8_t *>(e.filename));
    menus::set_column_byte_text_default_00608ea0(
        rs.tbl_replay, nullptr, row, 3,
        reinterpret_cast<const std::uint8_t *>(e.length_str));
  }
  if (rs.visible_count > 0) {
    rs.selected_vis = 0;
    menus::set_column_control_selection_00608ba0(rs.tbl_replay, nullptr, 0, -1,
                                                 0u);
  } else {
    rs.selected_vis = -1;
  }
}

Word __fastcall replay_on_open_004b11c0(void *self, void *) {
  bind_standard_back_button(self);
  auto &rs = g_replay_state;
  std::memset(&rs, 0, sizeof(rs));
  rs.selected_vis = -1;
  rs.sort_col = 2;
  rs.sort_asc = true;

  rs.tbl_replay = find_layout_control_kind(self, "tblReplay", 0x13u);
  if (!rs.tbl_replay)
    rs.tbl_replay = find_layout_control(self, "tblReplay");
  rs.lst_player = find_layout_control(self, "lstPlayer");
  rs.lst_track = find_layout_control(self, "lstTrack");

  std::strncpy(rs.players[rs.player_count++], "All", 63u);
  std::strncpy(rs.tracks[rs.track_count++], "All", 63u);

  const char *home = ::fileGetHomeDir();
  char pattern[MAX_PATH] = {};
  if (home && home[0] != '\0')
    std::snprintf(pattern, sizeof(pattern), "%s\\replay\\*.rpy", home);
  else
    std::snprintf(pattern, sizeof(pattern), "replay\\*.rpy");

  WIN32_FIND_DATAA fd{};
  HANDLE h = ::FindFirstFileA(pattern, &fd);
  if (h != INVALID_HANDLE_VALUE) {
    do {
      if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
        continue;
      if (rs.entry_count >= 128)
        break;
      auto &e = rs.entries[rs.entry_count++];
      std::memset(&e, 0, sizeof(e));
      std::strncpy(e.filename, fd.cFileName, sizeof(e.filename) - 1);
      e.length_key = fd.nFileSizeLow;
      const std::uint32_t kb = (fd.nFileSizeLow + 1023u) / 1024u;
      std::snprintf(e.length_str, sizeof(e.length_str), "%u KB", kb);

      // Parse "<track>__<player>..." convention when present, or fallback.
      const char *sep = std::strstr(fd.cFileName, "__");
      if (sep && sep > fd.cFileName) {
        const std::size_t tlen =
            static_cast<std::size_t>(sep - fd.cFileName);
        const std::size_t copy_t = (tlen < 63u) ? tlen : 63u;
        std::memcpy(e.track, fd.cFileName, copy_t);
        e.track[copy_t] = '\0';
        const char *pstart = sep + 2;
        const char *pend = std::strchr(pstart, '.');
        const std::size_t plen =
            pend ? static_cast<std::size_t>(pend - pstart) : std::strlen(pstart);
        const std::size_t copy_p = (plen < 63u) ? plen : 63u;
        std::memcpy(e.player, pstart, copy_p);
        e.player[copy_p] = '\0';
      } else {
        std::strncpy(e.track, "Unknown", sizeof(e.track) - 1);
        const char *cur_player =
            reinterpret_cast<const char *>(cell(0x00897f3cu));
        std::strncpy(e.player,
                     (cur_player && cur_player[0] != '\0') ? cur_player
                                                           : "Player",
                     sizeof(e.player) - 1);
      }

      replay_add_unique(rs.players, rs.player_count, 64, e.player);
      replay_add_unique(rs.tracks, rs.track_count, 64, e.track);
    } while (::FindNextFileA(h, &fd));
    ::FindClose(h);
  }

  if (rs.lst_player) {
    menus::clear_file_list_control_006063b0(rs.lst_player, nullptr);
    for (std::int32_t i = 0; i < rs.player_count; ++i)
      append_ascii_to_file_list(rs.lst_player, rs.players[i]);
    menus::set_file_list_selection_00606850(rs.lst_player, nullptr, 0u);
  }
  if (rs.lst_track) {
    menus::clear_file_list_control_006063b0(rs.lst_track, nullptr);
    for (std::int32_t i = 0; i < rs.track_count; ++i)
      append_ascii_to_file_list(rs.lst_track, rs.tracks[i]);
    menus::set_file_list_selection_00606850(rs.lst_track, nullptr, 0u);
  }
  replay_rebuild_table_004b2400();
  return 1u;
}

Word __fastcall replay_on_close_004b1680(void *, void *) {
  g_replay_state.tbl_replay = nullptr;
  g_replay_state.lst_player = nullptr;
  g_replay_state.lst_track = nullptr;
  return 0u;
}

void __fastcall replay_btn_sort_0047c2c0(void *, void *, Word col) {
  auto &rs = g_replay_state;
  const std::int32_t c = static_cast<std::int32_t>(col);
  if (rs.sort_col == c)
    rs.sort_asc = !rs.sort_asc;
  else {
    rs.sort_col = c;
    rs.sort_asc = true;
  }
  replay_rebuild_table_004b2400();
}

void __fastcall replay_ddn_player_0047c2d0(void *, void *, Word) {
  auto &rs = g_replay_state;
  if (!rs.lst_player)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(rs.lst_player, nullptr);
  if (sel >= 0 && sel < rs.player_count) {
    rs.filter_player = sel;
    replay_rebuild_table_004b2400();
  }
}

void __fastcall replay_btn_player_up_0047c2f0(void *, void *) {
  auto &rs = g_replay_state;
  if (rs.player_count <= 0)
    return;
  rs.filter_player = (rs.filter_player + 1) % rs.player_count;
  if (rs.lst_player)
    menus::set_file_list_selection_00606850(
        rs.lst_player, nullptr, static_cast<Word>(rs.filter_player));
  replay_rebuild_table_004b2400();
}

void __fastcall replay_btn_player_dwn_0047c2e0(void *, void *) {
  auto &rs = g_replay_state;
  if (rs.player_count <= 0)
    return;
  rs.filter_player =
      (rs.filter_player > 0) ? (rs.filter_player - 1) : (rs.player_count - 1);
  if (rs.lst_player)
    menus::set_file_list_selection_00606850(
        rs.lst_player, nullptr, static_cast<Word>(rs.filter_player));
  replay_rebuild_table_004b2400();
}

void __fastcall replay_ddn_track_0047c270(void *, void *, Word) {
  auto &rs = g_replay_state;
  if (!rs.lst_track)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(rs.lst_track, nullptr);
  if (sel >= 0 && sel < rs.track_count) {
    rs.filter_track = sel;
    replay_rebuild_table_004b2400();
  }
}

void __fastcall replay_btn_track_up_004b4ab0(void *, void *) {
  auto &rs = g_replay_state;
  if (rs.track_count <= 0)
    return;
  rs.filter_track = (rs.filter_track + 1) % rs.track_count;
  if (rs.lst_track)
    menus::set_file_list_selection_00606850(
        rs.lst_track, nullptr, static_cast<Word>(rs.filter_track));
  replay_rebuild_table_004b2400();
}

void __fastcall replay_btn_track_dwn_0047c280(void *, void *) {
  auto &rs = g_replay_state;
  if (rs.track_count <= 0)
    return;
  rs.filter_track =
      (rs.filter_track > 0) ? (rs.filter_track - 1) : (rs.track_count - 1);
  if (rs.lst_track)
    menus::set_file_list_selection_00606850(
        rs.lst_track, nullptr, static_cast<Word>(rs.filter_track));
  replay_rebuild_table_004b2400();
}

void __fastcall replay_tbl_click_004b2e10(void *, void *, Word row) {
  auto &rs = g_replay_state;
  const std::int32_t r = static_cast<std::int32_t>(row);
  if (r >= 0 && r < rs.visible_count)
    rs.selected_vis = r;
}

// NR2003.exe 0047C2A0 (btnDelete on replay.win): delete selected .rpy file and
// refresh tblReplay.
void __fastcall replay_btn_delete_0047c2a0(void *, void *) {
  auto &rs = g_replay_state;
  if (rs.selected_vis < 0 || rs.selected_vis >= rs.visible_count)
    return;
  const std::int32_t entry_idx = rs.visible[rs.selected_vis];
  if (entry_idx < 0 || entry_idx >= rs.entry_count)
    return;
  const char *const home = file_home_directory_005cfd1a();
  if (home && home[0] != '\0') {
    char full_path[MAX_PATH] = {};
    std::snprintf(full_path, sizeof(full_path), "%s\\replay\\%s", home,
                  rs.entries[entry_idx].filename);
    ::DeleteFileA(full_path);
  }
  for (std::int32_t i = entry_idx; i + 1 < rs.entry_count; ++i)
    rs.entries[i] = rs.entries[i + 1];
  --rs.entry_count;
  if (rs.selected_vis >= rs.visible_count - 1)
    rs.selected_vis = (rs.visible_count > 1) ? (rs.visible_count - 2) : -1;
  replay_rebuild_table_004b2400();
}

// ===========================================================================
// Championship Results (champres.win, 00971F40) & Season Standings
// (champsea.win, 00973210): stock 004D9630 / 004DB7E0 / 004DB3F0 / 004DA250.
// ===========================================================================

struct ChampStandingsState {
  std::int32_t res_sort_col;
  std::int32_t sea_sort_col;
  bool res_sort_asc;
  bool sea_sort_asc;
};

ChampStandingsState g_champ_standings_state = {0, 0, true, true};

Word __fastcall champres_on_open_004d9630(void *self, void *) {
  bind_standard_back_button(self);
  return 1u;
}

Word __fastcall champsea_on_open_004db7e0(void *self, void *) {
  bind_standard_back_button(self);
  return 1u;
}

void __fastcall champres_btn_sort_004db3f0(void *, void *, Word col) {
  auto &cs = g_champ_standings_state;
  const std::int32_t c = static_cast<std::int32_t>(col);
  if (cs.res_sort_col == c)
    cs.res_sort_asc = !cs.res_sort_asc;
  else {
    cs.res_sort_col = c;
    cs.res_sort_asc = true;
  }
}

void __fastcall champsea_btn_sort_004db3f0(void *, void *, Word col) {
  auto &cs = g_champ_standings_state;
  const std::int32_t c = static_cast<std::int32_t>(col);
  if (cs.sea_sort_col == c)
    cs.sea_sort_asc = !cs.sea_sort_asc;
  else {
    cs.sea_sort_col = c;
    cs.sea_sort_asc = true;
  }
}

// NR2003.exe 00488520 -> 004DA250 / 004DA2A7 & 004DC9E0 / 004DC227 (btnExport
// on champres/champsea): prompt wufile.win Save dialog in exports_imports\*.html.
void export_champ_standings_html(const char *file_stem, const char *title) {
  char out_path[MAX_PATH] = {};
  if (!nr2003::core::file_dialog_prompt_export_html(
          out_path, sizeof(out_path), file_stem))
    return;
  if (std::FILE *fp = std::fopen(out_path, "wb")) {
    std::fprintf(fp,
                 "<html><head><title>%s</title></head><body><h2>%s</h2>"
                 "<table border=\"1\"><tr><th>Pos</th><th>Car</th></tr>\n",
                 title, title);
    const std::int32_t count = series_car_count_0056c940(-1);
    for (std::int32_t i = 0; i < count && i < 43; ++i) {
      if (const ProfileCar *car = series_car_0056c9f0(i)) {
        std::fprintf(fp, "<tr><td>%d</td><td>%s</td></tr>\n",
                     static_cast<int>(i + 1), car->filename);
      }
    }
    std::fprintf(fp, "</table></body></html>\n");
    std::fclose(fp);
  }
}

void __fastcall champres_btn_export_004da250(void *, void *) {
  export_champ_standings_html("champres", "NR2003 Championship Race Results");
}

void __fastcall champsea_btn_export_004dc9e0(void *, void *) {
  export_champ_standings_html("champsea", "NR2003 Championship Season Standings");
}

// ===========================================================================
// Championship Schedule Screen (sched.win, 008D10A8, stock 004C01B0 / 004C0690)
// ===========================================================================

struct SchedScreenState {
  void *tbl_events;
  std::int32_t selected_event;
};

SchedScreenState g_sched_state = {nullptr, -1};

void sched_refresh_event_summary(void *self, std::int32_t sel) {
  if (!self)
    return;
  const auto &cs = g_champ_state;
  const char *summary_title = "Event Summary";
  if (sel >= 0 && sel < cs.event_count)
    summary_title = cs.events[sel].name;
  else if (sel >= 0 && sel < g_trksel_state.track_count)
    summary_title = g_trksel_state.tracks[sel].full_name[0]
                        ? g_trksel_state.tracks[sel].full_name
                        : g_trksel_state.tracks[sel].dir_name;
  set_label_ascii(find_layout_control(self, "eventSummary"), summary_title);
  set_label_ascii(find_layout_control(self, "txtWinnerValue"), "--");
  set_label_ascii(find_layout_control(self, "txtPoleValue"), "--");
  set_label_ascii(find_layout_control(self, "txtLapsValue"), "--");
  set_label_ascii(find_layout_control(self, "txtTimeValue"), "--");
  set_label_ascii(find_layout_control(self, "txtAvgSpeedValue"), "--");
  set_label_ascii(find_layout_control(self, "txtMarginValue"), "--");
  set_label_ascii(find_layout_control(self, "txtCautionFlagsValue"), "--");
  set_label_ascii(find_layout_control(self, "txtCautionLapsValue"), "--");
  set_label_ascii(find_layout_control(self, "txtLeadChangesValue"), "--");
}

Word __fastcall sched_on_open_004c01b0(void *self, void *) {
  bind_standard_back_button(self);
  g_sched_state.tbl_events = find_layout_control(self, "tblEvents");
  g_sched_state.selected_event = -1;
  const auto &cs = g_champ_state;
  std::int32_t total = 0;
  if (g_sched_state.tbl_events) {
    menus::clear_file_list_control_006063b0(g_sched_state.tbl_events, nullptr);
    if (cs.event_count > 0) {
      total = cs.event_count;
      for (std::int32_t i = 0; i < cs.event_count; ++i) {
        char row_label[128] = {};
        std::snprintf(row_label, sizeof(row_label), "%d. %s", i + 1,
                      cs.events[i].name);
        append_ascii_to_file_list(g_sched_state.tbl_events, row_label);
      }
      g_sched_state.selected_event =
          (cs.event_idx >= 0 && cs.event_idx < cs.event_count) ? cs.event_idx
                                                               : 0;
    } else if (g_trksel_state.track_count > 0) {
      total = g_trksel_state.track_count;
      for (std::int32_t i = 0; i < g_trksel_state.track_count; ++i) {
        const char *name = g_trksel_state.tracks[i].full_name[0]
                               ? g_trksel_state.tracks[i].full_name
                               : g_trksel_state.tracks[i].dir_name;
        append_ascii_to_file_list(g_sched_state.tbl_events, name);
      }
      g_sched_state.selected_event = 0;
    }
    if (g_sched_state.selected_event >= 0) {
      menus::set_file_list_selection_00606850(
          g_sched_state.tbl_events, nullptr,
          static_cast<Word>(g_sched_state.selected_event));
    }
  }
  char total_buf[32] = {};
  std::snprintf(total_buf, sizeof(total_buf), "%d", total);
  set_label_ascii(find_layout_control(self, "lblTotalEvents"), total_buf);
  sched_refresh_event_summary(self, g_sched_state.selected_event);
  return 1u;
}

Word __fastcall sched_on_close_004c02b0(void *, void *) {
  g_sched_state.tbl_events = nullptr;
  return 0u;
}

void __fastcall sched_tbl_events_004c0690(void *self, void *) {
  if (!g_sched_state.tbl_events)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      g_sched_state.tbl_events, nullptr);
  if (sel >= 0) {
    g_sched_state.selected_event = sel;
    if (sel < g_champ_state.event_count)
      champ_select_event_004d2400(sel);
    sched_refresh_event_summary(self, sel);
  }
}

// ===========================================================================
// Replay Editor Screen (replay_editor.win, 008D0040, stock 004B83E0 / 004BD950)
// ===========================================================================

struct ReplayEditorState {
  void *gfx_portal;
  void *sli_replay;
  std::int32_t last_slider_val;
  std::int32_t last_scrub_val;
  std::int32_t pending_scrub_val;
  std::int32_t active_panel;
  std::int32_t cam_mode;
  std::int32_t focus_car_idx;
  bool cut_mode;
};

ReplayEditorState g_replay_editor_state = {nullptr, nullptr, -1, -1, -1, 0,
                                           0,       0,       false};

// NR2003.exe 00570050: slot 026 (0x00C6901C, float payload 0x00C6FAEC) seek
// replay to normalized fraction [0.0f..1.0f].
bool submit_upper_replay_seek_fraction_00570050(float frac) {
  if (frac < 0.0f)
    frac = 0.0f;
  else if (frac > 1.0f)
    frac = 1.0f;
  if (!task_update_available_005f8da0(cell(0x00c6901cu)))
    return false;
  field<float>(cell(0x00c6faecu), 0) = frac;
  submit_task_update_005f8e20(cell(0x00c6901cu));
  return true;
}

// NR2003.exe 004B9990..004B99E0 + 00500900: compute FullReplayTMaster slider
// value [0..100] with 100 = LIVE.
std::int32_t compute_upper_replay_slider_value_004b99a6(bool is_live) {
  if (is_live)
    return 100;
  const std::int32_t count = field<std::int32_t>(cell(0x00b8e586u), 0);
  const Word cur_frame = field<Word>(cell(0x00b8e59eu), 0);
  if (count <= 1 || cur_frame == 0u)
    return 0;
  const std::int32_t idx = field<std::int32_t>(cell(0x00b8e5a2u), 0);
  const float frac = static_cast<float>(static_cast<double>(idx) /
                                        static_cast<double>(count - 1));
  std::int32_t val = static_cast<std::int32_t>(frac * 100.0f + 0.5f);
  if (val < 0)
    val = 0;
  else if (val > 100)
    val = 100;
  return val;
}

void replay_editor_scrub_to_slider_value(std::int32_t val, bool force_commit) {
  auto &re = g_replay_editor_state;
  if (val < 0)
    val = 0;
  else if (val > 100)
    val = 100;
  if (!force_commit && val == re.last_scrub_val)
    return;
  if (submit_upper_replay_seek_fraction_00570050(static_cast<float>(val) *
                                                 0.01f)) {
    re.last_scrub_val = val;
    re.pending_scrub_val = -1;
    re.last_slider_val = val;
  } else {
    re.pending_scrub_val = val;
  }
}

// NR2003.exe 004B9B60 (FullReplayTMaster 0x0aaa0000): commit seek on release.
void __fastcall replay_editor_sli_replay_commit_004b9b60(void *, void *,
                                                         std::int32_t val) {
  replay_editor_scrub_to_slider_value(val, true);
  g_replay_editor_state.last_scrub_val = -1;
}

// NR2003.exe 004B9BA0 (FullReplayTMaster 0x0aaa2000): real-time scrub during drag.
void __fastcall replay_editor_sli_replay_drag_004b9ba0(void *, void *,
                                                       std::int32_t val) {
  replay_editor_scrub_to_slider_value(val, false);
}

Word __fastcall replay_editor_on_open_004b83e0(void *self, void *) {
  bind_standard_back_button(self);
  auto &re = g_replay_editor_state;
  re.gfx_portal = find_layout_control_kind(self, "gfxPortal", 0x0bu);
  // NR2003.exe 004B88F1 (005FC170): bind FullReplayTMaster slider (kind 0x0e).
  re.sli_replay = find_layout_control_kind(self, "FullReplayTMaster", 0x0eu);
  if (!re.sli_replay)
    re.sli_replay = find_layout_control(self, "FullReplayTMaster");
  re.last_slider_val = -1;
  re.last_scrub_val = -1;
  re.pending_scrub_val = -1;
  re.active_panel = 0;
  re.cut_mode = false;
  auto &wst = g_weekend_state;
  if (re.gfx_portal && !mode_0056e2b0() && menus::renderer_00f5e874) {
    if (!wst.portal_viewer.camera) {
      void *cam = nullptr;
      if (menus::create_renderer_perspective_view_005d4010(&cam) == 1 && cam)
        wst.portal_viewer.camera = cam;
    }
    wst.portal_viewer.vtable = weekend_portal_vtable;
    wst.portal_viewer.last_tick = network::interrupt_count_005f7cd0();
    if (wst.portal_viewer.camera)
      bind_gfx_portal_viewer(re.gfx_portal, &wst.portal_viewer, 1u);
  }
  return 1u;
}

Word __fastcall replay_editor_on_tick_004b8e70(void *, void *) {
  auto &re = g_replay_editor_state;
  if (re.pending_scrub_val >= 0) {
    const std::int32_t pending = re.pending_scrub_val;
    if (submit_upper_replay_seek_fraction_00570050(static_cast<float>(pending) *
                                                   0.01f)) {
      re.last_scrub_val = pending;
      re.pending_scrub_val = -1;
      re.last_slider_val = pending;
    }
  }
  if (void *const sli = re.sli_replay) {
    if (field<std::uint8_t>(sli, 0x1b2) != 0u) {
      re.last_slider_val = -1;
    } else if (re.pending_scrub_val < 0) {
      const bool is_live =
          (core::game_background_phase_0055a5a0() != 1) &&
          ((nr::physics::check_default_model_00502460() & 0xff) == 0);
      const std::int32_t target_val =
          compute_upper_replay_slider_value_004b99a6(is_live);
      if (target_val != re.last_slider_val) {
        re.last_slider_val = target_val;
        auto *const svtbl = field<void *const *>(sli, 0);
        if (svtbl && svtbl[0x74 / 4]) {
          reinterpret_cast<void(__fastcall *)(void *, void *, Word)>(
              svtbl[0x74 / 4])(sli, nullptr, static_cast<Word>(target_val));
        }
      }
    }
  }
  if (re.gfx_portal && g_weekend_state.portal_viewer.camera &&
      field<void *>(cell(0x00c5c280u), 0) != nullptr) {
    auto *const pvt = field<void *const *>(re.gfx_portal, 0);
    if (pvt && pvt[0x78 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvt[0x78 / 4])(
          re.gfx_portal, nullptr);
  }
  return 0u;
}

Word __fastcall replay_editor_on_close_004b8c70(void *, void *) {
  auto &re = g_replay_editor_state;
  if (re.gfx_portal) {
    bind_gfx_portal_viewer(re.gfx_portal, nullptr, 0u);
    re.gfx_portal = nullptr;
  }
  re.sli_replay = nullptr;
  re.last_slider_val = -1;
  re.last_scrub_val = -1;
  re.pending_scrub_val = -1;
  return 0u;
}

// NR2003.exe 004BD950 (replay_editor_controls[0..11]): transport + cut/save.
void __fastcall replay_editor_btn_transport_004bd950(void *, void *, Word cmd) {
  auto &re = g_replay_editor_state;
  switch (cmd) {
  case 0u: submit_upper_task_cmd(0x00c68ff0u); break; // btnrwend
  case 1u: submit_upper_task_cmd(0x00c6777cu); break; // btnrw
  case 2u: submit_upper_task_cmd(0x00c6fb40u); break; // btnrwone
  case 3u: submit_upper_replay_play_pause_cmd(); break; // btnplapaus (0056FBF0 -> 0x00C6A39C)
  case 4u: submit_upper_task_cmd(0x00c6a340u); break; // btnffone
  case 5u: submit_upper_task_cmd(0x00c6fad8u); break; // btnff
  case 6u: submit_upper_task_cmd(0x00c70dd4u); break; // btnffend
  case 8u: re.cut_mode = !re.cut_mode; break;         // btncut
  case 11u: { // btnsave (stock 004B9DC2): prompt wufile.win Save dialog in <home>\replay\*.rpy
    char out_path[MAX_PATH] = {};
    if (nr2003::core::file_dialog_prompt_save_replay(out_path, sizeof(out_path),
                                                     "edited")) {
      submit_save_replay_cmd_0056fb70(out_path, re.cut_mode ? 1u : 0u);
    }
    break;
  }
  default: break;
  }
}

void __fastcall replay_editor_btn_cam_up_004bd900(void *, void *) {
  g_replay_editor_state.cam_mode =
      (g_replay_editor_state.cam_mode + 1) % kWeekendCameraCount;
  if (task_update_available_005f8da0(cell(0x00c6b550u))) {
    field<std::uint32_t>(cell(0x00c6fb1cu), 0) = static_cast<std::uint32_t>(
        kWeekendCameraStockKinds[g_replay_editor_state.cam_mode]);
    submit_task_update_005f8e20(cell(0x00c6b550u));
  }
}

void __fastcall replay_editor_btn_cam_dn_004bd920(void *, void *) {
  g_replay_editor_state.cam_mode =
      (g_replay_editor_state.cam_mode + kWeekendCameraCount - 1) %
      kWeekendCameraCount;
  if (task_update_available_005f8da0(cell(0x00c6b550u))) {
    field<std::uint32_t>(cell(0x00c6fb1cu), 0) = static_cast<std::uint32_t>(
        kWeekendCameraStockKinds[g_replay_editor_state.cam_mode]);
    submit_task_update_005f8e20(cell(0x00c6b550u));
  }
}

void __fastcall replay_editor_btn_drv_up_004bd8b0(void *, void *) {
  submit_upper_task_cmd(0x00c6fb2cu);
}

void __fastcall replay_editor_btn_drv_dn_004bd8c0(void *, void *) {
  submit_upper_task_cmd(0x00c691c0u);
}

void __fastcall replay_editor_btn_panel_select(void *, void *, Word panel_id) {
  g_replay_editor_state.active_panel = static_cast<std::int32_t>(panel_id);
}

// ===========================================================================
// Paint Shop Screen (paint.win, 008CF060, stock 004A93B0 / 004AB260..004ABA40)
// Loads paintkit\play50.dll (GetAP / InitSubscriber / DeInitSubscriber) and
// binds gfx3DPortal for live preview.
// ===========================================================================

struct PaintShopState {
  HMODULE play50_module;
  void *play50_ap;
  bool subscriber_initialized;
  void *gfx_portal;
  void *preview_viewer;
};

PaintShopState g_paint_state = {nullptr, nullptr, false, nullptr, nullptr};

Word __fastcall paint_on_open_004ab260(void *self, void *) {
  bind_standard_back_button(self);
  auto &ps = g_paint_state;
  ps.gfx_portal = find_layout_control_kind(self, "gfx3DPortal", 0x0bu);

  // Stock NR2003.exe 004A93B0..004A9436: resolve play50.dll via paint.ini [DLLs]
  // (default <home>\paintkit\play50.dll), then call GetAP() + InitSubscriber().
  if (!ps.play50_module) {
    const char *const home = file_home_directory_005cfd1a();
    char ini_path[MAX_PATH] = {};
    char dll_path[MAX_PATH] = {};
    if (home && home[0] != '\0') {
      std::snprintf(ini_path, sizeof(ini_path), "%s\\paintkit\\paint.ini", home);
      char configured[MAX_PATH] = {};
      ::GetPrivateProfileStringA("DLLs", "play50.dll", "", configured,
                                 sizeof(configured), ini_path);
      if (configured[0] != '\0') {
        std::snprintf(dll_path, sizeof(dll_path), "%s", configured);
      } else {
        std::snprintf(dll_path, sizeof(dll_path), "%s\\paintkit\\play50.dll",
                      home);
      }
    } else {
      std::snprintf(dll_path, sizeof(dll_path), "paintkit\\play50.dll");
    }

    ps.play50_module = ::LoadLibraryA(dll_path);
    if (ps.play50_module) {
      using GetApFn = void *(__cdecl *)();
      using InitSubFn = std::uint8_t(__cdecl *)(void *);
      const auto get_ap = reinterpret_cast<GetApFn>(
          ::GetProcAddress(ps.play50_module, "GetAP"));
      const auto init_sub = reinterpret_cast<InitSubFn>(
          ::GetProcAddress(ps.play50_module, "InitSubscriber"));
      if (get_ap) {
        ps.play50_ap = get_ap();
        if (init_sub && ps.play50_ap)
          ps.subscriber_initialized = (init_sub(ps.play50_ap) != 0);
      }
    }
  }
  return 1u;
}

Word __fastcall paint_on_tick_004aba40(void *, void *) {
  auto &ps = g_paint_state;
  if (ps.gfx_portal && !mode_0056e2b0()) {
    auto *const pvt = field<void *const *>(ps.gfx_portal, 0);
    if (pvt && pvt[0x78 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvt[0x78 / 4])(
          ps.gfx_portal, nullptr);
  }
  return 0u;
}

Word __fastcall paint_on_close_004ab8e0(void *, void *) {
  auto &ps = g_paint_state;
  if (ps.gfx_portal) {
    bind_gfx_portal_viewer(ps.gfx_portal, nullptr, 0u);
    ps.gfx_portal = nullptr;
  }
  if (ps.play50_module) {
    if (ps.subscriber_initialized && ps.play50_ap) {
      using DeInitSubFn = void(__cdecl *)(void *);
      if (const auto deinit_sub = reinterpret_cast<DeInitSubFn>(
              ::GetProcAddress(ps.play50_module, "DeInitSubscriber"))) {
        deinit_sub(ps.play50_ap);
      }
    }
    ::FreeLibrary(ps.play50_module);
    ps.play50_module = nullptr;
    ps.play50_ap = nullptr;
    ps.subscriber_initialized = false;
  }
  return 0u;
}

// Common navigation controls for upper screens without explicit Exit/Back rows.
const ProfileControlEntry common_back_controls[] = {
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnExit", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 007409B0 (player.win) + Back/Done navigation.
const ProfileControlEntry player_controls[] = {
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_on_done_004af530), 0u},
    {"btnCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnPrevPlayer", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_btn_prev_player_004af630), 0u},
    {"btnNextPlayer", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_btn_next_player_004af710), 0u},
    {"btnNewPlayer", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_btn_new_player_004af960), 0u},
    {"btnDeletePlayer", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_btn_delete_player_004af9d0), 0u},
    {"lstSeriesSelection", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_lst_series_004b03f0), 0u},
    {"lstPlayer", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_lst_player_004af7c0), 0u},
    {"btnPrevCarFile", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_btn_prev_car_004afac0), 0u},
    {"lstCarFileSelection", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_lst_car_004afaf0), 0u},
    {"btnNextCarFile", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_btn_next_car_004afb20), 0u},
    {"radVehicleSelection", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<const void *>(&player_rad_vehicle_004b03d0), 0u},
    {"btnViewRecords", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&player_btn_view_records_004af940), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 00740D80 (replay.win) + Back/Edit/Sort/Filter navigation.
const ProfileControlEntry replay_controls[] = {
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnExit", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnEdit", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_edit_handler), 0u},
    {"btnDelete", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_btn_delete_0047c2a0), 0u},
    {"btnTrack", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_btn_sort_0047c2c0), 0u},
    {"btnPlayer", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_btn_sort_0047c2c0), 1u},
    {"btnFilename", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_btn_sort_0047c2c0), 2u},
    {"btnLength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_btn_sort_0047c2c0), 3u},
    {"ddnPlayer", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&replay_ddn_player_0047c2d0), 0u},
    {"btnPlayerUp", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_btn_player_up_0047c2f0), 0u},
    {"btnPlayerDwn", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_btn_player_dwn_0047c2e0), 0u},
    {"ddnTrack", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&replay_ddn_track_0047c270), 0u},
    {"btnTrackUp", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_btn_track_up_004b4ab0), 0u},
    {"btnTrackDwn", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_btn_track_dwn_0047c280), 0u},
    {"tblReplay", 0x0aaa4001u, 4u, nullptr,
     reinterpret_cast<const void *>(&replay_tbl_click_004b2e10), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 00742E78 (shared by all 6 trksel_*.win screens).
const ProfileControlEntry trksel_controls[] = {
    {"btnExit", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnExitHost", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnExitClient", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnContinue", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&trksel_continue_handler), 0u},
    {"ddnTrkSel", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_ddn_trksel_004c7830), 0u},
    {"btnDnTrkSel", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_updn_trksel_004c7ad0), 0u},
    {"btnUpTrkSel", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_updn_trksel_004c7ad0), 1u},
    // Championship Season / Schedule / Event selectors (trksel_champ.lyt).
    {"ddnSeason", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&champ_ddn_season_004d2500), 0u},
    {"ddnSchedule", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&champ_ddn_schedule_004d2550), 0u},
    {"ddnEvent", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&champ_ddn_event_004d25a0), 0u},
    {"btnDnEvent", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champ_btn_updn_event_004d2600), 0u},
    {"btnUpEvent", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champ_btn_updn_event_004d2600), 1u},
    {"btnShowAllOptions", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&trksel_show_all_004c7ec0), 0u},
    {"btnHideAllOptions", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&trksel_hide_all_004c7ee0), 0u},
    // Settings controls (NR2003.exe 00742E78 -> 004C7F00..004C92A0).
    {"chkQuickRace", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_quick_race_004c7f00), 0u},
    {"btnDnPractLength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_pract_length_004c7f80), 0u},
    {"btnUpPractLength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_pract_length_004c7f80), 1u},
    {"btnDnWarmupLength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_warmup_length_004c80c0), 0u},
    {"btnUpWarmupLength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_warmup_length_004c80c0), 1u},
    {"btnDnRaceLength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_race_length_004c8210), 0u},
    {"btnUpRaceLength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_race_length_004c8210), 1u},
    {"ddnPitStopFrequency", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_ddn_pit_stop_freq_004c8330), 0u},
    {"chkCompOpponents", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_comp_opponents_004c8410), 0u},
    {"ddnRoster", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_ddn_roster_004c8550), 0u},
    {"btnDnNumber", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_number_004c86e0), 0u},
    {"btnUpNumber", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_number_004c86e0), 1u},
    {"btnDnOppStrength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_opp_strength_004c8820), 0u},
    {"btnUpOppStrength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_opp_strength_004c8820), 1u},
    {"chkAdaptiveSpeedControl", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_adaptive_speed_004c8900), 0u},
    {"radAIStrength", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_rad_ai_strength_004c8970), 0u},
    {"chkFullPaceLap", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_full_pace_lap_004c89e0), 0u},
    {"chkYellowFlags", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_yellow_flags_004c8aa0), 0u},
    {"chkDoubleFileRestarts", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_double_file_004c8b10), 0u},
    {"chkFixedSetup", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_fixed_setup_004c8b80), 0u},
    {"ddnFixedSetup", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_ddn_fixed_setup_004c8c20), 0u},
    {"radDrivingMode", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_rad_driving_mode_004c8d00), 0u},
    {"ddnDamage", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_ddn_damage_004c8d70), 0u},
    {"chkMechFailures", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_mech_failures_004c8e50), 0u},
    {"chkHardcoreMode", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_hardcore_mode_004c8ec0), 0u},
    {"ddnHardcoreMode", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_ddn_hardcore_mode_004c8f80), 0u},
    {"chkDynamicWeather", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_chk_dynamic_weather_004c9090), 0u},
    {"ddnConditions", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_ddn_conditions_004c90f0), 0u},
    {"btnDnTemperature", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_temperature_004c9150), 0u},
    {"btnUpTemperature", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_temperature_004c9150), 1u},
    {"ddnWindDirection", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&trksel_ddn_wind_direction_004c9230), 0u},
    {"btnDnWindSpeed", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_wind_speed_004c92a0), 0u},
    {"btnUpWindSpeed", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&trksel_btn_wind_speed_004c92a0), 1u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 007461C0 (champres.win): Export, Done/Back, and 9 sort columns.
const ProfileControlEntry champres_controls[] = {
    {"btnExport", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_export_004da250), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnFinishPosition", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_sort_004db3f0), 0u},
    {"btnStartPosition", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_sort_004db3f0), 1u},
    {"btnVehicleNumber", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_sort_004db3f0), 2u},
    {"btnDriver", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_sort_004db3f0), 3u},
    {"btnInterval", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_sort_004db3f0), 4u},
    {"btnLaps", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_sort_004db3f0), 5u},
    {"btnLapsLed", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_sort_004db3f0), 6u},
    {"btnPoints", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_sort_004db3f0), 8u},
    {"btnQualifying", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champres_btn_sort_004db3f0), 9u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 00746638 (champsea.win): Export, Done/Back, and 18 sort columns.
const ProfileControlEntry champsea_controls[] = {
    {"btnExport", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_export_004dc9e0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnPosition", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 0u},
    {"btnVehicleNumber", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 1u},
    {"btnDriver", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 2u},
    {"btnPoints", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 3u},
    {"btnNext", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 4u},
    {"btnLeader", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 5u},
    {"btnStarts", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 6u},
    {"btnPolePositions", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 7u},
    {"btnWins", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 8u},
    {"btnTop5", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 9u},
    {"btnTop10", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 10u},
    {"btnDNF", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 11u},
    {"btnLapsCompleted", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 12u},
    {"btnPercentLapsCompleted", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 13u},
    {"btnLapsLed", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 14u},
    {"btnPercentLapsLed", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 15u},
    {"btnRacesLed", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 16u},
    {"btnPercentRacesLed", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&champsea_btn_sort_004db3f0), 17u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 00746030 (driving_school.win): lesson replay & waypoint controls.
const ProfileControlEntry driving_school_controls[] = {
    {"btnrwend", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&driving_school_btn_cmd_004d8ce0), 0u},
    {"btnRestartWaypoint", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&driving_school_btn_cmd_004d8ce0), 1u},
    {"btnplapaus", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&driving_school_btn_cmd_004d8ce0), 2u},
    {"btnNextWaypoint", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&driving_school_btn_cmd_004d8ce0), 3u},
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnExit", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 0074271C (sched.win): event schedule table + Back/Done/Exit.
const ProfileControlEntry sched_controls[] = {
    {"tblEvents", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<const void *>(&sched_tbl_events_004c0690), 0u},
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnExit", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 00741920 (replay_editor.win): transport, camera/focus, panel tabs.
const ProfileControlEntry replay_editor_controls[] = {
    {"btnrwend", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 0u},
    {"btnrw", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 1u},
    {"btnrwone", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 2u},
    {"btnplapaus", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 3u},
    {"btnffone", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 4u},
    {"btnff", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 5u},
    {"btnffend", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 6u},
    {"btnMark", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 7u},
    {"btncut", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 8u},
    {"btnCopy", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 9u},
    {"btnPaste", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 10u},
    {"btnsave", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_transport_004bd950), 11u},
    {"btn_reStamp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 0u},
    {"btn_reSound", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 1u},
    {"btn_reText", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 2u},
    {"btn_reFade", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 3u},
    {"btn_reCamera", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 4u},
    {"btn_reCar", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 5u},
    {"btn_rePlayback", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 6u},
    {"btn_reWaypoint", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 7u},
    {"btn_reToggle", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 8u},
    {"btn_reVolume", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 9u},
    {"btn_reSummary", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_panel_select), 10u},
    {"btnCamUp", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_cam_up_004bd900), 0u},
    {"btnCamDwn", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_cam_dn_004bd920), 0u},
    {"btndrvrup", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_drv_up_004bd8b0), 0u},
    {"btndrvrdwn", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_btn_drv_dn_004bd8c0), 0u},
    {"FullReplayTMaster", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_sli_replay_commit_004b9b60),
     0u},
    {"FullReplayTMaster", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<const void *>(&replay_editor_sli_replay_drag_004b9ba0),
     0u},
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {"btnExit", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&ui_screen_pop_0), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 00747280 (weekend.win): replay transport, btnfull -> fullrpy.win,
// camera/car focus controls, Drive/Garage/Options/TechReport/Back.
const ProfileControlEntry weekend_controls[] = {
    {"btnrwend", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 0u},
    {"btnrw", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 1u},
    {"btnrwone", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 2u},
    {"btnplapaus", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 3u},
    {"btnffone", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 4u},
    {"btnslomotion", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 5u},
    {"btnff", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 6u},
    {"btnffend", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 7u},
    {"btncut", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 8u},
    {"btnsave", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 9u},
    {"btnfull", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_replay_cmd_00488530), 10u},
    {"ddncameraName", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&weekend_ddn_camera_004e3300), 0u},
    {"btnCamDwn", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_cam_step_004e3310), 0u},
    {"btnCamUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_cam_step_004e3310), 1u},
    {"ddncameraFocus", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<const void *>(&weekend_ddn_focus_004bd880), 0u},
    {"btndrvrdwn", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_focus_step_0047c290), 0u},
    {"btndrvrup", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_focus_step_0047c290), 1u},
    {"tabModularDisplay", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<const void *>(&weekend_tab_modular_0047c2a0), 0u},
    {"btnpagelft", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_page_step_0047c2b0), 0u},
    {"btnpagerite", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_page_step_0047c2b0), 1u},
    {"btnMDSortByLap", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_sort_0047c2c0), 0u},
    {"btnMDSortByTime", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_sort_0047c2c0), 0u},
    {"btnMDSortByCarNum", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_sort_0047c2c0), 0u},
    {"btnMDSortByDriver", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_sort_0047c2c0), 0u},
    {"btnMDSortByPing", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_sort_0047c2c0), 0u},
    {"btnMDSortByQuality", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_sort_0047c2c0), 0u},
    {"btnExport", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_export_004bd8d0), 0u},
    {"btnLive", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_live_004b4ab0), 0u},
    {"btnIncF", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_inc_f_004bd8c0), 0u},
    {"btnIncB", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_inc_b_004bd8e0), 0u},
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_on_back_004e19f0), 0u},
    {"btnExit", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_on_back_004e19f0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_on_back_004e19f0), 0u},
    {"btnPause", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_pause_004bd930), 0u},
    {"btnContinue", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_continue_004bd940), 0u},
    {"btnAccelerateTime", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_accel_time_004bd870), 0u},
    {"btnDecelerateTime", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_decel_time_004bd8a0), 0u},
    {"btnOptions", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_options_004bd8f0), 0u},
    {"btnCarSetup", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_carsetup_004bd910), 0u},
    {"btnTechReport", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_tech_report_004bd900), 0u},
    {"btnSessionAdv", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_adv_004bd8b0), 0u},
    {"btnSession1_1", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 0u},
    {"btnSession1_2", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 0u},
    {"btnSession2_2", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 1u},
    {"btnSession1_3", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 0u},
    {"btnSession2_3", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 1u},
    {"btnSession3_3", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 2u},
    {"btnSession1_4", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 0u},
    {"btnSession2_4", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 1u},
    {"btnSession3_4", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 2u},
    {"btnSession4_4", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_session_jump_004db3f0), 3u},
    {"btnRestartSession", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_restart_session_004e2180), 0u},
    {"btnRestartWeekend", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_restart_weekend_004e2170), 0u},
    {"btnMDSortByTime", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<const void *>(&weekend_btn_sort_by_time_0048c840), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// 15 Upper UI Screen ProfileCache descriptors (exact stock .win/.lyt names).
ProfileCacheDescriptor cache_paint_007407a8 = {
    "paint.win", nullptr, common_back_controls, "paint.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_player_00740adc = {
    "player.win", nullptr, player_controls, "player.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_replay_00740ee8 = {
    "replay.win", nullptr, replay_controls, "replay.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_replay_editor_00741e8c = {
    "replay_editor.win", nullptr, replay_editor_controls, "replay_editor.lyt",
    nullptr, &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_sched_00742764 = {
    "sched.win", nullptr, sched_controls, "sched.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_trksel_mult1_00743968 = {
    "trksel_mult.win", nullptr, trksel_controls, "trksel_mult.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_trksel_mult2_0074405c = {
    "trksel_mult.win", nullptr, trksel_controls, "trksel_mult.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_trksel_mult3_007446ec = {
    "trksel_mult.win", nullptr, trksel_controls, "trksel_mult.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_trksel_test_00744df4 = {
    "trksel_test.win", nullptr, trksel_controls, "trksel_test.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_trksel_single_0074507c = {
    "trksel_single.win", nullptr, trksel_controls, "trksel_single.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_trksel_champ_00745848 = {
    "trksel_champ.win", nullptr, trksel_controls, "trksel_champ.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_driving_school_007460bc = {
    "driving_school.win", nullptr, driving_school_controls, "driving_school.lyt",
    nullptr, &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_champres_00746300 = {
    "champres.win", nullptr, champres_controls, "champres.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_champsea_00746850 = {
    "champsea.win", nullptr, champsea_controls, "champsea.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};
ProfileCacheDescriptor cache_weekend_00747640 = {
    "weekend.win", nullptr, weekend_controls, "weekend.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

template <ProfileCacheDescriptor *Cache, Word SectionVA,
          auto OnOpen = &vtbl_ret0_one, auto OnClose = &vtbl_ret0,
          auto OnTick = &vtbl_ret0, auto OnBack = &ui_screen_pop_0,
          auto OnAdvance = &vtbl_ret0,
          auto GetDims = &menus::application_profile_bounds_0045b040>
struct UpperScreenVtable {
  static void *__fastcall get_cache(void *, void *) { return Cache; }
  static void *__fastcall get_section(void *, void *) {
    return cell(SectionVA);
  }
  static inline const void *const table[42] = {
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 0
      reinterpret_cast<const void *>(&vtbl_ret16),                        // 1
      reinterpret_cast<const void *>(&vtbl_ret4),                         // 2
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 3
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 4
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 5
      reinterpret_cast<const void *>(&vtbl_ret4),                         // 6
      reinterpret_cast<const void *>(
          &menus::destroy_application_profile_005fb750),                  // 7
      reinterpret_cast<const void *>(OnOpen),                             // 8 onOpen
      reinterpret_cast<const void *>(OnClose),                            // 9 onClose
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 10 onUpdate
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 11
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 12
      reinterpret_cast<const void *>(OnTick),                             // 13 onTick
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 14
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 15
      reinterpret_cast<const void *>(&upper_screen_on_event_004c1960),    // 16 onEvent
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 17
      reinterpret_cast<const void *>(
          &menus::push_application_view_005fafa0),                        // 18
      reinterpret_cast<const void *>(
          &menus::pop_application_view_005fb000),                         // 19
      reinterpret_cast<const void *>(
          &menus::clear_application_view_005fb020),                       // 20
      reinterpret_cast<const void *>(
          &menus::replace_application_view_005fafd0),                     // 21
      reinterpret_cast<const void *>(
          &menus::prepare_application_profile_005faec0),                  // 22
      reinterpret_cast<const void *>(
          &menus::finish_application_profile_005faf20),                   // 23
      reinterpret_cast<const void *>(
          &menus::run_application_profile_005faf50),                      // 24
      reinterpret_cast<const void *>(GetDims),                            // 25
      reinterpret_cast<const void *>(&get_cache),                         // 26
      reinterpret_cast<const void *>(&get_section),                       // 27
      reinterpret_cast<const void *>(&vtbl_ret0_one),                     // 28 canActivate
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 29
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 30
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 31
      reinterpret_cast<const void *>(OnBack),                             // 32 onBack
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 33
      reinterpret_cast<const void *>(OnAdvance),                          // 34 onAdvance
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 35
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 36
      reinterpret_cast<const void *>(&vtbl_ret4),                         // 37
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 38
      reinterpret_cast<const void *>(&vtbl_ret4),                         // 39
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 40
      reinterpret_cast<const void *>(&vtbl_ret0),                         // 41
  };
};
#endif

inline const void *profile_vtable() {
#if defined(NR2003_SERVER_FOREGROUND)
  return server_application_profile_vtable;
#else
  return menus::application_profile_table_006f8db8;
#endif
}

#if defined(NR2003_SERVER_FOREGROUND)
#define UPPER_SCREEN_VTBL(cache_sym, sec_va) server_application_profile_vtable
#define UPPER_SCREEN_VTBL_EX(cache_sym, sec_va, on_open, on_close, on_tick,    \
                             on_back)                                          \
  server_application_profile_vtable
#else
#define UPPER_SCREEN_VTBL(cache_sym, sec_va)                                   \
  UpperScreenVtable<&cache_sym, sec_va>::table
#define UPPER_SCREEN_VTBL_EX(cache_sym, sec_va, on_open, on_close, on_tick,    \
                             on_back)                                          \
  UpperScreenVtable<&cache_sym, sec_va, on_open, on_close, on_tick,            \
                    on_back>::table
#endif

const void *const chat_command_vtable[4] = {
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
};

const void *const admin_command_vtable[12] = {
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret16),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret16),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret16),
};

#if !defined(NR2003_SERVER_FOREGROUND)
// NR2003.exe 006F4C70 (PitEnter) & 006F4F80 (PacePitEnter) recovered AI state
// methods and 28-slot vtables (matching stock 005288B0..00528D3F & 00529490..005295BF).

float pit_wrap_track_pos(float pos) {
  const float len = nr::physics::track_length_00516e1a();
  if (len <= 0.0f)
    return pos;
  while (pos < 0.0f)
    pos += len;
  while (pos >= len)
    pos -= len;
  return pos;
}

float pit_wrap_track_pair(float a, float b) {
  const float len = nr::physics::track_length_00516e1a();
  float d = a - b;
  if (len <= 0.0f)
    return d;
  const float half = len * 0.5f;
  if (d > half)
    d -= len;
  else if (d < -half)
    d += len;
  return d;
}

float pit_selection_speed_mps(std::uint8_t *pit) {
  if (!pit)
    return 0.0f;
  auto *const seg = reinterpret_cast<std::uint8_t *>(
      nr::physics::pit_lane_map_00bdbd98.segment_00536260(
          field<std::int32_t>(pit, 0)));
  if (!seg)
    return 0.0f;
  return field<float>(seg, 0x2b) * 0.44704f;
}

// Shared 19 stock leaf/forwarding slots (00526740..00526930, 005296B0..00529770)
// implemented as MSVC __fastcall (identical ECX-this + ret N ABI to __thiscall).
void __fastcall pit_no_action_005296b0(void *, void *, Word) {}
Word __fastcall pit_zero_005296c0(void *, void *) { return 0u; }
std::uint8_t __fastcall pit_path_is_spline_00529760(void *, void *) {
  return 1u;
}
double __fastcall pit_stall_lookahead_00529770(void *, void *, Word) {
  return static_cast<double>(__builtin_bit_cast(float, 0x42accccdu)); // 86.4f
}
Word __fastcall pit_stop_kind_005296d0(void *, void *, Word) { return 3u; }
std::uint8_t __fastcall pit_false_005296e0(void *, void *, Word) { return 0u; }
Word __fastcall pit_identity_005296f0(void *, void *, Word v) { return v; }

std::uint8_t *pit_resolve_path(void *self, std::uint8_t *car) {
  auto *const vt = field<void *const *>(self, 0);
  if (vt && vt[0x4c / 4]) {
    return reinterpret_cast<std::uint8_t *(__fastcall *)(void *, void *,
                                                         std::uint8_t *)>(
        vt[0x4c / 4])(self, nullptr, car);
  }
  return field<std::uint8_t *>(car, 0x13bb);
}

void __fastcall pit_forward_00526740(void *self, void *, std::uint8_t *car,
                                     Word a, Word b, Word c, Word d) {
  if (auto *const p = pit_resolve_path(self, car)) {
    auto *const pvt = field<void *const *>(p, 0);
    if (pvt && pvt[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *, Word,
                                          Word, Word, Word)>(pvt[0x0c / 4])(
          p, nullptr, car, a, b, c, d);
  }
}

void __fastcall pit_forward_00526770(void *self, void *, std::uint8_t *car,
                                     Word a, Word b, Word c, Word d) {
  if (auto *const p = pit_resolve_path(self, car)) {
    auto *const pvt = field<void *const *>(p, 0);
    if (pvt && pvt[0x10 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *, Word,
                                          Word, Word, Word)>(pvt[0x10 / 4])(
          p, nullptr, car, a, b, c, d);
  }
}

void __fastcall pit_forward_00526800(void *self, void *, std::uint8_t *car,
                                     Word a, Word b, Word c, Word d) {
  if (auto *const p = pit_resolve_path(self, car)) {
    auto *const pvt = field<void *const *>(p, 0);
    if (pvt && pvt[0x14 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *, Word,
                                          Word, Word, Word)>(pvt[0x14 / 4])(
          p, nullptr, car, a, b, c, d);
  }
}

double __fastcall pit_forward_00526830(void *self, void *, std::uint8_t *car,
                                       Word a, Word b, Word c) {
  if (auto *const p = pit_resolve_path(self, car)) {
    auto *const pvt = field<void *const *>(p, 0);
    if (pvt && pvt[0x18 / 4])
      return reinterpret_cast<double(__fastcall *)(void *, void *,
                                                   std::uint8_t *, Word, Word,
                                                   Word)>(pvt[0x18 / 4])(
          p, nullptr, car, a, b, c);
  }
  return 0.0;
}

double __fastcall pit_forward_00526860(void *self, void *, std::uint8_t *car,
                                       Word a) {
  if (auto *const p = pit_resolve_path(self, car)) {
    auto *const pvt = field<void *const *>(p, 0);
    if (pvt && pvt[0x1c / 4])
      return reinterpret_cast<double(__fastcall *)(void *, void *,
                                                   std::uint8_t *, Word)>(
          pvt[0x1c / 4])(p, nullptr, car, a);
  }
  return 0.0;
}

void __fastcall pit_forward_005268c0(void *self, void *, std::uint8_t *car,
                                     Word a, Word b) {
  if (auto *const p = pit_resolve_path(self, car)) {
    auto *const pvt = field<void *const *>(p, 0);
    if (pvt && pvt[0x38 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *, Word,
                                          Word)>(pvt[0x38 / 4])(p, nullptr, car,
                                                                a, b);
  }
}

double __fastcall pit_forward_005268f0(void *self, void *, std::uint8_t *car,
                                       Word a) {
  if (auto *const p = pit_resolve_path(self, car)) {
    auto *const pvt = field<void *const *>(p, 0);
    if (pvt && pvt[0x3c / 4])
      return reinterpret_cast<double(__fastcall *)(void *, void *,
                                                   std::uint8_t *, Word)>(
          pvt[0x3c / 4])(p, nullptr, car, a);
  }
  return 0.0;
}

double __fastcall pit_forward_00526910(void *self, void *, std::uint8_t *car,
                                       Word a) {
  if (auto *const p = pit_resolve_path(self, car)) {
    auto *const pvt = field<void *const *>(p, 0);
    if (pvt && pvt[0x40 / 4])
      return reinterpret_cast<double(__fastcall *)(void *, void *,
                                                   std::uint8_t *, Word)>(
          pvt[0x40 / 4])(p, nullptr, car, a);
  }
  return 0.0;
}

void __fastcall pit_forward_00526930(void *self, void *, std::uint8_t *car,
                                     Word a, Word b, Word c) {
  if (auto *const p = pit_resolve_path(self, car)) {
    auto *const pvt = field<void *const *>(p, 0);
    if (pvt && pvt[0x48 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *, Word,
                                          Word, Word)>(pvt[0x48 / 4])(
          p, nullptr, car, a, b, c);
  }
}

float pit_enter_approach_accel_005281a0(std::uint8_t *car) {
  const float speed = field<float>(car, 0x1862);
  const float dist = field<float>(car, 0x1ca2);
  float base_acc = field<float>(car, 0x1972);
  if (field<Word>(car, 0x04) == 0u)
    base_acc = __builtin_bit_cast(float, 0x3b94accbu);
  const float dist_floor = __builtin_bit_cast(float, 0xc1a00000u); // -20.0f
  if (dist <= 0.1f && dist >= dist_floor)
    return -speed;
  const float decel = -(speed * speed) / (2.0f * dist);
  const float upper = __builtin_bit_cast(float, 0xbb2d7442u);
  const float lower = __builtin_bit_cast(float, 0xbb94accbu);
  const float blend_scale = __builtin_bit_cast(float, 0x44043d7au);
  if (decel >= upper)
    return base_acc;
  if (decel <= lower)
    return decel;
  return base_acc - ((lower - base_acc) * (decel - upper) * blend_scale);
}

void pit_enter_cap_pacing_speed_00529400(float bonus, float *target) {
  if (*target < 0.0f)
    *target = 0.0f;
  const float pace_mph = field<float>(
      reinterpret_cast<void *>(nr::physics::coefficient_records_0074aa70),
      0x610);
  const float cap = pace_mph * 0.44704f + bonus;
  if (cap > 0.0f && cap < *target)
    *target = cap;
}

void pit_enter_update_distance_00528b00(std::uint8_t *car) {
  auto *const ref_path = field<std::uint8_t *>(car, 0x13a3);
  if (!ref_path)
    return;
  auto *const rvt = field<void *const *>(ref_path, 0);
  Word out_s = 0u;
  Word out_b = 0u;
  Word out_c = 0u;
  if (rvt && rvt[0x14 / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *, Word *,
                                        Word *, Word *)>(rvt[0x14 / 4])(
        ref_path, nullptr, car, &out_s, &out_b, &out_c);
  }
  auto *const pit_path = field<std::uint8_t *>(car, 0x13bb);
  if (!pit_path)
    return;
  auto *const pvt = field<void *const *>(pit_path, 0);
  if (pvt && pvt[0x3c / 4]) {
    const double d =
        reinterpret_cast<double(__fastcall *)(void *, void *, std::uint8_t *,
                                              Word)>(pvt[0x3c / 4])(
            pit_path, nullptr, car, out_s);
    field<float>(car, 0x1ca2) = static_cast<float>(d);
  }
}

// Slot 0 (+0x00): Main 005288B0 (PitEnter::begin)
void __fastcall begin_pit_enter_005288b0(void *self, void *,
                                         std::uint8_t *car) {
  if (field<std::uint8_t>(cell(0x00bdbdd3u), 0) != 0u) {
    field<std::uint8_t *>(car, 0x13bb) = select_pit_path_00526400(car);
  } else {
    auto *const pit = field<Word *>(car, 0x21e8);
    const Word idx = pit ? *pit : 0u;
    field<std::uint8_t *>(car, 0x13bb) =
        reinterpret_cast<std::uint8_t *const *>(track_initial_rows_0074bb5c)[idx];
  }
  field<float>(car, 0x1986) = 0.0f;
  auto *const vt = field<void *const *>(self, 0);
  if (vt && vt[0x24 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *)>(
        vt[0x24 / 4])(self, nullptr, car);
}

// Slot 0 (+0x00): Main 00529490 (PacePitEnter::begin -> rebind ECX to PitEnter 0x00BD793C)
void __fastcall begin_pace_pit_enter_00529490(void *, void *,
                                              std::uint8_t *car) {
  begin_pit_enter_005288b0(cell(0x00bd793cu), nullptr, car);
}

// Slot 8 (+0x20): Main 00528CC0 (PitEnter::segment_limit)
double __fastcall pit_enter_segment_limit_00528cc0(void *, void *,
                                                   std::uint8_t *car,
                                                   Word seg) {
  auto *const pit = field<std::uint8_t *>(car, 0x21e8);
  const double limit = static_cast<double>(pit_selection_speed_mps(pit));
  if (limit > 0.0)
    return limit;
  auto *const pit_path = field<std::uint8_t *>(car, 0x13bb);
  if (!pit_path)
    return 0.0;
  auto *const pvt = field<void *const *>(pit_path, 0);
  if (pvt && pvt[0x20 / 4]) {
    return reinterpret_cast<double(__fastcall *)(void *, void *, std::uint8_t *,
                                                 Word)>(pvt[0x20 / 4])(
        pit_path, nullptr, car, seg);
  }
  return 0.0;
}

// Slot 9 (+0x24): Main 00528900 (PitEnter::step)
void __fastcall step_pit_enter_00528900(void *, void *, std::uint8_t *car) {
  std::uint8_t *const first_pit_path = cell(0x00bd78bcu);
  std::uint8_t *const second_pit_path = cell(0x00bd78a0u);
  if (field<std::uint8_t>(cell(0x00bdbdd3u), 0) != 0u &&
      field<std::uint8_t *>(car, 0x13bb) == first_pit_path) {
    const float switch_pos = field<float>(cell(0x00bdbdd4u), 0);
    const float car_pos = field<float>(car, 0x186a);
    if (nr::physics::compare_track_path_range_0052f2c0(
            car_pos, switch_pos, switch_pos + 10.0f)) {
      field<std::uint8_t *>(car, 0x13bb) = second_pit_path;
    }
  }

  pit_enter_update_distance_00528b00(car);

  if (field<std::uint8_t>(cell(0x00bdbdd3u), 0) != 0u &&
      field<std::uint8_t *>(car, 0x13bb) == first_pit_path) {
    auto *const ref_path = field<std::uint8_t *>(car, 0x13a3);
    Word out_s = 0u;
    Word out_b = 0u;
    Word out_c = 0u;
    if (ref_path) {
      auto *const rvt = field<void *const *>(ref_path, 0);
      if (rvt && rvt[0x14 / 4]) {
        reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *,
                                            Word *, Word *, Word *)>(
            rvt[0x14 / 4])(ref_path, nullptr, car, &out_s, &out_b, &out_c);
      }
    }
    const float switch_pos = field<float>(cell(0x00bdbdd4u), 0);
    const float target_s = __builtin_bit_cast(float, out_s);
    const float wrapped = pit_wrap_track_pos(target_s - switch_pos);
    const float half_len = nr::physics::track_length_00516e1a() * 0.5f;
    if (wrapped < half_len) {
      const float car_pos = field<float>(car, 0x186a);
      if (nr::physics::compare_track_path_range_0052f2c0(car_pos, switch_pos,
                                                         target_s) ||
          field<float>(car, 0x1ca2) < 0.0f) {
        field<float>(car, 0x1ca2) += nr::physics::track_length_00516e1a();
      }
    }
  }

  auto *const pit = field<std::uint8_t *>(car, 0x21e8);
  if (!pit)
    return;
  const float lane_limit =
      (car == nr::physics::selected_model_00760b38)
          ? field<float>(pit, 0x10)
          : field<float>(pit, 0x08);
  const float dist = field<float>(car, 0x1ca2);
  if (dist <= 0.0f || lane_limit < dist)
    return;

  if (reinterpret_cast<TrackPitSelection *>(pit)->flag_004fffa0() != 0u)
    field<float>(car, 0x1b85) = field<float>(pit, 0x3c);
  else
    field<float>(car, 0x1b89) = field<float>(pit, 0x3c);

  const float complete_limit =
      (car == nr::physics::selected_model_00760b38)
          ? field<float>(pit, 0x0c)
          : field<float>(pit, 0x04);
  if (complete_limit >= dist) {
    std::uint8_t *const completion_rx = cell(0x00bd7970u);
    if (field<void *>(car, 0x13b7) == nullptr) {
      field<void *>(car, 0x1b91) = completion_rx;
      field<void *>(car, 0x13b7) = completion_rx;
      field<void *>(car, 0x13b3) = completion_rx;
      auto *const cvt = field<void *const *>(completion_rx, 0);
      if (cvt && cvt[0])
        reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *)>(
            cvt[0])(completion_rx, nullptr, car);
    } else {
      field<void *>(car, 0x13b7) = completion_rx;
      field<std::uint8_t>(car, 0x16b9) = 1u;
    }
  }
  field<Word>(car, 0x16ba) |= (1u << 4u);
}

// Slot 9 (+0x24): Main 005294A0 (PacePitEnter::step -> rebind ECX to PitEnter 0x00BD793C)
void __fastcall step_pace_pit_enter_005294a0(void *, void *,
                                             std::uint8_t *car) {
  step_pit_enter_00528900(cell(0x00bd793cu), nullptr, car);
}

// Shared core for Slot 10 (+0x28): Main 00528B40 (PitEnter::steer) & 005294B0 (PacePitEnter::steer)
void pit_enter_steer_impl(void *self, std::uint8_t *car, float *out_a,
                          float *out_b, float *out_c, bool is_pacing) {
  float sample_t = 0.0f;
  float sample_s = 0.0f;
  auto *const vt = field<void *const *>(self, 0);
  if (vt && vt[0x38 / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *, float *,
                                        float *)>(vt[0x38 / 4])(
        self, nullptr, car, &sample_s, &sample_t);
  }
  const float approach_acc = pit_enter_approach_accel_005281a0(car);
  const float step_scale =
      is_pacing ? __builtin_bit_cast(float, 0x4019999au)  // 2.4f (006F5114)
                : __builtin_bit_cast(float, 0x40400000u); // 3.0f (006EA62C)
  const float dv = approach_acc * sample_t * step_scale;
  const float baseline = field<float>(car, 0x1872) + dv;
  float target = baseline;
  if (is_pacing)
    pit_enter_cap_pacing_speed_00529400(
        __builtin_bit_cast(float, 0x3d7e1da8u), &target);
  else
    cap_stall_approach_speed_00528260(car, &target, 1u);

  float acc = (target + dv - baseline) *
              __builtin_bit_cast(float, 0x3eaaaaabu); // 1/3 (006F49D0)
  const float max_acc = field<float>(car, 0x1b75);
  if (!is_pacing && acc > max_acc)
    acc = max_acc;
  const float resp_floor =
      sample_t * field<float>(car, 0x1972) *
      (is_pacing ? __builtin_bit_cast(float, 0x3f4ccccdu)  // 0.8f (006EFB28)
                 : __builtin_bit_cast(float, 0x3f666666u)); // 0.9f (006ED020)
  if (acc > resp_floor)
    acc = resp_floor;
  else if (acc < -resp_floor)
    acc = -resp_floor;
  field<float>(car, 0x1986) = acc;

  auto *const pit_path = field<std::uint8_t *>(car, 0x13bb);
  if (pit_path) {
    auto *const pvt = field<void *const *>(pit_path, 0);
    if (pvt && pvt[0x28 / 4]) {
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t *,
                                          float *, float *, float *)>(
          pvt[0x28 / 4])(pit_path, nullptr, car, out_a, out_b, out_c);
    }
  }

  if (is_pacing) {
    return;
  }

  if (field<std::uint8_t>(cell(0x00bdbdd3u), 0) != 0u &&
      field<std::uint8_t *>(car, 0x13bb) != cell(0x00bd78bcu)) {
    return;
  }
  auto *const pit = field<std::int32_t *>(car, 0x21e8);
  if (!pit)
    return;
  auto *const seg = reinterpret_cast<std::uint8_t *>(
      nr::physics::pit_lane_map_00bdbd98.segment_00536260(*pit));
  if (!seg)
    return;
  const float seg_s = field<float>(seg, 0x0b);
  const float car_s = field<float>(car, 0x186a);
  const float wrap_d = pit_wrap_track_pair(car_s, seg_s);
  const float spd = field<float>(car, 0x1872);
  if (wrap_d < 0.0f && spd > 0.0f && sample_t != 0.0f && out_c) {
    *out_c += ((sample_s / sample_t) * field<float>(car, 0x1986)) / (spd * spd);
  }
}

void __fastcall steer_pit_enter_00528b40(void *self, void *, std::uint8_t *car,
                                         float *a, float *b, float *c) {
  pit_enter_steer_impl(self, car, a, b, c, false);
}

void __fastcall steer_pace_pit_enter_005294b0(void *self, void *,
                                              std::uint8_t *car, float *a,
                                              float *b, float *c) {
  pit_enter_steer_impl(self, car, a, b, c, true);
}

// Slot 11 (+0x2C): Main 00528CA0 (PitEnter::speed)
void __fastcall speed_pit_enter_00528ca0(void *, void *, std::uint8_t *car,
                                         float *out_speed) {
  *out_speed = field<float>(car, 0x1872) +
               field<float>(car, 0x1986) *
                   __builtin_bit_cast(float, 0x40400000u); // 3.0f (006EA62C)
}

// Slot 13 (+0x34): Main 00528D20 (PitEnter::speed_ratio)
double __fastcall pit_enter_speed_ratio_00528d20(void *self, void *,
                                                 std::uint8_t *car) {
  auto *const vt = field<void *const *>(self, 0);
  const Word seg = field<Word>(car, 0x186e);
  const double limit =
      (vt && vt[0x20 / 4])
          ? reinterpret_cast<double(__fastcall *)(void *, void *,
                                                  std::uint8_t *, Word)>(
                vt[0x20 / 4])(self, nullptr, car, seg)
          : 1.0;
  return static_cast<double>(field<float>(car, 0x1872)) / limit;
}

// Slot 19 (+0x4C): Main 00528D00 (PitEnter::path)
std::uint8_t *__fastcall pit_enter_path_00528d00(void *, void *,
                                                 std::uint8_t *car) {
  return field<std::uint8_t *>(car, 0x13bb);
}

// Slot 20 (+0x50): Main 00528D10 (PitEnter::reference)
std::uint8_t *__fastcall pit_enter_reference_00528d10(void *, void *,
                                                      std::uint8_t *car) {
  return field<std::uint8_t *>(car, 0x13bb);
}

// NR2003.exe 006F4C70: recovered 28-slot PitEnter vtable (0x00BD793C).
const void *const pit_enter_vtable_006f4c70[28] = {
    reinterpret_cast<const void *>(&begin_pit_enter_005288b0),         //  0 (+0x00)
    reinterpret_cast<const void *>(&pit_no_action_005296b0),           //  1 (+0x04)
    reinterpret_cast<const void *>(&pit_zero_005296c0),                //  2 (+0x08)
    reinterpret_cast<const void *>(&pit_forward_00526740),             //  3 (+0x0c)
    reinterpret_cast<const void *>(&pit_forward_00526770),             //  4 (+0x10)
    reinterpret_cast<const void *>(&pit_forward_00526800),             //  5 (+0x14)
    reinterpret_cast<const void *>(&pit_forward_00526830),             //  6 (+0x18)
    reinterpret_cast<const void *>(&pit_forward_00526860),             //  7 (+0x1c)
    reinterpret_cast<const void *>(&pit_enter_segment_limit_00528cc0), //  8 (+0x20)
    reinterpret_cast<const void *>(&step_pit_enter_00528900),          //  9 (+0x24)
    reinterpret_cast<const void *>(&steer_pit_enter_00528b40),         // 10 (+0x28)
    reinterpret_cast<const void *>(&speed_pit_enter_00528ca0),         // 11 (+0x2c)
    reinterpret_cast<const void *>(&pit_path_is_spline_00529760),      // 12 (+0x30)
    reinterpret_cast<const void *>(&pit_enter_speed_ratio_00528d20),   // 13 (+0x34)
    reinterpret_cast<const void *>(&pit_forward_005268c0),             // 14 (+0x38)
    reinterpret_cast<const void *>(&pit_forward_005268f0),             // 15 (+0x3c)
    reinterpret_cast<const void *>(&pit_forward_00526910),             // 16 (+0x40)
    reinterpret_cast<const void *>(&pit_stall_lookahead_00529770),     // 17 (+0x44)
    reinterpret_cast<const void *>(&pit_forward_00526930),             // 18 (+0x48)
    reinterpret_cast<const void *>(&pit_enter_path_00528d00),          // 19 (+0x4c)
    reinterpret_cast<const void *>(&pit_enter_reference_00528d10),     // 20 (+0x50)
    reinterpret_cast<const void *>(&pit_stop_kind_005296d0),           // 21 (+0x54)
    reinterpret_cast<const void *>(&pit_false_005296e0),               // 22 (+0x58)
    reinterpret_cast<const void *>(&pit_identity_005296f0),            // 23 (+0x5c)
    reinterpret_cast<const void *>(&pit_identity_005296f0),            // 24 (+0x60)
    reinterpret_cast<const void *>(&pit_identity_005296f0),            // 25 (+0x64)
    reinterpret_cast<const void *>(&pit_identity_005296f0),            // 26 (+0x68)
    nullptr,                                                           // 27 (+0x6c)
};

// NR2003.exe 006F4F80: recovered 28-slot PacePitEnter vtable (0x00BD78DC).
const void *const pace_pit_enter_vtable_006f4f80[28] = {
    reinterpret_cast<const void *>(&begin_pace_pit_enter_00529490),    //  0 (+0x00)
    reinterpret_cast<const void *>(&pit_no_action_005296b0),           //  1 (+0x04)
    reinterpret_cast<const void *>(&pit_zero_005296c0),                //  2 (+0x08)
    reinterpret_cast<const void *>(&pit_forward_00526740),             //  3 (+0x0c)
    reinterpret_cast<const void *>(&pit_forward_00526770),             //  4 (+0x10)
    reinterpret_cast<const void *>(&pit_forward_00526800),             //  5 (+0x14)
    reinterpret_cast<const void *>(&pit_forward_00526830),             //  6 (+0x18)
    reinterpret_cast<const void *>(&pit_forward_00526860),             //  7 (+0x1c)
    reinterpret_cast<const void *>(&pit_enter_segment_limit_00528cc0), //  8 (+0x20)
    reinterpret_cast<const void *>(&step_pace_pit_enter_005294a0),     //  9 (+0x24)
    reinterpret_cast<const void *>(&steer_pace_pit_enter_005294b0),    // 10 (+0x28)
    reinterpret_cast<const void *>(&speed_pit_enter_00528ca0),         // 11 (+0x2c)
    reinterpret_cast<const void *>(&pit_path_is_spline_00529760),      // 12 (+0x30)
    reinterpret_cast<const void *>(&pit_enter_speed_ratio_00528d20),   // 13 (+0x34)
    reinterpret_cast<const void *>(&pit_forward_005268c0),             // 14 (+0x38)
    reinterpret_cast<const void *>(&pit_forward_005268f0),             // 15 (+0x3c)
    reinterpret_cast<const void *>(&pit_forward_00526910),             // 16 (+0x40)
    reinterpret_cast<const void *>(&pit_stall_lookahead_00529770),     // 17 (+0x44)
    reinterpret_cast<const void *>(&pit_forward_00526930),             // 18 (+0x48)
    reinterpret_cast<const void *>(&pit_enter_path_00528d00),          // 19 (+0x4c)
    reinterpret_cast<const void *>(&pit_enter_reference_00528d10),     // 20 (+0x50)
    reinterpret_cast<const void *>(&pit_stop_kind_005296d0),           // 21 (+0x54)
    reinterpret_cast<const void *>(&pit_false_005296e0),               // 22 (+0x58)
    reinterpret_cast<const void *>(&pit_identity_005296f0),            // 23 (+0x5c)
    reinterpret_cast<const void *>(&pit_identity_005296f0),            // 24 (+0x60)
    reinterpret_cast<const void *>(&pit_identity_005296f0),            // 25 (+0x64)
    reinterpret_cast<const void *>(&pit_identity_005296f0),            // 26 (+0x68)
    nullptr,                                                           // 27 (+0x6c)
};
#endif

// NR2003.exe 00587A90 / 00587AE0 (Main) & 005875A0 / 005875F0 (Server):
// car view render-route dispatch slots 2 & 3 on 00D95740 (stride 0x3EC).
void __fastcall car_view_dispatch_00587a90(void *self, void *, Word) {
#if !defined(NR2003_SERVER_FOREGROUND)
  auto *const holder = field<const Word *>(self, 0x24);
  if (holder && *holder == 0u)
    menus::render_route_zero_005660f0(holder, self);
  if (const auto *const settings = menus::get_renderer_draw_settings_005d44c0())
    menus::forward_renderer_158_005d4ec0(settings[5]);
#else
  (void)self;
#endif
}

std::uint8_t __fastcall car_view_status_00587ae0(void *self, void *, Word arg) {
  if (arg == field<Word>(self, 0x18)) {
    auto *const vtbl = field<void *const *>(self, 0);
    if (vtbl && vtbl[2])
      reinterpret_cast<void(__fastcall *)(void *, void *, Word)>(vtbl[2])(
          self, nullptr, arg);
  }
  return 1u;
}

// NR2003.exe 006F6DE4 / Server 006F5DE4 (secondary epoch vtable) and
// NR2003.exe 006F6DE8 / Server 006F5DE8 (primary 7-slot car-view vtable).
struct CarViewEpochMethods {
  void (__thiscall CurrentViewSnapshotInterpolation::*interpolate)(float);
};

struct CarViewOuterMethods {
  void(__fastcall *increment)(void *);
  std::uint8_t(__fastcall *decrement)(void *);
  void(__fastcall *dispatch)(void *, void *, Word);
  std::uint8_t(__fastcall *status)(void *, void *, Word);
  std::uint8_t(__fastcall *accept)(void *, void *, Word);
  current_view_rate::SnapshotRow *(
      __thiscall CurrentViewSnapshotOwner::*presented)();
  current_view_rate::SnapshotRow *(
      __thiscall CurrentViewSnapshotOwner::*selected)();
};

constexpr CarViewEpochMethods car_view_epoch_vtable = {
#if defined(NR2003_SERVER_FOREGROUND)
    &CurrentViewSnapshotInterpolation::interpolate_005b9c80,
#else
    &CurrentViewSnapshotInterpolation::interpolate_005ba170,
#endif
};

constexpr CarViewOuterMethods car_view_outer_vtable = {
#if defined(NR2003_SERVER_FOREGROUND)
    &increment_current_view_refcount_005864c0,
    &decrement_current_view_refcount_005864d0,
    &car_view_dispatch_00587a90,
    &car_view_status_00587ae0,
    &current_view_always_accept_0059ae00,
    &CurrentViewSnapshotOwner::presented_row_005b9c00,
    &CurrentViewSnapshotOwner::selected_row_005b9c20,
#else
    &increment_current_view_refcount_005869b0,
    &decrement_current_view_refcount_005869c0,
    &car_view_dispatch_00587a90,
    &car_view_status_00587ae0,
    &current_view_always_accept_0059b2f0,
    &CurrentViewSnapshotOwner::presented_row_005ba0f0,
    &CurrentViewSnapshotOwner::selected_row_005ba110,
#endif
};

const void *const tree_container_vtable[12] = {
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret16),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
};

const void *const lobby_panel_vtable[12] = {
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
};

const void *const race_monitor_vtable[12] = {
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret24),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
};

const void *const bigint_vtable[3] = {
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&deleting_dtor_ret4),
};

const char *__fastcall sv_race_control_name(void *, void *) {
  return "SVRaceControlDescriptor";
}

const char *__fastcall bg_race_control_name(void *, void *) {
  return "BGRaceControlDescriptor";
}

const void *const sv_race_control_vtable[3] = {
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&sv_race_control_name),
    reinterpret_cast<const void *>(&deleting_dtor_ret4),
};

const void *const bg_race_control_vtable[3] = {
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&bg_race_control_name),
    reinterpret_cast<const void *>(&deleting_dtor_ret4),
};

#if defined(NR2003_SERVER_FOREGROUND)
const void *const server_car_recorded_vtable[8] = {
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret4),
    reinterpret_cast<const void *>(&vtbl_ret0),
    reinterpret_cast<const void *>(&vtbl_ret0),
};
#endif

// Server 005FAE90 / Main 005FB380: base application-profile ctor.
void init_profile_base(void *self, std::uint8_t flag) {
#if !defined(NR2003_SERVER_FOREGROUND)
  menus::initialize_application_profile_005fb380(self, nullptr, flag);
#else
  field<const void *>(self, 0x00) = profile_vtable();
  field<Word>(self, 0x20) = 0;
  field<std::uint8_t>(self, 0x32) = 0;
  field<std::uint8_t>(self, 0x30) = flag;
  field<Word>(self, 0x28) = 0;
#endif
}

// Server 005FA970 / Main 005FAE60: base application-profile dtor.
void dispose_profile_base(void *self) {
#if !defined(NR2003_SERVER_FOREGROUND)
  menus::dispose_application_profile_005fae60(self, nullptr);
#else
  field<const void *>(self, 0x00) = profile_vtable();
  field<std::uint8_t>(self, 0x31) = 0;
#endif
}

// Server 0045B1F0 / Main 0045B1F0: 16-byte inline node header init.
void init_node_header(void *node) {
  field<Word>(node, 0x00) = 0;
  field<Word>(node, 0x04) = 0;
  field<Word>(node, 0x08) = 0;
  field<Word>(node, 0x0c) = 0;
}

template <class T = void>
T *load_ptr32(void *base, std::uintptr_t offset = 0) {
#ifndef _WIN32
  return nr::platform::u32_to_ptr<T>(field<Word>(base, offset));
#else
  return field<T *>(base, offset);
#endif
}

inline void store_ptr32(void *base, std::uintptr_t offset, const void *ptr) {
#ifndef _WIN32
  field<Word>(base, offset) = nr::platform::ptr_to_u32(ptr);
#else
  field<const void *>(base, offset) = ptr;
#endif
}

// Server 004C9F20..004CB020 (24 bytes each): empty tree/list sentinel init.
void init_inline_tree(void *tree) {
  auto *const sentinel = static_cast<std::uint8_t *>(tree) + 4;
  field<Word>(tree, 0x00) = 0;
  init_node_header(sentinel);
  store_ptr32(tree, 0x08, sentinel);
}

// Server 0049C290 (57 bytes): default filter/display flag block.
void init_filter_flags(void *dst) {
  auto *const b = static_cast<std::uint8_t *>(dst);
  b[0] = 1;
  b[1] = 1;
  b[2] = 1;
  b[3] = 1;
  b[4] = 1;
  b[5] = 1;
  b[6] = 0;
  b[7] = 1;
  b[8] = 1;
  b[9] = 1;
  field<Word>(b, 0x0a) = 0;
  b[0x0e] = 1;
  b[0x0f] = 1;
  field<Word>(b, 0x10) = 1;
  field<Word>(b, 0x14) = 0;
  field<Word>(b, 0x18) = 1;
}

// Recursive binary-tree node release used by static lobby/dialog destructors.
void free_tree_nodes(void *node) {
  if (!node)
    return;
  void *left = load_ptr32(node, 0x08);
  void *right = load_ptr32(node, 0x0c);
  store_ptr32(node, 0x08, nullptr);
  store_ptr32(node, 0x0c, nullptr);
  free_tree_nodes(left);
  free_tree_nodes(right);
  free_block(node);
}

// Server 004C2AE0 / Main 004C2B80: shared multi-tree UI controller base ctor.
void init_ui_controller_base(void *self) {
  init_profile_base(self, 0);
  field<Word>(self, 0x37) = 0;
  field<Word>(self, 0x3b) = 0;
  field<Word>(self, 0x3f) = 0;
  field<const void *>(self, 0x00) = profile_vtable();
  field<Word>(self, 0x44) = 0;
  auto *const node48 = static_cast<std::uint8_t *>(self) + 0x48;
  init_node_header(node48);
  store_ptr32(self, 0x4c, node48);

  init_inline_tree(static_cast<std::uint8_t *>(self) + 0x70);
  init_inline_tree(static_cast<std::uint8_t *>(self) + 0xe4);
  init_inline_tree(static_cast<std::uint8_t *>(self) + 0x120);
  init_inline_tree(static_cast<std::uint8_t *>(self) + 0x14c);
  init_inline_tree(static_cast<std::uint8_t *>(self) + 0x178);
  init_inline_tree(static_cast<std::uint8_t *>(self) + 0x190);
  init_inline_tree(static_cast<std::uint8_t *>(self) + 0x1c4);
  init_inline_tree(static_cast<std::uint8_t *>(self) + 0x1dc);
  init_inline_tree(static_cast<std::uint8_t *>(self) + 0x204);

  field<const void *>(self, 0x00) = profile_vtable();
  field<Word>(self, 0x2c) = 5;
}

// Server 004C2B80 / Main 004C2C20: shared multi-tree UI controller base dtor.
void dispose_ui_controller_base(void *self) {
  field<const void *>(self, 0x00) = profile_vtable();
  field<Word>(self, 0x28) = 0;
  static constexpr std::uintptr_t tree_offsets[] = {
      0x204, 0x1dc, 0x1c4, 0x190, 0x178, 0x14c, 0x120, 0xe4, 0x70, 0x44};
  for (std::uintptr_t off : tree_offsets) {
    auto *const tree = static_cast<std::uint8_t *>(self) + off;
    if (void *root = load_ptr32(tree, 0x0c)) {
      free_tree_nodes(root);
      store_ptr32(tree, 0x0c, nullptr);
    }
    field<Word>(tree, 0x00) = 0;
  }
  dispose_profile_base(self);
}

// Server 00542ED0 / Main 005433C0: power-of-two ring/buffer descriptor init.
void init_ring_descriptor(void *desc, void *buf0, void *buf1, void *buf2,
                          Word count, Word capacity) {
  store_ptr32(desc, 0x0c, buf0);
  store_ptr32(desc, 0x10, buf1);
  store_ptr32(desc, 0x14, buf2);
  field<Word>(desc, 0x00) = count;
  field<Word>(desc, 0x04) = capacity;
  std::int32_t shift = 0;
  std::int32_t value = static_cast<std::int32_t>(capacity);
  while (value > 1) {
    value /= 2;
    ++shift;
  }
  field<std::int32_t>(desc, 0x08) = shift;
}

// Server 00535420 / Main 00535910: 125-slot setup record init.
void init_setup_slots(void *record) {
  auto *const bytes = static_cast<std::uint8_t *>(record);
  field<Word>(bytes, 0x3e8) = 0;
  field<Word>(bytes, 0x3ec) = 0;
  for (unsigned i = 0; i < 0x7du; ++i) {
    auto *const slot = bytes + i * 8u;
    field<Word>(slot, 0) = field<Word>(slot, 0) & 0xfffc0000u;
    field<std::uint8_t>(slot, 4) = 0x1fu;
    field<std::uint8_t>(slot, 5) = 0xffu;
    field<std::uint16_t>(slot, 6) = 0u;
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005A5CB0: lazy singleton command registry at 00E0ADA8.
void *server_command_registry() {
  auto *const guard = cell(0x00e0adf4);
  auto *const reg = cell(0x00e0ada8);
  if ((*guard & 1u) == 0) {
    *guard |= 1u;
    field<Word>(reg, 0x00) = 0;
    field<Word>(reg, 0x04) = 0;
#ifndef _WIN32
    field<Word>(reg, 0x08) = nr::platform::ptr_to_u32(reg + 0x04);
#else
    field<void *>(reg, 0x08) = reg + 0x04;
#endif
    field<Word>(reg, 0x0c) = 0;
    field<Word>(reg, 0x10) = 0;
    field<std::uint8_t>(reg, 0x14) = 0;
    field<Word>(reg, 0x15) = 0;
  }
  return reg;
}

// Server 005A60F0: prepend command node to server command registry list.
void attach_command_node(void *node) {
  auto *const reg = server_command_registry();
#ifndef _WIN32
  field<Word>(node, 4) = field<Word>(reg, 0x15);
  field<Word>(reg, 0x15) = nr::platform::ptr_to_u32(node);
#else
  field<void *>(node, 4) = field<void *>(reg, 0x15);
  field<void *>(reg, 0x15) = node;
#endif
  field<std::uint8_t>(reg, 0x14) = 1;
}

// Server 005A6120: unlink command node from server command registry list.
void detach_command_node(void *node) {
  auto *const reg = server_command_registry();
  void *prev = nullptr;
#ifndef _WIN32
  void *cur = nr::platform::u32_to_ptr<void>(field<Word>(reg, 0x15));
  while (cur && cur != node) {
    prev = cur;
    cur = nr::platform::u32_to_ptr<void>(field<Word>(cur, 4));
  }
  if (!cur)
    return;
  Word next = field<Word>(node, 4);
  if (prev)
    field<Word>(prev, 4) = next;
  else
    field<Word>(reg, 0x15) = next;
#else
  void *cur = field<void *>(reg, 0x15);
  while (cur && cur != node) {
    prev = cur;
    cur = field<void *>(cur, 4);
  }
  if (!cur)
    return;
  void *next = field<void *>(node, 4);
  if (prev)
    field<void *>(prev, 4) = next;
  else
    field<void *>(reg, 0x15) = next;
#endif
  field<std::uint8_t>(reg, 0x14) = 1;
}
#else
void attach_command_node(void *node) { attach_server_command_005a65e0(node); }
void detach_command_node(void *node) { detach_server_command_005a6610(node); }
#endif

// VC6 std::string refcounted buffer release (00661932 / 0062B57E).
void release_vc6_string(void *str_ptr_slot) {
#ifndef _WIN32
  auto *const buf = nr::platform::u32_to_ptr<std::uint8_t>(field<Word>(str_ptr_slot, 0));
#else
  auto *const buf = field<std::uint8_t *>(str_ptr_slot, 0);
#endif
  if (buf) {
    auto *const ref = buf - 1;
    if (*ref == 0)
      free_block(ref);
    else
      --(*ref);
  }
  field<Word>(str_ptr_slot, 0) = 0;
  field<Word>(str_ptr_slot, 4) = 0;
  field<Word>(str_ptr_slot, 8) = 0;
}

// ---------------------------------------------------------------------------
// 1. Server 004AB090 / Main 004AB130
// ---------------------------------------------------------------------------
void __cdecl dtor_004ab090() {
  auto *const guard = cell(HIGH_IMAGE(0x008ceff8, 0x008ce068));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x008cf060, 0x008ce0d0));
  field<const void *>(obj, 0x44) = profile_vtable();
  field<const void *>(obj, 0x00) = profile_vtable();
  dispose_profile_base(obj);
}

// ---------------------------------------------------------------------------
// 2. Server 004ADFB0 / Main 004AE050
// ---------------------------------------------------------------------------
void __cdecl dtor_004adfb0() {
  auto *const guard = cell(HIGH_IMAGE(0x008cf120, 0x008ce190));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x008cf128, 0x008ce198));
  if (void *root = load_ptr32(obj, 0x19a)) {
    free_tree_nodes(root);
    store_ptr32(obj, 0x19a, nullptr);
  }
  field<Word>(obj, 0x18e) = 0;
  field<const void *>(obj, 0x00) = profile_vtable();
  dispose_profile_base(obj);
}

// ---------------------------------------------------------------------------
// 3. Server 004B1070 / Main 004B1110
// ---------------------------------------------------------------------------
void __cdecl dtor_004b1070() {
  auto *const guard = cell(HIGH_IMAGE(0x008cf758, 0x008ce7c8));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x008cf768, 0x008ce7d8));
  field<const void *>(obj, 0x00) = profile_vtable();
  field<Word>(obj, 0x28) = 0;
  static constexpr std::uintptr_t trees[] = {0xb8, 0xa0, 0x7c, 0x68, 0x54};
  for (std::uintptr_t off : trees) {
    auto *const t = obj + off;
    if (void *root = load_ptr32(t, 0x0c)) {
      free_tree_nodes(root);
      store_ptr32(t, 0x0c, nullptr);
    }
    field<Word>(t, 0x00) = 0;
  }
  dispose_profile_base(obj);
}

// ---------------------------------------------------------------------------
// 4. Server 004B4CF0 / Main 004B4D90
// ---------------------------------------------------------------------------
void __cdecl dtor_004b4cf0() {
  auto *const guard = cell(HIGH_IMAGE(0x008cfb59, 0x008cebc9));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x008d0040, 0x008cf0b0));
  field<const void *>(obj, 0x00) = profile_vtable();
  field<Word>(obj, 0x28) = 0;
  field<Word>(obj, 0x1d2) = 0;
  field<Word>(obj, 0x1d6) = 0;
  field<Word>(obj, 0x195) = 0;
  static constexpr std::uintptr_t trees[] = {0xbf, 0x9e};
  for (std::uintptr_t off : trees) {
    auto *const t = obj + off;
    if (void *root = load_ptr32(t, 0x0c)) {
      free_tree_nodes(root);
      store_ptr32(t, 0x0c, nullptr);
    }
    field<Word>(t, 0x00) = 0;
    field<Word>(t, 0x14) = 0;
  }
  dispose_profile_base(obj);
}

// ---------------------------------------------------------------------------
// 5. Server 004B4D40 / Main 004B4DE0
// ---------------------------------------------------------------------------
void __cdecl dtor_004b4d40() {
  auto *const guard = cell(HIGH_IMAGE(0x008cfb59, 0x008cebc9));
  if (*guard & 2u)
    return;
  *guard |= 2u;
  auto *const obj = cell(HIGH_IMAGE(0x008d02f4, 0x008cf364));
  store_ptr32(obj, 0x00, tree_container_vtable);
  if (void *root = load_ptr32(obj, 0x10)) {
    free_tree_nodes(root);
    store_ptr32(obj, 0x10, nullptr);
    field<Word>(obj, 0x04) = 0;
  }
  field<Word>(obj, 0x18) = 0;
}

// ---------------------------------------------------------------------------
// 6. Server 004B4ED0 / Main 004B4F70
// ---------------------------------------------------------------------------
void __cdecl dtor_004b4ed0() {
  auto *const guard = cell(HIGH_IMAGE(0x008cfb59, 0x008cebc9));
  if (*guard & 4u)
    return;
  *guard |= 4u;
  auto *const obj = cell(HIGH_IMAGE(0x008cffa8, 0x008cf018));
  store_ptr32(obj, 0x00, tree_container_vtable);
  if (void *root = load_ptr32(obj, 0x10)) {
    free_tree_nodes(root);
    store_ptr32(obj, 0x10, nullptr);
    field<Word>(obj, 0x04) = 0;
  }
  field<Word>(obj, 0x18) = 0;
  field<Word>(obj, 0x1c) = 0;
}

// ---------------------------------------------------------------------------
// 10. Server 004C0070 / Main 004C0110
// ---------------------------------------------------------------------------
void __cdecl dtor_004c0070() {
  auto *const guard = cell(HIGH_IMAGE(0x008d1094, 0x008d010c));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x008d10a8, 0x008d0120));
  field<const void *>(obj, 0x00) = profile_vtable();
  dispose_profile_base(obj);
}

// ---------------------------------------------------------------------------
// 11-15. UI controllers: 004CBCF0, 004CD9F0, 004CEFE0, 004D0740, 004D1540
// ---------------------------------------------------------------------------
template <Word ObjVA, Word GuardVA> void __cdecl dtor_ui_controller() {
  auto *const guard = cell(GuardVA);
  if (*guard & 1u)
    return;
  *guard |= 1u;
  dispose_ui_controller_base(cell(ObjVA));
}

template <Word ObjVA, Word GuardVA>
void init_ui_controller_singleton(const void *vtable) {
  auto *const obj = cell(ObjVA);
  init_ui_controller_base(obj);
  field<const void *>(obj, 0x00) = vtable;
  register_atexit(&dtor_ui_controller<ObjVA, GuardVA>);
}

// ---------------------------------------------------------------------------
// 16. Server 004D2AD0 / Main 004D2CB0
// ---------------------------------------------------------------------------
void __cdecl dtor_004d2ad0() {
  auto *const guard = cell(HIGH_IMAGE(0x008d7d5d, 0x008d6dcd));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x008d7a68, 0x008d6ad8));
  field<const void *>(obj, 0x00) = profile_vtable();
  static constexpr std::uintptr_t extra_trees[] = {0x269, 0x24d, 0x231};
  for (std::uintptr_t off : extra_trees) {
    auto *const t = obj + off;
    if (void *root = load_ptr32(t, 0x0c)) {
      free_tree_nodes(root);
      store_ptr32(t, 0x0c, nullptr);
    }
    field<Word>(t, 0x00) = 0;
  }
  dispose_ui_controller_base(obj);
}

// ---------------------------------------------------------------------------
// 17. Server 004D2C10 / Main 004D2DF0
// ---------------------------------------------------------------------------
void __cdecl dtor_004d2c10() {
  auto *const guard = cell(HIGH_IMAGE(0x008d7d5d, 0x008d6dcd));
  if (*guard & 2u)
    return;
  *guard |= 2u;
  auto *const obj = cell(HIGH_IMAGE(0x008d8570, 0x008d6de8));
  field<std::uint8_t>(obj, 0x9220e) = 0;
  field<const void *>(obj, 0x00) = race_monitor_vtable;
}

// ---------------------------------------------------------------------------
// 18. Server 004D81A0 / Main 004D8380
// ---------------------------------------------------------------------------
void __cdecl dtor_004d81a0() {
  auto *const guard = cell(HIGH_IMAGE(0x00971d80, 0x00970df0));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x00971db8, 0x00970e28));
  field<const void *>(obj, 0x00) = profile_vtable();
  field<Word>(obj, 0x28) = 0;
  field<Word>(obj, 0xff) = 0;
  field<Word>(obj, 0x103) = 0;
  field<Word>(obj, 0xc2) = 0;
  field<std::uint8_t>(obj, 0x89) = 0;
  field<Word>(obj, 0xb6) = 0xfa0u;
  dispose_profile_base(obj);
}

// ---------------------------------------------------------------------------
// 19. Server 004D9360 / Main 004D9540
// ---------------------------------------------------------------------------
void __cdecl dtor_004d9360() {
  auto *const guard = cell(HIGH_IMAGE(0x00971f20, 0x00970f90));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x00971f40, 0x00970fb0));
  field<const void *>(obj, 0x00) = profile_vtable();
  dispose_profile_base(obj);
}

// ---------------------------------------------------------------------------
// 20. Server 004DB4F0 / Main 004DB6D0
// ---------------------------------------------------------------------------
void __cdecl dtor_004db4f0() {
  auto *const guard = cell(HIGH_IMAGE(0x00974f98, 0x00974008));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x00973210, 0x00972280));
  field<const void *>(obj, 0x00) = profile_vtable();
  dispose_profile_base(obj);
}

// ---------------------------------------------------------------------------
// 21. Server 004DDA50 / Main 004DDC30
// ---------------------------------------------------------------------------
void __cdecl dtor_004dda50() {
  auto *const guard = cell(HIGH_IMAGE(0x00975471, 0x009744e1));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x0097b118, 0x0097a188));
  field<const void *>(obj, 0x00) = profile_vtable();
  field<Word>(obj, 0x28) = 0;
  static constexpr std::uintptr_t trees[] = {0x73, 0x52};
  for (std::uintptr_t off : trees) {
    auto *const t = obj + off;
    if (void *root = load_ptr32(t, 0x0c)) {
      free_tree_nodes(root);
      store_ptr32(t, 0x0c, nullptr);
    }
    field<Word>(t, 0x00) = 0;
    field<Word>(t, 0x14) = 0;
  }
  dispose_profile_base(obj);
}

// ---------------------------------------------------------------------------
// 22-24. Chat command singletons ("ban", "poll", "list_polls")
// ---------------------------------------------------------------------------
template <Word ObjVA> void __cdecl dtor_chat_command() {
  auto *const obj = cell(ObjVA);
#ifndef _WIN32
  field<Word>(obj, 0x00) = nr::platform::ptr_to_u32(chat_command_vtable);
  if (field<Word>(obj, 0x08) != 0u)
    detach_command_node(obj);
#else
  field<const void *>(obj, 0x00) = chat_command_vtable;
  if (field<const char *>(obj, 0x08) != nullptr)
    detach_command_node(obj);
#endif
}

template <Word ObjVA>
void init_chat_command(const char *name) {
  auto *const obj = cell(ObjVA);
#ifndef _WIN32
  field<Word>(obj, 0x08) = nr::platform::ptr_to_u32(name);
  field<Word>(obj, 0x0c) = nr::platform::ptr_to_u32(reinterpret_cast<const void *>(&vtbl_ret4));
  field<Word>(obj, 0x00) = nr::platform::ptr_to_u32(chat_command_vtable);
#else
  field<const char *>(obj, 0x08) = name;
  field<const void *>(obj, 0x0c) = reinterpret_cast<const void *>(&vtbl_ret4);
  field<const void *>(obj, 0x00) = chat_command_vtable;
#endif
  attach_command_node(obj);
  register_atexit(&dtor_chat_command<ObjVA>);
}

// ---------------------------------------------------------------------------
// 27-33. Admin command singletons ("eject", "yellow", "black", "clear_black",
//        "lap+", "lap-", "track")
// ---------------------------------------------------------------------------
template <Word ObjVA> void __cdecl dtor_admin_command() {
  store_ptr32(cell(ObjVA), 0x00, admin_command_vtable);
}

template <Word ObjVA>
void init_admin_command(const char *name) {
  auto *const obj = cell(ObjVA);
  store_ptr32(obj, 0x04, name);
  store_ptr32(obj, 0x00, admin_command_vtable);
  register_atexit(&dtor_admin_command<ObjVA>);
}

// ---------------------------------------------------------------------------
// 35-36. PersistentLoadingInfo descriptors ("SVRaceControlDescriptor",
//        "BGRaceControlDescriptor")
// ---------------------------------------------------------------------------
// Server 005BF0F0 / Main 005BF5E0: allocate and construct SVRaceControlDescriptor (0x484DC bytes).
::PersistentObject *__cdecl create_sv_race_control_descriptor() {
  void *memory = nullptr;
  if (::_memAlloc(&memory, 0x484dcu) == 0 || !memory)
    return nullptr;
  auto *const bytes = static_cast<std::uint8_t *>(memory);
  std::memset(bytes, 0, 0x484dcu);
  field<const void *>(bytes, 0x00) = sv_race_control_vtable;
  field<Word>(bytes, 0x04) = 1u;
  field<const void *>(bytes, 0x08) = sv_race_control_vtable;
  auto *const ring_base = bytes + 0x1033au;
  init_ring_descriptor(ring_base, ring_base + 0x44u, ring_base + 0x18044u,
                       ring_base + 0x18344u, 0x30u, 0x200u);
  return static_cast<::PersistentObject *>(memory);
}

// Server 005BF860 / Main 005BFD50: allocate and construct BGRaceControlDescriptor (0xB8087 bytes).
::PersistentObject *__cdecl create_bg_race_control_descriptor() {
  void *memory = nullptr;
  if (::_memAlloc(&memory, 0xb8087u) == 0 || !memory)
    return nullptr;
  auto *const bytes = static_cast<std::uint8_t *>(memory);
  std::memset(bytes, 0, 0xb8087u);
  field<const void *>(bytes, 0x00) = bg_race_control_vtable;
  field<Word>(bytes, 0x04) = 1u;
  field<const void *>(bytes, 0x08) = bg_race_control_vtable;
  field<Word>(bytes, 0xb6c8bu) = 0x8000u;
  return static_cast<::PersistentObject *>(memory);
}

void register_loading_descriptor(Word record_va, const char *name,
                                 ::PersistentObject *(__cdecl *factory)()) {
  auto *const record = cell(record_va);
  field<const char *>(record, 4) = name;
  field<::PersistentObject *(__cdecl *)()>(record, 8) = factory;
  auto **const head = LoadingInfoAccess::getHead();
  field<::PersistentLoadingInfo *>(record, 0) = *head;
  *head = reinterpret_cast<::PersistentLoadingInfo *>(record);
}

// ---------------------------------------------------------------------------
// 37. Server 0061C790 / Main 0061CC80 (WON/Sierra auth/UI manager)
// ---------------------------------------------------------------------------
void init_vc6_tree(void *tree) {
  field<std::uint8_t>(tree, 0x00) = 0;
  field<std::uint8_t>(tree, 0x01) = 0;
  field<Word>(tree, 0x04) = 0;
  field<Word>(tree, 0x08) = 0;
  field<std::uint8_t>(tree, 0x0c) = 0;
  field<Word>(tree, 0x10) = 0;
}

void release_refcounted_ptr(void *slot) {
#ifndef _WIN32
  auto *const obj = nr::platform::u32_to_ptr<void>(field<Word>(slot, 0));
#else
  auto *const obj = field<void *>(slot, 0);
#endif
  if (!obj)
    return;
  if (InterlockedDecrement(reinterpret_cast<volatile LONG *>(
          static_cast<std::uint8_t *>(obj) + 4)) <= 0) {
    using DeleteFn = void(__thiscall *)(void *, std::uint32_t);
    auto *const vtbl = field<const DeleteFn *>(obj, 0);
    if (vtbl && vtbl[0])
      vtbl[0](obj, 1u);
  }
#ifndef _WIN32
  field<Word>(slot, 0) = 0;
#else
  field<void *>(slot, 0) = nullptr;
#endif
}

void __cdecl dtor_0061c790() {
  auto *const obj = cell(HIGH_IMAGE(0x00f997d0, 0x00f98840));
  release_refcounted_ptr(obj + 0x25d);
  release_refcounted_ptr(obj + 0x259);
  static constexpr std::uintptr_t maps[] = {0x237, 0x223, 0x20f, 0x1fb, 0x1e7};
  for (std::uintptr_t off : maps) {
    auto *const m = obj + off;
#ifndef _WIN32
    if (void *head = nr::platform::u32_to_ptr<void>(field<Word>(m, 0x04)))
      free_block(head);
    if (void *nil = nr::platform::u32_to_ptr<void>(field<Word>(m, 0x08)))
      free_block(nil);
#else
    if (void *head = field<void *>(m, 0x04))
      free_block(head);
    if (void *nil = field<void *>(m, 0x08))
      free_block(nil);
#endif
    field<Word>(m, 0x04) = 0;
    field<Word>(m, 0x08) = 0;
    field<Word>(m, 0x10) = 0;
  }
  release_refcounted_ptr(obj + 0x1e3);
  release_vc6_string(obj + 0x08);
}

// ---------------------------------------------------------------------------
// 38. Server 00661850 / Main 00661D40 (RSA/ElGamal public key object)
// ---------------------------------------------------------------------------
void init_bigint_inline(void *slot) {
  auto *const bytes = static_cast<std::uint8_t *>(slot);
#ifndef _WIN32
  field<Word>(bytes, 0x00) = nr::platform::ptr_to_u32(bigint_vtable);
#else
  field<const void *>(bytes, 0x00) = bigint_vtable;
#endif
  field<Word>(bytes, 0x04) = 0;
  field<Word>(bytes, 0x08) = 0;
  field<Word>(bytes, 0x0c) = 0;
  field<Word>(bytes, 0x10) = 0;
#ifndef _WIN32
  field<Word>(bytes, 0x14) = nr::platform::ptr_to_u32(bytes + 0x04);
#else
  field<void *>(bytes, 0x14) = bytes + 0x04;
#endif
  field<std::uint16_t>(bytes, 0x18) = 4;
  field<std::uint16_t>(bytes, 0x1a) = 0;
  field<std::uint8_t>(bytes, 0x1c) = 0;
}

void destroy_bigint_inline(void *slot) {
  auto *const bytes = static_cast<std::uint8_t *>(slot);
#ifndef _WIN32
  auto *const limbs = nr::platform::u32_to_ptr<void>(field<Word>(bytes, 0x14));
  if (limbs && limbs != bytes + 0x04)
    free_block(limbs);
  field<Word>(bytes, 0x14) = nr::platform::ptr_to_u32(bytes + 0x04);
#else
  auto *const limbs = field<void *>(bytes, 0x14);
  if (limbs && limbs != bytes + 0x04)
    free_block(limbs);
  field<void *>(bytes, 0x14) = bytes + 0x04;
#endif
  field<std::uint16_t>(bytes, 0x18) = 4;
  field<std::uint16_t>(bytes, 0x1a) = 0;
  field<std::uint8_t>(bytes, 0x1c) = 0;
}

void __cdecl dtor_00661850() {
  auto *const guard = cell(HIGH_IMAGE(0x00f9d128, 0x00f9c198));
  if (*guard & 1u)
    return;
  *guard |= 1u;
  auto *const obj = cell(HIGH_IMAGE(0x00f9cf68, 0x00f9bfd8));
  destroy_bigint_inline(obj + 0x178);
  destroy_bigint_inline(obj + 0x158);
  destroy_bigint_inline(obj + 0x138);
  destroy_bigint_inline(obj + 0x118);
  destroy_bigint_inline(obj + 0x0f8);
  destroy_bigint_inline(obj + 0x0d8);
  release_vc6_string(obj + 0xbc);
  release_vc6_string(obj + 0x14);
}

#if defined(NR2003_SERVER_FOREGROUND)
// ---------------------------------------------------------------------------
// Server-only: 00562030 (48-element BGCar static array) & 005A9B10 (SVCar)
// ---------------------------------------------------------------------------
Word *load_protected_cell(void *record, std::size_t offset = 0) {
#ifndef _WIN32
  return nr::platform::u32_to_ptr<Word>(field<Word>(record, offset));
#else
  return field<Word *>(record, offset);
#endif
}

void store_protected_cell(void *record, std::size_t offset, Word *cell_ptr) {
#ifndef _WIN32
  field<Word>(record, offset) = nr::platform::ptr_to_u32(cell_ptr);
#else
  field<Word *>(record, offset) = cell_ptr;
#endif
}

void init_server_protected_float(std::uint8_t *record, bool use_rdtsc) {
  auto *const pool =
      reinterpret_cast<network::ProtectedPool *>(cell(0x00f6db6c));
  auto *const mask = cell(0x00f71188);
  auto &ready = field<std::uint8_t>(cell(0x00f7119a));
  if (ready == 0) {
    initialize_protected_pool_004f6590(pool, nullptr, cell(0x00f6f988), 0x1800,
                                       5);
    ready = 1;
    refill_key_004f63d0(record, nullptr, mask, 4u);
  }
  store_protected_cell(record, 8, allocate_protected_cell_004f6410(pool));
  store_protected_cell(record, 0, allocate_protected_cell_004f6410(pool));
  store_protected_cell(record, 4, allocate_protected_cell_004f6410(pool));
  auto *const key = load_protected_cell(record, 8);
  if (use_rdtsc)
    *key = static_cast<Word>(rdtsc_005cf80c());
  else
    refill_key_004f63d0(record, nullptr, key, 4u);
  auto *const encoded = load_protected_cell(record, 0);
  *encoded = *key;
  xor_bytes_00425e80(record, nullptr, load_protected_cell(record, 4), encoded,
                     mask, 4u);
  initialize_protected_lock_005f5380(record + 0x0c, 0x20u);
}

void init_server_protected_double(std::uint8_t *record) {
  auto *const double_pool =
      reinterpret_cast<network::ProtectedPool *>(cell(0x00f6e178));
  auto *const double_mask = cell(0x00f71190);
  auto &double_ready = field<std::uint8_t>(cell(0x00f7119b));
  if (double_ready == 0) {
    core::initialize_background_double_pool_0040c1f0(
        double_pool, nullptr, cell(0x00f6e188), 0x1800u, 5u);
    double_ready = 1;
    const auto tsc = rdtsc_005cf80c();
    std::memcpy(double_mask, &tsc, sizeof(tsc));
  }
  store_protected_cell(
      record, 8, core::allocate_background_double_cell_0040c090(double_pool));
  store_protected_cell(
      record, 0, core::allocate_background_double_cell_0040c090(double_pool));
  store_protected_cell(
      record, 4, core::allocate_background_double_cell_0040c090(double_pool));
  auto *const double_key = load_protected_cell(record, 8);
  const auto tsc = rdtsc_005cf80c();
  std::memcpy(double_key, &tsc, sizeof(tsc));
  auto *const double_encoded = load_protected_cell(record, 0);
  field<Word>(double_encoded, 0) = field<Word>(double_key, 0);
  field<Word>(double_encoded, 4) = field<Word>(double_key, 4);
  core::read_protected_words_0040e980(load_protected_cell(record, 4),
                                      double_encoded, double_mask, 8u);
  initialize_protected_lock_005f5380(record + 0x0c, 0x20u);
}

void destroy_server_protected_float(std::uint8_t *record) {
  auto *const pool =
      reinterpret_cast<network::ProtectedPool *>(cell(0x00f6db6c));
  free_protected_cell_004f64b0(pool, nullptr, load_protected_cell(record, 8));
  free_protected_cell_004f64b0(pool, nullptr, load_protected_cell(record, 0));
  free_protected_cell_004f64b0(pool, nullptr, load_protected_cell(record, 4));
  destroy_protected_lock_005f5390(record + 0x0c);
}

void destroy_server_car_array(Word end_cursor_va) {
  auto *const double_pool =
      reinterpret_cast<network::ProtectedPool *>(cell(0x00f6e178));
  auto *cursor = cell(end_cursor_va);
  for (unsigned i = 0; i < 0x30u; ++i) {
    cursor -= 0x15b8u;
    release_replay_voice_holder_004ecc70(
        reinterpret_cast<void **>(cursor + 0xe93));
    destroy_object_array_00401f80(
        cursor + 0xc9f, 4u, 4u,
        reinterpret_cast<void *>(&release_replay_voice_holder_004ecc70));
    destroy_object_array_00401f80(
        cursor + 0xc8a, 4u, 4u,
        reinterpret_cast<void *>(&release_replay_voice_holder_004ecc70));
    destroy_object_array_00401f80(
        cursor + 0xc6a, 4u, 4u,
        reinterpret_cast<void *>(&release_replay_voice_holder_004ecc70));
    core::return_background_double_cell_0040c120(double_pool, nullptr,
                                                 load_protected_cell(cursor, 4));
    core::return_background_double_cell_0040c120(
        double_pool, nullptr, load_protected_cell(cursor - 4, 0));
    core::return_background_double_cell_0040c120(double_pool, nullptr,
                                                 load_protected_cell(cursor, 0));
    destroy_protected_lock_005f5390(cursor + 8);
    destroy_server_protected_float(cursor - 0x3c);
    destroy_server_protected_float(cursor - 0x6c);
  }
}

void __cdecl dtor_00562030() { destroy_server_car_array(0x00c5283c); }
void __cdecl dtor_005a9b10() { destroy_server_car_array(0x00e4ca44); }
#endif

} // namespace

// ===========================================================================
// Recovered upper cpp_initializer_* entries (38 Server / 38 Main)
// ===========================================================================

// Server 004AB090 / Main 004AB130 (paint.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004ab130, cpp_initializer_004ab090)() {
  auto *const obj = cell(HIGH_IMAGE(0x008cf060, 0x008ce0d0));
  init_profile_base(obj, 0);
  field<Word>(obj, 0x37) = 0;
  field<Word>(obj, 0x3b) = 0;
  field<Word>(obj, 0x3f) = 0;
  field<Word>(obj, 0x70) = 0;
  field<Word>(obj, 0x78) = 0;
  field<Word>(obj, 0x80) = 0;
  field<Word>(obj, 0x85) = 0;
  field<const void *>(obj, 0x00) = UPPER_SCREEN_VTBL_EX(
      cache_paint_007407a8, 0x008cf0fcu, &paint_on_open_004ab260,
      &paint_on_close_004ab8e0, &paint_on_tick_004aba40, &ui_screen_pop_0);
  field<const void *>(obj, 0x44) = profile_vtable();
  register_atexit(&dtor_004ab090);
}

// Server 004ADFB0 / Main 004AE050 (player.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004ae050, cpp_initializer_004adfb0)() {
  auto *const obj = cell(HIGH_IMAGE(0x008cf128, 0x008ce198));
  init_profile_base(obj, 0);
  field<Word>(obj, 0x37) = 0;
  field<Word>(obj, 0x3b) = 0;
  field<Word>(obj, 0x3f) = 0;
  field<Word>(obj, 0x81) = 0;
  field<Word>(obj, 0x85) = 0;
  field<Word>(obj, 0x18e) = 0;
  field<Word>(obj, 0x192) = 0;
  field<Word>(obj, 0x19a) = 0;
  field<Word>(obj, 0x19e) = 0;
  field<std::uint8_t>(obj, 0x89) = 0;
  auto *const sentinel = obj + 0x192;
  store_ptr32(obj, 0x196, sentinel);
  store_ptr32(obj, 0x1a2, sentinel);
  field<Word>(obj, 0x1a6) = 0xffffffffu;
#if defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) = server_application_profile_vtable;
#else
  field<const void *>(obj, 0x00) =
      UpperScreenVtable<&cache_player_00740adc, 0x008cf73cu,
                        &player_on_open_004ae1c0, &player_on_close_004ae540,
                        &player_on_tick_004ae660, &ui_screen_pop_0,
                        &player_on_done_004af530>::table;
#endif
  register_atexit(&dtor_004adfb0);
}

// Server 004B1070 / Main 004B1110 (replay.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004b1110, cpp_initializer_004b1070)() {
  auto *const obj = cell(HIGH_IMAGE(0x008cf768, 0x008ce7d8));
  init_profile_base(obj, 0);
  field<Word>(obj, 0x37) = 0;
  field<Word>(obj, 0x3b) = 0;
  field<Word>(obj, 0x3f) = 0;
  field<const void *>(obj, 0x00) = UPPER_SCREEN_VTBL_EX(
      cache_replay_00740ee8, 0x008cf894u, &replay_on_open_004b11c0,
      &replay_on_close_004b1680, &vtbl_ret0, &ui_screen_pop_0);
  auto *const list = obj + 0x44;
  store_ptr32(list, 0x00, list);
  store_ptr32(list, 0x04, list);
  field<Word>(list, 0x08) = 0;
  store_ptr32(list, 0x0c, cell(HIGH_IMAGE(0x00fa1230, 0x00fa02c0)));
  init_inline_tree(obj + 0x54);
  init_inline_tree(obj + 0x68);
  init_inline_tree(obj + 0x7c);
  init_inline_tree(obj + 0xa0);
  init_inline_tree(obj + 0xb8);
  field<Word>(obj, 0x2c) = 2;
  register_atexit(&dtor_004b1070);
}

// Server 004B4CF0 / Main 004B4D90 (replay_editor.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004b4d90, cpp_initializer_004b4cf0)() {
  auto *const obj = cell(HIGH_IMAGE(0x008d0040, 0x008cf0b0));
  init_profile_base(obj, 0);
  field<Word>(obj, 0x37) = 0;
  field<Word>(obj, 0x3b) = 0;
  field<Word>(obj, 0x3f) = 0;
  field<const void *>(obj, 0x00) = UPPER_SCREEN_VTBL_EX(
      cache_replay_editor_00741e8c, 0x008d0428u, &replay_editor_on_open_004b83e0,
      &replay_editor_on_close_004b8c70, &replay_editor_on_tick_004b8e70,
      &ui_screen_pop_0);
  field<const void *>(obj, 0x99) = profile_vtable();
  init_inline_tree(obj + 0x9e);
  field<const void *>(obj, 0xba) = profile_vtable();
  init_inline_tree(obj + 0xbf);
  field<const void *>(obj, 0xdf) = profile_vtable();
  field<Word>(obj, 0xef) = 0;
  field<Word>(obj, 0xf3) = 0;
  field<Word>(obj, 0xf7) = 0;
  field<Word>(obj, 0xfb) = 0;
  field<const void *>(obj, 0x12d) = profile_vtable();
  field<Word>(obj, 0x131) = 0;
  field<Word>(obj, 0x135) = 0;
  field<Word>(obj, 0x139) = 0;
  field<Word>(obj, 0x13d) = 0;
  field<const void *>(obj, 0x191) = profile_vtable();
  field<Word>(obj, 0x195) = 0;
  init_filter_flags(obj + 0x199);
  init_filter_flags(obj + 0x1b5);
  field<Word>(obj, 0x1d2) = 0;
  field<Word>(obj, 0x1d6) = 0;
  field<Word>(obj, 0x2c) = 8;
  register_atexit(&dtor_004b4cf0);
}

// Server 004B4D40 / Main 004B4DE0
void __cdecl HIGH_IMAGE(cpp_initializer_004b4de0, cpp_initializer_004b4d40)() {
  auto *const obj = cell(HIGH_IMAGE(0x008d02f4, 0x008cf364));
  field<Word>(obj, 0x04) = 0;
  field<Word>(obj, 0x08) = 0;
  store_ptr32(obj, 0x0c, obj + 0x08);
  field<Word>(obj, 0x10) = 0;
  field<Word>(obj, 0x14) = 0;
  field<Word>(obj, 0x18) = 0;
  field<std::uint8_t>(obj, 0x1c) = 0;
  store_ptr32(obj, 0x00, tree_container_vtable);
  register_atexit(&dtor_004b4d40);
}

// Server 004B4ED0 / Main 004B4F70
void __cdecl HIGH_IMAGE(cpp_initializer_004b4f70, cpp_initializer_004b4ed0)() {
  auto *const obj = cell(HIGH_IMAGE(0x008cffa8, 0x008cf018));
  field<Word>(obj, 0x04) = 0;
  field<Word>(obj, 0x08) = 0;
  store_ptr32(obj, 0x0c, obj + 0x08);
  field<Word>(obj, 0x10) = 0;
  field<Word>(obj, 0x14) = 0;
  field<Word>(obj, 0x18) = 0;
  field<Word>(obj, 0x1c) = 0;
  field<std::uint8_t>(obj, 0x20) = 0;
  store_ptr32(obj, 0x00, tree_container_vtable);
  register_atexit(&dtor_004b4ed0);
}

// Server 004BF560 / Main 004BF600
void __cdecl HIGH_IMAGE(cpp_initializer_004bf600, cpp_initializer_004bf560)() {
  auto *const obj = cell(HIGH_IMAGE(0x008d04a8, 0x008cf4d0));
  field<Word>(obj, 0x04) = 0;
  field<Word>(obj, 0x08) = 0;
  field<Word>(obj, 0x0c) = 0;
  field<Word>(obj, 0x10) = 0;
  field<Word>(obj, 0x14) = 0;
  field<Word>(obj, 0x20) = 0xffffffffu;
  field<Word>(obj, 0x24) = 0;
  field<std::uint8_t>(obj, 0x28) = 0;
  field<std::uint8_t>(obj, 0x29) = 1;
  field<const void *>(obj, 0x00) = lobby_panel_vtable;
}

// Server 004BF5C0 / Main 004BF660
void __cdecl HIGH_IMAGE(cpp_initializer_004bf660, cpp_initializer_004bf5c0)() {
  auto *const obj = cell(HIGH_IMAGE(0x008d05c8, 0x008cf5f0));
  field<Word>(obj, 0x04) = 0;
  field<Word>(obj, 0x08) = 0;
  field<Word>(obj, 0x0c) = 0;
  field<Word>(obj, 0x10) = 0;
  field<Word>(obj, 0x14) = 0;
  field<Word>(obj, 0x20) = 0xffffffffu;
  field<Word>(obj, 0x24) = 0;
  field<std::uint8_t>(obj, 0x28) = 0;
  field<std::uint8_t>(obj, 0x29) = 1;
  field<const void *>(obj, 0x00) = lobby_panel_vtable;
}

// Server 004BF620 / Main 004BF6C0
void __cdecl HIGH_IMAGE(cpp_initializer_004bf6c0, cpp_initializer_004bf620)() {
  auto *const obj = cell(HIGH_IMAGE(0x008d0834, 0x008cf85c));
  field<Word>(obj, 0x04) = 0;
  field<Word>(obj, 0x08) = 0;
  field<Word>(obj, 0x0c) = 0;
  field<Word>(obj, 0x10) = 0;
  field<Word>(obj, 0x14) = 0;
  field<Word>(obj, 0x18) = 0xffffffffu;
  field<Word>(obj, 0x1c) = 0xffffffffu;
  field<Word>(obj, 0x20) = 0;
  field<std::uint8_t>(obj, 0x24) = 0;
  field<std::uint8_t>(obj, 0x25) = 1;
  field<const void *>(obj, 0x00) = lobby_panel_vtable;
  field<Word>(cell(HIGH_IMAGE(0x008d0490, 0x008cf4b8)), 0) = 0xffffffffu;
  field<double>(obj, 0x7c) = -1.0;
}

// Server 004C0070 / Main 004C0110 (sched.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004c0110, cpp_initializer_004c0070)() {
  auto *const obj = cell(HIGH_IMAGE(0x008d10a8, 0x008d0120));
  init_profile_base(obj, 0);
  field<Word>(obj, 0x37) = 0;
  field<Word>(obj, 0x3b) = 0;
  field<Word>(obj, 0x3f) = 0;
  field<const void *>(obj, 0x00) = UPPER_SCREEN_VTBL_EX(
      cache_sched_00742764, 0x008d1154u, &sched_on_open_004c01b0,
      &sched_on_close_004c02b0, &vtbl_ret0, &ui_screen_pop_0);
  register_atexit(&dtor_004c0070);
}

#if defined(NR2003_SERVER_FOREGROUND)
#define TRKSEL_SCREEN_VTBL(cache_sym, sec_va)                                  \
  server_application_profile_vtable
#else
#define TRKSEL_SCREEN_VTBL(cache_sym, sec_va)                                  \
  UpperScreenVtable<&cache_sym, sec_va, &trksel_on_open_004c2d70,              \
                    &trksel_on_close_004c2e60, &vtbl_ret0, &ui_screen_pop_0,   \
                    &trksel_continue_handler>::table
#endif

// Server 004CBCF0 / Main 004CBED0 (trksel_mult.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004cbed0, cpp_initializer_004cbcf0)() {
  init_ui_controller_singleton<HIGH_IMAGE(0x008d3ec0, 0x008d2f38),
                               HIGH_IMAGE(0x008d35f8, 0x008d2670)>(
      TRKSEL_SCREEN_VTBL(cache_trksel_mult1_00743968, 0x008d35e0u));
}

// Server 004CD9F0 / Main 004CDBD0 (trksel_mult.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004cdbd0, cpp_initializer_004cd9f0)() {
  init_ui_controller_singleton<HIGH_IMAGE(0x008d4568, 0x008d3e08),
                               HIGH_IMAGE(0x008d4550, 0x008d35c8)>(
      TRKSEL_SCREEN_VTBL(cache_trksel_mult2_0074405c, 0x008d35e0u));
}

// Server 004CEFE0 / Main 004CF1C0 (trksel_mult.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004cf1c0, cpp_initializer_004cefe0)() {
  init_ui_controller_singleton<HIGH_IMAGE(0x008d5360, 0x008d4e50),
                               HIGH_IMAGE(0x008d5338, 0x008d43b0)>(
      TRKSEL_SCREEN_VTBL(cache_trksel_mult3_007446ec, 0x008d35e0u));
}

// Server 004D0740 / Main 004D0920 (trksel_test.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004d0920, cpp_initializer_004d0740)() {
  init_ui_controller_singleton<HIGH_IMAGE(0x008d63b0, 0x008d57f0),
                               HIGH_IMAGE(0x008d6370, 0x008d53e8)>(
      TRKSEL_SCREEN_VTBL(cache_trksel_test_00744df4, 0x008d35e0u));
}

// Server 004D1540 / Main 004D1720 (trksel_single.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004d1720, cpp_initializer_004d1540)() {
  init_ui_controller_singleton<HIGH_IMAGE(0x008d6cf0, 0x008d6528),
                               HIGH_IMAGE(0x008d6ce8, 0x008d6526)>(
      TRKSEL_SCREEN_VTBL(cache_trksel_single_0074507c, 0x008d35e0u));
}

// Server 004D2AD0 / Main 004D2CB0 (trksel_champ.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004d2cb0, cpp_initializer_004d2ad0)() {
  auto *const obj = cell(HIGH_IMAGE(0x008d7a68, 0x008d6ad8));
  init_ui_controller_base(obj);
  init_inline_tree(obj + 0x231);
  init_inline_tree(obj + 0x24d);
  init_inline_tree(obj + 0x269);
  field<Word>(obj, 0x2ed) = 2;
  field<const void *>(obj, 0x00) =
      TRKSEL_SCREEN_VTBL(cache_trksel_champ_00745848, 0x008d35e0u);
  register_atexit(&dtor_004d2ad0);
}
#undef TRKSEL_SCREEN_VTBL

// Server 004D2C10 / Main 004D2DF0
void __cdecl HIGH_IMAGE(cpp_initializer_004d2df0, cpp_initializer_004d2c10)() {
  auto *const obj = cell(HIGH_IMAGE(0x008d8570, 0x008d6de8));
  field<const void *>(obj, 0x00) = race_monitor_vtable;
  field<std::uint8_t>(obj, 0x9220e) = 0;
  std::memset(obj + 0x92512, 0, 0x23u);
  field<std::uint8_t>(obj, 0x92535) = 0;
  field<Word>(obj, 0x92536) = 0x14u;
  field<Word>(obj, 0x9253a) = 0x0au;
  register_atexit(&dtor_004d2c10);
}

// Server 004D81A0 / Main 004D8380
void __cdecl HIGH_IMAGE(cpp_initializer_004d8380, cpp_initializer_004d81a0)() {
  auto *const obj = cell(HIGH_IMAGE(0x00971db8, 0x00970e28));
  init_profile_base(obj, 0);
  field<Word>(obj, 0x37) = 0;
  field<Word>(obj, 0x3b) = 0;
  field<Word>(obj, 0x3f) = 0;
  field<const void *>(obj, 0x44) = profile_vtable();
  field<Word>(obj, 0x48) = 0;
  field<Word>(obj, 0x4c) = 0;
  field<Word>(obj, 0x50) = 0;
  field<Word>(obj, 0x54) = 0;
  field<Word>(obj, 0x60) = 0xffffffffu;
  field<Word>(obj, 0x64) = 0xffffffffu;
  field<std::uint8_t>(obj, 0x68) = 0;
  field<Word>(obj, 0x69) = 0;
  field<Word>(obj, 0x75) = 0;
  field<Word>(obj, 0x79) = 0;
  field<Word>(obj, 0x7d) = 0;
  field<Word>(obj, 0x81) = 0;
  field<const void *>(obj, 0x85) = profile_vtable();
  field<std::uint8_t>(obj, 0x89) = 0;
  std::memset(obj + 0x8a, 0, 0x2cu);
  field<Word>(obj, 0xb6) = 0xfa0u;
  field<Word>(obj, 0xba) = 0;
  field<const void *>(obj, 0xbe) = profile_vtable();
  field<Word>(obj, 0xc2) = 0;
  init_filter_flags(obj + 0xc6);
  init_filter_flags(obj + 0xe2);
  field<Word>(obj, 0xff) = 0;
  field<Word>(obj, 0x103) = 0;
  field<const void *>(obj, 0x107) = profile_vtable();
  field<Word>(obj, 0x117) = 0;
  field<Word>(obj, 0x11b) = 0;
  field<Word>(obj, 0x11f) = 0;
  field<Word>(obj, 0x123) = 0;
#if defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) = server_application_profile_vtable;
#else
  field<const void *>(obj, 0x00) =
      UpperScreenVtable<&cache_driving_school_007460bc, 0x00971f14u,
                        &driving_school_on_open_004d8400,
                        &driving_school_on_close_004d8500,
                        &driving_school_on_tick_004d8450,
                        &driving_school_on_back_004d8d40, &vtbl_ret0,
                        &menus::driving_profile_bounds_0047c650>::table;
#endif
  field<Word>(obj, 0x2c) = 7;
  register_atexit(&dtor_004d81a0);
}

// Server 004D9360 / Main 004D9540 (champres.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004d9540, cpp_initializer_004d9360)() {
  auto *const obj = cell(HIGH_IMAGE(0x00971f40, 0x00970fb0));
  init_profile_base(obj, 0);
  field<Word>(obj, 0x37) = 0;
  field<Word>(obj, 0x3b) = 0;
  field<Word>(obj, 0x3f) = 0;
  field<Word>(obj, 0x1250) = 0xffffffffu;
  field<const void *>(obj, 0x00) = UPPER_SCREEN_VTBL_EX(
      cache_champres_00746300, 0x00973208u, &champres_on_open_004d9630,
      &vtbl_ret0, &vtbl_ret0, &ui_screen_pop_0);
  register_atexit(&dtor_004d9360);
}

// Server 004DB4F0 / Main 004DB6D0 (champsea.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004db6d0, cpp_initializer_004db4f0)() {
  auto *const obj = cell(HIGH_IMAGE(0x00973210, 0x00972280));
  init_profile_base(obj, 0);
  field<Word>(obj, 0x37) = 0;
  field<Word>(obj, 0x3b) = 0;
  field<Word>(obj, 0x3f) = 0;
  field<Word>(obj, 0x1d7c) = 0xffffffffu;
  field<const void *>(obj, 0x00) = UPPER_SCREEN_VTBL_EX(
      cache_champsea_00746850, 0x00975068u, &champsea_on_open_004db7e0,
      &vtbl_ret0, &vtbl_ret0, &ui_screen_pop_0);
  register_atexit(&dtor_004db4f0);
}

// Server 004DDA50 / Main 004DDC30 (weekend.win)
void __cdecl HIGH_IMAGE(cpp_initializer_004ddc30, cpp_initializer_004dda50)() {
  auto *const obj = cell(HIGH_IMAGE(0x0097b118, 0x0097a188));
  init_profile_base(obj, 0);
  field<Word>(obj, 0x37) = 0;
  field<Word>(obj, 0x3b) = 0;
  field<Word>(obj, 0x3f) = 0;
#if defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) = server_application_profile_vtable;
#else
  field<const void *>(obj, 0x00) =
      UpperScreenVtable<&cache_weekend_00747640, 0x00986cbcu,
                        &weekend_on_open_004de380, &weekend_on_close_004def20,
                        &weekend_on_tick_004df200, &weekend_on_back_004e19f0,
                        &weekend_btn_drive_advance>::table;
#endif
  field<const void *>(obj, 0x4d) = profile_vtable();
  init_inline_tree(obj + 0x52);
  field<const void *>(obj, 0x6e) = profile_vtable();
  init_inline_tree(obj + 0x73);
  field<const void *>(obj, 0x9f) = profile_vtable();
  field<Word>(obj, 0xa3) = 0;
  field<Word>(obj, 0xa7) = 0;
  field<Word>(obj, 0xab) = 0;
  field<Word>(obj, 0xaf) = 0;
  field<Word>(obj, 0xb7) = 0;
  field<Word>(obj, 0xdb) = 0xffffffffu;
  // Adjacent static buffers initialized by the same TU.
  init_ring_descriptor(cell(HIGH_IMAGE(0x00977a28, 0x00976a98)),
                       cell(HIGH_IMAGE(0x00977a6c, 0x00976adc)),
                       cell(HIGH_IMAGE(0x0097826c, 0x009772dc)),
                       cell(HIGH_IMAGE(0x0097827c, 0x009772ec)), 1u, 0x200u);
  init_setup_slots(cell(HIGH_IMAGE(0x00975079, 0x009740e9)));
  register_atexit(&dtor_004dda50);
}

// Server 004FCF50 / Main 004FD440 ("ban")
void __cdecl HIGH_IMAGE(cpp_initializer_004fd440, cpp_initializer_004fcf50)() {
  static constexpr char name[] = "ban";
  init_chat_command<HIGH_IMAGE(0x00b3c7d0, 0x00b3b840)>(name);
}

// Server 004FD060 / Main 004FD550 ("poll")
void __cdecl HIGH_IMAGE(cpp_initializer_004fd550, cpp_initializer_004fd060)() {
  static constexpr char name[] = "poll";
  init_chat_command<HIGH_IMAGE(0x00b3c720, 0x00b3b790)>(name);
}

// Server 004FD140 / Main 004FD630 ("list_polls")
void __cdecl HIGH_IMAGE(cpp_initializer_004fd630, cpp_initializer_004fd140)() {
  static constexpr char name[] = "list_polls";
  init_chat_command<HIGH_IMAGE(0x00b3c710, 0x00b3b780)>(name);
}

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 005261A0 ("PitEnter", 4) -> vtable 006F4C70
void __cdecl cpp_initializer_005261a0() {
  static constexpr char name[] = "PitEnter";
  auto *const obj = cell(0x00bd793c);
  field<const char *>(obj, 0x04) = name;
  field<Word>(obj, 0x08) = 4u;
  field<const void *>(obj, 0x00) = pit_enter_vtable_006f4c70;
}

// Main 00526320 ("PacePitEnter", 11) -> vtable 006F4F80
void __cdecl cpp_initializer_00526320() {
  static constexpr char name[] = "PacePitEnter";
  auto *const obj = cell(0x00bd78dc);
  field<const char *>(obj, 0x04) = name;
  field<Word>(obj, 0x08) = 11u;
  field<const void *>(obj, 0x00) = pace_pit_enter_vtable_006f4f80;
}
#else
// Server 00562030: 48-element BGCar static array (stride 0x15B8 at 00C110A0).
void __cdecl cpp_initializer_00562030() {
  auto *cursor = cell(0x00c11558);
  for (unsigned i = 0; i < 0x30u; ++i, cursor += 0x15b8u) {
    field<Word>(cursor - 0x4b0, 0) = 0;
    field<Word>(cursor - 0x4b4, 0) = 0;
    init_server_protected_float(cursor - 8, true);
    init_server_protected_float(cursor + 0x28, false);
    init_server_protected_double(cursor + 0x60);
    field<const void *>(cursor - 0x4b8, 0) = server_car_recorded_vtable;
    for (unsigned j = 0; j < 4u; ++j)
      clear_replay_voice_holder_004ecbd0(
          reinterpret_cast<void **>(cursor + 0xcce + j * 4u));
    for (unsigned j = 0; j < 4u; ++j)
      clear_replay_voice_holder_004ecbd0(
          reinterpret_cast<void **>(cursor + 0xcee + j * 4u));
    for (unsigned j = 0; j < 4u; ++j)
      clear_replay_voice_holder_004ecbd0(
          reinterpret_cast<void **>(cursor + 0xd03 + j * 4u));
    clear_replay_voice_holder_004ecbd0(
        reinterpret_cast<void **>(cursor + 0xef7));
  }
  register_atexit(&dtor_00562030);
}

// Server 005A9B10: 48-element SVCar array, 48 stride-0x32C entries, ring buf.
void __cdecl cpp_initializer_005a9b10() {
  auto *cursor = cell(0x00e0c44e);
  for (unsigned i = 0; i < 0x30u; ++i, cursor += 0x15b8u) {
    auto *const car = cursor - 0x11a6u;
    field<Word>(car, 4) = 0;
    field<Word>(car, 8) = 0;
    init_server_protected_float(car + 0x4b0, true);
    init_server_protected_float(car + 0x4e0, true);
    init_server_protected_double(car + 0x518);
    field<const void *>(car, 0) = server_car_recorded_vtable;
    for (unsigned j = 0; j < 4u; ++j)
      clear_replay_voice_holder_004ecbd0(
          reinterpret_cast<void **>(cursor - 0x20 + j * 4u));
    for (unsigned j = 0; j < 4u; ++j)
      clear_replay_voice_holder_004ecbd0(
          reinterpret_cast<void **>(cursor + j * 4u));
    for (unsigned j = 0; j < 4u; ++j)
      clear_replay_voice_holder_004ecbd0(
          reinterpret_cast<void **>(cursor + 0x15 + j * 4u));
    clear_replay_voice_holder_004ecbd0(
        reinterpret_cast<void **>(cursor + 0x209));
  }
  auto *slot = cell(0x00e4c538);
  for (unsigned i = 0; i < 0x30u; ++i, slot += 0x32cu)
    field<const void *>(slot, 0) = server_car_recorded_vtable;
  init_ring_descriptor(cell(0x00e55d98), cell(0x00e55ddc), cell(0x00e6dddc),
                       cell(0x00e6e0dc), 0x30u, 0x200u);
  register_atexit(&dtor_005a9b10);
}
#endif

// Server 00599540 / Main 00599A30: 48-element car view/rate array (stride 0x3EC).
void __cdecl HIGH_IMAGE(cpp_initializer_00599a30, cpp_initializer_00599540)() {
  auto *cursor = cell(HIGH_IMAGE(0x00d95744, 0x00d947b4));
  for (unsigned i = 0; i < 0x30u; ++i, cursor += 0x3ecu) {
    field<const void *>(cursor - 4, 0) = &car_view_outer_vtable;
    field<const void *>(cursor, 0) = &car_view_epoch_vtable;
#if defined(NR2003_SERVER_FOREGROUND)
    reinterpret_cast<CurrentViewEpoch *>(cursor)->clear_005b9bd0();
#else
    reinterpret_cast<CurrentViewEpoch *>(cursor)->clear_005ba0c0();
#endif
    field<const void *>(cursor - 4, 0) = &car_view_outer_vtable;
    field<const void *>(cursor, 0) = &car_view_epoch_vtable;
  }
}

// Server 005A7980..005A7B60 / Main 005A7E70..005A8050 (7 admin commands)
void __cdecl HIGH_IMAGE(cpp_initializer_005a7e70, cpp_initializer_005a7980)() {
  static constexpr char name[] = "eject";
  init_admin_command<HIGH_IMAGE(0x00e0c200, 0x00e0b270)>(name);
}

void __cdecl HIGH_IMAGE(cpp_initializer_005a7ec0, cpp_initializer_005a79d0)() {
  static constexpr char name[] = "yellow";
  init_admin_command<HIGH_IMAGE(0x00e0c1f8, 0x00e0b268)>(name);
}

void __cdecl HIGH_IMAGE(cpp_initializer_005a7f10, cpp_initializer_005a7a20)() {
  static constexpr char name[] = "black";
  init_admin_command<HIGH_IMAGE(0x00e0c140, 0x00e0b1b0)>(name);
}

void __cdecl HIGH_IMAGE(cpp_initializer_005a7f60, cpp_initializer_005a7a70)() {
  static constexpr char name[] = "clear_black";
  init_admin_command<HIGH_IMAGE(0x00e0c1b8, 0x00e0b228)>(name);
}

void __cdecl HIGH_IMAGE(cpp_initializer_005a7fb0, cpp_initializer_005a7ac0)() {
  static constexpr char name[] = "lap+";
  init_admin_command<HIGH_IMAGE(0x00e0c1ec, 0x00e0b25c)>(name);
}

void __cdecl HIGH_IMAGE(cpp_initializer_005a8000, cpp_initializer_005a7b10)() {
  static constexpr char name[] = "lap-";
  init_admin_command<HIGH_IMAGE(0x00e0c20c, 0x00e0b27c)>(name);
}

void __cdecl HIGH_IMAGE(cpp_initializer_005a8050, cpp_initializer_005a7b60)() {
  static constexpr char name[] = "track";
  init_admin_command<HIGH_IMAGE(0x00e0c1c4, 0x00e0b234)>(name);
}

// Server 005BF130 / Main 005BF620 ("SVRaceControlDescriptor")
void __cdecl HIGH_IMAGE(cpp_initializer_005bf620, cpp_initializer_005bf130)() {
  static constexpr char name[] = "SVRaceControlDescriptor";
  register_loading_descriptor(HIGH_IMAGE(0x00ee1024, 0x00ee0094), name,
                              &create_sv_race_control_descriptor);
}

// Server 005BF8A0 / Main 005BFD90 ("BGRaceControlDescriptor")
void __cdecl HIGH_IMAGE(cpp_initializer_005bfd90, cpp_initializer_005bf8a0)() {
  static constexpr char name[] = "BGRaceControlDescriptor";
  register_loading_descriptor(HIGH_IMAGE(0x00ee1038, 0x00ee00a8), name,
                              &create_bg_race_control_descriptor);
}

// Server 0061C790 / Main 0061CC80 (WON/Sierra auth/UI manager)
void __cdecl HIGH_IMAGE(cpp_initializer_0061cc80, cpp_initializer_0061c790)() {
  auto *const obj = cell(HIGH_IMAGE(0x00f997d0, 0x00f98840));
  field<std::uint8_t>(obj, 0x00) = 0;
  field<std::uint8_t>(obj, 0x04) = 0;
  field<Word>(obj, 0x08) = 0;
  field<Word>(obj, 0x0c) = 0;
  field<Word>(obj, 0x10) = 0;
  init_node_header(obj + 0x14);
  field<std::uint8_t>(obj, 0x24) = 0;
  field<Word>(obj, 0x1e3) = 0;
  init_vc6_tree(obj + 0x1e7);
  init_vc6_tree(obj + 0x1fb);
  init_vc6_tree(obj + 0x20f);
  init_vc6_tree(obj + 0x223);
  init_vc6_tree(obj + 0x237);
  field<Word>(obj, 0x259) = 0;
  field<Word>(obj, 0x25d) = 0;
  register_atexit(&dtor_0061c790);
}

// Server 00661850 / Main 00661D40 (RSA/ElGamal public key object)
void __cdecl HIGH_IMAGE(cpp_initializer_00661d40, cpp_initializer_00661850)() {
  auto *const obj = cell(HIGH_IMAGE(0x00f9cf68, 0x00f9bfd8));
  std::memset(obj, 0, 0xd8u);
  init_bigint_inline(obj + 0x0d8);
  init_bigint_inline(obj + 0x0f8);
  init_bigint_inline(obj + 0x118);
  init_bigint_inline(obj + 0x138);
  init_bigint_inline(obj + 0x158);
  init_bigint_inline(obj + 0x178);
  register_atexit(&dtor_00661850);
}

} // namespace HIGH_NS

#undef UPPER_SCREEN_VTBL_EX
#undef UPPER_SCREEN_VTBL
#undef HIGH_NS
#undef HIGH_IMAGE
