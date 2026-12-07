#include "../platform/msvc_alias.h"
#include "config_crt_data.h"

#include <cstddef>
#include <windows.h>

namespace nr2003::menus::config {
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(WCHAR) == 2), "");
NR_ASSERT_LAYOUT_32((sizeof(CRITICAL_SECTION) == 24 && alignof(CRITICAL_SECTION) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(CrtErrorEntry) == 8 && offsetof(CrtErrorEntry, text) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(CrtOldPage) == 8 && offsetof(CrtOldRegion, pages) == 24), "");
NR_ASSERT_LAYOUT_32((sizeof(CrtOldRegion) == 0x2020), "");

extern CRITICAL_SECTION crt_lock_storage_00446d48;
extern CRITICAL_SECTION crt_lock_storage_00446d60;
extern CRITICAL_SECTION crt_lock_storage_00446d78;
extern CRITICAL_SECTION crt_lock_storage_00446d90;

void __cdecl quick_exit_process_0042548b(std::uint32_t);
void __cdecl shutdown_streams_00425651();

CrtExit volatile crt_exit_00433340 = quick_exit_process_0042548b;
CrtInitializer volatile crt_preterminators_004320d0[2] = {nullptr, shutdown_streams_00425651};
CrtInitializer volatile crt_terminators_004320dc[1] = {nullptr};

LPCRITICAL_SECTION volatile crt_locks_00433608[48] = {
    nullptr, &crt_lock_storage_00446d48, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, &crt_lock_storage_00446d78, nullptr, nullptr,
    nullptr, &crt_lock_storage_00446d90, nullptr, nullptr,
    nullptr, &crt_lock_storage_00446d60,
};

DWORD volatile crt_tls_index_00433838 = TLS_OUT_OF_INDEXES;
std::int32_t volatile character_width_00433a48 = 1;
std::uint32_t volatile crt_console_mode_00433344 = 2;

// The leading word is the classification for EOF, not byte zero.
const volatile std::uint16_t crt_initial_classes_00433844[257] = {
    0,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x28, 0x28, 0x28, 0x28, 0x28, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x48, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x84, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x81, 0x81, 0x81, 0x81, 0x81, 0x81, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x10, 0x10, 0x10, 0x10, 0x20,
};
const volatile std::uint8_t* volatile character_classes_0043383c =
    reinterpret_cast<const volatile std::uint8_t*>(crt_initial_classes_00433844 + 1);

const char* volatile crt_null_text_00433a60 = "(null)";
const WCHAR* volatile crt_null_wide_00433a64 = L"(null)";

// Each action contains a status, a signal number, and a null handler.
alignas(4) std::uint8_t crt_signal_actions_00433a68[120] = {
    0x05, 0, 0, 0xc0, 11, 0, 0, 0, 0, 0, 0, 0,
    0x1d, 0, 0, 0xc0,  4, 0, 0, 0, 0, 0, 0, 0,
    0x96, 0, 0, 0xc0,  4, 0, 0, 0, 0, 0, 0, 0,
    0x8d, 0, 0, 0xc0,  8, 0, 0, 0, 0, 0, 0, 0,
    0x8e, 0, 0, 0xc0,  8, 0, 0, 0, 0, 0, 0, 0,
    0x8f, 0, 0, 0xc0,  8, 0, 0, 0, 0, 0, 0, 0,
    0x90, 0, 0, 0xc0,  8, 0, 0, 0, 0, 0, 0, 0,
    0x91, 0, 0, 0xc0,  8, 0, 0, 0, 0, 0, 0, 0,
    0x92, 0, 0, 0xc0,  8, 0, 0, 0, 0, 0, 0, 0,
    0x93, 0, 0, 0xc0,  8, 0, 0, 0, 0, 0, 0, 0,
};
std::int32_t volatile crt_float_action_first_00433ae0 = 3;
std::int32_t volatile crt_float_action_count_00433ae4 = 7;
std::uint32_t volatile crt_signal_action_count_00433aec = 10;
alignas(4) std::uint8_t crt_bad_descriptor_00433af0[36] = {0xff, 0xff, 0xff, 0xff, 0, 0x0a};

const volatile CrtErrorEntry crt_error_table_00433b28[19] = {
    {2, "R6002\r\n- floating point not loaded\r\n"},
    {8, "R6008\r\n- not enough space for arguments\r\n"},
    {9, "R6009\r\n- not enough space for environment\r\n"},
    {10, "\r\nabnormal program termination\r\n"},
    {16, "R6016\r\n- not enough space for thread data\r\n"},
    {17, "R6017\r\n- unexpected multithread lock error\r\n"},
    {18, "R6018\r\n- unexpected heap error\r\n"},
    {19, "R6019\r\n- unable to open console device\r\n"},
    {24, "R6024\r\n- not enough space for _onexit/atexit table\r\n"},
    {25, "R6025\r\n- pure virtual function call\r\n"},
    {26, "R6026\r\n- not enough space for stdio initialization\r\n"},
    {27, "R6027\r\n- not enough space for lowio initialization\r\n"},
    {28, "R6028\r\n- unable to initialize heap\r\n"},
    {120, "DOMAIN error\r\n"},
    {121, "SING error\r\n"},
    {122, "TLOSS error\r\n"},
    {252, "\r\n"},
    {255, "runtime error "},
    {0, nullptr},
};

CrtOldRegion crt_old_root_00433da0 = {
    &crt_old_root_00433da0, &crt_old_root_00433da0,
    crt_old_root_00433da0.pages, crt_old_root_00433da0.pages,
    UINTPTR_MAX, UINTPTR_MAX, {{0xf0, 0xf1}}, {},
};
void* volatile crt_old_cursor_00435dc0 = &crt_old_root_00433da0;
std::uint32_t volatile crt_old_heap_limit_00435dc4 = 480;

extern const volatile std::uint8_t crt_multibyte_builtin_masks_00435dd0[4] = {1, 2, 4, 8};
alignas(4) extern const volatile std::uint8_t crt_multibyte_builtin_pages_00435dd8[5 * 0x30] = {
    0xa4, 3, 0, 0, 0x60, 0x82, 0x79, 0x82, 0x21, 0, 0, 0, 0, 0, 0, 0,
    0xa6, 0xdf, 0, 0, 0, 0, 0, 0, 0xa1, 0xa5, 0, 0, 0, 0, 0, 0,
    0x81, 0x9f, 0xe0, 0xfc, 0, 0, 0, 0, 0x40, 0x7e, 0x80, 0xfc, 0, 0, 0, 0,
    0xa8, 3, 0, 0, 0xc1, 0xa3, 0xda, 0xa3, 0x20, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x81, 0xfe, 0, 0, 0, 0, 0, 0, 0x40, 0xfe, 0, 0, 0, 0, 0, 0,
    0xb5, 3, 0, 0, 0xc1, 0xa3, 0xda, 0xa3, 0x20, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x81, 0xfe, 0, 0, 0, 0, 0, 0, 0x41, 0xfe, 0, 0, 0, 0, 0, 0,
    0xb6, 3, 0, 0, 0xcf, 0xa2, 0xe4, 0xa2, 0x1a, 0, 0xe5, 0xa2, 0xe8, 0xa2, 0x5b, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x81, 0xfe, 0, 0, 0, 0, 0, 0, 0x40, 0x7e, 0xa1, 0xfe, 0, 0, 0, 0,
    0x51, 5, 0, 0, 0x51, 0xda, 0x5e, 0xda, 0x20, 0, 0x5f, 0xda, 0x6a, 0xda, 0x32, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x81, 0xd3, 0xd8, 0xde, 0xe0, 0xf9, 0, 0, 0x31, 0x7e, 0x81, 0xfe, 0, 0, 0, 0,
};

// The low nibble classifies a character. The high nibble gives the next state.
const volatile std::int8_t format_states_0042f9b0[89] = {
    0x06, 0x00, 0x00, 0x06, 0x00, 0x01, 0x00, 0x00, 0x10, 0x00, 0x03, 0x06, 0x00, 0x06, 0x02, 0x10,
    0x04, 0x45, 0x45, 0x45, 0x05, 0x05, 0x05, 0x05, 0x05, 0x35, 0x30, 0x00, 0x50, 0x00, 0x00, 0x00,
    0x00, 0x20, 0x28, 0x38, 0x50, 0x58, 0x07, 0x08, 0x00, 0x37, 0x30, 0x30, 0x57, 0x50, 0x07, 0x00,
    0x00, 0x20, 0x20, 0x08, 0x00, 0x00, 0x00, 0x00, 0x08, 0x60, 0x68, 0x60, 0x60, 0x60, 0x60, 0x00,
    0x00, 0x70, 0x70, 0x78, 0x78, 0x78, 0x78, 0x08, 0x07, 0x08, 0x00, 0x00, 0x07, 0x00, 0x08, 0x08,
    0x08, 0x00, 0x00, 0x08, 0x00, 0x08, 0x00, 0x07, 0x08,
};
} // namespace nr2003::menus::config
