#include "sierraup_text_reference.h"
#include "sierra_integer_storage.h"

#include <cstdint>
#include <cstring>
#include <windows.h>

#undef TEXT

namespace nr2003::runtime::sierraup {
using Callback = void (__cdecl*)();
int __cdecl crt_register_exit_0048c6ea(Callback);
void* __cdecl cpp_allocate_0048c65e(std::uint32_t);
void __cdecl crt_free_0048f17d(void*);
void __cdecl start_app_reference_004024d0();
void __cdecl start_window_reference_00402510();
void __cdecl start_secondary_view_00402550();
void __cdecl start_auxiliary_reference_00402590();
void __cdecl start_guarded_reference_0041a9f0();
void __cdecl start_guarded_reference_0041aa40();
void __cdecl start_guarded_reference_0041aa90();
void __cdecl start_guarded_reference_0041aae0();
void __cdecl start_guarded_reference_0041ab30();
void __cdecl start_guarded_reference_0041ab80();
void __cdecl start_seed_reference_0041b680();
void __cdecl start_guarded_reference_00413ca0();
void __cdecl start_counted_text_00402380();
void __cdecl start_counted_text_0040ee20();
void __cdecl start_counted_text_0042e460();
void __cdecl start_counted_text_00430e80();
void __cdecl start_counted_text_00430fd0();
void __cdecl start_counted_text_00431160();
void __cdecl start_counted_text_00431200();
void __cdecl start_counted_text_004312a0();
void __cdecl start_counted_text_00431340();
void __cdecl start_counted_text_004313e0();
void __cdecl start_counted_text_00431480();
void __cdecl start_counted_text_00431520();
void __cdecl start_counted_text_004315c0();
void __cdecl start_counted_text_00431660();
void __cdecl start_counted_text_00431700();
void __cdecl start_counted_text_004397e0();
void __cdecl start_counted_text_00443400();
void __cdecl start_counted_text_00453330();
void __cdecl start_counted_text_00453480();
void __cdecl start_counted_text_004535d0();
void __cdecl start_counted_text_00453720();
void __cdecl start_counted_text_00453870();
void __cdecl start_counted_text_00459c10();
void __cdecl start_counted_text_0045d9c0();
void __cdecl start_counted_text_0045f9a0();
void __cdecl start_counted_text_004674d0();
void __cdecl start_counted_text_0047daf0();
void __cdecl start_counted_text_0047dc50();
void __cdecl start_counted_text_0047ea10();
void __cdecl start_counted_text_0047eab0();
void __cdecl initialize_startup_tree_00425ae0();
void __cdecl initialize_startup_tree_00425c00();
void __cdecl initialize_startup_tree_00425d20();

struct UpdateTransport;
struct UpdaterContext;
struct StartupKeyState;

UpdateTransport* __fastcall construct_update_transport_00438850(
    void*, void*, std::uint8_t, std::uint8_t, std::uint8_t);
UpdaterContext* __fastcall construct_updater_context_004317a0(UpdaterContext*, void*);
void __fastcall destroy_updater_context_00431e80(UpdaterContext*, void*);
int __cdecl register_key_state_exit_00471e50();

// 004025E0 publishes the worker pointer after the core publishes its own default.
UpdateTransport* update_transport_004c8910;
extern UpdaterContext updater_context_004c8b18;
extern StartupKeyState key_state_004c8f98;

volatile std::uint8_t shared_cleanup_guard_004ca210;
volatile std::uint8_t secondary_cleanup_guard_004ca211;
volatile std::uint8_t shared_lock_exit_guard_004c8e88;
CRITICAL_SECTION shared_lock_004c8e70;
const char* layout_pattern_004c4268 = "CVCNCVCNCVCNCVCNNNNN";
std::uint32_t layout_pattern_length_004c8f94;

using sierra_detail::IntegerStorage;
extern const sierra_detail::IntegerMethods integerMethods_004ab0b8;
IntegerStorage integer_zero_004c9a00, integer_one_004c99e0;
volatile std::uint8_t integer_guard_004c9a20;

StartupKeyState* __fastcall construct_key_state_00488780(
    StartupKeyState*, void*, const void*, std::uint32_t, bool);

namespace {
// Both of these native cleanup callbacks are a single RET.
void __cdecl finish_shared_scope_00402370() {}
void __cdecl finish_secondary_scope_0048c243() {}

void* __fastcall delete_integer_00484610(IntegerStorage*, void*, unsigned);
}

extern const sierra_detail::IntegerMethods integerMethods_004ab0b8{
    finish_shared_scope_00402370, finish_shared_scope_00402370, delete_integer_00484610
};

namespace {

void* __fastcall delete_integer_00484610(IntegerStorage* storage, void*, unsigned flags) {
    sierra_detail::destroy_integer<crt_free_0048f17d>(*storage, integerMethods_004ab0b8);
    if (flags & 1) crt_free_0048f17d(storage);
    return storage;
}

void __cdecl initialize_integer_zero_00486850() {
    sierra_detail::construct_integer(integer_zero_004c9a00, integerMethods_004ab0b8, 0);
    crt_register_exit_0048c6ea(sierra_detail::finish_integer<
        integer_zero_004c9a00, integerMethods_004ab0b8, integer_guard_004c9a20, 1, crt_free_0048f17d>);
}

void __cdecl initialize_integer_one_004868a0() {
    sierra_detail::construct_integer(integer_one_004c99e0, integerMethods_004ab0b8, 1);
    crt_register_exit_0048c6ea(sierra_detail::finish_integer<
        integer_one_004c99e0, integerMethods_004ab0b8, integer_guard_004c9a20, 2, crt_free_0048f17d>);
}

template <std::uint32_t Entry>
void __cdecl initialize_shared_scope() {
    const auto flags = shared_cleanup_guard_004ca210;
    if ((flags & 1) == 0) shared_cleanup_guard_004ca210 = flags | 1;
    crt_register_exit_0048c6ea(finish_shared_scope_00402370);
}

void __cdecl finish_shared_lock_0044f450() {
    const auto flags = shared_lock_exit_guard_004c8e88;
    if ((flags & 1) == 0) {
        shared_lock_exit_guard_004c8e88 = flags | 1;
        DeleteCriticalSection(&shared_lock_004c8e70);
    }
}

void __cdecl start_shared_lock_0044f420() {
    InitializeCriticalSection(&shared_lock_004c8e70);
    crt_register_exit_0048c6ea(finish_shared_lock_0044f450);
}

void __cdecl initialize_pattern_length_004745c0() {
    layout_pattern_length_004c8f94 = static_cast<std::uint32_t>(std::strlen(layout_pattern_004c4268));
}

void __cdecl start_update_transport_004025d0() {
    auto* storage = cpp_allocate_0048c65e(0xd8);
    UpdateTransport* transport = nullptr;
    if (storage) {
        try {
            transport = construct_update_transport_00438850(storage, nullptr, 0, 1, 0);
        } catch (...) {
            crt_free_0048f17d(storage);
            throw;
        }
    }
    update_transport_004c8910 = transport;
}

void __cdecl finish_updater_context_00431150() {
    destroy_updater_context_00431e80(&updater_context_004c8b18, nullptr);
}

void __cdecl start_updater_context_00431120() {
    construct_updater_context_004317a0(&updater_context_004c8b18, nullptr);
    crt_register_exit_0048c6ea(finish_updater_context_00431150);
}

// Writable native backing at 004C3F30. The implicit NUL is part of the input.
alignas(4) char key_data_004c3f30[] =
#include "sierraup-startup-key.inc"
    ;
static_assert(sizeof key_data_004c3f30 == 0x331);

void __cdecl start_key_state_00471e20() {
    construct_key_state_00488780(&key_state_004c8f98, nullptr,
                                 key_data_004c3f30, sizeof key_data_004c3f30, false);
    register_key_state_exit_00471e50();
}

void __cdecl initialize_shared_cleanup_guards_0048c201() {
    if ((shared_cleanup_guard_004ca210 & 1) == 0) shared_cleanup_guard_004ca210 |= 1;
    crt_register_exit_0048c6ea(finish_shared_scope_00402370);
    if ((secondary_cleanup_guard_004ca211 & 1) == 0) secondary_cleanup_guard_004ca211 |= 1;
    crt_register_exit_0048c6ea(finish_secondary_scope_0048c243);
}
}

// The exact 144 writable slots at 004BF000, in native order.
#define SIERRAUP_CPP_ROWS(NULL_SLOT, KNOWN, SHARED, TEXT) \
    NULL_SLOT() \
    SHARED(00402340) \
    KNOWN(start_counted_text_00402380) \
    KNOWN(start_app_reference_004024d0) \
    KNOWN(start_window_reference_00402510) \
    KNOWN(start_secondary_view_00402550) \
    KNOWN(start_auxiliary_reference_00402590) \
    KNOWN(start_update_transport_004025d0) \
    SHARED(00404f30) \
    KNOWN(start_counted_text_0040ee20) \
    KNOWN(start_guarded_reference_00413ca0) \
    SHARED(0041a430) \
    KNOWN(start_guarded_reference_0041a9f0) \
    KNOWN(start_guarded_reference_0041aa40) \
    KNOWN(start_guarded_reference_0041aa90) \
    KNOWN(start_guarded_reference_0041aae0) \
    KNOWN(start_guarded_reference_0041ab30) \
    KNOWN(start_guarded_reference_0041ab80) \
    KNOWN(start_seed_reference_0041b680) \
    SHARED(00422d00) \
    KNOWN(initialize_startup_tree_00425ae0) \
    KNOWN(initialize_startup_tree_00425c00) \
    KNOWN(initialize_startup_tree_00425d20) \
    SHARED(0042e430) \
    KNOWN(start_counted_text_0042e460) \
    TEXT(0042e5b0, 0042e5e0, display_name_004c8a10, "%DISPLAY_NAME%") \
    TEXT(0042e5f0, 0042e620, host_name_004c8a48, "%HOST_NAME%") \
    TEXT(0042e630, 0042e660, patch_name_004c8a1c, "%PATCH_NAME%") \
    TEXT(0042e670, 0042e6a0, host_text_004c8a18, "%HOST_TEXT%") \
    TEXT(0042e6b0, 0042e6e0, patch_size_004c8a44, "%PATCH_SIZE%") \
    TEXT(0042e6f0, 0042e720, patch_size_units_004c8a24, "%PATCH_SIZE_UNITS%") \
    TEXT(0042e730, 0042e760, tcp_port_004c8a28, "%TCP_PORT%") \
    TEXT(0042e770, 0042e7a0, current_version_004c8a20, "%CUR_VERSION%") \
    TEXT(0042e7b0, 0042e7e0, new_version_004c8a40, "%NEW_VERSION%") \
    TEXT(0042e7f0, 0042e820, sierraup_version_004c8a14, "%SIERRAUP_VERSION%") \
    SHARED(00430e50) \
    KNOWN(start_counted_text_00430e80) \
    KNOWN(start_counted_text_00430fd0) \
    KNOWN(start_updater_context_00431120) \
    KNOWN(start_counted_text_00431160) \
    KNOWN(start_counted_text_00431200) \
    KNOWN(start_counted_text_004312a0) \
    KNOWN(start_counted_text_00431340) \
    KNOWN(start_counted_text_004313e0) \
    KNOWN(start_counted_text_00431480) \
    KNOWN(start_counted_text_00431520) \
    KNOWN(start_counted_text_004315c0) \
    KNOWN(start_counted_text_00431660) \
    KNOWN(start_counted_text_00431700) \
    SHARED(00434d40) \
    SHARED(00438740) \
    SHARED(00439040) \
    SHARED(004390e0) \
    SHARED(004397b0) \
    KNOWN(start_counted_text_004397e0) \
    SHARED(0043c5f0) \
    SHARED(00442200) \
    SHARED(004433d0) \
    KNOWN(start_counted_text_00443400) \
    TEXT(00443550, 00443580, startup_config_path_004c8e58, "SierraUp.cfg") \
    TEXT(00443590, 004435c0, config_file_004c8df4, "ConfigFile") \
    TEXT(004435d0, 00443600, working_folder_004c8e38, "WorkingFolder") \
    TEXT(00443610, 00443640, product_name_004c8df8, "ProductName") \
    TEXT(00443650, 00443680, display_name_key_004c8dc0, "DisplayName") \
    TEXT(00443690, 004436c0, patch_folder_004c8dc8, "PatchFolder") \
    TEXT(004436d0, 00443700, current_version_key_004c8e28, "CurrentVersion") \
    TEXT(00443710, 00443740, update_version_004c8e1c, "UpdateVersion") \
    TEXT(00443750, 00443780, patch_types_004c8e64, "PatchTypes") \
    TEXT(00443790, 004437c0, directory_server_004c8e2c, "DirectoryServer") \
    TEXT(004437d0, 00443800, welcome_help_file_004c8dd0, "WelcomeDlgHelpFile") \
    TEXT(00443810, 00443840, version_check_help_file_004c8e60, "VersionCheckDlgHelpFile") \
    TEXT(00443850, 00443880, optional_patch_help_file_004c8dd4, "OptionalPatchDlgHelpFile") \
    TEXT(00443890, 004438c0, select_help_file_004c8e3c, "SelectDlgHelpFile") \
    TEXT(004438d0, 00443900, download_help_file_004c8e34, "DownloadDlgHelpFile") \
    TEXT(00443910, 00443940, proxy_help_file_004c8e40, "ProxyDlgHelpFile") \
    TEXT(00443950, 00443980, visit_host_help_file_004c8e10, "VisitHostDlgHelpFile") \
    TEXT(00443990, 004439c0, help_executable_004c8e00, "HelpExe") \
    TEXT(004439d0, 00443a00, custom_resource_file_004c8dc4, "CustomResourceFile") \
    TEXT(00443a10, 00443a40, language_resource_file_004c8de0, "LanguageResourceFile") \
    TEXT(00443a50, 00443a80, resource_dll_file_004c8e20, "ResourceDllFile") \
    TEXT(00443a90, 00443ac0, language_dll_file_004c8ddc, "LanguageDllFile") \
    TEXT(00443ad0, 00443b00, extra_config_004c8de8, "ExtraConfig") \
    TEXT(00443b10, 00443b40, auto_start_004c8df0, "AutoStart") \
    TEXT(00443b50, 00443b80, monitor_patch_004c8e0c, "MonitorPatch") \
    TEXT(00443b90, 00443bc0, patch_succeeded_value_004c8e04, "PatchSucceededValue") \
    TEXT(00443bd0, 00443c00, version_executable_004c8e30, "VersionExe") \
    TEXT(00443c10, 00443c40, launch_executable_004c8e5c, "LaunchExe") \
    TEXT(00443c50, 00443c80, launch_parameters_004c8dec, "LaunchParams") \
    TEXT(00443c90, 00443cc0, motd_timeout_004c8e24, "MotdTimeout") \
    TEXT(00443cd0, 00443d00, version_timeout_004c8dfc, "VersionTimeout") \
    TEXT(00443d10, 00443d40, patch_timeout_004c8dcc, "PatchTimeout") \
    TEXT(00443d50, 00443d80, patch_description_timeout_004c8de4, "PatchDescriptionTimeout") \
    TEXT(00443d90, 00443dc0, patch_description_executable_004c8e14, "PatchDescriptionExe") \
    TEXT(00443dd0, 00443e00, debug_key_004c8e08, "Debug") \
    TEXT(00443e10, 00443e40, validate_version_file_004c8e18, "ValidateVersionFile") \
    TEXT(00443e50, 00443e80, no_patch_url_004c8dd8, "NoPatchURL") \
    SHARED(00448d20) \
    SHARED(0044cfb0) \
    KNOWN(start_shared_lock_0044f420) \
    SHARED(00453300) \
    KNOWN(start_counted_text_00453330) \
    KNOWN(start_counted_text_00453480) \
    KNOWN(start_counted_text_004535d0) \
    KNOWN(start_counted_text_00453720) \
    KNOWN(start_counted_text_00453870) \
    SHARED(00459140) \
    SHARED(00459be0) \
    KNOWN(start_counted_text_00459c10) \
    TEXT(00459d60, 00459d90, hours_004c8f1c, "%HOURS%") \
    TEXT(00459da0, 00459dd0, minutes_004c8f20, "%MINUTES%") \
    TEXT(00459de0, 00459e10, seconds_004c8f38, "%SECONDS%") \
    TEXT(00459e20, 00459e50, percent_done_004c8f24, "%PERCENT_DONE%") \
    TEXT(00459e60, 00459e90, received_004c8f18, "%RECEIVED%") \
    TEXT(00459ea0, 00459ed0, total_size_004c8f3c, "%TOTAL_SIZE%") \
    SHARED(0045d990) \
    KNOWN(start_counted_text_0045d9c0) \
    SHARED(0045f970) \
    KNOWN(start_counted_text_0045f9a0) \
    SHARED(00461920) \
    SHARED(00462690) \
    SHARED(00463d40) \
    SHARED(00464f50) \
    SHARED(004666d0) \
    SHARED(004674a0) \
    KNOWN(start_counted_text_004674d0) \
    SHARED(0046da40) \
    SHARED(004701c0) \
    KNOWN(start_key_state_00471e20) \
    KNOWN(initialize_pattern_length_004745c0) \
    SHARED(0047bd60) \
    KNOWN(start_counted_text_0047daf0) \
    KNOWN(start_counted_text_0047dc50) \
    KNOWN(start_counted_text_0047ea10) \
    KNOWN(start_counted_text_0047eab0) \
    SHARED(00482d50) \
    SHARED(00483d30) \
    SHARED(00483f10) \
    SHARED(00484070) \
    SHARED(004842e0) \
    KNOWN(initialize_integer_zero_00486850) \
    KNOWN(initialize_integer_one_004868a0) \
    SHARED(0048bba0) \
    SHARED(0048c020) \
    KNOWN(initialize_shared_cleanup_guards_0048c201)

#define NULL_SLOT()
#define KNOWN(provider)
#define SHARED(address)
#define TEXT(entry, cleanup, owner, text)                         \
    TextReference owner;                                          \
    static void __cdecl release_text_##cleanup() { owner.dispose_0040e8c0(); } \
    static void __cdecl initialize_text_##entry() {                \
        owner.construct_00425d70(text);                            \
        crt_register_exit_0048c6ea(release_text_##cleanup);          \
    }
SIERRAUP_CPP_ROWS(NULL_SLOT, KNOWN, SHARED, TEXT)
#undef NULL_SLOT
#undef KNOWN
#undef SHARED
#undef TEXT

#define NULL_SLOT() nullptr,
#define KNOWN(provider) provider,
#define SHARED(address) initialize_shared_scope<0x##address>,
#define TEXT(entry, cleanup, owner, text) initialize_text_##entry,
Callback crt_cpp_initializers_004bf000[] = {SIERRAUP_CPP_ROWS(NULL_SLOT, KNOWN, SHARED, TEXT)};
#undef NULL_SLOT
#undef KNOWN
#undef SHARED
#undef TEXT
#undef SIERRAUP_CPP_ROWS

static_assert(sizeof crt_cpp_initializers_004bf000 / sizeof(Callback) == 144);
}
