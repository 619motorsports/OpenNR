#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "game_background.h"
#include "../graphics/main_model_draw_dependencies.h"
#include "../graphics/main_model_render_selection.h"
#include "../graphics/main_renderer.h"
#include "../graphics/renderer_texture_callers.h"
#include "../menus/audio_backend_two.h"
#include "../menus/audio_device_lifetime.h"
#include "../menus/startup_audio.h"
#include "../menus/view_tables.h"
#include "../network/communication.h"
#include "../network/context_status_ratio.h"
#include "../network/context_transfers.h"
#include "../network/recording_ambient.h"
#include "../network/recording_effect_queue.h"
#include "../network/recording_events.h"
#include "../network/recording_lifecycle.h"
#include "../network/recording_playback_reset.h"
#include "../network/recording_playback_step.h"
#include "../network/session_activation.h"
#include "../network/session_chat.h"
#include "../network/session_contexts.h"
#include "../network/session_queues.h"
#include "../network/session_transition.h"
#include "../network/socket_startup.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_model_resource_queries.h"
#include "../physics/track_startup.h"
#include "../runtime/rts.h"
#include "background_configuration_file.h"
#include "background_queue_dispatch.h"
#include "background_state_release.h"
#include "background_task_update_detach.h"
#include "crt_formatted_output.h"
#include "crt_locale.h"
#include "embedded_car_interface.h"
#include "game_server_session_transition.h"
#include "game_voice_transport.h"
#include "interface_startup.h"
#include "platform_input.h"
#include "profile_series.h"
#include "series_flag.h"
#include "series_selection.h"
#include "session_model_lifetime.h"
#include "task_scheduler.h"

namespace nr2003::network {

// 005AA420. Test the list link before clearing the indexed remote-view byte.
void __cdecl remove_remote_recorded_model_005aa420(std::uint32_t index) {
  auto *record = recorded_model_at_005aa360(index);
  if (*reinterpret_cast<const volatile std::uint32_t *>(
          reinterpret_cast<std::uintptr_t>(record) + 4u))
    unlink_recorded_model_005aa570(record);
  const auto flag =
      reinterpret_cast<std::uintptr_t>(client_remote_model_view_00e0c7d2) +
      index * 0x15B8u;
  *reinterpret_cast<volatile std::uint8_t *>(flag) = 0;
}

} // namespace nr2003::network

namespace nr2003::menus {
void __cdecl read_texture_dimensions_005d4560(const void *, std::int32_t *,
                                              std::int32_t *);
std::int32_t __cdecl read_texture_pixels_005d4580(const void *, std::uint8_t *);
std::int32_t __cdecl create_foreground_texture_005d4b50(
    void **, std::int32_t, std::int32_t, std::int32_t, const std::uint8_t *,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
} // namespace nr2003::menus

namespace nr2003::core {

extern std::uint8_t main_zero_state_00761000[0x84f000];
background_queue::Callback volatile game_background_bind_queue_0074daf8 =
    background_queue::dispatch<main_zero_state_00761000, 0x00761000, 0xf90,
                               upper_char_006c6c02>;

alignas(4) char game_background_begin_text_0074deb8[4] = "BG";
alignas(4) char game_background_end_text_0074debc[4] = "BG";

extern std::uint8_t primary_voice_state_00e7d280[];
extern std::uint8_t primary_voice_view_00e7d769[];
extern std::uint8_t secondary_voice_state_00eab240[];
extern std::uint8_t secondary_voice_view_00eacf63[];
extern std::uint8_t session_input_mode_00d3b024;
extern std::uint8_t record_telemetry_00c081ab;
extern std::uint8_t active_background_session_00c081a2;
extern std::uint8_t primary_session_mode_00c08198;
extern std::uint8_t primary_session_pending_00c08199;
extern std::uint8_t secondary_session_mode_00c0819a;
extern std::uint8_t secondary_session_pending_00c0819b;
extern std::uint8_t current_view_locked_00da3840;
extern void *foreground_session_first_00c72158;
extern void *foreground_session_second_00c7215c;
extern void *foreground_session_attachment_00c72164;
extern std::uint8_t track_scene_slots_00c71010[];

void __cdecl finalize_background_race_00567140();

void __cdecl release_scene_effect_tree_005ae210();
void __cdecl reset_track_scene_client_005b58d0();
void __cdecl stop_session_recording_tools_00550680();

static auto &primary_voice_channel() {
  return *reinterpret_cast<background_detail::VoiceChannel *>(
      primary_voice_state_00e7d280);
}

static auto &primary_voice_header() {
  return *reinterpret_cast<background_detail::VoiceHeaderSlot *>(
      primary_voice_view_00e7d769);
}

bool __cdecl attach_primary_voice_005b0370(const char *product,
                                           const char *instance) {
  return background_detail::attach_primary_voice(
      primary_voice_channel(), primary_voice_header(), product, instance);
}

bool __cdecl primary_voice_connected_005b0540() {
  return primary_voice_channel().begun != nullptr;
}

std::uint8_t __cdecl primary_voice_sender_active_005b0550() {
  return primary_voice_header().view->sender_active;
}

void __cdecl close_primary_voice_005b0560() {
  background_detail::close_primary_voice(primary_voice_channel(),
                                         primary_voice_header());
}

using nr::physics::shared_track_model_resource_00525a70;
using nr2003::menus::bind_texture_image_005d39d0;
using nr2003::menus::create_foreground_texture_005d4b50;
using nr2003::menus::read_texture_dimensions_005d4560;
using nr2003::menus::read_texture_pixels_005d4580;
using nr2003::menus::retain_graphics_object_005d3e50;
using nr2003::network::model_render_configuration_bank_008726f8;

void __cdecl compose_foreground_stp_glyphs_00428e20(std::uint8_t *,
                                                    std::int32_t, std::int32_t,
                                                    const void *, std::int32_t,
                                                    std::int32_t, std::int32_t,
                                                    std::int32_t);

// Stock 0074EE3C is this function's private format.
static const char series_cars_path_format[] = "%s\\%s\\%s\\%s";

// Main 0056C1E0.
std::int32_t __cdecl enter_series_cars_directory_0056c1e0() {
  char path[0x404];
  const char *cars = cars_directory_004fe250();
  const char *series = series_directory_0056c0c0(-1);
  const char *root = series_root_0056c020();
  const char *home = file_home_directory_005cfd1a();
  format_006c4f81(path, series_cars_path_format, home, root, series, cars);
  return file_change_directory_005cfd14(path);
}

// Main 004FEE00 and 004FEE80 take ProfileCar in ECX. The second
// fastcall argument is unused. Both functions take no stack arguments.
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, resource_1a1) == 0x1a1), "");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, resource_1a5) == 0x1a5), "");
NR_ASSERT_LAYOUT_32((offsetof(ProfileCar, byte_1aa) == 0x1aa), "");
void *__fastcall bind_profile_paint_004fee00(ProfileCar *car, void *) {
  ReferenceResource *resource =
      static_cast<volatile ProfileCar *>(car)->resource_1a1;
  if (resource == nullptr)
    return nullptr;
  retain_graphics_object_005d3e50(resource);
  void *bound = nullptr;
  ReferenceResource *reloaded =
      static_cast<volatile ProfileCar *>(car)->resource_1a1;
  if (bind_texture_image_005d39d0(reloaded, &bound, 1) == 0)
    return nullptr;
  return bound;
}

void *__fastcall bind_profile_crew_004fee80(ProfileCar *car, void *) {
  ReferenceResource *resource =
      static_cast<volatile ProfileCar *>(car)->resource_1a5;
  if (resource == nullptr)
    return nullptr;
  retain_graphics_object_005d3e50(resource);
  void *bound = nullptr;
  ReferenceResource *reloaded =
      static_cast<volatile ProfileCar *>(car)->resource_1a5;
  if (bind_texture_image_005d39d0(reloaded, &bound, car->byte_1aa) == 0)
    return nullptr;
  return bound;
}

// Main 004289B0 and 004289E0 read +4 and +8 of the class view.
void *__cdecl capture_primary_driver_view_004289b0(std::uint8_t *,
                                                   std::uint8_t *model) {
  using CaptureMethod = void(__thiscall *)(void *, void **);
  const auto index = *reinterpret_cast<const std::uint32_t *>(model + 8);
  const auto bank_offset = (index * 7u) << 9;
  auto *view = *reinterpret_cast<void *const *>(
      model_render_configuration_bank_008726f8 + bank_offset + 4);
  void *result = nullptr;
  auto *vtable = *reinterpret_cast<CaptureMethod *const *>(view);
  vtable[2](view, &result);
  return result;
}

void *__cdecl capture_secondary_driver_view_004289e0(std::uint8_t *,
                                                     std::uint8_t *model) {
  using CaptureMethod = void(__thiscall *)(void *, void **);
  const auto index = *reinterpret_cast<const std::uint32_t *>(model + 8);
  const auto bank_offset = (index * 7u) << 9;
  auto *view = *reinterpret_cast<void *const *>(
      model_render_configuration_bank_008726f8 + bank_offset + 8);
  if (view == nullptr)
    return nullptr;
  void *result = nullptr;
  auto *vtable = *reinterpret_cast<CaptureMethod *const *>(view);
  vtable[2](view, &result);
  return result;
}

// These banks are views of the existing Main zero arena.
enum : int {
  crew_bank_offset = 0x00872688 - 0x00761000,
  paint_bank_offset = 0x008726c0 - 0x00761000,
  class_paint_offset = 0x00872710 - 0x00761000,
  roof_atlas_offset = 0x00876d10 - 0x00761000,
  common_atlas_offset = 0x00876d14 - 0x00761000,
  nose_atlas_offset = 0x00876d18 - 0x00761000,
  rear_atlas_offset = 0x00876d1c - 0x00761000,
};

// Main 00428BE0 takes driver and model on the stack.
static void *__cdecl bind_foreground_fallback_paint_00428be0(
    std::uint8_t *driver, std::uint8_t *model) {
  using RetainMethod = void(__thiscall *)(void *);
  const auto model_index = *reinterpret_cast<const std::uint32_t *>(model + 8);
  if (model_index == 0)
    return nullptr;

  const auto model_kind = *reinterpret_cast<const std::uint32_t *>(model + 4);
  const auto driver_number =
      *reinterpret_cast<const std::int32_t *>(driver + 0x9c);
  const auto slot =
      (static_cast<std::uint32_t>(driver_number) & 1u) + model_kind * 2u;
  auto *const paint_bank =
      reinterpret_cast<void **>(main_zero_state_00761000 + paint_bank_offset);
  void *base_texture = paint_bank[slot];
  if (base_texture == nullptr)
    base_texture = paint_bank[slot ^ 1u];
  if (base_texture == nullptr)
    base_texture = paint_bank[0];

  void *roof_atlas = *reinterpret_cast<void **>(main_zero_state_00761000 +
                                                roof_atlas_offset);
  void *nose_atlas = *reinterpret_cast<void **>(main_zero_state_00761000 +
                                                nose_atlas_offset);
  void *rear_atlas = *reinterpret_cast<void **>(main_zero_state_00761000 +
                                                rear_atlas_offset);
  void *common_atlas = *reinterpret_cast<void **>(main_zero_state_00761000 +
                                                  common_atlas_offset);

  if (base_texture && roof_atlas && nose_atlas && common_atlas && rear_atlas) {
    std::int32_t width = 0;
    std::int32_t height = 0;
    read_texture_dimensions_005d4560(base_texture, &width, &height);
    std::uint8_t *scratch = nullptr;
    void *allocated = nullptr;
    if (_memAlloc(&allocated, static_cast<std::size_t>(width * height * 4)) !=
            0 &&
        allocated != nullptr) {
      scratch = static_cast<std::uint8_t *>(allocated);
    }
    if (read_texture_pixels_005d4580(base_texture, scratch) == 1) {
      compose_foreground_stp_glyphs_00428e20(scratch, width, height, roof_atlas,
                                             0xbf, 0x112, 0xb4, driver_number);
      compose_foreground_stp_glyphs_00428e20(scratch, width, height, nose_atlas,
                                             0x3, 0xe, 0, driver_number);
      compose_foreground_stp_glyphs_00428e20(scratch, width, height, rear_atlas,
                                             0x1d3, 0x25, 0, driver_number);
      compose_foreground_stp_glyphs_00428e20(scratch, width, height,
                                             common_atlas, 0xcc, 0x1aa, 0,
                                             driver_number);
      compose_foreground_stp_glyphs_00428e20(scratch, width, height,
                                             common_atlas, 0xcc, 0x84, 0xb4,
                                             driver_number);
      void *created = nullptr;
      if (create_foreground_texture_005d4b50(&created, width, height, width * 4,
                                             scratch, 0x3f4ccccdu, 1, 1, 0,
                                             0) != 0) {
        if (scratch != nullptr) {
          _memFree(scratch);
          scratch = nullptr;
        }
        void *bound = nullptr;
        if (bind_texture_image_005d39d0(created, &bound, 1) != 0)
          return bound;
      }
      if (scratch != nullptr)
        _memFree(scratch);
    }
  }

  auto *const class_slot = reinterpret_cast<void *volatile *>(
      main_zero_state_00761000 + class_paint_offset + ((model_index * 7u) << 9));
  void *class_paint = *class_slot;
  auto *vtable = *reinterpret_cast<RetainMethod *const *>(class_paint);
  vtable[0](class_paint);
  return *class_slot;
}

// Main 00429200. The second choice comes from the paint bank.
static void *__cdecl bind_foreground_fallback_crew_00429200(
    std::uint8_t *driver, std::uint8_t *model) {
  using RetainMethod = void(__thiscall *)(void *);
  const auto model_index = *reinterpret_cast<const std::uint32_t *>(model + 8);
  if (model_index == 0)
    return nullptr;

  const auto model_kind = *reinterpret_cast<const std::uint32_t *>(model + 4);
  const auto driver_number =
      *reinterpret_cast<const std::int32_t *>(driver + 0x9c);
  const auto slot =
      (static_cast<std::uint32_t>(driver_number) & 1u) + model_kind * 2u;
  auto *const crew_bank =
      reinterpret_cast<void **>(main_zero_state_00761000 + crew_bank_offset);
  auto *const paint_bank =
      reinterpret_cast<void **>(main_zero_state_00761000 + paint_bank_offset);
  void *base_texture = crew_bank[slot];
  if (base_texture == nullptr)
    base_texture = paint_bank[slot ^ 1u];
  if (base_texture == nullptr)
    base_texture = paint_bank[0];

  void *common_atlas = *reinterpret_cast<void **>(main_zero_state_00761000 +
                                                  common_atlas_offset);
  if (base_texture && common_atlas) {
    std::int32_t width = 0;
    std::int32_t height = 0;
    read_texture_dimensions_005d4560(base_texture, &width, &height);
    std::uint8_t *scratch = nullptr;
    void *allocated = nullptr;
    if (_memAlloc(&allocated, static_cast<std::size_t>(width * height * 4)) !=
            0 &&
        allocated != nullptr) {
      scratch = static_cast<std::uint8_t *>(allocated);
    }
    if (read_texture_pixels_005d4580(base_texture, scratch) == 1) {
      compose_foreground_stp_glyphs_00428e20(scratch, width, height,
                                             common_atlas, 0x194, 0x131, 0,
                                             driver_number);
      void *created = nullptr;
      if (create_foreground_texture_005d4b50(&created, width, height, width * 4,
                                             scratch, 0x3f4ccccdu, 1, 1, 0,
                                             0) != 0) {
        if (scratch != nullptr) {
          _memFree(scratch);
          scratch = nullptr;
        }
        void *bound = nullptr;
        if (bind_texture_image_005d39d0(created, &bound, 1) != 0)
          return bound;
      }
      if (scratch != nullptr)
        _memFree(scratch);
    }
  }

  void *shared = shared_track_model_resource_00525a70();
  if (shared != nullptr) {
    auto *vtable = *reinterpret_cast<RetainMethod *const *>(shared);
    vtable[0](shared);
  }
  return shared;
}

// Main 00428A20.
void __cdecl load_foreground_driver_objects_00428a20(
    std::uint8_t *out_primary_raw, std::uint8_t *out_secondary_raw,
    std::uint8_t *out_paint_raw, std::uint8_t *out_crew_raw,
    std::uint8_t *driver, std::uint8_t *model) {
  auto *out_primary = reinterpret_cast<void *volatile *>(out_primary_raw);
  auto *out_secondary = reinterpret_cast<void *volatile *>(out_secondary_raw);
  auto *out_paint = reinterpret_cast<void *volatile *>(out_paint_raw);
  auto *out_crew = reinterpret_cast<void *volatile *>(out_crew_raw);

  *out_primary = nullptr;
  *out_secondary = nullptr;
  *out_crew = nullptr;
  const char *filename = reinterpret_cast<const char *>(driver + 0x70);
  const bool has_filename = filename[0] != '\0';
  *out_paint = nullptr;

  if (has_filename) {
    ProfileCar profile{};
    auto *bytes = reinterpret_cast<std::uint8_t *>(&profile);
    *reinterpret_cast<std::uint32_t *>(bytes + 0xdd) = 0xffffffffu;
    profile.byte_1aa = 1;
    profile.reset_metadata_004fef00();
    if (enter_series_cars_directory_0056c1e0() != 0) {
      const std::int32_t is_selected =
          (*reinterpret_cast<const std::int32_t *>(driver + 0xa8) ==
           selected_server_model_0055ab00())
              ? 1
              : 0;
      profile.load_004fe280(filename, 0x32, 0, is_selected);
      const auto profile_kind =
          *reinterpret_cast<const std::uint32_t *>(bytes + 0xd5);
      const auto driver_kind =
          *reinterpret_cast<const std::uint32_t *>(driver + 0x94);
      const auto profile_number =
          *reinterpret_cast<const std::uint32_t *>(bytes + 0xdd);
      const auto driver_number =
          *reinterpret_cast<const std::uint32_t *>(driver + 0x9c);
      if (profile_kind == driver_kind && profile_number == driver_number &&
          profile.resource_1a1 != nullptr) {
        *out_paint = bind_profile_paint_004fee00(&profile, nullptr);
        if (profile.resource_1a5 != nullptr) {
          *out_crew = bind_profile_crew_004fee80(&profile, nullptr);
        } else {
          *out_crew = nullptr;
        }
      }
    }
    profile.clear_004fe420(0x3f);
  }

  if (*reinterpret_cast<const std::uint32_t *>(driver + 0x94) != 0) {
    if (*out_paint == nullptr)
      *out_paint = bind_foreground_fallback_paint_00428be0(driver, model);
    if (*out_crew == nullptr)
      *out_crew = bind_foreground_fallback_crew_00429200(driver, model);
  }
  *out_primary = capture_primary_driver_view_004289b0(driver, model);
  *out_secondary = capture_secondary_driver_view_004289e0(driver, model);
}

namespace {
using background_detail::background_field;
using background_detail::release_voice_state;

constexpr auto main_cell(std::uint32_t address) {
  return main_zero_state_00761000 + (address - 0x00761000);
}

// Main 00574B70..00574C51. Release the six deferred owners before clearing
// their slots.
void release_deferred_foreground_drivers_00574b70() {
  auto &count = background_field<std::int32_t>(main_cell(0x00c74e08), 0);
  auto *request = main_cell(0x00c721f0);
  auto limit = count;
  for (std::int32_t i = 0; i < limit; ++i, request += 0x1c) {
    for (unsigned offset = 0; offset != 0x18; offset += 4)
      background_detail::release_foreground_object(
          background_field<void *>(request, offset));
    const auto index = background_field<std::uint32_t>(request, 0x18);
    for (unsigned offset = 0; offset != 0x18; offset += 4)
      background_field<void *>(request, offset) = nullptr;

    auto *row = network::client_model_records_00c72730 + index * 0xceu;
    background_field<std::uint8_t>(row, 2) = 1;
    const bool active = network::client_model_record_00574370(index) != nullptr;
    background_field<std::uint8_t>(row, 3) =
        active && reinterpret_cast<const network::RecordingWord *>(
                      network::client_model_record_00574370(index) + 0x94)
                          ->value != 0;
    limit = count;
    background_field<std::uint8_t>(row, 4) = 0;
    background_field<std::uint8_t>(row, 5) = 0;
  }
  count = 0;
}

// 005B75A0 / 005B75C0.
void close_telemetry_recording() {
  if (!background_field<HANDLE>(secondary_voice_state_00eab240, 0x380))
    return;
  auto *view =
      background_field<std::uint8_t *>(secondary_voice_view_00eacf63, 0);
  static_cast<volatile std::uint8_t &>(view[4]) = 0;
  release_voice_state(secondary_voice_state_00eab240);
}

template <class T> volatile T &session_slot(T &slot) { return slot; }

template <class Method>
Method session_method(void *object, unsigned byte_offset) {
  auto *table = *reinterpret_cast<std::uint8_t *volatile *>(object);
  return background_field<Method>(table, byte_offset);
}

using ReleaseObject = void(__thiscall *)(void *);

void release_session_object(void *volatile &slot) {
  background_detail::release_foreground_slot(slot);
}

// 00573480. Keep the original iteration endpoint and reload the table to free.
void release_session_objects_00573480() {
  background_detail::release_scene_objects(main_zero_state_00761000 +
                                               (0x00c7212c - 0x00761000),
                                           menus::mem_free_005cfccc);
}

// 005729E0.
void release_track_scene_slots_005729e0() {
  for (unsigned offset = 0; offset != 0x1040; offset += 0x104)
    release_session_object(
        background_field<void *>(track_scene_slots_00c71010, offset));
}
} // namespace

// 00573BC0. Its two action arguments are unused. The virtual calls use ECX
// for the current receiver, and reload the attachment after the detach call.
void __cdecl release_foreground_track_session_00573bc0(void *, void *) {
  // 0057DD60 and 004530A0 are bare RETs.
  background_detail::reset_scene_driver_slots(
      main_zero_state_00761000 + (0x00d77610 - 0x00761000),
      main_zero_state_00761000 + (0x00d7b750 - 0x00761000));
  nr::physics::release_track_models_00525870();
  release_scene_effect_tree_005ae210();
  auto &owner =
      background_field<void *>(network::recording_session_00c72160, 0);
  nr::physics::release_track_sections_00598560(
      static_cast<std::int32_t>(nr::platform::ptr_to_u32(owner)));
  auto &attachment = session_slot(foreground_session_attachment_00c72164);
  if (auto *child = attachment) {
    auto *object = owner;
    using Detach = void(__thiscall *)(void *, void *);
    session_method<Detach>(object, 0x3C)(object, child);
    auto *detached = attachment;
    session_method<ReleaseObject>(detached, 4)(detached);
    attachment = nullptr;
  }
  release_session_object(foreground_session_first_00c72158);
  release_session_object(foreground_session_second_00c7215c);
  reset_track_scene_client_005b58d0();
  release_session_objects_00573480();
  background_field<void *>(main_zero_state_00761000 + (0x00c5c280 - 0x00761000),
                           0) = nullptr;
  release_session_object(owner);
  release_track_scene_slots_005729e0();
  nr::physics::release_track_view_0043e9d0();
  nr::physics::release_track_camera_00567e00();
  nr::physics::release_track_paths_0050d050();
  stop_session_recording_tools_00550680();
  nr::physics::release_track_0050f7c0();
  menus::configure_renderer_ec_005d34a0(0, 1);
  clear_cars_0056c870();
}

namespace {

// 0042B1A0. The return from the 00427A30 getter is unused.
void __cdecl release_foreground_drivers_0042b1a0(void *, void *) {
  constexpr auto cell = [](std::uint32_t address) {
    return main_zero_state_00761000 + address - 0x00761000;
  };
  auto &count = background_field<std::uint32_t>(cell(0x00c74e08), 0);
  for (unsigned index = 48; index-- != 0;) {
    auto *const row = network::client_model_records_00c72730 + index * 0xceu;
    if (background_field<void *>(row, 0xb6))
      background_detail::remove_foreground_driver(
          row, index, current_view_locked_00da3840 != 0, cell(0x00c721f0),
          count);
  }
  for (int index = 0; index != 5; ++index)
    if (allows_class_0056c150(index, -1))
      background_detail::release_class_view(cell(0x008726f8) + index * 0xe00u,
                                            cell(0x00c72160));
  background_detail::release_class_resources(cell(0x008726c0), cell(0x00872688),
                                             cell(0x00876d0c));
}

// 00573CD0. 00578580 jumps to a bare RET at 005797E0.
void __cdecl release_session_runtime_00573cd0() {
  network::clear_ambient_voices_00593470();
  network::flush_scene_effects_005ae5d0();
  request_foreground_action_005f79a0(release_foreground_track_session_00573bc0,
                                     nullptr, nullptr);
  request_foreground_action_005f79a0(release_foreground_drivers_0042b1a0,
                                     nullptr, nullptr); // 0042B180.
  menus::prune_registered_audio_voices_004eec20();
  request_foreground_action_005f79a0(
      graphics::release_model_sound_banks_00412020, nullptr, nullptr);
}

// 0055A7D0. Poll the live lock and reload the context before every clear.
void __cdecl drain_leaving_session_0055a7d0() {
  while (session_slot(current_view_locked_00da3840)) {
    network::clear_context_received_005c2fb0(game_background_context_00c08194);
    background_sleep_005f7f90();
  }
  if (session_slot(active_background_session_00c081a2)) {
    release_session_runtime_00573cd0();
    session_slot(active_background_session_00c081a2) = 0;
  }
  network::clear_context_received_005c2fb0(game_background_context_00c08194);
}

// 00574330. The first byte excludes the slot, regardless of the second byte.
void __cdecl clear_remote_client_views_00574330() {
  for (unsigned index = 0; index != 48; ++index) {
    const auto offset = index * 0xCEu;
    if (background_field<std::uint8_t>(network::client_model_records_00c72730,
                                       offset))
      continue;
    auto &remote = background_field<std::uint8_t>(
        network::client_model_records_00c72730, offset + 1);
    if (!remote)
      continue;
    remote = 0;
    background_field<std::uint8_t>(network::client_view_first_flag_00c74dd0,
                                   0) = 1;
    network::remove_remote_recorded_model_005aa420(index);
  }
}

// 0055A8D0.
void __cdecl release_leaving_session_0055a8d0() {
  reset_background_interfaces_005390e0();
  network::default_session_transition_0055a610()->destroy_00568c30();
  if (network::recording_active_00501480())
    network::stop_recording_00501b30();
  if (static_cast<std::uint8_t>(nr::physics::check_default_model_00502460()))
    network::set_recording_mode_00502b50(1);
  network::shutdown_recording_00500730();
  clear_remote_client_views_00574330();
}

} // namespace

// Main 0059B2C0 clears the foreground lock before entering the 00574B70 drain.
void __cdecl release_current_view_0059b2c0(void *, std::uint32_t) {
  session_slot(current_view_locked_00da3840) = 0;
  release_deferred_foreground_drivers_00574b70();
}

// 0055A910. The session mode bytes stay live until teardown and the final
// clear.
void __cdecl leave_background_session_0055a910() {
  release_leaving_session_0055a8d0();
  set_game_background_phase_0055a4f0(3);
  drain_leaving_session_0055a7d0();
  session_slot(secondary_session_mode_00c0819a) = 0;
  session_slot(secondary_session_pending_00c0819b) = 0;
  session_slot(primary_session_mode_00c08198) = 0;
  session_slot(primary_session_pending_00c08199) = 0;
}

// 0055D430. Reload the context after calls that can change it.
void __cdecl close_game_background_0055d430() {
  if (primary_voice_connected_005b0540())
    close_primary_voice_005b0560();
  if (static_cast<volatile std::uint8_t &>(record_telemetry_00c081ab))
    close_telemetry_recording();
  static_cast<volatile std::uint8_t &>(session_input_mode_00d3b024) =
      0; // 0057B210.

  if (auto *context = game_background_context_00c08194) {
    network::close_primary_context_005c2910(context);
    while (network::context_state_005c2d40(game_background_context_00c08194))
      background_sleep_005f7f90();
    if (static_cast<volatile std::uint8_t &>(
            active_background_session_00c081a2)) { // 0055A820.
      if (game_background_phase_0055a5a0() == 4)
        finalize_background_race_00567140();
      leave_background_session_0055a910();
    }
    if (network::context_mode_005c2d20(game_background_context_00c08194) != 1)
      release_background_models_004346f0();
    network::release_client_transport_005c3550(
        network::context_socket_005c2e30(game_background_context_00c08194));
    network::release_primary_context_005c28c0(game_background_context_00c08194);
    game_background_context_00c08194 = nullptr;
  }

  while (server_running_005f7ca0())
    background_sleep_005f7f90();
  release_background_state_service_0059b7e0();
  network::stop_loopback_005cef50();
  network::end_network_contexts_005c25d0();
  detach_background_task_updates_0056fad0();
}

// NR2003.exe 0055A620..0055A633.
void __cdecl set_game_wake_0055a620(std::uint64_t wake) {
  *reinterpret_cast<volatile std::uint64_t *>(game_background_wake_00c06d32) =
      wake;
}

// NR2003.exe 0055A640..0055A64B.
std::uint64_t __cdecl game_wake_0055a640() {
  return *reinterpret_cast<volatile std::uint64_t *>(
      game_background_wake_00c06d32);
}

// NR2003.exe 0055AB30..0055AB39. EAX retains the input word.
std::int32_t __cdecl set_game_background_index_0055ab30(std::int32_t index) {
  *reinterpret_cast<volatile std::int32_t *>(server_selected_model_00c06926) =
      index;
  return index;
}

// Main 0055AB40 pulls the 175-byte packet through the selected index and its
// row's two flags.
const void *__cdecl active_background_player_packet_0055ab40() {
  return network::client_model_record_00574370(
      static_cast<std::uint32_t>(selected_server_model_0055ab00()));
}

// Main 0055AC50 refreshes the selected nine-byte row without changing the table
// generation.
std::uint8_t *__cdecl refresh_connection_quality_0055ac50() {
  auto *const table = main_cell(0x00c06d3e);
  const auto slot =
      static_cast<std::uint32_t>(selected_server_model_0055ab00());
  if (slot >= 48 ||
      !network::valid_context_005c2cf0(game_background_context_00c08194) ||
      network::context_state_005c2d40(game_background_context_00c08194) != 2)
    return table;

  auto *const row = table + 4 + slot * 9;
  using network::context_latency_005c32d0;
  using network::context_status_ratio_005c3320;
  // The latency is doubled in ST0 before the store rounds it to float.
  row[0] = 1;
  const double latency =
      static_cast<double>(context_latency_005c32d0(game_background_context_00c08194));
  background_field<float>(row, 1) = static_cast<float>(latency + latency);
  background_field<float>(row, 5) =
      context_status_ratio_005c3320(game_background_context_00c08194);
  return table;
}

// NR2003.exe 00538B00..00538B05.
BackgroundFirstObject *__cdecl background_first_object_00538b00() {
  return *reinterpret_cast<BackgroundFirstObject *volatile *>(
      startup_interface_slot_00be0e38);
}

// NR2003.exe 00538B10..00538B15.
BackgroundSecondObject *__cdecl background_second_object_00538b10() {
  return *reinterpret_cast<BackgroundSecondObject *volatile *>(
      startup_interface_slot_00be0e3c);
}

// Main 0055C4B0..0055C510. A clear packet bit leaves the live phase untouched.
void __cdecl phase_four_provider_0055c4b0(std::uint8_t *packet) {
  if ((packet[0] & 0x40u) == 0)
    return;
  if (network::recording_active_00501480() != 0)
    network::finish_transition_record_00501ae0();

  background_field<std::int32_t>(main_cell(0x00c074c0), 0) =
      network::background_count_005f7cb0();
  const auto request = game_background_request_0055a5c0();
  set_game_background_phase_0055a4f0(5);
  set_game_background_request_0055a5b0(request);
  if (request == 3) {
    const auto *transition = reinterpret_cast<const std::uint8_t *>(
        network::default_session_transition_0055a610());
    background_field<std::uint32_t>(main_cell(0x00c07fe4), 0) =
        network::recording_word(transition + 4);
  }
  network::default_session_transition_0055a610()->set_replay_rate_00569270(0);
  stop_focused_input_effects_005d0910();
}

// 0055D060. Invalidate old car packets before resetting the model clock.
void __cdecl reset_game_background_clock_0055d060() {
  auto &revision =
      *reinterpret_cast<volatile std::uint32_t *>(car_packet_flag_00c0819c);
  revision = revision + 1;
  network::reset_client_model_clock();
  if (network::recording_active_00501480())
    network::stop_recording_00501b30();
}

// NR2003.exe 0055CEF0, 357 bytes. Reload the context after every native call.
void __cdecl task_callback_0055cef0() {
  test_stack_usage_begin_005cfda4(game_background_begin_text_0074deb8, 0x3C00);
  initialize_game_background_0055d0e0();
  background_sleep_005f7f90();
  game_background_bind_queue_0074daf8(0,
                                      network::client_message_queue_00c067ec);
  while (server_running_005f7ca0()) {
    if (!foreground_running_005f7c80() || game_background_phase_0055a5a0() == 7)
      break;
    if (game_control_word_005676f0() != 0x77F)
      reset_game_control_word_00567704(1, 3);
    set_game_wake_0055a620(expected_task_wake_005f7ff0());
    drain_task_updates_005f8ec0();
    if (clock_smash_pending_005f7c20()) {
      reset_game_background_clock_0055d060();
      clear_clock_smash_005f7c40();
    }
    if (!network::valid_context_005c2cf0(game_background_context_00c08194) ||
        network::context_mode_005c2d20(game_background_context_00c08194) != 1 ||
        network::context_state_005c2d40(game_background_context_00c08194) !=
            2) {
      update_game_session_0057abc0();
    }
    if (!network::valid_context_005c2cf0(game_background_context_00c08194) ||
        network::context_mode_005c2d20(game_background_context_00c08194) != 1) {
      update_game_background_0055c830();
    }
    update_game_background_views_005743f0();
    background_first_object_00538b00()->update_0053ab70();
    background_first_object_00538b00()->update_0053add0();
    background_second_object_00538b10()->update_0053c440();
    publish_game_background_0055d390();
    update_game_states_0059b650();
    background_sleep_005f7f90();
  }
  close_game_background_0055d430();
  set_game_background_index_0055ab30(-1);
  set_game_background_phase_0055a4f0(0);
  test_stack_usage_end_005cfd80(game_background_end_text_0074debc, 0x3C00);
}

} // namespace nr2003::core

