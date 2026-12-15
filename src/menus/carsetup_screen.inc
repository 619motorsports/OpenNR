// ============================================================================
// Car Setup / Garage Screen
//   carsetup.win   (0x008BE5E0, stock vtable 0x006F0A30, cache 0x0073ACDC)
//   carsetup_a.win (0x008B9ED8, stock vtable 0x006F0910, cache 0x00739EEC)
//   Shared control binding table: stock 0x007385C0 (137 bindings)
// ============================================================================

// Forward declarations for recovered setup calibration & descriptor tables in
// nr2003::core (src/core/game_setup_parameters.cpp & vehicle_state_startup.cpp).
} // close anonymous namespace temporarily to declare nr2003::core / network externs
} // close nr2003::core
namespace nr2003::network {
std::uint16_t __cdecl crc16_005f7610(const std::uint8_t *, std::uint32_t,
                                     std::uint32_t);
}
namespace nr2003::core {
extern std::uint8_t auxiliary_parameter_entries_00c05150[];
std::uint8_t *__cdecl apply_setup_calibration_00425ad0(std::uint8_t *);
std::uint32_t __cdecl refresh_live_setup_00425c20(std::uint8_t *);
std::uint8_t *__fastcall finish_session_setup_calibration_00558770(
    std::uint8_t *);
std::uint32_t __fastcall load_track_setup_00558aa0(std::uint8_t *, void *,
                                                   const char *);
std::int32_t __fastcall unpack_track_settings_words_00558830(
    std::uint8_t *, void *, int, unsigned long, void *, std::uint32_t);
std::uint32_t __fastcall read_replay_preset_names_005591f0(
    std::uint8_t *, void *, const char *, const char *, char *, char *, char *);
std::uint32_t __fastcall save_replay_preset_names_005592b0(
    std::uint8_t *, void *, const char *, const char *, const char *,
    const char *, const char *);
std::uint32_t __fastcall load_replay_preset_setups_00559470(std::uint8_t *,
                                                            void *,
                                                            const char *,
                                                            void *);
void __cdecl build_player_directory_00445080(char *, std::uint32_t);
std::uint8_t *__cdecl background_configuration_0055a680();
std::int32_t __cdecl game_background_request_0055a5c0();
namespace {

struct CarSetupEntry {
  char filename[160];
  char stem[128];
  char display_name[128];
  char full_path[MAX_PATH];
  bool is_user;
};

struct CarSetupState {
  void *tab_garage_mode;           // [self + 0x44] tabGarageMode (kind 0x12)
  void *grp_fill_to;               // [self + 0x48] grpFillTo (kind 0x16)
  void *grp_engine_type;           // [self + 0x4c] grpEngineType (kind 0x16)
  void *grp_drive_train;           // [self + 0x50] grpDriveTrain (kind 0x16)
  void *grp_n3_suspension;         // [self + 0x54] grpN3Suspension (kind 0x16)
  void *grp_weight_aero;           // [self + 0x58] grpWeightAero (kind 0x16)
  void *grp_common_settable;       // [self + 0x5c] grpCommonSettableValues
  void *sli_wedge;                 // [self + 0x60] slicntrlN3Wedge (kind 0x0e)
  void *sli_fr_bias;               // [self + 0x64] slicntrlN3FRBias (kind 0x0e)
  void *sli_lr_bias;               // [self + 0x68] slicntrlN3LRBias (kind 0x0e)
  void *lst_qualify_setup;         // [self + 0x84] lstQualifySetup
  void *lst_race_setup;            // [self + 0x9c] lstRaceSetup
  void *lst_current_setup;         // [self + 0xb4] lstCurrentSetup
  void *grp_track_notes_pad;       // [self + 0x3273] grpTrackNotesPad
  void *grp_setup_notes_pad;       // [self + 0x4681] grpSetupNotesPad
  std::int32_t active_tab;         // [self + 0xb8] 0=Susp, 1=DriveTrain, 2=WeightAero
  bool is_arcade;                  // true for carsetup_a.win (0x008B9ED8)
  bool asym_sync;                  // [self + 0xbc] true = mirror L/R edits
  bool dirty;                      // [self + 0x4dd] unsaved edits flag
  bool setup_loaded;               // true once working_setup copied from 0x00C055C0
  char track_dir[64];              // active track folder (e.g. "daytona")
  char player_dir[128];            // active player folder (e.g. "Player")
  char user_setups_dir[MAX_PATH];  // <home>\players\<player>\setups\<track>
  char qualify_setup_name[260];    // [self + 0xbd] PLSD slot 0 (leading '\' = track preset)
  char race_setup_name[260];       // [self + 0x1bd] PLSD slot 1
  char default_setup_name[260];    // [self + 0x2bd] PLSD slot 2
  char current_setup_name[260];    // [self + 0x3bd] active setup preset key
  CarSetupEntry setups[128];       // enumerated user + track setups
  std::int32_t setup_count;
  std::int32_t current_setup_idx;
  std::int32_t qualify_setup_idx;  // -1 = <-None->, >= 0 = index into setups[]
  std::int32_t race_setup_idx;     // -1 = <-None->, >= 0 = index into setups[]
  alignas(4) std::uint8_t working_setup[0xF00]; // [self + 0x4e2], 0xEFD bytes
};

CarSetupState carsetup_state = {};

// ----------------------------------------------------------------------------
// Setup parameter descriptor helpers (stock 0x00557D80..0x00558530)
// Descriptor layout at *(uint32_t*)(0x00C05150 + 2 + 6 * index):
//   +0x00: uint16_t type (3 = int32, 4 = float)
//   +0x02: int32/float min
//   +0x06: int32/float max
//   +0x0A: int32/float step
//   +0x12: uint32_t (__cdecl *encode)(uint32_t raw)
//   +0x16: uint32_t (__cdecl *decode)(uint32_t stored)
// ----------------------------------------------------------------------------

inline const std::uint8_t *carsetup_param_desc(std::uint32_t index) {
  const auto addr = *reinterpret_cast<const std::uint32_t *>(
      auxiliary_parameter_entries_00c05150 + 2u + 6u * index);
#ifndef _WIN32
  return nr::platform::u32_to_ptr<const std::uint8_t>(addr);
#else
  return reinterpret_cast<const std::uint8_t *>(addr);
#endif
}

inline std::uint32_t carsetup_decode_raw(const std::uint8_t *setup,
                                         std::uint32_t index) {
  const auto *const desc = carsetup_param_desc(index);
  if (!desc)
    return 0u;
  const auto stored =
      *reinterpret_cast<const std::uint32_t *>(setup + 4u * index);
  using DecodeFn = std::uint32_t(__cdecl *)(std::uint32_t);
#ifndef _WIN32
  DecodeFn fn = nullptr;
  std::memcpy(&fn, desc + 0x12u + sizeof(void *), sizeof(fn));
  if (!fn)
    return stored;
  return fn(stored);
#else
  const auto fn_addr =
      *reinterpret_cast<const std::uint32_t *>(desc + 0x16u);
  if (!fn_addr)
    return stored;
  return reinterpret_cast<DecodeFn>(fn_addr)(stored);
#endif
}

inline void carsetup_encode_raw(std::uint8_t *setup, std::uint32_t index,
                                std::uint32_t raw) {
  const auto *const desc = carsetup_param_desc(index);
  if (!desc)
    return;
  using EncodeFn = std::uint32_t(__cdecl *)(std::uint32_t);
#ifndef _WIN32
  EncodeFn fn = nullptr;
  std::memcpy(&fn, desc + 0x12u, sizeof(fn));
  const std::uint32_t encoded = fn ? fn(raw) : raw;
#else
  const auto fn_addr =
      *reinterpret_cast<const std::uint32_t *>(desc + 0x12u);
  const std::uint32_t encoded =
      fn_addr ? reinterpret_cast<EncodeFn>(fn_addr)(raw) : raw;
#endif
  *reinterpret_cast<std::uint32_t *>(setup + 4u * index) = encoded;
}

// Stock 0x00557EE0: read decoded int32 setup parameter.
inline std::int32_t carsetup_read_word(const std::uint8_t *setup,
                                       std::uint32_t index) {
  return static_cast<std::int32_t>(carsetup_decode_raw(setup, index));
}

// Stock 0x00557E40: read decoded float setup parameter.
inline float carsetup_read_float(const std::uint8_t *setup,
                                 std::uint32_t index) {
  const std::uint32_t bits = carsetup_decode_raw(setup, index);
  float val = 0.0f;
  std::memcpy(&val, &bits, sizeof(val));
  return val;
}

// Stock 0x005581D0: write int32 setup parameter directly.
inline void carsetup_write_word(std::uint8_t *setup, std::uint32_t index,
                                std::int32_t val) {
  carsetup_encode_raw(setup, index, static_cast<std::uint32_t>(val));
}

// Stock 0x005582D0: number of discrete steps (max_index) for parameter.
inline std::int32_t carsetup_max_index(std::uint32_t index) {
  const auto *const desc = carsetup_param_desc(index);
  if (!desc)
    return 0;
  const std::uint16_t type = *reinterpret_cast<const std::uint16_t *>(desc);
  if (type == 4u) {
    float mn = 0.0f, mx = 0.0f, st = 0.0f;
    std::memcpy(&mn, desc + 0x02u, 4);
    std::memcpy(&mx, desc + 0x06u, 4);
    std::memcpy(&st, desc + 0x0au, 4);
    if (st == 0.0f)
      return 0;
    return static_cast<std::int32_t>((mx - mn) / st + 0.1f);
  }
  const auto mn = *reinterpret_cast<const std::int32_t *>(desc + 0x02u);
  const auto mx = *reinterpret_cast<const std::int32_t *>(desc + 0x06u);
  const auto st = *reinterpret_cast<const std::int32_t *>(desc + 0x0au);
  if (st == 0)
    return 0;
  return (mx - mn) / st;
}

// Stock 0x00558320: current discrete step index of parameter.
inline std::int32_t carsetup_get_index(const std::uint8_t *setup,
                                       std::uint32_t index) {
  const auto *const desc = carsetup_param_desc(index);
  if (!desc)
    return 0;
  const std::uint16_t type = *reinterpret_cast<const std::uint16_t *>(desc);
  const std::uint32_t raw = carsetup_decode_raw(setup, index);
  if (type == 3u) {
    const auto mn = *reinterpret_cast<const std::int32_t *>(desc + 0x02u);
    const auto st = *reinterpret_cast<const std::int32_t *>(desc + 0x0au);
    if (st == 0)
      return 0;
    return (static_cast<std::int32_t>(raw) - mn) / st;
  }
  float val = 0.0f, mn = 0.0f, st = 0.0f;
  std::memcpy(&val, &raw, 4);
  std::memcpy(&mn, desc + 0x02u, 4);
  std::memcpy(&st, desc + 0x0au, 4);
  if (st == 0.0f)
    return 0;
  return static_cast<std::int32_t>((val - mn) / st + 0.1f);
}

// Stock 0x00558380: set parameter by discrete step index.
inline void carsetup_set_index(std::uint8_t *setup, std::uint32_t index,
                               std::int32_t step_idx) {
  const auto *const desc = carsetup_param_desc(index);
  if (!desc)
    return;
  const std::int32_t max_idx = carsetup_max_index(index);
  if (step_idx < 0)
    step_idx = 0;
  if (step_idx > max_idx)
    step_idx = max_idx;
  const std::uint16_t type = *reinterpret_cast<const std::uint16_t *>(desc);
  if (type == 4u) {
    float mn = 0.0f, st = 0.0f;
    std::memcpy(&mn, desc + 0x02u, 4);
    std::memcpy(&st, desc + 0x0au, 4);
    const float val = mn + static_cast<float>(step_idx) * st;
    std::uint32_t bits = 0u;
    std::memcpy(&bits, &val, 4);
    carsetup_encode_raw(setup, index, bits);
  } else {
    const auto mn = *reinterpret_cast<const std::int32_t *>(desc + 0x02u);
    const auto st = *reinterpret_cast<const std::int32_t *>(desc + 0x0au);
    carsetup_encode_raw(setup, index,
                        static_cast<std::uint32_t>(mn + step_idx * st));
  }
}

// Stock 0x005583E0: increment or decrement parameter by 1 step; returns true if
// the discrete step index changed.
inline bool carsetup_step_param(std::uint8_t *setup, std::uint32_t index,
                                bool is_inc) {
  const auto *const desc = carsetup_param_desc(index);
  if (!desc)
    return false;
  const std::int32_t cur_idx = carsetup_get_index(setup, index);
  const std::int32_t max_idx = carsetup_max_index(index);
  std::int32_t next_idx = is_inc ? (cur_idx + 1) : (cur_idx - 1);
  if (next_idx < 0)
    next_idx = 0;
  if (next_idx > max_idx)
    next_idx = max_idx;
  if (next_idx == cur_idx)
    return false;
  carsetup_set_index(setup, index, next_idx);
  return true;
}

// Stock 0x00481E60: opposite corner on the same axle (0<->1, 2<->3).
inline std::uint32_t carsetup_opposite_corner(std::uint32_t corner) {
  return corner ^ 1u;
}

// ----------------------------------------------------------------------------
// UI helper wrappers
// ----------------------------------------------------------------------------

inline void carsetup_hide_by_name(void *self, const char *name) {
  void *const resource = field<void *>(self, 0x20);
  if (!resource || !name)
    return;
  void *const root = field<void *>(resource, 0x29);
  if (!root)
    return;
  void *const record = menus::find_layout_record_0060e070(root, name);
  if (!record)
    return;
  widget_hide(field<void *>(record, 0x46d));
}

inline void carsetup_set_label(void *resource, const char *name,
                               const char *text) {
  if (!resource || !name || !text)
    return;
  void *lbl = nullptr;
  if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl, name) && lbl)
    label_set_text(lbl, text);
}

// Stock 0047E286..0047F7E6: set UTF-16 label text directly via vtable[0x68/4]
// so non-ASCII unit glyphs such as degree sign (U+00B0) render faithfully.
inline void carsetup_set_label_wide(void *resource, const char *name,
                                    const std::uint16_t *text) {
  if (!resource || !name || !text)
    return;
  void *lbl = nullptr;
  if (!menus::find_dialog_title_005fbf80(resource, nullptr, &lbl, name) || !lbl)
    return;
  void **const holder = field<void **>(lbl, 0x1ae);
  if (!holder || !*holder)
    return;
  void *const sprite = *holder;
  auto *const vtbl = field<void *const *>(sprite, 0);
  if (vtbl && vtbl[0x68 / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, const std::uint16_t *)>(
        vtbl[0x68 / 4])(sprite, nullptr, text);
  }
}

inline void carsetup_hide_label(void *resource, const char *name) {
  if (!resource || !name)
    return;
  void *lbl = nullptr;
  if (menus::find_dialog_title_005fbf80(resource, nullptr, &lbl, name) && lbl)
    widget_hide(lbl);
}

// Stock 0x004430C0: metric units flag at [0x00895C74] (0 = imperial, 1 = metric).
inline bool carsetup_is_metric_004430c0() {
  return field<std::int32_t>(arena_cell(0x00895c74u), 0) != 0;
}

// Stock 0x004352C0: format length (inches -> "%.*f in." or *2.54 -> "%.*f cm").
inline void carsetup_fmt_length_004352c0(char *buf, std::size_t cap,
                                         double val_in, int decimals) {
  if (carsetup_is_metric_004430c0()) {
    std::snprintf(buf, cap, "%.*f cm", decimals, val_in * 2.54);
  } else {
    std::snprintf(buf, cap, "%.*f in.", decimals, val_in);
  }
}

// Stock 0x00435420: format weight/spring (lbs -> "%.*f lb." or *0.4536 -> "%.*f kg").
inline void carsetup_fmt_weight_00435420(char *buf, std::size_t cap,
                                         double val_lbs, int decimals) {
  if (carsetup_is_metric_004430c0()) {
    std::snprintf(buf, cap, "%.*f kg", decimals, val_lbs * 0.4536);
  } else {
    std::snprintf(buf, cap, "%.*f lb.", decimals, val_lbs);
  }
}

// Stock 0x00435D70: format tire pressure (psi -> "%.*f psi" or *6.895 -> "%.*f kPa").
inline void carsetup_fmt_pressure_00435d70(char *buf, std::size_t cap,
                                           double val_psi, int decimals) {
  if (carsetup_is_metric_004430c0()) {
    std::snprintf(buf, cap, "%.*f kPa", decimals, val_psi * 6.895);
  } else {
    std::snprintf(buf, cap, "%.*f psi", decimals, val_psi);
  }
}

// Stock 0x00435F20: format angle with U+00B0 degree glyph (string 0x291F: L"%.*f °").
inline void carsetup_set_angle_label_00435f20(void *resource, const char *name,
                                              double val_deg, int decimals) {
  char ascii[48];
  std::snprintf(ascii, sizeof(ascii), "%.*f ", decimals, val_deg);
  std::uint16_t wide[64] = {};
  std::size_t i = 0;
  for (; i + 2u < 64u && ascii[i] != '\0'; ++i)
    wide[i] = static_cast<std::uint8_t>(ascii[i]);
  wide[i++] = 0x00b0u; // '°'
  wide[i] = 0u;
  carsetup_set_label_wide(resource, name, wide);
}

// Stock 0x00435FB0: format fuel volume (gallons -> "%.*f gallon(s)" or *3.785 -> "%.*f liter(s)").
inline void carsetup_fmt_volume_00435fb0(char *buf, std::size_t cap,
                                         double val_gal, int decimals) {
  const bool singular = (val_gal <= 1.0);
  if (carsetup_is_metric_004430c0()) {
    std::snprintf(buf, cap, "%.*f %s", decimals, val_gal * 3.785,
                  singular ? "liter" : "liters");
  } else {
    std::snprintf(buf, cap, "%.*f %s", decimals, val_gal,
                  singular ? "gallon" : "gallons");
  }
}

// Stock 0x004360C0: format percentage (string 0x2915: "%.*f %%").
inline void carsetup_fmt_percent_004360c0(char *buf, std::size_t cap,
                                          double val_pct, int decimals) {
  std::snprintf(buf, cap, "%.*f %%", decimals, val_pct);
}

// Stock 0x0047CC90: enable button auto-repeat on an arrow button.
inline void carsetup_enable_repeat(void *resource, const char *name) {
  if (!resource || !name)
    return;
  void *btn = nullptr;
  if (menus::find_dialog_action_005fbec0(resource, nullptr, &btn, name) &&
      btn) {
    field<std::uint32_t>(btn, 0x1ba) = 2u;
  }
}

// ----------------------------------------------------------------------------
// Display refresh (stock 0x00484F70 / 0x00483FF0 / 0x00485070 / 0x004851A0 /
// 0x00485210 / 0x00484E70)
// ----------------------------------------------------------------------------

void carsetup_update_sliders_00484e70(void *resource) {
  auto *const setup = carsetup_state.working_setup;
  if (carsetup_state.sli_wedge) {
    const std::int32_t mx = carsetup_max_index(0x40u);
    const std::int32_t cur = carsetup_get_index(setup, 0x40u);
    slider_set_range_value(resource, "slicntrlN3Wedge", nullptr, 0, mx, cur,
                           nullptr);
  }
  if (carsetup_state.sli_fr_bias) {
    const std::int32_t mx = carsetup_max_index(0x3fu);
    const std::int32_t cur = carsetup_get_index(setup, 0x3fu);
    slider_set_range_value(resource, "slicntrlN3FRBias", nullptr, 0, mx, cur,
                           nullptr);
  }
  if (carsetup_state.sli_lr_bias) {
    const std::int32_t mx = carsetup_max_index(0x3eu);
    const std::int32_t cur = carsetup_get_index(setup, 0x3eu);
    slider_set_range_value(resource, "slicntrlN3LRBias", nullptr, 0, mx,
                           mx - cur, nullptr);
  }
}

void carsetup_update_common_display(void *resource) {
  auto *const setup = carsetup_state.working_setup;
  char buf[96];

  // Stock 0x0047E560: tire cold/hot pressures (00435D70, 1 decimal) & I/M/O
  // temps (%3ld in °F or °C, or "-" when no hot telemetry is present).
  const bool metric = carsetup_is_metric_004430c0();
  static constexpr const char *kCornerTag[4] = {"LF", "RF", "LR", "RR"};
  for (std::uint32_t c = 0u; c < 4u; ++c) {
    char name[32];
    const float cold_psi = carsetup_read_float(setup, c);
    std::snprintf(name, sizeof(name), "TextCold%s", kCornerTag[c]);
    carsetup_fmt_pressure_00435d70(buf, sizeof(buf), cold_psi, 1);
    carsetup_set_label(resource, name, buf);

    const float hot_psi = carsetup_read_float(setup, 0x47u + c);
    const bool hot_valid = (hot_psi > 0.01f);
    std::snprintf(name, sizeof(name), "TextHot%s", kCornerTag[c]);
    if (hot_valid) {
      carsetup_fmt_pressure_00435d70(buf, sizeof(buf), hot_psi, 1);
      carsetup_set_label(resource, name, buf);
    } else {
      carsetup_set_label(resource, name, "-");
    }

    // Stock 0047E560 & 00425CDB..00425DC6: params 0x4B+3*c+{0,1,2} are Outside, Middle, Inside.
    static constexpr const char *kTempKind[3] = {"Outside", "Middle", "Inside"};
    for (std::uint32_t t = 0u; t < 3u; ++t) {
      std::snprintf(name, sizeof(name), "Text%s%s", kTempKind[t],
                    kCornerTag[c]);
      if (hot_valid) {
        const float temp_c = carsetup_read_float(setup, 0x4bu + 3u * c + t);
        const auto temp_val = static_cast<std::int32_t>(
            metric ? (temp_c + 0.5f) : (temp_c * 1.8f + 32.0f + 0.5f));
        std::snprintf(buf, sizeof(buf), "%3d", temp_val);
        carsetup_set_label(resource, name, buf);
      } else {
        carsetup_set_label(resource, name, "-");
      }
    }
  }

  // Stock 0x0047E230: Steering Ratio (param 0x30).
  std::snprintf(buf, sizeof(buf), "%2d:1", carsetup_read_word(setup, 0x30u));
  carsetup_set_label(resource, "SteeringRatioText", buf);

  // Stock 0x0047E2A0: Fuel volume & laps (params 0x31, 0x5B, 0x5C).
  // Decoded params 0x31 (fill-to) and 0x5C (current) are already in gallons;
  // param 0x5B is miles-per-gallon. Track length at [0x00BDDF2C] is in meters
  // (stock default 2000.0f at 0047CD71). Both volume and laps are combined into
  // FillToVolumeText / CurrentVolumeText ("%s %ld %s") and FillToLapsText /
  // CurrentLapsText are hidden (0047E510..0047E557) so they never overlap.
  float track_len_m = field<float>(arena_cell(0x00bddf2cu), 0);
  if (track_len_m <= 0.0f)
    track_len_m = 2000.0f;
  float track_len_mi = track_len_m * 0.0006214f;
  if (track_len_mi < 0.001f)
    track_len_mi = 0.001f;
  const float mpg = carsetup_read_float(setup, 0x5bu);
  const float laps_per_gal = mpg / track_len_mi;

  auto calc_laps = [&](float gal) -> std::int32_t {
    float raw = gal * laps_per_gal;
    if (raw < 0.0f)
      raw = 0.0f;
    else if (raw > 999.0f)
      raw = 999.0f;
    return static_cast<std::int32_t>(raw + 0.1f);
  };

  const float fill_gal = static_cast<float>(carsetup_read_word(setup, 0x31u));
  const float cur_gal = carsetup_read_float(setup, 0x5cu);
  const std::int32_t fill_laps = calc_laps(fill_gal);
  const std::int32_t cur_laps = calc_laps(cur_gal);

  char vol_buf[48];
  carsetup_fmt_volume_00435fb0(vol_buf, sizeof(vol_buf), fill_gal, 0);
  std::snprintf(buf, sizeof(buf), "%s %d %s", vol_buf, fill_laps,
                (fill_laps == 1) ? "Lap" : "Laps");
  carsetup_set_label(resource, "FillToVolumeText", buf);

  carsetup_fmt_volume_00435fb0(vol_buf, sizeof(vol_buf), cur_gal, 0);
  std::snprintf(buf, sizeof(buf), "%s %d %s", vol_buf, cur_laps,
                (cur_laps == 1) ? "Lap" : "Laps");
  carsetup_set_label(resource, "CurrentVolumeText", buf);

  carsetup_hide_label(resource, "FillToLapsText");
  carsetup_hide_label(resource, "CurrentLapsText");
}

// Stock 0x00485070: Tab 0 (Chassis / Suspension) labels.
void carsetup_update_tab0_suspension(void *resource) {
  auto *const setup = carsetup_state.working_setup;
  char buf[64];

  checkbox_set_checked(resource, "chkN3AsymmetricalEdit",
                       carsetup_state.asym_sync ? 0u : 1u);

  static constexpr const char *kCornerTag[4] = {"LF", "RF", "LR", "RR"};
  for (std::uint32_t c = 0u; c < 4u; ++c) {
    char name[40];
    // Stock 0047E959 -> 00435D70(..., 1): Tire pressure (psi / kPa).
    std::snprintf(name, sizeof(name), "N3TirePressure%sText", kCornerTag[c]);
    carsetup_fmt_pressure_00435d70(buf, sizeof(buf),
                                   carsetup_read_float(setup, c), 1);
    carsetup_set_label(resource, name, buf);

    // Stock 0047E9BE: Compression (%d).
    std::snprintf(name, sizeof(name), "N3Compression%sText", kCornerTag[c]);
    std::snprintf(buf, sizeof(buf), "%d",
                  carsetup_read_word(setup, 0x04u + c));
    carsetup_set_label(resource, name, buf);

    // Stock 0047EB00: Rebound (%d).
    std::snprintf(name, sizeof(name), "N3Rebound%sText", kCornerTag[c]);
    std::snprintf(buf, sizeof(buf), "%d",
                  carsetup_read_word(setup, 0x0cu + c));
    carsetup_set_label(resource, name, buf);

    // Stock 0047EC3D -> 00435420(..., 2): Springs (%.2f lb. / %.2f kg).
    std::snprintf(name, sizeof(name), "N3Springs%sText", kCornerTag[c]);
    carsetup_fmt_weight_00435420(
        buf, sizeof(buf),
        static_cast<double>(carsetup_read_word(setup, 0x14u + c)), 2);
    carsetup_set_label(resource, name, buf);

    // Stock 0047ED46: Spring rubbers (%.2f).
    std::snprintf(name, sizeof(name), "N3SpringRubbers%sText", kCornerTag[c]);
    std::snprintf(buf, sizeof(buf), "%.2f",
                  carsetup_read_float(setup, 0x18u + c));
    carsetup_set_label(resource, name, buf);

    // Stock 0047EDA6 -> 004352C0(..., 2): Bump rubbers (%.2f in. / %.2f cm).
    std::snprintf(name, sizeof(name), "N3BumpRubbers%sText", kCornerTag[c]);
    carsetup_fmt_length_004352c0(buf, sizeof(buf),
                                 carsetup_read_float(setup, 0x1cu + c), 2);
    carsetup_set_label(resource, name, buf);

    // Stock 0047EE06 -> 00435F20(..., 2): Camber (%.2f °).
    std::snprintf(name, sizeof(name), "N3Camber%sText", kCornerTag[c]);
    carsetup_set_angle_label_00435f20(resource, name,
                                      carsetup_read_float(setup, 0x20u + c), 2);

    // Stock 0047EE6F -> 00435F20(..., 2): Caster (%.2f °).
    if (c < 2u) {
      std::snprintf(name, sizeof(name), "N3Caster%sText", kCornerTag[c]);
      carsetup_set_angle_label_00435f20(
          resource, name, carsetup_read_float(setup, 0x43u + c), 2);
    }

    // Stock 0047EECF -> 004352C0(..., 2): Ride height (%.2f in. / %.2f cm).
    std::snprintf(name, sizeof(name), "N3RideHeight%sText", kCornerTag[c]);
    carsetup_fmt_length_004352c0(buf, sizeof(buf),
                                 carsetup_read_float(setup, 0x24u + c), 2);
    carsetup_set_label(resource, name, buf);
  }

  // Stock 0047EF41 / 0047EF85 -> 004352C0(..., 2): Track bar LR/RR.
  carsetup_fmt_length_004352c0(buf, sizeof(buf),
                               carsetup_read_float(setup, 0x2du), 2);
  carsetup_set_label(resource, "N3TrackBarLRText", buf);
  carsetup_fmt_length_004352c0(buf, sizeof(buf),
                               carsetup_read_float(setup, 0x2eu), 2);
  carsetup_set_label(resource, "N3TrackBarRRText", buf);

  // Stock 0x0047EFC0: Brake bias (004360C0, 0), Front roll couple (004360C0, 1),
  // Toe / Sway bars / Stagger (004352C0, 3).
  carsetup_fmt_percent_004360c0(
      buf, sizeof(buf), static_cast<double>(carsetup_read_word(setup, 0x28u)),
      0);
  carsetup_set_label(resource, "N3BrakeBiasText", buf);
  carsetup_fmt_percent_004360c0(buf, sizeof(buf),
                                carsetup_read_float(setup, 0x5du), 1);
  carsetup_set_label(resource, "txtFrontRollCouple", buf);
  carsetup_fmt_length_004352c0(buf, sizeof(buf),
                               carsetup_read_float(setup, 0x29u), 3);
  carsetup_set_label(resource, "N3ToeFrontText", buf);
  carsetup_fmt_length_004352c0(buf, sizeof(buf),
                               carsetup_read_float(setup, 0x63u), 3);
  carsetup_set_label(resource, "N3SwayBarFText", buf);
  carsetup_fmt_length_004352c0(buf, sizeof(buf),
                               carsetup_read_float(setup, 0x64u), 3);
  carsetup_set_label(resource, "N3SwayBarRText", buf);
  carsetup_fmt_length_004352c0(buf, sizeof(buf),
                               carsetup_read_float(setup, 0x41u), 3);
  carsetup_set_label(resource, "N3StaggerFText", buf);
  carsetup_fmt_length_004352c0(buf, sizeof(buf),
                               carsetup_read_float(setup, 0x42u), 3);
  carsetup_set_label(resource, "N3StaggerRText", buf);
}

// Stock 0x004851A0: Tab 1 (Drivetrain / Aero) labels.
void carsetup_update_tab1_drivetrain(void *resource) {
  auto *const setup = carsetup_state.working_setup;
  char buf[64];

  static constexpr const char *kTransLabels[6] = {
      "FirstTransText",  "SecondTransText", "ThirdTransText",
      "FourthTransText", "FifthTransText",  "SixthTransText"};
  static constexpr const char *kFinalLabels[6] = {
      "FirstFinalDriveText", "SecondFinalDriveText", "lblThirdFinalDriveText",
      "FourthFinalDriveText", "FifthFinalDriveText", "SixthFinalDriveText"};

  const float diff_ratio = carsetup_read_float(setup, 0x6eu);
  for (std::uint32_t g = 0u; g < 6u; ++g) {
    const std::int32_t denom = carsetup_read_word(setup, 0x71u + g);
    const std::int32_t numer = carsetup_read_word(setup, 0x7au + g);
    const float gear_ratio =
        (denom != 0) ? (static_cast<float>(numer) / static_cast<float>(denom))
                     : carsetup_read_float(setup, 0x68u + g);
    std::snprintf(buf, sizeof(buf), "%.3f", gear_ratio);
    carsetup_set_label(resource, kTransLabels[g], buf);

    const float final_ratio =
        carsetup_read_float(setup, 0x68u + g) * diff_ratio;
    std::snprintf(buf, sizeof(buf), "%6.3f:1", final_ratio);
    carsetup_set_label(resource, kFinalLabels[g], buf);
  }

  // Stock 0x0047F6B0: Diff ratio (%.3f), Grille tape (004360C0, 0),
  // Spoiler angle (00435F20, 0).
  std::snprintf(buf, sizeof(buf), "%.3f", diff_ratio);
  carsetup_set_label(resource, "txtN3DiffRatio", buf);
  carsetup_fmt_percent_004360c0(
      buf, sizeof(buf), static_cast<double>(carsetup_read_word(setup, 0x3bu)),
      0);
  carsetup_set_label(resource, "txtN3GrilleTape", buf);
  carsetup_set_angle_label_00435f20(
      resource, "txtN3SpoilerAngle",
      static_cast<double>(carsetup_read_word(setup, 0x3du)), 0);
  radio_set_index(resource, "radEngineType", carsetup_read_word(setup, 0x32u));
}

// Stock 0x00485210 -> 0x0047F260: Tab 2 (Weight / Balance) labels & sliders.
void carsetup_update_tab2_weight(void *resource) {
  auto *const setup = carsetup_state.working_setup;
  char buf[64];

  const std::int32_t w_lf = carsetup_read_word(setup, 0x5eu);
  const std::int32_t w_rf = carsetup_read_word(setup, 0x5fu);
  const std::int32_t w_lr = carsetup_read_word(setup, 0x60u);
  const std::int32_t w_rr = carsetup_read_word(setup, 0x61u);
  const float total_w = static_cast<float>(w_lf + w_rf + w_lr + w_rr);

  // Stock 0047F2A2..0047F4E2 (string 0x291C: "%1 lbs. (%2%%)"):
  //   FRBias: front_lbs = 0.5 * total_w - param(0x3F)
  //   LRBias: left_lbs  = 0.5 * total_w + param(0x3E)
  //   Wedge:  wedge_lbs = param(0x40), pct = |(wedge_lbs + total_w) / (2 * total_w) * 100|
  const std::int32_t off_fr = carsetup_read_word(setup, 0x3fu);
  const std::int32_t off_lr = carsetup_read_word(setup, 0x3eu);
  const std::int32_t wedge_lbs = carsetup_read_word(setup, 0x40u);

  const float front_lbs =
      (total_w > 0.0f) ? (0.5f * total_w - static_cast<float>(off_fr)) : 0.0f;
  const float front_pct =
      (total_w > 0.0f) ? std::fabs(front_lbs / total_w * 100.0f) : 50.0f;
  const float left_lbs =
      (total_w > 0.0f) ? (0.5f * total_w + static_cast<float>(off_lr)) : 0.0f;
  const float left_pct =
      (total_w > 0.0f) ? std::fabs(left_lbs / total_w * 100.0f) : 50.0f;
  const float wedge_pct =
      (total_w > 0.0f)
          ? std::fabs((static_cast<float>(wedge_lbs) + total_w) /
                      (2.0f * total_w) * 100.0f)
          : 50.0f;

  std::snprintf(buf, sizeof(buf), "%d lbs. (%2.1f%%)",
                static_cast<std::int32_t>(front_lbs + 0.1f), front_pct);
  carsetup_set_label(resource, "txtN3FRBias", buf);
  std::snprintf(buf, sizeof(buf), "%d lbs. (%2.1f%%)",
                static_cast<std::int32_t>(left_lbs + 0.1f), left_pct);
  carsetup_set_label(resource, "txtN3LRBias", buf);
  std::snprintf(buf, sizeof(buf), "%d lbs. (%2.1f%%)", wedge_lbs, wedge_pct);
  carsetup_set_label(resource, "txtN3Wedge", buf);

  // Stock 0047F520..0047F676 -> 00435420(..., 1): corner weights (%.1f lb. / %.1f kg).
  carsetup_fmt_weight_00435420(buf, sizeof(buf), static_cast<double>(w_lf), 1);
  carsetup_set_label(resource, "txtN3LFWeight", buf);
  carsetup_fmt_weight_00435420(buf, sizeof(buf), static_cast<double>(w_rf), 1);
  carsetup_set_label(resource, "txtN3RFWeight", buf);
  carsetup_fmt_weight_00435420(buf, sizeof(buf), static_cast<double>(w_lr), 1);
  carsetup_set_label(resource, "txtN3LRWeight", buf);
  carsetup_fmt_weight_00435420(buf, sizeof(buf), static_cast<double>(w_rr), 1);
  carsetup_set_label(resource, "txtN3RRWeight", buf);

  carsetup_update_sliders_00484e70(resource);
}

// Stock 0x00484F70 / 0x00483FF0: refresh active Garage display widgets.
void carsetup_refresh_display(void *self) {
  void *const resource = field<void *>(self, 0x20);
  if (!resource)
    return;
  carsetup_update_common_display(resource);
  if (carsetup_state.is_arcade) {
    carsetup_update_tab0_suspension(resource);
    carsetup_update_tab1_drivetrain(resource);
    carsetup_update_tab2_weight(resource);
  } else if (carsetup_state.active_tab == 0) {
    carsetup_update_tab0_suspension(resource);
  } else if (carsetup_state.active_tab == 1) {
    carsetup_update_tab1_drivetrain(resource);
  } else if (carsetup_state.active_tab == 2) {
    carsetup_update_tab2_weight(resource);
  }
}

// ----------------------------------------------------------------------------
// Tab switching (stock 0x00480AA0 / 0x00480A40 / 0x00480900 / 0x00480A00)
// ----------------------------------------------------------------------------

void __fastcall carsetup_tab_mode_00480aa0(void *self, void *, Word tab) {
  carsetup_state.active_tab = static_cast<std::int32_t>(tab);
  if (tab == 0u) {
    // Stock 0x00480A40: Chassis / Suspension tab.
    widget_hide(carsetup_state.grp_drive_train);
    widget_hide(carsetup_state.grp_weight_aero);
    widget_show(carsetup_state.grp_n3_suspension);
    carsetup_hide_by_name(self, "grpAsymEdit");
    carsetup_hide_by_name(self, "grpRubbers");
    carsetup_hide_by_name(self, "grpStagger");
  } else if (tab == 1u) {
    // Stock 0x00480900: Drivetrain / Aero tab.
    widget_hide(carsetup_state.grp_weight_aero);
    widget_hide(carsetup_state.grp_n3_suspension);
    widget_show(carsetup_state.grp_drive_train);
    const std::int32_t gear_count =
        carsetup_read_word(carsetup_state.working_setup, 0x65u);
    static constexpr const char *kRatioGroups[6] = {
        "1stTransRatio", "2ndTransRatio", "3rdTransRatio",
        "4thTransRatio", "5thTransRatio", "6thTransRatio"};
    static constexpr const char *kFinalGroups[6] = {
        "1stFinalDrive", "2ndFinalDrive", "3rdFinalDrive",
        "4thFinalDrive", "5thFinalDrive", "6thFinalDrive"};
    for (std::int32_t g = 0; g < 6; ++g) {
      if (gear_count < g + 1) {
        carsetup_hide_by_name(self, kRatioGroups[g]);
        carsetup_hide_by_name(self, kFinalGroups[g]);
      }
    }
  } else if (tab == 2u) {
    // Stock 0x00480A00: Weight / Balance tab.
    widget_hide(carsetup_state.grp_drive_train);
    widget_hide(carsetup_state.grp_n3_suspension);
    widget_show(carsetup_state.grp_weight_aero);
  }
  carsetup_refresh_display(self);
}

// ----------------------------------------------------------------------------
// Setup parameter edit callbacks (stock 0x00480B00..0x00482D80)
// ----------------------------------------------------------------------------

// Stock 0x00480B00: Steering ratio up/down (param 0x30).
void __fastcall carsetup_btn_steer_ratio_00480b00(void *self, void *,
                                                  Word param) {
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x30u, is_inc)) {
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00480B40: Fuel laps / fill-to up/down (param 0x31).
void __fastcall carsetup_btn_laps_00480b40(void *self, void *, Word param) {
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x31u, is_inc)) {
    apply_setup_calibration_00425ad0(carsetup_state.working_setup);
    finish_session_setup_calibration_00558770(carsetup_state.working_setup);
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00480BA0: Transmission gear ratios 1st..6th (params 0x35..0x38,
// 0x45, 0x46).
void __fastcall carsetup_btn_trans_00480ba0(void *self, void *, Word param) {
  static constexpr std::uint32_t kGearParam[9] = {
      0x33u, 0x34u, 0x35u, 0x36u, 0x37u, 0x38u, 0x45u, 0x46u, 0x39u};
  const std::uint32_t idx = param & 0x0fu;
  if (idx >= 9u)
    return;
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, kGearParam[idx],
                          is_inc)) {
    apply_setup_calibration_00425ad0(carsetup_state.working_setup);
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x004823F0: chkN3AsymmetricalEdit (0 -> symmetrical mirror ON).
void __fastcall carsetup_chk_asym_004823f0(void *, void *, Word checked) {
  carsetup_state.asym_sync = (checked == 0u);
}

// Helper for 4-corner suspension parameters with optional symmetrical mirror
// and calibration.
inline void carsetup_edit_corner_param(void *self, std::uint32_t base_id,
                                       Word param, bool recalibrate) {
  const std::uint32_t corner = param & 0x0fu;
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  auto *const setup = carsetup_state.working_setup;
  if (carsetup_step_param(setup, base_id + corner, is_inc)) {
    if (carsetup_state.asym_sync) {
      const std::int32_t val_idx = carsetup_get_index(setup, base_id + corner);
      carsetup_set_index(setup, base_id + carsetup_opposite_corner(corner),
                         val_idx);
    }
    if (recalibrate) {
      apply_setup_calibration_00425ad0(setup);
      finish_session_setup_calibration_00558770(setup);
    }
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

void __fastcall carsetup_btn_tpressure_00482410(void *self, void *,
                                                Word param) {
  carsetup_edit_corner_param(self, 0x00u, param, false);
}

void __fastcall carsetup_btn_compression_00482480(void *self, void *,
                                                  Word param) {
  carsetup_edit_corner_param(self, 0x04u, param, true);
}

void __fastcall carsetup_btn_rebound_00482580(void *self, void *, Word param) {
  carsetup_edit_corner_param(self, 0x0cu, param, true);
}

void __fastcall carsetup_btn_springs_00482680(void *self, void *, Word param) {
  carsetup_edit_corner_param(self, 0x14u, param, true);
}

void __fastcall carsetup_btn_spring_rubbers_00482700(void *self, void *,
                                                     Word param) {
  carsetup_edit_corner_param(self, 0x18u, param, false);
}

void __fastcall carsetup_btn_bump_rubbers_00482770(void *self, void *,
                                                   Word param) {
  carsetup_edit_corner_param(self, 0x1cu, param, false);
}

void __fastcall carsetup_btn_camber_004827e0(void *self, void *, Word param) {
  carsetup_edit_corner_param(self, 0x20u, param, false);
}

void __fastcall carsetup_btn_caster_00482850(void *self, void *, Word param) {
  carsetup_edit_corner_param(self, 0x43u, param, false);
}

// Stock 0x004828C0: Track bar LR (corner 2 -> 0x2D) / RR (corner 3 -> 0x2E).
void __fastcall carsetup_btn_trackbar_004828c0(void *self, void *, Word param) {
  const std::uint32_t corner = param & 0x0fu;
  if (corner != 2u && corner != 3u)
    return;
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  const std::uint32_t id = (corner == 2u) ? 0x2du : 0x2eu;
  const std::uint32_t opp = (corner == 2u) ? 0x2eu : 0x2du;
  auto *const setup = carsetup_state.working_setup;
  if (carsetup_step_param(setup, id, is_inc)) {
    if (carsetup_state.asym_sync)
      carsetup_set_index(setup, opp, carsetup_get_index(setup, id));
    apply_setup_calibration_00425ad0(setup);
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00482970: Ride height (0x24 + corner).
void __fastcall carsetup_btn_rideheight_00482970(void *self, void *,
                                                 Word param) {
  const std::uint32_t corner = param & 0x0fu;
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x24u + corner,
                          is_inc)) {
    apply_setup_calibration_00425ad0(carsetup_state.working_setup);
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x004829C0: Toe (0x29 + axle).
void __fastcall carsetup_btn_toe_004829c0(void *self, void *, Word param) {
  const std::uint32_t axle = param & 0x0fu;
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x29u + axle, is_inc)) {
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00482A10: Sway bar (0x2B + axle).
void __fastcall carsetup_btn_swaybar_00482a10(void *self, void *, Word param) {
  const std::uint32_t axle = param & 0x0fu;
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x2bu + axle, is_inc)) {
    apply_setup_calibration_00425ad0(carsetup_state.working_setup);
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00482A60: Stagger (0x41 + axle).
void __fastcall carsetup_btn_stagger_00482a60(void *self, void *, Word param) {
  const std::uint32_t axle = param & 0x0fu;
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x41u + axle, is_inc)) {
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00482AB0: Brake bias (0x28).
void __fastcall carsetup_btn_brakebias_00482ab0(void *self, void *,
                                                Word param) {
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x28u, is_inc)) {
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00482AF0: Differential ratio (0x39).
void __fastcall carsetup_btn_diffratio_00482af0(void *self, void *,
                                                Word param) {
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x39u, is_inc)) {
    apply_setup_calibration_00425ad0(carsetup_state.working_setup);
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00482B40: Grille tape (0x3B + idx).
void __fastcall carsetup_btn_grilletape_00482b40(void *self, void *,
                                                 Word param) {
  const std::uint32_t idx = param & 0x0fu;
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x3bu + idx, is_inc)) {
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00482B90: Spoiler angle (0x3D).
void __fastcall carsetup_btn_spoiler_00482b90(void *self, void *, Word param) {
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x3du, is_inc)) {
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00482BD0: Engine type radio (0x32).
void __fastcall carsetup_rad_engine_00482bd0(void *self, void *, Word val) {
  const auto cur = carsetup_read_word(carsetup_state.working_setup, 0x32u);
  if (static_cast<std::int32_t>(val) != cur) {
    carsetup_write_word(carsetup_state.working_setup, 0x32u,
                        static_cast<std::int32_t>(val));
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

// Stock 0x00482C10 / 0x00482C60: Wedge buttons & slider (0x40).
void __fastcall carsetup_btn_wedge_00482c10(void *self, void *, Word param) {
  const bool is_inc = ((param & 0xf0u) == 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x40u, is_inc)) {
    finish_session_setup_calibration_00558770(carsetup_state.working_setup);
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

void __fastcall carsetup_sli_wedge_00482c60(void *self, void *, Word val) {
  carsetup_set_index(carsetup_state.working_setup, 0x40u,
                     static_cast<std::int32_t>(val));
  finish_session_setup_calibration_00558770(carsetup_state.working_setup);
  carsetup_state.dirty = true;
  carsetup_refresh_display(self);
}

// Stock 0x00482CA0 / 0x00482CF0: F/R weight bias buttons & slider (0x3F).
// Note stock 0x00482CAF uses `setne cl` (inverted direction on up/down buttons).
void __fastcall carsetup_btn_frbias_00482ca0(void *self, void *, Word param) {
  const bool is_inc = ((param & 0xf0u) != 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x3fu, is_inc)) {
    finish_session_setup_calibration_00558770(carsetup_state.working_setup);
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

void __fastcall carsetup_sli_frbias_00482cf0(void *self, void *, Word val) {
  carsetup_set_index(carsetup_state.working_setup, 0x3fu,
                     static_cast<std::int32_t>(val));
  finish_session_setup_calibration_00558770(carsetup_state.working_setup);
  carsetup_state.dirty = true;
  carsetup_refresh_display(self);
}

// Stock 0x00482D30 / 0x00482D80: L/R weight bias buttons & slider (0x3E).
// Note stock 0x00482D3F uses `setne cl` and slider maps `max_idx - val`.
void __fastcall carsetup_btn_lrbias_00482d30(void *self, void *, Word param) {
  const bool is_inc = ((param & 0xf0u) != 0x20u);
  if (carsetup_step_param(carsetup_state.working_setup, 0x3eu, is_inc)) {
    finish_session_setup_calibration_00558770(carsetup_state.working_setup);
    carsetup_state.dirty = true;
    carsetup_refresh_display(self);
  }
}

void __fastcall carsetup_sli_lrbias_00482d80(void *self, void *, Word val) {
  const std::int32_t mx = carsetup_max_index(0x3eu);
  carsetup_set_index(carsetup_state.working_setup, 0x3eu,
                     mx - static_cast<std::int32_t>(val));
  finish_session_setup_calibration_00558770(carsetup_state.working_setup);
  carsetup_state.dirty = true;
  carsetup_refresh_display(self);
}

// ----------------------------------------------------------------------------
// Notes modal pads, setup list/file actions, Done / Back / ESC
// ----------------------------------------------------------------------------

void __fastcall carsetup_notes_modified_00483040(void *, void *) {
  carsetup_state.dirty = true;
}

void __fastcall carsetup_btn_track_notes_00483330(void *, void *) {
  widget_hide(carsetup_state.grp_setup_notes_pad);
  widget_show(carsetup_state.grp_track_notes_pad);
}

void __fastcall carsetup_btn_track_notes_close_00483340(void *, void *) {
  widget_hide(carsetup_state.grp_track_notes_pad);
}

void __fastcall carsetup_btn_setup_notes_004832b0(void *, void *) {
  widget_hide(carsetup_state.grp_track_notes_pad);
  widget_show(carsetup_state.grp_setup_notes_pad);
}

void __fastcall carsetup_btn_setup_notes_close_004832c0(void *, void *) {
  widget_hide(carsetup_state.grp_setup_notes_pad);
}

// ----------------------------------------------------------------------------
// Setup file enumeration, PIFF .sim/.acd load & save, Delete, HTML Export
//   Stock 0047FDB0 (populate), 00480C60 (dropdown select), 004818D0 (delete),
//   00481910 / 0048194A (export HTML), 00481B00 (save), 00481D40 / 00481D9E
//   (save as).
// ----------------------------------------------------------------------------

// Stock NR2003.exe [self + 0x7c2] = working_setup + 0x2E0: active series+mode
// suffix (e.g. "cup.sim", "gns.sim", "cts.sim", "pta.sim", "cup.acd").
inline const char *carsetup_file_ext() {
  const char *const active_ext =
      reinterpret_cast<const char *>(carsetup_state.working_setup + 0x2e0u);
  if (active_ext[0] != '\0')
    return active_ext;
  return carsetup_state.is_arcade ? "cup.acd" : "cup.sim";
}

// Stock NR2003.exe 0x00482130: strip trailing ".<ext>" (case-insensitive) from
// a setup filename; falls back to stripping known series+sim/acd suffixes.
inline void carsetup_strip_ext_00482130(char *name, const char *ext) {
  if (!name)
    return;
  const std::size_t nlen = std::strlen(name);
  if (ext && ext[0] != '\0') {
    const std::size_t elen = std::strlen(ext);
    if (nlen > elen + 1u && name[nlen - elen - 1u] == '.' &&
        ::_stricmp(name + nlen - elen, ext) == 0) {
      name[nlen - elen - 1u] = '\0';
      return;
    }
  }
  static constexpr const char *kFallbackExts[] = {
      ".cup.sim", ".gns.sim", ".cts.sim", ".pta.sim", ".cup.acd",
      ".gns.acd", ".cts.acd", ".pta.acd", ".sim",     ".acd"};
  for (const char *sfx : kFallbackExts) {
    const std::size_t slen = std::strlen(sfx);
    if (nlen > slen && ::_stricmp(name + nlen - slen, sfx) == 0) {
      name[nlen - slen] = '\0';
      return;
    }
  }
}

inline void carsetup_append_ascii_list(void *list_ctrl, const char *text) {
  if (!list_ctrl || !text)
    return;
  std::uint16_t wide[160] = {};
  std::size_t i = 0;
  for (; i + 1u < 160u && text[i] != '\0'; ++i)
    wide[i] = static_cast<std::uint8_t>(text[i]);
  wide[i] = 0u;
  menus::append_file_list_text_00606460(list_ctrl, nullptr, wide);
}

// Ensure setup + 0x2E0 (ext) and + 0x2EC (<ext>.def) are populated.
inline void carsetup_ensure_def_filename(std::uint8_t *setup) {
  if (!setup)
    return;
  char *const ext_slot = reinterpret_cast<char *>(setup + 0x2e0u);
  if (ext_slot[0] == '\0') {
    std::snprintf(ext_slot, 12u, "%s",
                  carsetup_state.is_arcade ? "cup.acd" : "cup.sim");
  }
  char *const def_slot = reinterpret_cast<char *>(setup + 0x2ecu);
  if (def_slot[0] == '\0') {
    std::snprintf(def_slot, 256u, "%s.def", ext_slot);
  }
}

// Format the stock PLSD preset key for a CarSetupEntry:
// track presets carry a leading '\' (e.g. "\fast.cup.sim"),
// user setups are plain filenames (e.g. "my_setup.cup.sim").
inline void carsetup_entry_preset_key(const CarSetupEntry &e, char *out,
                                      std::size_t cap) {
  if (!out || cap == 0u)
    return;
  if (e.is_user) {
    std::snprintf(out, cap, "%s", e.filename);
  } else {
    std::snprintf(out, cap, "\\%s", e.filename);
  }
}

// Match a PLSD preset key (e.g. "\fast.cup.sim", "my_setup.cup.sim",
// "<fast>", or stem) against carsetup_state.setups[]. Returns -1 for empty or
// "-NONE-".
inline std::int32_t carsetup_find_by_preset_name(const char *preset_name) {
  if (!preset_name || preset_name[0] == '\0' ||
      ::_stricmp(preset_name, "-NONE-") == 0) {
    return -1;
  }
  const bool want_track = (preset_name[0] == '\\');
  const char *const target = want_track ? (preset_name + 1) : preset_name;
  for (std::int32_t i = 0; i < carsetup_state.setup_count; ++i) {
    const auto &e = carsetup_state.setups[i];
    if (e.is_user == !want_track &&
        (::_stricmp(e.filename, target) == 0 ||
         ::_stricmp(e.stem, target) == 0)) {
      return i;
    }
  }
  for (std::int32_t i = 0; i < carsetup_state.setup_count; ++i) {
    const auto &e = carsetup_state.setups[i];
    if (::_stricmp(e.filename, target) == 0 ||
        ::_stricmp(e.display_name, preset_name) == 0 ||
        ::_stricmp(e.stem, target) == 0) {
      return i;
    }
  }
  return -1;
}

// Resolve current track directory and ensure <home>\players\<player>\setups\<track>
// exists.
void carsetup_resolve_dirs() {
  carsetup_state.track_dir[0] = '\0';
  carsetup_state.player_dir[0] = '\0';
  carsetup_state.user_setups_dir[0] = '\0';

  const char *const home = file_home_directory_005cfd1a();
  const char *const base_home = (home && home[0] != '\0') ? home : ".";

  // 1) Active live session track folder from background_configuration_0055a680()
  // (0x00C0692A, same source used by load_replay_setup_presets in
  // game_setup_parameters.cpp), falling back to Track Select config 0x008D3288.
  if (const auto *const bg_cfg = background_configuration_0055a680()) {
    const char *const live_track = reinterpret_cast<const char *>(bg_cfg);
    if (live_track[0] != '\0') {
      std::snprintf(carsetup_state.track_dir, sizeof(carsetup_state.track_dir),
                    "%s", live_track);
    }
  }
  if (carsetup_state.track_dir[0] == '\0') {
    const char *const active_track =
        reinterpret_cast<const char *>(arena_cell(0x008d3288u));
    if (active_track && active_track[0] != '\0') {
      std::snprintf(carsetup_state.track_dir, sizeof(carsetup_state.track_dir),
                    "%s", active_track);
    }
  }

  // 2) Fallback: extract track folder from working_setup + 0x4f1 (STGH track).
  if (carsetup_state.track_dir[0] == '\0') {
    const char *const cand =
        reinterpret_cast<const char *>(carsetup_state.working_setup + 0x4f1u);
    if (cand[0] != '\0') {
      const char *slash = std::strrchr(cand, '\\');
      const char *fslash = std::strrchr(cand, '/');
      const char *leaf = cand;
      if (slash && slash + 1 > leaf)
        leaf = slash + 1;
      if (fslash && fslash + 1 > leaf)
        leaf = fslash + 1;
      std::snprintf(carsetup_state.track_dir, sizeof(carsetup_state.track_dir),
                    "%s", leaf);
      if (char *dot = std::strchr(carsetup_state.track_dir, '.'))
        *dot = '\0';
    }
  }

  // Resolve active player directory using stock precedence:
  //   build_player_directory_00445080 -> [0x0073B6B0] lastPlayer -> app.ini [Player] lastPlayer.
  char app_ini[MAX_PATH] = {};
  std::snprintf(app_ini, sizeof(app_ini), "%s\\app.ini", base_home);
  char cur_player[128] = {};
  build_player_directory_00445080(cur_player, sizeof(cur_player));
  if (cur_player[0] == '\0') {
    const char *const last_mem =
        reinterpret_cast<const char *>(arena_cell(0x0073b6b0u));
    if (last_mem && last_mem[0] != '\0')
      std::snprintf(cur_player, sizeof(cur_player), "%s", last_mem);
  }
  if (cur_player[0] == '\0') {
    ::GetPrivateProfileStringA("Player", "lastPlayer", "", cur_player,
                               sizeof(cur_player), app_ini);
  }
  if (cur_player[0] == '\0') {
    ::GetPrivateProfileStringA("Player", "curPlayer", "Player", cur_player,
                               sizeof(cur_player), app_ini);
  }
  if (cur_player[0] == '\0')
    std::snprintf(cur_player, sizeof(cur_player), "Player");
  std::snprintf(carsetup_state.player_dir, sizeof(carsetup_state.player_dir),
                "%s", cur_player);

  // 3) Fallback: read TrackDir from players\<player>\player.ini ["Single Race"] / ["Testing"].
  if (carsetup_state.track_dir[0] == '\0') {
    char player_ini[MAX_PATH] = {};
    std::snprintf(player_ini, sizeof(player_ini), "%s\\players\\%s\\player.ini",
                  base_home, cur_player);
    ::GetPrivateProfileStringA("Single Race", "TrackDir", "",
                               carsetup_state.track_dir,
                               sizeof(carsetup_state.track_dir), player_ini);
    if (carsetup_state.track_dir[0] == '\0') {
      ::GetPrivateProfileStringA("Testing", "TrackDir", "daytona",
                                 carsetup_state.track_dir,
                                 sizeof(carsetup_state.track_dir), player_ini);
    }
  }

  char p1[MAX_PATH] = {};
  char p2[MAX_PATH] = {};
  char p3[MAX_PATH] = {};
  std::snprintf(p1, sizeof(p1), "%s\\players", base_home);
  ::CreateDirectoryA(p1, nullptr);
  std::snprintf(p2, sizeof(p2), "%s\\%s", p1, cur_player);
  ::CreateDirectoryA(p2, nullptr);
  std::snprintf(p3, sizeof(p3), "%s\\setups", p2);
  ::CreateDirectoryA(p3, nullptr);
  std::snprintf(carsetup_state.user_setups_dir,
                sizeof(carsetup_state.user_setups_dir), "%s\\%s", p3,
                carsetup_state.track_dir);
  ::CreateDirectoryA(carsetup_state.user_setups_dir, nullptr);
}

// Stock NR2003.exe 0047FA80 / 00480070 / 00480200 / 004803A0:
// 1) Scan read-only track default setups (<home>\tracks\<track>\*.<ext>) first
//    (kind = 2): strip ".<ext>" and wrap in angle brackets "<name>".
// 2) Scan user setups (<home>\players\<player>\setups\<track>\*.<ext>) second
//    (kind = 4): skip "savefile.<ext>", strip ".<ext>", display plain "name".
// Populate lstCurrentSetup (setups[0..N-1]) and lstQualifySetup / lstRaceSetup
// (index 0 = "<-None->", indices 1..N = setups[0..N-1]).
void carsetup_populate_setups_0047fdb0(const char *select_name) {
  carsetup_resolve_dirs();
  carsetup_state.setup_count = 0;

  const char *const ext = carsetup_file_ext();
  const char *const home = file_home_directory_005cfd1a();
  const char *const base_home = (home && home[0] != '\0') ? home : ".";

  char savefile_name[128] = {};
  std::snprintf(savefile_name, sizeof(savefile_name), "savefile.%s", ext);

  auto scan_dir = [&](const char *dir, bool is_user) {
    if (!dir || dir[0] == '\0')
      return;
    char pattern[MAX_PATH] = {};
    std::snprintf(pattern, sizeof(pattern), "%s\\*.%s", dir, ext);
    WIN32_FIND_DATAA fd = {};
    HANDLE hFind = ::FindFirstFileA(pattern, &fd);
    if (hFind == INVALID_HANDLE_VALUE)
      return;
    do {
      if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0u)
        continue;
      if (is_user && ::_stricmp(fd.cFileName, savefile_name) == 0)
        continue;
      if (carsetup_state.setup_count >= 128)
        break;
      auto &e = carsetup_state.setups[carsetup_state.setup_count++];
      std::snprintf(e.filename, sizeof(e.filename), "%s", fd.cFileName);
      std::snprintf(e.stem, sizeof(e.stem), "%s", fd.cFileName);
      carsetup_strip_ext_00482130(e.stem, ext);
      if (is_user) {
        std::snprintf(e.display_name, sizeof(e.display_name), "%s", e.stem);
      } else {
        std::snprintf(e.display_name, sizeof(e.display_name), "<%s>", e.stem);
      }
      std::snprintf(e.full_path, sizeof(e.full_path), "%s\\%s", dir,
                    fd.cFileName);
      e.is_user = is_user;
    } while (::FindNextFileA(hFind, &fd));
    ::FindClose(hFind);
  };

  // Stock 0047FC01..0047FD8C: default track presets first ("<fast>", etc.),
  // then stock 0047FD8C..00480058: user setups plain ("my_setup").
  char track_dir_path[MAX_PATH] = {};
  std::snprintf(track_dir_path, sizeof(track_dir_path), "%s\\tracks\\%s",
                base_home, carsetup_state.track_dir);
  scan_dir(track_dir_path, false);
  scan_dir(carsetup_state.user_setups_dir, true);

  const char *const cur_target =
      (select_name && select_name[0] != '\0')
          ? select_name
          : carsetup_state.current_setup_name;
  std::int32_t match_idx = carsetup_find_by_preset_name(cur_target);
  if (match_idx < 0 && carsetup_state.setup_count > 0)
    match_idx = 0;

  carsetup_state.current_setup_idx = match_idx;
  carsetup_state.qualify_setup_idx =
      carsetup_find_by_preset_name(carsetup_state.qualify_setup_name);
  carsetup_state.race_setup_idx =
      carsetup_find_by_preset_name(carsetup_state.race_setup_name);

  if (carsetup_state.lst_current_setup) {
    menus::clear_file_list_control_006063b0(carsetup_state.lst_current_setup,
                                            nullptr);
    for (std::int32_t i = 0; i < carsetup_state.setup_count; ++i) {
      carsetup_append_ascii_list(carsetup_state.lst_current_setup,
                                 carsetup_state.setups[i].display_name);
    }
    if (carsetup_state.current_setup_idx >= 0 &&
        carsetup_state.current_setup_idx < carsetup_state.setup_count) {
      menus::set_file_list_selection_00606850(
          carsetup_state.lst_current_setup, nullptr,
          static_cast<Word>(carsetup_state.current_setup_idx));
    }
  }

  auto fill_preset_list = [&](void *lst, std::int32_t setup_idx) {
    if (!lst)
      return;
    menus::clear_file_list_control_006063b0(lst, nullptr);
    carsetup_append_ascii_list(lst, "<-None->");
    for (std::int32_t i = 0; i < carsetup_state.setup_count; ++i) {
      carsetup_append_ascii_list(lst, carsetup_state.setups[i].display_name);
    }
    const std::int32_t sel =
        (setup_idx >= 0 && setup_idx < carsetup_state.setup_count)
            ? (setup_idx + 1)
            : 0;
    menus::set_file_list_selection_00606850(lst, nullptr,
                                            static_cast<Word>(sel));
  };

  fill_preset_list(carsetup_state.lst_qualify_setup,
                   carsetup_state.qualify_setup_idx);
  fill_preset_list(carsetup_state.lst_race_setup,
                   carsetup_state.race_setup_idx);
}

// Write working_setup in stock PIFF STGP v5 format (STGH + STGD + STGT + CRC16),
// 100% compatible with load_track_setup_00558aa0 and stock NR2003.exe.
bool carsetup_write_sim_file(const char *full_path,
                             std::uint8_t *setup_bytes) {
  if (!full_path || !setup_bytes)
    return false;
  constexpr unsigned long kStgdVersion = 14ul;
  std::uint8_t stgd_buf[512] = {};
  const std::int32_t stgd_len = unpack_track_settings_words_00558830(
      setup_bytes, nullptr, 1, kStgdVersion, stgd_buf, sizeof(stgd_buf));
  if (stgd_len <= 0 || stgd_len > static_cast<std::int32_t>(sizeof(stgd_buf)))
    return false;

  const std::uint16_t crc = network::crc16_005f7610(
      stgd_buf, static_cast<std::uint32_t>(stgd_len), 0xffffu);
  *reinterpret_cast<std::uint16_t *>(setup_bytes + 0x4edu) = crc;
  *reinterpret_cast<std::uint16_t *>(setup_bytes + 0x4efu) = crc;

  std::uint8_t stgh_buf[0x202] = {};
  std::memcpy(stgh_buf, &crc, 2u);
  if (setup_bytes[0x4f1u] == 0u && carsetup_state.track_dir[0] != '\0') {
    std::snprintf(reinterpret_cast<char *>(setup_bytes + 0x4f1u), 0x100u, "%s",
                  carsetup_state.track_dir);
  }
  std::memcpy(stgh_buf + 2u, setup_bytes + 0x4f1u, 0x100u);
  std::memcpy(stgh_buf + 0x102u, setup_bytes + 0x5f1u, 0x100u);

  const std::uint32_t stgh_pad = (0x202u + 3u) & ~3u; // 0x204 (516)
  const std::uint32_t stgd_pad =
      (static_cast<std::uint32_t>(stgd_len) + 3u) & ~3u;
  const std::uint32_t stgt_len = 0x800u;
  const std::uint32_t total_children =
      (12u + stgh_pad) + (12u + stgd_pad) + (12u + stgt_len);

  std::FILE *fp = std::fopen(full_path, "wb");
  if (!fp)
    return false;

  auto write_u32 = [&](std::uint32_t v) -> bool {
    return std::fwrite(&v, 4u, 1u, fp) == 1u;
  };
  auto write_chunk = [&](std::uint32_t tag, std::uint32_t ver,
                         const void *payload, std::uint32_t sz) -> bool {
    if (!write_u32(tag) || !write_u32(ver) || !write_u32(sz))
      return false;
    if (sz > 0u && std::fwrite(payload, 1u, sz, fp) != sz)
      return false;
    const std::uint32_t pad = ((sz + 3u) & ~3u) - sz;
    if (pad > 0u) {
      const std::uint8_t zeros[4] = {};
      if (std::fwrite(zeros, 1u, pad, fp) != pad)
        return false;
    }
    return true;
  };

  bool ok = write_u32(0x53544750u) && write_u32(5u) &&
            write_u32(total_children) &&
            write_chunk(0x53544748u, 3u, stgh_buf, 0x202u) &&
            write_chunk(0x53544744u, static_cast<std::uint32_t>(kStgdVersion),
                        stgd_buf, static_cast<std::uint32_t>(stgd_len)) &&
            write_chunk(0x53544754u, 1u, setup_bytes + 0x6f1u, stgt_len);
  std::fclose(fp);
  return ok;
}

bool carsetup_load_entry(void *self, std::int32_t idx) {
  if (idx < 0 || idx >= carsetup_state.setup_count)
    return false;
  const auto &e = carsetup_state.setups[idx];
  alignas(4) std::uint8_t temp[0xF00];
  std::memcpy(temp, carsetup_state.working_setup, 0xefdu);

  // Stock 00481136 -> 005596D0: navigate into tracks\<track> or
  // players\<player>\setups\<track> and load by filename via load_track_setup,
  // with full-path fallback if chdir fails.
  bool loaded = false;
  const char *const home = file_home_directory_005cfd1a();
  if (home && home[0] != '\0' && carsetup_state.track_dir[0] != '\0' &&
      file_change_directory_005cfd14(home)) {
    const bool in_dir =
        e.is_user
            ? (carsetup_state.player_dir[0] != '\0' &&
               file_change_directory_005cfd14("players") &&
               file_change_directory_005cfd14(carsetup_state.player_dir) &&
               file_change_directory_005cfd14("setups") &&
               file_change_directory_005cfd14(carsetup_state.track_dir))
            : (file_change_directory_005cfd14("tracks") &&
               file_change_directory_005cfd14(carsetup_state.track_dir));
    if (in_dir && load_track_setup_00558aa0(temp, nullptr, e.filename)) {
      loaded = true;
    }
    file_change_directory_005cfd14(home);
  }
  if (!loaded && load_track_setup_00558aa0(temp, nullptr, e.full_path)) {
    loaded = true;
  }
  if (!loaded) {
    menus::show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
        "Unable to load the selected car setup file."));
    return false;
  }
  // Stock 005596D0 / 004811DC: record loaded preset key in setup + 0x3EC and
  // current_setup_name (leading '\' for read-only track presets).
  carsetup_entry_preset_key(e, carsetup_state.current_setup_name,
                            sizeof(carsetup_state.current_setup_name));
  std::snprintf(reinterpret_cast<char *>(temp + 0x3ecu), 256u, "%s",
                carsetup_state.current_setup_name);
  std::memcpy(carsetup_state.working_setup, temp, 0xefdu);
  carsetup_ensure_def_filename(carsetup_state.working_setup);
  apply_setup_calibration_00425ad0(carsetup_state.working_setup);
  refresh_live_setup_00425c20(carsetup_state.working_setup);
  finish_session_setup_calibration_00558770(carsetup_state.working_setup);
  carsetup_state.setup_loaded = true;
  carsetup_state.dirty = false;
  carsetup_state.current_setup_idx = idx;
  carsetup_refresh_display(self);
  return true;
}

// Stock NR2003.exe 00480E60: ddnCurrentSetup reads the selected row directly
// from lstCurrentSetup (00606840) and loads it.
void __fastcall carsetup_ddn_current_00480c60(void *self, void *,
                                              Word payload) {
  std::int32_t sel = -1;
  if (carsetup_state.lst_current_setup) {
    sel = menus::file_list_child_selection_00606840(
        carsetup_state.lst_current_setup, nullptr);
  }
  if (sel < 0 || sel >= carsetup_state.setup_count) {
    sel = static_cast<std::int32_t>(payload);
  }
  carsetup_load_entry(self, sel);
}

// Stock NR2003.exe 00480C60: ddnQualifySetup reads the selected row directly
// from lstQualifySetup (00606840; index 0 = "<-None->", indices 1..N =
// setups[0..N-1]) without altering the active working setup or lstCurrentSetup.
void __fastcall carsetup_ddn_qualify_00480c60(void *, void *, Word payload) {
  std::int32_t sel = -1;
  if (carsetup_state.lst_qualify_setup) {
    sel = menus::file_list_child_selection_00606840(
        carsetup_state.lst_qualify_setup, nullptr);
  }
  if (sel < 0 || sel > carsetup_state.setup_count) {
    sel = static_cast<std::int32_t>(payload);
  }
  if (sel <= 0 || sel > carsetup_state.setup_count) {
    carsetup_state.qualify_setup_idx = -1;
    std::snprintf(carsetup_state.qualify_setup_name,
                  sizeof(carsetup_state.qualify_setup_name), "-NONE-");
  } else {
    const std::int32_t idx = sel - 1;
    carsetup_state.qualify_setup_idx = idx;
    carsetup_entry_preset_key(carsetup_state.setups[idx],
                              carsetup_state.qualify_setup_name,
                              sizeof(carsetup_state.qualify_setup_name));
  }
}

// Stock NR2003.exe 00480D60: ddnRaceSetup reads the selected row directly from
// lstRaceSetup (00606840; index 0 = "<-None->", indices 1..N = setups[0..N-1])
// without altering the active working setup or lstCurrentSetup.
void __fastcall carsetup_ddn_race_00480c60(void *, void *, Word payload) {
  std::int32_t sel = -1;
  if (carsetup_state.lst_race_setup) {
    sel = menus::file_list_child_selection_00606840(
        carsetup_state.lst_race_setup, nullptr);
  }
  if (sel < 0 || sel > carsetup_state.setup_count) {
    sel = static_cast<std::int32_t>(payload);
  }
  if (sel <= 0 || sel > carsetup_state.setup_count) {
    carsetup_state.race_setup_idx = -1;
    std::snprintf(carsetup_state.race_setup_name,
                  sizeof(carsetup_state.race_setup_name), "-NONE-");
  } else {
    const std::int32_t idx = sel - 1;
    carsetup_state.race_setup_idx = idx;
    carsetup_entry_preset_key(carsetup_state.setups[idx],
                              carsetup_state.race_setup_name,
                              sizeof(carsetup_state.race_setup_name));
  }
}

// Stock NR2003.exe 00481D40 / 00481D9E: btnSaveAs -> wufile.win Save dialog.
void __fastcall carsetup_btn_save_as_00481d40(void *, void *) {
  carsetup_resolve_dirs();
  const char *const ext = carsetup_file_ext();
  char name_buf[260] = {};
  if (carsetup_state.current_setup_idx >= 0 &&
      carsetup_state.current_setup_idx < carsetup_state.setup_count) {
    std::snprintf(
        name_buf, sizeof(name_buf), "%s",
        carsetup_state.setups[carsetup_state.current_setup_idx].stem);
  }
  if (menus::show_save_file_dialog_006040f0(carsetup_state.user_setups_dir, ext,
                                            name_buf) != 0xabeu) {
    return;
  }
  char full_path[MAX_PATH] = {};
  std::snprintf(full_path, sizeof(full_path), "%s\\%s",
                carsetup_state.user_setups_dir, name_buf);
  if (!carsetup_write_sim_file(full_path, carsetup_state.working_setup)) {
    menus::show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
        "Unable to save car setup file."));
    return;
  }
  carsetup_state.dirty = false;
  std::snprintf(carsetup_state.current_setup_name,
                sizeof(carsetup_state.current_setup_name), "%s", name_buf);
  std::snprintf(reinterpret_cast<char *>(carsetup_state.working_setup + 0x3ecu),
                256u, "%s", name_buf);
  carsetup_populate_setups_0047fdb0(name_buf);
}

// Stock NR2003.exe 00481B00 / 004810BE: btnSave -> overwrite user setup or
// fall through to Save As if read-only track preset / untitled.
void __fastcall carsetup_btn_save_00481b00(void *self, void *) {
  if (carsetup_state.current_setup_idx >= 0 &&
      carsetup_state.current_setup_idx < carsetup_state.setup_count &&
      carsetup_state.setups[carsetup_state.current_setup_idx].is_user) {
    const auto &e = carsetup_state.setups[carsetup_state.current_setup_idx];
    if (!carsetup_write_sim_file(e.full_path, carsetup_state.working_setup)) {
      menus::show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
          "Unable to save car setup file."));
      return;
    }
    carsetup_entry_preset_key(e, carsetup_state.current_setup_name,
                              sizeof(carsetup_state.current_setup_name));
    std::snprintf(
        reinterpret_cast<char *>(carsetup_state.working_setup + 0x3ecu), 256u,
        "%s", carsetup_state.current_setup_name);
    carsetup_state.dirty = false;
    return;
  }
  carsetup_btn_save_as_00481d40(self, nullptr);
}

// Stock NR2003.exe 004818D0: btnDelete -> confirm and remove user setup file.
void __fastcall carsetup_btn_delete_004818d0(void *, void *) {
  if (carsetup_state.current_setup_idx < 0 ||
      carsetup_state.current_setup_idx >= carsetup_state.setup_count) {
    return;
  }
  const auto &e = carsetup_state.setups[carsetup_state.current_setup_idx];
  if (!e.is_user) {
    menus::show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
        "Default track setups cannot be deleted."));
    return;
  }
  char prompt[320] = {};
  std::snprintf(prompt, sizeof(prompt), "Delete setup '%s'?", e.display_name);
  if (menus::show_yes_cancel_dialog_00604010(
          reinterpret_cast<const std::uint8_t *>(prompt)) != 0xabeu) {
    return;
  }
  char deleted_key[260] = {};
  carsetup_entry_preset_key(e, deleted_key, sizeof(deleted_key));
  ::DeleteFileA(e.full_path);
  if (::_stricmp(carsetup_state.qualify_setup_name, deleted_key) == 0) {
    std::snprintf(carsetup_state.qualify_setup_name,
                  sizeof(carsetup_state.qualify_setup_name), "-NONE-");
  }
  if (::_stricmp(carsetup_state.race_setup_name, deleted_key) == 0) {
    std::snprintf(carsetup_state.race_setup_name,
                  sizeof(carsetup_state.race_setup_name), "-NONE-");
  }
  carsetup_state.current_setup_name[0] = '\0';
  carsetup_populate_setups_0047fdb0(nullptr);
}

// Stock NR2003.exe 00481910 / 0048194A: btnCarSetupExport -> wufile.win Save
// dialog in <home>\exports_imports\*.html, writes full HTML setup sheet.
void __fastcall carsetup_btn_export_00481910(void *, void *) {
  const char *stem = "carsetup";
  if (carsetup_state.current_setup_idx >= 0 &&
      carsetup_state.current_setup_idx < carsetup_state.setup_count) {
    stem = carsetup_state.setups[carsetup_state.current_setup_idx].stem;
  }
  char out_path[MAX_PATH] = {};
  if (!file_dialog_prompt_export_html(out_path, sizeof(out_path), stem))
    return;
  std::FILE *fp = std::fopen(out_path, "wb");
  if (!fp) {
    menus::show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
        "Invalid file name.  Export not saved!"));
    return;
  }
  const auto *const s = carsetup_state.working_setup;
  std::fprintf(
      fp,
      "<html><head><title>NR2003 Car Setup - %s</title></head><body>\n"
      "<h2>Car Setup: %s (Track: %s)</h2>\n"
      "<table border=\"1\">\n"
      "<tr><th>Parameter</th><th>LF</th><th>RF</th><th>LR</th><th>RR</th></tr>\n"
      "<tr><td>Tire Pressure (psi)</td><td>%.1f</td><td>%.1f</td><td>%.1f</td><td>%.1f</td></tr>\n"
      "<tr><td>Spring (lbs/in)</td><td>%.0f</td><td>%.0f</td><td>%.0f</td><td>%.0f</td></tr>\n"
      "<tr><td>Compression</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td></tr>\n"
      "<tr><td>Rebound</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td></tr>\n"
      "<tr><td>Camber (deg)</td><td>%.2f</td><td>%.2f</td><td>%.2f</td><td>%.2f</td></tr>\n"
      "</table>\n"
      "<p>Brake Bias: %.1f%% | Grille Tape: %.0f%% | Spoiler: %.0f deg | "
      "Wedge: %.1f lbs | Diff Ratio: %.2f</p>\n"
      "</body></html>\n",
      stem, stem, carsetup_state.track_dir,
      carsetup_read_float(s, 0x0cu), carsetup_read_float(s, 0x0du),
      carsetup_read_float(s, 0x0eu), carsetup_read_float(s, 0x0fu),
      carsetup_read_float(s, 0x18u), carsetup_read_float(s, 0x19u),
      carsetup_read_float(s, 0x1au), carsetup_read_float(s, 0x1bu),
      carsetup_read_word(s, 0x10u), carsetup_read_word(s, 0x11u),
      carsetup_read_word(s, 0x12u), carsetup_read_word(s, 0x13u),
      carsetup_read_word(s, 0x14u), carsetup_read_word(s, 0x15u),
      carsetup_read_word(s, 0x16u), carsetup_read_word(s, 0x17u),
      carsetup_read_float(s, 0x24u), carsetup_read_float(s, 0x25u),
      carsetup_read_float(s, 0x26u), carsetup_read_float(s, 0x27u),
      carsetup_read_float(s, 0x35u) * 100.0f,
      carsetup_read_float(s, 0x38u) * 100.0f,
      carsetup_read_float(s, 0x3bu),
      carsetup_read_float(s, 0x3du),
      carsetup_read_float(s, 0x36u));
  std::fclose(fp);
}

// Stock 0x00481620 / 0x004810BE (vtable[32] OnBack / btnBack / ESC): if setup
// has unsaved edits, prompt Yes/No/Cancel to save before leaving Garage.
void __fastcall carsetup_btn_back_00481620(void *self, void *) {
  if (carsetup_state.dirty) {
    const std::uint32_t ans = menus::show_yes_no_cancel_dialog_00604030(
        reinterpret_cast<const std::uint8_t *>(
            "Save changes to the current car setup?"));
    if (ans == 0xabcu) // Cancel -> stay in Garage
      return;
    if (ans == 0xabeu) // Yes -> save
      carsetup_btn_save_00481b00(self, nullptr);
  }
  carsetup_state.dirty = false;
  menus::pop_application_view_005fb000(self, nullptr);
}

// Stock 0x004812E0 (vtable[33] OnAdvance / btnDone) + 0x00571100 + 0x005592B0
// + 0x00559470:
// Calibrate the working setup, submit it via task queue 0x00C6B480 (payload
// 0x00C680B0 -> cb_005bb150 -> copies to 0x00C055C0 & recalibrates physics),
// persist the selected Qualify/Race/Default preset names to <ext>.def (PLSD),
// reload the preset buffers (0x00C01528 / 0x00C02430 / 0x00C04250), and return.
Word __fastcall carsetup_btn_done_004812e0(void *self, void *) {
  if (carsetup_state.setup_loaded) {
    if (carsetup_state.current_setup_name[0] == '\0' &&
        carsetup_state.current_setup_idx >= 0 &&
        carsetup_state.current_setup_idx < carsetup_state.setup_count) {
      carsetup_entry_preset_key(
          carsetup_state.setups[carsetup_state.current_setup_idx],
          carsetup_state.current_setup_name,
          sizeof(carsetup_state.current_setup_name));
    }
    if (carsetup_state.current_setup_name[0] != '\0') {
      std::snprintf(
          reinterpret_cast<char *>(carsetup_state.working_setup + 0x3ecu), 256u,
          "%s", carsetup_state.current_setup_name);
    }
    carsetup_ensure_def_filename(carsetup_state.working_setup);
    apply_setup_calibration_00425ad0(carsetup_state.working_setup);
    finish_session_setup_calibration_00558770(carsetup_state.working_setup);

    // Stock 0x00571100: submit 0xEFD setup bytes + 1 active flag to 0x00C680B0.
    if (task_update_available_005f8da0(arena_cell(0x00c6b480u))) {
      auto *const dst = arena_cell(0x00c680b0u);
      std::memcpy(dst, carsetup_state.working_setup, 0xefdu);
      dst[0xefdu] = 1u;
      submit_task_update_005f8e20(arena_cell(0x00c6b480u));
    }
    // Mirror directly to 0x00C055C0 whenever not actively driving (e.g., before
    // phase 4, in Weekend lobby, or paused in phase 5) so reopening Garage or
    // entering Drive immediately sees the newly selected setup without racing
    // the async background queue.
    if (game_background_phase_0055a5a0() < 4 ||
        game_background_request_0055a5c0() != 3) {
      std::memcpy(arena_cell(0x00c055c0u), carsetup_state.working_setup,
                  0xefdu);
    }

    // Stock 0x004814F6..0x0048153C: persist Qualify/Race/Default preset names
    // into players\<player>\setups\<track>\<ext>.def (PLSD) and reload the
    // preset slots (0x00C01528 / 0x00C02430 / 0x00C04250) on a scratch copy so
    // session transitions and future sessions apply the user's selected setups.
    if (carsetup_state.player_dir[0] != '\0' &&
        carsetup_state.track_dir[0] != '\0') {
      std::snprintf(carsetup_state.default_setup_name,
                    sizeof(carsetup_state.default_setup_name), "%s",
                    carsetup_state.current_setup_name);
      if (carsetup_state.qualify_setup_name[0] == '\0') {
        std::snprintf(carsetup_state.qualify_setup_name,
                      sizeof(carsetup_state.qualify_setup_name), "-NONE-");
      }
      if (carsetup_state.race_setup_name[0] == '\0') {
        std::snprintf(carsetup_state.race_setup_name,
                      sizeof(carsetup_state.race_setup_name), "-NONE-");
      }
      alignas(4) std::uint8_t scratch_setup[0xF00];
      std::memcpy(scratch_setup, carsetup_state.working_setup, 0xefdu);
      carsetup_ensure_def_filename(scratch_setup);
      save_replay_preset_names_005592b0(
          scratch_setup, nullptr, carsetup_state.player_dir,
          carsetup_state.track_dir, carsetup_state.qualify_setup_name,
          carsetup_state.race_setup_name, carsetup_state.default_setup_name);
      load_replay_preset_setups_00559470(
          scratch_setup, nullptr, carsetup_state.player_dir,
          carsetup_state.track_dir);
      if (const char *const home = file_home_directory_005cfd1a();
          home && home[0] != '\0') {
        file_change_directory_005cfd14(home);
      }
    }
  }
  carsetup_state.dirty = false;
  menus::pop_application_view_005fb000(self, nullptr);
  return 1u;
}

// Stock 0x0047D770 (vtable[16] OnEvent): ESC key invokes OnBack (0x00481620).
void __fastcall carsetup_on_event_0047d770(void *self, void *,
                                           const Word *event) {
  if (event && event[0] == 0x0b0bu && event[1] == 0x1bu) {
    carsetup_btn_back_00481620(self, nullptr);
    return;
  }
  ui_screen_on_event_004c1960(self, nullptr, event);
}

// Stock 0x0047CCD0 + 0x00484DA0 / 0x00483F30 + 0x0047CE30: Car Setup onOpen.
Word __fastcall carsetup_on_open_0047ccd0(void *self, void *) {
  std::memset(&carsetup_state, 0, sizeof(carsetup_state));
  carsetup_state.is_arcade = (self == arena_cell(0x008b9ed8u));
  carsetup_state.active_tab = 0;
  carsetup_state.asym_sync = false;
  carsetup_state.dirty = false;
  carsetup_state.current_setup_idx = -1;
  carsetup_state.qualify_setup_idx = -1;
  carsetup_state.race_setup_idx = -1;

  // Snapshot active car setup from 0x00C055C0 (0xEFD bytes) and calibrate.
  std::memcpy(carsetup_state.working_setup, arena_cell(0x00c055c0u), 0xefdu);
  carsetup_ensure_def_filename(carsetup_state.working_setup);
  apply_setup_calibration_00425ad0(carsetup_state.working_setup);
  refresh_live_setup_00425c20(carsetup_state.working_setup);
  finish_session_setup_calibration_00558770(carsetup_state.working_setup);
  carsetup_state.setup_loaded = true;

  // Stock 0x0047F916..0x0047F99E: resolve dirs and read saved Qualify / Race /
  // Default preset names from players\<player>\setups\<track>\<ext>.def (PLSD).
  carsetup_resolve_dirs();
  std::snprintf(carsetup_state.qualify_setup_name,
                sizeof(carsetup_state.qualify_setup_name), "-NONE-");
  std::snprintf(carsetup_state.race_setup_name,
                sizeof(carsetup_state.race_setup_name), "-NONE-");
  read_replay_preset_names_005591f0(
      carsetup_state.working_setup, nullptr, carsetup_state.player_dir,
      carsetup_state.track_dir, carsetup_state.qualify_setup_name,
      carsetup_state.race_setup_name, carsetup_state.default_setup_name);
  if (const char *const home = file_home_directory_005cfd1a();
      home && home[0] != '\0') {
    file_change_directory_005cfd14(home);
  }
  const char *const active_name =
      reinterpret_cast<const char *>(carsetup_state.working_setup + 0x3ecu);
  const bool had_active_name = (active_name[0] != '\0');
  if (had_active_name) {
    std::snprintf(carsetup_state.current_setup_name,
                  sizeof(carsetup_state.current_setup_name), "%s", active_name);
  } else if (carsetup_state.default_setup_name[0] != '\0') {
    std::snprintf(carsetup_state.current_setup_name,
                  sizeof(carsetup_state.current_setup_name), "%s",
                  carsetup_state.default_setup_name);
  }

  if (void *const resource = field<void *>(self, 0x20)) {
    // Base widgets (stock 0x0047CE30)
    find_widget_by_kind(resource, &carsetup_state.grp_fill_to, "grpFillTo",
                        0x16u);
    find_widget_by_kind(resource, &carsetup_state.grp_common_settable,
                        "grpCommonSettableValues", 0x16u);
    find_widget_by_kind(resource, &carsetup_state.grp_track_notes_pad,
                        "grpTrackNotesPad", 0x16u);
    find_widget_by_kind(resource, &carsetup_state.grp_setup_notes_pad,
                        "grpSetupNotesPad", 0x16u);
    widget_hide(carsetup_state.grp_track_notes_pad);
    widget_hide(carsetup_state.grp_setup_notes_pad);

    // Clear setup list controls (stock 0x0047CED1..0x0047CF57 -> 0x005FC300: kind 0x10)
    if (find_widget_by_kind(resource, &carsetup_state.lst_qualify_setup,
                            "lstQualifySetup", 0x10u) &&
        carsetup_state.lst_qualify_setup) {
      menus::clear_file_list_control_006063b0(carsetup_state.lst_qualify_setup,
                                              nullptr);
    }
    if (find_widget_by_kind(resource, &carsetup_state.lst_race_setup,
                            "lstRaceSetup", 0x10u) &&
        carsetup_state.lst_race_setup) {
      menus::clear_file_list_control_006063b0(carsetup_state.lst_race_setup,
                                              nullptr);
    }
    if (find_widget_by_kind(resource, &carsetup_state.lst_current_setup,
                            "lstCurrentSetup", 0x10u) &&
        carsetup_state.lst_current_setup) {
      menus::clear_file_list_control_006063b0(carsetup_state.lst_current_setup,
                                              nullptr);
    }

    // Sliders (stock 0x00484E70 / 0x00483F90)
    find_widget_by_kind(resource, &carsetup_state.sli_wedge, "slicntrlN3Wedge",
                        0x0eu);
    if (!carsetup_state.is_arcade) {
      find_widget_by_kind(resource, &carsetup_state.sli_fr_bias,
                          "slicntrlN3FRBias", 0x0eu);
      find_widget_by_kind(resource, &carsetup_state.sli_lr_bias,
                          "slicntrlN3LRBias", 0x0eu);

      // Subclass tab & group widgets (stock 0x00484DA0)
      find_widget_by_kind(resource, &carsetup_state.tab_garage_mode,
                          "tabGarageMode", 0x12u);
      find_widget_by_kind(resource, &carsetup_state.grp_engine_type,
                          "grpEngineType", 0x16u);
      find_widget_by_kind(resource, &carsetup_state.grp_drive_train,
                          "grpDriveTrain", 0x16u);
      find_widget_by_kind(resource, &carsetup_state.grp_n3_suspension,
                          "grpN3Suspension", 0x16u);
      find_widget_by_kind(resource, &carsetup_state.grp_weight_aero,
                          "grpWeightAero", 0x16u);
      if (carsetup_state.tab_garage_mode) {
        menus::select_radio_group_index_0060a670(carsetup_state.tab_garage_mode,
                                                 nullptr, 0);
      }
    }

    // Enable auto-repeat on key arrow buttons (stock 0x0047CC90 / 0x0073AB10).
    static constexpr const char *kRepeatBtns[] = {
        "btnSteerRatioDown",       "btnSteerRatioUp",
        "btnLapsDown",             "btnLapsUp",
        "btnN3TPressureLFDown",    "btnN3TPressureLFUp",
        "btnN3TPressureRFDown",    "btnN3TPressureRFUp",
        "btnN3TPressureLRDown",    "btnN3TPressureLRUp",
        "btnN3TPressureRRDown",    "btnN3TPressureRRUp",
        "btnN3CompressionLFDown",  "btnN3CompressionLFUp",
        "btnN3CompressionRFDown",  "btnN3CompressionRFUp",
        "btnN3CompressionLRDown",  "btnN3CompressionLRUp",
        "btnN3CompressionRRDown",  "btnN3CompressionRRUp",
        "btnN3ReboundLFDown",      "btnN3ReboundLFUp",
        "btnN3ReboundRFDown",      "btnN3ReboundRFUp",
        "btnN3ReboundLRDown",      "btnN3ReboundLRUp",
        "btnN3ReboundRRDown",      "btnN3ReboundRRUp",
        "btnN3SpringsLFDown",      "btnN3SpringsLFUp",
        "btnN3SpringsRFDown",      "btnN3SpringsRFUp",
        "btnN3SpringsLRDown",      "btnN3SpringsLRUp",
        "btnN3SpringsRRDown",      "btnN3SpringsRRUp",
        "btnN3CamberLFDown",       "btnN3CamberLFUp",
        "btnN3CamberRFDown",       "btnN3CamberRFUp",
        "btnN3CamberLRDown",       "btnN3CamberLRUp",
        "btnN3CamberRRDown",       "btnN3CamberRRUp",
        "btnN3CasterLFDown",       "btnN3CasterLFUp",
        "btnN3CasterRFDown",       "btnN3CasterRFUp",
        "btnN3RideHeightLFDown",   "btnN3RideHeightLFUp",
        "btnN3RideHeightLRDown",   "btnN3RideHeightLRUp",
        "btnN3RideHeightRRDown",   "btnN3RideHeightRRUp",
        "btnN3TrackBarLRDown",     "btnN3TrackBarLRUp",
        "btnN3TrackBarRRDown",     "btnN3TrackBarRRUp",
        "btnN3BrakeBiasDown",      "btnN3BrakeBiasUp",
        "btnN3ToeFrontDown",       "btnN3ToeFrontUp",
        "btnN3SwayBarFDown",       "btnN3SwayBarFUp",
        "btnN3SwayBarRDown",       "btnN3SwayBarRUp",
        "btnN3StaggerFDown",       "btnN3StaggerFUp",
        "btnN3StaggerRDown",       "btnN3StaggerRUp",
        "btnFirstTransDown",       "btnFirstTransUp",
        "btnSecondTransDown",      "btnSecondTransUp",
        "btnThirdTransDown",       "btnThirdTransUp",
        "btnFourthTransDown",      "btnFourthTransUp",
        "btnN3GrilleTapeUp",       "btnN3GrilleTapeDown",
        "btnN3SpoilerAngleUp",     "btnN3SpoilerAngleDown",
        "btnN3DiffRatioUp",        "btnN3DiffRatioDown",
        "btnN3WedgeUp",            "btnN3WedgeDown",
        "btnN3FRBiasUp",           "btnN3FRBiasDown",
        "btnN3LRBiasUp",           "btnN3LRBiasDown",
    };
    for (const char *name : kRepeatBtns)
      carsetup_enable_repeat(resource, name);
  }

  // Bind btnBack (btnRed -> OnBack) & btnAdvance (btnGreen -> OnAdvance/Done).
  const Word ok = ui_screen_on_open_004c1290(self, nullptr);

  // Enumerate player & track .sim/.acd setups into all three dropdowns,
  // selecting the active setup and saved Qualify / Race presets.
  carsetup_populate_setups_0047fdb0(nullptr);

  // If active_setup (0x00C055C0) had no loaded preset name yet but the player
  // has a saved default setup, load and apply it immediately upon entering
  // Garage so the displayed values and car setup match the saved default.
  if (!had_active_name && carsetup_state.default_setup_name[0] != '\0' &&
      carsetup_state.current_setup_idx >= 0) {
    carsetup_load_entry(self, carsetup_state.current_setup_idx);
  }

  // Activate tab 0 (hides tabs 1 & 2 and unused subpanels) & populate values.
  if (!carsetup_state.is_arcade) {
    carsetup_tab_mode_00480aa0(self, nullptr, 0u);
  } else {
    carsetup_refresh_display(self);
  }
  return ok;
}

// Stock 0x007385C0: complete 137-entry control binding table shared by
// carsetup.win and carsetup_a.win.
const menus::WindowDialogBinding carsetup_controls[] = {
    {"btnSteerRatioDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_steer_ratio_00480b00), 64u},
    {"btnSteerRatioUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_steer_ratio_00480b00), 32u},
    {"btnFirstTransDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 34u},
    {"btnFirstTransUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 66u},
    {"btnSecondTransDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 35u},
    {"btnSecondTransUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 67u},
    {"btnThirdTransDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 36u},
    {"btnThirdTransUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 68u},
    {"btnFourthTransDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 37u},
    {"btnFourthTransUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 69u},
    {"btnFifthTransDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 38u},
    {"btnFifthTransUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 70u},
    {"btnSixthTransDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 39u},
    {"btnSixthTransUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trans_00480ba0), 71u},
    {"btnLapsDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_laps_00480b40), 64u},
    {"btnLapsUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_laps_00480b40), 32u},
    {"tabGarageMode", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_tab_mode_00480aa0), 0u},
    {"btnSave", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_save_00481b00), 0u},
    {"btnSaveAs", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_save_as_00481d40), 0u},
    {"btnDelete", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_delete_004818d0), 0u},
    {"btnCarSetupExport", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_export_00481910), 0u},
    {"btnSetupNotes", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_setup_notes_004832b0), 0u},
    {"btnSetupNotesOK", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_setup_notes_close_004832c0), 0u},
    {"btnSetupNotesCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_setup_notes_close_004832c0), 0u},
    {"btnTrackNotes", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_track_notes_00483330), 0u},
    {"btnTrackNotesOK", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_track_notes_close_00483340), 0u},
    {"btnTrackNotesCancel", 0x0aaa0000u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_track_notes_close_00483340), 0u},
    {"ddnQualifySetup", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_ddn_qualify_00480c60), 0u},
    {"ddnRaceSetup", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_ddn_race_00480c60), 0u},
    {"ddnCurrentSetup", 0x0aaa4000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_ddn_current_00480c60), 0u},
    {"chkN3AsymmetricalEdit", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_chk_asym_004823f0), 0u},
    {"btnN3TPressureLFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_tpressure_00482410), 64u},
    {"btnN3TPressureLFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_tpressure_00482410), 32u},
    {"btnN3TPressureLRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_tpressure_00482410), 66u},
    {"btnN3TPressureLRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_tpressure_00482410), 34u},
    {"btnN3TPressureRFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_tpressure_00482410), 65u},
    {"btnN3TPressureRFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_tpressure_00482410), 33u},
    {"btnN3TPressureRRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_tpressure_00482410), 67u},
    {"btnN3TPressureRRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_tpressure_00482410), 35u},
    {"btnN3CompressionLFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_compression_00482480), 64u},
    {"btnN3CompressionLFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_compression_00482480), 32u},
    {"btnN3CompressionLRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_compression_00482480), 66u},
    {"btnN3CompressionLRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_compression_00482480), 34u},
    {"btnN3CompressionRFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_compression_00482480), 65u},
    {"btnN3CompressionRFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_compression_00482480), 33u},
    {"btnN3CompressionRRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_compression_00482480), 67u},
    {"btnN3CompressionRRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_compression_00482480), 35u},
    {"btnN3ReboundLFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rebound_00482580), 64u},
    {"btnN3ReboundLFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rebound_00482580), 32u},
    {"btnN3ReboundLRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rebound_00482580), 66u},
    {"btnN3ReboundLRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rebound_00482580), 34u},
    {"btnN3ReboundRFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rebound_00482580), 65u},
    {"btnN3ReboundRFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rebound_00482580), 33u},
    {"btnN3ReboundRRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rebound_00482580), 67u},
    {"btnN3ReboundRRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rebound_00482580), 35u},
    {"btnN3SpringsLFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_springs_00482680), 64u},
    {"btnN3SpringsLFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_springs_00482680), 32u},
    {"btnN3SpringsLRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_springs_00482680), 66u},
    {"btnN3SpringsLRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_springs_00482680), 34u},
    {"btnN3SpringsRFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_springs_00482680), 65u},
    {"btnN3SpringsRFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_springs_00482680), 33u},
    {"btnN3SpringsRRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_springs_00482680), 67u},
    {"btnN3SpringsRRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_springs_00482680), 35u},
    {"btnN3SpringRubbersLFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spring_rubbers_00482700), 64u},
    {"btnN3SpringRubbersLFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spring_rubbers_00482700), 32u},
    {"btnN3SpringRubbersLRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spring_rubbers_00482700), 66u},
    {"btnN3SpringRubbersLRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spring_rubbers_00482700), 34u},
    {"btnN3SpringRubbersRFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spring_rubbers_00482700), 65u},
    {"btnN3SpringRubbersRFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spring_rubbers_00482700), 33u},
    {"btnN3SpringRubbersRRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spring_rubbers_00482700), 67u},
    {"btnN3SpringRubbersRRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spring_rubbers_00482700), 35u},
    {"btnN3BumpRubbersLFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_bump_rubbers_00482770), 64u},
    {"btnN3BumpRubbersLFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_bump_rubbers_00482770), 32u},
    {"btnN3BumpRubbersLRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_bump_rubbers_00482770), 66u},
    {"btnN3BumpRubbersLRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_bump_rubbers_00482770), 34u},
    {"btnN3BumpRubbersRFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_bump_rubbers_00482770), 65u},
    {"btnN3BumpRubbersRFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_bump_rubbers_00482770), 33u},
    {"btnN3BumpRubbersRRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_bump_rubbers_00482770), 67u},
    {"btnN3BumpRubbersRRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_bump_rubbers_00482770), 35u},
    {"btnN3CamberLFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_camber_004827e0), 64u},
    {"btnN3CamberLFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_camber_004827e0), 32u},
    {"btnN3CamberLRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_camber_004827e0), 66u},
    {"btnN3CamberLRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_camber_004827e0), 34u},
    {"btnN3CamberRFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_camber_004827e0), 65u},
    {"btnN3CamberRFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_camber_004827e0), 33u},
    {"btnN3CamberRRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_camber_004827e0), 67u},
    {"btnN3CamberRRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_camber_004827e0), 35u},
    {"btnN3CasterLFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_caster_00482850), 64u},
    {"btnN3CasterLFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_caster_00482850), 32u},
    {"btnN3CasterRFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_caster_00482850), 65u},
    {"btnN3CasterRFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_caster_00482850), 33u},
    {"btnN3RideHeightLFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rideheight_00482970), 64u},
    {"btnN3RideHeightLFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rideheight_00482970), 32u},
    {"btnN3RideHeightLRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rideheight_00482970), 66u},
    {"btnN3RideHeightLRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rideheight_00482970), 34u},
    {"btnN3RideHeightRRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rideheight_00482970), 67u},
    {"btnN3RideHeightRRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_rideheight_00482970), 35u},
    {"btnN3TrackBarLRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trackbar_004828c0), 66u},
    {"btnN3TrackBarLRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trackbar_004828c0), 34u},
    {"btnN3TrackBarRRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trackbar_004828c0), 67u},
    {"btnN3TrackBarRRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_trackbar_004828c0), 35u},
    {"btnN3BrakeBiasDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_brakebias_00482ab0), 64u},
    {"btnN3BrakeBiasUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_brakebias_00482ab0), 32u},
    {"btnN3ToeFrontDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_toe_004829c0), 64u},
    {"btnN3ToeFrontUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_toe_004829c0), 32u},
    {"btnN3ToeRearDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_toe_004829c0), 65u},
    {"btnN3ToeRearUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_toe_004829c0), 33u},
    {"btnN3SwayBarFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_swaybar_00482a10), 64u},
    {"btnN3SwayBarFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_swaybar_00482a10), 32u},
    {"btnN3SwayBarRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_swaybar_00482a10), 65u},
    {"btnN3SwayBarRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_swaybar_00482a10), 33u},
    {"btnN3StaggerFDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_stagger_00482a60), 64u},
    {"btnN3StaggerFUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_stagger_00482a60), 32u},
    {"btnN3StaggerRDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_stagger_00482a60), 65u},
    {"btnN3StaggerRUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_stagger_00482a60), 33u},
    {"btnN3GrilleTapeUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_grilletape_00482b40), 32u},
    {"btnN3GrilleTapeDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_grilletape_00482b40), 64u},
    {"btnN3GrilleTapeUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_grilletape_00482b40), 33u},
    {"btnN3GrilleTapeDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_grilletape_00482b40), 65u},
    {"radEngineType", 0x0aaa3000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_rad_engine_00482bd0), 0u},
    {"btnN3DiffRatioUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_diffratio_00482af0), 32u},
    {"btnN3DiffRatioDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_diffratio_00482af0), 64u},
    {"btnN3SpoilerAngleUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spoiler_00482b90), 32u},
    {"btnN3SpoilerAngleDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_spoiler_00482b90), 64u},
    {"N3WedgeTMaster", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_sli_wedge_00482c60), 0u},
    {"N3WedgeTMaster", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_sli_wedge_00482c60), 0u},
    {"btnN3WedgeUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_wedge_00482c10), 32u},
    {"btnN3WedgeDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_wedge_00482c10), 64u},
    {"N3FRBiasTMaster", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_sli_frbias_00482cf0), 0u},
    {"N3FRBiasTMaster", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_sli_frbias_00482cf0), 0u},
    {"btnN3FRBiasUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_frbias_00482ca0), 32u},
    {"btnN3FRBiasDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_frbias_00482ca0), 64u},
    {"N3LRBiasTMaster", 0x0aaa0000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_sli_lrbias_00482d80), 0u},
    {"N3LRBiasTMaster", 0x0aaa2000u, 4u, nullptr,
     reinterpret_cast<void *>(&carsetup_sli_lrbias_00482d80), 0u},
    {"btnN3LRBiasUp", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_lrbias_00482d30), 32u},
    {"btnN3LRBiasDown", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&carsetup_btn_lrbias_00482d30), 64u},
    {"SetupNotes", 0x0aaa5002u, 2u, nullptr,
     reinterpret_cast<void *>(&carsetup_notes_modified_00483040), 0u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};
