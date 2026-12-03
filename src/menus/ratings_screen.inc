// ============================================================================
// Opponent Manager Driver Ratings Dialog (ratings.win / ratings.lyt)
// Stock NR2003.exe:
//   - RatingsDialog ctor/init:   0043C690 / 0043C830 / 0043CBB0 / 0043CC10
//   - RatingsDialog::run:        0043C6F0 (returns 1 if OK & dirty, else 2)
//   - Button handlers (repeat):  0043C420 (MinUp), 0043C4B0 (MinDn),
//                                0043C530 (MaxUp), 0043C5B0 (MaxDn)
//   - Rating name table:         00726CA0 (15 entries; [9]=Engine, [10]=Chassis)
//   - oppmgr btnRatings handler: 0049AE00 (control table entry 0073DC98)
//   - ProfileCar getters/setters: 004FEBE0/004FEC00 (+0x11D mean, 0..2 scale),
//                                 004FEC30/004FEC50 (+0x159 spread, 0..0.5 scale)
//
// Included by src/core/cpp_initializers_low.cpp inside:
//   namespace nr2003::core { namespace { ... } }
// ============================================================================

} // close anonymous namespace temporarily to declare menus helpers
} // close nr2003::core

namespace nr2003::menus {
void *__fastcall initialize_window_dialog_00602e80(void *, void *, void *);
void __fastcall set_dialog_result_00603de0(void *, void *, std::uint32_t);
std::uint8_t __fastcall find_dialog_action_005fbec0(void *, void *, void **,
                                                    const char *);
std::uint32_t __cdecl register_resource_event_0060e140(
    void *, const WindowDialogBinding *);
std::uint32_t __fastcall register_layout_allocation_00609e60(void *, void *);
} // namespace nr2003::menus

namespace nr2003::core {
namespace {

// Stock NR2003.exe 00726CA0..00726CD8: exact 15 rating suffixes matching
// ratings.lyt widget names (txtMin%s, txtMax%s, btnMin%sUp/Dn, btnMax%sUp/Dn)
// and ProfileCar::scale_11d[0..14] / ProfileCar::data_159[0..14] indices.
// Note: index 9 is VehicleEngine and index 10 is VehicleChassis.
constexpr const char *kRatingsWidgetNames[15] = {
    "DriverAggression",    // 0
    "DriverConsistency",   // 1
    "DriverFinishing",     // 2
    "DriverQualifying",    // 3
    "DriverRoadCourse",    // 4
    "DriverShortTrack",    // 5
    "DriverSpeedway",      // 6
    "DriverSuperspeedway", // 7
    "VehicleAero",         // 8
    "VehicleEngine",       // 9
    "VehicleChassis",      // 10
    "VehicleReliability",  // 11
    "PitcrewConsistency",  // 12
    "PitcrewSpeed",        // 13
    "PitcrewStrategy",     // 14
};

// Stock NR2003.exe 006F3E94: exact CINI key names under [AIParamMean] and
// [AIParamDeviation] (same index order as kRatingsWidgetNames).
constexpr const char *kRatingsIniKeys[15] = {
    "aiParamDriverAggression",   "aiParamDriverConsistency",
    "aiParamDriverFinishing",    "aiParamDriverQualifying",
    "aiParamDriverRoadCourse",   "aiParamDriverShortTrack",
    "aiParamDriverSpeedway",     "aiParamDriverSuperspeedway",
    "aiParamVehicleAero",        "aiParamVehicleEngine",
    "aiParamVehicleChassis",     "aiParamVehicleReliability",
    "aiParamPitcrewConsistency", "aiParamPitcrewSpeed",
    "aiParamPitcrewStrategy",
};

// Layout compatible with WindowDialog base (+0x00 vtable, +0x04 session,
// +0x08 result, +0x0C cache) so initialize_window_dialog_00602e80,
// run_window_dialog_00602f10, and set_dialog_result_00603de0 operate on it.
struct RatingsDialog {
  void *const *vtable;   // +0x00
  void *session;         // +0x04
  std::uint32_t result;  // +0x08 (1 = OK, 2 = Cancel)
  void *cache;           // +0x0C
  void *txt_min[15];
  void *txt_max[15];
  void *btn_min_up[15];
  void *btn_max_up[15];
  void *btn_min_dn[15];
  void *btn_max_dn[15];
  std::int32_t min_val[15];
  std::int32_t max_val[15];
  std::uint8_t initialized;
  std::uint8_t dirty;
};

RatingsDialog ratings_dialog_state = {};

// Stock NR2003.exe 0043C8F1 / 0043C943: configure numeric label max width.
void ratings_set_label_limit(void *label) {
  if (!label)
    return;
  void **const holder = field<void **>(label, 0x1ae);
  if (!holder || !*holder)
    return;
  void *const sprite = *holder;
  auto *const vtbl = field<void *const *>(sprite, 0);
  if (vtbl && vtbl[0x70 / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
        vtbl[0x70 / 4])(sprite, nullptr, 0x2710u);
  }
}

void ratings_update_value_label(void *label, std::int32_t value) {
  if (!label)
    return;
  char buf[16] = {};
  format_006c4f81(buf, "%d", value);
  label_set_text(label, buf);
}

// Forward declarations for mutually-pushing MinUp/MaxUp and MaxDn/MinDn.
void __fastcall ratings_btn_max_up_0043c530(void *self, void *,
                                            std::uint32_t idx);
void __fastcall ratings_btn_min_dn_0043c4b0(void *self, void *,
                                            std::uint32_t idx);

// Stock NR2003.exe 0043C420: btnMin%sUp (increment min; push max if min > max).
void __fastcall ratings_btn_min_up_0043c420(void *self, void *,
                                            std::uint32_t idx) {
  auto *const dlg = static_cast<RatingsDialog *>(self);
  if (!dlg || idx >= 15u || !dlg->txt_min[idx])
    return;
  if (dlg->min_val[idx] >= 100)
    return;
  ++dlg->min_val[idx];
  ratings_update_value_label(dlg->txt_min[idx], dlg->min_val[idx]);
  if (dlg->min_val[idx] > dlg->max_val[idx])
    ratings_btn_max_up_0043c530(dlg, nullptr, idx);
  dlg->dirty = 1u;
}

// Stock NR2003.exe 0043C4B0: btnMin%sDn (decrement min down to 0).
void __fastcall ratings_btn_min_dn_0043c4b0(void *self, void *,
                                            std::uint32_t idx) {
  auto *const dlg = static_cast<RatingsDialog *>(self);
  if (!dlg || idx >= 15u || !dlg->txt_min[idx])
    return;
  if (dlg->min_val[idx] <= 0)
    return;
  --dlg->min_val[idx];
  ratings_update_value_label(dlg->txt_min[idx], dlg->min_val[idx]);
  dlg->dirty = 1u;
}

// Stock NR2003.exe 0043C530: btnMax%sUp (increment max up to 100).
void __fastcall ratings_btn_max_up_0043c530(void *self, void *,
                                            std::uint32_t idx) {
  auto *const dlg = static_cast<RatingsDialog *>(self);
  if (!dlg || idx >= 15u || !dlg->txt_max[idx])
    return;
  if (dlg->max_val[idx] >= 100)
    return;
  ++dlg->max_val[idx];
  ratings_update_value_label(dlg->txt_max[idx], dlg->max_val[idx]);
  dlg->dirty = 1u;
}

// Stock NR2003.exe 0043C5B0: btnMax%sDn (decrement max; push min if max < min).
void __fastcall ratings_btn_max_dn_0043c5b0(void *self, void *,
                                            std::uint32_t idx) {
  auto *const dlg = static_cast<RatingsDialog *>(self);
  if (!dlg || idx >= 15u || !dlg->txt_max[idx])
    return;
  if (dlg->max_val[idx] <= 0)
    return;
  --dlg->max_val[idx];
  ratings_update_value_label(dlg->txt_max[idx], dlg->max_val[idx]);
  if (dlg->max_val[idx] < dlg->min_val[idx])
    ratings_btn_min_dn_0043c4b0(dlg, nullptr, idx);
  dlg->dirty = 1u;
}

// Stock NR2003.exe 00726B18..00726B5F: btnOK (1) / btnCancel (2) bindings.
const menus::WindowDialogBinding ratings_dialog_bindings_00726b18[] = {
    {"btnOK", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&menus::set_dialog_result_00603de0), 1u},
    {"btnCancel", 0x0aaa0000u, 3u, nullptr,
     reinterpret_cast<void *>(&menus::set_dialog_result_00603de0), 2u},
    {nullptr, 0u, 0u, nullptr, nullptr, 0u},
};

// Stock NR2003.exe 00726B78: ratings.win / ratings.lyt dialog cache descriptor.
ProfileCacheDescriptor ratings_dialog_cache_00726b78 = {
    "ratings.win", nullptr, ratings_dialog_bindings_00726b18, "ratings.lyt",
    nullptr,       nullptr, nullptr};

void ratings_bind_repeat_button(void *session, void **out_btn,
                                const char *widget_name, void *handler,
                                std::uint32_t idx) {
  if (!menus::find_dialog_action_005fbec0(session, nullptr, out_btn,
                                          widget_name) ||
      !*out_btn) {
    *out_btn = nullptr;
    return;
  }
  const menus::WindowDialogBinding binding = {
      widget_name, 0x0aaa0000u, 3u, nullptr, handler, idx};
  menus::register_resource_event_0060e140(*out_btn, &binding);
  // Stock 0043C9BD..0043C9C7: enable hold-to-repeat mode (2) on arrow button.
  field<std::uint32_t>(*out_btn, 0x1ba) = 2u;
  menus::register_layout_allocation_00609e60(*out_btn, nullptr);
}

// Stock NR2003.exe 0043C690 / 0043C830: lazy-initialize ratings.win modal.
bool ratings_ensure_initialized_0043c830(RatingsDialog *dlg) {
  if (dlg->initialized && dlg->session)
    return true;
  std::memset(dlg, 0, sizeof(*dlg));
  for (std::uint32_t i = 0; i < 15u; ++i) {
    dlg->min_val[i] = 50;
    dlg->max_val[i] = 50;
  }
  menus::initialize_window_dialog_00602e80(dlg, nullptr,
                                           &ratings_dialog_cache_00726b78);
  if (!dlg->session)
    return false;

  char widget_name[128] = {};
  for (std::uint32_t i = 0; i < 15u; ++i) {
    const char *const suffix = kRatingsWidgetNames[i];

    format_006c4f81(widget_name, "txtMin%s", suffix);
    if (menus::find_dialog_title_005fbf80(dlg->session, nullptr,
                                          &dlg->txt_min[i], widget_name)) {
      ratings_set_label_limit(dlg->txt_min[i]);
    }

    format_006c4f81(widget_name, "txtMax%s", suffix);
    if (menus::find_dialog_title_005fbf80(dlg->session, nullptr,
                                          &dlg->txt_max[i], widget_name)) {
      ratings_set_label_limit(dlg->txt_max[i]);
    }

    format_006c4f81(widget_name, "btnMin%sUp", suffix);
    ratings_bind_repeat_button(
        dlg->session, &dlg->btn_min_up[i], widget_name,
        reinterpret_cast<void *>(&ratings_btn_min_up_0043c420), i);

    format_006c4f81(widget_name, "btnMax%sUp", suffix);
    ratings_bind_repeat_button(
        dlg->session, &dlg->btn_max_up[i], widget_name,
        reinterpret_cast<void *>(&ratings_btn_max_up_0043c530), i);

    format_006c4f81(widget_name, "btnMin%sDn", suffix);
    ratings_bind_repeat_button(
        dlg->session, &dlg->btn_min_dn[i], widget_name,
        reinterpret_cast<void *>(&ratings_btn_min_dn_0043c4b0), i);

    format_006c4f81(widget_name, "btnMax%sDn", suffix);
    ratings_bind_repeat_button(
        dlg->session, &dlg->btn_max_dn[i], widget_name,
        reinterpret_cast<void *>(&ratings_btn_max_dn_0043c5b0), i);
  }
  dlg->initialized = 1u;
  return true;
}

// Stock NR2003.exe 0043CC10: refresh all 30 txtMin/txtMax labels.
void ratings_refresh_labels_0043cc10(RatingsDialog *dlg) {
  if (!dlg || !dlg->initialized)
    return;
  for (std::uint32_t i = 0; i < 15u; ++i) {
    ratings_update_value_label(dlg->txt_min[i], dlg->min_val[i]);
    ratings_update_value_label(dlg->txt_max[i], dlg->max_val[i]);
  }
}

// Stock NR2003.exe 0043C6F0: run modal Ratings dialog on ProfileCar.
// Returns 1 if user clicked OK after making changes (ProfileCar updated),
// or 2 on Cancel / unchanged.
std::uint32_t ratings_run_0043c6f0(ProfileCar *car) {
  if (!car)
    return 0u;
  RatingsDialog *const dlg = &ratings_dialog_state;
  if (!ratings_ensure_initialized_0043c830(dlg))
    return 0u;

  // Stock 0043C710..0043C786: convert ProfileCar (mean [0..2], spread [0..0.5])
  // into integer Min/Max [0..100] using stock constants 50.0f and 0.05f.
  for (std::uint32_t i = 0; i < 15u; ++i) {
    float mean = 1.0f;
    float spread = 0.0f;
    std::memcpy(&mean, &car->scale_11d[i], sizeof(float));
    std::memcpy(&spread, &car->data_159[i], sizeof(float));
    const float two_spread = spread + spread;
    std::int32_t min_v =
        static_cast<std::int32_t>((mean - two_spread) * 50.0f + 0.05f);
    std::int32_t max_v =
        static_cast<std::int32_t>((mean + two_spread) * 50.0f + 0.05f);
    if (min_v < 0)
      min_v = 0;
    if (max_v > 100)
      max_v = 100;
    if (max_v < min_v)
      min_v = max_v;
    dlg->min_val[i] = min_v;
    dlg->max_val[i] = max_v;
  }

  ratings_refresh_labels_0043cc10(dlg);
  dlg->dirty = 0u;
  dlg->result = 2u;
  menus::run_window_dialog_00602f10(dlg, nullptr, 0u);

  if (dlg->result == 1u && dlg->dirty != 0u) {
    // Stock 0043C7B2..0043C803: write back mean = (max + min) * 0.01f and
    // spread = (max - min) * 0.005f to ProfileCar (+0x11D / +0x159).
    for (std::uint32_t i = 0; i < 15u; ++i) {
      const float mean =
          static_cast<float>(dlg->max_val[i] + dlg->min_val[i]) * 0.01f;
      const float spread =
          static_cast<float>(dlg->max_val[i] - dlg->min_val[i]) * 0.005f;
      std::memcpy(&car->scale_11d[i], &mean, sizeof(float));
      std::memcpy(&car->data_159[i], &spread, sizeof(float));
    }
    return 1u;
  }
  return 2u;
}

// Losslessly rewrite the CINI chunk of <home>\series\<series>\cars\<filename>
// with updated [AIParamDeviation], [AIParamMean], [CareerStats],
// [CurrentYearStats], and [Driver] sections while preserving CTYP, CBIO, PHOT,
// CTEX, and CREW chunks byte-for-byte.
bool oppmgr_save_car_cini_to_disk(const ProfileCar *car) {
  if (!car || car->filename[0] == '\0')
    return false;
  const char *const home = file_home_directory_005cfd1a();
  const char *const root = series_root_0056c020();
  const char *const series = series_directory_0056c0c0(-1);
  if (!series || series[0] == '\0')
    return false;

  char path[512] = {};
  if (home && home[0] != '\0') {
    format_006c4f81(path, "%s\\%s\\%s\\cars\\%s", home,
                    (root && root[0] != '\0') ? root : "series", series,
                    car->filename);
  } else {
    format_006c4f81(path, "%s\\%s\\cars\\%s",
                    (root && root[0] != '\0') ? root : "series", series,
                    car->filename);
  }

  HANDLE h_in = ::CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h_in == INVALID_HANDLE_VALUE)
    return false;

  const DWORD file_size = ::GetFileSize(h_in, nullptr);
  if (file_size == INVALID_FILE_SIZE || file_size < 12u ||
      file_size > 32u * 1024u * 1024u) {
    ::CloseHandle(h_in);
    return false;
  }

  auto *const raw = static_cast<std::uint8_t *>(
      ::HeapAlloc(::GetProcessHeap(), 0, file_size));
  if (!raw) {
    ::CloseHandle(h_in);
    return false;
  }

  DWORD bytes_read = 0;
  const BOOL read_ok =
      ::ReadFile(h_in, raw, file_size, &bytes_read, nullptr) &&
      bytes_read == file_size;
  ::CloseHandle(h_in);
  if (!read_ok) {
    ::HeapFree(::GetProcessHeap(), 0, raw);
    return false;
  }

  std::uint32_t root_id = 0, root_ver = 0, root_sz = 0;
  std::memcpy(&root_id, raw + 0, 4);
  std::memcpy(&root_ver, raw + 4, 4);
  std::memcpy(&root_sz, raw + 8, 4);
  if (root_id != 0x43415246u) { // 'CARF'
    ::HeapFree(::GetProcessHeap(), 0, raw);
    return false;
  }

  // Build stock-formatted CINI text matching ProfileCar::write_004fe500.
  char cini_buf[4096] = {};
  std::size_t cini_len = 0;
  auto append_fmt = [&](const char *s) {
    const std::size_t n = std::strlen(s);
    if (cini_len + n < sizeof(cini_buf)) {
      std::memcpy(cini_buf + cini_len, s, n);
      cini_len += n;
      cini_buf[cini_len] = '\0';
    }
  };
  char line[256] = {};

  append_fmt("\r\n[AIParamDeviation]\r\n");
  for (std::uint32_t i = 0; i < 15u; ++i) {
    float spread = 0.0f;
    std::memcpy(&spread, &car->data_159[i], sizeof(float));
    std::snprintf(line, sizeof(line), "%s=%.6f\r\n", kRatingsIniKeys[i],
                  static_cast<double>(spread));
    append_fmt(line);
  }

  append_fmt("\r\n[AIParamMean]\r\n");
  for (std::uint32_t i = 0; i < 15u; ++i) {
    float mean = 1.0f;
    std::memcpy(&mean, &car->scale_11d[i], sizeof(float));
    std::snprintf(line, sizeof(line), "%s=%.6f\r\n", kRatingsIniKeys[i],
                  static_cast<double>(mean));
    append_fmt(line);
  }

  static const char *const kStatKeys[7] = {
      "NumChampionships", "NumStarts", "NumWins", "NumTop5",
      "NumTop10",         "NumDNF",    "Winnings",
  };
  std::int32_t stats[2][7] = {};
  std::memcpy(stats, car->data_e1, sizeof(stats));

  append_fmt("\r\n[CareerStats]\r\n");
  for (int i = 0; i < 7; ++i) {
    std::snprintf(line, sizeof(line), "%s=%d\r\n", kStatKeys[i], stats[1][i]);
    append_fmt(line);
  }
  append_fmt("\r\n[CurrentYearStats]\r\n");
  for (int i = 0; i < 7; ++i) {
    std::snprintf(line, sizeof(line), "%s=%d\r\n", kStatKeys[i], stats[0][i]);
    append_fmt(line);
  }

  char fname[17] = {}, lname[21] = {}, team[37] = {}, sponsor[33] = {};
  char home_town[33] = {}, birth_date[33] = {}, car_num[5] = {};
  std::memcpy(fname, reinterpret_cast<const char *>(car) + 0x29, 16);
  std::memcpy(lname, reinterpret_cast<const char *>(car) + 0x39, 20);
  std::memcpy(team, reinterpret_cast<const char *>(car) + 0x4d, 36);
  std::memcpy(sponsor, reinterpret_cast<const char *>(car) + 0x71, 32);
  std::memcpy(home_town, reinterpret_cast<const char *>(car) + 0x91, 32);
  std::memcpy(birth_date, reinterpret_cast<const char *>(car) + 0xb1, 32);
  std::memcpy(car_num, car->text_d9, 4);

  append_fmt("\r\n[Driver]\r\n");
  std::snprintf(line, sizeof(line), "birth_date=%s\r\n", birth_date);
  append_fmt(line);
  std::snprintf(line, sizeof(line), "car_class=%d\r\n", car->class_d5);
  append_fmt(line);
  std::snprintf(line, sizeof(line), "car_make=%u\r\n", car->value_d1);
  append_fmt(line);
  std::snprintf(line, sizeof(line), "car_number=%s\r\n", car_num);
  append_fmt(line);
  std::snprintf(line, sizeof(line), "first_name=%s\r\n", fname);
  append_fmt(line);
  std::snprintf(line, sizeof(line), "home_town=%s\r\n", home_town);
  append_fmt(line);
  std::snprintf(line, sizeof(line), "last_name=%s\r\n", lname);
  append_fmt(line);
  std::snprintf(line, sizeof(line), "sponsor=%s\r\n", sponsor);
  append_fmt(line);
  std::snprintf(line, sizeof(line), "team_name=%s\r\n", team);
  append_fmt(line);

  // Compute rebuilt file size: replace existing CINI chunk with new cini_buf.
  std::size_t body_size = 0;
  bool found_cini = false;
  std::size_t pos = 12u;
  while (pos + 12u <= file_size) {
    std::uint32_t cid = 0, cver = 0, csz = 0;
    std::memcpy(&cid, raw + pos, 4);
    std::memcpy(&cver, raw + pos + 4, 4);
    std::memcpy(&csz, raw + pos + 8, 4);
    if (pos + 12u + csz > file_size)
      break;
    if (cid == 0x43494e49u) { // 'CINI'
      body_size += 12u + cini_len;
      found_cini = true;
    } else {
      body_size += 12u + csz;
    }
    pos += 12u + csz;
  }
  if (!found_cini)
    body_size += 12u + cini_len;

  const std::size_t out_size = 12u + body_size;
  auto *const out = static_cast<std::uint8_t *>(
      ::HeapAlloc(::GetProcessHeap(), 0, out_size));
  if (!out) {
    ::HeapFree(::GetProcessHeap(), 0, raw);
    return false;
  }

  const std::uint32_t new_root_sz = static_cast<std::uint32_t>(body_size);
  std::memcpy(out + 0, &root_id, 4);
  std::memcpy(out + 4, &root_ver, 4);
  std::memcpy(out + 8, &new_root_sz, 4);

  std::size_t dst = 12u;
  pos = 12u;
  bool wrote_cini = false;
  while (pos + 12u <= file_size) {
    std::uint32_t cid = 0, cver = 0, csz = 0;
    std::memcpy(&cid, raw + pos, 4);
    std::memcpy(&cver, raw + pos + 4, 4);
    std::memcpy(&csz, raw + pos + 8, 4);
    if (pos + 12u + csz > file_size)
      break;
    if (cid == 0x43494e49u) {
      const std::uint32_t zver = 0u;
      const std::uint32_t nsz = static_cast<std::uint32_t>(cini_len);
      std::memcpy(out + dst, &cid, 4);
      std::memcpy(out + dst + 4, &zver, 4);
      std::memcpy(out + dst + 8, &nsz, 4);
      std::memcpy(out + dst + 12, cini_buf, cini_len);
      dst += 12u + cini_len;
      wrote_cini = true;
    } else {
      std::memcpy(out + dst, raw + pos, 12u + csz);
      dst += 12u + csz;
    }
    pos += 12u + csz;
  }
  if (!wrote_cini) {
    const std::uint32_t cid = 0x43494e49u;
    const std::uint32_t zver = 0u;
    const std::uint32_t nsz = static_cast<std::uint32_t>(cini_len);
    std::memcpy(out + dst, &cid, 4);
    std::memcpy(out + dst + 4, &zver, 4);
    std::memcpy(out + dst + 8, &nsz, 4);
    std::memcpy(out + dst + 12, cini_buf, cini_len);
    dst += 12u + cini_len;
  }

  ::HeapFree(::GetProcessHeap(), 0, raw);

  HANDLE h_out = ::CreateFileA(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                               FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h_out == INVALID_HANDLE_VALUE) {
    ::HeapFree(::GetProcessHeap(), 0, out);
    return false;
  }
  DWORD written = 0;
  const BOOL write_ok =
      ::WriteFile(h_out, out, static_cast<DWORD>(dst), &written, nullptr) &&
      written == static_cast<DWORD>(dst);
  ::CloseHandle(h_out);
  ::HeapFree(::GetProcessHeap(), 0, out);
  return write_ok != FALSE;
}

// Stock NR2003.exe 0049AE00: Opponent Manager btnRatings handler.
// Opens modal ratings.win on the currently selected ProfileCar and persists
// any confirmed rating changes to the .car file on disk.
void __fastcall oppmgr_btn_ratings_0049ae00(void *, void *) {
  if (oppmgr_state.selected_car_idx < 0)
    return;
  ProfileCar *const car = series_car_0056c9f0(oppmgr_state.selected_car_idx);
  if (!car)
    return;
  if (ratings_run_0043c6f0(car) == 1u) {
    oppmgr_save_car_cini_to_disk(car);
  }
}
