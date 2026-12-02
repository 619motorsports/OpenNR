#include "menus/resource_manager.h"
#include "runtime/rts.h"

#if !defined(NR2003_SERVER_FOREGROUND)
#include "network/socket_startup.h"
#include "core/application.h"
#include "core/game_main.h"
#include "core/game_server_track_providers.h"
#include "core/main_player_control_flags.h"
#include "core/profile_series.h"
#include "core/series_flag.h"
#include "core/series_profiles.h"
#include "core/series_selection.h"
#include "physics/track_model_resources.h"
#include "graphics/ogl_perspective_view.h"
#include "graphics/renderer_texture_callers.h"
#include "graphics/startup_graphics_options.h"
#include "menus/application_profile.h"
#include "menus/application_view_session.h"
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
namespace nr2003::network {
std::int32_t __cdecl task_rate_005f7c50();
std::uint32_t __fastcall clear_session_object_holder_004ed0c0(void **);
std::uint32_t __fastcall release_session_object_holder_004ed160(
    void **, std::uint32_t = 0);
} // namespace nr2003::network
namespace nr2003::menus {
std::uint32_t __fastcall translate_layout_text_005f9730(void *, void *,
                                                        std::uint32_t,
                                                        std::uint16_t *,
                                                        std::uint32_t);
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
extern volatile std::uint32_t last_race_type_0073bab8;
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
std::int32_t __cdecl game_background_phase_0055a5a0();
std::int32_t __cdecl selected_server_model_0055ab00();
std::uint8_t *__cdecl server_model_interface_00562f70(std::uint32_t);
void *__cdecl write_track_quaternion_matrix_005f6e40(void *, const void *);
std::uint32_t __cdecl extract_track_frame_angles_005f74c0(void *, void *,
                                                         void *, const void *);
std::uint32_t __cdecl save_session_player_00444fc0();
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

void __fastcall ui_advance_button_004c1ac0(void *self, void *) {
  if (!self)
    return;
  auto *const vtable = field<void *const *>(self, 0);
  if (vtable && vtable[34])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(vtable[34])(self,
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
static_assert(sizeof(ProfileCacheDescriptor) == 28);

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
const menus::WindowDialogBinding fullrpy_controls[22] = {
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
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
ProfileCacheDescriptor fullrpy_cache = {
    "fullrpy.win", nullptr, fullrpy_controls, "fullrpy.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

// carsetup.win (008BE5E0, cache 0073ACDC, sec 008C2C80, controls 007385C0)
// carsetup_a.win (008B9ED8, cache 00739EEC, sec 008BE598) shares the same garage handlers.
extern const menus::WindowDialogBinding carsetup_controls[9];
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
const menus::WindowDialogBinding multi_controls[] = {
    {"chkLogChat", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&multi_chk_log_chat_00491da0), 0u},
    {"chkMaxLatency", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&multi_chk_max_latency_00495190), 0u},
    {"btnDnMaxlatency", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_dn_latency_00495210), 0u},
    {"btnUpMaxlatency", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_up_latency_00495230), 0u},
    {"btnConnectToFlipside", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_flipside_00495460), 0u},
    {"btnMltConfig", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_config_00495250), 0u},
    {"btnMOTDOk", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_motd_dismiss), 0u},
    {"btnMOTDCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_motd_dismiss), 0u},
    {"btnModemStatusCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&multi_btn_modem_status_cancel), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
ProfileCacheDescriptor multi_cache = {
    "multi.win", nullptr, multi_controls, "multi.lyt", nullptr,
    &menus::activate_application_view_005fb070,
    &menus::deactivate_application_view_005fb280};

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

// NR2003.exe 0045A600: btnExport handler (exports best lap records to exports_imports\bestlaps.html).
void __fastcall bestlaps_btn_export_0045a600(void *self, void *) {
  if (!self)
    return;
  auto *const bank =
      reinterpret_cast<TrackTargetBank *>(field<void *>(self, 0x74));
  if (!bank)
    return;
  const char *const home = file_home_directory_005cfd1a();
  char dir_path[512] = {};
  char file_path[512] = {};
  if (home && home[0] != '\0') {
    std::snprintf(dir_path, sizeof(dir_path), "%s\\exports_imports", home);
    ::CreateDirectoryA(dir_path, nullptr);
    std::snprintf(file_path, sizeof(file_path),
                  "%s\\exports_imports\\bestlaps.html", home);
  } else {
    ::CreateDirectoryA("exports_imports", nullptr);
    std::snprintf(file_path, sizeof(file_path), "exports_imports\\bestlaps.html");
  }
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
struct FlipsideState {
  std::uint8_t log_chat;
  std::uint8_t max_latency_enabled;
  std::int32_t max_latency_ms;
  std::int32_t mode_idx;
};
FlipsideState flipside_state = {0u, 0u, 300, 0};

void flipside_update_latency_label(void *self) {
  if (!self)
    return;
  if (void *const resource = field<void *>(self, 0x20)) {
    void *lbl = nullptr;
    if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl,
                                          "txtMaxLatency") &&
        lbl) {
      char buf[32] = {};
      format_006c4f81(buf, "%d", flipside_state.max_latency_ms);
      label_set_text(lbl, buf);
    }
  }
}

Word __fastcall flipside_on_open_0046ba00(void *self, void *) {
  if (self) {
    if (void *const resource = field<void *>(self, 0x20)) {
      checkbox_set_checked(resource, "chkLogChat", flipside_state.log_chat);
      checkbox_set_checked(resource, "chkMaxLatency",
                           flipside_state.max_latency_enabled);
      flipside_update_latency_label(self);
    }
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}
Word __fastcall flipside_on_close_0046bda0(void *, void *) { return 1u; }
void __fastcall flipside_chk_log_chat_0046b900(void *, void *, Word checked) {
  flipside_state.log_chat = checked ? 1u : 0u;
}
void __fastcall flipside_chk_max_latency_0046eb40(void *, void *,
                                                  Word checked) {
  flipside_state.max_latency_enabled = checked ? 1u : 0u;
}
void __fastcall flipside_btn_dn_latency_0046ebe0(void *self, void *) {
  if (flipside_state.max_latency_ms > 50)
    flipside_state.max_latency_ms -= 25;
  flipside_update_latency_label(self);
}
void __fastcall flipside_btn_up_latency_0046ec00(void *self, void *) {
  if (flipside_state.max_latency_ms < 2000)
    flipside_state.max_latency_ms += 25;
  flipside_update_latency_label(self);
}
void __fastcall flipside_btn_mode_0046eda0(void *, void *, std::int32_t dir) {
  flipside_state.mode_idx = (flipside_state.mode_idx + dir + 4) % 4;
}
void __fastcall flipside_btn_ping_00470790(void *, void *) {
  // Online server ping requires SierraPt.dll lobby client wiring.
}
void __fastcall flipside_btn_details_00470830(void *, void *) {
  // Online server details query requires SierraPt.dll lobby client wiring.
}
void __fastcall flipside_btn_host_race_004708d0(void *, void *) {
  // Hosting an online race from Flipside pushes the multiplayer host setup flow.
  push_screen_view_005fb3b0(arena_cell(0x008cd6c0u));
}

// multi.win extra controls (00491DA0, 00495190..00495250)
struct MultiConfigState {
  std::uint8_t log_chat;
  std::uint8_t max_latency_enabled;
  std::int32_t max_latency_ms;
};
MultiConfigState multi_cfg_state = {0u, 0u, 300};

void multi_update_latency_label(void *self) {
  if (!self)
    return;
  if (void *const resource = field<void *>(self, 0x20)) {
    void *lbl = nullptr;
    if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl,
                                          "txtMaxLatency") &&
        lbl) {
      char buf[32] = {};
      format_006c4f81(buf, "%d", multi_cfg_state.max_latency_ms);
      label_set_text(lbl, buf);
    }
  }
}
void __fastcall multi_chk_log_chat_00491da0(void *, void *, Word checked) {
  multi_cfg_state.log_chat = checked ? 1u : 0u;
}
void __fastcall multi_chk_max_latency_00495190(void *, void *, Word checked) {
  multi_cfg_state.max_latency_enabled = checked ? 1u : 0u;
}
void __fastcall multi_btn_dn_latency_00495210(void *self, void *) {
  if (multi_cfg_state.max_latency_ms > 50)
    multi_cfg_state.max_latency_ms -= 25;
  multi_update_latency_label(self);
}
void __fastcall multi_btn_up_latency_00495230(void *self, void *) {
  if (multi_cfg_state.max_latency_ms < 2000)
    multi_cfg_state.max_latency_ms += 25;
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

struct OptionsState {
  std::int32_t capture_ctrl_id;
  std::uint8_t bindings_initialized;
  ControlBinding bindings[18];
  void *def_buttons[18];
  std::uint32_t baseline_axes[16];
  std::uint32_t baseline_buttons;
  std::int32_t gearbox_mode;
  std::int32_t joystick_driver;
  std::int32_t lap_report_mode;
  std::uint8_t force_feedback;
  std::uint8_t auto_clutch;
  std::uint8_t report_lap_times;
  std::uint8_t auto_menu_help;
  std::int32_t ff_strength;
  std::int32_t ff_damping;
  std::int32_t ff_latency;
  std::uint8_t gfx_flags[24];
  std::int32_t gfx_draw_dist;
  std::int32_t gfx_fov;
  std::int32_t gfx_gamma;
  std::int32_t gfx_brightness;
  std::int32_t sound_last_device;
};

OptionsState options_state = {
    -1,
    0u,
    {},
    {},
    {},
    0u,
    0,
    0,
    0,
    0u,
    1u,
    1u,
    1u,
    50,
    50,
    50,
    {1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u,
     1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 1u, 0u, 0u},
    100,
    78,
    50,
    50,
    1,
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

void options_refresh_def_button(std::int32_t ctrl_id) {
  if (ctrl_id < 0 || ctrl_id >= 18)
    return;
  void *const btn = options_state.def_buttons[ctrl_id];
  if (!btn)
    return;
  if (options_state.capture_ctrl_id == ctrl_id) {
    button_set_text_0060bfc0(btn, "Assign...");
    return;
  }
  char label[64] = {};
  options_format_binding(options_state.bindings[ctrl_id], label, sizeof(label));
  button_set_text_0060bfc0(btn, label);
}

// ============================================================================
// Joystick Calibration Overlay Dialog (joystick.win, stock 007261F0 / 00437260)
// Opened as a child dialog overlay on top of options.win (004B0BB0) so options.win
// keeps painting the background underneath with zero flicker.
// ============================================================================

// Safe vtable for JoystickCalibState when attached at session+0x3D (004B0C07).
// profile_session_tooltip / dispatch invoke handler->vtable[+0x04/+0x08/+0x40].
void __fastcall joystick_btn_done_00438120(void *, void *);

void __fastcall joystick_on_event_00438190(void *, void *, const Word *event) {
  if (!event)
    return;
  if ((event[0] == 0x0b0du && event[1] == 0x6cu) ||
      (event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu)) {
    joystick_btn_done_00438120(nullptr, nullptr);
  }
}

const void *const joystick_dialog_vtable[42] = {
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret16_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret0_zero),
    reinterpret_cast<const void *>(&slot_ret4_zero),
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

      const std::int32_t raw =
          static_cast<std::int32_t>(input_samples_00f5d418[axis]);
      const std::int32_t mn =
          static_cast<std::int32_t>(input_minimum_00f5d210[axis]);
      const std::int32_t mx =
          static_cast<std::int32_t>(input_maximum_00f5d2d0[axis]);
      const std::int32_t span = (mx > mn) ? (mx - mn) : 1;
      const std::int32_t pct =
          ((raw - mn) * 100) / span;
      const std::int32_t clamped_pct =
          (pct < 0) ? 0 : ((pct > 100) ? 100 : pct);
      const float norm = static_cast<float>(clamped_pct) / 100.0f;

      char buf[32] = {};
      format_006c4f81(buf, "%d", mn);
      label_set_text(joystick_calib_state.min_axis[i], buf);
      format_006c4f81(buf, "%d", mx);
      label_set_text(joystick_calib_state.max_axis[i], buf);
      format_006c4f81(buf, "%d", raw);
      label_set_text(joystick_calib_state.val_raw[i], buf);
      format_006c4f81(buf, "%.3f", static_cast<double>(norm));
      label_set_text(joystick_calib_state.val_calib[i], buf);

      if (void *const sli = joystick_calib_state.sli_axis[i]) {
        auto *const svtbl = field<void *const *>(sli, 0);
        if (svtbl && svtbl[0x90 / 4])
          reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                              std::int32_t, std::int32_t)>(
              svtbl[0x90 / 4])(sli, nullptr, 0, clamped_pct, 100);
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
          reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                              std::int32_t, std::int32_t)>(
              svtbl[0x90 / 4])(sli, nullptr, 0, 0, 100);
      }
    } else {
      widget_hide(joystick_calib_state.grp_axis[i]);
    }
  }
}

extern ProfileCacheDescriptor joystick_cache;

void joystick_close_overlay_00437590() {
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
  play_focused_input_effects_005d0930();
  if (joystick_calib_state.parent_session) {
    menus::select_dialog_session_0060eb60(joystick_calib_state.parent_session);
  }
}

// NR2003.exe 00438120: btnCalibrateJoystick(s) inside joystick.win -> finish & exit modal loop.
// Never destroy joystick.win's session synchronously inside its own button click handler;
// request_view_exit_0060e930 unwinds the nested run_view_manager_0060e910 loop cleanly.
void __fastcall joystick_btn_done_00438120(void *, void *) {
  // NR2003.exe 00570D40: submit command 63 (clear_invalid_input_axis_bindings).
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
  const std::int32_t prev = options_state.capture_ctrl_id;
  field<std::uint8_t>(self, 0x15c) = 1u;
  options_state.capture_ctrl_id = static_cast<std::int32_t>(ctrl_id);
  if (prev >= 0 && prev < 18 && prev != options_state.capture_ctrl_id)
    options_refresh_def_button(prev);

  // Snapshot DirectInput baseline so options_on_tick detects new axis/button input.
  poll_platform_input_005d0440();
  for (int i = 0; i < 16; ++i)
    options_state.baseline_axes[i] = input_samples_00f5d418[i];
  options_state.baseline_buttons = input_buttons_00f5d4e8;

  // Submit stock command 62 (00570D00 -> 005BAF50 -> begin_input_binding_capture_0057a870).
  const std::int32_t mapped = kOptionsControlMap0072C5A0[ctrl_id];
  const std::int32_t hold_flag =
      (mapped >= 12 && mapped <= 21 && options_state.gearbox_mode != 0) ? 1 : 0;
  if (task_update_available_005f8da0(arena_cell(0x00c692b8u))) {
    field<std::int32_t>(arena_cell(0x00c6b67cu), 0) = mapped;
    field<std::int32_t>(arena_cell(0x00c6b680u), 0) = hold_flag;
    submit_task_update_005f8e20(arena_cell(0x00c692b8u));
  }
  options_refresh_def_button(options_state.capture_ctrl_id);
}

// NR2003.exe 004A2610 / 00437260 / 004B0BB0: btnCalibrateJoystick(s) -> re-init
// DirectInput, stop FFB, and show joystick.win as a child overlay on top of options.win.
void __fastcall options_btn_calibrate_004a2610(void *self, void *) {
  if (self) {
    field<std::uint8_t>(self, 0x15c) = 1u;
    joystick_calib_state.parent_session = field<void *>(self, 0x20);
  }
  if (joystick_calib_state.session) {
    joystick_close_overlay_00437590();
    return;
  }
  platform_initialize_005d0950();
  stop_focused_input_effects_005d0910();

  if (!menus::load_profile_cache_005fc5a0(&joystick_cache)) {
    play_focused_input_effects_005d0930();
    return;
  }
  joystick_calib_state.cache_loaded = 1u;
  void *const session = menus::create_profile_session_00619cf0(&joystick_cache);
  if (!session) {
    joystick_close_overlay_00437590();
    return;
  }
  joystick_calib_state.session = session;
  joystick_calib_state.page_offset = 0;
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

  const std::int32_t count = static_cast<std::int32_t>(input_count_00f5d208);
  for (std::int32_t axis = 0; axis < count && axis < 16; ++axis)
    input_calibrate_axis_005d0a40(axis);
  joystick_refresh_axis_ui_004375a0();

  // Run modal dialog loop matching stock 004B0C0C / 004B0C90..004B0CF5 / 00602F10.
  auto *const svtbl = field<void *const *>(session, 0);
  if (svtbl && svtbl[0x54 / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
        svtbl[0x54 / 4])(session, nullptr, 0u);
  if (svtbl && svtbl[0x4c / 4])
    reinterpret_cast<void(__fastcall *)(void *, void *)>(svtbl[0x4c / 4])(
        session, nullptr);
  menus::detach_dialog_session_0060ea20(session);
  menus::select_dialog_session_0060eb60(session);
  menus::enter_profile_session_0060e8b0();
  menus::run_view_manager_0060e910();
  menus::clear_profile_input_005d0050();
  menus::leave_profile_session_0060e8d0();
  joystick_close_overlay_00437590();
}

// NR2003.exe 004A17A0 / 004A2150: Options onClose (slot 9) -> close joystick
// overlay, apply controls/audio options to engine subsystems, and persist INI profiles.
Word __fastcall options_on_close_004a17a0(void *self, void *) {
  joystick_calib_state.parent_session = nullptr;
  joystick_close_overlay_00437590();
  apply_control_assists_00443180();
  menus::apply_audio_options_00443fc0();
  save_session_player_00444fc0();
  if (file_change_directory_005cfd14(file_home_directory_005cfd1a())) {
    save_profile_005cfd44(10, "app.ini");
    save_profile_005cfd44(0, "core.ini");
  }
  if (self) {
    field<std::uint8_t>(self, 0x15c) = 0u;
    field<std::uint8_t>(self, 0x329) = 0u;
    field<std::uint8_t>(self, 0x479) = 0u;
  }
  return 1u;
}

// NR2003.exe 004A1FC0: Options onTick (slot 13) -> tick joystick overlay & poll capture.
Word __fastcall options_on_tick_004a1fc0(void *, void *) {
  if (joystick_calib_state.session) {
    joystick_on_tick_00437e30();
    return 1u;
  }
  const std::int32_t cid = options_state.capture_ctrl_id;
  if (cid < 0 || cid >= 18)
    return 1u;
  poll_platform_input_005d0440();

  // Detect newly pressed joystick button (rising edge vs baseline).
  const std::uint32_t cur_btns = input_buttons_00f5d4e8;
  const std::uint32_t pressed = cur_btns & ~options_state.baseline_buttons;
  if (pressed != 0u) {
    for (Word b = 0; b < 32u; ++b) {
      if ((pressed & (1u << b)) != 0u) {
        options_state.bindings[cid] = {kBindJoyButton, b};
        options_state.capture_ctrl_id = -1;
        options_refresh_def_button(cid);
        return 1u;
      }
    }
  }
  // Detect significant joystick axis deflection vs baseline.
  const std::int32_t axis_count = static_cast<std::int32_t>(input_count_00f5d208);
  for (std::int32_t a = 0; a < axis_count && a < 16; ++a) {
    const std::int32_t cur = static_cast<std::int32_t>(input_samples_00f5d418[a]);
    const std::int32_t base =
        static_cast<std::int32_t>(options_state.baseline_axes[a]);
    const std::int32_t diff = (cur >= base) ? (cur - base) : (base - cur);
    if (diff > 4096) {
      options_state.bindings[cid] = {kBindJoyAxis, static_cast<Word>(a)};
      options_state.capture_ctrl_id = -1;
      options_refresh_def_button(cid);
      return 1u;
    }
  }
  return 1u;
}

void __fastcall options_rad_gearbox_004a2460(void *self, void *,
                                             std::int32_t mode) {
  if (self)
    field<std::uint8_t>(self, 0x15c) = 1u;
  options_state.gearbox_mode = mode;
}

void __fastcall options_rad_joystick_004a25a0(void *self, void *,
                                              std::int32_t drv) {
  if (self)
    field<std::uint8_t>(self, 0x15c) = 1u;
  options_state.joystick_driver = drv;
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
}

void __fastcall options_chk_auto_shift_004a2530(void *self, void *,
                                                Word checked) {
  const std::uint8_t val = checked ? 1u : 0u;
  if (self) {
    field<Word>(self, 0x13f) = val;
    field<std::uint8_t>(self, 0x15c) = 1u;
  }
  input_automatic_shift_0072c5e8 = val;
}

void __fastcall options_chk_auto_clutch_004a43d0(void *self, void *,
                                                 Word checked) {
  const std::uint8_t val = checked ? 1u : 0u;
  if (self) {
    field<Word>(self, 0x143) = val;
    field<std::uint8_t>(self, 0x15c) = 1u;
  }
  options_state.auto_clutch = val;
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
  options_state.report_lap_times = checked ? 1u : 0u;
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
}
void __fastcall options_btn_ff_strength_004a2740(void *self, void *, Word dir) {
  options_sli_ff_strength_004a2860(
      self, nullptr, options_state.ff_strength + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_ff_damping_004a2890(void *self, void *,
                                                std::int32_t val) {
  options_update_slider_int(self, options_state.ff_damping, 0, 100, val,
                            "sliFFDamping", "txtFFDamping", "%d%%", 0x329u);
}
void __fastcall options_btn_ff_damping_004a27a0(void *self, void *, Word dir) {
  options_sli_ff_damping_004a2890(
      self, nullptr, options_state.ff_damping + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_ff_latency_004a28c0(void *self, void *,
                                                std::int32_t val) {
  options_update_slider_int(self, options_state.ff_latency, 0, 100, val,
                            "sliFFLatency", "txtFFLatency", "%d%%", 0x329u);
}
void __fastcall options_btn_ff_latency_004a2800(void *self, void *, Word dir) {
  options_sli_ff_latency_004a28c0(
      self, nullptr, options_state.ff_latency + (dir == 0u ? 1 : -1));
}

// --- Options Graphics tab checkboxes, sliders, config launch & defaults ---
// NR2003.exe 004A2640..004A26E0: kind=5 (arg, checked) graphics flag checkboxes.
void __fastcall options_chk_gfx_indexed_004a2640(void *self, void *, Word idx,
                                                 Word checked) {
  if (idx < 24u)
    options_state.gfx_flags[idx] = checked ? 1u : 0u;
  if (self)
    field<std::uint8_t>(self, 0x329) = 1u;
}

void __fastcall options_sli_draw_dist_004a29b0(void *self, void *,
                                               std::int32_t val) {
  options_update_slider_int(self, options_state.gfx_draw_dist, 10, 100, val,
                            "sliDrawingDistance", "txtDrawingDistance", "%d%%",
                            0x329u);
}
void __fastcall options_btn_draw_dist_004a29e0(void *self, void *, Word dir) {
  options_sli_draw_dist_004a29b0(
      self, nullptr, options_state.gfx_draw_dist + (dir == 0u ? 5 : -5));
}
void __fastcall options_sli_fov_004a2ad0(void *self, void *, std::int32_t val) {
  options_update_slider_int(self, options_state.gfx_fov, 45, 95, val,
                            "sliFieldOfView", "txtFieldOfView", "%d", 0x329u);
}
void __fastcall options_btn_fov_004a2a30(void *self, void *, Word dir) {
  options_sli_fov_004a2ad0(self, nullptr,
                           options_state.gfx_fov + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_gamma_004a2b50(void *self, void *,
                                           std::int32_t val) {
  options_update_slider_int(self, options_state.gfx_gamma, 0, 100, val,
                            "sliGamma", "txtGamma", "%d%%", 0x329u);
}
void __fastcall options_btn_gamma_004a2b00(void *self, void *, Word dir) {
  options_sli_gamma_004a2b50(self, nullptr,
                             options_state.gfx_gamma + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_brightness_004a2bd0(void *self, void *,
                                                std::int32_t val) {
  options_update_slider_int(self, options_state.gfx_brightness, 0, 100, val,
                            "sliBrightness", "txtBrightness", "%d%%", 0x329u);
}
void __fastcall options_btn_brightness_004a2b80(void *self, void *, Word dir) {
  options_sli_brightness_004a2bd0(
      self, nullptr, options_state.gfx_brightness + (dir == 0u ? 1 : -1));
}
void __fastcall options_btn_change_config_004a28f0(void *, void *) {
  launch_config_exe_0048930e();
}

void options_populate_controls_0049dcb0(void *resource);

void __fastcall options_btn_restore_gfx_004a3740(void *self, void *) {
  for (std::size_t i = 0; i < 22u; ++i)
    options_state.gfx_flags[i] = 1u;
  options_state.gfx_flags[22] = 0u;
  options_state.gfx_draw_dist = 100;
  options_state.gfx_fov = 78;
  options_state.gfx_gamma = 50;
  options_state.gfx_brightness = 50;
  if (self) {
    field<std::uint8_t>(self, 0x329) = 1u;
    options_populate_controls_0049dcb0(field<void *>(self, 0x20));
  }
}

// --- Options Sound tab checkboxes, sliders, and defaults (NR2003.exe 004A3B00..004A4170) ---
void __fastcall options_chk_ingame_audio_004a4140(void *self, void *,
                                                  Word checked) {
  if (checked) {
    if (menus::audio_option_device_0072d82c == 0)
      menus::audio_option_device_0072d82c =
          (options_state.sound_last_device > 0) ? options_state.sound_last_device : 1;
  } else {
    if (menus::audio_option_device_0072d82c > 0)
      options_state.sound_last_device = menus::audio_option_device_0072d82c;
    menus::audio_option_device_0072d82c = 0;
  }
  if (self)
    field<std::uint8_t>(self, 0x479) = 1u;
  menus::apply_audio_options_00443fc0();
}

void __fastcall options_chk_3d_sound_004a4170(void *self, void *,
                                              Word checked) {
  menus::audio_option_mode_0072d830 = checked ? 1 : 0;
  if (self)
    field<std::uint8_t>(self, 0x479) = 1u;
  menus::apply_audio_options_00443fc0();
}

void __fastcall options_sli_master_vol_004a3b60(void *self, void *,
                                                std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_volume_0072d834, 0, 100,
                            val, "sliVolume", "txtMasterVolume", "%d%%",
                            0x479u);
  menus::apply_audio_options_00443fc0();
}
void __fastcall options_btn_master_vol_004a3b00(void *self, void *, Word dir) {
  options_sli_master_vol_004a3b60(
      self, nullptr, menus::audio_option_volume_0072d834 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_player_eng_004a3bf0(void *self, void *,
                                                std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d83c,
                            0, 100, val, "sliPlayerEngine", "txtEngineVolume",
                            "%d%%", 0x479u);
  menus::apply_audio_options_00443fc0();
}
void __fastcall options_btn_player_eng_004a3b90(void *self, void *, Word dir) {
  options_sli_player_eng_004a3bf0(
      self, nullptr,
      menus::audio_option_channel_volume_0072d83c + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_opp_eng_004a3c80(void *self, void *,
                                             std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d840,
                            0, 100, val, "sliOpponentEngines",
                            "txtOpponentEngines", "%d%%", 0x479u);
  menus::apply_audio_options_00443fc0();
}
void __fastcall options_btn_opp_eng_004a3c20(void *self, void *, Word dir) {
  options_sli_opp_eng_004a3c80(
      self, nullptr,
      menus::audio_option_channel_volume_0072d840 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_spotter_004a3d10(void *self, void *,
                                             std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d844,
                            0, 100, val, "sliSpotterVolume",
                            "txtSpotterCrewChief", "%d%%", 0x479u);
  menus::apply_audio_options_00443fc0();
}
void __fastcall options_btn_spotter_004a3cb0(void *self, void *, Word dir) {
  options_sli_spotter_004a3d10(
      self, nullptr,
      menus::audio_option_channel_volume_0072d844 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_skids_004a3da0(void *self, void *,
                                           std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d848,
                            0, 100, val, "sliSkids", "txtSkids", "%d%%",
                            0x479u);
  menus::apply_audio_options_00443fc0();
}
void __fastcall options_btn_skids_004a3d40(void *self, void *, Word dir) {
  options_sli_skids_004a3da0(
      self, nullptr,
      menus::audio_option_channel_volume_0072d848 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_crashes_004a3e30(void *self, void *,
                                             std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d84c,
                            0, 100, val, "sliCrashes", "txtCrashes", "%d%%",
                            0x479u);
  menus::apply_audio_options_00443fc0();
}
void __fastcall options_btn_crashes_004a3dd0(void *self, void *, Word dir) {
  options_sli_crashes_004a3e30(
      self, nullptr,
      menus::audio_option_channel_volume_0072d84c + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_other_fx_004a3ec0(void *self, void *,
                                              std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d850,
                            0, 100, val, "sliOtherEffects", "txtOtherEffects",
                            "%d%%", 0x479u);
  menus::apply_audio_options_00443fc0();
}
void __fastcall options_btn_other_fx_004a3e60(void *self, void *, Word dir) {
  options_sli_other_fx_004a3ec0(
      self, nullptr,
      menus::audio_option_channel_volume_0072d850 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_ui_vol_004a3f50(void *self, void *,
                                            std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_channel_volume_0072d858,
                            0, 100, val, "sliUI", "txtUI", "%d%%", 0x479u);
  menus::apply_audio_options_00443fc0();
}
void __fastcall options_btn_ui_vol_004a3ef0(void *self, void *, Word dir) {
  options_sli_ui_vol_004a3f50(
      self, nullptr,
      menus::audio_option_channel_volume_0072d858 + (dir == 0u ? 1 : -1));
}
void __fastcall options_sli_max_snds_004a4110(void *self, void *,
                                              std::int32_t val) {
  options_update_slider_int(self, menus::audio_option_voices_0072d87c, 8, 24,
                            val, "sliMaxSndsHrd", "txtMaxSndsHrd", "%d",
                            0x479u);
  menus::apply_audio_options_00443fc0();
}
void __fastcall options_btn_max_snds_004a40b0(void *self, void *, Word dir) {
  options_sli_max_snds_004a4110(
      self, nullptr, menus::audio_option_voices_0072d87c + (dir == 0u ? 1 : -1));
}
void __fastcall options_btn_restore_sound_004a3f80(void *self, void *) {
  menus::audio_option_device_0072d82c = 1;
  menus::audio_option_mode_0072d830 = 1;
  menus::audio_option_volume_0072d834 = 80;
  menus::audio_option_channel_volume_0072d83c = 80;
  menus::audio_option_channel_volume_0072d840 = 80;
  menus::audio_option_channel_volume_0072d844 = 80;
  menus::audio_option_channel_volume_0072d848 = 80;
  menus::audio_option_channel_volume_0072d84c = 80;
  menus::audio_option_channel_volume_0072d850 = 80;
  menus::audio_option_channel_volume_0072d858 = 80;
  menus::audio_option_voices_0072d87c = 16;
  menus::apply_audio_options_00443fc0();
  if (self) {
    field<std::uint8_t>(self, 0x479) = 1u;
    options_populate_controls_0049dcb0(field<void *>(self, 0x20));
  }
}

// --- Options Other tab controls (NR2003.exe 004A4390..004A44F0) ---
void __fastcall options_chk_auto_menu_help_004a4390(void *, void *,
                                                    Word checked) {
  options_state.auto_menu_help = checked ? 1u : 0u;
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
  options_state.lap_report_mode = mode;
}

// NR2003.exe 004A19B0: Options onEvent (handles joystick overlay ESC, key capture + ESC).
void __fastcall options_on_event_004a19b0(void *self, void *,
                                          const Word *event) {
  if (!event)
    return;
  if (joystick_calib_state.session) {
    if ((event[0] == 0x0b0du && event[1] == 0x6cu) ||
        (event[0] == 0x0b0bu && event[1] == 0x1bu)) {
      joystick_btn_done_00438120(nullptr, nullptr);
    }
    return;
  }
  if (options_state.capture_ctrl_id >= 0 &&
      options_state.capture_ctrl_id < 18) {
    if (event[0] == 0x0b0du && event[1] == 0x6cu) {
      const std::int32_t cid = options_state.capture_ctrl_id;
      options_state.capture_ctrl_id = -1;
      options_refresh_def_button(cid);
      return;
    }
    if (event[0] == 0x0b0bu) {
      const std::int32_t cid = options_state.capture_ctrl_id;
      if ((event[1] & 0xffu) == 0x1bu) {
        // ESC cancels control capture without popping Options.
        options_state.capture_ctrl_id = -1;
        options_refresh_def_button(cid);
        return;
      }
      if (event[1] != 0u) {
        options_state.bindings[cid] = {kBindKey, event[1]};
        options_state.capture_ctrl_id = -1;
        options_refresh_def_button(cid);
      }
      return;
    }
  }
  ui_screen_on_event_004c1960(self, nullptr, event);
}

// NR2003.exe 0049DCB0 / 0049E270 / 0049F0D0 / 0049F920: populate Options controls.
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
  checkbox_set_checked(resource, "chkAutoClutch", options_state.auto_clutch);
  checkbox_set_checked(resource, "chkBrakingHelp",
                       read_braking_help_00442ff0());
  checkbox_set_checked(resource, "chkThrottleHelp",
                       read_traction_help_00443010());
  checkbox_set_checked(resource, "chkStabilityControl",
                       read_stability_control_00443030());
  checkbox_set_checked(resource, "chkShowRacingLine",
                       read_racing_line_00442fb0());
  checkbox_set_checked(resource, "chkReportLapTimes",
                       options_state.report_lap_times);
  slider_set_range_value(resource, "sliFFStrength", "txtFFStrength", 0, 100,
                         options_state.ff_strength, "%d%%");
  slider_set_range_value(resource, "sliFFDamping", "txtFFDamping", 0, 100,
                         options_state.ff_damping, "%d%%");
  slider_set_range_value(resource, "sliFFLatency", "txtFFLatency", 0, 100,
                         options_state.ff_latency, "%d%%");

  // Graphics tab (0049E270..0049E378): query real 3D accelerator and app.ini resolution.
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
  static const char *const kGfxChecks[] = {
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
      "chkEffects",
      "chkLenseFlare",
      "chkTrackLighting",
      "chkSpecularHighlights",
      "chkAnimatedPitCrew",
      "chkSteeringWheel",
      "chkAnimatedObjects",
      "chkWindshieldBuildup",
      "chkDynLight",
      "chkDynLightRenderCars",
      "chkDynLightRenderIntoCockpit",
      "chkAllowSettingGamma",
  };
  for (std::size_t i = 0; i < sizeof(kGfxChecks) / sizeof(kGfxChecks[0]); ++i)
    checkbox_set_checked(resource, kGfxChecks[i], options_state.gfx_flags[i]);
  slider_set_range_value(resource, "sliDrawingDistance", "txtDrawingDistance",
                         10, 100, options_state.gfx_draw_dist, "%d%%");
  slider_set_range_value(resource, "sliFieldOfView", "txtFieldOfView", 45, 95,
                         options_state.gfx_fov, "%d");
  slider_set_range_value(resource, "sliGamma", "txtGamma", 0, 100,
                         options_state.gfx_gamma, "%d%%");
  slider_set_range_value(resource, "sliBrightness", "txtBrightness", 0, 100,
                         options_state.gfx_brightness, "%d%%");

  // Sound tab (0049F0D0): backed directly by nr2003::menus audio option globals.
  checkbox_set_checked(resource, "chkInGameAudio",
                       menus::audio_option_device_00443d40() != 0 ? 1u : 0u);
  checkbox_set_checked(resource, "ch3DSound",
                       menus::audio_option_mode_00443d80() != 0 ? 1u : 0u);
  slider_set_range_value(resource, "sliVolume", "txtMasterVolume", 0, 100,
                         menus::audio_option_volume_00443dc0(), "%d%%");
  slider_set_range_value(resource, "sliPlayerEngine", "txtEngineVolume", 0, 100,
                         menus::audio_option_channel_volume_00443e10(0), "%d%%");
  slider_set_range_value(resource, "sliOpponentEngines", "txtOpponentEngines",
                         0, 100, menus::audio_option_channel_volume_00443e10(1),
                         "%d%%");
  slider_set_range_value(resource, "sliSpotterVolume", "txtSpotterCrewChief", 0,
                         100, menus::audio_option_channel_volume_00443e10(2),
                         "%d%%");
  slider_set_range_value(resource, "sliSkids", "txtSkids", 0, 100,
                         menus::audio_option_channel_volume_00443e10(3), "%d%%");
  slider_set_range_value(resource, "sliCrashes", "txtCrashes", 0, 100,
                         menus::audio_option_channel_volume_00443e10(4), "%d%%");
  slider_set_range_value(resource, "sliOtherEffects", "txtOtherEffects", 0, 100,
                         menus::audio_option_channel_volume_00443e10(5), "%d%%");
  slider_set_range_value(resource, "sliUI", "txtUI", 0, 100,
                         menus::audio_option_channel_volume_00443e10(8), "%d%%");
  slider_set_range_value(resource, "sliMaxSndsHrd", "txtMaxSndsHrd", 8, 24,
                         menus::audio_option_voices_00443e70(), "%d");

  // Other tab (0049F920)
  checkbox_set_checked(resource, "chkAutoMenuHelp",
                       options_state.auto_menu_help);
  checkbox_set_checked(resource, "chkInCarChat",
                       menus::radio_in_car_chat_0072d888);
  checkbox_set_checked(resource, "chkIntroExitSeq", value_00443070());
  checkbox_set_checked(resource, "chkMenuBackgroundAnimations",
                       value_00443090());
  radio_set_index(resource, "radlapreport", options_state.lap_report_mode);
}

// NR2003.exe 0049D6A0 / 0049D760: bind Options tab containers and hide inactive tabs.
Word __fastcall options_on_open_0049d6a0(void *self, void *) {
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
  std::uint8_t pad[0x24];    // +0x2e..+0x51
  void *scene;               // +0x52
  void *car_3do;             // +0x56
  void *paint_tex;           // +0x5a
  void *env_tex;             // +0x5e
  void *camera;              // +0x62
  void *light;               // +0x66
};
#pragma pack(pop)
static_assert(offsetof(CarPreview3D, scene) == 0x52);
static_assert(offsetof(CarPreview3D, light) == 0x66);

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
      const float dt = static_cast<float>(now - self->last_tick);
      self->cam_angle += dt * kDeg2Rad * (-0.6f);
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

// oppmgr.win (008CE040, cache 0073DE24, controls 0073DC20, sec 008CEA5C)
const menus::WindowDialogBinding oppmgr_controls[] = {
    {"tabOppmgr", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&oppmgr_tab_mode_0049b490), 0u},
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
// ============================================================================

struct MultiScreenState {
  void *grp_motd;
  void *grp_chk_tou;
  void *grp_modem_status;
};

MultiScreenState multi_state = {nullptr, nullptr, nullptr};

void __fastcall multi_btn_motd_dismiss(void *, void *) {
  widget_hide(multi_state.grp_motd);
  widget_hide(multi_state.grp_chk_tou);
}

void __fastcall multi_btn_modem_status_cancel(void *, void *) {
  widget_hide(multi_state.grp_modem_status);
}

// NR2003.exe 00491E80 / 00491D77 / 0058B384 (UIMPHarness::onOpen): Multi onOpen ->
// hide MOTD popup, RaceSierra EULA ("I accept" chkTOU/grpChkTOU), GameRanger button,
// and Connection Status dialog (grpModemStatus).
Word __fastcall multi_on_open_00491e80(void *self, void *) {
  multi_state.grp_motd = nullptr;
  multi_state.grp_chk_tou = nullptr;
  multi_state.grp_modem_status = nullptr;
  if (void *const resource = field<void *>(self, 0x20)) {
    find_widget_by_kind(resource, &multi_state.grp_motd, "grpMOTD", 0x16u);
    find_widget_by_kind(resource, &multi_state.grp_chk_tou, "grpChkTOU", 0x16u);
    find_widget_by_kind(resource, &multi_state.grp_modem_status,
                        "grpModemStatus", 0x16u);
    widget_hide(multi_state.grp_motd);
    widget_hide(multi_state.grp_chk_tou);
    widget_hide(multi_state.grp_modem_status);
    if (void *const root = field<void *>(resource, 0x29)) {
      static const char *const kMultiHidden[] = {
          "grpMOTD",
          "grpChkTOU",
          "chkTOU",
          "btnConnectToGameRanger",
          "grpModemStatus",
      };
      for (const char *name : kMultiHidden) {
        if (void *const rec = menus::find_layout_record_0060e070(root, name)) {
          if (void *const ctrl = field<void *>(rec, 0x46d))
            widget_hide(ctrl);
        }
      }
    }
    checkbox_set_checked(resource, "chkLogChat", multi_cfg_state.log_chat);
    checkbox_set_checked(resource, "chkMaxLatency",
                         multi_cfg_state.max_latency_enabled);
    multi_update_latency_label(self);
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}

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
  std::int32_t cam_mode;      // 0=Cockpit, 1=Chase, 2=Roof, 3=TV1, 4=TV2, 5=Trackside
  std::int32_t focus_car_idx; // -1 = player car, 0..42 = explicit car slot
};

struct DrivingState {
  void *gfx_full_hires;
  void *grp_esc_box;
  void *esc_lines[6];
  void *fbox_groups[9]; // f1, f2, f3, f4, f5, f6, f7, f8, f10
  void *blackbox_bot;
  void *lbl_gear;
  void *lbl_speed;
  void *lbl_speed_unit;
  std::int32_t active_fbox;
  std::uint8_t esc_visible;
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

// NR2003.exe 004C0B80: gfxFullHires draw callback (ret 0x0c).
// Renders the live loaded track 3D scene (0x00C5B2F0) if available, or falls back
// to the player's car 3D scene so the 3D driving viewport is never black.
void __fastcall driving_viewport_render_004c0b80(
    DrivingViewport3D *vp, void *, const std::int32_t *origin,
    const std::int32_t *portal_rect, void *) {
  if (!vp || !vp->camera || !origin || !portal_rect)
    return;
  const std::int32_t vx = origin[0] + portal_rect[0];
  const std::int32_t vy = origin[1] + portal_rect[1];
  const std::int32_t vw = (portal_rect[2] - portal_rect[0]) + 1;
  const std::int32_t vh = (portal_rect[3] - portal_rect[1]) + 1;
  if (vw <= 0 || vh <= 0)
    return;

  constexpr float kDeg2Rad = 0.017453292f;
  constexpr float kHalfPi = 1.57079637f;
  constexpr float kTwoPi = 6.28318548f;
  const std::int32_t now = network::interrupt_count_005f7cd0();
  const float dt = static_cast<float>(now - vp->last_tick);
  vp->last_tick = now;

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

    float cx = 0.0f;
    float cy = 0.0f;
    float cz = 4.0f;
    float yaw = 0.0f;
    float pitch = 0.0f;
    float roll = 0.0f;
    float fov_deg = 78.0f;
    bool have_car_cam = false;

    // Position camera from live focused car physics state:
    // Priority 1: live player physics at 00BF6D40/48/50 + quat 00BF6D58 (00BF6E04 != 0).
    // Priority 2: focused car model+0x5AE pos_state (x,y,z @ +0x00..08, rot_mat @ +0x58,
    //             Euler angles @ model+0x1530..1538).
    // Priority 3: first active car on track (0..42) before falling back to static trackside.
    std::int32_t sel = selected_server_model_0055ab00();
    if (sel < 0 || sel >= 43)
      sel = 0;
    std::int32_t car_idx = (vp->focus_car_idx >= 0 && vp->focus_car_idx < 43)
                               ? vp->focus_car_idx
                               : sel;
    const std::int32_t mode = ((vp->cam_mode % 8) + 8) % 8;

    float px = 0.0f, py = 0.0f, pz = 0.0f;
    float car_yaw = 0.0f, car_pitch = 0.0f, car_roll = 0.0f;
    float fx = 1.0f, fy = 0.0f, fz = 0.0f;
    float lx = 0.0f, ly = 1.0f, lz = 0.0f;
    float ux = 0.0f, uy = 0.0f, uz = 1.0f;

    auto read_model_pose = [&](std::int32_t idx) -> bool {
      std::uint8_t *const model =
          server_model_interface_00562f70(static_cast<std::uint32_t>(idx));
      if (!model)
        return false;
      std::uint8_t *const pos_state = field<std::uint8_t *>(model, 0x5ae);
      if (!pos_state)
        return false;
      const float x = field<float>(pos_state, 0x00);
      const float y = field<float>(pos_state, 0x04);
      const float z = field<float>(pos_state, 0x08);
      if (x == 0.0f && y == 0.0f && z == 0.0f)
        return false;
      px = x;
      py = y;
      pz = z;
      car_yaw = field<float>(model, 0x1530);
      car_pitch = field<float>(model, 0x1534);
      car_roll = field<float>(model, 0x1538);
      const float r0 = field<float>(pos_state, 0x58);
      const float r3 = field<float>(pos_state, 0x64);
      const float r6 = field<float>(pos_state, 0x70);
      if (r0 != 0.0f || r3 != 0.0f || r6 != 0.0f) {
        fx = r0;
        fy = r3;
        fz = r6;
        lx = field<float>(pos_state, 0x5c);
        ly = field<float>(pos_state, 0x68);
        lz = field<float>(pos_state, 0x74);
        ux = field<float>(pos_state, 0x60);
        uy = field<float>(pos_state, 0x6c);
        uz = field<float>(pos_state, 0x78);
      } else {
        fx = std::cos(car_yaw);
        fy = std::sin(car_yaw);
        fz = 0.0f;
        lx = -fy;
        ly = fx;
        lz = 0.0f;
        ux = 0.0f;
        uy = 0.0f;
        uz = 1.0f;
      }
      return true;
    };

    if (car_idx == sel &&
        field<std::uint8_t>(arena_cell(0x00bf6e04u), 0) != 0u) {
      const float x = field<float>(arena_cell(0x00bf6d40u), 0);
      const float y = field<float>(arena_cell(0x00bf6d48u), 0);
      const float z = field<float>(arena_cell(0x00bf6d50u), 0);
      if (x != 0.0f || y != 0.0f || z != 0.0f) {
        px = x;
        py = y;
        pz = z;
        float basis[9] = {};
        write_track_quaternion_matrix_005f6e40(basis, arena_cell(0x00bf6d58u));
        extract_track_frame_angles_005f74c0(&car_yaw, &car_pitch, &car_roll,
                                            basis);
        if (basis[0] != 0.0f || basis[3] != 0.0f || basis[6] != 0.0f) {
          fx = basis[0];
          fy = basis[3];
          fz = basis[6];
          lx = basis[1];
          ly = basis[4];
          lz = basis[7];
          ux = basis[2];
          uy = basis[5];
          uz = basis[8];
        } else {
          fx = std::cos(car_yaw);
          fy = std::sin(car_yaw);
          fz = 0.0f;
          lx = -fy;
          ly = fx;
          lz = 0.0f;
          ux = 0.0f;
          uy = 0.0f;
          uz = 1.0f;
        }
        have_car_cam = true;
      }
    }
    if (!have_car_cam)
      have_car_cam = read_model_pose(car_idx);
    if (!have_car_cam) {
      for (std::int32_t i = 0; i < 43; ++i) {
        if (read_model_pose(i)) {
          have_car_cam = true;
          break;
        }
      }
    }

    if (have_car_cam) {
      switch (mode) {
      case 0: // Cockpit (driver left-seat eye position)
        cx = px - 0.25f * fx + 0.38f * lx + 0.85f * ux;
        cy = py - 0.25f * fy + 0.38f * ly + 0.85f * uy;
        cz = pz - 0.25f * fz + 0.38f * lz + 0.85f * uz;
        yaw = car_yaw;
        pitch = car_pitch;
        roll = car_roll;
        fov_deg = 78.0f;
        break;
      case 1: // Chase
        cx = px - 6.2f * fx + 2.1f * ux;
        cy = py - 6.2f * fy + 2.1f * uy;
        cz = pz - 6.2f * fz + 2.1f * uz;
        yaw = car_yaw;
        pitch = 0.14f;
        roll = 0.0f;
        fov_deg = 75.0f;
        break;
      case 2: // Far Chase
        cx = px - 10.5f * fx + 3.4f * ux;
        cy = py - 10.5f * fy + 3.4f * uy;
        cz = pz - 10.5f * fz + 3.4f * uz;
        yaw = car_yaw;
        pitch = 0.19f;
        roll = 0.0f;
        fov_deg = 72.0f;
        break;
      case 3: // Roof
        cx = px + 0.15f * fx + 1.25f * ux;
        cy = py + 0.15f * fy + 1.25f * uy;
        cz = pz + 0.15f * fz + 1.25f * uz;
        yaw = car_yaw;
        pitch = car_pitch;
        roll = car_roll;
        fov_deg = 78.0f;
        break;
      case 4: // Nose
        cx = px + 2.15f * fx + 0.45f * ux;
        cy = py + 2.15f * fy + 0.45f * uy;
        cz = pz + 2.15f * fz + 0.45f * uz;
        yaw = car_yaw;
        pitch = car_pitch;
        roll = car_roll;
        fov_deg = 78.0f;
        break;
      case 5: { // TV1 (CameraMarkerBank[0] if nearby, else elevated front-left)
        bool use_marker = false;
        const std::int32_t marker_count =
            field<std::int32_t>(arena_cell(0x00c548a0u), 0);
        if (marker_count > 0 && marker_count < 64) {
          const float mx = field<float>(arena_cell(0x00c548a0u), 0x24);
          const float my = field<float>(arena_cell(0x00c548a0u), 0x28);
          const float mz = field<float>(arena_cell(0x00c548a0u), 0x2c);
          const float mdx = px - mx;
          const float mdy = py - my;
          if (mdx * mdx + mdy * mdy < 250.0f * 250.0f) {
            cx = mx;
            cy = my;
            cz = (mz < 1.5f) ? 4.0f : mz;
            use_marker = true;
          }
        }
        if (!use_marker) {
          cx = px + 20.0f * fx + 12.0f * lx + 6.5f * ux;
          cy = py + 20.0f * fy + 12.0f * ly + 6.5f * uy;
          cz = pz + 20.0f * fz + 12.0f * lz + 6.5f * uz;
        }
        const float dx = px - cx;
        const float dy = py - cy;
        const float dist = std::sqrt(dx * dx + dy * dy);
        yaw = (dist > 0.5f) ? std::atan2(dy, dx) : car_yaw;
        pitch = (dist > 0.5f) ? std::atan2(cz - (pz + 0.5f), dist) : 0.05f;
        roll = 0.0f;
        fov_deg = 50.0f;
        break;
      }
      case 6: { // TV2 (elevated wide side-follow)
        cx = px + 14.0f * lx + 5.2f * ux;
        cy = py + 14.0f * ly + 5.2f * uy;
        cz = pz + 14.0f * lz + 5.2f * uz;
        const float dx = px - cx;
        const float dy = py - cy;
        const float dist = std::sqrt(dx * dx + dy * dy);
        yaw = (dist > 0.5f) ? std::atan2(dy, dx) : car_yaw;
        pitch = (dist > 0.5f) ? std::atan2(cz - (pz + 0.5f), dist) : 0.1f;
        roll = 0.0f;
        fov_deg = 56.0f;
        break;
      }
      default: { // Trackside (front-quarter low)
        cx = px + 9.5f * fx - 5.5f * lx + 2.2f * ux;
        cy = py + 9.5f * fy - 5.5f * ly + 2.2f * uy;
        cz = pz + 9.5f * fz - 5.5f * lz + 2.2f * uz;
        const float dx = px - cx;
        const float dy = py - cy;
        const float dist = std::sqrt(dx * dx + dy * dy);
        yaw = (dist > 0.5f) ? std::atan2(dy, dx) : car_yaw;
        pitch = (dist > 0.5f) ? std::atan2(cz - (pz + 0.5f), dist) : 0.08f;
        roll = 0.0f;
        fov_deg = 60.0f;
        break;
      }
      }
    }

    if (!have_car_cam) {
      // Fallback: steady track-side view from CameraMarkerBank[0] (0x00C548A0)
      // aiming at track-surface CameraPose[0] (0x00C57378) with no spinning.
      const float tx = field<float>(arena_cell(0x00c57378u), 0x00);
      const float ty = field<float>(arena_cell(0x00c57378u), 0x04);
      const float tz = field<float>(arena_cell(0x00c57378u), 0x08);
      const std::int32_t marker_count =
          field<std::int32_t>(arena_cell(0x00c548a0u), 0);
      if (marker_count > 0 && marker_count < 64) {
        cx = field<float>(arena_cell(0x00c548a0u), 0x24);
        cy = field<float>(arena_cell(0x00c548a0u), 0x28);
        cz = field<float>(arena_cell(0x00c548a0u), 0x2c);
      } else {
        cx = tx;
        cy = ty;
        cz = tz + 4.0f;
      }
      if (cz < 1.5f)
        cz = 4.0f;
      const float dx = tx - cx;
      const float dy = ty - cy;
      const float dist = std::sqrt(dx * dx + dy * dy);
      if (dist > 1.0f) {
        yaw = std::atan2(dy, dx);
        pitch = std::atan2(cz - (tz + 1.0f), dist);
      }
    }

    // Match stock 00587E26..00587FBE camera + scene setup.
    if (cvtbl[0x18 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                          std::int32_t, std::int32_t,
                                          std::int32_t)>(cvtbl[0x18 / 4])(
          vp->camera, nullptr, vx, vy, vw, vh);
    if (cvtbl[0x08 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          cvtbl[0x08 / 4])(vp->camera, nullptr, cx, cy, cz);
    if (cvtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          cvtbl[0x0c / 4])(vp->camera, nullptr, yaw, pitch, roll);
    if (cvtbl[0x1c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
          cvtbl[0x1c / 4])(vp->camera, nullptr, kDeg2Rad * fov_deg);
    if (cvtbl[0x20 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
          cvtbl[0x20 / 4])(vp->camera, nullptr, 1.0f);
    if (cvtbl[0x24 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float)>(
          cvtbl[0x24 / 4])(vp->camera, nullptr, 0.5f, 5000.0f);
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
    if (svtbl && svtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, void *)>(
          svtbl[0x0c / 4])(live_scene, nullptr, vp->camera);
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
    if (cvtbl[0x0c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float, float, float)>(
          cvtbl[0x0c / 4])(vp->camera, nullptr, yaw, pitch, 0.0f);
    if (cvtbl[0x18 / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                          std::int32_t, std::int32_t,
                                          std::int32_t)>(cvtbl[0x18 / 4])(
          vp->camera, nullptr, vx, vy, vw, vh);
    if (cvtbl[0x1c / 4])
      reinterpret_cast<void(__fastcall *)(void *, void *, float)>(
          cvtbl[0x1c / 4])(vp->camera, nullptr, kDeg2Rad * 78.0f);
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
  vp->cam_mode = 0;
  vp->focus_car_idx = -1;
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

// Helper: cycle focused car index across active models (0..42).
void cycle_focus_car(DrivingViewport3D *vp, std::int32_t delta) {
  if (!vp)
    return;
  std::int32_t cur = (vp->focus_car_idx >= 0 && vp->focus_car_idx < 43)
                         ? vp->focus_car_idx
                         : selected_server_model_0055ab00();
  if (cur < 0 || cur >= 43)
    cur = 0;
  for (int step = 0; step < 43; ++step) {
    cur = (cur + delta + 43) % 43;
    if (std::uint8_t *const m =
            server_model_interface_00562f70(static_cast<std::uint32_t>(cur))) {
      if (field<std::uint8_t *>(m, 0x5ae) != nullptr) {
        vp->focus_car_idx = cur;
        return;
      }
    }
  }
  vp->focus_car_idx = (cur + 43) % 43;
}

// NR2003.exe 00476370: populate all 6 btnESCBoxLine0..5 labels & visibility.
void driving_populate_esc_lines_00476370() {
  static const char *const kEscLabels[6] = {
      "Continue",
      "Tow Car",
      "Car Setup",
      "Replay",
      "Options",
      "Exit to Weekend",
  };
  for (int i = 0; i < 6; ++i) {
    if (!driving_state.esc_lines[i])
      continue;
    button_set_text_0060bfc0(driving_state.esc_lines[i], kEscLabels[i]);
    widget_show(driving_state.esc_lines[i]);
  }
}

void __fastcall driving_btn_esc_00476c00(void *, void *) {
  if (driving_state.grp_esc_box)
    widget_hide(driving_state.grp_esc_box);
  driving_state.esc_visible = 0u;
}

void __fastcall driving_btn_esc_line_00476c20(void *self, void *, Word line_id) {
  if (driving_state.grp_esc_box)
    widget_hide(driving_state.grp_esc_box);
  driving_state.esc_visible = 0u;
  switch (line_id) {
  case 0u: // Continue
    return;
  case 1u: // Tow Car / return to pits (stock cmd 93 / 0x00C6B564)
    submit_simple_cmd(0x00c6b564u);
    return;
  case 2u: // Car Setup -> carsetup.win (008BE5E0)
    push_screen_view_005fb3b0(arena_cell(0x008be5e0u));
    return;
  case 3u: // Replay -> fullrpy.win (008B96B0)
    push_screen_view_005fb3b0(arena_cell(0x008b96b0u));
    return;
  case 4u: // Options -> options.win (008CEB58)
    push_screen_view_005fb3b0(arena_cell(0x008ceb58u));
    return;
  default: // Line 5: Exit to Weekend screen
    menus::pop_application_view_005fb000(self, nullptr);
    return;
  }
}

// NR2003.exe 00476590: Driving onEvent (ESC toggles grpEscBox, F1..F8/F10 toggle F-boxes,
// C/V cycles camera modes, PageUp/PageDown or [/] cycles focused car).
void __fastcall driving_on_event_00476590(void *self, void *,
                                          const Word *event) {
  if (!event)
    return;
  if ((event[0] == 0x0b0du && event[1] == 0x6cu) ||
      (event[0] == 0x0b0bu && (event[1] & 0xffu) == 0x1bu)) {
    if (driving_state.grp_esc_box) {
      if (driving_state.esc_visible) {
        widget_hide(driving_state.grp_esc_box);
        driving_state.esc_visible = 0u;
      } else {
        driving_populate_esc_lines_00476370();
        widget_show(driving_state.grp_esc_box);
        driving_state.esc_visible = 1u;
      }
    } else {
      menus::pop_application_view_005fb000(self, nullptr);
    }
    return;
  }
  if (event[0] == 0x0b0bu) {
    const unsigned char ch = static_cast<unsigned char>(event[1] & 0xffu);
    if (ch == 'c' || ch == 'C') {
      driving_state.viewport.cam_mode = (driving_state.viewport.cam_mode + 1) % 8;
      submit_simple_cmd(0x00c6fb08u); // slot 051: next camera
      return;
    }
    if (ch == 'v' || ch == 'V') {
      driving_state.viewport.cam_mode = (driving_state.viewport.cam_mode + 7) % 8;
      submit_simple_cmd(0x00c677a4u); // slot 052: prev camera
      return;
    }
    if (ch == ']') {
      cycle_focus_car(&driving_state.viewport, 1);
      submit_simple_cmd(0x00c6fb2cu); // slot 054: next car
      return;
    }
    if (ch == '[') {
      cycle_focus_car(&driving_state.viewport, -1);
      submit_simple_cmd(0x00c691c0u); // slot 055: prev car
      return;
    }
    if (ch == 'p' || ch == 'P') {
      submit_simple_cmd(0x00c67500u); // pause/resume driving session
      return;
    }
    if (ch == ' ') {
      driving_select_fbox(-1);
      return;
    }
  }
  if (event[0] == 0x0b0du) {
    // VK_F1..VK_F8 (0x70..0x77) -> F1..F8, VK_F10 (0x79) -> F10.
    if (event[1] >= 0x70u && event[1] <= 0x77u) {
      driving_select_fbox(static_cast<std::int32_t>(event[1] - 0x70u));
    } else if (event[1] == 0x79u) {
      driving_select_fbox(8);
    } else if (event[1] == 0x13u) { // VK_PAUSE
      submit_simple_cmd(0x00c67500u);
    } else if (event[1] == 0x20u) {
      driving_select_fbox(-1);
    } else if (event[1] == 0x21u) { // VK_PRIOR (PageUp)
      cycle_focus_car(&driving_state.viewport, 1);
      submit_simple_cmd(0x00c6fb2cu);
    } else if (event[1] == 0x22u) { // VK_NEXT (PageDown)
      cycle_focus_car(&driving_state.viewport, -1);
      submit_simple_cmd(0x00c691c0u);
    }
  }
}

// NR2003.exe 00474110 / 00474C43: Driving onTick (slot 13) -> poll input,
// update live speed/gear HUD, and invalidate gfxFullHires every frame.
Word __fastcall driving_on_tick_00474110(void *, void *) {
  poll_platform_input_005d0440();
  std::int32_t sel = selected_server_model_0055ab00();
  if (sel < 0 || sel >= 43)
    sel = 0;
  const std::int32_t car_idx =
      (driving_state.viewport.focus_car_idx >= 0 &&
       driving_state.viewport.focus_car_idx < 43)
          ? driving_state.viewport.focus_car_idx
          : sel;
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
    // game_server_session_step.cpp:1035 writes cur_gear at 00C08874 + idx*0x32C + 0x0C:
    // 0 = R, 1 = N, 2 = 1st, 3 = 2nd, 4 = 3rd, 5 = 4th, 6 = 5th, 7 = 6th.
    const std::int32_t gear = field<std::int32_t>(
        arena_cell(0x00c08874u) + static_cast<std::size_t>(car_idx) * 0x32cu,
        0x0c);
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
    else if (gear >= 7)
      gear_str = "6";
    label_set_text(driving_state.lbl_gear, gear_str);
  }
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
  void *lst_camera_name;
  void *lst_camera_focus;
  std::int32_t focus_car_slots[48];
  std::int32_t focus_car_count;
  DrivingViewport3D viewport;
};

FullRpyState fullrpy_state = {};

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

void fullrpy_sync_dropdowns() {
  if (fullrpy_state.lst_camera_name) {
    const std::int32_t mode = ((fullrpy_state.viewport.cam_mode % 8) + 8) % 8;
    menus::set_file_list_selection_00606850(fullrpy_state.lst_camera_name,
                                            nullptr, static_cast<Word>(mode));
  }
  if (fullrpy_state.lst_camera_focus && fullrpy_state.focus_car_count > 0) {
    std::int32_t target = fullrpy_state.viewport.focus_car_idx;
    if (target < 0 || target >= 43)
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

void __fastcall fullrpy_ddn_cam_name_0047c270(void *, void *) {
  if (!fullrpy_state.lst_camera_name)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      fullrpy_state.lst_camera_name, nullptr);
  if (sel >= 0 && sel < 8)
    fullrpy_state.viewport.cam_mode = sel;
}

void __fastcall fullrpy_ddn_cam_focus_0047c280(void *, void *) {
  if (!fullrpy_state.lst_camera_focus || fullrpy_state.focus_car_count <= 0)
    return;
  const std::int32_t sel = menus::file_list_child_selection_00606840(
      fullrpy_state.lst_camera_focus, nullptr);
  if (sel >= 0 && sel < fullrpy_state.focus_car_count)
    fullrpy_state.viewport.focus_car_idx = fullrpy_state.focus_car_slots[sel];
}

void __fastcall fullrpy_btn_drv_up_0047c290(void *, void *) {
  cycle_focus_car(&fullrpy_state.viewport, 1);
  fullrpy_sync_dropdowns();
  submit_simple_cmd(0x00c6fb2cu); // slot 054: next replay car
}

void __fastcall fullrpy_btn_drv_dn_0047c2a0(void *, void *) {
  cycle_focus_car(&fullrpy_state.viewport, -1);
  fullrpy_sync_dropdowns();
  submit_simple_cmd(0x00c691c0u); // slot 055: prev replay car
}

void __fastcall fullrpy_btn_cam_up_0047c2b0(void *, void *) {
  fullrpy_state.viewport.cam_mode = (fullrpy_state.viewport.cam_mode + 1) % 8;
  fullrpy_sync_dropdowns();
  submit_simple_cmd(0x00c6fb08u); // slot 051: next camera
}

void __fastcall fullrpy_btn_cam_dn_0047c2c0(void *, void *) {
  fullrpy_state.viewport.cam_mode = (fullrpy_state.viewport.cam_mode + 7) % 8;
  fullrpy_sync_dropdowns();
  submit_simple_cmd(0x00c677a4u); // slot 052: prev camera
}

// NR2003.exe 0047C2D0: transport buttons (0..13) mapped to stock replay task cmds 4..17.
void __fastcall fullrpy_btn_transport_0047c2d0(void *, void *, Word cmd_id) {
  switch (cmd_id) {
  case 0u: submit_simple_cmd(0x00c68ff0u); break; // slot 010: seek start
  case 1u: submit_simple_cmd(0x00c6777cu); break; // slot 007: rewind
  case 2u: submit_simple_cmd(0x00c6fb40u); break; // slot 009: step back
  case 3u: submit_simple_cmd(0x00c6f6ccu); break; // slot 005: play/pause
  case 4u: submit_simple_cmd(0x00c6a340u); break; // slot 008: step forward
  case 5u: submit_simple_cmd(0x00c68fb0u); break; // slot 004: slow motion
  case 6u: submit_simple_cmd(0x00c6fad8u); break; // slot 006: fast forward
  case 7u: submit_simple_cmd(0x00c70dd4u); break; // slot 011: seek end
  case 10u: submit_simple_cmd(0x00c70368u); break; // slot 017: prev incident
  case 11u: submit_simple_cmd(0x00c6b58cu); break; // slot 016: next incident
  case 12u: submit_simple_cmd(0x00c68fdcu); break; // slot 014: next marker
  case 13u: submit_simple_cmd(0x00c6a36cu); break; // slot 015: prev marker
  default: break;
  }
}

void __fastcall fullrpy_btn_lap_0047c2e0(void *, void *, Word dir) {
  if (static_cast<std::int32_t>(dir) < 0)
    submit_simple_cmd(0x00c6b578u); // slot 013: prev lap
  else
    submit_simple_cmd(0x00c70394u); // slot 012: next lap
}

void __fastcall fullrpy_btn_exit_0047c2f0(void *self, void *) {
  menus::pop_application_view_005fb000(self, nullptr);
}

Word __fastcall fullrpy_on_open_00477500(void *self, void *) {
  fullrpy_state.gfx_full_hires = nullptr;
  fullrpy_state.lst_camera_name = nullptr;
  fullrpy_state.lst_camera_focus = nullptr;
  fullrpy_state.focus_car_count = 0;
  if (void *const resource = field<void *>(self, 0x20)) {
    find_widget_by_kind(resource, &fullrpy_state.gfx_full_hires, "gfxFullHires",
                        0x0bu);
    find_widget_by_kind(resource, &fullrpy_state.lst_camera_name,
                        "lstcameraName", 0x10u);
    find_widget_by_kind(resource, &fullrpy_state.lst_camera_focus,
                        "lstcameraFocus", 0x10u);
    driving_viewport_init_004c0ab0(&fullrpy_state.viewport);
    fullrpy_state.viewport.cam_mode = 5; // TV1 default for Full Replay

    static const char *const kCamNames[8] = {
        "Cockpit", "Chase", "Far Chase", "Roof",
        "Nose",    "TV1",   "TV2",       "Trackside",
    };
    if (fullrpy_state.lst_camera_name) {
      menus::clear_file_list_control_006063b0(fullrpy_state.lst_camera_name,
                                              nullptr);
      for (int i = 0; i < 8; ++i)
        fullrpy_append_ascii(fullrpy_state.lst_camera_name, kCamNames[i]);
    }
    if (fullrpy_state.lst_camera_focus)
      menus::clear_file_list_control_006063b0(fullrpy_state.lst_camera_focus,
                                              nullptr);
    std::int32_t player_slot = selected_server_model_0055ab00();
    if (player_slot < 0 || player_slot >= 43)
      player_slot = 0;
    for (std::int32_t i = 0; i < 43 && fullrpy_state.focus_car_count < 48;
         ++i) {
      std::uint8_t *const model =
          server_model_interface_00562f70(static_cast<std::uint32_t>(i));
      if (!model && i != player_slot)
        continue;
      std::uint8_t *const pos_state =
          model ? field<std::uint8_t *>(model, 0x5ae) : nullptr;
      const bool has_pos =
          pos_state && (field<float>(pos_state, 0x00) != 0.0f ||
                        field<float>(pos_state, 0x04) != 0.0f ||
                        field<float>(pos_state, 0x08) != 0.0f);
      if (!has_pos && i != player_slot)
        continue;
      char label[48] = {};
      if (i == player_slot)
        format_006c4f81(label, "Player (#%d)", i + 1);
      else
        format_006c4f81(label, "Car #%d", i + 1);
      fullrpy_state.focus_car_slots[fullrpy_state.focus_car_count++] = i;
      fullrpy_append_ascii(fullrpy_state.lst_camera_focus, label);
    }
    if (fullrpy_state.focus_car_count == 0) {
      fullrpy_state.focus_car_slots[0] = player_slot;
      fullrpy_state.focus_car_count = 1;
      fullrpy_append_ascii(fullrpy_state.lst_camera_focus, "Player");
    }
    fullrpy_state.viewport.focus_car_idx = player_slot;
    fullrpy_sync_dropdowns();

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
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}

Word __fastcall fullrpy_on_close_00477560(void *, void *) {
  if (fullrpy_state.gfx_full_hires) {
    car_preview_attach_portal(fullrpy_state.gfx_full_hires, nullptr);
    fullrpy_state.gfx_full_hires = nullptr;
  }
  driving_viewport_cleanup_004c0af0(&fullrpy_state.viewport);
  return 1u;
}

Word __fastcall fullrpy_on_tick_004775c0(void *, void *) {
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
    menus::pop_application_view_005fb000(self, nullptr);
    return;
  }
  if (event[0] == 0x0b0bu) {
    const unsigned char ch = static_cast<unsigned char>(event[1] & 0xffu);
    if (ch == ' ') {
      submit_simple_cmd(0x00c6f6ccu); // play/pause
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
  if (driving_state.gfx_full_hires) {
    car_preview_attach_portal(driving_state.gfx_full_hires, nullptr);
    driving_state.gfx_full_hires = nullptr;
  }
  driving_viewport_cleanup_004c0af0(&driving_state.viewport);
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
  driving_state.gfx_full_hires = nullptr;
  driving_state.grp_esc_box = nullptr;
  driving_state.blackbox_bot = nullptr;
  driving_state.lbl_gear = nullptr;
  driving_state.lbl_speed = nullptr;
  driving_state.lbl_speed_unit = nullptr;
  driving_state.active_fbox = -1;
  driving_state.esc_visible = 0u;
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

    // NR2003.exe 0047398C..004739D5: initialize Gear / Speed HUD labels.
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &driving_state.lbl_gear, "numGear");
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &driving_state.lbl_speed, "numSpeed");
    menus::find_dialog_title_005fbf80(resource, nullptr,
                                      &driving_state.lbl_speed_unit, "lblSpeed");
    label_set_text(driving_state.lbl_gear, "N");
    label_set_text(driving_state.lbl_speed, "0");
    label_set_text(driving_state.lbl_speed_unit, "MPH");
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}

// ============================================================================
// Car Setup / Garage Screen (carsetup.win, 008BE5E0, stock vtable 006F0A30)
// ============================================================================

struct CarSetupState {
  void *grp_track_notes_pad;
  void *grp_setup_notes_pad;
};

CarSetupState carsetup_state = {nullptr, nullptr};

void __fastcall carsetup_btn_back_00481620(void *self, void *) {
  menus::pop_application_view_005fb000(self, nullptr);
}

void __fastcall carsetup_btn_track_notes_0047fc00(void *, void *) {
  widget_show(carsetup_state.grp_track_notes_pad);
}

void __fastcall carsetup_btn_track_notes_close_0047fc40(void *, void *) {
  widget_hide(carsetup_state.grp_track_notes_pad);
}

void __fastcall carsetup_btn_setup_notes_0047fc80(void *, void *) {
  widget_show(carsetup_state.grp_setup_notes_pad);
}

void __fastcall carsetup_btn_setup_notes_close_0047fcc0(void *, void *) {
  widget_hide(carsetup_state.grp_setup_notes_pad);
}

// NR2003.exe 0047CCD0: Car Setup onOpen -> hide notes modal pads & bind standard buttons.
Word __fastcall carsetup_on_open_0047ccd0(void *self, void *) {
  carsetup_state.grp_track_notes_pad = nullptr;
  carsetup_state.grp_setup_notes_pad = nullptr;
  if (void *const resource = field<void *>(self, 0x20)) {
    find_widget_by_kind(resource, &carsetup_state.grp_track_notes_pad,
                        "grpTrackNotesPad", 0x16u);
    find_widget_by_kind(resource, &carsetup_state.grp_setup_notes_pad,
                        "grpSetupNotesPad", 0x16u);
    widget_hide(carsetup_state.grp_track_notes_pad);
    widget_hide(carsetup_state.grp_setup_notes_pad);
  }
  return ui_screen_on_open_004c1290(self, nullptr);
}

const menus::WindowDialogBinding carsetup_controls[9] = {
    {"btnBack", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_back_00481620), 0u},
    {"btnDone", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_back_00481620), 0u},
    {"btnTrackNotes", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_track_notes_0047fc00), 0u},
    {"btnTrackNotesOK", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_track_notes_close_0047fc40), 0u},
    {"btnTrackNotesCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_track_notes_close_0047fc40), 0u},
    {"btnSetupNotes", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_setup_notes_0047fc80), 0u},
    {"btnSetupNotesOK", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_setup_notes_close_0047fcc0), 0u},
    {"btnSetupNotesCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_setup_notes_close_0047fcc0), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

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
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 11u},
    {"chkLenseFlare", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 12u},
    {"chkTrackLighting", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 13u},
    {"chkSpecularHighlights", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 14u},
    {"chkAnimatedPitCrew", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 15u},
    {"chkSteeringWheel", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 16u},
    {"chkAnimatedObjects", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 17u},
    {"chkWindshieldBuildup", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 18u},
    {"chkDynLight", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 19u},
    {"chkDynLightRenderCars", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 20u},
    {"chkDynLightRenderIntoCockpit", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 21u},
    {"chkAllowSettingGamma", 0x0aaa0000u, 5u, nullptr,
     reinterpret_cast<void *>(&options_chk_gfx_indexed_004a2640), 22u},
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
          Word(__fastcall *OnAdvance)(void *, void *) = &slot_ret0_zero>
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
      reinterpret_cast<const void *>(&slot_ret20_dims), // [25] +0x64 getDims
      reinterpret_cast<const void *>(&get_cache),       // [26] +0x68 getCache
      reinterpret_cast<const void *>(&get_section),     // [27] +0x6c getSection
      reinterpret_cast<const void *>(&slot_ret0_one),   // [28] +0x70 canActivate
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [29] +0x74
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [30] +0x78
      reinterpret_cast<const void *>(&slot_ret0_zero),  // [31] +0x7c
      reinterpret_cast<const void *>(&ui_screen_pop_back), // [32] +0x80 onBack
      reinterpret_cast<const void *>(&ui_screen_pop_back), // [33] +0x84 onDone
      reinterpret_cast<const void *>(OnAdvance),        // [34] +0x88 onAdvance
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

// NR2003.exe 00489460: select active series and update txtActiveSeries label.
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
  if (const char *const dir = series_directory_0056c0c0(idx))
    menus::change_profile_series_00445150(dir);
  if (void *const lbl = field<void *>(self, 0x50)) {
    const char *const name = series_given_name_0056c090(idx);
    label_set_text(lbl, name ? name : "");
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
  field<Word>(self, 0x48) = 0u;
  field<void *>(self, 0x28) = arena_cell(0x008c5c44u);
  if (void *const resource = field<void *>(self, 0x20)) {
    void *grp_series = nullptr;
    void *txt_series = nullptr;
    find_widget_by_kind(resource, &grp_series, "grpActiveSeries", 0x16u);
    menus::find_dialog_title_005fbf80(resource, nullptr, &txt_series,
                                      "txtActiveSeries");
    field<void *>(self, 0x4c) = grp_series;
    field<void *>(self, 0x50) = txt_series;
    std::int32_t idx = 0;
    if (const char *const dir = profile_series_directory_00445140()) {
      if (!find_series_directory_0056c190(dir, &idx))
        idx = 0;
    }
    if (series_count_0056c030() > 0) {
      main_menu_select_series_00489460(self, idx);
    } else if (txt_series) {
      label_set_text(txt_series, "NASCAR Racing 2003 Season");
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
#else
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [18] +0x48
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [19] +0x4c
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [20] +0x50
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [21] +0x54
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [22] +0x58
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [23] +0x5c
    reinterpret_cast<const void *>(&slot_ret0_zero),  // [24] +0x60
#endif
    reinterpret_cast<const void *>(&slot_ret20_dims), // [25] +0x64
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
                   &driving_on_event_00476590>::table;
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
                   &fullrpy_on_event_00477620>::table;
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
                   &carsetup_on_open_0047ccd0>::table;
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
                   &carsetup_on_open_0047ccd0>::table;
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
                   &main_menu_on_open_00488a60>::table;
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
      ScreenVtable<&multi_cache, 0x008ce018u, &multi_on_open_00491e80>::table;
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
                   &options_on_event_004a19b0>::table;
#else
  field<const void *>(obj, 0x00) = ui_view_vtable;
#endif
  field<Word>(obj, 0x2c) = 2u;
  register_atexit(atexit_0049d310);
}

} // namespace LOW_INIT_NS

#undef LOW_INIT_NS
#undef LOW_INIT_IMG
