#include "../platform/msvc_alias.h"
#include "../platform/ptr32.h"
#include "menus/resource_manager.h"
#include "runtime/rts.h"

#if !defined(NR2003_SERVER_FOREGROUND)
#include "network/socket_startup.h"
#include "core/application.h"
#include "core/game_main.h"
#include "core/game_server_track_initialize.h"
#include "core/game_server_track_providers.h"
#include "core/main_player_control_flags.h"
#include "core/platform_input.h"
#include "core/player_directory.h"
#include "core/profile_series.h"
#include "core/series_flag.h"
#include "core/series_profiles.h"
#include "core/series_selection.h"
#include "core/vehicle_state_startup.h"
#include "physics/ai_blowover_aero.h"
#include "physics/crew_texture_load.h"
#include "physics/track_model_resource_queries.h"
#include "physics/track_model_resources.h"
#include "physics/vehicle_damage_runtime.h"
#include "graphics/ogl_configuration_filter.h"
#include "graphics/ogl_perspective_view.h"
#include "graphics/particle_system_runtime.h"
#include "graphics/renderer_texture_callers.h"
#include "graphics/startup_graphics_options.h"
#include "menus/application_profile.h"
#include "menus/application_view_session.h"
#include "menus/audio_buffer_layout.h"
#include "menus/audio_startup.h"
#include "menus/bff_input.h"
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
#include "menus/player_target_reset.h"
#include "menus/profile_layout.h"
#include "menus/view_registry_geometry.h"
#include "menus/view_registry_renderer.h"
#include "menus/window_dialog_commands.h"
#include "menus/window_dialogs.h"
#include <cmath>
#include <cstdio>
#include <windows.h>
#endif

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>

#if defined(NR2003_SERVER_FOREGROUND)
#define LOW_INIT_IMG(main_val, server_val) server_val
#define LOW_INIT_NS nr2003::server
#else
#define LOW_INIT_IMG(main_val, server_val) main_val
#define LOW_INIT_NS nr2003::core
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
struct piffChunk {
  unsigned long data[4];
};
__declspec(dllimport) success __cdecl fileCreate(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileOpenRead(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileDelete(const char *);
__declspec(dllimport) success __cdecl piffStartChunk(PapyFile *, piffChunk *,
                                                     unsigned long,
                                                     unsigned long);
__declspec(dllimport) success __cdecl piffEndChunk(PapyFile *, piffChunk *);
__declspec(dllimport) success __cdecl piffWriteChunk(PapyFile *, unsigned long,
                                                     unsigned long, long,
                                                     void *);

namespace nr::physics {
std::int32_t __cdecl check_default_model_00502460();
std::uint32_t __cdecl calculate_track_coordinates_005150fa(
    float *, float *, float *, float *, float *, float *, float *, float *,
    float *, float *, float *, float, float, std::uint32_t);
} // namespace nr::physics
namespace nr2003::network {
extern std::uint32_t particle_flags_00750130;
std::int32_t __cdecl task_rate_005f7c50();
void *__cdecl recorded_model_at_005aa360(std::uint32_t);
std::uint32_t __fastcall clear_session_object_holder_004ed0c0(void **);
std::uint32_t __fastcall release_session_object_holder_004ed160(
    void **, std::uint32_t = 0);
std::uint8_t __cdecl show_cockpit_in_mirror_004457a0();
std::uint8_t __cdecl show_gear_and_speed_00445760();
void __cdecl set_show_gear_and_speed_00445770(std::uint8_t value);
std::int32_t __cdecl background_count_005f7cb0();
} // namespace nr2003::network
namespace nr2003::menus {
std::uint8_t __cdecl query_renderer_188_005d4eb0();
std::uint32_t __cdecl dispatch_gauge_angles_0056edd0(const void *, const void *,
                                                     float, float, float, float,
                                                     float, float);
std::uint32_t __fastcall translate_layout_text_005f9730(void *, void *,
                                                        std::uint32_t,
                                                        std::uint16_t *,
                                                        std::uint32_t);
std::uint32_t __cdecl format_lap_localized_005f9900(void *, std::uint32_t,
                                                    std::uint16_t *,
                                                    std::uint32_t, ...);
std::uint32_t __cdecl transform_audio_voice_vector_005f6d20(float *,
                                                            const float *,
                                                            const float *);
void __cdecl detach_dialog_session_0060ea20(void *);
bool __cdecl release_view_resource_0060eb30(void *);
std::uint8_t __cdecl select_dialog_session_0060eb60(void *);
} // namespace nr2003::menus
#endif

namespace LOW_INIT_NS {

#if defined(NR2003_SERVER_FOREGROUND)
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
std::int32_t __cdecl task_get_rate_005f7760();
void **__fastcall clear_replay_voice_holder_004ecbd0(void **);
void __fastcall release_replay_voice_holder_004ecc70(void **);
void *__fastcall construct_vehicle_setup_005577c0(void *);
std::uint32_t __fastcall translate_layout_text_005f9240(void *, void *,
                                                        std::uint32_t,
                                                        std::uint16_t *,
                                                        std::uint32_t);
#else
extern std::uint8_t main_zero_state_00761000[0x84f000];
extern char selected_player_profile_0073b6b0[];
extern volatile std::uint32_t last_race_type_0073bab8;
void __cdecl rebuild_input_button_masks_0057c7f0();
void __cdecl rebuild_input_key_filter_0057c790();
std::int32_t __cdecl load_player_controls_0043f1c0();
std::int32_t __cdecl save_player_controls_0043f5e0();
extern volatile std::uint32_t input_count_00f5d208;
extern volatile std::uint32_t input_minimum_00f5d210[16];
extern volatile std::uint32_t input_center_00f5d290[16];
extern volatile std::uint32_t input_maximum_00f5d2d0[16];
extern volatile std::uint32_t input_samples_00f5d418[16];
extern volatile std::uint32_t input_buttons_00f5d4e8;
std::int32_t __cdecl register_exit_006c4f40(void(__cdecl *)());
void *__fastcall construct_vehicle_setup_00557cb0(void *);
std::int32_t __cdecl enter_series_cars_directory_0056c1e0();
std::int32_t __cdecl load_series_cars_0056c230(std::int32_t, const char *,
                                               std::uint32_t);
std::int32_t __cdecl series_car_count_0056c940(std::int32_t);
ProfileCar *__cdecl series_car_0056c9f0(std::int32_t);
bool __cdecl task_update_available_005f8da0(std::uint8_t *);
void __cdecl submit_task_update_005f8e20(std::uint8_t *);
void __cdecl platform_initialize_005d0950();
void __cdecl stop_focused_input_effects_005d0910();
void __cdecl play_focused_input_effects_005d0930();
void __cdecl poll_platform_input_005d0440();
void __cdecl input_update_axis_005d04d0(std::int32_t);
void __cdecl input_calibrate_axis_005d0a40(std::int32_t);
void __cdecl input_update_calibration_extrema_005d0cd0();
void __cdecl input_capture_centers_005d0d60();
float __cdecl input_axis_calibrated_005d0750(std::int32_t);
bool __cdecl input_axis_is_unipolar_005d0770(std::int32_t);
std::int32_t __cdecl input_axis_raw_005d07a0(std::int32_t);
std::int32_t __cdecl input_axis_min_005d07c0(std::int32_t);
std::int32_t __cdecl input_axis_max_005d07e0(std::int32_t);
std::int32_t __cdecl input_axis_center_005d0800(std::int32_t);
std::int32_t __cdecl game_background_phase_0055a5a0();
std::int32_t __cdecl set_game_background_request_0055a5b0(std::int32_t);
std::int32_t __cdecl selected_server_model_0055ab00();
std::uint32_t __cdecl sampled_input_is_one_0057af40(std::int32_t);
void *__cdecl map_car_configuration_00432cf0(const void *);
extern std::uint8_t car_query_mode_0074c97c[4];
extern volatile std::uint8_t session_voice_text_ready_008a19bd;
extern wchar_t session_voice_text_008a1a48[];
std::uint8_t *__cdecl server_model_interface_00562f70(std::uint32_t);
void __cdecl begin_render_pose_frame_0055bfd0();
void __cdecl begin_replay_render_pose_frame_0055bfd0();
void __cdecl end_render_pose_frame_0055bfd0();
bool __cdecl sample_interpolated_car_pose_0055bfd0(std::uint32_t, float[3],
                                                   float[3], float[4], float *,
                                                   float *, float *);
bool __cdecl sample_interpolated_car_anim_0055bfd0(
    std::uint32_t, float *, float *, float[4], float[4], float[3], float *,
    float *, float *, float *);
std::uint64_t __cdecl rdtsc_005cfcfc();
std::uint64_t __cdecl task_cpu_rate_005f7fb0();
void *__cdecl write_track_quaternion_matrix_005f6e40(void *, const void *);
void __cdecl build_replay_basis_005f6f20(float *, float, float, float);
void __cdecl compose_replay_basis_005f6b50(float *, const float *,
                                           const float *);
std::uint32_t __cdecl extract_track_frame_angles_005f74c0(void *, void *,
                                                         void *, const void *);
std::uint32_t __cdecl build_track_quaternion_005f7200(void *, std::uint32_t,
                                                      std::uint32_t,
                                                      std::uint32_t);

// Shared stock NR2003 camera evaluator (00567E10 / 00569B10 / 00587D20) exported
// for both driving_viewport_render_004c0b80 and weekend_portal_render.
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
std::uint32_t __cdecl save_session_player_00444fc0();
void __cdecl reset_graphics_defaults_00441490();
void __cdecl apply_player_graphics_00441e50();
void update_track_scene_switches_00588c00();
void __cdecl load_foreground_driver_objects_00428a20(
    std::uint8_t *, std::uint8_t *, std::uint8_t *, std::uint8_t *,
    std::uint8_t *, std::uint8_t *);
std::int32_t attach_active_cars_to_scene_00588450(
    void *live_scene, std::int32_t cockpit_slot, void **out_attached,
    std::int32_t max_attached, void **out_cockpit_drv = nullptr,
    std::uint8_t **out_cockpit_view = nullptr);
void set_car_predraw_mirror_fallback(std::int32_t slot, bool hide);
void detach_active_cars_from_scene_005891d7(void *live_scene,
                                            void *const *attached,
                                            std::int32_t count);
std::int32_t attach_active_pit_crews_to_scene_00588dc0(
    void *live_scene, void **out_attached, std::int32_t max_attached);
void detach_active_pit_crews_from_scene_0058914b(void *live_scene,
                                                 void *const *attached,
                                                 std::int32_t count);
#endif

namespace {

using Word = std::uint32_t;

#pragma pack(push, 1)
template <class T> struct PackedField {
  T value;
};
#pragma pack(pop)

template <class T = Word>
volatile T &field(void *object, std::size_t offset = 0) {
  auto *bytes = static_cast<std::uint8_t *>(object);
  return reinterpret_cast<volatile PackedField<T> *>(bytes + offset)->value;
}

std::uint8_t *arena_cell(Word stock_address) {
#if defined(NR2003_SERVER_FOREGROUND)
  return server_zero_state_00760000 + (stock_address - 0x00760000u);
#else
  return main_zero_state_00761000 + (stock_address - 0x00761000u);
#endif
}

void register_atexit(void(__cdecl *callback)()) {
#if defined(NR2003_SERVER_FOREGROUND)
  register_exit_006c4a50(callback);
#else
  register_exit_006c4f40(callback);
#endif
}

std::int32_t query_task_rate() {
#if defined(NR2003_SERVER_FOREGROUND)
  return task_get_rate_005f7760();
#else
  return network::task_rate_005f7c50();
#endif
}

void clear_voice_holder(void *slot) {
#if defined(NR2003_SERVER_FOREGROUND)
  clear_replay_voice_holder_004ecbd0(static_cast<void **>(slot));
#else
  network::clear_session_object_holder_004ed0c0(static_cast<void **>(slot));
#endif
}

void release_voice_holder(void *slot) {
#if defined(NR2003_SERVER_FOREGROUND)
  release_replay_voice_holder_004ecc70(static_cast<void **>(slot));
#else
  network::release_session_object_holder_004ed160(static_cast<void **>(slot));
#endif
}

void construct_vehicle_setup(void *slot) {
#if defined(NR2003_SERVER_FOREGROUND)
  construct_vehicle_setup_005577c0(slot);
#else
  construct_vehicle_setup_00557cb0(slot);
#endif
}

void translate_text_to_ascii(Word string_id, std::uint8_t *dst,
                             std::size_t dst_size) {
  std::uint16_t wide_buf[0x20] = {};
  auto *const translator = arena_cell(LOW_INIT_IMG(0x00f72794u, 0x00f71804u));
#if defined(NR2003_SERVER_FOREGROUND)
  translate_layout_text_005f9240(translator, nullptr, string_id, wide_buf,
                                 0x20u);
#else
  menus::translate_layout_text_005f9730(translator, nullptr, string_id,
                                        wide_buf, 0x20u);
#endif
  std::size_t i = 0;
  for (; i + 1 < dst_size && i < 0x20u && wide_buf[i] != 0; ++i)
    dst[i] = static_cast<std::uint8_t>(wide_buf[i] & 0xffu);
  if (dst_size > 0)
    dst[i] = 0;
}

bool acquire_guard(Word guard_addr, std::uint8_t bit) {
  auto &guard = field<std::uint8_t>(arena_cell(guard_addr));
  if ((guard & bit) != 0)
    return false;
  guard = static_cast<std::uint8_t>(guard | bit);
  return true;
}

// --- Exact-ABI __thiscall/__fastcall vtable slot helpers ---
Word __fastcall slot_ret0_zero(void *, void *) { return 0u; }
Word __fastcall slot_ret0_one(void *, void *) { return 1u; }
void *__fastcall slot_ret0_null(void *, void *) { return nullptr; }
Word __fastcall slot_ret4_zero(void *, void *, Word) { return 0u; }
void *__fastcall slot_ret4_dtor(void *self, void *, Word flags) {
  if ((flags & 1u) != 0 && self)
    ::_memFree(self);
  return self;
}
Word __fastcall slot_ret8_zero(void *, void *, Word, Word) { return 0u; }
Word __fastcall slot_ret16_zero(void *, void *, Word, Word, Word, Word) {
  return 0u;
}
void __fastcall slot_ret20_dims(void *, void *, Word *, Word *, Word *, Word *,
                                Word *) {}

// Event listener callbacks (Main/Server 0044B8F0, 00452C60).
void __cdecl event_listener_cb_0044b8f0(void *, void *) {}
void __cdecl event_listener_cb_00452c60(void *, void *) {}

// Real C++ vtables with exact stock slot counts and ret N stack cleanup.
const void *const event_listener_vtable[2] = {
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
};

// Spotter event vtable (stock 006EFA2C / 006EEA2C: 10 slots, ret 0,0,0,0,8,8,0,4,4,0).
const void *const spotter_vtable[10] = {
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret8_zero),
    reinterpret_cast<const void *>(&slot_ret8_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret4_zero),
    reinterpret_cast<const void *>(&slot_ret4_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
};

// HUD/telemetry panel vtable (stock 006EFE5C..006EFF64: 8 slots, ret 4,4,0,0,0,4,0,0).
const void *const hud_panel_vtable[8] = {
    reinterpret_cast<const void *>(&slot_ret4_zero),
    reinterpret_cast<const void *>(&slot_ret4_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret4_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
};

// Generic helper/sub-object vtable (8 slots, ret 0 / ret 4 dtor).
const void *const generic_subobject_vtable[8] = {
    reinterpret_cast<const void *>(&slot_ret4_dtor),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
};

#if !defined(NR2003_SERVER_FOREGROUND)
// NR2003.exe 005FB3B0: push a target ApplicationProfile view via slot 18 (+0x48).
void push_screen_view_005fb3b0(void *screen) {
  if (!screen)
    return;
  auto *const vtable = field<void *const *>(screen, 0);
  if (vtable && vtable[18])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtable[18])(screen,
                                                                     nullptr);
}

// NR2003.exe 004C1AB0 / 004C1AC0: shared btnBack / btnAdvance dispatchers.
void __fastcall ui_back_button_004c1ab0(void *self, void *) {
  if (!self)
    return;
  auto *const vtable = field<void *const *>(self, 0);
  if (vtable && vtable[32])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtable[32])(self,
                                                                     nullptr);
}

// NR2003.exe 0049D000: shared btnAdvance / btnDone dispatcher -> vtable[33] (+0x84).
void __fastcall ui_advance_button_004c1ac0(void *self, void *) {
  if (!self)
    return;
  auto *const vtable = field<void *const *>(self, 0);
  if (vtable && vtable[33])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtable[33])(self,
                                                                     nullptr);
}

// Default UIViewBase back/done action: pop back to previous screen (Main Menu).
void __fastcall ui_screen_pop_back(void *self, void *) {
  menus::pop_application_view_005fb000(self, nullptr);
}

// NR2003.exe 004C1960: UIViewBase onEvent (handles ESC key -> back).
void __fastcall ui_screen_on_event_004c1960(void *self, void *,
                                            const Word *event) {
  if (!event)
    return;
  if (event[0] == 0x0b0du && event[1] == 0x6cu)
    ui_back_button_004c1ab0(self, nullptr);
}

// NR2003.exe 004C1290 / 004C1110: UIViewBase onOpen (binds btnBack->btnRed,
// btnAdvance->btnGreen, and hides btnChat when not in an online session).
Word __fastcall ui_screen_on_open_004c1290(void *self, void *) {
  if (void *const resource = field<void *>(self, 0x20)) {
    void *btn_back = nullptr;
    if (menus::find_dialog_button_005fbdd0(resource, nullptr, &btn_back,
                                           "btnBack") &&
        btn_back) {
      auto *const vtbl = field<void *const *>(btn_back, 0);
      if (vtbl && vtbl[0x50 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x50 / 4])(
            btn_back, nullptr);
      const menus::WindowDialogBinding binding = {
          "btnRed", 0x0aaa0000u, 2u, nullptr,
          reinterpret_cast<void *>(&ui_back_button_004c1ab0), 0u};
      menus::register_resource_event_0060e140(btn_back, &binding);
    }
    void *btn_advance = nullptr;
    if (menus::find_dialog_button_005fbdd0(resource, nullptr, &btn_advance,
                                           "btnAdvance") &&
        btn_advance) {
      auto *const vtbl = field<void *const *>(btn_advance, 0);
      if (vtbl && vtbl[0x50 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x50 / 4])(
            btn_advance, nullptr);
      const menus::WindowDialogBinding binding = {
          "btnGreen", 0x0aaa0000u, 2u, nullptr,
          reinterpret_cast<void *>(&ui_advance_button_004c1ac0), 0u};
      menus::register_resource_event_0060e140(btn_advance, &binding);
    }
    // NR2003.exe 004C12DF..004C149F / 004C1110: hide btnChat unless online (race_type == 3).
    if (last_race_type_0073bab8 != 3u) {
      if (void *const root = field<void *>(resource, 0x29)) {
        if (void *const record =
                menus::find_layout_record_0060e070(root, "btnChat")) {
          if (void *const ctrl = field<void *>(record, 0x46d)) {
            auto *const cvtbl = field<void *const *>(ctrl, 0);
            if (cvtbl && cvtbl[0x4c / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *)>(
                  cvtbl[0x4c / 4])(ctrl, nullptr);
          }
        }
      }
    }
  }
  return 1u;
}

// Control table helpers for sub-screens.
struct ProfileCacheDescriptor {
  const char *win_file;
  void *loaded_header;
  const menus::WindowDialogBinding *controls;
  const char *lyt_file;
  void *extra;
  std::uint32_t(__cdecl *on_activate)();
  void(__cdecl *on_deactivate)();
};
NR_ASSERT_LAYOUT_32((sizeof(ProfileCacheDescriptor) == 28), "");

void __fastcall ctrl_noop_ret0(void *, void *) {}
void __fastcall ctrl_noop_ret4(void *, void *, Word) {}

const menus::WindowDialogBinding empty_controls[1] = {
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// Opponent Manager btnDone (NR2003.exe 0049D000): pop back to Main Menu.
void __fastcall oppmgr_btn_done_0049d000(void *self, void *) {
  menus::pop_application_view_005fb000(self, nullptr);
}

// Multiplayer btnConnectToFlipside (NR2003.exe 00495460): push flipside.win (008B85D8).
void __fastcall multi_btn_flipside_00495460(void *, void *) {
  push_screen_view_005fb3b0(arena_cell(0x008b85d8u));
}

// Driving screen ESC box close (NR2003.exe 00476C00): hide ESC box & resume.
void __fastcall driving_btn_esc_00476c00(void *self, void *);

// --- Per-screen control tables and ProfileCache descriptors ---

// Forward declarations for bestlaps.win callbacks (008B1AF0, cache 00734550).
Word __fastcall bestlaps_on_open_004599d0(void *self, void *);
Word __fastcall bestlaps_on_close_00459a20(void *self, void *);
void __fastcall bestlaps_rad_sim_mode_0045a380(void *self, void *, Word mode);
void __fastcall bestlaps_ddn_vehicle_type_0045a3a0(void *self, void *);
void __fastcall bestlaps_btn_clear_record_0045a4a0(void *self, void *);
void __fastcall bestlaps_btn_clear_all_0045a520(void *self, void *);
void __fastcall bestlaps_btn_export_0045a600(void *self, void *);

// bestlaps.win (008B1AF0, cache 00734550, sec 008B2130, vtable 006EFD48)
const menus::WindowDialogBinding bestlaps_controls[6] = {
    {"radSimMode", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&bestlaps_rad_sim_mode_0045a380), 0u},
    {"ddnVehicleType", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&bestlaps_ddn_vehicle_type_0045a3a0), 0u},
    {"btnClearRecord", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&bestlaps_btn_clear_record_0045a4a0), 0u},
    {"btnClearAllRecords", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&bestlaps_btn_clear_all_0045a520), 0u},
    {"btnExport", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&bestlaps_btn_export_0045a600), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
ProfileCacheDescriptor bestlaps_cache = {
    "bestlaps.win", nullptr, bestlaps_controls, "bestlaps.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// Forward declarations for flipside.win and multi.win callbacks.
void __fastcall flipside_chk_log_chat_0046b900(void *self, void *, Word checked);
void __fastcall flipside_chk_max_latency_0046eb40(void *self, void *, Word checked);
void __fastcall flipside_btn_dn_latency_0046ebe0(void *self, void *);
void __fastcall flipside_btn_up_latency_0046ec00(void *self, void *);
void __fastcall flipside_btn_mode_0046eda0(void *self, void *, std::int32_t dir);
void __fastcall flipside_btn_host_race_004708d0(void *self, void *);
void __fastcall flipside_chk_host_track_004706c0(void *self, void *,
                                                 std::int32_t idx);
void __fastcall flipside_chk_host_lpi_004706e0(void *self, void *);
void __fastcall flipside_btn_ping_00470790(void *self, void *);
void __fastcall flipside_btn_details_00470830(void *self, void *);
void __fastcall multi_chk_log_chat_00491da0(void *self, void *, Word checked);
void __fastcall multi_chk_max_latency_00495190(void *self, void *, Word checked);
void __fastcall multi_btn_dn_latency_00495210(void *self, void *);
void __fastcall multi_btn_up_latency_00495230(void *self, void *);
void __fastcall multi_btn_config_00495250(void *self, void *);

// champ.win (008B5770, cache 00734EB0, sec 008B57B8, vtable 006EFFB8)
// Stock NR2003.exe has an empty BSS control table at 008B57BC; interaction is vtable-driven.
ProfileCacheDescriptor champ_cache = {
    "champ.win", nullptr, empty_controls, "champ.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// credits.win (008B5A80, cache 00735308, sec 008B5B00, vtable 006F00C8)
// Stock NR2003.exe has an empty BSS control table at 008B5B04; interaction is vtable-driven.
ProfileCacheDescriptor credits_cache = {
    "credits.win", nullptr, empty_controls, "credits.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// winning.win (008B5B38, cache 0073542C, sec 008B8278, vtable 006F0248)
// Stock NR2003.exe has an empty BSS control table at 008B827C; interaction is vtable-driven.
ProfileCacheDescriptor winning_cache = {
    "winning.win", nullptr, empty_controls, "winning.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// flipside.win (008B85D8, cache 007362C8, controls 00735CA8, sec 008B8EF0, vtable 006F03A0)
const menus::WindowDialogBinding flipside_controls[] = {
    {"chkLogChat", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&flipside_chk_log_chat_0046b900), 0u},
    {"chkMaxLatency", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&flipside_chk_max_latency_0046eb40), 0u},
    {"btnDnMaxlatency", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&flipside_btn_dn_latency_0046ebe0), 0u},
    {"btnUpMaxlatency", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&flipside_btn_up_latency_0046ec00), 0u},
    {"btnFwdMode", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&flipside_btn_mode_0046eda0), 1u},
    {"btnBckMode", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&flipside_btn_mode_0046eda0), 0xffffffffu},
    {"btnPing", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&flipside_btn_ping_00470790), 0u},
    {"btnDetails", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&flipside_btn_details_00470830), 0u},
    {"btnHostRace", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&flipside_btn_host_race_004708d0), 0u},
    {"chk_H_RoadCourse", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&flipside_chk_host_track_004706c0), 0u},
    {"chk_H_ShortTrack", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&flipside_chk_host_track_004706c0), 1u},
    {"chk_H_Speedway", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&flipside_chk_host_track_004706c0), 2u},
    {"chk_H_SSpeedway", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&flipside_chk_host_track_004706c0), 3u},
    {"chk_H_LPI", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&flipside_chk_host_lpi_004706e0), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
ProfileCacheDescriptor flipside_cache = {
    "flipside.win", nullptr, flipside_controls, "flipside.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// Forward declarations for driving, lessons, and multi callbacks used in control tables below.
void __fastcall driving_btn_esc_line_00476c20(void *self, void *, Word line_id);
void __fastcall lessons_tbl_click_00487e30(void *self, void *, std::int32_t row);
void __fastcall lessons_tbl_dblclick_004875e0(void *self, void *, std::int32_t row);
void __fastcall multi_btn_motd_dismiss(void *self, void *);
void __fastcall multi_btn_modem_status_cancel(void *self, void *);
void __fastcall fullrpy_ddn_cam_name_0047c270(void *, void *);
void __fastcall fullrpy_ddn_cam_focus_0047c280(void *, void *);
void __fastcall fullrpy_btn_drv_up_0047c290(void *, void *);
void __fastcall fullrpy_btn_drv_dn_0047c2a0(void *, void *);
void __fastcall fullrpy_btn_cam_up_0047c2b0(void *, void *);
void __fastcall fullrpy_btn_cam_dn_0047c2c0(void *, void *);
void __fastcall fullrpy_btn_transport_0047c2d0(void *, void *, Word cmd_id);
void __fastcall fullrpy_btn_lap_0047c2e0(void *, void *, Word dir);
void __fastcall fullrpy_btn_exit_0047c2f0(void *self, void *);
void __fastcall fullrpy_sli_replay_commit_00479b30(void *, void *,
                                                   std::int32_t val);
void __fastcall fullrpy_sli_replay_drag_00479b70(void *, void *,
                                                 std::int32_t val);

// driving.win (008B8F40, cache 00736F54, sec 008B968C)
const menus::WindowDialogBinding driving_controls[8] = {
    {"btnESCBoxLine0", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&driving_btn_esc_line_00476c20), 0u},
    {"btnESCBoxLine1", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&driving_btn_esc_line_00476c20), 1u},
    {"btnESCBoxLine2", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&driving_btn_esc_line_00476c20), 2u},
    {"btnESCBoxLine3", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&driving_btn_esc_line_00476c20), 3u},
    {"btnESCBoxLine4", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&driving_btn_esc_line_00476c20), 4u},
    {"btnESCBoxLine5", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&driving_btn_esc_line_00476c20), 5u},
    {"btnESCBoxESCToClose", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&driving_btn_esc_00476c00), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
ProfileCacheDescriptor driving_cache = {
    "driving.win", nullptr, driving_controls, "driving.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// fullrpy.win (008B96B0, cache 00737774, controls 007374F8, sec 008B99C0)
const menus::WindowDialogBinding fullrpy_controls[] = {
    {"ddncameraName", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&fullrpy_ddn_cam_name_0047c270), 0u},
    {"ddncameraFocus", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&fullrpy_ddn_cam_focus_0047c280), 0u},
    {"btndrvrup", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_drv_up_0047c290), 0u},
    {"btndrvrdwn", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_drv_dn_0047c2a0), 0u},
    {"btnCamUp", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_cam_up_0047c2b0), 0u},
    {"btnCamDwn", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_cam_dn_0047c2c0), 0u},
    {"btnrwend", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 0u},
    {"btnrw", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 1u},
    {"btnrwone", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 2u},
    {"btnplapaus", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 3u},
    {"btnffone", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 4u},
    {"btnslomotion", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 5u},
    {"btnff", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 6u},
    {"btnffend", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 7u},
    {"btnsave", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 9u},
    {"btnIncB", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 10u},
    {"btnIncF", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 11u},
    {"btnNextSession", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 12u},
    {"btnPrevSession", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_transport_0047c2d0), 13u},
    {"btnDnLap", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_lap_0047c2e0), 0xffffffffu},
    {"btnUpLap", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_lap_0047c2e0), 1u},
    {"btnfull", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_exit_0047c2f0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&fullrpy_btn_exit_0047c2f0), 0u},
    {"FullReplayTMaster", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&fullrpy_sli_replay_commit_00479b30), 0u},
    {"FullReplayTMaster", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&fullrpy_sli_replay_drag_00479b70), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
ProfileCacheDescriptor fullrpy_cache = {
    "fullrpy.win", nullptr, fullrpy_controls, "fullrpy.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// carsetup.win (008BE5E0, cache 0073ACDC, sec 008C2C80, controls 007385C0)
// carsetup_a.win (008B9ED8, cache 00739EEC, sec 008BE598) shares the same garage handlers.
extern const menus::WindowDialogBinding carsetup_controls[];
ProfileCacheDescriptor carsetup_a_cache = {
    "carsetup_a.win", nullptr, carsetup_controls, "carsetup_a.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

ProfileCacheDescriptor carsetup_cache = {
    "carsetup.win", nullptr, carsetup_controls, "carsetup.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// lapchart.win (008C4D08, cache 0073B530, sec 008C4D8C)
ProfileCacheDescriptor lapchart_cache = {
    "lapchart.win", nullptr, empty_controls, "lapchart.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// lessons.win (008C4DB8, cache 0073B5E8, sec 008C52E8)
const menus::WindowDialogBinding lessons_controls[3] = {
    {"tblLessons", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<void *>(&lessons_tbl_click_00487e30), 0u},
    {"tblLessons", 0x0aaa4001u, 4u, nullptr,
     reinterpret_cast<void *>(&lessons_tbl_dblclick_004875e0), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
ProfileCacheDescriptor lessons_cache = {
    "lessons.win", nullptr, lessons_controls, "lessons.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// multi.win (008CD6C0, cache 0073CFE8, controls 0073CD48, sec 008CE018)
// Implemented in src/menus/multiplayer_screen.inc.

// --- Shared widget lookup & text/visibility helpers ---

bool find_widget_by_kind(void *resource, void **out, const char *name,
                         std::uint32_t expected_kind) {
  if (!resource || !out || !name)
    return false;
  void *const root = field<void *>(resource, 0x29);
  if (!root)
    return false;
  void *const record = menus::find_layout_record_0060e070(root, name);
  if (!record)
    return false;
  void *const ctrl = field<void *>(record, 0x46d);
  if (!ctrl)
    return false;
  if (menus::layout_control_kind_00609e80(ctrl, nullptr) != expected_kind)
    return false;
  *out = ctrl;
  return true;
}

void widget_hide(void *widget) {
  if (!widget)
    return;
  auto *const vtbl = field<void *const *>(widget, 0);
  if (vtbl && vtbl[0x4c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x4c / 4])(
        widget, nullptr);
}

void widget_show(void *widget) {
  if (!widget)
    return;
  auto *const vtbl = field<void *const *>(widget, 0);
  if (vtbl && vtbl[0x50 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x50 / 4])(
        widget, nullptr);
}

void edit_set_text(void *edit, const char *text) {
  if (!edit)
    return;
  auto *const vtbl = field<void *const *>(edit, 0);
  if (vtbl && vtbl[0x80 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
        vtbl[0x80 / 4])(edit, nullptr, text ? text : "");
}

// NR2003.exe 00489498..004894AA: TextLabel (find_dialog_title_005fbf80) sets text
// through its inner text sprite pointer at [label + 0x1ae] -> vtable[+0x6c].
void label_set_text(void *label, const char *text) {
  if (!label)
    return;
  void **const holder = field<void **>(label, 0x1ae);
  if (!holder || !*holder)
    return;
  void *const sprite = *holder;
  auto *const vtbl = field<void *const *>(sprite, 0);
  if (vtbl && vtbl[0x6c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
        vtbl[0x6c / 4])(sprite, nullptr, text ? text : "");
}

void checkbox_set_checked(void *resource, const char *name,
                          std::uint32_t checked) {
  void *chk = nullptr;
  if (!find_widget_by_kind(resource, &chk, name, 2u) || !chk)
    return;
  auto *const vtbl = field<void *const *>(chk, 0);
  if (vtbl && vtbl[0x2c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
        vtbl[0x2c / 4])(chk, nullptr, checked ? 1u : 0u);
}

void radio_set_index(void *resource, const char *name, std::int32_t index) {
  void *rad = nullptr;
  if (!find_widget_by_kind(resource, &rad, name, 0x12u) || !rad)
    return;
  menus::select_radio_group_index_0060a670(rad, nullptr, index);
}

void slider_set_range_value(void *resource, const char *sli_name,
                            const char *txt_name, std::int32_t min_v,
                            std::int32_t max_v, std::int32_t val,
                            const char *fmt) {
  void *sli = nullptr;
  if (find_widget_by_kind(resource, &sli, sli_name, 0x0eu) && sli) {
    auto *const vtbl = field<void *const *>(sli, 0);
    // NR2003.exe 0049DFEE..0049DFFC: kind 0x0e (layout_repeat_group_table_006f9330)
    // slot 36 (+0x90) = propagate_multiline_range_005fdf00(source=nullptr, min, max) (ret 12);
    // slot 11 (+0x2c) = forward_multiline_group_selection_005ff950(val) (ret 4).
    if (vtbl && vtbl[0x90 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *, std::int32_t,
                                          std::int32_t)>(vtbl[0x90 / 4])(
          sli, nullptr, nullptr, min_v, max_v);
    if (vtbl && vtbl[0x2c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t)>(
          vtbl[0x2c / 4])(sli, nullptr, val);
  }
  if (txt_name && fmt) {
    void *lbl = nullptr;
    if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl, txt_name) &&
        lbl) {
      char buf[32] = {};
      format_006c4f81(buf, fmt, val);
      label_set_text(lbl, buf);
    }
  }
}

// ============================================================================
// Best Laps Screen (bestlaps.win, 008B1AF0, stock vtable 006EFD48)
// ============================================================================

struct BestLapsState {
  Word sim_mode; // NR2003.exe 00734450 (0=Simulation, 1=Arcade)
  std::int32_t car_class; // NR2003.exe 008B212C (0..3)
};

BestLapsState bestlaps_state = {0u, 0};

// NR2003.exe 004592C0 / 00459320: write lap time (double) or flags (uint32)
// into TrackTargetBank row + 0x80 + ((sim_mode*4 + car_class)*3 + session)*84.
std::uint8_t *bestlaps_record_slot_004592c0(TrackTargetBank *bank,
                                            std::int32_t sim_mode,
                                            std::int32_t car_class,
                                            std::int32_t session_type,
                                            std::int32_t track_idx) {
  if (!bank || sim_mode < 0 || sim_mode >= 2 || car_class < 0 ||
      car_class >= 4 || session_type < 0 || session_type >= 3)
    return nullptr;
  std::int32_t resolved = track_idx;
  if (bank->resolve_004593a0(&resolved, track_idx) != 1u)
    return nullptr;
  auto *const bank_bytes = reinterpret_cast<std::uint8_t *>(bank);
  auto *const row = field<std::uint8_t *>(
      bank_bytes, 0x55u + static_cast<std::size_t>(resolved) * 4u);
  if (!row)
    return nullptr;
  const std::size_t entry =
      static_cast<std::size_t>((sim_mode * 4 + car_class) * 3 + session_type);
  return row + 0x80u + entry * 84u;
}

void bestlaps_set_record_time_004592c0(TrackTargetBank *bank, double lap_time,
                                       std::int32_t sim_mode,
                                       std::int32_t car_class,
                                       std::int32_t session_type,
                                       std::int32_t track_idx) {
  if (auto *const slot = bestlaps_record_slot_004592c0(
          bank, sim_mode, car_class, session_type, track_idx)) {
    field<std::uint8_t>(bank, 4) = 1u;
    field<double>(slot, 0) = lap_time;
  }
}

void bestlaps_set_record_flags_00459320(TrackTargetBank *bank, Word flags,
                                        std::int32_t sim_mode,
                                        std::int32_t car_class,
                                        std::int32_t session_type,
                                        std::int32_t track_idx) {
  if (auto *const slot = bestlaps_record_slot_004592c0(
          bank, sim_mode, car_class, session_type, track_idx)) {
    field<std::uint8_t>(bank, 4) = 1u;
    field<Word>(slot, 8) = flags;
  }
}

// NR2003.exe 00459E00: refresh bestlaps.win table rows for current sim_mode and car_class.
void bestlaps_refresh_00459e00(void *self) {
  if (!self)
    return;
  if (void *const rad = field<void *>(self, 0x44))
    menus::select_radio_group_index_0060a670(
        rad, nullptr, static_cast<std::int32_t>(bestlaps_state.sim_mode));
  void *const tbl = field<void *>(self, 0x64);
  auto *const bank =
      reinterpret_cast<TrackTargetBank *>(field<void *>(self, 0x74));
  if (!tbl || !bank)
    return;
  while (menus::column_control_row_count_006090a0(tbl, nullptr) > 0)
    menus::remove_column_control_row_00608f80(tbl, nullptr, 0);
  const std::int32_t track_count = bank->count_00459060();
  const std::int32_t sim_mode = static_cast<std::int32_t>(bestlaps_state.sim_mode);
  const std::int32_t car_class = bestlaps_state.car_class;
  for (std::int32_t t = 0; t < track_count; ++t) {
    const char *track_name =
        reinterpret_cast<const char *>(configuration_track_name_00595520(t));
    if (!track_name)
      track_name = "";
    char cells[4][64] = {};
    std::snprintf(cells[0], sizeof(cells[0]), "%s", track_name);
    for (std::int32_t s = 0; s < 3; ++s) {
      const auto *const slot =
          bestlaps_record_slot_004592c0(bank, sim_mode, car_class, s, t);
      const double lap_sec = slot ? field<double>(const_cast<std::uint8_t *>(slot), 0)
                                  : -1.0;
      if (lap_sec > 0.0)
        std::snprintf(cells[s + 1], sizeof(cells[s + 1]), "%.3f", lap_sec);
      else
        std::snprintf(cells[s + 1], sizeof(cells[s + 1]), "---");
    }
    const std::int32_t row_idx =
        menus::append_column_control_row_00608f60(tbl, nullptr);
    if (row_idx >= 0) {
      for (std::int32_t col = 0; col < 4; ++col) {
        menus::set_column_byte_text_default_00608ea0(
            tbl, nullptr, row_idx, col,
            reinterpret_cast<const std::uint8_t *>(cells[col]));
      }
    }
  }
}

// NR2003.exe 004599D0 / 00459AF0: Best Laps onOpen.
Word __fastcall bestlaps_on_open_004599d0(void *self, void *) {
  if (!self)
    return 0u;
  if (void *const resource = field<void *>(self, 0x20)) {
    void *rad = nullptr;
    void *ddn = nullptr;
    void *lst = nullptr;
    void *tbl = nullptr;
    find_widget_by_kind(resource, &rad, "radSimMode", 0x12u);
    find_widget_by_kind(resource, &ddn, "ddnVehicleType", 0x10u);
    find_widget_by_kind(resource, &lst, "lstVehicleType", 0x11u);
    find_widget_by_kind(resource, &tbl, "tblBestLaps", 0x13u);
    field<void *>(self, 0x44) = rad;
    field<void *>(self, 0x5c) = lst;
    field<void *>(self, 0x60) = ddn;
    field<void *>(self, 0x64) = tbl;
  }
  field<std::int32_t>(arena_cell(0x008b212cu)) = bestlaps_state.car_class;
  const Word ok = ui_screen_on_open_004c1290(self, nullptr);
  if (ok)
    bestlaps_refresh_00459e00(self);
  return ok;
}

// NR2003.exe 00459A20: Best Laps onClose.
Word __fastcall bestlaps_on_close_00459a20(void *self, void *) {
  if (self)
    field<void *>(self, 0x64) = nullptr;
  return 1u;
}

// NR2003.exe 0045A380: radSimMode handler (0=Simulation, 1=Arcade).
void __fastcall bestlaps_rad_sim_mode_0045a380(void *self, void *, Word mode) {
  bestlaps_state.sim_mode = (mode != 0u) ? 1u : 0u;
  bestlaps_refresh_00459e00(self);
}

// NR2003.exe 0045A3A0: ddnVehicleType handler (select car class 0..3).
void __fastcall bestlaps_ddn_vehicle_type_0045a3a0(void *self, void *) {
  if (!self)
    return;
  void *const lst = field<void *>(self, 0x5c);
  if (!lst)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(lst, nullptr);
  if (sel >= 0 && sel < 4) {
    bestlaps_state.car_class = sel;
    field<std::int32_t>(arena_cell(0x008b212cu)) = sel;
    bestlaps_refresh_00459e00(self);
  }
}

// NR2003.exe 0045A4A0: btnClearRecord handler (clears selected track/session record).
void __fastcall bestlaps_btn_clear_record_0045a4a0(void *self, void *) {
  if (!self)
    return;
  auto *const bank =
      reinterpret_cast<TrackTargetBank *>(field<void *>(self, 0x74));
  if (!bank)
    return;
  if (menus::show_yes_cancel_dialog_00604010(
          reinterpret_cast<const std::uint8_t *>(
              "Clear the selected best lap record?")) != 0xabeu)
    return;
  const std::int32_t row = field<std::int32_t>(self, 0x7a);
  const std::int32_t col = field<std::int32_t>(self, 0x7e);
  const std::int32_t track_idx = (row >= 0) ? (row / 2) : 0;
  const std::int32_t session_idx = (col > 0 && col <= 3) ? (col - 1) : 0;
  const std::int32_t sim_mode = static_cast<std::int32_t>(bestlaps_state.sim_mode);
  const std::int32_t car_class = bestlaps_state.car_class;
  bestlaps_set_record_time_004592c0(bank, -1.0, sim_mode, car_class,
                                    session_idx, track_idx);
  bestlaps_set_record_flags_00459320(bank, 0u, sim_mode, car_class,
                                     session_idx, track_idx);
  bestlaps_refresh_00459e00(self);
}

// NR2003.exe 0045A520: btnClearAllRecords handler (clears all records for current sim_mode/car_class).
void __fastcall bestlaps_btn_clear_all_0045a520(void *self, void *) {
  if (!self)
    return;
  auto *const bank =
      reinterpret_cast<TrackTargetBank *>(field<void *>(self, 0x74));
  if (!bank)
    return;
  if (menus::show_yes_cancel_dialog_00604010(
          reinterpret_cast<const std::uint8_t *>(
              "Clear all best lap records for this mode and vehicle type?")) !=
      0xabeu)
    return;
  const std::int32_t track_count = bank->count_00459060();
  const std::int32_t class_count =
      player_target_class_count_00459600(
          reinterpret_cast<std::uint8_t *>(bank));
  const std::int32_t sim_mode = static_cast<std::int32_t>(bestlaps_state.sim_mode);
  const std::int32_t cur_class = bestlaps_state.car_class;
  for (std::int32_t t = 0; t < track_count; ++t) {
    for (std::int32_t c = 0; c < class_count; ++c) {
      if (c != cur_class && c != 5)
        continue;
      for (std::int32_t s = 0; s < 3; ++s) {
        bestlaps_set_record_time_004592c0(bank, -1.0, sim_mode, c, s, t);
        bestlaps_set_record_flags_00459320(bank, 0u, sim_mode, c, s, t);
      }
    }
  }
  bestlaps_refresh_00459e00(self);
}

} // close anonymous namespace briefly for forward declaration
bool file_dialog_prompt_export_html(char *, std::size_t, const char *);
namespace {

// NR2003.exe 0045A600 / 0045A659: btnExport handler (prompts wufile.win Save
// dialog in <home>\exports_imports\*.html and writes best lap records).
void __fastcall bestlaps_btn_export_0045a600(void *self, void *) {
  if (!self)
    return;
  auto *const bank =
      reinterpret_cast<TrackTargetBank *>(field<void *>(self, 0x74));
  if (!bank)
    return;
  char file_path[MAX_PATH] = {};
  if (!nr2003::core::file_dialog_prompt_export_html(
          file_path, sizeof(file_path), "bestlaps"))
    return;
  std::FILE *fp = std::fopen(file_path, "wb");
  if (!fp) {
    menus::show_error_dialog_00603f70(
        reinterpret_cast<const std::uint8_t *>(
            "Invalid file name.  Export not saved!"));
    return;
  }
  std::fprintf(fp, "<html><head><title>Best Laps</title></head><body>\n"
                   "<table border=\"1\"><tr><th>Track</th><th>Practice</th>"
                   "<th>Qualify</th><th>Race</th></tr>\n");
  const std::int32_t track_count = bank->count_00459060();
  const std::int32_t sim_mode = static_cast<std::int32_t>(bestlaps_state.sim_mode);
  const std::int32_t car_class = bestlaps_state.car_class;
  for (std::int32_t t = 0; t < track_count; ++t) {
    const char *track_name =
        reinterpret_cast<const char *>(configuration_track_name_00595520(t));
    std::fprintf(fp, "<tr><td>%s</td>", track_name ? track_name : "");
    for (std::int32_t s = 0; s < 3; ++s) {
      const auto *const slot =
          bestlaps_record_slot_004592c0(bank, sim_mode, car_class, s, t);
      const double lap_sec =
          slot ? field<double>(const_cast<std::uint8_t *>(slot), 0) : -1.0;
      if (lap_sec > 0.0)
        std::fprintf(fp, "<td>%.3f</td>", lap_sec);
      else
        std::fprintf(fp, "<td>---</td>");
    }
    std::fprintf(fp, "</tr>\n");
  }
  std::fprintf(fp, "</table></body></html>\n");
  std::fclose(fp);
}

// ============================================================================
// Champ, Credits, Winning, Lapchart, and Flipside Screens
// ============================================================================

// champ.win (008B5770, stock vtable 006EFFB8)
Word __fastcall champ_on_open_004634c0(void *self, void *) {
  return ui_screen_on_open_004c1290(self, nullptr);
}
void __fastcall champ_on_event_00463500(void *self, void *, const Word *event) {
  if (event && event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu) {
    ui_back_button_004c1ab0(self, nullptr);
    return;
  }
  ui_screen_on_event_004c1960(self, nullptr, event);
}

// credits.win (008B5A80, stock vtable 006F00C8)
Word __fastcall credits_on_open_00465f80(void *self, void *) {
  return ui_screen_on_open_004c1290(self, nullptr);
}
Word __fastcall credits_on_close_00466070(void *self, void *) {
  if (self)
    release_voice_holder(static_cast<std::uint8_t *>(self) + 0x54);
  return 1u;
}
void __fastcall credits_on_event_00466310(void *self, void *,
                                          const Word *event) {
  if (event && (event[0] == 0x0b0bu ||
                (event[0] == 0x0b0cu && (event[4] & 0x14u) != 0u))) {
    ui_back_button_004c1ab0(self, nullptr);
    return;
  }
  ui_screen_on_event_004c1960(self, nullptr, event);
}

// winning.win (008B5B38, stock vtable 006F0248)
Word __fastcall winning_on_open_00466880(void *self, void *) {
  return ui_screen_on_open_004c1290(self, nullptr);
}
Word __fastcall winning_on_close_00466ad0(void *self, void *) {
  if (self)
    release_voice_holder(static_cast<std::uint8_t *>(self) + 0x25c6);
  return 1u;
}
void __fastcall winning_on_event_00469360(void *self, void *,
                                          const Word *event) {
  if (event && (event[0] == 0x0b0bu ||
                (event[0] == 0x0b0cu && (event[4] & 0x14u) != 0u))) {
    ui_back_button_004c1ab0(self, nullptr);
    return;
  }
  ui_screen_on_event_004c1960(self, nullptr, event);
}

// lapchart.win (008C4D08, stock vtable 006F0B78)
Word __fastcall lapchart_on_open_00486e90(void *self, void *) {
  return ui_screen_on_open_004c1290(self, nullptr);
}
Word __fastcall lapchart_on_close_00486ec0(void *self, void *) {
  if (self)
    field<Word>(self, 0x28) = 0u;
  return 1u;
}
void __fastcall lapchart_on_event_00486ee0(void *self, void *,
                                           const Word *event) {
  if (event && event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu) {
    ui_back_button_004c1ab0(self, nullptr);
    return;
  }
  ui_screen_on_event_004c1960(self, nullptr, event);
}

// flipside.win (008B85D8, stock vtable 006F03A0, controls 00735CA8)
// Real stock profile records (shared with multi.win):
//   0x008b57d8 -> 0x008b5904 ([MISC] log_chat_to_file)
//   0x008cc610 -> 0x008cc69e ([SERVER] latency_limit_enabled)
//   0x008cdbdc -> 0x008cd6ac ([SERVER] max_latency, [25..1000] step 25ms)
struct FlipsideState {
  std::int32_t mode_idx;
  std::int32_t min_rating[4];
  std::int32_t max_rating[4];
  std::int32_t min_lpi;
};
FlipsideState flipside_state = {0, {0, 0, 0, 0}, {100, 100, 100, 100}, 0};

std::int32_t mp_clamp_max_latency_004952c0(std::int32_t v) {
  if (v < 25)
    return 25;
  if (v > 1000)
    return 1000;
  return ((v + 24) / 25) * 25;
}

std::uint8_t mp_read_log_chat() {
  if (auto *const p = field<std::uint8_t *>(arena_cell(0x008b57d8u), 0x22))
    return *p;
  return field<std::uint8_t>(arena_cell(0x008b5904u), 0);
}
void mp_write_log_chat(std::uint8_t val) {
  if (auto *const p = field<std::uint8_t *>(arena_cell(0x008b57d8u), 0x22))
    *p = val;
  field<std::uint8_t>(arena_cell(0x008b5904u), 0) = val;
}
std::uint8_t mp_read_max_latency_enabled() {
  if (auto *const p = field<std::uint8_t *>(arena_cell(0x008cc610u), 0x22))
    return *p;
  return field<std::uint8_t>(arena_cell(0x008cc69eu), 0);
}
void mp_write_max_latency_enabled(std::uint8_t val) {
  if (auto *const p = field<std::uint8_t *>(arena_cell(0x008cc610u), 0x22))
    *p = val;
  field<std::uint8_t>(arena_cell(0x008cc69eu), 0) = val;
}
std::int32_t mp_read_max_latency_ms() {
  std::int32_t v = 300;
  if (auto *const p = field<std::int32_t *>(arena_cell(0x008cdbdcu), 0x22))
    v = *p;
  else
    v = field<std::int32_t>(arena_cell(0x008cd6acu), 0);
  return mp_clamp_max_latency_004952c0(v);
}
void mp_write_max_latency_ms(std::int32_t val) {
  val = mp_clamp_max_latency_004952c0(val);
  if (auto *const p = field<std::int32_t *>(arena_cell(0x008cdbdcu), 0x22))
    *p = val;
  field<std::int32_t>(arena_cell(0x008cd6acu), 0) = val;
}

void flipside_update_latency_label(void *self) {
  if (!self)
    return;
  if (void *const resource = field<void *>(self, 0x20)) {
    void *lbl = nullptr;
    if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl,
                                          "txtMaxLatency") &&
        lbl) {
      char buf[32] = {};
      format_006c4f81(buf, "%d", mp_read_max_latency_ms());
      label_set_text(lbl, buf);
    }
  }
}

Word __fastcall flipside_on_open_0046ba00(void *self, void *) {
  if (self) {
    if (void *const resource = field<void *>(self, 0x20)) {
      checkbox_set_checked(resource, "chkLogChat", mp_read_log_chat());
      checkbox_set_checked(resource, "chkMaxLatency",
                           mp_read_max_latency_enabled());
      flipside_update_latency_label(self);
    }
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}
Word __fastcall flipside_on_close_0046bda0(void *, void *) {
  if (file_change_directory_005cfd14(file_home_directory_005cfd1a()))
    save_profile_005cfd44(10, "app.ini");
  return 1u;
}
void __fastcall flipside_chk_log_chat_0046b900(void *, void *, Word checked) {
  mp_write_log_chat(checked ? 1u : 0u);
}
void __fastcall flipside_chk_max_latency_0046eb40(void *, void *,
                                                  Word checked) {
  mp_write_max_latency_enabled(checked ? 1u : 0u);
}
void __fastcall flipside_btn_dn_latency_0046ebe0(void *self, void *) {
  mp_write_max_latency_ms(mp_read_max_latency_ms() - 25);
  flipside_update_latency_label(self);
}
void __fastcall flipside_btn_up_latency_0046ec00(void *self, void *) {
  mp_write_max_latency_ms(mp_read_max_latency_ms() + 25);
  flipside_update_latency_label(self);
}
void __fastcall flipside_btn_mode_0046eda0(void *, void *, std::int32_t dir) {
  flipside_state.mode_idx = (flipside_state.mode_idx + dir + 4) % 4;
}
// Stock NR2003.exe 004706C0..00470760: host rating filter flags (0x008B884C[0..3], 0x008B8858).
void __fastcall flipside_chk_host_track_004706c0(void *, void *,
                                                 std::int32_t idx) {
  if (idx >= 0 && idx < 4) {
    const std::uint8_t cur = field<std::uint8_t>(
        arena_cell(0x008b884cu + static_cast<Word>(idx)), 0);
    field<std::uint8_t>(arena_cell(0x008b884cu + static_cast<Word>(idx)), 0) =
        cur ? 0u : 1u;
  }
}
void __fastcall flipside_chk_host_lpi_004706e0(void *, void *) {
  const std::uint8_t cur = field<std::uint8_t>(arena_cell(0x008b8858u), 0);
  field<std::uint8_t>(arena_cell(0x008b8858u), 0) = cur ? 0u : 1u;
}
void __fastcall flipside_btn_ping_00470790(void *, void *) {
  // Discontinued Sierra online lobby ping (clean no-op).
}
void __fastcall flipside_btn_details_00470830(void *, void *) {
  // Discontinued Sierra online lobby server details query (clean no-op).
}
void __fastcall flipside_btn_host_race_004708d0(void *, void *) {
  // Hosting an online race from Flipside pushes the multiplayer host setup flow.
  push_screen_view_005fb3b0(arena_cell(0x008cd6c0u));
}

// multi.win extra controls (00491DA0, 00495190..00495250) backed by real stock profile globals.
void multi_update_latency_label(void *self) {
  if (!self)
    return;
  if (void *const resource = field<void *>(self, 0x20)) {
    void *lbl = nullptr;
    if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl,
                                          "txtMaxLatency") &&
        lbl) {
      char buf[32] = {};
      format_006c4f81(buf, "%d", mp_read_max_latency_ms());
      label_set_text(lbl, buf);
    }
  }
}
void __fastcall multi_chk_log_chat_00491da0(void *, void *, Word checked) {
  mp_write_log_chat(checked ? 1u : 0u);
}
void __fastcall multi_chk_max_latency_00495190(void *, void *, Word checked) {
  mp_write_max_latency_enabled(checked ? 1u : 0u);
}
void __fastcall multi_btn_dn_latency_00495210(void *self, void *) {
  mp_write_max_latency_ms(mp_read_max_latency_ms() - 25);
  multi_update_latency_label(self);
}
void __fastcall multi_btn_up_latency_00495230(void *self, void *) {
  mp_write_max_latency_ms(mp_read_max_latency_ms() + 25);
  multi_update_latency_label(self);
}
void __fastcall multi_btn_config_00495250(void *, void *) {
  // NR2003.exe 00495250 opens mltcfg.win modal (0043BF60); fallback to options.win.
  push_screen_view_005fb3b0(arena_cell(0x008ceb58u));
}

void com_add_ref(void *obj) {
  if (!obj)
    return;
  auto *const vtbl = field<void *const *>(obj, 0);
  if (vtbl && vtbl[0])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0])(obj, nullptr);
}

void com_release(void *obj) {
  if (!obj)
    return;
  auto *const vtbl = field<void *const *>(obj, 0);
  if (vtbl && vtbl[1])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[1])(obj, nullptr);
}

void copy_cstr(char *dst, std::size_t dst_size, const char *src) {
  if (!dst || dst_size == 0)
    return;
  if (!src) {
    dst[0] = '\0';
    return;
  }
  std::size_t i = 0;
  for (; src[i] != '\0' && i + 1 < dst_size; ++i)
    dst[i] = src[i];
  dst[i] = '\0';
}

// ============================================================================
// Options Screen (options.win, 008CEB58, stock vtable 006F1438)
// ============================================================================

std::int32_t options_active_tab_0073e358 = 2; // 0=graphics, 1=sound, 2=controls, 3=other

// NR2003.exe 004A23B0: switch active Options tab container (hide old, show new).
void __fastcall options_switch_tab_004a23b0(void *self, void *,
                                            std::int32_t new_tab) {
  if (!self || new_tab < 0 || new_tab >= 4)
    return;
  const std::int32_t old_tab = options_active_tab_0073e358;
  if (new_tab == old_tab)
    return;
  if (old_tab >= 0 && old_tab < 4)
    widget_hide(field<void *>(self, 0x44 + static_cast<std::size_t>(old_tab) * 4u));
  widget_show(field<void *>(self, 0x44 + static_cast<std::size_t>(new_tab) * 4u));
  options_active_tab_0073e358 = new_tab;
}

// NR2003.exe 004A23F0: tabOptionsMode selection callback.
void __fastcall options_tab_mode_004a23f0(void *self, void *,
                                          std::int32_t new_tab) {
  options_switch_tab_004a23b0(self, nullptr, new_tab);
}

// NR2003.exe 0060BFC0: set ASCII text on a dialog button via its child text sprite
// (+0x1FA, vtable +0x6C = set_ascii_text; note +0x70 is UTF-16/StringId!).
void button_set_text_0060bfc0(void *btn, const char *text) {
  if (!btn || !text)
    return;
  void *const text_sprite = field<void *>(btn, 0x1fa);
  if (!text_sprite)
    return;
  auto *const vtbl = field<void *const *>(text_sprite, 0);
  if (vtbl && vtbl[0x6c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
        vtbl[0x6c / 4])(text_sprite, nullptr, text);
}

enum ControlBindKind : std::uint8_t {
  kBindNone = 0,
  kBindKey = 1,
  kBindJoyAxis = 2,
  kBindJoyButton = 3,
};

struct ControlBinding {
  ControlBindKind kind;
  Word code;
};

template <class T> T *options_profile_ptr(Word record_va) {
  return field<T *>(arena_cell(record_va), 0x22);
}
template <class T> T options_profile_read(Word record_va, T fallback) {
  if (T *const p = options_profile_ptr<T>(record_va))
    return *p;
  return fallback;
}
template <class T> void options_profile_write(Word record_va, T value) {
  if (T *const p = options_profile_ptr<T>(record_va))
    *p = value;
}

void options_lookup_string(Word str_id, char *out, std::size_t out_cap,
                           const char *fallback) {
  if (!out || out_cap == 0u)
    return;
  std::uint16_t wide[128] = {};
  if (menus::translate_layout_text_005f9730(menus::layout_text_catalog_00f72794,
                                            nullptr, str_id, wide, 127u) == 1u &&
      wide[0] != 0u) {
    std::size_t i = 0;
    for (; i + 1u < out_cap && wide[i] != 0u; ++i)
      out[i] = static_cast<char>(wide[i] & 0xffu);
    out[i] = '\0';
    return;
  }
  copy_cstr(out, out_cap, fallback ? fallback : "");
}

bool options_resolve_player_dir(char *out, std::size_t out_cap) {
  if (!out || out_cap < 40u)
    return false;
  out[0] = '\0';
  if (player_first_name_00897f3c[0] != '\0' ||
      player_last_name_00897f4c[0] != '\0') {
    char dir[0x405] = {};
    build_player_directory_00445080(dir, sizeof(dir));
    if (dir[0] != '\0') {
      copy_cstr(out, out_cap, dir);
      return true;
    }
  }
  if (selected_player_profile_0073b6b0[0] != '\0') {
    copy_cstr(out, out_cap, selected_player_profile_0073b6b0);
    return true;
  }
  char app_ini[512] = {};
  const char *const home = file_home_directory_005cfd1a();
  if (home && home[0] != '\0')
    format_006c4f81(app_ini, "%s\\app.ini", home);
  else
    copy_cstr(app_ini, sizeof(app_ini), ".\\app.ini");
  char last_player[128] = {};
  ::GetPrivateProfileStringA("Player", "lastPlayer", "", last_player,
                             sizeof(last_player), app_ini);
  if (last_player[0] != '\0') {
    copy_cstr(out, out_cap, last_player);
    return true;
  }
  return false;
}

bool options_enter_player_dir() {
  char dir[0x405] = {};
  if (!options_resolve_player_dir(dir, sizeof(dir)))
    return false;
  const char *const home = file_home_directory_005cfd1a();
  return home && home[0] != '\0' && file_change_directory_005cfd14(home) &&
         file_change_directory_005cfd14("players") &&
         file_change_directory_005cfd14(dir);
}

struct OptionsState {
  std::int32_t capture_ctrl_id;
  std::uint8_t bindings_initialized;
  ControlBinding bindings[18];
  void *def_buttons[18];
  std::uint32_t baseline_axes[16];
  std::uint32_t baseline_buttons;
  std::int32_t gearbox_mode;
  std::int32_t joystick_driver;
  std::uint8_t force_feedback;
  std::uint8_t auto_clutch;
  std::int32_t ff_strength;
  std::int32_t ff_damping;
  std::int32_t ff_latency;
  std::int32_t sound_last_device;
  std::int32_t open_audio_device;
  std::int32_t open_audio_mode;
  std::int32_t open_audio_voices;
  // Dropdown list widgets for all 10 options.win dropdowns
  void *lst_car_detail;
  void *lst_opp_pitcrews;
  void *lst_tex_filter;
  void *lst_mirror_detail;
  void *lst_trackside_objs;
  void *lst_world_detail;
  void *lst_dyn_light_dist;
  void *lst_dyn_light_qual;
  void *lst_output_type;
  void *lst_spotter_support;
  // Autochat edit boxes (ChatMessage01..ChatMessage10)
  void *chat_inputs[10];
  char autochat[10][84];
  std::uint8_t autochat_loaded;
};

OptionsState options_state = {
    -1, 0u, {}, {}, {}, 0u, 0, 1, 0u, 1u, 50, 50, 50, 3, 3, 1, 8,
    nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr, nullptr,
    {}, {}, 0u,
};

void launch_config_exe_0048930e();

// NR2003.exe 0072C5A0 (0043EED0): map Options def* slot (0..17) to input control ID.
constexpr std::int32_t kOptionsControlMap0072C5A0[18] = {
    7, 8, 5, 6, 4, 13, 12, 84, 85, 25, 14, 15, 16, 17, 18, 19, 20, 21,
};

void options_init_default_bindings() {
  if (options_state.bindings_initialized)
    return;
  options_state.bindings_initialized = 1u;
  // NR2003 0x0B0B key encoding: printable ASCII in low byte, extended VK in high byte (vk << 8).
  static const ControlBinding kDefaults[18] = {
      {kBindKey, 0x2500u}, // 0: Steer Left (VK_LEFT << 8)
      {kBindKey, 0x2700u}, // 1: Steer Right (VK_RIGHT << 8)
      {kBindKey, 0x2600u}, // 2: Throttle (VK_UP << 8)
      {kBindKey, 0x2800u}, // 3: Brake (VK_DOWN << 8)
      {kBindKey, 0x0020u}, // 4: Clutch (Space)
      {kBindKey, 'A'},     // 5: Shift Up
      {kBindKey, 'Z'},     // 6: Shift Down
      {kBindKey, 0x2100u}, // 7: Look Left (VK_PRIOR << 8)
      {kBindKey, 0x2200u}, // 8: Look Right (VK_NEXT << 8)
      {kBindKey, 'H'},     // 9: Raise Arm
      {kBindKey, 'R'},     // 10: Reverse
      {kBindKey, 'N'},     // 11: Neutral
      {kBindKey, '1'},     // 12: 1st Gear
      {kBindKey, '2'},     // 13: 2nd Gear
      {kBindKey, '3'},     // 14: 3rd Gear
      {kBindKey, '4'},     // 15: 4th Gear
      {kBindKey, '5'},     // 16: 5th Gear
      {kBindKey, '6'},     // 17: 6th Gear
  };
  for (int i = 0; i < 18; ++i)
    options_state.bindings[i] = kDefaults[i];
}

void options_format_binding(const ControlBinding &b, char *out,
                            std::size_t out_size) {
  if (b.kind == kBindJoyAxis) {
    format_006c4f81(out, "Joy Axis %u", static_cast<unsigned>(b.code + 1u));
    return;
  }
  if (b.kind == kBindJoyButton) {
    format_006c4f81(out, "Joy Btn %u", static_cast<unsigned>(b.code + 1u));
    return;
  }
  if (b.kind == kBindKey) {
    const Word lo = b.code & 0xffu;
    const Word hi = (b.code >> 8) & 0xffu;
    if (lo != 0u) {
      if (lo >= 'a' && lo <= 'z') {
        format_006c4f81(out, "%c", static_cast<char>(lo - 'a' + 'A'));
        return;
      }
      if (lo >= 0x21u && lo <= 0x7eu) {
        format_006c4f81(out, "%c", static_cast<char>(lo));
        return;
      }
      switch (lo) {
      case 0x20u: copy_cstr(out, out_size, "Space"); return;
      case 0x0du: copy_cstr(out, out_size, "Enter"); return;
      case 0x09u: copy_cstr(out, out_size, "Tab"); return;
      case 0x08u: copy_cstr(out, out_size, "Backspace"); return;
      default:
        format_006c4f81(out, "Key 0x%02X", static_cast<unsigned>(lo));
        return;
      }
    }
    if (hi != 0u) {
      if (hi >= 0x70u && hi <= 0x7bu) {
        format_006c4f81(out, "F%u", static_cast<unsigned>(hi - 0x6fu));
        return;
      }
      if (hi >= 0x60u && hi <= 0x69u) {
        format_006c4f81(out, "Num %u", static_cast<unsigned>(hi - 0x60u));
        return;
      }
      switch (hi) {
      case 0x10u: copy_cstr(out, out_size, "Shift"); return;
      case 0x11u: copy_cstr(out, out_size, "Ctrl"); return;
      case 0x12u: copy_cstr(out, out_size, "Alt"); return;
      case 0x13u: copy_cstr(out, out_size, "Pause"); return;
      case 0x21u: copy_cstr(out, out_size, "Page Up"); return;
      case 0x22u: copy_cstr(out, out_size, "Page Down"); return;
      case 0x23u: copy_cstr(out, out_size, "End"); return;
      case 0x24u: copy_cstr(out, out_size, "Home"); return;
      case 0x25u: copy_cstr(out, out_size, "Left"); return;
      case 0x26u: copy_cstr(out, out_size, "Up"); return;
      case 0x27u: copy_cstr(out, out_size, "Right"); return;
      case 0x28u: copy_cstr(out, out_size, "Down"); return;
      case 0x2du: copy_cstr(out, out_size, "Insert"); return;
      case 0x2eu: copy_cstr(out, out_size, "Delete"); return;
      default:
        format_006c4f81(out, "VK 0x%02X", static_cast<unsigned>(hi));
        return;
      }
    }
    format_006c4f81(out, "Key 0x%04X", static_cast<unsigned>(b.code & 0xffffu));
    return;
  }
  copy_cstr(out, out_size, "Unassigned");
}

// Live stock InputProfile[215] at 0x00D37CB8 (stride 0x1D) and BindingCapture at 0x00D37C18.
void options_format_live_key(std::uint32_t code, char *out,
                             std::size_t out_size) {
  if (code >= 'a' && code <= 'z') {
    format_006c4f81(out, "%c", static_cast<char>(code - 'a' + 'A'));
    return;
  }
  if (code >= 0x21u && code <= 0x7eu) {
    format_006c4f81(out, "%c", static_cast<char>(code));
    return;
  }
  switch (code) {
  case 0x20u: copy_cstr(out, out_size, "Space"); return;
  case 0x0du: copy_cstr(out, out_size, "Enter"); return;
  case 0x09u: copy_cstr(out, out_size, "Tab"); return;
  case 0x08u: copy_cstr(out, out_size, "Backspace"); return;
  case 0xb4u: copy_cstr(out, out_size, "Left"); return;
  case 0xb5u: copy_cstr(out, out_size, "Up"); return;
  case 0xb6u: copy_cstr(out, out_size, "Right"); return;
  case 0xb7u: copy_cstr(out, out_size, "Down"); return;
  case 0xb9u: copy_cstr(out, out_size, "Space"); return;
  case 0xbcu: copy_cstr(out, out_size, "Comma"); return;
  case 0xbdu: copy_cstr(out, out_size, "Period"); return;
  default:
    format_006c4f81(out, "Key 0x%02X", static_cast<unsigned>(code & 0xffu));
    return;
  }
}

// Stock NR2003.exe 00435950 / 00435BB0: format localized string ID (0x292D axis,
// 0x292E button) with a stock token like "0<", "0>", "0<>", "0><", or "0,1".
void options_format_localized_token(std::uint32_t str_id, const char *token,
                                    const char *fallback_fmt, char *out,
                                    std::size_t out_size) {
  if (!out || out_size == 0u)
    return;
  std::uint16_t wide[64] = {};
  if (menus::format_lap_localized_005f9900(menus::layout_text_catalog_00f72794,
                                           str_id, wide, 64u, token) != 0u &&
      wide[0] != 0u) {
    std::size_t n = 0u;
    while (n + 1u < out_size && n < 63u && wide[n] != 0u) {
      const std::uint16_t ch = wide[n];
      out[n] = (ch >= 0x20u && ch <= 0x7eu) ? static_cast<char>(ch) : '?';
      ++n;
    }
    out[n] = '\0';
    return;
  }
  format_006c4f81(out, fallback_fmt, token);
}

void options_format_live_profile(std::int32_t profile_index, char *out,
                                 std::size_t out_size) {
  if (profile_index < 0 || profile_index >= 215) {
    copy_cstr(out, out_size, "Unassigned");
    return;
  }
  const auto base = 0x00d37cb8u + static_cast<Word>(profile_index) * 0x1du;
  const std::int32_t type = field<std::int32_t>(arena_cell(base), 0x10);
  const std::uint32_t code = field<std::uint32_t>(arena_cell(base), 0x14);
  if (type == 1) {
    // Stock NR2003.exe 0057AFF0 + 00435950: axis_names[2*axis + (positive_axis!=0)]
    // formats "<axis><" (negative half) or "<axis>>" (positive half) via 0x292D.
    const std::uint8_t pos = field<std::uint8_t>(arena_cell(base), 0x1c);
    char token[16] = {};
    format_006c4f81(token, "%u%c", static_cast<unsigned>(code & 0x7fffffffu),
                    pos != 0u ? '>' : '<');
    options_format_localized_token(0x292du, token, "Axis %s", out, out_size);
    return;
  }
  if (type == 2) {
    // Stock NR2003.exe 0057AFF0 + 00435950: comma-separated button bit indices via 0x292E.
    char token[48] = {};
    std::size_t pos = 0u;
    for (unsigned b = 0u; b < 32u; ++b) {
      if ((code & (1u << b)) == 0u)
        continue;
      if (pos != 0u && pos + 1u < sizeof(token))
        token[pos++] = ',';
      if (b >= 10u && pos + 1u < sizeof(token))
        token[pos++] = static_cast<char>('0' + (b / 10u));
      if (pos + 1u < sizeof(token))
        token[pos++] = static_cast<char>('0' + (b % 10u));
    }
    token[pos] = '\0';
    if (pos != 0u) {
      options_format_localized_token(0x292eu, token, "Button %s", out, out_size);
      return;
    }
    copy_cstr(out, out_size, "Button");
    return;
  }
  if (type == 4) {
    options_format_live_key(code, out, out_size);
    return;
  }
  copy_cstr(out, out_size, "Unassigned");
}

void options_cancel_binding_capture() {
  void *const cap = arena_cell(0x00d37c18u);
  if (field<std::uint8_t>(cap, 0x8e) != 0u) {
    const std::int32_t idx = field<std::int32_t>(cap, 0x40);
    if (idx >= 0 && idx < 215) {
      std::memcpy(arena_cell(0x00d37cb8u + static_cast<Word>(idx) * 0x1du),
                  static_cast<std::uint8_t *>(cap) + 0x48, 0x1du);
    }
    field<std::uint8_t>(cap, 0x8e) = 0u;
    field<std::uint32_t>(cap, 0x82) = 0u;
    field<std::uint32_t>(cap, 0x8a) = 0u;
  }
  options_state.capture_ctrl_id = -1;
}

void options_refresh_def_button(std::int32_t ctrl_id) {
  if (ctrl_id < 0 || ctrl_id >= 18)
    return;
  void *const btn = options_state.def_buttons[ctrl_id];
  if (!btn)
    return;
  const std::int32_t mapped = kOptionsControlMap0072C5A0[ctrl_id];
  void *const cap = arena_cell(0x00d37c18u);
  const std::uint8_t cap_active = field<std::uint8_t>(cap, 0x8e);
  const std::int32_t cap_idx = field<std::int32_t>(cap, 0x40);
  if (cap_active != 0u) {
    if (ctrl_id == 0 && (cap_idx == 7 || cap_idx == 8)) {
      button_set_text_0060bfc0(btn, cap_idx == 7 ? "Steer Left..."
                                                 : "Steer Right...");
      return;
    }
    if (ctrl_id == 7 && (cap_idx == 84 || cap_idx == 85)) {
      button_set_text_0060bfc0(btn, cap_idx == 84 ? "Look Left..."
                                                  : "Look Right...");
      return;
    }
    if (cap_idx == mapped) {
      button_set_text_0060bfc0(btn, "Assign...");
      return;
    }
  } else if (options_state.capture_ctrl_id == ctrl_id) {
    button_set_text_0060bfc0(btn, "Assign...");
    return;
  }
  char label[64] = {};
  if (ctrl_id == 0 || ctrl_id == 7) {
    const std::int32_t first = (ctrl_id == 0) ? 7 : 84;
    const std::int32_t second = first + 1;
    const auto b1 = 0x00d37cb8u + static_cast<Word>(first) * 0x1du;
    const auto b2 = 0x00d37cb8u + static_cast<Word>(second) * 0x1du;
    const std::int32_t t1 = field<std::int32_t>(arena_cell(b1), 0x10);
    const std::int32_t t2 = field<std::int32_t>(arena_cell(b2), 0x10);
    const std::uint32_t c1 = field<std::uint32_t>(arena_cell(b1), 0x14);
    const std::uint32_t c2 = field<std::uint32_t>(arena_cell(b2), 0x14);
    if (t1 == 1 && t2 == 1 && c1 == c2) {
      // Stock NR2003.exe 00435BB0: combine paired same-axis directions into "<axis><>" or "<axis>><".
      const char d1 = field<std::uint8_t>(arena_cell(b1), 0x1c) != 0u ? '>' : '<';
      const char d2 = field<std::uint8_t>(arena_cell(b2), 0x1c) != 0u ? '>' : '<';
      char token[16] = {};
      format_006c4f81(token, "%u%c%c", static_cast<unsigned>(c1 & 0x7fffffffu), d1, d2);
      options_format_localized_token(0x292du, token, "Axis %s", label, sizeof(label));
    } else if (t1 != 0 || t2 != 0) {
      char l1[32] = {}, l2[32] = {};
      options_format_live_profile(first, l1, sizeof(l1));
      options_format_live_profile(second, l2, sizeof(l2));
      format_006c4f81(label, "%s / %s", l1, l2);
    } else {
      copy_cstr(label, sizeof(label), "Unassigned");
    }
  } else {
    options_format_live_profile(mapped, label, sizeof(label));
  }
  button_set_text_0060bfc0(btn, label);
}

void options_refresh_all_def_buttons() {
  for (std::int32_t i = 0; i < 18; ++i) {
    if (i != 1 && i != 8)
      options_refresh_def_button(i);
  }
}

// ============================================================================
// Joystick Calibration Overlay Dialog (joystick.win, stock 007261F0 / 00437260)
// Opened as a child dialog overlay on top of options.win (004B0BB0) so options.win
// keeps painting the background underneath with zero flicker.
// ============================================================================

// Safe vtable for JoystickCalibState when attached at session+0x3D (004B0C07).
// profile_session_tooltip / dispatch invoke handler->vtable[+0x04/+0x08/+0x40].
void __fastcall joystick_btn_done_00438120(void *, void *);

std::uint8_t __fastcall joystick_on_event_00438190(void *, void *,
                                                   const Word *event) {
  if (!event)
    return 0u;
  if ((event[0] == 0x0b0du && event[1] == 0x6cu) ||
      (event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu)) {
    joystick_btn_done_00438120(nullptr, nullptr);
    return 1u;
  }
  return 0u;
}

const void *const joystick_dialog_vtable[42] = {
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret16_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&joystick_on_event_00438190),
    reinterpret_cast<const void *>(&slot_ret4_zero),
    reinterpret_cast<const void *>(&slot_ret0_one),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&joystick_on_event_00438190),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret20_dims),
    reinterpret_cast<const void *>(&slot_ret0_null),
    reinterpret_cast<const void *>(&slot_ret0_null),
    reinterpret_cast<const void *>(&slot_ret0_one),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
};

struct JoystickCalibState {
  const void *const *vtable; // +0x00 (required by session+0x3D tooltip/event dispatch!)
  void *session;
  void *parent_session; // options.win resource to restore focus on close
  void *grp_axis[4];
  void *lbl_axis[4];
  void *shd_axis[4];
  void *assign1_axis[4];
  void *assign2_axis[4];
  void *min_axis[4];
  void *max_axis[4];
  void *val_calib[4];
  void *val_raw[4];
  void *sli_axis[4];
  void *btn_left;
  void *btn_right;
  std::int32_t page_offset;
  std::uint8_t cache_loaded;
  std::uint8_t is_modal_open;
};

JoystickCalibState joystick_calib_state = {joystick_dialog_vtable};

void joystick_refresh_axis_ui_004375a0() {
  if (!joystick_calib_state.session)
    return;
  const std::int32_t total = static_cast<std::int32_t>(input_count_00f5d208);
  if (joystick_calib_state.page_offset < 0)
    joystick_calib_state.page_offset = 0;
  if (total > 0 && joystick_calib_state.page_offset >= total)
    joystick_calib_state.page_offset = (total > 4) ? (total - 4) : 0;

  // NR2003.exe 0043754A..00437555: show paging arrows only when > 4 axes exist.
  if (joystick_calib_state.btn_left) {
    if (joystick_calib_state.page_offset > 0)
      widget_show(joystick_calib_state.btn_left);
    else
      widget_hide(joystick_calib_state.btn_left);
  }
  if (joystick_calib_state.btn_right) {
    if (joystick_calib_state.page_offset + 4 < total)
      widget_show(joystick_calib_state.btn_right);
    else
      widget_hide(joystick_calib_state.btn_right);
  }

  for (int i = 0; i < 4; ++i) {
    const std::int32_t axis = joystick_calib_state.page_offset + i;
    if (axis < total && axis < 16) {
      widget_show(joystick_calib_state.grp_axis[i]);
      char title[32] = {};
      format_006c4f81(title, "Axis %d", axis + 1);
      label_set_text(joystick_calib_state.lbl_axis[i], title);
      label_set_text(joystick_calib_state.shd_axis[i], title);
      label_set_text(joystick_calib_state.assign1_axis[i], "Unassigned");
      label_set_text(joystick_calib_state.assign2_axis[i], "");

      // NR2003.exe 00437ED2..0043806D:
      // - 005D07A0: raw integer sample (00F5D460[00F5D4A8[axis]]) -> valueRaw ("%d")
      // - 005D07C0 / 005D07E0: calibrated min / max (00F5D210 / 00F5D2D0) -> MinAxis / MaxAxis
      // - 005D0750: calibrated normalized float (00F5D418) -> valueCalib ("%-.3f")
      // - 005D0770: unipolar curve bit (00F5D350) -> slider [0..100] via calib*100 vs (calib+1)*50
      const std::int32_t raw = input_axis_raw_005d07a0(axis);
      const std::int32_t mn = input_axis_min_005d07c0(axis);
      const std::int32_t mx = input_axis_max_005d07e0(axis);
      const float calib = input_axis_calibrated_005d0750(axis);
      const bool unipolar = input_axis_is_unipolar_005d0770(axis);
      const std::int32_t slider_raw = static_cast<std::int32_t>(
          unipolar ? (calib * 100.0f) : ((calib + 1.0f) * 50.0f));
      const std::int32_t clamped_pct =
          (slider_raw < 0) ? 0 : ((slider_raw > 100) ? 100 : slider_raw);

      char buf[32] = {};
      format_006c4f81(buf, "%d", mn);
      label_set_text(joystick_calib_state.min_axis[i], buf);
      format_006c4f81(buf, "%d", mx);
      label_set_text(joystick_calib_state.max_axis[i], buf);
      format_006c4f81(buf, "%d", raw);
      label_set_text(joystick_calib_state.val_raw[i], buf);
      format_006c4f81(buf, "%-.3f", static_cast<double>(calib));
      label_set_text(joystick_calib_state.val_calib[i], buf);

      if (void *const sli = joystick_calib_state.sli_axis[i]) {
        auto *const svtbl = field<void *const *>(sli, 0);
        // Stock 00437F5C: kind 0x0e slider uses +0x90 setRange(nullptr, 0, 100) and +0x2C setValue(val).
        if (svtbl && svtbl[0x90 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, void *,
                                              std::int32_t, std::int32_t)>(
              svtbl[0x90 / 4])(sli, nullptr, nullptr, 0, 100);
        if (svtbl && svtbl[0x2c / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t)>(
              svtbl[0x2c / 4])(sli, nullptr, clamped_pct);
      }
    } else if (total <= 0 && i == 0) {
      // No joystick plugged in: show clean status in slot 1, clear all sub-labels.
      widget_show(joystick_calib_state.grp_axis[0]);
      label_set_text(joystick_calib_state.lbl_axis[0], "No Joystick");
      label_set_text(joystick_calib_state.shd_axis[0], "No Joystick");
      label_set_text(joystick_calib_state.assign1_axis[0], "None Detected");
      label_set_text(joystick_calib_state.assign2_axis[0], "");
      label_set_text(joystick_calib_state.min_axis[0], "0");
      label_set_text(joystick_calib_state.max_axis[0], "0");
      label_set_text(joystick_calib_state.val_raw[0], "0");
      label_set_text(joystick_calib_state.val_calib[0], "0.000");
      if (void *const sli = joystick_calib_state.sli_axis[0]) {
        auto *const svtbl = field<void *const *>(sli, 0);
        if (svtbl && svtbl[0x90 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, void *,
                                              std::int32_t, std::int32_t)>(
              svtbl[0x90 / 4])(sli, nullptr, nullptr, 0, 100);
        if (svtbl && svtbl[0x2c / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t)>(
              svtbl[0x2c / 4])(sli, nullptr, 0);
      }
    } else {
      widget_hide(joystick_calib_state.grp_axis[i]);
    }
  }
}

extern ProfileCacheDescriptor joystick_cache;

// Hide joystick.win without destroying its ProfileSession (stock 004B0CED):
// Destroying a ProfileSession while remaining on options.win calls
// deactivate_cached_view_005fba20 -> enter_foreground_view_006199a0, which
// leaves game_foreground_view_00f75168+0x2B=1 (wait cursor / locked clicks).
void joystick_hide_overlay_004b0ced() {
  joystick_calib_state.is_modal_open = 0u;
  if (joystick_calib_state.session)
    menus::attach_dialog_session_0060ea40(joystick_calib_state.session);
  play_focused_input_effects_005d0930();
  if (joystick_calib_state.parent_session)
    menus::select_dialog_session_0060eb60(joystick_calib_state.parent_session);
}

// Destroy joystick.win when options.win itself closes (stock 004B0C40).
void joystick_close_overlay_00437590() {
  joystick_calib_state.is_modal_open = 0u;
  if (joystick_calib_state.session) {
    menus::attach_dialog_session_0060ea40(joystick_calib_state.session);
    menus::release_view_resource_0060eb30(joystick_calib_state.session);
    joystick_calib_state.session = nullptr;
  }
  if (joystick_calib_state.cache_loaded) {
    menus::unload_profile_cache_005fc720(&joystick_cache);
    joystick_calib_state.cache_loaded = 0u;
  }
  for (int i = 0; i < 4; ++i) {
    joystick_calib_state.grp_axis[i] = nullptr;
    joystick_calib_state.lbl_axis[i] = nullptr;
    joystick_calib_state.shd_axis[i] = nullptr;
    joystick_calib_state.assign1_axis[i] = nullptr;
    joystick_calib_state.assign2_axis[i] = nullptr;
    joystick_calib_state.min_axis[i] = nullptr;
    joystick_calib_state.max_axis[i] = nullptr;
    joystick_calib_state.val_calib[i] = nullptr;
    joystick_calib_state.val_raw[i] = nullptr;
    joystick_calib_state.sli_axis[i] = nullptr;
  }
  joystick_calib_state.btn_left = nullptr;
  joystick_calib_state.btn_right = nullptr;
  joystick_calib_state.parent_session = nullptr;
}

// NR2003.exe 00438120: btnCalibrateJoystick(s) inside joystick.win -> finish & exit modal loop.
// Never destroy joystick.win's session synchronously inside its own button click handler;
// request_view_exit_0060e930 unwinds the nested run_view_manager_0060e910 loop cleanly.
void __fastcall joystick_btn_done_00438120(void *, void *) {
  // NR2003.exe 00438120: capture current raw positions as axis centers (005D0D60)
  // BEFORE submitting command 63 (00570D40 -> clear_invalid_input_axis_bindings_0057a740)
  // so 00F5D350 (unipolar/bipolar curve mask) reflects the new center before validation.
  poll_platform_input_005d0440();
  input_capture_centers_005d0d60();
  if (task_update_available_005f8da0(arena_cell(0x00c6916cu)))
    submit_task_update_005f8e20(arena_cell(0x00c6916cu));
  menus::request_view_exit_0060e930();
}

// NR2003.exe 00438140 / 00438160: page left/right across joystick axes.
void __fastcall joystick_btn_left_00438140(void *, void *) {
  if (joystick_calib_state.page_offset > 0)
    --joystick_calib_state.page_offset;
  joystick_refresh_axis_ui_004375a0();
}

void __fastcall joystick_btn_right_00438160(void *, void *) {
  if (joystick_calib_state.page_offset + 4 <
      static_cast<std::int32_t>(input_count_00f5d208))
    ++joystick_calib_state.page_offset;
  joystick_refresh_axis_ui_004375a0();
}

// NR2003.exe 00437E30: joystick.win tick (poll DirectInput axes & update calibration).
void joystick_on_tick_00437e30() {
  if (!joystick_calib_state.session)
    return;
  poll_platform_input_005d0440();
  input_update_calibration_extrema_005d0cd0();
  const std::int32_t count = static_cast<std::int32_t>(input_count_00f5d208);
  for (std::int32_t axis = 0; axis < count && axis < 16; ++axis) {
    input_calibrate_axis_005d0a40(axis);
    input_update_axis_005d04d0(axis);
  }
  joystick_refresh_axis_ui_004375a0();
}

const menus::WindowDialogBinding joystick_controls[4] = {
    {"btnCalibrateJoystick(s)", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&joystick_btn_done_00438120), 0u},
    {"btnLeftArrow", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&joystick_btn_left_00438140), 0u},
    {"btnRightArrow", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&joystick_btn_right_00438160), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

ProfileCacheDescriptor joystick_cache = {
    "joystick.win", nullptr, joystick_controls, "joystick.lyt", nullptr,
    nullptr, nullptr};

// NR2003.exe 004A2400: Controls tab defSteerng..def6thGear click (enter capture mode
// and submit stock command 62 / 00570D00 to begin_input_binding_capture_0057a870).
void __fastcall options_def_control_004a2400(void *self, void *, Word ctrl_id) {
  if (!self || ctrl_id >= 18u)
    return;
  field<std::uint8_t>(self, 0x15c) = 1u;

  // Cancel any in-progress stock BindingCapture (00D37C18) so begin_input_binding_capture_0057a870
  // never silently ignores this click due to capture.active == 1.
  options_cancel_binding_capture();
  options_state.capture_ctrl_id = static_cast<std::int32_t>(ctrl_id);

  // Submit stock command 62 (00570D00 -> 005BAF50 -> begin_input_binding_capture_0057a870).
  const std::int32_t mapped = kOptionsControlMap0072C5A0[ctrl_id];
  const std::int32_t hold_flag =
      (mapped >= 12 && mapped <= 21 && options_state.gearbox_mode != 0) ? 1 : 0;
  if (task_update_available_005f8da0(arena_cell(0x00c692b8u))) {
    field<std::int32_t>(arena_cell(0x00c6b67cu), 0) = mapped;
    field<std::int32_t>(arena_cell(0x00c6b680u), 0) = hold_flag;
    submit_task_update_005f8e20(arena_cell(0x00c692b8u));
  }
  options_refresh_all_def_buttons();
}

// NR2003.exe 004A2610 / 00437260 / 004B0BB0 / 004B0C90: btnCalibrateJoystick(s)
// -> re-init DirectInput, stop FFB, and run joystick.win modal overlay.
void __fastcall options_btn_calibrate_004a2610(void *self, void *) {
  if (self) {
    field<std::uint8_t>(self, 0x15c) = 1u;
    joystick_calib_state.parent_session = field<void *>(self, 0x20);
  }
  if (joystick_calib_state.is_modal_open) {
    joystick_btn_done_00438120(nullptr, nullptr);
    return;
  }
  platform_initialize_005d0950();
  stop_focused_input_effects_005d0910();

  if (!joystick_calib_state.session) {
    if (!menus::load_profile_cache_005fc5a0(&joystick_cache)) {
      play_focused_input_effects_005d0930();
      return;
    }
    joystick_calib_state.cache_loaded = 1u;
    void *const session = menus::create_profile_session_00619cf0(&joystick_cache);
    if (!session) {
      joystick_close_overlay_00437590();
      play_focused_input_effects_005d0930();
      return;
    }
    joystick_calib_state.session = session;
    field<void *>(session, 0x3d) = &joystick_calib_state;

    // Bind all joystick.lyt widgets (stock 004372A0..00437555).
    for (int i = 0; i < 4; ++i) {
      char name[32] = {};
      format_006c4f81(name, "grpAxis%d", i + 1);
      find_widget_by_kind(session, &joystick_calib_state.grp_axis[i], name, 0x16u);
      format_006c4f81(name, "lblAxis%d", i + 1);
      menus::find_dialog_title_005fbf80(session, nullptr,
                                        &joystick_calib_state.lbl_axis[i], name);
      format_006c4f81(name, "shdAxis%d", i + 1);
      menus::find_dialog_title_005fbf80(session, nullptr,
                                        &joystick_calib_state.shd_axis[i], name);
      format_006c4f81(name, "assign1Axis%d", i + 1);
      menus::find_dialog_title_005fbf80(
          session, nullptr, &joystick_calib_state.assign1_axis[i], name);
      format_006c4f81(name, "assign2Axis%d", i + 1);
      menus::find_dialog_title_005fbf80(
          session, nullptr, &joystick_calib_state.assign2_axis[i], name);
      format_006c4f81(name, "MinAxis%d", i + 1);
      menus::find_dialog_title_005fbf80(session, nullptr,
                                        &joystick_calib_state.min_axis[i], name);
      format_006c4f81(name, "MaxAxis%d", i + 1);
      menus::find_dialog_title_005fbf80(session, nullptr,
                                        &joystick_calib_state.max_axis[i], name);
      format_006c4f81(name, "valueCalib%d", i + 1);
      menus::find_dialog_title_005fbf80(session, nullptr,
                                        &joystick_calib_state.val_calib[i], name);
      format_006c4f81(name, "valueRaw%d", i + 1);
      menus::find_dialog_title_005fbf80(session, nullptr,
                                        &joystick_calib_state.val_raw[i], name);
      format_006c4f81(name, "sliAxis%d", i + 1);
      find_widget_by_kind(session, &joystick_calib_state.sli_axis[i], name, 0x0eu);
    }
    if (void *const root = field<void *>(session, 0x29)) {
      if (void *const rec = menus::find_layout_record_0060e070(root, "btnLeftArrow"))
        joystick_calib_state.btn_left = field<void *>(rec, 0x46d);
      if (void *const rec = menus::find_layout_record_0060e070(root, "btnRightArrow"))
        joystick_calib_state.btn_right = field<void *>(rec, 0x46d);
    }
    // Stock 004B0C0C..004B0C10: set flag=0 and hide before modal show.
    auto *const svtbl = field<void *const *>(session, 0);
    if (svtbl && svtbl[0x54 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
          svtbl[0x54 / 4])(session, nullptr, 0u);
    menus::attach_dialog_session_0060ea40(session);
  }

  void *const session = joystick_calib_state.session;
  joystick_calib_state.page_offset = 0;
  const std::int32_t count = static_cast<std::int32_t>(input_count_00f5d208);
  for (std::int32_t axis = 0; axis < count && axis < 16; ++axis) {
    // Stock 005D0950 resets calibration extrema to [center-1, center+1] so joystick.win
    // measures true physical travel instead of staying pinned at the startup [1000, 25000] seed.
    const std::int32_t center = input_axis_center_005d0800(axis);
    input_minimum_00f5d210[axis] = static_cast<std::uint32_t>(center - 1);
    input_maximum_00f5d2d0[axis] = static_cast<std::uint32_t>(center + 1);
    input_calibrate_axis_005d0a40(axis);
  }
  joystick_refresh_axis_ui_004375a0();

  // Stock 004B0C90..004B0CF5: show, focus, enter modal, pump, clear input, leave modal, hide.
  joystick_calib_state.is_modal_open = 1u;
  menus::detach_dialog_session_0060ea20(session);
  menus::select_dialog_session_0060eb60(session);
  menus::enter_profile_session_0060e8b0();
  menus::run_view_manager_0060e910();
  menus::clear_profile_input_005d0050();
  menus::leave_profile_session_0060e8d0();
  joystick_hide_overlay_004b0ced();
}

// ============================================================================
// Steering Options Overlay Dialog (steeropt.win, stock 00726F08 / 0043D090..0043D990)
// ============================================================================
void __fastcall steeropt_btn_done_0043d430(void *, void *);

std::uint8_t __fastcall steeropt_on_event_0043d090(void *, void *,
                                                   const Word *event) {
  if (!event)
    return 0u;
  if ((event[0] == 0x0b0du && event[1] == 0x6cu) ||
      (event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu)) {
    steeropt_btn_done_0043d430(nullptr, nullptr);
    return 1u;
  }
  return 0u;
}

// Safe vtable for SteerOptOverlayState when attached at session+0x3D (004B0C07).
// dispatch_profile_session_00619f20 (00619F20) invokes handler->vtable[+0x18],
// and preprocess_profile_session_0061a100 (0061A100) invokes vtable[+0x04/+0x08/+0x14].
const void *const steeropt_dialog_vtable[42] = {
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret16_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&steeropt_on_event_0043d090),
    reinterpret_cast<const void *>(&slot_ret4_zero),
    reinterpret_cast<const void *>(&slot_ret0_one),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&steeropt_on_event_0043d090),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret20_dims),
    reinterpret_cast<const void *>(&slot_ret0_null),
    reinterpret_cast<const void *>(&slot_ret0_null),
    reinterpret_cast<const void *>(&slot_ret0_one),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
};

struct SteerOptOverlayState {
  const void *const *vtable; // +0x00 (required by session+0x3D tooltip/event dispatch!)
  void *session;
  void *parent_session;
  std::uint8_t cache_loaded;
  std::uint8_t is_modal_open;
  std::int32_t steer_boost;     // stock 0043F0E0 / 0043F0F0
  std::int32_t throttle_boost;  // stock 0043F100 / 0043F110
  std::int32_t brake_boost;     // stock 0043F120 / 0043F130
  std::int32_t steer_linearity; // stock 0043F090 / 0043F0C0 (displayed as 100 - val)
  std::uint8_t any_driving_keys; // stock 0043F160 / 0043F170
};
SteerOptOverlayState steeropt_state = {
    steeropt_dialog_vtable, nullptr, nullptr, 0u, 0u, 0, 0, 0, 100, 0u};

extern ProfileCacheDescriptor steeropt_cache;

void steeropt_refresh_ui_0043d760() {
  void *const session = steeropt_state.session;
  if (!session)
    return;
  std::int32_t assist = read_steering_assist_00443050();
  if (assist < 0)
    assist = 0;
  if (assist > 100)
    assist = 100;
  slider_set_range_value(session, "sliSterngMomt", "txtSterngMomt", 0, 100,
                         steeropt_state.steer_boost, "%d%%");
  slider_set_range_value(session, "sliThrotMomt", "txtThrotMomt", 0, 100,
                         steeropt_state.throttle_boost, "%d%%");
  slider_set_range_value(session, "sliBrkMomt", "txtBrkMomt", 0, 100,
                         steeropt_state.brake_boost, "%d%%");
  slider_set_range_value(session, "sliSterngAsst", "txtSterngAsst", 0, 100,
                         assist, "%d%%");
  slider_set_range_value(session, "sliSterngLin", "txtSterngLin", 0, 100,
                         steeropt_state.steer_linearity, "%d%%");
  checkbox_set_checked(session, "chkSterngRatio",
                       low_speed_steering_ratio_enabled_0074c9a0);
  checkbox_set_checked(session, "chkAnyDrivingKeys",
                       steeropt_state.any_driving_keys);
}

void steeropt_hide_overlay() {
  steeropt_state.is_modal_open = 0u;
  if (steeropt_state.session)
    menus::attach_dialog_session_0060ea40(steeropt_state.session);
  if (steeropt_state.parent_session)
    menus::select_dialog_session_0060eb60(steeropt_state.parent_session);
}

void steeropt_close_overlay() {
  steeropt_state.is_modal_open = 0u;
  if (steeropt_state.session) {
    menus::attach_dialog_session_0060ea40(steeropt_state.session);
    menus::release_view_resource_0060eb30(steeropt_state.session);
    steeropt_state.session = nullptr;
  }
  if (steeropt_state.cache_loaded) {
    menus::unload_profile_cache_005fc720(&steeropt_cache);
    steeropt_state.cache_loaded = 0u;
  }
  steeropt_state.parent_session = nullptr;
}

static std::int32_t steeropt_clamp_pct(std::int32_t v) {
  return (v < 0) ? 0 : ((v > 100) ? 100 : v);
}

// NR2003.exe 0043D560 / 0043D5A0: sliSterngMomt & btnUp/DnSterngMomt.
void __fastcall steeropt_sli_steer_momt_0043d5a0(void *, void *, std::int32_t val) {
  steeropt_state.steer_boost = steeropt_clamp_pct(val);
  steeropt_refresh_ui_0043d760();
}
void __fastcall steeropt_btn_steer_momt_0043d560(void *, void *, Word dir) {
  steeropt_state.steer_boost =
      steeropt_clamp_pct(steeropt_state.steer_boost + (dir == 0u ? 1 : -1));
  steeropt_refresh_ui_0043d760();
}

// NR2003.exe 0043D630 / 0043D670: sliThrotMomt & btnUp/DnThrotMomt.
void __fastcall steeropt_sli_throt_momt_0043d670(void *, void *, std::int32_t val) {
  steeropt_state.throttle_boost = steeropt_clamp_pct(val);
  steeropt_refresh_ui_0043d760();
}
void __fastcall steeropt_btn_throt_momt_0043d630(void *, void *, Word dir) {
  steeropt_state.throttle_boost =
      steeropt_clamp_pct(steeropt_state.throttle_boost + (dir == 0u ? 1 : -1));
  steeropt_refresh_ui_0043d760();
}

// NR2003.exe 0043D700 / 0043D740: sliBrkMomt & btnUp/DnBrkMomt.
void __fastcall steeropt_sli_brk_momt_0043d740(void *, void *, std::int32_t val) {
  steeropt_state.brake_boost = steeropt_clamp_pct(val);
  steeropt_refresh_ui_0043d760();
}
void __fastcall steeropt_btn_brk_momt_0043d700(void *, void *, Word dir) {
  steeropt_state.brake_boost =
      steeropt_clamp_pct(steeropt_state.brake_boost + (dir == 0u ? 1 : -1));
  steeropt_refresh_ui_0043d760();
}

// NR2003.exe 0043D810: sliSterngAsst -> set configured_steering_assist_00895c7c [0..100].
void __fastcall steeropt_sli_assist_0043d810(void *, void *, std::int32_t val) {
  set_steering_assist_00443060(steeropt_clamp_pct(val));
  steeropt_refresh_ui_0043d760();
}

// NR2003.exe 0043D7D0: btnUpSterngAsst (dir=0) / btnDnSterngAsst (dir=1).
void __fastcall steeropt_btn_assist_0043d7d0(void *, void *, Word dir) {
  std::int32_t v = read_steering_assist_00443050() + (dir == 0u ? 1 : -1);
  set_steering_assist_00443060(steeropt_clamp_pct(v));
  steeropt_refresh_ui_0043d760();
}

// NR2003.exe 0043D8B0 / 0043D900: sliSterngLin & btnUp/DnSterngLin.
void __fastcall steeropt_sli_linearity_0043d900(void *, void *, std::int32_t val) {
  steeropt_state.steer_linearity = steeropt_clamp_pct(val);
  steeropt_refresh_ui_0043d760();
}
void __fastcall steeropt_btn_linearity_0043d8b0(void *, void *, Word dir) {
  steeropt_state.steer_linearity =
      steeropt_clamp_pct(steeropt_state.steer_linearity + (dir == 0u ? 1 : -1));
  steeropt_refresh_ui_0043d760();
}

// NR2003.exe 0043D950: chkSterngRatio -> low_speed_steering_ratio_enabled_0074c9a0.
void __fastcall steeropt_chk_ratio_0043d950(void *, void *, Word checked) {
  low_speed_steering_ratio_enabled_0074c9a0 = checked ? 1u : 0u;
}

// NR2003.exe 0043D990: chkAnyDrivingKeys.
void __fastcall steeropt_chk_any_keys_0043d990(void *, void *, Word checked) {
  steeropt_state.any_driving_keys = checked ? 1u : 0u;
}

// NR2003.exe 0043D430: btnSteeringOptions -> close steeropt.win modal overlay.
void __fastcall steeropt_btn_done_0043d430(void *, void *) {
  menus::request_view_exit_0060e930();
}

const menus::WindowDialogBinding steeropt_controls[19] = {
    {"btnUpSterngMomt", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_steer_momt_0043d560), 0u},
    {"btnDnSterngMomt", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_steer_momt_0043d560), 1u},
    {"sliSterngMomt", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&steeropt_sli_steer_momt_0043d5a0), 0u},
    {"btnUpThrotMomt", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_throt_momt_0043d630), 0u},
    {"btnDnThrotMomt", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_throt_momt_0043d630), 1u},
    {"sliThrotMomt", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&steeropt_sli_throt_momt_0043d670), 0u},
    {"btnUpBrkMomt", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_brk_momt_0043d700), 0u},
    {"btnDnBrkMomt", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_brk_momt_0043d700), 1u},
    {"sliBrkMomt", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&steeropt_sli_brk_momt_0043d740), 0u},
    {"btnUpSterngAsst", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_assist_0043d7d0), 0u},
    {"btnDnSterngAsst", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_assist_0043d7d0), 1u},
    {"sliSterngAsst", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&steeropt_sli_assist_0043d810), 0u},
    {"btnUpSterngLin", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_linearity_0043d8b0), 0u},
    {"btnDnSterngLin", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_linearity_0043d8b0), 1u},
    {"sliSterngLin", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&steeropt_sli_linearity_0043d900), 0u},
    {"chkSterngRatio", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&steeropt_chk_ratio_0043d950), 0u},
    {"chkAnyDrivingKeys", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&steeropt_chk_any_keys_0043d990), 0u},
    {"btnSteeringOptions", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&steeropt_btn_done_0043d430), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

ProfileCacheDescriptor steeropt_cache = {
    "steeropt.win", nullptr, steeropt_controls, "steeropt.lyt", nullptr,
    nullptr, nullptr};

// NR2003.exe 004A2630 -> 0043D090: btnSteerOpt opens steeropt.win modal overlay.
void __fastcall options_btn_steer_opt_004a2630(void *self, void *) {
  if (self) {
    field<std::uint8_t>(self, 0x15c) = 1u;
    steeropt_state.parent_session = field<void *>(self, 0x20);
  }
  if (steeropt_state.is_modal_open) {
    steeropt_btn_done_0043d430(nullptr, nullptr);
    return;
  }
  if (!steeropt_state.session) {
    if (!menus::load_profile_cache_005fc5a0(&steeropt_cache))
      return;
    steeropt_state.cache_loaded = 1u;
    void *const session = menus::create_profile_session_00619cf0(&steeropt_cache);
    if (!session) {
      steeropt_close_overlay();
      return;
    }
    steeropt_state.session = session;
    field<void *>(session, 0x3d) = &steeropt_state;
    // Stock 004B0C0C..004B0C10: set flag=0 and hide before modal show.
    auto *const svtbl = field<void *const *>(session, 0);
    if (svtbl && svtbl[0x54 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
          svtbl[0x54 / 4])(session, nullptr, 0u);
    menus::attach_dialog_session_0060ea40(session);
  }
  steeropt_refresh_ui_0043d760();
  steeropt_state.is_modal_open = 1u;
  menus::detach_dialog_session_0060ea20(steeropt_state.session);
  menus::select_dialog_session_0060eb60(steeropt_state.session);
  menus::enter_profile_session_0060e8b0();
  menus::run_view_manager_0060e910();
  menus::clear_profile_input_005d0050();
  menus::leave_profile_session_0060e8d0();
  steeropt_hide_overlay();
}

// Stock NR2003.exe 004A2276..004A22CC: commit all 10 Autochat edit boxes into
// autochat_profile_data_007220ec (0x008722D8, stride 81, ProfileCString<80>
// group-20 [Autochat Messages] autochat_01..autochat_10) so save_session_player_00444fc0
// persists them to players\<dir>\player.ini.
void options_save_autochat() {
  for (int i = 0; i < 10; ++i) {
    if (void *const inp = options_state.chat_inputs[i]) {
      auto *const vtbl = field<void *const *>(inp, 0);
      if (vtbl && vtbl[0x38 / 4]) {
        const char *text = options_state.autochat[i];
        reinterpret_cast<void(__fastcall *)(void *, void *, const char **)>(
            vtbl[0x38 / 4])(inp, nullptr, &text);
        if (text && text != options_state.autochat[i])
          copy_cstr(options_state.autochat[i], sizeof(options_state.autochat[i]),
                    text);
      }
    }
    char *const dst = reinterpret_cast<char *>(
        arena_cell(0x008722d8u + static_cast<Word>(i) * 81u));
    copy_cstr(dst, 81u, options_state.autochat[i]);
  }
}

// NR2003.exe 004A17A0: Options onClose (slot 9) -> release joystick dialog and clear capture.
// Stock 004A17A0 NEVER calls apply_audio_options_00443fc0() unconditionally (doing so on
// Back/Cancel tore down active UI sound voices and crashed at dispose_pcm_voice_004edbd0).
Word __fastcall options_on_close_004a17a0(void *self, void *) {
  options_cancel_binding_capture();
  joystick_close_overlay_00437590();
  steeropt_close_overlay();
  options_state.lst_car_detail = nullptr;
  options_state.lst_opp_pitcrews = nullptr;
  options_state.lst_tex_filter = nullptr;
  options_state.lst_mirror_detail = nullptr;
  options_state.lst_trackside_objs = nullptr;
  options_state.lst_world_detail = nullptr;
  options_state.lst_dyn_light_dist = nullptr;
  options_state.lst_dyn_light_qual = nullptr;
  options_state.lst_output_type = nullptr;
  options_state.lst_spotter_support = nullptr;
  for (int i = 0; i < 10; ++i)
    options_state.chat_inputs[i] = nullptr;
  if (self) {
    field<std::uint8_t>(self, 0x58) = 0u;
    field<std::uint8_t>(self, 0x15c) = 0u;
    field<std::uint8_t>(self, 0x329) = 0u;
    field<std::uint8_t>(self, 0x479) = 0u;
  }
  return 1u;
}

bool graphics_settings_applied_once = false;

Word float_to_bits(float v) {
  Word bits = 0u;
  std::memcpy(&bits, &v, sizeof(bits));
  return bits;
}

// Stock NR2003.exe 004A05D0 / 004A06F0 / 004A0750: apply or restore gamma/brightness
// via renderer vtable +0x15C (supports_gamma), +0x160 (restore), +0x168 (set_gamma),
// +0x170 (set_brightness).
void apply_live_gamma_brightness_004a06f0() {
  void *const r = menus::renderer_00f5e874;
  if (!r)
    return;
  auto *const vt = field<void *const *>(r, 0);
  if (!vt || !vt[0x15c / 4])
    return;
  const std::uint8_t supports_gamma =
      reinterpret_cast<std::uint8_t(__fastcall *)(void *, void *)>(
          vt[0x15c / 4])(r, nullptr);
  if (!supports_gamma)
    return;
  const std::uint8_t allow =
      options_profile_read<std::uint8_t>(0x00895228u, 1u);
  if (allow) {
    const std::int32_t gamma_pct =
        options_profile_read<std::int32_t>(0x00895594u, 100);
    const std::int32_t bright_pct =
        options_profile_read<std::int32_t>(0x0089585cu, 0);
    const float gamma_f = static_cast<float>(gamma_pct) * 0.01f;
    const float bright_f = static_cast<float>(bright_pct) * 0.01f;
    if (vt[0x168 / 4])
      reinterpret_cast<std::uint32_t(__fastcall *)(void *, void *, Word)>(
          vt[0x168 / 4])(r, nullptr, float_to_bits(gamma_f));
    if (vt[0x170 / 4])
      reinterpret_cast<std::uint32_t(__fastcall *)(void *, void *, Word)>(
          vt[0x170 / 4])(r, nullptr, float_to_bits(bright_f));
  } else if (vt[0x160 / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vt[0x160 / 4])(
        r, nullptr);
  }
}

// Stock NR2003.exe 00441E50..0044221F: push all Options -> Graphics settings
// (particles, LOD/world detail, 28-byte draw_settings, texture budget, max opponents,
// draw ahead/behind distances, mirror detail, lensfx, track lighting/specular, envmap,
// gamma/brightness, dynamic lights / on-car shadows, track specular subdivision)
// end-to-end to the active renderer (rend_dxg.dll / rend_ogl.dll).
void __cdecl apply_player_graphics_impl_00441e50() {
  graphics_settings_applied_once = true;

  // 1. Particle emission flags (stock 00441E5C..00441ED8 -> 00583120 / 00585580).
  static constexpr Word kParticleBits[5] = {
      0x11u,  // 0: smoke (0x00895368)
      0x08u,  // 1: dirt (0x00895544)
      0x02u,  // 2: dust (0x008954ec)
      0x20u,  // 3: sparks (0x008951a8)
      0x100u, // 4: skid_marks (0x00895834)
  };
  static constexpr Word kParticleRecords[5] = {
      0x00895368u, 0x00895544u, 0x008954ecu, 0x008951a8u, 0x00895834u,
  };
  Word pflags = network::particle_flags_00750130;
  for (std::size_t i = 0; i < 5u; ++i) {
    if (options_profile_read<std::uint8_t>(kParticleRecords[i], 1u) != 0u)
      pflags |= kParticleBits[i];
    else
      pflags &= ~kParticleBits[i];
  }
  pflags |= 0x40u; // stock 00583124: or al, 0x40
  network::particle_flags_00750130 = pflags;

  Word debris_flags = network::debris_flags_00750138;
  if (options_profile_read<std::uint8_t>(0x008951d0u, 1u) != 0u)
    debris_flags |= 1u;
  else
    debris_flags &= ~1u;
  network::debris_flags_00750138 = debris_flags;

  void *const r = menus::renderer_00f5e874;
  auto *const vt = r ? field<void *const *>(r, 0) : nullptr;

  // 2. Render speed weight / world LOD (stock 00441ED9..00441EF3 -> 005D4090, slot +0xBC).
  std::int32_t speed_weight =
      options_profile_read<std::int32_t>(0x008952b0u, 50);
  if (speed_weight < 0)
    speed_weight = 0;
  if (speed_weight > 100)
    speed_weight = 100;
  if (r && vt && vt[0xbc / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, double)>(
        vt[0xbc / 4])(r, nullptr, static_cast<double>(speed_weight) * 0.01);
  }

  // 3. 28-byte Draw Settings struct (stock 00441EF4..0044205A -> 005D44A0, slot +0xA8).
  if (r && vt) {
    std::uint8_t options[28] = {};
    if (const std::uint32_t *const cur =
            menus::get_renderer_draw_settings_005d44c0()) {
      std::memcpy(options, cur, sizeof(options));
    }
    const std::uint8_t shadows =
        options_profile_read<std::uint8_t>(0x00895390u, 1u);
    const std::uint8_t refl_cars =
        options_profile_read<std::uint8_t>(0x0089566cu, 1u);
    const std::uint8_t refl_struct =
        options_profile_read<std::uint8_t>(0x008955ecu, 1u);
    const std::uint8_t lightmaps =
        options_profile_read<std::uint8_t>(0x0089556cu, 1u);
    const std::uint8_t fog =
        options_profile_read<std::uint8_t>(0x00895440u, 0u);
    const std::uint8_t steering_wheel =
        options_profile_read<std::uint8_t>(0x00894e40u, 1u);
    const std::uint8_t anim_objs =
        options_profile_read<std::uint8_t>(0x008955c4u, 1u);
    const std::uint8_t windshield =
        options_profile_read<std::uint8_t>(0x00895310u, 1u);
    const std::uint8_t force_no_dx_spec =
        options_profile_read<std::uint8_t>(0x0089580cu, 0u);
    const std::uint32_t filtering = static_cast<std::uint32_t>(
        options_profile_read<std::int32_t>(0x008957dcu, 0));
    const std::uint32_t tso_level = static_cast<std::uint32_t>(
        options_profile_read<std::int32_t>(0x0089563cu, 1));
    const std::int32_t car_detail =
        options_profile_read<std::int32_t>(0x00895148u, 1);
    const std::uint32_t car_lod =
        (car_detail == 0) ? 8u : ((car_detail == 2) ? 0u : 4u);
    const std::int32_t pit_crew =
        options_profile_read<std::int32_t>(0x00895250u, 2);
    const std::uint32_t pit_lod =
        (pit_crew == 0) ? 0u : ((pit_crew == 2) ? 2u : 1u);

    options[0] = shadows;
    options[1] = force_no_dx_spec ? 0u : refl_cars;
    options[2] = 1u;
    options[3] = read_racing_line_00442fb0();
    options[4] = refl_struct;
    options[5] = refl_cars;
    options[7] = fog;
    options[8] = steering_wheel;
    options[9] = lightmaps;
    std::memcpy(options + 0x0a, &filtering, sizeof(filtering));
    options[0x0e] = anim_objs;
    options[0x0f] = windshield;
    std::memcpy(options + 0x10, &tso_level, sizeof(tso_level));
    std::memcpy(options + 0x14, &car_lod, sizeof(car_lod));
    std::memcpy(options + 0x18, &pit_lod, sizeof(pit_lod));
    menus::apply_renderer_draw_settings_005d44a0(options);
  }

  // 4. Texture budget (stock 0044205D..004420AD -> 005D34D0, slot +0xB0).
  if (r && vt && vt[0xb0 / 4]) {
    const std::int32_t tex_q =
        options_profile_read<std::int32_t>(0x008956bcu, -1);
    const double budget = (tex_q < 0)
                              ? -1.0
                              : (static_cast<double>(tex_q) * 0.01);
    reinterpret_cast<void(__fastcall *)(void *, void *, double)>(
        vt[0xb0 / 4])(r, nullptr, budget);
  }

  // 5. Max opponents ahead/behind, draw distances, mirror detail (stock 004420AE..00442108).
  std::int32_t ahead = options_profile_read<std::int32_t>(0x008958e4u, 12);
  if (ahead < 5)
    ahead = 5;
  if (ahead > 42)
    ahead = 42;
  field<std::int32_t>(arena_cell(0x007501a8u), 0) = ahead;

  std::int32_t behind = options_profile_read<std::int32_t>(0x0089577cu, 3);
  if (behind < 2)
    behind = 2;
  if (behind > 42)
    behind = 42;
  field<std::int32_t>(arena_cell(0x007501acu), 0) = behind;

  std::int32_t draw_ahead = options_profile_read<std::int32_t>(0x0089574cu, 50);
  if (draw_ahead < 0)
    draw_ahead = 0;
  if (draw_ahead > 100)
    draw_ahead = 100;
  const float ahead_frac = static_cast<float>(draw_ahead) * 0.01f;
  field<float>(arena_cell(0x0075018cu), 0) = ahead_frac;
  field<float>(arena_cell(0x00750184u), 0) = 240.0f + ahead_frac * 2000.0f;

  std::int32_t draw_behind =
      options_profile_read<std::int32_t>(0x00895338u, 25);
  if (draw_behind < 0)
    draw_behind = 0;
  if (draw_behind > 100)
    draw_behind = 100;
  const float behind_frac = static_cast<float>(draw_behind) * 0.01f;
  field<float>(arena_cell(0x00750190u), 0) = behind_frac;
  field<float>(arena_cell(0x00750188u), 0) = 80.0f + behind_frac * 800.0f;

  std::int32_t mirror_detail =
      options_profile_read<std::int32_t>(0x008951f8u, 1);
  if (mirror_detail < 0)
    mirror_detail = 0;
  if (mirror_detail > 2)
    mirror_detail = 2;
  field<std::int32_t>(arena_cell(0x00750194u), 0) = mirror_detail;

  if (!r || !vt)
    return;

  // 6. Lens flare, track lighting, track specular, envmap method (stock 00442109..00442139).
  auto call_u8 = [&](std::size_t slot_off, std::uint8_t val) {
    if (vt[slot_off / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint8_t)>(
          vt[slot_off / 4])(r, nullptr, val);
  };
  auto call_u32 = [&](std::size_t slot_off, Word val) {
    if (vt[slot_off / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, Word)>(
          vt[slot_off / 4])(r, nullptr, val);
  };
  call_u8(0x198u, options_profile_read<std::uint8_t>(0x00895694u, 1u)); // lensfx
  call_u8(0x19cu, options_profile_read<std::uint8_t>(0x00895490u, 1u)); // track_lighting
  call_u8(0x1a4u, options_profile_read<std::uint8_t>(0x00894ec0u, 0u)); // track_specular
  call_u32(0x1a0u, static_cast<Word>(
                       options_profile_read<std::int32_t>(0x008952e0u, 0))); // envmap_method

  // 7. Gamma & Brightness (stock 0044213A..0044216E).
  apply_live_gamma_brightness_004a06f0();

  // 8. Reconcile resource textures (stock 0044216F..00442176 -> 005D3A40(0, 1), slot +0xFC).
  if (vt[0xfc / 4]) {
    reinterpret_cast<std::uint32_t(__fastcall *)(void *, void *, void *,
                                                 std::uint8_t)>(
        vt[0xfc / 4])(r, nullptr, nullptr, 1u);
  }

  // 9. Dynamic lights / on-car shadows & track specular subdivision (stock 00442177..00442215).
  call_u32(0x1b4u, static_cast<Word>(
                       options_profile_read<std::int32_t>(0x008956ecu, 0))); // on_car_shadow_method
  call_u32(0x1b8u, static_cast<Word>(
                       options_profile_read<std::int32_t>(0x00895178u, 0))); // on_car_shadow_options
  call_u8(0x1bcu, options_profile_read<std::uint8_t>(0x00895614u, 1u));      // on_car_shadow_cockpit
  call_u32(0x1c0u, static_cast<Word>(
                       options_profile_read<std::int32_t>(0x008954bcu, 5))); // on_car_shadow_min_lod
  call_u32(0x1c4u, static_cast<Word>(
                       options_profile_read<std::int32_t>(0x00895410u, 9))); // on_car_shadow_max_lod
  if (vt[0x1c8 / 4]) {
    const Word tex_w = static_cast<Word>(
        options_profile_read<std::int32_t>(0x0089588cu, 0x100));
    const Word tex_h = static_cast<Word>(
        options_profile_read<std::int32_t>(0x00895514u, 0x200));
    reinterpret_cast<std::uint32_t(__fastcall *)(void *, void *, Word, Word)>(
        vt[0x1c8 / 4])(r, nullptr, tex_w, tex_h);
  }
  call_u32(0x1ccu, static_cast<Word>(
                       options_profile_read<std::int32_t>(0x0089571cu, 64))); // on_car_shadow_tex_res
  call_u8(0x1d0u, options_profile_read<std::uint8_t>(0x008958bcu, 0u));       // on_car_shadow_disable_hw
  call_u8(0x1e0u, options_profile_read<std::uint8_t>(0x00895468u, 0u));       // enable_CarMegaShader
  call_u8(0x1ecu, options_profile_read<std::uint8_t>(0x00894e98u, 0u));       // enable_ShadowVolumes
  call_u32(0x1d4u, float_to_bits(
                       options_profile_read<float>(0x00895118u, 1.0f)));  // trkspec_subd_minres
  call_u32(0x1d8u, float_to_bits(
                       options_profile_read<float>(0x00895280u, 50.0f))); // trkspec_subd_mindst
  call_u32(0x1dcu, float_to_bits(
                       options_profile_read<float>(0x008957acu, 75.0f))); // trkspec_subd_maxdst
}

// Stock NR2003.exe 0043F52B..0043F57A: submit FFB background commands
// 66 (00C6F70C/00C5F714 uint8 enabled), 67 (00C691AC/00C6A404 float strength),
// 68 (00C69034/00C6B460 float damping), 69 (00C6A40C/00C691F4 float latency).
void submit_ffb_enabled_cmd(std::uint8_t enabled) {
  if (task_update_available_005f8da0(arena_cell(0x00c6f70cu))) {
    field<std::uint8_t>(arena_cell(0x00c5f714u), 0) = enabled ? 1u : 0u;
    submit_task_update_005f8e20(arena_cell(0x00c6f70cu));
  }
}

void submit_ffb_float_cmd(Word cmd_va, Word payload_va, std::int32_t val) {
  if (val < 0)
    val = 0;
  else if (val > 100)
    val = 100;
  if (task_update_available_005f8da0(arena_cell(cmd_va))) {
    field<float>(arena_cell(payload_va), 0) = static_cast<float>(val);
    submit_task_update_005f8e20(arena_cell(cmd_va));
  }
}

void submit_all_ffb_options() {
  submit_ffb_enabled_cmd(options_state.force_feedback);
  submit_ffb_float_cmd(0x00c691acu, 0x00c6a404u, options_state.ff_strength);
  submit_ffb_float_cmd(0x00c69034u, 0x00c6b460u, options_state.ff_damping);
  submit_ffb_float_cmd(0x00c6a40cu, 0x00c691f4u, options_state.ff_latency);
}

void publish_control_options_live() {
  submit_all_ffb_options();
  const std::int32_t trans_mode =
      input_automatic_shift_0072c5e8
          ? 0
          : (read_automatic_clutch_0043ef50() ? 1 : 3);
  if (task_update_available_005f8da0(arena_cell(0x00c692e0u))) {
    field<std::int32_t>(arena_cell(0x00c5f5f0u), 0) = trans_mode;
    submit_task_update_005f8e20(arena_cell(0x00c692e0u));
  }
  if (task_update_available_005f8da0(arena_cell(0x00c6f6b8u))) {
    field<std::int32_t>(arena_cell(0x00c6912cu), 0) =
        (options_state.gearbox_mode == 1 || options_state.gearbox_mode == 2)
            ? options_state.gearbox_mode
            : 0;
    submit_task_update_005f8e20(arena_cell(0x00c6f6b8u));
  }
}

struct ControlsCfgCalibration {
  std::uint32_t tag, version, count, mask;
  std::uint32_t minimum[16], low_limit[16], center[16], maximum[16],
      high_limit[16];
  std::uint32_t curve_mask, quadratic[16], linear[16], constant[16];
};
NR_ASSERT_LAYOUT_32((sizeof(ControlsCfgCalibration) == 0x214), "");

std::uint8_t g_controls_extra_flag_0072c5f4 = 1u;

} // namespace

// NR2003.exe 0043F1C0..0043F5CF: load players\<dir>\controls.cfg (PIFF CCFG v0
// + 14 control scalars + 0x214 PJOY calibration + CTRL v0 0xD07 bindings).
std::int32_t __cdecl load_player_controls_0043f1c0() {
  field<std::uint8_t>(arena_cell(0x00894e26u), 0) = 0u;
  if (!options_enter_player_dir())
    return 0;
  ::PapyFile *file = nullptr;
  std::int32_t result = 0;
  if (static_cast<int>(::fileOpenRead(&file, "controls.cfg")) != 0 && file) {
    unsigned long tag = 0, version = 0;
    long length = 0;
    if (static_cast<int>(::piffReadChunkHeader(&tag, &version, &length, file)) != 0 &&
        tag == 0x43434647u && version == 0u) {
      std::uint8_t auto_shift = 1u, auto_clutch = 1u;
      std::int32_t gearbox_mode = 0, steer_lin = 50;
      std::int32_t steer_boost = 0, throt_boost = 0, brake_boost = 0;
      std::uint8_t extra_flag = 1u, any_keys = 0u, ffb_on = 0u;
      std::int32_t ff_str = 50, ff_damp = 50, ff_lat = 50, joy_drv = 1;
      auto rd = [&](void *dst, unsigned long sz) {
        return static_cast<int>(::_fileReadExact(file, dst, sz)) != 0;
      };
      if (rd(&auto_shift, 1) && rd(&auto_clutch, 1) && rd(&gearbox_mode, 4) &&
          rd(&steer_lin, 4) && rd(&steer_boost, 4) && rd(&throt_boost, 4) &&
          rd(&brake_boost, 4) && rd(&extra_flag, 1) && rd(&any_keys, 1) &&
          rd(&ffb_on, 1) && rd(&ff_str, 4) && rd(&ff_damp, 4) &&
          rd(&ff_lat, 4) && rd(&joy_drv, 4)) {
        ControlsCfgCalibration cal = {};
        if (rd(&cal, sizeof(cal)) && cal.tag == 0x504a4f59u &&
            cal.version == 0x100u && cal.count == input_count_00f5d208 &&
            cal.mask == input_mask_00f5d20c) {
          for (unsigned i = 0; i < 16u; ++i) {
            input_minimum_00f5d210[i] = cal.minimum[i];
            input_low_limit_00f5d250[i] = cal.low_limit[i];
            input_center_00f5d290[i] = cal.center[i];
            input_maximum_00f5d2d0[i] = cal.maximum[i];
            input_high_limit_00f5d310[i] = cal.high_limit[i];
            input_quadratic_00f5d354[i] = cal.quadratic[i];
            input_linear_00f5d394[i] = cal.linear[i];
            input_constant_00f5d3d4[i] = cal.constant[i];
          }
          input_curve_mask_00f5d350 = cal.curve_mask;
          field<std::uint8_t>(arena_cell(0x00894e25u), 0) = 1u;
        }
        std::uint8_t scratch[0xd07] = {};
        if (static_cast<int>(::piffReadChunk(scratch, 0x4354524cu, 0u, 0xd07,
                                             file)) != 0) {
          std::memcpy(arena_cell(0x00d37cb8u), scratch, 0xd07u);
          field<std::uint8_t>(arena_cell(0x00d3b025u), 0) = 1u;
          rebuild_input_button_masks_0057c7f0();
          rebuild_input_key_filter_0057c790();
          input_automatic_shift_0072c5e8 = auto_shift ? 1u : 0u;
          set_automatic_clutch_0043ef60(auto_clutch ? 1u : 0u);
          options_state.gearbox_mode = gearbox_mode;
          options_state.joystick_driver = (joy_drv == 0) ? 0 : 1;
          options_state.force_feedback = ffb_on ? 1u : 0u;
          options_state.ff_strength = ff_str;
          options_state.ff_damping = ff_damp;
          options_state.ff_latency = ff_lat;
          steeropt_state.steer_linearity = steer_lin;
          steeropt_state.steer_boost = steer_boost;
          steeropt_state.throttle_boost = throt_boost;
          steeropt_state.brake_boost = brake_boost;
          steeropt_state.any_driving_keys = any_keys ? 1u : 0u;
          g_controls_extra_flag_0072c5f4 = extra_flag;
          field<std::int32_t>(arena_cell(0x00894d38u), 0) = gearbox_mode;
          field<std::uint8_t>(arena_cell(0x00894d49u), 0) = ffb_on ? 1u : 0u;
          field<std::int32_t>(arena_cell(0x00894e10u), 0) = ff_damp;
          field<std::int32_t>(arena_cell(0x00894e14u), 0) = ff_lat;
          field<std::int32_t>(arena_cell(0x00894e18u), 0) = steer_boost;
          field<std::int32_t>(arena_cell(0x00894e1cu), 0) = throt_boost;
          field<std::int32_t>(arena_cell(0x00894e20u), 0) = brake_boost;
          field<std::uint8_t>(arena_cell(0x00894e24u), 0) = any_keys ? 1u : 0u;
          field<std::uint8_t>(arena_cell(0x00894e26u), 0) = 1u;
          publish_control_options_live();
          result = 1;
        }
      }
    }
    ::fileClose(file);
  }
  if (const char *const home = file_home_directory_005cfd1a(); home && home[0])
    file_change_directory_005cfd14(home);
  return result;
}

// NR2003.exe 0043F5E0..0043F822: write players\<dir>\controls.cfg (PIFF CCFG v0
// + 14 control scalars + 0x214 PJOY calibration + CTRL v0 0xD07 bindings).
std::int32_t __cdecl save_player_controls_0043f5e0() {
  if (!options_enter_player_dir())
    return 0;
  ::PapyFile *file = nullptr;
  std::int32_t ok = 0;
  if (static_cast<int>(::fileCreate(&file, "controls.cfg")) != 0 && file) {
    piffChunk chunk = {};
    if (static_cast<int>(::piffStartChunk(file, &chunk, 0x43434647u, 0u)) != 0) {
      const std::uint8_t auto_shift = input_automatic_shift_0072c5e8 ? 1u : 0u;
      const std::uint8_t auto_clutch = read_automatic_clutch_0043ef50() ? 1u : 0u;
      const std::int32_t gearbox_mode = options_state.gearbox_mode;
      const std::int32_t steer_lin = steeropt_state.steer_linearity;
      const std::int32_t steer_boost = steeropt_state.steer_boost;
      const std::int32_t throt_boost = steeropt_state.throttle_boost;
      const std::int32_t brake_boost = steeropt_state.brake_boost;
      const std::uint8_t extra_flag = g_controls_extra_flag_0072c5f4;
      const std::uint8_t any_keys = steeropt_state.any_driving_keys ? 1u : 0u;
      const std::uint8_t ffb_on = options_state.force_feedback ? 1u : 0u;
      const std::int32_t ff_str = options_state.ff_strength;
      const std::int32_t ff_damp = options_state.ff_damping;
      const std::int32_t ff_lat = options_state.ff_latency;
      const std::int32_t joy_drv = options_state.joystick_driver;
      ControlsCfgCalibration cal = {};
      cal.tag = 0x504a4f59u;
      cal.version = 0x100u;
      cal.count = input_count_00f5d208;
      cal.mask = input_mask_00f5d20c;
      for (unsigned i = 0; i < 16u; ++i) {
        cal.minimum[i] = input_minimum_00f5d210[i];
        cal.low_limit[i] = input_low_limit_00f5d250[i];
        cal.center[i] = input_center_00f5d290[i];
        cal.maximum[i] = input_maximum_00f5d2d0[i];
        cal.high_limit[i] = input_high_limit_00f5d310[i];
        cal.quadratic[i] = input_quadratic_00f5d354[i];
        cal.linear[i] = input_linear_00f5d394[i];
        cal.constant[i] = input_constant_00f5d3d4[i];
      }
      cal.curve_mask = input_curve_mask_00f5d350;
      auto wr = [&](const void *src, unsigned long sz) {
        return static_cast<int>(::fileWrite(file, src, sz)) != 0;
      };
      if (wr(&auto_shift, 1) && wr(&auto_clutch, 1) && wr(&gearbox_mode, 4) &&
          wr(&steer_lin, 4) && wr(&steer_boost, 4) && wr(&throt_boost, 4) &&
          wr(&brake_boost, 4) && wr(&extra_flag, 1) && wr(&any_keys, 1) &&
          wr(&ffb_on, 1) && wr(&ff_str, 4) && wr(&ff_damp, 4) &&
          wr(&ff_lat, 4) && wr(&joy_drv, 4) && wr(&cal, sizeof(cal)) &&
          static_cast<int>(::piffWriteChunk(
              file, 0x4354524cu, 0u, 0xd07, arena_cell(0x00d37cb8u))) != 0) {
        ok = 1;
      }
      if (static_cast<int>(::piffEndChunk(file, &chunk)) == 0)
        ok = 0;
    }
    if (static_cast<int>(::fileClose(file)) == 0)
      ok = 0;
    if (!ok)
      ::fileDelete("controls.cfg");
  }
  if (const char *const home = file_home_directory_005cfd1a(); home && home[0])
    file_change_directory_005cfd14(home);
  return ok;
}

namespace {

// NR2003.exe 004A2150: Options btnDone (slot 33, +0x84) -> apply changes, persist, pop view.
Word __fastcall options_btn_done_004a2150(void *self, void *) {
  options_cancel_binding_capture();
  apply_control_assists_00443180();
  publish_control_options_live();
  apply_player_graphics_00441e50();
  if (self && field<std::uint8_t>(self, 0x479) != 0u) {
    const bool device_or_voices_changed =
        (menus::audio_option_device_0072d82c != options_state.open_audio_device) ||
        (menus::audio_option_mode_0072d830 != options_state.open_audio_mode) ||
        (menus::audio_option_voices_0072d87c != options_state.open_audio_voices);
    if (device_or_voices_changed) {
      menus::apply_audio_options_00443fc0();
    } else {
      // Apply master volume, channel gains, radio delivery flags, and spotter
      // selection live without resetting active UI voice pools.
      const float vol =
          static_cast<float>(menus::audio_option_volume_00443dc0()) * 0.01f;
      menus::apply_audio_volume_00557340(vol);
      switch (menus::audio_option_flags_00443f30()) {
      case 0:
        menus::apply_audio_flag_00453200(0);
        menus::apply_audio_flag_004531f0(0);
        break;
      case 1:
        menus::apply_audio_flag_00453200(0);
        menus::apply_audio_flag_004531f0(1);
        break;
      case 2:
        menus::apply_audio_flag_00453200(1);
        menus::apply_audio_flag_004531f0(0);
        break;
      case 3:
        menus::apply_audio_flag_00453200(1);
        menus::apply_audio_flag_004531f0(1);
        break;
      }
      menus::audio_channel_gain_00a57330[0] = 1.0f;
      for (std::int32_t ch = 0; ch < 7; ++ch) {
        menus::audio_channel_gain_00a57330[ch] =
            static_cast<float>(menus::audio_option_channel_volume_00443e10(ch)) *
            0.01f * menus::audio_relative_volumes_0072d88c[ch];
      }
      menus::audio_channel_gain_00a57330[63] =
          static_cast<float>(menus::audio_option_channel_volume_00443e10(8)) *
          0.01f;
      menus::set_audio_selection_00453210(menus::audio_option_selection_00443ed0());
    }
  }
  options_save_autochat();
  if (save_session_player_00444fc0() == 0u && options_enter_player_dir()) {
    save_profile_005cfd44(20, "player.ini");
  }
  save_player_controls_0043f5e0();
  if (file_change_directory_005cfd14(file_home_directory_005cfd1a())) {
    save_profile_005cfd44(10, "app.ini");
    save_profile_005cfd44(0, "core.ini");
  }
  menus::pop_application_view_005fb000(self, nullptr);
  return 1u;
}

// NR2003.exe 004A2340: Options btnBack / btnCancel (slot 32, +0x80) -> pop view without
// tearing down audio channels or committing unsaved changes.
void __fastcall options_btn_cancel_004a2340(void *self, void *) {
  options_cancel_binding_capture();
  menus::pop_application_view_005fb000(self, nullptr);
}

// NR2003.exe 004A1FC0: Options onTick (slot 13) -> tick joystick overlay & sync
// Controls tab def* labels from the live stock BindingCapture (00D37C18) and
// InputProfile table (00D37CB8) without running a competing capture loop.
Word __fastcall options_on_tick_004a1fc0(void *, void *) {
  if (joystick_calib_state.is_modal_open) {
    joystick_on_tick_00437e30();
    return 1u;
  }
  static std::uint8_t prev_cap_active = 0u;
  static std::int32_t prev_cap_idx = -1;
  void *const cap = arena_cell(0x00d37c18u);
  const std::uint8_t cap_active = field<std::uint8_t>(cap, 0x8e);
  const std::int32_t cap_idx = field<std::int32_t>(cap, 0x40);
  if (cap_active != 0u) {
    options_state.capture_ctrl_id = -1;
    if (prev_cap_active == 0u || cap_idx != prev_cap_idx)
      options_refresh_all_def_buttons();
  } else if (prev_cap_active != 0u) {
    options_state.capture_ctrl_id = -1;
    options_refresh_all_def_buttons();
  }
  prev_cap_active = cap_active;
  prev_cap_idx = cap_idx;
  return 1u;
}

void __fastcall options_rad_gearbox_004a2460(void *self, void *,
                                             std::int32_t mode) {
  if (self)
    field<std::uint8_t>(self, 0x15c) = 1u;
  options_state.gearbox_mode = mode;
  if (task_update_available_005f8da0(arena_cell(0x00c6f6b8u))) {
    field<std::int32_t>(arena_cell(0x00c6912cu), 0) = mode;
    submit_task_update_005f8e20(arena_cell(0x00c6f6b8u));
  }
}

void __fastcall options_rad_joystick_004a25a0(void *self, void *,
                                              std::int32_t drv) {
  if (self)
    field<std::uint8_t>(self, 0x15c) = 1u;
  if (drv != options_state.joystick_driver) {
    options_state.joystick_driver = drv;
    end_005d0410();
    begin_005d03f0(drv != 0 ? 1 : 0);
  }
}

// --- Options Controls tab checkboxes & FF sliders (NR2003.exe 004A2530..004A4480) ---
void __fastcall options_chk_force_feedback_004a2710(void *self, void *,
                                                    Word checked) {
  const std::uint8_t val = checked ? 1u : 0u;
  if (self) {
    if (field<std::uint8_t>(self, 0x132) != val)
      field<std::uint8_t>(self, 0x329) = 1u;
    field<std::uint8_t>(self, 0x132) = val;
  }
  options_state.force_feedback = val;
  submit_ffb_enabled_cmd(val);
}

// Stock NR2003.exe 004A2541..004A2588: when chkAutoShift is checked, force
// chkAutoClutch checked & disabled; when unchecked, restore staged value & re-enable.
void options_sync_auto_clutch_widget(void *resource) {
  if (!resource)
    return;
  void *const root = field<void *>(resource, 0x29);
  if (!root)
    return;
  void *const rec = menus::find_layout_record_0060e070(root, "chkAutoClutch");
  if (!rec)
    return;
  void *const ctrl = field<void *>(rec, 0x46d);
  if (!ctrl)
    return;
  auto *const vtbl = field<void *const *>(ctrl, 0);
  if (!vtbl)
    return;
  if (input_automatic_shift_0072c5e8 != 0u) {
    if (vtbl[0x2c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, Word)>(
          vtbl[0x2c / 4])(ctrl, nullptr, 1u);
    if (vtbl[0x48 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x48 / 4])(
          ctrl, nullptr);
  } else {
    if (vtbl[0x2c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, Word)>(
          vtbl[0x2c / 4])(ctrl, nullptr, read_automatic_clutch_0043ef50());
    if (vtbl[0x44 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[0x44 / 4])(
          ctrl, nullptr);
  }
}

void __fastcall options_chk_auto_shift_004a2530(void *self, void *,
                                                Word checked) {
  const std::uint8_t val = checked ? 1u : 0u;
  if (self) {
    field<Word>(self, 0x13f) = val;
    field<std::uint8_t>(self, 0x15c) = 1u;
  }
  input_automatic_shift_0072c5e8 = val;
  if (self)
    options_sync_auto_clutch_widget(field<void *>(self, 0x20));
}

void __fastcall options_chk_auto_clutch_004a43d0(void *self, void *,
                                                 Word checked) {
  const std::uint8_t val = checked ? 1u : 0u;
  if (self) {
    field<Word>(self, 0x143) = val;
    field<std::uint8_t>(self, 0x15c) = 1u;
  }
  set_automatic_clutch_0043ef60(val);
}

void __fastcall options_chk_braking_help_004a43f0(void *self, void *,
                                                  Word checked) {
  if (self)
    field<std::uint8_t>(self, 0x15c) = 1u;
  set_braking_help_00443000(checked ? 1u : 0u);
}

void __fastcall options_chk_throttle_help_004a4410(void *self, void *,
                                                   Word checked) {
  if (self)
    field<std::uint8_t>(self, 0x15c) = 1u;
  set_traction_help_00443020(checked ? 1u : 0u);
}

void __fastcall options_chk_stability_004a4430(void *self, void *,
                                               Word checked) {
  if (self)
    field<std::uint8_t>(self, 0x15c) = 1u;
  set_stability_control_00443040(checked ? 1u : 0u);
}

void __fastcall options_chk_report_lap_times_004a4450(void *self, void *,
                                                      Word checked) {
  if (self)
    field<std::uint8_t>(self, 0x15c) = 1u;
  options_profile_write<std::uint8_t>(0x00895ae0u, checked ? 1u : 0u);
}

void __fastcall options_chk_racing_line_004a4480(void *self, void *,
                                                 Word checked) {
  if (self)
    field<std::uint8_t>(self, 0x15c) = 1u;
  set_racing_line_00442fc0(checked ? 1u : 0u);
}

void options_update_slider_int(void *self, std::int32_t &dst,
                               std::int32_t min_v, std::int32_t max_v,
                               std::int32_t val, const char *sli_name,
                               const char *txt_name, const char *fmt,
                               std::size_t dirty_off) {
  if (val < min_v)
    val = min_v;
  if (val > max_v)
    val = max_v;
  dst = val;
  if (self) {
    field<std::uint8_t>(self, dirty_off) = 1u;
    if (void *const resource = field<void *>(self, 0x20))
      slider_set_range_value(resource, sli_name, txt_name, min_v, max_v, val,
                             fmt);
  }
}

void __fastcall options_sli_ff_strength_004a2860(void *self, void *,
                                                 std::int32_t val) {
  options_update_slider_int(self, options_state.ff_strength, 0, 100, val,
                            "sliFFStrength", "txtFFStrength", "%d%%", 0x329u);
  submit_ffb_float_cmd(0x00c691acu, 0x00c6a404u, options_state.ff_strength);
}
void __fastcall options_btn_ff_strength_004a2740(void *self, void *, Word dir) {
  options_sli_ff_strength_004a2860(
      self, nullptr, options_state.ff_strength + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_ff_damping_004a2890(void *self, void *,
                                                std::int32_t val) {
  options_update_slider_int(self, options_state.ff_damping, 0, 100, val,
                            "sliFFDamping", "txtFFDamping", "%d%%", 0x329u);
  submit_ffb_float_cmd(0x00c69034u, 0x00c6b460u, options_state.ff_damping);
}
void __fastcall options_btn_ff_damping_004a27a0(void *self, void *, Word dir) {
  options_sli_ff_damping_004a2890(
      self, nullptr, options_state.ff_damping + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_ff_latency_004a28c0(void *self, void *,
                                                std::int32_t val) {
  options_update_slider_int(self, options_state.ff_latency, 0, 100, val,
                            "sliFFLatency", "txtFFLatency", "%d%%", 0x329u);
  submit_ffb_float_cmd(0x00c6a40cu, 0x00c691f4u, options_state.ff_latency);
}
void __fastcall options_btn_ff_latency_004a2800(void *self, void *, Word dir) {
  options_sli_ff_latency_004a28c0(
      self, nullptr, options_state.ff_latency + (dir == 0u ? 1 : -1));
}

// --- Options Graphics tab checkboxes, dropdowns, sliders, config launch & defaults ---
// Real ProfileSingleValueBool records in arena (crt_initializer_rows.inc slots 597..638):
constexpr Word kGfxBoolRecords[20] = {
    0x00895390u, // 0: chkShadows
    0x0089566cu, // 1: chkReflectionsOnCars
    0x008955ecu, // 2: chkReflectionsOnStructures
    0x0089556cu, // 3: chkLightMaps
    0x00895440u, // 4: chkFog
    0x00895368u, // 5: chkSmoke
    0x00895544u, // 6: chkDirt
    0x008954ecu, // 7: chkDust
    0x008951a8u, // 8: chkSparks
    0x00895834u, // 9: chkSkidMarks
    0x008951d0u, // 10: chkDebris
    0x008953b8u, // 11: chkAnimatedPitCrew
    0x00894e40u, // 12: chkSteeringWheel
    0x008955c4u, // 13: chkAnimatedObjects
    0x00895310u, // 14: chkWindshieldBuildup
    0x00895694u, // 15: chkLenseFlare
    0x00895490u, // 16: chkTrackLighting
    0x00894ec0u, // 17: chkSpecularHighlights
    0x00895228u, // 18: chkAllowSettingGamma
    0x00895614u, // 19: chkDynLightRenderIntoCockpit
};

// NR2003.exe 004A2640..004A4580: Graphics boolean checkbox handlers backed by real globals.
void __fastcall options_chk_gfx_indexed_004a2640(void *self, void *, Word idx,
                                                 Word checked) {
  const std::uint8_t val = checked ? 1u : 0u;
  if (idx < 20u)
    options_profile_write<std::uint8_t>(kGfxBoolRecords[idx], val);
  if (idx == 18u) // chkAllowSettingGamma (stock 004A2C00 -> 004A05D0)
    apply_live_gamma_brightness_004a06f0();
  if (self)
    field<std::uint8_t>(self, 0x329) = 1u;
}

// NR2003.exe 004A26A0: chkEffects toggles dirt/dust/sparks/debris particle effects together.
void __fastcall options_chk_effects_004a26a0(void *self, void *, Word,
                                             Word checked) {
  const std::uint8_t val = checked ? 1u : 0u;
  options_profile_write<std::uint8_t>(0x00895544u, val); // dirt
  options_profile_write<std::uint8_t>(0x008954ecu, val); // dust
  options_profile_write<std::uint8_t>(0x008951a8u, val); // sparks
  options_profile_write<std::uint8_t>(0x008951d0u, val); // debris
  if (self) {
    field<std::uint8_t>(self, 0x329) = 1u;
    if (void *const resource = field<void *>(self, 0x20)) {
      checkbox_set_checked(resource, "chkDirt", val);
      checkbox_set_checked(resource, "chkDust", val);
      checkbox_set_checked(resource, "chkSparks", val);
      checkbox_set_checked(resource, "chkDebris", val);
    }
  }
}

// NR2003.exe 004A36D0: chkDynLight -> on_car_shadow_method (PLAYER 636, 0x008956ec).
// Stock NR2003 uses method 2 ("render lightmaps", matching reset_graphics_default_set_00442290)
// rather than method 1 ("render world").
void __fastcall options_chk_dyn_light_004a36d0(void *self, void *, Word checked) {
  options_profile_write<std::int32_t>(0x008956ecu, checked ? 2 : 0);
  if (self)
    field<std::uint8_t>(self, 0x329) = 1u;
}

// NR2003.exe 004A3700: chkDynLightRenderCars -> on_car_shadow_options bit 1 (0x00895178).
void __fastcall options_chk_dyn_light_cars_004a3700(void *self, void *,
                                                    Word checked) {
  std::int32_t opts = options_profile_read<std::int32_t>(0x00895178u, 0);
  if (checked)
    opts |= 2;
  else
    opts &= ~2;
  options_profile_write<std::int32_t>(0x00895178u, opts);
  if (self)
    field<std::uint8_t>(self, 0x329) = 1u;
}

void __fastcall options_sli_draw_dist_004a29b0(void *self, void *,
                                               std::int32_t val) {
  if (val < 0)
    val = 0;
  if (val > 100)
    val = 100;
  options_profile_write<std::int32_t>(0x0089574cu, val);
  options_profile_write<std::int32_t>(0x00895338u, val / 2);
  if (self) {
    field<std::uint8_t>(self, 0x329) = 1u;
    if (void *const resource = field<void *>(self, 0x20))
      slider_set_range_value(resource, "sliDrawingDistance",
                             "txtDrawingDistance", 0, 100, val, "%d%%");
  }
}
void __fastcall options_btn_draw_dist_004a29e0(void *self, void *, Word dir) {
  const std::int32_t cur = options_profile_read<std::int32_t>(0x0089574cu, 50);
  options_sli_draw_dist_004a29b0(self, nullptr, cur + (dir == 0u ? 5 : -5));
}
void __fastcall options_sli_fov_004a2ad0(void *self, void *, std::int32_t val) {
  if (val < 45)
    val = 45;
  if (val > 95)
    val = 95;
  options_profile_write<float>(0x008953e0u, static_cast<float>(val));
  if (self) {
    field<std::uint8_t>(self, 0x329) = 1u;
    if (void *const resource = field<void *>(self, 0x20))
      slider_set_range_value(resource, "sliFieldOfView", "txtFieldOfView", 45,
                             95, val, "%d");
  }
}
void __fastcall options_btn_fov_004a2a30(void *self, void *, Word dir) {
  const float cur_f = options_profile_read<float>(0x008953e0u, 78.0f);
  const std::int32_t cur = (cur_f >= 45.0f && cur_f <= 95.0f)
                               ? static_cast<std::int32_t>(cur_f + 0.5f)
                               : 78;
  options_sli_fov_004a2ad0(self, nullptr, cur + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_gamma_004a2b50(void *self, void *,
                                           std::int32_t val) {
  if (val < 100)
    val = 100;
  if (val > 250)
    val = 250;
  options_profile_write<std::int32_t>(0x00895594u, val);
  apply_live_gamma_brightness_004a06f0();
  if (self) {
    field<std::uint8_t>(self, 0x329) = 1u;
    if (void *const resource = field<void *>(self, 0x20))
      slider_set_range_value(resource, "sliGamma", "txtGamma", 100, 250, val,
                             "%d%%");
  }
}
void __fastcall options_btn_gamma_004a2b00(void *self, void *, Word dir) {
  const std::int32_t cur = options_profile_read<std::int32_t>(0x00895594u, 100);
  options_sli_gamma_004a2b50(self, nullptr, cur + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_brightness_004a2bd0(void *self, void *,
                                                std::int32_t val) {
  if (val < -50)
    val = -50;
  if (val > 50)
    val = 50;
  options_profile_write<std::int32_t>(0x0089585cu, val);
  apply_live_gamma_brightness_004a06f0();
  if (self) {
    field<std::uint8_t>(self, 0x329) = 1u;
    if (void *const resource = field<void *>(self, 0x20))
      slider_set_range_value(resource, "sliBrightness", "txtBrightness", -50,
                             50, val, "%d%%");
  }
}
void __fastcall options_btn_brightness_004a2b80(void *self, void *, Word dir) {
  const std::int32_t cur = options_profile_read<std::int32_t>(0x0089585cu, 0);
  options_sli_brightness_004a2bd0(self, nullptr, cur + (dir == 0u ? 1 : -1));
}

// NR2003.exe 004A2C30 / 004A2C70: Max Opponent Cars Drawn Ahead [5..42] / Behind [2..42].
void options_refresh_max_opponents_labels(void *resource) {
  if (!resource)
    return;
  char buf[16] = {};
  void *lbl = nullptr;
  const std::int32_t ahead =
      options_profile_read<std::int32_t>(0x008958e4u, 12);
  if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl, "valueAhead") &&
      lbl) {
    format_006c4f81(buf, "%d", ahead);
    label_set_text(lbl, buf);
  }
  lbl = nullptr;
  const std::int32_t behind =
      options_profile_read<std::int32_t>(0x0089577cu, 3);
  if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl,
                                        "valueBehind") &&
      lbl) {
    format_006c4f81(buf, "%d", behind);
    label_set_text(lbl, buf);
  }
}
void __fastcall options_btn_max_oppon_ahead_004a2c30(void *self, void *,
                                                     Word dir) {
  std::int32_t v = options_profile_read<std::int32_t>(0x008958e4u, 12);
  v += (dir == 0u) ? 1 : -1;
  if (v < 5)
    v = 5;
  if (v > 42)
    v = 42;
  options_profile_write<std::int32_t>(0x008958e4u, v);
  if (self) {
    field<std::uint8_t>(self, 0x329) = 1u;
    options_refresh_max_opponents_labels(field<void *>(self, 0x20));
  }
}
void __fastcall options_btn_max_oppon_behind_004a2c70(void *self, void *,
                                                      Word dir) {
  std::int32_t v = options_profile_read<std::int32_t>(0x0089577cu, 3);
  v += (dir == 0u) ? 1 : -1;
  if (v < 2)
    v = 2;
  if (v > 42)
    v = 42;
  options_profile_write<std::int32_t>(0x0089577cu, v);
  if (self) {
    field<std::uint8_t>(self, 0x329) = 1u;
    options_refresh_max_opponents_labels(field<void *>(self, 0x20));
  }
}

// NR2003.exe 004A2CB0..004A33B0: Graphics dropdown selection callbacks.
void __fastcall options_ddn_mirror_004a2cb0(void *self, void *) {
  if (!options_state.lst_mirror_detail)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_mirror_detail, nullptr);
  if (sel >= 0 && sel <= 2) {
    options_profile_write<std::int32_t>(0x008951f8u, sel);
    if (self)
      field<std::uint8_t>(self, 0x329) = 1u;
  }
}
void __fastcall options_ddn_trackside_004a2db0(void *self, void *) {
  if (!options_state.lst_trackside_objs)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_trackside_objs, nullptr);
  if (sel >= 0 && sel <= 2) {
    options_profile_write<std::int32_t>(0x0089563cu, sel);
    if (self)
      field<std::uint8_t>(self, 0x329) = 1u;
  }
}
void __fastcall options_ddn_world_004a2eb0(void *self, void *) {
  if (!options_state.lst_world_detail)
    return;
  static constexpr std::int32_t kSpeedWeights[3] = {100, 50, 0}; // stock 006EF4AC
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_world_detail, nullptr);
  if (sel >= 0 && sel <= 2) {
    options_profile_write<std::int32_t>(0x00894e68u, sel);
    options_profile_write<std::int32_t>(0x008952b0u, kSpeedWeights[sel]);
    if (self)
      field<std::uint8_t>(self, 0x329) = 1u;
  }
}
void __fastcall options_ddn_car_detail_004a2fb0(void *self, void *) {
  if (!options_state.lst_car_detail)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_car_detail, nullptr);
  if (sel >= 0 && sel <= 2) {
    options_profile_write<std::int32_t>(0x00895148u, sel);
    if (self)
      field<std::uint8_t>(self, 0x329) = 1u;
  }
}
void __fastcall options_ddn_opp_pitcrews_004a30b0(void *self, void *) {
  if (!options_state.lst_opp_pitcrews)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_opp_pitcrews, nullptr);
  if (sel >= 0 && sel <= 2) {
    options_profile_write<std::int32_t>(0x00895250u, sel);
    if (self)
      field<std::uint8_t>(self, 0x329) = 1u;
  }
}
void __fastcall options_ddn_tex_filter_004a31b0(void *self, void *) {
  if (!options_state.lst_tex_filter)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_tex_filter, nullptr);
  if (sel >= 0 && sel <= 2) {
    options_profile_write<std::int32_t>(0x008957dcu, sel);
    if (self)
      field<std::uint8_t>(self, 0x329) = 1u;
  }
}
void __fastcall options_ddn_dyn_light_dist_004a32b0(void *self, void *) {
  if (!options_state.lst_dyn_light_dist)
    return;
  static constexpr std::int32_t kLodVals[3] = {5, 7, 9};
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_dyn_light_dist, nullptr);
  if (sel >= 0 && sel <= 2) {
    options_profile_write<std::int32_t>(0x00895410u, kLodVals[sel]);
    if (self)
      field<std::uint8_t>(self, 0x329) = 1u;
  }
}
void __fastcall options_ddn_dyn_light_qual_004a33b0(void *self, void *) {
  if (!options_state.lst_dyn_light_qual)
    return;
  static constexpr std::int32_t kResVals[2] = {64, 128};
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_dyn_light_qual, nullptr);
  if (sel >= 0 && sel <= 1) {
    options_profile_write<std::int32_t>(0x0089571cu, kResVals[sel]);
    if (self)
      field<std::uint8_t>(self, 0x329) = 1u;
  }
}

void __fastcall options_btn_change_config_004a28f0(void *, void *) {
  launch_config_exe_0048930e();
}

void options_populate_controls_0049dcb0(void *resource);

// NR2003.exe 004A3740: Restore Graphics Defaults via stock reset_graphics_defaults_00441490().
void __fastcall options_btn_restore_gfx_004a3740(void *self, void *) {
  reset_graphics_defaults_00441490();
  options_profile_write<float>(0x008953e0u, 78.0f);
  options_profile_write<std::int32_t>(0x00895594u, 100);
  options_profile_write<std::int32_t>(0x0089585cu, 0);
  options_profile_write<std::uint8_t>(0x00895228u, 1u);
  apply_player_graphics_00441e50();
  if (self) {
    field<std::uint8_t>(self, 0x329) = 1u;
    options_populate_controls_0049dcb0(field<void *>(self, 0x20));
  }
}

// --- Options Sound tab checkboxes, dropdowns, sliders, and defaults ---
// Stock NR2003.exe 004A3B00..004A4290 stages changes and sets dirty flag self+0x479 = 1;
// apply_audio_options_00443fc0() is ONLY called on btnDone (004A2150), never mid-drag!
void __fastcall options_chk_ingame_audio_004a4140(void *self, void *,
                                                  Word checked) {
  if (checked) {
    if (menus::audio_option_device_0072d82c == 0)
      menus::audio_option_device_0072d82c =
          (options_state.sound_last_device > 0) ? options_state.sound_last_device : 3;
  } else {
    if (menus::audio_option_device_0072d82c > 0)
      options_state.sound_last_device = menus::audio_option_device_0072d82c;
    menus::audio_option_device_0072d82c = 0;
  }
  if (self)
    field<std::uint8_t>(self, 0x479) = 1u;
}

// Stock NR2003.exe 004A01AE..004A01C0: soundDimension 1 = Stereo, 2 = 3D.
void __fastcall options_chk_3d_sound_004a4170(void *self, void *,
                                              Word checked) {
  menus::audio_option_mode_0072d830 = checked ? 2 : 1;
  if (self)
    field<std::uint8_t>(self, 0x479) = 1u;
}

// Stock NR2003.exe 004A036C / 004A15F0: ddnOutputType -> RadioMsgDelivery (0..3).
void __fastcall options_ddn_output_type_004a4290(void *self, void *) {
  if (!options_state.lst_output_type)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_output_type, nullptr);
  if (sel >= 0 && sel <= 3) {
    menus::audio_option_flags_0072d884 = sel;
    if (self)
      field<std::uint8_t>(self, 0x479) = 1u;
  }
}

void __fastcall options_ddn_spotter_support_004a4190(void *self, void *) {
  if (!options_state.lst_spotter_support)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      options_state.lst_spotter_support, nullptr);
  if (sel >= 0 && sel <= 2) {
    menus::audio_option_selection_0072d880 = sel;
    if (self)
      field<std::uint8_t>(self, 0x479) = 1u;
  }
}

void __fastcall options_sli_master_vol_004a3b60(void *self, void *,
                                                std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_volume_0072d834, 0, 100,
                            val, "sliVolume", "txtMasterVolume", "%d%%",
                            0x479u);
}
void __fastcall options_btn_master_vol_004a3b00(void *self, void *, Word dir) {
  options_sli_master_vol_004a3b60(
      self, nullptr, menus::audio_option_volume_0072d834 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_player_eng_004a3bf0(void *self, void *,
                                                std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d840,
                            0, 100, val, "sliPlayerEngine", "txtPlayerEngine",
                            "%d%%", 0x479u);
}
void __fastcall options_btn_player_eng_004a3b90(void *self, void *, Word dir) {
  options_sli_player_eng_004a3bf0(
      self, nullptr,
      menus::audio_option_channel_volume_0072d840 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_opp_eng_004a3c80(void *self, void *,
                                             std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d844,
                            0, 100, val, "sliOpponentEngines",
                            "txtOpponentEngines", "%d%%", 0x479u);
}
void __fastcall options_btn_opp_eng_004a3c20(void *self, void *, Word dir) {
  options_sli_opp_eng_004a3c80(
      self, nullptr,
      menus::audio_option_channel_volume_0072d844 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_spotter_004a3d10(void *self, void *,
                                             std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d848,
                            0, 100, val, "sliSpotterVolume",
                            "txtSpotterCrewChief", "%d%%", 0x479u);
}
void __fastcall options_btn_spotter_004a3cb0(void *self, void *, Word dir) {
  options_sli_spotter_004a3d10(
      self, nullptr,
      menus::audio_option_channel_volume_0072d848 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_skids_004a3da0(void *self, void *,
                                           std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d84c,
                            0, 100, val, "sliSkids", "txtSkids", "%d%%",
                            0x479u);
}
void __fastcall options_btn_skids_004a3d40(void *self, void *, Word dir) {
  options_sli_skids_004a3da0(
      self, nullptr,
      menus::audio_option_channel_volume_0072d84c + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_crashes_004a3e30(void *self, void *,
                                             std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d850,
                            0, 100, val, "sliCrashes", "txtCrashes", "%d%%",
                            0x479u);
}
void __fastcall options_btn_crashes_004a3dd0(void *self, void *, Word dir) {
  options_sli_crashes_004a3e30(
      self, nullptr,
      menus::audio_option_channel_volume_0072d850 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_other_fx_004a3ec0(void *self, void *,
                                              std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d854,
                            0, 100, val, "sliOtherEffects", "txtOtherEffects",
                            "%d%%", 0x479u);
}
void __fastcall options_btn_other_fx_004a3e60(void *self, void *, Word dir) {
  options_sli_other_fx_004a3ec0(
      self, nullptr,
      menus::audio_option_channel_volume_0072d854 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_ui_vol_004a3f50(void *self, void *,
                                            std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d858,
                            0, 100, val, "sliUI", "txtUI", "%d%%", 0x479u);
}
void __fastcall options_btn_ui_vol_004a3ef0(void *self, void *, Word dir) {
  options_sli_ui_vol_004a3f50(
      self, nullptr,
      menus::audio_option_channel_volume_0072d858 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_max_snds_004a4110(void *self, void *,
                                              std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_voices_0072d87c, 4, 24,
                            val, "sliMaxSndsHrd", "txtMaxSndsHrd", "%d",
                            0x479u);
}
void __fastcall options_btn_max_snds_004a40b0(void *self, void *, Word dir) {
  options_sli_max_snds_004a4110(
      self, nullptr, menus::audio_option_voices_0072d87c + (dir == 0u ? 1 : -1));
}
// NR2003.exe 004A3F80: stock sound defaults (0072D838=100, 0072D85C[8]=75, voices=8, dev=3, sel=2).
void __fastcall options_btn_restore_sound_004a3f80(void *self, void *) {
  menus::audio_option_device_0072d82c = 3;
  menus::audio_option_mode_0072d830 = 1;
  menus::audio_option_volume_0072d834 = 100;
  menus::audio_option_channel_volume_0072d83c = 75;
  menus::audio_option_channel_volume_0072d840 = 75;
  menus::audio_option_channel_volume_0072d844 = 75;
  menus::audio_option_channel_volume_0072d848 = 75;
  menus::audio_option_channel_volume_0072d84c = 75;
  menus::audio_option_channel_volume_0072d850 = 75;
  menus::audio_option_channel_volume_0072d854 = 75;
  menus::audio_option_channel_volume_0072d858 = 75;
  menus::audio_option_voices_0072d87c = 8;
  menus::audio_option_selection_0072d880 = 2;
  menus::audio_option_flags_0072d884 = 2;
  if (self) {
    field<std::uint8_t>(self, 0x479) = 1u;
    options_populate_controls_0049dcb0(field<void *>(self, 0x20));
  }
}

// --- Options Other tab controls (NR2003.exe 004A4390..004A50C0) ---
void __fastcall options_chk_auto_menu_help_004a4390(void *, void *,
                                                    Word checked) {
  options_profile_write<std::uint8_t>(0x008c2c94u, checked ? 1u : 0u);
}
void __fastcall options_chk_in_car_chat_004a43b0(void *, void *, Word checked) {
  menus::radio_in_car_chat_0072d888 = checked ? 1u : 0u;
}
void __fastcall options_chk_intro_exit_seq(void *, void *, Word checked) {
  set_sequences_enabled_00443080(checked ? 1u : 0u);
}
void __fastcall options_chk_menu_bg_anims(void *, void *, Word checked) {
  set_menu_animations_enabled_004430a0(checked ? 1u : 0u);
}
void __fastcall options_rad_lap_report_004a44f0(void *, void *,
                                                std::int32_t mode) {
  options_profile_write<std::int32_t>(0x00895b60u, mode);
}
void __fastcall options_chat_message_changed_004a50c0(void *self, void *,
                                                      Word) {
  if (self)
    field<std::uint8_t>(self, 0x58) = 1u;
}

// NR2003.exe 004A19B0: Options onEvent (handles joystick overlay ESC, key capture + ESC).
void __fastcall options_on_event_004a19b0(void *self, void *,
                                          const Word *event) {
  if (!event)
    return;
  if (joystick_calib_state.is_modal_open) {
    if ((event[0] == 0x0b0du && event[1] == 0x6cu) ||
        (event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu)) {
      joystick_btn_done_00438120(nullptr, nullptr);
    }
    return;
  }
  if (steeropt_state.is_modal_open) {
    if ((event[0] == 0x0b0du && event[1] == 0x6cu) ||
        (event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu)) {
      steeropt_btn_done_0043d430(nullptr, nullptr);
    }
    return;
  }
  if (field<std::uint8_t>(arena_cell(0x00d37c18u), 0x8e) != 0u ||
      (options_state.capture_ctrl_id >= 0 &&
       options_state.capture_ctrl_id < 18)) {
    if (event[0] == 0x0b0du && event[1] == 0x6cu) {
      options_cancel_binding_capture();
      options_refresh_all_def_buttons();
      return;
    }
    if (event[0] == 0x0b0bu) {
      if ((event[1] & 0xffu) == 0x1bu) {
        // ESC cancels control capture without popping Options.
        options_cancel_binding_capture();
        options_refresh_all_def_buttons();
      }
      // Swallow key events while BindingCapture (0057BDD0) is active so they do not
      // trigger Options screen navigation while being captured.
      return;
    }
  }
  ui_screen_on_event_004c1960(self, nullptr, event);
}

// Helper: populate a dropdown's child list control with stock localized string IDs.
void options_populate_dropdown(void *resource, const char *lst_name,
                               void **out_lst, const Word *ids,
                               const char *const *fallbacks, int count,
                               std::int32_t selected) {
  void *lst = nullptr;
  find_widget_by_kind(resource, &lst, lst_name, 0x10u);
  if (!lst)
    find_widget_by_kind(resource, &lst, lst_name, 0x11u);
  if (out_lst)
    *out_lst = lst;
  if (!lst)
    return;
  menus::clear_file_list_control_006063b0(lst, nullptr);
  for (int i = 0; i < count; ++i) {
    std::uint16_t wide[128] = {};
    if (menus::translate_layout_text_005f9730(
            menus::layout_text_catalog_00f72794, nullptr, ids[i], wide,
            127u) != 1u ||
        wide[0] == 0u) {
      const char *const fb = fallbacks[i] ? fallbacks[i] : "";
      std::size_t j = 0;
      for (; j < 127u && fb[j] != '\0'; ++j)
        wide[j] = static_cast<std::uint8_t>(fb[j]);
      wide[j] = 0u;
    }
    menus::append_file_list_text_00606460(lst, nullptr, wide);
  }
  if (selected < 0)
    selected = 0;
  if (selected >= count)
    selected = count - 1;
  menus::set_file_list_selection_00606850(lst, nullptr,
                                          static_cast<Word>(selected));
}

// NR2003.exe 0049DCB0 / 0049E270 / 0049F0D0 / 0049F920: populate ALL Options controls.
void options_populate_controls_0049dcb0(void *resource) {
  if (!resource)
    return;
  options_init_default_bindings();
  options_state.capture_ctrl_id = -1;
  // Controls tab (0049DCB0)
  static const char *const kDefNames[18] = {
      "defSteerng",  "defSteerng",     "defThrtl",    "defBrake",
      "defClutch",   "defShiftUp",     "defShiftDwn", "defCockpitLook",
      "defCockpitLook", "defRaiseArm", "defReverse",  "defNeutral",
      "def1stGear",  "def2ndGear",     "def3rdGear",  "def4thGear",
      "def5thGear",  "def6thGear",
  };
  for (int i = 0; i < 18; ++i) {
    options_state.def_buttons[i] = nullptr;
    menus::find_dialog_button_005fbdd0(resource, nullptr,
                                       &options_state.def_buttons[i],
                                       kDefNames[i]);
    if (i != 1 && i != 8)
      options_refresh_def_button(i);
  }
  radio_set_index(resource, "radGearbox", options_state.gearbox_mode);
  radio_set_index(resource, "radJoystkDrvr", options_state.joystick_driver);
  checkbox_set_checked(resource, "chkForceFeedback",
                       options_state.force_feedback);
  checkbox_set_checked(resource, "chkAutoShift",
                       input_automatic_shift_0072c5e8);
  options_sync_auto_clutch_widget(resource);
  checkbox_set_checked(resource, "chkBrakingHelp",
                       read_braking_help_00442ff0());
  checkbox_set_checked(resource, "chkThrottleHelp",
                       read_traction_help_00443010());
  checkbox_set_checked(resource, "chkStabilityControl",
                       read_stability_control_00443030());
  checkbox_set_checked(resource, "chkShowRacingLine",
                       read_racing_line_00442fb0());
  checkbox_set_checked(resource, "chkReportLapTimes",
                       options_profile_read<std::uint8_t>(0x00895ae0u, 0u));
  slider_set_range_value(resource, "sliFFStrength", "txtFFStrength", 0, 100,
                         options_state.ff_strength, "%d%%");
  slider_set_range_value(resource, "sliFFDamping", "txtFFDamping", 0, 100,
                         options_state.ff_damping, "%d%%");
  slider_set_range_value(resource, "sliFFLatency", "txtFFLatency", 0, 100,
                         options_state.ff_latency, "%d%%");

  // Graphics tab (0049E270..0049F09F): query real 3D accelerator and app.ini resolution.
  void *lbl = nullptr;
  if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl,
                                        "txt3DAccelerator") &&
      lbl) {
    const char *accel_name = "Unknown";
    void *modes = nullptr;
    if (menus::query_renderer_modes_005d35a0(&modes, 0u) == 1u && modes) {
      auto *const mvtbl = field<void *const *>(modes, 0);
      if (mvtbl && mvtbl[0x1c / 4]) {
        const char *const queried =
            reinterpret_cast<const char *(__fastcall *)(
                void *, void *, std::uint32_t)>(mvtbl[0x1c / 4])(modes, nullptr,
                                                                 0u);
        if (queried && queried[0] != '\0')
          accel_name = queried;
      }
    }
    label_set_text(lbl, accel_name);
  }
  lbl = nullptr;
  if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl,
                                        "txtDrivingRes") &&
      lbl) {
    char app_ini[512] = {};
    const char *const home = file_home_directory_005cfd1a();
    if (home && home[0] != '\0')
      format_006c4f81(app_ini, "%s\\app.ini", home);
    else
      copy_cstr(app_ini, sizeof(app_ini), ".\\app.ini");
    const UINT w =
        ::GetPrivateProfileIntA("Graphics", "windowWidth", 800, app_ini);
    const UINT h =
        ::GetPrivateProfileIntA("Graphics", "windowHeight", 600, app_ini);
    const UINT d =
        ::GetPrivateProfileIntA("Graphics", "windowDepth", 16, app_ini);
    char res_buf[64] = {};
    format_006c4f81(res_buf, "%d x %d x %d", static_cast<int>(w),
                    static_cast<int>(h), static_cast<int>(d));
    label_set_text(lbl, res_buf);
  }
  static const char *const kGfxCheckNames[20] = {
      "chkShadows",
      "chkReflectionsOnCars",
      "chkReflectionsOnStructures",
      "chkLightMaps",
      "chkFog",
      "chkSmoke",
      "chkDirt",
      "chkDust",
      "chkSparks",
      "chkSkidMarks",
      "chkDebris",
      "chkAnimatedPitCrew",
      "chkSteeringWheel",
      "chkAnimatedObjects",
      "chkWindshieldBuildup",
      "chkLenseFlare",
      "chkTrackLighting",
      "chkSpecularHighlights",
      "chkAllowSettingGamma",
      "chkDynLightRenderIntoCockpit",
  };
  for (std::size_t i = 0; i < 20u; ++i)
    checkbox_set_checked(resource, kGfxCheckNames[i],
                         options_profile_read<std::uint8_t>(kGfxBoolRecords[i], 1u));
  const std::uint8_t effects_on =
      (options_profile_read<std::uint8_t>(0x00895544u, 1u) &&
       options_profile_read<std::uint8_t>(0x008954ecu, 1u) &&
       options_profile_read<std::uint8_t>(0x008951a8u, 1u) &&
       options_profile_read<std::uint8_t>(0x008951d0u, 1u))
          ? 1u
          : 0u;
  checkbox_set_checked(resource, "chkEffects", effects_on);
  checkbox_set_checked(
      resource, "chkDynLight",
      options_profile_read<std::int32_t>(0x008956ecu, 0) != 0 ? 1u : 0u);
  checkbox_set_checked(
      resource, "chkDynLightRenderCars",
      (options_profile_read<std::int32_t>(0x00895178u, 0) & 2) != 0 ? 1u : 0u);

  const std::int32_t draw_dist =
      options_profile_read<std::int32_t>(0x0089574cu, 50);
  const float fov_f = options_profile_read<float>(0x008953e0u, 78.0f);
  const std::int32_t fov = (fov_f >= 45.0f && fov_f <= 95.0f)
                               ? static_cast<std::int32_t>(fov_f + 0.5f)
                               : 78;
  const std::int32_t gamma =
      options_profile_read<std::int32_t>(0x00895594u, 100);
  const std::int32_t brightness =
      options_profile_read<std::int32_t>(0x0089585cu, 0);
  slider_set_range_value(resource, "sliDrawingDistance", "txtDrawingDistance",
                         0, 100, draw_dist, "%d%%");
  slider_set_range_value(resource, "sliFieldOfView", "txtFieldOfView", 45, 95,
                         fov, "%d");
  slider_set_range_value(resource, "sliGamma", "txtGamma", 100, 250, gamma,
                         "%d%%");
  slider_set_range_value(resource, "sliBrightness", "txtBrightness", -50, 50,
                         brightness, "%d%%");
  options_refresh_max_opponents_labels(resource);

  // Graphics dropdowns (stock 004A0800..004A1010)
  static constexpr Word kLowMedHigh[3] = {0x3204u, 0x3205u, 0x3206u};
  static const char *const kLowMedHighFb[3] = {"Low", "Medium", "High"};
  static constexpr Word kNoneLowHigh[3] = {0x3200u, 0x3204u, 0x3206u};
  static const char *const kNoneLowHighFb[3] = {"None", "Low", "High"};
  static constexpr Word kNoneMedHigh[3] = {0x3200u, 0x3205u, 0x3206u};
  static const char *const kNoneMedHighFb[3] = {"Off", "Medium", "High"};
  static constexpr Word kTracksideIds[3] = {0x320bu, 0x320cu, 0x320du};
  static const char *const kTracksideFb[3] = {"Minimal", "Some", "All"};
  static constexpr Word kTexFilterIds[3] = {0x3214u, 0x3215u, 0x3216u};
  static const char *const kTexFilterFb[3] = {"Bilinear", "Trilinear",
                                              "Anisotropic"};
  static constexpr Word kDynQualIds[2] = {0x3212u, 0x3213u};
  static const char *const kDynQualFb[2] = {"Low", "High"};

  options_populate_dropdown(
      resource, "lstCarDetailLvl", &options_state.lst_car_detail, kLowMedHigh,
      kLowMedHighFb, 3, options_profile_read<std::int32_t>(0x00895148u, 1));
  options_populate_dropdown(
      resource, "lstOpponentPitcrews", &options_state.lst_opp_pitcrews,
      kNoneLowHigh, kNoneLowHighFb, 3,
      options_profile_read<std::int32_t>(0x00895250u, 2));
  options_populate_dropdown(
      resource, "lstTextureFilteringQuality", &options_state.lst_tex_filter,
      kTexFilterIds, kTexFilterFb, 3,
      options_profile_read<std::int32_t>(0x008957dcu, 0));
  options_populate_dropdown(
      resource, "lstMirrorDetailLvl", &options_state.lst_mirror_detail,
      kNoneMedHigh, kNoneMedHighFb, 3,
      options_profile_read<std::int32_t>(0x008951f8u, 1));
  options_populate_dropdown(
      resource, "lstTracksideObjs", &options_state.lst_trackside_objs,
      kTracksideIds, kTracksideFb, 3,
      options_profile_read<std::int32_t>(0x0089563cu, 1));
  options_populate_dropdown(
      resource, "lstWorldDetailLvl", &options_state.lst_world_detail,
      kLowMedHigh, kLowMedHighFb, 3,
      options_profile_read<std::int32_t>(0x00894e68u, 0));
  const std::int32_t max_lod =
      options_profile_read<std::int32_t>(0x00895410u, 9);
  const std::int32_t lod_idx = (max_lod <= 5) ? 0 : ((max_lod <= 7) ? 1 : 2);
  options_populate_dropdown(resource, "lstDynLightDist",
                            &options_state.lst_dyn_light_dist, kLowMedHigh,
                            kLowMedHighFb, 3, lod_idx);
  const std::int32_t tex_res =
      options_profile_read<std::int32_t>(0x0089571cu, 64);
  options_populate_dropdown(resource, "lstDynLightQuality",
                            &options_state.lst_dyn_light_qual, kDynQualIds,
                            kDynQualFb, 2, (tex_res >= 128) ? 1 : 0);

  // Sound tab (0049F0D0): backed directly by nr2003::menus audio option globals.
  checkbox_set_checked(resource, "chkInGameAudio",
                       menus::audio_option_device_00443d40() != 0 ? 1u : 0u);
  checkbox_set_checked(resource, "ch3DSound",
                       menus::audio_option_mode_00443d80() == 2 ? 1u : 0u);
  slider_set_range_value(resource, "sliVolume", "txtMasterVolume", 0, 100,
                         menus::audio_option_volume_00443dc0(), "%d%%");
  slider_set_range_value(resource, "sliPlayerEngine", "txtPlayerEngine", 0, 100,
                         menus::audio_option_channel_volume_0072d840, "%d%%");
  slider_set_range_value(resource, "sliOpponentEngines", "txtOpponentEngines",
                         0, 100, menus::audio_option_channel_volume_0072d844,
                         "%d%%");
  slider_set_range_value(resource, "sliSpotterVolume", "txtSpotterCrewChief", 0,
                         100, menus::audio_option_channel_volume_0072d848,
                         "%d%%");
  slider_set_range_value(resource, "sliSkids", "txtSkids", 0, 100,
                         menus::audio_option_channel_volume_0072d84c, "%d%%");
  slider_set_range_value(resource, "sliCrashes", "txtCrashes", 0, 100,
                         menus::audio_option_channel_volume_0072d850, "%d%%");
  slider_set_range_value(resource, "sliOtherEffects", "txtOtherEffects", 0, 100,
                         menus::audio_option_channel_volume_0072d854, "%d%%");
  slider_set_range_value(resource, "sliUI", "txtUI", 0, 100,
                         menus::audio_option_channel_volume_0072d858, "%d%%");
  slider_set_range_value(resource, "sliMaxSndsHrd", "txtMaxSndsHrd", 4, 24,
                         menus::audio_option_voices_00443e70(), "%d");
  // Sound dropdowns (004A1500: SpotterSupport, 004A15F0: OutputType = RadioMsgDelivery 0..3)
  static constexpr Word kOutputTypeIds[4] = {0x3207u, 0x3208u, 0x3209u, 0x320au};
  static const char *const kOutputTypeFb[4] = {
      "None", "Text Only", "Voice Only", "Text and Voice"};
  options_populate_dropdown(resource, "lstOutputType",
                            &options_state.lst_output_type, kOutputTypeIds,
                            kOutputTypeFb, 4,
                            menus::audio_option_flags_00443f30());
  options_populate_dropdown(resource, "lstSpotterSupport",
                            &options_state.lst_spotter_support, kLowMedHigh,
                            kLowMedHighFb, 3,
                            menus::audio_option_selection_00443ed0());

  // Other tab (0049F920..0049FB50)
  checkbox_set_checked(resource, "chkAutoMenuHelp",
                       options_profile_read<std::uint8_t>(0x008c2c94u, 1u));
  checkbox_set_checked(resource, "chkInCarChat",
                       menus::radio_in_car_chat_0072d888);
  checkbox_set_checked(resource, "chkIntroExitSeq", value_00443070());
  checkbox_set_checked(resource, "chkMenuBackgroundAnimations",
                       value_00443090());
  radio_set_index(resource, "radLapReport",
                  options_profile_read<std::int32_t>(0x00895b60u, 0));

  // Autochat text fields (ChatMessage01..ChatMessage10, stock 0049FAF0..0049FB50):
  // backed by autochat_profile_data_007220ec (0x008722D8, stride 81, group-20 player.ini).
  static const char *const kDefaultAutochatFb[10] = {
      "Pitting in.",          "Pitting out.",         "Pass left.",
      "Pass right.",          "Sorry!",               "Thanks!",
      "Hold your line!",      "Watch the wreck!",     "Good race!",
      "Ready to race.",
  };
  for (int i = 0; i < 10; ++i) {
    char ctrl_name[24] = {};
    format_006c4f81(ctrl_name, "ChatMessage%02d", i + 1);
    options_state.chat_inputs[i] = nullptr;
    menus::find_dialog_input_005fbf30(resource, nullptr,
                                      &options_state.chat_inputs[i], ctrl_name);
    if (!options_state.autochat_loaded) {
      const char *const saved = reinterpret_cast<const char *>(
          arena_cell(0x008722d8u + static_cast<Word>(i) * 81u));
      if (saved[0] != '\0')
        copy_cstr(options_state.autochat[i], sizeof(options_state.autochat[i]),
                  saved);
      else
        options_lookup_string(0x2d00u + static_cast<Word>(i),
                              options_state.autochat[i],
                              sizeof(options_state.autochat[i]),
                              kDefaultAutochatFb[i]);
    }
    if (void *const inp = options_state.chat_inputs[i]) {
      auto *const vtbl = field<void *const *>(inp, 0);
      if (vtbl && vtbl[0x30 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
            vtbl[0x30 / 4])(inp, nullptr, options_state.autochat[i]);
    }
  }
  options_state.autochat_loaded = 1u;
}

// NR2003.exe 0049D6A0 / 0049D760: bind Options tab containers and hide inactive tabs.
Word __fastcall options_on_open_0049d6a0(void *self, void *) {
  options_state.open_audio_device = menus::audio_option_device_0072d82c;
  options_state.open_audio_mode = menus::audio_option_mode_0072d830;
  options_state.open_audio_voices = menus::audio_option_voices_0072d87c;
  options_state.autochat_loaded = 0u;
  if (self) {
    field<std::uint8_t>(self, 0x58) = 0u;
    field<std::uint8_t>(self, 0x15c) = 0u;
    field<std::uint8_t>(self, 0x329) = 0u;
    field<std::uint8_t>(self, 0x479) = 0u;
  }
  if (void *const resource = field<void *>(self, 0x20)) {
    void *grp_graphics = nullptr;
    void *grp_sound = nullptr;
    void *grp_controls = nullptr;
    void *grp_other = nullptr;
    void *tab_mode = nullptr;
    find_widget_by_kind(resource, &grp_graphics, "graphics", 0x16u);
    find_widget_by_kind(resource, &grp_sound, "sound", 0x16u);
    find_widget_by_kind(resource, &grp_controls, "controls", 0x16u);
    find_widget_by_kind(resource, &grp_other, "other", 0x16u);
    find_widget_by_kind(resource, &tab_mode, "tabOptionsMode", 0x12u);

    field<void *>(self, 0x44) = grp_graphics;
    field<void *>(self, 0x48) = grp_sound;
    field<void *>(self, 0x4c) = grp_controls;
    field<void *>(self, 0x50) = grp_other;
    field<void *>(self, 0x54) = tab_mode;

    if (options_active_tab_0073e358 < 0 || options_active_tab_0073e358 >= 4)
      options_active_tab_0073e358 = 2; // Stock default: controls

    if (tab_mode)
      menus::select_radio_group_index_0060a670(tab_mode, nullptr,
                                               options_active_tab_0073e358);

    options_populate_controls_0049dcb0(resource);

    void *tabs[4] = {grp_graphics, grp_sound, grp_controls, grp_other};
    for (int i = 0; i < 4; ++i) {
      if (i == options_active_tab_0073e358)
        widget_show(tabs[i]);
      else
        widget_hide(tabs[i]);
    }
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}

// ============================================================================
// Opponent Manager Screen (oppmgr.win, 008CE040, stock vtable 006F10C8)
// ============================================================================

// NR2003.exe 006EE48C / 00427BE0 / 00427C60 / 00428120: 3D spinning car preview.
#pragma pack(push, 1)
struct CarPreview3D {
  const void *const *vtable; // +0x00
  float cam_angle;           // +0x04
  float car_yaw;             // +0x08
  float cam_height;          // +0x0c (2.5f)
  float offset_x;            // +0x10
  float offset_y;            // +0x14
  float offset_z;            // +0x18 (0.4623f)
  float cam_radius;          // +0x1c (4.0f..5.0f)
  float look_z;              // +0x20
  float pivot_offset;        // +0x24 (0.4f)
  std::int32_t last_tick;    // +0x28
  std::uint8_t spinning;     // +0x2c
  std::uint8_t no_envmap;    // +0x2d
  std::uint64_t last_tsc;    // +0x2e..+0x35 (high-res rdtsc for full-FPS spin)
  std::uint8_t pad[0x1c];    // +0x36..+0x51
  void *scene;               // +0x52
  void *car_3do;             // +0x56
  void *paint_tex;           // +0x5a
  void *env_tex;             // +0x5e
  void *camera;              // +0x62
  void *light;               // +0x66
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(CarPreview3D, scene) == 0x52), "");
NR_ASSERT_LAYOUT_32((offsetof(CarPreview3D, light) == 0x66), "");

void car_preview_set_wheel_angle(void *car_3do, const char *wheel_name) {
  if (!car_3do)
    return;
  auto *const vtbl = field<void *const *>(car_3do, 0);
  if (!vtbl || !vtbl[0x1c / 4])
    return;
  void *node = nullptr;
  const auto ok =
      reinterpret_cast<std::int32_t(__fastcall *)(void *, void *, const char *,
                                                  void **)>(vtbl[0x1c / 4])(
          car_3do, nullptr, wheel_name, &node);
  if (ok != 1 || !node)
    return;
  auto *const nvtbl = field<void *const *>(node, 0);
  if (!nvtbl || !nvtbl[0x10 / 4] || !nvtbl[0x08 / 4])
    return;
  float rx = 0.0f, ry = 0.0f, rz = 0.0f;
  reinterpret_cast<void(__fastcall *)(void *, void *, float *, float *, float *)>(
      nvtbl[0x10 / 4])(node, nullptr, &rx, &ry, &rz);
  reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
      nvtbl[0x08 / 4])(node, nullptr, 1.570795f, ry, rz);
}

// NR2003.exe 00427C60: gfxPortal draw callback (ret 0x0c).
// Matches render_layout_empty_sprite_006139e0: arg1=origin, arg2=portal_rect, arg3=flags.
void __fastcall car_preview_render_00427c60(CarPreview3D *self, void *,
                                            const std::int32_t *origin,
                                            const std::int32_t *portal_rect,
                                            void *) {
  if (!self || !portal_rect || !origin)
    return;
  const std::int32_t vx = origin[0] + portal_rect[0];
  const std::int32_t vy = origin[1] + portal_rect[1];
  const std::int32_t vw = (portal_rect[2] - portal_rect[0]) + 1;
  const std::int32_t vh = (portal_rect[3] - portal_rect[1]) + 1;
  const std::int32_t now = network::interrupt_count_005f7cd0();
  const std::uint64_t now_tsc = rdtsc_005cfcfc();
  const std::uint64_t cpu_hz = task_cpu_rate_005f7fb0();
  float dt_ticks = 0.0f;
  if (cpu_hz > 0ull && self->last_tsc != 0ull && now_tsc >= self->last_tsc) {
    const double dt_sec =
        static_cast<double>(now_tsc - self->last_tsc) / static_cast<double>(cpu_hz);
    dt_ticks = (dt_sec >= 0.0 && dt_sec < 0.25) ? static_cast<float>(dt_sec * 36.0) : 0.0f;
  } else {
    dt_ticks = static_cast<float>(now - self->last_tick);
  }
  self->last_tsc = now_tsc;

  if (self->light) {
    auto *const lvtbl = field<void *const *>(self->light, 0);
    float diffuse[3] = {153.0f, 153.0f, 153.0f};
    float ambient[3] = {102.0f, 102.0f, 102.0f};
    if (lvtbl && lvtbl[0x08 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          lvtbl[0x08 / 4])(self->light, nullptr, 0.0f, 0.71f, -0.7f);
    if (lvtbl && lvtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
          lvtbl[0x0c / 4])(self->light, nullptr, diffuse);
    if (lvtbl && lvtbl[0x10 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
          lvtbl[0x10 / 4])(self->light, nullptr, ambient);
  }

  constexpr float kDeg2Rad = 0.017453292f;
  constexpr float kHalfPi = 1.57079637f;
  constexpr float kTwoPi = 6.28318548f;

  if (self->camera) {
    if (self->spinning) {
      self->cam_angle += dt_ticks * kDeg2Rad * (-0.6f);
      while (self->cam_angle >= kTwoPi)
        self->cam_angle -= kTwoPi;
      while (self->cam_angle < 0.0f)
        self->cam_angle += kTwoPi;
    }
    const float s = std::sin(self->cam_angle);
    const float c = std::cos(self->cam_angle);
    auto *const cvtbl = field<void *const *>(self->camera, 0);
    if (cvtbl && cvtbl[0x08 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          cvtbl[0x08 / 4])(self->camera, nullptr, self->cam_radius * s,
                           self->cam_radius * c, self->cam_height);
    float yaw = -self->cam_angle - kHalfPi;
    while (yaw >= kTwoPi)
      yaw -= kTwoPi;
    while (yaw < 0.0f)
      yaw += kTwoPi;
    const float pitch =
        std::atan2(self->cam_height - self->look_z, self->cam_radius);
    if (cvtbl && cvtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          cvtbl[0x0c / 4])(self->camera, nullptr, yaw, pitch, 0.0f);
    if (cvtbl && cvtbl[0x18 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                          std::int32_t, std::int32_t,
                                          std::int32_t)>(cvtbl[0x18 / 4])(
          self->camera, nullptr, vx, vy, vw, vh);
    if (cvtbl && cvtbl[0x1c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
          cvtbl[0x1c / 4])(self->camera, nullptr, kDeg2Rad * 78.0f);
    if (cvtbl && cvtbl[0x24 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
          cvtbl[0x24 / 4])(self->camera, nullptr, 1.0f, 100.0f);
  }

  if (self->car_3do) {
    auto *const mvtbl = field<void *const *>(self->car_3do, 0);
    if (mvtbl && mvtbl[0x28 / 4]) {
      void *mat = nullptr;
      if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                      const char *, void **)>(
              mvtbl[0x28 / 4])(self->car_3do, nullptr, "paintjob", &mat) &&
          mat) {
        auto *const matvtbl = field<void *const *>(mat, 0);
        if (self->paint_tex && matvtbl && matvtbl[0])
          reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
              matvtbl[0])(mat, nullptr, self->paint_tex);
        if (self->env_tex && !self->no_envmap && matvtbl && matvtbl[0x08 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, void *,
                                              std::uint32_t)>(
              matvtbl[0x08 / 4])(mat, nullptr, self->env_tex, 0u);
      }
      if (!self->no_envmap && self->env_tex) {
        void *win_mat = nullptr;
        if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                        const char *, void **)>(
                mvtbl[0x28 / 4])(self->car_3do, nullptr, "windows", &win_mat) &&
            win_mat) {
          auto *const wvtbl = field<void *const *>(win_mat, 0);
          if (wvtbl && wvtbl[0x08 / 4])
            reinterpret_cast<void(__fastcall *)(void *, void *, void *,
                                                std::uint32_t)>(
                wvtbl[0x08 / 4])(win_mat, nullptr, self->env_tex, 0u);
        }
      }
    }

    if (mvtbl && mvtbl[0x1c / 4]) {
      void *root_node = nullptr;
      if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                      const char *, void **)>(
              mvtbl[0x1c / 4])(self->car_3do, nullptr, nullptr, &root_node) &&
          root_node) {
        if (self->spinning) {
          const float dt = static_cast<float>(now - self->last_tick);
          self->car_yaw += dt * kDeg2Rad;
          while (self->car_yaw >= kTwoPi)
            self->car_yaw -= kTwoPi;
        }
        auto *const rvtbl = field<void *const *>(root_node, 0);
        if (rvtbl && rvtbl[0x08 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                              float)>(rvtbl[0x08 / 4])(
              root_node, nullptr, -self->car_yaw, 0.0f, 0.0f);
        const float cs = std::cos(-self->car_yaw);
        const float sn = std::sin(-self->car_yaw);
        const float px = cs * self->pivot_offset -
                         (cs * self->offset_x - sn * self->offset_y);
        const float py = sn * self->pivot_offset -
                         (sn * self->offset_x + cs * self->offset_y);
        if (rvtbl && rvtbl[0])
          reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                              float)>(rvtbl[0])(
              root_node, nullptr, px, py, self->offset_z);
      }
    }

    car_preview_set_wheel_angle(self->car_3do, "lfwheel");
    car_preview_set_wheel_angle(self->car_3do, "rfwheel");
    car_preview_set_wheel_angle(self->car_3do, "lrwheel");
    car_preview_set_wheel_angle(self->car_3do, "rrwheel");
  }

  if (self->scene && self->camera) {
    auto *const svtbl = field<void *const *>(self->scene, 0);
    if (svtbl && svtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          svtbl[0x0c / 4])(self->scene, nullptr, self->camera);
  }
  self->last_tick = now;
}

void car_preview_cleanup_00428120(CarPreview3D *self) {
  if (!self)
    return;
  if (self->car_3do) {
    if (self->scene) {
      auto *const svtbl = field<void *const *>(self->scene, 0);
      if (svtbl && svtbl[0x44 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            svtbl[0x44 / 4])(self->scene, nullptr, self->car_3do);
    }
    com_release(self->car_3do);
    self->car_3do = nullptr;
  }
  if (self->light) {
    if (self->scene) {
      auto *const svtbl = field<void *const *>(self->scene, 0);
      if (svtbl && svtbl[0x3c / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            svtbl[0x3c / 4])(self->scene, nullptr, self->light);
    }
    com_release(self->light);
    self->light = nullptr;
  }
  if (self->camera) {
    com_release(self->camera);
    self->camera = nullptr;
  }
  if (self->scene) {
    com_release(self->scene);
    self->scene = nullptr;
  }
  if (self->paint_tex) {
    com_release(self->paint_tex);
    self->paint_tex = nullptr;
  }
  if (self->env_tex) {
    com_release(self->env_tex);
    self->env_tex = nullptr;
  }
}

void *__fastcall car_preview_dtor_004281b0(CarPreview3D *self, void *,
                                           Word flags) {
  car_preview_cleanup_00428120(self);
  if ((flags & 1u) != 0 && self)
    ::_memFree(self);
  return self;
}

const void *const car_preview_vtable_006ee48c[2] = {
    reinterpret_cast<const void *>(&car_preview_render_00427c60),
    reinterpret_cast<const void *>(&car_preview_dtor_004281b0),
};

bool car_preview_init_00427be0(CarPreview3D *self) {
  if (!self || !menus::renderer_00f5e874)
    return false;
  auto *const rvtbl = field<void *const *>(menus::renderer_00f5e874, 0);
  if (!rvtbl)
    return false;
  self->offset_z = 0.4623f;
  // 005D3900: pushes flags (0) first, then &scene second -> vtable[+0x11c](&scene, 0)
  if (!rvtbl[0x11c / 4] ||
      !reinterpret_cast<std::int32_t(__fastcall *)(
          void *, void *, void **, std::uint32_t)>(rvtbl[0x11c / 4])(
          menus::renderer_00f5e874, nullptr, &self->scene, 0u) ||
      !self->scene)
    return false;
  // 005D4010: create perspective camera
  if (menus::create_renderer_perspective_view_005d4010(&self->camera) != 1u ||
      !self->camera) {
    car_preview_cleanup_00428120(self);
    return false;
  }
  // 005D4050: renderer->vtable[+0xa0](&light)
  if (!rvtbl[0xa0 / 4] ||
      reinterpret_cast<std::int32_t(__fastcall *)(void *, void *, void **)>(
          rvtbl[0xa0 / 4])(menus::renderer_00f5e874, nullptr, &self->light) !=
          1 ||
      !self->light) {
    car_preview_cleanup_00428120(self);
    return false;
  }
  auto *const svtbl = field<void *const *>(self->scene, 0);
  if (svtbl && svtbl[0x2c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
        svtbl[0x2c / 4])(self->scene, nullptr, self->light);
  self->last_tick = network::interrupt_count_005f7cd0();

  // Load layout\penviron.mip environment reflection map.
  char *const home = file_home_directory_005cfd1a();
  if (home && file_change_directory_005cfd14(home) &&
      file_change_directory_005cfd14("layout")) {
    void *env = nullptr;
    if (menus::bind_texture_path_005d3d80("penviron.mip", &env) && env) {
      com_add_ref(env);
      if (self->env_tex)
        com_release(self->env_tex);
      self->env_tex = env;
      com_release(env);
    }
  }
  return true;
}

void car_preview_attach_portal(void *portal, CarPreview3D *preview) {
  if (!portal)
    return;
  void *const sprite = field<void *>(portal, 0x12);
  if (sprite) {
    field<void *>(sprite, 0x47) = preview;
    field<std::uint32_t>(sprite, 0x4b) = preview ? 1u : 0u;
  }
  auto *const pvtbl = field<void *const *>(portal, 0);
  if (pvtbl && pvtbl[0x78 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x78 / 4])(
        portal, nullptr);
}

struct OppMgrState {
  void *inp_fname;
  void *inp_lname;
  void *inp_carnum;
  void *inp_sponsor;
  void *inp_team;
  void *inp_total;
  void *inp_active;
  void *txt_roster;
  void *tbl_drivers;
  void *ddn_roster;
  void *lst_roster;
  void *gfx_portal;
  void *tab_oppmgr;
  CarPreview3D *preview;
  char roster_files[128][64];
  std::int32_t roster_count;
  char current_roster[64];
  std::int32_t selected_car_idx;
  std::int32_t preview_mode;        // 0 = Car, 1 = Pit Crew (stock 0x008CEA54)
  std::int32_t loaded_preview_mode; // stock 0x0073DA2C (synced on tick)
};

OppMgrState oppmgr_state = {};

void copy_roster_display_name(const char *filename, char *out,
                              std::size_t out_size) {
  copy_cstr(out, out_size, filename);
  char *const dot = std::strrchr(out, '.');
  if (dot)
    *dot = '\0';
}

void oppmgr_load_car_preview_00499800(ProfileCar *car) {
  CarPreview3D *const preview = oppmgr_state.preview;
  if (!preview || !car)
    return;
  oppmgr_state.loaded_preview_mode = oppmgr_state.preview_mode;
  void *volatile loaded_3do = nullptr;
  const bool crew_mode = (oppmgr_state.preview_mode == 1);
  if (crew_mode) {
    // NR2003.exe 004999D5..00499AC9: load objs\paintkit_3d_preview.3do for Pit Crew.
    char *const home = file_home_directory_005cfd1a();
    if (home && file_change_directory_005cfd14(home) &&
        file_change_directory_005cfd14("objs")) {
      nr::physics::load_track_model_resource_005d3eb0("paintkit_3d_preview.3do",
                                                      &loaded_3do, 0u, 0u);
    }
  } else {
    ClassModelRequest req{};
    req.context = 0u;
    req.slot = static_cast<std::int32_t>(car->value_d1);
    req.car_class = car->class_d5;
    char model_path[264] = {};
    if (build_class_model_ui_filename_00428710(&req, model_path,
                                               sizeof(model_path)) == 1u) {
      load_selected_series_model_004287a0(&loaded_3do, model_path);
    }
  }
  void *const new_3do = const_cast<void *>(loaded_3do);
  if (new_3do && !crew_mode) {
    auto *const mvtbl = field<void *const *>(new_3do, 0);
    if (mvtbl && mvtbl[0x24 / 4]) {
      void *param = nullptr;
      if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                      const char *, void **)>(
              mvtbl[0x24 / 4])(new_3do, nullptr, "carMakeIdx", &param) == 1 &&
          param) {
        auto *const pvtbl = field<void *const *>(param, 0);
        if (pvtbl && pvtbl[0])
          reinterpret_cast<void(__fastcall *)(void *, void *, float)>(pvtbl[0])(
              param, nullptr, static_cast<float>(car->value_d1));
      }
    }
  }
  if (preview->car_3do) {
    if (preview->scene) {
      auto *const svtbl = field<void *const *>(preview->scene, 0);
      if (svtbl && svtbl[0x44 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            svtbl[0x44 / 4])(preview->scene, nullptr, preview->car_3do);
    }
    com_release(preview->car_3do);
    preview->car_3do = nullptr;
  }
  if (new_3do) {
    if (preview->scene) {
      auto *const svtbl = field<void *const *>(preview->scene, 0);
      if (svtbl && svtbl[0x34 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            svtbl[0x34 / 4])(preview->scene, nullptr, new_3do);
    }
    preview->car_3do = new_3do;
    preview->offset_x = 0.0f;
    preview->offset_y = 0.0f;
    if (crew_mode) {
      // NR2003.exe 00499A76..00499A9A: exact pit crew preview camera offsets.
      preview->offset_z = 1.1f;
      preview->cam_radius = 5.0f;
      preview->pivot_offset = 0.0f;
      preview->look_z = 0.5f;
      preview->cam_height = 2.5f;
      preview->no_envmap = 1u;
    } else {
      preview->offset_z = 0.4623f;
      preview->cam_radius = 4.0f;
      preview->pivot_offset = 0.4f;
      preview->look_z = 0.0f;
      preview->cam_height = 2.5f;
      preview->no_envmap = 0u;
    }
  }

  // Load car paint or pit crew texture from the .car file (NR2003.exe 00498153:
  // load_004fe280(..., option=1, appearance=1), zero owned pointers on temp copy,
  // and clear only the single loaded bit so car->allocation_199 is never freed).
  if (preview->paint_tex) {
    com_release(preview->paint_tex);
    preview->paint_tex = nullptr;
  }
  if (crew_mode) {
    if (enter_series_cars_directory_0056c1e0()) {
      ProfileCar crew_car{};
      std::memcpy(&crew_car, car, sizeof(ProfileCar));
      crew_car.loaded_mask = 0u;
      crew_car.allocation_199 = nullptr;
      crew_car.resource_19d = nullptr;
      crew_car.resource_1a1 = nullptr;
      crew_car.resource_1a5 = nullptr;
      if (crew_car.load_004fe280(car->filename, 0x20u, 1, 1) &&
          crew_car.resource_1a5) {
        menus::retain_graphics_object_005d3e50(crew_car.resource_1a5);
        void *tex = nullptr;
        if (menus::bind_texture_image_005d39d0(crew_car.resource_1a5, &tex,
                                               1u) &&
            tex) {
          preview->paint_tex = tex;
        }
      }
      crew_car.clear_004fe420(0x20u);
    }
    return;
  }
  if (enter_series_cars_directory_0056c1e0()) {
    ProfileCar paint_car{};
    std::memcpy(&paint_car, car, sizeof(ProfileCar));
    paint_car.loaded_mask = 0u;
    paint_car.allocation_199 = nullptr;
    paint_car.resource_19d = nullptr;
    paint_car.resource_1a1 = nullptr;
    paint_car.resource_1a5 = nullptr;
    if (paint_car.load_004fe280(car->filename, 0x10u, 1, 1) &&
        paint_car.resource_1a1) {
      menus::retain_graphics_object_005d3e50(paint_car.resource_1a1);
      void *tex = nullptr;
      if (menus::bind_texture_image_005d39d0(paint_car.resource_1a1, &tex, 1u) &&
          tex) {
        preview->paint_tex = tex;
      }
    }
    paint_car.clear_004fe420(0x10u);
  }
}

void oppmgr_select_car_00499ae0(std::int32_t car_index) {
  const std::int32_t count = series_car_count_0056c940(3);
  if (count <= 0) {
    oppmgr_state.selected_car_idx = -1;
    edit_set_text(oppmgr_state.inp_fname, "");
    edit_set_text(oppmgr_state.inp_lname, "");
    edit_set_text(oppmgr_state.inp_carnum, "");
    edit_set_text(oppmgr_state.inp_sponsor, "");
    edit_set_text(oppmgr_state.inp_team, "");
    return;
  }
  if (car_index < 0)
    car_index = count - 1;
  if (car_index >= count)
    car_index = 0;
  ProfileCar *const car = series_car_0056c9f0(car_index);
  if (!car)
    return;
  oppmgr_state.selected_car_idx = car_index;

  const char *const fname = reinterpret_cast<const char *>(car) + 0x29;
  const char *const lname = reinterpret_cast<const char *>(car) + 0x39;
  const char *const team = reinterpret_cast<const char *>(car) + 0x4d;
  const char *const sponsor = reinterpret_cast<const char *>(car) + 0x71;
  const char *carnum = car->text_d9;
  if (carnum[0] == ' ')
    ++carnum;

  edit_set_text(oppmgr_state.inp_fname, fname);
  edit_set_text(oppmgr_state.inp_lname, lname);
  edit_set_text(oppmgr_state.inp_carnum, carnum);
  edit_set_text(oppmgr_state.inp_sponsor, sponsor);
  edit_set_text(oppmgr_state.inp_team, team);

  if (oppmgr_state.tbl_drivers)
    menus::set_column_control_selection_00608ba0(oppmgr_state.tbl_drivers,
                                                 nullptr, car_index, -1, 0u);
  oppmgr_load_car_preview_00499800(car);
}

void oppmgr_populate_table_00499410() {
  if (!oppmgr_state.tbl_drivers)
    return;
  while (menus::column_control_row_count_006090a0(oppmgr_state.tbl_drivers,
                                                  nullptr) > 0) {
    menus::remove_column_control_row_00608f80(oppmgr_state.tbl_drivers, nullptr,
                                              0);
  }
  const std::int32_t total = series_car_count_0056c940(3);
  const std::int32_t active = series_car_count_0056c940(1);
  for (std::int32_t i = 0; i < total; ++i) {
    ProfileCar *const car = series_car_0056c9f0(i);
    if (!car)
      continue;
    const std::int32_t row =
        menus::column_control_row_count_006090a0(oppmgr_state.tbl_drivers,
                                                 nullptr);
    menus::append_column_control_row_00608f60(oppmgr_state.tbl_drivers, nullptr);
    const bool is_active = (i < active);
    // NR2003.exe 006F10B8 / 006F10BC: "[X]" active, "[  ]" inactive.
    const char *const flag_str = is_active ? "[X]" : "[  ]";
    menus::set_column_byte_text_default_00608ea0(
        oppmgr_state.tbl_drivers, nullptr, row, 0,
        reinterpret_cast<const std::uint8_t *>(flag_str));
    menus::set_column_byte_text_default_00608ea0(
        oppmgr_state.tbl_drivers, nullptr, row, 1,
        reinterpret_cast<const std::uint8_t *>(car->text_d9));
    menus::set_column_byte_text_default_00608ea0(
        oppmgr_state.tbl_drivers, nullptr, row, 2,
        reinterpret_cast<const std::uint8_t *>(""));
    char full_name[96] = {};
    const char *const fname = reinterpret_cast<const char *>(car) + 0x29;
    const char *const lname = reinterpret_cast<const char *>(car) + 0x39;
    format_006c4f81(full_name, "%s, %s", lname, fname);
    menus::set_column_byte_text_default_00608ea0(
        oppmgr_state.tbl_drivers, nullptr, row, 3,
        reinterpret_cast<const std::uint8_t *>(full_name));
  }
  char num_buf[32] = {};
  format_006c4f81(num_buf, "%d", total);
  label_set_text(oppmgr_state.inp_total, num_buf);
  format_006c4f81(num_buf, "%d", active);
  label_set_text(oppmgr_state.inp_active, num_buf);
}

void oppmgr_populate_rosters_004990d0() {
  oppmgr_state.roster_count = 0;
  if (oppmgr_state.lst_roster)
    menus::clear_file_list_control_006063b0(oppmgr_state.lst_roster, nullptr);

  char search_path[512] = {};
  const char *const home = file_home_directory_005cfd1a();
  const char *const root = series_root_0056c020();
  const char *const sdir = series_directory_0056c0c0(-1);
  if (home && root && sdir && sdir[0] != '\0') {
    format_006c4f81(search_path, "%s\\%s\\%s\\cars\\*.lst", home, root, sdir);
  } else {
    copy_cstr(search_path, sizeof(search_path), "series\\cup\\cars\\*.lst");
  }

  WIN32_FIND_DATAA fd{};
  HANDLE h = ::FindFirstFileA(search_path, &fd);
  if (h != INVALID_HANDLE_VALUE) {
    do {
      if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
        continue;
      if (oppmgr_state.roster_count >= 128)
        break;
      char *const slot = oppmgr_state.roster_files[oppmgr_state.roster_count++];
      copy_cstr(slot, 64, fd.cFileName);
      char display[64] = {};
      copy_roster_display_name(slot, display, sizeof(display));
      if (oppmgr_state.lst_roster) {
        std::uint16_t wide[64] = {};
        std::size_t i = 0;
        for (; display[i] != '\0' && i < 63; ++i)
          wide[i] = static_cast<std::uint8_t>(display[i]);
        wide[i] = 0;
        menus::append_file_list_text_00606460(oppmgr_state.lst_roster, nullptr,
                                              wide);
      }
    } while (::FindNextFileA(h, &fd));
    ::FindClose(h);
  }

  if (oppmgr_state.roster_count > 0) {
    std::uint32_t sel = 0;
    if (oppmgr_state.current_roster[0] != '\0') {
      for (std::int32_t i = 0; i < oppmgr_state.roster_count; ++i) {
        if (compare_strings_006c6530(oppmgr_state.roster_files[i],
                                     oppmgr_state.current_roster) == 0) {
          sel = static_cast<std::uint32_t>(i);
          break;
        }
      }
    } else {
      copy_cstr(oppmgr_state.current_roster,
                sizeof(oppmgr_state.current_roster),
                oppmgr_state.roster_files[0]);
    }
    if (oppmgr_state.lst_roster)
      menus::set_file_list_selection_00606850(oppmgr_state.lst_roster, nullptr,
                                              sel);
    char disp[64] = {};
    copy_roster_display_name(oppmgr_state.roster_files[sel], disp, sizeof(disp));
    label_set_text(oppmgr_state.txt_roster, disp);
  }
}

// NR2003.exe 0049B490 / 0049B470: tabOppmgr Car (0) / Pit Crew (1) toggle.
// Stock only updates preview_mode (0x008CEA54) here; oppmgr_on_tick (0x00498F47)
// detects the mode change and reloads the 3DO/texture outside the UI click handler.
void __fastcall oppmgr_tab_mode_0049b490(void *, void *, std::int32_t tab) {
  if (tab < 0 || tab >= 2 || oppmgr_state.preview_mode == tab)
    return;
  oppmgr_state.preview_mode = tab;
}

// NR2003.exe 0049B180 / 0049B3D0: prev / next car buttons.
void __fastcall oppmgr_btn_prev_car_0049b180(void *, void *) {
  oppmgr_select_car_00499ae0(oppmgr_state.selected_car_idx - 1);
}

void __fastcall oppmgr_btn_next_car_0049b3d0(void *, void *) {
  oppmgr_select_car_00499ae0(oppmgr_state.selected_car_idx + 1);
}

// NR2003.exe 0049B220: tblDriverList row click.
void __fastcall oppmgr_tbl_driver_list_0049b220(void *, void *,
                                                std::int32_t row) {
  oppmgr_select_car_00499ae0(row);
}

// NR2003.exe 0049BBE0: ddnRoster selection changed.
void __fastcall oppmgr_ddn_roster_0049bbe0(void *, void *) {
  if (!oppmgr_state.lst_roster || oppmgr_state.roster_count <= 0)
    return;
  const std::int32_t sel =
      menus::file_list_child_selection_00606840(oppmgr_state.lst_roster, nullptr);
  if (sel < 0 || sel >= oppmgr_state.roster_count)
    return;
  copy_cstr(oppmgr_state.current_roster, sizeof(oppmgr_state.current_roster),
            oppmgr_state.roster_files[sel]);
  char disp[64] = {};
  copy_roster_display_name(oppmgr_state.current_roster, disp, sizeof(disp));
  label_set_text(oppmgr_state.txt_roster, disp);
  load_series_cars_0056c230(2, oppmgr_state.current_roster, 3u);
  oppmgr_populate_table_00499410();
  oppmgr_select_car_00499ae0(0);
}

// NR2003.exe 00498530 / 00498670: Opponent Manager onOpen.
Word __fastcall oppmgr_on_open_00498530(void *self, void *) {
  std::memset(&oppmgr_state, 0, sizeof(oppmgr_state));
  oppmgr_state.selected_car_idx = -1;
  if (void *const resource = field<void *>(self, 0x20)) {
    menus::find_dialog_input_005fbf30(resource, nullptr, &oppmgr_state.inp_fname,
                                      "inpDriverFName");
    menus::find_dialog_input_005fbf30(resource, nullptr, &oppmgr_state.inp_lname,
                                      "inpDriverLName");
    menus::find_dialog_input_005fbf30(resource, nullptr,
                                      &oppmgr_state.inp_carnum,
                                      "inpDriverCarNum");
    menus::find_dialog_input_005fbf30(resource, nullptr,
                                      &oppmgr_state.inp_sponsor,
                                      "inpDriverSponsor");
    menus::find_dialog_input_005fbf30(resource, nullptr, &oppmgr_state.inp_team,
                                      "inpDriverTeam");
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &oppmgr_state.inp_total,
                                      "inpTotalDrivers");
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &oppmgr_state.inp_active,
                                      "inpActiveDrivers");
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &oppmgr_state.txt_roster, "txtRoster");
    find_widget_by_kind(resource, &oppmgr_state.tbl_drivers, "tblDriverList",
                        0x13u);
    find_widget_by_kind(resource, &oppmgr_state.ddn_roster, "ddnRoster", 0x11u);
    find_widget_by_kind(resource, &oppmgr_state.lst_roster, "lstRoster", 0x10u);
    find_widget_by_kind(resource, &oppmgr_state.gfx_portal, "gfxPortal", 0x0bu);
    find_widget_by_kind(resource, &oppmgr_state.tab_oppmgr, "tabOppmgr", 0x12u);

    if (oppmgr_state.tab_oppmgr)
      menus::select_radio_group_index_0060a670(oppmgr_state.tab_oppmgr, nullptr,
                                               0);

    if (oppmgr_state.gfx_portal) {
      void *raw = nullptr;
      if (::_memAlloc(&raw, sizeof(CarPreview3D)) == 1 && raw) {
        std::memset(raw, 0, sizeof(CarPreview3D));
        auto *const preview = static_cast<CarPreview3D *>(raw);
        preview->vtable = car_preview_vtable_006ee48c;
        preview->cam_height = 2.5f;
        preview->cam_radius = 5.0f;
        preview->pivot_offset = 0.4f;
        preview->spinning = 1u;
        if (car_preview_init_00427be0(preview)) {
          oppmgr_state.preview = preview;
          car_preview_attach_portal(oppmgr_state.gfx_portal, preview);
        } else {
          ::_memFree(preview);
        }
      }
    }
  }

  ui_screen_on_open_004c1290(self, nullptr);
  oppmgr_populate_rosters_004990d0();
  const char *const roster = oppmgr_state.current_roster[0] != '\0'
                                 ? oppmgr_state.current_roster
                                 : nullptr;
  load_series_cars_0056c230(2, roster, 3u);
  oppmgr_populate_table_00499410();
  oppmgr_select_car_00499ae0(0);
  return 1u;
}

// NR2003.exe 00498CF0 / 00498F47: Opponent Manager slot 13 tick (invalidate 3D
// car portal and reload preview when preview_mode changes).
Word __fastcall oppmgr_on_tick_00498cf0(void *, void *) {
  if (oppmgr_state.preview_mode != oppmgr_state.loaded_preview_mode) {
    oppmgr_state.loaded_preview_mode = oppmgr_state.preview_mode;
    if (oppmgr_state.selected_car_idx >= 0) {
      if (ProfileCar *const car =
              series_car_0056c9f0(oppmgr_state.selected_car_idx)) {
        oppmgr_load_car_preview_00499800(car);
      }
    }
  }
  if (oppmgr_state.gfx_portal && oppmgr_state.preview) {
    auto *const pvtbl = field<void *const *>(oppmgr_state.gfx_portal, 0);
    if (pvtbl && pvtbl[0x78 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x78 / 4])(
          oppmgr_state.gfx_portal, nullptr);
  }
  return 0u;
}

// NR2003.exe 00498B70: Opponent Manager onClose.
Word __fastcall oppmgr_on_close_00498b70(void *, void *) {
  if (oppmgr_state.gfx_portal)
    car_preview_attach_portal(oppmgr_state.gfx_portal, nullptr);
  if (oppmgr_state.preview) {
    car_preview_cleanup_00428120(oppmgr_state.preview);
    ::_memFree(oppmgr_state.preview);
    oppmgr_state.preview = nullptr;
  }
  clear_cars_0056c870();
  std::memset(&oppmgr_state, 0, sizeof(oppmgr_state));
  oppmgr_state.selected_car_idx = -1;
  return 0u;
}

// NR2003.exe 0049ADD0: Opponent Manager btnPaint -> open paint.win (008CF060).
void __fastcall oppmgr_btn_paint_0049add0(void *, void *) {
  field<std::uint8_t>(arena_cell(0x008cea18u)) = 1u;
  field<void *>(arena_cell(0x008cf0e0u)) = arena_cell(0x008ce820u);
  field<void *>(arena_cell(0x008cf0e5u)) = arena_cell(0x008cea3au);
  push_screen_view_005fb3b0(arena_cell(0x008cf060u));
}

// NR2003.exe 0049B010: Opponent Manager btnSaveDriver -> save player/series roster changes.
void __fastcall oppmgr_btn_save_driver_0049b010(void *, void *) {
  save_session_player_00444fc0();
}

// NR2003.exe 0049B090: Opponent Manager btnDeleteDriver -> confirm deletion.
void __fastcall oppmgr_btn_delete_driver_0049b090(void *, void *) {
  menus::show_yes_cancel_dialog_00604010(
      reinterpret_cast<const std::uint8_t *>(
          "Delete the selected opponent car file?"));
}

#include "menus/file_dialogs.inc"
#include "menus/ratings_screen.inc"

// oppmgr.win (008CE040, cache 0073DE24, controls 0073DC20, sec 008CEA5C)
const menus::WindowDialogBinding oppmgr_controls[] = {
    {"tabOppmgr", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&oppmgr_tab_mode_0049b490), 0u},
    {"btnRatings", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_btn_ratings_0049ae00), 0u},
    {"btnImport", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_btn_import_0049a870), 0u},
    {"btnExport", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_btn_export_0049ab50), 0u},
    {"btnPaint", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_btn_paint_0049add0), 0u},
    {"btnSaveDriver", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_btn_save_driver_0049b010), 0u},
    {"btnDeleteDriver", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_btn_delete_driver_0049b090), 0u},
    {"btnPrevCarFile", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_btn_prev_car_0049b180), 0u},
    {"btnNextCarFile", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_btn_next_car_0049b3d0), 0u},
    {"tblDriverList", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<void *>(&oppmgr_tbl_driver_list_0049b220), 0u},
    {"ddnRoster", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_ddn_roster_0049bbe0), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&oppmgr_btn_done_0049d000), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
ProfileCacheDescriptor oppmgr_cache = {
    "oppmgr.win", nullptr, oppmgr_controls, "oppmgr.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// ============================================================================
// Driving Lessons Screen (lessons.win, 008C4DB8, stock vtable 006F0C50)
// ============================================================================

struct LessonsState {
  void *tbl_lessons;
  char files[64][128];
  char tracks[64][64];
  std::int32_t count;
  std::int32_t selected_idx;
  std::uint8_t launching;
};

LessonsState lessons_state = {nullptr, {}, {}, 0, -1, 0u};

// NR2003.exe 005009A0 / 0056E700: read track directory name from a lesson .rpy
// PIFF file ('YLPR' v5 -> 'DHPR' skip -> 'FNKW' body +0x00, 32-byte track name).
void read_lesson_track_name(const char *full_path, char *out,
                            std::size_t out_size) {
  if (!out || out_size == 0)
    return;
  out[0] = '\0';
  if (!full_path || full_path[0] == '\0')
    return;
  HANDLE h = ::CreateFileA(full_path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE)
    return;
  std::uint32_t hdr[6] = {};
  DWORD read_bytes = 0;
  if (::ReadFile(h, hdr, sizeof(hdr), &read_bytes, nullptr) &&
      read_bytes == sizeof(hdr) && hdr[0] == 0x52504c59u && hdr[1] == 5u) {
    // hdr[3..5] is the 'DHPR' chunk header (id, ver, size).
    const LONG skip = static_cast<LONG>(hdr[5]);
    if (skip >= 0 &&
        ::SetFilePointer(h, skip, nullptr, FILE_CURRENT) !=
            INVALID_SET_FILE_POINTER) {
      std::uint32_t wknd_hdr[3] = {};
      char track_buf[32] = {};
      if (::ReadFile(h, wknd_hdr, sizeof(wknd_hdr), &read_bytes, nullptr) &&
          read_bytes == sizeof(wknd_hdr) && wknd_hdr[0] == 0x574b4e46u &&
          ::ReadFile(h, track_buf, sizeof(track_buf), &read_bytes, nullptr) &&
          read_bytes == sizeof(track_buf)) {
        track_buf[sizeof(track_buf) - 1] = '\0';
        copy_cstr(out, out_size, track_buf);
      }
    }
  }
  ::CloseHandle(h);
}

void format_lesson_title(const char *filename, char *out,
                         std::size_t out_size) {
  if (!out || out_size == 0)
    return;
  out[0] = '\0';
  if (!filename)
    return;
  const char *src = filename;
  if (*src == '#')
    ++src;
  std::size_t i = 0;
  for (; src[i] != '\0' && i + 1 < out_size; ++i) {
    char c = src[i];
    if (c == '_')
      c = ' ';
    out[i] = c;
  }
  out[i] = '\0';
  char *const dot = std::strrchr(out, '.');
  if (dot)
    *dot = '\0';
}

std::int32_t lesson_sort_number(const char *filename) {
  if (!filename)
    return 9999;
  const char *p = filename;
  if (*p == '#')
    ++p;
  if (*p < '0' || *p > '9')
    return 9999;
  std::int32_t val = 0;
  while (*p >= '0' && *p <= '9') {
    val = val * 10 + (*p - '0');
    ++p;
  }
  return val;
}

// NR2003.exe 004875E0 / 0056FAE0: launch selected lesson\*.rpy via command 0 (0x00C6A3B4).
Word __fastcall lessons_launch_selected_004875e0(void *, void *) {
  const std::int32_t idx = lessons_state.selected_idx;
  if (idx < 0 || idx >= lessons_state.count)
    return 0u;
  if (task_update_available_005f8da0(arena_cell(0x00c6a3b4u))) {
    auto *const payload = arena_cell(0x00c67890u);
    std::memset(payload, 0, 0x608u);
    // NR2003.exe 0056FAE0 (0056FB00..0056FB56):
    // +0x000 (00C67890): track name (arg2), +0x100 (00C67990): filename (arg1),
    // +0x200 (00C67A90): directory (arg3),  +0x604 (00C67E94): lesson flag = 1 (arg4).
    copy_cstr(reinterpret_cast<char *>(payload), 0x100u,
              lessons_state.tracks[idx]);
    copy_cstr(reinterpret_cast<char *>(payload + 0x100u), 0x100u,
              lessons_state.files[idx]);
    char dir_buf[256] = {};
    const char *const home = file_home_directory_005cfd1a();
    if (home && home[0] != '\0')
      format_006c4f81(dir_buf, "%s\\lesson", home);
    else
      copy_cstr(dir_buf, sizeof(dir_buf), "lesson");
    copy_cstr(reinterpret_cast<char *>(payload + 0x200u), 0x100u, dir_buf);
    field<Word>(arena_cell(0x00c67e94u), 0) = 1u;
    field<std::uint8_t>(arena_cell(0x00b71de8u)) = 0u;
    lessons_state.launching = 1u;
    submit_task_update_005f8e20(arena_cell(0x00c6a3b4u));
  }
  return 1u;
}

// NR2003.exe 004875C0: push driving_school.win (0x00971DB8) once replay load completes.
Word __fastcall lessons_on_tick_004875c0(void *, void *) {
  if (lessons_state.launching != 0u &&
      field<std::uint8_t>(arena_cell(0x00b71de8u)) == 1u) {
    lessons_state.launching = 0u;
    if (game_background_phase_0055a5a0() == 1)
      push_screen_view_005fb3b0(arena_cell(0x00971db8u));
  }
  return 0u;
}

void __fastcall lessons_tbl_click_00487e30(void *, void *, std::int32_t row) {
  if (row < 0 || row >= lessons_state.count)
    return;
  lessons_state.selected_idx = row;
  if (lessons_state.tbl_lessons)
    menus::set_column_control_selection_00608ba0(lessons_state.tbl_lessons,
                                                 nullptr, row, -1, 0u);
}

void __fastcall lessons_tbl_dblclick_004875e0(void *self, void *,
                                              std::int32_t row) {
  lessons_tbl_click_00487e30(self, nullptr, row);
  lessons_launch_selected_004875e0(self, nullptr);
}

// ============================================================================
// Multiplayer Screen (multi.win, 008CD6C0, stock vtable 006F0FC8)
// Implemented in src/menus/multiplayer_screen.inc.
// ============================================================================

// NR2003.exe 00487420 / 00487760: Lessons onOpen (enumerate lesson\*.rpy into tblLessons).
Word __fastcall lessons_on_open_00487420(void *self, void *) {
  std::memset(&lessons_state, 0, sizeof(lessons_state));
  lessons_state.selected_idx = -1;
  if (void *const resource = field<void *>(self, 0x20)) {
    find_widget_by_kind(resource, &lessons_state.tbl_lessons, "tblLessons",
                        0x13u);
    if (lessons_state.tbl_lessons) {
      while (menus::column_control_row_count_006090a0(
                 lessons_state.tbl_lessons, nullptr) > 0) {
        menus::remove_column_control_row_00608f80(lessons_state.tbl_lessons,
                                                  nullptr, 0);
      }

      char dir_path[512] = {};
      char search_path[512] = {};
      const char *const home = file_home_directory_005cfd1a();
      if (home && home[0] != '\0') {
        format_006c4f81(dir_path, "%s\\lesson", home);
        format_006c4f81(search_path, "%s\\lesson\\*.rpy", home);
      } else {
        copy_cstr(dir_path, sizeof(dir_path), "lesson");
        copy_cstr(search_path, sizeof(search_path), "lesson\\*.rpy");
      }

      WIN32_FIND_DATAA fd{};
      HANDLE h = ::FindFirstFileA(search_path, &fd);
      if (h != INVALID_HANDLE_VALUE) {
        do {
          if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
            continue;
          if (lessons_state.count >= 64)
            break;
          const std::int32_t slot = lessons_state.count++;
          copy_cstr(lessons_state.files[slot], 128, fd.cFileName);
          char full_path[512] = {};
          format_006c4f81(full_path, "%s\\%s", dir_path, fd.cFileName);
          read_lesson_track_name(full_path, lessons_state.tracks[slot], 64);
        } while (::FindNextFileA(h, &fd));
        ::FindClose(h);
      }

      // Sort lessons by leading number (#1..#9, 10..), then alphabetically.
      for (std::int32_t i = 0; i < lessons_state.count; ++i) {
        for (std::int32_t j = i + 1; j < lessons_state.count; ++j) {
          const std::int32_t ni = lesson_sort_number(lessons_state.files[i]);
          const std::int32_t nj = lesson_sort_number(lessons_state.files[j]);
          if (nj < ni ||
              (nj == ni && compare_strings_006c6530(lessons_state.files[j],
                                                    lessons_state.files[i]) <
                               0)) {
            char tmp[128];
            std::memcpy(tmp, lessons_state.files[i], sizeof(tmp));
            std::memcpy(lessons_state.files[i], lessons_state.files[j],
                        sizeof(tmp));
            std::memcpy(lessons_state.files[j], tmp, sizeof(tmp));
            char ttmp[64];
            std::memcpy(ttmp, lessons_state.tracks[i], sizeof(ttmp));
            std::memcpy(lessons_state.tracks[i], lessons_state.tracks[j],
                        sizeof(ttmp));
            std::memcpy(lessons_state.tracks[j], ttmp, sizeof(ttmp));
          }
        }
      }

      for (std::int32_t i = 0; i < lessons_state.count; ++i) {
        const std::int32_t row = menus::column_control_row_count_006090a0(
            lessons_state.tbl_lessons, nullptr);
        menus::append_column_control_row_00608f60(lessons_state.tbl_lessons,
                                                  nullptr);
        char title[128] = {};
        format_lesson_title(lessons_state.files[i], title, sizeof(title));
        menus::set_column_byte_text_default_00608ea0(
            lessons_state.tbl_lessons, nullptr, row, 0,
            reinterpret_cast<const std::uint8_t *>(title));
      }
      if (lessons_state.count > 0) {
        lessons_state.selected_idx = 0;
        menus::set_column_control_selection_00608ba0(lessons_state.tbl_lessons,
                                                     nullptr, 0, -1, 0u);
      }
    }
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}

// ============================================================================
// Driving Screen (driving.win, 008B8F40, stock vtable 006F0480)
// ============================================================================

// NR2003.exe 004C0AB0 / 004C0B80 / 0047C6E1..0047C75A: 3D driving viewport
// bound to gfxFullHires (kind 0x0B empty-sprite portal).
struct DrivingViewport3D {
  const void *const *vtable;
  void *camera;
  void *mirror_camera;
  void *fallback_scene;
  void *fallback_light;
  void *fallback_car_3do;
  float cam_angle;
  std::int32_t last_tick;
  std::uint64_t last_tsc;
  std::int32_t cam_mode;      // Stock NR2003 camera kind (1=Cockpit, 4=Chase, 5=FarChase, 8=RearChase, 10..15=make_a.cam, 16=Chopper, 17/18=PitLane1/2, 19/20/21=TV1/TV2/Blimp)
  std::int32_t focus_car_idx; // -1 = player car, 0..47 = explicit car slot
  float chopper_pos[3];
  float chopper_vel[3];
  bool chopper_valid;
};

struct DrivingState {
  void *gfx_full_hires;
  void *grp_esc_box;
  void *esc_lines[6];
  void *fbox_groups[9]; // f1, f2, f3, f4, f5, f6, f7, f8, f10
  void *blackbox_bot;
  void *gear_speed_group;   // Stock [esi + 0x9B]: gearSpeedGroup
  void *cockpit_gear_pos;   // Stock [esi + 0x9F]: CockpitGearPos
  void *f10_gear_pos;       // Stock [esi + 0xA3]: F10GearPos
  void *gear_bg;            // Stock [esi + 0xA7]: gearbg
  void *lbl_gear;
  void *lbl_speed;
  void *lbl_speed_unit;
  void *flg_widgets[9]; // 004739DD..00473A9B: checkered, white, green, yellow, red, blue, debris, crossed, black
  void *grp_spcc_output;
  void *lbl_spcc_output;
  void *grp_help_dialog;    // Stock [esi + 0x121]: grpHelpDialog
  void *help_sp_labels[2];  // Stock [esi + 0x135, 0x139]: lblPause, defPause
  void *help_mp_labels[10]; // Stock [esi + 0x125..0x151]: MP-only help labels
  std::int32_t active_fbox;
  std::uint8_t esc_visible;
  std::uint8_t esc_paused_by_us;     // Stock [esi + 0x90]: ESC menu paused singleplayer session
  std::uint8_t reopen_esc_on_return; // Keep ESC menu open & paused on return from Options/Replay
  std::uint8_t help_visible;         // Stock [esi + 0x155]: grpHelpDialog visible
  std::uint8_t help_paused_by_us;    // Stock [esi + 0x91]: Help dialog paused singleplayer session
  std::uint32_t tick_counter;
  std::uint32_t help_closed_on_tick;
  DrivingViewport3D viewport;
};

DrivingState driving_state = {};

void driving_viewport_cleanup_004c0af0(DrivingViewport3D *vp) {
  if (!vp)
    return;
  if (vp->fallback_car_3do) {
    if (vp->fallback_scene) {
      auto *const svtbl = field<void *const *>(vp->fallback_scene, 0);
      if (svtbl && svtbl[0x44 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            svtbl[0x44 / 4])(vp->fallback_scene, nullptr, vp->fallback_car_3do);
    }
    com_release(vp->fallback_car_3do);
    vp->fallback_car_3do = nullptr;
  }
  if (vp->fallback_light) {
    if (vp->fallback_scene) {
      auto *const svtbl = field<void *const *>(vp->fallback_scene, 0);
      if (svtbl && svtbl[0x3c / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            svtbl[0x3c / 4])(vp->fallback_scene, nullptr, vp->fallback_light);
    }
    com_release(vp->fallback_light);
    vp->fallback_light = nullptr;
  }
  if (vp->fallback_scene) {
    com_release(vp->fallback_scene);
    vp->fallback_scene = nullptr;
  }
  if (vp->mirror_camera) {
    com_release(vp->mirror_camera);
    vp->mirror_camera = nullptr;
  }
  if (vp->camera) {
    com_release(vp->camera);
    vp->camera = nullptr;
  }
}

void *__fastcall driving_viewport_dtor(DrivingViewport3D *vp, void *,
                                       Word flags) {
  driving_viewport_cleanup_004c0af0(vp);
  if ((flags & 1u) != 0 && vp)
    ::_memFree(vp);
  return vp;
}

std::uint32_t cam_float_bits(float v) {
  std::uint32_t bits = 0u;
  std::memcpy(&bits, &v, sizeof(bits));
  return bits;
}

float cam_clamp_fov_rad(float fov_rad) {
  constexpr float kDeg2Rad = 0.017453292f;
  if (!(fov_rad > 0.001f))
    return 78.0f * kDeg2Rad;
  const float min_fov = 0.25f * kDeg2Rad;
  const float max_fov = 110.0f * kDeg2Rad;
  if (fov_rad < min_fov)
    return min_fov;
  if (fov_rad > max_fov)
    return max_fov;
  return fov_rad;
}

void cam_fill_quat_from_euler(StockCameraPose *out, float yaw, float pitch,
                              float roll) {
  out->yaw = yaw;
  out->pitch = pitch;
  out->roll = roll;
  float q[4] = {0.0f, 0.0f, 0.0f, 1.0f};
  build_track_quaternion_005f7200(q, cam_float_bits(yaw), cam_float_bits(pitch),
                                  cam_float_bits(roll));
  out->qx = q[0];
  out->qy = q[1];
  out->qz = q[2];
  out->qw = q[3];
}

void cam_fill_composed_euler(StockCameraPose *out, const float car_basis[9],
                             float rel_yaw, float rel_pitch, float rel_roll) {
  float local_rot[9] = {};
  float composed[9] = {};
  build_replay_basis_005f6f20(local_rot, rel_yaw, rel_pitch, rel_roll);
  compose_replay_basis_005f6b50(composed, car_basis, local_rot);
  float yaw = 0.0f, pitch = 0.0f, roll = 0.0f;
  extract_track_frame_angles_005f74c0(&yaw, &pitch, &roll, composed);
  cam_fill_quat_from_euler(out, yaw, pitch, roll);
}

void cam_aim_delta(const float delta[3], float &yaw, float &pitch) {
  yaw = std::atan2(delta[1], delta[0]);
  const float horiz = std::sqrt(delta[0] * delta[0] + delta[1] * delta[1]);
  pitch = std::atan2(-delta[2], horiz);
}

float cam_signed_track_dist(float from, float to) {
  const float track_len = field<float>(arena_cell(0x00bad918u), 0);
  const float wrap_lo = field<float>(arena_cell(0x00ba7218u), 0);
  const float wrap_hi = field<float>(arena_cell(0x00bad934u), 0);
  float d = to - from;
  if (track_len > 1.0f) {
    if (d < wrap_lo)
      d += track_len;
    else if (d > wrap_hi)
      d -= track_len;
  }
  return d;
}

float cam_forward_marker_dist(float position, float boundary, float track_len) {
  float d = boundary - position;
  if (track_len > 1.0f) {
    int guard = 0;
    while (d < 0.0f && guard++ < 8)
      d += track_len;
  }
  return d;
}

// Stock NR2003.exe 00569A60: select active trackside marker in CameraMarkerBank.
std::int32_t cam_select_marker_00569a60(std::uint8_t *bank,
                                        float track_pos) {
  const std::int32_t count = field<std::int32_t>(bank, 0);
  if (count <= 1 || count >= 64)
    return 0;
  const float track_len = field<float>(arena_cell(0x00bad918u), 0);
  std::uint8_t *marker = bank + 4;
  for (std::int32_t i = 0; i < count; ++i, marker += 0x39) {
    std::uint8_t *next_marker = bank + 4 + 0x39 * ((i + 1) % count);
    const float next_boundary =
        field<float>(next_marker, 0x0c) + field<float>(next_marker, 0x00);
    const float boundary =
        field<float>(marker, 0x0c) + field<float>(marker, 0x00);
    const float d_cur =
        cam_forward_marker_dist(boundary, track_pos, track_len);
    if (cam_forward_marker_dist(next_boundary, track_pos, track_len) > d_cur)
      return i;
  }
  return 0;
}

// Stock NR2003.exe 0056A000 (rebuild_fixed_camera): Pit Lane 1 (0) / Pit Lane 2 (1)
// from fixed_cameras at 0x00C57378 (stride 0x24, loaded from track .cam MACT).
void cam_fill_pit_lane_0056a000(StockCameraPose *out, unsigned pit_index,
                                bool used_fallback) {
  std::uint8_t *const preset =
      arena_cell(0x00c57378u) + 0x24u * (pit_index & 1u);
  out->x = field<float>(preset, 0x00);
  out->y = field<float>(preset, 0x04);
  out->z = field<float>(preset, 0x08);
  if (out->x == 0.0f && out->y == 0.0f && out->z == 0.0f)
    out->z = 4.0f;
  const float yaw = field<float>(preset, 0x0c);
  const float pitch = field<float>(preset, 0x10);
  const float roll = field<float>(preset, 0x14);
  cam_fill_quat_from_euler(out, yaw, pitch, roll);
  out->fov_rad = cam_clamp_fov_rad(field<float>(preset, 0x18));
  out->shift_x = field<float>(preset, 0x1c);
  out->shift_y = field<float>(preset, 0x20);
  out->near_plane = 0.5f;
  out->is_cockpit = false;
  out->used_pit_fallback = used_fallback;
  out->resolved_car_idx = -1;
}

// Stock NR2003.exe camera evaluator (00567E10 / 00569B10 / 0056A052 / 0056A5BE).
bool evaluate_stock_camera_pose_impl(std::int32_t stock_kind,
                                     std::int32_t focus_car_idx,
                                     bool replay_active,
                                     StockCameraPose *out_pose,
                                     float *chopper_pos_xyz,
                                     float *chopper_vel_xyz,
                                     bool *chopper_valid, float dt_sec) {
  if (!out_pose)
    return false;
  std::memset(out_pose, 0, sizeof(*out_pose));
  constexpr float kDeg2Rad = 0.017453292f;
  out_pose->qw = 1.0f;
  out_pose->fov_rad = 78.0f * kDeg2Rad;
  out_pose->near_plane = 0.5f;
  out_pose->resolved_car_idx = -1;

  // Fixed Pit Lane 1 (17) / Pit Lane 2 (18) never require a spawned car.
  if (stock_kind == 17 || stock_kind == 18) {
    cam_fill_pit_lane_0056a000(out_pose, static_cast<unsigned>(stock_kind - 17),
                               false);
    return true;
  }

  std::int32_t player_slot = selected_server_model_0055ab00();
  if (player_slot < 0 || player_slot >= 48)
    player_slot = 0;
  const std::int32_t target_slot =
      (focus_car_idx >= 0 && focus_car_idx < 48) ? focus_car_idx : player_slot;

  float car_pos[3] = {0.0f, 0.0f, 0.0f};
  float car_basis[9] = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f};
  float car_yaw = 0.0f, car_pitch = 0.0f, car_roll = 0.0f;
  float car_dlong = 0.0f;
  float track_z = 0.0f;
  float car_vel[3] = {0.0f, 0.0f, 0.0f};
  std::uint8_t *model =
      replay_active
          ? reinterpret_cast<std::uint8_t *>(network::recorded_model_at_005aa360(
                static_cast<std::uint32_t>(target_slot)))
          : server_model_interface_00562f70(
                static_cast<std::uint32_t>(target_slot));
  std::uint8_t *pos_state = model ? field<std::uint8_t *>(model, 0x5ae) : nullptr;

  bool have_car = false;
  {
    float interp_quat[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    float interp_d = 0.0f;
    if (sample_interpolated_car_pose_0055bfd0(
            static_cast<std::uint32_t>(target_slot), car_pos, car_vel,
            interp_quat, &car_dlong, &interp_d, &track_z)) {
      write_track_quaternion_matrix_005f6e40(car_basis, interp_quat);
      extract_track_frame_angles_005f74c0(&car_yaw, &car_pitch, &car_roll,
                                          car_basis);
      have_car = true;
    }
  }
  if (!have_car && !replay_active && target_slot == player_slot &&
      field<std::uint8_t>(arena_cell(0x00bf6e04u), 0) != 0u) {
    const float x = field<float>(arena_cell(0x00bf6d40u), 0);
    const float y = field<float>(arena_cell(0x00bf6d48u), 0);
    const float z = field<float>(arena_cell(0x00bf6d50u), 0);
    if (x != 0.0f || y != 0.0f || z != 0.0f) {
      car_pos[0] = x;
      car_pos[1] = y;
      car_pos[2] = z;
      write_track_quaternion_matrix_005f6e40(car_basis,
                                             arena_cell(0x00bf6d58u));
      extract_track_frame_angles_005f74c0(&car_yaw, &car_pitch, &car_roll,
                                          car_basis);
      if (pos_state) {
        car_dlong = field<float>(pos_state, 0x3c);
        track_z = field<float>(pos_state, 0x20);
        car_vel[0] = field<float>(pos_state, 0x0c);
        car_vel[1] = field<float>(pos_state, 0x10);
        car_vel[2] = field<float>(pos_state, 0x14);
      } else {
        track_z = z;
      }
      have_car = true;
    }
  }
  if (!have_car && model && field<std::uint32_t>(model, 4) != 0u &&
      (!replay_active || field<std::uint8_t>(model, 0x59a) != 0u) &&
      pos_state) {
    const float x = field<float>(pos_state, 0x00);
    const float y = field<float>(pos_state, 0x04);
    const float z = field<float>(pos_state, 0x08);
    if (x != 0.0f || y != 0.0f || z != 0.0f) {
      car_pos[0] = x;
      car_pos[1] = y;
      car_pos[2] = z;
      car_yaw = field<float>(model, 0x1530);
      car_pitch = field<float>(model, 0x1534);
      car_roll = field<float>(model, 0x1538);
      car_dlong = field<float>(pos_state, 0x3c);
      track_z = field<float>(pos_state, 0x20);
      car_vel[0] = field<float>(pos_state, 0x0c);
      car_vel[1] = field<float>(pos_state, 0x10);
      car_vel[2] = field<float>(pos_state, 0x14);
      const float *const mat = reinterpret_cast<const float *>(pos_state + 0x58);
      if (mat[0] != 0.0f || mat[3] != 0.0f || mat[6] != 0.0f) {
        std::memcpy(car_basis, mat, sizeof(car_basis));
      } else {
        build_replay_basis_005f6f20(car_basis, car_yaw, car_pitch, car_roll);
      }
      have_car = true;
    }
  }

  // Stock NR2003.exe 00569B10 (lines 1257-1263): when focused car is not yet
  // spawned on track, default to Pit Lane 1 without jumping to car 0.
  if (!have_car) {
    cam_fill_pit_lane_0056a000(out_pose, 0u, true);
    return true;
  }

  out_pose->resolved_car_idx = target_slot;

  auto place_local = [&](const float local[3], float world[3]) {
    menus::transform_audio_voice_vector_005f6d20(world, car_basis, local);
    world[0] += car_pos[0];
    world[1] += car_pos[1];
    world[2] += car_pos[2];
  };

  switch (stock_kind) {
  case 1:
  case 2:
  case 3: { // Cockpit (00569BAC: model+0x153c..1544 + (0.1, 0.0, 0.1))
    float local[3] = {-0.25f, 0.35f, 0.85f};
    float rel_pitch = 0.0f;
    float rel_roll = 0.0f;
    float interp_hpos[3] = {0.0f, 0.0f, 0.0f};
    float interp_hp = 0.0f, interp_hr = 0.0f, interp_bp = 0.0f, interp_br = 0.0f;
    if (sample_interpolated_car_anim_0055bfd0(
            static_cast<std::uint32_t>(target_slot), nullptr, nullptr, nullptr,
            nullptr, interp_hpos, &interp_hp, &interp_hr, &interp_bp,
            &interp_br) &&
        (interp_hpos[0] != 0.0f || interp_hpos[1] != 0.0f ||
         interp_hpos[2] != 0.0f)) {
      local[0] = interp_hpos[0] + 0.1f;
      local[1] = interp_hpos[1];
      local[2] = interp_hpos[2] + 0.1f;
      if (interp_hp != 0.0f || interp_hr != 0.0f) {
        rel_pitch = interp_hp - interp_bp;
        rel_roll = interp_hr - interp_br;
      }
    } else if (model) {
      const float hx = field<float>(model, 0x153c);
      const float hy = field<float>(model, 0x1540);
      const float hz = field<float>(model, 0x1544);
      if (hx != 0.0f || hy != 0.0f || hz != 0.0f) {
        local[0] = hx + 0.1f;
        local[1] = hy;
        local[2] = hz + 0.1f;
        const float hp = field<float>(model, 0x154c);
        const float hr = field<float>(model, 0x1550);
        if (hp != 0.0f || hr != 0.0f) {
          rel_pitch = hp - field<float>(model, 0x1534);
          rel_roll = hr - field<float>(model, 0x1538);
        }
      }
    }
    float world[3] = {};
    place_local(local, world);
    out_pose->x = world[0];
    out_pose->y = world[1];
    out_pose->z = world[2];
    cam_fill_composed_euler(out_pose, car_basis, 0.0f, rel_pitch, rel_roll);
    float cockpit_fov = options_profile_read<float>(0x008953e0u, 78.0f);
    if (cockpit_fov < 45.0f || cockpit_fov > 95.0f)
      cockpit_fov = 78.0f;
    out_pose->fov_rad = cam_clamp_fov_rad(cockpit_fov * kDeg2Rad);
    out_pose->near_plane = 0.2f;
    out_pose->is_cockpit = true;
    break;
  }
  case 4:
  case 6:
  case 8: { // Chase (4/6: wide_camera 0x00C5C190) / Rear Chase (8: high_camera 0x00C5C168)
    std::uint8_t *const preset =
        arena_cell(stock_kind == 8 ? 0x00c5c168u : 0x00c5c190u);
    float px = field<float>(preset, 0x00);
    float py = field<float>(preset, 0x04);
    float pz = field<float>(preset, 0x08);
    float pyaw = field<float>(preset, 0x0c);
    float ppitch = field<float>(preset, 0x10);
    float proll = field<float>(preset, 0x14);
    float pheight = field<float>(preset, 0x18);
    float pfov = field<float>(preset, 0x1c);
    if (px == 0.0f && pheight == 0.0f) {
      px = (stock_kind == 8) ? 5.0f : -6.0f;
      py = 0.0f;
      pz = 0.0f;
      pyaw = (stock_kind == 8) ? -3.14159265f : 0.0f;
      ppitch = (stock_kind == 8) ? 0.24f : 0.18f;
      proll = 0.0f;
      pheight = 2.25f;
      pfov = 1.3613568f;
    }
    const float local[3] = {px, py, 0.0f};
    float world[3] = {};
    place_local(local, world);
    world[2] = pheight + pz + track_z;
    if (world[2] < track_z + 1.0f)
      world[2] = track_z + 1.0f;
    out_pose->x = world[0];
    out_pose->y = world[1];
    out_pose->z = world[2];
    cam_fill_quat_from_euler(out_pose, car_yaw + pyaw, ppitch, proll);
    out_pose->fov_rad = cam_clamp_fov_rad(pfov);
    out_pose->shift_x = field<float>(preset, 0x20);
    out_pose->shift_y = field<float>(preset, 0x24);
    out_pose->near_plane = 0.4f;
    break;
  }
  case 5:
  case 7: { // Far Chase (offset_camera 0x00C5856C)
    std::uint8_t *const preset = arena_cell(0x00c5856cu);
    float px = field<float>(preset, 0x00);
    float py = field<float>(preset, 0x04);
    float pheight = field<float>(preset, 0x18);
    float pyaw = field<float>(preset, 0x0c);
    float ppitch = field<float>(preset, 0x10);
    float proll = field<float>(preset, 0x14);
    float pfov = field<float>(preset, 0x1c);
    if (px == 0.0f && pheight == 0.0f) {
      px = -9.0f;
      py = 0.0f;
      pheight = 4.0f;
      pyaw = 0.0f;
      ppitch = 0.1995f;
      proll = 0.0f;
      pfov = 1.3613568f;
    }
    const float local[3] = {px, py, pheight};
    float world[3] = {};
    place_local(local, world);
    if (world[2] < track_z + 1.0f)
      world[2] = track_z + 1.0f;
    out_pose->x = world[0];
    out_pose->y = world[1];
    out_pose->z = world[2];
    cam_fill_composed_euler(out_pose, car_basis, pyaw, ppitch, proll);
    out_pose->fov_rad = cam_clamp_fov_rad(pfov);
    out_pose->shift_x = field<float>(preset, 0x20);
    out_pose->shift_y = field<float>(preset, 0x24);
    out_pose->near_plane = 0.4f;
    break;
  }
  case 10:
  case 11:
  case 12:
  case 13:
  case 14:
  case 15: { // Car-mounted cameras from make_a.cam (grid_cameras 0x00C57450, stride 0x24)
    std::uint32_t row = model ? field<std::uint32_t>(model, 0x596) : 1u;
    std::uint32_t col = model ? field<std::uint32_t>(model, 0x592) : 0u;
    if (row >= 5u)
      row = 1u;
    if (col >= 4u)
      col = 0u;
    const std::uint32_t slot = static_cast<std::uint32_t>(stock_kind - 10);
    const std::uint32_t index = (col + row * 4u) * 6u + slot;
    std::uint8_t *preset = arena_cell(0x00c57450u) + 0x24u * index;
    // Fallback to Cup make_a (row 1, col 0) if this slot is unpopulated.
    if (field<float>(preset, 0x00) == 0.0f &&
        field<float>(preset, 0x04) == 0.0f &&
        field<float>(preset, 0x08) == 0.0f) {
      preset = arena_cell(0x00c57450u) + 0x24u * (4u * 6u + slot);
    }
    const float local[3] = {field<float>(preset, 0x00),
                            field<float>(preset, 0x04),
                            field<float>(preset, 0x08)};
    float world[3] = {};
    place_local(local, world);
    out_pose->x = world[0];
    out_pose->y = world[1];
    out_pose->z = world[2];
    cam_fill_composed_euler(out_pose, car_basis, field<float>(preset, 0x0c),
                            field<float>(preset, 0x10),
                            field<float>(preset, 0x14));
    out_pose->fov_rad = cam_clamp_fov_rad(field<float>(preset, 0x18));
    out_pose->shift_x = field<float>(preset, 0x1c);
    out_pose->shift_y = field<float>(preset, 0x20);
    out_pose->near_plane = 0.2f;
    break;
  }
  case 16: { // Chopper (0056A052: chase_camera altitude at 0x00C5C1B8)
    std::uint8_t *const settings = arena_cell(0x00c5c1b8u);
    float alt = field<float>(settings, 0x00);
    if (alt < 10.0f)
      alt = 100.0f;
    float cpos[3] = {car_pos[0] + 17.67767f, car_pos[1] + 17.67767f,
                     track_z + alt};
    float cvel[3] = {car_vel[0], car_vel[1], 0.0f};
    if (chopper_pos_xyz && chopper_vel_xyz && chopper_valid) {
      if (*chopper_valid) {
        cpos[0] = chopper_pos_xyz[0];
        cpos[1] = chopper_pos_xyz[1];
        cpos[2] = chopper_pos_xyz[2];
        cvel[0] = chopper_vel_xyz[0];
        cvel[1] = chopper_vel_xyz[1];
        cvel[2] = chopper_vel_xyz[2];
      }
      float dx = cpos[0] - car_pos[0];
      float dy = cpos[1] - car_pos[1];
      float hdelta = cpos[2] - track_z;
      const float radial = dx * dx + dy * dy;
      float desired_x = 0.0f, desired_y = 0.0f;
      if (!*chopper_valid || radial > 62500.0f || hdelta < alt * 0.5f ||
          hdelta > alt * 1.5f) {
        cpos[0] = car_pos[0] + 17.67767f;
        cpos[1] = car_pos[1] + 17.67767f;
        cpos[2] = track_z + alt;
        hdelta = alt;
        cvel[0] = car_vel[0];
        cvel[1] = car_vel[1];
        cvel[2] = 0.0f;
        desired_x = cvel[0];
        desired_y = cvel[1];
        *chopper_valid = true;
      } else if (radial > 625.0f) {
        float gain = (radial - 625.0f) * (275.0f / 61875.0f);
        if (radial > 0.01f)
          gain = -gain / std::sqrt(radial);
        if (std::fabs(dx) < 25.0f)
          dx = 0.0f;
        if (std::fabs(dy) < 25.0f)
          dy = 0.0f;
        desired_x = gain * dx;
        desired_y = gain * dy;
      }
      const float desired_z = alt - hdelta;
      float acc[3] = {desired_x - cvel[0], desired_y - cvel[1],
                      desired_z - cvel[2]};
      const float alen =
          std::sqrt(acc[0] * acc[0] + acc[1] * acc[1] + acc[2] * acc[2]);
      constexpr float kMaxAcc = 78.4f;
      if (alen > kMaxAcc && alen > 0.001f) {
        const float s = kMaxAcc / alen;
        acc[0] *= s;
        acc[1] *= s;
        acc[2] *= s;
      }
      const float step =
          (dt_sec > 0.0f && dt_sec < 0.25f) ? dt_sec : (1.0f / 60.0f);
      for (int i = 0; i < 3; ++i) {
        cvel[i] += acc[i] * step;
        cpos[i] += cvel[i] * step;
        chopper_pos_xyz[i] = cpos[i];
        chopper_vel_xyz[i] = cvel[i];
      }
    }
    const float delta[3] = {car_pos[0] - cpos[0], car_pos[1] - cpos[1],
                            car_pos[2] - cpos[2]};
    float yaw = 0.0f, pitch = 0.0f;
    cam_aim_delta(delta, yaw, pitch);
    out_pose->x = cpos[0];
    out_pose->y = cpos[1];
    out_pose->z = cpos[2];
    cam_fill_quat_from_euler(out_pose, yaw, pitch, 0.0f);
    out_pose->fov_rad = cam_clamp_fov_rad(field<float>(settings, 0x04));
    out_pose->shift_x = field<float>(settings, 0x08);
    out_pose->shift_y = field<float>(settings, 0x0c);
    out_pose->near_plane = 10.0f;
    break;
  }
  case 19:
  case 20:
  case 21:
  default: { // TV1 (19), TV2 (20), Blimp (21) from CameraMarkerBank[0..2] @ 0x00C585A0
    const unsigned bank_idx =
        (stock_kind >= 19 && stock_kind <= 21)
            ? static_cast<unsigned>(stock_kind - 19)
            : 0u;
    std::uint8_t *const bank =
        arena_cell(0x00c585a0u) + 0xe44u * bank_idx;
    const std::int32_t count = field<std::int32_t>(bank, 0);
    if (count <= 0 || count >= 64) {
      cam_fill_pit_lane_0056a000(out_pose, 0u, false);
      out_pose->resolved_car_idx = target_slot;
      break;
    }
    const std::int32_t sel_idx = cam_select_marker_00569a60(bank, car_dlong);
    std::uint8_t *const marker = bank + 4 + 0x39 * sel_idx;
    const float mdlong = field<float>(marker, 0x00);
    const float mdlat = field<float>(marker, 0x04);
    const float mdz = field<float>(marker, 0x08);
    float wx = 0.0f, wy = 0.0f, wz = 0.0f, scratch = 0.0f;
    nr::physics::calculate_track_coordinates_005150fa(
        &wx, &wy, &wz, &scratch, &scratch, &scratch, &scratch, &scratch,
        &scratch, &scratch, &scratch, mdlong, mdlat, 0u);
    wz += mdz;
    out_pose->x = wx;
    out_pose->y = wy;
    out_pose->z = wz;
    const std::uint32_t marker_mode = field<std::uint32_t>(marker, 0x10);
    if (marker_mode == 1u) {
      cam_fill_quat_from_euler(out_pose, field<float>(marker, 0x20),
                               field<float>(marker, 0x24),
                               field<float>(marker, 0x28));
      out_pose->fov_rad = cam_clamp_fov_rad(field<float>(marker, 0x2c));
      out_pose->shift_x = field<float>(marker, 0x30);
      out_pose->shift_y = field<float>(marker, 0x34);
    } else {
      const float delta[3] = {car_pos[0] - wx, car_pos[1] - wy,
                              car_pos[2] - wz};
      float yaw = 0.0f, pitch = 0.0f;
      cam_aim_delta(delta, yaw, pitch);
      cam_fill_quat_from_euler(out_pose, yaw, pitch, 0.0f);
      if (marker_mode == 2u) {
        out_pose->fov_rad = cam_clamp_fov_rad(field<float>(marker, 0x2c));
      } else {
        const std::int32_t next_idx = (sel_idx + 1) % count;
        std::uint8_t *const next_marker = bank + 4 + 0x39 * next_idx;
        const float dist_to_cam = cam_signed_track_dist(car_dlong, mdlong);
        float fraction = 0.0f;
        std::size_t zoom_off = 0x14u;
        if (dist_to_cam > 0.0f) {
          const float span = field<float>(marker, 0x0c);
          fraction = (std::fabs(span) > 1e-4f)
                         ? -((-span - dist_to_cam) / span)
                         : 0.0f;
          zoom_off = 0x14u;
        } else {
          const float end_pos = field<float>(next_marker, 0x00) +
                                field<float>(next_marker, 0x0c);
          const float span = cam_signed_track_dist(mdlong, end_pos);
          fraction =
              (std::fabs(span) > 1e-4f)
                  ? ((span - cam_signed_track_dist(car_dlong, end_pos)) / span)
                  : 0.0f;
          zoom_off = 0x18u;
        }
        const float d3 = std::sqrt(delta[0] * delta[0] + delta[1] * delta[1] +
                                   delta[2] * delta[2]);
        const float base_fov = std::atan2(2.0f, d3 > 0.1f ? d3 : 0.1f);
        const float z0 = field<float>(marker, zoom_off);
        const float z1 = field<float>(marker, zoom_off + 4u);
        const float zoom = (z1 - z0) * fraction + z0;
        const float fov =
            (std::fabs(zoom) > 1e-4f) ? (base_fov / zoom) : 1.3613568f;
        out_pose->fov_rad = cam_clamp_fov_rad(fov);
      }
      out_pose->shift_x = 0.0f;
      out_pose->shift_y = 0.0f;
    }
    out_pose->near_plane = 0.5f;
    break;
  }
  }
  return true;
}

void apply_camera_orientation(void *camera, void *const *cvtbl, float qw,
                              float qx, float qy, float qz, float yaw,
                              float pitch, float roll) {
  if (!camera || !cvtbl)
    return;
  // Stock NR2003.exe 00587E49..00587E6D: set quaternion via vtable[+0x10]
  // (scalar w, x, y, z) so both D3D8 and OpenGL/rendserv renderers apply it.
  if (cvtbl[0x10 / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t,
                                        std::uint32_t, std::uint32_t,
                                        std::uint32_t)>(cvtbl[0x10 / 4])(
        camera, nullptr, cam_float_bits(qw), cam_float_bits(qx),
        cam_float_bits(qy), cam_float_bits(qz));
  } else if (cvtbl[0x0c / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
        cvtbl[0x0c / 4])(camera, nullptr, yaw, pitch, roll);
  }
}

// NR2003.exe 004C0B80: gfxFullHires draw callback (ret 0x0c).
// Renders the live loaded track 3D scene (0x00C5B2F0) using stock camera pose
// evaluation (00569B10 / 00587D20), or falls back to the player's car 3D scene.
void __fastcall driving_viewport_render_004c0b80(
    DrivingViewport3D *vp, void *, const std::int32_t *origin,
    const std::int32_t *portal_rect, void *) {
  if (!vp || !vp->camera || !origin || !portal_rect)
    return;
  std::int32_t vx = origin[0] + portal_rect[0];
  std::int32_t vy = origin[1] + portal_rect[1];
  std::int32_t vw = (portal_rect[2] - portal_rect[0]) + 1;
  std::int32_t vh = (portal_rect[3] - portal_rect[1]) + 1;
  if (vw <= 0 || vh <= 0)
    return;

  // Stock NR2003.exe 004C0C44..004C0C6C & 00587D7B..00587ED4:
  // Expand full-screen 3D driving/replay viewports past the 4:3 menu letterbox
  // to the full widescreen renderer surface and apply Hor+ FOV scaling.
  bool widescreen_expanded = false;
  if (origin[0] == 0 && portal_rect[0] == 0) {
    if (void *const surface = menus::get_renderer_surface_005d35f0()) {
      auto *const srf_vtbl = field<void *const *>(surface, 0);
      if (srf_vtbl && srf_vtbl[0] && srf_vtbl[1]) {
        const std::int32_t surf_w =
            reinterpret_cast<std::int32_t(__fastcall *)(void *, void *)>(
                srf_vtbl[0])(surface, nullptr);
        const std::int32_t surf_h =
            reinterpret_cast<std::int32_t(__fastcall *)(void *, void *)>(
                srf_vtbl[1])(surface, nullptr);
        if (surf_w > vw && surf_h > 0) {
          vx = 0;
          vw = surf_w;
          if (vy == 0 && surf_h > vh)
            vh = surf_h;
          menus::set_registry_renderer_bounds_005d43c0(0, vy, vw, vh);
          widescreen_expanded = true;
        }
      }
    }
  }
  auto apply_hor_plus_fov = [&](float base_fov_rad) -> float {
    float fov = base_fov_rad;
    if (widescreen_expanded && vh > 0) {
      const float aspect =
          static_cast<float>(vw) / static_cast<float>(vh);
      fov = 2.0f * std::atan(std::tan(base_fov_rad * 0.5f) * 0.75f * aspect);
    }
    return cam_clamp_fov_rad(fov);
  };

  constexpr float kDeg2Rad = 0.017453292f;
  constexpr float kHalfPi = 1.57079637f;
  constexpr float kTwoPi = 6.28318548f;
  const std::int32_t now = network::interrupt_count_005f7cd0();
  const std::uint64_t now_tsc = rdtsc_005cfcfc();
  const std::uint64_t cpu_hz = task_cpu_rate_005f7fb0();
  float dt_sec = 1.0f / 60.0f;
  if (cpu_hz > 0ull && vp->last_tsc != 0ull && now_tsc >= vp->last_tsc) {
    const double raw_dt =
        static_cast<double>(now_tsc - vp->last_tsc) / static_cast<double>(cpu_hz);
    if (raw_dt > 0.0 && raw_dt < 0.25)
      dt_sec = static_cast<float>(raw_dt);
  } else {
    const float dt_raw = static_cast<float>(now - vp->last_tick);
    if (dt_raw > 0.0f && dt_raw < 200.0f)
      dt_sec = dt_raw / 36.0f;
  }
  vp->last_tick = now;
  vp->last_tsc = now_tsc;
  const float dt = dt_sec * 36.0f;

  auto *const cvtbl = field<void *const *>(vp->camera, 0);
  if (!cvtbl)
    return;

  // track_startup.cpp (camera_cell = server_addr + 0xF90 in Main):
  // live 3D track scene is at 0x00C5B2F0 + 0xF90 = 0x00C5C280 (scene_owner = 0x00C72160).
  void *live_scene = field<void *>(arena_cell(0x00c5c280u), 0);
  if (!live_scene)
    live_scene = field<void *>(arena_cell(0x00c72160u), 0);
  if (live_scene) {
    // NR2003.exe 005725C0..00572638: initialize sun InfiniteLight at 0x00C72164
    // (0x00C711D4 + 0xF90) with 0..1 diffuse/ambient + day mode on live_scene.
    if (void *const sun = field<void *>(arena_cell(0x00c72164u), 0)) {
      auto *const lvtbl = field<void *const *>(sun, 0);
      const float diffuse[3] = {1.0f, 1.0f, 1.0f};
      const float ambient[3] = {0.45f, 0.45f, 0.48f};
      if (lvtbl && lvtbl[0x08 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                            float)>(lvtbl[0x08 / 4])(
            sun, nullptr, 0.35f, 0.55f, -0.76f);
      if (lvtbl && lvtbl[0x0c / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
            lvtbl[0x0c / 4])(sun, nullptr, diffuse);
      if (lvtbl && lvtbl[0x10 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
            lvtbl[0x10 / 4])(sun, nullptr, ambient);
    }

    const bool replay_active =
        (game_background_phase_0055a5a0() == 1) ||
        ((nr::physics::check_default_model_00502460() & 0xff) != 0);

    if (replay_active)
      begin_replay_render_pose_frame_0055bfd0();
    else
      begin_render_pose_frame_0055bfd0();

    StockCameraPose pose{};
    evaluate_stock_camera_pose_impl(vp->cam_mode, vp->focus_car_idx,
                                    replay_active, &pose, vp->chopper_pos,
                                    vp->chopper_vel, &vp->chopper_valid,
                                    dt_sec);

    // Match stock 00587E26..00587FBE camera + scene setup.
    std::int32_t draw_ahead_pct =
        options_profile_read<std::int32_t>(0x0089574cu, 50);
    if (draw_ahead_pct < 0)
      draw_ahead_pct = 0;
    if (draw_ahead_pct > 100)
      draw_ahead_pct = 100;
    const float far_plane =
        240.0f + (static_cast<float>(draw_ahead_pct) * 0.01f) * 2000.0f;
    if (cvtbl[0x18 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                          std::int32_t, std::int32_t,
                                          std::int32_t)>(cvtbl[0x18 / 4])(
          vp->camera, nullptr, vx, vy, vw, vh);
    if (cvtbl[0x08 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          cvtbl[0x08 / 4])(vp->camera, nullptr, pose.x, pose.y, pose.z);
    apply_camera_orientation(vp->camera, cvtbl, pose.qw, pose.qx, pose.qy,
                             pose.qz, pose.yaw, pose.pitch, pose.roll);
    if (cvtbl[0x1c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
          cvtbl[0x1c / 4])(vp->camera, nullptr,
                           apply_hor_plus_fov(pose.fov_rad));
    if (cvtbl[0x28 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
          cvtbl[0x28 / 4])(vp->camera, nullptr, pose.shift_x, pose.shift_y);
    if (cvtbl[0x20 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
          cvtbl[0x20 / 4])(vp->camera, nullptr, 1.0f);
    if (cvtbl[0x24 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
          cvtbl[0x24 / 4])(vp->camera, nullptr, pose.near_plane, far_plane);
    if (cvtbl[0x38 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
          cvtbl[0x38 / 4])(vp->camera, nullptr, 0u);

    // Stock 0058911D -> 005D3A40: reconcile deferred track/scene textures (+0xFC)
    // before drawing live_scene so every active texture is uploaded to D3D8.
    if (void *const r = menus::renderer_00f5e874) {
      auto *const rvt = field<void *const *>(r, 0);
      if (rvt && rvt[0xfc / 4])
        reinterpret_cast<std::uint32_t(__fastcall *)(void *, void *, void *,
                                                     std::uint8_t)>(
            rvt[0xfc / 4])(r, nullptr, live_scene, 0);
    }
    auto *const svtbl = field<void *const *>(live_scene, 0);
    if (svtbl && svtbl[0x90 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
          svtbl[0x90 / 4])(live_scene, nullptr, 0u);
    if (svtbl && svtbl[0x18 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t,
                                          std::uint32_t, std::uint32_t,
                                          std::uint32_t)>(svtbl[0x18 / 4])(
          live_scene, nullptr, 0u, 0u, 0u, 0u);
    update_track_scene_switches_00588c00();
    void *attached_cars[48] = {};
    void *cockpit_drv = nullptr;
    std::uint8_t *cockpit_view = nullptr;
    const std::int32_t cockpit_slot =
        pose.is_cockpit ? pose.resolved_car_idx : -1;
    const std::int32_t attached_car_count = attach_active_cars_to_scene_00588450(
        live_scene, cockpit_slot, attached_cars, 48, &cockpit_drv,
        &cockpit_view);
    void *attached_pit_crews[48 * 11] = {};
    const std::int32_t attached_pit_crew_count =
        attach_active_pit_crews_to_scene_00588dc0(live_scene,
                                                  attached_pit_crews, 48 * 11);
    end_render_pose_frame_0055bfd0();

    // Stock NR2003.exe 0059A603/0059A610 + 00587D61: build & submit primary
    // particles (smoke/dust/fire/sparks/chips) and attach 3D crash debris.
    network::build_primary_particle_render_lists_00582690();
    network::submit_primary_particle_lists_00582f80(live_scene);
    void *attached_debris[32] = {};
    const std::int32_t attached_debris_count =
        network::attach_debris_to_scene_00585b90(live_scene, attached_debris, 32);

    // Stock NR2003.exe 00588165..005881b4: register cockpit car drawable as the
    // near-depth foreground object (0.05f, 0.1f, 1.6f) and bind the 3D cockpit
    // rear-view mirror portal (view + 0xec) when present.
    const std::int32_t mirror_detail =
        options_profile_read<std::int32_t>(0x008951f8u, 1);
    void *rear_view_portal =
        cockpit_view ? field<void *>(cockpit_view, 0xec) : nullptr;
    bool used_cockpit_portal = false;
    if (cockpit_drv) {
      if (svtbl && svtbl[0x18 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *, float,
                                            float, float)>(svtbl[0x18 / 4])(
            live_scene, nullptr, cockpit_drv, 0.05f, 0.1f, 1.6f);
      if (rear_view_portal) {
        auto *const pvt = field<void *const *>(rear_view_portal, 0);
        if (mirror_detail > 0 && vp->mirror_camera && vw > 160 && vh > 120) {
          auto *const mvtbl = field<void *const *>(vp->mirror_camera, 0);
          if (mvtbl) {
            std::int32_t draw_behind_pct =
                options_profile_read<std::int32_t>(0x00895338u, 25);
            if (draw_behind_pct < 0)
              draw_behind_pct = 0;
            if (draw_behind_pct > 100)
              draw_behind_pct = 100;
            const float mirror_far =
                80.0f + (static_cast<float>(draw_behind_pct) * 0.01f) * 800.0f;
            if (mvtbl[0x08 / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                                  float)>(mvtbl[0x08 / 4])(
                  vp->mirror_camera, nullptr, pose.x, pose.y, pose.z + 0.15f);
            StockCameraPose mpose{};
            cam_fill_quat_from_euler(&mpose, pose.yaw + 3.14159265f,
                                     -pose.pitch, -pose.roll);
            apply_camera_orientation(vp->mirror_camera, mvtbl, mpose.qw,
                                     mpose.qx, mpose.qy, mpose.qz, mpose.yaw,
                                     mpose.pitch, mpose.roll);
            if (mvtbl[0x14 / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *,
                                                  std::uint32_t)>(
                  mvtbl[0x14 / 4])(vp->mirror_camera, nullptr, 1u);
            if (mvtbl[0x1c / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
                  mvtbl[0x1c / 4])(vp->mirror_camera, nullptr,
                                   kDeg2Rad * 65.0f);
            if (mvtbl[0x20 / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
                  mvtbl[0x20 / 4])(vp->mirror_camera, nullptr, 1.0f);
            if (mvtbl[0x28 / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *, float,
                                                  float)>(mvtbl[0x28 / 4])(
                  vp->mirror_camera, nullptr, 0.0f, 0.0f);
            if (mvtbl[0x24 / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *, float,
                                                  float)>(mvtbl[0x24 / 4])(
                  vp->mirror_camera, nullptr, 0.5f, mirror_far);
            if (pvt && pvt[0x04 / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *, void *,
                                                  void *)>(pvt[0x04 / 4])(
                  rear_view_portal, nullptr, vp->mirror_camera, live_scene);
            if (pvt && pvt[0x08 / 4])
              reinterpret_cast<void(__fastcall *)(void *, void *,
                                                  std::uint32_t)>(
                  pvt[0x08 / 4])(rear_view_portal, nullptr,
                                 static_cast<std::uint32_t>(mirror_detail));
            used_cockpit_portal = true;
          }
        } else {
          if (pvt && pvt[0x04 / 4])
            reinterpret_cast<void(__fastcall *)(void *, void *, void *,
                                                void *)>(pvt[0x04 / 4])(
                rear_view_portal, nullptr, nullptr, nullptr);
          if (pvt && pvt[0x08 / 4])
            reinterpret_cast<void(__fastcall *)(void *, void *,
                                                std::uint32_t)>(pvt[0x08 / 4])(
                rear_view_portal, nullptr,
                static_cast<std::uint32_t>(mirror_detail));
        }
      }
    }

    if (svtbl && svtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          svtbl[0x0c / 4])(live_scene, nullptr, vp->camera);

    // Stock 0058919d..005891aa: clear foreground near-object override after draw.
    if (svtbl && svtbl[0x18 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t,
                                          std::uint32_t, std::uint32_t,
                                          std::uint32_t)>(svtbl[0x18 / 4])(
          live_scene, nullptr, 0u, 0u, 0u, 0u);
    if (used_cockpit_portal && rear_view_portal) {
      auto *const pvt = field<void *const *>(rear_view_portal, 0);
      if (pvt && pvt[0x04 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *, void *)>(
            pvt[0x04 / 4])(rear_view_portal, nullptr, nullptr, nullptr);
    }

    // Fallback floating rear-view mirror pass when the car model has no 3D
    // rear_view portal (view + 0xec).
    if (!used_cockpit_portal && pose.is_cockpit && mirror_detail > 0 &&
        vp->mirror_camera && vw > 160 && vh > 120) {
      auto *const mvtbl = field<void *const *>(vp->mirror_camera, 0);
      if (mvtbl) {
        std::int32_t draw_behind_pct =
            options_profile_read<std::int32_t>(0x00895338u, 25);
        if (draw_behind_pct < 0)
          draw_behind_pct = 0;
        if (draw_behind_pct > 100)
          draw_behind_pct = 100;
        const float mirror_far =
            80.0f + (static_cast<float>(draw_behind_pct) * 0.01f) * 800.0f;
        const std::int32_t mw = (vw * 42) / 100;
        const std::int32_t mh = (vh * 11) / 100;
        const std::int32_t mx = vx + (vw - mw) / 2;
        const std::int32_t my = vy + vh / 60;
        if (mvtbl[0x18 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                              std::int32_t, std::int32_t,
                                              std::int32_t)>(mvtbl[0x18 / 4])(
              vp->mirror_camera, nullptr, mx, my, mw, mh);
        if (mvtbl[0x08 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                              float)>(mvtbl[0x08 / 4])(
              vp->mirror_camera, nullptr, pose.x, pose.y, pose.z + 0.15f);
        StockCameraPose mpose{};
        cam_fill_quat_from_euler(&mpose, pose.yaw + 3.14159265f, -pose.pitch,
                                 -pose.roll);
        apply_camera_orientation(vp->mirror_camera, mvtbl, mpose.qw, mpose.qx,
                                 mpose.qy, mpose.qz, mpose.yaw, mpose.pitch,
                                 mpose.roll);
        if (mvtbl[0x14 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
              mvtbl[0x14 / 4])(vp->mirror_camera, nullptr, 1u);
        if (mvtbl[0x1c / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
              mvtbl[0x1c / 4])(vp->mirror_camera, nullptr, kDeg2Rad * 65.0f);
        if (mvtbl[0x20 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
              mvtbl[0x20 / 4])(vp->mirror_camera, nullptr, 1.0f);
        if (mvtbl[0x24 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
              mvtbl[0x24 / 4])(vp->mirror_camera, nullptr, 0.5f, mirror_far);
        if (mvtbl[0x38 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
              mvtbl[0x38 / 4])(vp->mirror_camera, nullptr, 1u);
        set_car_predraw_mirror_fallback(cockpit_slot, true);
        if (svtbl && svtbl[0x0c / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
              svtbl[0x0c / 4])(live_scene, nullptr, vp->mirror_camera);
        set_car_predraw_mirror_fallback(cockpit_slot, false);
      }
    }
    network::detach_debris_from_scene(live_scene, attached_debris,
                                      attached_debris_count);
    detach_active_pit_crews_from_scene_0058914b(live_scene, attached_pit_crews,
                                                attached_pit_crew_count);
    detach_active_cars_from_scene_005891d7(live_scene, attached_cars,
                                           attached_car_count);
    return;
  }

  // Fallback when background track scene is not yet published: render player car scene.
  if (vp->fallback_scene) {
    if (vp->fallback_light) {
      auto *const lvtbl = field<void *const *>(vp->fallback_light, 0);
      float diffuse[3] = {180.0f, 180.0f, 180.0f};
      float ambient[3] = {110.0f, 110.0f, 110.0f};
      if (lvtbl && lvtbl[0x08 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                            float)>(lvtbl[0x08 / 4])(
            vp->fallback_light, nullptr, 0.0f, 0.71f, -0.7f);
      if (lvtbl && lvtbl[0x0c / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
            lvtbl[0x0c / 4])(vp->fallback_light, nullptr, diffuse);
      if (lvtbl && lvtbl[0x10 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, const float *)>(
            lvtbl[0x10 / 4])(vp->fallback_light, nullptr, ambient);
    }
    vp->cam_angle += dt * kDeg2Rad * (-0.3f);
    while (vp->cam_angle >= kTwoPi)
      vp->cam_angle -= kTwoPi;
    while (vp->cam_angle < 0.0f)
      vp->cam_angle += kTwoPi;
    const float s = std::sin(vp->cam_angle);
    const float c = std::cos(vp->cam_angle);
    const float radius = 6.0f;
    const float height = 2.2f;
    if (cvtbl[0x08 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          cvtbl[0x08 / 4])(vp->camera, nullptr, radius * s, radius * c, height);
    float yaw = -vp->cam_angle - kHalfPi;
    while (yaw >= kTwoPi)
      yaw -= kTwoPi;
    while (yaw < 0.0f)
      yaw += kTwoPi;
    const float pitch = std::atan2(height - 0.5f, radius);
    StockCameraPose fpose{};
    cam_fill_quat_from_euler(&fpose, yaw, pitch, 0.0f);
    apply_camera_orientation(vp->camera, cvtbl, fpose.qw, fpose.qx, fpose.qy,
                             fpose.qz, yaw, pitch, 0.0f);
    if (cvtbl[0x18 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                          std::int32_t, std::int32_t,
                                          std::int32_t)>(cvtbl[0x18 / 4])(
          vp->camera, nullptr, vx, vy, vw, vh);
    if (cvtbl[0x1c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
          cvtbl[0x1c / 4])(vp->camera, nullptr,
                           apply_hor_plus_fov(kDeg2Rad * 78.0f));
    if (cvtbl[0x20 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
          cvtbl[0x20 / 4])(vp->camera, nullptr, 1.0f);
    if (cvtbl[0x24 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
          cvtbl[0x24 / 4])(vp->camera, nullptr, 0.5f, 500.0f);
    auto *const svtbl = field<void *const *>(vp->fallback_scene, 0);
    if (svtbl && svtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          svtbl[0x0c / 4])(vp->fallback_scene, nullptr, vp->camera);
  }
}

const void *const driving_viewport_vtable[2] = {
    reinterpret_cast<const void *>(&driving_viewport_render_004c0b80),
    reinterpret_cast<const void *>(&driving_viewport_dtor),
};

// NR2003.exe 004C0AB0: create driving perspective cameras + fallback car scene.
void driving_viewport_init_004c0ab0(DrivingViewport3D *vp) {
  if (!vp)
    return;
  driving_viewport_cleanup_004c0af0(vp);
  vp->vtable = driving_viewport_vtable;
  vp->cam_angle = 0.0f;
  vp->last_tick = network::interrupt_count_005f7cd0();
  vp->cam_mode = 1; // Stock kind 1: Cockpit
  vp->focus_car_idx = -1;
  vp->chopper_pos[0] = vp->chopper_pos[1] = vp->chopper_pos[2] = 0.0f;
  vp->chopper_vel[0] = vp->chopper_vel[1] = vp->chopper_vel[2] = 0.0f;
  vp->chopper_valid = false;
  if (!menus::renderer_00f5e874)
    return;
  menus::create_renderer_perspective_view_005d4010(&vp->camera);
  menus::create_renderer_perspective_view_005d4010(&vp->mirror_camera);

  auto *const rvtbl = field<void *const *>(menus::renderer_00f5e874, 0);
  if (!rvtbl)
    return;
  if (rvtbl[0x11c / 4] &&
      reinterpret_cast<std::int32_t(__fastcall *)(void *, void *, void **,
                                                  std::uint32_t)>(
          rvtbl[0x11c / 4])(menus::renderer_00f5e874, nullptr,
                            &vp->fallback_scene, 0u) &&
      vp->fallback_scene) {
    if (rvtbl[0xa0 / 4] &&
        reinterpret_cast<std::int32_t(__fastcall *)(void *, void *, void **)>(
            rvtbl[0xa0 / 4])(menus::renderer_00f5e874, nullptr,
                             &vp->fallback_light) == 1 &&
        vp->fallback_light) {
      auto *const svtbl = field<void *const *>(vp->fallback_scene, 0);
      if (svtbl && svtbl[0x2c / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            svtbl[0x2c / 4])(vp->fallback_scene, nullptr, vp->fallback_light);
    }
    ClassModelRequest req{};
    req.context = 0u;
    req.slot = 0;
    req.car_class = 0;
    char model_path[264] = {};
    void *volatile loaded_3do = nullptr;
    if (build_class_model_ui_filename_00428710(&req, model_path,
                                               sizeof(model_path)) == 1u) {
      load_selected_series_model_004287a0(&loaded_3do, model_path);
    }
    if (loaded_3do) {
      vp->fallback_car_3do = const_cast<void *>(loaded_3do);
      auto *const svtbl = field<void *const *>(vp->fallback_scene, 0);
      if (svtbl && svtbl[0x34 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            svtbl[0x34 / 4])(vp->fallback_scene, nullptr, vp->fallback_car_3do);
    }
  }
}

void hide_named_widget_any_kind(void *resource, const char *name) {
  if (!resource || !name)
    return;
  void *const root = field<void *>(resource, 0x29);
  if (!root)
    return;
  void *const record = menus::find_layout_record_0060e070(root, name);
  if (!record)
    return;
  void *const ctrl = field<void *>(record, 0x46d);
  if (ctrl)
    widget_hide(ctrl);
}

void driving_select_fbox(std::int32_t idx) {
  if (idx == driving_state.active_fbox)
    idx = -1;
  driving_state.active_fbox = idx;
  for (int i = 0; i < 9; ++i) {
    if (i == idx)
      widget_show(driving_state.fbox_groups[i]);
    else
      widget_hide(driving_state.fbox_groups[i]);
  }
  if (idx >= 0)
    widget_show(driving_state.blackbox_bot);
  else
    widget_hide(driving_state.blackbox_bot);
}

// Helper: submit a no-payload background task-update command by stock VA.
void submit_simple_cmd(Word cmd_va) {
  if (task_update_available_005f8da0(arena_cell(cmd_va)))
    submit_task_update_005f8e20(arena_cell(cmd_va));
}

// Stock NR2003.exe 0056FBF0 (slot 003 -> 0x00C6A39C, payload 0x00C677BC):
// change_recording_playback_005024a0(rate, paused, 0).
void submit_replay_playback_cmd(float rate, std::uint8_t paused) {
  if (!task_update_available_005f8da0(arena_cell(0x00c6a39cu)))
    return;
  field<float>(arena_cell(0x00c677bcu), 0) = rate;
  field<std::uint8_t>(arena_cell(0x00c677c0u), 0) = paused;
  submit_task_update_005f8e20(arena_cell(0x00c6a39cu));
}

void submit_replay_play_pause_cmd() {
  submit_replay_playback_cmd(0.0f, 1u);
}

// Stock NR2003.exe slot 053 (0x00C70D5C, payload 0x00C6904C -> cb_005bbbd0):
// focus replay/live camera on car slot index.
void submit_replay_focus_car_cmd(std::int32_t slot) {
  if (!task_update_available_005f8da0(arena_cell(0x00c70d5cu)))
    return;
  field<Word>(arena_cell(0x00c6904cu), 0) = static_cast<Word>(slot);
  submit_task_update_005f8e20(arena_cell(0x00c70d5cu));
}

// Stock NR2003.exe slot 050 (0x00C6B550, payload 0x00C6FB1C -> cb_005bbac0):
// set active camera kind on recording_transition (replay) or default_session_transition (live)
// so the 3D audio listener (AudioRoot) tracks the rendered camera every frame.
void submit_camera_mode_cmd(std::int32_t stock_kind) {
  if (!task_update_available_005f8da0(arena_cell(0x00c6b550u)))
    return;
  field<Word>(arena_cell(0x00c6fb1cu), 0) = static_cast<Word>(stock_kind);
  submit_task_update_005f8e20(arena_cell(0x00c6b550u));
}

// Helper: cycle focused car index across active models (0..42).
void cycle_focus_car(DrivingViewport3D *vp, std::int32_t delta) {
  if (!vp)
    return;
  const bool replay_active =
      (game_background_phase_0055a5a0() == 1) ||
      ((nr::physics::check_default_model_00502460() & 0xff) != 0);
  std::int32_t cur = (vp->focus_car_idx >= 0 && vp->focus_car_idx < 43)
                         ? vp->focus_car_idx
                         : selected_server_model_0055ab00();
  if (cur < 0 || cur >= 43)
    cur = 0;
  for (int step = 0; step < 43; ++step) {
    cur = (cur + delta + 43) % 43;
    std::uint8_t *const m =
        replay_active
            ? reinterpret_cast<std::uint8_t *>(
                  network::recorded_model_at_005aa360(
                      static_cast<std::uint32_t>(cur)))
            : server_model_interface_00562f70(static_cast<std::uint32_t>(cur));
    if (m && (!replay_active || field<std::uint8_t>(m, 0x59a) != 0u) &&
        field<std::uint8_t *>(m, 0x5ae) != nullptr) {
      vp->focus_car_idx = cur;
      return;
    }
  }
  vp->focus_car_idx = (cur + 43) % 43;
}

} // namespace
} // namespace LOW_INIT_NS
namespace nr2003::network {
struct ClientRaceFlags;
ClientRaceFlags *__cdecl client_race_interface_00538b30();
std::int32_t __cdecl selected_session_kind_00567280();
std::int32_t __cdecl record_controller_stage_0055a730();
std::int32_t __cdecl context_mode_005c2d20(const std::uint8_t *);
std::uint32_t __cdecl selected_recorded_session_00567260();
std::int32_t __cdecl recorded_session_index_005aa800();
} // namespace nr2003::network
namespace LOW_INIT_NS {
namespace {

enum EscMenuAction : std::uint8_t {
  kEscActionNone = 0u,
  kEscActionExitCar = 1u,      // NR2003.exe 00475F40 (GET OUT OF CAR / RETIRE / ABORT QUALIFYING RUN)
  kEscActionReturnToPit = 2u,  // NR2003.exe 00475F90 -> 00571180 (cmd 84 / 0x00C5F5C8)
  kEscActionCallTowTruck = 3u, // NR2003.exe 00476000 -> 005711B0 (cmd 85 / 0x00C690F0)
  kEscActionViewReplay = 4u,   // NR2003.exe 00475ED0 (VIEW REPLAY -> fullrpy.win)
  kEscActionOptions = 5u,      // NR2003.exe 00475F20 (OPTIONS -> options.win)
};

static std::uint8_t driving_esc_actions[6] = {};

// NR2003.exe 004761B5..00476426 (tables 00736C28 / 00736CC8 / 00736D68,
// RT_STRING 0x3ADF..0x3AE7): populate btnESCBoxLine0..5 by session kind
// and clear/hide unused lines.
void driving_populate_esc_lines_00476370() {
  const std::int32_t kind = nr2003::network::selected_session_kind_00567280();
  const std::int32_t stage = nr2003::network::record_controller_stage_0055a730();
  const char *labels[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
  int count = 0;

  if (kind == 7) {
    // Race (stock table 00736C28): RETIRE / GET OUT OF CAR, CALL TOW TRUCK, VIEW REPLAY, OPTIONS.
    labels[0] = (stage >= 5) ? "GET OUT OF CAR" : "RETIRE";
    driving_esc_actions[0] = kEscActionExitCar;
    labels[1] = "CALL TOW TRUCK";
    driving_esc_actions[1] = kEscActionCallTowTruck;
    labels[2] = "VIEW REPLAY";
    driving_esc_actions[2] = kEscActionViewReplay;
    labels[3] = "OPTIONS";
    driving_esc_actions[3] = kEscActionOptions;
    count = 4;
  } else if (kind == 5) {
    // Qualifying (stock table 00736CC8): ABORT QUALIFYING RUN / GET OUT OF CAR, VIEW REPLAY, OPTIONS.
    labels[0] = (stage >= 5) ? "GET OUT OF CAR" : "ABORT QUALIFYING RUN";
    driving_esc_actions[0] = kEscActionExitCar;
    labels[1] = "VIEW REPLAY";
    driving_esc_actions[1] = kEscActionViewReplay;
    labels[2] = "OPTIONS";
    driving_esc_actions[2] = kEscActionOptions;
    count = 3;
  } else {
    // Testing / Practice / Happy Hour (stock table 00736D68): GET OUT OF CAR, RETURN TO PIT, VIEW REPLAY, OPTIONS.
    labels[0] = "GET OUT OF CAR";
    driving_esc_actions[0] = kEscActionExitCar;
    labels[1] = "RETURN TO PIT";
    driving_esc_actions[1] = kEscActionReturnToPit;
    labels[2] = "VIEW REPLAY";
    driving_esc_actions[2] = kEscActionViewReplay;
    labels[3] = "OPTIONS";
    driving_esc_actions[3] = kEscActionOptions;
    count = 4;
  }

  for (int i = count; i < 6; ++i)
    driving_esc_actions[i] = kEscActionNone;

  for (int i = 0; i < 6; ++i) {
    if (!driving_state.esc_lines[i])
      continue;
    if (i < count) {
      button_set_text_0060bfc0(driving_state.esc_lines[i], labels[i]);
      widget_show(driving_state.esc_lines[i]);
    } else {
      button_set_text_0060bfc0(driving_state.esc_lines[i], "");
      widget_hide(driving_state.esc_lines[i]);
    }
  }
}

// Stock NR2003.exe 008B99BD: set when entering fullrpy.win from driving.win ESC menu
// so exiting fullrpy.win restores live view (0056FC60 -> 0x00C6F6CC) before popping.
static std::uint8_t fullrpy_entered_from_driving_008b99bd = 0u;

bool driving_is_singleplayer() {
  auto *const ctx = field<const std::uint8_t *>(arena_cell(0x00c08194u), 0);
  return ctx != nullptr && nr2003::network::context_mode_005c2d20(ctx) == 1;
}

// Stock NR2003.exe 004760F0..00476356: open ESC pause menu (pauses singleplayer via 005713F0).
void driving_open_esc_box_004760f0() {
  driving_populate_esc_lines_00476370();
  if (driving_is_singleplayer()) {
    if (game_background_phase_0055a5a0() != 5) {
      submit_simple_cmd(0x00c6b564u); // arqPauseGame (005713F0)
      driving_state.esc_paused_by_us = 1u;
    }
  } else {
    driving_state.esc_paused_by_us = 0u;
  }
  if (driving_state.grp_esc_box)
    widget_show(driving_state.grp_esc_box);
  driving_state.esc_visible = 1u;
}

// Stock NR2003.exe 00476460: close ESC pause menu; unpause singleplayer when allow_unpause is true.
void driving_close_esc_box_00476460(bool allow_unpause) {
  if (driving_state.grp_esc_box)
    widget_hide(driving_state.grp_esc_box);
  driving_state.esc_visible = 0u;
  if (allow_unpause &&
      (driving_state.esc_paused_by_us != 0u ||
       (driving_is_singleplayer() && game_background_phase_0055a5a0() == 5))) {
    submit_simple_cmd(0x00c6f97cu); // arqUnPauseGame (00571420)
    driving_state.esc_paused_by_us = 0u;
  }
}

void __fastcall driving_btn_esc_00476c00(void *, void *) {
  driving_close_esc_box_00476460(true);
}

void __fastcall driving_btn_esc_line_00476c20(void *self, void *, Word line_id) {
  const std::uint8_t action =
      (line_id < 6u) ? driving_esc_actions[line_id] : kEscActionNone;
  switch (action) {
  case kEscActionExitCar: // GET OUT OF CAR / RETIRE / ABORT QUALIFYING RUN (00475F40)
    // Return player car to its pit stall (00571180 -> 0x00C5F5C8 -> cb_005bb180 ->
    // offline_return_selected_to_pit) before exiting driving.win so it is never left on track.
    submit_simple_cmd(0x00c5f5c8u);
    driving_state.reopen_esc_on_return = 0u;
    driving_close_esc_box_00476460(true);
    menus::pop_application_view_005fb000(self, nullptr);
    return;
  case kEscActionReturnToPit: // RETURN TO PIT (00475F90 -> 00571180 -> cmd 84 / 0x00C5F5C8)
    driving_state.reopen_esc_on_return = 0u;
    driving_close_esc_box_00476460(true);
    submit_simple_cmd(0x00c5f5c8u);
    return;
  case kEscActionCallTowTruck: // CALL TOW TRUCK (00476000 -> 005711B0 -> cmd 85 / 0x00C690F0)
    driving_state.reopen_esc_on_return = 0u;
    driving_close_esc_box_00476460(true);
    submit_simple_cmd(0x00c690f0u);
    return;
  case kEscActionViewReplay: // VIEW REPLAY -> fullrpy.win (00475ED0 -> 008B96B0)
    // Keep session paused and reopen ESC menu when returning from fullrpy.win.
    driving_close_esc_box_00476460(false);
    driving_state.reopen_esc_on_return = 1u;
    fullrpy_entered_from_driving_008b99bd = 1u;
    submit_replay_playback_cmd(20.0f, 0u); // Stock 00475ED0..00475EDE (0056FBF0)
    submit_replay_focus_car_cmd(selected_server_model_0055ab00()); // Stock 00475EE3..00475EE9
    push_screen_view_005fb3b0(arena_cell(0x008b96b0u));
    return;
  case kEscActionOptions: // OPTIONS -> options.win (00475F20 -> 008CEB58)
    // Keep session paused and reopen ESC menu when returning from options.win.
    driving_close_esc_box_00476460(false);
    driving_state.reopen_esc_on_return = 1u;
    push_screen_view_005fb3b0(arena_cell(0x008ceb58u));
    return;
  default:
    driving_close_esc_box_00476460(true);
    return;
  }
}

// Stock NR2003.exe 00474C77..00474D0D & 00475016..004751A4:
// Position gearSpeedGroup so gearbg aligns with CockpitGearPos (cam 1..3, stock 0056BA70)
// or F10GearPos (all other cameras), and show/hide gearSpeedGroup per show_gear_and_speed_0072de20.
void driving_update_gear_speed_pos_00474c77() {
  if (!driving_state.gear_speed_group)
    return;
  if (nr2003::network::show_gear_and_speed_00445760() != 0u) {
    const bool is_cockpit = (driving_state.viewport.cam_mode >= 1 &&
                             driving_state.viewport.cam_mode <= 3);
    void *const target =
        is_cockpit ? driving_state.cockpit_gear_pos : driving_state.f10_gear_pos;
    if (driving_state.gear_bg && target) {
      std::int32_t rect_bg[4] = {};
      std::int32_t rect_target[4] = {};
      auto *const bg_vtbl = field<void *const *>(driving_state.gear_bg, 0);
      auto *const tgt_vtbl = field<void *const *>(target, 0);
      if (bg_vtbl && bg_vtbl[0x64 / 4] && tgt_vtbl && tgt_vtbl[0x64 / 4]) {
        reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t *)>(
            bg_vtbl[0x64 / 4])(driving_state.gear_bg, nullptr, rect_bg);
        reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t *)>(
            tgt_vtbl[0x64 / 4])(target, nullptr, rect_target);
        const std::int32_t dx = rect_target[0] - rect_bg[0];
        const std::int32_t dy = rect_target[1] - rect_bg[1];
        if (dx != 0 || dy != 0) {
          auto *const grp_vtbl =
              field<void *const *>(driving_state.gear_speed_group, 0);
          if (grp_vtbl && grp_vtbl[0x6c / 4]) {
            reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t,
                                                std::uint32_t)>(
                grp_vtbl[0x6c / 4])(driving_state.gear_speed_group, nullptr,
                                    static_cast<std::uint32_t>(dx),
                                    static_cast<std::uint32_t>(dy));
          }
        }
      }
    }
    widget_show(driving_state.gear_speed_group);
  } else {
    widget_hide(driving_state.gear_speed_group);
  }
}

// Stock NR2003.exe 004757E0..004759F4: open grpHelpDialog ('H' key / action 0x4B),
// pausing singleplayer if not already paused, and tinting SP/MP labels.
void driving_open_help_dialog_004757e0() {
  if (!driving_state.grp_help_dialog)
    return;
  const bool sp = driving_is_singleplayer();
  if (sp) {
    if (game_background_phase_0055a5a0() != 5) {
      submit_simple_cmd(0x00c6b564u); // arqPauseGame (005713F0)
      driving_state.help_paused_by_us = 1u;
    } else {
      driving_state.help_paused_by_us = 0u;
    }
  } else {
    driving_state.help_paused_by_us = 0u;
  }
  widget_show(driving_state.grp_help_dialog);
  // Stock NR2003.exe 00475860..004759EC: slot +0x44 enables normal text color (00613D00),
  // slot +0x48 applies alternate/dimmed text color (00613D80).
  auto set_help_lbl_active = [](void *lbl, bool active) {
    if (!lbl)
      return;
    auto *const vtbl = field<void *const *>(lbl, 0);
    const std::size_t slot = active ? (0x44u / 4u) : (0x48u / 4u);
    if (vtbl && vtbl[slot])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(vtbl[slot])(lbl,
                                                                       nullptr);
  };
  for (void *lbl : driving_state.help_sp_labels)
    set_help_lbl_active(lbl, sp);
  for (void *lbl : driving_state.help_mp_labels)
    set_help_lbl_active(lbl, !sp);
  driving_state.help_visible = 1u;
}

// Stock NR2003.exe 00475780..004757DC: close grpHelpDialog and unpause singleplayer
// only if opening the Help dialog paused it (preserving prior pause state).
void driving_close_help_dialog_00475780() {
  if (driving_state.grp_help_dialog) {
    widget_hide(driving_state.grp_help_dialog);
    if (driving_state.help_paused_by_us != 0u) {
      if (driving_is_singleplayer() && game_background_phase_0055a5a0() == 5)
        submit_simple_cmd(0x00c6f97cu); // arqUnPauseGame (00571420)
      driving_state.help_paused_by_us = 0u;
    }
  }
  driving_state.help_visible = 0u;
}

// Forward declarations for HUD BlackBox (F1..F10 + Relative) & FullReplay laptimes/S-key
// implemented in src/menus/hud_fkeys_laptimes.inc.
void driving_hud_on_open(void *resource);
void driving_hud_on_close();
void driving_hud_on_tick(const DrivingViewport3D *vp);
bool driving_hud_on_event(const Word *event);
void fullrpy_hud_on_open(void *resource);
void fullrpy_hud_on_close();
void fullrpy_hud_on_tick(void *resource, const DrivingViewport3D *vp);
bool fullrpy_hud_on_event(const Word *event);

// NR2003.exe 00476590: Driving onEvent (ESC toggles grpEscBox, F1..F10 toggle F-boxes + Relative,
// C/V cycles camera modes, PageUp/PageDown or [/] cycles focused car).
void __fastcall driving_on_event_00476590(void *self, void *,
                                          const Word *event) {
  if (!event)
    return;
  // Stock NR2003.exe 00476613..00476633 & 004767BC..004767DC:
  // When grpHelpDialog is open ([esi + 0x155] != 0), any key (0x0B0B) or action
  // (0x0B0D) closes Help and restores the prior pause state.
  if (driving_state.help_visible != 0u) {
    if (event[0] == 0x0b0bu || event[0] == 0x0b0du) {
      driving_close_help_dialog_00475780();
      driving_state.help_closed_on_tick = driving_state.tick_counter;
      return;
    }
  }
  // Suppress the paired 0x0B0D action emitted in the same foreground transfer
  // after a 0x0B0B keypress just closed grpHelpDialog (e.g. pressing H or ESC).
  if (event[0] == 0x0b0du &&
      driving_state.help_closed_on_tick == driving_state.tick_counter) {
    return;
  }
  if ((event[0] == 0x0b0du && event[1] == 0x6cu) ||
      (event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu)) {
    if (driving_state.grp_esc_box) {
      if (driving_state.esc_visible) {
        driving_close_esc_box_00476460(true);
      } else {
        driving_open_esc_box_004760f0();
      }
    } else {
      menus::pop_application_view_005fb000(self, nullptr);
    }
    return;
  }
  // Stock NR2003.exe 004629A0: BlackBoxManager handles 0x0B0D F1..F10 (0x31..0x3A)
  // and navigation (0x3B..0x3F) whenever the ESC menu is closed (0x8b4ef1 == 0).
  if (!driving_state.esc_visible && driving_hud_on_event(event))
    return;
  if (event[0] == 0x0b0bu) {
    if (event[1] == 0x1300u) { // Stock 00476639: VK_PAUSE << 8
      submit_simple_cmd(game_background_phase_0055a5a0() == 5 ? 0x00c6f97cu
                                                              : 0x00c6b564u);
      return;
    }
    if (event[1] > 0xffu)
      return;
    const unsigned char ch = static_cast<unsigned char>(event[1] & 0xffu);
    if (ch == 'c' || ch == 'C') {
      // Stock NR2003.exe 006EC798 driving camera cycle:
      // 1 (Cockpit) -> 13 (Roof) -> 4 (Chase) -> 5 (Far Chase) -> 10 (Nose) -> 1
      static constexpr std::int32_t kDriveCycle[5] = {1, 13, 4, 5, 10};
      int idx = 0;
      for (int i = 0; i < 5; ++i) {
        if (kDriveCycle[i] == driving_state.viewport.cam_mode) {
          idx = i;
          break;
        }
      }
      driving_state.viewport.cam_mode = kDriveCycle[(idx + 1) % 5];
      submit_camera_mode_cmd(driving_state.viewport.cam_mode); // slot 050: exact camera kind
      return;
    }
    if (ch == 'v' || ch == 'V') {
      static constexpr std::int32_t kDriveCycle[5] = {1, 13, 4, 5, 10};
      int idx = 0;
      for (int i = 0; i < 5; ++i) {
        if (kDriveCycle[i] == driving_state.viewport.cam_mode) {
          idx = i;
          break;
        }
      }
      driving_state.viewport.cam_mode = kDriveCycle[(idx + 4) % 5];
      submit_camera_mode_cmd(driving_state.viewport.cam_mode); // slot 050: exact camera kind
      return;
    }
    if (ch == ']') {
      cycle_focus_car(&driving_state.viewport, 1);
      submit_replay_focus_car_cmd(driving_state.viewport.focus_car_idx); // slot 053: exact focus car
      return;
    }
    if (ch == '[') {
      cycle_focus_car(&driving_state.viewport, -1);
      submit_replay_focus_car_cmd(driving_state.viewport.focus_car_idx); // slot 053: exact focus car
      return;
    }
    if (ch == 'p' || ch == 'P') {
      // Stock NR2003.exe 005713F0 (0x00C6B564 pause) / 00571420 (0x00C6F97C unpause).
      submit_simple_cmd(game_background_phase_0055a5a0() == 5 ? 0x00c6f97cu
                                                              : 0x00c6b564u);
      return;
    }
  }
  if (event[0] == 0x0b0du) {
    // Stock InputProfile driving action codes (game_background_input_startup.cpp):
    //   0x50 = 'V' (next camera), 0x51 = Shift+'V' (prev camera),
    //   0x56 = PageUp (next car), 0x57 = PageDown (prev car).
    if (event[1] == 0x50u) {
      static constexpr std::int32_t kDriveCycle[5] = {1, 13, 4, 5, 10};
      int idx = 0;
      for (int i = 0; i < 5; ++i) {
        if (kDriveCycle[i] == driving_state.viewport.cam_mode) {
          idx = i;
          break;
        }
      }
      driving_state.viewport.cam_mode = kDriveCycle[(idx + 1) % 5];
      submit_camera_mode_cmd(driving_state.viewport.cam_mode);
    } else if (event[1] == 0x51u) {
      static constexpr std::int32_t kDriveCycle[5] = {1, 13, 4, 5, 10};
      int idx = 0;
      for (int i = 0; i < 5; ++i) {
        if (kDriveCycle[i] == driving_state.viewport.cam_mode) {
          idx = i;
          break;
        }
      }
      driving_state.viewport.cam_mode = kDriveCycle[(idx + 4) % 5];
      submit_camera_mode_cmd(driving_state.viewport.cam_mode);
    } else if (event[1] == 0x42u && !driving_state.esc_visible) {
      // Stock NR2003.exe 004769B3..004769CD: 'S' toggles gearSpeedGroup visibility.
      nr2003::network::set_show_gear_and_speed_00445770(
          nr2003::network::show_gear_and_speed_00445760() == 0u ? 1u : 0u);
    } else if (event[1] == 0x4bu && !driving_state.esc_visible) {
      // Stock NR2003.exe 00476A9F..00476AAD: 'H' opens grpHelpDialog (and pauses SP).
      driving_open_help_dialog_004757e0();
    } else if (event[1] == 0x56u) { // PageUp
      cycle_focus_car(&driving_state.viewport, 1);
      submit_simple_cmd(0x00c6fb2cu);
    } else if (event[1] == 0x57u) { // PageDown
      cycle_focus_car(&driving_state.viewport, -1);
      submit_simple_cmd(0x00c691c0u);
    }
  }
}

// NR2003.exe 00474110 / 00474C43: Driving onTick (slot 13) -> poll input,
// update live speed/gear HUD, and invalidate gfxFullHires every frame.
Word __fastcall driving_on_tick_00474110(void *, void *) {
  ++driving_state.tick_counter;
  poll_platform_input_005d0440();
  // Stock NR2003.exe 004749A2..004749B9: keep driving input filter mask (0x03) active
  // via command 64 (0x00C6FAC4, enabled in both phase 4 and phase 5 / paused) so
  // returning from Options or View Replay never leaves 00BF6EB8 suspended.
  if ((field<std::uint32_t>(arena_cell(0x00d3b028u), 0) & 3u) != 3u ||
      field<std::uint8_t>(arena_cell(0x00bf6eb8u), 0) != 0u) {
    if (task_update_available_005f8da0(arena_cell(0x00c6fac4u))) {
      field<std::int32_t>(arena_cell(0x00c6f904u), 0) = -1;
      field<std::int32_t>(arena_cell(0x00c6f908u), 0) = 3;
      submit_task_update_005f8e20(arena_cell(0x00c6fac4u));
    }
  }
  std::int32_t sel = selected_server_model_0055ab00();
  if (sel < 0 || sel >= 43)
    sel = 0;
  const std::int32_t car_idx =
      (driving_state.viewport.focus_car_idx >= 0 &&
       driving_state.viewport.focus_car_idx < 43)
          ? driving_state.viewport.focus_car_idx
          : sel;
  driving_update_gear_speed_pos_00474c77();
  if (driving_state.lbl_speed) {
    float spd_mps = 0.0f;
    if (car_idx == sel &&
        field<std::uint8_t>(arena_cell(0x00bf6e04u), 0) != 0u) {
      const float vx = field<float>(arena_cell(0x00bf6d44u), 0);
      const float vy = field<float>(arena_cell(0x00bf6d4cu), 0);
      const float vz = field<float>(arena_cell(0x00bf6d54u), 0);
      spd_mps = std::sqrt(vx * vx + vy * vy + vz * vz);
    } else if (std::uint8_t *const model = server_model_interface_00562f70(
                   static_cast<std::uint32_t>(car_idx))) {
      if (std::uint8_t *const pos_state = field<std::uint8_t *>(model, 0x5ae)) {
        spd_mps = field<float>(pos_state, 0x44);
        if (spd_mps < 0.0f)
          spd_mps = -spd_mps;
      }
    }
    const std::int32_t mph = static_cast<std::int32_t>(spd_mps * 2.2369363f);
    char spd_buf[16] = {};
    format_006c4f81(spd_buf, "%d", mph);
    label_set_text(driving_state.lbl_speed, spd_buf);
  }
  if (driving_state.lbl_gear) {
    // Stock NR2003.exe 00475C73..00475CD5: live local player gear is 0074C97C
    // (car_query_mode_0074c97c: 0=R, 1=N, 2=1st, 3=2nd, 4=3rd, 5=4th, 6=5th, 7=6th;
    // any value > 7 falls back to "N").
    const std::int32_t gear =
        (car_idx == sel)
            ? *reinterpret_cast<const volatile std::int32_t *>(car_query_mode_0074c97c)
            : 1;
    const char *gear_str = "N";
    if (gear == 0)
      gear_str = "R";
    else if (gear == 2)
      gear_str = "1";
    else if (gear == 3)
      gear_str = "2";
    else if (gear == 4)
      gear_str = "3";
    else if (gear == 5)
      gear_str = "4";
    else if (gear == 6)
      gear_str = "5";
    else if (gear == 7)
      gear_str = "6";
    label_set_text(driving_state.lbl_gear, gear_str);
  }
  // Stock NR2003.exe 0047502E..004751AB: update the 9 driving HUD flag icons
  // (0=checkered, 1=white, 2=green, 3=yellow, 4=red, 5=blue, 6=debris, 7=crossed, 8=black).
  {
    std::int32_t active_flag = -1;
    if (const auto *const cli_race = reinterpret_cast<const std::uint8_t *>(
            nr2003::network::client_race_interface_00538b30())) {
      const std::uint16_t session_flag =
          field<std::uint16_t>(const_cast<std::uint8_t *>(cli_race), 0x2cu);
      const std::uint8_t car_flag =
          (car_idx >= 0 && car_idx < 48)
              ? field<std::uint8_t>(const_cast<std::uint8_t *>(cli_race),
                                    0x137u + static_cast<std::uint32_t>(car_idx))
              : 0u;
      if ((session_flag & 0x0001u) != 0u)
        active_flag = 0; // flg_checkered
      else if ((car_flag & 0x03u) != 0u)
        active_flag = 8; // flg_black (bit 0 = black flag, bit 1 = DQ)
      else if ((session_flag & 0x0404u) != 0u)
        active_flag = 2; // flg_green
      else if ((session_flag & 0x0010u) != 0u)
        active_flag = 4; // flg_red
      else if ((session_flag & 0x0002u) != 0u)
        active_flag = 1; // flg_white
      else if ((session_flag & 0x0108u) != 0u)
        active_flag = 3; // flg_yellow
      else if ((session_flag & 0x0080u) != 0u)
        active_flag = 7; // flg_crossed
      else if ((session_flag & 0x0020u) != 0u)
        active_flag = 5; // flg_blue
    }
    for (std::int32_t fi = 0; fi < 9; ++fi) {
      if (driving_state.flg_widgets[fi]) {
        if (fi == active_flag)
          widget_show(driving_state.flg_widgets[fi]);
        else
          widget_hide(driving_state.flg_widgets[fi]);
      }
    }
    // NR2003.exe SPCC radio text display (grpSpccOutput / spccOutput).
    if (driving_state.grp_spcc_output) {
      const bool has_spcc_text =
          (nr2003::core::session_voice_text_ready_008a19bd != 0u) &&
          (nr2003::core::session_voice_text_008a1a48[0] != L'\0');
      if (has_spcc_text) {
        if (driving_state.lbl_spcc_output) {
          void **const holder = field<void **>(driving_state.lbl_spcc_output, 0x1ae);
          if (holder && *holder) {
            void *const sprite = *holder;
            auto *const svtbl = field<void *const *>(sprite, 0);
            if (svtbl && svtbl[0x68 / 4]) {
              reinterpret_cast<void(__fastcall *)(void *, void *, const wchar_t *)>(
                  svtbl[0x68 / 4])(sprite, nullptr,
                                   nr2003::core::session_voice_text_008a1a48);
            }
          }
        }
        widget_show(driving_state.grp_spcc_output);
      } else {
        widget_hide(driving_state.grp_spcc_output);
      }
    }
  }
  driving_hud_on_tick(&driving_state.viewport);
  if (driving_state.gfx_full_hires) {
    auto *const pvtbl = field<void *const *>(driving_state.gfx_full_hires, 0);
    if (pvtbl && pvtbl[0x70 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x70 / 4])(
          driving_state.gfx_full_hires, nullptr);
    if (pvtbl && pvtbl[0x78 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x78 / 4])(
          driving_state.gfx_full_hires, nullptr);
  }
  return 1u;
}

// ============================================================================
// Full Replay Screen (fullrpy.win, 008B96B0, cache 00737774, controls 007374F8)
// ============================================================================

struct FullRpyState {
  void *gfx_full_hires;
  void *grp_hires_top;
  void *rect_top;
  void *grp_hires_bottom;
  void *rect_bottom;
  void *lst_camera_name;
  void *lst_camera_focus;
  void *lbl_live;
  void *btn_ffend;
  void *btn_cut;
  void *sli_replay;
  std::int32_t gfx_rect[4];
  std::int32_t top_bar_height;
  std::int32_t bot_bar_height;
  bool bars_hidden;
  float slide_t;
  std::int32_t anim_start;
  std::int32_t anim_end;
  std::int32_t last_slider_val;
  std::int32_t last_scrub_val;
  std::int32_t pending_scrub_val;
  std::int32_t focus_car_slots[48];
  std::int32_t focus_car_count;
  std::uint64_t active_driver_mask;
  DrivingViewport3D viewport;
};

FullRpyState fullrpy_state = {};

// Stock NR2003.exe 00478523..0047862F: position HiResTop and HiResBottom
// relative to gfxFullHires bounds and the SPACE-toggled slide animation.
// In UIE 2013 fullrpy.lyt (900x700), gfxFullHires is 1920x1080 (bottom=1079)
// and rectBottom is (0, 536, 1080x430), so target_bot = 1079 - 430 + 1 = 650
// (eliminating the 114px black bar below the buttons), and hiding slides
// HiResTop up by -64 so bottom-anchored Back_Standings fits inside 900x700.
void fullrpy_update_bars_00478523() {
  if (!fullrpy_state.grp_hires_top || !fullrpy_state.rect_top ||
      !fullrpy_state.grp_hires_bottom || !fullrpy_state.rect_bottom)
    return;

  const std::int32_t now = network::interrupt_count_005f7cd0();
  float slide = 0.0f;
  if (now < fullrpy_state.anim_end &&
      fullrpy_state.anim_end > fullrpy_state.anim_start) {
    slide = static_cast<float>(fullrpy_state.anim_end - now) /
            static_cast<float>(fullrpy_state.anim_end -
                               fullrpy_state.anim_start);
  }
  if (fullrpy_state.bars_hidden)
    slide = 1.0f - slide;
  fullrpy_state.slide_t = slide;

  using GetRectFn = void(__fastcall *)(void *, void *, std::int32_t *);
  using OffsetFn = void(__fastcall *)(void *, void *, std::int32_t,
                                      std::int32_t);

  std::int32_t rc[4] = {};
  if (auto *const tvtbl = field<void *const *>(fullrpy_state.rect_top, 0);
      tvtbl && tvtbl[0x64 / 4]) {
    reinterpret_cast<GetRectFn>(tvtbl[0x64 / 4])(fullrpy_state.rect_top,
                                                 nullptr, rc);
    const std::int32_t top_off = static_cast<std::int32_t>(
        static_cast<double>(fullrpy_state.top_bar_height) *
            static_cast<double>(slide) +
        1e-6);
    const std::int32_t dy = (fullrpy_state.gfx_rect[1] - top_off) - rc[1];
    if (dy != 0) {
      if (auto *const gvtbl =
              field<void *const *>(fullrpy_state.grp_hires_top, 0);
          gvtbl && gvtbl[0x6c / 4]) {
        reinterpret_cast<OffsetFn>(gvtbl[0x6c / 4])(
            fullrpy_state.grp_hires_top, nullptr, 0, dy);
      }
    }
  }

  std::int32_t brc[4] = {};
  if (auto *const bvtbl = field<void *const *>(fullrpy_state.rect_bottom, 0);
      bvtbl && bvtbl[0x64 / 4]) {
    reinterpret_cast<GetRectFn>(bvtbl[0x64 / 4])(fullrpy_state.rect_bottom,
                                                 nullptr, brc);
    const std::int32_t bot_off = static_cast<std::int32_t>(
        static_cast<double>(fullrpy_state.bot_bar_height) *
            static_cast<double>(slide) +
        1e-6);
    const std::int32_t dy =
        (bot_off + fullrpy_state.gfx_rect[3] - fullrpy_state.bot_bar_height +
         1) -
        brc[1];
    if (dy != 0) {
      if (auto *const gvtbl =
              field<void *const *>(fullrpy_state.grp_hires_bottom, 0);
          gvtbl && gvtbl[0x6c / 4]) {
        reinterpret_cast<OffsetFn>(gvtbl[0x6c / 4])(
            fullrpy_state.grp_hires_bottom, nullptr, 0, dy);
      }
    }
  }
}

void *find_named_widget_any_kind(void *resource, const char *name) {
  if (!resource || !name)
    return nullptr;
  void *const root = field<void *>(resource, 0x29);
  if (!root)
    return nullptr;
  void *const record = menus::find_layout_record_0060e070(root, name);
  return record ? field<void *>(record, 0x46d) : nullptr;
}

void fullrpy_append_ascii(void *lst, const char *text) {
  if (!lst || !text)
    return;
  std::uint16_t wide[64] = {};
  std::size_t i = 0;
  for (; text[i] != '\0' && i < 63; ++i)
    wide[i] = static_cast<std::uint8_t>(text[i]);
  wide[i] = 0;
  menus::append_file_list_text_00606460(lst, nullptr, wide);
}

std::uint64_t fullrpy_compute_active_driver_mask() {
  const auto *const records = arena_cell(0x00c72730u);
  std::uint64_t mask = 0u;
  for (std::int32_t i = 0; i < 48; ++i) {
    const std::uint8_t *const rec =
        records + static_cast<std::size_t>(i) * 0xceu;
    if (rec[0x00] != 0u && rec[0xb4] != 0u)
      mask |= (std::uint64_t{1} << i);
  }
  return mask;
}

// Stock NR2003.exe 00477E51..0047820E: 15 fullrpy camera list entries.
struct FullRpyCamEntry {
  const char *name;
  std::int32_t kind;
};
constexpr FullRpyCamEntry kFullRpyCameras[15] = {
    {"TV1", 19},         {"TV2", 20},        {"Blimp", 21},
    {"Pit Lane 1", 17},  {"Pit Lane 2", 18}, {"Cockpit", 1},
    {"Chase", 4},        {"Far Chase", 5},   {"Rear Chase", 8},
    {"Roof", 13},        {"Nose", 10},       {"Rear Bumper", 11},
    {"Left Side", 15},   {"Right Side", 14}, {"Chopper", 16},
};

std::int32_t fullrpy_cam_index_for_kind(std::int32_t kind) {
  for (std::int32_t i = 0; i < 15; ++i) {
    if (kFullRpyCameras[i].kind == kind)
      return i;
  }
  return 0;
}

void fullrpy_sync_dropdowns() {
  if (fullrpy_state.lst_camera_name) {
    const std::int32_t idx =
        fullrpy_cam_index_for_kind(fullrpy_state.viewport.cam_mode);
    menus::set_file_list_selection_00606850(fullrpy_state.lst_camera_name,
                                            nullptr, static_cast<Word>(idx));
  }
  if (fullrpy_state.lst_camera_focus && fullrpy_state.focus_car_count > 0) {
    std::int32_t target = fullrpy_state.viewport.focus_car_idx;
    if (target < 0 || target >= 48)
      target = selected_server_model_0055ab00();
    for (std::int32_t i = 0; i < fullrpy_state.focus_car_count; ++i) {
      if (fullrpy_state.focus_car_slots[i] == target) {
        menus::set_file_list_selection_00606850(fullrpy_state.lst_camera_focus,
                                                nullptr, static_cast<Word>(i));
        break;
      }
    }
  }
}

void fullrpy_populate_focus_list(void *resource) {
  if (resource && !fullrpy_state.lst_camera_focus) {
    if (!find_widget_by_kind(resource, &fullrpy_state.lst_camera_focus,
                             "lstcameraFocus", 0x10u))
      find_widget_by_kind(resource, &fullrpy_state.lst_camera_focus,
                          "lstcameraFocus", 0x11u);
    if (!fullrpy_state.lst_camera_focus)
      fullrpy_state.lst_camera_focus =
          find_named_widget_any_kind(resource, "lstcameraFocus");
  }
  if (fullrpy_state.lst_camera_focus)
    menus::clear_file_list_control_006063b0(fullrpy_state.lst_camera_focus,
                                            nullptr);
  fullrpy_state.focus_car_count = 0;
  std::int32_t player_slot = selected_server_model_0055ab00();
  if (player_slot < 0 || player_slot >= 48)
    player_slot = 0;
  const auto *const records = arena_cell(0x00c72730u);
  std::uint64_t mask = 0u;
  for (std::int32_t i = 0; i < 48 && fullrpy_state.focus_car_count < 48; ++i) {
    const std::uint8_t *const rec =
        records + static_cast<std::size_t>(i) * 0xceu;
    if (rec[0x00] == 0u || rec[0xb4] == 0u)
      continue;
    mask |= (std::uint64_t{1} << i);
    std::uint32_t encoded_num = 0xffffffffu;
    std::memcpy(&encoded_num, rec + 0xa3, sizeof(encoded_num));
    char num_buf[16] = {};
    if (encoded_num < 1000u)
      format_006c4f81(num_buf, "%u", encoded_num);
    else if (encoded_num < 2000u)
      format_006c4f81(num_buf, "%01u", encoded_num % 1000u);
    else if (encoded_num < 3000u)
      format_006c4f81(num_buf, "%02u", encoded_num % 1000u);
    else if (encoded_num < 4000u)
      format_006c4f81(num_buf, "%03u", encoded_num % 1000u);
    else
      format_006c4f81(num_buf, "%d", i + 1);
    const char *const first = reinterpret_cast<const char *>(rec + 0x07);
    const char *const last = reinterpret_cast<const char *>(rec + 0x17);
    const char *const alt = reinterpret_cast<const char *>(rec + 0x2b);
    char name_buf[48] = {};
    if (alt[0] != '\0')
      format_006c4f81(name_buf, "%.47s", alt);
    else if (first[0] != '\0' && last[0] != '\0')
      format_006c4f81(name_buf, "%.15s %.19s", first, last);
    else if (first[0] != '\0')
      format_006c4f81(name_buf, "%.15s", first);
    else if (last[0] != '\0')
      format_006c4f81(name_buf, "%.19s", last);
    else if (i == player_slot)
      format_006c4f81(name_buf, "Player");
    else
      format_006c4f81(name_buf, "Driver #%d", i + 1);
    char label[64] = {};
    format_006c4f81(label, "#%s %s", num_buf, name_buf);
    fullrpy_state.focus_car_slots[fullrpy_state.focus_car_count++] = i;
    fullrpy_append_ascii(fullrpy_state.lst_camera_focus, label);
  }
  if (fullrpy_state.focus_car_count == 0) {
    fullrpy_state.focus_car_slots[0] = player_slot;
    fullrpy_state.focus_car_count = 1;
    fullrpy_append_ascii(fullrpy_state.lst_camera_focus, "Player");
  }
  fullrpy_state.active_driver_mask = mask;
  fullrpy_sync_dropdowns();
}

void __fastcall fullrpy_ddn_cam_name_0047c270(void *self, void *) {
  if (!fullrpy_state.lst_camera_name && self) {
    if (void *const resource = field<void *>(self, 0x20))
      fullrpy_state.lst_camera_name =
          find_named_widget_any_kind(resource, "lstcameraName");
  }
  if (!fullrpy_state.lst_camera_name)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      fullrpy_state.lst_camera_name, nullptr);
  if (sel >= 0 && sel < 15) {
    fullrpy_state.viewport.cam_mode = kFullRpyCameras[sel].kind;
    submit_camera_mode_cmd(fullrpy_state.viewport.cam_mode);
  }
}

void __fastcall fullrpy_ddn_cam_focus_0047c280(void *self, void *) {
  if (self) {
    if (void *const resource = field<void *>(self, 0x20)) {
      if (!fullrpy_state.lst_camera_focus)
        fullrpy_state.lst_camera_focus =
            find_named_widget_any_kind(resource, "lstcameraFocus");
      if (fullrpy_state.focus_car_count <= 0)
        fullrpy_populate_focus_list(resource);
    }
  }
  if (!fullrpy_state.lst_camera_focus || fullrpy_state.focus_car_count <= 0)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      fullrpy_state.lst_camera_focus, nullptr);
  if (sel >= 0 && sel < fullrpy_state.focus_car_count) {
    const std::int32_t slot = fullrpy_state.focus_car_slots[sel];
    fullrpy_state.viewport.focus_car_idx = slot;
    submit_replay_focus_car_cmd(slot);
  }
}

void fullrpy_step_focus_car(std::int32_t delta) {
  if (fullrpy_state.focus_car_count > 1) {
    std::int32_t pos = 0;
    for (std::int32_t i = 0; i < fullrpy_state.focus_car_count; ++i) {
      if (fullrpy_state.focus_car_slots[i] ==
          fullrpy_state.viewport.focus_car_idx) {
        pos = i;
        break;
      }
    }
    const std::int32_t n = fullrpy_state.focus_car_count;
    pos = ((pos + delta) % n + n) % n;
    fullrpy_state.viewport.focus_car_idx = fullrpy_state.focus_car_slots[pos];
  } else {
    cycle_focus_car(&fullrpy_state.viewport, delta);
  }
  fullrpy_sync_dropdowns();
  submit_replay_focus_car_cmd(fullrpy_state.viewport.focus_car_idx);
}

void __fastcall fullrpy_btn_drv_up_0047c290(void *, void *) {
  fullrpy_step_focus_car(1);
}

void __fastcall fullrpy_btn_drv_dn_0047c2a0(void *, void *) {
  fullrpy_step_focus_car(-1);
}

void __fastcall fullrpy_btn_cam_up_0047c2b0(void *, void *) {
  const std::int32_t idx =
      (fullrpy_cam_index_for_kind(fullrpy_state.viewport.cam_mode) + 1) % 15;
  fullrpy_state.viewport.cam_mode = kFullRpyCameras[idx].kind;
  fullrpy_sync_dropdowns();
  submit_camera_mode_cmd(fullrpy_state.viewport.cam_mode);
}

void __fastcall fullrpy_btn_cam_dn_0047c2c0(void *, void *) {
  const std::int32_t idx =
      (fullrpy_cam_index_for_kind(fullrpy_state.viewport.cam_mode) + 14) % 15;
  fullrpy_state.viewport.cam_mode = kFullRpyCameras[idx].kind;
  fullrpy_sync_dropdowns();
  submit_camera_mode_cmd(fullrpy_state.viewport.cam_mode);
}

// NR2003.exe 0047C2D0 -> 00479C40: transport buttons (0..13) mapped to stock replay cmds.
void __fastcall fullrpy_btn_transport_0047c2d0(void *, void *, Word cmd_id) {
  switch (cmd_id) {
  case 0u: submit_simple_cmd(0x00c68ff0u); break; // slot 010: seek start (0056FD50)
  case 1u: submit_simple_cmd(0x00c6777cu); break; // slot 007: rewind (0056FCC0)
  case 2u: submit_simple_cmd(0x00c6fb40u); break; // slot 009: step back (0056FD20)
  case 3u: submit_replay_play_pause_cmd(); break; // slot 003: play/pause (0056FBF0 -> 0x00C6A39C)
  case 4u: submit_simple_cmd(0x00c6a340u); break; // slot 008: step forward (0056FCF0)
  case 5u: submit_simple_cmd(0x00c68fb0u); break; // slot 004: slow motion (0056FC30)
  case 6u: submit_simple_cmd(0x00c6fad8u); break; // slot 006: fast forward (0056FC90)
  case 7u: // stock 00479CC8: phase==1 -> seek end (0056FD80), live session -> exit replay / LIVE (0056FC60)
    submit_simple_cmd(game_background_phase_0055a5a0() == 1 ? 0x00c70dd4u
                                                            : 0x00c6f6ccu);
    break;
  case 9u: { // stock 00479D7E (btnsave): prompt wufile.win Save dialog in <home>\replay\*.rpy
    char out_path[MAX_PATH] = {};
    if (file_dialog_prompt_save_replay(out_path, sizeof(out_path), "replay"))
      file_dialog_submit_save_replay_0056fb70(out_path, 0u);
    break;
  }
  case 10u: submit_simple_cmd(0x00c70368u); break; // slot 017: prev incident (0056FEA0)
  case 11u: submit_simple_cmd(0x00c6b58cu); break; // slot 016: next incident (0056FE70)
  case 12u: submit_simple_cmd(0x00c70394u); break; // slot 012: next session (0056FDB0)
  case 13u: submit_simple_cmd(0x00c6b578u); break; // slot 013: prev session (0056FDE0)
  default: break;
  }
}

// NR2003.exe 0047C2E0 -> 00479E60: prev/next lap seek (0056FF00 / 0056FED0).
void __fastcall fullrpy_btn_lap_0047c2e0(void *, void *, Word dir) {
  if (static_cast<std::int32_t>(dir) < 0)
    submit_simple_cmd(0x00c6a358u); // slot 019: prev lap (0056FF00)
  else
    submit_simple_cmd(0x00c69234u); // slot 018: next lap (0056FED0)
}

// Stock NR2003.exe 00479BA0..00479BF4: exit fullrpy.win; if entered from driving.win
// ([0x8b99bd]), return replay engine to live view (0056FC60 -> 0x00C6F6CC) before popping.
void fullrpy_exit_screen_00479ba0(void *self) {
  if (fullrpy_entered_from_driving_008b99bd) {
    fullrpy_entered_from_driving_008b99bd = 0u;
    submit_simple_cmd(0x00c6f6ccu);
  }
  menus::pop_application_view_005fb000(self, nullptr);
}

void __fastcall fullrpy_btn_exit_0047c2f0(void *self, void *) {
  fullrpy_exit_screen_00479ba0(self);
}

// NR2003.exe 00570050: slot 026 (0x00C6901C, float payload 0x00C6FAEC) seek
// replay to normalized fraction [0.0f..1.0f].
bool submit_replay_seek_fraction_00570050(float frac) {
  if (frac < 0.0f)
    frac = 0.0f;
  else if (frac > 1.0f)
    frac = 1.0f;
  if (!task_update_available_005f8da0(arena_cell(0x00c6901cu)))
    return false;
  field<float>(arena_cell(0x00c6faecu), 0) = frac;
  submit_task_update_005f8e20(arena_cell(0x00c6901cu));
  return true;
}

// NR2003.exe 004791AB..004791D9 + 00500900 (store_replay_fraction):
// compute FullReplayTMaster slider value [0..100] with 100 = LIVE.
std::int32_t compute_replay_slider_value_004791af(bool is_live) {
  if (is_live)
    return 100;
  const std::int32_t count = field<std::int32_t>(arena_cell(0x00b8e586u), 0);
  const Word cur_frame = field<Word>(arena_cell(0x00b8e59eu), 0);
  if (count <= 1 || cur_frame == 0u)
    return 0;
  const std::int32_t idx = field<std::int32_t>(arena_cell(0x00b8e5a2u), 0);
  const float frac = static_cast<float>(static_cast<double>(idx) /
                                        static_cast<double>(count - 1));
  std::int32_t val = static_cast<std::int32_t>(frac * 100.0f + 0.5f);
  if (val < 0)
    val = 0;
  else if (val > 100)
    val = 100;
  return val;
}

void fullrpy_scrub_to_slider_value(std::int32_t val, bool force_commit) {
  if (val < 0)
    val = 0;
  else if (val > 100)
    val = 100;
  if (!force_commit && val == fullrpy_state.last_scrub_val)
    return;
  if (submit_replay_seek_fraction_00570050(static_cast<float>(val) * 0.01f)) {
    fullrpy_state.last_scrub_val = val;
    fullrpy_state.pending_scrub_val = -1;
    fullrpy_state.last_slider_val = val;
  } else {
    fullrpy_state.pending_scrub_val = val;
  }
}

// NR2003.exe 00479B30 (FullReplayTMaster 0x0aaa0000): commit seek on release.
void __fastcall fullrpy_sli_replay_commit_00479b30(void *, void *,
                                                   std::int32_t val) {
  fullrpy_scrub_to_slider_value(val, true);
  fullrpy_state.last_scrub_val = -1;
}

// NR2003.exe 00479B70 (FullReplayTMaster 0x0aaa2000): real-time scrub during drag.
void __fastcall fullrpy_sli_replay_drag_00479b70(void *, void *,
                                                 std::int32_t val) {
  fullrpy_scrub_to_slider_value(val, false);
}

// NR2003.exe 00479B90 / 00479BA0 (vtable[33] +0x84 OnAdvance / btnDone):
// exit Fullscreen Replay cleanly back to the previous screen (driving.win / weekend.win / replay.win).
Word __fastcall fullrpy_on_done_00479b90(void *self, void *) {
  fullrpy_exit_screen_00479ba0(self);
  return 1u;
}

Word __fastcall fullrpy_on_open_00477500(void *self, void *) {
  fullrpy_state.gfx_full_hires = nullptr;
  fullrpy_state.grp_hires_top = nullptr;
  fullrpy_state.rect_top = nullptr;
  fullrpy_state.grp_hires_bottom = nullptr;
  fullrpy_state.rect_bottom = nullptr;
  fullrpy_state.lst_camera_name = nullptr;
  fullrpy_state.lst_camera_focus = nullptr;
  fullrpy_state.lbl_live = nullptr;
  fullrpy_state.btn_ffend = nullptr;
  fullrpy_state.btn_cut = nullptr;
  fullrpy_state.sli_replay = nullptr;
  for (int i = 0; i < 4; ++i)
    fullrpy_state.gfx_rect[i] = 0;
  fullrpy_state.top_bar_height = 0;
  fullrpy_state.bot_bar_height = 0;
  fullrpy_state.bars_hidden = false;
  fullrpy_state.slide_t = 0.0f;
  const std::int32_t open_now = network::interrupt_count_005f7cd0();
  fullrpy_state.anim_start = open_now - 1;
  fullrpy_state.anim_end = open_now;
  fullrpy_state.last_slider_val = -1;
  fullrpy_state.last_scrub_val = -1;
  fullrpy_state.pending_scrub_val = -1;
  fullrpy_state.focus_car_count = 0;
  fullrpy_state.active_driver_mask = 0u;
  if (void *const resource = field<void *>(self, 0x20)) {
    find_widget_by_kind(resource, &fullrpy_state.gfx_full_hires, "gfxFullHires",
                        0x0bu);
    // Stock NR2003.exe 00477AE4..00477BE7: bind HiResTop / rectTop and
    // HiResBottom / rectBottom and record their initial heights + gfxFullHires rect.
    if (!find_widget_by_kind(resource, &fullrpy_state.grp_hires_top, "HiResTop",
                             0x16u))
      fullrpy_state.grp_hires_top =
          find_named_widget_any_kind(resource, "HiResTop");
    if (!find_widget_by_kind(resource, &fullrpy_state.rect_top, "rectTop",
                             0x06u))
      fullrpy_state.rect_top = find_named_widget_any_kind(resource, "rectTop");
    if (!find_widget_by_kind(resource, &fullrpy_state.grp_hires_bottom,
                             "HiResBottom", 0x16u))
      fullrpy_state.grp_hires_bottom =
          find_named_widget_any_kind(resource, "HiResBottom");
    if (!find_widget_by_kind(resource, &fullrpy_state.rect_bottom, "rectBottom",
                             0x06u))
      fullrpy_state.rect_bottom =
          find_named_widget_any_kind(resource, "rectBottom");

    using GetRectFn = void(__fastcall *)(void *, void *, std::int32_t *);
    if (fullrpy_state.gfx_full_hires) {
      if (auto *const gvtbl =
              field<void *const *>(fullrpy_state.gfx_full_hires, 0);
          gvtbl && gvtbl[0x64 / 4]) {
        reinterpret_cast<GetRectFn>(gvtbl[0x64 / 4])(
            fullrpy_state.gfx_full_hires, nullptr, fullrpy_state.gfx_rect);
      }
    }
    if (fullrpy_state.rect_top) {
      std::int32_t rc[4] = {};
      if (auto *const tvtbl = field<void *const *>(fullrpy_state.rect_top, 0);
          tvtbl && tvtbl[0x64 / 4]) {
        reinterpret_cast<GetRectFn>(tvtbl[0x64 / 4])(fullrpy_state.rect_top,
                                                     nullptr, rc);
        fullrpy_state.top_bar_height = rc[3] - rc[1] + 1;
      }
    }
    if (fullrpy_state.rect_bottom) {
      std::int32_t rc[4] = {};
      if (auto *const bvtbl =
              field<void *const *>(fullrpy_state.rect_bottom, 0);
          bvtbl && bvtbl[0x64 / 4]) {
        reinterpret_cast<GetRectFn>(bvtbl[0x64 / 4])(fullrpy_state.rect_bottom,
                                                     nullptr, rc);
        fullrpy_state.bot_bar_height = rc[3] - rc[1] + 1;
      }
    }
    if (!find_widget_by_kind(resource, &fullrpy_state.lst_camera_name,
                             "lstcameraName", 0x10u))
      find_widget_by_kind(resource, &fullrpy_state.lst_camera_name,
                          "lstcameraName", 0x11u);
    if (!fullrpy_state.lst_camera_name)
      fullrpy_state.lst_camera_name =
          find_named_widget_any_kind(resource, "lstcameraName");
    if (!find_widget_by_kind(resource, &fullrpy_state.lst_camera_focus,
                             "lstcameraFocus", 0x10u))
      find_widget_by_kind(resource, &fullrpy_state.lst_camera_focus,
                          "lstcameraFocus", 0x11u);
    if (!fullrpy_state.lst_camera_focus)
      fullrpy_state.lst_camera_focus =
          find_named_widget_any_kind(resource, "lstcameraFocus");

    fullrpy_state.lbl_live = find_named_widget_any_kind(resource, "LIVE");
    fullrpy_state.btn_ffend = find_named_widget_any_kind(resource, "btnffend");
    fullrpy_state.btn_cut = find_named_widget_any_kind(resource, "btncut");
    // NR2003.exe 0047797F (005FC170): bind FullReplayTMaster slider (kind 0x0e).
    if (!find_widget_by_kind(resource, &fullrpy_state.sli_replay,
                             "FullReplayTMaster", 0x0eu))
      fullrpy_state.sli_replay =
          find_named_widget_any_kind(resource, "FullReplayTMaster");

    // NR2003.exe 004776A0..00478269: hide cut groups, indicators, and overlays on open.
    // Keep rectTop and rectBottom visible (00477AE4..00477BE7: FilledRect kind 0x06
    // background strips behind HiResTop and HiResBottom replay UI bars).
    static const char *const kFullRpyHiddenOverlays[] = {
        "BumpTapeIndicator",
        "grpLeftCut",
        "grpCenterCut",
        "grpRightCut",
        "frameRateGroup",
        "grpFocusCarTelemetry",
        "rpyEditHelper",
        "LIVE",
    };
    for (const char *name : kFullRpyHiddenOverlays)
      hide_named_widget_any_kind(resource, name);

    driving_viewport_init_004c0ab0(&fullrpy_state.viewport);
    fullrpy_state.viewport.cam_mode = 19; // Stock kind 19: TV1 default for Full Replay

    if (fullrpy_state.lst_camera_name) {
      menus::clear_file_list_control_006063b0(fullrpy_state.lst_camera_name,
                                              nullptr);
      for (int i = 0; i < 15; ++i)
        fullrpy_append_ascii(fullrpy_state.lst_camera_name,
                             kFullRpyCameras[i].name);
    }
    std::int32_t player_slot = selected_server_model_0055ab00();
    if (player_slot < 0 || player_slot >= 48)
      player_slot = 0;
    fullrpy_state.viewport.focus_car_idx = player_slot;
    fullrpy_populate_focus_list(resource);
    submit_camera_mode_cmd(fullrpy_state.viewport.cam_mode);
    submit_replay_focus_car_cmd(fullrpy_state.viewport.focus_car_idx);

    if (fullrpy_state.gfx_full_hires) {
      void *const sprite = field<void *>(fullrpy_state.gfx_full_hires, 0x12);
      if (sprite) {
        field<void *>(sprite, 0x47) = &fullrpy_state.viewport;
        field<std::uint32_t>(sprite, 0x4b) = 1u;
      }
      widget_show(fullrpy_state.gfx_full_hires);
      auto *const pvtbl = field<void *const *>(fullrpy_state.gfx_full_hires, 0);
      if (pvtbl && pvtbl[0x14 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x14 / 4])(
            fullrpy_state.gfx_full_hires, nullptr);
      if (pvtbl && pvtbl[0x78 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x78 / 4])(
            fullrpy_state.gfx_full_hires, nullptr);
    }
    fullrpy_hud_on_open(resource);
    fullrpy_update_bars_00478523();
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}

Word __fastcall fullrpy_on_close_00477560(void *, void *) {
  fullrpy_hud_on_close();
  if (fullrpy_state.gfx_full_hires) {
    car_preview_attach_portal(fullrpy_state.gfx_full_hires, nullptr);
    fullrpy_state.gfx_full_hires = nullptr;
  }
  fullrpy_state.grp_hires_top = nullptr;
  fullrpy_state.rect_top = nullptr;
  fullrpy_state.grp_hires_bottom = nullptr;
  fullrpy_state.rect_bottom = nullptr;
  fullrpy_state.lbl_live = nullptr;
  fullrpy_state.btn_ffend = nullptr;
  fullrpy_state.btn_cut = nullptr;
  fullrpy_state.sli_replay = nullptr;
  fullrpy_state.last_slider_val = -1;
  fullrpy_state.last_scrub_val = -1;
  fullrpy_state.pending_scrub_val = -1;
  driving_viewport_cleanup_004c0af0(&fullrpy_state.viewport);
  return 1u;
}

Word __fastcall fullrpy_on_tick_004775c0(void *self, void *) {
  if (fullrpy_compute_active_driver_mask() !=
      fullrpy_state.active_driver_mask) {
    void *const resource = self ? field<void *>(self, 0x20) : nullptr;
    fullrpy_populate_focus_list(resource);
  }
  // Flush any pending slider scrub seek if the command slot was busy on drag/release.
  if (fullrpy_state.pending_scrub_val >= 0) {
    const std::int32_t pending = fullrpy_state.pending_scrub_val;
    if (submit_replay_seek_fraction_00570050(static_cast<float>(pending) *
                                             0.01f)) {
      fullrpy_state.last_scrub_val = pending;
      fullrpy_state.pending_scrub_val = -1;
      fullrpy_state.last_slider_val = pending;
    }
  }
  // NR2003.exe 00479080..004790EB: toggle LIVE badge vs btnffend/btncut.
  const bool is_live =
      (game_background_phase_0055a5a0() != 1) &&
      ((nr::physics::check_default_model_00502460() & 0xff) == 0);
  if (is_live) {
    widget_show(fullrpy_state.lbl_live);
    widget_hide(fullrpy_state.btn_ffend);
    widget_hide(fullrpy_state.btn_cut);
  } else {
    widget_hide(fullrpy_state.lbl_live);
    widget_show(fullrpy_state.btn_ffend);
    widget_show(fullrpy_state.btn_cut);
  }
  // NR2003.exe 004790F0..004791F8: update FullReplayTMaster thumb position
  // every tick (100 = LIVE), without fighting active user dragging (0x1b2).
  if (void *const sli = fullrpy_state.sli_replay) {
    if (field<std::uint8_t>(sli, 0x1b2) != 0u) {
      fullrpy_state.last_slider_val = -1;
    } else if (fullrpy_state.pending_scrub_val < 0) {
      const std::int32_t target_val =
          compute_replay_slider_value_004791af(is_live);
      if (target_val != fullrpy_state.last_slider_val) {
        fullrpy_state.last_slider_val = target_val;
        auto *const svtbl = field<void *const *>(sli, 0);
        if (svtbl && svtbl[0x74 / 4]) {
          reinterpret_cast<void(__fastcall *)(void *, void *, Word)>(
              svtbl[0x74 / 4])(sli, nullptr, static_cast<Word>(target_val));
        }
      }
    }
  }
  fullrpy_update_bars_00478523();
  fullrpy_hud_on_tick(self ? field<void *>(self, 0x20) : nullptr,
                      &fullrpy_state.viewport);
  if (fullrpy_state.gfx_full_hires) {
    auto *const pvtbl = field<void *const *>(fullrpy_state.gfx_full_hires, 0);
    if (pvtbl && pvtbl[0x70 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x70 / 4])(
          fullrpy_state.gfx_full_hires, nullptr);
    if (pvtbl && pvtbl[0x78 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x78 / 4])(
          fullrpy_state.gfx_full_hires, nullptr);
  }
  return 1u;
}

void __fastcall fullrpy_on_event_00477620(void *self, void *,
                                          const Word *event) {
  if (!event)
    return;
  if ((event[0] == 0x0b0du && event[1] == 0x6cu) ||
      (event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu)) {
    fullrpy_exit_screen_00479ba0(self);
    return;
  }
  if (fullrpy_hud_on_event(event))
    return;
  if (event[0] == 0x0b0bu) {
    const unsigned char ch = static_cast<unsigned char>(event[1] & 0xffu);
    if (ch == ' ') {
      // Stock NR2003.exe 0047985E..004799DC: SPACE toggles HiResTop / HiResBottom
      // slide visibility (0.17s smooth animation).
      fullrpy_state.bars_hidden = !fullrpy_state.bars_hidden;
      const std::int32_t now = network::interrupt_count_005f7cd0();
      const std::int32_t rate = network::task_rate_005f7c50();
      const float dur = static_cast<float>(rate > 0 ? rate : 36) * 0.17f;
      const float progress =
          fullrpy_state.bars_hidden ? fullrpy_state.slide_t
                                    : (1.0f - fullrpy_state.slide_t);
      const std::int32_t start = static_cast<std::int32_t>(
          static_cast<float>(now) - progress * dur);
      fullrpy_state.anim_start = start;
      fullrpy_state.anim_end = start + static_cast<std::int32_t>(dur);
      fullrpy_update_bars_00478523();
      return;
    }
    if (ch == 'p' || ch == 'P') {
      submit_replay_play_pause_cmd(); // play/pause (0056FBF0 -> 0x00C6A39C)
      return;
    }
    if (ch == 'c' || ch == 'C') {
      fullrpy_btn_cam_up_0047c2b0(nullptr, nullptr);
      return;
    }
    if (ch == 'v' || ch == 'V') {
      fullrpy_btn_cam_dn_0047c2c0(nullptr, nullptr);
      return;
    }
    if (ch == ']') {
      fullrpy_btn_drv_up_0047c290(nullptr, nullptr);
      return;
    }
    if (ch == '[') {
      fullrpy_btn_drv_dn_0047c2a0(nullptr, nullptr);
      return;
    }
  }
  if (event[0] == 0x0b0du) {
    if (event[1] == 0x21u)
      fullrpy_btn_drv_up_0047c290(nullptr, nullptr);
    else if (event[1] == 0x22u)
      fullrpy_btn_drv_dn_0047c2a0(nullptr, nullptr);
  }
}

// NR2003.exe 00474050 / 0047C790: Driving onClose (slot 9) -> detach 3D viewport & cleanup.
Word __fastcall driving_on_close_00474050(void *, void *) {
  if (driving_state.help_visible != 0u)
    driving_close_help_dialog_00475780();
  driving_state.help_visible = 0u;
  driving_state.help_paused_by_us = 0u;
  driving_hud_on_close();
  if (driving_state.gfx_full_hires) {
    car_preview_attach_portal(driving_state.gfx_full_hires, nullptr);
    driving_state.gfx_full_hires = nullptr;
  }
  driving_viewport_cleanup_004c0af0(&driving_state.viewport);
  // Reset background request when actually leaving driving.win (not when
  // temporarily pushing Options or View Replay from the ESC menu).
  if (driving_state.reopen_esc_on_return == 0u)
    set_game_background_request_0055a5b0(0);
  // NR2003.exe 004740FB / 00570D70: clear input profile filters on exit.
  if (task_update_available_005f8da0(arena_cell(0x00c6fac4u))) {
    field<std::int32_t>(arena_cell(0x00c6f904u), 0) = -1;
    field<std::int32_t>(arena_cell(0x00c6f908u), 0) = 0;
    submit_task_update_005f8e20(arena_cell(0x00c6fac4u));
  }
  return 1u;
}

// NR2003.exe 0047C6D0 / 00473690..00474044 / 00462890: Driving onOpen
// (attach 3D viewport to gfxFullHires, hide all 9 F-boxes & overlays, init HUD).
Word __fastcall driving_on_open_0047c6d0(void *self, void *) {
  const bool reopen_esc = (driving_state.reopen_esc_on_return != 0u);
  driving_state.reopen_esc_on_return = 0u;
  if (!reopen_esc)
    driving_state.esc_paused_by_us = 0u;
  driving_state.gfx_full_hires = nullptr;
  driving_state.grp_esc_box = nullptr;
  driving_state.blackbox_bot = nullptr;
  driving_state.gear_speed_group = nullptr;
  driving_state.cockpit_gear_pos = nullptr;
  driving_state.f10_gear_pos = nullptr;
  driving_state.gear_bg = nullptr;
  driving_state.lbl_gear = nullptr;
  driving_state.lbl_speed = nullptr;
  driving_state.lbl_speed_unit = nullptr;
  driving_state.grp_help_dialog = nullptr;
  for (int i = 0; i < 2; ++i)
    driving_state.help_sp_labels[i] = nullptr;
  for (int i = 0; i < 10; ++i)
    driving_state.help_mp_labels[i] = nullptr;
  driving_state.active_fbox = -1;
  driving_state.esc_visible = 0u;
  driving_state.help_visible = 0u;
  driving_state.help_paused_by_us = 0u;
  driving_state.tick_counter = 1u;
  driving_state.help_closed_on_tick = 0u;
  for (int i = 0; i < 6; ++i)
    driving_state.esc_lines[i] = nullptr;
  for (int i = 0; i < 9; ++i)
    driving_state.fbox_groups[i] = nullptr;

  if (void *const resource = field<void *>(self, 0x20)) {
    // NR2003.exe 0047C6E1..0047C75A: bind 3D driving renderer to gfxFullHires.
    find_widget_by_kind(resource, &driving_state.gfx_full_hires, "gfxFullHires",
                        0x0bu);
    driving_viewport_init_004c0ab0(&driving_state.viewport);
    if (driving_state.gfx_full_hires) {
      void *const sprite = field<void *>(driving_state.gfx_full_hires, 0x12);
      if (sprite) {
        field<void *>(sprite, 0x47) = &driving_state.viewport;
        field<std::uint32_t>(sprite, 0x4b) = 1u;
      }
      widget_show(driving_state.gfx_full_hires);
      auto *const pvtbl = field<void *const *>(driving_state.gfx_full_hires, 0);
      if (pvtbl && pvtbl[0x14 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x14 / 4])(
            driving_state.gfx_full_hires, nullptr);
      if (pvtbl && pvtbl[0x78 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *)>(pvtbl[0x78 / 4])(
            driving_state.gfx_full_hires, nullptr);
    }

    find_widget_by_kind(resource, &driving_state.grp_esc_box, "grpEscBox",
                        0x16u);
    static const char *const kEscLineNames[6] = {
        "btnESCBoxLine0", "btnESCBoxLine1", "btnESCBoxLine2",
        "btnESCBoxLine3", "btnESCBoxLine4", "btnESCBoxLine5",
    };
    for (int i = 0; i < 6; ++i) {
      menus::find_dialog_button_005fbdd0(resource, nullptr,
                                         &driving_state.esc_lines[i],
                                         kEscLineNames[i]);
    }
    driving_populate_esc_lines_00476370();

    // NR2003.exe 00462890: bind and hide all 9 F-box black boxes on open.
    static const char *const kFBoxNames[9] = {
        "f1", "f2", "f3", "f4", "f5", "f6", "f7", "f8", "f10",
    };
    for (int i = 0; i < 9; ++i) {
      find_widget_by_kind(resource, &driving_state.fbox_groups[i],
                          kFBoxNames[i], 0x16u);
      widget_hide(driving_state.fbox_groups[i]);
    }
    if (void *const root = field<void *>(resource, 0x29)) {
      if (void *const rec =
              menus::find_layout_record_0060e070(root, "blackboxbot")) {
        driving_state.blackbox_bot = field<void *>(rec, 0x46d);
        widget_hide(driving_state.blackbox_bot);
      }
    }

    // NR2003.exe 00473690..00474005: hide overlays, modals, flags, and layout anchors.
    static const char *const kHiddenOverlays[] = {
        "raceInfo",
        "CockpitGearPos",
        "F10GearPos",
        "grpPitTimer",
        "grpLQS_Meters",
        "grpSpccOutput",
        "grpChatInput",
        "grpChatOutput",
        "grpEscBox",
        "grpHelpDialog",
        "telemetryGroup",
        "pausedGroup",
        "frameRateGroup",
        "messageGroup",
        "blackboxbot",
        "flg_checkered",
        "flg_white",
        "flg_green",
        "flg_yellow",
        "flg_red",
        "flg_blue",
        "flg_debris",
        "flg_crossed",
        "flg_black",
    };
    for (const char *name : kHiddenOverlays)
      hide_named_widget_any_kind(resource, name);

    // Stock NR2003.exe 00474029 / 004749B4: restore driving input profile filters (0x03)
    // via command 64 (0x00C6FAC4 -> clear_input_profile_filters + apply_input_profile_filters),
    // which is enabled in BOTH phase 4 and phase 5 (paused), clears 00BF6EB8 (input suspended),
    // and calls refresh_chassis_force_feedback_0054fed0(). (Command 106 / 0x00C70D98 has
    // command_flags = 0x01000 and is silently dropped while paused in phase 5!)
    if (task_update_available_005f8da0(arena_cell(0x00c6fac4u))) {
      field<std::int32_t>(arena_cell(0x00c6f904u), 0) = -1;
      field<std::int32_t>(arena_cell(0x00c6f908u), 0) = 3;
      submit_task_update_005f8e20(arena_cell(0x00c6fac4u));
    }

    // If returning from Options or View Replay, keep the ESC menu open and game paused.
    if (reopen_esc && driving_state.grp_esc_box) {
      driving_populate_esc_lines_00476370();
      widget_show(driving_state.grp_esc_box);
      driving_state.esc_visible = 1u;
    }

    // NR2003.exe 00473919..004739D5: bind gearSpeedGroup, CockpitGearPos, F10GearPos,
    // gearbg, and Gear / Speed HUD labels.
    find_widget_by_kind(resource, &driving_state.gear_speed_group,
                        "gearSpeedGroup", 0x16u);
    find_widget_by_kind(resource, &driving_state.cockpit_gear_pos,
                        "CockpitGearPos", 0x06u);
    find_widget_by_kind(resource, &driving_state.f10_gear_pos, "F10GearPos",
                        0x06u);
    driving_state.gear_bg = find_named_widget_any_kind(resource, "gearbg");
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &driving_state.lbl_gear, "numGear");
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &driving_state.lbl_speed, "numSpeed");
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &driving_state.lbl_speed_unit, "lblSpeed");
    label_set_text(driving_state.lbl_gear, "N");
    label_set_text(driving_state.lbl_speed, "0");
    label_set_text(driving_state.lbl_speed_unit, "MPH");
    driving_update_gear_speed_pos_00474c77();
    // NR2003.exe 00473D97..00473EEF: bind grpHelpDialog & SP/MP labels (initially hidden).
    find_widget_by_kind(resource, &driving_state.grp_help_dialog,
                        "grpHelpDialog", 0x16u);
    static const char *const kHelpSpLabels[2] = {"lblPause", "defPause"};
    for (int i = 0; i < 2; ++i) {
      menus::find_dialog_title_005fbf80(resource, nullptr,
                                        &driving_state.help_sp_labels[i],
                                        kHelpSpLabels[i]);
    }
    static const char *const kHelpMpLabels[10] = {
        "lblL",     "defL",     "lblCTRL_C",  "defCTRL_C", "lblEnter",
        "defEnter", "lbl1_0",   "def1_0",     "lblF11_F12","defF11_F12",
    };
    for (int i = 0; i < 10; ++i) {
      menus::find_dialog_title_005fbf80(resource, nullptr,
                                        &driving_state.help_mp_labels[i],
                                        kHelpMpLabels[i]);
    }
    driving_close_help_dialog_00475780();
    // NR2003.exe 004739DD..00473A9B: bind the 9 HUD flag widgets (initially hidden).
    static const char *const kFlagWidgetNames[9] = {
        "flg_checkered", "flg_white",  "flg_green",
        "flg_yellow",    "flg_red",    "flg_blue",
        "flg_debris",    "flg_crossed","flg_black",
    };
    for (std::int32_t fi = 0; fi < 9; ++fi) {
      driving_state.flg_widgets[fi] =
          find_named_widget_any_kind(resource, kFlagWidgetNames[fi]);
      if (driving_state.flg_widgets[fi])
        widget_hide(driving_state.flg_widgets[fi]);
    }
    driving_state.grp_spcc_output =
        find_named_widget_any_kind(resource, "grpSpccOutput");
    driving_state.lbl_spcc_output = nullptr;
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &driving_state.lbl_spcc_output,
                                      "spccOutput");
    if (driving_state.grp_spcc_output)
      widget_hide(driving_state.grp_spcc_output);
    driving_hud_on_open(resource);
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}

#include "menus/carsetup_screen.inc"
#include "menus/hud_fkeys_laptimes.inc"
#include "menus/multiplayer_screen.inc"

// options.win (008CEB58, cache 0073FB38, controls 0073EF20, sec 008CEFE8)
const menus::WindowDialogBinding options_controls[] = {
    {"tabOptionsMode", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_tab_mode_004a23f0), 0u},
    {"radGearbox", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_rad_gearbox_004a2460), 0u},
    {"defSteerng", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 0u},
    {"defThrtl", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 2u},
    {"defBrake", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 3u},
    {"defClutch", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 4u},
    {"defShiftUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 5u},
    {"defShiftDwn", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 6u},
    {"defCockpitLook", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 7u},
    {"defRaiseArm", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 9u},
    {"defReverse", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 10u},
    {"defNeutral", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 11u},
    {"def1stGear", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 12u},
    {"def2ndGear", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 13u},
    {"def3rdGear", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 14u},
    {"def4thGear", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 15u},
    {"def5thGear", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 16u},
    {"def6thGear", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_def_control_004a2400), 17u},
    {"radJoystkDrvr", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_rad_joystick_004a25a0), 0u},
    {"chkForceFeedback", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_force_feedback_004a2710), 0u},
    {"btnUpFFStrength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_ff_strength_004a2740), 0u},
    {"btnDnFFStrength", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_ff_strength_004a2740), 1u},
    {"sliFFStrength", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_ff_strength_004a2860), 0u},
    {"btnUpFFDamping", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_ff_damping_004a27a0), 0u},
    {"btnDnFFDamping", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_ff_damping_004a27a0), 1u},
    {"sliFFDamping", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_ff_damping_004a2890), 0u},
    {"btnUpFFLatency", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_ff_latency_004a2800), 0u},
    {"btnDnFFLatency", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_ff_latency_004a2800), 1u},
    {"sliFFLatency", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_ff_latency_004a28c0), 0u},
    {"chkAutoShift", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_auto_shift_004a2530), 0u},
    {"chkAutoClutch", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_auto_clutch_004a43d0), 0u},
    {"chkBrakingHelp", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_braking_help_004a43f0), 0u},
    {"chkThrottleHelp", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_throttle_help_004a4410), 0u},
    {"chkStabilityControl", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_stability_004a4430), 0u},
    {"chkReportLapTimes", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_report_lap_times_004a4450), 0u},
    {"chkShowRacingLine", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_racing_line_004a4480), 0u},
    {"btnCalibrateJoystick(s)", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_btn_calibrate_004a2610), 0u},
    {"btnSteerOpt", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_btn_steer_opt_004a2630), 0u},
    // Graphics tab
    {"chkShadows", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 0u},
    {"chkReflectionsOnCars", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 1u},
    {"chkReflectionsOnStructures", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 2u},
    {"chkLightMaps", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 3u},
    {"chkFog", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 4u},
    {"chkSmoke", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 5u},
    {"chkDirt", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 6u},
    {"chkDust", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 7u},
    {"chkSparks", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 8u},
    {"chkSkidMarks", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 9u},
    {"chkDebris", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 10u},
    {"chkEffects", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_effects_004a26a0), 0u},
    {"chkLenseFlare", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 15u},
    {"chkTrackLighting", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 16u},
    {"chkSpecularHighlights", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 17u},
    {"chkAnimatedPitCrew", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 11u},
    {"chkSteeringWheel", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 12u},
    {"chkAnimatedObjects", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 13u},
    {"chkWindshieldBuildup", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 14u},
    {"chkDynLight", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_dyn_light_004a36d0), 0u},
    {"chkDynLightRenderCars", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_dyn_light_cars_004a3700), 0u},
    {"chkDynLightRenderIntoCockpit", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 19u},
    {"chkAllowSettingGamma", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 18u},
    {"btnMaxOpponAhdUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_max_oppon_ahead_004a2c30), 0u},
    {"btnMaxOpponAhdDwn", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_max_oppon_ahead_004a2c30), 1u},
    {"btnMaxOpponBehindUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_max_oppon_behind_004a2c70), 0u},
    {"btnMaxOpponBehindDwn", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_max_oppon_behind_004a2c70), 1u},
    {"ddnCarDetailLvl", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_car_detail_004a2fb0), 0u},
    {"ddnOpponentPitcrews", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_opp_pitcrews_004a30b0), 0u},
    {"ddnTextureFilteringQuality", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_tex_filter_004a31b0), 0u},
    {"ddnMirrorDetailLvl", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_mirror_004a2cb0), 0u},
    {"ddnTracksideObjs", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_trackside_004a2db0), 0u},
    {"ddnWorldDetailLvl", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_world_004a2eb0), 0u},
    {"ddnDynLightDist", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_dyn_light_dist_004a32b0), 0u},
    {"ddnDynLightQuality", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_dyn_light_qual_004a33b0), 0u},
    {"sliDrawingDistance", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_draw_dist_004a29b0), 0u},
    {"btnUpDrawingDistance", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_draw_dist_004a29e0), 0u},
    {"btnDnDrawingDistance", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_draw_dist_004a29e0), 1u},
    {"sliFieldOfView", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_fov_004a2ad0), 0u},
    {"btnUpFieldOfView", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_fov_004a2a30), 0u},
    {"btnDnFieldOfView", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_fov_004a2a30), 1u},
    {"sliGamma", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_gamma_004a2b50), 0u},
    {"btnUpGamma", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_gamma_004a2b00), 0u},
    {"btnDnGamma", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_gamma_004a2b00), 1u},
    {"sliBrightness", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_brightness_004a2bd0), 0u},
    {"btnUpBrightness", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_brightness_004a2b80), 0u},
    {"btnDnBrightness", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_brightness_004a2b80), 1u},
    {"btnChangeConfiguration", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_btn_change_config_004a28f0), 0u},
    {"btnRestoreGraphicsDefaults", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_btn_restore_gfx_004a3740), 0u},
    // Sound tab
    {"chkInGameAudio", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_ingame_audio_004a4140), 0u},
    {"ch3DSound", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_3d_sound_004a4170), 0u},
    {"btnUpMasterVolume", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_master_vol_004a3b00), 0u},
    {"btnDnMasterVolume", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_master_vol_004a3b00), 1u},
    {"sliVolume", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_master_vol_004a3b60), 0u},
    {"btnUpPlayerEngine", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_player_eng_004a3b90), 0u},
    {"btnDnPlayerEngine", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_player_eng_004a3b90), 1u},
    {"sliPlayerEngine", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_player_eng_004a3bf0), 0u},
    {"btnUpOpponentEngines", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_opp_eng_004a3c20), 0u},
    {"btnDnOpponentEngines", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_opp_eng_004a3c20), 1u},
    {"sliOpponentEngines", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_opp_eng_004a3c80), 0u},
    {"btnUpSpotterCrewChief", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_spotter_004a3cb0), 0u},
    {"btnDnSpotterCrewChief", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_spotter_004a3cb0), 1u},
    {"sliSpotterVolume", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_spotter_004a3d10), 0u},
    {"btnUpSkids", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_skids_004a3d40), 0u},
    {"btnDnSkids", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_skids_004a3d40), 1u},
    {"sliSkids", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_skids_004a3da0), 0u},
    {"btnUpCrashes", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_crashes_004a3dd0), 0u},
    {"btnDnCrashes", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_crashes_004a3dd0), 1u},
    {"sliCrashes", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_crashes_004a3e30), 0u},
    {"btnUpOtherEffects", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_other_fx_004a3e60), 0u},
    {"btnDnOtherEffects", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_other_fx_004a3e60), 1u},
    {"sliOtherEffects", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_other_fx_004a3ec0), 0u},
    {"btnUpUI", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_ui_vol_004a3ef0), 0u},
    {"btnDnUI", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_ui_vol_004a3ef0), 1u},
    {"sliUI", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_ui_vol_004a3f50), 0u},
    {"btnUpMaxSndsHrd", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_max_snds_004a40b0), 0u},
    {"btnDnMaxSndsHrd", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&options_btn_max_snds_004a40b0), 1u},
    {"sliMaxSndsHrd", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_sli_max_snds_004a4110), 0u},
    {"ddnOutputType", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_output_type_004a4290), 0u},
    {"ddnSpotterSupport", 0x0aaa4000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_ddn_spotter_support_004a4190), 0u},
    {"btnRestoreSoundDefaults", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&options_btn_restore_sound_004a3f80), 0u},
    // Other tab
    {"chkAutoMenuHelp", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_auto_menu_help_004a4390), 0u},
    {"chkInCarChat", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_in_car_chat_004a43b0), 0u},
    {"chkIntroExitSeq", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_intro_exit_seq), 0u},
    {"chkMenuBackgroundAnimations", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_chk_menu_bg_anims), 0u},
    {"radlapreport", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&options_rad_lap_report_004a44f0), 0u},
    {"ChatMessage01", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 1u},
    {"ChatMessage02", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 2u},
    {"ChatMessage03", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 3u},
    {"ChatMessage04", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 4u},
    {"ChatMessage05", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 5u},
    {"ChatMessage06", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 6u},
    {"ChatMessage07", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 7u},
    {"ChatMessage08", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 8u},
    {"ChatMessage09", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 9u},
    {"ChatMessage10", 0x0aaa0004u, 3u, nullptr,
     reinterpret_cast<void *>(&options_chat_message_changed_004a50c0), 10u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
ProfileCacheDescriptor options_cache = {
    "options.win", nullptr, options_controls, "options.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// Template generating a real 42-slot UIView vtable bound to each screen's cache & section.
template <ProfileCacheDescriptor *Cache, Word SectionVA,
          Word(__fastcall *OnOpen)(void *, void *) = &ui_screen_on_open_004c1290,
          Word(__fastcall *OnClose)(void *, void *) = &slot_ret0_zero,
          Word(__fastcall *OnTick)(void *, void *) = &slot_ret0_zero,
          void(__fastcall *OnEvent)(void *, void *, const Word *) =
              &ui_screen_on_event_004c1960,
          Word(__fastcall *OnAdvance)(void *, void *) = &slot_ret0_zero,
          void(__fastcall *OnBack)(void *, void *) = &ui_screen_pop_back,
          void(__fastcall *GetDims)(void *, void *, std::uint32_t *,
                                    std::uint32_t *, std::uint32_t *,
                                    std::uint32_t *, std::int32_t *) =
              &menus::application_profile_bounds_0045b040>
struct ScreenVtable {
  static void *__fastcall get_cache(void *, void *) { return Cache; }
  static void *__fastcall get_section(void *, void *) {
    return arena_cell(SectionVA);
  }
  static inline const void *const table[42] = {
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [ 0] +0x00
      reinterpret_cast<const void *>(&slot_ret16_zero), // [ 1] +0x04
      reinterpret_cast<const void *>(&slot_ret4_zero),  // [ 2] +0x08
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [ 3] +0x0c
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [ 4] +0x10
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [ 5] +0x14
      reinterpret_cast<const void *>(&slot_ret4_zero),  // [ 6] +0x18
      reinterpret_cast<const void *>(
          &menus::destroy_application_profile_005fb750),// [ 7] +0x1c
      reinterpret_cast<const void *>(OnOpen),           // [ 8] +0x20 onOpen
      reinterpret_cast<const void *>(OnClose),          // [ 9] +0x24 onClose
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [10] +0x28
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [11] +0x2c
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [12] +0x30
      reinterpret_cast<const void *>(OnTick),           // [13] +0x34 onTick
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [14] +0x38 onDeactivate
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [15] +0x3c onTick
      reinterpret_cast<const void *>(OnEvent),          // [16] +0x40 onEvent
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [17] +0x44
      reinterpret_cast<const void *>(
          &menus::push_application_view_005fafa0),      // [18] +0x48 pushView
      reinterpret_cast<const void *>(
          &menus::pop_application_view_005fb000),       // [19] +0x4c popView
      reinterpret_cast<const void *>(
          &menus::clear_application_view_005fb020),     // [20] +0x50 clearView
      reinterpret_cast<const void *>(
          &menus::replace_application_view_005fafd0),   // [21] +0x54 replaceView
      reinterpret_cast<const void *>(
          &menus::prepare_application_profile_005faec0),// [22] +0x58 prepare
      reinterpret_cast<const void *>(
          &menus::finish_application_profile_005faf20), // [23] +0x5c finish
      reinterpret_cast<const void *>(
          &menus::run_application_profile_005faf50),    // [24] +0x60 run
      reinterpret_cast<const void *>(GetDims),          // [25] +0x64 getDims
      reinterpret_cast<const void *>(&get_cache),       // [26] +0x68 getCache
      reinterpret_cast<const void *>(&get_section),     // [27] +0x6c getSection
      reinterpret_cast<const void *>(&slot_ret0_one),   // [28] +0x70 canActivate
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [29] +0x74
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [30] +0x78
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [31] +0x7c
      reinterpret_cast<const void *>(OnBack),           // [32] +0x80 onBack
      reinterpret_cast<const void *>(OnAdvance),        // [33] +0x84 onDone/onAdvance
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [34] +0x88 onChat
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [35] +0x8c
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [36] +0x90
      reinterpret_cast<const void *>(&slot_ret4_zero),  // [37] +0x94
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [38] +0x98
      reinterpret_cast<const void *>(&slot_ret4_zero),  // [39] +0x9c
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [40] +0xa0
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [41] +0xa4
  };
};

// --- Main Menu (NR2003.exe 008C5BD0, stock vtable 006F0D70, cache 0073BCF8) ---

// NR2003.exe 0048930E / 004A28F0: launch config.exe "<exe_name>" -nointro and exit view loop.
void launch_config_exe_0048930e() {
  const auto &main_state = game_main_state_00894ce4;
  if (main_state.argument_count <= 0 || !main_state.arguments ||
      !main_state.arguments[0])
    return;
  char command[260] = {};
  const char *const arg0 = main_state.arguments[0];
  const char *const slash = std::strrchr(arg0, '\\');
  const char *const exe_name = slash ? (slash + 1) : arg0;
  std::snprintf(command, sizeof(command), "config.exe \"%s\" -nointro",
                exe_name);
  request_launch_005f5120("config.exe", command, 0);
  menus::clear_application_view_005fb020();
}

// NR2003.exe 00489130: Main Menu button dispatch (all 11 button IDs 0..10).
void __fastcall main_menu_button_00489130(void *, void *, Word button_id) {
  switch (button_id) {
  case 0u: // btnPlayerInfo -> player.win (008CF128)
    push_screen_view_005fb3b0(arena_cell(0x008cf128u));
    break;
  case 1u: // btnOpponentMgr -> oppmgr.win (008CE040)
    field<Word>(arena_cell(0x008cea3cu)) = 0u;
    push_screen_view_005fb3b0(arena_cell(0x008ce040u));
    break;
  case 2u: // btnOptions -> options.win (008CEB58)
    push_screen_view_005fb3b0(arena_cell(0x008ceb58u));
    break;
  case 3u: // btnTutorials -> lessons.win (008C4DB8)
    push_screen_view_005fb3b0(arena_cell(0x008c4db8u));
    break;
  case 4u: // btnViewReplay -> replay.win (008CF768)
    push_screen_view_005fb3b0(arena_cell(0x008cf768u));
    break;
  case 5u: // btnTestingSession -> testing screen (008D63B0)
    push_screen_view_005fb3b0(arena_cell(0x008d63b0u));
    break;
  case 6u: // btnSingleRace -> single race screen (008D6CF0)
    push_screen_view_005fb3b0(arena_cell(0x008d6cf0u));
    break;
  case 7u: // btnChampionship -> championship screen (008D7A68)
    push_screen_view_005fb3b0(arena_cell(0x008d7a68u));
    break;
  case 8u: // btnMultiplayer -> multi.win (008CD6C0)
    field<std::uint8_t>(arena_cell(0x008c5c41u)) = 1u;
    push_screen_view_005fb3b0(arena_cell(0x008cd6c0u));
    break;
  case 9u: // btnExit -> exit application view loop (004892FD -> 00489120)
    menus::clear_application_view_005fb020();
    break;
  case 10u: // btnConfig3DGraphics (0048930E -> 005F5120)
    launch_config_exe_0048930e();
    break;
  default:
    break;
  }
}

// NR2003.exe 00489460: select active series, update txtActiveSeries label,
// and load series\<dir>\mainback.stp onto the background bitmap control.
void main_menu_select_series_00489460(void *self, std::int32_t idx) {
  if (!self)
    return;
  const std::int32_t count = series_count_0056c030();
  if (count <= 0)
    return;
  if (idx < 0 || idx >= count)
    idx = 0;
  if (idx == field<std::int32_t>(self, 0x55))
    return;
  const char *const dir = series_directory_0056c0c0(idx);
  if (dir)
    menus::change_profile_series_00445150(dir);
  if (void *const lbl = field<void *>(self, 0x50)) {
    const char *const name = series_given_name_0056c090(idx);
    label_set_text(lbl, name ? name : "");
  }
  if (void *const bg = field<void *>(self, 0x44)) {
    if (void *const old_res = field<void *>(self, 0x48)) {
      if (auto *const rm = menus::resource_manager_00611db0())
        rm->release_00612950(old_res);
      field<void *>(self, 0x48) = nullptr;
    }
    void *new_res = nullptr;
    if (dir && dir[0] != '\0') {
      if (auto *const rm = menus::resource_manager_00611db0()) {
        char dir_path[0x404] = {};
        std::snprintf(dir_path, sizeof(dir_path), "%s\\%s",
                      series_root_0056c020(), dir);
        new_res = rm->load_00612160(dir_path, "mainback.stp");
      }
    }
    field<void *>(self, 0x48) = new_res;
    if (auto *const bvt = field<void *const *>(bg, 0); bvt && bvt[0x80 / 4]) {
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          bvt[0x80 / 4])(bg, nullptr, new_res);
    }
  }
  field<std::int32_t>(self, 0x55) = idx;
}

// NR2003.exe 00489400 / 00489430: Main Menu left/right series selector arrows.
void __fastcall main_menu_left_arrow_00489400(void *self, void *) {
  const std::int32_t count = series_count_0056c030();
  const std::int32_t cur = field<std::int32_t>(self, 0x55);
  if (count <= 0 || cur == -1)
    return;
  main_menu_select_series_00489460(self, (cur + count - 1) % count);
}

void __fastcall main_menu_right_arrow_00489430(void *self, void *) {
  const std::int32_t count = series_count_0056c030();
  const std::int32_t cur = field<std::int32_t>(self, 0x55);
  if (count <= 0 || cur == -1)
    return;
  main_menu_select_series_00489460(self, (cur + 1) % count);
}

// NR2003.exe 0073BB88: Main Menu control binding table (all 13 buttons).
const menus::WindowDialogBinding main_menu_controls_0073bb88[14] = {
    {"btnPlayerInfo", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 0u},
    {"btnOpponentMgr", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 1u},
    {"btnOptions", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 2u},
    {"btnTutorials", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 3u},
    {"btnViewReplay", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 4u},
    {"btnTestingSession", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 5u},
    {"btnSingleRace", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 6u},
    {"btnChampionship", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 7u},
    {"btnMultiplayer", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 8u},
    {"btnExit", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 9u},
    {"btnLeftArrow", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&main_menu_left_arrow_00489400), 0u},
    {"btnRightArrow", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&main_menu_right_arrow_00489430), 0u},
    {"btnConfig3DGraphics", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&main_menu_button_00489130), 10u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// NR2003.exe 0073BCF8: Main Menu ProfileCache descriptor.
ProfileCacheDescriptor main_menu_profile_cache_0073bcf8 = {
    "mainmenu.win",
    nullptr,
    main_menu_controls_0073bb88,
    "mainmenu.lyt",
    nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280,
};

// NR2003.exe 00488A60 / 00488B60: Main Menu onOpen + series selector binding.
Word __fastcall main_menu_on_open_00488a60(void *self, void *) {
  field<std::uint8_t>(self, 0x54) = 1u;
  field<std::uint8_t>(self, 0x59) = 0u;
  field<std::int32_t>(self, 0x55) = -1;
  field<void *>(self, 0x44) = nullptr;
  field<void *>(self, 0x48) = nullptr;
  field<void *>(self, 0x28) = arena_cell(0x008c5c44u);
  if (void *const resource = field<void *>(self, 0x20)) {
    void *bg = nullptr;
    void *grp_series = nullptr;
    void *txt_series = nullptr;
    if (!find_widget_by_kind(resource, &bg, "background", 9u))
      find_widget_by_kind(resource, &bg, "background", 0x19u);
    find_widget_by_kind(resource, &grp_series, "grpActiveSeries", 0x16u);
    menus::find_dialog_title_005fbf80(resource, nullptr, &txt_series,
                                      "txtActiveSeries");
    field<void *>(self, 0x44) = bg;
    field<void *>(self, 0x4c) = grp_series;
    field<void *>(self, 0x50) = txt_series;
    std::int32_t idx = 0;
    if (const char *const dir = profile_series_directory_00445140()) {
      if (!find_series_directory_0056c190(dir, &idx))
        idx = 0;
    }
    const std::int32_t count = series_count_0056c030();
    if (count > 0) {
      main_menu_select_series_00489460(self, idx);
      if (count < 2 && grp_series)
        widget_hide(grp_series);
    } else if (txt_series) {
      label_set_text(txt_series, "NASCAR Racing 2003 Season");
    }
  }
  return 1u;
}

// NR2003.exe 00488C20: Main Menu onClose — detach and release mainback.stp.
Word __fastcall main_menu_on_close_00488c20(void *self, void *) {
  if (self) {
    if (void *const bg = field<void *>(self, 0x44)) {
      if (auto *const bvt = field<void *const *>(bg, 0); bvt && bvt[0x80 / 4]) {
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            bvt[0x80 / 4])(bg, nullptr, nullptr);
      }
      field<void *>(self, 0x44) = nullptr;
    }
    if (void *const res = field<void *>(self, 0x48)) {
      if (auto *const rm = menus::resource_manager_00611db0())
        rm->release_00612950(res);
      field<void *>(self, 0x48) = nullptr;
    }
  }
  return 1u;
}
#endif

// Fallback/Server 42-slot UIView vtable (exact ret N cleanup, zero Main pull-in).
const void *const ui_view_vtable[42] = {
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [ 0] +0x00
    reinterpret_cast<const void *>(&slot_ret16_zero), // [ 1] +0x04
    reinterpret_cast<const void *>(&slot_ret4_zero),  // [ 2] +0x08
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [ 3] +0x0c
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [ 4] +0x10
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [ 5] +0x14
    reinterpret_cast<const void *>(&slot_ret4_zero),  // [ 6] +0x18
#if !defined(NR2003_SERVER_FOREGROUND)
    reinterpret_cast<const void *>(
        &menus::destroy_application_profile_005fb750),// [ 7] +0x1c
    reinterpret_cast<const void *>(
        &ui_screen_on_open_004c1290),                 // [ 8] +0x20
#else
    reinterpret_cast<const void *>(&slot_ret4_dtor),  // [ 7] +0x1c
    reinterpret_cast<const void *>(&slot_ret0_one),   // [ 8] +0x20
#endif
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [ 9] +0x24
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [10] +0x28
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [11] +0x2c
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [12] +0x30
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [13] +0x34
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [14] +0x38
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [15] +0x3c
#if !defined(NR2003_SERVER_FOREGROUND)
    reinterpret_cast<const void *>(
        &ui_screen_on_event_004c1960),                // [16] +0x40
#else
    reinterpret_cast<const void *>(&slot_ret4_zero),  // [16] +0x40
#endif
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [17] +0x44
#if !defined(NR2003_SERVER_FOREGROUND)
    reinterpret_cast<const void *>(
        &menus::push_application_view_005fafa0),      // [18] +0x48
    reinterpret_cast<const void *>(
        &menus::pop_application_view_005fb000),       // [19] +0x4c
    reinterpret_cast<const void *>(
        &menus::clear_application_view_005fb020),     // [20] +0x50
    reinterpret_cast<const void *>(
        &menus::replace_application_view_005fafd0),   // [21] +0x54
    reinterpret_cast<const void *>(
        &menus::prepare_application_profile_005faec0),// [22] +0x58
    reinterpret_cast<const void *>(
        &menus::finish_application_profile_005faf20), // [23] +0x5c
    reinterpret_cast<const void *>(
        &menus::run_application_profile_005faf50),    // [24] +0x60
    reinterpret_cast<const void *>(
        &menus::application_profile_bounds_0045b040), // [25] +0x64
#else
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [18] +0x48
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [19] +0x4c
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [20] +0x50
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [21] +0x54
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [22] +0x58
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [23] +0x5c
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [24] +0x60
    reinterpret_cast<const void *>(&slot_ret20_dims), // [25] +0x64
#endif
    reinterpret_cast<const void *>(&slot_ret0_null),  // [26] +0x68
    reinterpret_cast<const void *>(&slot_ret0_null),  // [27] +0x6c
    reinterpret_cast<const void *>(&slot_ret0_one),   // [28] +0x70
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [29] +0x74
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [30] +0x78
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [31] +0x7c
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [32] +0x80
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [33] +0x84
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [34] +0x88
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [35] +0x8c
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [36] +0x90
    reinterpret_cast<const void *>(&slot_ret4_zero),  // [37] +0x94
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [38] +0x98
    reinterpret_cast<const void *>(&slot_ret4_zero),  // [39] +0x9c
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [40] +0xa0
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [41] +0xa4
};

// Base UIWindow/ApplicationProfile ctor (Server 005FAE90 / Main 005FB380).
void init_application_profile(std::uint8_t *obj, std::uint8_t flag) {
#if !defined(NR2003_SERVER_FOREGROUND)
  menus::initialize_application_profile_005fb380(obj, nullptr, flag);
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<Word>(obj, 0x20) = 0u;
  field<std::uint8_t>(obj, 0x32) = 0u;
  field<std::uint8_t>(obj, 0x30) = flag;
  field<Word>(obj, 0x28) = 0u;
#endif
}

// Base UIWindow/ApplicationProfile dtor (Server 005FA970 / Main 005FAE60).
void dispose_application_profile(std::uint8_t *obj) {
#if !defined(NR2003_SERVER_FOREGROUND)
  menus::dispose_application_profile_005fae60(obj, nullptr);
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<std::uint8_t>(obj, 0x31) = 0u;
#endif
}

// Initialize an empty ResourceTree header (count at +0, sentinel at +4..+0x10).
void init_empty_tree(std::uint8_t *tree) {
  field<Word>(tree, 0x00) = 0u;
  field<Word>(tree, 0x04) = 0u;
  field<Word>(tree, 0x08) = 0u;
  field<Word>(tree, 0x0c) = 0u;
  field<Word>(tree, 0x10) = 0u;
  field<void *>(tree, 0x08) = tree + 4;
}

void free_tree_nodes(menus::ResourceNodeBase *node) {
  if (!node)
    return;
  free_tree_nodes(node->left);
  node->left = nullptr;
  free_tree_nodes(node->right);
  node->right = nullptr;
  ::_memFree(node);
}

void destroy_tree(std::uint8_t *tree) {
  auto *const root = field<menus::ResourceNodeBase *>(tree, 0x0c);
  if (root)
    free_tree_nodes(root);
  field<void *>(tree, 0x0c) = nullptr;
  field<Word>(tree, 0x00) = 0u;
}

// Common screen base with voice holder (Server 0047C5A0 / Main 0047C5D0).
void init_holder_screen_base(std::uint8_t *obj) {
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<const void *>(obj, 0x44) = generic_subobject_vtable;
  field<Word>(obj, 0x48) = 0u;
  clear_voice_holder(obj + 0x4c);
  field<Word>(obj, 0x50) = 0u;
  field<Word>(obj, 0x54) = 0u;
}

// Common screen base dtor (Server 0047C5F0 / Main 0047C620).
void destroy_holder_screen_base(std::uint8_t *obj) {
  field<const void *>(obj, 0x00) = ui_view_vtable;
  release_voice_holder(obj + 0x4c);
  dispose_application_profile(obj);
}

// Spotter event base ctor (Server/Main 004501A0).
void init_spotter_event(Word obj_addr, const char *name, Word event_id,
                        Word priority, Word arg4, Word arg5) {
  auto *const obj = arena_cell(obj_addr);
  field<Word>(arena_cell(LOW_INIT_IMG(0x0089e3e0u, 0x0089d450u))) = 0u;
  field<const void *>(obj, 0x00) = spotter_vtable;
  field<const char *>(obj, 0x04) = name;
  field<Word>(obj, 0x08) = event_id;
  field<Word>(obj, 0x0c) = priority;
  field<Word>(obj, 0x10) = arg4;
  field<Word>(obj, 0x14) = arg5;
}

// Garage/setup screen base ctor (Server 0047CB00 / Main 0047CB30).
void init_setup_screen_base(std::uint8_t *obj) {
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  field<const void *>(obj, 0x00) = ui_view_vtable;
  init_empty_tree(obj + 0x70);
  init_empty_tree(obj + 0x88);
  init_empty_tree(obj + 0xa0);
  field<Word>(obj, 0xb8) = 0u;
  field<std::uint8_t>(obj, 0xbc) = 0u;
  construct_vehicle_setup(obj + 0x4e2);
  construct_vehicle_setup(obj + 0x13df);
  construct_vehicle_setup(obj + 0x22dc);
  field<std::uint8_t>(obj, 0x3247) = 0u;
  clear_voice_holder(obj + 0x4689);
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<Word>(obj, 0x28) = 0u;
  field<Word>(obj, 0x2c) = 4u;
  field<Word>(obj, 0x468d) = 0u;
  field<Word>(obj, 0x4691) = 0u;
}

// Garage/setup screen base dtor (Server 0047CBD0 / Main 0047CC00).
void destroy_setup_screen_base(std::uint8_t *obj) {
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<Word>(obj, 0x28) = 0u;
  release_voice_holder(obj + 0x4689);
  destroy_tree(obj + 0xa0);
  destroy_tree(obj + 0x88);
  destroy_tree(obj + 0x70);
  dispose_application_profile(obj);
}

void __cdecl noop_atexit() {}

// --- atexit callbacks ---

void __cdecl atexit_004597c0() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b1ae9u, 0x008b0b59u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b1af0u, 0x008b0b60u));
  destroy_tree(obj + 0x48);
  field<const void *>(obj, 0x00) = ui_view_vtable;
  dispose_application_profile(obj);
}

void __cdecl atexit_00463480() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b5734u, 0x008b47a4u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b5770u, 0x008b47e0u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  dispose_application_profile(obj);
}

void __cdecl atexit_00465f30() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b5a24u, 0x008b4a94u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b5a80u, 0x008b4af0u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  release_voice_holder(obj + 0x54);
  dispose_application_profile(obj);
}

void __cdecl atexit_00466780() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b5b28u, 0x008b4b98u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b5b38u, 0x008b4ba8u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<Word>(obj, 0x28) = 0u;
  release_voice_holder(obj + 0x25c6);
  dispose_application_profile(obj);
}

void __cdecl atexit_00469f30() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b8354u, 0x008b73c4u), 1u))
    return;
  auto *const base = arena_cell(LOW_INIT_IMG(0x008b8860u, 0x008b78d0u));
  for (int i = 2; i >= 0; --i) {
    auto *const elem = base + static_cast<std::size_t>(i) * 0x52u;
    field<const void *>(elem, 0x00) = generic_subobject_vtable;
    destroy_tree(elem + 0x3a);
  }
}

void __cdecl atexit_0046aaa0() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b8355u, 0x008b73c5u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b85d8u, 0x008b7648u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<Word>(obj, 0x28) = 0u;
  destroy_tree(obj + 0xb6);
  dispose_application_profile(obj);
}

void __cdecl atexit_004734a0() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b8f08u, 0x008b7f78u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b8f40u, 0x008b7fb0u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<Word>(obj, 0x28) = 0u;
  destroy_holder_screen_base(obj);
}

void __cdecl atexit_00473520() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b8f08u, 0x008b7f78u), 2u))
    return;
  auto *const arr = arena_cell(LOW_INIT_IMG(0x008b8f14u, 0x008b7f84u));
  if (void *const ptr = field<void *>(arr, 0x0c)) {
    ::_memFree(ptr);
    field<void *>(arr, 0x0c) = nullptr;
    field<Word>(arr, 0x00) = 0u;
    field<Word>(arr, 0x04) = 0u;
  }
}

void __cdecl atexit_004735a0() {
  acquire_guard(LOW_INIT_IMG(0x008b8f08u, 0x008b7f78u), 4u);
}

void __cdecl atexit_00477240() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b96a1u, 0x008b8711u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b96b0u, 0x008b8720u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<Word>(obj, 0x28) = 0u;
  field<const void *>(obj, 0x288) = generic_subobject_vtable;
  field<Word>(obj, 0x2c9) = 0u;
  field<Word>(obj, 0x2cd) = 0u;
  field<Word>(obj, 0x28c) = 0u;
  field<const void *>(obj, 0x24f) = generic_subobject_vtable;
  field<std::uint8_t>(obj, 0x253) = 0u;
  for (std::size_t off = 0x254; off <= 0x27c; off += 4)
    field<Word>(obj, off) = 0u;
  field<Word>(obj, 0x280) = 0xfa0u;
  field<const void *>(obj, 0xa6) = generic_subobject_vtable;
  field<const void *>(obj, 0x81) = generic_subobject_vtable;
  destroy_tree(obj + 0x86);
  field<Word>(obj, 0x9a) = 0u;
  field<const void *>(obj, 0x60) = generic_subobject_vtable;
  destroy_tree(obj + 0x65);
  field<Word>(obj, 0x79) = 0u;
  destroy_holder_screen_base(obj);
}

void __cdecl atexit_00483ed0() {
  if (!acquire_guard(LOW_INIT_IMG(0x008b9ebcu, 0x008b8f2cu), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b9ed8u, 0x008b8f48u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  destroy_setup_screen_base(obj);
}

void __cdecl atexit_00484d40() {
  if (!acquire_guard(LOW_INIT_IMG(0x008be5a8u, 0x008bd618u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008be5e0u, 0x008bd650u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  destroy_setup_screen_base(obj);
}

void __cdecl atexit_00486df0() {
  if (!acquire_guard(LOW_INIT_IMG(0x008c4d00u, 0x008c3d70u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008c4d08u, 0x008c3d78u));
  field<Word>(obj, 0x28) = 0u;
  field<const void *>(obj, 0x00) = ui_view_vtable;
  dispose_application_profile(obj);
}

void __cdecl atexit_00487270() {
  if (!acquire_guard(LOW_INIT_IMG(0x008c4db0u, 0x008c3e20u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008c4db8u, 0x008c3e28u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<Word>(obj, 0x28) = 0u;
  destroy_tree(obj + 0x44);
  dispose_application_profile(obj);
}

void __cdecl atexit_00488920() {
  if (!acquire_guard(LOW_INIT_IMG(0x008c5b30u, 0x008c4ba0u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008c5bd0u, 0x008c4c40u));
  field<const void *>(obj, 0x00) = ui_view_vtable;
  field<Word>(obj, 0x28) = 0u;
  release_voice_holder(obj + 0x5a);
  dispose_application_profile(obj);
}

void __cdecl atexit_00491ab0() {
  if (!acquire_guard(LOW_INIT_IMG(0x008cc4deu, 0x008cb54eu), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008cd6c0u, 0x008cc728u));
  field<Word>(obj, 0x28) = 0u;
  field<const void *>(obj, 0x00) = ui_view_vtable;
  dispose_application_profile(obj);
}

void __cdecl atexit_00497a70() {
  if (!acquire_guard(LOW_INIT_IMG(0x008ce030u, 0x008cd0a0u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008ce040u, 0x008cd0b0u));
  destroy_tree(obj + 0x1b6);
  auto *const sentinel = obj + 0x18e;
  auto *node = field<std::uint8_t *>(sentinel, 4);
  while (node && node != sentinel && field<Word>(obj, 0x196) != 0) {
    auto *const next = field<std::uint8_t *>(node, 4);
    auto *const prev = field<std::uint8_t *>(node, 0);
    field<std::uint8_t *>(prev, 4) = next;
    field<std::uint8_t *>(next, 0) = prev;
    field<void *>(node, 4) = nullptr;
    field<void *>(node, 0) = nullptr;
    ::_memFree(node);
    field<Word>(obj, 0x196) = field<Word>(obj, 0x196) - 1u;
    node = next;
  }
  field<const void *>(obj, 0x00) = ui_view_vtable;
  dispose_application_profile(obj);
}

void __cdecl atexit_0049d310() {
  if (!acquire_guard(LOW_INIT_IMG(0x008cea98u, 0x008cdb08u), 1u))
    return;
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008ceb58u, 0x008cdbc8u));
  constexpr std::size_t tree_offsets[10] = {
      0x44c, 0x430, 0x2c1, 0x2a1, 0x281, 0x265, 0x249, 0x1e1, 0x1c5, 0x1a9};
  for (std::size_t off : tree_offsets)
    destroy_tree(obj + off);
  field<const void *>(obj, 0x00) = ui_view_vtable;
  dispose_application_profile(obj);
}

} // namespace

#if !defined(NR2003_SERVER_FOREGROUND)
bool evaluate_stock_camera_pose(std::int32_t stock_kind,
                                std::int32_t focus_car_idx,
                                bool replay_active,
                                StockCameraPose *out_pose,
                                float *chopper_pos_xyz,
                                float *chopper_vel_xyz,
                                bool *chopper_valid, float dt_sec) {
  return evaluate_stock_camera_pose_impl(stock_kind, focus_car_idx,
                                         replay_active, out_pose,
                                         chopper_pos_xyz, chopper_vel_xyz,
                                         chopper_valid, dt_sec);
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
// Server 00415040: initialize replay/sound buffer descriptor at 0079B628.
void __cdecl cpp_initializer_00415040() {
  field<Word>(arena_cell(0x007a5821u)) = 0x8000u;
  field<Word>(arena_cell(0x0079c019u)) = 0u;
  field<Word>(arena_cell(0x0079c01du)) = 0u;
  field<const void *>(arena_cell(0x0079b628u)) = generic_subobject_vtable;
  register_atexit(noop_atexit);
}
#endif

// Server/Main 0044B8B0: event listener descriptor bound to LEADER spotter.
void __cdecl cpp_initializer_0044b8b0() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008988b4u, 0x00897924u));
  field<Word>(obj, 0x04) = 0u;
  field<const void *>(obj, 0x00) = event_listener_vtable;
  field<void *>(obj, 0x08) = arena_cell(LOW_INIT_IMG(0x008989d4u, 0x00897a44u));
  field<const void *>(obj, 0x0c) =
      reinterpret_cast<const void *>(&event_listener_cb_0044b8f0);
}

// Server/Main 0044FD80..00450100: 15 spotter event handler descriptors.
void __cdecl cpp_initializer_0044fd80() {
  init_spotter_event(LOW_INIT_IMG(0x0089b914u, 0x0089a984u), "PACE CAR", 9u,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_0044fdc0() {
  init_spotter_event(LOW_INIT_IMG(0x0089bee8u, 0x0089af58u),
                     "PASS FOR POSITION", 1u, 0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_0044fe00() {
  init_spotter_event(LOW_INIT_IMG(0x0089bf18u, 0x0089af88u), "HI LO", 0u,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_0044fe40() {
  init_spotter_event(LOW_INIT_IMG(0x0089bd48u, 0x0089adb8u),
                     "POSITIONAL AWARENESS", 2u, 0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_0044fe80() {
  init_spotter_event(LOW_INIT_IMG(0x0089be90u, 0x0089af00u), "SF CROSSING", 3u,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_0044fec0() {
  init_spotter_event(LOW_INIT_IMG(0x008989a0u, 0x00897a10u), "FUEL", 7u,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_0044ff00() {
  init_spotter_event(LOW_INIT_IMG(0x0089d068u, 0x0089c0d8u), "SERVICING", 0xcu,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_0044ff40() {
  init_spotter_event(LOW_INIT_IMG(0x0089bf70u, 0x0089afe0u), "CAR DAMAGE", 6u,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_0044ff80() {
  const auto rate = static_cast<Word>(query_task_rate());
  init_spotter_event(LOW_INIT_IMG(0x0089be5cu, 0x0089aeccu), "CAR_CONDITION",
                     0x10u, 0xffffffffu, 0u, rate);
}

void __cdecl cpp_initializer_0044ffc0() {
  init_spotter_event(LOW_INIT_IMG(0x0089bcc8u, 0x0089ad38u), "FLAG", 4u,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_00450000() {
  init_spotter_event(LOW_INIT_IMG(0x0089b94cu, 0x0089a9bcu), "START", 0xdu,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_00450040() {
  init_spotter_event(LOW_INIT_IMG(0x008989d4u, 0x00897a44u), "LEADER", 8u,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_00450080() {
  init_spotter_event(LOW_INIT_IMG(0x0089d270u, 0x0089c2e0u), "INCIDENT", 5u,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_004500c0() {
  init_spotter_event(LOW_INIT_IMG(0x00898f08u, 0x00897f78u), "PITS", 0xau,
                     0xffffffffu, 0u, 0u);
}

void __cdecl cpp_initializer_00450100() {
  init_spotter_event(LOW_INIT_IMG(0x0089d158u, 0x0089c1c8u), "PACEORDER", 0x11u,
                     0xffffffffu, 0u, 0u);
}

// Server/Main 00452C00: event listener descriptor bound to FUEL spotter.
void __cdecl cpp_initializer_00452c00() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x0089e40cu, 0x0089d47cu));
  field<Word>(obj, 0x04) = 0u;
  field<const void *>(obj, 0x00) = event_listener_vtable;
  field<void *>(obj, 0x08) = arena_cell(LOW_INIT_IMG(0x008989a0u, 0x00897a10u));
  field<const void *>(obj, 0x0c) =
      reinterpret_cast<const void *>(&event_listener_cb_00452c60);
}

// Server/Main 00453010: install vtable at 008A29A8 / 008A3938.
void __cdecl cpp_initializer_00453010() {
  field<const void *>(arena_cell(LOW_INIT_IMG(0x008a3938u, 0x008a29a8u))) =
      generic_subobject_vtable;
}

// Server/Main 00459790: bestlaps.win UI screen at 008B0B60 / 008B1AF0.
void __cdecl cpp_initializer_00459790() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b1af0u, 0x008b0b60u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  field<Word>(obj, 0x48) = 0u;
  menus::initialize_node_base_0045b1f0(
      reinterpret_cast<menus::ResourceNodeBase *>(obj + 0x4c));
  field<void *>(obj, 0x50) = obj + 0x4c;
  field<Word>(obj, 0x7a) = 0xffffffffu;
  field<Word>(obj, 0x7e) = 0xffffffffu;
  field<void *>(obj, 0x74) = obj + 0x110;
  field<std::uint8_t>(obj, 0x78) = 0u;
  field<std::uint8_t>(obj, 0x79) = 0u;
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&bestlaps_cache, 0x008b2130u, &bestlaps_on_open_004599d0,
                   &bestlaps_on_close_00459a20>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif

  translate_text_to_ascii(0x2d52u,
                          arena_cell(LOW_INIT_IMG(0x008b20e8u, 0x008b1158u)),
                          0x20u);
  translate_text_to_ascii(0x2d53u,
                          arena_cell(LOW_INIT_IMG(0x008b2108u, 0x008b1178u)),
                          0x20u);
  translate_text_to_ascii(0x2710u,
                          arena_cell(LOW_INIT_IMG(0x008b1b80u, 0x008b0bf0u)),
                          0x20u);
  translate_text_to_ascii(0x2710u,
                          arena_cell(LOW_INIT_IMG(0x008b1ba0u, 0x008b0c10u)),
                          0x20u);
  translate_text_to_ascii(0x2710u,
                          arena_cell(LOW_INIT_IMG(0x008b1bc0u, 0x008b0c30u)),
                          0x20u);
  translate_text_to_ascii(0x2710u,
                          arena_cell(LOW_INIT_IMG(0x008b1be0u, 0x008b0c50u)),
                          0x20u);

  register_atexit(atexit_004597c0);
}

// Server/Main 0045F8E0: HUD/telemetry panel #3 at 008B3BF0 / 008B4B80.
void __cdecl cpp_initializer_0045f8e0() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b4b80u, 0x008b3bf0u));
  field<std::uint8_t>(obj, 0x327) = 1u;
  field<Word>(obj, 0x04) = 0u;
  field<std::uint8_t>(obj, 0x328) = 0u;
  for (std::size_t off = 0x32e; off <= 0x352; off += 4)
    field<Word>(obj, off) = 0u;
  field<Word>(obj, 0x362) = 0xffffffffu;
  field<const void *>(obj, 0x00) = hud_panel_vtable;
}

// Server/Main 00460A50: HUD/telemetry panel #5 at 008B37E0 / 008B4770.
void __cdecl cpp_initializer_00460a50() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b4770u, 0x008b37e0u));
  field<Word>(obj, 0x04) = 0u;
  field<std::uint8_t>(obj, 0x327) = 1u;
  field<std::uint8_t>(obj, 0x328) = 0u;
  std::memset(obj + 0x37a, 0, 0x40u);
  field<const void *>(obj, 0x00) = hud_panel_vtable;
  for (std::size_t i = 0; i < 4u; ++i) {
    const std::size_t base = 0x34a + i * 4u;
    field<Word>(obj, base - 0x20u) = 0u;
    field<Word>(obj, base) = 0u;
    field<Word>(obj, base - 0x10u) = 0u;
    field<Word>(obj, base + 0x10u) = 0u;
    field<Word>(obj, base + 0x20u) = 0u;
    field<Word>(obj, base + 0x70u) = 0u;
  }
}

// Server/Main 00460F30: HUD/telemetry panel #6 at 008B3150 / 008B40E0.
void __cdecl cpp_initializer_00460f30() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b40e0u, 0x008b3150u));
  field<std::uint8_t>(obj, 0x327) = 1u;
  field<Word>(obj, 0x04) = 0u;
  field<std::uint8_t>(obj, 0x328) = 0u;
  field<Word>(obj, 0x32a) = 0u;
  field<Word>(obj, 0x32e) = 0u;
  field<Word>(obj, 0x332) = 0u;
  field<Word>(obj, 0x336) = 0u;
  field<const void *>(obj, 0x00) = hud_panel_vtable;
}

// Server/Main 004612A0: HUD/telemetry panel #7 at 008B2E18 / 008B3DA8.
void __cdecl cpp_initializer_004612a0() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b3da8u, 0x008b2e18u));
  field<std::uint8_t>(obj, 0x327) = 1u;
  field<Word>(obj, 0x04) = 0u;
  field<std::uint8_t>(obj, 0x328) = 0u;
  field<Word>(obj, 0x32a) = 0u;
  field<Word>(obj, 0x32e) = 0u;
  field<const void *>(obj, 0x00) = hud_panel_vtable;
}

// Server/Main 00461600: HUD/telemetry panel #8 at 008B3498 / 008B4428.
void __cdecl cpp_initializer_00461600() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b4428u, 0x008b3498u));
  field<std::uint8_t>(obj, 0x327) = 1u;
  field<Word>(obj, 0x04) = 0u;
  field<std::uint8_t>(obj, 0x328) = 0u;
  field<Word>(obj, 0x32a) = 0u;
  field<Word>(obj, 0x32e) = 0u;
  field<const void *>(obj, 0x00) = hud_panel_vtable;
}

// Server/Main 004626C0: HUD/telemetry panel #1 at 008B1B20 / 008B3D10.
void __cdecl cpp_initializer_004626c0() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b3d10u, 0x008b1b20u));
  field<const void *>(obj, 0x00) = hud_panel_vtable;
  std::memset(obj + 0x04, 0, 14u * sizeof(Word));
}

// Server/Main 00462730: HUD/telemetry panel #2 at 008B1578 / 008B3768.
void __cdecl cpp_initializer_00462730() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b3768u, 0x008b1578u));
  field<Word>(obj, 0x10) = 0xffffffffu;
  field<Word>(obj, 0x04) = 0u;
  field<Word>(obj, 0x08) = 0u;
  field<Word>(obj, 0x25c) = 0u;
  field<Word>(obj, 0x260) = 0u;
  field<std::uint8_t>(obj, 0x264) = 0u;
  field<Word>(obj, 0x26d) = 0u;
  field<std::uint8_t>(obj, 0x271) = 1u;
  field<const void *>(obj, 0x00) = hud_panel_vtable;
}

// Server/Main 00462780: HUD/telemetry panel #4 at 008B11F0 / 008B33E0.
void __cdecl cpp_initializer_00462780() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b33e0u, 0x008b11f0u));
  field<Word>(obj, 0x04) = 0u;
  field<const void *>(obj, 0x00) = hud_panel_vtable;
  std::memset(obj + 0x08, 0, 0xcu * sizeof(Word));
}

// Server/Main 004627C0: HUD/telemetry panel #9 at 008B1228 / 008B3418.
void __cdecl cpp_initializer_004627c0() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b3418u, 0x008b1228u));
  field<std::uint8_t>(obj, 0x327) = 1u;
  field<Word>(obj, 0x04) = 0u;
  field<std::uint8_t>(obj, 0x328) = 0u;
  for (std::size_t off = 0x32a; off <= 0x342; off += 4)
    field<Word>(obj, off) = 0u;
  field<const void *>(obj, 0x00) = hud_panel_vtable;
}

// Server/Main 00463420: champ.win UI screen at 008B47E0 / 008B5770.
void __cdecl cpp_initializer_00463420() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b5770u, 0x008b47e0u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&champ_cache, 0x008b57b8u, &champ_on_open_004634c0,
                   &slot_ret0_zero, &slot_ret0_zero,
                   &champ_on_event_00463500>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  register_atexit(atexit_00463480);
}

// Server/Main 00465EC0: credits.win UI screen at 008B4AF0 / 008B5A80.
void __cdecl cpp_initializer_00465ec0() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b5a80u, 0x008b4af0u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  clear_voice_holder(obj + 0x54);
  field<Word>(obj, 0x58) = 0u;
  field<Word>(obj, 0x5c) = 0u;
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&credits_cache, 0x008b5b00u, &credits_on_open_00465f80,
                   &credits_on_close_00466070, &slot_ret0_zero,
                   &credits_on_event_00466310>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  register_atexit(atexit_00465f30);
}

// Server/Main 00466750: winning.win UI screen at 008B4BA8 / 008B5B38.
void __cdecl cpp_initializer_00466750() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b5b38u, 0x008b4ba8u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  clear_voice_holder(obj + 0x25c6);
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&winning_cache, 0x008b8278u, &winning_on_open_00466880,
                   &winning_on_close_00466ad0, &slot_ret0_zero,
                   &winning_on_event_00469360>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 3u;
  field<Word>(obj, 0x25bd) = 5u;
  field<Word>(obj, 0x25b5) = 0xffffffffu;
  register_atexit(atexit_00466780);
}

// Server/Main 00469ED0: 3-element tree container array at 008B78D0 / 008B8860.
void __cdecl cpp_initializer_00469ed0() {
  auto *const base = arena_cell(LOW_INIT_IMG(0x008b8860u, 0x008b78d0u));
  for (std::size_t i = 0; i < 3u; ++i) {
    auto *const elem = base + i * 0x52u;
    field<std::uint8_t>(elem, 0x14) = 0u;
    init_empty_tree(elem + 0x3a);
    field<Word>(elem, 0x4e) = 0u;
    field<const void *>(elem, 0x00) = generic_subobject_vtable;
  }
  register_atexit(atexit_00469f30);
}

// Server/Main 0046AA70: flipside.win multiplayer screen at 008B7648 / 008B85D8.
void __cdecl cpp_initializer_0046aa70() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b85d8u, 0x008b7648u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  init_empty_tree(obj + 0xb6);
  field<Word>(arena_cell(LOW_INIT_IMG(0x008b8ec8u, 0x008b7f38u))) = 0u;
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&flipside_cache, 0x008b8ef0u, &flipside_on_open_0046ba00,
                   &flipside_on_close_0046bda0>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 1u;
  register_atexit(atexit_0046aaa0);
}

// Server 00473470 / Main 004734A0: driving.win UI screen at 008B7FB0 / 008B8F40.
void __cdecl LOW_INIT_IMG(cpp_initializer_004734a0,
                          cpp_initializer_00473470)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b8f40u, 0x008b7fb0u));
  init_holder_screen_base(obj);
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&driving_cache, 0x008b968cu, &driving_on_open_0047c6d0,
                   &driving_on_close_00474050, &driving_on_tick_00474110,
                   &driving_on_event_00476590, &slot_ret0_zero,
                   &ui_screen_pop_back,
                   &menus::driving_profile_bounds_0047c650>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 0xdu;
  register_atexit(atexit_004734a0);
}

// Server 004734C0 / Main 004734F0: dynamic pointer array at 008B7F84 / 008B8F14.
void __cdecl LOW_INIT_IMG(cpp_initializer_004734f0,
                          cpp_initializer_004734c0)() {
  auto *const arr = arena_cell(LOW_INIT_IMG(0x008b8f14u, 0x008b7f84u));
  field<Word>(arr, 0x00) = 0u;
  field<Word>(arr, 0x04) = 4u;
  field<Word>(arr, 0x08) = 4u;
  void *mem = nullptr;
  if (static_cast<int>(::_memAlloc(&mem, 0x10u)) == 0)
    field<void *>(arr, 0x0c) = nullptr;
  else
    field<void *>(arr, 0x0c) = mem;
  register_atexit(atexit_00473520);
}

// Server 00473570 / Main 004735A0: HUD panel registry at 008B8684 / 008B9614.
void __cdecl LOW_INIT_IMG(cpp_initializer_004735a0,
                          cpp_initializer_00473570)() {
  auto *const reg = arena_cell(LOW_INIT_IMG(0x008b9614u, 0x008b8684u));
  field<std::uint8_t>(arena_cell(LOW_INIT_IMG(0x008b4ef1u, 0x008b3f61u))) = 0u;
  field<Word>(reg, 0x24) = 0u;
  field<Word>(reg, 0x28) = 0u;
  field<std::uint8_t>(reg, 0x2c) = 1u;
  field<void *>(reg, 0x00) = arena_cell(LOW_INIT_IMG(0x008b3d10u, 0x008b1b20u));
  field<void *>(reg, 0x04) = arena_cell(LOW_INIT_IMG(0x008b3768u, 0x008b1578u));
  field<void *>(reg, 0x08) = arena_cell(LOW_INIT_IMG(0x008b4b80u, 0x008b3bf0u));
  field<void *>(reg, 0x0c) = arena_cell(LOW_INIT_IMG(0x008b33e0u, 0x008b11f0u));
  field<void *>(reg, 0x10) = arena_cell(LOW_INIT_IMG(0x008b4770u, 0x008b37e0u));
  field<void *>(reg, 0x14) = arena_cell(LOW_INIT_IMG(0x008b40e0u, 0x008b3150u));
  field<void *>(reg, 0x18) = arena_cell(LOW_INIT_IMG(0x008b3da8u, 0x008b2e18u));
  field<void *>(reg, 0x1c) = arena_cell(LOW_INIT_IMG(0x008b4428u, 0x008b3498u));
  field<void *>(reg, 0x20) = arena_cell(LOW_INIT_IMG(0x008b3418u, 0x008b1228u));
  field<std::uint8_t>(arena_cell(LOW_INIT_IMG(0x008b4ef0u, 0x008b3f60u))) = 1u;
  register_atexit(atexit_004735a0);
}

// Server 00477210 / Main 00477240: fullrpy.win UI screen at 008B8720 / 008B96B0.
void __cdecl LOW_INIT_IMG(cpp_initializer_00477240,
                          cpp_initializer_00477210)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b96b0u, 0x008b8720u));
  init_holder_screen_base(obj);

  field<Word>(obj, 0x65) = 0u;
  menus::initialize_node_base_0045b1f0(
      reinterpret_cast<menus::ResourceNodeBase *>(obj + 0x69));
  field<void *>(obj, 0x6d) = obj + 0x69;
  field<const void *>(obj, 0x60) = generic_subobject_vtable;

  field<Word>(obj, 0x86) = 0u;
  menus::initialize_node_base_0045b1f0(
      reinterpret_cast<menus::ResourceNodeBase *>(obj + 0x8a));
  field<void *>(obj, 0x8e) = obj + 0x8a;
  field<const void *>(obj, 0x81) = generic_subobject_vtable;

  field<Word>(obj, 0xb6) = 0u;
  field<Word>(obj, 0xba) = 0u;
  field<Word>(obj, 0xbe) = 0u;
  field<Word>(obj, 0xc2) = 0u;
  field<const void *>(obj, 0xa6) = generic_subobject_vtable;

  field<std::uint8_t>(obj, 0x253) = 0u;
  for (std::size_t off = 0x254; off <= 0x27c; off += 4)
    field<Word>(obj, off) = 0u;
  field<Word>(obj, 0x280) = 0xfa0u;
  field<const void *>(obj, 0x24f) = generic_subobject_vtable;

  field<Word>(obj, 0x28c) = 0u;
  for (std::size_t base : {std::size_t{0x290}, std::size_t{0x2ac}}) {
    for (std::size_t i = 0; i < 6u; ++i)
      field<std::uint8_t>(obj, base + i) = 1u;
    field<std::uint8_t>(obj, base + 6u) = 0u;
    field<std::uint8_t>(obj, base + 7u) = 1u;
    field<std::uint8_t>(obj, base + 8u) = 1u;
    field<std::uint8_t>(obj, base + 9u) = 1u;
    field<Word>(obj, base + 0x0au) = 0u;
    field<std::uint8_t>(obj, base + 0x0eu) = 1u;
    field<std::uint8_t>(obj, base + 0x0fu) = 1u;
    field<Word>(obj, base + 0x10u) = 1u;
    field<Word>(obj, base + 0x14u) = 0u;
    field<Word>(obj, base + 0x18u) = 1u;
  }
  field<Word>(obj, 0x2c9) = 0u;
  field<Word>(obj, 0x2cd) = 0u;
  field<const void *>(obj, 0x288) = generic_subobject_vtable;
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&fullrpy_cache, 0x008b99c0u, &fullrpy_on_open_00477500,
                   &fullrpy_on_close_00477560, &fullrpy_on_tick_004775c0,
                   &fullrpy_on_event_00477620, &fullrpy_on_done_00479b90,
                   &ui_screen_pop_back,
                   &menus::driving_profile_bounds_0047c650>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 0xdu;
  register_atexit(atexit_00477240);
}

// Server 00483E90 / Main 00483EC0: carsetup_a.win screen at 008B8F48 / 008B9ED8.
void __cdecl LOW_INIT_IMG(cpp_initializer_00483ec0,
                          cpp_initializer_00483e90)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008b9ed8u, 0x008b8f48u));
  init_setup_screen_base(obj);
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&carsetup_a_cache, 0x008be598u,
                   &carsetup_on_open_0047ccd0, &slot_ret0_zero,
                   &slot_ret0_zero, &carsetup_on_event_0047d770,
                   &carsetup_btn_done_004812e0,
                   &carsetup_btn_back_00481620>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  register_atexit(atexit_00483ed0);
}

// Server 00484D00 / Main 00484D30: carsetup.win screen at 008BD650 / 008BE5E0.
void __cdecl LOW_INIT_IMG(cpp_initializer_00484d30,
                          cpp_initializer_00484d00)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008be5e0u, 0x008bd650u));
  init_setup_screen_base(obj);
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&carsetup_cache, 0x008c2c80u,
                   &carsetup_on_open_0047ccd0, &slot_ret0_zero,
                   &slot_ret0_zero, &carsetup_on_event_0047d770,
                   &carsetup_btn_done_004812e0,
                   &carsetup_btn_back_00481620>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  register_atexit(atexit_00484d40);
}

// Server 00486DC0 / Main 00486DF0: lapchart.win UI screen at 008C3D78 / 008C4D08.
void __cdecl LOW_INIT_IMG(cpp_initializer_00486df0,
                          cpp_initializer_00486dc0)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008c4d08u, 0x008c3d78u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&lapchart_cache, 0x008c4d8cu, &lapchart_on_open_00486e90,
                   &lapchart_on_close_00486ec0, &slot_ret0_zero,
                   &lapchart_on_event_00486ee0>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 2u;
  register_atexit(atexit_00486df0);
}

// Server 00487240 / Main 00487270: lessons.win UI screen at 008C3E28 / 008C4DB8.
void __cdecl LOW_INIT_IMG(cpp_initializer_00487270,
                          cpp_initializer_00487240)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008c4db8u, 0x008c3e28u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  init_empty_tree(obj + 0x44);
  field<Word>(obj, 0x58) = 0u;
  field<Word>(obj, 0x5c) = 0u;
  field<Word>(obj, 0x60) = 0u;
  field<Word>(obj, 0x64) = 0xffffffffu;
  field<std::uint8_t>(obj, 0x68) = 0u;
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&lessons_cache, 0x008c52e8u, &lessons_on_open_00487420,
                   &slot_ret0_zero, &lessons_on_tick_004875c0,
                   &ui_screen_on_event_004c1960,
                   &lessons_launch_selected_004875e0>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 2u;
  register_atexit(atexit_00487270);
}

// Server 004888F0 / Main 00488920: mainmenu.win UI screen at 008C4C40 / 008C5BD0.
void __cdecl LOW_INIT_IMG(cpp_initializer_00488920,
                          cpp_initializer_004888f0)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008c5bd0u, 0x008c4c40u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  clear_voice_holder(obj + 0x5a);
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&main_menu_profile_cache_0073bcf8, 0x008c5c54u,
                   &main_menu_on_open_00488a60,
                   &main_menu_on_close_00488c20>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 1u;
  field<std::uint8_t>(obj, 0x59) = 0u;
  register_atexit(atexit_00488920);
}

// Server 00491A80 / Main 00491AF0: multi.win screen at 008CC728 / 008CD6C0.
void __cdecl LOW_INIT_IMG(cpp_initializer_00491af0,
                          cpp_initializer_00491a80)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008cd6c0u, 0x008cc728u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  field<Word>(arena_cell(LOW_INIT_IMG(0x008cdfe0u, 0x008cd050u))) = 0u;
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&multi_cache, 0x008ce018u, &multi_on_open_00491e80,
                   &multi_on_close_00492310, &multi_on_tick_004925b0,
                   &multi_on_event_00494ec0, &multi_on_advance_00494d60,
                   &multi_on_back_00494be0>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 1u;
  register_atexit(atexit_00491ab0);
}

// Server 00497990 / Main 00497A30: oppmgr.win screen at 008CD0B0 / 008CE040.
void __cdecl LOW_INIT_IMG(cpp_initializer_00497a30,
                          cpp_initializer_00497990)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008ce040u, 0x008cd0b0u));
  init_application_profile(obj, 0u);
  auto *const list_sentinel = obj + 0x18e;
  field<void *>(list_sentinel, 0) = list_sentinel;
  field<void *>(list_sentinel, 4) = list_sentinel;
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  field<Word>(obj, 0x54) = 0u;
  field<Word>(obj, 0x58) = 0u;
  field<Word>(obj, 0x196) = 0u;
  if (acquire_guard(LOW_INIT_IMG(0x00fa1d9au, 0x00fa0dfau), 1u))
    register_atexit(noop_atexit);
  init_empty_tree(obj + 0x1b6);
  field<std::uint8_t>(obj, 0x552) = 0u;
  field<std::uint8_t>(obj, 0x553) = 0u;
  field<std::uint8_t>(obj, 0x5c) = 0u;
  field<void *>(obj, 0x19a) =
      arena_cell(LOW_INIT_IMG(0x00fa1da0u, 0x00fa0e00u));
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&oppmgr_cache, 0x008cea5cu, &oppmgr_on_open_00498530,
                   &oppmgr_on_close_00498b70, &oppmgr_on_tick_00498cf0>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  register_atexit(atexit_00497a70);
}

// Server 0049D240 / Main 0049D2E0: options.win screen at 008CDBC8 / 008CEB58.
void __cdecl LOW_INIT_IMG(cpp_initializer_0049d2e0,
                          cpp_initializer_0049d240)() {
  auto *const obj = arena_cell(LOW_INIT_IMG(0x008ceb58u, 0x008cdbc8u));
  init_application_profile(obj, 0u);
  field<Word>(obj, 0x37) = 0u;
  field<Word>(obj, 0x3b) = 0u;
  field<Word>(obj, 0x3f) = 0u;
  constexpr std::size_t tree_offsets[10] = {
      0x1a9, 0x1c5, 0x1e1, 0x249, 0x265, 0x281, 0x2a1, 0x2c1, 0x430, 0x44c};
  for (std::size_t off : tree_offsets)
    init_empty_tree(obj + off);
#if !defined(NR2003_SERVER_FOREGROUND)
  field<const void *>(obj, 0x00) =
      ScreenVtable<&options_cache, 0x008cefe8u, &options_on_open_0049d6a0,
                   &options_on_close_004a17a0, &options_on_tick_004a1fc0,
                   &options_on_event_004a19b0, &options_btn_done_004a2150,
                   &options_btn_cancel_004a2340>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 2u;
  register_atexit(atexit_0049d310);
}

#if !defined(NR2003_SERVER_FOREGROUND)
void __cdecl apply_player_graphics_00441e50() {
  apply_player_graphics_impl_00441e50();
}

// Stock NR2003.exe 00588C00..00588DA8: sync graphics draw settings and push all
// track scene StateVariable switches (Population, AnimObjs, Weekend, Weather,
// caution_light, RandomSky, SkySession, SkyWeather) before live_scene render.
void update_track_scene_switches_00588c00() {
  if (!graphics_settings_applied_once)
    apply_player_graphics_00441e50();
  auto set_sv = [](void *sv, float val) {
    if (!sv)
      return;
    auto *const vt = field<void *const *>(sv, 0);
    if (vt && vt[0])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(vt[0])(
          sv, nullptr, val);
  };
  std::uint8_t *const view_rec = arena_cell(0x00c72168u);
  const std::int32_t session_type = field<std::int32_t>(view_rec, 0x00);
  const float weekend_val =
      (session_type >= 4 && session_type <= 6)
          ? 1.0f
          : ((session_type == 7) ? 2.0f : 0.0f);
  set_sv(field<void *>(view_rec, 0x04), weekend_val); // Weekend
  set_sv(field<void *>(view_rec, 0x0c),
         field<float>(view_rec, 0x08)); // caution_light
  const std::int32_t weather = field<std::int32_t>(view_rec, 0x10);
  const float weather_val = (weather >= 1 && weather <= 3) ? 1.0f : 0.0f;
  set_sv(field<void *>(view_rec, 0x14), weather_val); // Weather
  set_sv(field<void *>(view_rec, 0x2c), weather_val); // SkyWeather (primary)
  set_sv(field<void *>(view_rec, 0x3c), weather_val); // SkyWeather (secondary)
  set_sv(field<void *>(view_rec, 0x28),
         static_cast<float>(field<std::int32_t>(view_rec, 0x24))); // RandomSky
  set_sv(field<void *>(view_rec, 0x38),
         static_cast<float>(field<std::int32_t>(view_rec, 0x34))); // SkySession
  if (const std::uint32_t *const ds =
          menus::get_renderer_draw_settings_005d44c0()) {
    const auto *const ds_bytes = reinterpret_cast<const std::uint8_t *>(ds);
    set_sv(field<void *>(view_rec, 0x18),
           static_cast<float>(static_cast<std::int32_t>(ds[4]))); // Population
    set_sv(field<void *>(view_rec, 0x1c),
           static_cast<float>(ds_bytes[0x0e])); // AnimObjs
  }
}

// Per-car CompiledScene::shared pre-draw adapter (stock NR2003.exe 006F6DE8 /
// 00587A90 / 00587AE0 / 005662D0). All 48 car instances of a class share one
// CompiledWorld (make_a.3do), so dxg/ogl invokes vtable[2] (+0x08) immediately
// before drawing each car instance to bind its paintjob, make, and wheels.
struct CarPreDrawAdapter {
  const void *const *vtable;
  void *drv;
  std::uint8_t *class_view;
  void *paint_tex;
  Word make_idx;
  float steer;
  float wheel_z[4];
  float wheel_spin[4];
  float wheel_omega[4];
  const std::uint8_t *damage_pkt;
  float windshield_dirt;
  bool is_cockpit_car;
  bool hide_for_mirror_fallback;
  std::int32_t car_idx;
  const void *car_config;
  float rpm;
  float peak_rpm;
  float redline_rpm;
  float oil_press;
  float oil_temp;
  float water_temp;
  float fuel_press;
  float voltage;
  float shifter_x;
  float shifter_y;
  float backfire;
  float roof_flap_pos;
};

extern std::uint32_t employ_roof_flaps_0071f904;

void __fastcall car_predraw_noop_ref(void *, void *) {}

void __fastcall car_predraw_apply_005662d0(void *self_raw, void *, void *item) {
  auto *const self = static_cast<CarPreDrawAdapter *>(self_raw);
  if (!self)
    return;
  void *const drv = item ? item : self->drv;
  auto *const dvtbl = drv ? field<void *const *>(drv, 0) : nullptr;
  std::uint8_t *const view = self->class_view;

  auto set_sv = [](void *sv, float val) {
    if (!sv)
      return;
    auto *const pvt = field<void *const *>(sv, 0);
    if (pvt && pvt[0])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(pvt[0])(
          sv, nullptr, val);
  };

  // 1. carMakeIdx (stock 005662FD..00566310: view + 0x2d8).
  void *make_param = view ? field<void *>(view, 0x2d8) : nullptr;
  if (!make_param && dvtbl && dvtbl[0x24 / 4]) {
    if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                    const char *, void **)>(
            dvtbl[0x24 / 4])(drv, nullptr, "carMakeIdx", &make_param) != 1)
      make_param = nullptr;
  }
  set_sv(make_param, static_cast<float>(self->make_idx));

  // 1b. cockpitView, mirrorFrame, steeringWheel, windshield, animateDriver
  //     (stock NR2003.exe 00566312..00566470, 005667E2..0056682C).
  //     All 48 car instances share one CompiledWorld (make_a.3do), so non-cockpit
  //     cars MUST reset cockpitView = 0.0f and animateDriver = 1.0f.
  void *cockpit_sv = view ? field<void *>(view, 0x20) : nullptr;
  if (!cockpit_sv && dvtbl && dvtbl[0x24 / 4]) {
    if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                    const char *, void **)>(
            dvtbl[0x24 / 4])(drv, nullptr, "cockpitView", &cockpit_sv) != 1)
      cockpit_sv = nullptr;
  }
  if (cockpit_sv) {
    float cockpit_val = 0.0f;
    if (self->is_cockpit_car) {
      if (self->hide_for_mirror_fallback) {
        cockpit_val = 10.0f;
      } else if (menus::query_renderer_188_005d4eb0() != 0u) {
        cockpit_val =
            (network::show_cockpit_in_mirror_004457a0() != 0u) ? 2.0f : 10.0f;
      } else {
        cockpit_val = 1.0f;
      }
    }
    set_sv(cockpit_sv, cockpit_val);
  }
  if (view) {
    const std::int32_t mirror_detail =
        field<std::int32_t>(arena_cell(0x00750194u), 0);
    set_sv(field<void *>(view, 0x24),
           (mirror_detail != 0) ? 0.0f : 2.0f); // mirrorFrame
    // light_cockpit.3do (view + 0x68) mirrorFrameEnable (+0x90) & gaugesEnable (+0x8c)
    // (stock NR2003.exe 0056639D..00566406).
    if (field<void *>(view, 0x68) != nullptr && self->is_cockpit_car) {
      set_sv(field<void *>(view, 0x90), 1.0f);
      set_sv(field<void *>(view, 0x8c), 1.0f);
    }
    const std::uint32_t *const ds = menus::get_renderer_draw_settings_005d44c0();
    const auto *const ds_bytes = reinterpret_cast<const std::uint8_t *>(ds);
    set_sv(field<void *>(view, 0x28),
           (!ds_bytes || ds_bytes[0x08] != 0u) ? 0.0f : 1.0f); // steeringWheel
    // windshieldEnable (view + 0x2c) + dirt alpha cell (view + 0x1c -> 00876CF8)
    // (stock NR2003.exe 00566435..00566481).
    if (void *const ws_sv = field<void *>(view, 0x2c)) {
      const bool ws_buildup_forced =
          (field<std::uint32_t>(arena_cell(0x00c0692au), 0x4c) & 0x80000u) != 0u;
      set_sv(ws_sv,
             (!ds_bytes || ds_bytes[0x0f] != 0u || ws_buildup_forced) ? 0.0f
                                                                      : 1.0f);
      if (void *const ws_val = field<void *>(view, 0x1c)) {
        *static_cast<float *>(ws_val) = self->windshield_dirt;
      }
    }
    // roofFlapsEnable (view + 0x54 / +0x320) & roof_flap_state (view + 0x58 / +0x324)
    // (stock NR2003.exe 00566481..005664D0), uniformly gated by player.ini
    // [Aerodynamics] employRoofFlaps for ALL cars (player + AI).
    auto apply_roof_flap_visual = [&](unsigned enable_off, unsigned state_off) {
      void *const rf_enable = field<void *>(view, enable_off);
      void *const rf_state = field<void *>(view, state_off);
      if (!rf_enable || !rf_state)
        return;
      const float rf_pos =
          (employ_roof_flaps_0071f904 != 0u && std::isfinite(self->roof_flap_pos))
              ? self->roof_flap_pos
              : 0.0f;
      if (rf_pos > 0.01f) {
        set_sv(rf_enable, 1.0f);
        auto *const rfvt = field<void *const *>(rf_state, 0);
        if (rfvt && rfvt[1]) {
          const float clamped = rf_pos < 1.0f ? rf_pos : 1.0f;
          const std::uint32_t morph = static_cast<std::uint32_t>(clamped * 255.0f);
          reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
              rfvt[1])(rf_state, nullptr, morph);
        }
      } else {
        set_sv(rf_enable, 0.0f);
      }
    };
    apply_roof_flap_visual(0x54u, 0x58u);
    apply_roof_flap_visual(0x320u, 0x324u);

    // backfireFrame (view + 0x60) (stock NR2003.exe 005664D0..005664E2).
    set_sv(field<void *>(view, 0x60), self->backfire);

    // 1c. Animated cockpit gauges & warning lights (stock NR2003.exe 005665B6..005667E2).
    //     Dispatches all 6 analog gauge needles (ptach, pfuel, pwater, poilt, poilp,
    //     pvoltage + light_cockpit lc_* mirrors) via dispatch_gauge_angles_0056edd0,
    //     and drives all 4 warning-light StateVariables on make_a.3do (+0x34..+0x40)
    //     and light_cockpit.3do (+0x44..+0x50).
    if (self->is_cockpit_car) {
      if (self->car_config) {
        const bool telltale_held =
            (sampled_input_is_one_0057af40(3) & 0xffu) != 0u;
        const float tach_rpm = telltale_held ? self->peak_rpm : self->rpm;
        menus::dispatch_gauge_angles_0056edd0(
            view, self->car_config, tach_rpm, self->fuel_press,
            self->water_temp, self->oil_temp, self->oil_press, self->voltage);
      }
      const std::uint32_t bg_tick =
          static_cast<std::uint32_t>(network::background_count_005f7cb0());
      const bool tach_warn =
          (((bg_tick >> 4u) & 1u) == 0u) &&
          (self->rpm > (self->redline_rpm - 500.0f));
      const bool water_warn = (self->water_temp > 110.0f);
      const bool oil_press_warn = (self->oil_press < 2.040816307067871f);
      const bool fuel_press_warn = (self->fuel_press < 0.30612245202064514f);
      if (self->car_idx == selected_server_model_0055ab00()) {
        auto &warn_cell = field<std::uint8_t>(arena_cell(0x00c533a6u), 0);
        warn_cell = static_cast<std::uint8_t>(
            warn_cell | (oil_press_warn ? 1u : 0u) | (water_warn ? 1u : 0u));
      }
      set_sv(field<void *>(view, 0x34), tach_warn ? 1.0f : 0.0f);
      set_sv(field<void *>(view, 0x3c), water_warn ? 1.0f : 0.0f);
      set_sv(field<void *>(view, 0x38), oil_press_warn ? 1.0f : 0.0f);
      set_sv(field<void *>(view, 0x40), fuel_press_warn ? 1.0f : 0.0f);
      set_sv(field<void *>(view, 0x44), tach_warn ? 1.0f : 0.0f);
      set_sv(field<void *>(view, 0x4c), water_warn ? 1.0f : 0.0f);
      set_sv(field<void *>(view, 0x48), oil_press_warn ? 1.0f : 0.0f);
      set_sv(field<void *>(view, 0x50), fuel_press_warn ? 1.0f : 0.0f);
    }

    set_sv(field<void *>(view, 0xe0),
           self->is_cockpit_car ? 0.0f : 1.0f); // animateDriver
  }

  // 2. 4 wheel positions, orientations (+pi/2 yaw offset), and blur switches
  //    (stock 00566891..005669B3 & 005660F0..00566232).
  constexpr float kWheelYawOffset = 1.57079506f; // stock 006F5E74 (0x1.921fa0p+0f)
  static const char *const kWheelNames[4] = {"lfwheel", "rfwheel", "lrwheel",
                                             "rrwheel"};
  constexpr unsigned kWheelSpeedOffsets[4] = {0x2b8u, 0x2bcu, 0x2c0u, 0x2c4u};
  const float steer = std::isfinite(self->steer) ? self->steer : 0.0f;

  // 2a. Cockpit 3D steering wheel & shifter rotation (stock 005664E2..00566525, 0056680B..0056684F).
  if (self->is_cockpit_car && view) {
    if (void *const steer_node = field<void *>(view, 0x13c)) {
      auto *const swvt = field<void *const *>(steer_node, 0);
      if (swvt && swvt[0x08 / 4]) {
        float wheel_angle = -steer * 6.0f;
        if (wheel_angle < -2.79f)
          wheel_angle = -2.79f;
        else if (wheel_angle > 2.79f)
          wheel_angle = 2.79f;
        reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                            float)>(swvt[0x08 / 4])(
            steer_node, nullptr, field<float>(view, 0x28c),
            field<float>(view, 0x290), wheel_angle);
      }
    }
    if (void *const shifter_node = field<void *>(view, 0x110)) {
      auto *const shvt = field<void *const *>(shifter_node, 0);
      if (shvt && shvt[0x08 / 4]) {
        reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                            float)>(shvt[0x08 / 4])(
            shifter_node, nullptr, field<float>(view, 0x2a4),
            self->shifter_x, self->shifter_y);
      }
    }
  }

  for (unsigned w = 0; w != 4u; ++w) {
    void *wnode = view ? field<void *>(view, 0xf0u + 8u * w) : nullptr;
    if (!wnode && dvtbl && dvtbl[0x1c / 4]) {
      if (reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                      const char *, void **)>(
              dvtbl[0x1c / 4])(drv, nullptr, kWheelNames[w], &wnode) != 1)
        wnode = nullptr;
    }
    if (wnode) {
      auto *const wvt = field<void *const *>(wnode, 0);
      if (view && wvt && wvt[0]) {
        const float orig_x = field<float>(view, 0x22cu + 12u * w);
        const float orig_y = field<float>(view, 0x230u + 12u * w);
        const float orig_z = field<float>(view, 0x234u + 12u * w);
        const float z = (self->wheel_z[w] != 0.0f && std::isfinite(self->wheel_z[w]))
                            ? self->wheel_z[w]
                            : orig_z;
        reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                            float)>(wvt[0])(wnode, nullptr,
                                                            orig_x, orig_y, z);
      }
      if (wvt && wvt[0x08 / 4]) {
        float orig_yaw = 0.0f, orig_pitch = 0.0f, orig_roll = 0.0f;
        if (view) {
          orig_yaw = field<float>(view, 0x25cu + 12u * w);
          orig_pitch = field<float>(view, 0x260u + 12u * w);
          orig_roll = field<float>(view, 0x264u + 12u * w);
        } else if (wvt[0x10 / 4]) {
          reinterpret_cast<void(__fastcall *)(void *, void *, float *, float *,
                                              float *)>(wvt[0x10 / 4])(
              wnode, nullptr, &orig_yaw, &orig_pitch, &orig_roll);
        }
        const float yaw =
            (w < 2u ? steer : orig_yaw) + kWheelYawOffset;
        const float spin =
            std::isfinite(self->wheel_spin[w]) ? self->wheel_spin[w] : orig_roll;
        reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                            float)>(wvt[0x08 / 4])(
            wnode, nullptr, yaw, orig_pitch, spin);
      }
    }

    if (view) {
      if (void *const spd = field<void *>(view, kWheelSpeedOffsets[w])) {
        auto *const svt = field<void *const *>(spd, 0);
        if (svt && svt[0]) {
          const float mag =
              std::isfinite(self->wheel_omega[w]) ? std::fabs(self->wheel_omega[w]) : 0.0f;
          const float level = (mag < 20.0f) ? 0.0f : (mag < 60.0f ? 1.0f : 2.0f);
          reinterpret_cast<void(__fastcall *)(void *, void *, float)>(svt[0])(
              spd, nullptr, level);
        }
      }
    }
  }

  // 2b. 3DO visual wheel damage (stock 005669BA -> 0042B1F0) and 11-region body
  //     panel vertex morphing / detach switches (stock 005669D2 -> 0042B6C0).
  if (view && self->damage_pkt) {
    nr::physics::apply_car_visual_wheel_damage_0042b1f0(view, self->damage_pkt);
    nr::physics::apply_car_visual_body_damage_0042b6c0(view, self->damage_pkt);
  }

  // 3. paintjob texture (stock 005669BF..005669CE: view + 0xe4).
  if (self->paint_tex) {
    void *mat = view ? field<void *>(view, 0xe4) : nullptr;
    if (!mat && dvtbl && dvtbl[0x28 / 4]) {
      if (!reinterpret_cast<std::int32_t(__fastcall *)(void *, void *,
                                                       const char *, void **)>(
              dvtbl[0x28 / 4])(drv, nullptr, "paintjob", &mat))
        mat = nullptr;
    }
    if (mat) {
      auto *const matvt = field<void *const *>(mat, 0);
      if (matvt && matvt[0])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(matvt[0])(
            mat, nullptr, self->paint_tex);
    }
  }
}

std::uint8_t __fastcall car_predraw_traverse_00587ae0(void *self_raw, void *,
                                                      void *arg) {
  auto *const self = static_cast<CarPreDrawAdapter *>(self_raw);
  if (self && arg == self->drv)
    car_predraw_apply_005662d0(self, nullptr, arg);
  return 1u;
}

std::uint8_t __fastcall car_predraw_accept_0059b2f0(void *, void *, void *) {
  return 1u;
}

const void *const car_predraw_vtable[5] = {
    reinterpret_cast<const void *>(&car_predraw_noop_ref),        // 0 (+0x00) AddRef
    reinterpret_cast<const void *>(&car_predraw_noop_ref),        // 1 (+0x04) Release
    reinterpret_cast<const void *>(&car_predraw_apply_005662d0),  // 2 (+0x08) PreDraw
    reinterpret_cast<const void *>(&car_predraw_traverse_00587ae0), // 3 (+0x0c) OnTraverse
    reinterpret_cast<const void *>(&car_predraw_accept_0059b2f0), // 4 (+0x10) OnRelated
};

CarPreDrawAdapter car_predraw_adapters[48] = {};

void set_car_predraw_mirror_fallback(std::int32_t slot, bool hide) {
  if (slot >= 0 && slot < 48)
    car_predraw_adapters[slot].hide_for_mirror_fallback = hide;
}

// Stock NR2003.exe 005658C4..005658D9 + 00588022..00588ADC: instantiate any
// pending foreground car drawables in client_model_records_00c72730, update
// each active car's 3D transform from pos_state, and attach to live_scene.
// Note: stock NEVER skips the focused car in cockpit view; the cockpit interior
// is part of make_a.3do and is activated via cockpitView = 1.0f in pre-draw.
std::int32_t attach_active_cars_to_scene_00588450(
    void *live_scene, std::int32_t cockpit_slot, void **out_attached,
    std::int32_t max_attached, void **out_cockpit_drv,
    std::uint8_t **out_cockpit_view) {
  if (out_cockpit_drv)
    *out_cockpit_drv = nullptr;
  if (out_cockpit_view)
    *out_cockpit_view = nullptr;
  if (!live_scene || !out_attached || max_attached <= 0)
    return 0;
  auto *const svtbl = field<void *const *>(live_scene, 0);
  if (!svtbl || !svtbl[0x34 / 4])
    return 0;

  std::uint8_t *const records = arena_cell(0x00c72730u);
  std::uint8_t *const class_bank = arena_cell(0x008726f8u);
  const std::int32_t sel = selected_server_model_0055ab00();
  const bool replay_active =
      (game_background_phase_0055a5a0() == 1) ||
      ((nr::physics::check_default_model_00502460() & 0xff) != 0);
  const bool player_live =
      !replay_active &&
      (field<std::uint8_t>(arena_cell(0x00bf6e04u), 0) != 0u);

  std::int32_t count = 0;
  for (std::int32_t i = 0; i < 48 && count < max_attached; ++i) {
    std::uint8_t *const row = records + static_cast<std::size_t>(i) * 0xceu;
    if (field<std::uint8_t>(row, 0) == 0u)
      continue;
    std::uint8_t *const cli_mdl =
        replay_active
            ? reinterpret_cast<std::uint8_t *>(
                  network::recorded_model_at_005aa360(
                      static_cast<std::uint32_t>(i)))
            : server_model_interface_00562f70(static_cast<std::uint32_t>(i));
    if (!cli_mdl)
      continue;
    if (replay_active && field<std::uint8_t>(cli_mdl, 0x59a) == 0u)
      continue;

    // Ensure the foreground car drawable (+0xB6) is loaded when class views exist.
    const Word class_idx = field<Word>(cli_mdl, 0x596);
    std::uint8_t *const class_view =
        (class_idx < 5u &&
         field<void *>(class_bank, ((class_idx * 7u) << 9) + 4u) != nullptr)
            ? (class_bank + ((class_idx * 7u) << 9))
            : nullptr;
    void *drv = field<void *>(row, 0xb6);
    if (!drv || field<std::uint8_t>(row, 3) != 0u) {
      if (class_view != nullptr) {
        if (!drv) {
          load_foreground_driver_objects_00428a20(
              row + 0xb6, row + 0xba, row + 0xbe, row + 0xc6, row + 7,
              cli_mdl + 0x58e);
          for (unsigned f = 2; f != 6; ++f)
            field<std::uint8_t>(row, f) = 0u;
          drv = field<void *>(row, 0xb6);
        }
      }
    }
    if (!drv)
      continue;

    float x = 0.0f, y = 0.0f, z = 0.0f;
    float s = 0.0f, d = 0.0f;
    float qx = 0.0f, qy = 0.0f, qz = 0.0f, qw = 1.0f;
    bool have_pose = false;
    {
      float ipos[3] = {0.0f, 0.0f, 0.0f};
      float iquat[4] = {0.0f, 0.0f, 0.0f, 1.0f};
      if (sample_interpolated_car_pose_0055bfd0(
              static_cast<std::uint32_t>(i), ipos, nullptr, iquat, &s, &d,
              nullptr)) {
        x = ipos[0];
        y = ipos[1];
        z = ipos[2];
        qx = iquat[0];
        qy = iquat[1];
        qz = iquat[2];
        qw = iquat[3];
        have_pose = true;
      }
    }
    if (!have_pose && i == sel && player_live) {
      const float px = field<float>(arena_cell(0x00bf6d40u), 0);
      const float py = field<float>(arena_cell(0x00bf6d48u), 0);
      const float pz = field<float>(arena_cell(0x00bf6d50u), 0);
      if (px != 0.0f || py != 0.0f || pz != 0.0f) {
        x = px;
        y = py;
        z = pz;
        qx = field<float>(arena_cell(0x00bf6d58u), 0);
        qy = field<float>(arena_cell(0x00bf6d5cu), 0);
        qz = field<float>(arena_cell(0x00bf6d60u), 0);
        qw = field<float>(arena_cell(0x00bf6d64u), 0);
        if (std::uint8_t *const ps = field<std::uint8_t *>(cli_mdl, 0x5ae)) {
          s = field<float>(ps, 0x3c);
          d = field<float>(ps, 0x40);
        }
        have_pose = true;
      }
    }
    if (!have_pose) {
      std::uint8_t *const ps = field<std::uint8_t *>(cli_mdl, 0x5ae);
      if (!ps)
        continue;
      x = field<float>(ps, 0x00);
      y = field<float>(ps, 0x04);
      z = field<float>(ps, 0x08);
      if (x == 0.0f && y == 0.0f && z == 0.0f)
        continue;
      s = field<float>(ps, 0x3c);
      d = field<float>(ps, 0x40);
      qx = field<float>(ps, 0x7c);
      qy = field<float>(ps, 0x80);
      qz = field<float>(ps, 0x84);
      qw = field<float>(ps, 0x88);
    }

    auto *const dvtbl = field<void *const *>(drv, 0);
    if (!dvtbl)
      continue;

    // Populate per-car pre-draw adapter so dxg/ogl binds this car's paintjob,
    // make, and wheel transforms right before drawing this instance (stock
    // 00588619..00588635).
    CarPreDrawAdapter &adapter = car_predraw_adapters[i];
    adapter.vtable = car_predraw_vtable;
    adapter.drv = drv;
    adapter.class_view = class_view;
    adapter.paint_tex = field<void *>(row, 0xbe);
    adapter.make_idx = field<Word>(cli_mdl, 0x592);
    adapter.steer = field<float>(cli_mdl, 0x1554);
    adapter.damage_pkt = cli_mdl + 0x1493u;
    const float raw_dirt = field<float>(cli_mdl, 0x15b4u);
    adapter.windshield_dirt =
        (std::isfinite(raw_dirt) && raw_dirt > 0.0f)
            ? (raw_dirt < 1.0f ? raw_dirt : 1.0f)
            : 0.0f;
    adapter.is_cockpit_car = (i == cockpit_slot);
    adapter.hide_for_mirror_fallback = false;
    adapter.car_idx = i;
    const void *car_cfg = field<const void *>(cli_mdl, 0x58au);
    if (!car_cfg)
      car_cfg = map_car_configuration_00432cf0(cli_mdl + 0x58eu);
    adapter.car_config = car_cfg;
    auto *const engine_spec = field<std::uint8_t *>(cli_mdl, 0x576u);
    adapter.redline_rpm =
        engine_spec ? field<float>(engine_spec, 0x2cu) : 9000.0f;
    adapter.rpm = field<float>(cli_mdl, 0x1508u);
    adapter.peak_rpm = field<float>(cli_mdl, 0x1518u);
    adapter.oil_press = field<float>(cli_mdl, 0x151cu);
    adapter.oil_temp = field<float>(cli_mdl, 0x1520u);
    adapter.water_temp = field<float>(cli_mdl, 0x1524u);
    adapter.fuel_press = field<float>(cli_mdl, 0x1528u);
    adapter.voltage = field<float>(cli_mdl, 0x152cu);
    adapter.shifter_x = field<float>(cli_mdl, 0x1588u);
    adapter.shifter_y = field<float>(cli_mdl, 0x158cu);
    adapter.backfire = field<float>(cli_mdl, 0x15b0u);
    if (!replay_active && i != sel) {
      const float ai_rf =
          nr::physics::get_ai_roof_flap_pos(static_cast<std::uint32_t>(i));
      field<float>(cli_mdl, 0x15acu) = ai_rf;
      adapter.roof_flap_pos = ai_rf;
    } else {
      adapter.roof_flap_pos =
          (employ_roof_flaps_0071f904 != 0u) ? field<float>(cli_mdl, 0x15acu) : 0.0f;
    }
    for (unsigned w = 0; w != 4u; ++w) {
      adapter.wheel_z[w] = field<float>(cli_mdl, 0x1558u + 4u * w);
      adapter.wheel_spin[w] = field<float>(cli_mdl, 0x1568u + 4u * w);
      adapter.wheel_omega[w] = field<float>(cli_mdl, 0x1578u + 4u * w);
    }
    // Override raw 36 Hz steering wheel, tach RPM, wheel Z, and wheel spin
    // with sub-tick interpolated values matching stock NR2003.exe 005BA170.
    {
      float interp_steer = adapter.steer;
      float interp_rpm = adapter.rpm;
      float interp_wz[4] = {};
      float interp_ws[4] = {};
      if (sample_interpolated_car_anim_0055bfd0(
              static_cast<std::uint32_t>(i), &interp_steer, &interp_rpm,
              interp_wz, interp_ws, nullptr, nullptr, nullptr, nullptr,
              nullptr)) {
        adapter.steer = interp_steer;
        adapter.rpm = interp_rpm;
        for (unsigned w = 0; w != 4u; ++w) {
          adapter.wheel_z[w] = interp_wz[w];
          adapter.wheel_spin[w] = interp_ws[w];
        }
      }
    }
    if (i == cockpit_slot) {
      if (out_cockpit_drv)
        *out_cockpit_drv = drv;
      if (out_cockpit_view)
        *out_cockpit_view = class_view;
    }

    void *xform = nullptr;
    if (dvtbl[0x1c / 4]) {
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t,
                                          void **)>(dvtbl[0x1c / 4])(
          drv, nullptr, 0u, &xform);
    }
    if (xform) {
      auto *const xvtbl = field<void *const *>(xform, 0);
      if (xvtbl && xvtbl[0x00 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, float, float,
                                            float)>(xvtbl[0x00 / 4])(
            xform, nullptr, x, y, z);
      if (xvtbl && xvtbl[0x04 / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
            xvtbl[0x04 / 4])(xform, nullptr, s, d);
      if (xvtbl && xvtbl[0x0c / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float,
                                            float)>(xvtbl[0x0c / 4])(
            xform, nullptr, qw, qx, qy, qz);
    }
    if (dvtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          dvtbl[0x0c / 4])(drv, nullptr, &adapter);
    if (dvtbl[0x10 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
          dvtbl[0x10 / 4])(drv, nullptr, 0u);
    reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
        svtbl[0x34 / 4])(live_scene, nullptr, drv);
    out_attached[count++] = drv;
  }
  return count;
}

// Stock NR2003.exe 005891D7..0058921B: detach car drawables from live_scene.
void detach_active_cars_from_scene_005891d7(void *live_scene,
                                            void *const *attached,
                                            std::int32_t count) {
  if (!live_scene || !attached || count <= 0)
    return;
  auto *const svtbl = field<void *const *>(live_scene, 0);
  if (!svtbl || !svtbl[0x44 / 4])
    return;
  for (std::int32_t i = 0; i < count; ++i) {
    if (attached[i]) {
      auto *const dvtbl = field<void *const *>(attached[i], 0);
      if (dvtbl && dvtbl[0x0c / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            dvtbl[0x0c / 4])(attached[i], nullptr, nullptr);
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          svtbl[0x44 / 4])(live_scene, nullptr, attached[i]);
    }
  }
}

// Per-pit-crew-member CompiledScene::shared pre-draw adapter (stock NR2003.exe
// 006F6980 / 00587B10 / 00587BB0 / 005892C0). Expanded from stock's 11 + 96
// pool to a full 48 x 11 (528) pool so every opponent pit stall renders all 11
// animated crew members with per-team uniforms matching the player's pit crew.
struct PitCrewPreDrawAdapter {
  const void *const *vtable;
  std::uint32_t references;
  std::uint32_t first_bank;
  std::uint32_t car_idx;
  std::uint32_t group_idx;
  float anim_time;
  std::uint32_t action_mask;
};

void __fastcall pit_crew_predraw_noop(void *, void *) {}
std::uint8_t __fastcall pit_crew_predraw_release(void *, void *) { return 0u; }

void __fastcall pit_crew_predraw_apply_00587b10(void *self_raw, void *,
                                                void *) {
  auto *const self = static_cast<PitCrewPreDrawAdapter *>(self_raw);
  if (!self)
    return;
  using PaintMethod = void(__thiscall *)(void *, void *);
  using ActionMethod = void(__thiscall *)(void *, float);

  if (void *const paint = nr::physics::track_model_paint_00525a40(
          self->group_idx, self->first_bank)) {
    void *tex = lookup_crew_texture_00574840(self->car_idx);
    if (!tex)
      tex = nr::physics::shared_track_model_resource_00525a70();
    if (tex) {
      auto *const pvt = field<void *const *>(paint, 0);
      if (pvt && pvt[0])
        reinterpret_cast<PaintMethod>(pvt[0])(paint, tex);
    }
  }
  if (void *const time_sv = nr::physics::track_model_time_or_action_005259e0(
          self->group_idx, -1, self->first_bank)) {
    auto *const tvt = field<void *const *>(time_sv, 0);
    if (tvt && tvt[0])
      reinterpret_cast<ActionMethod>(tvt[0])(time_sv, self->anim_time);
  }
  for (std::int32_t a = 0; a < 2; ++a) {
    if (void *const act_sv = nr::physics::track_model_time_or_action_005259e0(
            self->group_idx, a, self->first_bank)) {
      auto *const avt = field<void *const *>(act_sv, 0);
      if (avt && avt[0]) {
        const float val =
            ((self->action_mask & (1u << a)) != 0u) ? 1.0f : 0.0f;
        reinterpret_cast<ActionMethod>(avt[0])(act_sv, val);
      }
    }
  }
}

std::uint8_t __fastcall pit_crew_predraw_traverse_00587bb0(void *self_raw,
                                                           void *, void *arg) {
  pit_crew_predraw_apply_00587b10(self_raw, nullptr, arg);
  return 0u;
}

std::uint8_t __fastcall pit_crew_predraw_ignore_005892c0(void *, void *,
                                                         void *) {
  return 0u;
}

const void *const pit_crew_predraw_vtable[5] = {
    reinterpret_cast<const void *>(&pit_crew_predraw_noop),
    reinterpret_cast<const void *>(&pit_crew_predraw_release),
    reinterpret_cast<const void *>(&pit_crew_predraw_apply_00587b10),
    reinterpret_cast<const void *>(&pit_crew_predraw_traverse_00587bb0),
    reinterpret_cast<const void *>(&pit_crew_predraw_ignore_005892c0),
};

PitCrewPreDrawAdapter pit_crew_predraw_adapters[48 * 11] = {};

// Stock NR2003.exe 00588DC0..00589114 extended to render full 11-member
// animated opponent pit crews matching the player's pit crew.
std::int32_t attach_active_pit_crews_to_scene_00588dc0(
    void *live_scene, void **out_attached, std::int32_t max_attached) {
  if (!live_scene || !out_attached || max_attached <= 0)
    return 0;
  auto *const svtbl = field<void *const *>(live_scene, 0);
  if (!svtbl || !svtbl[0x34 / 4])
    return 0;

  const std::int32_t group_count =
      nr::physics::track_model_group_count_0040ecf0();
  if (group_count <= 0)
    return 0;
  const std::int32_t clamped_groups = (group_count > 11) ? 11 : group_count;
  const bool animated_crew_enabled = (auxiliary_all_flags_0040edc0() != 0u);
  const std::uint32_t *const ds = menus::get_renderer_draw_settings_005d44c0();
  const std::int32_t opp_detail =
      ds ? static_cast<std::int32_t>(ds[6])
         : options_profile_read<std::int32_t>(0x00895250u, 2);

  const bool replay_active =
      (game_background_phase_0055a5a0() == 1) ||
      ((nr::physics::check_default_model_00502460() & 0xff) != 0);
  const std::int32_t sel = selected_server_model_0055ab00();

  std::int32_t count = 0;

  auto attach_row = [&](const std::uint8_t *row,
                        std::int32_t fallback_car_idx) {
    if (count >= max_attached)
      return;
    auto *const row_mut = const_cast<std::uint8_t *>(row);
    const std::uint32_t flags = field<std::uint32_t>(row_mut, 0);
    if ((flags & 1u) == 0u)
      return;
    if ((flags & 2u) == 0u && !animated_crew_enabled)
      return;

    std::uint32_t car_idx = field<std::uint32_t>(row_mut, 0x2c);
    if (car_idx >= 48u) {
      if (fallback_car_idx < 0 || fallback_car_idx >= 48)
        return;
      car_idx = static_cast<std::uint32_t>(fallback_car_idx);
    }
    const std::uint32_t group_idx = field<std::uint32_t>(row_mut, 0x30);
    if (group_idx >= 11u)
      return;

    const std::uint32_t first_bank = (flags >> 2u) & 1u;
    void *const drv = nr::physics::acquire_track_model_resource_00525960(
        car_idx, group_idx, first_bank);
    if (!drv)
      return;
    auto *const dvtbl = field<void *const *>(drv, 0);
    if (!dvtbl || !dvtbl[0x1c / 4])
      return;

    void *xform = nullptr;
    if (reinterpret_cast<std::int32_t(__fastcall *)(
            void *, void *, std::uint32_t, void **)>(dvtbl[0x1c / 4])(
            drv, nullptr, 0u, &xform) != 1 ||
        !xform)
      return;

    alignas(4) std::uint8_t track_pose[0x58] = {};
    write_track_position_005f58d0(track_pose, row + 4);
    const float px = field<float>(track_pose, 0x00);
    const float py = field<float>(track_pose, 0x04);
    const float pz = field<float>(track_pose, 0x08);
    const float s = field<float>(track_pose, 0x3c);
    const float d = field<float>(track_pose, 0x40);
    if (!std::isfinite(px) || !std::isfinite(py) || !std::isfinite(pz))
      return;

    const float angle = field<float>(row_mut, 0x10);
    const float ax = field<float>(row_mut, 0x14);
    const float ay = field<float>(row_mut, 0x18);
    const float az = field<float>(row_mut, 0x1c);
    const float half_angle = angle * 0.5f;
    const float sin_h = std::sin(half_angle);
    const float cos_h = std::cos(half_angle);

    auto *const xvtbl = field<void *const *>(xform, 0);
    if (xvtbl && xvtbl[0x00 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          xvtbl[0x00 / 4])(xform, nullptr, px, py, pz);
    if (xvtbl && xvtbl[0x04 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
          xvtbl[0x04 / 4])(xform, nullptr, s, d);
    if (xvtbl && xvtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float,
                                          float)>(xvtbl[0x0c / 4])(
          xform, nullptr, cos_h, sin_h * ax, sin_h * ay, sin_h * az);

    PitCrewPreDrawAdapter &adapter =
        pit_crew_predraw_adapters[car_idx * 11u + group_idx];
    adapter.vtable = pit_crew_predraw_vtable;
    adapter.references = 0u;
    adapter.first_bank = first_bank;
    adapter.car_idx = car_idx;
    adapter.group_idx = group_idx;
    adapter.anim_time = field<float>(row_mut, 0x24);
    adapter.action_mask = field<std::uint32_t>(row_mut, 0x28);

    if (dvtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          dvtbl[0x0c / 4])(drv, nullptr, &adapter);
    reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
        svtbl[0x34 / 4])(live_scene, nullptr, drv);
    out_attached[count++] = drv;
  };

  // 1. Player pit crew (all 11 groups).
  for (std::int32_t g = 0; g < clamped_groups; ++g) {
    alignas(4) std::uint8_t row[0x34] = {};
    if (replay_active)
      copy_replay_shared_stage_row_00524a70(row, static_cast<std::uint32_t>(g));
    else
      copy_live_shared_stage_row_005249e0(row, static_cast<std::uint32_t>(g));
    attach_row(row, sel);
  }

  // 2. Opponent pit crews (all 48 cars, full 11 animated groups on High detail,
  //    or war wagon + crew chief on Low detail; 0 = Off).
  if (opp_detail > 0) {
    for (std::int32_t car = 0; car < 48 && count < max_attached; ++car) {
      if (car == sel)
        continue;
      if (replay_active) {
        static constexpr std::uint32_t kReplayGroups[2] = {10u, 7u};
        const std::int32_t limit = (opp_detail >= 2) ? 2 : 1;
        for (std::int32_t idx = 0; idx < limit; ++idx) {
          alignas(4) std::uint8_t row[0x34] = {};
          copy_replay_model_stage_row_00524aa0(
              row, static_cast<std::uint32_t>(car), kReplayGroups[idx]);
          attach_row(row, car);
        }
      } else if (opp_detail == 1) {
        static constexpr std::uint32_t kLowGroups[2] = {10u, 7u};
        for (std::int32_t idx = 0; idx < 2; ++idx) {
          alignas(4) std::uint8_t row[0x34] = {};
          copy_full_live_model_stage_row(
              row, static_cast<std::uint32_t>(car), kLowGroups[idx]);
          attach_row(row, car);
        }
      } else {
        for (std::int32_t g = 0; g < clamped_groups; ++g) {
          alignas(4) std::uint8_t row[0x34] = {};
          copy_full_live_model_stage_row(
              row, static_cast<std::uint32_t>(car),
              static_cast<std::uint32_t>(g));
          attach_row(row, car);
        }
      }
    }
  }

  return count;
}

// Stock NR2003.exe 0058914B..0058919D: detach pit crew drawables from
// live_scene and clear pre-draw callbacks.
void detach_active_pit_crews_from_scene_0058914b(void *live_scene,
                                                 void *const *attached,
                                                 std::int32_t count) {
  if (!live_scene || !attached || count <= 0)
    return;
  auto *const svtbl = field<void *const *>(live_scene, 0);
  if (!svtbl || !svtbl[0x44 / 4])
    return;
  for (std::int32_t i = 0; i < count; ++i) {
    if (attached[i]) {
      auto *const dvtbl = field<void *const *>(attached[i], 0);
      if (dvtbl && dvtbl[0x0c / 4])
        reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
            dvtbl[0x0c / 4])(attached[i], nullptr, nullptr);
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          svtbl[0x44 / 4])(live_scene, nullptr, attached[i]);
    }
  }
}
#endif

} // namespace LOW_INIT_NS

#undef LOW_INIT_NS
#undef LOW_INIT_IMG
