// ============================================================================
// Papyrus UI File Dialogs (wufile.win, stock 0x00602F80..0x0060439D)
// and Shared File Dialog Handlers (Opponent Manager TGA Import/Export,
// Replay Save, HTML Export).
//
// Included by src/core/cpp_initializers_low.cpp inside:
//   namespace nr2003::core { namespace { ... } }
// ============================================================================

} // close anonymous namespace temporarily to define nr2003::menus & core exports
} // close nr2003::core

namespace nr2003::menus {

// Forward declarations for already-recovered UI helpers in src/menus/.
std::uint32_t __fastcall clear_scroll_list_control_00607040(void *, void *);
std::uint32_t __fastcall set_scroll_list_selection_006070b0(void *, void *,
                                                            std::uint32_t);
std::uint32_t __fastcall append_file_list_text_00606460(void *, void *,
                                                        const std::uint16_t *);
void __fastcall refresh_cached_layout_005fbca0(void *, void *);
const char *__fastcall commit_layout_text_control_00601810(void *, void *);
void __fastcall run_window_dialog_00602f10(void *, void *, std::uint32_t);
void __cdecl request_view_exit_0060e930();
void __cdecl read_texture_dimensions_005d4560(const void *, std::int32_t *,
                                              std::int32_t *);
std::int32_t __cdecl read_texture_pixels_005d4580(const void *, std::uint8_t *);
std::int32_t __cdecl create_foreground_texture_005d4b50(
    void **, std::int32_t, std::int32_t, std::int32_t, const std::uint8_t *,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

namespace file_dialog_detail {

template <class T> inline T &fd_field(void *base, std::size_t offset) {
  return *reinterpret_cast<T *>(static_cast<std::uint8_t *>(base) + offset);
}

inline int fd_stricmp(const char *a, const char *b) {
  if (!a || !b)
    return a == b ? 0 : (a ? 1 : -1);
  while (*a && *b) {
    const unsigned char ca = static_cast<unsigned char>(*a++);
    const unsigned char cb = static_cast<unsigned char>(*b++);
    const unsigned char la = (ca >= 'A' && ca <= 'Z') ? (ca + 32u) : ca;
    const unsigned char lb = (cb >= 'A' && cb <= 'Z') ? (cb + 32u) : cb;
    if (la != lb)
      return static_cast<int>(la) - static_cast<int>(lb);
  }
  return static_cast<int>(static_cast<unsigned char>(*a)) -
         static_cast<int>(static_cast<unsigned char>(*b));
}

// Stock NR2003.exe 00602FF0: validate Windows filename (reject DOS device names).
inline bool is_valid_filename_00602ff0(const char *name) {
  if (!name || name[0] == '\0')
    return false;
  static const char *const kReservedExact[4] = {"CON", "PRN", "AUX", "NUL"};
  for (int i = 0; i < 4; ++i) {
    if (fd_stricmp(name, kReservedExact[i]) == 0)
      return false;
  }
  const std::size_t len = std::strlen(name);
  if (len > 3u) {
    char pfx[4] = {name[0], name[1], name[2], '\0'};
    if (fd_stricmp(pfx, "COM") == 0 || fd_stricmp(pfx, "LPT") == 0) {
      bool all_digits = true;
      for (std::size_t i = 3u; i < len; ++i) {
        if (name[i] < '0' || name[i] > '9') {
          all_digits = false;
          break;
        }
      }
      if (all_digits)
        return false;
    }
  }
  return true;
}

// Stock NR2003.exe 00602F80: set wufile.win title from PapyRes string ID
// (0x3EA=Save, 0x3EB=Open/Load, 0x3EC=Save/New, 0x3ED=Delete).
inline void set_title_id_00602f80(void *dialog, std::uint32_t res_id) {
  void *const title = fd_field<void *>(dialog, 0x120);
  if (!title)
    return;
  auto *const vtbl = fd_field<void *const *>(title, 0);
  if (vtbl && vtbl[0x7c / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
        vtbl[0x7c / 4])(title, nullptr, res_id);
  }
}

// Stock NR2003.exe 00603350: set OK / Cancel button captions and refresh layout.
inline void set_buttons_00603350(void *dialog, const char *ok_text,
                                 const char *cancel_text) {
  if (void *const ok_btn = fd_field<void *>(dialog, 0x114)) {
    auto *const vtbl = fd_field<void *const *>(ok_btn, 0);
    if (vtbl && vtbl[0x30 / 4]) {
      reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
          vtbl[0x30 / 4])(ok_btn, nullptr, ok_text);
    }
  }
  if (void *const cancel_btn = fd_field<void *>(dialog, 0x118)) {
    auto *const vtbl = fd_field<void *const *>(cancel_btn, 0);
    if (vtbl && vtbl[0x30 / 4]) {
      reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
          vtbl[0x30 / 4])(cancel_btn, nullptr, cancel_text);
    }
  }
  if (void *const session = fd_field<void *>(dialog, 0x04))
    refresh_cached_layout_005fbca0(session, nullptr);
}

inline const char *get_input_text(void *input) {
  if (!input)
    return "";
  auto *const vtbl = fd_field<void *const *>(input, 0);
  if (vtbl && vtbl[0x74 / 4]) {
    const char *const text =
        reinterpret_cast<const char *(__fastcall *)(void *, void *)>(
            vtbl[0x74 / 4])(input, nullptr);
    return text ? text : "";
  }
  return "";
}

inline void set_input_text(void *input, const char *text) {
  if (!input)
    return;
  auto *const vtbl = fd_field<void *const *>(input, 0);
  if (vtbl && vtbl[0x80 / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
        vtbl[0x80 / 4])(input, nullptr, text ? text : "");
  }
}

inline void append_ascii_to_scroll_list(void *scl_list, const char *text) {
  if (!scl_list || !text)
    return;
  void *const inner = fd_field<void *>(scl_list, 0x9c9);
  if (!inner)
    return;
  std::uint16_t wide[260] = {};
  std::size_t i = 0;
  for (; i + 1u < 260u && text[i] != '\0'; ++i)
    wide[i] = static_cast<std::uint8_t>(text[i]);
  wide[i] = 0u;
  append_file_list_text_00606460(inner, nullptr, wide);
}

// Stock NR2003.exe 00603460: enumerate dir\*.<ext>, populate sclFileList,
// run modal wufile.win loop, validate selection/overwrite, write <stem>.<ext>.
inline std::uint32_t run_file_dialog_impl_00603460(void *dialog,
                                                   const char *dir,
                                                   const char *ext,
                                                   char *filename_buf) {
  constexpr std::size_t kMaxFiles = 512u;
  char stems[kMaxFiles][260];
  std::size_t count = 0u;

  char pattern[MAX_PATH] = {};
  if (dir && dir[0] != '\0') {
    std::snprintf(pattern, sizeof(pattern), "%s\\*.%s", dir,
                  (ext && ext[0] != '\0') ? ext : "*");
  } else {
    std::snprintf(pattern, sizeof(pattern), "*.%s",
                  (ext && ext[0] != '\0') ? ext : "*");
  }

  WIN32_FIND_DATAA fd = {};
  HANDLE hFind = ::FindFirstFileA(pattern, &fd);
  if (hFind != INVALID_HANDLE_VALUE) {
    do {
      if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0u)
        continue;
      if (count >= kMaxFiles)
        break;
      std::snprintf(stems[count], sizeof(stems[count]), "%s", fd.cFileName);
      if (char *dot = std::strrchr(stems[count], '.'))
        *dot = '\0';
      if (stems[count][0] != '\0')
        ++count;
    } while (::FindNextFileA(hFind, &fd));
    ::FindClose(hFind);
  }

  // Sort alphabetically (case-insensitive) to match stock RB-tree ordering.
  for (std::size_t i = 1u; i < count; ++i) {
    char key[260];
    std::memcpy(key, stems[i], sizeof(key));
    std::size_t j = i;
    while (j > 0u && fd_stricmp(stems[j - 1u], key) > 0) {
      std::memcpy(stems[j], stems[j - 1u], sizeof(key));
      --j;
    }
    std::memcpy(stems[j], key, sizeof(key));
  }

  void *const scl_list = fd_field<void *>(dialog, 0x110);
  if (scl_list) {
    clear_scroll_list_control_00607040(scl_list, nullptr);
    std::int32_t match_idx = -1;
    for (std::size_t i = 0u; i < count; ++i) {
      append_ascii_to_scroll_list(scl_list, stems[i]);
      if (filename_buf && filename_buf[0] != '\0' &&
          fd_stricmp(stems[i], filename_buf) == 0) {
        match_idx = static_cast<std::int32_t>(i);
      }
    }
    set_scroll_list_selection_006070b0(
        scl_list, nullptr,
        match_idx >= 0 ? static_cast<std::uint32_t>(match_idx) : 0xffffffffu);
  }

  void *const input = fd_field<void *>(dialog, 0x11c);
  fd_field<std::uint32_t>(dialog, 0x08) = 0xabcu; // default: Cancel
  run_window_dialog_00602f10(dialog, nullptr,
                             reinterpret_cast<std::uint32_t>(input));

  const std::uint32_t result = fd_field<std::uint32_t>(dialog, 0x08);
  if (result != 0xabeu)
    return result;

  if (input)
    commit_layout_text_control_00601810(input, nullptr);
  const char *const entered = get_input_text(input);
  if (!entered || entered[0] == '\0') {
    show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
        "You must enter a valid file name."));
    return 0xac1u; // retry
  }

  char stem[260] = {};
  std::snprintf(stem, sizeof(stem), "%s", entered);
  if (char *dot = std::strrchr(stem, '.'))
    *dot = '\0';

  if (!is_valid_filename_00602ff0(stem)) {
    char msg[320] = {};
    std::snprintf(msg, sizeof(msg), "'%s' is not a valid file name.", stem);
    show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(msg));
    return 0xac1u; // retry
  }

  const bool check_overwrite = fd_field<std::uint8_t>(dialog, 0x125) != 0u;
  const bool allow_overwrite = fd_field<std::uint8_t>(dialog, 0x126) != 0u;
  if (check_overwrite) {
    bool exists = false;
    for (std::size_t i = 0u; i < count; ++i) {
      if (fd_stricmp(stems[i], stem) == 0) {
        exists = true;
        break;
      }
    }
    if (exists) {
      char msg[320] = {};
      if (allow_overwrite) {
        std::snprintf(msg, sizeof(msg),
                      "File '%s' already exists.  Overwrite it?", stem);
        if (show_yes_cancel_dialog_00604010(
                reinterpret_cast<const std::uint8_t *>(msg)) != 0xabeu) {
          return 0xac1u; // retry
        }
      } else {
        std::snprintf(msg, sizeof(msg),
                      "File '%s' already exists.  Please choose another name.",
                      stem);
        show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(msg));
        return 0xac1u; // retry
      }
    }
  }

  if (filename_buf) {
    if (ext && ext[0] != '\0')
      std::snprintf(filename_buf, 260u, "%s.%s", stem, ext);
    else
      std::snprintf(filename_buf, 260u, "%s", stem);
  }
  return 0xabeu;
}

// Stock NR2003.exe 00604180: common active-dialog guard & retry loop.
inline std::uint32_t run_file_dialog_common_00604180(const char *dir,
                                                     const char *ext,
                                                     char *filename_buf,
                                                     void *dialog) {
  if (!dialog)
    return 0xabcu;
  void *const previous = *active_window_dialog_00f727c0;
  *active_window_dialog_00f727c0 = dialog;

  if (filename_buf) {
    if (char *dot = std::strchr(filename_buf, '.'))
      *dot = '\0';
  }
  set_input_text(fd_field<void *>(dialog, 0x11c),
                 filename_buf ? filename_buf : "");

  std::uint32_t result = 0xabcu;
  do {
    result = run_file_dialog_impl_00603460(dialog, dir, ext, filename_buf);
  } while (result == 0xac1u);

  *active_window_dialog_00f727c0 = previous;
  return result;
}

} // namespace file_dialog_detail

// Stock NR2003.exe 006040F0 -> 00604110: Save File dialog (wufile.win).
std::uint32_t __cdecl show_save_file_dialog_006040f0(const char *dir,
                                                     const char *ext,
                                                     char *filename_buf) {
  void *const dialog = *file_window_dialog_00f727c4;
  if (!dialog)
    return 0xabcu;
  file_dialog_detail::set_title_id_00602f80(dialog, 0x3eau);
  if (void *const input = file_dialog_detail::fd_field<void *>(dialog, 0x11c))
    file_dialog_detail::fd_field<std::uint32_t>(input, 0x1ca) = 0u; // editable
  file_dialog_detail::fd_field<std::uint8_t>(dialog, 0x125) = 1u;
  file_dialog_detail::fd_field<std::uint8_t>(dialog, 0x126) = 1u;
  file_dialog_detail::set_buttons_00603350(dialog, "Ok", "Cancel");
  return file_dialog_detail::run_file_dialog_common_00604180(
      dir, ext, filename_buf, dialog);
}

// Stock NR2003.exe 006041F0 -> 00604210: Open File dialog (wufile.win).
std::uint32_t __cdecl show_open_file_dialog_006041f0(const char *dir,
                                                     const char *ext,
                                                     char *filename_buf) {
  void *const dialog = *file_window_dialog_00f727c4;
  if (!dialog)
    return 0xabcu;
  file_dialog_detail::set_title_id_00602f80(dialog, 0x3ebu);
  if (void *const input = file_dialog_detail::fd_field<void *>(dialog, 0x11c))
    file_dialog_detail::fd_field<std::uint32_t>(input, 0x1ca) = 1u; // read-only
  file_dialog_detail::fd_field<std::uint8_t>(dialog, 0x125) = 0u;
  file_dialog_detail::fd_field<std::uint8_t>(dialog, 0x126) = 0u;
  file_dialog_detail::set_buttons_00603350(dialog, "Ok", "Cancel");
  return file_dialog_detail::run_file_dialog_common_00604180(
      dir, ext, filename_buf, dialog);
}

// Stock NR2003.exe 00604280: Save/New File dialog with overwrite policy.
std::uint32_t __cdecl show_new_file_dialog_00604280(
    const char *dir, const char *ext, char *filename_buf,
    std::uint8_t allow_overwrite) {
  void *const dialog = *file_window_dialog_00f727c4;
  if (!dialog)
    return 0xabcu;
  file_dialog_detail::set_title_id_00602f80(dialog, 0x3ecu);
  if (void *const input = file_dialog_detail::fd_field<void *>(dialog, 0x11c))
    file_dialog_detail::fd_field<std::uint32_t>(input, 0x1ca) = 0u;
  file_dialog_detail::fd_field<std::uint8_t>(dialog, 0x125) = 1u;
  file_dialog_detail::fd_field<std::uint8_t>(dialog, 0x126) = allow_overwrite;
  file_dialog_detail::set_buttons_00603350(dialog, "Ok", "Cancel");
  return file_dialog_detail::run_file_dialog_common_00604180(
      dir, ext, filename_buf, dialog);
}

// Stock NR2003.exe 00604350 -> 006042E0: Delete File dialog (wufile.win).
std::uint32_t __cdecl show_delete_file_dialog_00604350(const char *dir,
                                                       const char *ext,
                                                       char *filename_buf) {
  void *const dialog = *file_window_dialog_00f727c4;
  if (!dialog)
    return 0xabcu;
  file_dialog_detail::set_title_id_00602f80(dialog, 0x3edu);
  if (void *const input = file_dialog_detail::fd_field<void *>(dialog, 0x11c))
    file_dialog_detail::fd_field<std::uint32_t>(input, 0x1ca) = 1u;
  file_dialog_detail::fd_field<std::uint8_t>(dialog, 0x125) = 0u;
  file_dialog_detail::fd_field<std::uint8_t>(dialog, 0x126) = 0u;
  file_dialog_detail::set_buttons_00603350(dialog, "Delete File", "Done");
  return file_dialog_detail::run_file_dialog_common_00604180(
      dir, ext, filename_buf, dialog);
}

// Stock NR2003.exe 00604370: cancel active modal dialog.
void __cdecl cancel_active_dialog_00604370() {
  if (void *const active = *active_window_dialog_00f727c0) {
    file_dialog_detail::fd_field<std::uint32_t>(active, 0x08) = 0xabfu;
    request_view_exit_0060e930();
  }
}

// Stock NR2003.exe 00604390: query whether a modal dialog is active.
std::uint8_t __cdecl is_dialog_active_00604390() {
  return *active_window_dialog_00f727c0 != nullptr ? 1u : 0u;
}

} // namespace nr2003::menus

namespace nr2003::core {

struct ReferenceResource;
bool __cdecl release_resource_005d3e60(ReferenceResource *);

// Ensure <home>\<subdir> exists and return full directory path.
bool file_dialog_ensure_subdir(const char *subdir, char *out_dir,
                               std::size_t out_cap) {
  if (!out_dir || out_cap == 0u)
    return false;
  const char *const home = file_home_directory_005cfd1a();
  if (home && home[0] != '\0')
    std::snprintf(out_dir, out_cap, "%s\\%s", home, subdir ? subdir : "");
  else
    std::snprintf(out_dir, out_cap, "%s", subdir ? subdir : ".");
  ::CreateDirectoryA(out_dir, nullptr);
  return true;
}

// Stock NR2003.exe 00479D7E / 004B9DC2 / 004E1C8A: prompt user for replay
// filename in <home>\replay\*.rpy via wufile.win.
bool file_dialog_prompt_save_replay(char *out_full_path, std::size_t out_cap,
                                    const char *default_stem) {
  if (!out_full_path || out_cap == 0u)
    return false;
  char dir[MAX_PATH] = {};
  file_dialog_ensure_subdir("replay", dir, sizeof(dir));
  char name_buf[260] = {};
  if (default_stem && default_stem[0] != '\0')
    std::snprintf(name_buf, sizeof(name_buf), "%s", default_stem);
  if (menus::show_save_file_dialog_006040f0(dir, "rpy", name_buf) != 0xabeu)
    return false;
  std::snprintf(out_full_path, out_cap, "%s\\%s", dir, name_buf);
  return true;
}

// Stock NR2003.exe 0056FB70: submit replay save task (slot 0x00C5F500, path 0x00C6F750).
void file_dialog_submit_save_replay_0056fb70(const char *path,
                                             std::uint8_t cut_only) {
  if (!path || path[0] == '\0')
    return;
  if (!task_update_available_005f8da0(arena_cell(0x00c5f500u)))
    return;
  char *const dst = reinterpret_cast<char *>(arena_cell(0x00c6f750u));
  std::memset(dst, 0, 0x100u);
  std::strncpy(dst, path, 0xffu);
  *arena_cell(0x00c6f850u) = cut_only;
  submit_task_update_005f8e20(arena_cell(0x00c5f500u));
}

// Stock NR2003.exe 0045A659 / 0048194A / 004DA2A7 / 004DC227 / 004E1EDE:
// prompt user for HTML export filename in <home>\exports_imports\*.html.
bool file_dialog_prompt_export_html(char *out_full_path, std::size_t out_cap,
                                    const char *default_stem) {
  if (!out_full_path || out_cap == 0u)
    return false;
  char dir[MAX_PATH] = {};
  file_dialog_ensure_subdir("exports_imports", dir, sizeof(dir));
  char name_buf[260] = {};
  if (default_stem && default_stem[0] != '\0')
    std::snprintf(name_buf, sizeof(name_buf), "%s", default_stem);
  if (menus::show_save_file_dialog_006040f0(dir, "html", name_buf) != 0xabeu)
    return false;
  std::snprintf(out_full_path, out_cap, "%s\\%s", dir, name_buf);
  return true;
}

namespace {

// ----------------------------------------------------------------------------
// Opponent Manager TGA Import / Export (stock 0x0049A780..0x0049AD85)
// ----------------------------------------------------------------------------

// Stock NR2003.exe 0049A780 -> 005D4950 -> 005EC3E0: write uncompressed
// 24-bit BGR TGA (top-left origin) from top-down BGRA buffer returned by
// read_texture_pixels_005d4580 (B=[0], G=[1], R=[2], A=[3]).
bool oppmgr_write_tga_0049a780(const char *path, const std::uint8_t *bgra,
                               std::int32_t width, std::int32_t height) {
  if (!path || !bgra || width <= 0 || height <= 0)
    return false;
  std::FILE *fp = std::fopen(path, "wb");
  if (!fp)
    return false;
  std::uint8_t hdr[18] = {};
  hdr[2] = 2u; // uncompressed true-color
  hdr[12] = static_cast<std::uint8_t>(width & 0xff);
  hdr[13] = static_cast<std::uint8_t>((width >> 8) & 0xff);
  hdr[14] = static_cast<std::uint8_t>(height & 0xff);
  hdr[15] = static_cast<std::uint8_t>((height >> 8) & 0xff);
  hdr[16] = 24u; // 24 bpp
  hdr[17] = 0x20u; // top-left origin
  bool ok = (std::fwrite(hdr, 1u, sizeof(hdr), fp) == sizeof(hdr));
  const std::size_t row_bytes = static_cast<std::size_t>(width) * 3u;
  void *raw_row = nullptr;
  if (ok && ::_memAlloc(&raw_row, row_bytes) == 1 && raw_row) {
    auto *const row = static_cast<std::uint8_t *>(raw_row);
    for (std::int32_t y = 0; y < height && ok; ++y) {
      const std::uint8_t *src =
          bgra + static_cast<std::size_t>(y) * static_cast<std::size_t>(width) * 4u;
      for (std::int32_t x = 0; x < width; ++x) {
        row[x * 3 + 0] = src[x * 4 + 0]; // B
        row[x * 3 + 1] = src[x * 4 + 1]; // G
        row[x * 3 + 2] = src[x * 4 + 2]; // R
      }
      ok = (std::fwrite(row, 1u, row_bytes, fp) == row_bytes);
    }
    ::_memFree(raw_row);
  } else {
    ok = false;
  }
  std::fclose(fp);
  return ok;
}

// Stock NR2003.exe 0049A7D0 -> 005D4740 -> 005EC620: read 24/32-bit
// uncompressed or RLE TGA into _memAlloc'd top-down BGRA buffer expected by
// create_foreground_texture_005d4b50 (B=[0], G=[1], R=[2], A=[3]).
bool oppmgr_read_tga_0049a7d0(const char *path, std::uint8_t **out_bgra,
                              std::int32_t *out_w, std::int32_t *out_h) {
  if (!path || !out_bgra || !out_w || !out_h)
    return false;
  *out_bgra = nullptr;
  *out_w = 0;
  *out_h = 0;
  std::FILE *fp = std::fopen(path, "rb");
  if (!fp)
    return false;
  std::uint8_t hdr[18] = {};
  if (std::fread(hdr, 1u, sizeof(hdr), fp) != sizeof(hdr)) {
    std::fclose(fp);
    return false;
  }
  const std::uint8_t id_len = hdr[0];
  const std::uint8_t img_type = hdr[2];
  const std::int32_t w = static_cast<std::int32_t>(hdr[12] | (hdr[13] << 8));
  const std::int32_t h = static_cast<std::int32_t>(hdr[14] | (hdr[15] << 8));
  const std::uint8_t bpp = hdr[16];
  const bool right_origin = (hdr[17] & 0x10u) != 0u;
  const bool top_origin = (hdr[17] & 0x20u) != 0u;

  if ((img_type != 2u && img_type != 10u) || (bpp != 24u && bpp != 32u) ||
      w <= 0 || h <= 0 || w > 4096 || h > 4096) {
    std::fclose(fp);
    return false;
  }
  if (id_len > 0u)
    std::fseek(fp, static_cast<long>(id_len), SEEK_CUR);

  const std::size_t pixel_count =
      static_cast<std::size_t>(w) * static_cast<std::size_t>(h);
  void *raw = nullptr;
  if (::_memAlloc(&raw, pixel_count * 4u) != 1 || !raw) {
    std::fclose(fp);
    return false;
  }
  auto *const dst = static_cast<std::uint8_t *>(raw);
  const std::size_t src_bpp = static_cast<std::size_t>(bpp / 8u);
  bool ok = true;

  auto write_pixel = [&](std::size_t idx, const std::uint8_t *px) {
    const std::int32_t x_raw = static_cast<std::int32_t>(idx % static_cast<std::size_t>(w));
    const std::int32_t y_raw = static_cast<std::int32_t>(idx / static_cast<std::size_t>(w));
    const std::int32_t x = right_origin ? (w - 1 - x_raw) : x_raw;
    const std::int32_t y = top_origin ? y_raw : (h - 1 - y_raw);
    std::uint8_t *out =
        dst + (static_cast<std::size_t>(y) * static_cast<std::size_t>(w) +
               static_cast<std::size_t>(x)) * 4u;
    out[0] = px[0]; // B
    out[1] = px[1]; // G
    out[2] = px[2]; // R
    out[3] = (src_bpp == 4u) ? px[3] : 255u;
  };

  if (img_type == 2u) {
    std::uint8_t px[4] = {};
    for (std::size_t i = 0u; i < pixel_count; ++i) {
      if (std::fread(px, 1u, src_bpp, fp) != src_bpp) {
        ok = false;
        break;
      }
      write_pixel(i, px);
    }
  } else {
    // RLE true-color (type 10)
    std::size_t i = 0u;
    std::uint8_t px[4] = {};
    while (i < pixel_count) {
      const int pkt = std::fgetc(fp);
      if (pkt == EOF) {
        ok = false;
        break;
      }
      const std::size_t run = static_cast<std::size_t>((pkt & 0x7f) + 1);
      if ((pkt & 0x80) != 0) {
        if (std::fread(px, 1u, src_bpp, fp) != src_bpp) {
          ok = false;
          break;
        }
        for (std::size_t k = 0u; k < run && i < pixel_count; ++k, ++i)
          write_pixel(i, px);
      } else {
        for (std::size_t k = 0u; k < run && i < pixel_count; ++k, ++i) {
          if (std::fread(px, 1u, src_bpp, fp) != src_bpp) {
            ok = false;
            break;
          }
          write_pixel(i, px);
        }
        if (!ok)
          break;
      }
    }
  }
  std::fclose(fp);
  if (!ok) {
    ::_memFree(raw);
    return false;
  }
  *out_bgra = dst;
  *out_w = w;
  *out_h = h;
  return true;
}

// Stock NR2003.exe 0049A870 (car paintscheme) / 0049A9E0 (pit crew):
// btnImport handler on oppmgr.win.
void __fastcall oppmgr_btn_import_0049a870(void *, void *) {
  if (oppmgr_state.selected_car_idx < 0)
    return;
  ProfileCar *const car = series_car_0056c9f0(oppmgr_state.selected_car_idx);
  if (!car)
    return;
  char dir[MAX_PATH] = {};
  file_dialog_ensure_subdir("exports_imports", dir, sizeof(dir));
  char name_buf[260] = {};
  if (menus::show_open_file_dialog_006041f0(dir, "tga", name_buf) != 0xabeu)
    return;
  char full_path[MAX_PATH] = {};
  std::snprintf(full_path, sizeof(full_path), "%s\\%s", dir, name_buf);

  std::uint8_t *bgra = nullptr;
  std::int32_t w = 0, h = 0;
  if (!oppmgr_read_tga_0049a7d0(full_path, &bgra, &w, &h) || !bgra) {
    menus::show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
        "Unable to load TGA image file."));
    return;
  }
  void *new_tex = nullptr;
  const std::int32_t ok = menus::create_foreground_texture_005d4b50(
      &new_tex, w, h, w * 4, bgra, 0x3f4ccccdu, 1, 1, 0, 0);
  ::_memFree(bgra);
  if (!ok || !new_tex) {
    menus::show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
        "Unable to convert TGA image to car texture."));
    return;
  }
  const bool is_crew = (oppmgr_state.preview_mode == 1);
  // Stock NR2003.exe 0049A969 (004FEE40) = car paint resource_1a1 (bit 0x10),
  // 0049AADE (004FEEC0) = pit crew resource_1a5 (bit 0x20).
  auto *&slot = is_crew ? car->resource_1a5 : car->resource_1a1;
  if (slot)
    release_resource_005d3e60(slot);
  slot = static_cast<ReferenceResource *>(new_tex);
  car->loaded_mask |= is_crew ? 0x20u : 0x10u;
  if (CarPreview3D *const preview = oppmgr_state.preview) {
    if (preview->paint_tex) {
      com_release(preview->paint_tex);
      preview->paint_tex = nullptr;
    }
    menus::retain_graphics_object_005d3e50(slot);
    void *tex = nullptr;
    if (menus::bind_texture_image_005d39d0(slot, &tex, 1u) && tex)
      preview->paint_tex = tex;
  }
}

// Stock NR2003.exe 0049AB50 (car paintscheme, [0x8CE9C1] = resource_1a1) /
// 0049AC70 (pit crew, [0x8CE9C5] = resource_1a5): btnExport handler on oppmgr.win.
void __fastcall oppmgr_btn_export_0049ab50(void *, void *) {
  if (oppmgr_state.selected_car_idx < 0)
    return;
  ProfileCar *const car = series_car_0056c9f0(oppmgr_state.selected_car_idx);
  if (!car)
    return;
  const bool is_crew = (oppmgr_state.preview_mode == 1);
  const std::uint32_t mask = is_crew ? 0x20u : 0x10u;
  ReferenceResource *tex = is_crew ? car->resource_1a5 : car->resource_1a1;

  // oppmgr_load_car_preview_00499800 loads paint/crew into a temporary ProfileCar
  // and clears it after binding preview->paint_tex, so series car slots are null
  // unless freshly imported. Load on-demand from the .car file when needed.
  ProfileCar temp_car{};
  bool loaded_temp = false;
  if (!tex && car->filename[0] != '\0') {
    const char *const home = file_home_directory_005cfd1a();
    if (enter_series_cars_directory_0056c1e0()) {
      std::memcpy(&temp_car, car, sizeof(ProfileCar));
      temp_car.loaded_mask = 0u;
      temp_car.allocation_199 = nullptr;
      temp_car.resource_19d = nullptr;
      temp_car.resource_1a1 = nullptr;
      temp_car.resource_1a5 = nullptr;
      if (temp_car.load_004fe280(car->filename, mask, 1, 1)) {
        tex = is_crew ? temp_car.resource_1a5 : temp_car.resource_1a1;
        loaded_temp = true;
      } else {
        temp_car.clear_004fe420(mask);
      }
      if (home && home[0] != '\0')
        file_change_directory_005cfd14(home);
    }
  }
  if (!tex) {
    if (loaded_temp)
      temp_car.clear_004fe420(mask);
    menus::show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
        "No paintscheme texture is loaded for the selected car."));
    return;
  }
  char dir[MAX_PATH] = {};
  file_dialog_ensure_subdir("exports_imports", dir, sizeof(dir));
  char name_buf[260] = {};
  if (car->filename[0] != '\0') {
    std::snprintf(name_buf, sizeof(name_buf), "%s", car->filename);
    if (char *dot = std::strchr(name_buf, '.'))
      *dot = '\0';
  }
  if (menus::show_save_file_dialog_006040f0(dir, "tga", name_buf) != 0xabeu) {
    if (loaded_temp)
      temp_car.clear_004fe420(mask);
    return;
  }
  char full_path[MAX_PATH] = {};
  std::snprintf(full_path, sizeof(full_path), "%s\\%s", dir, name_buf);

  std::int32_t w = 0, h = 0;
  menus::read_texture_dimensions_005d4560(tex, &w, &h);
  if (w > 0 && h > 0) {
    void *raw = nullptr;
    if (::_memAlloc(&raw, static_cast<std::size_t>(w) *
                              static_cast<std::size_t>(h) * 4u) == 1 &&
        raw) {
      auto *const bgra = static_cast<std::uint8_t *>(raw);
      if (menus::read_texture_pixels_005d4580(tex, bgra) == 1) {
        if (!oppmgr_write_tga_0049a780(full_path, bgra, w, h)) {
          menus::show_error_dialog_00603f70(reinterpret_cast<const std::uint8_t *>(
              "Unable to write TGA image file."));
        }
      }
      ::_memFree(raw);
    }
  }
  if (loaded_temp)
    temp_car.clear_004fe420(mask);
}
