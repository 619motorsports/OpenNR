#include "../core/scope_exit.h"
#include "../platform/msvc_alias.h"
#include <cfloat>
#include <cstdlib>
#include "application.h"
#include "crt_c_initializers.h"
#include "crt_descriptor_read.h"
#include "crt_error_text.h"
#include "crt_integer_parse.h"
#include "crt_narrow_format_engine.h"
#include "crt_old_small_heap.h"
#include "crt_scan.h"
#include "crt_small_heap.h"
#include "crt_stream_state.h"
#include "crt_strings.h"
#include "physics/rts_native_float_binary.h"
#include "runtime/crt_arguments.h"
#include "runtime/crt_error_messages.h"
#include "task_thread.h"

#include <windows.h>

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <cstring>
#include <intrin.h>
#include <malloc.h>

#undef GetEnvironmentStrings
extern "C" __declspec(dllimport) LPCH WINAPI GetEnvironmentStrings();

extern "C" decltype(&::LeaveCriticalSection)
    server_leave_critical_section_import;
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_server_leave_critical_section_import=__imp__LeaveCriticalSection@4")

namespace nr2003::server {

std::uint32_t crt_os_build_00f9e270;
std::uint32_t crt_os_version_00f9e274;
std::uint32_t crt_os_major_00f9e278;
std::uint32_t crt_os_minor_00f9e27c;
char *crt_command_line_00faed14;
char *crt_environment_block_00f9e260;
std::int32_t crt_argc_00f9e280;
char **crt_argv_00f9e284;
char **crt_environ_00f9e28c;
char *crt_program_name_00f9e29c;
char crt_module_path_00f9e434[MAX_PATH];
std::int32_t crt_environment_mode_00f9e538;
std::int32_t crt_environment_ready_00faed04;
std::int32_t crt_error_mode_00f9e268;
std::int32_t crt_console_error_mode_0075bc94 = 2;
void(__cdecl *crt_error_report_hook_00f9e53c)();
std::int32_t crt_multibyte_initialized_00faed08;
volatile LCID crt_ctype_locale_00f9e418;
UINT crt_locale_codepage_00f9e428;
std::int32_t crt_locale_map_api_00f9e430;
std::int32_t crt_multibyte_system_page_00f9e5c0;
std::int32_t crt_locale_type_api_00f9e5c8;
UINT crt_multibyte_codepage_00fad970;
std::uint16_t crt_multibyte_full_width_00fad980[6];
std::int32_t crt_multibyte_enabled_00fad98c;
std::uint8_t crt_multibyte_case_00fad9a0[256];
alignas(4) std::uint8_t crt_multibyte_type_00fadaa0[257];
LCID crt_multibyte_locale_00fadba4;
std::uint32_t crt_seh_notification_0075bf80[4]{0x19930520u, 0, 0, 0};

ApplicationState application_state_00f6d938;
std::int32_t show_mode_0075456c = 1;

// 005F4BC0.
HWND __cdecl main_window_005f4bc0() {
  return application_state_00f6d938.window;
}

// 005F4BD0.
HINSTANCE __cdecl application_instance_005f4bd0() {
  return application_state_00f6d938.instance;
}

// Server 005F4C30. Its 006C4610 copy is byte-identical to Main 006C4B00.
void __cdecl request_launch_005f4c30(const char *path, const char *arguments,
                                     std::int32_t mode) {
  if (!path || path[0] == '\0')
    return;
  const char *name = path;
  for (const char *p = path; *p != '\0'; ++p) {
    if (*p == '\\' || *p == '/')
      name = p + 1;
  }
  constexpr char prefix[] = "sierraup";
  bool is_sierraup = true;
  for (std::size_t i = 0; i < sizeof(prefix) - 1; ++i) {
    const char ch = name[i];
    const char lower =
        (ch >= 'A' && ch <= 'Z') ? static_cast<char>(ch - 'A' + 'a') : ch;
    if (lower != prefix[i]) {
      is_sierraup = false;
      break;
    }
  }
  if (is_sierraup)
    return;
  auto &state = application_state_00f6d938;
  core::copy_n_006c4b00(state.launch_path, path, 0x104);
  state.launch_path[0x104] = '\0';
  if (mode == 1) {
    state.shell_launch = mode;
    state.launch_arguments[0] = '\0';
  } else {
    core::copy_n_006c4b00(state.launch_arguments, arguments, 0x104);
    state.shell_launch = mode;
    state.launch_arguments[0x104] = '\0';
  }
}

void __cdecl crt_immediate_exit_006c75e0(std::int32_t);

void __cdecl crt_initialize_multibyte_006d5ec9();
std::int32_t __cdecl crt_is_lead_byte_006d704e(std::uint32_t);
void __cdecl crt_error_banner_006d0b3a();
void __cdecl crt_error_write_006d0b73(std::int32_t);

// Heap, thread, and process initialization have their own Server owners.
using CrtCallback = void(__cdecl *)();
using CrtExitCallback = void(__cdecl *)(std::int32_t);

void *__cdecl crt_allocate_006c634a(std::uint32_t);
void __cdecl crt_free_006c6261(void *);
void *__cdecl crt_callocate_006d25a2(std::uint32_t, std::uint32_t);
std::int32_t __cdecl crt_strtol_006c6b3b(const char *, char **, std::int32_t);
void __cdecl crt_initialize_float_006c4972();

HANDLE crt_heap_handle_00fadbc8;
std::int32_t crt_heap_mode_00fadbcc;
std::int32_t crt_new_handler_mode_00f9e544;
std::int32_t(__cdecl *crt_new_handler_00f9e548)(std::uint32_t);

using core::CrtSmallHeader;
CrtSmallHeader *crt_small_headers_00fadbc0;
CrtSmallHeader *crt_small_cursor_00fadbb0;
CrtSmallHeader *crt_small_deferred_00fadbb8;
std::uint32_t crt_small_count_00fadbbc;
std::uint32_t crt_small_capacity_00fadba8;
std::uint32_t crt_small_threshold_00fadbc4;
std::uint32_t crt_small_deferred_group_00fadbac;
const core::CrtSmallHeapState server_small_heap{
    crt_heap_handle_00fadbc8,          crt_small_capacity_00fadba8,
    crt_small_deferred_group_00fadbac, crt_small_cursor_00fadbb0,
    crt_small_deferred_00fadbb8,       crt_small_count_00fadbbc,
    crt_small_headers_00fadbc0};

struct CrtOldSmallPage {
  std::int32_t free_units;
  std::uint32_t largest_free;
};
struct CrtOldSmallRegion {
  CrtOldSmallRegion *next;
  CrtOldSmallRegion *previous;
  CrtOldSmallPage *current_page;
  CrtOldSmallPage *commit_page;
  std::uintptr_t reservation;
  std::uintptr_t end;
  CrtOldSmallPage pages[0x400];
  std::uint32_t trailing[2];
};
NR_ASSERT_LAYOUT_32((offsetof(CrtOldSmallRegion, pages) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(CrtOldSmallRegion) == 0x2020), "");
CrtOldSmallRegion crt_old_small_head_0075cb88{
    &crt_old_small_head_0075cb88,
    &crt_old_small_head_0075cb88,
    &crt_old_small_head_0075cb88.pages[0],
    &crt_old_small_head_0075cb88.pages[0],
    0xffffffffu,
    0xffffffffu,
    {{240, 241}},
    {}};
CrtOldSmallRegion *crt_old_small_cursor_0075eba8 = &crt_old_small_head_0075cb88;
std::uint32_t crt_old_small_threshold_0075ebac = 0x1e0;
std::uint32_t crt_old_empty_pages_00f9e540;

DWORD crt_tls_index_0075c7bc = TLS_OUT_OF_INDEXES;

struct CrtExceptionAction {
  DWORD exception;
  std::int32_t signal;
  std::uintptr_t action;
};
NR_ASSERT_LAYOUT_32((sizeof(CrtExceptionAction) == 0x0c), "");
CrtExceptionAction crt_exception_actions_0075ca48[]{
    {0xc0000005u, 11, 0}, {0xc000001du, 4, 0}, {0xc0000096u, 4, 0},
    {0xc000008du, 8, 0},  {0xc000008eu, 8, 0}, {0xc000008fu, 8, 0},
    {0xc0000090u, 8, 0},  {0xc0000091u, 8, 0}, {0xc0000092u, 8, 0},
    {0xc0000093u, 8, 0}};
struct CrtThreadState {
  DWORD id;
  std::uint32_t handle;
  std::int32_t error_number;
  DWORD dos_error;
  std::uint32_t reserved_10;
  std::uint32_t random_seed;
  std::uint8_t fields_18[0x38];
  CrtExceptionAction *exception_actions;
  EXCEPTION_POINTERS *exception_info;
  std::int32_t floating_reason;
  std::uint32_t reserved_5c;
  CrtCallback terminate_handler;
  std::uint8_t fields_64[0x10];
};
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadState, error_number) == 8 &&
              offsetof(CrtThreadState, dos_error) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadState, random_seed) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadState, exception_actions) == 0x50), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadState, exception_info) == 0x54), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadState, floating_reason) == 0x58), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadState, terminate_handler) == 0x60), "");
NR_ASSERT_LAYOUT_32((sizeof(CrtThreadState) == 0x74), "");

CRITICAL_SECTION crt_lock_one_00f9e3b0;
CRITICAL_SECTION crt_lock_nine_00f9e3e0;
CRITICAL_SECTION crt_lock_exit_00f9e3f8;
CRITICAL_SECTION crt_lock_table_00f9e3c8;
CRITICAL_SECTION *crt_locks_0075c820[48]{nullptr, &crt_lock_one_00f9e3b0,
                                         nullptr, nullptr,
                                         nullptr, nullptr,
                                         nullptr, nullptr,
                                         nullptr, &crt_lock_nine_00f9e3e0,
                                         nullptr, nullptr,
                                         nullptr, &crt_lock_exit_00f9e3f8,
                                         nullptr, nullptr,
                                         nullptr, &crt_lock_table_00f9e3c8};
NR_ASSERT_LAYOUT_32((sizeof(CRITICAL_SECTION) == 0x18), "");

CrtCallback crt_optional_initializer_0075bc08 = crt_initialize_float_006c4972;
CrtExitCallback crt_error_exit_0075bc90 = crt_immediate_exit_006c75e0;
CrtCallback *crt_exit_next_00faed0c;
CrtCallback *crt_exit_functions_00faed10;
std::uint8_t crt_exit_returns_00f9e2a4;
std::int32_t crt_exit_started_00f9e2a8;
std::int32_t crt_exit_finished_00f9e2ac;
volatile std::uint32_t crt_stream_buffer_requests_00f9e2b0;
std::uint8_t *crt_temporary_stream_buffers_00f9e54c[2];
FILETIME crt_start_time_00f9e2e8;
LPTOP_LEVEL_EXCEPTION_FILTER crt_previous_filter_00f9e554;
using CrtSignalHandler = void(__cdecl *)(std::int32_t);
CrtSignalHandler volatile crt_abort_signal_00f9e5f0;
std::intptr_t crt_console_input_0075fb94 = -2;
std::intptr_t crt_console_output_0075fb98 = -2;

struct CrtDescriptor {
  HANDLE volatile handle;
  volatile std::uint8_t flags;
  std::uint8_t pipe_lookahead;
  std::uint8_t padding[2];
  volatile std::int32_t lock_initialized;
  CRITICAL_SECTION lock;
};
NR_ASSERT_LAYOUT_32((offsetof(CrtDescriptor, flags) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtDescriptor, pipe_lookahead) == 5), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtDescriptor, lock_initialized) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtDescriptor, lock) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(CrtDescriptor) == 0x24), "");

CrtDescriptor *volatile crt_descriptor_blocks_00fadbe0[64];
volatile std::int32_t crt_descriptor_count_00fadce0;

using core::CrtStream;
std::uint8_t crt_stdin_buffer_00fadd00[4096];
CrtStream crt_static_streams_0075bd00[20]{
    {crt_stdin_buffer_00fadd00,
     0,
     crt_stdin_buffer_00fadd00,
     0x101,
     0,
     {0, 0, 0, 0, 0, 0x10, 0, 0, 0, 0, 0, 0}},
    {nullptr, 0, nullptr, 2, 1, {}},
    {nullptr, 0, nullptr, 2, 2, {}}};
CrtStream **volatile crt_stream_table_00fadcf4;
volatile std::int32_t crt_stream_count_00faed00;

namespace {

// 006C6218 uses the Server's quick-exit cell, unlike the entry's early fatal
// path.
void crt_runtime_fatal_006c6218(std::int32_t code) {
  if (static_cast<const volatile std::int32_t &>(crt_error_mode_00f9e268) ==
      1) {
    crt_error_banner_006d0b3a();
  }
  crt_error_write_006d0b73(code);
  static_cast<CrtExitCallback volatile &>(crt_error_exit_0075bc90)(255);
}

void uppercase_ascii(char *text) {
  for (; *text; ++text) {
    if (*text >= 'a' && *text <= 'z')
      *text -= 'a' - 'A';
  }
}

// 006C4AF0 compares the 22-byte prefix.
bool is_global_heap_rule(const char *text) {
  constexpr char prefix[] = "__GLOBAL_HEAP_SELECTED";
  for (auto byte = prefix; *byte; ++byte, ++text) {
    if (*text != *byte)
      return false;
  }
  return true;
}

// 006D08C0 reads the two linker version bytes from the process image's PE
// header.
void image_linker_version_006d08c0(std::uint32_t *version) {
  *version = 0;
  const auto *image =
      reinterpret_cast<const std::uint8_t *>(GetModuleHandleA(nullptr));
  const auto *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(image);
  if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew == 0)
    return;
  const auto header = image + static_cast<std::uint32_t>(dos->e_lfanew);
  auto *const bytes = reinterpret_cast<std::uint8_t *>(version);
  bytes[0] = header[0x1a];
  bytes[1] = header[0x1b];
}

std::int32_t select_heap_006d08ed() {
  OSVERSIONINFOA os;
  os.dwOSVersionInfoSize = sizeof(os);
#pragma warning(suppress : 4996) // Keep the native GetVersionExA import.
  if (GetVersionExA(&os) && os.dwPlatformId == VER_PLATFORM_WIN32_NT &&
      os.dwMajorVersion >= 5) {
    return 1;
  }

  char overrides[0x1090];
  if (GetEnvironmentVariableA("__MSVCRT_HEAP_SELECT", overrides,
                              sizeof(overrides))) {
    uppercase_ascii(overrides);
    const char *rule = overrides;
    if (!is_global_heap_rule(rule)) {
      char module[MAX_PATH];
      GetModuleFileNameA(nullptr, module, sizeof(module));
      uppercase_ascii(module);
      rule = find_string_006c5420(overrides, module); // Server 006D09D6.
    }
    if (rule) {
      while (*rule && *rule != ',')
        ++rule;
      if (*rule == ',') {
        auto *const value = const_cast<char *>(rule + 1);
        for (auto *end = value; *end; ++end) {
          if (*end == ';') {
            *end = '\0';
            break;
          }
        }
        const auto mode = crt_strtol_006c6b3b(value, nullptr, 10);
        if (mode >= 1 && mode <= 3)
          return mode;
      }
    }
  }
  std::uint32_t linker_version;
  image_linker_version_006d08c0(&linker_version);
  return (linker_version & 0xffu) < 6 ? 2 : 3;
}

std::int32_t initialize_small_heap_006d0dc9(std::uint32_t threshold) {
  auto *const headers = static_cast<CrtSmallHeader *>(
      HeapAlloc(crt_heap_handle_00fadbc8, 0, 0x140));
  crt_small_headers_00fadbc0 = headers;
  if (!headers)
    return 0;
  crt_small_deferred_00fadbb8 = nullptr;
  crt_small_count_00fadbbc = 0;
  crt_small_cursor_00fadbb0 = headers;
  crt_small_threshold_00fadbc4 = threshold;
  crt_small_capacity_00fadba8 = 16;
  return 1;
}

// 006D5850 expands the byte before filling aligned dwords.
void *__cdecl crt_fill_006d5850(void *storage, std::int32_t value,
                                std::uint32_t size) {
  auto *cursor = static_cast<unsigned char *>(storage);
  const auto byte = static_cast<unsigned char>(value);
  if (size >= 4) {
    while (reinterpret_cast<std::uintptr_t>(cursor) & 3u) {
      *cursor++ = byte;
      --size;
    }
    const auto words = size >> 2;
    __stosd(reinterpret_cast<unsigned long *>(cursor), 0x01010101u * byte,
            words);
    cursor += words * 4;
    size &= 3;
  }
  __stosb(cursor, byte, size);
  return storage;
}

CrtOldSmallRegion *create_old_small_region_006d1d32() {
  auto *const head = &crt_old_small_head_0075cb88;
  auto *region = head;
  if (head->reservation != 0xffffffffu) {
    region = static_cast<CrtOldSmallRegion *>(
        HeapAlloc(crt_heap_handle_00fadbc8, 0, 0x2020));
    if (!region)
      return nullptr;
  }

  constexpr std::uint32_t reserved_size = 0x400000;
  constexpr std::uint32_t committed_size = 0x10000;
  auto *const reservation =
      VirtualAlloc(nullptr, reserved_size, MEM_RESERVE, PAGE_READWRITE);
  if (reservation) {
    if (VirtualAlloc(reservation, committed_size, MEM_COMMIT, PAGE_READWRITE)) {
      if (region == head) {
        if (!head->next)
          head->next = head;
        if (!head->previous)
          head->previous = head;
      } else {
        region->next = head;
        region->previous = head->previous;
        head->previous = region;
        region->previous->next = region;
      }
      const auto base = reinterpret_cast<std::uintptr_t>(reservation);
      region->end = base + reserved_size;
      region->commit_page = &region->pages[16];
      region->reservation = base;
      region->current_page = &region->pages[0];
      for (std::uint32_t i = 0; i < 0x400; ++i) {
        region->pages[i] = {i < 16 ? 240 : -1, 241};
      }
      crt_fill_006d5850(reservation, 0, committed_size);
      for (auto page = base; page < region->reservation + committed_size;
           page += 0x1000) {
        *reinterpret_cast<std::uint8_t *>(page + 0xf8) = 0xff;
        *reinterpret_cast<std::uint32_t *>(page) = page + 8;
        *reinterpret_cast<std::uint32_t *>(page + 4) = 240;
      }
      return region;
    }
    VirtualFree(reservation, 0, MEM_RELEASE);
  }
  if (region != head)
    HeapFree(crt_heap_handle_00fadbc8, 0, region);
  return nullptr;
}

} // namespace

// Server 006C45D0.
void __cdecl pure_call_006c45d0() { crt_runtime_fatal_006c6218(0x19); }

// 006D0A35 publishes the Win32 heap, then the selected small-block heap mode.
__declspec(noinline) std::int32_t __cdecl
crt_initialize_heap_006d0a35(std::int32_t serialize) {
  const auto heap =
      HeapCreate(serialize == 0 ? HEAP_NO_SERIALIZE : 0, 0x1000, 0);
  crt_heap_handle_00fadbc8 = heap;
  if (!heap)
    return 0;
  const auto mode = select_heap_006d08ed();
  crt_heap_mode_00fadbcc = mode;
  if ((mode == 3 && !initialize_small_heap_006d0dc9(0x3f8)) ||
      (mode == 2 && !create_old_small_region_006d1d32())) {
    HeapDestroy(crt_heap_handle_00fadbc8);
    return 0;
  }
  return 1;
}

void __cdecl crt_unlock_006cfda7(std::int32_t index) {
  LeaveCriticalSection(crt_locks_0075c820[index]);
}

void __cdecl crt_lock_006cfd46(std::int32_t index) {
  auto &slot =
      static_cast<CRITICAL_SECTION *volatile &>(crt_locks_0075c820[index]);
  if (!slot) {
    auto *const fresh =
        static_cast<CRITICAL_SECTION *>(crt_allocate_006c634a(sizeof(CRITICAL_SECTION)));
    if (!fresh)
      crt_runtime_fatal_006c6218(17);
    crt_lock_006cfd46(17);
    if (!slot) {
      InitializeCriticalSection(fresh);
      slot = fresh;
    } else {
      crt_free_006c6261(fresh);
    }
    crt_unlock_006cfda7(17);
  }
  EnterCriticalSection(slot);
}

void *__cdecl allocate_small_006d1165(std::uint32_t bytes) {
  return core::allocate_small_block(server_small_heap, bytes);
}
void __cdecl free_small_006d0e3c(CrtSmallHeader *header, void *allocation) {
  core::free_small_block(server_small_heap, header, allocation);
}
// 006D202A and 006D2232 use the same scans as Main, with private Server state.
void *__cdecl allocate_old_small_006d202a(volatile std::uint32_t units) {
  return legacy_crt::allocate_old_small_pages(
      units, crt_old_small_head_0075cb88, crt_old_small_cursor_0075eba8,
      create_old_small_region_006d1d32, [](void *page, std::uint32_t bytes) {
        crt_fill_006d5850(page, 0, bytes);
      });
}

// 006D0E11. Each small-block reservation is one MiB.
CrtSmallHeader *__cdecl find_small_006d0e11(const void *allocation) {
  const auto base =
      reinterpret_cast<std::uintptr_t>(crt_small_headers_00fadbc0);
  const auto end = base + crt_small_count_00fadbbc * sizeof(CrtSmallHeader);
  for (auto cursor = base; cursor < end; cursor += sizeof(CrtSmallHeader)) {
    auto *header = reinterpret_cast<CrtSmallHeader *>(cursor);
    if (reinterpret_cast<std::uintptr_t>(allocation) -
            reinterpret_cast<std::uintptr_t>(header->reservation) <
        0x100000u)
      return header;
  }
  return nullptr;
}

// 006D1F8E. Only the aligned payload in each old page has a bitmap cell.
std::uint8_t *__cdecl
find_old_small_006d1f8e(const void *allocation,
                        CrtOldSmallRegion **volatile region_out,
                        void **volatile page_out) {
  const auto value = reinterpret_cast<std::uintptr_t>(allocation);
  auto *const head = &crt_old_small_head_0075cb88;
  auto *region = head;
  do {
    const auto *fields =
        static_cast<const volatile CrtOldSmallRegion *>(region);
    if (value > fields->reservation && value < fields->end) {
      if ((value & 15u) || (value & 0xfffu) < 0x100u)
        return nullptr;
      *static_cast<CrtOldSmallRegion *volatile *>(region_out) = region;
      const auto page = value & ~0xfffu;
      *static_cast<void *volatile *>(page_out) = reinterpret_cast<void *>(page);
      return reinterpret_cast<std::uint8_t *>(page + 8 +
                                              ((value - page - 0x100) / 16));
    }
    region = fields->next;
  } while (region != head);
  return nullptr;
}

// 006D1E76. Keep the fixed head storage after releasing its reservation.
void __cdecl release_old_small_region_006d1e76(CrtOldSmallRegion *region) {
  VirtualFree(reinterpret_cast<void *>(region->reservation), 0, MEM_RELEASE);
  if (crt_old_small_cursor_0075eba8 == region)
    crt_old_small_cursor_0075eba8 = region->previous;
  if (region == &crt_old_small_head_0075cb88) {
    region->reservation = 0xffffffffu;
  } else {
    region->previous->next = region->next;
    region->next->previous = region->previous;
    HeapFree(crt_heap_handle_00fadbc8, 0, region);
  }
}

// 006D1ECC. Trim empty pages from the tail toward the head.
void __cdecl trim_old_small_006d1ecc(std::int32_t budget) {
  auto *region = crt_old_small_head_0075cb88.previous;
  do {
    bool trimmed = false;
    if (region->reservation != 0xffffffffu) {
      for (int i = 0x3ff; i >= 0; --i) {
        auto &info = region->pages[i];
        if (info.free_units != 240 ||
            !VirtualFree(
                reinterpret_cast<void *>(region->reservation + i * 0x1000),
                0x1000, MEM_DECOMMIT))
          continue;
        info.free_units = -1;
        --crt_old_empty_pages_00f9e540;
        if (!region->commit_page || region->commit_page > &info)
          region->commit_page = &info;
        trimmed = true;
        if (--budget == 0)
          break;
      }
    }
    auto *previous = region->previous;
    if (trimmed) {
      unsigned i = 0;
      while (i < 0x400 && region->pages[i].free_units == -1)
        ++i;
      if (i == 0x400)
        release_old_small_region_006d1e76(region);
    }
    region = previous;
  } while (region != crt_old_small_head_0075cb88.previous && budget > 0);
}

// 006D1FE5. Clear the live byte and then check whether its page is now empty.
void __cdecl free_old_small_006d1fe5(CrtOldSmallRegion *region,
                                     const void *page,
                                     volatile std::uint8_t *cell) {
  const auto index =
      static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(page) -
                                region->reservation) >>
      12;
  auto &info = static_cast<volatile CrtOldSmallRegion *>(region)->pages[index];
  info.free_units += *cell;
  (void)*cell;
  *cell = 0;
  const bool empty = info.free_units == 240;
  info.largest_free = 241;
  if (empty && ++crt_old_empty_pages_00f9e540 == 32)
    trim_old_small_006d1ecc(16);
}

// 006C6261. Leave lock 9 even when a small-block engine raises an exception.
void __cdecl crt_free_006c6261(void *allocation) {
  if (!allocation)
    return;
  const auto mode = crt_heap_mode_00fadbcc;
  if (mode == 3) {
    CrtSmallHeader *owner = nullptr;
    crt_lock_006cfd46(9);
    {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() {
      crt_unlock_006cfda7(9);
    });
      owner = find_small_006d0e11(allocation);
      if (owner)
        free_small_006d0e3c(owner, allocation);
    }
    if (owner)
      return;
  } else if (mode == 2) {
    CrtOldSmallRegion *region;
    void *page;
    std::uint8_t *cell = nullptr;
    crt_lock_006cfd46(9);
    {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() {
      crt_unlock_006cfda7(9);
    });
      cell = find_old_small_006d1f8e(allocation, &region, &page);
      if (cell)
        free_old_small_006d1fe5(region, page, cell);
    }
    if (cell)
      return;
  }
  HeapFree(crt_heap_handle_00fadbc8, 0, allocation);
}

namespace {
constexpr std::uint32_t max_heap_request = 0xffffffe0;
std::uint32_t round_heap_bytes(std::uint32_t size) {
  return size ? (size + 15) & ~15u : 16;
}

void *allocate_small_locked(std::uint32_t size) {
  void *allocation = nullptr;
  crt_lock_006cfd46(9);
  {
    auto _nr_finally_2 = ::nr::make_scope_exit([&]() {
    crt_unlock_006cfda7(9);
  });
    allocation = allocate_small_006d1165(size);
  }
  return allocation;
}

void *allocate_old_small_locked(std::uint32_t rounded) {
  void *allocation = nullptr;
  crt_lock_006cfd46(9);
  {
    auto _nr_finally_3 = ::nr::make_scope_exit([&]() {
    crt_unlock_006cfda7(9);
  });
    allocation = allocate_old_small_006d202a(rounded >> 4);
  }
  return allocation;
}

std::uint32_t volatile &small_tag(std::uintptr_t address) {
  return *reinterpret_cast<std::uint32_t volatile *>(address);
}

// 006D161A. Resize inside a mode-3 group without moving the payload.
bool resize_small_006d161a(CrtSmallHeader &header, void *allocation,
                           std::uint32_t size) {
  const auto payload = reinterpret_cast<std::uintptr_t>(allocation);
  const auto block = payload - 4;
  const auto used = small_tag(block) - 1;
  const auto wanted = (size + 23) & ~15u;
  const auto next = block + used;
  const auto next_tag = small_tag(next);
  if (wanted == used)
    return true;
  const bool next_free = (next_tag & 1u) == 0;
  if (wanted > used && (!next_free || wanted > used + next_tag))
    return false;

  const auto group =
      (payload - reinterpret_cast<std::uintptr_t>(header.reservation)) >> 15;
  auto &region = *header.region;
  const auto bin_for = [](std::uint32_t bytes) {
    const auto bin = (bytes >> 4) - 1;
    return bin < 63u ? bin : 63u;
  };
  const auto next_link = [](std::uintptr_t node)->std::uintptr_t volatile & {
    return *reinterpret_cast<std::uintptr_t volatile *>(node + 4);
  };
  const auto previous_link =
      [](std::uintptr_t node)->std::uintptr_t volatile & {
    return *reinterpret_cast<std::uintptr_t volatile *>(node + 8);
  };
  const auto group_mask = [&](std::uint32_t bin) -> std::uint32_t & {
    return bin < 32u ? region.first_masks[group] : region.second_masks[group];
  };
  const auto region_mask = [&](std::uint32_t bin) -> std::uint32_t & {
    return bin < 32u ? header.first_bins : header.second_bins;
  };
  if (wanted < used) {
    small_tag(block) = wanted + 1;
    small_tag(block + wanted - 4) = wanted + 1;
  }
  if (next_free) {
    const auto bin = bin_for(next_tag);
    if (next_link(next) == previous_link(next)) {
      const auto bit = 0x80000000u >> (bin & 31u);
      group_mask(bin) &= ~bit;
      if (--region.bin_group_counts[bin] == 0)
        region_mask(bin) &= ~bit;
    }
    next_link(previous_link(next)) = next_link(next);
    previous_link(next_link(next)) = previous_link(next);
  }
  const auto remainder = used + (next_free ? next_tag : 0u) - wanted;
  if (remainder) {
    const auto tail = block + wanted;
    const auto bin = bin_for(remainder);
    const auto head =
        reinterpret_cast<std::uintptr_t>(&region.groups[group].bins[bin]) - 4;
    next_link(tail) = next_link(head);
    previous_link(tail) = head;
    next_link(head) = tail;
    previous_link(next_link(tail)) = tail;
    if (next_link(tail) == previous_link(tail)) {
      const auto bit = 0x80000000u >> (bin & 31u);
      if (region.bin_group_counts[bin]++ == 0)
        region_mask(bin) |= bit;
      group_mask(bin) |= bit;
    }
    small_tag(tail) = remainder;
    small_tag(tail + remainder - 4) = remainder;
  }
  if (wanted > used) {
    small_tag(block) = wanted + 1;
    small_tag(block + wanted - 4) = wanted + 1;
  }
  return true;
}

// 006D2356. The old heap reports equal sizes as a failed in-place resize.
bool resize_old_small_006d2356(CrtOldSmallRegion &region, void *page_base,
                               std::uint8_t *cell, std::uint32_t units) {
  const auto page = reinterpret_cast<std::uintptr_t>(page_base);
  const auto index = static_cast<std::int32_t>(page - region.reservation) >> 12;
  auto &info = region.pages[index];
  const std::uint32_t old_units = *cell;
  if (old_units > units) {
    *cell = static_cast<std::uint8_t>(units);
    info.free_units += static_cast<std::int32_t>(old_units - units);
    info.largest_free = 241;
    return true;
  }
  if (old_units == units)
    return false;

  auto *const end = cell + units;
  auto *const limit = reinterpret_cast<std::uint8_t *>(page + 0xf8);
  if (end > limit)
    return false;
  auto *scan = cell + old_units;
  while (scan < end && *scan == 0)
    ++scan;
  if (scan != end)
    return false;
  *cell = static_cast<std::uint8_t>(units);
  auto &cursor = *reinterpret_cast<std::uint8_t **>(page);
  auto &run = *reinterpret_cast<std::uint32_t *>(page + 4);
  if (cell <= cursor && cursor < end) {
    if (end < limit) {
      cursor = end;
      while (*scan == 0)
        ++scan;
      run = static_cast<std::uint32_t>(scan - end);
    } else {
      run = 0;
      cursor = reinterpret_cast<std::uint8_t *>(page + 8);
    }
  }
  info.free_units -= static_cast<std::int32_t>(units - old_units);
  return true;
}
} // namespace

// 006D2587, 006C6388. Small and Win32 heaps use different size packets.
int __cdecl crt_call_new_handler_006d2587(std::uint32_t size) {
  const auto handler = crt_new_handler_00f9e548;
  return handler && handler(size);
}

void *__cdecl crt_heap_allocate_006c6388(std::uint32_t size) {
  const auto mode = crt_heap_mode_00fadbcc;
  if (mode == 3 && size <= crt_small_threshold_00fadbc4) {
    if (auto *allocation = allocate_small_locked(size))
      return allocation;
  }
  const auto rounded = round_heap_bytes(size);
  if (mode == 2 && rounded <= crt_old_small_threshold_0075ebac) {
    if (auto *allocation = allocate_old_small_locked(rounded))
      return allocation;
  }
  return HeapAlloc(crt_heap_handle_00fadbc8, 0, rounded);
}

void *__cdecl crt_allocate_with_handler_006c635c(std::uint32_t size,
                                                 std::int32_t enabled) {
  if (size > max_heap_request)
    return nullptr;
  do {
    if (auto *allocation = crt_heap_allocate_006c6388(size))
      return allocation;
  } while (enabled && crt_call_new_handler_006d2587(size));
  return nullptr;
}

void *__cdecl crt_allocate_006c634a(std::uint32_t size) {
  return crt_allocate_with_handler_006c635c(size,
                                            crt_new_handler_mode_00f9e544);
}

// 006D25A2. Multiply in a DWORD, then use the native zeroing width for each
// heap.
void *__cdecl crt_callocate_006d25a2(std::uint32_t count, std::uint32_t size) {
  const auto bytes = count * size;
  const auto rounded =
      bytes > max_heap_request ? bytes : round_heap_bytes(bytes);
  do {
    if (rounded <= max_heap_request) {
      const auto mode = crt_heap_mode_00fadbcc;
      if (mode == 3 && bytes <= crt_small_threshold_00fadbc4) {
        if (auto *allocation = allocate_small_locked(bytes))
          return crt_fill_006d5850(allocation, 0, bytes);
      } else if (mode == 2 && rounded <= crt_old_small_threshold_0075ebac) {
        if (auto *allocation = allocate_old_small_locked(rounded))
          return crt_fill_006d5850(allocation, 0, rounded);
      }
      if (auto *allocation =
              HeapAlloc(crt_heap_handle_00fadbc8, HEAP_ZERO_MEMORY, rounded))
        return allocation;
    }
  } while (crt_new_handler_mode_00f9e544 &&
           crt_call_new_handler_006d2587(rounded));
  return nullptr;
}

// 006CBECE. HeapSize's failure value passes through unchanged.
std::uint32_t __cdecl crt_heap_size_006cbece(void *allocation) {
  const auto mode = crt_heap_mode_00fadbcc;
  if (mode == 3) {
    crt_lock_006cfd46(9);
    {
    auto _nr_finally_4 = ::nr::make_scope_exit([&]() {
      crt_unlock_006cfda7(9);
    });
      if (find_small_006d0e11(allocation)) {
        return small_tag(reinterpret_cast<std::uintptr_t>(allocation) - 4) - 9;
      }
    }
  } else if (mode == 2) {
    CrtOldSmallRegion *region;
    void *page;
    crt_lock_006cfd46(9);
    {
    auto _nr_finally_5 = ::nr::make_scope_exit([&]() {
      crt_unlock_006cfda7(9);
    });
      if (auto *cell = find_old_small_006d1f8e(allocation, &region, &page)) {
        return static_cast<std::uint32_t>(*cell) << 4;
      }
    }
  }
  return static_cast<std::uint32_t>(
      HeapSize(crt_heap_handle_00fadbc8, 0, allocation));
}

// 006CBB9F. Keep the old allocation on failure and retry outside lock 9.
void *__cdecl crt_reallocate_006cbb9f(void *allocation, std::uint32_t size) {
  if (!allocation)
    return crt_allocate_006c634a(size);
  if (!size) {
    crt_free_006c6261(allocation);
    return nullptr;
  }

  const auto mode = crt_heap_mode_00fadbcc;
  if (mode == 2 && size <= max_heap_request)
    size = round_heap_bytes(size);
  do {
    void *output = nullptr;
    if (size <= max_heap_request) {
      if (mode == 3) {
        CrtSmallHeader *owner = nullptr;
        crt_lock_006cfd46(9);
        {
    auto _nr_finally_6 = ::nr::make_scope_exit([&]() {
          crt_unlock_006cfda7(9);
        });
          owner = find_small_006d0e11(allocation);
          if (owner) {
            if (size <= crt_small_threshold_00fadbc4) {
              if (resize_small_006d161a(*owner, allocation, size))
                return allocation;
              output = allocate_small_006d1165(size);
              if (output) {
                // Allocation can move the header array.
                const auto old_span =
                    small_tag(reinterpret_cast<std::uintptr_t>(allocation) -
                              4) -
                    1;
                std::memcpy(output, allocation,
                            size < old_span ? size : old_span);
                owner = find_small_006d0e11(allocation);
                free_small_006d0e3c(owner, allocation);
              }
            }
            if (!output) {
              size = round_heap_bytes(size);
              output = HeapAlloc(crt_heap_handle_00fadbc8, 0, size);
              if (output) {
                const auto old_span =
                    small_tag(reinterpret_cast<std::uintptr_t>(allocation) -
                              4) -
                    1;
                std::memcpy(output, allocation,
                            size < old_span ? size : old_span);
                free_small_006d0e3c(owner, allocation);
              }
            }
          }
        }
        if (!owner) {
          size = round_heap_bytes(size);
          output = HeapReAlloc(crt_heap_handle_00fadbc8, 0, allocation, size);
        }
      } else if (mode == 2) {
        CrtOldSmallRegion *region;
        void *page;
        crt_lock_006cfd46(9);
        {
    auto _nr_finally_7 = ::nr::make_scope_exit([&]() {
          crt_unlock_006cfda7(9);
        });
          if (auto *cell =
                  find_old_small_006d1f8e(allocation, &region, &page)) {
            if (size < crt_old_small_threshold_0075ebac) {
              if (resize_old_small_006d2356(*region, page, cell, size >> 4))
                return allocation;
              output = allocate_old_small_006d202a(size >> 4);
            }
            if (!output)
              output = HeapAlloc(crt_heap_handle_00fadbc8, 0, size);
            if (output) {
              const auto old_span = static_cast<std::uint32_t>(*cell) << 4;
              std::memcpy(output, allocation,
                          size < old_span ? size : old_span);
              free_old_small_006d1fe5(region, page, cell);
            }
          } else {
            output = HeapReAlloc(crt_heap_handle_00fadbc8, 0, allocation, size);
          }
        }
      } else {
        size = round_heap_bytes(size);
        output = HeapReAlloc(crt_heap_handle_00fadbc8, 0, allocation, size);
      }
    }
    if (output)
      return output;
  } while (crt_new_handler_mode_00f9e544 &&
           crt_call_new_handler_006d2587(size));
  return nullptr;
}

BOOL __cdecl crt_locale_type_006d62cf(DWORD type, const char *source, int count,
                                      WORD *types, UINT codepage, LCID locale,
                                      int strict) {
  WORD probe;
  if (!crt_locale_type_api_00f9e5c8) {
    if (GetStringTypeW(CT_CTYPE1, L"", 1, &probe))
      crt_locale_type_api_00f9e5c8 = 1;
    else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &probe))
      crt_locale_type_api_00f9e5c8 = 2;
    else
      return 0;
  }
  if (crt_locale_type_api_00f9e5c8 == 2) {
    return GetStringTypeA(locale ? locale : crt_ctype_locale_00f9e418, type,
                          source, count, types);
  }
  if (crt_locale_type_api_00f9e5c8 != 1)
    return 0;

  if (!codepage)
    codepage = crt_locale_codepage_00f9e428;
  const DWORD flags = MB_PRECOMPOSED | (strict ? MB_ERR_INVALID_CHARS : 0);
  const auto capacity =
      MultiByteToWideChar(codepage, flags, source, count, nullptr, 0);
  if (!capacity)
    return 0;
  const auto bytes = static_cast<std::uint32_t>(capacity) * sizeof(wchar_t);
  wchar_t *wide = static_cast<wchar_t *>(std::malloc(bytes));
  if (!wide) {
    return 0;
  }
  auto _free_wide = ::nr::make_scope_exit([&]() { std::free(wide); });
  crt_fill_006d5850(wide, 0, bytes);
  const auto written = MultiByteToWideChar(codepage, MB_PRECOMPOSED, source,
                                           count, wide, capacity);
  return written ? GetStringTypeW(type, wide, written, types) : 0;
}

int __cdecl crt_locale_map_006cfdd4(LCID locale, DWORD flags,
                                    const char *source, int count,
                                    char *destination, int capacity,
                                    UINT codepage, int strict) {
  if (!crt_locale_map_api_00f9e430) {
    if (LCMapStringW(0, LCMAP_LOWERCASE, L"", 1, nullptr, 0))
      crt_locale_map_api_00f9e430 = 1;
    else if (LCMapStringA(0, LCMAP_LOWERCASE, "", 1, nullptr, 0))
      crt_locale_map_api_00f9e430 = 2;
    else
      return 0;
  }
  if (count > 0) {
    // 006CFFF8 caps the count at the first NUL.
    int length = 0;
    while (length < count && source[length])
      ++length;
    count = length;
  }
  if (crt_locale_map_api_00f9e430 == 2)
    return LCMapStringA(locale, flags, source, count, destination, capacity);
  if (crt_locale_map_api_00f9e430 != 1)
    return 0;

  if (!codepage)
    codepage = crt_locale_codepage_00f9e428;
  const DWORD convert_flags =
      MB_PRECOMPOSED | (strict ? MB_ERR_INVALID_CHARS : 0);
  const auto wide_count =
      MultiByteToWideChar(codepage, convert_flags, source, count, nullptr, 0);
  if (!wide_count)
    return 0;
  wchar_t *wide = static_cast<wchar_t *>(
      std::malloc(static_cast<std::uint32_t>(wide_count) * sizeof(wchar_t)));
  if (!wide) {
    return 0;
  }
  auto _free_wide = ::nr::make_scope_exit([&]() { std::free(wide); });
  if (!MultiByteToWideChar(codepage, MB_PRECOMPOSED, source, count, wide,
                           wide_count))
    return 0;

  const auto mapped_count =
      LCMapStringW(locale, flags, wide, wide_count, nullptr, 0);
  if (!mapped_count)
    return 0;
  if (flags & LCMAP_SORTKEY) {
    if (!capacity)
      return mapped_count;
    if (mapped_count > capacity)
      return 0;
    return LCMapStringW(locale, flags, wide, wide_count,
                        reinterpret_cast<wchar_t *>(destination), capacity)
               ? mapped_count
               : 0;
  }

  wchar_t *mapped = static_cast<wchar_t *>(
      std::malloc(static_cast<std::uint32_t>(mapped_count) * sizeof(wchar_t)));
  if (!mapped) {
    return 0;
  }
  auto _free_mapped = ::nr::make_scope_exit([&]() { std::free(mapped); });
  if (!LCMapStringW(locale, flags, wide, wide_count, mapped, mapped_count))
    return 0;
  return WideCharToMultiByte(codepage, WC_COMPOSITECHECK | WC_SEPCHARS, mapped,
                             mapped_count, capacity ? destination : nullptr,
                             capacity, nullptr, nullptr);
}

namespace {

struct CrtMultibyteProfile {
  UINT codepage;
  std::uint16_t full_width[6];
  BYTE ranges[4][8];
};
NR_ASSERT_LAYOUT_32((sizeof(CrtMultibyteProfile) == 0x30), "");

constexpr BYTE crt_multibyte_masks_0075f350[]{1, 2, 4, 8};
constexpr CrtMultibyteProfile crt_multibyte_profiles_0075f358[]{
    {932,
     {0x8260, 0x8279, 0x21},
     {{0xa6, 0xdf},
      {0xa1, 0xa5},
      {0x81, 0x9f, 0xe0, 0xfc},
      {0x40, 0x7e, 0x80, 0xfc}}},
    {936, {0xa3c1, 0xa3da, 0x20}, {{}, {}, {0x81, 0xfe}, {0x40, 0xfe}}},
    {949, {0xa3c1, 0xa3da, 0x20}, {{}, {}, {0x81, 0xfe}, {0x41, 0xfe}}},
    {950,
     {0xa2cf, 0xa2e4, 0x1a, 0xa2e5, 0xa2e8, 0x5b},
     {{}, {}, {0x81, 0xfe}, {0x40, 0x7e, 0xa1, 0xfe}}},
    {1361,
     {0xda51, 0xda5e, 0x20, 0xda5f, 0xda6a, 0x32},
     {{}, {}, {0x81, 0xd3, 0xd8, 0xde, 0xe0, 0xf9}, {0x31, 0x7e, 0x81, 0xfe}}},
};

// 0075C2C8 contains EOF followed by the 256 byte entries.
constexpr std::uint16_t crt_c_locale_types_0075c2c8[257]{
    0,    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x28, 0x28,
    0x28, 0x28, 0x28, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x48, 0x10, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x81, 0x81, 0x81, 0x81, 0x81, 0x81,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x10, 0x10, 0x10, 0x10, 0x20,
};

UINT resolve_multibyte_codepage_006d5c8e(std::int32_t requested) {
  crt_multibyte_system_page_00f9e5c0 = 0;
  switch (requested) {
  case -2:
    crt_multibyte_system_page_00f9e5c0 = 1;
    return GetOEMCP();
  case -3:
    crt_multibyte_system_page_00f9e5c0 = 1;
    return GetACP();
  case -4: {
    const auto codepage = crt_locale_codepage_00f9e428;
    crt_multibyte_system_page_00f9e5c0 = 1;
    return codepage;
  }
  default:
    return static_cast<UINT>(requested);
  }
}

LCID multibyte_locale_006d5cd8(UINT codepage) {
  switch (codepage) {
  case 932:
    return 0x411;
  case 936:
    return 0x804;
  case 949:
    return 0x412;
  case 950:
    return 0x404;
  default:
    return 0;
  }
}

void clear_multibyte_types() {
  __stosd(reinterpret_cast<unsigned long *>(crt_multibyte_type_00fadaa0), 0,
          64);
  crt_multibyte_type_00fadaa0[256] = 0;
}

void clear_multibyte_full_width() {
  for (auto &field : crt_multibyte_full_width_00fad980)
    field = 0;
}

void reset_multibyte_006d5d0b() {
  clear_multibyte_types();
  crt_multibyte_codepage_00fad970 = 0;
  crt_multibyte_enabled_00fad98c = 0;
  crt_multibyte_locale_00fadba4 = 0;
  clear_multibyte_full_width();
}

template <std::size_t size>
void set_multibyte_ranges(const BYTE (&ranges)[size], BYTE mask) {
  for (std::size_t pair = 0; pair < size && ranges[pair]; pair += 2) {
    for (unsigned byte = ranges[pair]; byte <= ranges[pair + 1]; ++byte) {
      crt_multibyte_type_00fadaa0[byte + 1] |= mask;
    }
  }
}

const CrtMultibyteProfile *find_multibyte_profile(UINT codepage) {
  for (const auto &profile : crt_multibyte_profiles_0075f358) {
    if (profile.codepage == codepage)
      return &profile;
  }
  return nullptr;
}

#pragma runtime_checks("", off)
void build_multibyte_case_006d5d34() {
  CPINFO info;
  if (GetCPInfo(crt_multibyte_codepage_00fad970, &info) != 1) {
    for (unsigned byte = 0; byte < 256; ++byte) {
      if (byte >= 'A' && byte <= 'Z') {
        crt_multibyte_type_00fadaa0[byte + 1] |= 0x10;
        crt_multibyte_case_00fad9a0[byte] = static_cast<BYTE>(byte + 0x20);
      } else if (byte >= 'a' && byte <= 'z') {
        crt_multibyte_type_00fadaa0[byte + 1] |= 0x20;
        crt_multibyte_case_00fad9a0[byte] = static_cast<BYTE>(byte - 0x20);
      } else {
        crt_multibyte_case_00fad9a0[byte] = 0;
      }
    }
    return;
  }

  char characters[256];
  characters[0] = ' ';
  for (unsigned byte = 1; byte < 256; ++byte)
    characters[byte] = static_cast<char>(byte);
  for (unsigned pair = 0; pair < MAX_LEADBYTES && info.LeadByte[pair];
       pair += 2) {
    for (unsigned byte = info.LeadByte[pair]; byte <= info.LeadByte[pair + 1];
         ++byte) {
      characters[byte] = ' ';
    }
  }

  WORD types[256];
  char lowercase[256];
  char uppercase[256];
  crt_locale_type_006d62cf(CT_CTYPE1, characters, 256, types,
                           crt_multibyte_codepage_00fad970,
                           crt_multibyte_locale_00fadba4, 0);
  crt_locale_map_006cfdd4(crt_multibyte_locale_00fadba4, LCMAP_LOWERCASE,
                          characters, 256, lowercase, 256,
                          crt_multibyte_codepage_00fad970, 0);
  crt_locale_map_006cfdd4(crt_multibyte_locale_00fadba4, LCMAP_UPPERCASE,
                          characters, 256, uppercase, 256,
                          crt_multibyte_codepage_00fad970, 0);

  // Native code reads the output bytes even if an API did not write them.
  for (std::uint32_t index = 0; index < 256u; ++index) {
    const auto flags = static_cast<std::uint8_t>(types[index] & 0xffu);
    std::uint8_t mapped = 0;
    if ((flags & 1u) != 0) {
      crt_multibyte_type_00fadaa0[index + 1] |= 0x10u;
      mapped = static_cast<std::uint8_t>(lowercase[index]);
    } else if ((flags & 2u) != 0) {
      crt_multibyte_type_00fadaa0[index + 1] |= 0x20u;
      mapped = static_cast<std::uint8_t>(uppercase[index]);
    }
    crt_multibyte_case_00fad9a0[index] = mapped;
  }
}
#pragma runtime_checks("", restore)

} // namespace

__declspec(noinline) std::int32_t __cdecl
crt_set_multibyte_codepage_006d5ae1(std::int32_t requested) {
  crt_lock_006cfd46(25);
  const auto codepage = resolve_multibyte_codepage_006d5c8e(requested);
  std::int32_t result = 0;
  if (codepage != crt_multibyte_codepage_00fad970) {
    if (!codepage) {
      reset_multibyte_006d5d0b();
    } else if (const auto *profile = find_multibyte_profile(codepage)) {
      clear_multibyte_types();
      for (unsigned group = 0; group < 4; ++group) {
        set_multibyte_ranges(profile->ranges[group],
                             crt_multibyte_masks_0075f350[group]);
      }
      crt_multibyte_enabled_00fad98c = 1;
      crt_multibyte_codepage_00fad970 = codepage;
      crt_multibyte_locale_00fadba4 = multibyte_locale_006d5cd8(codepage);
      for (unsigned field = 0; field < 6; ++field) {
        crt_multibyte_full_width_00fad980[field] = profile->full_width[field];
      }
    } else {
      CPINFO info;
      if (GetCPInfo(codepage, &info) == 1) {
        crt_multibyte_locale_00fadba4 = 0;
        clear_multibyte_types();
        crt_multibyte_codepage_00fad970 = codepage;
        if (info.MaxCharSize > 1) {
          set_multibyte_ranges(info.LeadByte, 4);
          for (unsigned byte = 1; byte < 0xff; ++byte)
            crt_multibyte_type_00fadaa0[byte + 1] |= 8;
          crt_multibyte_locale_00fadba4 = multibyte_locale_006d5cd8(codepage);
          crt_multibyte_enabled_00fad98c = 1;
        } else {
          crt_multibyte_enabled_00fad98c = 0;
        }
        clear_multibyte_full_width();
      } else if (crt_multibyte_system_page_00f9e5c0) {
        reset_multibyte_006d5d0b();
      } else {
        result = -1;
      }
    }
    if (!result)
      build_multibyte_case_006d5d34();
  }
  crt_unlock_006cfda7(25);
  return result;
}

__declspec(noinline) void __cdecl crt_initialize_multibyte_006d5ec9() {
  auto &initialized =
      static_cast<volatile std::int32_t &>(crt_multibyte_initialized_00faed08);
  if (!initialized) {
    crt_set_multibyte_codepage_006d5ae1(-3);
    initialized = 1;
  }
}

__declspec(noinline) std::int32_t __cdecl
crt_multibyte_type_test_006d7097(std::uint32_t value, std::uint32_t c_mask,
                                 std::uint32_t multibyte_mask) {
  const auto byte = static_cast<BYTE>(value);
  if (crt_multibyte_type_00fadaa0[byte + 1] & static_cast<BYTE>(multibyte_mask))
    return 1;
  return c_mask && (crt_c_locale_types_0075c2c8[byte + 1] & c_mask) != 0;
}

__declspec(noinline) std::int32_t __cdecl
crt_is_lead_byte_006d704e(std::uint32_t value) {
  return crt_multibyte_type_test_006d7097(value, 0, 4);
}

const std::uint16_t *volatile crt_ctype_0075c2c0 =
    crt_c_locale_types_0075c2c8 + 1;
volatile std::int32_t crt_character_width_0075c4cc = 1;
volatile std::int32_t crt_locale_writers_00fadcec;
volatile LONG crt_locale_readers_00fadcf0;

namespace {
int pack_locale_character(int value, char (&bytes)[3]) {
  const auto high =
      static_cast<std::uint8_t>(static_cast<std::uint32_t>(value) >> 8);
  if (crt_ctype_0075c2c0[high] & 0x8000) {
    bytes[0] = static_cast<char>(high);
    bytes[1] = static_cast<char>(value);
    bytes[2] = 0;
    return 2;
  }
  bytes[0] = static_cast<char>(value);
  bytes[1] = 0;
  return 1;
}
} // namespace

// 006CB68B. Byte values and EOF use the active table directly.
int __cdecl crt_classify_006cb68b(int value, int mask) {
  if (static_cast<std::uint32_t>(value) + 1 <= 256)
    return crt_ctype_0075c2c0[value] & mask;
  char bytes[3];
  const int count = pack_locale_character(value, bytes);
  WORD types[2];
  return crt_locale_type_006d62cf(CT_CTYPE1, bytes, count, types, 0, 0, 1)
             ? types[0] & mask
             : 0;
}

namespace {
bool integer_type(unsigned byte, unsigned mask) {
  if (crt_character_width_0075c4cc > 1)
    return crt_classify_006cb68b(byte, mask) != 0;
  return (crt_ctype_0075c2c0[byte] & mask) != 0;
}

int upper_in_locale(int value) {
  if (!crt_ctype_locale_00f9e418)
    return value >= 'a' && value <= 'z' ? value - 0x20 : value;
  if (value < 256) {
    const auto lower = crt_character_width_0075c4cc > 1
                           ? crt_classify_006cb68b(value, 2)
                           : (crt_ctype_0075c2c0[value] & 2);
    if (!lower)
      return value;
  }
  char bytes[3];
  const auto length = pack_locale_character(value, bytes);
  char mapped[3];
  const auto count =
      crt_locale_map_006cfdd4(crt_ctype_locale_00f9e418, LCMAP_UPPERCASE, bytes,
                              length, mapped, 3, 0, 1);
  if (!count)
    return value;
  const auto first = static_cast<std::uint8_t>(mapped[0]);
  return count == 1 ? first
                    : first | (static_cast<std::uint8_t>(mapped[1]) << 8);
}
} // namespace

// Server 006C5DD3. The two mapped bytes return in little-endian order.
int __cdecl crt_locale_lower_006c5dd3(int value) {
  using core::string_detail::fold_ascii;
  if (!crt_ctype_locale_00f9e418)
    return fold_ascii(value);
  if (value < 256) {
    const auto upper = crt_character_width_0075c4cc > 1
                           ? crt_classify_006cb68b(value, 1)
                           : (crt_ctype_0075c2c0[value] & 1);
    if (!upper)
      return value;
  }
  char bytes[3];
  const int length = pack_locale_character(value, bytes);
  char mapped[3];
  const auto count =
      crt_locale_map_006cfdd4(crt_ctype_locale_00f9e418, LCMAP_LOWERCASE, bytes,
                              length, mapped, 3, 0, 1);
  if (!count)
    return value;
  const auto first = static_cast<std::uint8_t>(mapped[0]);
  return count == 1 ? first
                    : first | (static_cast<std::uint8_t>(mapped[1]) << 8);
}

// Server 006C6040. The Main image uses separate locale state.
std::int32_t __cdecl compare_strings_006c6040(const char *left,
                                              const char *right) {
  if (!crt_ctype_locale_00f9e418)
    return core::string_detail::compare_ascii(left, right);
  InterlockedIncrement(&crt_locale_readers_00fadcf0);
  const bool locked = crt_locale_writers_00fadcec > 0;
  if (locked) {
    InterlockedDecrement(&crt_locale_readers_00fadcf0);
    crt_lock_006cfd46(19);
  }
  const auto result =
      core::string_detail::compare_locale<crt_locale_lower_006c5dd3>(left,
                                                                     right);
  if (locked)
    crt_unlock_006cfda7(19);
  else
    InterlockedDecrement(&crt_locale_readers_00fadcf0);
  return result;
}

// 006C6712. Use the reader counter unless the locale has a writer.
int __cdecl crt_uppercase_006c6712(int value) {
  if (!crt_ctype_locale_00f9e418)
    return value >= 'a' && value <= 'z' ? value - 0x20 : value;
  InterlockedIncrement(&crt_locale_readers_00fadcf0);
  const bool locked = crt_locale_writers_00fadcec != 0;
  if (locked) {
    InterlockedDecrement(&crt_locale_readers_00fadcf0);
    crt_lock_006cfd46(19);
  }
  const auto upper = upper_in_locale(value);
  if (locked)
    crt_unlock_006cfda7(19);
  else
    InterlockedDecrement(&crt_locale_readers_00fadcf0);
  return upper;
}

volatile std::uint32_t crt_decimal_point_0075c4d0 = '.';
volatile std::uint32_t crt_fdiv_flag_00f9e240;

namespace {

namespace digits = nr::physics;
using digits::RtsExtended12;
using digits::RtsFloatDescriptor;
using digits::RtsStrflt;
using digits::RtsWord96;

char float_decimal_point() {
  return *reinterpret_cast<const volatile char *>(&crt_decimal_point_0075c4d0);
}

bool float_character_has_type(int value, int mask) {
  if (crt_character_width_0075c4cc > 1)
    return (crt_classify_006cb68b(value, mask) != 0);
  return (crt_ctype_0075c2c0[value] & mask) != 0;
}

int lowercase_ascii(int value) {
  return value >= 'A' && value <= 'Z' ? value + ('a' - 'A') : value;
}

int lowercase_in_locale_006c5dd3(int value) {
  if (!crt_ctype_locale_00f9e418)
    return lowercase_ascii(value);
  if (value < 256 && !float_character_has_type(value, C1_UPPER))
    return value;
  char bytes[3];
  const auto length = pack_locale_character(value, bytes);
  unsigned char mapped[3];
  const auto written = crt_locale_map_006cfdd4(
      crt_ctype_locale_00f9e418, LCMAP_LOWERCASE, bytes, length,
      reinterpret_cast<char *>(mapped), 3, 0, 1);
  if (!written)
    return value;
  return written == 1 ? mapped[0] : (mapped[1] << 8) | mapped[0];
}

int lowercase_for_float_006c5d64(int value) {
  if (!crt_ctype_locale_00f9e418)
    return lowercase_ascii(value);
  InterlockedIncrement(&crt_locale_readers_00fadcf0);
  const bool locked = crt_locale_writers_00fadcec != 0;
  if (locked) {
    InterlockedDecrement(&crt_locale_readers_00fadcf0);
    crt_lock_006cfd46(19);
  }
  const auto lower = lowercase_in_locale_006c5dd3(value);
  if (locked)
    crt_unlock_006cfda7(19);
  else
    InterlockedDecrement(&crt_locale_readers_00fadcf0);
  return lower;
}

std::uint32_t probe_fdiv_006cb712() {
  static constexpr double divisor = 3145727.0;
  static constexpr double dividend = 4195835.0;
  static constexpr double limit = 1.0;
  volatile double divisor_home = divisor;
  volatile double dividend_home = dividend;
  const double difference =
      dividend_home - (dividend_home / divisor_home) * divisor_home;
  return difference > limit ? 1u : 0u;
}

std::uint32_t detect_fdiv_006cb750() {
  if (const auto kernel = GetModuleHandleA("KERNEL32")) {
    if (const auto proc = GetProcAddress(kernel, "IsProcessorFeaturePresent")) {
      using Query = BOOL(WINAPI *)(DWORD);
#pragma warning(suppress : 4191)
      return static_cast<std::uint32_t>(reinterpret_cast<Query>(proc)(0));
    }
  }
  return probe_fdiv_006cb712();
}

void initialize_precision_006cb700() {
  (void)_control87(_PC_53, _MCW_PC);
}

// 006D6B10 and its callees pair with the stateless RTS digit producer.
void load_float_digits(const double *input, RtsStrflt &record, char *scratch) {
  const double staged = *input;
  digits::rts_fltout_1001f287(staged, &record, scratch);
}

char *write_float_exponent_006cb8d8(char *text, int precision, int capitals,
                                    const RtsStrflt &record, bool general) {
  const bool negative = record.sign == '-';
  auto *cursor = text + negative;
  if (general)
    digits::rts_float_insert_1001a31a(cursor, precision > 0);
  if (negative)
    *text = '-';
  if (precision > 0) {
    *cursor = cursor[1];
    *++cursor = float_decimal_point();
  }
  auto *tail = digits::rts_strcpy(
      digits::rts_float_offset(cursor,
                               digits::rts_float_add(precision, !general)),
      digits::rts_exponent_template_100255f8);
  if (capitals)
    *tail = 'E';
  if (*record.digits != '0') {
    auto exponent = record.decimal_point - 1;
    if (exponent < 0) {
      tail[1] = '-';
      exponent = -exponent;
    }
    if (exponent >= 100) {
      tail[2] += static_cast<char>(exponent / 100);
      exponent %= 100;
    }
    if (exponent >= 10) {
      tail[3] += static_cast<char>(exponent / 10);
      exponent %= 10;
    }
    tail[4] += static_cast<char>(exponent);
  }
  return text;
}

char *write_float_fixed_006cb9ef(char *text, int precision,
                                 const RtsStrflt &record, bool general) {
  auto *cursor = text + (record.sign == '-');
  const auto point = record.decimal_point;
  if (general && point - 1 == precision) {
    auto *end = cursor + (point - 1);
    end[0] = '0';
    end[1] = '\0';
  }
  if (record.sign == '-')
    *text = '-';
  if (point <= 0) {
    digits::rts_float_insert_1001a31a(cursor, 1);
    *cursor++ = '0';
  } else {
    cursor += point;
  }
  if (precision > 0) {
    digits::rts_float_insert_1001a31a(cursor, 1);
    *cursor++ = float_decimal_point();
    if (point < 0) {
      const int zeros = general || precision >= -point ? -point : precision;
      digits::rts_float_insert_1001a31a(cursor, zeros);
      crt_fill_006d5850(cursor, '0', static_cast<std::uint32_t>(zeros));
    }
  }
  return text;
}

// 006D81F7, with the four flags zero at both assignment parser call sites.
void scan_assignment_float(const char *text, RtsWord96 &value) {
  auto *cursor = reinterpret_cast<const volatile std::uint8_t *>(text);
  auto character = *cursor++;
  while (character == ' ' || character == '\t' || character == '\n' ||
         character == '\r')
    character = *cursor++;
  const auto leading_digit = [](std::uint8_t c) {
    return c >= '1' && c <= '9';
  };
  const auto is_digit = [](std::uint8_t c) {
    return float_character_has_type(c, C1_DIGIT);
  };
  const auto is_point = [](std::uint8_t c) {
    return c == static_cast<std::uint8_t>(float_decimal_point());
  };
  std::uint32_t sign = 0;
  bool integer = leading_digit(character);
  bool point = !integer && is_point(character);
  if (!integer && !point && (character == '+' || character == '-')) {
    if (character == '-')
      sign = 0x80000000u;
    character = *cursor++;
    integer = leading_digit(character);
    point = !integer && is_point(character);
  }

  std::int8_t mantissa[25];
  std::uint32_t count = 0;
  int scale = 0;
  bool fraction = false;
  bool valid = false;
  if (!integer) {
    if (point) {
      character = *cursor++;
      fraction = is_digit(character);
    } else if (character == '0') {
      valid = true;
      do {
        character = *cursor++;
        integer = leading_digit(character);
        if (!integer && is_point(character)) {
          fraction = true;
          character = *cursor++;
          break;
        }
      } while (!integer && character == '0');
    }
  }
  if (integer) {
    valid = true;
    while (is_digit(character)) {
      if (count < sizeof mantissa)
        mantissa[count++] = static_cast<std::int8_t>(character - '0');
      else
        scale = digits::rts_float_add(scale, 1);
      character = *cursor++;
    }
    if (is_point(character)) {
      fraction = true;
      character = *cursor++;
    }
  }
  if (fraction) {
    valid = true;
    if (count == 0) {
      while (character == '0') {
        scale = digits::rts_float_add(scale, -1);
        character = *cursor++;
      }
    }
    while (is_digit(character)) {
      if (count < sizeof mantissa) {
        mantissa[count++] = static_cast<std::int8_t>(character - '0');
        scale = digits::rts_float_add(scale, -1);
      }
      character = *cursor++;
    }
  }

  int power = 0;
  if (valid && (character == 'e' || character == 'E' || character == 'd' ||
                character == 'D')) {
    character = *cursor++;
    const bool negative_exponent = character == '-';
    if (negative_exponent || character == '+')
      character = *cursor++;
    while (character == '0')
      character = *cursor++;
    if (leading_digit(character)) {
      while (is_digit(character)) {
        power = digits::rts_float_add(
            static_cast<int>(static_cast<std::uint32_t>(power) * 10),
            static_cast<std::int8_t>(character) - '0');
        if (power > 5200) {
          power = 5201;
          break;
        }
        character = *cursor++;
      }
      while (is_digit(character))
        character = *cursor++;
    }
    if (negative_exponent)
      power = static_cast<int>(0u - static_cast<std::uint32_t>(power));
  }
  if (count > 24) {
    // The native scanner rounds from digit 24 itself, then drops digit 25.
    if (mantissa[23] >= 5)
      ++mantissa[23];
    --count;
    scale = digits::rts_float_add(scale, 1);
  }
  while (count && mantissa[count - 1] == 0) {
    --count;
    scale = digits::rts_float_add(scale, 1);
  }
  power = digits::rts_float_add(power, scale);
  if (!count || power < -5200)
    value = {{0, 0, 0}};
  else if (power > 5200)
    value = {{0, 0, 0x7fff8000}};
  else {
    digits::rts_digits12_1002217c(mantissa, count, &value);
    digits::rts_scale10_10023c8c(reinterpret_cast<RtsExtended12 *>(&value),
                                 power, 0);
  }
  value.words[2] |= sign;
}

} // namespace

RtsFloatDescriptor crt_double_format_0075f4b0{{1024, -1023, 53, 11, 64, 1023}};
RtsFloatDescriptor crt_single_format_0075f4c8{{128, -127, 24, 8, 32, 127}};

char *__cdecl crt_float_exponential_006cb877(const double *input, char *text,
                                             int precision, int capitals) {
  char scratch[24];
  RtsStrflt record;
  load_float_digits(input, record, scratch);
  digits::rts_fptostr_1001f210(text + (record.sign == '-') + (precision > 0),
                               digits::rts_float_add(precision, 1), &record);
  return write_float_exponent_006cb8d8(text, precision, capitals, record,
                                       false);
}

char *__cdecl crt_float_fixed_006cb99a(const double *input, char *text,
                                       int precision) {
  char scratch[24];
  RtsStrflt record;
  load_float_digits(input, record, scratch);
  digits::rts_fptostr_1001f210(
      text + (record.sign == '-'),
      digits::rts_float_add(record.decimal_point, precision), &record);
  return write_float_fixed_006cb9ef(text, precision, record, false);
}

char *__cdecl crt_float_general_006cba96(const double *input, char *text,
                                         int precision, int capitals) {
  char scratch[24];
  RtsStrflt record;
  load_float_digits(input, record, scratch);
  const auto before = record.decimal_point - 1;
  auto *rounded = text + (record.sign == '-');
  digits::rts_fptostr_1001f210(rounded, precision, &record);
  const auto after = record.decimal_point - 1;
  if (after < -4 || after >= precision)
    return write_float_exponent_006cb8d8(text, precision, capitals, record,
                                         true);
  if (before < after) {
    while (digits::rts_float_read(rounded) != '\0')
      ++rounded;
    rounded[-1] = '\0';
  }
  return write_float_fixed_006cb9ef(text, precision, record, true);
}

char *__cdecl crt_float_convert_006cbb29(const double *value, char *output,
                                         int format, int precision,
                                         int capitals) {
  if (format == 'e' || format == 'E')
    return crt_float_exponential_006cb877(value, output, precision, capitals);
  if (format == 'f')
    return crt_float_fixed_006cb99a(value, output, precision);
  return crt_float_general_006cba96(value, output, precision, capitals);
}

int __cdecl crt_scan_double_006d6a11(void *output, const char *text) {
  RtsWord96 value;
  scan_assignment_float(text, value);
  return digits::rts_ld12cvt_1001ef76(
      reinterpret_cast<const RtsExtended12 *>(&value), output,
      &crt_double_format_0075f4b0);
}

int __cdecl crt_scan_float_006d6a6c(void *output, const char *text) {
  RtsWord96 value;
  scan_assignment_float(text, value);
  return digits::rts_ld12cvt_1001ef76(
      reinterpret_cast<const RtsExtended12 *>(&value), output,
      &crt_single_format_0075f4c8);
}

namespace {
#pragma pack(push, 1)
struct CrtUnalignedWord {
  std::uint32_t value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(CrtUnalignedWord) == 4 && alignof(CrtUnalignedWord) == 1), "");
} // namespace

void *__cdecl crt_float_assign_006cb839(int wide, void *output,
                                        const char *text) {
  auto *destination = static_cast<volatile CrtUnalignedWord *>(output);
  if (wide) {
    std::uint32_t bits[2];
    crt_scan_double_006d6a11(bits, text);
    destination[0].value = bits[0];
    destination[1].value = bits[1];
  } else {
    std::uint32_t bits;
    crt_scan_float_006d6a6c(&bits, text);
    destination[0].value = bits;
  }
  return output;
}

void __cdecl crt_float_trim_006cb7d3(char *text) {
  const char decimal = float_decimal_point();
  while (*text && *text != decimal)
    ++text;
  if (!*text)
    return;
  auto *tail = text + 1;
  while (*tail && *tail != 'e' && *tail != 'E')
    ++tail;
  auto *output = tail;
  while (output[-1] == '0')
    --output;
  if (output[-1] == decimal)
    --output;
  while ((*output++ = *tail++) != '\0') {
  }
}

void __cdecl crt_float_decimal_006cb779(char *text) {
  if (lowercase_for_float_006c5d64(static_cast<signed char>(*text)) != 'e') {
    do {
      ++text;
    } while (
        float_character_has_type(static_cast<signed char>(*text), C1_DIGIT));
  }
  char previous = *text;
  *text++ = float_decimal_point();
  while (previous) {
    const char next = *text;
    *text++ = previous;
    previous = next;
  }
  *text = '\0';
}

int __cdecl crt_float_nonnegative_006cb821(const double *value) {
  return *value >= 0.0 ? 1 : 0;
}

void __cdecl crt_float_unavailable_006d6c22() { crt_runtime_fatal_006c6218(2); }

CrtCallback volatile crt_float_entries_0075c4d8[6]{
    crt_float_unavailable_006d6c22, crt_float_unavailable_006d6c22,
    crt_float_unavailable_006d6c22, crt_float_unavailable_006d6c22,
    crt_float_unavailable_006d6c22, crt_float_unavailable_006d6c22};

__declspec(noinline) void __cdecl crt_install_float_entries_006c498a() {
  const auto convert =
      reinterpret_cast<CrtCallback>(crt_float_convert_006cbb29);
  crt_float_entries_0075c4d8[1] =
      reinterpret_cast<CrtCallback>(crt_float_trim_006cb7d3);
  crt_float_entries_0075c4d8[0] = convert;
  crt_float_entries_0075c4d8[2] =
      reinterpret_cast<CrtCallback>(crt_float_assign_006cb839);
  crt_float_entries_0075c4d8[3] =
      reinterpret_cast<CrtCallback>(crt_float_decimal_006cb779);
  crt_float_entries_0075c4d8[4] =
      reinterpret_cast<CrtCallback>(crt_float_nonnegative_006cb821);
  crt_float_entries_0075c4d8[5] = convert;
}

void __cdecl crt_initialize_float_006c4972() {
  crt_install_float_entries_006c498a();
  crt_fdiv_flag_00f9e240 = detect_fdiv_006cb750();
  initialize_precision_006cb700();
  (void)_clearfp();
}

std::int32_t *__cdecl crt_errno_006d0096();

const char *crt_null_string_0075c4f0 = "(null)";
const wchar_t *crt_null_wide_0075c4f4 = L"(null)";

namespace {

// Server 006D6CAD. Reject a default character instead of printing it.
int wide_character_006d6cad(char *output, std::uint16_t unit) {
  if (!output)
    return 0;
  if (!crt_ctype_locale_00f9e418) {
    if (unit <= 0xff) {
      *output = static_cast<char>(unit);
      return 1;
    }
  } else {
    const auto input = static_cast<wchar_t>(unit);
    BOOL substituted = FALSE;
    const auto bytes = WideCharToMultiByte(
        crt_locale_codepage_00f9e428, WC_COMPOSITECHECK | WC_SEPCHARS, &input,
        1, output, crt_character_width_0075c4cc, nullptr, &substituted);
    if (bytes && !substituted)
      return bytes;
  }
  *crt_errno_006d0096() = 42;
  return -1;
}

// Server 006D6C54.
int __cdecl wide_character_006d6c54(char *output, std::uint16_t unit) {
  InterlockedIncrement(&crt_locale_readers_00fadcf0);
  const bool locked = crt_locale_writers_00fadcec != 0;
  if (locked) {
    InterlockedDecrement(&crt_locale_readers_00fadcf0);
    crt_lock_006cfd46(19);
  }
  const auto bytes = wide_character_006d6cad(output, unit);
  if (locked)
    crt_unlock_006cfda7(19);
  else
    InterlockedDecrement(&crt_locale_readers_00fadcf0);
  return bytes;
}

struct FormatBuffer {
  char *current;
  std::int32_t remaining = INT32_MAX;

  bool reserve_byte() {
    remaining = static_cast<std::int32_t>(std::uint32_t(remaining) - 1u);
    return remaining >= 0;
  }

  // 006CBFBC fails when the native string-stream flag 0x40 is set.
  void put(int byte, std::int32_t &count) {
    if (!reserve_byte()) {
      count = -1;
      return;
    }
    *static_cast<volatile char *>(current++) = static_cast<char>(byte);
    count = static_cast<std::int32_t>(std::uint32_t(count) + 1u);
  }

  template <class Next>
  void write(std::int32_t length, std::int32_t &count, Next next) {
    for (; length > 0; --length) {
      put(next(), count);
      if (count == -1)
        break;
    }
  }

  void repeat(int byte, std::int32_t length, std::int32_t &count) {
    write(length, count, [&] { return byte; });
  }

  void span(const char *text, std::int32_t length, std::int32_t &count) {
    write(length, count,
          [&] { return core::narrow_format::read<std::int8_t>(text++); });
  }
};

constexpr core::NarrowFormatLocale narrow_format_locale{
    &crt_ctype_0075c2c0,        &crt_null_string_0075c4f0,
    &crt_null_wide_0075c4f4,    wide_character_006d6c54,
    crt_float_entries_0075c4d8,
};

} // namespace

// Server 006C4A91. It uses the same formatter grammar as Main.
std::int32_t __cdecl format_006c4a91(char *output, const char *format, ...) {
#ifndef _WIN32
  va_list arguments;
  va_start(arguments, format);
  const auto written = std::vsprintf(output, format, arguments);
  va_end(arguments);
  return written;
#else
  FormatBuffer buffer{output};
  va_list arguments;
  va_start(arguments, format);
  const auto written = core::narrow_format::print(buffer, format, arguments,
                                                  narrow_format_locale);
  va_end(arguments);
  if (buffer.reserve_byte())
    *static_cast<volatile char *>(buffer.current) = '\0';
  return written;
#endif
}

namespace {

void initialize_crt_locks_006cfcb1() {
  InitializeCriticalSection(crt_locks_0075c820[17]);
  InitializeCriticalSection(crt_locks_0075c820[13]);
  InitializeCriticalSection(crt_locks_0075c820[9]);
  InitializeCriticalSection(crt_locks_0075c820[1]);
}

void initialize_thread_fields_006cf5f6(CrtThreadState *thread) {
  auto *const fields = static_cast<volatile CrtThreadState *>(thread);
  fields->exception_actions = crt_exception_actions_0075ca48;
  fields->random_seed = 1;
}

void lock_exit_array_006c76b4() { crt_lock_006cfd46(13); }

void unlock_exit_array_006c76bd() { crt_unlock_006cfda7(13); }

} // namespace

// Failure leaves the published TLS index and earlier lock setup intact.
__declspec(noinline) std::int32_t __cdecl initialize_thread_tls_006cf584() {
  initialize_crt_locks_006cfcb1();
  const auto index = TlsAlloc();
  crt_tls_index_0075c7bc = index;
  if (index == TLS_OUT_OF_INDEXES)
    return 0;
  auto *const thread =
      static_cast<CrtThreadState *>(crt_callocate_006d25a2(1, sizeof(CrtThreadState)));
  if (!thread || !TlsSetValue(crt_tls_index_0075c7bc, thread))
    return 0;
  initialize_thread_fields_006cf5f6(thread);
  const auto id = GetCurrentThreadId();
  auto *const fields = static_cast<volatile CrtThreadState *>(thread);
  fields->handle = 0xffffffffu;
  fields->id = id;
  return 1;
}

// 006CF609. Do not expose any TLS bookkeeping errors to the caller.
CrtThreadState *__cdecl crt_get_thread_data_006cf609() {
  const auto error = GetLastError();
  auto *thread =
      static_cast<CrtThreadState *>(TlsGetValue(crt_tls_index_0075c7bc));
  if (!thread) {
    thread = static_cast<CrtThreadState *>(
        crt_callocate_006d25a2(1, sizeof(CrtThreadState)));
    if (!thread || !TlsSetValue(crt_tls_index_0075c7bc, thread)) {
      crt_runtime_fatal_006c6218(16);
    } else {
      initialize_thread_fields_006cf5f6(thread);
      const auto id = GetCurrentThreadId();
      thread->handle = 0xffffffffu;
      thread->id = id;
    }
  }
  SetLastError(error);
  return thread;
}

// Server 006C5708 keeps its own CRT thread seed.
std::int32_t __cdecl crt_random_006c5708() {
  auto &seed = crt_get_thread_data_006cf609()->random_seed;
  seed = seed * 214013u + 2531011u;
  return static_cast<std::int32_t>((seed >> 16) & 0x7fffu);
}

std::int32_t *__cdecl crt_errno_006d0096() {
  return &crt_get_thread_data_006cf609()->error_number;
}
DWORD *__cdecl crt_doserrno_006d009f() {
  return &crt_get_thread_data_006cf609()->dos_error;
}

// 006C6B3B, 006C6B52, 006C6D57. Only the arithmetic is shared with Main.
std::uint32_t __cdecl crt_parse_integer_006c6b52(const char *input, char **end,
                                                 std::int32_t base,
                                                 std::uint32_t flags) {
  return legacy_crt::parse_integer(input, end, base, flags, integer_type,
                                   crt_uppercase_006c6712,
                                   [] { *crt_errno_006d0096() = 34; });
}
std::int32_t __cdecl crt_strtol_006c6b3b(const char *input, char **end,
                                         std::int32_t base) {
  return static_cast<std::int32_t>(
      crt_parse_integer_006c6b52(input, end, base, 0));
}
std::uint32_t __cdecl crt_strtoul_006c6d57(const char *input, char **end,
                                           std::int32_t base) {
  return crt_parse_integer_006c6b52(input, end, base, 1);
}

// 006D00A8, 006D01E6. CRT signal handlers are one-shot except for ignore.
std::int32_t __cdecl crt_exception_filter_006d00a8(DWORD code,
                                                   EXCEPTION_POINTERS *info) {
  auto *thread = crt_get_thread_data_006cf609();
  auto *action = thread->exception_actions;
  constexpr unsigned action_count =
      sizeof(crt_exception_actions_0075ca48) / sizeof(CrtExceptionAction);
  const auto *end = action + action_count;
  while (action != end && action->exception != code)
    ++action;
  if (action == end || !action->action)
    return UnhandledExceptionFilter(info);
  const auto handler = action->action;
  if (handler == 5) {
    action->action = 0;
    return EXCEPTION_EXECUTE_HANDLER;
  }
  if (handler == 1)
    return EXCEPTION_CONTINUE_EXECUTION;

  auto *previous = thread->exception_info;
  thread->exception_info = info;
  if (action->signal == 8) {
    for (unsigned i = 3; i < action_count; ++i)
      thread->exception_actions[i].action = 0;
    const auto saved_reason = thread->floating_reason;
    switch (action->exception) {
    case EXCEPTION_FLT_DENORMAL_OPERAND:
      thread->floating_reason = 0x82;
      break;
    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
      thread->floating_reason = 0x83;
      break;
    case EXCEPTION_FLT_INEXACT_RESULT:
      thread->floating_reason = 0x86;
      break;
    case EXCEPTION_FLT_INVALID_OPERATION:
      thread->floating_reason = 0x81;
      break;
    case EXCEPTION_FLT_OVERFLOW:
      thread->floating_reason = 0x84;
      break;
    case EXCEPTION_FLT_STACK_CHECK:
      thread->floating_reason = 0x8a;
      break;
    case EXCEPTION_FLT_UNDERFLOW:
      thread->floating_reason = 0x85;
      break;
    }
    reinterpret_cast<void(__cdecl *)(int, int)>(handler)(
        8, thread->floating_reason);
    thread->floating_reason = saved_reason;
  } else {
    action->action = 0;
    reinterpret_cast<void(__cdecl *)(int)>(handler)(action->signal);
  }
  thread->exception_info = previous;
  return EXCEPTION_CONTINUE_EXECUTION;
}

// 006C76E0. The low I/O table is initialized before the stream table.
void __cdecl crt_initialize_streams_006c76e0() {
  auto count = crt_stream_count_00faed00;
  if (count == 0)
    crt_stream_count_00faed00 = count = 512;
  else if (count < 20)
    crt_stream_count_00faed00 = count = 20;
  crt_stream_table_00fadcf4 = static_cast<CrtStream **>(crt_callocate_006d25a2(
      static_cast<std::uint32_t>(count),
      static_cast<std::uint32_t>(sizeof(CrtStream *))));
  if (!crt_stream_table_00fadcf4) {
    crt_stream_count_00faed00 = 20;
    crt_stream_table_00fadcf4 = static_cast<CrtStream **>(crt_callocate_006d25a2(
        20, static_cast<std::uint32_t>(sizeof(CrtStream *))));
    if (!crt_stream_table_00fadcf4)
      crt_runtime_fatal_006c6218(26);
  }
  for (unsigned i = 0; i < 20; ++i)
    crt_stream_table_00fadcf4[i] = crt_static_streams_0075bd00 + i;
  for (unsigned i = 0; i < 3; ++i) {
    const auto handle = crt_descriptor_blocks_00fadbe0[0][i].handle;
    if (!handle || handle == INVALID_HANDLE_VALUE)
      crt_static_streams_0075bd00[i].descriptor = -1;
  }
}

namespace {

// 006D0023. Use the first match, including the first of the two entries for 6.
void map_dos_error_006d0023(DWORD error) {
  *crt_doserrno_006d009f() = error;
  static constexpr struct {
    DWORD code;
    std::int32_t number;
  } errors[]{{1, 22},   {2, 2},    {3, 2},    {4, 24},   {5, 13},   {6, 9},
             {7, 12},   {8, 12},   {9, 12},   {10, 7},   {11, 8},   {12, 22},
             {13, 22},  {15, 2},   {16, 13},  {17, 18},  {18, 2},   {33, 13},
             {53, 2},   {65, 13},  {67, 2},   {80, 17},  {82, 13},  {83, 13},
             {87, 22},  {89, 11},  {108, 13}, {109, 32}, {112, 28}, {114, 9},
             {6, 22},   {128, 10}, {129, 10}, {130, 9},  {131, 22}, {132, 13},
             {145, 41}, {158, 13}, {161, 2},  {164, 11}, {167, 13}, {183, 17},
             {206, 2},  {215, 11}, {1816, 12}};
  for (const auto &entry : errors) {
    if (error == entry.code) {
      *crt_errno_006d0096() = entry.number;
      return;
    }
  }
  *crt_errno_006d0096() = error >= 19 && error <= 36     ? 13
                          : error >= 188 && error <= 202 ? 8
                                                         : 22;
}

CrtDescriptor &descriptor_row(std::int32_t descriptor) {
  return crt_descriptor_blocks_00fadbe0[descriptor >> 5][descriptor & 31];
}

bool descriptor_in_range(std::int32_t descriptor) {
  return static_cast<std::uint32_t>(descriptor) <
         static_cast<std::uint32_t>(crt_descriptor_count_00fadce0);
}

bool descriptor_is_open(std::int32_t descriptor) {
  return descriptor_in_range(descriptor) &&
         (descriptor_row(descriptor).flags & 1u) != 0;
}

std::int32_t bad_descriptor() {
  *crt_errno_006d0096() = 9;
  *crt_doserrno_006d009f() = 0;
  return -1;
}

// 006D7838, 006D7897. Initialize the captured row. Enter and leave the current
// row.
void lock_descriptor_006d7838(std::int32_t descriptor) {
  auto &row = descriptor_row(descriptor);
  if (row.lock_initialized == 0) {
    crt_lock_006cfd46(17);
    if (row.lock_initialized == 0) {
      InitializeCriticalSection(&row.lock);
      row.lock_initialized = row.lock_initialized + 1;
    }
    crt_unlock_006cfda7(17);
  }
  EnterCriticalSection(&descriptor_row(descriptor).lock);
}

void unlock_descriptor_006d7897(std::int32_t descriptor) {
  LeaveCriticalSection(&descriptor_row(descriptor).lock);
}

HANDLE descriptor_handle_006d774f(std::int32_t descriptor) {
  if (descriptor_in_range(descriptor)) {
    const auto &row = descriptor_row(descriptor);
    if ((row.flags & 1u) != 0)
      return row.handle;
  }
  bad_descriptor();
  return INVALID_HANDLE_VALUE;
}

std::int32_t clear_descriptor_handle_006d76d0(std::int32_t descriptor) {
  if (!descriptor_in_range(descriptor))
    return bad_descriptor();
  const auto &row = descriptor_row(descriptor);
  if ((row.flags & 1u) == 0 || row.handle == INVALID_HANDLE_VALUE)
    return bad_descriptor();
  if (static_cast<const volatile std::int32_t &>(
          crt_console_error_mode_0075bc94) == 1 &&
      descriptor < 3)
    SetStdHandle(STD_INPUT_HANDLE - static_cast<DWORD>(descriptor), nullptr);
  descriptor_row(descriptor).handle = INVALID_HANDLE_VALUE;
  return 0;
}

DWORD seek_descriptor_locked_006d426f(std::int32_t descriptor, LONG distance,
                                      DWORD origin) {
  const auto handle = descriptor_handle_006d774f(descriptor);
  if (handle == INVALID_HANDLE_VALUE) {
    *crt_errno_006d0096() = 9;
    return INVALID_SET_FILE_POINTER;
  }
  const auto position = SetFilePointer(handle, distance, nullptr, origin);
  if (position == INVALID_SET_FILE_POINTER) {
    const auto error = GetLastError();
    if (error != 0) {
      map_dos_error_006d0023(error);
      return INVALID_SET_FILE_POINTER;
    }
  }
  auto &flags = descriptor_row(descriptor).flags;
  flags = static_cast<std::uint8_t>(flags & 0xfdu);
  return position;
}

// 006D6C2B only checks the descriptor range and cached device bit.
bool descriptor_is_device_006d6c2b(std::int32_t descriptor) {
  return descriptor_in_range(descriptor) &&
         (descriptor_row(descriptor).flags & 0x40u) != 0;
}

std::int32_t write_descriptor_locked_006d3921(std::int32_t descriptor,
                                              const void *input,
                                              std::uint32_t count) {
  if (count == 0)
    return 0;
  if ((descriptor_row(descriptor).flags & 0x20u) != 0)
    seek_descriptor_locked_006d426f(descriptor, 0, FILE_END);

  std::uint32_t written = 0;
  std::uint32_t inserted = 0;
  DWORD error = 0;
  DWORD received;
  const auto *source = static_cast<const volatile char *>(input);
  if ((descriptor_row(descriptor).flags & 0x80u) != 0) {
    std::uint32_t consumed = 0;
    constexpr std::uint32_t chunk = 1024;
    char translated[chunk + 1];
    do {
      DWORD size = 0;
      do {
        const auto character = source[consumed++];
        if (character == '\n') {
          ++inserted;
          translated[size++] = '\r';
        }
        // A newline can take the chunk one byte past the limit.
        translated[size++] = character;
      } while (size < chunk && consumed < count);
      if (!WriteFile(descriptor_row(descriptor).handle, translated, size,
                     &received, nullptr)) {
        error = GetLastError();
        break;
      }
      written += received;
      if (static_cast<std::int32_t>(received) < static_cast<std::int32_t>(size))
        break;
    } while (consumed < count);
  } else if (WriteFile(descriptor_row(descriptor).handle, input, count,
                       &received, nullptr)) {
    written = received;
  } else {
    error = GetLastError();
  }

  // The native count subtracts all inserted CRs, even on a partial write.
  if (written != 0)
    return static_cast<std::int32_t>(written - inserted);
  if (error == ERROR_ACCESS_DENIED) {
    *crt_errno_006d0096() = 9;
    *crt_doserrno_006d009f() = error;
  } else if (error != 0) {
    map_dos_error_006d0023(error);
  } else {
    if ((descriptor_row(descriptor).flags & 0x40u) != 0 && *source == 0x1a)
      return 0;
    *crt_errno_006d0096() = 28;
    *crt_doserrno_006d009f() = 0;
  }
  return -1;
}

std::int32_t write_descriptor_006d38bc(std::int32_t descriptor,
                                       const void *input, std::uint32_t count) {
  if (!descriptor_is_open(descriptor))
    return bad_descriptor();
  lock_descriptor_006d7838(descriptor);
  const auto result =
      write_descriptor_locked_006d3921(descriptor, input, count);
  unlock_descriptor_006d7897(descriptor);
  return result;
}

std::int32_t commit_descriptor_006d7151(std::int32_t descriptor) {
  if (!descriptor_is_open(descriptor)) {
    *crt_errno_006d0096() = 9;
    return -1;
  }
  lock_descriptor_006d7838(descriptor);
  std::int32_t result = -1;
  if ((descriptor_row(descriptor).flags & 1u) != 0) {
    const auto handle = descriptor_handle_006d774f(descriptor);
    const DWORD error = FlushFileBuffers(handle) ? 0u : GetLastError();
    if (error == 0)
      result = 0;
    else
      *crt_doserrno_006d009f() = error;
  }
  if (result != 0)
    *crt_errno_006d0096() = 9;
  unlock_descriptor_006d7897(descriptor);
  return result;
}

std::int32_t close_descriptor_locked_006d3e42(std::int32_t descriptor) {
  DWORD error = 0;
  if (descriptor_handle_006d774f(descriptor) != INVALID_HANDLE_VALUE) {
    bool shared = false;
    if (descriptor == 1 || descriptor == 2) {
      const auto second = descriptor_handle_006d774f(2);
      shared = descriptor_handle_006d774f(1) == second;
    }
    if (!shared && !CloseHandle(descriptor_handle_006d774f(descriptor)))
      error = GetLastError();
  }
  clear_descriptor_handle_006d76d0(descriptor);
  descriptor_row(descriptor).flags = 0;
  if (error == 0)
    return 0;
  map_dos_error_006d0023(error);
  return -1;
}

std::int32_t close_descriptor_006d3de5(std::int32_t descriptor) {
  if (!descriptor_is_open(descriptor))
    return bad_descriptor();
  lock_descriptor_006d7838(descriptor);
  const auto result = close_descriptor_locked_006d3e42(descriptor);
  unlock_descriptor_006d7897(descriptor);
  return result;
}

CrtStream *volatile &stream_slot(std::int32_t index) {
  return crt_stream_table_00fadcf4[index];
}

// Dynamic streams store their lock just after the stream record.
CRITICAL_SECTION *dynamic_stream_lock(CrtStream *stream) {
  return reinterpret_cast<CRITICAL_SECTION *>(
      reinterpret_cast<std::uintptr_t>(stream) + sizeof(CrtStream));
}

// 006C77CB, 006C781D. A table scan chooses the lock by slot, not by pointer.
void lock_stream_index_006c77cb(std::int32_t index, CrtStream *stream) {
  if (index < 20)
    crt_lock_006cfd46(index + 28);
  else
    EnterCriticalSection(dynamic_stream_lock(stream));
}

std::uint64_t WINAPI
leave_critical_section_registers(LPCRITICAL_SECTION lock) {
  server_leave_critical_section_import(lock);
  return 0;
}

std::uint64_t unlock_stream_index_006c781d(std::int32_t index,
                                           CrtStream *stream) {
  auto *const lock =
      index < 20 ? crt_locks_0075c820[index + 28] : dynamic_stream_lock(stream);
  return leave_critical_section_registers(lock);
}

std::int32_t flush_buffer_006d2a5a(CrtStream *stream) {
  auto *const fields = static_cast<volatile CrtStream *>(stream);
  std::int32_t result = 0;
  const auto flags = fields->flags;
  if ((flags & 3u) == 2u && (flags & 0x108u) != 0) {
    auto *const buffer = fields->buffer;
    const auto pending = static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(fields->current) -
        reinterpret_cast<std::uintptr_t>(buffer));
    if (pending > 0) {
      if (write_descriptor_006d38bc(fields->descriptor, buffer,
                                    static_cast<std::uint32_t>(pending)) ==
          pending) {
        const auto updated = fields->flags;
        if ((updated & 0x80u) != 0)
          fields->flags = updated & ~2u;
      } else {
        fields->flags = fields->flags | 0x20u;
        result = -1;
      }
    }
  }
  auto *const buffer = fields->buffer;
  fields->remaining = fields->remaining & 0;
  fields->current = buffer;
  return result;
}

std::int32_t flush_stream_006d2a2c(CrtStream *stream) {
  if (flush_buffer_006d2a5a(stream) != 0)
    return -1;
  const auto *const fields = static_cast<const volatile CrtStream *>(stream);
  const auto *const flags =
      reinterpret_cast<const volatile std::uint8_t *>(&fields->flags);
  if ((flags[1] & 0x40u) != 0 &&
      commit_descriptor_006d7151(fields->descriptor) != 0)
    return -1;
  return 0;
}

void free_stream_buffer_006d3ec5(CrtStream *stream) {
  auto *const fields = static_cast<volatile CrtStream *>(stream);
  const auto flags = fields->flags;
  if ((flags & 0x83u) == 0 || (flags & 8u) == 0)
    return;
  crt_free_006c6261(fields->buffer);
  auto &low_flags = *reinterpret_cast<volatile std::uint16_t *>(&stream->flags);
  low_flags = static_cast<std::uint16_t>(low_flags & 0xfbf7u);
  fields->current = nullptr;
  fields->buffer = nullptr;
  fields->remaining = 0;
}

std::int32_t close_stream_locked_006c87da(CrtStream *stream) {
  std::int32_t result = -1;
  if ((*reinterpret_cast<const volatile std::uint8_t *>(&stream->flags) &
       0x83u) != 0) {
    result = flush_buffer_006d2a5a(stream);
    free_stream_buffer_006d3ec5(stream);
    if (close_descriptor_006d3de5(
            static_cast<const volatile CrtStream *>(stream)->descriptor) < 0) {
      result = -1;
    } else {
      auto &auxiliary =
          *reinterpret_cast<void *volatile *>(stream->unknown_14 + 8);
      if (auto *allocation = auxiliary) {
        crt_free_006c6261(allocation);
        auxiliary = nullptr;
      }
    }
  }
  stream->flags = stream->flags & 0u;
  return result;
}

std::int32_t close_stream_006c87a9(CrtStream *stream) {
  if ((*reinterpret_cast<const volatile std::uint8_t *>(&stream->flags) &
       0x40u) != 0) {
    stream->flags = stream->flags & 0u;
    return -1;
  }
  // 006C779C and 006C77EE use the inclusive address of the last static slot.
  const auto offset =
      reinterpret_cast<std::uintptr_t>(stream) -
      reinterpret_cast<std::uintptr_t>(crt_static_streams_0075bd00);
  const auto index = offset <= 19 * sizeof(CrtStream)
                         ? static_cast<std::int32_t>(offset >> 5)
                         : 20;
  lock_stream_index_006c77cb(index, stream);
  const auto result = close_stream_locked_006c87da(stream);
  unlock_stream_index_006c781d(index, stream);
  return result;
}

constexpr std::int32_t stream_buffer_capacity = 0x1000;

// CrtStream +0x14 is the two-byte fallback and +0x18 holds the buffer size.
void set_stream_buffer_size(CrtStream *stream, std::int32_t size) {
  std::memcpy(stream->unknown_14 + 4, &size, sizeof(size));
}

bool start_temporary_stream_buffer_006d26df(CrtStream *stream) {
  if (!descriptor_is_device_006d6c2b(stream->descriptor))
    return false;
  const auto index = stream == &crt_static_streams_0075bd00[1] ? 0 : 1;
  if (index == 1 && stream != &crt_static_streams_0075bd00[2])
    return false;
  crt_stream_buffer_requests_00f9e2b0 =
      crt_stream_buffer_requests_00f9e2b0 + 1u;
  if ((stream->flags & 0x10cu) != 0)
    return false;

  auto &saved = crt_temporary_stream_buffers_00f9e54c[index];
  if (!saved)
    saved = static_cast<std::uint8_t *>(
        crt_allocate_006c634a(stream_buffer_capacity));
  auto *const buffer = saved ? saved : stream->unknown_14;
  const auto size = saved ? stream_buffer_capacity : 2;
  set_stream_buffer_size(stream, size);
  stream->buffer = buffer;
  stream->current = buffer;
  stream->remaining = size;
  stream->flags = stream->flags | 0x1102u;
  return true;
}

void finish_temporary_stream_buffer_006d276c(bool started, CrtStream *stream) {
  if (!started || (stream->flags & 0x1000u) == 0)
    return;
  flush_buffer_006d2a5a(stream);
  stream->flags = stream->flags & ~0x1100u;
  set_stream_buffer_size(stream, 0);
  stream->current = nullptr;
  stream->buffer = nullptr;
}

void allocate_stream_buffer_006d5f7f(CrtStream *stream) {
  crt_stream_buffer_requests_00f9e2b0 =
      crt_stream_buffer_requests_00f9e2b0 + 1u;
  auto *const buffer = static_cast<std::uint8_t *>(
      crt_allocate_006c634a(stream_buffer_capacity));
  stream->buffer = buffer;
  if (buffer) {
    stream->flags = stream->flags | 8u;
    set_stream_buffer_size(stream, stream_buffer_capacity);
  } else {
    stream->flags = stream->flags | 4u;
    stream->buffer = stream->unknown_14;
    set_stream_buffer_size(stream, 2);
  }
  stream->remaining = 0;
  stream->current = stream->buffer;
}

bool flush_and_put_stream_byte_006cbfbc(CrtStream *stream, std::uint8_t byte) {
  const auto descriptor = stream->descriptor;
  auto flags = stream->flags;
  if ((flags & 0x82u) == 0 || (flags & 0x40u) != 0) {
    stream->flags = flags | 0x20u;
    return false;
  }
  if ((flags & 1u) != 0) {
    stream->remaining = 0;
    if ((flags & 0x10u) == 0) {
      stream->flags = flags | 0x20u;
      return false;
    }
    stream->current = stream->buffer;
    stream->flags = flags & ~1u;
  }
  flags = (stream->flags & ~0x10u) | 2u;
  stream->remaining = 0;
  stream->flags = flags;
  const bool standard_output = stream == &crt_static_streams_0075bd00[1] ||
                               stream == &crt_static_streams_0075bd00[2];
  if ((flags & 0x10cu) == 0 &&
      !(standard_output && descriptor_is_device_006d6c2b(descriptor)))
    allocate_stream_buffer_006d5f7f(stream);

  std::int32_t expected = 1;
  std::int32_t written;
  if ((stream->flags & 0x108u) != 0) {
    auto *const buffer = stream->buffer;
    expected = static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(stream->current) -
        reinterpret_cast<std::uintptr_t>(buffer));
    stream->current = buffer + 1;
    const auto size =
        core::narrow_format::read<std::int32_t>(stream->unknown_14 + 4);
    stream->remaining = static_cast<std::int32_t>(std::uint32_t(size) - 1u);
    written = 0;
    if (expected > 0) {
      written = write_descriptor_006d38bc(descriptor, buffer,
                                          static_cast<std::uint32_t>(expected));
    } else if (descriptor != -1 &&
               (descriptor_row(descriptor).flags & 0x20u) != 0) {
      // 006D420A: the append seek has side effects but its result isn't used.
      if (descriptor_is_open(descriptor)) {
        lock_descriptor_006d7838(descriptor);
        seek_descriptor_locked_006d426f(descriptor, 0, FILE_END);
        unlock_descriptor_006d7897(descriptor);
      } else {
        bad_descriptor();
      }
    }
    *stream->buffer = byte;
  } else {
    written = write_descriptor_006d38bc(descriptor, &byte, 1);
  }
  if (written == expected)
    return true;
  stream->flags = stream->flags | 0x20u;
  return false;
}

struct StreamFormatOutput {
  CrtStream *stream;

  // 006CC815 decrements before testing and keeps going on any byte but EOF.
  void put(int byte, std::int32_t &count) {
    stream->remaining =
        static_cast<std::int32_t>(std::uint32_t(stream->remaining) - 1u);
    if (stream->remaining >= 0) {
      *stream->current++ = static_cast<std::uint8_t>(byte);
    } else if (!flush_and_put_stream_byte_006cbfbc(
                   stream, static_cast<std::uint8_t>(byte))) {
      count = -1;
      return;
    }
    count = static_cast<std::int32_t>(std::uint32_t(count) + 1u);
  }

  void repeat(int byte, std::int32_t length, std::int32_t &count) {
    for (; length > 0; --length) {
      put(byte, count);
      if (count == -1)
        break;
    }
  }

  void span(const char *text, std::int32_t length, std::int32_t &count) {
    for (; length > 0; --length) {
      put(core::narrow_format::read<std::int8_t>(text++), count);
      if (count == -1)
        break;
    }
  }
};

} // namespace

// Server 006D4031. The caller holds the descriptor lock.
__declspec(noinline) std::int32_t __cdecl
crt_read_descriptor_locked_006d4031(std::int32_t descriptor, void *output,
                                    std::uint32_t count) {
  return core::descriptor_io::read_locked<
      crt_errno_006d0096, crt_doserrno_006d009f, map_dos_error_006d0023,
      seek_descriptor_locked_006d426f>(
      crt_descriptor_blocks_00fadbe0, descriptor, output, count,
      [](CrtDescriptor &row) -> std::uint8_t & { return row.pipe_lookahead; });
}

// Server 006D3FCC. Validate and lock even when count is zero.
std::int32_t __cdecl crt_read_descriptor_006d3fcc(std::int32_t descriptor,
                                                  void *output,
                                                  std::uint32_t count) {
  if (!descriptor_is_open(descriptor))
    return bad_descriptor();
  lock_descriptor_006d7838(descriptor);
  const auto result =
      crt_read_descriptor_locked_006d4031(descriptor, output, count);
  unlock_descriptor_006d7897(descriptor);
  return result;
}

std::int32_t __cdecl convert_locale_character_006d6188(wchar_t *, const char *,
                                                      std::uint32_t);

// These are Server-owned storage, not aliases of Main's rows.
char crt_scan_space_set_0075c2b0[6]{' ', '\t', '-', '\r', ']', '\0'};
char crt_scan_character_set_0075c2b8[2]{']', '\0'};
CrtDescriptor crt_bad_descriptor_0075cad0{INVALID_HANDLE_VALUE, 0, '\n', {}, 0, {}};

namespace {

__forceinline std::uint8_t scan_ctype_byte(std::uint32_t character,
                                         std::uintptr_t offset = 0) {
  const auto cell = reinterpret_cast<std::uintptr_t>(crt_ctype_0075c2c0) +
                    2u * character + offset;
  return *reinterpret_cast<const volatile std::uint8_t *>(cell);
}

__forceinline std::uint32_t scan_classify(std::uint32_t character,
                                         std::uint32_t mask) {
  if (crt_character_width_0075c4cc > 1)
    return static_cast<std::uint32_t>(crt_classify_006cb68b(
        static_cast<std::int32_t>(character), static_cast<std::int32_t>(mask)));
  return scan_ctype_byte(character) & mask;
}

std::uint32_t scan_buffer_size(const CrtStream *stream) {
  std::uint32_t size;
  std::memcpy(&size, stream->unknown_14 + 4, sizeof(size));
  return size;
}

} // namespace

// Server 006C47E1..006C4808.
__declspec(noinline) std::uint32_t __cdecl
crt_scan_is_space_006c47e1(std::int32_t character) {
  return scan_classify(static_cast<std::uint32_t>(character), 8u);
}

// Server 006CB580..006CB5B6.
__declspec(noinline) std::uint32_t __cdecl
crt_scan_hex_digit_006cb580(std::uint32_t character) {
  return scan_classify(character, 4u) != 0 ? character : (character & ~0x20u) - 7u;
}

// Server 006CA697..006CA704, ungetc (no stream lock here).
__declspec(noinline) std::uint32_t __cdecl
crt_unget_character_006ca697(std::uint32_t character, CrtStream *stream) {
  if (character == UINT32_MAX)
    return UINT32_MAX;
  const auto flags = stream->flags;
  if ((flags & 1u) == 0 && ((flags & 0x80u) == 0 || (flags & 2u) != 0))
    return UINT32_MAX;
  if (stream->buffer == nullptr)
    allocate_stream_buffer_006d5f7f(stream);
  if (stream->current == stream->buffer) {
    if (stream->remaining != 0)
      return UINT32_MAX;
    ++stream->current;
  }
  const bool string_stream = (stream->flags & 0x40u) != 0;
  auto *const byte = --stream->current;
  if (!string_stream) {
    *byte = static_cast<std::uint8_t>(character);
  } else if (*byte != static_cast<std::uint8_t>(character)) {
    ++stream->current;
    return UINT32_MAX;
  }
  const auto current_flags = stream->flags;
  stream->remaining = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(stream->remaining) + 1u);
  stream->flags = (current_flags & ~0x10u) | 1u;
  return character & 0xffu;
}

// Server 006D3EF0..006D3FCB, _filbuf (no stream lock here).
__declspec(noinline) std::uint32_t __cdecl
crt_refill_stream_006d3ef0(CrtStream *stream) {
  const auto flags = stream->flags;
  if ((flags & 0x83u) == 0 || (flags & 0x40u) != 0)
    return UINT32_MAX;
  if ((flags & 2u) != 0) {
    stream->flags = flags | 0x20u;
    return UINT32_MAX;
  }
  stream->flags = flags | 1u;
  if ((flags & 0x10cu) == 0)
    allocate_stream_buffer_006d5f7f(stream);
  else
    stream->current = stream->buffer;

  const auto count = crt_read_descriptor_006d3fcc(stream->descriptor, stream->buffer,
                                                 scan_buffer_size(stream));
  stream->remaining = count;
  if (count == 0 || count == -1) {
    stream->flags = stream->flags | (count == 0 ? 0x10u : 0x20u);
    stream->remaining = 0;
    return UINT32_MAX;
  }
  const auto read_flags = stream->flags;
  if ((read_flags & 0x82u) == 0) {
    const auto descriptor = stream->descriptor;
    const auto &row = descriptor == -1 ? crt_bad_descriptor_0075cad0
                                       : descriptor_row(descriptor);
    if ((row.flags & 0x82u) == 0x82u)
      stream->flags = read_flags | 0x2000u;
  }
  if (scan_buffer_size(stream) == 0x200u) {
    const auto buffered_flags = stream->flags;
    if ((buffered_flags & 8u) != 0 && (buffered_flags & 0x400u) == 0)
      set_stream_buffer_size(stream, 0x1000);
  }
  auto *const cursor = stream->current;
  stream->remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1u);
  const auto character = *cursor;
  stream->current = cursor + 1;
  return character;
}

// Server 006CB5B7..006CB5D0.
__declspec(noinline) std::uint32_t __cdecl crt_scan_get_006cb5b7(CrtStream *stream) {
  const auto remaining = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(stream->remaining) - 1u);
  stream->remaining = remaining;
  if (remaining < 0)
    return crt_refill_stream_006d3ef0(stream);
  auto *const cursor = stream->current;
  const auto character = *cursor;
  stream->current = cursor + 1;
  return character;
}

// Server 006CB5D1..006CB5E7.
__declspec(noinline) void __cdecl crt_scan_unget_006cb5d1(std::uint32_t character,
                                                        CrtStream *stream) {
  if (character != UINT32_MAX)
    crt_unget_character_006ca697(character, stream);
}

// Server 006CB5E8..006CB60B.
__declspec(noinline) std::uint32_t __cdecl crt_scan_skip_space_006cb5e8(
    std::uint32_t *consumed, CrtStream *stream) {
  std::uint32_t character;
  do {
    ++*consumed;
    character = crt_scan_get_006cb5b7(stream);
  } while (crt_scan_is_space_006c47e1(static_cast<std::int32_t>(character)) != 0);
  return character;
}

namespace {

struct ScanRuntime {
  static constexpr auto classify = scan_classify;
  static constexpr auto get = crt_scan_get_006cb5b7;
  static constexpr auto unget = crt_scan_unget_006cb5d1;
  static constexpr auto skip_space = crt_scan_skip_space_006cb5e8;
  static constexpr auto is_space = crt_scan_is_space_006c47e1;
  static constexpr auto hex_digit = crt_scan_hex_digit_006cb580;
  static constexpr auto fill = crt_fill_006d5850;
  static constexpr auto character_set = crt_scan_character_set_0075c2b8;
  static constexpr auto space_set = crt_scan_space_set_0075c2b0;
  static constexpr auto shift_left = core::crt_scan_shift_left;
  static constexpr auto multiply = core::crt_multiply_006c69f0;

  static __forceinline bool is_lead(std::uint32_t character) {
    return (scan_ctype_byte(character, 1) & 0x80u) != 0;
  }

  static __forceinline char decimal() { return float_decimal_point(); }

  static __forceinline void assign_float(std::int32_t type, void *output, const char *text) {
    using Assign = void (__cdecl *)(std::int32_t, void *, const char *);
#pragma warning(suppress : 4191)
    const auto assign = reinterpret_cast<Assign>(crt_float_entries_0075c4d8[2]);
    assign(type, output, text);
  }

  static __forceinline void convert_wide(wchar_t *output, const char *input) {
    convert_locale_character_006d6188(output, input,
                                     static_cast<std::uint32_t>(crt_character_width_0075c4cc));
  }
};

} // namespace

// Server 006CAB5B..006CB57F, _input.
#define NR2003_CRT_SCAN_STREAM_ENTRY crt_scan_stream_006cab5b
#include "crt_scan_stream_body.inc"

// Server 006C45D9..006C460C, variadic __cdecl string entry.
std::int32_t __cdecl scan_006c45d9(const char *input, const char *format, ...) {
#ifndef _WIN32
  std::va_list arguments;
  va_start(arguments, format);
  const auto result = std::vsscanf(input, format, arguments);
  va_end(arguments);
  return result;
#else
  CrtStream stream;
  stream.flags = 0x49;
  stream.current = stream.buffer = reinterpret_cast<std::uint8_t *>(const_cast<char *>(input));
  stream.remaining = static_cast<std::int32_t>(core::crt_strlen_006cbb00(input));
  std::va_list arguments;
  va_start(arguments, format);
  const auto result = crt_scan_stream_006cab5b(
      &stream, format, reinterpret_cast<void *const *>(arguments));
  va_end(arguments);
  return result;
#endif
}

// Server 006C70B5 keeps the formatter's result even if the final TTY flush
// fails.
namespace {
std::uint64_t renderer_diagnostic_v_006c70b5(const char *format,
                                             va_list arguments) {
  auto *const stream = &crt_static_streams_0075bd00[1];
  lock_stream_index_006c77cb(1, stream);
  const auto temporary = start_temporary_stream_buffer_006d26df(stream);
  StreamFormatOutput output{stream};
#ifndef _WIN32
  char stack_buf[4096];
  std::string heap_buf;
  const char *text = stack_buf;
  va_list ap2;
  va_copy(ap2, arguments);
  int needed = std::vsnprintf(stack_buf, sizeof(stack_buf), format, arguments);
  if (needed >= static_cast<int>(sizeof(stack_buf))) {
    heap_buf.resize(static_cast<std::size_t>(needed) + 1u);
    std::vsnprintf(heap_buf.data(), heap_buf.size(), format, ap2);
    text = heap_buf.data();
  }
  va_end(ap2);
  std::int32_t written = 0;
  if (needed >= 0) {
    output.span(text, needed, written);
  } else {
    written = -1;
  }
#else
  const auto written = core::narrow_format::print(output, format, arguments,
                                                  narrow_format_locale);
#endif
  finish_temporary_stream_buffer_006d276c(temporary, stream);
  const auto unlocked = unlock_stream_index_006c781d(1, stream);
  return (unlocked & 0xffffffff00000000ull) |
         static_cast<std::uint32_t>(written);
}
} // namespace

std::uint64_t __cdecl renderer_diagnostic_registers_006c70b5(const char *format,
                                                             ...) {
  va_list arguments;
  va_start(arguments, format);
  const auto result = renderer_diagnostic_v_006c70b5(format, arguments);
  va_end(arguments);
  return result;
}

std::int32_t __cdecl renderer_diagnostic_006c70b5(const char *format, ...) {
  va_list arguments;
  va_start(arguments, format);
  const auto result =
      static_cast<std::int32_t>(renderer_diagnostic_v_006c70b5(format, arguments));
  va_end(arguments);
  return result;
}

// Only mode 1 counts successes. Mode 0 flushes output and reports any failure.
std::int32_t __cdecl crt_flush_streams_006d2abf(std::int32_t mode) {
  std::int32_t flushed = 0;
  std::int32_t result = 0;
  crt_lock_006cfd46(2);
  for (std::int32_t index = 0; index < crt_stream_count_00faed00; ++index) {
    auto *stream = stream_slot(index);
    if (!stream ||
        (*reinterpret_cast<const volatile std::uint8_t *>(&stream->flags) &
         0x83u) == 0)
      continue;
    lock_stream_index_006c77cb(index, stream);
    stream = stream_slot(index);
    const auto flags = stream->flags;
    if ((flags & 0x83u) != 0) {
      if (mode == 1) {
        if (flush_stream_006d2a2c(stream) != -1)
          ++flushed;
      } else if (mode == 0 && (flags & 2u) != 0 &&
                 flush_stream_006d2a2c(stream) == -1) {
        result = -1;
      }
    }
    unlock_stream_index_006c781d(index, stream_slot(index));
  }
  crt_unlock_006cfda7(2);
  return mode == 1 ? flushed : result;
}

std::int32_t __cdecl crt_flush_all_streams_006d2ab6() {
  return crt_flush_streams_006d2abf(1);
}

std::int32_t __cdecl crt_close_all_streams_006d297c() {
  std::int32_t closed = 0;
  crt_lock_006cfd46(2);
  for (std::int32_t index = 3; index < crt_stream_count_00faed00; ++index) {
    auto *const stream = stream_slot(index);
    if (!stream)
      continue;
    if ((*reinterpret_cast<const volatile std::uint8_t *>(&stream->flags) &
         0x83u) != 0 &&
        close_stream_006c87a9(stream) != -1)
      ++closed;
    if (index >= 20) {
      DeleteCriticalSection(dynamic_stream_lock(stream_slot(index)));
      crt_free_006c6261(stream_slot(index));
      stream_slot(index) = nullptr;
    }
  }
  crt_unlock_006cfda7(2);
  return closed;
}

// 006D33CC catches all faults raised by the thread's terminate handler.
static void crt_terminate_006d33cc() {
  if (crt_get_thread_data_006cf609()->terminate_handler) {
    crt_get_thread_data_006cf609()->terminate_handler();
  }
  crt_error_write_006d0b73(10);
  const auto handler = crt_abort_signal_00f9e5f0;
  crt_lock_006cfd46(1);
  const bool notify = handler && reinterpret_cast<std::uintptr_t>(handler) != 1;
  if (notify)
    crt_abort_signal_00f9e5f0 = nullptr;
  crt_unlock_006cfda7(1);
  if (notify)
    handler(22);
  crt_immediate_exit_006c75e0(3);
}

// 006D3620. Only the native three-word C++ record enters terminate.
LONG WINAPI crt_unhandled_filter_006d3620(EXCEPTION_POINTERS *pointers) {
  const auto *record = pointers->ExceptionRecord;
  if (record->ExceptionCode == 0xe06d7363u && record->NumberParameters == 3 &&
      record->ExceptionInformation[0] == 0x19930520u) {
    crt_terminate_006d33cc();
    return EXCEPTION_CONTINUE_SEARCH;
  }
  const auto previous = static_cast<LPTOP_LEVEL_EXCEPTION_FILTER volatile &>(
      crt_previous_filter_00f9e554);
#pragma warning(suppress : 4191) // IsBadCodePtr accepts any Windows callback.
  if (!previous || IsBadCodePtr(reinterpret_cast<FARPROC>(previous)))
    return EXCEPTION_CONTINUE_SEARCH;
  return static_cast<LPTOP_LEVEL_EXCEPTION_FILTER volatile &>(
      crt_previous_filter_00f9e554)(pointers);
}

namespace {

void initialize_exit_array_006c4a62() {
  auto &begin =
      static_cast<CrtCallback *volatile &>(crt_exit_functions_00faed10);
  begin = static_cast<CrtCallback *>(crt_allocate_006c634a(0x80));
  if (!begin)
    crt_runtime_fatal_006c6218(24);
  *begin = nullptr;
  crt_exit_next_00faed0c = begin;
}

void initialize_time_006cab26() {
  FILETIME time;
  GetSystemTimeAsFileTime(&time);
  auto &start = static_cast<volatile FILETIME &>(crt_start_time_00f9e2e8);
  start.dwLowDateTime = time.dwLowDateTime;
  start.dwHighDateTime = time.dwHighDateTime;
}

void install_filter_006d3666() {
  crt_previous_filter_00f9e554 =
      SetUnhandledExceptionFilter(crt_unhandled_filter_006d3620);
}

void restore_filter_006d3677() {
  SetUnhandledExceptionFilter(crt_previous_filter_00f9e554);
}

void close_streams_for_exit_006c7788() {
  crt_flush_all_streams_006d2ab6();
  if (crt_exit_returns_00f9e2a4 != 0)
    crt_close_all_streams_006d297c();
}

void close_console_handles_006da889() {
  const auto output = crt_console_output_0075fb98;
  if (output != -1 && output != -2)
    CloseHandle(reinterpret_cast<HANDLE>(output));
  const auto input = crt_console_input_0075fb94;
  if (input != -1 && input != -2)
    CloseHandle(reinterpret_cast<HANDLE>(input));
}

} // namespace

// 006C49D2. Grow the Server exit table in 16-byte steps.
CrtCallback __cdecl append_exit_006c49d2(CrtCallback callback) {
  auto &begin =
      static_cast<CrtCallback *volatile &>(crt_exit_functions_00faed10);
  auto &next = static_cast<CrtCallback *volatile &>(crt_exit_next_00faed0c);
  lock_exit_array_006c76b4();
  const auto capacity = crt_heap_size_006cbece(begin);
  auto *const old_begin = begin;
  auto *slot = next;
  const auto needed = reinterpret_cast<std::uintptr_t>(slot) -
                      reinterpret_cast<std::uintptr_t>(old_begin) +
                      sizeof(CrtCallback);
  if (capacity < needed) {
    const auto bytes = crt_heap_size_006cbece(old_begin) +
                       static_cast<std::uint32_t>(4u * sizeof(CrtCallback));
    auto *const grown =
        static_cast<CrtCallback *>(crt_reallocate_006cbb9f(begin, bytes));
    if (!grown) {
      unlock_exit_array_006c76bd();
      return nullptr;
    }
    const auto after = reinterpret_cast<std::uintptr_t>(next);
    const auto before = reinterpret_cast<std::uintptr_t>(begin);
    const auto index = static_cast<std::size_t>((after - before) / sizeof(CrtCallback));
    begin = grown;
    slot = grown + index;
    next = slot;
  }
  *slot = callback;
  next = next + 1;
  unlock_exit_array_006c76bd();
  return callback;
}

std::int32_t __cdecl register_exit_006c4a50(CrtCallback callback) {
  return append_exit_006c49d2(callback) != nullptr ? 0 : -1;
}

CrtCallback crt_c_initializers_0071d7b4[]{nullptr,
                                          initialize_exit_array_006c4a62,
                                          crt_initialize_streams_006c76e0,
                                          initialize_time_006cab26,
                                          crt_initialize_multibyte_006d5ec9,
                                          install_filter_006d3666};
CrtCallback crt_preterminators_0071d7d0[]{
    nullptr, close_streams_for_exit_006c7788, close_console_handles_006da889};
CrtCallback crt_terminators_0071d7e0[]{nullptr, restore_filter_006d3677};

__declspec(noinline) void __cdecl crt_run_table_006c76c6(CrtCallback *slot,
                                                         CrtCallback *end) {
  for (; slot < end; ++slot) {
    if (const auto callback = *static_cast<CrtCallback volatile *>(slot))
      callback();
  }
}

__declspec(noinline) void __cdecl
crt_finalize_exit_006c760f(std::int32_t code, std::int32_t quick,
                           std::int32_t returns) {
  lock_exit_array_006c76b4();
  const auto status = static_cast<UINT>(code);
  if (crt_exit_finished_00f9e2ac == 1)
    TerminateProcess(GetCurrentProcess(), status);
  static_cast<volatile std::int32_t &>(crt_exit_started_00f9e2a8) = 1;
  static_cast<volatile std::uint8_t &>(crt_exit_returns_00f9e2a4) =
      static_cast<std::uint8_t>(returns);
  if (!quick) {
    auto &begin =
        static_cast<CrtCallback *volatile &>(crt_exit_functions_00faed10);
    const auto start = reinterpret_cast<std::uintptr_t>(begin);
    if (start) {
      auto cursor = reinterpret_cast<std::uintptr_t>(crt_exit_next_00faed0c) -
                    sizeof(CrtCallback);
      if (cursor >= start) {
        // Reload the table base after each callback, without resetting the
        // cursor.
        do {
          if (const auto callback =
                  *reinterpret_cast<CrtCallback volatile *>(cursor))
            callback();
          cursor -= sizeof(CrtCallback);
        } while (cursor >= reinterpret_cast<std::uintptr_t>(begin));
      }
    }
    crt_run_table_006c76c6(crt_preterminators_0071d7d0,
                           crt_preterminators_0071d7d0 + 3);
  }
  crt_run_table_006c76c6(crt_terminators_0071d7e0,
                         crt_terminators_0071d7e0 + 2);
  if (returns) {
    unlock_exit_array_006c76bd();
  } else {
    crt_exit_finished_00f9e2ac = 1;
    using Exit = void(WINAPI *)(UINT);
    auto *const volatile exit_process = reinterpret_cast<Exit>(&ExitProcess);
    exit_process(status);
  }
}

__declspec(noinline) void __cdecl crt_normal_exit_006c75cf(std::int32_t code) {
  crt_finalize_exit_006c760f(code, 0, 0);
}

__declspec(noinline) void __cdecl
crt_immediate_exit_006c75e0(std::int32_t code) {
  crt_finalize_exit_006c760f(code, 1, 0);
}

// The quoted path skips a lead byte and its trail byte together.
__declspec(noinline) char *__cdecl crt_argument_tail_006d0220() {
  if (static_cast<const volatile std::int32_t &>(
          crt_multibyte_initialized_00faed08) == 0) {
    crt_initialize_multibyte_006d5ec9();
  }
  auto *cursor = reinterpret_cast<const volatile unsigned char *>(
      static_cast<char *const volatile &>(crt_command_line_00faed14));
  unsigned char value = *cursor;
  if (value == '"') {
    for (;;) {
      value = cursor[1];
      ++cursor;
      if (value == '"' || value == 0)
        break;
      if (crt_is_lead_byte_006d704e(value) != 0)
        ++cursor;
    }
    if (*cursor == '"')
      ++cursor;
  } else if (value > 0x20) {
    do {
      ++cursor;
    } while (*cursor > 0x20);
  }
  while ((value = *cursor) != 0 && value <= 0x20)
    ++cursor;
  return reinterpret_cast<char *>(const_cast<unsigned char *>(cursor));
}

namespace {
template <class Char> int environment_length(const Char *first) {
  const auto *end = first;
  while (*end) {
    while (*end++) {
    }
  }
  return static_cast<int>(end - first + 1);
}
} // namespace

// 006D057E. Keep the first successful source choice for later calls.
char *__cdecl crt_get_environment_006d057e() {
  WCHAR *wide = nullptr;
  char *ansi = nullptr;
  if (!crt_environment_mode_00f9e538) {
    wide = GetEnvironmentStringsW();
    if (wide)
      crt_environment_mode_00f9e538 = 1;
    else if ((ansi = GetEnvironmentStrings()))
      crt_environment_mode_00f9e538 = 2;
    else
      return nullptr;
  }
  if (crt_environment_mode_00f9e538 == 1) {
    if (!wide && !(wide = GetEnvironmentStringsW()))
      return nullptr;
    const auto chars = environment_length(wide);
    const auto bytes = WideCharToMultiByte(CP_ACP, 0, wide, chars, nullptr, 0,
                                           nullptr, nullptr);
    auto *copy =
        bytes ? static_cast<char *>(crt_allocate_006c634a(bytes)) : nullptr;
    if (copy && !WideCharToMultiByte(CP_ACP, 0, wide, chars, copy, bytes,
                                     nullptr, nullptr)) {
      crt_free_006c6261(copy);
      copy = nullptr;
    }
    FreeEnvironmentStringsW(wide);
    return copy;
  }
  if (crt_environment_mode_00f9e538 != 2 ||
      (!ansi && !(ansi = GetEnvironmentStrings())))
    return nullptr;
  const auto bytes = environment_length(ansi);
  auto *copy = static_cast<char *>(crt_allocate_006c634a(bytes));
  if (copy)
    std::memcpy(copy, ansi, bytes);
  FreeEnvironmentStringsA(ansi);
  return copy;
}

// 006D0331 and 006D03CA. The pointer array and text share one allocation.
void __cdecl crt_initialize_arguments_006d0331() {
  if (!crt_multibyte_initialized_00faed08)
    crt_initialize_multibyte_006d5ec9();
  GetModuleFileNameA(nullptr, crt_module_path_00f9e434, MAX_PATH);
  crt_program_name_00f9e29c = crt_module_path_00f9e434;
  const auto *command = *crt_command_line_00faed14 ? crt_command_line_00faed14
                                                   : crt_module_path_00f9e434;
  const auto lead = [](char value) {
    return (crt_multibyte_type_00fadaa0[static_cast<BYTE>(value) + 1] & 4) != 0;
  };
  std::uint32_t slots, bytes;
  legacy_crt::parse_arguments(command, nullptr, nullptr, slots, bytes, lead);
  auto **argv = static_cast<char **>(
      crt_allocate_006c634a(bytes + slots * sizeof(char *)));
  if (!argv)
    crt_runtime_fatal_006c6218(8);
  legacy_crt::parse_arguments(command, argv,
                              reinterpret_cast<char *>(argv + slots), slots,
                              bytes, lead);
  crt_argv_00f9e284 = argv;
  crt_argc_00f9e280 = slots - 1;
}

// 006D0278. Hidden drive entries are not published in environ.
void __cdecl crt_initialize_environment_006d0278() {
  if (!crt_multibyte_initialized_00faed08)
    crt_initialize_multibyte_006d5ec9();
  std::uint32_t entries = 0;
  for (auto *p = crt_environment_block_00f9e260; *p; p += std::strlen(p) + 1)
    if (*p != '=')
      ++entries;
  auto **next = static_cast<char **>(
      crt_allocate_006c634a((entries + 1) * sizeof(char *)));
  crt_environ_00f9e28c = next;
  if (!next)
    crt_runtime_fatal_006c6218(9);
  for (auto *p = crt_environment_block_00f9e260; *p;) {
    const auto bytes = std::strlen(p) + 1;
    if (*p != '=') {
      *next = static_cast<char *>(crt_allocate_006c634a(bytes));
      if (!*next)
        crt_runtime_fatal_006c6218(9);
      std::memcpy(*next++, p, bytes);
    }
    p += bytes;
  }
  crt_free_006c6261(crt_environment_block_00f9e260);
  crt_environment_block_00f9e260 = nullptr;
  *next = nullptr;
  crt_environment_ready_00faed04 = 1;
}

namespace {

bool report_to_console() {
  const auto mode =
      static_cast<const volatile std::int32_t &>(crt_error_mode_00f9e268);
  return mode == 1 || (!mode && crt_console_error_mode_0075bc94 == 1);
}

// 006D70C8. Cache the dialog callbacks separately from other game modules.
void show_runtime_message(const char *text) {
  using Message = int(WINAPI *)(HWND, LPCSTR, LPCSTR, UINT);
  using ActiveWindow = HWND(WINAPI *)();
  using LastPopup = HWND(WINAPI *)(HWND);
  static Message message;
  static ActiveWindow active;
  static LastPopup popup;
  if (!message) {
    const auto user = LoadLibraryA("user32.dll");
    if (!user)
      return;
    message = reinterpret_cast<Message>(GetProcAddress(user, "MessageBoxA"));
    if (!message)
      return;
    active =
        reinterpret_cast<ActiveWindow>(GetProcAddress(user, "GetActiveWindow"));
    popup =
        reinterpret_cast<LastPopup>(GetProcAddress(user, "GetLastActivePopup"));
  }
  auto owner = active ? active() : nullptr;
  if (owner && popup)
    owner = popup(owner);
  message(owner, text, "Microsoft Visual C++ Runtime Library",
          MB_ICONHAND | MB_TASKMODAL | MB_SETFOREGROUND);
}

} // namespace

// 006D0B73. Keep the GUI path's rightmost 59 program-name bytes.
void __cdecl crt_error_write_006d0b73(std::int32_t code) {
  for (const auto &entry : legacy_crt::runtime_errors) {
    if (code != entry.code)
      continue;
    if (report_to_console()) {
      DWORD written;
      WriteFile(GetStdHandle(STD_ERROR_HANDLE), entry.text,
                static_cast<DWORD>(std::strlen(entry.text)), &written, nullptr);
    } else if (code != 252) {
      char path[MAX_PATH];
      constexpr char unknown[] = "<program name unknown>";
      if (!GetModuleFileNameA(nullptr, path, MAX_PATH))
        std::memcpy(path, unknown, sizeof unknown);
      const auto length = std::strlen(path);
      const auto visibleLength = length < 60 ? length : 59;
      auto *display = path + length - visibleLength;
      if (length >= 60)
        std::memcpy(display, "...", 3);
      char text[160] = "Runtime Error!\n\nProgram: ";
      auto *out = text + sizeof("Runtime Error!\n\nProgram: ") - 1;
      std::memcpy(out, display, visibleLength);
      out += visibleLength;
      *out++ = '\n';
      *out++ = '\n';
      std::memcpy(out, entry.text, std::strlen(entry.text) + 1);
      show_runtime_message(text);
    }
    return;
  }
}

// 006D0B3A. The hook runs between the line break and the prefix.
void __cdecl crt_error_banner_006d0b3a() {
  if (!report_to_console())
    return;
  crt_error_write_006d0b73(252);
  if (const auto report = crt_error_report_hook_00f9e53c)
    report();
  crt_error_write_006d0b73(255);
}

#pragma runtime_checks("", off)
#pragma optimize("", off)
// Keep the argument read after the banner and allow the native return path.
__declspec(noinline) void __cdecl
crt_fatal_exit_006c623d(volatile std::int32_t code) {
  if (static_cast<const volatile std::int32_t &>(crt_error_mode_00f9e268) ==
      1) {
    crt_error_banner_006d0b3a();
  }
  crt_error_write_006d0b73(code);
  using Exit = void(WINAPI *)(UINT);
  auto *const volatile exit_process = reinterpret_cast<Exit>(&ExitProcess);
  exit_process(255);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

void __cdecl crt_seh_global_unwind_006c7b48(void *) {}

std::int32_t __cdecl crt_seh_guard_006c7b68(EXCEPTION_RECORD *exception,
                                            void *frame, CONTEXT *,
                                            void **collision) {
  if (!(exception->ExceptionFlags & 6))
    return ExceptionContinueSearch;
  *collision = frame;
  return ExceptionCollidedUnwind;
}

namespace {

using SehFunclet = std::int32_t(__cdecl *)();
struct SehScope {
  std::int32_t previous;
  SehFunclet filter;
  SehFunclet body;
};
NR_ASSERT_LAYOUT_32((sizeof(SehScope) == 0x0c), "");

struct SehFrame {
  void *next;
  void *handler;
  const SehScope *scopes;
  std::int32_t level;
};
NR_ASSERT_LAYOUT_32((sizeof(SehFrame) == 0x10), "");

std::int32_t __cdecl invoke_funclet(SehFunclet funclet, SehFrame *) {
  return funclet ? funclet() : 0;
}

// 006C7C1E records the funclet, the protected argument, and its frame.
void notify_funclet(SehFunclet funclet, const SehFrame *frame) {
  const auto base = reinterpret_cast<std::uintptr_t>(frame) + sizeof(*frame);
  auto *notification =
      static_cast<volatile std::uint32_t *>(crt_seh_notification_0075bf80);
  notification[2] = *reinterpret_cast<const std::uint32_t *>(base + 8);
  notification[1] = reinterpret_cast<std::uintptr_t>(funclet);
  notification[3] = base;
}

} // namespace

#pragma warning(push)
// The original Server image has no SafeSEH table.
#pragma warning(disable : 4733)
// 006C7B8A registers a guard while running finally funclets.
void __cdecl crt_seh_local_unwind_006c7b8a(void *registration,
                                           std::int32_t stop) {
#ifndef _WIN32
  (void)registration;
  (void)stop;
  return;
#else
  auto *frame = static_cast<SehFrame *>(registration);
  struct UnwindRegistration {
    unsigned long next;
    decltype(&crt_seh_guard_006c7b68) handler;
    volatile std::int32_t level;
    SehFrame *protectedFrame;
  };
  NR_ASSERT_LAYOUT_32((sizeof(UnwindRegistration) == 0x10), "");
  volatile UnwindRegistration guard{__readfsdword(0), crt_seh_guard_006c7b68,
                                    -2, frame};

  __writefsdword(0, reinterpret_cast<unsigned long>(&guard));
  while (frame->level != -1 && frame->level != stop) {
    const auto &scope = frame->scopes[frame->level];
    const auto previous = scope.previous;
    guard.level = previous;
    frame->level = previous;
    if (!scope.filter) {
      notify_funclet(scope.body, frame);
      invoke_funclet(scope.body, frame);
    }
  }
  __writefsdword(0, guard.next);
#endif
}
#pragma warning(pop)

// 006CA0E0 walks the Server's compiler-owned SEH3 scopes.
std::int32_t __cdecl crt_seh_handler_006ca0e0(EXCEPTION_RECORD *exception,
                                              void *registration,
                                              CONTEXT *context, void *) {
  auto *frame = static_cast<SehFrame *>(registration);
  if (exception->ExceptionFlags & 6) {
    crt_seh_local_unwind_006c7b8a(frame, -1);
    return ExceptionContinueSearch;
  }

  EXCEPTION_POINTERS pointers{exception, context};
  const auto home = reinterpret_cast<std::uintptr_t>(frame) - sizeof(void *);
  *reinterpret_cast<EXCEPTION_POINTERS **>(home) = &pointers;
  for (auto index = frame->level; index != -1;
       index = frame->scopes[index].previous) {
    const auto filter = frame->scopes[index].filter;
    if (!filter)
      continue;
    const auto decision = invoke_funclet(filter, frame);
    if (decision < 0)
      return ExceptionContinueExecution;
    if (decision > 0) {
      const auto &chosen = frame->scopes[index];
      crt_seh_global_unwind_006c7b48(frame);
      crt_seh_local_unwind_006c7b8a(frame, index);
      notify_funclet(chosen.body, frame);
      frame->level = chosen.previous;
      invoke_funclet(chosen.body, frame);
    }
  }
  return ExceptionContinueSearch;
}

namespace {

constexpr std::int32_t descriptors_per_block = 32;
constexpr std::int32_t max_descriptors = 64 * descriptors_per_block;
constexpr auto descriptor_block_bytes =
    descriptors_per_block * sizeof(CrtDescriptor);
constexpr std::uint8_t descriptor_open = 0x01;
constexpr std::uint8_t descriptor_pipe = 0x08;
constexpr std::uint8_t descriptor_device = 0x40;
constexpr std::uint8_t descriptor_text = 0x80;

NR_ASSERT_LAYOUT_32((descriptor_block_bytes == 0x480), "");
NR_ASSERT_LAYOUT_32((sizeof(STARTUPINFOA) == 0x44 &&
              offsetof(STARTUPINFOA, cbReserved2) == 0x32 &&
              offsetof(STARTUPINFOA, lpReserved2) == 0x34), "");

#pragma pack(push, 1)
struct InheritedDescriptorHandle {
  HANDLE value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(InheritedDescriptorHandle) == 4 &&
              alignof(InheritedDescriptorHandle) == 1), "");

void initialize_descriptor_block(CrtDescriptor *first,
                                 CrtDescriptor *volatile &owner) {
  auto cursor = reinterpret_cast<std::uintptr_t>(first);
  auto end = cursor + descriptor_block_bytes;
  while (cursor < end) {
    auto *const row = reinterpret_cast<volatile CrtDescriptor *>(cursor);
    row->flags = 0;
    row->handle = INVALID_HANDLE_VALUE;
    row->lock_initialized = 0;
    row->pipe_lookahead = '\n';
    cursor += sizeof(CrtDescriptor);
    end = reinterpret_cast<std::uintptr_t>(owner) + descriptor_block_bytes;
  }
}

} // namespace

// Server 006D06B0. The inherited handle array starts after the full flag array.
__declspec(noinline) void __cdecl initialize_crt_descriptors_006d06b0() {
  auto *const first = static_cast<CrtDescriptor *>(
      crt_allocate_006c634a(descriptor_block_bytes));
  if (!first)
    crt_runtime_fatal_006c6218(27);
  crt_descriptor_blocks_00fadbe0[0] = first;
  crt_descriptor_count_00fadce0 = descriptors_per_block;
  initialize_descriptor_block(first, crt_descriptor_blocks_00fadbe0[0]);

  STARTUPINFOA startup;
  GetStartupInfoA(&startup);
  if (startup.cbReserved2 != 0 && startup.lpReserved2 != nullptr) {
    std::uint32_t raw_count;
    std::memcpy(&raw_count, startup.lpReserved2, sizeof(raw_count));
    const volatile auto *flags = startup.lpReserved2 + sizeof(raw_count);
    const auto *handles =
        reinterpret_cast<const volatile InheritedDescriptorHandle *>(
            reinterpret_cast<std::uintptr_t>(flags) + raw_count);
    auto inherited = static_cast<std::int32_t>(raw_count);
    if (inherited >= max_descriptors)
      inherited = max_descriptors;

    for (std::int32_t block = 1; crt_descriptor_count_00fadce0 < inherited;
         ++block) {
      auto *const next = static_cast<CrtDescriptor *>(
          crt_allocate_006c634a(descriptor_block_bytes));
      if (!next) {
        inherited = crt_descriptor_count_00fadce0;
        break;
      }
      crt_descriptor_count_00fadce0 += descriptors_per_block;
      crt_descriptor_blocks_00fadbe0[block] = next;
      initialize_descriptor_block(next, crt_descriptor_blocks_00fadbe0[block]);
    }

    for (std::int32_t fd = 0; fd < inherited; ++fd, ++flags, ++handles) {
      const auto handle = handles->value;
      if (handle == INVALID_HANDLE_VALUE)
        continue;
      const auto flag = *flags;
      if (!(flag & descriptor_open))
        continue;
      if (!(flag & descriptor_pipe) && GetFileType(handle) == FILE_TYPE_UNKNOWN)
        continue;
      auto &row = crt_descriptor_blocks_00fadbe0[fd / descriptors_per_block]
                                                [fd % descriptors_per_block];
      row.handle = handles->value;
      row.flags = *flags;
    }
  }

  for (DWORD fd = 0; fd < 3; ++fd) {
    auto &row = crt_descriptor_blocks_00fadbe0[0][fd];
    if (row.handle != INVALID_HANDLE_VALUE) {
      row.flags |= descriptor_text;
      continue;
    }
    row.flags = descriptor_open | descriptor_text;
    const auto handle = GetStdHandle(STD_INPUT_HANDLE - fd);
    const auto type = handle == INVALID_HANDLE_VALUE ? FILE_TYPE_UNKNOWN
                                                     : GetFileType(handle);
    if (type == FILE_TYPE_UNKNOWN) {
      row.flags |= descriptor_device;
    } else {
      row.handle = handle;
      if ((type & 0xff) == FILE_TYPE_CHAR)
        row.flags |= descriptor_device;
      else if ((type & 0xff) == FILE_TYPE_PIPE)
        row.flags |= descriptor_pipe;
    }
  }
  SetHandleCount(crt_descriptor_count_00fadce0);
}

} // namespace nr2003::server
