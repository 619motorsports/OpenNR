#include "../core/scope_exit.h"
#include "../platform/msvc_alias.h"
#include <cstdlib>
#if !defined(NR2003_CONFIG_FLOAT_INITIALIZER_ONLY)
#include <cstddef>
#include <cstdint>

namespace nr2003::menus::config {
namespace {
template<class T> __forceinline volatile T& field(void* object, std::size_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(object) + offset);
}
}
}
#endif

#if defined(NR2003_CONFIG_FLOAT_INITIALIZER_ONLY)
#if !defined(__clang__) || !defined(__i386__)
#error The Config float initializer requires Clang i386 strict80.
#endif
#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr2003::menus::config {
extern const float startup_float_numerator_0042f850;
extern const float startup_float_divisor_0042f858;
extern volatile float startup_float_00446c98;

// config.exe 00419AE0..00419AF2. Keep the division under the caller's x87 control word.
__declspec(noinline) void __cdecl initialize_startup_float_00419ae0() {
    startup_float_00446c98 = startup_float_numerator_0042f850 / startup_float_divisor_0042f858;
}

// config.exe 00419AD0..00419AD4. This is a separate genuine tail entry.
__declspec(noinline) void __cdecl register_startup_float_00419ad0() {
    [[clang::musttail]] return initialize_startup_float_00419ae0();
}
}
#elif defined(NR2003_CONFIG_HEAP_RESIZE_ONLY)
#if !defined(__clang__) || !defined(__i386__)
#error The Config heap resize helpers require Clang i386.
#endif
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr2003::menus::config {
// config.exe 0042A1E5..0042A4DA. Resize boundary tags and the supplied page's bins.
__declspec(noinline) std::int32_t __cdecl resize_small_block_0042a1e5(
    void* header, void* memory, std::uint32_t bytes) {
    const auto pointer = reinterpret_cast<std::uintptr_t>(memory);
    const auto base = field<std::uint32_t>(header, 12);
    auto* metadata = field<void*>(header, 16);
    const auto desired = (bytes + 23u) & 0xfffffff0u;
    const auto page = static_cast<std::uint32_t>(pointer - base) >> 15;
    const auto heads = reinterpret_cast<std::uintptr_t>(metadata) + 0x144u + page * 0x204u;
    const auto current = field<std::uint32_t>(reinterpret_cast<void*>(pointer - 4u), 0) - 1u;
    auto* successor = reinterpret_cast<void*>(pointer + current - 4u);
    const auto following = field<std::uint32_t>(successor, 0);
    const auto growing = static_cast<std::int32_t>(desired) > static_cast<std::int32_t>(current);
    auto remainder = current - desired;
    auto* node = reinterpret_cast<void*>(pointer + desired - 4u);
    if (growing) {
        if ((following & 1u) != 0 ||
            static_cast<std::int32_t>(desired) > static_cast<std::int32_t>(current + following))
            return 0;
    } else {
        if (desired == current) return 1;
        field<std::uint32_t>(reinterpret_cast<void*>(pointer - 4u), 0) = desired + 1u;
        field<std::uint32_t>(reinterpret_cast<void*>(pointer + desired - 8u), 0) = desired + 1u;
    }
    if ((following & 1u) == 0) {
        auto bin = static_cast<std::uint32_t>(static_cast<std::int32_t>(following) >> 4) - 1u;
        if (bin > 63u) bin = 63;
        const auto next = field<std::uint32_t>(successor, 4);
        if (next == field<std::uint32_t>(successor, 8)) {
            const auto mask = ~(0x80000000u >> (bin & 31u));
            field<std::uint32_t>(metadata, (bin < 32u ? 0x44u : 0xc4u) + page * 4u) &= mask;
            auto& presence = field<std::uint8_t>(metadata, 4u + bin);
            const auto remaining_pages = static_cast<std::uint8_t>(presence - 1u);
            presence = remaining_pages;
            if (remaining_pages == 0) field<std::uint32_t>(header, bin < 32u ? 0 : 4) &= mask;
        }
        auto previous = field<std::uint32_t>(successor, 8);
        auto next_link = field<std::uint32_t>(successor, 4);
        field<std::uint32_t>(reinterpret_cast<void*>(previous), 4) = next_link;
        next_link = field<std::uint32_t>(successor, 4);
        previous = field<std::uint32_t>(successor, 8);
        field<std::uint32_t>(reinterpret_cast<void*>(next_link), 8) = previous;
        remainder += following;
    }
    if (!growing || static_cast<std::int32_t>(remainder) > 0) {
        auto bin = static_cast<std::uint32_t>(static_cast<std::int32_t>(remainder) >> 4) - 1u;
        if (bin > 63u) bin = 63;
        auto* head = reinterpret_cast<void*>(heads + bin * 8u);
        const auto first = field<std::uint32_t>(head, 4);
        field<std::uint32_t>(node, 4) = first;
        field<std::uint32_t>(node, 8) = reinterpret_cast<std::uintptr_t>(head);
        field<std::uint32_t>(head, 4) = reinterpret_cast<std::uintptr_t>(node);
        const auto next = field<std::uint32_t>(node, 4);
        field<std::uint32_t>(reinterpret_cast<void*>(next), 8) = reinterpret_cast<std::uintptr_t>(node);
        const auto next_link = field<std::uint32_t>(node, 4);
        if (next_link == field<std::uint32_t>(node, 8)) {
            auto& presence = field<std::uint8_t>(metadata, 4u + bin);
            const auto old = presence;
            presence = static_cast<std::uint8_t>(old + 1u);
            const auto mask = 0x80000000u >> (bin & 31u);
            if (old == 0) field<std::uint32_t>(header, bin < 32u ? 0 : 4) |= mask;
            field<std::uint32_t>(metadata, (bin < 32u ? 0x44u : 0xc4u) + page * 4u) |= mask;
        }
        field<std::uint32_t>(node, 0) = remainder;
        field<std::uint32_t>(node, remainder - 4u) = remainder;
    }
    if (growing) {
        field<std::uint32_t>(reinterpret_cast<void*>(pointer - 4u), 0) = desired + 1u;
        field<std::uint32_t>(reinterpret_cast<void*>(pointer + desired - 8u), 0) = desired + 1u;
    }
    return 1;
}

// config.exe 0042AAFF..0042ABA7. The descriptors count 16-byte allocation units.
__declspec(noinline) std::int32_t __cdecl resize_old_block_0042aaff(
    std::uint32_t region, std::uint32_t page, void* descriptor, std::uint32_t units) {
    const auto current = static_cast<std::uint32_t>(field<std::uint8_t>(descriptor, 0));
    const auto base = field<std::uint32_t>(reinterpret_cast<void*>(region), 16);
    const auto index = static_cast<std::uint32_t>(static_cast<std::int32_t>(page - base) >> 12);
    auto* accounting = reinterpret_cast<void*>(region + index * 8u + 24u);
    if (current > units) {
        field<std::uint8_t>(descriptor, 0) = static_cast<std::uint8_t>(units);
        field<std::uint32_t>(accounting, 0) += current - units;
        field<std::uint32_t>(accounting, 4) = 0xf1;
        return 1;
    }
    if (current == units) return 0;
    const auto start = reinterpret_cast<std::uintptr_t>(descriptor);
    const auto end = start + units;
    const auto limit = page + 0xf8u;
    if (limit < end) return 0;
    auto cursor = start + current;
    while (cursor < end) {
        if (field<std::uint8_t>(reinterpret_cast<void*>(cursor), 0) != 0) break;
        ++cursor;
    }
    if (cursor != end) return 0;
    field<std::uint8_t>(descriptor, 0) = static_cast<std::uint8_t>(units);
    const auto search = field<std::uint32_t>(reinterpret_cast<void*>(page), 0);
    if (start <= search && end > search) {
        if (end < limit) {
            std::uint32_t run = 0;
            field<std::uint32_t>(reinterpret_cast<void*>(page), 0) = end;
            if (field<std::uint8_t>(reinterpret_cast<void*>(end), 0) == 0) {
                do {
                    ++run;
                } while (field<std::uint8_t>(reinterpret_cast<void*>(end + run), 0) == 0);
            }
            field<std::uint32_t>(reinterpret_cast<void*>(page), 4) = run;
        } else {
            field<std::uint32_t>(reinterpret_cast<void*>(page), 4) &= 0;
            field<std::uint32_t>(reinterpret_cast<void*>(page), 0) = page + 8u;
        }
    }
    field<std::uint32_t>(accounting, 0) += current - units;
    return 1;
}
}
#else
#include <windows.h>
#include <commctrl.h>
#include <cstdarg>
#include <cstring>
#include <malloc.h>
#include "../physics/persistent_archive.h"
#include "../runtime/rts.h"
#include "config_crt_data.h"
#include "config_float_startup.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(HWND) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(WNDCLASSA) == 40 && sizeof(PAINTSTRUCT) == 64), "");
NR_ASSERT_LAYOUT_32((sizeof(STARTUPINFOA) == 68 && sizeof(PROCESS_INFORMATION) == 16), "");

namespace nr2003::menus::config {
// These are config.exe address views, not Main storage or new owners.
extern HINSTANCE volatile instance_00436824;
extern HWND volatile window_00436828;
extern std::uint8_t volatile screen_saver_disabled_0043682c;
extern void* volatile copyright_bitmap_00436830;
extern std::uint8_t volatile renderer_rejected_00436840;
extern std::int32_t volatile dialog_result_004320f0;
extern char profile_path_00436618[];
extern const char* volatile profile_name_00432114;
extern const char command_delimiters_00432128[];
extern const char quoted_delimiters_00432130[];
extern const char argument_delimiters_00432134[];
extern const char next_argument_delimiters_0043213c[];
extern const volatile std::uint16_t command_separator_0043213a[];
extern const volatile std::uint16_t argument_separator_00432142[];
extern const volatile std::uint16_t profile_separator_00432144[];
extern const volatile std::uint16_t launch_separator_00432146[];
extern const char window_class_00432148[];
extern const char window_title_00432158[];
extern const char help_file_00432380[];
extern const volatile char question_text_00436841[];
extern const volatile char question_caption_00436842[];
extern std::int32_t volatile board_index_004320f4;
extern std::int32_t volatile fullscreen_004320fc;
extern std::int32_t volatile window_width_00432100;
extern std::int32_t volatile window_height_00432104;
extern std::int32_t volatile window_depth_00432108;
extern std::int32_t volatile software_cursor_00436834;
extern std::int32_t volatile renderer_count_00436c48;
extern std::uint32_t volatile adapter_count_00436c4c;
extern std::uint32_t volatile selected_adapter_00436c50;
extern std::uint8_t volatile adapter_windowed_00436c54;
extern std::uint8_t volatile renderer_windowed_0043237c;
extern char renderer_name_00436720[];
extern const volatile char mode_initial_00436c5c[];
extern const volatile char accepted_mode_initial_00436c5d[];
extern std::int32_t volatile renderer_state_00432378;
extern std::int32_t volatile desktop_depth_004320f8;
extern HWND volatile tooltip_window_00436c58;
extern char* volatile renderer_names_00436848[];
extern const char width_delimiters_0043238c[];
extern const char height_delimiters_00432390[];
extern const char depth_delimiters_00432394[];
extern const char renderer_pattern_00432398[];
extern const char tooltip_class_00432424[];
extern const volatile char error_text_00436843[];
extern const volatile char error_caption_00436844[];
extern const volatile char notice_text_00436845[];
extern const volatile char notice_caption_00436846[];

extern std::int32_t volatile window_top_left_x_00436838;
extern std::int32_t volatile window_top_left_y_0043683c;
extern HMODULE volatile renderer_module_00436c60;
extern HWND volatile renderer_window_00436c64;
extern void* volatile renderer_context_00436c68;
extern void* volatile renderer_collection_00436c6c;
extern void* volatile renderer_image_00436c70;
extern std::int32_t volatile aspect_factor_00436c74;
extern std::int32_t volatile scaled_width_00436c78;
extern std::int32_t volatile original_width_00436c7c;
extern std::int32_t volatile horizontal_offset_00436c80;
extern std::int32_t volatile viewport_right_00436c84;
extern void* volatile renderer_interface_00436c88;
extern std::int32_t volatile viewport_left_0043245c;
extern const volatile double aspect_threshold_0042f2e8;
extern std::int32_t volatile character_width_00433a48;
extern const volatile std::uint8_t* volatile character_classes_0043383c;
extern std::uint32_t volatile locale_enabled_00446f04;
extern long volatile locale_writers_004471f8;
extern long volatile locale_readers_004471fc;
extern LPCRITICAL_SECTION volatile crt_locks_00433608[];
extern DWORD volatile crt_tls_index_00433838;
extern std::uint8_t crt_signal_actions_00433a68[];
extern std::uint8_t volatile clone_reverse_winding_00446874;
extern std::uint32_t volatile clone_index_count_00446878;
extern std::uint32_t volatile clone_indices_00436d98[];
extern char trilist_descriptor_name_004327e8[];
extern char geometry_descriptor_name_00432814[];
extern std::uint8_t trilist_loading_node_00446840[];
extern std::uint8_t geometry_loading_node_00446810[];
extern const std::uintptr_t clone_object_table_0042f744[];
extern const std::uintptr_t clone_base_table_0042f488[];
extern const std::uintptr_t clone_node_base_table_0042f6b8[];
extern const std::uintptr_t clone_node_table_0042f70c[];
extern void* const clone_callback_table_0042f84c[1];
using StampDeletingFunction = void* (__fastcall*)(void*, void*, std::uint32_t);
struct StampParseEntry;
extern StampDeletingFunction const stamp_loader_table_0042f2dc[3];
extern StampParseEntry stamp_parse_list_bytes_00432484[3];
extern std::uint32_t volatile crt_new_handler_enabled_00446ec4;
extern std::uint32_t volatile crt_heap_mode_00447448;
extern HANDLE volatile crt_heap_00447444;
extern std::uint32_t volatile crt_small_heap_limit_00447440;
extern std::uint32_t volatile crt_old_heap_limit_00435dc4;
extern std::uint32_t volatile crt_application_mode_00446cfc;
extern CrtInitializer volatile crt_optional_initializer_00433334;
extern CrtInitializer volatile crt_c_initializers_004320bc[];
extern CrtInitializer volatile crt_c_initializers_end_004320cc[];
extern CrtInitializer volatile crt_cpp_initializers_00432000[];
extern CrtInitializer volatile crt_cpp_initializers_end_004320b8[];
extern std::uint32_t volatile startup_pointer_source_00446ce0;
extern std::uint32_t volatile startup_pointer_snapshot_00446cdc;
extern CrtInitializer volatile* volatile crt_onexit_begin_00448590;
extern CrtInitializer volatile* volatile crt_onexit_end_0044858c;
extern std::uint8_t config_exit_tree_0044687c[];
extern std::uint8_t volatile config_archive_id_guard_004470b5;
extern std::uint8_t volatile config_archive_name_guard_004470b6;
extern std::uint8_t volatile config_loader_flag_004470b7;
extern std::uint8_t volatile config_tree_flag_004470db;
extern std::uint8_t volatile config_shared_flag_004470dc;
extern std::uint8_t volatile config_resource_flag_004470dd;
extern std::uint8_t config_resource_004470e0[];
extern std::int32_t volatile crt_stream_limit_00448580;
extern std::uint8_t volatile* volatile* volatile crt_stream_table_00447564;
alignas(4) extern std::uint8_t volatile crt_inline_stream_records_00433370[0x280];
extern std::uint8_t volatile crt_exit_returning_00446d38;
extern std::uint32_t volatile crt_exit_requested_00446d3c;
extern std::uint32_t volatile crt_exit_completed_00446d40;
extern std::uint32_t volatile crt_character_backend_00446ec8;
extern std::uint32_t volatile crt_mapping_backend_00446f1c;
extern std::uint32_t volatile crt_code_page_00446f14;
extern std::uint32_t volatile crt_console_mode_00433344;
using CrtErrorHook = void(__cdecl*)();
extern CrtErrorHook volatile crt_error_hook_00446eb0;
extern std::uint32_t volatile crt_small_header_count_00447438;
extern void* volatile crt_small_headers_0044743c;
extern void* volatile crt_small_search_00447430;
extern void* volatile crt_small_empty_00447434;
extern std::uint32_t volatile crt_small_empty_page_0044742c;
extern void* volatile crt_old_cursor_00435dc0;
extern std::uint32_t volatile crt_old_empty_pages_00446ebc;
using CrtNewHandler = std::int32_t(__cdecl*)(std::uint32_t);
extern CrtNewHandler volatile crt_new_handler_00446ec0;
extern const char* volatile crt_null_text_00433a60;
extern const WCHAR* volatile crt_null_wide_00433a64;
extern std::uint8_t crt_stdout_00433390[];
extern std::uint8_t crt_stderr_004333b0[];
extern void* volatile crt_descriptor_pages_00447460[];
extern std::uint8_t crt_bad_descriptor_00433af0[];
extern std::uint32_t volatile crt_small_header_capacity_00447428;
extern std::uint32_t volatile crt_descriptor_limit_00447560;
extern std::uint32_t volatile crt_stream_buffer_count_00446d44;
extern void* volatile crt_temporary_stream_buffers_00446eb4[2];
extern std::uint32_t volatile crt_environment_api_00446eac;
extern std::uint32_t volatile crt_signal_action_count_00433aec;
extern std::int32_t volatile crt_float_action_first_00433ae0;
extern std::int32_t volatile crt_float_action_count_00433ae4;
extern std::uint32_t volatile crt_multibyte_initialized_00448588;
extern std::uint8_t volatile crt_multibyte_flags_00447320[];
extern std::uint32_t volatile crt_multibyte_page_00447200;
extern std::uint32_t volatile crt_multibyte_enabled_0044721c;
extern std::uint32_t volatile crt_multibyte_locale_00447424;
extern std::uint32_t volatile crt_multibyte_attributes_00447210[];
extern std::uint32_t volatile crt_multibyte_default_00446ecc;
extern const volatile std::uint8_t crt_multibyte_builtin_masks_00435dd0[];
extern const volatile std::uint8_t crt_multibyte_builtin_pages_00435dd8[];
extern std::uint8_t volatile crt_multibyte_case_00447220[];
extern char* volatile crt_raw_command_line_00448594;
extern char* volatile crt_raw_environment_00446cf4;
extern std::uint32_t volatile crt_windows_build_00446d04;
extern std::uint32_t volatile crt_windows_version_00446d08;
extern std::uint32_t volatile crt_windows_major_00446d0c;
extern std::uint32_t volatile crt_windows_minor_00446d10;
extern char** volatile crt_environment_vector_00446d20;
extern std::uint32_t volatile crt_environment_ready_00448584;
extern char crt_module_path_00446da8[];
extern char* volatile crt_module_name_00446d30;
extern char** volatile crt_argument_vector_00446d18;
extern std::int32_t volatile crt_argument_count_00446d14;
extern LONG volatile crt_locale_users_004471fc;
extern std::uint32_t volatile crt_locale_gate_004471f8;
using CrtInterlockedCounter = LONG(WINAPI*)(LONG volatile*);
extern CrtInterlockedCounter interlocked_increment_iat_0042f07c;
extern CrtInterlockedCounter interlocked_decrement_iat_0042f080;
using CrtGetVersionEx = BOOL(WINAPI*)(OSVERSIONINFOA*);
extern CrtGetVersionEx get_version_ex_iat_0042f09c;
using CrtReadWideEnvironment = LPWCH(WINAPI*)();
using CrtReadAnsiEnvironment = LPCH(WINAPI*)();
using CrtConvertEnvironment = int(WINAPI*)(UINT, DWORD, LPCWCH, int, LPSTR, int, LPCCH, LPBOOL);
extern CrtReadWideEnvironment volatile crt_wide_environment_iat_0042f0b0;
extern CrtReadAnsiEnvironment volatile crt_ansi_environment_iat_0042f0b4;
extern CrtConvertEnvironment volatile crt_convert_environment_iat_0042f0b8;
using CrtInitializeCriticalSection = void(WINAPI*)(LPCRITICAL_SECTION);
extern CrtInitializeCriticalSection volatile crt_initialize_critical_section_iat_0042f0e4;
using CrtReadVersion = DWORD(WINAPI*)();
extern CrtReadVersion volatile crt_version_iat_0042f118;

// Use the loader's cells from kernel32.lib, not separate function pointers.
#pragma comment(linker, "/alternatename:?interlocked_increment_iat_0042f07c@config@menus@nr2003@@3P6GJPCJ@ZA=__imp__InterlockedIncrement@4")
#pragma comment(linker, "/alternatename:?interlocked_decrement_iat_0042f080@config@menus@nr2003@@3P6GJPCJ@ZA=__imp__InterlockedDecrement@4")
#pragma comment(linker, "/alternatename:?get_version_ex_iat_0042f09c@config@menus@nr2003@@3P6GHPAU_OSVERSIONINFOA@@@ZA=__imp__GetVersionExA@4")
#pragma comment(linker, "/alternatename:?crt_wide_environment_iat_0042f0b0@config@menus@nr2003@@3R6GPA_WXZA=__imp__GetEnvironmentStringsW@0")
#pragma comment(linker, "/alternatename:?crt_ansi_environment_iat_0042f0b4@config@menus@nr2003@@3R6GPADXZA=__imp__GetEnvironmentStrings@0")
#pragma comment(linker, "/alternatename:?crt_convert_environment_iat_0042f0b8@config@menus@nr2003@@3R6GHIKPB_WHPADHPBDPAH@ZA=__imp__WideCharToMultiByte@32")
#pragma comment(linker, "/alternatename:?crt_initialize_critical_section_iat_0042f0e4@config@menus@nr2003@@3R6GXPAU_RTL_CRITICAL_SECTION@@@ZA=__imp__InitializeCriticalSection@4")
#pragma comment(linker, "/alternatename:?crt_version_iat_0042f118@config@menus@nr2003@@3R6GKXZA=__imp__GetVersion@0")

using CrtMessageBox = int(WINAPI*)(HWND, const char*, const char*, UINT);
using CrtActiveWindow = HWND(WINAPI*)();
using CrtLastPopup = HWND(WINAPI*)(HWND);
extern CrtMessageBox volatile crt_message_box_00446ed0;
extern CrtActiveWindow volatile crt_active_window_00446ed4;
extern CrtLastPopup volatile crt_last_popup_00446ed8;
extern const char crt_empty_0042fe80[1];
extern const WCHAR crt_empty_wide_0042fe84[1];
extern const char crt_unknown_program_0042fd2c[];
extern const char crt_short_program_0042fd28[];
extern const char crt_error_prefix_0042fd0c[];
extern const char crt_error_break_0042fd08[];
extern const char crt_error_title_0042fce0[];
extern const char crt_user_library_0042fec4[];
extern const char crt_message_box_name_0042feb8[];
extern const char crt_active_window_name_0042fea8[];
extern const char crt_last_popup_name_0042fe94[];
extern const char crt_heap_selection_name_0042fa3c[];
extern const char crt_global_heap_prefix_0042fa24[];

#if !defined(NR2003_CONFIG_ENTRY_ONLY)
const char crt_user_library_0042fec4[] = "user32.dll";
const char crt_message_box_name_0042feb8[] = "MessageBoxA";
const char crt_active_window_name_0042fea8[] = "GetActiveWindow";
const char crt_last_popup_name_0042fe94[] = "GetLastActivePopup";
const char crt_heap_selection_name_0042fa3c[] = "__MSVCRT_HEAP_SELECT";
const char crt_global_heap_prefix_0042fa24[] = "__GLOBAL_HEAP_SELECTED";

const char crt_empty_0042fe80[1] = {0};
const WCHAR crt_empty_wide_0042fe84[1] = {0};
const char crt_unknown_program_0042fd2c[] = "<program name unknown>";
const char crt_short_program_0042fd28[] = "...";
const char crt_error_prefix_0042fd0c[] = "Runtime Error!\n\nProgram: ";
const char crt_error_break_0042fd08[] = "\n\n";
const char crt_error_title_0042fce0[] = "Microsoft Visual C++ Runtime Library";

// Distinct native writable string payloads, including their terminating bytes.
char profile_text_0043217c[] = "app.ini";
char profile_text_00432184[] = "boardIndex";
char profile_text_00432190[] = "Graphics";
char profile_text_0043219c[] = "lastDesktopBPP";
char profile_text_004321ac[] = "Graphics";
char profile_text_004321b8[] = "fullScreen";
char profile_text_004321c4[] = "Graphics";
char profile_text_004321d0[] = "softwareCursor";
char profile_text_004321e0[] = "Graphics";
char profile_text_004321ec[] = "windowWidth";
char profile_text_004321f8[] = "Graphics";
char profile_text_00432204[] = "windowHeight";
char profile_text_00432214[] = "Graphics";
char profile_text_00432220[] = "windowDepth";
char profile_text_0043222c[] = "Graphics";
char profile_text_00432238[] = "lastRendererDLL";
char profile_text_00432248[] = "Graphics";
char profile_text_00432254[] = " \t";
char profile_text_00432258[] = "app.ini";
char profile_text_00432260[] = "lastDesktopBPP";
char profile_text_00432270[] = "Graphics";
char profile_text_0043227c[] = "softwareCursor";
char profile_text_0043228c[] = "Graphics";
char profile_text_00432298[] = "windowDepth";
char profile_text_004322a4[] = "Graphics";
char profile_text_004322b0[] = "windowHeight";
char profile_text_004322c0[] = "Graphics";
char profile_text_004322cc[] = "windowWidth";
char profile_text_004322d8[] = "Graphics";
char profile_text_004322e4[] = "windowTopLeftY";
char profile_text_004322f4[] = "Graphics";
char profile_text_00432300[] = "windowTopLeftX";
char profile_text_00432310[] = "Graphics";
char profile_text_0043231c[] = "fullScreen";
char profile_text_00432328[] = "Graphics";
char profile_text_00432334[] = "boardIndex";
char profile_text_00432340[] = "Graphics";
char profile_text_0043234c[] = "lastRendererDLL";
char profile_text_0043235c[] = "Graphics";
char renderer_initial_00436847[] = "";
char renderer_bind_name_00432460[] = "rendererBind";
char renderer_unbind_name_00432470[] = "rendererUnbind";
char version_private_build_004323a0[] = "PrivateBuild";
char description_delimiters_004323b0[] = "\r\n";
char renderer_type_length_004323b4[] = "Type=Renderer";
char renderer_type_match_004323c4[] = "Type=Renderer";
char description_delimiters_004323d4[] = "\r\n";
char display_name_length_004323d8[] = "DisplayName=";
char display_name_match_004323e8[] = "DisplayName=";
char display_name_skip_004323f8[] = "DisplayName=";
char version_string_prefix_00432408[] = "\\StringFileInfo\\040904B0\\";
char adapter_hardware_hint_00432438[] = "TnL";
char renderer_depth_tag_0043243c[] = "OGL";
char mode_format_00432440[] = "%dx%dx%d";
char copyright_filename_00432368[] = "copyright.stp";
char stamp_path_fallback_0043249c[] = "\\";
alignas(2) char stamp_path_separator_0043249e[] = "\\";

// config.exe 004336D0..00433837. Exact bounded table, including its duplicate key.
std::uint32_t volatile crt_error_map_004336d0[][2] = {
    {0x1u, 0x16u},
    {0x2u, 0x2u},
    {0x3u, 0x2u},
    {0x4u, 0x18u},
    {0x5u, 0xdu},
    {0x6u, 0x9u},
    {0x7u, 0xcu},
    {0x8u, 0xcu},
    {0x9u, 0xcu},
    {0xau, 0x7u},
    {0xbu, 0x8u},
    {0xcu, 0x16u},
    {0xdu, 0x16u},
    {0xfu, 0x2u},
    {0x10u, 0xdu},
    {0x11u, 0x12u},
    {0x12u, 0x2u},
    {0x21u, 0xdu},
    {0x35u, 0x2u},
    {0x41u, 0xdu},
    {0x43u, 0x2u},
    {0x50u, 0x11u},
    {0x52u, 0xdu},
    {0x53u, 0xdu},
    {0x57u, 0x16u},
    {0x59u, 0xbu},
    {0x6cu, 0xdu},
    {0x6du, 0x20u},
    {0x70u, 0x1cu},
    {0x72u, 0x9u},
    {0x6u, 0x16u},
    {0x80u, 0xau},
    {0x81u, 0xau},
    {0x82u, 0x9u},
    {0x83u, 0x16u},
    {0x84u, 0xdu},
    {0x91u, 0x29u},
    {0x9eu, 0xdu},
    {0xa1u, 0x2u},
    {0xa4u, 0xbu},
    {0xa7u, 0xdu},
    {0xb7u, 0x11u},
    {0xceu, 0x2u},
    {0xd7u, 0xbu},
    {0x718u, 0xcu},
};
#endif

using ProfileOpen = std::uint8_t* (__thiscall*)(std::uint8_t*, const char*);
using ProfileGetInteger = std::uint32_t (__thiscall*)(std::uint8_t*, const char*, const char*, std::int32_t*, std::int32_t);
using ProfileGetText = std::uint32_t (__thiscall*)(std::uint8_t*, const char*, const char*, char*, const char*, std::uint32_t);
using ProfileDestroy = void (__thiscall*)(std::uint8_t*);
using ProfileSetInteger = std::uint32_t (__thiscall*)(std::uint8_t*, const char*, const char*, std::int32_t, bool);
using ProfileSetText = std::uint32_t (__thiscall*)(std::uint8_t*, const char*, const char*, const char*, bool);
using ProfileSave = std::uint32_t (__thiscall*)(std::uint8_t*, const char*);
using PersistentRelease = bool (__cdecl*)(void*);

// Use the loader's cells from the x86 rts.lib import library.
extern ProfileOpen volatile profile_open_iat_0042f28c;
extern ProfileGetInteger volatile profile_get_integer_iat_0042f290;
extern ProfileGetText volatile profile_get_text_iat_0042f294;
extern ProfileDestroy volatile profile_destroy_iat_0042f298;
extern ProfileSetInteger volatile profile_set_integer_iat_0042f280;
extern ProfileSetText volatile profile_set_text_iat_0042f284;
extern ProfileSave volatile profile_save_iat_0042f288;
extern PersistentRelease persistent_release_iat_0042f1e4;
#pragma comment(linker, "/alternatename:?profile_open_iat_0042f28c@config@menus@nr2003@@3R6EPAEPAEPBD@ZA=__imp_??0ProgramProfile@@QAE@PBD@Z")
#pragma comment(linker, "/alternatename:?profile_get_integer_iat_0042f290@config@menus@nr2003@@3R6EIPAEPBD1PAHH@ZA=__imp_?GetOption@ProgramProfile@@QAE?AW4success@@PBD0PAJJ@Z")
#pragma comment(linker, "/alternatename:?profile_get_text_iat_0042f294@config@menus@nr2003@@3R6EIPAEPBD1PAD1I@ZA=__imp_?GetOption@ProgramProfile@@QAE?AW4success@@PBD0PAD0K@Z")
#pragma comment(linker, "/alternatename:?profile_destroy_iat_0042f298@config@menus@nr2003@@3R6EXPAE@ZA=__imp_??1ProgramProfile@@UAE@XZ")
#pragma comment(linker, "/alternatename:?profile_set_integer_iat_0042f280@config@menus@nr2003@@3R6EIPAEPBD1H_N@ZA=__imp_?SetOption@ProgramProfile@@QAE?AW4success@@PBD0J_N@Z")
#pragma comment(linker, "/alternatename:?profile_set_text_iat_0042f284@config@menus@nr2003@@3R6EIPAEPBD11_N@ZA=__imp_?SetOption@ProgramProfile@@QAE?AW4success@@PBD00_N@Z")
#pragma comment(linker, "/alternatename:?profile_save_iat_0042f288@config@menus@nr2003@@3R6EIPAEPBD@ZA=__imp_?SaveOptionFile@ProgramProfile@@QAE?AW4success@@PBD@Z")
#pragma comment(linker, "/alternatename:?persistent_release_iat_0042f1e4@config@menus@nr2003@@3P6A_NPAX@ZA=__imp_?release@PersistentObject@@SA_NPAV1@@Z")

char* __cdecl current_directory_00424ac6(char*, std::uint32_t);
char* __cdecl tokenize_command_00424bf9(char*, const char*);
char* __cdecl find_separator_00424ca0(char*, const char*);
std::uint8_t __cdecl load_options_00401c60();
std::uint8_t __cdecl save_options_00401da0();
std::uint8_t __cdecl test_renderer_00402020();
std::uint8_t __cdecl load_copyright_bitmap_00402290();
LRESULT CALLBACK window_proc_00401900(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK dialog_proc_00402970(HWND, UINT, WPARAM, LPARAM);
std::uint8_t __cdecl initialize_dialog_00402e70(HWND);
void __cdecl change_renderer_00402af0(HWND);
std::uint8_t __cdecl change_adapter_00402b70(HWND);
void __cdecl change_mode_00402bd0(HWND);
void __cdecl destroy_dialog_004039f0(HWND);
std::uint8_t __cdecl finish_dialog_00403a40(HWND);
void __fastcall draw_copyright_bitmap_00403d10(void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
std::uint32_t __cdecl clear_adapter_choices_00402b10(HWND);
std::uint32_t __cdecl clear_mode_choices_00402b40(HWND);
std::uint8_t __cdecl update_adapters_00403360(void*);
std::uint8_t __cdecl update_modes_004035f0(void*);
std::uint32_t __cdecl configure_dialog_controls_00403230(HWND);
void __cdecl populate_renderers_00402ec0(HWND);
void __cdecl release_dialog_renderers_00403a00();
std::uint32_t __cdecl parse_mode_00402da0(char*);
void __cdecl crt_lock_00426128(std::uint32_t);
void __cdecl crt_unlock_00426189(std::uint32_t);
char* __cdecl drive_directory_00424aed(std::uint32_t, char*, std::uint32_t);
std::uint8_t* __cdecl crt_thread_data_0042637c();
std::int32_t __cdecl load_renderer_00403f80(const char*);
std::int32_t __cdecl unload_renderer_00404240();
std::int32_t __cdecl begin_renderer_00403ff0(std::uint32_t, std::uint32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t);
std::int32_t __cdecl end_renderer_004041e0();
std::int32_t __cdecl board_factory_00404380(void* volatile*);
std::int32_t __cdecl surface_factory_004043a0(void* volatile*, std::uint32_t);
std::uint8_t __cdecl populate_adapters_004034a0(HWND, void*);
std::uint8_t __cdecl populate_modes_00403780(HWND, void*);
std::uint8_t __cdecl describe_renderer_00403030(const char*, char*);
char* __cdecl allocate_name_00401020(void*);
void __cdecl free_name_00401000(void*);
std::int32_t __cdecl compare_names_0042ded0(const char*, const char*);
std::int32_t __cdecl parse_integer_00424cda(const char*);
std::uint32_t __cdecl attach_tooltip_004032f0(HWND, std::uint32_t, std::uint32_t);
void* __cdecl find_test_image_00402200(std::int32_t, std::int32_t, std::int32_t);
std::int32_t __cdecl accept_test_image_00404400(void*);
void __cdecl viewport_004051c0(std::int32_t, std::int32_t, std::int32_t, std::int32_t);
void __cdecl clear_renderer_004042a0(std::uint32_t, std::uint32_t);
void __cdecl begin_test_00404ec0();
void __cdecl draw_test_00404ed0(void*, std::uint32_t);
std::uint32_t __cdecl finish_test_00404ef0();
std::int32_t __cdecl attach_renderer_window_00404080(HWND, std::uint32_t);
void __cdecl reset_renderer_004044c0();
void __cdecl register_clone_callback_00406080();
void __cdecl register_release_callback_004060a0();
void* __cdecl clone_renderer_object_004169c0(void*, std::uintptr_t);
void __cdecl release_renderer_object_004169f0(void*);
::PersistentObject* __cdecl create_clone_object_0040b620();
void __fastcall initialize_clone_object_00416930(void*, void*, void*, std::uintptr_t);
::PersistentObject* __cdecl create_clone_node_0040b530();
void* __fastcall construct_clone_object_004118b0(void*);
void* __fastcall construct_clone_base_0040bb90(void*);
void* __fastcall construct_clone_node_base_00411150(void*);
void* __fastcall construct_clone_node_00411590(void*);
void __fastcall initialize_clone_node_00411640(void*, void*, const volatile std::uint32_t*, void*);
void __fastcall visit_clone_triangle_00416850(void*, void*, const volatile std::uint32_t*);
void __cdecl register_trilist_descriptor_0040b560();
::PersistentLoadingInfo** __cdecl initialize_trilist_descriptor_0040b570();
void __cdecl register_geometry_descriptor_0040b650();
::PersistentLoadingInfo** __cdecl initialize_geometry_descriptor_0040b660();
std::uint32_t __cdecl classify_character_004263e3(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lower_character_00428f26(std::uint32_t);
void* __cdecl crt_malloc_00425fc5(std::uint32_t);
void __cdecl crt_free_0042af05(void*);
void* __cdecl crt_calloc_00428a5c(std::uint32_t, std::uint32_t);
void __cdecl crt_fatal_error_00424f8a(std::uint32_t);
void __cdecl initialize_thread_data_00426369(void*);
std::uint32_t __cdecl valid_drive_00424bc2(std::uint32_t);
std::uint32_t* __cdecl crt_errno_00426303();
std::uint32_t* __cdecl crt_dos_errno_0042630c();
char* __cdecl copy_string_004261a0(char*, const char*);
std::uint8_t __cdecl read_version_text_00403150(const char*, const char*, char*, std::uint32_t);
std::int32_t __cdecl compare_prefix_00424d70(const char*, const char*, std::uint32_t);
const char* __cdecl find_substring_00424db0(const char*, const char*);
char* __cdecl bounded_copy_00424900(char*, const char*, std::uint32_t);
std::int32_t __cdecl format_text_00424e30(char*, const char*, ...);
std::uint32_t __cdecl classify_multibyte_0042afee(
    std::uint32_t, const void*, std::int32_t, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t __cdecl map_multibyte_0042cc7d(
    std::uint32_t, std::uint32_t, const void*, std::int32_t, void*, std::int32_t, std::uint32_t, std::uint32_t);
void* __cdecl crt_allocate_00425fd7(std::uint32_t, std::uint32_t);
void __cdecl crt_error_banner_004279f4();
void __cdecl crt_error_message_00427a2d(DWORD);
void* __cdecl find_small_block_004299dc(void*);
void __cdecl free_small_block_00429a07(void*, void*);
void* __cdecl find_old_block_0042a737(void*, std::uint32_t*, std::uint32_t*);
void __cdecl free_old_block_0042a78e(std::uint32_t, std::uint32_t, void*);
void* __cdecl allocate_small_block_00429d30(std::uint32_t);
void* __cdecl allocate_old_block_0042a7d3(std::uint32_t);
std::int32_t __cdecl invoke_new_handler_0042aba8(std::uint32_t);
void* __cdecl fill_bytes_00429570(void*, std::int32_t, std::uint32_t);
std::int32_t __cdecl format_stream_00426684(void*, const char*, std::uint32_t);
std::int32_t __cdecl flush_character_0042656c(std::int32_t, void*);
void __cdecl free_small_unlock_0042af6f();
void __cdecl free_old_unlock_0042afc7();
void __cdecl calloc_small_unlock_00428af5();
void __cdecl calloc_old_unlock_00428b7e();
void* __cdecl crt_heap_allocate_00426003(std::uint32_t);
void* __cdecl move_bytes_004295d0(void*, const void*, std::uint32_t);
void* __cdecl create_small_header_0042a039();
std::int32_t __cdecl commit_small_page_0042a0ea(void*);
void* __cdecl allocate_old_span_0042a9db(void*, std::uint32_t, std::uint32_t);
void* __cdecl create_old_region_0042a4db();
void __cdecl release_old_pages_0042a675(std::uint32_t);
std::uint32_t __cdecl string_length_00429910(const char*);
char* __cdecl concat_string_004261b0(char*, const char*);
std::int32_t __cdecl crt_message_box_0042bc67(const char*, const char*, std::uint32_t);
std::int32_t __cdecl bounded_input_length_0042cea1(const void*, std::int32_t);
std::int32_t __cdecl descriptor_is_console_0042b443(std::uint32_t);
void __cdecl allocate_stream_buffer_0042b3ff(void*);
std::int32_t __cdecl write_descriptor_0042b20f(std::uint32_t, const void*, std::uint32_t);
std::int32_t __cdecl seek_descriptor_0042b137(std::uint32_t, std::int32_t, std::uint32_t);
void __cdecl put_format_byte_00426dc5(std::int32_t, void*, std::int32_t*);
void __cdecl repeat_format_byte_00426dfa(std::int32_t, std::int32_t, void*, std::int32_t*);
void __cdecl write_format_bytes_00426e2b(const void*, std::int32_t, void*, std::int32_t*);
std::uint32_t __cdecl read_va_word_00426e63(std::uint32_t volatile*);
std::uint64_t __cdecl read_va_quad_00426e70(std::uint32_t volatile*);
std::uint32_t __cdecl read_va_wide_00426e80(std::uint32_t volatile*);
std::int32_t __cdecl wide_to_multibyte_0042b46c(char*, std::uint32_t);
void __cdecl heap_small_unlock_0042606a();
void __cdecl heap_old_unlock_004260c9();
void __cdecl release_old_region_0042a61f(void*);
void __cdecl lock_descriptor_0042d892(std::uint32_t);
void __cdecl unlock_descriptor_0042d8f1(std::uint32_t);
std::int32_t __cdecl write_descriptor_unlocked_0042b274(std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t __cdecl seek_descriptor_unlocked_0042b19c(std::uint32_t, std::int32_t, std::uint32_t);
std::int32_t __cdecl wide_to_multibyte_unlocked_0042b4c5(std::uint32_t, WCHAR);
HANDLE __cdecl descriptor_handle_0042d850(std::uint32_t);
void __cdecl map_file_error_00426290(std::uint32_t);
std::int32_t __cdecl close_descriptor_0042da4e(std::uint32_t);
std::int32_t __cdecl commit_descriptor_0042cbea(std::uint32_t);
void __cdecl initialize_descriptors_00427496();
std::uint32_t __cdecl select_heap_mode_0042767f();
std::uint32_t __cdecl initialize_heap_004277c7(std::uint32_t);
std::uint32_t __cdecl initialize_small_heap_00429994(std::uint32_t);
const char* __cdecl find_character_004264b0(const char*, std::uint32_t);
void __cdecl image_linker_version_00427652(std::uint32_t*);
std::int32_t __cdecl parse_signed_integer_0042ba4b(const char*, char**, std::int32_t);
std::uint32_t __cdecl parse_integer_bits_0042ba62(
    const char*, char**, std::int32_t, std::uint32_t);
std::int32_t __cdecl upper_character_0042d913(std::int32_t);
std::int32_t __cdecl upper_character_unlocked_0042d982(std::uint32_t);
[[noreturn]] void __cdecl crt_startup_error_00424faf(std::uint32_t);
void __cdecl invoke_initializers_00425553(
    CrtInitializer volatile*, CrtInitializer volatile*);
void __cdecl initialize_onexit_vector_00424a97();
void __cdecl initialize_stream_table_004255a9();
void __cdecl initialize_static_objects_0042544d();
char* __cdecl acquire_environment_00427364();
void* __cdecl copy_bytes_0042abd0(void*, const void*, std::uint32_t);
void __cdecl initialize_crt_locks_004260ff();
std::uint32_t __cdecl initialize_crt_threads_00426315();
void* __cdecl find_exception_action_00426fcc(std::uint32_t, void*);
LONG __cdecl filter_exception_00426e8e(std::uint32_t, EXCEPTION_POINTERS*);
void __cdecl initialize_multibyte_0042ba2f();
std::int32_t __cdecl set_multibyte_page_0042b657(std::int32_t);
std::uint32_t __cdecl classify_multibyte_byte_0042b626(
    std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl is_lead_byte_0042b615(std::uint32_t);
char* __cdecl command_tail_00427006();
void __cdecl clone_environment_0042705e();
void __cdecl initialize_arguments_00427117();
void __cdecl parse_arguments_004271b0(
    const char*, char**, char*, std::uint32_t volatile*, std::uint32_t volatile*);
void __cdecl lock_exit_00425541();
void __cdecl unlock_exit_0042554a();
void __cdecl terminate_runtime_0042549c(std::uint32_t, std::int32_t, std::int32_t);
void __cdecl exit_process_0042547a(std::uint32_t);
void __cdecl quick_exit_process_0042548b(std::uint32_t);
std::uint32_t __cdecl resolve_multibyte_page_0042b804(std::int32_t);
std::uint32_t __cdecl locale_for_page_0042b84e(std::uint32_t);
void __cdecl reset_multibyte_0042b881();
void __cdecl update_multibyte_case_0042b8aa();
char* __stdcall allocate_stamp_path_004063c0(const char*);
std::uint32_t __fastcall create_copyright_dib_00403da0(
    void*, void*, HWND, std::int32_t, std::int32_t, std::int32_t);
std::uint32_t __fastcall parse_stamp_004064c0(void*, void*, unsigned long, ::PapyFile*);
void __fastcall pack_pixel_004025c0(
    std::uint8_t*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint8_t* __fastcall pixel_565_004025e0(void*, void*, std::uint8_t*, std::int32_t, std::int32_t);
std::uint8_t* __fastcall pixel_1555_00402640(void*, void*, std::uint8_t*, std::int32_t, std::int32_t);
std::uint8_t* __fastcall pixel_4444_004026b0(void*, void*, std::uint8_t*, std::int32_t, std::int32_t);
void __fastcall pixel_grey_00402720(void*, void*, std::uint8_t*, std::int32_t, std::int32_t);
void __fastcall pixel_alpha_00402750(void*, void*, std::uint8_t*, std::int32_t, std::int32_t);

#if !defined(NR2003_CONFIG_ENTRY_ONLY)
namespace {

__forceinline const volatile std::uintptr_t* table_of(void* object) {
    return field<const volatile std::uintptr_t*>(object, 0);
}

// The native tooltip call exposes exactly this 44-byte prefix.
struct TooltipPacket {
    std::uint32_t bytes, flags;
    HWND window;
    UINT_PTR id;
    RECT bounds;
    HINSTANCE instance;
    LPSTR text;
    LPARAM data;
};
NR_ASSERT_LAYOUT_32((sizeof(TooltipPacket) == 44), "");
NR_ASSERT_LAYOUT_32((offsetof(TooltipPacket, bounds) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(TooltipPacket, data) == 40), "");

struct CloneVisitorPacket {
    void* const* table;
    void* query;
    void* vertices;
};
struct CloneTrianglePacket {
    std::uint32_t words[15];
};
NR_ASSERT_LAYOUT_32((sizeof(CloneVisitorPacket) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(CloneTrianglePacket) == 60), "");

struct BitmapInfoPacket {
    BITMAPINFOHEADER header;
    RGBQUAD colors[256];
    std::uint8_t remaining_stack[0x1000 - 1064];
};
NR_ASSERT_LAYOUT_32((sizeof(BitmapInfoPacket) == 0x1000), "");
NR_ASSERT_LAYOUT_32((offsetof(BitmapInfoPacket, colors) == 40), "");

#pragma pack(push, 1)
struct StampReadPacket {
    long state;
    std::uint8_t header, pixels;
    void* loader;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(StampReadPacket) == 10), "");
NR_ASSERT_LAYOUT_32((offsetof(StampReadPacket, loader) == 6), "");

// The formatter exposes this 32-byte caller packet, not a host CRT FILE.
struct CrtFormatPacket {
    void* cursor;
    std::int32_t remaining;
    void* base;
    std::uint32_t flags;
    std::uint32_t opaque[4];
};
NR_ASSERT_LAYOUT_32((sizeof(CrtFormatPacket) == 32), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtFormatPacket, flags) == 12), "");

// The reporter's two adjacent native scratch buffers occupy 420 caller bytes.
struct CrtErrorScratch {
    char program[260];
    char message[160];
};
NR_ASSERT_LAYOUT_32((sizeof(CrtErrorScratch) == 420), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtErrorScratch, message) == 260), "");

__forceinline const volatile std::uint8_t* pixel_address(
    void* image, std::int32_t x, std::int32_t y, std::uint32_t pixel_bytes) {
    const auto stride = field<std::uint32_t>(image, 0x0c);
    const auto data = reinterpret_cast<std::uintptr_t>(
        field<const volatile std::uint8_t*>(image, 0x10));
    const auto offset = stride * static_cast<std::uint32_t>(y) +
        static_cast<std::uint32_t>(x) * pixel_bytes;
    return reinterpret_cast<const volatile std::uint8_t*>(data + offset);
}

__forceinline std::size_t text_length(const volatile char* text) {
    std::size_t count = 0;
    while (text[count] != '\0') ++count;
    return count;
}

__forceinline void copy_text(char* output, const volatile char* input) {
    char character;
    do {
        character = *input++;
        *output++ = character;
    } while (character != '\0');
}

__forceinline void append_text(char* output, const volatile char* input) {
    const auto count = text_length(input) + 1u;
    output += text_length(output);
    for (std::size_t i = 0; i < count; ++i) output[i] = input[i];
}

__forceinline void append_word(char* output, const volatile std::uint16_t* word) {
    output += text_length(output);
    const auto value = *word;
    output[0] = static_cast<char>(value);
    output[1] = static_cast<char>(value >> 8);
}
}

// config.exe 00403F80..00403FE2.
__declspec(noinline) std::int32_t __cdecl load_renderer_00403f80(const char* path) {
    if (renderer_interface_00436c88 == nullptr) {
        renderer_context_00436c68 = nullptr;
        renderer_collection_00436c6c = nullptr;
        renderer_image_00436c70 = nullptr;
        const auto module = LoadLibraryA(path);
        renderer_module_00436c60 = module;
        if (module != nullptr) {
            const auto procedure = GetProcAddress(module, renderer_bind_name_00432460);
            if (procedure != nullptr) {
                using Bind = std::int32_t (__cdecl*)(void**);
                if (reinterpret_cast<Bind>(procedure)(
                    const_cast<void**>(&renderer_interface_00436c88)) == 1) return 1;
            }
        }
        unload_renderer_00404240();
    }
    return 0;
}

// config.exe 00403FF0..00404073. Read the attach byte after configuration.
__declspec(noinline) std::int32_t __cdecl begin_renderer_00403ff0(
    std::uint32_t volatile attach, std::uint32_t volatile mode,
    std::int32_t volatile third, std::int32_t volatile fourth,
    std::int32_t volatile fifth, std::int32_t volatile sixth,
    std::uint32_t volatile seventh) {
    renderer_window_00436c64 = nullptr;
    HWND window = field<HWND>(::rtsGetHandle(), 0);
    renderer_window_00436c64 = window;
    if (window == nullptr) {
        window = GetActiveWindow();
        renderer_window_00436c64 = window;
        if (window == nullptr) return 0;
    }
    const auto captured_seventh = seventh;
    const auto captured_sixth = sixth;
    auto* renderer = renderer_interface_00436c88;
    const auto captured_fifth = fifth;
    const auto table = table_of(renderer);
    const auto captured_fourth = fourth;
    const auto captured_third = third;
    const auto captured_mode = mode;
    using Configure = std::uint32_t (__thiscall*)(void*, std::uint32_t, HWND,
        std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Configure>(table[0x38 / 4])(renderer, captured_mode, window,
        captured_third, captured_fourth, captured_fifth, captured_sixth, captured_seventh, 1);
    std::int32_t result = 1;
    if (*reinterpret_cast<const volatile std::uint8_t*>(&attach) != 0) {
        result = attach_renderer_window_00404080(renderer_window_00436c64, captured_mode);
    }
    register_clone_callback_00406080();
    register_release_callback_004060a0();
    return result;
}

// config.exe 00404080..0040414B.
__declspec(noinline) std::int32_t __cdecl attach_renderer_window_00404080(
    HWND window, std::uint32_t volatile mode) {
    if (*reinterpret_cast<const volatile std::uint8_t*>(&mode) != 0) {
        HWND parent = GetParent(window);
        if (parent == nullptr) parent = GetDesktopWindow();
        RECT rectangle;
        GetWindowRect(parent, &rectangle);
        const auto width = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(rectangle.right) - static_cast<std::uint32_t>(rectangle.left));
        const auto height = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(rectangle.bottom) - static_cast<std::uint32_t>(rectangle.top) - 1u);
        SetWindowPos(window, HWND_TOPMOST, 0, 1, width, height, 0x41a);
    }
    ShowWindow(window, 1);
    UpdateWindow(window);
    ShowWindow(window, 1);
    auto* renderer = renderer_interface_00436c88;
    using Create = void* (__thiscall*)(void*, HWND);
    auto* context = reinterpret_cast<Create>(table_of(renderer)[1])(renderer, window);
    renderer_context_00436c68 = context;
    if (context != nullptr) {
        renderer = renderer_interface_00436c88;
        using Select = std::int32_t (__thiscall*)(void*, void*);
        if (reinterpret_cast<Select>(table_of(renderer)[0x1c / 4])(renderer, context) != 0) return 1;
        renderer = renderer_interface_00436c88;
        reinterpret_cast<Select>(table_of(renderer)[0x1c / 4])(renderer, nullptr);
        renderer = renderer_interface_00436c88;
        context = renderer_context_00436c68;
        using Release = void (__thiscall*)(void*, void*);
        reinterpret_cast<Release>(table_of(renderer)[2])(renderer, context);
        renderer_context_00436c68 = nullptr;
    }
    return 0;
}

// config.exe 004041E0..0040423E.
__declspec(noinline) std::int32_t __cdecl end_renderer_004041e0() {
    if (renderer_context_00436c68 != nullptr) {
        auto* renderer = renderer_interface_00436c88;
        using Select = void (__thiscall*)(void*, void*);
        reinterpret_cast<Select>(table_of(renderer)[0x1c / 4])(renderer, nullptr);
        renderer = renderer_interface_00436c88;
        auto* context = renderer_context_00436c68;
        using Release = void (__thiscall*)(void*, void*);
        reinterpret_cast<Release>(table_of(renderer)[2])(renderer, context);
        renderer_context_00436c68 = nullptr;
    }
    reset_renderer_004044c0();
    auto* collection = renderer_collection_00436c6c;
    if (collection != nullptr) {
        using Release = void (__thiscall*)(void*);
        reinterpret_cast<Release>(table_of(collection)[1])(collection);
    }
    renderer_collection_00436c6c = nullptr;
    renderer_context_00436c68 = nullptr;
    return 1;
}

// config.exe 00404240..00404298.
__declspec(noinline) std::int32_t __cdecl unload_renderer_00404240() {
    auto* collection = renderer_collection_00436c6c;
    if (collection != nullptr) {
        using Release = void (__thiscall*)(void*);
        reinterpret_cast<Release>(table_of(collection)[1])(collection);
    }
    const auto module = renderer_module_00436c60;
    renderer_collection_00436c6c = nullptr;
    if (module != nullptr) {
        const auto procedure = GetProcAddress(module, renderer_unbind_name_00432470);
        if (procedure != nullptr) {
            using Unbind = void (__cdecl*)();
            reinterpret_cast<Unbind>(procedure)();
        }
        FreeLibrary(renderer_module_00436c60);
    }
    renderer_interface_00436c88 = nullptr;
    renderer_module_00436c60 = nullptr;
    renderer_window_00436c64 = nullptr;
    return 1;
}

// config.exe 004042A0..004042B8. Actual OGL slot EC changes texture priority.
__declspec(noinline) void __cdecl clear_renderer_004042a0(std::uint32_t first, std::uint32_t second) {
    auto* renderer = renderer_interface_00436c88;
    using Set = void (__thiscall*)(void*, std::uint32_t, std::uint32_t);
    reinterpret_cast<Set>(table_of(renderer)[0xec / 4])(renderer, first, second);
}

// config.exe 00404380..0040439C.
__declspec(noinline) std::int32_t __cdecl board_factory_00404380(void* volatile* output) {
    *output = nullptr;
    auto* renderer = renderer_interface_00436c88;
    using Query = std::int32_t (__thiscall*)(void*, void* volatile*);
    return reinterpret_cast<Query>(table_of(renderer)[0x34 / 4])(renderer, output) == 1 ? 1 : 0;
}

// config.exe 004043A0..004043EA.
__declspec(noinline) std::int32_t __cdecl surface_factory_004043a0(
    void* volatile* output, std::uint32_t volatile force) {
    auto* collection = renderer_collection_00436c6c;
    if (collection != nullptr) {
        if (*reinterpret_cast<const volatile std::uint8_t*>(&force) == 0) {
            *output = collection;
            return 1;
        }
        using Release = void (__thiscall*)(void*);
        reinterpret_cast<Release>(table_of(collection)[1])(collection);
        renderer_collection_00436c6c = nullptr;
    }
    auto* renderer = renderer_interface_00436c88;
    using Query = std::int32_t (__thiscall*)(void*, void* volatile*);
    if (reinterpret_cast<Query>(table_of(renderer)[0x30 / 4])(
        renderer, &renderer_collection_00436c6c) != 1) return 0;
    *output = renderer_collection_00436c6c;
    return 1;
}

// config.exe 00404400..004044B9. Do not guard the native integer division.
__declspec(noinline) std::int32_t __cdecl accept_test_image_00404400(void* image) {
    auto* renderer = renderer_interface_00436c88;
    if (renderer == nullptr || renderer_context_00436c68 == nullptr) return 0;
    using Select = void* (__thiscall*)(void*, void*);
    auto* context = reinterpret_cast<Select>(table_of(renderer)[0x40 / 4])(renderer, image);
    if (context == nullptr) return 0;
    renderer_image_00436c70 = image;
    using Dimension = std::int32_t (__thiscall*)(void*);
    const auto height = reinterpret_cast<Dimension>(table_of(image)[1])(image);
    const auto width = reinterpret_cast<Dimension>(table_of(image)[0])(image);
    if (static_cast<double>(width) / static_cast<double>(height) >= aspect_threshold_0042f2e8) {
        original_width_00436c7c = width;
        const auto scaled = static_cast<std::int32_t>(static_cast<std::uint32_t>(height) * 4u) / 3;
        scaled_width_00436c78 = scaled;
        horizontal_offset_00436c80 = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(width) - static_cast<std::uint32_t>(scaled)) / 2;
        aspect_factor_00436c74 = width / scaled;
    }
    renderer_context_00436c68 = context;
    return 1;
}

// The three native zero-word tails must match their actual object bytes.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// config.exe 004044C0..004044CA.
__declspec(noinline) void __cdecl reset_renderer_004044c0() {
    auto* renderer = renderer_interface_00436c88;
    using Reset = void (__thiscall*)(void*);
    const auto table = *static_cast<Reset const* volatile*>(renderer);
    table[0x44 / 4](renderer);
}

// config.exe 00404EC0..00404ECD.
__declspec(noinline) void __cdecl begin_test_00404ec0() {
    auto* renderer = renderer_interface_00436c88;
    using Begin = void (__thiscall*)(void*);
    const auto table = *static_cast<Begin const* volatile*>(renderer);
    table[0xe8 / 4](renderer);
}

// config.exe 00404EF0..00404EFD.
__declspec(noinline) std::uint32_t __cdecl finish_test_00404ef0() {
    auto* renderer = renderer_interface_00436c88;
    using Finish = std::uint32_t (__thiscall*)(void*);
    const auto table = *static_cast<Finish const* volatile*>(renderer);
    return table[0xc4 / 4](renderer);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// config.exe 00404ED0..00404EEF.
__declspec(noinline) void __cdecl draw_test_00404ed0(void* first, std::uint32_t second) {
    auto* renderer = renderer_interface_00436c88;
    const auto table = table_of(renderer);
    auto* image = renderer_image_00436c70;
    using Draw = std::uint32_t (__thiscall*)(void*, void*, void*, std::uint32_t);
    reinterpret_cast<Draw>(table[0xe4 / 4])(renderer, image, first, second);
}

// config.exe 004051C0..0040520C.
__declspec(noinline) void __cdecl viewport_004051c0(
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
    auto* renderer = renderer_interface_00436c88;
    using Set = std::uint32_t (__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    reinterpret_cast<Set>(table_of(renderer)[0x0c / 4])(renderer, x, y, width, height);
    if (aspect_factor_00436c74 != 0) {
        if (x < viewport_left_0043245c) viewport_left_0043245c = x;
        const auto right = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(width));
        if (viewport_right_00436c84 < right) viewport_right_00436c84 = right;
    }
}

// config.exe 00406080..00406093.
__declspec(noinline) void __cdecl register_clone_callback_00406080() {
    auto* renderer = renderer_interface_00436c88;
    using Register = void (__thiscall*)(void*, decltype(&clone_renderer_object_004169c0));
    reinterpret_cast<Register>(table_of(renderer)[0x1f4 / 4])(renderer, clone_renderer_object_004169c0);
}

// config.exe 004060A0..004060B3.
__declspec(noinline) void __cdecl register_release_callback_004060a0() {
    auto* renderer = renderer_interface_00436c88;
    using Register = void (__thiscall*)(void*, decltype(&release_renderer_object_004169f0));
    reinterpret_cast<Register>(table_of(renderer)[0x1f8 / 4])(renderer, release_renderer_object_004169f0);
}

// config.exe 004169C0..004169E0. Read both public words after allocation.
__declspec(noinline) void* __cdecl clone_renderer_object_004169c0(
    void* volatile source, std::uintptr_t volatile context) {
    auto* object = create_clone_object_0040b620();
    if (object != nullptr) {
        const auto captured_context = context;
        auto* captured_source = source;
        initialize_clone_object_00416930(object, nullptr, captured_source, captured_context);
    }
    return object;
}

// config.exe 004169F0..00416A01. Keep the original public pointer home.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) void __cdecl release_renderer_object_004169f0(void* volatile object) {
    auto* captured = object;
    if (captured != nullptr) {
        persistent_release_iat_0042f1e4(captured);
    }
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// config.exe 00401000..00401011. The import receives the original public word.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) void __cdecl free_name_00401000(void* volatile object) {
    auto* captured = object;
    if (captured != nullptr) ::_memFree(captured);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// config.exe 00401020..0040103C. One public word is both size and output storage.
__declspec(noinline) char* __cdecl allocate_name_00401020(void* word) {
    const auto bytes = static_cast<unsigned long>(reinterpret_cast<std::uintptr_t>(word));
    const auto status = ::_memAlloc(&word, bytes);
    const auto allocated = reinterpret_cast<std::uintptr_t>(word);
    const auto mask = 0u - static_cast<std::uint32_t>(static_cast<int>(status) != 0);
    return reinterpret_cast<char*>(allocated & mask);
}

// config.exe 004032F0..0040335B. Its final packet word is not initialized.
__declspec(noinline) std::uint32_t __cdecl attach_tooltip_004032f0(
    HWND dialog, std::uint32_t control_id, std::uint32_t text_id) {
    auto* control = GetDlgItem(dialog, static_cast<int>(control_id));
    LRESULT result = 0;
    if (control != nullptr) {
        TooltipPacket information;
        information.instance = instance_00436824;
        information.bytes = 44;
        information.flags = 0x11;
        information.window = control;
        information.id = reinterpret_cast<UINT_PTR>(control);
        information.text = reinterpret_cast<LPSTR>(text_id);
        GetClientRect(control, &information.bounds);
        result = SendMessageA(tooltip_window_00436c58, 0x404, 0,
            reinterpret_cast<LPARAM>(&information));
    }
    return (static_cast<std::uint32_t>(result) & 0xffffff00u) | 1u;
}

// config.exe 0042DED0..0042DF9F. Locale folding retains each complete word.
__declspec(noinline) std::int32_t __cdecl compare_names_0042ded0(
    const char* first, const char* second) {
    auto* left = reinterpret_cast<const volatile std::uint8_t*>(first);
    auto* right = reinterpret_cast<const volatile std::uint8_t*>(second);
    if (locale_enabled_00446f04 == 0) {
        for (;;) {
            auto right_byte = *right++;
            auto left_byte = *left++;
            if (left_byte != right_byte) {
                if (static_cast<std::uint8_t>(right_byte - 0x41u) < 26u)
                    right_byte = static_cast<std::uint8_t>(right_byte + 0x20u);
                if (static_cast<std::uint8_t>(left_byte - 0x41u) < 26u)
                    left_byte = static_cast<std::uint8_t>(left_byte + 0x20u);
                if (left_byte != right_byte) return left_byte < right_byte ? -1 : 1;
            }
            if (right_byte == 0) return 0;
        }
    }
    InterlockedIncrement(&locale_readers_004471fc);
    const auto locked = locale_writers_004471f8 > 0;
    if (locked) {
        InterlockedDecrement(&locale_readers_004471fc);
        crt_lock_00426128(0x13);
    }
    std::uint32_t right_word = 0xff;
    std::uint32_t left_word = 0;
    std::int32_t result;
    for (;;) {
        if ((right_word & 0xffu) == 0) {
            result = static_cast<std::int32_t>(right_word);
            break;
        }
        right_word = (right_word & 0xffffff00u) | *right++;
        left_word = (left_word & 0xffffff00u) | *left++;
        if (static_cast<std::uint8_t>(left_word) == static_cast<std::uint8_t>(right_word))
            continue;
        const auto queued_right = right_word;
        left_word = lower_character_00428f26(left_word);
        right_word = lower_character_00428f26(queued_right);
        if (static_cast<std::uint8_t>(left_word) != static_cast<std::uint8_t>(right_word)) {
            result = static_cast<std::uint8_t>(left_word) < static_cast<std::uint8_t>(right_word) ? -1 : 1;
            break;
        }
    }
    if (locked) crt_unlock_00426189(0x13);
    else InterlockedDecrement(&locale_readers_004471fc);
    return result;
}

// config.exe 00424CDA..00424D64. Decimal accumulation wraps as a native word.
__declspec(noinline) std::int32_t __cdecl parse_integer_00424cda(const char* text) {
    auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
    for (;;) {
        std::uint32_t classification;
        if (character_width_00433a48 <= 1) {
            const auto character = *cursor;
            auto* classes = character_classes_0043383c;
            classification = classes[character * 2u] & 8u;
        } else {
            classification = classify_character_004263e3(*cursor, 8);
        }
        if (classification == 0) break;
        ++cursor;
    }
    auto character = static_cast<std::uint32_t>(*cursor++);
    const auto sign = character;
    if (sign == 0x2d || sign == 0x2b) character = *cursor++;
    std::uint32_t value = 0;
    for (;;) {
        std::uint32_t classification;
        if (character_width_00433a48 <= 1) {
            auto* classes = character_classes_0043383c;
            classification = classes[character * 2u] & 4u;
        } else {
            classification = classify_character_004263e3(character, 4);
        }
        if (classification == 0) break;
        value = value * 10u + character - 0x30u;
        character = *cursor++;
    }
    return static_cast<std::int32_t>(sign == 0x2d ? 0u - value : value);
}

// config.exe 004263E3..00426457. The upper public argument half is the API output.
__declspec(noinline) std::uint32_t __cdecl classify_character_004263e3(
    std::uint32_t character, std::uint32_t volatile mask) {
    if (character + 1u <= 0x100u) {
        const auto address = reinterpret_cast<std::uintptr_t>(character_classes_0043383c) +
            (character << 1);
        const auto classification = *reinterpret_cast<const volatile std::uint16_t*>(address);
        return classification & mask;
    }
    std::uint8_t input[3];
    const auto high = static_cast<std::uint8_t>(character >> 8);
    auto* classes = character_classes_0043383c;
    std::int32_t bytes;
    if ((classes[high * 2u + 1u] & 0x80u) != 0) {
        input[0] = high;
        input[1] = static_cast<std::uint8_t>(character);
        input[2] = 0;
        bytes = 2;
    } else {
        input[0] = static_cast<std::uint8_t>(character);
        input[1] = 0;
        bytes = 1;
    }
    auto* output = reinterpret_cast<std::uint8_t*>(&character) + 2;
    if (classify_multibyte_0042afee(1, input, bytes, output, 0, 0, 1) == 0) return 0;
    return (character >> 16) & mask;
}

// config.exe 00428F26..00428FF0. Mapping changes bytes in the public word.
__declspec(noinline) std::uint32_t __cdecl lower_character_00428f26(
    std::uint32_t character) {
    if (locale_enabled_00446f04 == 0) {
        return character >= 0x41u && character <= 0x5au ? character + 0x20u : character;
    }
    const auto original = character;
    if (static_cast<std::int32_t>(original) < 0x100) {
        std::uint32_t uppercase;
        if (character_width_00433a48 > 1) {
            uppercase = classify_character_004263e3(original, 1);
        } else {
            const auto address = reinterpret_cast<std::uintptr_t>(character_classes_0043383c) +
                (original << 1);
            uppercase = *reinterpret_cast<const volatile std::uint8_t*>(address) & 1u;
        }
        if (uppercase == 0) return original;
    }
    const auto high = static_cast<std::uint8_t>(original >> 8);
    auto* classes = character_classes_0043383c;
    auto* input = reinterpret_cast<std::uint8_t*>(&character);
    std::int32_t bytes;
    if ((classes[high * 2u + 1u] & 0x80u) != 0) {
        input[0] = high;
        input[1] = static_cast<std::uint8_t>(original);
        input[2] = 0;
        bytes = 2;
    } else {
        input[0] = static_cast<std::uint8_t>(original);
        input[1] = 0;
        bytes = 1;
    }
    std::uint8_t output[3];
    const auto written = map_multibyte_0042cc7d(
        locale_enabled_00446f04, 0x100, input, bytes, output, 3, 0, 1);
    if (written == 0) return original;
    if (written == 1) return output[0];
    return static_cast<std::uint32_t>(output[1]) << 8 | output[0];
}

// config.exe 00425FC5..00425FD6.
__declspec(noinline) void* __cdecl crt_malloc_00425fc5(std::uint32_t bytes) {
    return crt_allocate_00425fd7(bytes, crt_new_handler_enabled_00446ec4);
}

// config.exe 0042AF6F..0042AF77 and0042AFC7..0042AFCF.
__declspec(noinline) void __cdecl free_small_unlock_0042af6f() {
    crt_unlock_00426189(9);
}
__declspec(noinline) void __cdecl free_old_unlock_0042afc7() {
    crt_unlock_00426189(9);
}

// config.exe 00428AF5..00428AFD and00428B7E..00428B86.
__declspec(noinline) void __cdecl calloc_small_unlock_00428af5() {
    crt_unlock_00426189(9);
}
__declspec(noinline) void __cdecl calloc_old_unlock_00428b7e() {
    crt_unlock_00426189(9);
}

// config.exe 0042AF05..0042AFED. Both lock regions have real unwind cleanup.
__declspec(noinline) void __cdecl crt_free_0042af05(void* volatile memory) {
    auto* const original = memory;
    if (original == nullptr) return;
    auto* fallback = original;
    const auto mode = crt_heap_mode_00447448;
    if (mode == 3) {
        void* block = nullptr;
        crt_lock_00426128(9);
        {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() {
            free_small_unlock_0042af6f();
        });
            block = find_small_block_004299dc(original);
            if (block != nullptr) free_small_block_00429a07(block, original);
        }
        if (block != nullptr) return;
        fallback = memory;
    } else if (mode == 2) {
        std::uint32_t first, second;
        void* block = nullptr;
        crt_lock_00426128(9);
        {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() {
            free_old_unlock_0042afc7();
        });
            block = find_old_block_0042a737(original, &first, &second);
            if (block != nullptr) free_old_block_0042a78e(first, second, block);
        }
        if (block != nullptr) return;
        fallback = memory;
    }
    HeapFree(crt_heap_00447444, 0, fallback);
}

// config.exe 00428A5C..00428B98. Product wraps; only the request is rounded.
__declspec(noinline) void* __cdecl crt_calloc_00428a5c(
    std::uint32_t count, std::uint32_t volatile element_bytes) {
    const auto product = count * element_bytes;
    element_bytes = product;
    auto request = product;
    if (request <= 0xffffffe0u) {
        if (request == 0) request = 1;
        request = (request + 15u) & 0xfffffff0u;
        element_bytes = request;
    }
    for (;;) {
        void* result = nullptr;
        if (request <= 0xffffffe0u) {
            const auto mode = crt_heap_mode_00447448;
            if (mode == 3) {
                if (product <= crt_small_heap_limit_00447440) {
                    crt_lock_00426128(9);
                    {
    auto _nr_finally_2 = ::nr::make_scope_exit([&]() {
                        calloc_small_unlock_00428af5();
                    });
                        result = allocate_small_block_00429d30(product);
                    }
                    if (result != nullptr) fill_bytes_00429570(result, 0, product);
                }
            } else if (mode == 2 && request <= crt_old_heap_limit_00435dc4) {
                crt_lock_00426128(9);
                {
    auto _nr_finally_3 = ::nr::make_scope_exit([&]() {
                    calloc_old_unlock_00428b7e();
                });
                    result = allocate_old_block_0042a7d3(request >> 4);
                }
                if (result != nullptr) fill_bytes_00429570(result, 0, request);
            }
            if (result == nullptr) result = HeapAlloc(crt_heap_00447444, 8, request);
        }
        if (result != nullptr) return result;
        if (crt_new_handler_enabled_00446ec4 == 0) return nullptr;
        if (invoke_new_handler_0042aba8(request) == 0) return nullptr;
    }
}

// config.exe 00424F8A..00424FAE. The real exit cell may return; both queued words are dropped.
__declspec(noinline) void __cdecl crt_fatal_error_00424f8a(
    std::uint32_t volatile message) {
    if (crt_application_mode_00446cfc == 1) crt_error_banner_004279f4();
    crt_error_message_00427a2d(message);
    crt_exit_00433340(0xff);
}

// config.exe 00424FAF..00424FD1. This path calls the real nonreturning OS exit.
[[noreturn]] __declspec(noinline) void __cdecl crt_startup_error_00424faf(
    std::uint32_t volatile message) {
    if (crt_application_mode_00446cfc == 1) crt_error_banner_004279f4();
    crt_error_message_00427a2d(message);
    ExitProcess(0xff);
}

// config.exe 00425553..0042556C. Each actual callback word is loaded just before use.
__declspec(noinline) void __cdecl invoke_initializers_00425553(
    CrtInitializer volatile* first, CrtInitializer volatile* volatile end) {
    while (reinterpret_cast<std::uintptr_t>(first) < reinterpret_cast<std::uintptr_t>(end)) {
        const auto callback = *first;
        if (callback != nullptr) callback();
        first = reinterpret_cast<CrtInitializer volatile*>(
            reinterpret_cast<std::uintptr_t>(first) + 4u);
    }
}

// config.exe 00424A97..00424AC5. The first entry precedes the final begin reload.
__declspec(noinline) void __cdecl initialize_onexit_vector_00424a97() {
    auto* vector = static_cast<CrtInitializer volatile*>(crt_malloc_00425fc5(0x80));
    crt_onexit_begin_00448590 = vector;
    if (vector == nullptr) {
        crt_fatal_error_00424f8a(0x18);
        vector = crt_onexit_begin_00448590;
    }
    *reinterpret_cast<volatile std::uint32_t*>(vector) &= 0u;
    crt_onexit_end_0044858c = crt_onexit_begin_00448590;
}

// config.exe 004255A9..00425650. Twenty bounded records are not a FILE class size.
__declspec(noinline) void __cdecl initialize_stream_table_004255a9() {
    auto capacity = crt_stream_limit_00448580;
    if (capacity == 0) {
        capacity = 0x200;
        crt_stream_limit_00448580 = capacity;
    } else if (capacity < 0x14) {
        capacity = 0x14;
        crt_stream_limit_00448580 = capacity;
    }
    auto* table = static_cast<std::uint8_t volatile* volatile*>(
        crt_calloc_00428a5c(static_cast<std::uint32_t>(capacity), 4));
    crt_stream_table_00447564 = table;
    if (table == nullptr) {
        crt_stream_limit_00448580 = 0x14;
        table = static_cast<std::uint8_t volatile* volatile*>(crt_calloc_00428a5c(0x14, 4));
        crt_stream_table_00447564 = table;
        if (table == nullptr) crt_fatal_error_00424f8a(0x1a);
    }
    for (std::uint32_t index = 0; index < 0x14; ++index) {
        auto* const current_table = crt_stream_table_00447564;
        current_table[index] = crt_inline_stream_records_00433370 + index * 0x20u;
    }
    for (std::uint32_t index = 0; index < 3; ++index) {
        auto* const page = static_cast<std::uint8_t*>(crt_descriptor_pages_00447460[index >> 5]);
        const auto handle = field<std::uint32_t>(page, (index & 0x1fu) * 0x24u);
        if (handle == 0 || handle == 0xffffffffu) {
            *reinterpret_cast<volatile std::uint32_t*>(
                crt_inline_stream_records_00433370 + index * 0x20u + 0x10u) |= 0xffffffffu;
        }
    }
}

// config.exe 0042544D..00425479. These are real native callback ranges, not new tables.
__declspec(noinline) void __cdecl initialize_static_objects_0042544d() {
    const auto optional = crt_optional_initializer_00433334;
    if (optional != nullptr) optional();
    invoke_initializers_00425553(crt_c_initializers_004320bc, crt_c_initializers_end_004320cc);
    invoke_initializers_00425553(crt_cpp_initializers_00432000, crt_cpp_initializers_end_004320b8);
}

// config.exe 00427364..00427495. Preserve the native W/A cache and one captured converter.
__declspec(noinline) char* __cdecl acquire_environment_00427364() {
    auto mode = crt_environment_api_00446eac;
    const auto get_wide = crt_wide_environment_iat_0042f0b0;
    LPWCH wide = nullptr;
    LPCH ansi = nullptr;
    if (mode == 0) {
        wide = get_wide();
        if (wide != nullptr) {
            crt_environment_api_00446eac = 1;
            mode = 1;
        } else {
            ansi = crt_ansi_environment_iat_0042f0b4();
            if (ansi == nullptr) return nullptr;
            crt_environment_api_00446eac = 2;
            mode = 2;
        }
    }
    if (mode == 1) {
        if (wide == nullptr) {
            wide = get_wide();
            if (wide == nullptr) return nullptr;
        }
        const volatile WCHAR* cursor = wide;
        while (*cursor != 0) {
            do { ++cursor; } while (*cursor != 0);
            ++cursor;
        }
        const auto distance = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(cursor) - reinterpret_cast<std::uintptr_t>(wide));
        const auto characters = (distance >> 1) + 1;
        const auto convert = crt_convert_environment_iat_0042f0b8;
        const auto bytes = convert(0, 0, wide, characters, nullptr, 0, nullptr, nullptr);
        char* result = nullptr;
        if (bytes != 0) {
            result = static_cast<char*>(crt_malloc_00425fc5(static_cast<std::uint32_t>(bytes)));
            if (result != nullptr &&
                convert(0, 0, wide, characters, result, bytes, nullptr, nullptr) == 0) {
                crt_free_0042af05(result);
                result = nullptr;
            }
        }
        FreeEnvironmentStringsW(wide);
        return result;
    }
    if (mode == 2) {
        if (ansi == nullptr) {
            ansi = crt_ansi_environment_iat_0042f0b4();
            if (ansi == nullptr) return nullptr;
        }
        const volatile char* cursor = ansi;
        while (*cursor != 0) {
            do { ++cursor; } while (*cursor != 0);
            ++cursor;
        }
        const auto bytes = static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(cursor) - reinterpret_cast<std::uintptr_t>(ansi)) + 1u;
        auto* const result = static_cast<char*>(crt_malloc_00425fc5(bytes));
        if (result != nullptr) copy_bytes_0042abd0(result, ansi, bytes);
        FreeEnvironmentStringsA(ansi);
        return result;
    }
    return nullptr;
}

// config.exe 004260FF..00426127. One captured target, four freshly read native lock cells.
__declspec(noinline) void __cdecl initialize_crt_locks_004260ff() {
    const auto initialize = crt_initialize_critical_section_iat_0042f0e4;
    initialize(crt_locks_00433608[17]);
    initialize(crt_locks_00433608[13]);
    initialize(crt_locks_00433608[9]);
    initialize(crt_locks_00433608[1]);
}

// config.exe 00426315..00426368. Failed TLS publication does not free the allocation.
__declspec(noinline) std::uint32_t __cdecl initialize_crt_threads_00426315() {
    initialize_crt_locks_004260ff();
    const auto index = TlsAlloc();
    crt_tls_index_00433838 = index;
    if (index == TLS_OUT_OF_INDEXES) return 0;
    auto* const data = crt_calloc_00428a5c(1, 0x74);
    if (data == nullptr || TlsSetValue(crt_tls_index_00433838, data) == 0) return 0;
    initialize_thread_data_00426369(data);
    const auto thread = GetCurrentThreadId();
    field<DWORD>(data, 4) |= 0xffffffffu;
    field<DWORD>(data, 0) = thread;
    return 1;
}

// config.exe 00426FCC..00427005. The first record is read even when the count is zero.
__declspec(noinline) void* __cdecl find_exception_action_00426fcc(
    std::uint32_t code, void* table) {
    const auto begin = reinterpret_cast<std::uintptr_t>(table);
    const auto count = crt_signal_action_count_00433aec;
    auto cursor = begin;
    if (*reinterpret_cast<const volatile std::uint32_t*>(cursor) != code) {
        const auto end = begin + count * 12u;
        do {
            cursor += 12u;
            if (cursor >= end) break;
        } while (*reinterpret_cast<const volatile std::uint32_t*>(cursor) != code);
    }
    if (cursor >= begin + count * 12u ||
        *reinterpret_cast<const volatile std::uint32_t*>(cursor) != code) return nullptr;
    return reinterpret_cast<void*>(cursor);
}

// config.exe 00426E8E..00426FCB. The action cell supplies the real one/two-word callback.
__declspec(noinline) LONG __cdecl filter_exception_00426e8e(
    std::uint32_t code, EXCEPTION_POINTERS* volatile context) {
    auto* const data = crt_thread_data_0042637c();
    auto* const action = find_exception_action_00426fcc(code, field<void*>(data, 0x50));
    if (action == nullptr) return UnhandledExceptionFilter(context);
    const auto handler = field<std::uintptr_t>(action, 8);
    if (handler == 0) return UnhandledExceptionFilter(context);
    if (handler == 5) {
        field<std::uint32_t>(action, 8) &= 0u;
        return 1;
    }
    if (handler == 1) return -1;
    const auto old_context = field<std::uint32_t>(data, 0x54);
    field<EXCEPTION_POINTERS*>(data, 0x54) = context;
    const auto signal = field<std::int32_t>(action, 4);
    if (signal == 8) {
        auto first = static_cast<std::uint32_t>(crt_float_action_first_00433ae0);
        auto end = first + static_cast<std::uint32_t>(crt_float_action_count_00433ae4);
        if (static_cast<std::int32_t>(first) < static_cast<std::int32_t>(end)) {
            auto offset = first * 12u;
            do {
                const auto table = reinterpret_cast<std::uintptr_t>(field<void*>(data, 0x50));
                offset += 12u;
                *reinterpret_cast<volatile std::uint32_t*>(table + offset - 4u) &= 0u;
                const auto next_first = static_cast<std::uint32_t>(crt_float_action_first_00433ae0);
                const auto next_count = static_cast<std::uint32_t>(crt_float_action_count_00433ae4);
                ++first;
                end = next_first + next_count;
            } while (static_cast<std::int32_t>(first) < static_cast<std::int32_t>(end));
        }
        const auto exception = field<std::uint32_t>(action, 0);
        const auto old_float = field<std::uint32_t>(data, 0x58);
        if (exception == 0xc000008eu) field<std::uint32_t>(data, 0x58) = 0x83;
        else if (exception == 0xc0000090u) field<std::uint32_t>(data, 0x58) = 0x81;
        else if (exception == 0xc0000091u) field<std::uint32_t>(data, 0x58) = 0x84;
        else if (exception == 0xc0000093u) field<std::uint32_t>(data, 0x58) = 0x85;
        else if (exception == 0xc000008du) field<std::uint32_t>(data, 0x58) = 0x82;
        else if (exception == 0xc000008fu) field<std::uint32_t>(data, 0x58) = 0x86;
        else if (exception == 0xc0000092u) field<std::uint32_t>(data, 0x58) = 0x8a;
        reinterpret_cast<void(__cdecl*)(std::int32_t, std::uint32_t)>(handler)(
            8, field<std::uint32_t>(data, 0x58));
        field<std::uint32_t>(data, 0x58) = old_float;
    } else {
        field<std::uint32_t>(action, 8) &= 0u;
        reinterpret_cast<void(__cdecl*)(std::int32_t)>(handler)(signal);
    }
    field<std::uint32_t>(data, 0x54) = old_context;
    return -1;
}

// config.exe 0042ABD0..0042AF04. Native overlap branches retain their BYTE/DWORD order.
__declspec(noinline) void* __cdecl copy_bytes_0042abd0(
    void* destination, const void* source, std::uint32_t bytes) {
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    auto input = reinterpret_cast<std::uintptr_t>(source);
    if (input < output && output < input + bytes) {
        output += bytes;
        input += bytes;
        while (bytes != 0 && (output & 3u) != 0) {
            --output;
            --input;
            *reinterpret_cast<volatile std::uint8_t*>(output) =
                *reinterpret_cast<const volatile std::uint8_t*>(input);
            --bytes;
        }
        while (bytes >= 4) {
            output -= 4;
            input -= 4;
            *reinterpret_cast<volatile std::uint32_t*>(output) =
                *reinterpret_cast<const volatile std::uint32_t*>(input);
            bytes -= 4;
        }
        while (bytes != 0) {
            --output;
            --input;
            *reinterpret_cast<volatile std::uint8_t*>(output) =
                *reinterpret_cast<const volatile std::uint8_t*>(input);
            --bytes;
        }
    } else {
        while (bytes != 0 && (output & 3u) != 0) {
            *reinterpret_cast<volatile std::uint8_t*>(output++) =
                *reinterpret_cast<const volatile std::uint8_t*>(input++);
            --bytes;
        }
        while (bytes >= 4) {
            *reinterpret_cast<volatile std::uint32_t*>(output) =
                *reinterpret_cast<const volatile std::uint32_t*>(input);
            output += 4;
            input += 4;
            bytes -= 4;
        }
        while (bytes != 0) {
            *reinterpret_cast<volatile std::uint8_t*>(output++) =
                *reinterpret_cast<const volatile std::uint8_t*>(input++);
            --bytes;
        }
    }
    return destination;
}

// config.exe 0042BA2F..0042BA4A. The native flag is set even if page selection fails.
__declspec(noinline) void __cdecl initialize_multibyte_0042ba2f() {
    if (crt_multibyte_initialized_00448588 == 0) {
        set_multibyte_page_0042b657(-3);
        crt_multibyte_initialized_00448588 = 1;
    }
}

// config.exe 0042B615..0042B625. Preserve the full first DWORD and real predicate result.
__declspec(noinline) std::uint32_t __cdecl is_lead_byte_0042b615(std::uint32_t character) {
    return classify_multibyte_byte_0042b626(character, 0, 4);
}

// config.exe 00427006..0042705D. Quoted executable names skip real lead-byte pairs.
__declspec(noinline) char* __cdecl command_tail_00427006() {
    if (crt_multibyte_initialized_00448588 == 0) initialize_multibyte_0042ba2f();
    auto* input = reinterpret_cast<volatile std::uint8_t*>(crt_raw_command_line_00448594);
    auto character = *input;
    if (character == '"') {
        for (;;) {
            character = input[1];
            ++input;
            if (character == '"' || character == 0) break;
            if (is_lead_byte_0042b615(character) != 0) ++input;
        }
        if (*input == '"') ++input;
    } else {
        while (character > 0x20u) {
            ++input;
            character = *input;
        }
    }
    for (;;) {
        character = *input;
        if (character == 0 || character > 0x20u) break;
        ++input;
    }
    return reinterpret_cast<char*>(const_cast<std::uint8_t*>(input));
}

// config.exe 0042705E..00427116. Skip only leading '=' records; retain all callback epochs.
__declspec(noinline) void __cdecl clone_environment_0042705e() {
    if (crt_multibyte_initialized_00448588 == 0) initialize_multibyte_0042ba2f();
    auto scan = reinterpret_cast<std::uintptr_t>(crt_raw_environment_00446cf4);
    std::uint32_t count = 0;
    for (;;) {
        const auto first = *reinterpret_cast<const volatile std::uint8_t*>(scan);
        if (first == 0) break;
        if (first != '=') ++count;
        scan += string_length_00429910(reinterpret_cast<const char*>(scan)) + 1u;
    }
    auto* rows = static_cast<char**>(crt_malloc_00425fc5(count * 4u + 4u));
    crt_environment_vector_00446d20 = rows;
    if (rows == nullptr) crt_fatal_error_00424f8a(9);
    scan = reinterpret_cast<std::uintptr_t>(crt_raw_environment_00446cf4);
    auto* output = reinterpret_cast<char* volatile*>(rows);
    while (*reinterpret_cast<const volatile std::uint8_t*>(scan) != 0) {
        const auto bytes = string_length_00429910(reinterpret_cast<const char*>(scan)) + 1u;
        if (*reinterpret_cast<const volatile std::uint8_t*>(scan) != '=') {
            auto* const text = static_cast<char*>(crt_malloc_00425fc5(bytes));
            *output = text;
            if (text == nullptr) crt_fatal_error_00424f8a(9);
            copy_string_004261a0(*output, reinterpret_cast<const char*>(scan));
            ++output;
        }
        scan += bytes;
    }
    crt_free_0042af05(crt_raw_environment_00446cf4);
    crt_raw_environment_00446cf4 = nullptr;
    *output = nullptr;
    crt_environment_ready_00448584 = 1;
}

// config.exe 00427117..004271AF. Both real output homes survive allocation and the second pass.
__declspec(noinline) void __cdecl initialize_arguments_00427117() {
    if (crt_multibyte_initialized_00448588 == 0) initialize_multibyte_0042ba2f();
    GetModuleFileNameA(nullptr, crt_module_path_00446da8, 0x104);
    auto* const command = crt_raw_command_line_00448594;
    crt_module_name_00446d30 = crt_module_path_00446da8;
    const auto* input = crt_module_path_00446da8;
    if (*reinterpret_cast<const volatile std::uint8_t*>(command) != 0) input = command;
    std::uint32_t volatile arguments;
    std::uint32_t volatile characters;
    parse_arguments_004271b0(input, nullptr, nullptr, &arguments, &characters);
    auto* const block = static_cast<char**>(crt_malloc_00425fc5(characters + arguments * 4u));
    if (block == nullptr) crt_fatal_error_00424f8a(8);
    auto* const text = reinterpret_cast<char*>(
        reinterpret_cast<std::uintptr_t>(block) + arguments * 4u);
    parse_arguments_004271b0(input, block, text, &arguments, &characters);
    const auto result = arguments - 1u;
    crt_argument_vector_00446d18 = block;
    crt_argument_count_00446d14 = static_cast<std::int32_t>(result);
}

// config.exe 004271B0..00427363. The quoted counting pass has the original lead-byte quirk.
__declspec(noinline) void __cdecl parse_arguments_004271b0(
    const char* text, char** arguments, char* buffer,
    std::uint32_t volatile* argument_count, std::uint32_t volatile* character_count) {
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(text);
    auto* output = reinterpret_cast<volatile std::uint8_t*>(buffer);
    auto* rows = reinterpret_cast<char* volatile*>(arguments);
    *character_count = 0;
    *argument_count = 1;
    if (rows != nullptr) {
        *rows++ = reinterpret_cast<char*>(const_cast<std::uint8_t*>(output));
    }
    if (*input == '"') {
        for (;;) {
            const auto character = input[1];
            ++input;
            if (character == '"' || character == 0) break;
            if ((crt_multibyte_flags_00447320[character + 1u] & 4u) != 0) {
                ++*character_count;
                if (output != nullptr) *output++ = *input++;
            }
            ++*character_count;
            if (output != nullptr) *output++ = *input;
        }
        ++*character_count;
        if (output != nullptr) *output++ = 0;
        if (*input == '"') ++input;
    } else {
        for (;;) {
            ++*character_count;
            if (output != nullptr) *output++ = *input;
            const auto character = *input++;
            if ((crt_multibyte_flags_00447320[character + 1u] & 4u) != 0) {
                ++*character_count;
                if (output != nullptr) *output++ = *input;
                ++input;
            }
            if (character == 0) {
                --input;
                break;
            }
            if (character == ' ' || character == '\t') {
                if (output != nullptr) output[-1] = 0;
                break;
            }
        }
    }
    bool quoted = false;
    while (*input != 0) {
        while (*input == ' ' || *input == '\t') ++input;
        if (*input == 0) break;
        if (rows != nullptr) {
            *rows++ = reinterpret_cast<char*>(const_cast<std::uint8_t*>(output));
        }
        ++*argument_count;
        for (;;) {
            bool copy = true;
            std::uint32_t slashes = 0;
            while (*input == '\\') {
                ++input;
                ++slashes;
            }
            if (*input == '"') {
                if ((slashes & 1u) == 0) {
                    if (quoted && input[1] == '"') ++input;
                    else copy = false;
                    quoted = !quoted;
                }
                slashes >>= 1;
            }
            while (slashes != 0) {
                if (output != nullptr) *output++ = '\\';
                ++*character_count;
                --slashes;
            }
            const auto character = *input;
            if (character == 0 || (!quoted && (character == ' ' || character == '\t'))) break;
            if (copy) {
                if (output != nullptr) {
                    if ((crt_multibyte_flags_00447320[character + 1u] & 4u) != 0) {
                        *output++ = character;
                        ++input;
                        ++*character_count;
                    }
                    *output++ = *input;
                } else if ((crt_multibyte_flags_00447320[character + 1u] & 4u) != 0) {
                    ++input;
                    ++*character_count;
                }
                ++*character_count;
            }
            ++input;
        }
        if (output != nullptr) *output++ = 0;
        ++*character_count;
    }
    if (rows != nullptr) *rows = nullptr;
    ++*argument_count;
}

// config.exe 0042B626..0042B656. Only first/third low bytes index the actual flag table.
__declspec(noinline) std::uint32_t __cdecl classify_multibyte_byte_0042b626(
    std::uint32_t character, std::uint32_t class_mask, std::uint32_t byte_mask) {
    const auto value = static_cast<std::uint8_t>(character);
    if ((crt_multibyte_flags_00447320[value + 1u] &
        static_cast<std::uint8_t>(byte_mask)) != 0) return 1;
    if (class_mask != 0 && (crt_initial_classes_00433844[value + 1u] & class_mask) != 0) return 1;
    return 0;
}

// config.exe 00425541..00425549 and0042554A..00425552 are genuine lock13 callers.
__declspec(noinline) void __cdecl lock_exit_00425541() {
    crt_lock_00426128(0x0d);
}
__declspec(noinline) void __cdecl unlock_exit_0042554a() {
    crt_unlock_00426189(0x0d);
}

// Config 00425ED7..00425FB8. Check the two private heaps before calling Win32.
__declspec(noinline) std::uint32_t __cdecl crt_heap_size_00425ed7(void* memory) {
    void* block = nullptr;
    std::uint32_t bytes = 0;
    if (crt_heap_mode_00447448 == 3) {
        crt_lock_00426128(9);
        {
    auto _nr_finally_4 = ::nr::make_scope_exit([&]() {
            crt_unlock_00426189(9);
        });
            block = find_small_block_004299dc(memory);
            if (block != nullptr)
                bytes = field<std::uint32_t>(memory, 0xfffffffcu) - 9u;
        }
    } else if (crt_heap_mode_00447448 == 2) {
        crt_lock_00426128(9);
        {
    auto _nr_finally_5 = ::nr::make_scope_exit([&]() {
            crt_unlock_00426189(9);
        });
            std::uint32_t page, index;
            block = find_old_block_0042a737(memory, &page, &index);
            if (block != nullptr)
                bytes = static_cast<std::uint32_t>(field<std::uint8_t>(block, 0)) << 4;
        }
    }
    return block != nullptr ? bytes : HeapSize(crt_heap_00447444, 0, memory);
}

std::int32_t __cdecl resize_small_block_0042a1e5(void*, void*, std::uint32_t);
std::int32_t __cdecl resize_old_block_0042aaff(std::uint32_t, std::uint32_t, void*, std::uint32_t);

// Config 00425BA8..00425ED6. Move bytes only when the block changes.
__declspec(noinline) void* __cdecl crt_reallocate_00425ba8(void* memory, std::uint32_t volatile requested) {
    if (memory == nullptr)
        return crt_malloc_00425fc5(requested);
    auto bytes = requested;
    if (bytes == 0) {
        crt_free_0042af05(memory);
        return nullptr;
    }
    constexpr std::uint32_t maximum = 0xffffffe0u;
    const auto rounded = [](std::uint32_t size) { return size == 0 ? 16u : (size + 15u) & ~15u; };
    // The copy entry at 0042ABD0 matches 004295D0 apart from its table addresses.
    const auto copy = [memory](void* destination, std::uint32_t capacity, std::uint32_t old_size) {
        move_bytes_004295d0(destination, memory, capacity < old_size ? capacity : old_size);
    };
    const auto mode = crt_heap_mode_00447448;
    if (mode == 3) {
        do {
            void* allocation = nullptr;
            if (bytes <= maximum) {
                void* header = nullptr;
                crt_lock_00426128(9);
                {
    auto _nr_finally_6 = ::nr::make_scope_exit([&]() {
                    crt_unlock_00426189(9);
                });
                    header = find_small_block_004299dc(memory);
                    if (header != nullptr) {
                        if (bytes <= crt_small_heap_limit_00447440) {
                            if (resize_small_block_0042a1e5(header, memory, bytes) != 0) {
                                allocation = memory;
                            } else {
                                allocation = allocate_small_block_00429d30(bytes);
                                if (allocation != nullptr) {
                                    copy(allocation, bytes, field<std::uint32_t>(memory, 0xfffffffcu) - 1u);
                                    header = find_small_block_004299dc(memory);
                                    free_small_block_00429a07(header, memory);
                                }
                            }
                        }
                        if (allocation == nullptr) {
                            if (bytes == 0) requested = 1;
                            bytes = rounded(bytes);
                            requested = bytes;
                            allocation = HeapAlloc(crt_heap_00447444, 0, bytes);
                            if (allocation != nullptr) {
                                copy(allocation, bytes, field<std::uint32_t>(memory, 0xfffffffcu) - 1u);
                                free_small_block_00429a07(header, memory);
                            }
                        }
                    }
                }
                if (header == nullptr) {
                    bytes = rounded(bytes);
                    requested = bytes;
                    allocation = HeapReAlloc(crt_heap_00447444, 0, memory, bytes);
                }
            }
            if (allocation != nullptr || crt_new_handler_enabled_00446ec4 == 0)
                return allocation;
        } while (invoke_new_handler_0042aba8(bytes) != 0);
        return nullptr;
    }
    if (mode == 2) {
        if (bytes <= maximum) {
            bytes = rounded(bytes);
            requested = bytes;
        }
        do {
            void* allocation = nullptr;
            if (bytes <= maximum) {
                crt_lock_00426128(9);
                {
    auto _nr_finally_7 = ::nr::make_scope_exit([&]() {
                    crt_unlock_00426189(9);
                });
                    std::uint32_t page, index;
                    auto* block = find_old_block_0042a737(memory, &page, &index);
                    if (block == nullptr) {
                        allocation = HeapReAlloc(crt_heap_00447444, 0, memory, bytes);
                    } else {
                        bool in_place = false;
                        if (bytes < crt_old_heap_limit_00435dc4) {
                            const auto units = bytes >> 4;
                            in_place = resize_old_block_0042aaff(page, index, block, units) != 0;
                            if (!in_place)
                                allocation = allocate_old_block_0042a7d3(units);
                        }
                        if (in_place) {
                            allocation = memory;
                        } else {
                            if (allocation == nullptr)
                                allocation = HeapAlloc(crt_heap_00447444, 0, bytes);
                            if (allocation != nullptr) {
                                copy(allocation, bytes, static_cast<std::uint32_t>(field<std::uint8_t>(block, 0)) << 4);
                                free_old_block_0042a78e(page, index, block);
                            }
                        }
                    }
                }
            }
            if (allocation != nullptr || crt_new_handler_enabled_00446ec4 == 0)
                return allocation;
        } while (invoke_new_handler_0042aba8(bytes) != 0);
        return nullptr;
    }
    do {
        void* allocation = nullptr;
        if (bytes <= maximum) {
            bytes = rounded(bytes);
            allocation = HeapReAlloc(crt_heap_00447444, 0, memory, bytes);
        }
        if (allocation != nullptr || crt_new_handler_enabled_00446ec4 == 0)
            return allocation;
    } while (invoke_new_handler_0042aba8(bytes) != 0);
    return nullptr;
}

// Config 00424A07..00424A84. Keep the old vector when growth fails.
__declspec(noinline) CrtInitializer __cdecl append_exit_00424a07(CrtInitializer volatile callback) {
    lock_exit_00425541();
    const auto capacity = crt_heap_size_00425ed7(const_cast<CrtInitializer*>(crt_onexit_begin_00448590));
    auto* begin = crt_onexit_begin_00448590;
    auto* cursor = crt_onexit_end_0044858c;
    const auto needed = reinterpret_cast<std::uintptr_t>(cursor) - reinterpret_cast<std::uintptr_t>(begin) + 4u;
    if (capacity < needed) {
        const auto bytes = crt_heap_size_00425ed7(const_cast<CrtInitializer*>(begin)) + 16u;
        auto* replacement = static_cast<CrtInitializer*>(
            crt_reallocate_00425ba8(const_cast<CrtInitializer*>(crt_onexit_begin_00448590), bytes));
        if (replacement == nullptr) {
            unlock_exit_0042554a();
            return nullptr;
        }
        const auto old_end = reinterpret_cast<std::uintptr_t>(crt_onexit_end_0044858c);
        const auto old_begin = reinterpret_cast<std::uintptr_t>(crt_onexit_begin_00448590);
        const auto delta = static_cast<std::int32_t>(old_end - old_begin) >> 2;
        crt_onexit_begin_00448590 = replacement;
        cursor = reinterpret_cast<CrtInitializer volatile*>(
            reinterpret_cast<std::uintptr_t>(replacement) + static_cast<std::uint32_t>(delta) * 4u);
        crt_onexit_end_0044858c = cursor;
    }
    const auto entry = callback;
    *cursor = entry;
    crt_onexit_end_0044858c = crt_onexit_end_0044858c + 1;
    unlock_exit_0042554a();
    return entry;
}

// Config 00424A85..00424A96.
__declspec(noinline) std::int32_t __cdecl register_exit_00424a85(CrtInitializer callback) {
    return append_exit_00424a07(callback) == nullptr ? -1 : 0;
}

// Config 00402960 is a single return.
__declspec(noinline) void __cdecl unused_exit_00402960() {}

namespace {
bool set_config_flag(volatile std::uint8_t& flag, std::uint8_t value) {
    if ((value & 1u) != 0)
        return false;
    flag = static_cast<std::uint8_t>(value | 1u);
    return true;
}
}

// Config 00416A10/00416A30, 00418DE0/00418E00 and 0041C600/0041C620.
void __cdecl register_shared_exit_first_00416a10() {
    set_config_flag(config_shared_flag_004470dc, config_shared_flag_004470dc);
    register_exit_00424a85(unused_exit_00402960);
}
void __cdecl register_shared_exit_second_00418de0() {
    set_config_flag(config_shared_flag_004470dc, config_shared_flag_004470dc);
    register_exit_00424a85(unused_exit_00402960);
}
void __cdecl register_loader_exit_0041c600() {
    set_config_flag(config_loader_flag_004470b7, config_loader_flag_004470b7);
    register_exit_00424a85(unused_exit_00402960);
}

// Config 004177F0..00417818. The guard only covers registration.
std::uint8_t* __cdecl config_resource_004177f0() {
    if (set_config_flag(config_resource_flag_004470dd, config_resource_flag_004470dd))
        register_exit_00424a85(unused_exit_00402960);
    return config_resource_004470e0;
}

// Config 00419160..004191E8. The left branch can change the right pointer.
__declspec(noinline) void __fastcall release_config_tree_branch_00419160(void* tree, void*, void* node) {
    if (node == nullptr)
        return;
    auto* child = field<void*>(node, 8);
    if (child != nullptr)
        release_config_tree_branch_00419160(tree, nullptr, child);
    child = field<void*>(node, 12);
    field<void*>(node, 8) = nullptr;
    if (child != nullptr)
        release_config_tree_branch_00419160(tree, nullptr, child);
    field<void*>(node, 12) = nullptr;
    if (set_config_flag(config_tree_flag_004470db, config_tree_flag_004470db)) {
        register_exit_00424a85(unused_exit_00402960);
        if (set_config_flag(config_tree_flag_004470db, config_tree_flag_004470db))
            register_exit_00424a85(unused_exit_00402960);
    }
    ::_memFree(node);
    field<std::uint32_t>(tree, 0) -= 1u;
}

namespace {
using nr::physics::PersistentArchiveNodeView;
#pragma pack(push, 1)
struct TsoOutput { ::PersistentObject* volatile object; };
#pragma pack(pop)

template<volatile std::uint8_t& Guard>
void release_archive_nodes(PersistentArchiveNodeView* tree, PersistentArchiveNodeView* node) {
    if (node == nullptr)
        return;
    auto* child = node->left;
    if (child != nullptr)
        release_archive_nodes<Guard>(tree, child);
    child = node->right;
    node->left = nullptr;
    if (child != nullptr)
        release_archive_nodes<Guard>(tree, child);
    const auto guard = Guard;
    node->right = nullptr;
    if (set_config_flag(Guard, guard)) {
        register_exit_00424a85(unused_exit_00402960);
        if (set_config_flag(Guard, Guard))
            register_exit_00424a85(unused_exit_00402960);
    }
    ::_memFree(node);
    tree->field_00 -= 1u;
}
}

// Config 004027E0 and 00402870. The two archive trees have separate guards.
__declspec(noinline) void __fastcall release_archive_names_004027e0(
    PersistentArchiveNodeView* tree, void*, PersistentArchiveNodeView* node) {
    release_archive_nodes<config_archive_name_guard_004470b6>(tree, node);
}
__declspec(noinline) void __fastcall release_archive_ids_00402870(
    PersistentArchiveNodeView* tree, void*, PersistentArchiveNodeView* node) {
    release_archive_nodes<config_archive_id_guard_004470b5>(tree, node);
}

// Config 00406160. Set up the empty tree before linking its sentinel.
__declspec(noinline) PersistentArchiveNodeView* __fastcall initialize_archive_tree_00406160(
    PersistentArchiveNodeView* tree) {
    tree->field_00 = 0;
    tree->field_04 = nullptr;
    tree->left = nullptr;
    tree->right = nullptr;
    return tree;
}

// Config 00404520..004046B7. Open the archive without taking ownership of the file.
__declspec(noinline) std::uint32_t __cdecl load_tso_from_file_00404520(
    ::PapyFile* file, void* output) {
    nr::physics::PersistentArchiveFrame frame;
    frame.file = nullptr;
    frame.field_04 = 0;
    frame.field_05 = 0;
    frame.close_required = 0;
    frame.field_0a = 1;
    frame.field_0b = 1;
    std::memset(const_cast<std::uint32_t*>(frame.buckets), 0, sizeof frame.buckets);
    frame.field_400f = 0;
    frame.first_tree.field_00 = 0;
    frame.first_tree.left = nullptr;
    frame.first_tree.right = nullptr;
    frame.first_tree.field_04 = &frame.first_tree;
    frame.field_4023 = 0;
    initialize_archive_tree_00406160(&frame.second_tree);
    frame.second_tree.field_04 = &frame.second_tree;

    auto* const archive = reinterpret_cast<::Archive*>(&frame);
    ::PersistentObject* loaded = nullptr;
    if (archive->OpenArchive(*static_cast<::PapyFile* const volatile*>(&file), ::Archive::read) == 1) {
        ::PersistentObject* volatile object = nullptr;
        if (archive->transferPersistentObject(const_cast<::PersistentObject**>(&object)) == 1)
            loaded = object;
    }
    auto* const destination = static_cast<TsoOutput*>(*static_cast<void* const volatile*>(&output));
    const auto close_before_publish = loaded == nullptr ? frame.close_required : 0u;
    destination->object = loaded;
    if ((loaded == nullptr ? close_before_publish : frame.close_required) != 0)
        archive->CloseArchive();
    reinterpret_cast<::ArchiveHashTable*>(const_cast<std::uint32_t*>(frame.buckets))->freeTable();
    auto* root = frame.second_tree.left;
    if (root != nullptr)
        release_archive_ids_00402870(&frame.second_tree, nullptr, root);
    root = frame.first_tree.left;
    frame.second_tree.left = nullptr;
    frame.field_4023 = 0;
    if (root != nullptr)
        release_archive_names_004027e0(&frame.first_tree, nullptr, root);
    return loaded != nullptr;
}

// Config 004178E0..0041796B. Release the two branches before the root.
__declspec(noinline) void __cdecl release_config_tree_004178e0() {
    auto* const tree = config_exit_tree_0044687c;
    auto& guard = field<std::uint8_t>(tree, 0x14);
    const auto value = guard;
    if ((value & 1u) != 0)
        return;
    auto* const root = field<void*>(tree, 0xc);
    guard = static_cast<std::uint8_t>(value | 1u);
    if (root != nullptr) {
        auto* child = field<void*>(root, 8);
        if (child != nullptr)
            release_config_tree_branch_00419160(tree, nullptr, child);
        child = field<void*>(root, 12);
        field<void*>(root, 8) = nullptr;
        if (child != nullptr)
            release_config_tree_branch_00419160(tree, nullptr, child);
        field<void*>(root, 12) = nullptr;
        config_resource_004177f0();
        if (set_config_flag(config_tree_flag_004470db, config_tree_flag_004470db))
            register_exit_00424a85(unused_exit_00402960);
        ::_memFree(root);
    }
    field<void*>(tree, 0xc) = nullptr;
    field<std::uint32_t>(tree, 0) = 0;
}

// Config 00417890, 004178A0..004178C0 and 004178D0..004178DB.
void __cdecl initialize_config_exit_tree_00417890() {
    auto* const tree = config_exit_tree_0044687c;
    field<void*>(tree, 8) = tree + 4;
    field<std::uint32_t>(tree, 0) = 0;
    field<void*>(tree, 4) = nullptr;
    field<void*>(tree, 0xc) = nullptr;
    field<void*>(tree, 0x10) = nullptr;
    register_exit_00424a85(release_config_tree_004178e0);
}

// config.exe 0042547A..0042548A. The three real termination words are unchanged.
__declspec(noinline) void __cdecl exit_process_0042547a(std::uint32_t status) {
    terminate_runtime_0042549c(status, 0, 0);
}

// config.exe 0042548B..0042549B. The genuine entry exception continuation skips onexit/preterm.
__declspec(noinline) void __cdecl quick_exit_process_0042548b(std::uint32_t status) {
    terminate_runtime_0042549c(status, 1, 0);
}

// config.exe 0042549C..0042553E. Reverse callbacks reload only the real begin cell.
__declspec(noinline) void __cdecl terminate_runtime_0042549c(
    std::uint32_t volatile status, std::int32_t volatile quick_word,
    std::int32_t volatile returning_word) {
    lock_exit_00425541();
    if (crt_exit_completed_00446d40 == 1) {
        const auto code = status;
        const auto process = GetCurrentProcess();
        TerminateProcess(process, code);
    }
    const auto quick = quick_word;
    const auto returning = returning_word;
    crt_exit_requested_00446d3c = 1;
    crt_exit_returning_00446d38 = static_cast<std::uint8_t>(returning);
    if (quick == 0) {
        const auto begin = reinterpret_cast<std::uintptr_t>(crt_onexit_begin_00448590);
        if (begin != 0) {
            auto cursor = reinterpret_cast<std::uintptr_t>(crt_onexit_end_0044858c) - 4u;
            if (cursor >= begin) {
                do {
                    const auto callback = *reinterpret_cast<CrtInitializer volatile*>(cursor);
                    if (callback != nullptr) callback();
                    cursor -= 4u;
                } while (cursor >= reinterpret_cast<std::uintptr_t>(crt_onexit_begin_00448590));
            }
        }
        invoke_initializers_00425553(crt_preterminators_004320d0, crt_preterminators_004320d0 + 2);
    }
    invoke_initializers_00425553(crt_terminators_004320dc, crt_terminators_004320dc + 1);
    if (returning != 0) {
        unlock_exit_0042554a();
        return;
    }
    const auto code = status;
    crt_exit_completed_00446d40 = 1;
    ExitProcess(code);
}

// config.exe 0042B657..0042B803. Built-in records, CPINFO and publication order stay native.
__declspec(noinline) std::int32_t __cdecl set_multibyte_page_0042b657(
    std::int32_t volatile requested) {
    crt_lock_00426128(0x19);
    const auto page = resolve_multibyte_page_0042b804(requested);
    std::int32_t result = 0;
    if (page != crt_multibyte_page_00447200) {
        if (page == 0) {
            reset_multibyte_0042b881();
        } else {
            const auto table = reinterpret_cast<std::uintptr_t>(crt_multibyte_builtin_pages_00435dd8);
            std::uint32_t record = 0;
            while (record < 5 &&
                *reinterpret_cast<const volatile std::uint32_t*>(table + record * 0x30u) != page) {
                ++record;
            }
            if (record < 5) {
                const auto row = table + record * 0x30u;
                auto* const words = reinterpret_cast<volatile std::uint32_t*>(crt_multibyte_flags_00447320);
                for (std::uint32_t index = 0; index != 64; ++index) words[index] = 0;
                crt_multibyte_flags_00447320[256] = 0;
                for (std::uint32_t group = 0; group != 4; ++group) {
                    auto ranges = row + 16u + group * 8u;
                    while (*reinterpret_cast<const volatile std::uint8_t*>(ranges) != 0) {
                        const auto high = *reinterpret_cast<const volatile std::uint8_t*>(ranges + 1u);
                        if (high == 0) break;
                        auto low = static_cast<std::uint32_t>(
                            *reinterpret_cast<const volatile std::uint8_t*>(ranges));
                        if (low <= high) {
                            const auto mask = crt_multibyte_builtin_masks_00435dd0[group];
                            do {
                                crt_multibyte_flags_00447320[low + 1u] |= mask;
                                ++low;
                            } while (low <= high);
                        }
                        ranges += 2u;
                    }
                }
                crt_multibyte_enabled_0044721c = 1;
                crt_multibyte_page_00447200 = page;
                const auto locale = locale_for_page_0042b84e(page);
                crt_multibyte_attributes_00447210[0] =
                    *reinterpret_cast<const volatile std::uint32_t*>(row + 4u);
                crt_multibyte_attributes_00447210[1] =
                    *reinterpret_cast<const volatile std::uint32_t*>(row + 8u);
                crt_multibyte_locale_00447424 = locale;
                crt_multibyte_attributes_00447210[2] =
                    *reinterpret_cast<const volatile std::uint32_t*>(row + 12u);
            } else {
                CPINFO info;
                if (GetCPInfo(page, &info) == 1) {
                    crt_multibyte_locale_00447424 &= 0u;
                    const auto multibyte = info.MaxCharSize > 1u;
                    auto* const words = reinterpret_cast<volatile std::uint32_t*>(crt_multibyte_flags_00447320);
                    for (std::uint32_t index = 0; index != 64; ++index) words[index] = 0;
                    crt_multibyte_flags_00447320[256] = 0;
                    crt_multibyte_page_00447200 = page;
                    if (multibyte) {
                        const volatile BYTE* ranges = info.LeadByte;
                        while (*ranges != 0) {
                            const auto high = ranges[1];
                            if (high == 0) break;
                            auto low = static_cast<std::uint32_t>(*ranges);
                            while (low <= high) {
                                crt_multibyte_flags_00447320[low + 1u] |= 4u;
                                ++low;
                            }
                            ranges += 2;
                        }
                        for (std::uint32_t value = 1; value < 0xffu; ++value) {
                            crt_multibyte_flags_00447320[value + 1u] |= 8u;
                        }
                        crt_multibyte_locale_00447424 = locale_for_page_0042b84e(page);
                        crt_multibyte_enabled_0044721c = 1;
                    } else {
                        crt_multibyte_enabled_0044721c &= 0u;
                    }
                    crt_multibyte_attributes_00447210[0] = 0;
                    crt_multibyte_attributes_00447210[1] = 0;
                    crt_multibyte_attributes_00447210[2] = 0;
                } else if (crt_multibyte_default_00446ecc != 0) {
                    reset_multibyte_0042b881();
                } else {
                    result = -1;
                    goto done;
                }
            }
        }
        update_multibyte_case_0042b8aa();
    }
done:
    crt_unlock_00426189(0x19);
    return result;
}

// config.exe 0042B804..0042B84D. The two OS queries are native zero-word tail targets.
__declspec(noinline) std::uint32_t __cdecl resolve_multibyte_page_0042b804(
    std::int32_t requested) {
    crt_multibyte_default_00446ecc &= 0u;
    if (requested == -2) {
        crt_multibyte_default_00446ecc = 1;
        return GetOEMCP();
    }
    if (requested == -3) {
        crt_multibyte_default_00446ecc = 1;
        return GetACP();
    }
    if (requested == -4) {
        const auto page = crt_code_page_00446f14;
        crt_multibyte_default_00446ecc = 1;
        return page;
    }
    return static_cast<std::uint32_t>(requested);
}

// config.exe 0042B84E..0042B880.
__declspec(noinline) std::uint32_t __cdecl locale_for_page_0042b84e(std::uint32_t page) {
    if (page == 932) return 0x411;
    if (page == 936) return 0x804;
    if (page == 949) return 0x412;
    if (page == 950) return 0x404;
    return 0;
}

// config.exe 0042B881..0042B8A9. Clear257 flag bytes before publishing the scalar resets.
__declspec(noinline) void __cdecl reset_multibyte_0042b881() {
    auto* const words = reinterpret_cast<volatile std::uint32_t*>(crt_multibyte_flags_00447320);
    for (std::uint32_t index = 0; index != 64; ++index) words[index] = 0;
    crt_multibyte_flags_00447320[256] = 0;
    crt_multibyte_page_00447200 = 0;
    crt_multibyte_enabled_0044721c = 0;
    crt_multibyte_locale_00447424 = 0;
    crt_multibyte_attributes_00447210[0] = 0;
    crt_multibyte_attributes_00447210[1] = 0;
    crt_multibyte_attributes_00447210[2] = 0;
}

// config.exe 0042B8AA..0042BA2E. Mapping returns are deliberately ignored, as in the native body.
__declspec(noinline) void __cdecl update_multibyte_case_0042b8aa() {
    CPINFO info;
    if (GetCPInfo(crt_multibyte_page_00447200, &info) == 1) {
        volatile std::uint16_t types[256];
        volatile std::uint8_t upper[256];
        volatile std::uint8_t lower[256];
        volatile std::uint8_t input[256];
        for (std::uint32_t index = 0; index != 256; ++index) {
            input[index] = static_cast<std::uint8_t>(index);
        }
        auto first = info.LeadByte[0];
        input[0] = 0x20;
        if (first != 0) {
            const volatile BYTE* range_end = info.LeadByte + 1;
            do {
                const auto last = *range_end;
                if (first <= last) {
                    auto address = reinterpret_cast<std::uintptr_t>(input) + first;
                    auto count = static_cast<std::uint32_t>(last - first) + 1u;
                    auto words = count >> 2;
                    while (words != 0) {
                        *reinterpret_cast<volatile std::uint32_t*>(address) = 0x20202020;
                        address += 4;
                        --words;
                    }
                    count &= 3u;
                    while (count != 0) {
                        *reinterpret_cast<volatile std::uint8_t*>(address++) = 0x20;
                        --count;
                    }
                }
                range_end += 2;
                first = range_end[-1];
            } while (first != 0);
        }
        const auto classify_locale = crt_multibyte_locale_00447424;
        const auto classify_page = crt_multibyte_page_00447200;
        classify_multibyte_0042afee(1, const_cast<const std::uint8_t*>(input), 256,
            const_cast<std::uint16_t*>(types), classify_page, classify_locale, 0);
        const auto lower_page = crt_multibyte_page_00447200;
        const auto lower_locale = crt_multibyte_locale_00447424;
        map_multibyte_0042cc7d(lower_locale, 0x100, const_cast<const std::uint8_t*>(input), 256,
            const_cast<std::uint8_t*>(lower), 256, lower_page, 0);
        const auto upper_page = crt_multibyte_page_00447200;
        const auto upper_locale = crt_multibyte_locale_00447424;
        map_multibyte_0042cc7d(upper_locale, 0x200, const_cast<const std::uint8_t*>(input), 256,
            const_cast<std::uint8_t*>(upper), 256, upper_page, 0);
        for (std::uint32_t index = 0; index != 256; ++index) {
            const auto flags = types[index];
            if ((flags & 1u) != 0) {
                crt_multibyte_flags_00447320[index + 1u] |= 0x10;
                crt_multibyte_case_00447220[index] = lower[index];
            } else if ((flags & 2u) != 0) {
                crt_multibyte_flags_00447320[index + 1u] |= 0x20;
                crt_multibyte_case_00447220[index] = upper[index];
            } else {
                crt_multibyte_case_00447220[index] &= 0u;
            }
        }
    } else {
        for (std::uint32_t index = 0; index != 256; ++index) {
            if (index >= 'A' && index <= 'Z') {
                crt_multibyte_flags_00447320[index + 1u] |= 0x10;
                crt_multibyte_case_00447220[index] = static_cast<std::uint8_t>(index + 0x20u);
            } else if (index >= 'a' && index <= 'z') {
                crt_multibyte_flags_00447320[index + 1u] |= 0x20;
                crt_multibyte_case_00447220[index] = static_cast<std::uint8_t>(index - 0x20u);
            } else {
                crt_multibyte_case_00447220[index] &= 0u;
            }
        }
    }
}

// config.exe 004261A0..004261A6 composes with the real shared tail00426211..0042628F.
__declspec(noinline) char* __cdecl copy_string_004261a0(char* destination, const char* source) {
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(source);
    auto* output = reinterpret_cast<volatile std::uint8_t*>(destination);
    while ((reinterpret_cast<std::uintptr_t>(input) & 3u) != 0) {
        const auto value = *input++;
        *output = value;
        if (value == 0) return destination;
        ++output;
    }
    for (;;) {
        const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(input);
        const auto marks = (probe + 0x7efefeffu) ^ ~probe;
        const auto value = *reinterpret_cast<const volatile std::uint32_t*>(input);
        input += 4;
        if ((marks & 0x81010100u) != 0) {
            if ((value & 0xffu) == 0) {
                *output = 0;
                return destination;
            }
            if ((value & 0xff00u) == 0) {
                *reinterpret_cast<volatile std::uint16_t*>(output) =
                    static_cast<std::uint16_t>(value);
                return destination;
            }
            if ((value & 0xff0000u) == 0) {
                *reinterpret_cast<volatile std::uint16_t*>(output) =
                    static_cast<std::uint16_t>(value);
                output[2] = 0;
                return destination;
            }
            if ((value & 0xff000000u) == 0) {
                *reinterpret_cast<volatile std::uint32_t*>(output) = value;
                return destination;
            }
        }
        *reinterpret_cast<volatile std::uint32_t*>(output) = value;
        output += 4;
    }
}

// config.exe 00424D70..00424DA7. Scan the first string, then compare it again.
__declspec(noinline) std::int32_t __cdecl compare_prefix_00424d70(
    const char* first, const char* second, std::uint32_t count) {
    if (count == 0) return 0;
    auto* left = reinterpret_cast<const volatile std::uint8_t*>(first);
    auto* scan = left;
    auto remaining = count;
    std::uint32_t bytes = 0;
    do {
        const auto value = *scan++;
        ++bytes;
        --remaining;
        if (value == 0) break;
    } while (remaining != 0);
    auto* right = reinterpret_cast<const volatile std::uint8_t*>(second);
    do {
        const auto right_byte = *right++;
        const auto left_byte = *left++;
        --bytes;
        if (right_byte != left_byte) break;
    } while (bytes != 0);
    const auto right_byte = right[-1];
    const auto left_byte = left[-1];
    if (right_byte > left_byte) return -1;
    return right_byte == left_byte ? 0 : 1;
}

// config.exe 0042BA4B..0042BA61. The fourth native word selects signed conversion.
__declspec(noinline) std::int32_t __cdecl parse_signed_integer_0042ba4b(
    const char* text, char** end, std::int32_t radix) {
    return static_cast<std::int32_t>(parse_integer_bits_0042ba62(text, end, radix, 0));
}

// config.exe 0042BA62..0042BC66. Invalid radix does not set errno.
__declspec(noinline) std::uint32_t __cdecl parse_integer_bits_0042ba62(
    const char* volatile text, char** volatile output,
    std::int32_t volatile radix, std::uint32_t volatile flags) {
    const auto initial = text;
    auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(initial);
    auto character = *cursor++;
    for (;;) {
        const auto whitespace = character_width_00433a48 > 1 ?
            classify_character_004263e3(character, 8) :
            character_classes_0043383c[static_cast<std::uint32_t>(character) * 2u] & 8u;
        if (whitespace == 0) break;
        character = *cursor++;
    }
    if (character == '-') {
        flags |= 2u;
        character = *cursor++;
    } else if (character == '+') {
        character = *cursor++;
    }
    const auto requested = radix;
    if (requested < 0 || requested == 1 || requested > 36) {
        auto* const end = output;
        if (end != nullptr) field<char*>(end, 0) = const_cast<char*>(initial);
        return 0;
    }
    if (requested == 0) {
        if (character != '0') {
            radix = 10;
        } else {
            const auto next = *cursor;
            radix = next == 'x' || next == 'X' ? 16 : 8;
        }
    }
    if (radix == 16 && character == '0') {
        const auto next = *cursor;
        if (next == 'x' || next == 'X') {
            character = cursor[1];
            cursor += 2;
        }
    }
    const auto cutoff = 0xffffffffu / static_cast<std::uint32_t>(radix);
    std::uint32_t value = 0;
    for (;;) {
        const auto decimal = character_width_00433a48 > 1 ?
            classify_character_004263e3(character, 4) :
            character_classes_0043383c[static_cast<std::uint32_t>(character) * 2u] & 4u;
        std::uint32_t digit;
        if (decimal != 0) {
            digit = static_cast<std::uint32_t>(
                static_cast<std::int32_t>(static_cast<std::int8_t>(character)) - 0x30);
        } else {
            std::uint32_t alphabetic;
            if (character_width_00433a48 > 1) {
                alphabetic = classify_character_004263e3(character, 0x103);
            } else {
                const auto address = reinterpret_cast<std::uintptr_t>(character_classes_0043383c) +
                    static_cast<std::uint32_t>(character) * 2u;
                alphabetic = *reinterpret_cast<const volatile std::uint16_t*>(address) & 0x103u;
            }
            if (alphabetic == 0) break;
            digit = static_cast<std::uint32_t>(upper_character_0042d913(
                static_cast<std::int32_t>(static_cast<std::int8_t>(character)))) - 0x37u;
        }
        if (digit >= static_cast<std::uint32_t>(radix)) break;
        flags |= 8u;
        bool overflow = value > cutoff;
        if (value == cutoff)
            overflow = digit > 0xffffffffu % static_cast<std::uint32_t>(radix);
        if (overflow) {
            flags |= 4u;
        } else {
            value = value * static_cast<std::uint32_t>(radix) + digit;
        }
        character = *cursor++;
    }
    const auto completed = flags;
    --cursor;
    auto* const end = output;
    if ((completed & 8u) == 0) {
        if (end != nullptr)
            cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
        value = 0;
    } else if ((completed & 4u) != 0 || ((completed & 1u) == 0 &&
        value > ((completed & 2u) != 0 ? 0x80000000u : 0x7fffffffu))) {
        auto* const error = crt_errno_00426303();
        const auto unsigned_result = (flags & 1u) != 0;
        *error = 34;
        value = unsigned_result ? 0xffffffffu :
            0x7fffffffu + ((flags & 2u) != 0 ? 1u : 0u);
    }
    if (end != nullptr)
        field<char*>(end, 0) = reinterpret_cast<char*>(const_cast<std::uint8_t*>(cursor));
    if ((flags & 2u) != 0) value = 0u - value;
    return value;
}

// config.exe 0042D913..0042D981. Capture the decrement cell after the gate read.
__declspec(noinline) std::int32_t __cdecl upper_character_0042d913(
    std::int32_t volatile character) {
    if (locale_enabled_00446f04 == 0) {
        const auto value = character;
        return value >= 'a' && value <= 'z' ? value - 0x20 : value;
    }
    interlocked_increment_iat_0042f07c(&crt_locale_users_004471fc);
    const auto waiting = crt_locale_gate_004471f8 != 0;
    const auto decrement = interlocked_decrement_iat_0042f080;
    if (waiting) {
        decrement(&crt_locale_users_004471fc);
        crt_lock_00426128(0x13);
    }
    character = upper_character_unlocked_0042d982(static_cast<std::uint32_t>(character));
    if (waiting) crt_unlock_00426189(0x13);
    else decrement(&crt_locale_users_004471fc);
    return character;
}

// config.exe 0042D982..0042DA4D. The mapper receives the actual first argument word.
__declspec(noinline) std::int32_t __cdecl upper_character_unlocked_0042d982(
    std::uint32_t volatile character) {
    if (locale_enabled_00446f04 == 0) {
        const auto value = static_cast<std::int32_t>(character);
        return value >= 'a' && value <= 'z' ? value - 0x20 : value;
    }
    const auto original = static_cast<std::int32_t>(character);
    if (original < 0x100) {
        std::uint32_t lowercase;
        if (character_width_00433a48 > 1) {
            lowercase = classify_character_004263e3(static_cast<std::uint32_t>(original), 2);
        } else {
            const auto address = reinterpret_cast<std::uintptr_t>(character_classes_0043383c) +
                static_cast<std::uint32_t>(original) * 2u;
            lowercase = *reinterpret_cast<const volatile std::uint8_t*>(address) & 2u;
        }
        if (lowercase == 0) return original;
    }
    const auto high = (static_cast<std::uint32_t>(original) >> 8) & 0xffu;
    const auto classes = character_classes_0043383c;
    auto* const word = reinterpret_cast<volatile std::uint8_t*>(&character);
    std::int32_t bytes;
    if ((classes[high * 2u + 1u] & 0x80u) != 0) {
        word[2] &= 0u;
        word[0] = static_cast<std::uint8_t>(high);
        word[1] = static_cast<std::uint8_t>(original);
        bytes = 2;
    } else {
        word[1] &= 0u;
        word[0] = static_cast<std::uint8_t>(original);
        bytes = 1;
    }
    std::uint32_t mapped;
    const auto written = map_multibyte_0042cc7d(locale_enabled_00446f04, 0x200,
        const_cast<const std::uint8_t*>(word), bytes, &mapped, 3, 0, 1);
    if (written == 0) return original;
    auto* const result = reinterpret_cast<const volatile std::uint8_t*>(&mapped);
    if (written == 1) return result[0];
    const auto result_high = result[1];
    const auto result_low = result[0];
    return static_cast<std::int32_t>(
        (static_cast<std::uint32_t>(result_high) << 8) | result_low);
}

// config.exe 004264B0..0042656B, with the genuine shared return at004264A0.
__declspec(noinline) const char* __cdecl find_character_004264b0(
    const char* text, std::uint32_t character) {
    const auto target = static_cast<std::uint8_t>(character);
    auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
    while ((reinterpret_cast<std::uintptr_t>(cursor) & 3u) != 0) {
        const auto value = *cursor++;
        if (value == target) return reinterpret_cast<const char*>(
            const_cast<const std::uint8_t*>(cursor - 1));
        if (value == 0) return nullptr;
    }
    const auto repeated = static_cast<std::uint32_t>(target) * 0x01010101u;
    for (;;) {
        const auto word = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
        const auto added = word + 0x7efefeffu;
        const auto zero_marks = ~word ^ added;
        const auto difference = word ^ repeated;
        const auto match_marks = ~difference ^ (difference + 0x7efefeffu);
        cursor += 4;
        if ((match_marks & 0x81010100u) != 0) {
            const auto fresh = *reinterpret_cast<const volatile std::uint32_t*>(cursor - 4);
            auto value = static_cast<std::uint8_t>(fresh);
            if (value == target) return reinterpret_cast<const char*>(
                const_cast<const std::uint8_t*>(cursor - 4));
            if (value == 0) return nullptr;
            value = static_cast<std::uint8_t>(fresh >> 8);
            if (value == target) return reinterpret_cast<const char*>(
                const_cast<const std::uint8_t*>(cursor - 3));
            if (value == 0) return nullptr;
            value = static_cast<std::uint8_t>(fresh >> 16);
            if (value == target) return reinterpret_cast<const char*>(
                const_cast<const std::uint8_t*>(cursor - 2));
            if (value == 0) return nullptr;
            value = static_cast<std::uint8_t>(fresh >> 24);
            if (value == target) return reinterpret_cast<const char*>(
                const_cast<const std::uint8_t*>(cursor - 1));
            if (value == 0) return nullptr;
        } else if ((zero_marks & 0x81010100u) != 0) {
            if ((zero_marks & 0x01010100u) != 0 || (added & 0x80000000u) == 0)
                return nullptr;
        }
    }
}

// config.exe 00424DB0..00424E2F; the one-byte case uses004264B6's real shared search.
__declspec(noinline) const char* __cdecl find_substring_00424db0(
    const char* text, const char* needle) {
    auto* pattern_start = reinterpret_cast<const volatile std::uint8_t*>(needle);
    const auto first = *pattern_start;
    if (first == 0) return text;
    const auto second = pattern_start[1];
    auto* candidate = reinterpret_cast<const volatile std::uint8_t*>(text);
    if (second == 0) {
        while ((reinterpret_cast<std::uintptr_t>(candidate) & 3u) != 0) {
            const auto value = *candidate++;
            if (value == first) return reinterpret_cast<const char*>(
                const_cast<const std::uint8_t*>(candidate - 1));
            if (value == 0) return nullptr;
        }
        const auto repeated = static_cast<std::uint32_t>(first) * 0x01010101u;
        for (;;) {
            const auto word = *reinterpret_cast<const volatile std::uint32_t*>(candidate);
            const auto added = word + 0x7efefeffu;
            const auto zero_marks = ~word ^ added;
            const auto difference = word ^ repeated;
            const auto match_marks = ~difference ^ (difference + 0x7efefeffu);
            candidate += 4;
            if ((match_marks & 0x81010100u) != 0) {
                const auto fresh = *reinterpret_cast<const volatile std::uint32_t*>(candidate - 4);
                auto value = static_cast<std::uint8_t>(fresh);
                if (value == first) return reinterpret_cast<const char*>(
                    const_cast<const std::uint8_t*>(candidate - 4));
                if (value == 0) return nullptr;
                value = static_cast<std::uint8_t>(fresh >> 8);
                if (value == first) return reinterpret_cast<const char*>(
                    const_cast<const std::uint8_t*>(candidate - 3));
                if (value == 0) return nullptr;
                value = static_cast<std::uint8_t>(fresh >> 16);
                if (value == first) return reinterpret_cast<const char*>(
                    const_cast<const std::uint8_t*>(candidate - 2));
                if (value == 0) return nullptr;
                value = static_cast<std::uint8_t>(fresh >> 24);
                if (value == first) return reinterpret_cast<const char*>(
                    const_cast<const std::uint8_t*>(candidate - 1));
                if (value == 0) return nullptr;
            } else if ((zero_marks & 0x81010100u) != 0) {
                if ((zero_marks & 0x01010100u) != 0 || (added & 0x80000000u) == 0)
                    return nullptr;
            }
        }
    }
    for (;;) {
        auto* scan = candidate;
        auto* pattern = pattern_start;
        auto value = *scan++;
        for (;;) {
            while (value != first) {
                if (value == 0) return nullptr;
                value = *scan++;
            }
            value = *scan++;
            if (value == second) break;
        }
        candidate = scan - 1;
        for (;;) {
            auto expected = pattern[2];
            if (expected == 0) return reinterpret_cast<const char*>(
                const_cast<const std::uint8_t*>(candidate - 1));
            value = *scan;
            scan += 2;
            if (value != expected) break;
            expected = pattern[3];
            if (expected == 0) return reinterpret_cast<const char*>(
                const_cast<const std::uint8_t*>(candidate - 1));
            const auto actual = scan[-1];
            pattern += 2;
            if (expected != actual) break;
        }
    }
}

// config.exe 00424900..004249FD. Preserve alignment, word probes and zero padding.
__declspec(noinline) char* __cdecl bounded_copy_00424900(
    char* destination, const char* source, std::uint32_t count) {
    if (count == 0) return destination;
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(source);
    auto* output = reinterpret_cast<volatile std::uint8_t*>(destination);
    auto remaining = count;
    while ((reinterpret_cast<std::uintptr_t>(input) & 3u) != 0) {
        const auto value = *input++;
        *output++ = value;
        if (--remaining == 0) return destination;
        if (value == 0) goto zero_padding;
    }
    while (remaining >= 4) {
        const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(input);
        const auto marks = (probe + 0x7efefeffu) ^ ~probe;
        auto value = *reinterpret_cast<const volatile std::uint32_t*>(input);
        input += 4;
        bool end = false;
        if ((marks & 0x81010100u) != 0) {
            if ((value & 0xffu) == 0) { value = 0; end = true; }
            else if ((value & 0xff00u) == 0) { value &= 0xffu; end = true; }
            else if ((value & 0xff0000u) == 0) { value &= 0xffffu; end = true; }
            else if ((value & 0xff000000u) == 0) end = true;
        }
        *reinterpret_cast<volatile std::uint32_t*>(output) = value;
        output += 4;
        remaining -= 4;
        if (end) goto zero_padding;
    }
    while (remaining != 0) {
        const auto value = *input++;
        *output++ = value;
        --remaining;
        if (value == 0) goto zero_padding;
    }
    return destination;
zero_padding:
    while (remaining != 0 && (reinterpret_cast<std::uintptr_t>(output) & 3u) != 0) {
        *output++ = 0;
        --remaining;
    }
    while (remaining >= 4) {
        *reinterpret_cast<volatile std::uint32_t*>(output) = 0;
        output += 4;
        remaining -= 4;
    }
    while (remaining != 0) {
        *output++ = 0;
        --remaining;
    }
    return destination;
}

// config.exe 00424E30..00424E81. Only four fields of the real packet are assigned.
__declspec(noinline) std::int32_t __cdecl format_text_00424e30(
    char* destination, const char* format, ...) {
    CrtFormatPacket stream;
    stream.cursor = destination;
    stream.base = destination;
    stream.flags = 0x42;
    stream.remaining = 0x7fffffff;
    va_list arguments;
    va_start(arguments, format);
    const auto result = format_stream_00426684(&stream, format,
        reinterpret_cast<std::uintptr_t>(arguments));
    va_end(arguments);
    stream.remaining = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(stream.remaining) - 1u);
    if (stream.remaining >= 0) {
        *static_cast<volatile std::uint8_t*>(stream.cursor) = 0;
    } else {
        flush_character_0042656c(0, &stream);
    }
    return result;
}

// config.exe 0042AFEE..0042B136, including the real catch-all allocation scope.
__declspec(noinline) std::uint32_t __cdecl classify_multibyte_0042afee(
    std::uint32_t volatile kind, const void* volatile input, std::int32_t volatile bytes,
    void* volatile output, std::uint32_t volatile code_page,
    std::uint32_t volatile locale, std::uint32_t volatile strict) {
    auto backend = crt_character_backend_00446ec8;
    if (backend == 0) {
        WORD probe[2];
        if (GetStringTypeW(1, crt_empty_wide_0042fe84, 1, probe) != 0) {
            backend = 1;
        } else {
            if (GetStringTypeA(0, 1, crt_empty_0042fe80, 1, probe) == 0) return 0;
            backend = 2;
        }
        crt_character_backend_00446ec8 = backend;
    }
    if (backend == 2) {
        auto selected_locale = locale;
        if (selected_locale == 0) selected_locale = locale_enabled_00446f04;
        return GetStringTypeA(selected_locale, kind, static_cast<const char*>(input),
            bytes, static_cast<LPWORD>(output));
    }
    if (backend != 1) return 0;
    if (code_page == 0) code_page = crt_code_page_00446f14;
    const auto wide_count = MultiByteToWideChar(code_page, strict != 0 ? 9 : 1,
        static_cast<const char*>(input), bytes, nullptr, 0);
    if (wide_count == 0) return 0;
    const auto data_bytes = static_cast<std::uint32_t>(wide_count) << 1;
    WCHAR* wide = static_cast<WCHAR*>(std::malloc((data_bytes + 3u) & 0xfffffffcu));
    auto _free_wide = ::nr::make_scope_exit([&]() { std::free(wide); });
    if (wide != nullptr) {
        fill_bytes_00429570(wide, 0, data_bytes);
    }
    if (wide == nullptr) return 0;
    const auto converted = MultiByteToWideChar(code_page, 1,
        static_cast<const char*>(input), bytes, wide, wide_count);
    if (converted == 0) return 0;
    return GetStringTypeW(kind, wide, converted, static_cast<LPWORD>(output));
}

// config.exe 0042CC7D..0042CEA0. The two temporary buffers have separate scopes.
__declspec(noinline) std::int32_t __cdecl map_multibyte_0042cc7d(
    std::uint32_t volatile locale, std::uint32_t volatile flags,
    const void* volatile input, std::int32_t volatile bytes, void* volatile output,
    std::int32_t volatile capacity, std::uint32_t volatile code_page,
    std::uint32_t volatile strict) {
    if (crt_mapping_backend_00446f1c == 0) {
        if (LCMapStringW(0, 0x100, crt_empty_wide_0042fe84, 1, nullptr, 0) != 0) {
            crt_mapping_backend_00446f1c = 1;
        } else {
            if (LCMapStringA(0, 0x100, crt_empty_0042fe80, 1, nullptr, 0) == 0) return 0;
            crt_mapping_backend_00446f1c = 2;
        }
    }
    if (bytes > 0) bytes = bounded_input_length_0042cea1(input, bytes);
    const auto backend = crt_mapping_backend_00446f1c;
    if (backend == 2)
        return LCMapStringA(locale, flags, static_cast<const char*>(input),
            bytes, static_cast<char*>(output), capacity);
    if (backend != 1) return 0;
    if (code_page == 0) code_page = crt_code_page_00446f14;
    const auto wide_count = MultiByteToWideChar(code_page, strict != 0 ? 9 : 1,
        static_cast<const char*>(input), bytes, nullptr, 0);
    if (wide_count == 0) return 0;
    const auto data_bytes = static_cast<std::uint32_t>(wide_count) << 1;
    WCHAR* wide = static_cast<WCHAR*>(std::malloc((data_bytes + 3u) & 0xfffffffcu));
    auto _free_wide = ::nr::make_scope_exit([&]() { std::free(wide); });
    if (wide == nullptr) return 0;
    if (MultiByteToWideChar(code_page, 1, static_cast<const char*>(input),
        bytes, wide, wide_count) == 0) return 0;
    const auto mapped_count = LCMapStringW(locale, flags, wide, wide_count, nullptr, 0);
    if (mapped_count == 0) return 0;
    if ((flags & 0x400u) != 0) {
        if (capacity == 0) return mapped_count;
        if (mapped_count > capacity) return 0;
        return LCMapStringW(locale, flags, wide, wide_count,
            static_cast<WCHAR*>(output), capacity) != 0 ? mapped_count : 0;
    }
    const auto mapped_bytes = static_cast<std::uint32_t>(mapped_count) << 1;
    WCHAR* mapped = static_cast<WCHAR*>(std::malloc((mapped_bytes + 3u) & 0xfffffffcu));
    auto _free_mapped = ::nr::make_scope_exit([&]() { std::free(mapped); });
    if (mapped == nullptr) return 0;
    if (LCMapStringW(locale, flags, wide, wide_count, mapped, mapped_count) == 0) return 0;
    const auto result = capacity == 0
        ? WideCharToMultiByte(code_page, 0x220, mapped, mapped_count, nullptr, 0, nullptr, nullptr)
        : WideCharToMultiByte(code_page, 0x220, mapped, mapped_count,
            static_cast<char*>(output), capacity, nullptr, nullptr);
    return result;
}

// config.exe 00425FD7..00426002. The initial limit check is not repeated on retry.
__declspec(noinline) void* __cdecl crt_allocate_00425fd7(
    std::uint32_t volatile bytes, std::uint32_t volatile use_handler) {
    if (bytes > 0xffffffe0u) return nullptr;
    for (;;) {
        auto* result = crt_heap_allocate_00426003(bytes);
        if (result != nullptr) return result;
        if (use_handler == 0) return nullptr;
        if (invoke_new_handler_0042aba8(bytes) == 0) return nullptr;
    }
}

// config.exe 004279F4..00427A2C. Capture the hook once after the first message.
__declspec(noinline) void __cdecl crt_error_banner_004279f4() {
    const auto mode = crt_application_mode_00446cfc;
    if (mode == 1 || (mode == 0 && crt_console_mode_00433344 == 1)) {
        crt_error_message_00427a2d(0xfc);
        const auto hook = crt_error_hook_00446eb0;
        if (hook != nullptr) hook();
        crt_error_message_00427a2d(0xff);
    }
}

// config.exe 004299DC..00429A06. These are real 20-byte header strides, not owners.
__declspec(noinline) void* __cdecl find_small_block_004299dc(void* memory) {
    const auto count = crt_small_header_count_00447438;
    const auto first = reinterpret_cast<std::uintptr_t>(crt_small_headers_0044743c);
    const auto end = first + count * 20u;
    for (auto current = first; current < end; current += 20) {
        const auto base = field<std::uint32_t>(reinterpret_cast<void*>(current), 12);
        if (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(memory) - base) < 0x100000u)
            return reinterpret_cast<void*>(current);
    }
    return nullptr;
}

// config.exe 0042A737..0042A78D. Both output words are written only on success.
__declspec(noinline) void* __cdecl find_old_block_0042a737(
    void* memory, std::uint32_t* region, std::uint32_t* page) {
    auto* node = static_cast<void*>(&crt_old_root_00433da0);
    const auto pointer = reinterpret_cast<std::uintptr_t>(memory);
    while (pointer <= field<std::uint32_t>(node, 16) ||
        field<std::uint32_t>(node, 20) <= pointer) {
        node = field<void*>(node, 0);
        if (node == &crt_old_root_00433da0) return nullptr;
    }
    if ((pointer & 15u) != 0 || (pointer & 0xfffu) < 0x100u) return nullptr;
    *region = reinterpret_cast<std::uintptr_t>(node);
    const auto base = pointer & 0xfffff000u;
    *page = base;
    const auto index = static_cast<std::int32_t>(pointer - 0x100u - base) >> 4;
    return reinterpret_cast<void*>(base + 8u + static_cast<std::uint32_t>(index));
}

// config.exe 0042A78E..0042A7D2.
__declspec(noinline) void __cdecl free_old_block_0042a78e(
    std::uint32_t region, std::uint32_t page, void* block) {
    auto* owner = reinterpret_cast<void*>(region);
    const auto index = static_cast<std::int32_t>(page -
        field<std::uint32_t>(owner, 16)) >> 12;
    auto* slot = reinterpret_cast<void*>(region + 24u + static_cast<std::uint32_t>(index) * 8u);
    field<std::uint32_t>(slot, 0) += field<std::uint8_t>(block, 0);
    field<std::uint8_t>(block, 0) = 0;
    const auto empty = field<std::uint32_t>(slot, 0) == 0xf0u;
    field<std::uint32_t>(slot, 4) = 0xf1;
    if (empty && ++crt_old_empty_pages_00446ebc == 0x20u)
        release_old_pages_0042a675(0x10);
}

// config.exe 0042ABA8..0042ABC2. A real captured callback, not a replacement provider.
__declspec(noinline) std::int32_t __cdecl invoke_new_handler_0042aba8(
    std::uint32_t volatile bytes) {
    const auto handler = crt_new_handler_00446ec0;
    return handler != nullptr && handler(bytes) != 0 ? 1 : 0;
}

// config.exe 00429570..004295C7. Preserve the byte alignment and DWORD store phases.
__declspec(noinline) void* __cdecl fill_bytes_00429570(
    void* destination, std::int32_t value, std::uint32_t bytes) {
    if (bytes == 0) return destination;
    auto* output = static_cast<volatile std::uint8_t*>(destination);
    const auto byte = static_cast<std::uint8_t>(value);
    if (bytes > 3) {
        auto alignment = (0u - reinterpret_cast<std::uintptr_t>(destination)) & 3u;
        bytes -= alignment;
        while (alignment != 0) {
            *output++ = byte;
            --alignment;
        }
        const auto word = static_cast<std::uint32_t>(byte) * 0x01010101u;
        auto words = bytes >> 2;
        bytes &= 3;
        while (words != 0) {
            *reinterpret_cast<volatile std::uint32_t*>(output) = word;
            output += 4;
            --words;
        }
    }
    while (bytes != 0) {
        *output++ = byte;
        --bytes;
    }
    return destination;
}

// config.exe 0042656C..00426683. The second public word becomes the write result.
__declspec(noinline) std::int32_t __cdecl flush_character_0042656c(
    std::int32_t volatile character, void* volatile stream_word) {
    auto* const stream = stream_word;
    auto flags = field<std::uint32_t>(stream, 12);
    const auto descriptor = field<std::uint32_t>(stream, 16);
    if ((flags & 0x82u) == 0 || (flags & 0x40u) != 0) {
        field<std::uint32_t>(stream, 12) = flags | 0x20u;
        return -1;
    }
    if ((flags & 1u) != 0) {
        field<std::uint32_t>(stream, 4) = 0;
        if ((flags & 0x10u) == 0) {
            field<std::uint32_t>(stream, 12) = flags | 0x20u;
            return -1;
        }
        field<void*>(stream, 0) = field<void*>(stream, 8);
        field<std::uint32_t>(stream, 12) = flags & 0xfffffffeu;
    }
    flags = field<std::uint32_t>(stream, 12);
    field<std::uint32_t>(stream, 4) = 0;
    stream_word = nullptr;
    field<std::uint32_t>(stream, 12) = (flags & 0xffffffefu) | 2u;
    if ((flags & 0x10cu) == 0 &&
        ((stream != crt_stdout_00433390 && stream != crt_stderr_004333b0) ||
            descriptor_is_console_0042b443(descriptor) == 0))
        allocate_stream_buffer_0042b3ff(stream);
    std::int32_t expected;
    if ((field<std::uint16_t>(stream, 12) & 0x108u) != 0) {
        const auto base = reinterpret_cast<std::uintptr_t>(field<void*>(stream, 8));
        expected = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(field<void*>(stream, 0)) - base);
        field<void*>(stream, 0) = reinterpret_cast<void*>(base + 1);
        field<std::uint32_t>(stream, 4) = field<std::uint32_t>(stream, 24) - 1u;
        if (expected >= 1) {
            const auto written = write_descriptor_0042b20f(
                descriptor, reinterpret_cast<const void*>(base), static_cast<std::uint32_t>(expected));
            stream_word = reinterpret_cast<void*>(static_cast<std::uint32_t>(written));
        } else {
            auto* descriptor_record = static_cast<void*>(crt_bad_descriptor_00433af0);
            if (descriptor != 0xffffffffu) {
                auto* page = crt_descriptor_pages_00447460[static_cast<std::int32_t>(descriptor) >> 5];
                descriptor_record = static_cast<std::uint8_t*>(page) + (descriptor & 31u) * 36u;
            }
            if ((field<std::uint8_t>(descriptor_record, 4) & 0x20u) != 0)
                seek_descriptor_0042b137(descriptor, 0, 2);
        }
        *static_cast<volatile std::uint8_t*>(field<void*>(stream, 8)) =
            static_cast<std::uint8_t>(character);
    } else {
        expected = 1;
        const auto written = write_descriptor_0042b20f(descriptor,
            const_cast<const std::int32_t*>(&character), 1);
        stream_word = reinterpret_cast<void*>(static_cast<std::uint32_t>(written));
    }
    if (reinterpret_cast<std::uintptr_t>(stream_word) == static_cast<std::uint32_t>(expected))
        return static_cast<std::uint8_t>(character);
    field<std::uint32_t>(stream, 12) |= 0x20u;
    return -1;
}

// config.exe 00427A2D..00427B7F. WriteFile uses the real public message word as output.
__declspec(noinline) void __cdecl crt_error_message_00427a2d(DWORD message) {
    const auto original = message;
    std::uint32_t index = 0;
    while (index != 18 && original != crt_error_table_00433b28[index].code) ++index;
    if (original != crt_error_table_00433b28[index].code) return;
    const auto mode = crt_application_mode_00446cfc;
    if (mode == 1 || (mode == 0 && crt_console_mode_00433344 == 1)) {
        auto* text = crt_error_table_00433b28[index].text;
        const auto bytes = string_length_00429910(text);
        text = crt_error_table_00433b28[index].text;
        const auto handle = GetStdHandle(STD_ERROR_HANDLE);
        WriteFile(handle, text, bytes, &message, nullptr);
        return;
    }
    if (original == 0xfc) return;
    CrtErrorScratch scratch;
    if (GetModuleFileNameA(nullptr, scratch.program, 260) == 0)
        copy_string_004261a0(scratch.program, crt_unknown_program_0042fd2c);
    auto* shown = scratch.program;
    if (string_length_00429910(scratch.program) + 1u > 60u) {
        shown = scratch.program + string_length_00429910(scratch.program) - 59u;
        bounded_copy_00424900(shown, crt_short_program_0042fd28, 3);
    }
    copy_string_004261a0(scratch.message, crt_error_prefix_0042fd0c);
    concat_string_004261b0(scratch.message, shown);
    concat_string_004261b0(scratch.message, crt_error_break_0042fd08);
    concat_string_004261b0(scratch.message, crt_error_table_00433b28[index].text);
    crt_message_box_0042bc67(scratch.message, crt_error_title_0042fce0, 0x12010);
}

// config.exe 00429A07..00429D2F. Free-list fields are bounded views, not class owners.
__declspec(noinline) void __cdecl free_small_block_00429a07(void* header, void* memory) {
    auto* metadata = field<void*>(header, 16);
    auto block = reinterpret_cast<std::uintptr_t>(memory) - 4u;
    const auto page = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(memory) -
        field<std::uint32_t>(header, 12)) >> 15;
    auto* counts = static_cast<std::uint8_t*>(metadata) + 0x144u + page * 0x204u;
    auto size = field<std::uint32_t>(reinterpret_cast<void*>(block), 0) - 1u;
    if ((size & 1u) != 0) return;
    auto* following = reinterpret_cast<void*>(block + size);
    const auto next_size = field<std::uint32_t>(following, 0);
    const auto previous_size = field<std::uint32_t>(reinterpret_cast<void*>(block - 4u), 0);
    if ((next_size & 1u) == 0) {
        auto bin = static_cast<std::uint32_t>((static_cast<std::int32_t>(next_size) >> 4) - 1);
        if (bin > 63u) bin = 63;
        if (field<void*>(following, 4) == field<void*>(following, 8)) {
            const auto mask = ~(0x80000000u >> (bin & 31u));
            const auto offset = bin < 32u ? 0x44u : 0xc4u;
            field<std::uint32_t>(metadata, offset + page * 4u) &= mask;
            auto& presence = field<std::uint8_t>(metadata, 4u + bin);
            presence = static_cast<std::uint8_t>(presence - 1u);
            if (presence == 0) field<std::uint32_t>(header, bin < 32u ? 0 : 4) &= mask;
        }
        size += next_size;
        auto* previous = field<void*>(following, 8);
        auto* next = field<void*>(following, 4);
        field<void*>(previous, 4) = next;
        field<void*>(next, 8) = previous;
    }
    auto bin = static_cast<std::uint32_t>((static_cast<std::int32_t>(size) >> 4) - 1);
    if (bin > 63u) bin = 63;
    std::uint32_t old_bin = 0;
    if ((previous_size & 1u) == 0) {
        block -= previous_size;
        old_bin = static_cast<std::uint32_t>((static_cast<std::int32_t>(previous_size) >> 4) - 1);
        if (old_bin > 63u) old_bin = 63;
        size += previous_size;
        bin = static_cast<std::uint32_t>((static_cast<std::int32_t>(size) >> 4) - 1);
        if (bin > 63u) bin = 63;
        auto* node = reinterpret_cast<void*>(block);
        if (old_bin != bin) {
            if (field<void*>(node, 4) == field<void*>(node, 8)) {
                const auto mask = ~(0x80000000u >> (old_bin & 31u));
                const auto offset = old_bin < 32u ? 0x44u : 0xc4u;
                field<std::uint32_t>(metadata, offset + page * 4u) &= mask;
                auto& presence = field<std::uint8_t>(metadata, 4u + old_bin);
                presence = static_cast<std::uint8_t>(presence - 1u);
                if (presence == 0) field<std::uint32_t>(header, old_bin < 32u ? 0 : 4) &= mask;
            }
            auto* previous = field<void*>(node, 8);
            auto* next = field<void*>(node, 4);
            field<void*>(previous, 4) = next;
            field<void*>(next, 8) = previous;
        }
    }
    auto* node = reinterpret_cast<void*>(block);
    if ((previous_size & 1u) != 0 || old_bin != bin) {
        auto* head = counts + bin * 8u;
        field<void*>(node, 4) = field<void*>(head, 4);
        field<void*>(node, 8) = head;
        field<void*>(head, 4) = node;
        field<void*>(field<void*>(node, 4), 8) = node;
        if (field<void*>(node, 4) == field<void*>(node, 8)) {
            const auto mask = 0x80000000u >> (bin & 31u);
            auto& presence = field<std::uint8_t>(metadata, 4u + bin);
            const auto old = presence;
            presence = static_cast<std::uint8_t>(old + 1u);
            if (old == 0) field<std::uint32_t>(header, bin < 32u ? 0 : 4) |= mask;
            field<std::uint32_t>(metadata, (bin < 32u ? 0x44u : 0xc4u) + page * 4u) |= mask;
        }
    }
    field<std::uint32_t>(node, 0) = size;
    field<std::uint32_t>(node, size - 4u) = size;
    field<std::uint32_t>(counts, 0) -= 1u;
    if (field<std::uint32_t>(counts, 0) != 0) return;
    if (crt_small_empty_00447434 != nullptr) {
        auto* empty = crt_small_empty_00447434;
        VirtualFree(reinterpret_cast<void*>(field<std::uint32_t>(empty, 12) +
            crt_small_empty_page_0044742c * 0x8000u), 0x8000, MEM_DECOMMIT);
        empty = crt_small_empty_00447434;
        const auto empty_page = crt_small_empty_page_0044742c;
        field<std::uint32_t>(empty, 8) |= 0x80000000u >> (empty_page & 31u);
        auto* empty_metadata = field<void*>(empty, 16);
        field<std::uint32_t>(empty_metadata, 0xc4u + empty_page * 4u) = 0;
        auto& presence = field<std::uint8_t>(empty_metadata, 0x43);
        presence = static_cast<std::uint8_t>(presence - 1u);
        if (presence == 0) field<std::uint32_t>(empty, 4) &= 0xfffffffeu;
        if (field<std::uint32_t>(empty, 8) == 0xffffffffu) {
            VirtualFree(field<void*>(empty, 12), 0, MEM_RELEASE);
            HeapFree(crt_heap_00447444, 0, field<void*>(crt_small_empty_00447434, 16));
            empty = crt_small_empty_00447434;
            const auto end = reinterpret_cast<std::uintptr_t>(crt_small_headers_0044743c) +
                crt_small_header_count_00447438 * 20u;
            move_bytes_004295d0(empty, static_cast<std::uint8_t*>(empty) + 20,
                end - reinterpret_cast<std::uintptr_t>(empty) - 20u);
            --crt_small_header_count_00447438;
            if (reinterpret_cast<std::uintptr_t>(crt_small_empty_00447434) <
                reinterpret_cast<std::uintptr_t>(header))
                header = static_cast<std::uint8_t*>(header) - 20;
            crt_small_search_00447430 = crt_small_headers_0044743c;
        }
    }
    crt_small_empty_page_0044742c = page;
    crt_small_empty_00447434 = header;
}

// config.exe 00429D30..0042A038. The public request word is reused as a header word.
__declspec(noinline) void* __cdecl allocate_small_block_00429d30(std::uint32_t volatile bytes) {
    const auto request = bytes;
    const auto needed = (request + 23u) & 0xfffffff0u;
    const auto first_bin = (static_cast<std::int32_t>(request + 23u) >> 4) - 1;
    auto* first = static_cast<std::uint8_t*>(crt_small_headers_0044743c);
    auto* end = first + crt_small_header_count_00447438 * 20u;
    auto* current = static_cast<std::uint8_t*>(crt_small_search_00447430);
    bytes = reinterpret_cast<std::uintptr_t>(current);
    std::uint32_t low, high;
    if (first_bin < 32) {
        low = 0xffffffffu >> (static_cast<std::uint32_t>(first_bin) & 31u);
        high = 0xffffffffu;
    } else {
        low = 0;
        high = 0xffffffffu >> ((static_cast<std::uint32_t>(first_bin) - 32u) & 31u);
    }
    for (; current < end &&
        (field<std::uint32_t>(current, 4) & high) == 0 &&
        (field<std::uint32_t>(current, 0) & low) == 0; current += 20) {
    }
    if (current == end) {
        current = first;
        auto* search = static_cast<std::uint8_t*>(crt_small_search_00447430);
        while (current < search &&
            (field<std::uint32_t>(current, 4) & high) == 0 &&
            (field<std::uint32_t>(current, 0) & low) == 0) current += 20;
        if (current == search) {
            while (current < end && field<std::uint32_t>(current, 8) == 0) current += 20;
            if (current == end) {
                current = first;
                while (current < search && field<std::uint32_t>(current, 8) == 0) current += 20;
                if (current == search) {
                    current = static_cast<std::uint8_t*>(create_small_header_0042a039());
                    bytes = reinterpret_cast<std::uintptr_t>(current);
                    if (current == nullptr) return nullptr;
                }
            }
            bytes = reinterpret_cast<std::uintptr_t>(current);
            const auto page = commit_small_page_0042a0ea(current);
            field<std::int32_t>(field<void*>(current, 16), 0) = page;
            if (field<std::int32_t>(field<void*>(current, 16), 0) == -1) return nullptr;
        }
    }
    bytes = reinterpret_cast<std::uintptr_t>(current);
    crt_small_search_00447430 = current;
    auto* metadata = field<void*>(current, 16);
    auto page = field<std::int32_t>(metadata, 0);
    if (page == -1 ||
        ((field<std::uint32_t>(metadata, 0xc4u + static_cast<std::uint32_t>(page) * 4u) & high) == 0 &&
         (field<std::uint32_t>(metadata, 0x44u + static_cast<std::uint32_t>(page) * 4u) & low) == 0)) {
        page = 0;
        while ((field<std::uint32_t>(metadata, 0xc4u + static_cast<std::uint32_t>(page) * 4u) & high) == 0 &&
            (field<std::uint32_t>(metadata, 0x44u + static_cast<std::uint32_t>(page) * 4u) & low) == 0)
            ++page;
    }
    auto* counts = static_cast<std::uint8_t*>(metadata) + 0x144u + static_cast<std::uint32_t>(page) * 0x204u;
    auto mask = field<std::uint32_t>(metadata, 0x44u + static_cast<std::uint32_t>(page) * 4u) & low;
    std::int32_t bin = 0;
    if (mask == 0) {
        mask = field<std::uint32_t>(metadata, 0xc4u + static_cast<std::uint32_t>(page) * 4u) & high;
        bin = 32;
    }
    while (static_cast<std::int32_t>(mask) >= 0) {
        ++bin;
        mask <<= 1;
    }
    auto* block = field<void*>(counts, static_cast<std::uint32_t>(bin) * 8u + 4u);
    const auto remainder = field<std::uint32_t>(block, 0) - needed;
    auto remainder_bin = (static_cast<std::int32_t>(remainder) >> 4) - 1;
    if (remainder_bin > 63) remainder_bin = 63;
    if (remainder_bin != bin) {
        if (field<void*>(block, 4) == field<void*>(block, 8)) {
            const auto bit = ~(0x80000000u >> (static_cast<std::uint32_t>(bin) & 31u));
            field<std::uint32_t>(metadata,
                (bin < 32 ? 0x44u : 0xc4u) + static_cast<std::uint32_t>(page) * 4u) &= bit;
            auto& presence = field<std::uint8_t>(metadata, 4u + static_cast<std::uint32_t>(bin));
            presence = static_cast<std::uint8_t>(presence - 1u);
            if (presence == 0) field<std::uint32_t>(current, bin < 32 ? 0 : 4) &= bit;
        }
        auto* previous = field<void*>(block, 8);
        auto* next = field<void*>(block, 4);
        field<void*>(previous, 4) = next;
        field<void*>(next, 8) = previous;
        if (remainder != 0) {
            auto* head = counts + static_cast<std::uint32_t>(remainder_bin) * 8u;
            field<void*>(block, 4) = field<void*>(head, 4);
            field<void*>(block, 8) = head;
            field<void*>(head, 4) = block;
            field<void*>(field<void*>(block, 4), 8) = block;
            if (field<void*>(block, 4) == field<void*>(block, 8)) {
                auto& presence = field<std::uint8_t>(metadata,
                    4u + static_cast<std::uint32_t>(remainder_bin));
                const auto old = presence;
                presence = static_cast<std::uint8_t>(old + 1u);
                const auto bit = 0x80000000u >> (static_cast<std::uint32_t>(remainder_bin) & 31u);
                if (old == 0) field<std::uint32_t>(current, remainder_bin < 32 ? 0 : 4) |= bit;
                field<std::uint32_t>(metadata, (remainder_bin < 32 ? 0x44u : 0xc4u) +
                    static_cast<std::uint32_t>(page) * 4u) |= bit;
            }
        }
    }
    if (remainder != 0) {
        field<std::uint32_t>(block, 0) = remainder;
        field<std::uint32_t>(block, remainder - 4u) = remainder;
    }
    auto* allocated = static_cast<std::uint8_t*>(block) + remainder;
    field<std::uint32_t>(allocated, 0) = needed + 1u;
    field<std::uint32_t>(allocated, needed - 4u) = needed + 1u;
    const auto old_count = field<std::uint32_t>(counts, 0);
    field<std::uint32_t>(counts, 0) = old_count + 1u;
    if (old_count == 0 && current == crt_small_empty_00447434 &&
        static_cast<std::uint32_t>(page) == crt_small_empty_page_0044742c)
        crt_small_empty_00447434 = nullptr;
    field<std::int32_t>(metadata, 0) = page;
    return allocated + 4;
}

// config.exe 0042A7D3..0042A9DA. Real circular-region and page-descriptor searches.
__declspec(noinline) void* __cdecl allocate_old_block_0042a7d3(std::uint32_t volatile amount) {
    auto request = amount;
    auto* region = static_cast<std::uint8_t*>(crt_old_cursor_00435dc0);
    for (;;) {
        if (field<std::uint32_t>(region, 16) != 0xffffffffu) {
            auto* descriptor = field<std::uint8_t*>(region, 8);
            auto page = field<std::uint32_t>(region, 16) +
                ((reinterpret_cast<std::uintptr_t>(descriptor) -
                    reinterpret_cast<std::uintptr_t>(region) - 24u) >> 3) * 0x1000u;
            while (descriptor < region + 0x2018) {
                if (static_cast<std::int32_t>(request) <= field<std::int32_t>(descriptor, 0) &&
                    request < field<std::uint32_t>(descriptor, 4)) {
                    auto* result = allocate_old_span_0042a9db(
                        reinterpret_cast<void*>(page), field<std::uint32_t>(descriptor, 0), request);
                    if (result != nullptr) {
                        crt_old_cursor_00435dc0 = region;
                        field<std::uint32_t>(descriptor, 0) -= request;
                        field<void*>(region, 8) = descriptor;
                        return result;
                    }
                    field<std::uint32_t>(descriptor, 4) = request;
                }
                descriptor += 8;
                page += 0x1000;
            }
            request = amount;
            auto* limit = field<std::uint8_t*>(region, 8);
            descriptor = region + 24;
            page = field<std::uint32_t>(region, 16);
            while (descriptor < limit) {
                if (static_cast<std::int32_t>(request) <= field<std::int32_t>(descriptor, 0) &&
                    request < field<std::uint32_t>(descriptor, 4)) {
                    auto* result = allocate_old_span_0042a9db(
                        reinterpret_cast<void*>(page), field<std::uint32_t>(descriptor, 0), request);
                    if (result != nullptr) {
                        crt_old_cursor_00435dc0 = region;
                        field<std::uint32_t>(descriptor, 0) -= request;
                        field<void*>(region, 8) = descriptor;
                        return result;
                    }
                    field<std::uint32_t>(descriptor, 4) = request;
                }
                descriptor += 8;
                page += 0x1000;
            }
            request = amount;
        }
        region = field<std::uint8_t*>(region, 0);
        if (region != crt_old_cursor_00435dc0) continue;
        auto* const root = reinterpret_cast<std::uint8_t*>(&crt_old_root_00433da0);
        region = root;
        while (field<std::uint32_t>(region, 16) == 0xffffffffu ||
            field<std::uint32_t>(region, 12) == 0) {
            region = field<std::uint8_t*>(region, 0);
            if (region == root) {
                region = static_cast<std::uint8_t*>(create_old_region_0042a4db());
                if (region == nullptr) return nullptr;
                auto* first_page = field<std::uint8_t*>(region, 16);
                field<std::uint8_t>(first_page, 8) = static_cast<std::uint8_t>(request);
                crt_old_cursor_00435dc0 = region;
                field<void*>(first_page, 0) = first_page + request + 8u;
                field<std::uint32_t>(first_page, 4) = 0xf0u - request;
                field<std::uint32_t>(region, 24) -= static_cast<std::uint8_t>(request);
                return first_page + 0x100;
            }
        }
        auto* first_descriptor = field<std::uint8_t*>(region, 12);
        auto* cursor = first_descriptor;
        auto remaining = field<std::uint32_t>(first_descriptor, 0);
        std::uint32_t pages = 0;
        auto page = field<std::uint32_t>(region, 16) +
            ((reinterpret_cast<std::uintptr_t>(first_descriptor) -
                reinterpret_cast<std::uintptr_t>(region) - 24u) >> 3) * 0x1000u;
        while (remaining == 0xffffffffu && pages < 16u) {
            cursor += 8;
            ++pages;
            remaining = field<std::uint32_t>(cursor, 0);
        }
        auto* const first_page = reinterpret_cast<std::uint8_t*>(page);
        if (VirtualAlloc(first_page, pages << 12, MEM_COMMIT, PAGE_READWRITE) != first_page)
            return nullptr;
        fill_bytes_00429570(first_page, static_cast<std::int32_t>(pages << 12), 0);
        cursor = first_descriptor;
        auto* initialized = first_page;
        for (auto count = pages; count != 0; --count) {
            field<std::uint8_t>(initialized, 0xf8) = 0xff;
            field<void*>(initialized, 0) = initialized + 8;
            field<std::uint32_t>(initialized, 4) = 0xf0;
            field<std::uint32_t>(cursor, 0) = 0xf0;
            field<std::uint32_t>(cursor, 4) = 0xf1;
            initialized += 0x1000;
            cursor += 8;
        }
        while (cursor < region + 0x2018 && field<std::uint32_t>(cursor, 0) != 0xffffffffu)
            cursor += 8;
        crt_old_cursor_00435dc0 = region;
        field<void*>(region, 12) = cursor < region + 0x2018 ? cursor : nullptr;
        field<std::uint8_t>(first_page, 8) = static_cast<std::uint8_t>(request);
        field<void*>(region, 8) = first_descriptor;
        field<std::uint32_t>(first_descriptor, 0) -= request;
        field<std::uint32_t>(first_page, 4) -= request;
        field<void*>(first_page, 0) = first_page + request + 8u;
        return first_page + 0x100;
    }
}

// config.exe 00426684..00426DA4. Native table-driven printf, not a host formatter.
__declspec(noinline) std::int32_t __cdecl format_stream_00426684(
    void* volatile stream, const char* volatile format, std::uint32_t volatile arguments) {
    char buffer[512];
    char prefix[2];
    char converted[4];
    std::uint32_t floating[2];
    std::int32_t state = 0, written = 0, length = 0;
    std::int32_t precision = -1, width = 0, prefix_bytes = 0, uppercase = 0;
    std::int32_t hex_adjust = 0;
    std::uint32_t flags = 0;
    bool suppress = false, wide = false;
    const void* data = nullptr;
    auto* cursor = format;
    auto character = static_cast<std::uint8_t>(*cursor++);
    format = cursor;
    while (character != 0) {
        if (written < 0) break;
        const auto signed_character = static_cast<std::int8_t>(character);
        const auto category = signed_character >= 0x20 && signed_character <= 0x78
            ? format_states_0042f9b0[static_cast<std::uint32_t>(signed_character) - 0x20u] & 15u
            : 0u;
        state = format_states_0042f9b0[category * 8u + static_cast<std::uint32_t>(state)] >> 4;
        switch (state) {
        case 0:
literal:
            wide = false;
            if ((character_classes_0043383c[static_cast<std::uint32_t>(character) * 2u + 1u] & 0x80u) != 0) {
                put_format_byte_00426dc5(static_cast<std::int8_t>(character), stream, &written);
                cursor = format;
                character = static_cast<std::uint8_t>(*cursor++);
                format = cursor;
            }
            put_format_byte_00426dc5(static_cast<std::int8_t>(character), stream, &written);
            break;
        case 1:
            precision = -1;
            uppercase = 0;
            suppress = false;
            width = 0;
            prefix_bytes = 0;
            flags = 0;
            wide = false;
            break;
        case 2:
            if (character == ' ') flags |= 2u;
            else if (character == '#') flags |= 0x80u;
            else if (character == '+') flags |= 1u;
            else if (character == '-') flags |= 4u;
            else if (character == '0') flags |= 8u;
            break;
        case 3:
            if (character == '*') {
                width = static_cast<std::int32_t>(read_va_word_00426e63(&arguments));
                if (width < 0) {
                    flags |= 4u;
                    width = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(width));
                }
            } else {
                width = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) * 10u +
                    static_cast<std::uint32_t>(static_cast<std::int32_t>(signed_character) - 0x30));
            }
            break;
        case 4:
            precision = 0;
            break;
        case 5:
            if (character == '*') {
                precision = static_cast<std::int32_t>(read_va_word_00426e63(&arguments));
                if (precision < 0) precision = -1;
            } else {
                precision = static_cast<std::int32_t>(static_cast<std::uint32_t>(precision) * 10u +
                    static_cast<std::uint32_t>(static_cast<std::int32_t>(signed_character) - 0x30));
            }
            break;
        case 6:
            if (character == 'I') {
                cursor = format;
                if (cursor[0] != '6' || cursor[1] != '4') {
                    state = 0;
                    goto literal;
                }
                format = cursor + 2;
                flags |= 0x8000u;
            } else if (character == 'h') flags |= 0x20u;
            else if (character == 'l') flags |= 0x10u;
            else if (character == 'w') flags |= 0x800u;
            break;
        case 7: {
            std::uint32_t radix = 0;
            switch (character) {
            case 'C':
                if ((flags & 0x830u) == 0) flags |= 0x800u;
                [[fallthrough]];
            case 'c':
                if ((flags & 0x810u) == 0) {
                    buffer[0] = static_cast<char>(read_va_word_00426e63(&arguments));
                    length = 1;
                } else {
                    const auto value = read_va_wide_00426e80(&arguments);
                    length = wide_to_multibyte_0042b46c(buffer, static_cast<WCHAR>(value));
                    if (length < 0) suppress = true;
                }
                data = buffer;
                break;
            case 'Z': {
                auto* counted = reinterpret_cast<void*>(read_va_word_00426e63(&arguments));
                if (counted == nullptr || field<void*>(counted, 4) == nullptr) {
                    data = crt_null_text_00433a60;
                    length = static_cast<std::int32_t>(string_length_00429910(static_cast<const char*>(data)));
                } else {
                    data = field<void*>(counted, 4);
                    const auto count = static_cast<std::int32_t>(field<std::int16_t>(counted, 0));
                    if ((flags & 0x800u) == 0) {
                        wide = false;
                        length = count;
                    } else {
                        wide = true;
                        length = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) >> 1);
                    }
                }
                break;
            }
            case 'E':
            case 'G':
                uppercase = 1;
                character = static_cast<std::uint8_t>(character + 0x20u);
                [[fallthrough]];
            case 'e':
            case 'f':
            case 'g': {
                flags |= 0x40u;
                data = buffer;
                if (precision < 0) precision = 6;
                else if (precision == 0 && character == 'g') precision = 1;
                const auto value = arguments;
                arguments = value + 8u;
                floating[0] = *reinterpret_cast<const volatile std::uint32_t*>(
                    static_cast<std::uintptr_t>(value));
                floating[1] = *reinterpret_cast<const volatile std::uint32_t*>(
                    static_cast<std::uintptr_t>(value + 4u));
                crt_float_dispatch_004335f0.convert(floating, buffer, static_cast<std::int8_t>(character),
                    precision, uppercase);
                const auto alternate = flags & 0x80u;
                if (alternate != 0 && precision == 0) crt_float_dispatch_004335f0.decimal(buffer);
                if (character == 'g' && alternate == 0) crt_float_dispatch_004335f0.trim(buffer);
                if (buffer[0] == '-') {
                    flags |= 0x100u;
                    data = buffer + 1;
                }
                length = static_cast<std::int32_t>(string_length_00429910(static_cast<const char*>(data)));
                break;
            }
            case 'S':
                if ((flags & 0x830u) == 0) flags |= 0x800u;
                [[fallthrough]];
            case 's': {
                auto limit = precision == -1 ? 0x7fffffff : precision;
                auto* text = reinterpret_cast<void*>(read_va_word_00426e63(&arguments));
                if ((flags & 0x810u) == 0) {
                    if (text == nullptr) text = const_cast<char*>(crt_null_text_00433a60);
                    data = text;
                    auto pointer = reinterpret_cast<std::uintptr_t>(text);
                    const auto first = pointer;
                    while (limit != 0 && *reinterpret_cast<const volatile std::uint8_t*>(pointer) != 0) {
                        limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(limit) - 1u);
                        ++pointer;
                    }
                    length = static_cast<std::int32_t>(pointer - first);
                } else {
                    if (text == nullptr) text = const_cast<WCHAR*>(crt_null_wide_00433a64);
                    wide = true;
                    data = text;
                    auto pointer = reinterpret_cast<std::uintptr_t>(text);
                    const auto first = pointer;
                    while (limit != 0 && *reinterpret_cast<const volatile WCHAR*>(pointer) != 0) {
                        limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(limit) - 1u);
                        pointer += 2;
                    }
                    length = static_cast<std::int32_t>(pointer - first) >> 1;
                }
                break;
            }
            case 'n': {
                auto* output = reinterpret_cast<void*>(read_va_word_00426e63(&arguments));
                if ((flags & 0x20u) == 0) field<std::int32_t>(output, 0) = written;
                else field<std::uint16_t>(output, 0) = static_cast<std::uint16_t>(written);
                suppress = true;
                break;
            }
            case 'd':
            case 'i':
                flags |= 0x40u;
                [[fallthrough]];
            case 'u':
                radix = 10;
                break;
            case 'o':
                radix = 8;
                if ((flags & 0x80u) != 0) flags |= 0x200u;
                break;
            case 'p':
                precision = 8;
                [[fallthrough]];
            case 'X':
                hex_adjust = 7;
                radix = 16;
                if ((flags & 0x80u) != 0) {
                    prefix[0] = '0';
                    prefix[1] = static_cast<char>(hex_adjust + 'Q');
                    prefix_bytes = 2;
                }
                break;
            case 'x':
                hex_adjust = 0x27;
                radix = 16;
                if ((flags & 0x80u) != 0) {
                    prefix[0] = '0';
                    prefix[1] = static_cast<char>(hex_adjust + 'Q');
                    prefix_bytes = 2;
                }
                break;
            default:
                break;
            }
            if (radix != 0) {
                std::uint64_t number;
                if ((flags & 0x8000u) != 0) {
                    number = read_va_quad_00426e70(&arguments);
                } else {
                    auto word = read_va_word_00426e63(&arguments);
                    if ((flags & 0x20u) != 0) {
                        if ((flags & 0x40u) == 0) word &= 0xffffu;
                        else word = static_cast<std::uint32_t>(static_cast<std::int16_t>(word));
                    }
                    number = (flags & 0x40u) == 0 ? word :
                        static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(word)));
                }
                if ((flags & 0x40u) != 0 && static_cast<std::int64_t>(number) < 0) {
                    flags |= 0x100u;
                    number = 0u - number;
                }
                if ((flags & 0x8000u) == 0) number &= 0xffffffffu;
                if (precision < 0) precision = 1;
                else flags &= 0xfffffff7u;
                if (number == 0) prefix_bytes = 0;
                const auto last = reinterpret_cast<std::uintptr_t>(buffer + 511);
                auto digit = last;
                for (;;) {
                    const auto old_precision = precision;
                    precision = static_cast<std::int32_t>(static_cast<std::uint32_t>(precision) - 1u);
                    if (old_precision < 1 && number == 0) break;
                    auto value = static_cast<std::uint32_t>(number % radix) + 0x30u;
                    number /= radix;
                    if (value > 0x39u) value += static_cast<std::uint32_t>(hex_adjust);
                    *reinterpret_cast<volatile char*>(digit--) = static_cast<char>(value);
                }
                length = static_cast<std::int32_t>(last - digit);
                data = reinterpret_cast<const void*>(digit + 1);
                if ((flags & 0x200u) != 0 &&
                    (*static_cast<const volatile char*>(data) != '0' || length == 0)) {
                    *reinterpret_cast<volatile char*>(digit) = '0';
                    data = reinterpret_cast<const void*>(digit);
                    length = static_cast<std::int32_t>(static_cast<std::uint32_t>(length) + 1u);
                }
            }
            if (!suppress) {
                if ((flags & 0x40u) != 0) {
                    if ((flags & 0x100u) != 0) prefix[0] = '-';
                    else if ((flags & 1u) != 0) prefix[0] = '+';
                    else if ((flags & 2u) != 0) prefix[0] = ' ';
                    else goto no_sign;
                    prefix_bytes = 1;
                }
no_sign:
                const auto padding = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) -
                    static_cast<std::uint32_t>(prefix_bytes) - static_cast<std::uint32_t>(length));
                const auto original_flags = flags;
                if ((flags & 12u) == 0) repeat_format_byte_00426dfa(' ', padding, stream, &written);
                write_format_bytes_00426e2b(prefix, prefix_bytes, stream, &written);
                if ((original_flags & 8u) != 0 && (original_flags & 4u) == 0)
                    repeat_format_byte_00426dfa('0', padding, stream, &written);
                if (wide && length >= 1) {
                    auto pointer = reinterpret_cast<std::uintptr_t>(data);
                    auto remaining = length;
                    while (remaining != 0) {
                        const auto value = *reinterpret_cast<const volatile WCHAR*>(pointer);
                        pointer += 2;
                        const auto bytes = wide_to_multibyte_0042b46c(converted, value);
                        if (bytes < 1) break;
                        write_format_bytes_00426e2b(converted, bytes, stream, &written);
                        --remaining;
                    }
                } else {
                    write_format_bytes_00426e2b(data, length, stream, &written);
                }
                if ((flags & 4u) != 0) repeat_format_byte_00426dfa(' ', padding, stream, &written);
            }
            break;
        }
        default:
            break;
        }
        cursor = format;
        character = static_cast<std::uint8_t>(*cursor++);
        format = cursor;
    }
    return written;
}

// config.exe 0042606A..00426072 and004260C9..004260D1: real finally entries.
__declspec(noinline) void __cdecl heap_small_unlock_0042606a() {
    crt_unlock_00426189(9);
}
__declspec(noinline) void __cdecl heap_old_unlock_004260c9() {
    crt_unlock_00426189(9);
}

// config.exe 00429994..004299DB. Only successful allocation resets the search state.
__declspec(noinline) std::uint32_t __cdecl initialize_small_heap_00429994(
    std::uint32_t volatile threshold) {
    auto* const headers = HeapAlloc(crt_heap_00447444, 0, 0x140);
    crt_small_headers_0044743c = headers;
    if (headers == nullptr) return 0;
    const auto limit = threshold;
    crt_small_empty_00447434 = nullptr;
    crt_small_header_count_00447438 = 0;
    crt_small_search_00447430 = headers;
    crt_small_heap_limit_00447440 = limit;
    crt_small_header_capacity_00447428 = 16;
    return 1;
}

// config.exe 00427652..0042767E. The two output bytes are written separately.
__declspec(noinline) void __cdecl image_linker_version_00427652(std::uint32_t* output) {
    field<std::uint32_t>(output, 0) &= 0u;
    auto* const module = GetModuleHandleA(nullptr);
    if (field<std::uint16_t>(module, 0) == 0x5a4d) {
        const auto offset = field<std::uint32_t>(module, 0x3c);
        if (offset != 0) {
            auto* const header = reinterpret_cast<void*>(
                reinterpret_cast<std::uintptr_t>(module) + offset);
            field<std::uint8_t>(output, 0) = field<std::uint8_t>(header, 0x1a);
            field<std::uint8_t>(output, 1) = field<std::uint8_t>(header, 0x1b);
        }
    }
}

// config.exe 0042767F..004277C6. Failed/truncated API output gets no new terminator.
__declspec(noinline) std::uint32_t __cdecl select_heap_mode_0042767f() {
    OSVERSIONINFOA operating_system;
    operating_system.dwOSVersionInfoSize = sizeof(operating_system);
    if (get_version_ex_iat_0042f09c(&operating_system) != 0 &&
        operating_system.dwPlatformId == VER_PLATFORM_WIN32_NT &&
        operating_system.dwMajorVersion >= 5)
        return 1;
    char environment[0x1090];
    char executable[0x104];
    if (GetEnvironmentVariableA(crt_heap_selection_name_0042fa3c,
        environment, sizeof(environment)) != 0) {
        auto* cursor = reinterpret_cast<volatile std::uint8_t*>(environment);
        while (*cursor != 0) {
            const auto value = *cursor;
            if (value >= 'a' && value <= 'z')
                *cursor = static_cast<std::uint8_t>(value - 0x20);
            ++cursor;
        }
        const char* selected;
        if (compare_prefix_00424d70(crt_global_heap_prefix_0042fa24, environment, 0x16) == 0) {
            selected = environment;
        } else {
            GetModuleFileNameA(nullptr, executable, sizeof(executable));
            cursor = reinterpret_cast<volatile std::uint8_t*>(executable);
            while (*cursor != 0) {
                const auto value = *cursor;
                if (value >= 'a' && value <= 'z')
                    *cursor = static_cast<std::uint8_t>(value - 0x20);
                ++cursor;
            }
            selected = find_substring_00424db0(environment, executable);
        }
        if (selected != nullptr) {
            const auto* comma = find_character_004264b0(selected, ',');
            if (comma != nullptr) {
                auto* const value = const_cast<char*>(comma + 1);
                cursor = reinterpret_cast<volatile std::uint8_t*>(value);
                while (*cursor != 0) {
                    if (*cursor == ';') *cursor = 0;
                    else ++cursor;
                }
                const auto mode = parse_signed_integer_0042ba4b(value, nullptr, 10);
                if (mode == 2) return 2;
                if (mode == 3) return 3;
                if (mode == 1) return 1;
            }
        }
    }
    std::uint32_t version;
    image_linker_version_00427652(&version);
    return (version & 0xffu) < 6 ? 2u : 3u;
}

// config.exe 004277C7..00427823. Failure does not clear the published handle or mode.
__declspec(noinline) std::uint32_t __cdecl initialize_heap_004277c7(
    std::uint32_t serialized) {
    const auto heap = HeapCreate(serialized == 0 ? HEAP_NO_SERIALIZE : 0, 0x1000, 0);
    crt_heap_00447444 = heap;
    if (heap == nullptr) return 0;
    const auto mode = select_heap_mode_0042767f();
    crt_heap_mode_00447448 = mode;
    if (mode == 3) {
        if (initialize_small_heap_00429994(0x3f8) != 0) return 1;
    } else if (mode == 2) {
        if (create_old_region_0042a4db() != nullptr) return 1;
    } else {
        return 1;
    }
    HeapDestroy(crt_heap_00447444);
    return 0;
}

// config.exe 00426003..004260FE, including the two native cleanup holes.
__declspec(noinline) void* __cdecl crt_heap_allocate_00426003(std::uint32_t volatile bytes) {
    const auto mode = crt_heap_mode_00447448;
    if (mode == 3) {
        const auto request = bytes;
        if (request <= crt_small_heap_limit_00447440) {
            crt_lock_00426128(9);
            void* allocation = nullptr;
            {
    auto _nr_finally_8 = ::nr::make_scope_exit([&]() {
                heap_small_unlock_0042606a();
            });
                allocation = allocate_small_block_00429d30(request);
            }
            if (allocation != nullptr) return allocation;
        }
    } else if (mode == 2) {
        const auto request = bytes;
        const auto rounded = request == 0 ? 16u : (request + 15u) & ~15u;
        bytes = rounded;
        if (rounded <= crt_old_heap_limit_00435dc4) {
            crt_lock_00426128(9);
            void* allocation = nullptr;
            {
    auto _nr_finally_9 = ::nr::make_scope_exit([&]() {
                heap_old_unlock_004260c9();
            });
                allocation = allocate_old_block_0042a7d3(rounded >> 4);
            }
            if (allocation != nullptr) return allocation;
        }
        return HeapAlloc(crt_heap_00447444, 0, rounded);
    }
    auto request = bytes;
    if (request == 0) request = 1;
    return HeapAlloc(crt_heap_00447444, 0, (request + 15u) & ~15u);
}

// config.exe 0042A039..0042A0E9. Twenty-byte records, not a class-size claim.
__declspec(noinline) void* __cdecl create_small_header_0042a039() {
    auto count = crt_small_header_count_00447438;
    const auto capacity = crt_small_header_capacity_00447428;
    if (count == capacity) {
        auto* replacement = HeapReAlloc(crt_heap_00447444, 0,
            crt_small_headers_0044743c, (capacity * 5u + 0x50u) * 4u);
        if (replacement == nullptr) return nullptr;
        crt_small_header_capacity_00447428 += 16u;
        crt_small_headers_0044743c = replacement;
        count = crt_small_header_count_00447438;
    }
    auto* header = reinterpret_cast<void*>(
        reinterpret_cast<std::uintptr_t>(crt_small_headers_0044743c) + count * 20u);
    void* metadata = HeapAlloc(crt_heap_00447444, HEAP_ZERO_MEMORY, 0x41c4);
    field<void*>(header, 16) = metadata;
    if (metadata == nullptr) return nullptr;
    void* pages = VirtualAlloc(nullptr, 0x100000, MEM_RESERVE, PAGE_READWRITE);
    field<void*>(header, 12) = pages;
    if (pages == nullptr) {
        HeapFree(crt_heap_00447444, 0, field<void*>(header, 16));
        return nullptr;
    }
    field<std::uint32_t>(header, 8) |= 0xffffffffu;
    field<std::uint32_t>(header, 0) = 0;
    field<std::uint32_t>(header, 4) = 0;
    ++crt_small_header_count_00447438;
    metadata = field<void*>(header, 16);
    field<std::uint32_t>(metadata, 0) |= 0xffffffffu;
    return header;
}

// config.exe 0042A0EA..0042A1E4. Initialize bins before the commit attempt.
__declspec(noinline) std::int32_t __cdecl commit_small_page_0042a0ea(void* volatile header) {
    auto* const initial = header;
    auto* const metadata = field<void*>(initial, 16);
    auto mask = field<std::uint32_t>(initial, 8);
    std::uint32_t page = 0;
    while ((mask & 0x80000000u) == 0) {
        mask <<= 1;
        ++page;
    }
    const auto bins = reinterpret_cast<std::uintptr_t>(metadata) + page * 0x204u + 0x144u;
    for (std::uint32_t index = 0; index != 63; ++index) {
        const auto node = bins + index * 8u;
        field<std::uintptr_t>(reinterpret_cast<void*>(node), 8) = node;
        field<std::uintptr_t>(reinterpret_cast<void*>(node), 4) = node;
    }
    const auto begin = reinterpret_cast<std::uintptr_t>(field<void*>(initial, 12)) + (page << 15);
    if (VirtualAlloc(reinterpret_cast<void*>(begin), 0x8000, MEM_COMMIT, PAGE_READWRITE) == nullptr)
        return -1;
    const auto last = begin + 0x7000u;
    if (begin <= last) {
        auto address = begin + 0x10u;
        do {
            field<std::uint32_t>(reinterpret_cast<void*>(address - 8u), 0) |= 0xffffffffu;
            field<std::uint32_t>(reinterpret_cast<void*>(address), 0xfec) |= 0xffffffffu;
            const auto next = address + 0xffcu;
            field<std::uint32_t>(reinterpret_cast<void*>(address - 4u), 0) = 0xff0;
            field<std::uintptr_t>(reinterpret_cast<void*>(address), 0) = next;
            field<std::uintptr_t>(reinterpret_cast<void*>(address), 4) = address - 0x1004u;
            field<std::uint32_t>(reinterpret_cast<void*>(address), 0xfe8) = 0xff0;
            address += 0x1000u;
        } while (address - 0x10u <= last);
    }
    const auto sentinel = bins + 0x1f8u;
    field<std::uintptr_t>(reinterpret_cast<void*>(sentinel), 4) = begin + 12u;
    field<std::uintptr_t>(reinterpret_cast<void*>(begin + 12u), 8) = sentinel;
    field<std::uintptr_t>(reinterpret_cast<void*>(sentinel), 8) = last + 12u;
    field<std::uintptr_t>(reinterpret_cast<void*>(last + 12u), 4) = sentinel;
    field<std::uint32_t>(metadata, 0x44u + page * 4u) &= 0;
    field<std::uint32_t>(metadata, 0xc4u + page * 4u) = 1;
    const auto previous = field<std::uint8_t>(metadata, 0x43);
    auto* const current = header;
    field<std::uint8_t>(metadata, 0x43) = static_cast<std::uint8_t>(previous + 1u);
    if (previous == 0) field<std::uint32_t>(current, 4) |= 1u;
    field<std::uint32_t>(current, 8) &= ~(0x80000000u >> (page & 31u));
    return static_cast<std::int32_t>(page);
}

// config.exe 0042A4DB..0042A61E. Real circular-region links and 1,024 descriptors.
__declspec(noinline) void* __cdecl create_old_region_0042a4db() {
    void* const root = &crt_old_root_00433da0;
    void* region;
    if (field<std::uint32_t>(root, 16) == 0xffffffffu) {
        region = root;
    } else {
        region = HeapAlloc(crt_heap_00447444, 0, 0x2020);
        if (region == nullptr) return nullptr;
    }
    const auto allocate = ::VirtualAlloc;
    auto* pages = allocate(nullptr, 0x400000, MEM_RESERVE, PAGE_READWRITE);
    if (pages != nullptr) {
        if (allocate(pages, 0x10000, MEM_COMMIT, PAGE_READWRITE) != nullptr) {
            if (region == root) {
                if (field<void*>(root, 0) == nullptr) field<void*>(root, 0) = root;
                if (field<void*>(root, 4) == nullptr) field<void*>(root, 4) = root;
            } else {
                field<void*>(region, 0) = root;
                field<void*>(region, 4) = field<void*>(root, 4);
                field<void*>(root, 4) = region;
                field<void*>(field<void*>(region, 4), 0) = region;
            }
            const auto address = reinterpret_cast<std::uintptr_t>(pages);
            const auto base = reinterpret_cast<std::uintptr_t>(region);
            field<std::uintptr_t>(region, 20) = address + 0x400000u;
            field<std::uintptr_t>(region, 12) = base + 0x98u;
            field<void*>(region, 16) = pages;
            field<std::uintptr_t>(region, 8) = base + 24u;
            for (std::uint32_t index = 0; index != 1024; ++index) {
                field<std::uint32_t>(region, 24u + index * 8u) = index < 16 ? 0xf0u : 0xffffffffu;
                field<std::uint32_t>(region, 28u + index * 8u) = 0xf1;
            }
            fill_bytes_00429570(pages, 0, 0x10000);
            auto page = address;
            while (page < reinterpret_cast<std::uintptr_t>(field<void*>(region, 16)) + 0x10000u) {
                field<std::uint8_t>(reinterpret_cast<void*>(page), 0xf8) |= 0xffu;
                field<std::uintptr_t>(reinterpret_cast<void*>(page), 0) = page + 8u;
                field<std::uint32_t>(reinterpret_cast<void*>(page), 4) = 0xf0;
                page += 0x1000u;
            }
            return region;
        }
        VirtualFree(pages, 0, MEM_RELEASE);
    }
    if (region != root) HeapFree(crt_heap_00447444, 0, region);
    return nullptr;
}

// config.exe 0042A675..0042A736. The public count changes only after successful frees.
__declspec(noinline) void __cdecl release_old_pages_0042a675(std::uint32_t volatile count) {
    auto* region = field<void*>(&crt_old_root_00433da0, 4);
    for (;;) {
        auto* next = region;
        if (field<std::uint32_t>(region, 16) != 0xffffffffu) {
            std::uint32_t released = 0;
            auto descriptor = reinterpret_cast<std::uintptr_t>(region) + 0x2010u;
            std::int32_t offset = 0x3ff000;
            for (;;) {
                if (field<std::uint32_t>(reinterpret_cast<void*>(descriptor), 0) == 0xf0u) {
                    const auto address = reinterpret_cast<std::uintptr_t>(field<void*>(region, 16)) +
                        static_cast<std::uint32_t>(offset);
                    if (VirtualFree(reinterpret_cast<void*>(address), 0x1000, MEM_DECOMMIT) != FALSE) {
                        field<std::uint32_t>(reinterpret_cast<void*>(descriptor), 0) |= 0xffffffffu;
                        --crt_old_empty_pages_00446ebc;
                        const auto first = field<std::uintptr_t>(region, 12);
                        if (first == 0 || descriptor < first) field<std::uintptr_t>(region, 12) = descriptor;
                        ++released;
                        --count;
                        if (count == 0) break;
                    }
                }
                offset -= 0x1000;
                descriptor -= 8u;
                if (offset < 0) break;
            }
            next = field<void*>(region, 4);
            if (released != 0 && field<std::uint32_t>(region, 24) == 0xffffffffu) {
                std::uint32_t index = 1;
                while (index < 1024 && field<std::uint32_t>(region, 24u + index * 8u) == 0xffffffffu)
                    ++index;
                if (index == 1024) release_old_region_0042a61f(region);
            }
        }
        if (next == field<void*>(&crt_old_root_00433da0, 4) || static_cast<std::int32_t>(count) <= 0)
            return;
        region = next;
    }
}

// config.exe 0042A9DB..0042AAFE. The native first word becomes the bitmap limit.
__declspec(noinline) void* __cdecl allocate_old_span_0042a9db(
    void* volatile page, std::uint32_t volatile available, std::uint32_t request) {
    auto* const record = page;
    const auto base = reinterpret_cast<std::uintptr_t>(record);
    const auto limit = base + 0xf8u;
    const auto start = field<std::uintptr_t>(record, 0);
    const auto cached = field<std::uint32_t>(record, 4);
    const auto needed = request;
    page = reinterpret_cast<void*>(limit);
    auto candidate = start;
    std::uintptr_t allocation = 0;
    std::uint32_t run = 0;
    if (cached >= needed) {
        field<std::uint8_t>(reinterpret_cast<void*>(start), 0) = static_cast<std::uint8_t>(needed);
        if (start + needed < limit) {
            field<std::uintptr_t>(record, 0) += needed;
            field<std::uint32_t>(record, 4) -= needed;
        } else {
            field<std::uint32_t>(record, 4) &= 0;
            field<std::uintptr_t>(record, 0) = base + 8u;
        }
        return reinterpret_cast<void*>((start + 8u) * 16u - base * 15u);
    }
    const auto after_cache = start + cached;
    if (field<std::uint8_t>(reinterpret_cast<void*>(after_cache), 0) != 0) candidate = after_cache;
    while (candidate + needed < reinterpret_cast<std::uintptr_t>(page)) {
        const auto length = field<std::uint8_t>(reinterpret_cast<void*>(candidate), 0);
        if (length != 0) {
            candidate += length;
            continue;
        }
        auto end = candidate + 1u;
        run = 1;
        while (field<std::uint8_t>(reinterpret_cast<void*>(end), 0) == 0) {
            ++end;
            ++run;
        }
        if (run >= needed) {
            allocation = candidate;
            goto commit;
        }
        if (candidate == start) {
            field<std::uint32_t>(record, 4) = run;
        } else {
            available -= run;
            if (available < needed) return nullptr;
        }
        candidate = end;
    }
    candidate = base + 8u;
    while (candidate < start && candidate + needed < reinterpret_cast<std::uintptr_t>(page)) {
        const auto length = field<std::uint8_t>(reinterpret_cast<void*>(candidate), 0);
        if (length != 0) {
            candidate += length;
            continue;
        }
        auto end = candidate + 1u;
        run = 1;
        while (field<std::uint8_t>(reinterpret_cast<void*>(end), 0) == 0) {
            ++end;
            ++run;
        }
        if (run >= needed) {
            allocation = candidate;
            goto commit;
        }
        available -= run;
        if (available < needed) return nullptr;
        candidate = end;
    }
    return nullptr;
commit:
    if (allocation + needed < reinterpret_cast<std::uintptr_t>(page)) {
        field<std::uintptr_t>(record, 0) = allocation + needed;
        field<std::uint32_t>(record, 4) = run - needed;
    } else {
        field<std::uint32_t>(record, 4) &= 0;
        field<std::uintptr_t>(record, 0) = base + 8u;
    }
    field<std::uint8_t>(reinterpret_cast<void*>(allocation), 0) = static_cast<std::uint8_t>(needed);
    return reinterpret_cast<void*>((allocation + 8u) * 16u - base * 15u);
}

// config.exe 004295D0..00429904: real move code plus its private dispatch tables.
__declspec(noinline) void* __cdecl move_bytes_004295d0(
    void* destination, const void* source, std::uint32_t bytes) {
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    auto input = reinterpret_cast<std::uintptr_t>(source);
    if (input < output && output < input + bytes) {
        output += bytes;
        input += bytes;
        while (bytes != 0 && (output & 3u) != 0) {
            --output;
            --input;
            *reinterpret_cast<volatile std::uint8_t*>(output) =
                *reinterpret_cast<const volatile std::uint8_t*>(input);
            --bytes;
        }
        while (bytes >= 4) {
            output -= 4;
            input -= 4;
            *reinterpret_cast<volatile std::uint32_t*>(output) =
                *reinterpret_cast<const volatile std::uint32_t*>(input);
            bytes -= 4;
        }
        while (bytes != 0) {
            --output;
            --input;
            *reinterpret_cast<volatile std::uint8_t*>(output) =
                *reinterpret_cast<const volatile std::uint8_t*>(input);
            --bytes;
        }
    } else {
        while (bytes != 0 && (output & 3u) != 0) {
            *reinterpret_cast<volatile std::uint8_t*>(output++) =
                *reinterpret_cast<const volatile std::uint8_t*>(input++);
            --bytes;
        }
        while (bytes >= 4) {
            *reinterpret_cast<volatile std::uint32_t*>(output) =
                *reinterpret_cast<const volatile std::uint32_t*>(input);
            output += 4;
            input += 4;
            bytes -= 4;
        }
        while (bytes != 0) {
            *reinterpret_cast<volatile std::uint8_t*>(output++) =
                *reinterpret_cast<const volatile std::uint8_t*>(input++);
            --bytes;
        }
    }
    return destination;
}

// config.exe 00429910..0042998A. Retain the original aligned zero-byte probe.
__declspec(noinline) std::uint32_t __cdecl string_length_00429910(const char* volatile text) {
    auto scan = reinterpret_cast<std::uintptr_t>(text);
    while ((scan & 3u) != 0) {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(scan++);
        if (value == 0) return scan - 1u - reinterpret_cast<std::uintptr_t>(text);
    }
    for (;;) {
        const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(scan);
        const auto marks = (probe + 0x7efefeffu) ^ ~probe;
        scan += 4;
        if ((marks & 0x81010100u) != 0) {
            const auto value = *reinterpret_cast<const volatile std::uint32_t*>(scan - 4u);
            if ((value & 0xffu) == 0) return scan - 4u - reinterpret_cast<std::uintptr_t>(text);
            if ((value & 0xff00u) == 0) return scan - 3u - reinterpret_cast<std::uintptr_t>(text);
            if ((value & 0xff0000u) == 0) return scan - 2u - reinterpret_cast<std::uintptr_t>(text);
            if ((value & 0xff000000u) == 0) return scan - 1u - reinterpret_cast<std::uintptr_t>(text);
        }
    }
}

// config.exe 004261B0..0042628F, including its genuine shared copy tail.
__declspec(noinline) char* __cdecl concat_string_004261b0(char* destination, const char* source) {
    auto address = reinterpret_cast<std::uintptr_t>(destination);
    while ((address & 3u) != 0) {
        if (*reinterpret_cast<const volatile std::uint8_t*>(address++) == 0) {
            --address;
            goto copy;
        }
    }
    for (;;) {
        const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(address);
        const auto marks = (probe + 0x7efefeffu) ^ ~probe;
        address += 4;
        if ((marks & 0x81010100u) != 0) {
            const auto value = *reinterpret_cast<const volatile std::uint32_t*>(address - 4u);
            if ((value & 0xffu) == 0) { address -= 4; break; }
            if ((value & 0xff00u) == 0) { address -= 3; break; }
            if ((value & 0xff0000u) == 0) { address -= 2; break; }
            if ((value & 0xff000000u) == 0) { --address; break; }
        }
    }
copy:
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(source);
    auto* output = reinterpret_cast<volatile std::uint8_t*>(address);
    while ((reinterpret_cast<std::uintptr_t>(input) & 3u) != 0) {
        const auto value = *input++;
        *output = value;
        if (value == 0) return destination;
        ++output;
    }
    for (;;) {
        const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(input);
        const auto marks = (probe + 0x7efefeffu) ^ ~probe;
        const auto value = *reinterpret_cast<const volatile std::uint32_t*>(input);
        input += 4;
        if ((marks & 0x81010100u) != 0) {
            if ((value & 0xffu) == 0) { *output = 0; return destination; }
            if ((value & 0xff00u) == 0) {
                *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>(value);
                return destination;
            }
            if ((value & 0xff0000u) == 0) {
                *reinterpret_cast<volatile std::uint16_t*>(output) = static_cast<std::uint16_t>(value);
                output[2] = 0;
                return destination;
            }
            if ((value & 0xff000000u) == 0) {
                *reinterpret_cast<volatile std::uint32_t*>(output) = value;
                return destination;
            }
        }
        *reinterpret_cast<volatile std::uint32_t*>(output) = value;
        output += 4;
    }
}

// config.exe 0042CEA1..0042CECB. Even a zero limit keeps the final byte probe.
__declspec(noinline) std::int32_t __cdecl bounded_input_length_0042cea1(
    const void* text, std::int32_t limit) {
    const auto begin = reinterpret_cast<std::uintptr_t>(text);
    auto cursor = begin;
    auto remaining = static_cast<std::uint32_t>(limit);
    while (remaining != 0) {
        --remaining;
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) == 0) break;
        ++cursor;
    }
    if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0) return limit;
    return static_cast<std::int32_t>(cursor - begin);
}

// config.exe 0042BC67..0042BCEF. These cached cells hold the actual USER32 exports.
__declspec(noinline) std::int32_t __cdecl crt_message_box_0042bc67(
    const char* volatile text, const char* volatile caption, std::uint32_t volatile type) {
    if (crt_message_box_00446ed0 == nullptr) {
        const auto library = LoadLibraryA(crt_user_library_0042fec4);
        if (library == nullptr) return 0;
        const auto query = ::GetProcAddress;
        const auto box = reinterpret_cast<CrtMessageBox>(query(library, crt_message_box_name_0042feb8));
        crt_message_box_00446ed0 = box;
        if (box == nullptr) return 0;
        crt_active_window_00446ed4 =
            reinterpret_cast<CrtActiveWindow>(query(library, crt_active_window_name_0042fea8));
        crt_last_popup_00446ed8 =
            reinterpret_cast<CrtLastPopup>(query(library, crt_last_popup_name_0042fe94));
    }
    HWND owner = nullptr;
    const auto active = crt_active_window_00446ed4;
    if (active != nullptr) {
        owner = active();
        if (owner != nullptr) {
            const auto popup = crt_last_popup_00446ed8;
            if (popup != nullptr) owner = popup(owner);
        }
    }
    return crt_message_box_00446ed0(owner, text, caption, type);
}

// config.exe 0042B3FF..0042B442. Real allocation failure selects the inline word.
__declspec(noinline) void __cdecl allocate_stream_buffer_0042b3ff(void* stream) {
    ++crt_stream_buffer_count_00446d44;
    auto* allocation = crt_malloc_00425fc5(0x1000);
    field<void*>(stream, 8) = allocation;
    if (allocation == nullptr) {
        field<std::uint32_t>(stream, 12) |= 4u;
        field<std::uintptr_t>(stream, 8) = reinterpret_cast<std::uintptr_t>(stream) + 20u;
        field<std::uint32_t>(stream, 24) = 2;
    } else {
        field<std::uint32_t>(stream, 12) |= 8u;
        field<std::uint32_t>(stream, 24) = 0x1000;
    }
    field<std::uint32_t>(stream, 4) = 0;
    field<void*>(stream, 0) = field<void*>(stream, 8);
}

// Config 00425694 and 004256E6. Inline streams use numbered locks.
void __cdecl lock_stream_00425694(std::int32_t index, void* stream) {
    if (index < 20)
        crt_lock_00426128(static_cast<std::uint32_t>(index) + 28u);
    else
        EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(static_cast<std::uint8_t*>(stream) + 0x20));
}
void __cdecl unlock_stream_004256e6(std::int32_t index, void* stream) {
    if (index < 20)
        crt_unlock_00426189(static_cast<std::uint32_t>(index) + 28u);
    else
        LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(static_cast<std::uint8_t*>(stream) + 0x20));
}

// Config 00428C48..00428CA3. Flush writes only for a buffered output stream.
__declspec(noinline) std::int32_t __cdecl flush_stream_buffer_00428c48(void* stream) {
    std::int32_t result = 0;
    const auto flags = field<std::uint32_t>(stream, 0xc);
    if ((flags & 3u) == 2u && (flags & 0x108u) != 0) {
        const auto base = field<std::uintptr_t>(stream, 8);
        const auto bytes = field<std::uintptr_t>(stream, 0) - base;
        if (static_cast<std::int32_t>(bytes) > 0) {
            const auto written = write_descriptor_0042b20f(
                field<std::uint32_t>(stream, 0x10), reinterpret_cast<const void*>(base), bytes);
            if (static_cast<std::uint32_t>(written) == bytes) {
                const auto current = field<std::uint32_t>(stream, 0xc);
                if ((current & 0x80u) != 0)
                    field<std::uint32_t>(stream, 0xc) = current & ~2u;
            } else {
                field<std::uint32_t>(stream, 0xc) |= 0x20u;
                result = -1;
            }
        }
    }
    auto* const base = field<void*>(stream, 8);
    field<std::uint32_t>(stream, 4) = 0;
    field<void*>(stream, 0) = base;
    return result;
}

// config.exe 00428C1A. A successful buffer flush can still fail to commit.
std::int32_t __cdecl flush_stream_00428c1a(void* stream) {
    if (flush_stream_buffer_00428c48(stream) != 0)
        return -1;
    if ((field<std::uint16_t>(stream, 0xc) & 0x4000u) != 0 &&
        commit_descriptor_0042cbea(field<std::uint32_t>(stream, 0x10)) != 0)
        return -1;
    return 0;
}

// config.exe 00428CAD. Mode 1 counts successes; mode 0 reports write failure.
std::int32_t __cdecl flush_streams_00428cad(std::int32_t mode) {
    std::int32_t count = 0;
    std::int32_t failure = 0;
    crt_lock_00426128(2);
    for (std::int32_t index = 0; index < crt_stream_limit_00448580; ++index) {
        auto* stream = const_cast<std::uint8_t*>(crt_stream_table_00447564[index]);
        if (stream == nullptr || (field<std::uint8_t>(stream, 0xc) & 0x83u) == 0)
            continue;
        lock_stream_00425694(index, stream);
        stream = const_cast<std::uint8_t*>(crt_stream_table_00447564[index]);
        const auto flags = field<std::uint32_t>(stream, 0xc);
        if ((flags & 0x83u) != 0) {
            if (mode == 1) {
                if (flush_stream_00428c1a(stream) != -1) ++count;
            } else if (mode == 0 && (flags & 2u) != 0) {
                if (flush_stream_00428c1a(stream) == -1) failure = -1;
            }
        }
        unlock_stream_004256e6(index, const_cast<std::uint8_t*>(crt_stream_table_00447564[index]));
    }
    crt_unlock_00426189(2);
    return mode == 1 ? count : failure;
}

std::int32_t __cdecl flush_all_streams_00428ca4() {
    return flush_streams_00428cad(1);
}

// config.exe 0042DB2E. Only the owned buffer is freed.
void __cdecl release_stream_buffer_0042db2e(void* stream) {
    const auto flags = field<std::uint32_t>(stream, 0xc);
    if ((flags & 0x83u) == 0 || (flags & 8u) == 0)
        return;
    crt_free_0042af05(field<void*>(stream, 8));
    field<std::uint16_t>(stream, 0xc) &= 0xfbf7u;
    field<void*>(stream, 0) = nullptr;
    field<void*>(stream, 8) = nullptr;
    field<std::uint32_t>(stream, 4) = 0;
}

// config.exe 0042CB9E. A descriptor close failure leaves the temporary name owned.
std::int32_t __cdecl close_stream_unlocked_0042cb9e(void* stream) {
    std::int32_t result = -1;
    if ((field<std::uint8_t>(stream, 0xc) & 0x83u) != 0) {
        result = flush_stream_buffer_00428c48(stream);
        release_stream_buffer_0042db2e(stream);
        if (close_descriptor_0042da4e(field<std::uint32_t>(stream, 0x10)) < 0)
            result = -1;
        else if (auto* const name = field<void*>(stream, 0x1c)) {
            crt_free_0042af05(name);
            field<void*>(stream, 0x1c) = nullptr;
        }
    }
    field<std::uint32_t>(stream, 0xc) = 0;
    return result;
}

// config.exe 0042CB6D, 00425665 and 004256B7. String streams do not have a file lock.
std::int32_t __cdecl close_stream_0042cb6d(void* stream) {
    if ((field<std::uint8_t>(stream, 0xc) & 0x40u) != 0) {
        field<std::uint32_t>(stream, 0xc) = 0;
        return -1;
    }
    const auto base = reinterpret_cast<std::uintptr_t>(crt_inline_stream_records_00433370);
    const auto offset = reinterpret_cast<std::uintptr_t>(stream) - base;
    const auto index = offset <= 0x260u ? static_cast<std::int32_t>(offset >> 5) : 20;
    lock_stream_00425694(index, stream);
    const auto result = close_stream_unlocked_0042cb9e(stream);
    unlock_stream_004256e6(index, stream);
    return result;
}

// config.exe 00428B99. Keep the three standard streams open.
std::int32_t __cdecl close_other_streams_00428b99() {
    std::int32_t count = 0;
    crt_lock_00426128(2);
    for (std::int32_t index = 3; index < crt_stream_limit_00448580; ++index) {
        auto* const stream = const_cast<std::uint8_t*>(crt_stream_table_00447564[index]);
        if (stream == nullptr)
            continue;
        if ((field<std::uint8_t>(stream, 0xc) & 0x83u) != 0 && close_stream_0042cb6d(stream) != -1)
            ++count;
        if (index >= 20) {
            auto* const current = const_cast<std::uint8_t*>(crt_stream_table_00447564[index]);
            DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(current + 0x20));
            crt_free_0042af05(const_cast<std::uint8_t*>(crt_stream_table_00447564[index]));
            crt_stream_table_00447564[index] = nullptr;
        }
    }
    crt_unlock_00426189(2);
    return count;
}

// config.exe 00425651. Returning exit also closes the nonstandard streams.
void __cdecl shutdown_streams_00425651() {
    flush_all_streams_00428ca4();
    if (crt_exit_returning_00446d38 != 0)
        close_other_streams_00428b99();
}

// Config 00428608..00428694. A failed allocation uses the stream's two-byte buffer.
__declspec(noinline) std::int32_t __cdecl begin_temporary_stream_buffer_00428608(void* stream) {
    if (descriptor_is_console_0042b443(field<std::uint32_t>(stream, 0x10)) == 0)
        return 0;
    unsigned index;
    if (stream == crt_stdout_00433390)
        index = 0;
    else if (stream == crt_stderr_004333b0)
        index = 1;
    else
        return 0;
    ++crt_stream_buffer_count_00446d44;
    if ((field<std::uint16_t>(stream, 0xc) & 0x10cu) != 0)
        return 0;
    auto& cached = crt_temporary_stream_buffers_00446eb4[index];
    if (cached == nullptr) {
        auto* const allocation = crt_malloc_00425fc5(0x1000);
        cached = allocation;
        if (allocation == nullptr) {
            auto* const local = static_cast<std::uint8_t*>(stream) + 0x14;
            field<void*>(stream, 8) = local;
            field<void*>(stream, 0) = local;
            field<std::uint32_t>(stream, 0x18) = 2;
            field<std::uint32_t>(stream, 4) = 2;
            field<std::uint16_t>(stream, 0xc) |= 0x1102u;
            return 1;
        }
    }
    auto* const buffer = cached;
    field<std::uint32_t>(stream, 0x18) = 0x1000;
    field<void*>(stream, 8) = buffer;
    field<void*>(stream, 0) = buffer;
    field<std::uint32_t>(stream, 4) = 0x1000;
    field<std::uint16_t>(stream, 0xc) |= 0x1102u;
    return 1;
}

// Config 00428695..004286BE. Release only the temporary stream state.
__declspec(noinline) void __cdecl end_temporary_stream_buffer_00428695(std::int32_t active, void* stream) {
    if (active == 0 || (field<std::uint8_t>(stream, 0xd) & 0x10u) == 0)
        return;
    flush_stream_buffer_00428c48(stream);
    field<std::uint8_t>(stream, 0xd) &= 0xeeu;
    field<std::uint32_t>(stream, 0x18) = 0;
    field<void*>(stream, 0) = nullptr;
    field<void*>(stream, 8) = nullptr;
}

// Config 004250DB..00425108. Both quiet and signaling NaNs have a payload.
__declspec(noinline) std::uint32_t __cdecl is_config_nan_004250db(double value) {
    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    return (bits & 0x7fffffffffffffffull) > 0x7ff0000000000000ull;
}

// Config 0042519B..004251DB. Keep stdout locked across format and flush.
__declspec(noinline) std::int32_t __cdecl print_config_0042519b(const char* format, ...) {
    auto* const stream = crt_stdout_00433390;
    lock_stream_00425694(1, stream);
    const auto buffered = begin_temporary_stream_buffer_00428608(stream);
    std::va_list arguments;
    va_start(arguments, format);
    const auto result = format_stream_00426684(stream, format, reinterpret_cast<std::uintptr_t>(arguments));
    va_end(arguments);
    end_temporary_stream_buffer_00428695(buffered, stream);
    unlock_stream_004256e6(1, stream);
    return result;
}

// config.exe 0042B443..0042B46B. The genuine result is full EAX, either0 or0x40.
__declspec(noinline) std::int32_t __cdecl descriptor_is_console_0042b443(std::uint32_t descriptor) {
    if (descriptor >= crt_descriptor_limit_00447560) return 0;
    auto* const page = crt_descriptor_pages_00447460[static_cast<std::int32_t>(descriptor) >> 5];
    return field<std::uint8_t>(page, (descriptor & 31u) * 36u + 4u) & 0x40;
}

// config.exe 0042B20F..0042B273. Capture the fd, reload data/count after its lock.
__declspec(noinline) std::int32_t __cdecl write_descriptor_0042b20f(
    std::uint32_t descriptor, const void* volatile data, std::uint32_t volatile bytes) {
    const auto file = descriptor;
    if (file < crt_descriptor_limit_00447560) {
        auto* const page = crt_descriptor_pages_00447460[static_cast<std::int32_t>(file) >> 5];
        if ((field<std::uint8_t>(page, (file & 31u) * 36u + 4u) & 1u) != 0) {
            lock_descriptor_0042d892(file);
            const auto result = write_descriptor_unlocked_0042b274(
                file, reinterpret_cast<std::uintptr_t>(data), bytes);
            unlock_descriptor_0042d8f1(file);
            return result;
        }
    }
    *crt_errno_00426303() = 9;
    *crt_dos_errno_0042630c() = 0;
    return -1;
}

// config.exe 0042B137..0042B19B. The original wrapper has no unwind cleanup.
__declspec(noinline) std::int32_t __cdecl seek_descriptor_0042b137(
    std::uint32_t descriptor, std::int32_t volatile offset, std::uint32_t volatile origin) {
    const auto file = descriptor;
    if (file < crt_descriptor_limit_00447560) {
        auto* const page = crt_descriptor_pages_00447460[static_cast<std::int32_t>(file) >> 5];
        if ((field<std::uint8_t>(page, (file & 31u) * 36u + 4u) & 1u) != 0) {
            lock_descriptor_0042d892(file);
            const auto result = seek_descriptor_unlocked_0042b19c(file, offset, origin);
            unlock_descriptor_0042d8f1(file);
            return result;
        }
    }
    *crt_errno_00426303() = 9;
    *crt_dos_errno_0042630c() = 0;
    return -1;
}

// config.exe 00426DC5..00426DF9. Read the public count pointer after flush.
__declspec(noinline) void __cdecl put_format_byte_00426dc5(
    std::int32_t volatile character, void* stream, std::int32_t* volatile written) {
    auto* const current = stream;
    const auto remaining = field<std::uint32_t>(current, 4) - 1u;
    field<std::uint32_t>(current, 4) = remaining;
    std::int32_t result;
    if (static_cast<std::int32_t>(remaining) < 0) {
        result = flush_character_0042656c(character, current);
    } else {
        auto* const cursor = field<volatile std::uint8_t*>(current, 0);
        const auto value = static_cast<std::uint8_t>(character);
        *cursor = value;
        field<std::uintptr_t>(current, 0) += 1u;
        result = value;
    }
    auto* const count = written;
    if (result == -1) *count = -1;
    else *count = static_cast<std::int32_t>(static_cast<std::uint32_t>(*count) + 1u);
}

// config.exe 00426DFA..00426E2A. Character and stream words stay live each call.
__declspec(noinline) void __cdecl repeat_format_byte_00426dfa(
    std::int32_t volatile character, std::int32_t copies, void* volatile stream,
    std::int32_t* written) {
    auto remaining = copies;
    if (remaining <= 0) return;
    auto* const count = written;
    do {
        --remaining;
        put_format_byte_00426dc5(character, stream, count);
    } while (*count != -1 && remaining > 0);
}

// config.exe 00426E2B..00426E62. Signed input bytes and a fresh stream word.
__declspec(noinline) void __cdecl write_format_bytes_00426e2b(
    const void* text, std::int32_t bytes, void* volatile stream, std::int32_t* written) {
    auto remaining = bytes;
    if (remaining <= 0) return;
    auto* const count = written;
    auto* cursor = static_cast<const volatile std::int8_t*>(text);
    do {
        --remaining;
        const auto value = *cursor++;
        put_format_byte_00426dc5(value, stream, count);
    } while (*count != -1 && remaining > 0);
}

// config.exe 00426E63..00426E6F,00426E70..00426E7F,00426E80..00426E8D.
__declspec(noinline) std::uint32_t __cdecl read_va_word_00426e63(std::uint32_t volatile* cursor) {
    *cursor += 4u;
    const auto next = *cursor;
    return *reinterpret_cast<const volatile std::uint32_t*>(static_cast<std::uintptr_t>(next - 4u));
}
__declspec(noinline) std::uint64_t __cdecl read_va_quad_00426e70(std::uint32_t volatile* cursor) {
    *cursor += 8u;
    const auto next = *cursor;
    const auto low = *reinterpret_cast<const volatile std::uint32_t*>(static_cast<std::uintptr_t>(next - 8u));
    const auto high = *reinterpret_cast<const volatile std::uint32_t*>(static_cast<std::uintptr_t>(next - 4u));
    return static_cast<std::uint64_t>(high) << 32 | low;
}
__declspec(noinline) std::uint32_t __cdecl read_va_wide_00426e80(std::uint32_t volatile* cursor) {
    *cursor += 4u;
    const auto next = *cursor;
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(static_cast<std::uintptr_t>(next - 4u));
    return (next & 0xffff0000u) | value;
}

// config.exe 0042B46C..0042B4C4. The second public word becomes the full result.
__declspec(noinline) std::int32_t __cdecl wide_to_multibyte_0042b46c(
    char* volatile output, std::uint32_t volatile character) {
    interlocked_increment_iat_0042f07c(&crt_locale_users_004471fc);
    const auto decrement = interlocked_decrement_iat_0042f080;
    bool locked = false;
    if (crt_locale_gate_004471f8 != 0) {
        decrement(&crt_locale_users_004471fc);
        crt_lock_00426128(0x13);
        locked = true;
    }
    character = static_cast<std::uint32_t>(
        wide_to_multibyte_unlocked_0042b4c5(
            reinterpret_cast<std::uintptr_t>(output), static_cast<WCHAR>(character)));
    if (locked) crt_unlock_00426189(0x13);
    else decrement(&crt_locale_users_004471fc);
    return static_cast<std::int32_t>(character);
}

// config.exe 0042A61F..0042A674. Release the native region, then unlink its node.
__declspec(noinline) void __cdecl release_old_region_0042a61f(void* volatile region) {
    auto* const node = region;
    VirtualFree(field<void*>(node, 16), 0, MEM_RELEASE);
    if (crt_old_cursor_00435dc0 == node)
        crt_old_cursor_00435dc0 = field<void*>(node, 4);
    if (node == &crt_old_root_00433da0) {
        field<std::uint32_t>(&crt_old_root_00433da0, 16) = 0xffffffffu;
        return;
    }
    auto* previous = field<void*>(node, 4);
    auto* next = field<void*>(node, 0);
    field<void*>(previous, 0) = next;
    next = field<void*>(node, 0);
    previous = field<void*>(node, 4);
    field<void*>(next, 4) = previous;
    HeapFree(crt_heap_00447444, 0, node);
}

// config.exe 0042D892..0042D8F0. Initialization uses the captured record.
__declspec(noinline) void __cdecl lock_descriptor_0042d892(std::uint32_t volatile descriptor) {
    const auto file = descriptor;
    auto* const cell = &crt_descriptor_pages_00447460[static_cast<std::int32_t>(file) >> 5];
    const auto offset = (file & 31u) * 36u;
    auto* const record = static_cast<std::uint8_t*>(*cell) + offset;
    if (field<std::uint32_t>(record, 8) == 0) {
        crt_lock_00426128(0x11);
        if (field<std::uint32_t>(record, 8) == 0) {
            InitializeCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(record + 12));
            ++field<std::uint32_t>(record, 8);
        }
        crt_unlock_00426189(0x11);
    }
    auto* const current = static_cast<std::uint8_t*>(*cell) + offset;
    EnterCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(current + 12));
}

// config.exe 0042D8F1..0042D912. The page pointer is read for this unlock.
__declspec(noinline) void __cdecl unlock_descriptor_0042d8f1(std::uint32_t volatile descriptor) {
    const auto file = descriptor;
    auto* const page = static_cast<std::uint8_t*>(
        crt_descriptor_pages_00447460[static_cast<std::int32_t>(file) >> 5]);
    LeaveCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(page + (file & 31u) * 36u + 12));
}

// config.exe 0042D850..0042D891. Only open descriptor records supply a handle.
__declspec(noinline) HANDLE __cdecl descriptor_handle_0042d850(std::uint32_t volatile descriptor) {
    const auto file = descriptor;
    if (file < crt_descriptor_limit_00447560) {
        auto* const page = crt_descriptor_pages_00447460[static_cast<std::int32_t>(file) >> 5];
        const auto offset = (file & 31u) * 36u;
        if ((field<std::uint8_t>(page, offset + 4u) & 1u) != 0)
            return field<HANDLE>(page, offset);
    }
    *crt_errno_00426303() = 9;
    *crt_dos_errno_0042630c() = 0;
    return INVALID_HANDLE_VALUE;
}

// config.exe 0042D7D1. Detach the handle from its CRT slot and the console slot.
std::int32_t __cdecl release_descriptor_handle_0042d7d1(std::uint32_t descriptor) {
    if (descriptor < crt_descriptor_limit_00447560) {
        auto& page = crt_descriptor_pages_00447460[descriptor >> 5];
        const auto offset = (descriptor & 31u) * 36u;
        auto* const record = page;
        if ((field<std::uint8_t>(record, offset + 4u) & 1u) != 0 &&
            field<HANDLE>(record, offset) != INVALID_HANDLE_VALUE) {
            if (crt_console_mode_00433344 == 1 && descriptor <= 2)
                SetStdHandle(STD_INPUT_HANDLE - descriptor, nullptr);
            field<HANDLE>(page, offset) = INVALID_HANDLE_VALUE;
            return 0;
        }
    }
    *crt_errno_00426303() = 9;
    *crt_dos_errno_0042630c() = 0;
    return -1;
}

// config.exe 0042DAAB. Standard output and error can share one handle.
std::int32_t __cdecl close_descriptor_unlocked_0042daab(std::uint32_t descriptor) {
    DWORD error = 0;
    if (descriptor_handle_0042d850(descriptor) != INVALID_HANDLE_VALUE) {
        bool close = true;
        if (descriptor == 1 || descriptor == 2) {
            const auto stderr_handle = descriptor_handle_0042d850(2);
            close = descriptor_handle_0042d850(1) != stderr_handle;
        }
        if (close && !CloseHandle(descriptor_handle_0042d850(descriptor)))
            error = GetLastError();
    }
    release_descriptor_handle_0042d7d1(descriptor);
    auto* const page = crt_descriptor_pages_00447460[descriptor >> 5];
    field<std::uint8_t>(page, (descriptor & 31u) * 36u + 4u) = 0;
    if (error == 0)
        return 0;
    map_file_error_00426290(error);
    return -1;
}

// config.exe 0042DA4E.
std::int32_t __cdecl close_descriptor_0042da4e(std::uint32_t descriptor) {
    if (descriptor < crt_descriptor_limit_00447560) {
        auto* const page = crt_descriptor_pages_00447460[descriptor >> 5];
        if ((field<std::uint8_t>(page, (descriptor & 31u) * 36u + 4u) & 1u) != 0) {
            lock_descriptor_0042d892(descriptor);
            const auto result = close_descriptor_unlocked_0042daab(descriptor);
            unlock_descriptor_0042d8f1(descriptor);
            return result;
        }
    }
    *crt_errno_00426303() = 9;
    *crt_dos_errno_0042630c() = 0;
    return -1;
}

// config.exe 0042CBEA. Recheck the slot under its lock before flushing the OS handle.
std::int32_t __cdecl commit_descriptor_0042cbea(std::uint32_t descriptor) {
    if (descriptor < crt_descriptor_limit_00447560) {
        auto& page = crt_descriptor_pages_00447460[descriptor >> 5];
        const auto offset = (descriptor & 31u) * 36u + 4u;
        if ((field<std::uint8_t>(page, offset) & 1u) != 0) {
            lock_descriptor_0042d892(descriptor);
            std::int32_t result = -1;
            if ((field<std::uint8_t>(page, offset) & 1u) != 0) {
                const auto ok = FlushFileBuffers(descriptor_handle_0042d850(descriptor));
                const auto error = ok ? 0u : GetLastError();
                if (error == 0) result = 0;
                else *crt_dos_errno_0042630c() = error;
            }
            if (result != 0) *crt_errno_00426303() = 9;
            unlock_descriptor_0042d8f1(descriptor);
            return result;
        }
    }
    *crt_errno_00426303() = 9;
    return -1;
}

// config.exe 00426290..00426302. Keep first-match lookup and its late value read.
__declspec(noinline) void __cdecl map_file_error_00426290(std::uint32_t volatile error) {
    auto* const dos_error = crt_dos_errno_0042630c();
    const auto code = error;
    *dos_error = code;
    for (std::uint32_t index = 0; index != 45; ++index) {
        if (code == crt_error_map_004336d0[index][0]) {
            auto* const output = crt_errno_00426303();
            *output = crt_error_map_004336d0[index][1];
            return;
        }
    }
    if (code >= 0x13u && code <= 0x24u)
        *crt_errno_00426303() = 13;
    else if (code >= 0xbcu && code <= 0xcau)
        *crt_errno_00426303() = 8;
    else
        *crt_errno_00426303() = 22;
}

// config.exe 0042B19C..0042B20E. Offset and origin are read after handle lookup.
__declspec(noinline) std::int32_t __cdecl seek_descriptor_unlocked_0042b19c(
    std::uint32_t volatile descriptor, std::int32_t volatile offset, std::uint32_t volatile origin) {
    const auto file = descriptor;
    const auto handle = descriptor_handle_0042d850(file);
    if (handle == INVALID_HANDLE_VALUE) {
        *crt_errno_00426303() = 9;
        return -1;
    }
    const auto result = SetFilePointer(handle, offset, nullptr, origin);
    const auto error = result == 0xffffffffu ? GetLastError() : 0u;
    if (error != 0) {
        map_file_error_00426290(error);
        return -1;
    }
    auto* const page = crt_descriptor_pages_00447460[static_cast<std::int32_t>(file) >> 5];
    field<std::uint8_t>(page, (file & 31u) * 36u + 4u) &= 0xfdu;
    return static_cast<std::int32_t>(result);
}

// config.exe 0042B274..0042B3FE. The second public word holds the real input pointer.
__declspec(noinline) std::int32_t __cdecl write_descriptor_unlocked_0042b274(
    std::uint32_t volatile descriptor, std::uint32_t volatile data, std::uint32_t volatile bytes) {
    std::uint8_t translated[1028];
    std::uint32_t written = 0;
    std::uint32_t newlines = 0;
    DWORD transferred;
    if (bytes == 0) return 0;
    const auto file = descriptor;
    auto* const cell = &crt_descriptor_pages_00447460[static_cast<std::int32_t>(file) >> 5];
    const auto offset = (file & 31u) * 36u;
    auto* record = static_cast<std::uint8_t*>(*cell) + offset;
    if ((field<std::uint8_t>(record, 4) & 0x20u) != 0)
        seek_descriptor_unlocked_0042b19c(descriptor, 0, 2);
    record = static_cast<std::uint8_t*>(*cell) + offset;
    if ((field<std::uint8_t>(record, 4) & 0x80u) != 0) {
        auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(static_cast<std::uintptr_t>(data));
        const auto have_input = bytes != 0;
        descriptor = 0;
        if (have_input) {
            for (;;) {
                auto* output = translated;
                for (;;) {
                    const auto distance = reinterpret_cast<std::uintptr_t>(cursor) - data;
                    const auto limit = bytes;
                    if (distance >= limit) break;
                    const auto value = *cursor++;
                    if (value == 0x0a) {
                        ++newlines;
                        *output++ = 0x0d;
                    }
                    *output++ = value;
                    if (static_cast<std::uint32_t>(output - translated) >= 0x400u) break;
                }
                const auto wanted = static_cast<std::uint32_t>(output - translated);
                const auto handle = field<HANDLE>(*cell, offset);
                if (!WriteFile(handle, translated, wanted, &transferred, nullptr)) {
                    descriptor = GetLastError();
                    break;
                }
                const auto count = transferred;
                written += count;
                if (static_cast<std::int32_t>(count) < static_cast<std::int32_t>(wanted)) break;
                const auto distance = reinterpret_cast<std::uintptr_t>(cursor) - data;
                const auto limit = bytes;
                if (distance >= limit) break;
            }
        }
    } else {
        const auto requested = bytes;
        const auto input = reinterpret_cast<const void*>(static_cast<std::uintptr_t>(data));
        const auto handle = field<HANDLE>(record, 0);
        if (WriteFile(handle, input, requested, &transferred, nullptr)) {
            const auto count = transferred;
            descriptor = 0;
            written = count;
        } else {
            descriptor = GetLastError();
        }
    }
    if (written != 0) return static_cast<std::int32_t>(written - newlines);
    if (descriptor != 0) {
        if (descriptor == 5) {
            *crt_errno_00426303() = 9;
            *crt_dos_errno_0042630c() = 5;
        } else {
            map_file_error_00426290(descriptor);
        }
        return -1;
    }
    if ((field<std::uint8_t>(*cell, offset + 4u) & 0x40u) != 0 &&
        *reinterpret_cast<const volatile std::uint8_t*>(static_cast<std::uintptr_t>(data)) == 0x1a)
        return 0;
    *crt_errno_00426303() = 28;
    *crt_dos_errno_0042630c() = 0;
    return -1;
}

// config.exe 0042B4C5..0042B52D. The first public word becomes the API's BOOL result.
__declspec(noinline) std::int32_t __cdecl wide_to_multibyte_unlocked_0042b4c5(
    std::uint32_t volatile output_word, WCHAR volatile character) {
    auto* const output = reinterpret_cast<char*>(static_cast<std::uintptr_t>(output_word));
    if (output == nullptr) return 0;
    if (locale_enabled_00446f04 == 0) {
        const auto value = character;
        if (value <= 0xffu) {
            *reinterpret_cast<volatile std::uint8_t*>(output) = static_cast<std::uint8_t>(value);
            return 1;
        }
    } else {
        output_word &= 0u;
        auto* const used_default = reinterpret_cast<BOOL*>(
            const_cast<std::uint32_t*>(&output_word));
        const auto result = WideCharToMultiByte(crt_code_page_00446f14, 0x220,
            const_cast<const WCHAR*>(&character), 1, output, character_width_00433a48,
            nullptr, used_default);
        if (result != 0 && output_word == 0) return result;
    }
    *crt_errno_00426303() = 42;
    return -1;
}

// config.exe 00427496..00427651. Reserved handle offsets use the unclamped count.
__declspec(noinline) void __cdecl initialize_descriptors_00427496() {
    auto* cursor = static_cast<std::uint8_t*>(crt_malloc_00425fc5(0x480));
    if (cursor == nullptr) crt_fatal_error_00424f8a(0x1b);
    crt_descriptor_pages_00447460[0] = cursor;
    crt_descriptor_limit_00447560 = 32;
    while (reinterpret_cast<std::uintptr_t>(cursor) <
        reinterpret_cast<std::uintptr_t>(crt_descriptor_pages_00447460[0]) + 0x480u) {
        field<std::uint8_t>(cursor, 4) = 0;
        field<std::uint32_t>(cursor, 0) = 0xffffffffu;
        field<std::uint32_t>(cursor, 8) = 0;
        field<std::uint8_t>(cursor, 5) = 10;
        cursor += 36;
    }
    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    if (startup.cbReserved2 != 0 && startup.lpReserved2 != nullptr) {
        const auto raw_count = field<std::uint32_t>(startup.lpReserved2, 0);
        auto* flags = startup.lpReserved2 + 4;
        auto* handles = reinterpret_cast<std::uint8_t*>(
            reinterpret_cast<std::uintptr_t>(flags) + raw_count);
        auto inherited = static_cast<std::int32_t>(raw_count);
        if (inherited >= 0x800) inherited = 0x800;
        auto* slot = &crt_descriptor_pages_00447460[1];
        while (static_cast<std::int32_t>(crt_descriptor_limit_00447560) < inherited) {
            auto* page = static_cast<std::uint8_t*>(crt_malloc_00425fc5(0x480));
            if (page == nullptr) {
                inherited = static_cast<std::int32_t>(crt_descriptor_limit_00447560);
                break;
            }
            crt_descriptor_limit_00447560 += 32u;
            *slot = page;
            while (reinterpret_cast<std::uintptr_t>(page) <
                reinterpret_cast<std::uintptr_t>(*slot) + 0x480u) {
                field<std::uint8_t>(page, 4) = 0;
                field<std::uint32_t>(page, 0) = 0xffffffffu;
                field<std::uint32_t>(page, 8) = 0;
                field<std::uint8_t>(page, 5) = 10;
                page += 36;
            }
            ++slot;
        }
        for (std::int32_t index = 0; index < inherited; ++index, ++flags, handles += 4) {
            const auto handle = field<HANDLE>(handles, 0);
            if (handle == INVALID_HANDLE_VALUE) continue;
            const auto state = field<std::uint8_t>(flags, 0);
            if ((state & 1u) == 0) continue;
            if ((state & 8u) == 0 && GetFileType(handle) == 0) continue;
            auto* const page = crt_descriptor_pages_00447460[index >> 5];
            const auto offset = (static_cast<std::uint32_t>(index) & 31u) * 36u;
            field<HANDLE>(page, offset) = field<HANDLE>(handles, 0);
            field<std::uint8_t>(page, offset + 4u) = field<std::uint8_t>(flags, 0);
        }
    }
    for (std::uint32_t index = 0; index != 3; ++index) {
        auto* const page = crt_descriptor_pages_00447460[0];
        const auto offset = index * 36u;
        if (field<HANDLE>(page, offset) != INVALID_HANDLE_VALUE) {
            field<std::uint8_t>(page, offset + 4u) |= 0x80u;
            continue;
        }
        field<std::uint8_t>(page, offset + 4u) = 0x81;
        const auto identifier = index == 0 ? STD_INPUT_HANDLE :
            index == 1 ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE;
        const auto handle = GetStdHandle(identifier);
        const auto type = handle == INVALID_HANDLE_VALUE ? 0u : GetFileType(handle);
        if (type == 0) {
            field<std::uint8_t>(page, offset + 4u) |= 0x40u;
            continue;
        }
        field<HANDLE>(page, offset) = handle;
        if ((type & 0xffu) == FILE_TYPE_CHAR)
            field<std::uint8_t>(page, offset + 4u) |= 0x40u;
        else if ((type & 0xffu) == FILE_TYPE_PIPE)
            field<std::uint8_t>(page, offset + 4u) |= 8u;
    }
    SetHandleCount(crt_descriptor_limit_00447560);
}

// config.exe 00426128..00426188. The bootstrap lock remains recursive.
__declspec(noinline) void __cdecl crt_lock_00426128(std::uint32_t index) {
    auto* cell = &crt_locks_00433608[index];
    if (*cell == nullptr) {
        auto* critical = static_cast<LPCRITICAL_SECTION>(crt_malloc_00425fc5(24));
        if (critical == nullptr) crt_fatal_error_00424f8a(0x11);
        crt_lock_00426128(0x11);
        if (*cell == nullptr) {
            InitializeCriticalSection(critical);
            *cell = critical;
        } else {
            crt_free_0042af05(critical);
        }
        crt_unlock_00426189(0x11);
    }
    EnterCriticalSection(*cell);
}

// config.exe 00426189..0042619D.
__declspec(noinline) void __cdecl crt_unlock_00426189(std::uint32_t index) {
    LeaveCriticalSection(crt_locks_00433608[index]);
}

// config.exe 0042637C..004263E2. TLS setup preserves the incoming last-error word.
__declspec(noinline) std::uint8_t* __cdecl crt_thread_data_0042637c() {
    const auto last_error = GetLastError();
    auto* data = static_cast<std::uint8_t*>(TlsGetValue(crt_tls_index_00433838));
    if (data == nullptr) {
        data = static_cast<std::uint8_t*>(crt_calloc_00428a5c(1, 0x74));
        if (data != nullptr && TlsSetValue(crt_tls_index_00433838, data) != 0) {
            initialize_thread_data_00426369(data);
            const auto thread_id = GetCurrentThreadId();
            const auto previous_handle = field<DWORD>(data, 4);
            field<DWORD>(data, 4) = previous_handle | 0xffffffffu;
            field<DWORD>(data, 0) = thread_id;
        } else {
            crt_fatal_error_00424f8a(0x10);
        }
    }
    SetLastError(last_error);
    return data;
}

// config.exe 00424AED..00424BBD. The drive word itself becomes the path argument.
__declspec(noinline) char* __cdecl drive_directory_00424aed(
    std::uint32_t drive, char* output, std::uint32_t capacity) {
    const auto requested_drive = drive;
    char directory[260];
    DWORD length;
    if (requested_drive != 0) {
        if (valid_drive_00424bc2(requested_drive) == 0) {
            *crt_dos_errno_0042630c() = 15;
            *crt_errno_00426303() = 13;
            return nullptr;
        }
        auto* word = reinterpret_cast<volatile std::uint8_t*>(&drive);
        word[3] = 0;
        word[0] = static_cast<std::uint8_t>(requested_drive + 0x40u);
        word[1] = 0x3a;
        word[2] = 0x2e;
        char* file_part;
        length = GetFullPathNameA(reinterpret_cast<const char*>(&drive),
            260, directory, &file_part);
    } else {
        length = GetCurrentDirectoryA(260, directory);
    }
    if (length == 0) return nullptr;
    const auto required = length + 1u;
    if (required > 260u) return nullptr;
    if (output == nullptr) {
        const auto bytes = static_cast<std::int32_t>(required) >
            static_cast<std::int32_t>(capacity) ? required : capacity;
        output = static_cast<char*>(crt_malloc_00425fc5(bytes));
        if (output == nullptr) {
            *crt_errno_00426303() = 12;
            return nullptr;
        }
    } else if (static_cast<std::int32_t>(required) > static_cast<std::int32_t>(capacity)) {
        *crt_errno_00426303() = 34;
        return nullptr;
    }
    return copy_string_004261a0(output, directory);
}

// config.exe 0040BB90..0040BBA0. The complete native body preserves EDX.
__declspec(noinline) void* __fastcall construct_clone_base_0040bb90(void* object) {
    field<std::uint32_t>(object, 4) = 0;
    field<std::uint32_t>(object, 8) = 0;
    field<const std::uintptr_t*>(object, 0) = clone_base_table_0042f488;
    return object;
}

// config.exe 004118B0..004118C7. Native EDX still holds this exact receiver.
__declspec(noinline) void* __fastcall construct_clone_object_004118b0(void* object) {
    construct_clone_base_0040bb90(object);
    field<const std::uintptr_t*>(object, 0) = clone_object_table_0042f744;
    field<std::uint32_t>(object, 0x0c) = 0;
    field<std::uint32_t>(object, 0x10) = 0;
    return object;
}

// config.exe 00411150..00411166. The base's preserved EDX is the receiver.
__declspec(noinline) void* __fastcall construct_clone_node_base_00411150(void* object) {
    construct_clone_base_0040bb90(object);
    field<std::uint32_t>(object, 0x0c) = 0;
    field<const std::uintptr_t*>(object, 0) = clone_node_base_table_0042f6b8;
    return object;
}

// config.exe 00411590..004115A9.
__declspec(noinline) void* __fastcall construct_clone_node_00411590(void* object) {
    construct_clone_node_base_00411150(object);
    field<const std::uintptr_t*>(object, 0) = clone_node_table_0042f70c;
    field<std::uint32_t>(object, 0x10) = 0;
    field<std::uint32_t>(object, 0x14) = 0;
    return object;
}

// config.exe 0040B620..0040B64D. Allocation size is not a complete class claim.
__declspec(noinline) ::PersistentObject* __cdecl create_clone_object_0040b620() {
    void* storage;
    if (static_cast<int>(::_memAlloc(&storage, 0x14)) == 0 || storage == nullptr)
        return nullptr;
    auto* object = construct_clone_object_004118b0(storage);
    if (object != nullptr) {
        const auto references = field<std::uint32_t>(object, 4);
        field<std::uint32_t>(object, 4) = references + 1u;
    }
    return static_cast<::PersistentObject*>(object);
}

// config.exe 0040B530..0040B55D.
__declspec(noinline) ::PersistentObject* __cdecl create_clone_node_0040b530() {
    void* storage;
    if (static_cast<int>(::_memAlloc(&storage, 0x18)) == 0 || storage == nullptr)
        return nullptr;
    auto* object = construct_clone_node_00411590(storage);
    if (object != nullptr) {
        const auto references = field<std::uint32_t>(object, 4);
        field<std::uint32_t>(object, 4) = references + 1u;
    }
    return static_cast<::PersistentObject*>(object);
}

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// config.exe 0040B560..0040B564. The initializer visitor discards EAX.
__declspec(noinline) void __cdecl register_trilist_descriptor_0040b560() {
    initialize_trilist_descriptor_0040b570();
}

// config.exe 0040B570..0040B597. Link next before publishing the head.
__declspec(noinline) ::PersistentLoadingInfo** __cdecl initialize_trilist_descriptor_0040b570() {
    field<const char*>(trilist_loading_node_00446840, 4) = trilist_descriptor_name_004327e8;
    field<decltype(&create_clone_node_0040b530)>(trilist_loading_node_00446840, 8) =
        create_clone_node_0040b530;
    auto* head = nr2003::core::LoadingHeadAccess::getHead();
    const auto previous = field<::PersistentLoadingInfo*>(head, 0);
    field<::PersistentLoadingInfo*>(trilist_loading_node_00446840, 0) = previous;
    field<::PersistentLoadingInfo*>(head, 0) =
        static_cast<::PersistentLoadingInfo*>(static_cast<void*>(trilist_loading_node_00446840));
    return head;
}

// config.exe 0040B650..0040B654. Keep the genuine zero-word tail entry.
__declspec(noinline) void __cdecl register_geometry_descriptor_0040b650() {
    initialize_geometry_descriptor_0040b660();
}

// config.exe 0040B660..0040B687. The real getter returns the head address.
__declspec(noinline) ::PersistentLoadingInfo** __cdecl initialize_geometry_descriptor_0040b660() {
    field<const char*>(geometry_loading_node_00446810, 4) = geometry_descriptor_name_00432814;
    field<decltype(&create_clone_object_0040b620)>(geometry_loading_node_00446810, 8) =
        create_clone_object_0040b620;
    auto* head = nr2003::core::LoadingHeadAccess::getHead();
    const auto previous = field<::PersistentLoadingInfo*>(head, 0);
    field<::PersistentLoadingInfo*>(geometry_loading_node_00446810, 0) = previous;
    field<::PersistentLoadingInfo*>(head, 0) =
        static_cast<::PersistentLoadingInfo*>(static_cast<void*>(geometry_loading_node_00446810));
    return head;
}

extern std::uint8_t config_zero_state_00437000[];
extern void* const empty_descriptor_vtable_0042f470[];

#pragma section(".data$CQ", read, write)
#pragma section(".data$CR", read, write)
// Config 00436C90..00436D07 and 00436D10..00436D93. The gap has its own data.
__declspec(allocate(".data$CQ")) alignas(4) std::uint8_t config_descriptor_nodes_00436c90[0x78]{};
__declspec(allocate(".data$CR")) alignas(4) std::uint8_t config_descriptor_nodes_00436d10[0x84]{};

namespace {
template<std::uintptr_t Address> __forceinline std::uint8_t* descriptor_node() {
    if constexpr (Address < 0x00436d10u)
        return config_descriptor_nodes_00436c90 + (Address - 0x00436c90u);
    else if constexpr (Address < 0x00437000u)
        return config_descriptor_nodes_00436d10 + (Address - 0x00436d10u);
    else
        return config_zero_state_00437000 + (Address - 0x00437000u);
}

using DescriptorFactory = ::PersistentObject* (__cdecl*)();
__forceinline ::PersistentLoadingInfo** register_descriptor(
    std::uint8_t* node, const char* name, DescriptorFactory create) {
    field<const char*>(node, 4) = name;
    field<DescriptorFactory>(node, 8) = create;
    auto* const head = nr2003::core::LoadingHeadAccess::getHead();
    field<::PersistentLoadingInfo*>(node, 0) = field<::PersistentLoadingInfo*>(head, 0);
    field<::PersistentLoadingInfo*>(head, 0) = reinterpret_cast<::PersistentLoadingInfo*>(node);
    return head;
}

using DescriptorConstructor = void* (__fastcall*)(void*);
template<std::uint32_t Bytes, DescriptorConstructor Construct> __forceinline ::PersistentObject* make_descriptor() {
    void* storage;
    if (static_cast<int>(::_memAlloc(&storage, Bytes)) == 0 || storage == nullptr)
        return nullptr;
    auto* const object = Construct(storage);
    if (object != nullptr)
        ++field<std::uint32_t>(object, 4);
    return static_cast<::PersistentObject*>(object);
}
}

#define CONFIG_REGISTER(Name, Entry, Body, Factory, Node, NameAddress) \
    static char descriptor_name_##NameAddress[] = #Name; \
    __declspec(noinline) ::PersistentLoadingInfo** __cdecl initialize_##Name##_##Body() { \
        return register_descriptor(descriptor_node<0x##Node>(), descriptor_name_##NameAddress, create_##Name##_##Factory); \
    } \
    __declspec(noinline) void __cdecl register_##Name##_##Entry() { initialize_##Name##_##Body(); }

#define CONFIG_DESCRIPTOR(Name, Entry, Body, Factory, Node, NameAddress, Bytes, Constructor) \
    void* __fastcall construct_##Name##_##Constructor(void*); \
    __declspec(noinline) ::PersistentObject* __cdecl create_##Name##_##Factory() { \
        return make_descriptor<Bytes, construct_##Name##_##Constructor>(); \
    } \
    CONFIG_REGISTER(Name, Entry, Body, Factory, Node, NameAddress)

#define CONFIG_EMPTY(Name, Entry, Body, Factory, Node, NameAddress, Bytes, Constructor) \
    __declspec(noinline) ::PersistentObject* __cdecl create_##Name##_##Factory() { \
        void* storage; \
        if (static_cast<int>(::_memAlloc(&storage, Bytes)) == 0 || storage == nullptr) return nullptr; \
        construct_clone_base_##Constructor(storage); \
        field<void* const*>(storage, 0) = empty_descriptor_vtable_0042f470; \
        ++field<std::uint32_t>(storage, 4); \
        return static_cast<::PersistentObject*>(storage); \
    } \
    CONFIG_REGISTER(Name, Entry, Body, Factory, Node, NameAddress)

#define CONFIG_ENTRY(Function)
#include "config_descriptors.inc"
#undef CONFIG_ENTRY
#undef CONFIG_EMPTY
#undef CONFIG_DESCRIPTOR
#undef CONFIG_REGISTER

// config.exe 00423B40..00423B4A. Only these two DWORD accesses are established.
__declspec(noinline) std::uint32_t __cdecl initialize_pointer_snapshot_00423b40() {
    const auto word = startup_pointer_source_00446ce0;
    startup_pointer_snapshot_00446cdc = word;
    return word;
}

// config.exe 00423B30..00423B34. Keep the genuine zero-word tail entry.
__declspec(noinline) void __cdecl register_pointer_snapshot_00423b30() {
    initialize_pointer_snapshot_00423b40();
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// config.exe 00411640..004116A2. Allocation overwrites the public count word.
__declspec(noinline) void __fastcall initialize_clone_node_00411640(
    void* object, void*, const volatile std::uint32_t* source, void* count_word) {
    auto* count_home = static_cast<void* volatile*>(&count_word);
    auto* source_home = static_cast<const volatile std::uint32_t* volatile*>(&source);
    auto* previous = field<void*>(object, 0x14);
    if (previous != nullptr) {
        ::_memFree(previous);
        field<void*>(object, 0x14) = nullptr;
    }
    const auto count = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(*count_home));
    field<std::uint32_t>(object, 0x10) = count;
    if (count != 0) {
        const auto status = ::_memAlloc(&count_word, count << 2);
        const auto bytes = field<std::uint32_t>(object, 0x10) << 2;
        const auto allocated = reinterpret_cast<std::uintptr_t>(*count_home);
        const auto mask = 0u - static_cast<std::uint32_t>(static_cast<int>(status) != 0);
        auto* result = reinterpret_cast<void*>(allocated & mask);
        field<void*>(object, 0x14) = result;
        auto* input = *source_home;
        auto* output = static_cast<volatile std::uint32_t*>(result);
        auto remaining = bytes >> 2;
        while (remaining != 0) {
            *output++ = *input++;
            --remaining;
        }
    }
}

// config.exe 00416850..00416927. Nine zero words, then three real mapper calls.
__declspec(noinline) void __fastcall visit_clone_triangle_00416850(
    void* visitor, void*, const volatile std::uint32_t* triangle) {
    CloneTrianglePacket packet;
    for (std::uint32_t index = 0; index != 3; ++index) {
        packet.words[index * 4 + 1] = 0;
        packet.words[index * 4 + 2] = 0;
        packet.words[index * 4 + 3] = 0;
    }
    const auto reversed = clone_reverse_winding_00446874 != 0;
    auto* vertices = field<void*>(visitor, 8);
    using Map = void (__thiscall*)(void*, std::uint32_t, void*);
    packet.words[0] = triangle[reversed ? 2 : 0];
    reinterpret_cast<Map>(table_of(vertices)[0x1c / 4])(
        vertices, packet.words[0], &packet.words[1]);
    packet.words[4] = triangle[1];
    vertices = field<void*>(visitor, 8);
    reinterpret_cast<Map>(table_of(vertices)[0x1c / 4])(
        vertices, packet.words[4], &packet.words[5]);
    const auto third = triangle[reversed ? 0 : 2];
    vertices = field<void*>(visitor, 8);
    packet.words[8] = third;
    reinterpret_cast<Map>(table_of(vertices)[0x1c / 4])(
        vertices, third, &packet.words[9]);
    auto* query = field<void*>(visitor, 4);
    using Accept = std::uint8_t (__thiscall*)(void*, void*);
    if (reinterpret_cast<Accept>(table_of(query)[0x14 / 4])(query, &packet) != 0) {
        auto index = clone_index_count_00446878;
        const auto first = packet.words[12];
        const auto second = packet.words[13];
        clone_indices_00436d98[index] = first;
        const auto third_index = packet.words[14];
        clone_indices_00436d98[++index] = second;
        clone_indices_00436d98[++index] = third_index;
        clone_index_count_00446878 = index + 1u;
    }
}

// The actual single callback slot at0042F84C, not a fabricated interface.
void* const clone_callback_table_0042f84c[1] = {
    reinterpret_cast<void*>(visit_clone_triangle_00416850)
};

// config.exe 00416930..004169BF. The public source/context words remain live.
__declspec(noinline) void __fastcall initialize_clone_object_00416930(
    void* object, void*, void* volatile source, std::uintptr_t volatile context) {
    auto* captured_source = source;
    auto* node = field<void*>(captured_source, 0x10);
    auto* vertices = field<void*>(captured_source, 0x0c);
    CloneVisitorPacket visitor;
    visitor.query = reinterpret_cast<void*>(context);
    visitor.vertices = vertices;
    visitor.table = clone_callback_table_0042f84c;
    void* previous = nullptr;
    if (node != nullptr) {
        do {
            auto* next = create_clone_node_0040b530();
            clone_index_count_00446878 = 0;
            using Visit = void (__thiscall*)(void*, void*);
            reinterpret_cast<Visit>(table_of(node)[0x18 / 4])(node, &visitor);
            if (previous == nullptr) field<void*>(object, 0x10) = next;
            else field<void*>(previous, 0x0c) = next;
            const auto count = clone_index_count_00446878;
            initialize_clone_node_00411640(next, nullptr, clone_indices_00436d98,
                reinterpret_cast<void*>(count));
            previous = next;
            node = field<void*>(node, 0x0c);
        } while (node != nullptr);
        captured_source = source;
    }
    vertices = field<void*>(captured_source, 0x0c);
    const auto captured_context = context;
    using Clone = void* (__thiscall*)(void*, std::uintptr_t);
    auto* result = reinterpret_cast<Clone>(table_of(vertices)[0x18 / 4])(
        vertices, captured_context);
    field<void*>(object, 0x0c) = result;
}

// config.exe 00403150..0040322E. Copy size does not promise a trailing NUL.
__declspec(noinline) std::uint8_t __cdecl read_version_text_00403150(
    const char* filename, const char* field_name, char* output, std::uint32_t capacity) {
    DWORD handle;
    const auto bytes = GetFileVersionInfoSizeA(filename, &handle);
    std::uint8_t result = 0;
    if (bytes != 0) {
        auto* block = allocate_name_00401020(reinterpret_cast<void*>(bytes));
        if (block != nullptr) {
            if (GetFileVersionInfoA(filename, handle, bytes, block) != 0) {
                char query[128];
                copy_text(query, version_string_prefix_00432408);
                copy_text(query + text_length(query), field_name);
                void* value;
                UINT value_bytes;
                if (VerQueryValueA(block, query, &value, &value_bytes) != 0) {
                    bounded_copy_00424900(output, static_cast<const char*>(value), capacity);
                    result = 1;
                }
            }
            free_name_00401000(block);
        }
    }
    return result;
}

// config.exe 00403030..0040314D. Keep the separate mutable prefix payloads.
__declspec(noinline) std::uint8_t __cdecl describe_renderer_00403030(
    const char* filename, char* output) {
    char information[1024];
    if (read_version_text_00403150(filename, version_private_build_004323a0,
        information, 0x3ff) == 0) return 0;
    information[sizeof(information) - 1] = '\0';
    auto* token = tokenize_command_00424bf9(information, description_delimiters_004323b0);
    if (token == nullptr || compare_prefix_00424d70(token, renderer_type_match_004323c4,
        static_cast<std::uint32_t>(text_length(renderer_type_length_004323b4))) != 0)
        return 0;
    token = tokenize_command_00424bf9(nullptr, description_delimiters_004323d4);
    if (token == nullptr || compare_prefix_00424d70(token, display_name_match_004323e8,
        static_cast<std::uint32_t>(text_length(display_name_length_004323d8))) != 0)
        return 0;
    token += text_length(display_name_skip_004323f8);
    if (text_length(token) == 0) return 0;
    if (text_length(token) > 255) return 0;
    copy_text(output, token);
    return 1;
}

// config.exe 004034A0..004035EC. Selection may change while messages run.
__declspec(noinline) std::uint8_t __cdecl populate_adapters_004034a0(
    HWND dialog, void* volatile collection) {
    selected_adapter_00436c50 = 0;
    auto* renderer_combo = GetDlgItem(dialog, 0x406);
    if (renderer_combo == nullptr) return 0;
    const auto renderer_item = SendMessageA(renderer_combo, 0x147, 0, 0);
    if (renderer_item == -1) return 0;
    const auto renderer_data = SendMessageA(renderer_combo, 0x150,
        static_cast<WPARAM>(renderer_item), 0);
    if (renderer_data == -1 || renderer_data == 0) return 0;
    auto* combo = GetDlgItem(dialog, 0x407);
    if (combo == nullptr) return 0;
    SendMessageA(combo, 0x14b, 0, 0);
    using Count = std::int32_t (__thiscall*)(void*);
    using Name = const char* (__thiscall*)(void*, std::int32_t);
    auto* current = collection;
    const auto count = reinterpret_cast<Count>(table_of(current)[8 / 4])(current);
    for (std::int32_t index = 0; index < count; ++index) {
        current = collection;
        const auto* name = reinterpret_cast<Name>(table_of(current)[0x0c / 4])(current, index);
        const auto item = SendMessageA(combo, 0x143, 0, reinterpret_cast<LPARAM>(name));
        if (item < 0) continue;
        SendMessageA(combo, 0x151, static_cast<WPARAM>(item), index);
        if (index == 0) SendMessageA(combo, 0x14e, static_cast<WPARAM>(item), 0);
        const auto board = board_index_004320f4;
        if (board >= 0 && board < count &&
            compare_names_0042ded0(renderer_name_00436720,
                reinterpret_cast<const char*>(renderer_data)) == 0) {
            if (index != board_index_004320f4) continue;
        } else {
            current = collection;
            if (find_substring_00424db0(
                reinterpret_cast<Name>(table_of(current)[0x0c / 4])(current, index),
                adapter_hardware_hint_00432438) == nullptr)
                continue;
        }
        SendMessageA(combo, 0x14e, static_cast<WPARAM>(item), 0);
        selected_adapter_00436c50 = static_cast<std::uint32_t>(index);
    }
    return 1;
}

// config.exe 00403780..004039EB. The complete native mode loop is reachable.
__declspec(noinline) std::uint8_t __cdecl populate_modes_00403780(
    HWND volatile dialog, void* volatile collection) {
    using Text = const char* (__thiscall*)(void*);
    using Count = std::int32_t (__thiscall*)(void*);
    using Mode = void* (__thiscall*)(void*, std::int32_t);
    using Value = std::uint32_t (__thiscall*)(void*);
    using Tag = const volatile std::uint8_t* (__thiscall*)(void*, std::uint32_t);
    auto* current = collection;
    const auto* text = reinterpret_cast<Text>(table_of(current)[0x10 / 4])(current);
    const auto window = dialog;
    SetDlgItemTextA(window, 0x3f9, text);
    auto* control = GetDlgItem(window, 0x409);
    if (control == nullptr) return 0;
    SendMessageA(control, 0xf1, 0, 0);
    EnableWindow(control, FALSE);
    control = GetDlgItem(window, 0x3fb);
    if (control == nullptr) return 0;
    SendMessageA(control, 0xf1, 0, 0);
    EnableWindow(control, FALSE);
    auto* combo = GetDlgItem(window, 0x408);
    if (combo == nullptr) return 0;
    SendMessageA(combo, 0x14b, 0, 0);
    current = collection;
    const auto count = reinterpret_cast<Count>(table_of(current)[8 / 4])(current);
    auto desired_depth = window_depth_00432108;
    std::int32_t default_item = 0;
    std::int32_t exact_item = -1;
    current = collection;
    const auto* tag = reinterpret_cast<Tag>(table_of(current)[0x1c / 4])(current, 1);
    bool same_tag = true;
    for (std::uint32_t index = 0; index != 4; ++index) {
        if (tag[index] != static_cast<std::uint8_t>(
            static_cast<volatile char*>(renderer_depth_tag_0043243c)[index])) {
            same_tag = false;
            break;
        }
    }
    if (same_tag) {
        auto* dc = GetDC(window_00436828);
        desired_depth = GetDeviceCaps(dc, 12);
        ReleaseDC(window_00436828, dc);
    }
    for (std::int32_t index = 0; index < count; ++index) {
        current = collection;
        auto* mode = reinterpret_cast<Mode>(table_of(current)[0x0c / 4])(current, index);
        if (reinterpret_cast<Value>(table_of(mode)[0])(mode) < 640u) continue;
        if (reinterpret_cast<Value>(table_of(mode)[1])(mode) < 480u) continue;
        char description[256];
        format_text_00424e30(description, mode_format_00432440,
            reinterpret_cast<Value>(table_of(mode)[0])(mode),
            reinterpret_cast<Value>(table_of(mode)[1])(mode),
            reinterpret_cast<Value>(table_of(mode)[2])(mode));
        const auto item = SendMessageA(combo, 0x143, 0, reinterpret_cast<LPARAM>(description));
        if (item < 0) continue;
        SendMessageA(combo, 0x151, static_cast<WPARAM>(item), index);
        if (reinterpret_cast<Value>(table_of(mode)[0])(mode) == 800u &&
            reinterpret_cast<Value>(table_of(mode)[1])(mode) == 600u &&
            (default_item < 0 || reinterpret_cast<Value>(table_of(mode)[2])(mode) == 16u))
            default_item = static_cast<std::int32_t>(item);
        if (reinterpret_cast<Value>(table_of(mode)[0])(mode) ==
                static_cast<std::uint32_t>(window_width_00432100) &&
            reinterpret_cast<Value>(table_of(mode)[1])(mode) ==
                static_cast<std::uint32_t>(window_height_00432104) &&
            reinterpret_cast<Value>(table_of(mode)[2])(mode) ==
                static_cast<std::uint32_t>(desired_depth))
            exact_item = static_cast<std::int32_t>(item);
    }
    SendMessageA(combo, 0x14e,
        static_cast<WPARAM>(exact_item < 0 ? default_item : exact_item), 0);
    change_mode_00402bd0(dialog);
    return 1;
}

// config.exe 004025C0. Store the native blue, green, red and alpha bytes.
__declspec(noinline) void __fastcall pack_pixel_004025c0(
    std::uint8_t* output, void*, std::uint32_t red, std::uint32_t green,
    std::uint32_t blue, std::uint32_t alpha) {
    output[0] = static_cast<std::uint8_t>(blue);
    output[1] = static_cast<std::uint8_t>(green);
    output[2] = static_cast<std::uint8_t>(red);
    output[3] = static_cast<std::uint8_t>(alpha);
}

// config.exe 004025E0: RGB565 expands each stored component.
__declspec(noinline) std::uint8_t* __fastcall pixel_565_004025e0(
    void* image, void*, std::uint8_t* output, std::int32_t x, std::int32_t y) {
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(
        pixel_address(image, x, y, 2));
    const auto blue = value & 0x1fu;
    const auto green = (value >> 5) & 0x3fu;
    const auto red = value >> 11;
    output[0] = static_cast<std::uint8_t>((blue << 3) | (blue >> 2));
    output[1] = static_cast<std::uint8_t>((green << 2) | (green >> 4));
    output[2] = static_cast<std::uint8_t>((red << 3) | (red >> 2));
    output[3] = 0xff;
    return output;
}

// config.exe 00402640: ARGB1555 keeps the native one-bit alpha.
__declspec(noinline) std::uint8_t* __fastcall pixel_1555_00402640(
    void* image, void*, std::uint8_t* output, std::int32_t x, std::int32_t y) {
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(
        pixel_address(image, x, y, 2));
    const auto blue = value & 0x1fu;
    const auto green = (value >> 5) & 0x1fu;
    const auto red = (value >> 10) & 0x1fu;
    output[0] = static_cast<std::uint8_t>((blue << 3) | (blue >> 2));
    output[1] = static_cast<std::uint8_t>((green << 3) | (green >> 2));
    output[2] = static_cast<std::uint8_t>((red << 3) | (red >> 2));
    output[3] = static_cast<std::uint8_t>(0u - static_cast<std::uint32_t>((value & 0x8000u) != 0));
    return output;
}

// config.exe 004026B0: ARGB4444 repeats each native nibble.
__declspec(noinline) std::uint8_t* __fastcall pixel_4444_004026b0(
    void* image, void*, std::uint8_t* output, std::int32_t x, std::int32_t y) {
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(
        pixel_address(image, x, y, 2));
    output[0] = static_cast<std::uint8_t>((value & 0xfu) * 0x11u);
    output[1] = static_cast<std::uint8_t>(((value >> 4) & 0xfu) * 0x11u);
    output[2] = static_cast<std::uint8_t>(((value >> 8) & 0xfu) * 0x11u);
    output[3] = static_cast<std::uint8_t>((value >> 12) * 0x11u);
    return output;
}

// config.exe 00402720.
__declspec(noinline) void __fastcall pixel_grey_00402720(
    void* image, void*, std::uint8_t* output, std::int32_t x, std::int32_t y) {
    const auto value = *pixel_address(image, x, y, 1);
    output[0] = value;
    output[1] = value;
    output[2] = value;
    output[3] = 0xff;
}

// config.exe 00402750.
__declspec(noinline) void __fastcall pixel_alpha_00402750(
    void* image, void*, std::uint8_t* output, std::int32_t x, std::int32_t y) {
    const auto value = *pixel_address(image, x, y, 1);
    output[0] = 0xff;
    output[1] = 0xff;
    output[2] = 0xff;
    output[3] = value;
}

// config.exe 00403DA0..00403F0F. DC release occurs only on native success.
__declspec(noinline) std::uint32_t __fastcall create_copyright_dib_00403da0(
    void* object, void*, HWND window, std::int32_t width, std::int32_t height,
    std::int32_t depth) {
    BitmapInfoPacket information;
    field<HWND>(object, 4) = window;
    field<std::int32_t>(object, 0x24) = depth;
    information.header = {};
    field<std::int32_t>(object, 0x1c) = width;
    information.header.biSize = 40;
    information.header.biWidth = width;
    information.header.biHeight = static_cast<LONG>(0u - static_cast<std::uint32_t>(height));
    information.header.biPlanes = 1;
    information.header.biBitCount = static_cast<WORD>(field<std::int32_t>(object, 0x24));
    information.header.biSizeImage = static_cast<std::uint32_t>(width) *
        static_cast<std::uint32_t>(height);
    information.header.biXPelsPerMeter = 0xc18;
    information.header.biYPelsPerMeter = 0xc18;
    information.header.biClrUsed = depth == 8 ? 255u : 0u;
    field<std::int32_t>(object, 0x20) = height;
    for (auto& color : information.colors) {
        color.rgbRed = 0;
        color.rgbGreen = 0;
        color.rgbBlue = 0;
        color.rgbReserved = 0;
    }
    auto* dc = GetDC(window);
    field<void*>(object, 0x10) = nullptr;
    auto* bitmap = CreateDIBSection(dc, reinterpret_cast<BITMAPINFO*>(&information),
        0, const_cast<void**>(&field<void*>(object, 0x10)), nullptr, 0);
    field<HBITMAP>(object, 0x18) = bitmap;
    if (field<void*>(object, 0x10) == nullptr || bitmap == nullptr) return 0;
    auto* memory_dc = CreateCompatibleDC(dc);
    field<HDC>(object, 8) = memory_dc;
    if (memory_dc != nullptr) {
        auto* previous = SelectObject(memory_dc, field<HBITMAP>(object, 0x18));
        field<HGDIOBJ>(object, 0x14) = previous;
        if (previous != nullptr) {
            const auto stored_depth = field<std::uint32_t>(object, 0x24);
            const auto stored_width = field<std::uint32_t>(object, 0x1c);
            const auto row_bits = stored_depth * stored_width;
            const auto total_bits = row_bits * field<std::uint32_t>(object, 0x20);
            field<std::int32_t>(object, 0x28) = static_cast<std::int32_t>(row_bits) >> 3;
            const auto stored_window = field<HWND>(object, 4);
            field<std::int32_t>(object, 0x0c) = static_cast<std::int32_t>(total_bits) >> 3;
            ReleaseDC(stored_window, dc);
            return 1;
        }
    }
    DeleteObject(field<HBITMAP>(object, 0x18));
    DeleteDC(field<HDC>(object, 8));
    field<HBITMAP>(object, 0x18) = nullptr;
    field<void*>(object, 0x10) = nullptr;
    return 0;
}

// config.exe 00402290..00402597, including its real nine-way format dispatch.
__declspec(noinline) std::uint8_t __cdecl load_copyright_bitmap_00402290() {
    void* bitmap;
    if (static_cast<int>(::_memAlloc(&bitmap, 0x2c)) == 0 || bitmap == nullptr) {
        copyright_bitmap_00436830 = nullptr;
        return 0;
    }
    const auto window = window_00436828;
    for (std::size_t offset = 4; offset != 0x2c; offset += 4)
        field<std::uint32_t>(bitmap, offset) = 0;
    field<StampDeletingFunction const*>(bitmap, 0) = stamp_loader_table_0042f2dc + 1;
    copyright_bitmap_00436830 = bitmap;
    if (create_copyright_dib_00403da0(bitmap, nullptr, window, 640, 480, 24) == 0)
        return 0;
    if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0) return 0;
    void* resource;
    if (static_cast<int>(::_memAlloc(&resource, 0x18)) == 0 || resource == nullptr)
        return 0;
    field<std::uint32_t>(resource, 4) = 1;
    field<std::uint32_t>(resource, 8) = 0;
    field<std::uint32_t>(resource, 0x0c) = 0;
    field<std::uint32_t>(resource, 0x10) = 0;
    field<std::uint32_t>(resource, 0x14) = 0;
    field<StampDeletingFunction const*>(resource, 0) = stamp_loader_table_0042f2dc;
    std::uint8_t result = 0;
    ::PapyFile* file;
    if (static_cast<int>(::libfileOpenRead(&file, copyright_filename_00432368)) == 1) {
        const auto* filename = ::fileName(file);
        if (parse_stamp_004064c0(resource, nullptr,
            static_cast<unsigned long>(reinterpret_cast<std::uintptr_t>(filename)), file) == 1) {
            bitmap = copyright_bitmap_00436830;
            auto* row = static_cast<volatile std::uint8_t*>(field<void*>(bitmap, 0x10));
            if (row != nullptr) {
                const auto bytes = field<std::uint32_t>(bitmap, 0x0c);
                auto* image = field<void*>(resource, 0x0c);
                auto* clear_words = reinterpret_cast<volatile std::uint32_t*>(row);
                for (auto count = bytes >> 2; count != 0; --count) *clear_words++ = 0;
                auto* clear_bytes = reinterpret_cast<volatile std::uint8_t*>(clear_words);
                for (auto count = bytes & 3u; count != 0; --count) *clear_bytes++ = 0;
                const auto stride = field<std::uint32_t>(copyright_bitmap_00436830, 0x28);
                std::uint8_t pixel[4];
                for (std::int32_t y = 0; y < field<std::int32_t>(image, 8); ++y) {
                    if (y >= field<std::int32_t>(copyright_bitmap_00436830, 0x20)) break;
                    auto* output = row;
                    std::uint32_t horizontal = 0;
                    for (std::int32_t x = 0; x < field<std::int32_t>(image, 4); ++x) {
                        if (x >= field<std::int32_t>(copyright_bitmap_00436830, 0x1c)) break;
                        switch (field<std::uint32_t>(image, 0)) {
                        case 3: pixel_565_004025e0(image, nullptr, pixel, x, y); break;
                        case 4: pixel_1555_00402640(image, nullptr, pixel, x, y); break;
                        case 5: pixel_4444_004026b0(image, nullptr, pixel, x, y); break;
                        case 6: {
                            const auto source_stride = field<std::uint32_t>(image, 0x0c);
                            const auto data = reinterpret_cast<std::uintptr_t>(
                                field<const volatile std::uint8_t*>(image, 0x10));
                            const auto offset = source_stride * static_cast<std::uint32_t>(y) + horizontal;
                            auto* input = reinterpret_cast<const volatile std::uint8_t*>(data + offset);
                            const auto blue = input[2];
                            const auto red = input[0];
                            const auto green = input[1];
                            pack_pixel_004025c0(pixel, nullptr, red, green, blue, 255);
                            break;
                        }
                        case 7: {
                            auto* input = pixel_address(image, x, y, 4);
                            const auto blue = input[0];
                            const auto green = input[1];
                            const auto alpha = input[3];
                            const auto red = input[2];
                            pack_pixel_004025c0(pixel, nullptr, red, green, blue, alpha);
                            break;
                        }
                        case 8: pixel_grey_00402720(image, nullptr, pixel, x, y); break;
                        case 9: pixel_alpha_00402750(image, nullptr, pixel, x, y); break;
                        default: pack_pixel_004025c0(pixel, nullptr, 0, 0, 0, 255); break;
                        }
                        *output++ = pixel[0];
                        *output++ = pixel[1];
                        *output++ = pixel[2];
                        horizontal += 3;
                    }
                    row = reinterpret_cast<volatile std::uint8_t*>(
                        reinterpret_cast<std::uintptr_t>(row) + stride);
                }
                result = 1;
            }
        }
        ::fileClose(file);
    }
    const auto references = field<std::uint32_t>(resource, 4) - 1u;
    field<std::uint32_t>(resource, 4) = references;
    if (static_cast<std::int32_t>(references) <= 0)
        field<StampDeletingFunction const*>(resource, 0)[0](resource, nullptr, 1);
    return result;
}

// config.exe 00426303..0042630B.
__declspec(noinline) std::uint32_t* __cdecl crt_errno_00426303() {
    const auto data = reinterpret_cast<std::uintptr_t>(crt_thread_data_0042637c());
    return reinterpret_cast<std::uint32_t*>(data + 8u);
}

// config.exe 0042630C..00426314.
__declspec(noinline) std::uint32_t* __cdecl crt_dos_errno_0042630c() {
    const auto data = reinterpret_cast<std::uintptr_t>(crt_thread_data_0042637c());
    return reinterpret_cast<std::uint32_t*>(data + 12u);
}

// config.exe 00426369..0042637B.
__declspec(noinline) void __cdecl initialize_thread_data_00426369(void* data) {
    field<void*>(data, 0x50) = crt_signal_actions_00433a68;
    field<std::uint32_t>(data, 0x14) = 1;
}

// config.exe 00424BC2..00424BF8. The original public word becomes the root path.
__declspec(noinline) std::uint32_t __cdecl valid_drive_00424bc2(std::uint32_t drive) {
    if (drive == 0) return 1;
    const auto letter = static_cast<std::uint8_t>(drive + 0x40u);
    auto* path = reinterpret_cast<volatile std::uint8_t*>(&drive);
    path[3] = 0;
    path[0] = letter;
    path[1] = 0x3a;
    path[2] = 0x5c;
    const auto type = GetDriveTypeA(reinterpret_cast<const char*>(&drive));
    return type != 0 && type != 1 ? 1u : 0u;
}

// config.exe 004063C0..004064B8. One public filename word, callee cleanup4.
__declspec(noinline) char* __stdcall allocate_stamp_path_004063c0(const char* volatile filename) {
    char directory[1024];
    const volatile char* prefix = stamp_path_fallback_0043249c;
    if (static_cast<int>(::fileGetDir(directory)) != 0) {
        auto index = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(text_length(directory)) - 1u);
        if (index > 0) {
            std::int32_t separators = 0;
            do {
                const auto character = static_cast<volatile char*>(directory)[index];
                if (character == ':') break;
                if (character == '\\') ++separators;
                if (separators >= 2) break;
                --index;
            } while (index > 0);
            prefix = directory + index;
        }
    }
    const auto prefix_bytes = text_length(prefix);
    const auto* captured_filename = filename;
    const auto filename_bytes = text_length(captured_filename);
    void* allocation;
    if (static_cast<int>(::_memAlloc(&allocation,
        static_cast<unsigned long>(prefix_bytes + filename_bytes + 2u))) == 0)
        return nullptr;
    auto* result = static_cast<char*>(allocation);
    if (result != nullptr) {
        copy_text(result, prefix);
        const auto end = text_length(result);
        const auto separator = *reinterpret_cast<const volatile std::uint16_t*>(
            stamp_path_separator_0043249e);
        field<std::uint16_t>(result, end) = separator;
        const auto count = static_cast<std::uint32_t>(text_length(captured_filename) + 1u);
        auto* input = reinterpret_cast<const volatile std::uint8_t*>(captured_filename);
        auto* output = reinterpret_cast<volatile std::uint8_t*>(result + text_length(result));
        for (auto words = count >> 2; words != 0; --words) {
            const auto value = *reinterpret_cast<const volatile std::uint32_t*>(input);
            *reinterpret_cast<volatile std::uint32_t*>(output) = value;
            input += 4;
            output += 4;
        }
        for (auto bytes = count & 3u; bytes != 0; --bytes) *output++ = *input++;
    }
    return result;
}

// config.exe 004064C0..00406557. The first public word is the PIFF tag output.
__declspec(noinline) std::uint32_t __fastcall parse_stamp_004064c0(
    void* object, void*, unsigned long filename_word, ::PapyFile* volatile file) {
    auto* path = allocate_stamp_path_004063c0(reinterpret_cast<const char*>(filename_word));
    field<void*>(object, 0x10) = path;
    if (path == nullptr) return 0;
    auto* const input_file = file;
    unsigned long chunk_bytes;
    long position;
    if (static_cast<int>(::piffPeekChunkHeader(&filename_word, &chunk_bytes,
        &position, input_file)) == 0 || filename_word != 0x53544d50u) return 0;
    alignas(4) StampReadPacket packet{0, 0, 0, object};
    if (static_cast<int>(::piffParseContainer(&packet,
        reinterpret_cast<::piffParseList*>(stamp_parse_list_bytes_00432484), 3, input_file)) == 0)
        return 0;
    return packet.header != 0 && packet.pixels != 0 ? 1u : 0u;
}

// config.exe 00401840..004018FD.
__declspec(noinline) int __cdecl create_window_00401840() {
    window_00436828 = nullptr;
    RECT desktop;
    GetWindowRect(GetDesktopWindow(), &desktop);
    WNDCLASSA window_class;
    const HINSTANCE instance = instance_00436824;
    window_class.style = 3;
    window_class.lpfnWndProc = window_proc_00401900;
    window_class.cbClsExtra = 0;
    window_class.cbWndExtra = 0;
    window_class.hInstance = instance;
    window_class.hIcon = LoadIconA(instance, MAKEINTRESOURCEA(104));
    window_class.hCursor = nullptr;
    window_class.hbrBackground = reinterpret_cast<HBRUSH>(GetStockObject(4));
    window_class.lpszMenuName = nullptr;
    window_class.lpszClassName = window_class_00432148;
    if (RegisterClassA(&window_class) != 0) {
        window_00436828 = CreateWindowExA(0x40000, window_class.lpszClassName,
            window_title_00432158, 0x86000000, 0, 0, 640, 480,
            nullptr, nullptr, instance_00436824, nullptr);
    }
    return window_00436828 != nullptr ? 1 : 0;
}

// config.exe 004019B0..00401A1B.
__declspec(noinline) void __cdecl pump_messages_004019b0() {
    MSG message;
    while (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE) != 0) {
        if (message.message == WM_QUIT) {
            PostQuitMessage(static_cast<int>(message.wParam));
            return;
        }
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}

// config.exe 00401A20..00401AB3.
__declspec(noinline) std::uint8_t __cdecl ask_00401a20(UINT id, HWND parent) {
    char text[1024];
    char caption[1024];
    if (LoadStringA(instance_00436824, id, text, 1024) < 1) copy_text(text, question_text_00436841);
    // The native failed-caption path writes text, not caption.
    if (LoadStringA(instance_00436824, 3, caption, 1024) < 1) copy_text(text, question_caption_00436842);
    return MessageBoxA(parent, text, caption, 0x11) == IDOK ? 1 : 0;
}

// config.exe 00401AC0..00401B4D.
__declspec(noinline) void __cdecl error_00401ac0(UINT id, HWND parent) {
    char text[1024];
    char caption[1024];
    if (LoadStringA(instance_00436824, id, text, 1024) < 1) copy_text(text, error_text_00436843);
    if (LoadStringA(instance_00436824, 2, caption, 1024) < 1) copy_text(text, error_caption_00436844);
    MessageBoxA(parent, text, caption, 0x10);
}

// config.exe 00401B50..00401BDD.
__declspec(noinline) void __cdecl notice_00401b50(UINT id, HWND parent) {
    char text[1024];
    char caption[1024];
    if (LoadStringA(instance_00436824, id, text, 1024) < 1) copy_text(text, notice_text_00436845);
    if (LoadStringA(instance_00436824, 17, caption, 1024) < 1) copy_text(text, notice_caption_00436846);
    MessageBoxA(parent, text, caption, 0x40);
}

// config.exe 00401BE0..00401C5A. The native signed shifts follow wrapping sums.
__declspec(noinline) void __cdecl center_window_00401be0(HWND window) {
    HWND parent = GetParent(window);
    if (parent == nullptr) parent = GetDesktopWindow();
    RECT parent_rect;
    RECT window_rect;
    GetWindowRect(parent, &parent_rect);
    GetWindowRect(window, &window_rect);
    const auto center_x = static_cast<std::int32_t>(static_cast<std::uint32_t>(parent_rect.left) + static_cast<std::uint32_t>(parent_rect.right)) >> 1;
    const auto center_y = static_cast<std::int32_t>(static_cast<std::uint32_t>(parent_rect.top) + static_cast<std::uint32_t>(parent_rect.bottom)) >> 1;
    const auto half_width = static_cast<std::int32_t>(static_cast<std::uint32_t>(window_rect.right) - static_cast<std::uint32_t>(window_rect.left)) >> 1;
    const auto half_height = static_cast<std::int32_t>(static_cast<std::uint32_t>(window_rect.bottom) - static_cast<std::uint32_t>(window_rect.top)) >> 1;
    const auto x = static_cast<std::int32_t>(static_cast<std::uint32_t>(center_x) - static_cast<std::uint32_t>(half_width));
    const auto y = static_cast<std::int32_t>(static_cast<std::uint32_t>(center_y) - static_cast<std::uint32_t>(half_height));
    SetWindowPos(window, nullptr, x, y, 0, 0, 5);
}

namespace {
constexpr int kControlEnableXeGTAO = 1040;
constexpr int kControlEnableRealtimeReflections = 1041;
constexpr int kControlEnableVolumetricSmoke = 1042;
constexpr int kControlEnableSmaaT2x = 1043;

std::int32_t enable_xegtao_option = 1;
std::int32_t enable_realtime_reflections_option = 1;
std::int32_t enable_volumetric_smoke_option = 1;
std::int32_t enable_smaa_t2x_option = 1;

void sync_modern_gfx_checkboxes(HWND dialog) {
    if (const HWND cb = GetDlgItem(dialog, kControlEnableXeGTAO)) {
        SendMessageA(cb, BM_SETCHECK, enable_xegtao_option != 0 ? BST_CHECKED : BST_UNCHECKED, 0);
    }
    if (const HWND cb = GetDlgItem(dialog, kControlEnableRealtimeReflections)) {
        SendMessageA(cb, BM_SETCHECK, enable_realtime_reflections_option != 0 ? BST_CHECKED : BST_UNCHECKED, 0);
    }
    if (const HWND cb = GetDlgItem(dialog, kControlEnableVolumetricSmoke)) {
        SendMessageA(cb, BM_SETCHECK, enable_volumetric_smoke_option != 0 ? BST_CHECKED : BST_UNCHECKED, 0);
    }
    if (const HWND cb = GetDlgItem(dialog, kControlEnableSmaaT2x)) {
        SendMessageA(cb, BM_SETCHECK, enable_smaa_t2x_option != 0 ? BST_CHECKED : BST_UNCHECKED, 0);
    }
}
} // namespace

// config.exe 00401C60..00401D96. This is the caller's envelope, not a class size.
__declspec(noinline) std::uint8_t __cdecl load_options_00401c60() {
    alignas(4) std::uint8_t profile[0x110];
    profile_open_iat_0042f28c(profile, profile_text_0043217c);
    profile_get_integer_iat_0042f290(profile, profile_text_00432190,
        profile_text_00432184, const_cast<std::int32_t*>(&board_index_004320f4), board_index_004320f4);
    profile_get_integer_iat_0042f290(profile, profile_text_004321ac,
        profile_text_0043219c, const_cast<std::int32_t*>(&desktop_depth_004320f8), desktop_depth_004320f8);
    profile_get_integer_iat_0042f290(profile, profile_text_004321c4,
        profile_text_004321b8, const_cast<std::int32_t*>(&fullscreen_004320fc), fullscreen_004320fc);
    profile_get_integer_iat_0042f290(profile, profile_text_004321e0,
        profile_text_004321d0, const_cast<std::int32_t*>(&software_cursor_00436834), software_cursor_00436834);
    profile_get_integer_iat_0042f290(profile, profile_text_004321f8,
        profile_text_004321ec, const_cast<std::int32_t*>(&window_width_00432100), window_width_00432100);
    profile_get_integer_iat_0042f290(profile, profile_text_00432214,
        profile_text_00432204, const_cast<std::int32_t*>(&window_height_00432104), window_height_00432104);
    profile_get_integer_iat_0042f290(profile, profile_text_0043222c,
        profile_text_00432220, const_cast<std::int32_t*>(&window_depth_00432108), window_depth_00432108);
    profile_get_integer_iat_0042f290(profile, profile_text_00432190,
        "enableXeGTAO", &enable_xegtao_option, enable_xegtao_option);
    profile_get_integer_iat_0042f290(profile, profile_text_00432190,
        "enableRealtimeReflections", &enable_realtime_reflections_option, enable_realtime_reflections_option);
    profile_get_integer_iat_0042f290(profile, profile_text_00432190,
        "enableVolumetricSmoke", &enable_volumetric_smoke_option, enable_volumetric_smoke_option);
    profile_get_integer_iat_0042f290(profile, profile_text_00432190,
        "enableSmaaT2x", &enable_smaa_t2x_option, enable_smaa_t2x_option);
    profile_get_text_iat_0042f294(profile, profile_text_00432248,
        profile_text_00432238, renderer_name_00436720, renderer_initial_00436847, 260);
    char* separator = find_separator_00424ca0(renderer_name_00436720, profile_text_00432254);
    if (separator != nullptr) *separator = '\0';
    profile_destroy_iat_0042f298(profile);
    return 1;
}

// config.exe 00401DA0..00401FB5. Each failed write destroys the same envelope.
__declspec(noinline) std::uint8_t __cdecl save_options_00401da0() {
    alignas(4) std::uint8_t profile[0x110];
    profile_open_iat_0042f28c(profile, profile_text_00432258);
    if (profile_set_integer_iat_0042f280(profile, profile_text_00432270,
        profile_text_00432260, desktop_depth_004320f8, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_0043228c,
        profile_text_0043227c, software_cursor_00436834, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_004322a4,
        profile_text_00432298, window_depth_00432108, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_004322c0,
        profile_text_004322b0, window_height_00432104, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_004322d8,
        profile_text_004322cc, window_width_00432100, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_004322f4,
        profile_text_004322e4, window_top_left_y_0043683c, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_00432310,
        profile_text_00432300, window_top_left_x_00436838, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_00432328,
        profile_text_0043231c, fullscreen_004320fc, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_00432340,
        profile_text_00432334, board_index_004320f4, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_00432270,
        "enableXeGTAO", enable_xegtao_option != 0 ? 1 : 0, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_00432270,
        "enableRealtimeReflections", enable_realtime_reflections_option != 0 ? 1 : 0, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_00432270,
        "enableVolumetricSmoke", enable_volumetric_smoke_option != 0 ? 1 : 0, false) != 1) goto failed;
    if (profile_set_integer_iat_0042f280(profile, profile_text_00432270,
        "enableSmaaT2x", enable_smaa_t2x_option != 0 ? 1 : 0, false) != 1) goto failed;
    if (profile_set_text_iat_0042f284(profile, profile_text_0043235c,
        profile_text_0043234c, renderer_name_00436720, false) != 1) goto failed;
    {
        const std::uint8_t saved = profile_save_iat_0042f288(profile, nullptr) == 1 ? 1 : 0;
        profile_destroy_iat_0042f298(profile);
        return saved;
    }
failed:
    profile_destroy_iat_0042f298(profile);
    return 0;
}

// config.exe 00424CA0..00424CD9.
__declspec(noinline) char* __cdecl find_separator_00424ca0(char* input, const char* delimiters) {
    std::uint32_t bits[8] = {};
    const volatile char* cursor = delimiters;
    for (auto value = static_cast<std::uint8_t>(*cursor); value != 0;
        value = static_cast<std::uint8_t>(*++cursor)) {
        bits[value >> 5] |= std::uint32_t{1} << (value & 31);
    }
    for (;;) {
        const auto value = static_cast<std::uint8_t>(*static_cast<volatile char*>(input));
        if (value == 0) return nullptr;
        if ((bits[value >> 5] & (std::uint32_t{1} << (value & 31))) != 0) return input;
        ++input;
    }
}

// config.exe 00401FC0..00401FF7.
__declspec(noinline) void __cdecl disable_screen_saver_00401fc0() {
    screen_saver_disabled_0043682c = 0;
    BOOL active;
    SystemParametersInfoA(0x10, 0, &active, 0);
    if (active != 0) {
        screen_saver_disabled_0043682c = 1;
        SystemParametersInfoA(0x11, 0, nullptr, 2);
    }
}

// config.exe 00402000..00402017.
__declspec(noinline) void __cdecl restore_screen_saver_00402000() {
    if (screen_saver_disabled_0043682c != 0) SystemParametersInfoA(0x11, 1, nullptr, 2);
}

// config.exe 00402970..00402AE5. All four native dialog words retain RET10h.
__declspec(noinline) INT_PTR CALLBACK dialog_proc_00402970(HWND dialog, UINT message, WPARAM command, LPARAM) {
    if (message == WM_DESTROY) {
        destroy_dialog_004039f0(dialog);
        return FALSE;
    }
    if (message == WM_INITDIALOG) {
        if (initialize_dialog_00402e70(dialog) == 0) EndDialog(dialog, 2);
        return TRUE;
    }
    if (message != WM_COMMAND) return FALSE;
    const auto control = LOWORD(command);
    if (control == 1015 || control == IDCANCEL) {
        if (ask_00401a20(4, dialog) != 0) EndDialog(dialog, 1);
        return TRUE;
    }
    if (control == 1013) {
        EndDialog(dialog, 2);
        return TRUE;
    }
    if (control == IDHELP) {
        WinHelpA(dialog, help_file_00432380, 11, 0);
        return TRUE;
    }
    if (control == 1014) {
        if (finish_dialog_00403a40(dialog) != 0) EndDialog(dialog, 3);
        return TRUE;
    }
    if (control == 1030) {
        if (HIWORD(command) == 1) change_renderer_00402af0(dialog);
        return TRUE;
    }
    if (control == 1031) {
        if (HIWORD(command) == 1) change_adapter_00402b70(dialog);
        return TRUE;
    }
    if (control == 1032) {
        if (HIWORD(command) == 1) change_mode_00402bd0(dialog);
        return TRUE;
    }
    if (control == kControlEnableXeGTAO ||
        control == kControlEnableRealtimeReflections ||
        control == kControlEnableVolumetricSmoke ||
        control == kControlEnableSmaaT2x) {
        if (HIWORD(command) == BN_CLICKED) {
            if (const HWND cb = GetDlgItem(dialog, control)) {
                const std::int32_t checked = SendMessageA(cb, BM_GETCHECK, 0, 0) == BST_CHECKED ? 1 : 0;
                if (control == kControlEnableXeGTAO) enable_xegtao_option = checked;
                else if (control == kControlEnableRealtimeReflections) enable_realtime_reflections_option = checked;
                else if (control == kControlEnableVolumetricSmoke) enable_volumetric_smoke_option = checked;
                else if (control == kControlEnableSmaaT2x) enable_smaa_t2x_option = checked;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// config.exe 00401900..004019AE.
__declspec(noinline) LRESULT CALLBACK window_proc_00401900(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message != WM_PAINT) return DefWindowProcA(window, message, wparam, lparam);
    RECT update;
    if (GetUpdateRect(window, &update, FALSE) != 0) {
        PAINTSTRUCT paint;
        BeginPaint(window, &paint);
        EndPaint(window, &paint);
        RECT client;
        GetClientRect(window, &client);
        void* const bitmap = copyright_bitmap_00436830;
        if (bitmap != nullptr) {
            const auto dx = static_cast<std::int32_t>(static_cast<std::uint32_t>(client.right) - static_cast<std::uint32_t>(client.left) - 640u) >> 1;
            const auto dy = static_cast<std::int32_t>(static_cast<std::uint32_t>(client.bottom) - static_cast<std::uint32_t>(client.top) - 480u) >> 1;
            const auto x = static_cast<std::int32_t>(static_cast<std::uint32_t>(dx) + static_cast<std::uint32_t>(client.left));
            const auto y = static_cast<std::int32_t>(static_cast<std::uint32_t>(dy) + static_cast<std::uint32_t>(client.top));
            draw_copyright_bitmap_00403d10(bitmap, nullptr, x, y, 640, 480);
        }
    }
    return 0;
}

// config.exe 00402AF0..00402B0B.
__declspec(noinline) void __cdecl change_renderer_00402af0(HWND dialog) {
    clear_adapter_choices_00402b10(dialog);
    clear_mode_choices_00402b40(dialog);
    update_adapters_00403360(dialog);
}

// config.exe 00402B70..00402BCE.
__declspec(noinline) std::uint8_t __cdecl change_adapter_00402b70(HWND dialog) {
    const HWND combo = GetDlgItem(dialog, 1031);
    if (combo == nullptr) return 0;
    const auto selection = SendMessageA(combo, 0x147, 0, 0);
    if (selection == -1) return 0;
    selected_adapter_00436c50 = static_cast<std::uint32_t>(SendMessageA(combo, 0x150, selection, 0));
    clear_mode_choices_00402b40(dialog);
    return update_modes_004035f0(dialog);
}

// config.exe 00402BD0..00402D94.
__declspec(noinline) void __cdecl change_mode_00402bd0(HWND volatile dialog) {
    char mode[64];
    copy_text(mode, mode_initial_00436c5c);
    HWND control = GetDlgItem(dialog, 1032);
    if (control == nullptr) return;
    const auto selection = SendMessageA(control, 0x147, 0, 0);
    if (selection == -1) return;
    SendMessageA(control, 0x148, selection, reinterpret_cast<LPARAM>(mode));
    if (static_cast<std::uint8_t>(parse_mode_00402da0(mode)) == 0) return;
    HDC dc = GetDC(window_00436828);
    const auto depth = GetDeviceCaps(dc, 12);
    ReleaseDC(window_00436828, dc);
    RECT desktop;
    GetWindowRect(GetDesktopWindow(), &desktop);
    std::uint8_t windowed = adapter_windowed_00436c54;
    if (depth != window_depth_00432108) windowed = 0;
    if (renderer_windowed_0043237c == 0) windowed = 0;
    const auto width = static_cast<std::int32_t>(static_cast<std::uint32_t>(desktop.right) - static_cast<std::uint32_t>(desktop.left));
    const auto height = static_cast<std::int32_t>(static_cast<std::uint32_t>(desktop.bottom) - static_cast<std::uint32_t>(desktop.top));
    if (window_width_00432100 > width || window_height_00432104 > height) windowed = 0;
    control = GetDlgItem(dialog, 1033);
    if (control == nullptr) return;
    if (windowed == 0) {
        SendMessageA(control, 0xf1, renderer_windowed_0043237c == 0 ? 1 : 0, 0);
        EnableWindow(control, FALSE);
    } else if (IsWindowEnabled(control) == FALSE) {
        EnableWindow(control, TRUE);
        SendMessageA(control, 0xf1, fullscreen_004320fc == 0 ? 1 : 0, 0);
    }
    control = GetDlgItem(dialog, 1019);
    if (control == nullptr) return;
    if (renderer_windowed_0043237c == 0) {
        SendMessageA(control, 0xf1, 0, 0);
        EnableWindow(control, FALSE);
    } else if (adapter_windowed_00436c54 != 0) {
        if (IsWindowEnabled(control) == FALSE) {
            EnableWindow(control, TRUE);
            SendMessageA(control, 0xf1, software_cursor_00436834 != 0 ? 1 : 0, 0);
        }
    } else {
        SendMessageA(control, 0xf1, 1, 0);
        EnableWindow(control, FALSE);
    }
}

// config.exe 00402E70..00402EBA.
__declspec(noinline) std::uint8_t __cdecl initialize_dialog_00402e70(HWND dialog) {
    configure_dialog_controls_00403230(dialog);
    sync_modern_gfx_checkboxes(dialog);
    renderer_count_00436c48 = 0;
    adapter_count_00436c4c = 0;
    adapter_windowed_00436c54 = 0;
    renderer_windowed_0043237c = 1;
    center_window_00401be0(dialog);
    populate_renderers_00402ec0(dialog);
    if (renderer_count_00436c48 < 1) return 0;
    return update_adapters_00403360(dialog);
}

// config.exe 004039F0..004039FF. The caller's extra dialog word is unused.
__declspec(noinline) void __cdecl destroy_dialog_004039f0(HWND) {
    release_dialog_renderers_00403a00();
    renderer_count_00436c48 = 0;
}

// config.exe 00403A40..00403BC4. Its native caller observes only AL.
__declspec(noinline) std::uint8_t __cdecl finish_dialog_00403a40(HWND dialog) {
    HWND control = GetDlgItem(dialog, 1030);
    if (control == nullptr) return 0;
    auto selection = SendMessageA(control, 0x147, 0, 0);
    if (selection == -1) return 0;
    const auto data = SendMessageA(control, 0x150, selection, 0);
    if (data == -1 || data == 0) return 0;
    const auto* name = reinterpret_cast<const char*>(data);
    if (text_length(name) < 1u) return 0;
    if (text_length(name) > 255u) return 0;
    copy_text(renderer_name_00436720, name);
    control = GetDlgItem(dialog, 1031);
    if (control == nullptr) return 0;
    selection = SendMessageA(control, 0x147, 0, 0);
    if (selection == -1) return 0;
    board_index_004320f4 = SendMessageA(control, 0x150, selection, 0);
    char mode[256];
    copy_text(mode, accepted_mode_initial_00436c5d);
    control = GetDlgItem(dialog, 1033);
    if (control == nullptr) return 0;
    fullscreen_004320fc = SendMessageA(control, 0xf0, 0, 0) != 1 ? 1 : 0;
    control = GetDlgItem(dialog, 1019);
    if (control == nullptr) return 0;
    software_cursor_00436834 = SendMessageA(control, 0xf0, 0, 0) == 1 ? 1 : 0;
    if (const HWND cb = GetDlgItem(dialog, kControlEnableXeGTAO)) {
        enable_xegtao_option = SendMessageA(cb, BM_GETCHECK, 0, 0) == BST_CHECKED ? 1 : 0;
    }
    if (const HWND cb = GetDlgItem(dialog, kControlEnableRealtimeReflections)) {
        enable_realtime_reflections_option = SendMessageA(cb, BM_GETCHECK, 0, 0) == BST_CHECKED ? 1 : 0;
    }
    if (const HWND cb = GetDlgItem(dialog, kControlEnableVolumetricSmoke)) {
        enable_volumetric_smoke_option = SendMessageA(cb, BM_GETCHECK, 0, 0) == BST_CHECKED ? 1 : 0;
    }
    if (const HWND cb = GetDlgItem(dialog, kControlEnableSmaaT2x)) {
        enable_smaa_t2x_option = SendMessageA(cb, BM_GETCHECK, 0, 0) == BST_CHECKED ? 1 : 0;
    }
    control = GetDlgItem(dialog, 1032);
    if (control == nullptr) return 0;
    selection = SendMessageA(control, 0x147, 0, 0);
    if (selection == -1) return 0;
    SendMessageA(control, 0x148, selection, reinterpret_cast<LPARAM>(mode));
    return static_cast<std::uint8_t>(parse_mode_00402da0(mode));
}

// config.exe 00424AC6..00424AEC. The public words are read after the lock.
__declspec(noinline) char* __cdecl current_directory_00424ac6(char* volatile output, std::uint32_t volatile capacity) {
    crt_lock_00426128(12);
    const auto bytes = capacity;
    char* const destination = output;
    char* const result = drive_directory_00424aed(0, destination, bytes);
    crt_unlock_00426189(12);
    return result;
}

// config.exe 00424BF9..00424C9C. Keep the native thread's continuation cell.
__declspec(noinline) char* __cdecl tokenize_command_00424bf9(char* volatile input, const char* volatile delimiters) {
    const auto* delimiter = reinterpret_cast<const volatile std::uint8_t*>(delimiters);
    auto* thread = crt_thread_data_0042637c();
    delimiters = reinterpret_cast<const char*>(thread);
    std::uint8_t map[32] = {};
    std::uint8_t character;
    do {
        character = *delimiter++;
        map[character >> 3] |= static_cast<std::uint8_t>(1u << (character & 7u));
    } while (character != 0);
    char* cursor = input;
    if (cursor == nullptr) cursor = *reinterpret_cast<char* volatile*>(thread + 0x18);
    for (;;) {
        character = *reinterpret_cast<volatile std::uint8_t*>(cursor);
        if ((map[character >> 3] & (1u << (character & 7u))) == 0 || character == 0) break;
        ++cursor;
    }
    char* const begin = cursor;
    for (;;) {
        character = *reinterpret_cast<volatile std::uint8_t*>(cursor);
        if (character == 0) break;
        if ((map[character >> 3] & (1u << (character & 7u))) != 0) {
            *reinterpret_cast<volatile std::uint8_t*>(cursor) = 0;
            ++cursor;
            break;
        }
        ++cursor;
    }
    thread = reinterpret_cast<std::uint8_t*>(const_cast<char*>(delimiters));
    *reinterpret_cast<char* volatile*>(thread + 0x18) = cursor;
    return begin != cursor ? begin : nullptr;
}

// config.exe 00402B10..00402B39.
__declspec(noinline) std::uint32_t __cdecl clear_adapter_choices_00402b10(HWND dialog) {
    const HWND combo = GetDlgItem(dialog, 1031);
    if (combo == nullptr) return 0;
    const auto result = static_cast<std::uint32_t>(SendMessageA(combo, 0x14b, 0, 0));
    return (result & 0xffffff00u) | 1u;
}

// config.exe 00402B40..00402B69.
__declspec(noinline) std::uint32_t __cdecl clear_mode_choices_00402b40(HWND dialog) {
    const HWND combo = GetDlgItem(dialog, 1032);
    if (combo == nullptr) return 0;
    const auto result = static_cast<std::uint32_t>(SendMessageA(combo, 0x14b, 0, 0));
    return (result & 0xffffff00u) | 1u;
}

// config.exe 00402DA0..00402E62.
__declspec(noinline) std::uint32_t __cdecl parse_mode_00402da0(char* text) {
    if (text == nullptr) return 0;
    char* token = tokenize_command_00424bf9(text, width_delimiters_0043238c);
    const auto width = token != nullptr ? parse_integer_00424cda(token) : window_width_00432100;
    token = tokenize_command_00424bf9(nullptr, height_delimiters_00432390);
    const auto height = token != nullptr ? parse_integer_00424cda(token) : window_height_00432104;
    token = tokenize_command_00424bf9(nullptr, depth_delimiters_00432394);
    const auto depth = token != nullptr ? parse_integer_00424cda(token) : window_depth_00432108;
    const auto high = static_cast<std::uint32_t>(depth) & 0xffffff00u;
    if (width < 320 || width > 16384 || height < 200 || height > 16384 || depth < 8 || depth > 256) return high;
    window_width_00432100 = width;
    window_height_00432104 = height;
    window_depth_00432108 = depth;
    return high | 1u;
}

// config.exe 00402EC0..00403024.
__declspec(noinline) void __cdecl populate_renderers_00402ec0(HWND dialog) {
    bool selected = false;
    renderer_count_00436c48 = 0;
    const HWND combo = GetDlgItem(dialog, 1030);
    if (combo == nullptr) return;
    SendMessageA(combo, 0x14b, 0, 0);
    WIN32_FIND_DATAA found;
    HANDLE const search = FindFirstFileA(renderer_pattern_00432398, &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            char description[256];
            if (describe_renderer_00403030(found.cFileName, description) != 0) {
                const auto index = SendMessageA(combo, 0x143, 0, reinterpret_cast<LPARAM>(description));
                if (index >= 0) {
                    char* const name = allocate_name_00401020(
                        reinterpret_cast<void*>(text_length(found.cFileName) + 1u));
                    if (name != nullptr) {
                        copy_text(name, found.cFileName);
                        SendMessageA(combo, 0x151, static_cast<WPARAM>(index), reinterpret_cast<LPARAM>(name));
                        const auto count = static_cast<std::uint32_t>(renderer_count_00436c48);
                        renderer_names_00436848[count] = name;
                        renderer_count_00436c48 = static_cast<std::int32_t>(count + 1u);
                        if (compare_names_0042ded0(renderer_name_00436720, found.cFileName) == 0) {
                            SendMessageA(combo, 0x14e, static_cast<WPARAM>(index), 0);
                            selected = true;
                        }
                    }
                }
            }
        } while (FindNextFileA(search, &found) != 0 && renderer_count_00436c48 < 254);
        FindClose(search);
        if (selected) return;
    }
    SendMessageA(combo, 0x14e, 0, 0);
}

// config.exe 00403230..004032EE.
__declspec(noinline) std::uint32_t __cdecl configure_dialog_controls_00403230(HWND dialog) {
    HWND const tooltip = CreateWindowExA(8, tooltip_class_00432424, nullptr, 0x80000003,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, dialog, nullptr, instance_00436824, nullptr);
    tooltip_window_00436c58 = tooltip;
    SetWindowPos(tooltip, HWND_TOPMOST, 0, 0, 0, 0, 0x13);
    attach_tooltip_004032f0(dialog, 1030, 22);
    attach_tooltip_004032f0(dialog, 1031, 23);
    attach_tooltip_004032f0(dialog, 1032, 24);
    attach_tooltip_004032f0(dialog, 1033, 25);
    attach_tooltip_004032f0(dialog, 1019, 26);
    attach_tooltip_004032f0(dialog, kControlEnableXeGTAO, 31);
    attach_tooltip_004032f0(dialog, kControlEnableRealtimeReflections, 32);
    attach_tooltip_004032f0(dialog, kControlEnableVolumetricSmoke, 33);
    attach_tooltip_004032f0(dialog, kControlEnableSmaaT2x, 34);
    attach_tooltip_004032f0(dialog, 1015, 27);
    attach_tooltip_004032f0(dialog, 9, 28);
    return (attach_tooltip_004032f0(dialog, 1014, 29) & 0xffffff00u) | 1u;
}

// config.exe 00403360..00403499. Its public window word becomes the interface output.
__declspec(noinline) std::uint8_t __cdecl update_adapters_00403360(void* volatile dialog) {
    const HWND window = static_cast<HWND>(dialog);
    bool loaded = false;
    std::uint8_t result = 0;
    if (renderer_state_00432378 < 0) {
        const HWND combo = GetDlgItem(window, 1030);
        if (combo == nullptr) return 0;
        const auto selection = SendMessageA(combo, 0x147, 0, 0);
        if (selection == -1) return 0;
        const auto data = SendMessageA(combo, 0x150, static_cast<WPARAM>(selection), 0);
        if (data == -1 || data == 0) return 0;
        if (load_renderer_00403f80(reinterpret_cast<const char*>(data)) != 0) {
            renderer_state_00432378 = 1;
            loaded = true;
        } else {
            error_00401ac0(7, window);
            if (renderer_state_00432378 < 0) return 0;
        }
    }
    dialog = nullptr;
    if (board_factory_00404380(&dialog) == 0) {
        error_00401ac0(10, window);
    } else {
        void* factory = dialog;
        const auto* table = table_of(factory);
        using Count = std::uint32_t(__thiscall*)(void*);
        if (reinterpret_cast<Count>(table[2])(factory) == 0) {
            error_00401ac0(11, window);
            factory = dialog;
        } else if (populate_adapters_004034a0(window, dialog) == 0) {
            factory = dialog;
        } else {
            factory = dialog;
            table = table_of(factory);
            const auto count = reinterpret_cast<Count>(table[2])(factory);
            factory = dialog;
            adapter_count_00436c4c = count;
            result = 1;
        }
        table = table_of(factory);
        reinterpret_cast<void(__thiscall*)(void*)>(table[1])(factory);
    }
    update_modes_004035f0(window);
    if (loaded) {
        unload_renderer_00404240();
        renderer_state_00432378 = -1;
    }
    return result;
}

// config.exe 004035F0..0040377C. The interface query reuses the public word.
__declspec(noinline) std::uint8_t __cdecl update_modes_004035f0(void* volatile dialog) {
    const HWND window = static_cast<HWND>(dialog);
    bool loaded = false;
    std::uint8_t result = 0;
    if (renderer_state_00432378 < 0) {
        const HWND combo = GetDlgItem(window, 1030);
        if (combo == nullptr) return 0;
        const auto selection = SendMessageA(combo, 0x147, 0, 0);
        if (selection == -1) return 0;
        const auto data = SendMessageA(combo, 0x150, static_cast<WPARAM>(selection), 0);
        if (data == -1 || data == 0) return 0;
        if (load_renderer_00403f80(reinterpret_cast<const char*>(data)) == 0) {
            error_00401ac0(7, window);
        } else {
            renderer_state_00432378 = 1;
            loaded = true;
        }
    }
    const HWND checkbox = GetDlgItem(window, 1033);
    if (checkbox == nullptr) return 0;
    SendMessageA(checkbox, 0xf1, fullscreen_004320fc == 0 ? 1 : 0, 0);
    if (const HWND sw_cursor = GetDlgItem(window, 1019)) {
        SendMessageA(sw_cursor, 0xf1, software_cursor_00436834 != 0 ? 1 : 0, 0);
    }
    sync_modern_gfx_checkboxes(window);
    if (renderer_state_00432378 < 0) return 0;
    const auto depth = window_depth_00432108;
    const auto height = window_height_00432104;
    const auto width = window_width_00432100;
    const auto adapter = static_cast<std::int32_t>(selected_adapter_00436c50);
    if (begin_renderer_00403ff0(0, 1, adapter, width, height, depth, 0) != 0) {
        dialog = nullptr;
        if (surface_factory_004043a0(&dialog, 0) == 0) {
            error_00401ac0(12, window);
        } else {
            using Flag = std::uint8_t(__thiscall*)(void*);
            using Count = std::uint32_t(__thiscall*)(void*);
            void* factory = dialog;
            auto* table = table_of(factory);
            const auto adapter_windowed = reinterpret_cast<Flag>(table[0x14 / 4])(factory);
            factory = dialog;
            table = table_of(factory);
            const auto renderer_windowed = reinterpret_cast<Flag>(table[0x18 / 4])(factory);
            factory = dialog;
            // D3D9 removed D3DCAPS2_CANRENDERWINDOWED (always 0 in D3DCAPS9::Caps2)
            // because all D3D9 hardware devices support windowed rendering and OS cursors.
            adapter_windowed_00436c54 = (adapter_windowed != 0 || renderer_windowed != 0) ? 1 : 0;
            renderer_windowed_0043237c = renderer_windowed;
            table = table_of(factory);
            if (reinterpret_cast<Count>(table[2])(factory) == 0) {
                error_00401ac0(13, window);
            } else if (populate_modes_00403780(window, dialog) != 0) {
                result = 1;
            }
        }
        end_renderer_004041e0();
    }
    if (loaded) {
        unload_renderer_00404240();
        renderer_state_00432378 = -1;
    }
    return result;
}

// config.exe 00403A00..00403A32. Reload the count before clearing each freed cell.
__declspec(noinline) void __cdecl release_dialog_renderers_00403a00() {
    auto limit = renderer_count_00436c48;
    std::uint32_t index = 0;
    if (limit > 0) {
        do {
            free_name_00401000(renderer_names_00436848[index]);
            limit = renderer_count_00436c48;
            renderer_names_00436848[index] = nullptr;
            ++index;
        } while (static_cast<std::int32_t>(index) < limit);
    }
}

// config.exe 00403D10..00403D98. ECX is the receiver and four words remain public.
__declspec(noinline) void __fastcall draw_copyright_bitmap_00403d10(void* bitmap, void*, std::int32_t volatile x,
    std::int32_t volatile y, std::int32_t volatile width, std::int32_t volatile height) {
    HDC const destination = GetDC(field<HWND>(bitmap, 4));
    const auto requested_width = width;
    const auto requested_height = height;
    const auto image_width = field<std::int32_t>(bitmap, 0x1c);
    std::int32_t image_height;
    BOOL result;
    if (requested_width == image_width && requested_height == (image_height = field<std::int32_t>(bitmap, 0x20))) {
        HDC const source = field<HDC>(bitmap, 8);
        const auto left = x;
        const auto top = y;
        result = BitBlt(destination, left, top, image_width, image_height, source, 0, 0, 0xcc0020);
    } else {
        image_height = field<std::int32_t>(bitmap, 0x20);
        const auto top = y;
        HDC const source = field<HDC>(bitmap, 8);
        const auto left = x;
        result = StretchBlt(destination, left, top, requested_width, requested_height, source, 0, 0,
            image_width, image_height, 0xcc0020);
    }
    if (result == FALSE) GetLastError();
    ReleaseDC(field<HWND>(bitmap, 4), destination);
}

// config.exe 00402200..00402289. Capture width and depth after the first count query.
__declspec(noinline) void* __cdecl find_test_image_00402200(std::int32_t volatile width,
    std::int32_t volatile height, std::int32_t volatile depth) {
    void* volatile factory;
    if (surface_factory_004043a0(&factory, 0) != 1) return nullptr;
    using Count = std::uint32_t(__thiscall*)(void*);
    using Item = void*(__thiscall*)(void*, std::uint32_t);
    using Dimension = std::int32_t(__thiscall*)(void*);
    void* current = factory;
    const auto* table = table_of(current);
    if (reinterpret_cast<Count>(table[2])(current) == 0) return nullptr;
    const auto wanted_depth = depth;
    const auto wanted_width = width;
    std::uint32_t index = 0;
    do {
        current = factory;
        table = table_of(current);
        void* const image = reinterpret_cast<Item>(table[3])(current, index);
        table = table_of(image);
        if (reinterpret_cast<Dimension>(table[0])(image) == wanted_width) {
            table = table_of(image);
            const auto image_height = reinterpret_cast<Dimension>(table[1])(image);
            if (image_height == height) {
                table = table_of(image);
                if (reinterpret_cast<Dimension>(table[2])(image) == wanted_depth && accept_test_image_00404400(image) == 1) return image;
            }
        }
        current = factory;
        ++index;
        table = table_of(current);
    } while (index < reinterpret_cast<Count>(table[2])(current));
    return nullptr;
}

// config.exe 00402020..004021F6.
__declspec(noinline) std::uint8_t __cdecl test_renderer_00402020() {
    std::uint8_t passed = 0;
    std::uint32_t samples = 4000;
    renderer_rejected_00436840 = 0;
    if (load_renderer_00403f80(renderer_name_00436720) == 0) {
        error_00401ac0(7, window_00436828);
        return 0;
    }
    HDC const dc = GetDC(window_00436828);
    desktop_depth_004320f8 = GetDeviceCaps(dc, 12);
    ReleaseDC(window_00436828, dc);
    const auto depth = window_depth_00432108;
    const auto height = window_height_00432104;
    const auto width = window_width_00432100;
    const auto board = board_index_004320f4;
    const auto flags = (static_cast<std::uint32_t>(height) & 0xffffff00u) | (fullscreen_004320fc != 0 ? 1u : 0u);
    if (begin_renderer_00403ff0(1, flags, board, width, height, depth, 0) == 0) {
        error_00401ac0(8, window_00436828);
    } else {
        void* volatile factory;
        if (surface_factory_004043a0(&factory, 1) == 1 && factory != nullptr) {
            void* const current = factory;
            const auto* table = table_of(current);
            const auto adapter_windowed = reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(table[0x14 / 4])(current);
            const auto renderer_windowed = reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(table[0x18 / 4])(current);
            if (adapter_windowed == 0 && renderer_windowed == 0) {
                UINT error = 0;
                if (fullscreen_004320fc == 0) error = 20;
                else if (software_cursor_00436834 == 0) error = 21;
                if (error != 0) {
                    end_renderer_004041e0();
                    unload_renderer_00404240();
                    renderer_rejected_00436840 = 1;
                    error_00401ac0(error, window_00436828);
                    return 0;
                }
            }
        }
        const auto viewport_height = window_height_00432104;
        const auto viewport_width = window_width_00432100;
        viewport_004051c0(0, 0, viewport_width, viewport_height);
        const auto image_depth = window_depth_00432108;
        const auto image_height = window_height_00432104;
        const auto image_width = window_width_00432100;
        void* const image = find_test_image_00402200(image_width, image_height, image_depth);
        if (image == nullptr) {
            error_00401ac0(8, window_00436828);
            end_renderer_004041e0();
        } else {
            clear_renderer_004042a0(0, 0);
            begin_test_00404ec0();
            draw_test_00404ed0(image, 0);
            passed = 1;
            samples = finish_test_00404ef0();
            end_renderer_004041e0();
        }
    }
    unload_renderer_00404240();
    if (passed != 0 && samples < 4000) error_00401ac0(30, window_00436828);
    return passed;
}
} // namespace nr2003::menus::config

// config.exe 004012C0..00401839. This is the application body, not a new CRT entry.
__declspec(noinline) int WINAPI WinMain(HINSTANCE volatile instance, HINSTANCE, LPSTR, int) {
    using namespace nr2003::menus::config;
    instance_00436824 = instance;
    const char* command = GetCommandLineA();
    char copied_command[524];
    char command_line[520];
    char* executable = nullptr;
    bool saved = false;
    if (command != nullptr && text_length(command) < 520u) {
        const auto command_len = text_length(command);
        copy_text(copied_command, command);
        const char* program_delimiters = copied_command[0] == '"' ? quoted_delimiters_00432130 : command_delimiters_00432128;
        char* token = tokenize_command_00424bf9(copied_command, program_delimiters);
        const auto consumed = token != nullptr
            ? static_cast<std::size_t>(token - copied_command) + text_length(token) + 1u
            : command_len;
        std::size_t next = consumed;
        while (next < command_len && (command[next] == ' ' || command[next] == '\t')) ++next;
        if (token != nullptr && next < command_len) {
            const char* delimiters = command[next] == '"' ? quoted_delimiters_00432130 : argument_delimiters_00432134;
            executable = tokenize_command_00424bf9(nullptr, delimiters);
            if (executable != nullptr) {
                current_directory_00424ac6(command_line, 260);
                append_word(command_line, command_separator_0043213a);
                append_text(command_line, executable);
                token = tokenize_command_00424bf9(nullptr, next_argument_delimiters_0043213c);
                if (token != nullptr) {
                    append_word(command_line, argument_separator_00432142);
                    append_text(command_line, token);
                }
            }
        }
    }
    HDC dc = GetDC(window_00436828);
    const auto depth = static_cast<std::uint32_t>(GetDeviceCaps(dc, 12));
    ReleaseDC(window_00436828, dc);
    if (depth < 16u) {
        error_00401ac0(9, nullptr);
        return 1;
    }
    INITCOMMONCONTROLSEX controls;
    controls.dwSize = 8;
    controls.dwICC = 8;
    InitCommonControlsEx(&controls);
    disable_screen_saver_00401fc0();
    if (create_window_00401840() == 0) {
        error_00401ac0(6, nullptr);
    } else {
        if (static_cast<int>(::rtsBegin(GetCommandLineA(), const_cast<HWND*>(&window_00436828), false)) == 0) {
            error_00401ac0(5, window_00436828);
        } else if (static_cast<int>(::libfileBegin()) == 0) {
            error_00401ac0(19, window_00436828);
            ::rtsEnd();
        } else {
            load_copyright_bitmap_00402290();
            center_window_00401be0(window_00436828);
            ShowWindow(window_00436828, 1);
            UpdateWindow(window_00436828);
            ShowWindow(window_00436828, 1);
            pump_messages_004019b0();
            current_directory_00424ac6(profile_path_00436618, 259);
            append_word(profile_path_00436618, profile_separator_00432144);
            append_text(profile_path_00436618, profile_name_00432114);
            load_options_00401c60();
            pump_messages_004019b0();
            const auto result = DialogBoxParamA(instance, MAKEINTRESOURCEA(107), window_00436828, dialog_proc_00402970, 0);
            if (result == -1) {
                error_00401ac0(1, window_00436828);
            } else if (result == 2) {
                dialog_result_004320f0 = 2;
            } else if (result == 3) {
                dialog_result_004320f0 = 3;
                if (ask_00401a20(18, window_00436828) != 0) {
                    SetWindowPos(window_00436828, nullptr, 0, 0, 0, 0, 13);
                    bool passed = test_renderer_00402020() != 0;
                    pump_messages_004019b0();
                    ShowWindow(window_00436828, 1);
                    UpdateWindow(window_00436828);
                    ShowWindow(window_00436828, 1);
                    pump_messages_004019b0();
                    SetWindowPos(window_00436828, nullptr, 0, 0, 640, 480, 6);
                    pump_messages_004019b0();
                    center_window_00401be0(window_00436828);
                    pump_messages_004019b0();
                    if (renderer_rejected_00436840 == 0) {
                        if (!passed && ask_00401a20(14, window_00436828) != 0) passed = true;
                        InvalidateRect(nullptr, nullptr, FALSE);
                        pump_messages_004019b0();
                        if (passed) {
                            if (save_options_00401da0() != 0) {
                                saved = true;
                                notice_00401b50(15, window_00436828);
                            } else {
                                error_00401ac0(16, window_00436828);
                            }
                        }
                    }
                }
            }
            void* const bitmap = copyright_bitmap_00436830;
            if (bitmap != nullptr)
                field<StampDeletingFunction const*>(bitmap, 0)[0](bitmap, nullptr, 1);
            copyright_bitmap_00436830 = nullptr;
            ::libfileEnd();
            ::rtsEnd();
        }
        if (window_00436828 != nullptr && IsWindow(window_00436828) != FALSE) DestroyWindow(window_00436828);
    }
    restore_screen_saver_00402000();
    if (executable != nullptr && saved) {
        STARTUPINFOA startup = {};
        PROCESS_INFORMATION process = {};
        startup.cb = sizeof(startup);
        char application[260];
        current_directory_00424ac6(application, 260);
        append_word(application, launch_separator_00432146);
        append_text(application, executable);
        CreateProcessA(application, command_line, nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup, &process);
    }
    InvalidateRect(nullptr, nullptr, FALSE);
    pump_messages_004019b0();
    return 0;
}
#else
} // namespace nr2003::menus::config

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int);

// config.exe 00424E82..00424F7E plus the distinct 00424F7F..00424F89 handler continuation.
// This is the real startup sequence, not a default-CRT or WinMain forwarding entry.
__declspec(noinline) void __cdecl config_process_entry_00424e82() {
    using namespace nr2003::menus::config;
    const auto version = crt_version_iat_0042f118();
    const auto minor = (version >> 8) & 0xffu;
    crt_windows_minor_00446d10 = minor;
    const auto major = version & 0xffu;
    crt_windows_major_00446d0c = major;
    crt_windows_version_00446d08 = (major << 8) + minor;
    crt_windows_build_00446d04 = version >> 16;
    if (initialize_heap_004277c7(1) == 0) crt_startup_error_00424faf(0x1c);
    if (initialize_crt_threads_00426315() == 0) crt_startup_error_00424faf(0x10);

    initialize_descriptors_00427496();
    crt_raw_command_line_00448594 = GetCommandLineA();
    crt_raw_environment_00446cf4 = acquire_environment_00427364();
    initialize_arguments_00427117();
        clone_environment_0042705e();
        initialize_static_objects_0042544d();
        STARTUPINFOA startup;
        startup.dwFlags = 0;
        GetStartupInfoA(&startup);
        auto* const command = command_tail_00427006();
        const auto show = (startup.dwFlags & STARTF_USESHOWWINDOW) != 0
            ? static_cast<int>(startup.wShowWindow) : SW_SHOWDEFAULT;
        const auto instance = GetModuleHandleA(nullptr);
    const auto status = WinMain(instance, nullptr, command, show);
    exit_process_0042547a(static_cast<std::uint32_t>(status));
}

namespace nr2003::menus::config {
// config.exe SHA256 fa403f159bd137fb0dc4ce2d77bae88440c783a08cfd23b0e9f31ecbd20ac0a3.
// Native004278FA writes433B18+8/+4/+C; the original16-byte record starts19930520.
alignas(4) std::uint32_t config_seh_notification_00433b18[4]{0x19930520u, 0, 0, 0};
}
#endif
#endif // NR2003_CONFIG_FLOAT_INITIALIZER_ONLY
