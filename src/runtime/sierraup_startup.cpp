#include "crt_arguments.h"
#include "crt_error_messages.h"
#include "sierra_key_digest.h"
#include "sierra_key_reader.h"
#include "sierra_transport_status.h"
#include "sierrapt_config.h"
#include "sierrapt_patch_file.h"
#include "sierraup_text_reference.h"
#include "sierraup_window_hwnd.h"
#include "core/crt_math_startup.h"
#include "core/crt_multibyte.h"
#include "core/crt_wide_locale.h"
#include "physics/rts_native_float_binary.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <cstdlib>
#include <ctime>
#include <fcntl.h>
#include <malloc.h>
#include <new>
#include <process.h>
#include <share.h>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <utility>
#include <winsock2.h>
#include <windows.h>
#include <commdlg.h>
#include <winver.h>

// The old narrow environment import is named GetEnvironmentStrings, without A.
#undef GetEnvironmentStrings
extern "C" __declspec(dllimport) LPCH WINAPI GetEnvironmentStrings();

namespace WONAPI { struct ResourceEntry; }

namespace nr2003::runtime::sierraup {

static_assert(sizeof(void*) == 4);
static_assert(sizeof(STARTUPINFOA) == 0x44);

using Callback = void (__cdecl*)();
using ExitCallback = void (__cdecl*)(int);
using NativeMethod = void (__thiscall*)();

// CRT owners: allocator, locks, code page, diagnostics and initializer tables.
void* crt_allocate_0048f0f1(std::uint32_t size);
void* crt_calloc_004904b3(std::uint32_t count, std::uint32_t size);
void* cpp_allocate_0048c65e(std::uint32_t size);
void crt_free_0048f17d(void* storage);
void* crt_reallocate_004902b1(void* storage, std::uint32_t size);
std::uint32_t crt_heap_size_004903e9(void* storage);
void crt_initialize_locks_0048f5d5();
void crt_lock_0048f5fe(int lock);
void crt_unlock_0048f65f(int lock);
int crt_set_multibyte_page_004951e3(int codePage);
void crt_report_error_00490e59(int error);
void crt_float_init_0048dced();
Callback crt_float_hook_004c6e58 = crt_float_init_0048dced;
Callback crt_diagnostic_hook_004ca064;
extern Callback const crt_c_initializers_004bf244[6];
extern Callback crt_cpp_initializers_004bf000[144];
extern Callback const crt_preterminators_004bf260[3];
extern Callback const crt_terminators_004bf270[2];

HANDLE crt_heap_004ca448;
void* crt_small_blocks_004ca228;
void* crt_small_block_cursor_004ca21c;
unsigned crt_small_block_count_004ca224;
unsigned crt_small_block_state_004ca220;
unsigned crt_small_block_capacity_004ca214;
DWORD crt_tls_slot_004c73f0 = TLS_OUT_OF_INDEXES;
Callback* crt_exit_list_begin_004ca570;
Callback* crt_exit_list_end_004ca56c;
DWORD crt_application_type_004c9e4c;
DWORD crt_error_mode_004c6de4 = 2;
BYTE crt_callable_exit_004c9f50;
DWORD crt_termination_started_004c9f54;
DWORD crt_exit_completed_004c9f58;
DWORD crt_win_major_004c9f24, crt_win_minor_004c9f28;
DWORD crt_win_version_004c9f20, crt_os_version_004c9f1c;
char* crt_command_line_004cb58c;
char crt_module_path_004c9f5c[MAX_PATH];
char* crt_program_name_004c9f48;
int crt_argc_004c9f2c;
char** crt_argv_004c9f30;
char** crt_environ_004c9f38;
char* crt_environment_block_004c9e44;
int crt_environment_mode_004ca060;
int crt_environment_ready_004ca564;
int crt_multibyte_ready_004ca568;

namespace {

// 00490297: initializer bounds are exclusive, null entries are skipped.
void run_callbacks(Callback const* first, Callback const* last) {
    for (; first != last; ++first) {
        if (const auto callback = *first) callback();
    }
}

// 004901E0; both process-exit wrappers pass returnToCaller=false.
void terminate_crt(int status, bool quick, bool returnToCaller) {
    crt_lock_0048f5fe(13);
    if (crt_exit_completed_004c9f58 == 1) TerminateProcess(GetCurrentProcess(), status);
    crt_termination_started_004c9f54 = 1;
    crt_callable_exit_004c9f50 = returnToCaller;
    if (!quick) {
        if (crt_exit_list_begin_004ca570) {
            auto entry = reinterpret_cast<std::uintptr_t>(crt_exit_list_end_004ca56c) - sizeof(Callback);
            while (entry >= reinterpret_cast<std::uintptr_t>(crt_exit_list_begin_004ca570)) {
                if (const auto callback = *reinterpret_cast<Callback const*>(entry)) callback();
                entry -= sizeof(Callback);
            }
        }
        run_callbacks(crt_preterminators_004bf260, crt_preterminators_004bf260 + 3);
    }
    run_callbacks(crt_terminators_004bf270, crt_terminators_004bf270 + 2);
    if (returnToCaller) {
        crt_unlock_0048f65f(13);
    } else {
        crt_exit_completed_004c9f58 = 1;
        ExitProcess(status);
    }
}

void crt_exit_004901be(int status) { terminate_crt(status, false, false); }
void crt_quick_exit_004901cf(int status) { terminate_crt(status, true, false); }

// 00490E20: the banner is distinct from the supplied fatal code.
void report_banner() {
    if (crt_application_type_004c9e4c == 1 ||
        (crt_application_type_004c9e4c == 0 && crt_error_mode_004c6de4 == 1)) {
        crt_report_error_00490e59(0xfc);
        if (const auto hook = crt_diagnostic_hook_004ca064) hook();
        crt_report_error_00490e59(0xff);
    }
}

void report_fatal(int error) {
    if (crt_application_type_004c9e4c == 1) report_banner();
    crt_report_error_00490e59(error);
}

// 0048CD82: before startup's exception scope is active.
void fatal_early(int error) {
    report_fatal(error);
    ExitProcess(0xff);
}

} // namespace

ExitCallback crt_fatal_exit_004c6de0 = crt_quick_exit_004901cf;

namespace {

// 00496971. Match the startup-time lookup and parent selection.
void show_runtime_error(const char* text) {
    using Message = int (WINAPI*)(HWND, LPCSTR, LPCSTR, UINT);
    using ActiveWindow = HWND (WINAPI*)();
    using LastPopup = HWND (WINAPI*)(HWND);
    static Message message;
    static ActiveWindow active;
    static LastPopup popup;
    if (!message) {
        const auto user = LoadLibraryA("user32.dll");
        if (!user) return;
        message = reinterpret_cast<Message>(GetProcAddress(user, "MessageBoxA"));
        if (!message) return;
        active = reinterpret_cast<ActiveWindow>(GetProcAddress(user, "GetActiveWindow"));
        popup = reinterpret_cast<LastPopup>(GetProcAddress(user, "GetLastActivePopup"));
    }
    auto owner = active ? active() : nullptr;
    if (owner && popup) owner = popup(owner);
    message(owner, text, "Microsoft Visual C++ Runtime Library", MB_TASKMODAL | MB_ICONHAND | MB_SETFOREGROUND);
}

} // namespace

// 00490E59. Console writes use the Win32 standard error handle.
void crt_report_error_00490e59(int error) {
    for (const auto& entry : legacy_crt::runtime_errors) {
        if (entry.code != error) continue;
        if (crt_application_type_004c9e4c == 1 || (!crt_application_type_004c9e4c && crt_error_mode_004c6de4 == 1)) {
            DWORD written;
            WriteFile(GetStdHandle(STD_ERROR_HANDLE), entry.text, static_cast<DWORD>(std::strlen(entry.text)),
                      &written, nullptr);
        } else if (error != 0xfc) {
            char path[MAX_PATH];
            if (!GetModuleFileNameA(nullptr, path, MAX_PATH)) std::strcpy(path, "<program name unknown>");
            const auto length = std::strlen(path);
            auto* display = path;
            if (length >= 60) {
                display += length - 59;
                std::memcpy(display, "...", 3);
            }
            char text[160] = "Runtime Error!\n\nProgram: ";
            std::strcat(text, display);
            std::strcat(text, "\n\n");
            std::strcat(text, entry.text);
            show_runtime_error(text);
        }
        return;
    }
}

namespace {

// 0048CD5D: the later fatal path dispatches through the CRT exit cell.
void fatal_crt(int error) {
    report_fatal(error);
    crt_fatal_exit_004c6de0(0xff);
}

// 00490DE4 and 00495D14: the initial small-block descriptors are not zeroed.
bool initialize_heap(int multithreaded) {
    crt_heap_004ca448 = HeapCreate(multithreaded == 0 ? HEAP_NO_SERIALIZE : 0, 0x1000, 0);
    if (!crt_heap_004ca448) return false;
    crt_small_blocks_004ca228 = HeapAlloc(crt_heap_004ca448, 0, 0x140);
    if (!crt_small_blocks_004ca228) {
        HeapDestroy(crt_heap_004ca448);
        return false;
    }
    crt_small_block_state_004ca220 = 0;
    crt_small_block_count_004ca224 = 0;
    crt_small_block_cursor_004ca21c = crt_small_blocks_004ca228;
    crt_small_block_capacity_004ca214 = 0x10;
    return true;
}

} // namespace

namespace {

CRITICAL_SECTION exit_lock, heap_lock, io_lock, table_lock;
std::atomic<CRITICAL_SECTION*> crt_lock_table_004c7320[48]{
    nullptr, &io_lock, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, &heap_lock, nullptr, nullptr, nullptr, &exit_lock, nullptr, nullptr,
    nullptr, &table_lock,
};

} // namespace

// 0048F5D5. Other locks are allocated on first use.
void crt_initialize_locks_0048f5d5() {
    InitializeCriticalSection(&table_lock);
    InitializeCriticalSection(&exit_lock);
    InitializeCriticalSection(&heap_lock);
    InitializeCriticalSection(&io_lock);
}

// 0048F5FE. Reserve memory before taking the lock table lock.
void crt_lock_0048f5fe(int index) {
    auto& slot = crt_lock_table_004c7320[index];
    if (!slot.load(std::memory_order_acquire)) {
        auto* section = static_cast<CRITICAL_SECTION*>(crt_allocate_0048f0f1(sizeof(CRITICAL_SECTION)));
        if (!section) fatal_crt(0x11);
        crt_lock_0048f5fe(17);
        if (!slot.load(std::memory_order_relaxed)) {
            InitializeCriticalSection(section);
            slot.store(section, std::memory_order_release);
        } else {
            crt_free_0048f17d(section);
        }
        crt_unlock_0048f65f(17);
    }
    EnterCriticalSection(slot.load(std::memory_order_acquire));
}

// 0048F65F. The caller must have acquired the lock.
void crt_unlock_0048f65f(int index) {
    LeaveCriticalSection(crt_lock_table_004c7320[index].load(std::memory_order_acquire));
}

// 0048C6FC. This callback precedes the C++ initializers.
void crt_initialize_exit_list_0048c6fc() {
    crt_exit_list_begin_004ca570 = static_cast<Callback*>(crt_allocate_0048f0f1(0x80));
    if (!crt_exit_list_begin_004ca570) fatal_crt(0x18);
    *crt_exit_list_begin_004ca570 = nullptr;
    crt_exit_list_end_004ca56c = crt_exit_list_begin_004ca570;
}

// 0048C66C / 0048C6EA. A null callback uses a slot and returns -1.
int crt_register_exit_0048c6ea(Callback callback) {
    crt_lock_0048f5fe(13);
    const auto used = crt_exit_list_end_004ca56c - crt_exit_list_begin_004ca570;
    const auto size = crt_heap_size_004903e9(crt_exit_list_begin_004ca570);
    if (size < (used + 1) * sizeof(Callback)) {
        auto* storage = static_cast<Callback*>(crt_reallocate_004902b1(crt_exit_list_begin_004ca570, size + 16));
        if (!storage) {
            crt_unlock_0048f65f(13);
            return -1;
        }
        crt_exit_list_begin_004ca570 = storage;
        crt_exit_list_end_004ca56c = storage + used;
    }
    *crt_exit_list_end_004ca56c++ = callback;
    crt_unlock_0048f65f(13);
    return callback ? 0 : -1;
}

UINT crt_locale_page_004ca084;
LCID crt_ctype_locale_004ca074;

// The Windows character adapters retain Sierra's own CRT and locale state.
extern int __cdecl crt_get_string_type_004969fa(DWORD, const char*, int, WORD*, UINT, LCID, int);
extern int __cdecl crt_map_string_00491104(LCID, DWORD, const char*, int, char*, int, UINT, int);

int volatile crt_character_width_004c78ac = 1;
std::uint32_t volatile crt_decimal_point_004c78b0 = '.';
std::uint32_t volatile crt_decimal_point_length_004c78b4 = 1;
std::uint32_t volatile crt_fdiv_flag_004c9e54;
LONG volatile crt_locale_gate_004cb584;
LONG volatile crt_locale_users_004cb588;
int crt_type_api_004ca1d8;
int crt_wide_type_api_004ca1dc;
int crt_map_api_004ca08c;
int crt_wide_map_api_004ca090;

// Private locale state. The host CRT does not own SierraUp's locale.
struct CrtLocaleConvention {
    char* decimalPoint;
    char* thousandsSeparator;
    char* grouping;
    char* internationalCurrencySymbol;
    char* currencySymbol;
    char* monetaryDecimalPoint;
    char* monetaryThousandsSeparator;
    char* monetaryGrouping;
    char* positiveSign;
    char* negativeSign;
    char monetaryFlags[8];
};
static_assert(sizeof(CrtLocaleConvention) == 0x30 &&
              offsetof(CrtLocaleConvention, internationalCurrencySymbol) == 0x0C &&
              offsetof(CrtLocaleConvention, monetaryThousandsSeparator) == 0x18 &&
              offsetof(CrtLocaleConvention, monetaryFlags) == 0x28);

struct CrtLocaleId {
    WORD language;
    WORD country;
    WORD codePage;
};
static_assert(sizeof(CrtLocaleId) == 6);

struct CrtLocaleExpression {
    char language[64];
    char country[64];
    char codePage[8];
};
static_assert(sizeof(CrtLocaleExpression) == 0x88);

namespace {

struct LocaleAlias {
    const char* name;
    const char* abbreviation;
};

struct LegacyLocale {
    LCID id;
    const char* hexId;
    const char* language;
    const char* languageAbbreviation;
    const char* country;
    const char* countryAbbreviation;
    const char* oemPage;
    const char* ansiPage;
};

#include "sierraup-qualifier-data.inc"

int classify_float_character(int character, int mask);
int lower_locale_character(int character);

// 00497F70 and 00498040 use the active CRT character locale.
int compare_qualification_names(const char* left, const char* right, std::size_t count,
                                bool prefix) {
    if (!count) return 0;
    const bool localized = crt_ctype_locale_004ca074 != 0;
    bool locked = false;
    if (localized) {
        InterlockedIncrement(&crt_locale_users_004cb588);
        locked = crt_locale_gate_004cb584 > 0;
        if (locked) {
            InterlockedDecrement(&crt_locale_users_004cb588);
            crt_lock_0048f5fe(19);
        }
    }
    int result = 0;
    while (count--) {
        int a = static_cast<unsigned char>(*left++);
        int b = static_cast<unsigned char>(*right++);
        if ((!prefix || (a && b)) && (a != b || (localized && prefix))) {
            if (localized) {
                a = lower_locale_character(a);
                b = lower_locale_character(b);
                if (!prefix) {
                    a = static_cast<unsigned char>(a);
                    b = static_cast<unsigned char>(b);
                }
            } else {
                if (a >= 'A' && a <= 'Z') a += 'a' - 'A';
                if (b >= 'A' && b <= 'Z') b += 'a' - 'A';
            }
        }
        if (a != b) {
            result = a < b ? -1 : 1;
            break;
        }
        if (!a) break;
    }
    if (localized) {
        if (locked) crt_unlock_0048f65f(19);
        else InterlockedDecrement(&crt_locale_users_004cb588);
    }
    return result;
}

bool qualification_name_matches(const char* input, const char* name) {
    return compare_qualification_names(input, name, static_cast<std::size_t>(-1), false) == 0;
}

// 00494647. Both tables use inclusive search bounds.
template <std::size_t N>
const char* translate_locale_alias(const char* name, const LocaleAlias (&aliases)[N]) {
    int low = 0;
    int high = static_cast<int>(N) - 1;
    while (low <= high) {
        const int middle = (low + high) / 2;
        const auto& entry = aliases[middle];
        const int order = compare_qualification_names(name, entry.name, static_cast<std::size_t>(-1), false);
        if (!order) return entry.abbreviation;
        if (order < 0) high = middle - 1;
        else low = middle + 1;
    }
    return name;
}

// 00494C31. The Win9x table only overrides these seven query types.
int WINAPI legacy_qualification_info(LCID locale, LCTYPE type, LPSTR output, int capacity) {
    int low = 0;
    int high = static_cast<int>(std::size(legacy_locales)) - 1;
    while (low <= high) {
        const int middle = (low + high) / 2;
        const auto& entry = legacy_locales[middle];
        if (locale < entry.id) {
            high = middle - 1;
        } else if (locale > entry.id) {
            low = middle + 1;
        } else {
            const char* text = nullptr;
            switch (type) {
            case LOCALE_ILANGUAGE: text = entry.hexId; break;
            case LOCALE_SABBREVLANGNAME: text = entry.languageAbbreviation; break;
            case LOCALE_SABBREVCTRYNAME: text = entry.countryAbbreviation; break;
            case LOCALE_IDEFAULTCODEPAGE: text = entry.oemPage; break;
            case LOCALE_SENGLANGUAGE: text = entry.language; break;
            case LOCALE_SENGCOUNTRY: text = entry.country; break;
            case LOCALE_IDEFAULTANSICODEPAGE: text = entry.ansiPage; break;
            }
            if (text && capacity >= 1) {
                std::strncpy(output, text, capacity - 1);
                output[capacity - 1] = '\0';
                return 1;
            }
            break;
        }
    }
    return GetLocaleInfoA(locale, type, output, capacity);
}

// 00494BFB.
decltype(&GetLocaleInfoA) select_qualification_info() {
    OSVERSIONINFOA version;
    version.dwOSVersionInfoSize = sizeof(version);
    return GetVersionExA(&version) && version.dwPlatformId == VER_PLATFORM_WIN32_NT
        ? GetLocaleInfoA : legacy_qualification_info;
}

// 00494D17 and 00494D50.
LCID qualification_hex_id(const char* text) {
    LCID id = 0;
    while (*text) {
        int digit = static_cast<signed char>(*text++);
        if (digit >= 'a' && digit <= 'f') digit -= 'a' - 'A' + 7;
        else if (digit >= 'A' && digit <= 'F') digit -= 7;
        id = id * 16 + digit - '0';
    }
    return id;
}

std::size_t qualification_alpha_prefix(const char* text) {
    std::size_t length = 0;
    while ((text[length] >= 'A' && text[length] <= 'Z') ||
           (text[length] >= 'a' && text[length] <= 'z')) ++length;
    return length;
}

struct LocaleQualification {
    decltype(&GetLocaleInfoA) info;
    const char* language;
    const char* country;
    LCID languageId;
    LCID countryId;
    unsigned matches;
    std::size_t prefixLength;
    bool shortLanguage;
    bool shortCountry;
};

LocaleQualification qualification;

constexpr unsigned countryFallback = 0x001;
constexpr unsigned primaryLanguageMatch = 0x002;
constexpr unsigned exactMatch = 0x004;
constexpr unsigned acceptedLanguage = 0x100;
constexpr unsigned sawExactLanguage = 0x200;
constexpr unsigned languageChecks = acceptedLanguage | sawExactLanguage;

// 00494B7A and 00494B99 apply different rules to the two IDs.
bool allows_country_locale(LCID locale) {
    for (LANGID excluded : excluded_country_languages) {
        if (LANGIDFROMLCID(locale) == excluded) return false;
    }
    return true;
}

bool allows_language_locale(LCID locale, bool exactName) {
    char text[120];
    const LCID defaultId = MAKELANGID(PRIMARYLANGID(locale), SUBLANG_DEFAULT);
    if (!qualification.info(defaultId, LOCALE_ILANGUAGE, text, sizeof(text))) return false;
    return qualification_hex_id(text) == locale || !exactName ||
           qualification_alpha_prefix(qualification.language) != std::strlen(qualification.language);
}

bool qualification_prefix_matches(const char* text) {
    return compare_qualification_names(qualification.language, text, qualification.prefixLength, true) == 0;
}

// 00494726. The IDs can come from separate entries in the OS enumeration.
BOOL CALLBACK qualify_language_and_country(LPSTR hexadecimal) {
    auto& state = qualification;
    const LCID locale = qualification_hex_id(hexadecimal);
    const LCTYPE countryType = state.shortCountry ? LOCALE_SABBREVCTRYNAME : LOCALE_SENGCOUNTRY;
    const LCTYPE languageType = state.shortLanguage ? LOCALE_SABBREVLANGNAME : LOCALE_SENGLANGUAGE;
    char text[120];
    if (!state.info(locale, countryType, text, sizeof(text))) {
        state.matches = 0;
        return TRUE;
    }
    if (qualification_name_matches(state.country, text)) {
        if (!state.info(locale, languageType, text, sizeof(text))) {
            state.matches = 0;
            return TRUE;
        }
        if (qualification_name_matches(state.language, text)) {
            state.matches |= languageChecks | exactMatch;
            state.countryId = state.languageId = locale;
        } else if (!(state.matches & primaryLanguageMatch)) {
            if (state.prefixLength && qualification_prefix_matches(text)) {
                state.matches |= primaryLanguageMatch;
                state.countryId = locale;
                if (std::strlen(state.language) == state.prefixLength) state.languageId = locale;
            } else if (!(state.matches & countryFallback) && allows_country_locale(locale)) {
                state.matches |= countryFallback;
                state.countryId = locale;
            }
        }
    }
    if ((state.matches & languageChecks) != languageChecks) {
        if (!state.info(locale, languageType, text, sizeof(text))) {
            state.matches = 0;
            return TRUE;
        }
        bool acceptLanguage = false;
        if (qualification_name_matches(state.language, text)) {
            state.matches |= sawExactLanguage;
            acceptLanguage = state.shortLanguage || !state.prefixLength ||
                std::strlen(state.language) != state.prefixLength || allows_language_locale(locale, true);
        } else if (!state.shortLanguage && state.prefixLength && qualification_prefix_matches(text)) {
            acceptLanguage = allows_language_locale(locale, false);
        }
        if (acceptLanguage) {
            state.matches |= acceptedLanguage;
            if (!state.languageId) state.languageId = locale;
        }
    }
    return !(state.matches & exactMatch);
}

// 00494980.
BOOL CALLBACK qualify_language_only(LPSTR hexadecimal) {
    auto& state = qualification;
    const LCID locale = qualification_hex_id(hexadecimal);
    char text[120];
    const LCTYPE type = state.shortLanguage ? LOCALE_SABBREVLANGNAME : LOCALE_SENGLANGUAGE;
    if (!state.info(locale, type, text, sizeof(text))) {
        state.matches = 0;
        return TRUE;
    }
    const bool exactName = qualification_name_matches(state.language, text);
    if (exactName ? state.shortLanguage || allows_language_locale(locale, true)
                  : !state.shortLanguage && state.prefixLength && qualification_prefix_matches(text) &&
                      allows_language_locale(locale, false)) {
        state.matches |= exactMatch;
        state.countryId = state.languageId = locale;
    }
    return !(state.matches & exactMatch);
}

// 00494A74.
BOOL CALLBACK qualify_country_only(LPSTR hexadecimal) {
    auto& state = qualification;
    const LCID locale = qualification_hex_id(hexadecimal);
    char text[120];
    const LCTYPE type = state.shortCountry ? LOCALE_SABBREVCTRYNAME : LOCALE_SENGCOUNTRY;
    if (!state.info(locale, type, text, sizeof(text))) {
        state.matches = 0;
        return TRUE;
    }
    if (qualification_name_matches(state.country, text) && allows_country_locale(locale)) {
        state.matches |= exactMatch;
        state.countryId = state.languageId = locale;
    }
    return !(state.matches & exactMatch);
}

// 0048DC57. The active CRT character table defines spaces and digits.
int qualification_decimal(const char* text) {
    auto byte = [](char value) { return static_cast<unsigned char>(value); };
    while (classify_float_character(byte(*text), C1_SPACE)) ++text;
    const bool negative = *text == '-';
    if (negative || *text == '+') ++text;
    unsigned value = 0;
    while (classify_float_character(byte(*text), C1_DIGIT)) value = value * 10 + byte(*text++) - '0';
    return static_cast<int>(negative ? 0u - value : value);
}

// 00494B14. The page belongs to the country ID, not the language ID.
int qualification_code_page(const char* text) {
    char page[8];
    if (!*text || std::strcmp(text, "ACP") == 0) {
        if (!qualification.info(qualification.countryId, LOCALE_IDEFAULTANSICODEPAGE, page, sizeof(page)))
            return 0;
        text = page;
    } else if (std::strcmp(text, "OCP") == 0) {
        if (!qualification.info(qualification.countryId, LOCALE_IDEFAULTCODEPAGE, page, sizeof(page)))
            return 0;
        text = page;
    }
    return qualification_decimal(text);
}

} // namespace

// 004944CA. Read every input field before writing the optional canonical name.
int __cdecl crt_qualify_locale_004944ca(const CrtLocaleExpression* input, CrtLocaleId* ids,
                                       CrtLocaleExpression* output) {
    auto& state = qualification;
    if (!state.info) state.info = select_qualification_info();
    state.matches = 0;
    state.language = *input->language ? translate_locale_alias(input->language, language_aliases)
                                     : input->language;
    state.country = *input->country ? translate_locale_alias(input->country, country_aliases)
                                   : input->country;
    if (*state.language) {
        state.shortLanguage = std::strlen(state.language) == 3;
        state.prefixLength = state.shortLanguage ? 2 : qualification_alpha_prefix(state.language);
        if (*state.country) {
            state.shortCountry = std::strlen(state.country) == 3;
            state.languageId = 0;
            EnumSystemLocalesA(qualify_language_and_country, LCID_INSTALLED);
            if ((state.matches & languageChecks) != languageChecks || !(state.matches & 7)) state.matches = 0;
        } else {
            EnumSystemLocalesA(qualify_language_only, LCID_INSTALLED);
            if (!(state.matches & exactMatch)) state.matches = 0;
        }
    } else if (*state.country) {
        state.shortCountry = std::strlen(state.country) == 3;
        EnumSystemLocalesA(qualify_country_only, LCID_INSTALLED);
        if (!(state.matches & exactMatch)) state.matches = 0;
    } else {
        state.matches = acceptedLanguage | exactMatch;
        state.countryId = state.languageId = GetUserDefaultLCID();
    }
    if (!state.matches) return 0;
    const int page = qualification_code_page(input->codePage);
    const WORD pageId = static_cast<WORD>(page);
    if (!page || !IsValidCodePage(pageId) || !IsValidLocale(state.languageId, LCID_INSTALLED)) return 0;
    if (ids) *ids = {LANGIDFROMLCID(state.languageId), LANGIDFROMLCID(state.countryId), pageId};
    if (output) {
        if (!state.info(state.languageId, LOCALE_SENGLANGUAGE, output->language, sizeof(output->language)))
            return 0;
        if (!state.info(state.countryId, LOCALE_SENGCOUNTRY, output->country, sizeof(output->country)))
            return 0;
        _itoa(page, output->codePage, 10);
    }
    return 1;
}

LCID crt_collate_locale_004ca070;
LCID crt_monetary_locale_004ca078;
LCID crt_numeric_locale_004ca07c;
LCID crt_time_locale_004ca080;
UINT crt_collate_page_004ca088;
CrtLocaleId crt_locale_ids_004ca0b8[6];

int __cdecl crt_init_ctype_locale_004940c6();
int __cdecl crt_init_monetary_locale_00493e8b();
int __cdecl crt_init_numeric_locale_00493c7f();
int __cdecl crt_init_time_locale_00493710();

namespace {

char c_locale_empty_004c9e58[1];
char c_locale_decimal_004c6e68[] = ".";
CrtLocaleConvention c_locale_convention_004c6e70{
    c_locale_decimal_004c6e68, c_locale_empty_004c9e58, c_locale_empty_004c9e58,
    c_locale_empty_004c9e58, c_locale_empty_004c9e58, c_locale_empty_004c9e58,
    c_locale_empty_004c9e58, c_locale_empty_004c9e58, c_locale_empty_004c9e58,
    c_locale_empty_004c9e58, {127, 127, 127, 127, 127, 127, 127, 127},
};

CrtLocaleConvention* monetary_convention_004ca0ac;

struct CrtTimeLocale {
    const char* abbreviatedDays[7];
    const char* days[7];
    const char* abbreviatedMonths[12];
    const char* months[12];
    const char* am;
    const char* pm;
    const char* shortDate;
    const char* longDate;
    const char* time;
};
static_assert(sizeof(CrtTimeLocale) == 0xac && offsetof(CrtTimeLocale, shortDate) == 0xa0);

constexpr char c_may[] = "May";
constexpr CrtTimeLocale c_time_locale_004c8228{
    {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"},
    {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"},
    {"Jan", "Feb", "Mar", "Apr", c_may, "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"},
    {"January", "February", "March", "April", c_may, "June",
     "July", "August", "September", "October", "November", "December"},
    "AM", "PM", "M/d/yy", "dddd, MMMM dd, yyyy", "H:mm:ss",
};
CrtTimeLocale* owned_time_locale_004ca09c;

template<class Names, class Formats>
void visit_time_fields(CrtTimeLocale& value, Names names, Formats formats) {
    // Windows starts the week on Monday. The stored tables start on Sunday.
    for (unsigned i = 0; i < 7; ++i)
        names(LOCALE_SABBREVDAYNAME1 + i, value.abbreviatedDays[(i + 1) % 7]);
    for (unsigned i = 0; i < 7; ++i)
        names(LOCALE_SDAYNAME1 + i, value.days[(i + 1) % 7]);
    for (unsigned i = 0; i < 12; ++i)
        names(LOCALE_SABBREVMONTHNAME1 + i, value.abbreviatedMonths[i]);
    for (unsigned i = 0; i < 12; ++i)
        names(LOCALE_SMONTHNAME1 + i, value.months[i]);
    names(LOCALE_S1159, value.am);
    names(LOCALE_S2359, value.pm);
    formats(LOCALE_SSHORTDATE, value.shortDate);
    formats(LOCALE_SLONGDATE, value.longDate);
    formats(LOCALE_STIMEFORMAT, value.time);
}

// 00493AEF. The boot table has no owned fields.
void release_time_fields(CrtTimeLocale* time) {
    if (!time) return;
    const auto release = [](LCTYPE, const char* text) { crt_free_0048f17d(const_cast<char*>(text)); };
    visit_time_fields(*time, release, release);
}

int locale_info_api(int& api) {
    if (api == 0) {
        if (GetLocaleInfoW(0, LOCALE_ILANGUAGE, nullptr, 0)) api = 1;
        else if (GetLocaleInfoA(0, LOCALE_ILANGUAGE, nullptr, 0)) api = 2;
    }
    return api;
}

int locale_info_wide_api_004ca204;
int locale_info_narrow_api_004ca208;
wchar_t locale_number_text_004ca1e4[4];

int crt_locale_info_wide_00498da7(LCID locale, LCTYPE type, wchar_t* output, int capacity, UINT page) {
    const int api = locale_info_api(locale_info_wide_api_004ca204);
    if (api == 1) return GetLocaleInfoW(locale, type, output, capacity);
    if (api != 2) return 0;
    if (!page) page = crt_locale_page_004ca084;
    const int length = GetLocaleInfoA(locale, type, nullptr, 0);
    if (!length) return 0;
    char* text;
    __try { text = static_cast<char*>(_alloca(length)); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!GetLocaleInfoA(locale, type, text, length)) return 0;
    return MultiByteToWideChar(page, MB_PRECOMPOSED, text, -1, capacity ? output : nullptr, capacity);
}

int crt_locale_info_narrow_00498eba(LCID locale, LCTYPE type, char* output, int capacity, UINT page) {
    const int api = locale_info_api(locale_info_narrow_api_004ca208);
    if (api == 2) return GetLocaleInfoA(locale, type, output, capacity);
    if (api != 1) return 0;
    if (!page) page = crt_locale_page_004ca084;
    const int length = GetLocaleInfoW(locale, type, nullptr, 0);
    if (!length) return 0;
    wchar_t* text;
    __try { text = static_cast<wchar_t*>(_alloca(static_cast<std::size_t>(length) * sizeof(wchar_t))); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!GetLocaleInfoW(locale, type, text, length)) return 0;
    return WideCharToMultiByte(page, WC_COMPOSITECHECK | WC_SEPCHARS, text, -1,
                               capacity ? output : nullptr, capacity, nullptr, nullptr);
}

// 00493E54. A semicolon is removed, but the next byte is not converted.
void convert_locale_grouping(char* grouping) {
    if (!grouping) return;
    auto* destination = grouping;
    auto* source = grouping;
    for (; *source; ++source) {
        const char byte = *source;
        if (byte == ';') {
            if (!*++source) break;
            *destination++ = *source;
        } else {
            *destination++ = byte >= '0' && byte <= '9' ? static_cast<char>(byte - '0') : byte;
        }
    }
    do { *destination++ = '\0'; } while (destination <= source);
}

// 00494078. The shared empty string marks unowned monetary fields.
void release_monetary_fields(CrtLocaleConvention* convention) {
    if (!convention || convention->internationalCurrencySymbol == c_locale_empty_004c9e58) return;
    crt_free_0048f17d(convention->internationalCurrencySymbol);
    crt_free_0048f17d(convention->currencySymbol);
    crt_free_0048f17d(convention->monetaryDecimalPoint);
    crt_free_0048f17d(convention->monetaryThousandsSeparator);
    crt_free_0048f17d(convention->monetaryGrouping);
    crt_free_0048f17d(convention->positiveSign);
    crt_free_0048f17d(convention->negativeSign);
}

void copy_numeric_fields(CrtLocaleConvention& destination, const CrtLocaleConvention& source) {
    destination.decimalPoint = source.decimalPoint;
    destination.thousandsSeparator = source.thousandsSeparator;
    destination.grouping = source.grouping;
}

struct NumericLocaleFields {
    char* decimalPoint;
    char* thousandsSeparator;
    char* grouping;
};

NumericLocaleFields numeric_locale_fields_004ca0a0;

void release_numeric_fields(char* decimalPoint, char* thousandsSeparator, char* grouping) {
    crt_free_0048f17d(decimalPoint);
    crt_free_0048f17d(thousandsSeparator);
    crt_free_0048f17d(grouping);
}

int read_monetary_fields(CrtLocaleConvention& convention);

} // namespace

CrtLocaleConvention* crt_locale_convention_004c6ea0 = &c_locale_convention_004c6e70;
const CrtTimeLocale* crt_time_locale_fields_004c8220 = &c_time_locale_004c8228;

CrtLocaleConvention* __cdecl crt_locale_conv_0048de9a() {
    return crt_locale_convention_004c6ea0;
}

// 00497DA7. Mode 1 returns an owned string. Mode 0 writes one parsed byte.
int __cdecl crt_read_locale_field_00497da7(int mode, LCID locale, LCTYPE type, void* output) {
    if (mode == 1) {
        char buffer[128];
        char* text = buffer;
        int length = crt_locale_info_narrow_00498eba(locale, type, buffer, sizeof(buffer), 0);
        if (!length) {
            if (GetLastError() != ERROR_INSUFFICIENT_BUFFER) return -1;
            length = crt_locale_info_narrow_00498eba(locale, type, nullptr, 0, 0);
            if (!length) return -1;
            text = static_cast<char*>(crt_allocate_0048f0f1(length));
            if (!text) return -1;
            length = crt_locale_info_narrow_00498eba(locale, type, text, length, 0);
        }
        char* result = nullptr;
        if (length) {
            result = static_cast<char*>(crt_allocate_0048f0f1(length));
            std::memcpy(output, &result, sizeof(result));
            if (result) std::memcpy(result, text, length);
        }
        if (text != buffer) crt_free_0048f17d(text);
        return result ? 0 : -1;
    }
    if (mode != 0) return -1;
    if (!crt_locale_info_wide_00498da7(locale, type, locale_number_text_004ca1e4, 4, 0)) return -1;
    auto& value = *static_cast<unsigned char*>(output);
    value = 0;
    for (wchar_t unit : locale_number_text_004ca1e4) {
        const auto byte = static_cast<unsigned char>(unit);
        if (!classify_float_character(byte, C1_DIGIT)) break;
        value = static_cast<unsigned char>(value * 10 + byte - '0');
    }
    return 0;
}

// 00493710 and 004937A1. Names use the language ID; formats use the country ID.
int __cdecl crt_init_time_locale_00493710() {
    auto* proposed = &c_time_locale_004c8228;
    CrtTimeLocale* owned = nullptr;
    if (crt_time_locale_004ca080) {
        auto* storage = crt_calloc_004904b3(1, sizeof(CrtTimeLocale));
        if (!storage) return 1;
        owned = ::new (storage) CrtTimeLocale;
        const auto locale = crt_locale_ids_004ca0b8[5];
        int failures = 0;
        visit_time_fields(*owned,
            [&](LCTYPE type, const char*& text) {
                failures |= crt_read_locale_field_00497da7(1, locale.language, type, &text);
            },
            [&](LCTYPE type, const char*& text) {
                failures |= crt_read_locale_field_00497da7(1, locale.country, type, &text);
            });
        if (failures) {
            release_time_fields(owned);
            crt_free_0048f17d(owned);
            return 1;
        }
        proposed = owned;
    }
    crt_time_locale_fields_004c8220 = proposed;
    release_time_fields(owned_time_locale_004ca09c);
    crt_free_0048f17d(owned_time_locale_004ca09c);
    owned_time_locale_004ca09c = owned;
    return 0;
}

// 00493C7F. The C reset writes into the active convention, not the boot record.
int __cdecl crt_init_numeric_locale_00493c7f() {
    auto& fields = numeric_locale_fields_004ca0a0;
    auto& convention = *crt_locale_convention_004c6ea0;
    if (crt_numeric_locale_004ca07c) {
        const LCID locale = crt_locale_ids_004ca0b8[4].country;
        int failures = crt_read_locale_field_00497da7(1, locale, LOCALE_SDECIMAL, &fields.decimalPoint);
        failures |= crt_read_locale_field_00497da7(1, locale, LOCALE_STHOUSAND, &fields.thousandsSeparator);
        failures |= crt_read_locale_field_00497da7(1, locale, LOCALE_SGROUPING, &fields.grouping);
        convert_locale_grouping(fields.grouping);
        if (failures) {
            release_numeric_fields(fields.decimalPoint, fields.thousandsSeparator, fields.grouping);
            fields = {};
            return -1;
        }
        if (convention.decimalPoint != c_locale_decimal_004c6e68)
            release_numeric_fields(convention.decimalPoint, convention.thousandsSeparator, convention.grouping);
        convention.decimalPoint = fields.decimalPoint;
        convention.thousandsSeparator = fields.thousandsSeparator;
        convention.grouping = fields.grouping;
    } else {
        release_numeric_fields(fields.decimalPoint, fields.thousandsSeparator, fields.grouping);
        fields = {};
        convention.decimalPoint = static_cast<char*>(crt_allocate_0048f0f1(2));
        if (!convention.decimalPoint) return -1;
        convention.decimalPoint[0] = '.';
        convention.decimalPoint[1] = '\0';
        convention.thousandsSeparator = static_cast<char*>(crt_allocate_0048f0f1(2));
        if (!convention.thousandsSeparator) return -1;
        convention.thousandsSeparator[0] = '\0';
        convention.grouping = static_cast<char*>(crt_allocate_0048f0f1(2));
        if (!convention.grouping) return -1;
        convention.grouping[0] = '\0';
    }

    const auto decimal = convention.decimalPoint[0];
    crt_decimal_point_length_004c78b4 = 1;
    *reinterpret_cast<volatile char*>(&crt_decimal_point_004c78b0) = decimal;
    return 0;
}

int __cdecl crt_init_monetary_locale_00493e8b() {
    auto* proposed = &c_locale_convention_004c6e70;
    CrtLocaleConvention* owned = nullptr;
    if (crt_monetary_locale_004ca078) {
        auto* storage = crt_calloc_004904b3(1, sizeof(CrtLocaleConvention));
        if (!storage) return 1;
        owned = ::new (storage) CrtLocaleConvention;
        if (read_monetary_fields(*owned)) {
            release_monetary_fields(owned);
            crt_free_0048f17d(owned);
            return 1;
        }
        proposed = owned;
    }

    copy_numeric_fields(*proposed, *crt_locale_convention_004c6ea0);
    crt_locale_convention_004c6ea0 = proposed;
    release_monetary_fields(monetary_convention_004ca0ac);
    crt_free_0048f17d(monetary_convention_004ca0ac);
    monetary_convention_004ca0ac = owned;
    return 0;
}

namespace {

// 00493F56. The country WORD supplies the LCID for all fifteen reads.
int read_monetary_fields(CrtLocaleConvention& convention) {
    const LCID locale = crt_locale_ids_004ca0b8[3].country;
    int failures = crt_read_locale_field_00497da7(1, locale, LOCALE_SINTLSYMBOL,
                                                 &convention.internationalCurrencySymbol);
    failures |= crt_read_locale_field_00497da7(1, locale, LOCALE_SCURRENCY, &convention.currencySymbol);
    failures |= crt_read_locale_field_00497da7(1, locale, LOCALE_SMONDECIMALSEP,
                                              &convention.monetaryDecimalPoint);
    failures |= crt_read_locale_field_00497da7(1, locale, LOCALE_SMONTHOUSANDSEP,
                                              &convention.monetaryThousandsSeparator);
    failures |= crt_read_locale_field_00497da7(1, locale, LOCALE_SMONGROUPING, &convention.monetaryGrouping);
    convert_locale_grouping(convention.monetaryGrouping);
    failures |= crt_read_locale_field_00497da7(1, locale, LOCALE_SPOSITIVESIGN, &convention.positiveSign);
    failures |= crt_read_locale_field_00497da7(1, locale, LOCALE_SNEGATIVESIGN, &convention.negativeSign);
    constexpr LCTYPE flag_types[]{
        LOCALE_IINTLCURRDIGITS, LOCALE_ICURRDIGITS, LOCALE_IPOSSYMPRECEDES, LOCALE_IPOSSEPBYSPACE,
        LOCALE_INEGSYMPRECEDES, LOCALE_INEGSEPBYSPACE, LOCALE_IPOSSIGNPOSN, LOCALE_INEGSIGNPOSN,
    };
    static_assert(std::size(flag_types) == sizeof(convention.monetaryFlags));
    for (std::size_t i = 0; i < std::size(flag_types); ++i)
        failures |= crt_read_locale_field_00497da7(0, locale, flag_types[i], &convention.monetaryFlags[i]);
    return failures;
}

char c_locale_name_004c6ea4[] = "C";
constexpr std::size_t locale_name_capacity = 0x84;
char locale_input_name_004c6ea8[locale_name_capacity] = "C";
char locale_qualified_name_004c6f2c[locale_name_capacity] = "C";
CrtLocaleId locale_cached_id_004c9e5c;
UINT locale_cached_page_004c9e64;

// 0048E3D2. LC_COLLATE needs no work beyond the metadata stores.
int __cdecl init_locale_no_work() {
    return 0;
}

struct LocaleCategory {
    const char* label;
    char* name;
    int (__cdecl* initialize)();
};
static_assert(sizeof(LocaleCategory) == 12);

LocaleCategory locale_categories_004c6fb0[]{
    {"LC_ALL", nullptr, init_locale_no_work},
    {"LC_COLLATE", c_locale_name_004c6ea4, init_locale_no_work},
    {"LC_CTYPE", c_locale_name_004c6ea4, crt_init_ctype_locale_004940c6},
    {"LC_MONETARY", c_locale_name_004c6ea4, crt_init_monetary_locale_00493e8b},
    {"LC_NUMERIC", c_locale_name_004c6ea4, crt_init_numeric_locale_00493c7f},
    {"LC_TIME", c_locale_name_004c6ea4, crt_init_time_locale_00493710},
};

LCID* const locale_handles[]{
    nullptr, &crt_collate_locale_004ca070, &crt_ctype_locale_004ca074,
    &crt_monetary_locale_004ca078, &crt_numeric_locale_004ca07c, &crt_time_locale_004ca080,
};

char* copy_locale_text(char* destination, const char* source) {
    while ((*destination = *source) != '\0') {
        ++destination;
        ++source;
    }
    return destination;
}

// 0048E3FA. A comma ends the locale expression.
bool parse_locale_expression(CrtLocaleExpression& expression, const char* locale) {
    expression = {};
    if (!*locale) return true;
    if (*locale == '.' && locale[1]) {
        if (std::strlen(locale + 1) >= sizeof(expression.codePage)) return false;
        copy_locale_text(expression.codePage, locale + 1);
        return true;
    }

    char* const parts[]{expression.language, expression.country, expression.codePage};
    const std::size_t capacities[]{sizeof(expression.language), sizeof(expression.country),
                                   sizeof(expression.codePage)};
    for (int part = 0; part < 3; ++part) {
        const auto length = std::strcspn(locale, "_.,");
        if (!length || length >= capacities[part]) return false;
        const char delimiter = locale[length];
        if (delimiter && delimiter != ',' &&
            (part == 2 || delimiter != (part == 0 ? '_' : '.'))) return false;
        std::memcpy(parts[part], locale, length);
        if (!delimiter || delimiter == ',') return true;
        locale += length + 1;
    }
    return false;
}

// 0048E2BA. Cache the last successful name and its qualified form.
const char* expand_locale_name(const char* locale, char* output, CrtLocaleId* id, UINT* page) {
    if (!locale) return nullptr;
    if (locale[0] == 'C' && locale[1] == '\0') {
        output[0] = 'C';
        output[1] = '\0';
        if (id) *id = {};
        if (page) *page = 0;
        return output;
    }
    if (std::strcmp(locale, locale_qualified_name_004c6f2c) != 0 &&
        std::strcmp(locale, locale_input_name_004c6ea8) != 0) {
        const auto input_length = std::strlen(locale);
        CrtLocaleExpression expression;
        if (input_length >= locale_name_capacity || !parse_locale_expression(expression, locale) ||
            !crt_qualify_locale_004944ca(&expression, &locale_cached_id_004c9e5c, &expression)) return nullptr;
        const auto language_length = std::strlen(expression.language);
        const auto country_length = std::strlen(expression.country);
        const auto code_length = std::strlen(expression.codePage);
        const auto qualified_length = language_length + country_length + code_length +
                                      (country_length != 0) + (code_length != 0);
        if (qualified_length >= locale_name_capacity) return nullptr;
        locale_cached_page_004c9e64 = locale_cached_id_004c9e5c.codePage;

        auto* canonical = locale_qualified_name_004c6f2c;
        std::memcpy(canonical, expression.language, language_length);
        char* end = canonical + language_length;
        if (country_length) {
            *end++ = '_';
            std::memcpy(end, expression.country, country_length);
            end += country_length;
        }
        if (code_length) {
            *end++ = '.';
            std::memcpy(end, expression.codePage, code_length);
            end += code_length;
        }
        *end = '\0';
        std::memcpy(locale_input_name_004c6ea8, input_length ? locale : canonical,
                    (input_length ? input_length : qualified_length) + 1);
    }
    if (id) *id = locale_cached_id_004c9e5c;
    if (page) *page = locale_cached_page_004c9e64;
    copy_locale_text(output, locale_qualified_name_004c6f2c);
    return locale_qualified_name_004c6f2c;
}

// 0048E0E6. The callback sees the new state before it runs.
char* install_locale_category(int category, const char* locale) {
    char qualified[locale_name_capacity];
    CrtLocaleId id;
    UINT page;
    if (!expand_locale_name(locale, qualified, &id, &page)) return nullptr;
    auto* name = static_cast<char*>(crt_allocate_0048f0f1(std::strlen(qualified) + 1));
    if (!name) return nullptr;

    auto& entry = locale_categories_004c6fb0[category];
    auto& handle = *locale_handles[category];
    auto* previous_name = entry.name;
    const auto previous_handle = handle;
    const auto previous_page = crt_locale_page_004ca084;

    copy_locale_text(name, qualified);
    entry.name = name;
    handle = id.language;
    crt_locale_ids_004ca0b8[category] = id;
    if (category == 2) crt_locale_page_004ca084 = page;
    if (category == 1) crt_collate_page_004ca088 = page;
    if (entry.initialize() != 0) {
        entry.name = previous_name;
        crt_free_0048f17d(name);
        handle = previous_handle;
        crt_locale_page_004ca084 = previous_page;
        // The six-byte ID stays changed on failure.
        return nullptr;
    }
    if (previous_name != c_locale_name_004c6ea4) crt_free_0048f17d(previous_name);
    return entry.name;
}

// 0048E201. Equal names use the existing LC_CTYPE name.
char* combined_locale_name() {
    auto*& combined = locale_categories_004c6fb0[0].name;
    if (!combined) combined = static_cast<char*>(crt_allocate_0048f0f1(0x351));
    *combined = '\0';
    char* end = combined;
    bool same = true;
    for (int category = 1; category <= 5; ++category) {
        const auto& entry = locale_categories_004c6fb0[category];
        if (category != 1) {
            *end++ = ';';
            if (std::strcmp(locale_categories_004c6fb0[category - 1].name, entry.name) != 0)
                same = false;
        }
        end = copy_locale_text(end, entry.label);
        *end++ = '=';
        end = copy_locale_text(end, entry.name);
    }
    if (!same) return combined;
    crt_free_0048f17d(combined);
    combined = nullptr;
    return locale_categories_004c6fb0[2].name;
}

char* set_all_locale_categories(const char* locale) {
    if (!locale) return combined_locale_name();
    if (locale[0] == 'L' && locale[1] == 'C' && locale[2] == '_') {
        bool installed = false;
        for (;;) {
            const char* equals = std::strpbrk(locale, "=;");
            if (!equals || equals == locale || *equals == ';') return nullptr;
            const char* value = equals + 1;
            const auto length = std::strcspn(value, ";");
            if (!length && !*value) return nullptr;
            const auto label_length = static_cast<std::size_t>(equals - locale);
            for (int category = 1; category <= 5; ++category) {
                const auto* label = locale_categories_004c6fb0[category].label;
                if (std::strncmp(label, locale, label_length) != 0 ||
                    std::strlen(label) != label_length) continue;
                char name[locale_name_capacity];
                if (length >= sizeof(name)) return nullptr;
                std::memcpy(name, value, length);
                name[length] = '\0';
                if (install_locale_category(category, name)) installed = true;
                break;
            }
            locale = value + length;
            if (!*locale) break;
            if (!*++locale) break;
        }
        return installed ? combined_locale_name() : nullptr;
    }

    char qualified[locale_name_capacity];
    if (!expand_locale_name(locale, qualified, nullptr, nullptr)) return nullptr;
    bool any = false;
    bool all = true;
    for (int category = 1; category <= 5; ++category) {
        if (std::strcmp(qualified, locale_categories_004c6fb0[category].name) == 0 ||
            install_locale_category(category, qualified)) any = true;
        else all = false;
    }
    if (!any) return nullptr;
    auto* result = combined_locale_name();
    if (all) {
        auto*& combined = locale_categories_004c6fb0[0].name;
        crt_free_0048f17d(combined);
        combined = nullptr;
    }
    return result;
}

} // namespace

// 0048DEA0. Lock 19 blocks new readers while the current readers finish.
char* __cdecl crt_set_locale_0048dea0(int category, const char* locale) {
    if (category < 0 || category > 5) return nullptr;
    crt_lock_0048f5fe(19);
    InterlockedIncrement(&crt_locale_gate_004cb584);
    while (crt_locale_users_004cb588 != 0) Sleep(1);
    auto* result = category == 0 ? set_all_locale_categories(locale)
                                 : (locale ? install_locale_category(category, locale)
                                           : locale_categories_004c6fb0[category].name);
    crt_unlock_0048f65f(19);
    InterlockedDecrement(&crt_locale_gate_004cb584);
    return result;
}

namespace {

// 004C76A8 starts with an EOF entry; 004C76A0 points to the next word.
constexpr auto c_locale_classes = [] {
    std::array<WORD, 257> classes{};
    for (int c = 0; c <= 127; ++c) {
        auto& flags = classes[c + 1];
        if (c < ' ' || c == 127) flags = 0x20;
        else if (c == ' ') flags = 0x48;
        else if (c >= '0' && c <= '9') flags = 0x84;
        else if (c >= 'A' && c <= 'Z') flags = c <= 'F' ? 0x81 : 1;
        else if (c >= 'a' && c <= 'z') flags = c <= 'f' ? 0x82 : 2;
        else flags = 0x10;
        if (c >= '\t' && c <= '\r') flags |= 0x08;
    }
    return classes;
}();

WORD* owned_character_classes_004ca0b0;
WORD* owned_wide_classes_004ca0b4;

char decimal_point() {
    return *reinterpret_cast<const volatile char*>(&crt_decimal_point_004c78b0);
}

int lower_ascii(int character) {
    return character >= 'A' && character <= 'Z' ? character + ('a' - 'A') : character;
}

} // namespace

const WORD* volatile crt_character_classes_004c76a0 = c_locale_classes.data() + 1;
const WORD* volatile crt_wide_classes_004c76a4 = c_locale_classes.data() + 1;

namespace {

// 00491353 and 0048D6A7 both split packed characters in lead-byte order.
int locale_character_bytes(int character, char (&bytes)[3]) {
    const auto high = static_cast<std::uint8_t>(static_cast<unsigned>(character) >> 8);
    const auto low = static_cast<char>(character);
    if (crt_character_classes_004c76a0[high] & 0x8000) {
        bytes[0] = static_cast<char>(high);
        bytes[1] = low;
        bytes[2] = '\0';
        return 2;
    }
    bytes[0] = low;
    bytes[1] = '\0';
    return 1;
}

int classify_character(int character, int mask) {
    if (static_cast<unsigned>(character) + 1 <= 0x100)
        return crt_character_classes_004c76a0[character] & mask;
    char bytes[3];
    const int count = locale_character_bytes(character, bytes);
    WORD type;
    return crt_get_string_type_004969fa(CT_CTYPE1, bytes, count, &type, 0, 0, 1) ? type & mask : 0;
}

int classify_float_character(int character, int mask) {
    if (crt_character_width_004c78ac > 1) return classify_character(character, mask);
    return crt_character_classes_004c76a0[character] & mask;
}

int lower_locale_character(int character) {
    if (!crt_ctype_locale_004ca074) return lower_ascii(character);
    if (character < 0x100 && !classify_float_character(character, 1)) return character;
    char bytes[3];
    const int count = locale_character_bytes(character, bytes);
    unsigned char mapped[3];
    const int written = crt_map_string_00491104(crt_ctype_locale_004ca074, LCMAP_LOWERCASE,
                                               bytes, count, reinterpret_cast<char*>(mapped), 3, 0, 1);
    if (!written) return character;
    if (written == 1) return mapped[0];
    return (mapped[1] << 8) | mapped[0];
}

// 0048D638: take lock 19 only while a locale writer is active.
int lower_float_character(int character) {
    if (!crt_ctype_locale_004ca074) return lower_ascii(character);
    InterlockedIncrement(&crt_locale_users_004cb588);
    const bool locked = crt_locale_gate_004cb584 != 0;
    if (locked) {
        InterlockedDecrement(&crt_locale_users_004cb588);
        crt_lock_0048f5fe(19);
    }
    const int result = lower_locale_character(character);
    if (locked) crt_unlock_0048f65f(19);
    else InterlockedDecrement(&crt_locale_users_004cb588);
    return result;
}

// 0048D4FD / 0048D56C use the narrow locale and the same lock as lowercase.
int __cdecl upper_narrow_0048d4fd(int character) {
    const auto ascii_upper = [character] {
        return character >= 'a' && character <= 'z' ? character - ('a' - 'A') : character;
    };
    if (!crt_ctype_locale_004ca074) return ascii_upper();
    InterlockedIncrement(&crt_locale_users_004cb588);
    const bool locked = crt_locale_gate_004cb584 != 0;
    if (locked) {
        InterlockedDecrement(&crt_locale_users_004cb588);
        crt_lock_0048f5fe(19);
    }
    int result = character;
    if (!crt_ctype_locale_004ca074) {
        result = ascii_upper();
    } else if (character >= 0x100 || classify_float_character(character, C1_LOWER)) {
        char bytes[3];
        const int count = locale_character_bytes(character, bytes);
        unsigned char mapped[3];
        const int written = crt_map_string_00491104(crt_ctype_locale_004ca074, LCMAP_UPPERCASE,
                                                   bytes, count, reinterpret_cast<char*>(mapped), 3, 0, 1);
        if (written == 1) result = mapped[0];
        else if (written) result = (mapped[1] << 8) | mapped[0];
    }
    if (locked) crt_unlock_0048f65f(19);
    else InterlockedDecrement(&crt_locale_users_004cb588);
    return result;
}

using nr::physics::RtsExtended12;
using nr::physics::RtsFloatDescriptor;
using nr::physics::RtsStrflt;
using nr::physics::RtsWord96;
using nr::physics::rts_digits12_1002217c;
using nr::physics::rts_exponent_template_100255f8;
using nr::physics::rts_float_add;
using nr::physics::rts_float_insert_1001a31a;
using nr::physics::rts_float_offset;
using nr::physics::rts_float_read;
using nr::physics::rts_fltout_1001f287;
using nr::physics::rts_fptostr_1001f210;
using nr::physics::rts_ld12cvt_1001ef76;
using nr::physics::rts_profile_fill_bytes_1001e930;
using nr::physics::rts_scale10_10023c8c;
using nr::physics::rts_strcpy;

// The three formatters stage binary64 on x87 before calling 00497C8C.
void load_float_digits(const double* value, RtsStrflt& record, char* digits) {
    double argument;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fstp qword ptr [argument]
    }
    rts_fltout_1001f287(argument, &record, digits);
}

// 00493449: general mode already has its rounded digits at the start.
char* finish_exponential_00493449(char* text, int precision, int capitals,
                                  const RtsStrflt& record, bool general) {
    const bool negative = record.sign == '-';
    auto* cursor = text + negative;
    if (general) rts_float_insert_1001a31a(cursor, precision > 0);
    if (negative) *text = '-';
    if (precision > 0) {
        *cursor = cursor[1];
        *++cursor = decimal_point();
    }
    auto* tail = rts_float_offset(cursor, rts_float_add(precision, !general));
    rts_strcpy(tail, rts_exponent_template_100255f8);
    if (capitals != 0) *tail = 'E';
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

// 00493560: unrestricted leading zeros in general mode, capped in fixed mode.
char* finish_fixed_00493560(char* text, int precision, const RtsStrflt& record, bool general) {
    const auto point = record.decimal_point;
    auto* cursor = text + (record.sign == '-');
    if (general && point - 1 == precision) {
        auto* end = rts_float_offset(cursor, point - 1);
        end[0] = '0';
        end[1] = '\0';
    }
    if (record.sign == '-') *text = '-';
    if (point <= 0) {
        rts_float_insert_1001a31a(cursor, 1);
        *cursor++ = '0';
    } else {
        cursor += point;
    }
    if (precision > 0) {
        rts_float_insert_1001a31a(cursor, 1);
        *cursor++ = decimal_point();
        if (point < 0) {
            const int zeros = general || precision >= -point ? -point : precision;
            rts_float_insert_1001a31a(cursor, zeros);
            rts_profile_fill_bytes_1001e930(cursor, '0', zeros);
        }
    }
    return text;
}

constexpr RtsFloatDescriptor double_format_004c81f0{{1024, -1023, 53, 11, 64, 1023}};
constexpr RtsFloatDescriptor single_format_004c8208{{128, -127, 24, 8, 32, 127}};

// Both callers pass four zero flags and discard the parser status and end pointer.
void scan_float_00498643(const char* text, RtsWord96& value) {
    auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
    auto character = *cursor++;
    while (character == ' ' || character == '\t' || character == '\n' || character == '\r')
        character = *cursor++;
    const auto nonzero_digit = [](std::uint8_t c) { return c >= '1' && c <= '9'; };
    const auto is_digit = [](std::uint8_t c) { return classify_float_character(c, C1_DIGIT) != 0; };
    const auto is_point = [](std::uint8_t c) { return c == static_cast<std::uint8_t>(decimal_point()); };
    std::uint32_t sign = 0;
    bool integer = nonzero_digit(character);
    bool point = !integer && is_point(character);
    if (!integer && !point && (character == '+' || character == '-')) {
        if (character == '-') sign = 0x80000000u;
        character = *cursor++;
        integer = nonzero_digit(character);
        point = !integer && is_point(character);
    }

    std::int8_t digits[25];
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
            for (;;) {
                character = *cursor++;
                if ((integer = nonzero_digit(character))) break;
                if (is_point(character)) {
                    fraction = true;
                    character = *cursor++;
                    break;
                }
                if (character != '0') break;
            }
        }
    }
    if (integer) {
        valid = true;
        while (is_digit(character)) {
            if (count < sizeof digits) digits[count++] = static_cast<std::int8_t>(character - '0');
            else scale = rts_float_add(scale, 1);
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
                scale = rts_float_add(scale, -1);
                character = *cursor++;
            }
        }
        while (is_digit(character)) {
            if (count < sizeof digits) {
                digits[count++] = static_cast<std::int8_t>(character - '0');
                scale = rts_float_add(scale, -1);
            }
            character = *cursor++;
        }
    }

    int power = 0;
    if (valid && (character == 'e' || character == 'E' || character == 'd' || character == 'D')) {
        character = *cursor++;
        const bool negative = character == '-';
        if (negative || character == '+') character = *cursor++;
        while (character == '0') character = *cursor++;
        if (nonzero_digit(character)) {
            while (is_digit(character)) {
                power = static_cast<int>(static_cast<std::uint32_t>(power) * 10
                    + static_cast<std::int8_t>(character) - '0');
                if (power > 5200) {
                    power = 5201;
                    break;
                }
                character = *cursor++;
            }
            while (is_digit(character)) character = *cursor++;
        }
        if (negative) power = static_cast<int>(0u - static_cast<std::uint32_t>(power));
    }
    if (count > 24) {
        // Round from digit 24 itself, then discard digit 25.
        if (digits[23] >= 5) ++digits[23];
        --count;
        scale = rts_float_add(scale, 1);
    }
    while (count != 0 && digits[count - 1] == 0) {
        --count;
        scale = rts_float_add(scale, 1);
    }
    power = rts_float_add(power, scale);
    if (count == 0 || power < -5200) value = {{0, 0, 0}};
    else if (power > 5200) value = {{0, 0, 0x7fff8000}};
    else {
        rts_digits12_1002217c(digits, count, &value);
        rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&value), power, 0);
    }
    value.words[2] |= sign;
}

} // namespace

char* __cdecl crt_format_exponential_004933e8(const double* input, char* text, int precision, int capitals) {
    char digits[24];
    RtsStrflt record;
    load_float_digits(input, record, digits);
    rts_fptostr_1001f210(text + (record.sign == '-') + (precision > 0),
                         rts_float_add(precision, 1), &record);
    return finish_exponential_00493449(text, precision, capitals, record, false);
}

char* __cdecl crt_format_fixed_0049350b(const double* input, char* text, int precision) {
    char digits[24];
    RtsStrflt record;
    load_float_digits(input, record, digits);
    rts_fptostr_1001f210(text + (record.sign == '-'), rts_float_add(record.decimal_point, precision), &record);
    return finish_fixed_00493560(text, precision, record, false);
}

char* __cdecl crt_format_general_00493607(const double* input, char* text, int precision, int capitals) {
    char digits[24];
    RtsStrflt record;
    load_float_digits(input, record, digits);
    const auto before = record.decimal_point - 1;
    auto* rounded = text + (record.sign == '-');
    rts_fptostr_1001f210(rounded, precision, &record);
    const auto after = record.decimal_point - 1;
    if (after < -4 || after >= precision)
        return finish_exponential_00493449(text, precision, capitals, record, true);
    if (before < after) {
        auto* tail = rounded;
        while (rts_float_read(tail) != '\0') ++tail;
        tail[-1] = '\0';
    }
    return finish_fixed_00493560(text, precision, record, true);
}

int __cdecl crt_parse_double_00497bbb(std::uint64_t* output, const char* text) {
    RtsWord96 value;
    scan_float_00498643(text, value);
    return rts_ld12cvt_1001ef76(reinterpret_cast<const RtsExtended12*>(&value), output, &double_format_004c81f0);
}

int __cdecl crt_parse_float_00497be8(std::uint32_t* output, const char* text) {
    RtsWord96 value;
    scan_float_00498643(text, value);
    return rts_ld12cvt_1001ef76(reinterpret_cast<const RtsExtended12*>(&value), output, &single_format_004c8208);
}

void __cdecl crt_float_unavailable_00497d9e() {
    fatal_crt(2);
}

Callback volatile crt_float_entries_004c78cc[6] = {
    crt_float_unavailable_00497d9e, crt_float_unavailable_00497d9e, crt_float_unavailable_00497d9e,
    crt_float_unavailable_00497d9e, crt_float_unavailable_00497d9e, crt_float_unavailable_00497d9e,
};

char* __cdecl crt_float_convert_0049369a(const double* value, char* output, int format, int digits, int uppercase) {
    if (format == 'e' || format == 'E') return crt_format_exponential_004933e8(value, output, digits, uppercase);
    if (format == 'f') return crt_format_fixed_0049350b(value, output, digits);
    return crt_format_general_00493607(value, output, digits, uppercase);
}

void __cdecl crt_float_trim_00493344(char* text) {
    const char decimal = decimal_point();
    while (*text && *text != decimal) ++text;
    if (!*text) return;
    auto* tail = text + 1;
    while (*tail && *tail != 'e' && *tail != 'E') ++tail;
    auto* output = tail;
    while (output[-1] == '0') --output;
    if (output[-1] == decimal) --output;
    while ((*output++ = *tail++) != '\0') {}
}

void* __cdecl crt_float_assign_004933aa(int wide, void* output, const char* text) {
    if (wide) {
        std::uint64_t bits;
        crt_parse_double_00497bbb(&bits, text);
        std::memcpy(output, &bits, sizeof(bits));
    } else {
        std::uint32_t bits;
        crt_parse_float_00497be8(&bits, text);
        std::memcpy(output, &bits, sizeof(bits));
    }
    return output;
}

void __cdecl crt_float_decimal_004932ea(char* text) {
    if (lower_float_character(static_cast<signed char>(*text)) != 'e') {
        do {
            ++text;
        } while (classify_float_character(static_cast<signed char>(*text), 4));
    }
    const char decimal = decimal_point();
    char previous = *text;
    *text++ = decimal;
    for (;;) {
        const char next = *text;
        *text++ = previous;
        if (!previous) break;
        previous = next;
    }
}

int __cdecl crt_float_nonnegative_00493392(const double* value) {
    static const double zero = 0.0;
    std::uint16_t status;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fcomp qword ptr [zero]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x0100) == 0;
}

void __cdecl crt_install_float_entries_0048dd05() {
    crt_float_entries_004c78cc[1] = reinterpret_cast<Callback>(crt_float_trim_00493344);
    crt_float_entries_004c78cc[0] = reinterpret_cast<Callback>(crt_float_convert_0049369a);
    crt_float_entries_004c78cc[2] = reinterpret_cast<Callback>(crt_float_assign_004933aa);
    crt_float_entries_004c78cc[3] = reinterpret_cast<Callback>(crt_float_decimal_004932ea);
    crt_float_entries_004c78cc[4] = reinterpret_cast<Callback>(crt_float_nonnegative_00493392);
    crt_float_entries_004c78cc[5] = reinterpret_cast<Callback>(crt_float_convert_0049369a);
}

void crt_float_init_0048dced() {
    crt_install_float_entries_0048dd05();
    crt_fdiv_flag_004c9e54 = core::crt_processor_fdiv_flag_006cbc40();
    core::crt_initialize_precision_006cbbf0();
    __asm fnclex
}

UINT crt_multibyte_page_004ca22c;
WORD crt_multibyte_fullwidth_004ca230[6];
int crt_multibyte_enabled_004ca23c;
BYTE crt_multibyte_case_004ca240[256];
BYTE crt_multibyte_flags_004ca341[256];
LCID crt_multibyte_lcid_004ca444;

namespace {

template<class Apply>
void walk_multibyte_ranges(const BYTE* ranges, Apply apply) {
    for (; ranges[0] && ranges[1]; ranges += 2)
        for (unsigned value = ranges[0]; value <= ranges[1]; ++value) apply(value);
}

// 004953DA.
LCID multibyte_locale_for_page(UINT page) {
    switch (page) {
    case 932: return 0x411;
    case 936: return 0x804;
    case 949: return 0x412;
    case 950: return 0x404;
    default: return 0;
    }
}

} // namespace

// 004969FA. Strict mode affects only the UTF-16 sizing call.
int __cdecl crt_get_string_type_004969fa(DWORD kind, const char* text, int count, WORD* types,
                                        UINT page, LCID locale, int strict) {
    if (!crt_type_api_004ca1d8) {
        WORD probe;
        if (GetStringTypeW(CT_CTYPE1, L"", 1, &probe)) crt_type_api_004ca1d8 = 1;
        else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &probe)) crt_type_api_004ca1d8 = 2;
    }
    if (crt_type_api_004ca1d8 == 2)
        return GetStringTypeA(locale ? locale : crt_ctype_locale_004ca074, kind, text, count, types);
    if (crt_type_api_004ca1d8 != 1) return 0;
    if (!page) page = crt_locale_page_004ca084;
    const int length = MultiByteToWideChar(page, MB_PRECOMPOSED | (strict ? MB_ERR_INVALID_CHARS : 0),
                                          text, count, nullptr, 0);
    if (!length) return 0;
    const auto size = static_cast<std::size_t>(length) * sizeof(wchar_t);
    wchar_t* wide;
    __try {
        wide = static_cast<wchar_t*>(_alloca(size));
        std::memset(wide, 0, size);
    } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    const int written = MultiByteToWideChar(page, MB_PRECOMPOSED, text, count, wide, length);
    return written ? GetStringTypeW(kind, wide, written, types) : 0;
}

// 00496B43. The narrow and wide adapters cache their API choices separately.
int __cdecl crt_get_wide_string_type_00496b43(DWORD kind, const wchar_t* text, int count, WORD* types,
                                             UINT page, LCID locale) {
    if (!crt_wide_type_api_004ca1dc) {
        WORD probe;
        if (GetStringTypeW(CT_CTYPE1, L"", 1, &probe)) crt_wide_type_api_004ca1dc = 1;
        else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &probe)) crt_wide_type_api_004ca1dc = 2;
    }
    if (crt_wide_type_api_004ca1dc == 1) return GetStringTypeW(kind, text, count, types);
    if (crt_wide_type_api_004ca1dc != 2) return 0;
    if (!page) page = crt_locale_page_004ca084;
    constexpr DWORD flags = WC_COMPOSITECHECK | WC_SEPCHARS;
    const int length = WideCharToMultiByte(page, flags, text, count, nullptr, 0, nullptr, nullptr);
    if (count <= 0 || length < count) return 0;
    char* encoded;
    __try {
        encoded = static_cast<char*>(_alloca(length));
        std::memset(encoded, 0, length);
    } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!WideCharToMultiByte(page, flags, text, count, encoded, length, nullptr, nullptr)) return 0;
    WORD* converted;
    __try {
        converted = static_cast<WORD*>(_alloca((static_cast<std::size_t>(length) + 1) * sizeof(WORD)));
    } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    // GetStringTypeA must write exactly one class for each original wide unit.
    converted[count - 1] = converted[count] = 0xffff;
    const int result = GetStringTypeA(locale ? locale : crt_ctype_locale_004ca074,
                                      kind, encoded, length, converted);
    if (converted[count - 1] == 0xffff || converted[count] != 0xffff) return 0;
    std::memcpy(types, converted, static_cast<std::size_t>(count) * sizeof(WORD));
    return result;
}

// 004940C6. The class pointers skip the EOF slot. Only the bases are owned.
int __cdecl crt_init_ctype_locale_004940c6() {
    if (!crt_ctype_locale_004ca074) {
        crt_character_classes_004c76a0 = c_locale_classes.data() + 1;
        crt_wide_classes_004c76a4 = c_locale_classes.data() + 1;
        crt_free_0048f17d(owned_character_classes_004ca0b0);
        crt_free_0048f17d(owned_wide_classes_004ca0b4);
        owned_character_classes_004ca0b0 = nullptr;
        owned_wide_classes_004ca0b4 = nullptr;
        return 0;
    }

    // Mode 0 writes only the low byte of the private page DWORD.
    if (!crt_locale_page_004ca084 &&
        crt_read_locale_field_00497da7(0, crt_locale_ids_004ca0b8[2].language,
                                      LOCALE_IDEFAULTANSICODEPAGE, &crt_locale_page_004ca084)) return 1;

    constexpr int count = 0x100;
    constexpr auto table_size = (count + 1) * sizeof(WORD);
    auto* narrow = static_cast<WORD*>(crt_allocate_0048f0f1(table_size));
    auto* wide = static_cast<WORD*>(crt_allocate_0048f0f1(table_size));
    auto* bytes = static_cast<char*>(crt_allocate_0048f0f1(count + 1));
    auto* words = static_cast<wchar_t*>(crt_allocate_0048f0f1(table_size));
    const bool ready = [&] {
        if (!narrow || !wide || !bytes || !words) return false;
        for (int i = 0; i < count; ++i) bytes[i] = static_cast<char>(i);
        CPINFO info;
        if (!GetCPInfo(crt_locale_page_004ca084, &info) || info.MaxCharSize > 2) return false;
        crt_character_width_004c78ac = static_cast<WORD>(info.MaxCharSize);
        if (crt_character_width_004c78ac > 1)
            walk_multibyte_ranges(info.LeadByte, [&](unsigned i) { bytes[i] = '\0'; });
        if (!crt_get_string_type_004969fa(CT_CTYPE1, bytes, count, narrow + 1, 0, 0, 0)) return false;
        narrow[0] = 0;
        for (int i = 0; i < count; ++i) words[i] = static_cast<wchar_t>(i);
        if (!crt_get_wide_string_type_00496b43(CT_CTYPE1, words, count, wide + 1, 0, 0)) return false;
        wide[0] = 0;
        if (crt_character_width_004c78ac > 1)
            walk_multibyte_ranges(info.LeadByte, [&](unsigned i) { narrow[i + 1] = 0x8000; });
        return true;
    }();

    if (ready) {
        crt_wide_classes_004c76a4 = wide + 1;
        crt_character_classes_004c76a0 = narrow + 1;
        if (owned_character_classes_004ca0b0) crt_free_0048f17d(owned_character_classes_004ca0b0);
        owned_character_classes_004ca0b0 = narrow;
        if (owned_wide_classes_004ca0b4) crt_free_0048f17d(owned_wide_classes_004ca0b4);
        owned_wide_classes_004ca0b4 = wide;
    } else {
        crt_free_0048f17d(narrow);
        crt_free_0048f17d(wide);
    }
    crt_free_0048f17d(bytes);
    crt_free_0048f17d(words);
    return ready ? 0 : 1;
}

// 00491104. Sort keys bypass the conversion back to the requested code page.
int __cdecl crt_map_string_00491104(LCID locale, DWORD flags, const char* text, int count,
                                   char* output, int capacity, UINT page, int strict) {
    if (!crt_map_api_004ca08c) {
        if (LCMapStringW(0, LCMAP_LOWERCASE, L"", 1, nullptr, 0)) crt_map_api_004ca08c = 1;
        else if (LCMapStringA(0, LCMAP_LOWERCASE, "", 1, nullptr, 0)) crt_map_api_004ca08c = 2;
        else return 0;
    }
    if (count > 0) {
        int length = 0;
        while (length < count && text[length]) ++length;
        count = length;
    }
    if (crt_map_api_004ca08c == 2) return LCMapStringA(locale, flags, text, count, output, capacity);
    if (crt_map_api_004ca08c != 1) return 0;
    if (!page) page = crt_locale_page_004ca084;
    const int length = MultiByteToWideChar(page, MB_PRECOMPOSED | (strict ? MB_ERR_INVALID_CHARS : 0),
                                          text, count, nullptr, 0);
    if (!length) return 0;
    wchar_t* wide;
    __try { wide = static_cast<wchar_t*>(_alloca(static_cast<std::size_t>(length) * sizeof(wchar_t))); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!MultiByteToWideChar(page, MB_PRECOMPOSED, text, count, wide, length)) return 0;
    const int mapped = LCMapStringW(locale, flags, wide, length, nullptr, 0);
    if (!mapped) return 0;
    if (flags & LCMAP_SORTKEY) {
        if (!capacity) return mapped;
        return mapped <= capacity && LCMapStringW(locale, flags, wide, length,
            reinterpret_cast<wchar_t*>(output), capacity) ? mapped : 0;
    }
    wchar_t* words;
    __try { words = static_cast<wchar_t*>(_alloca(static_cast<std::size_t>(mapped) * sizeof(wchar_t))); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!LCMapStringW(locale, flags, wide, length, words, mapped)) return 0;
    return WideCharToMultiByte(page, WC_COMPOSITECHECK | WC_SEPCHARS, words, mapped,
                               capacity ? output : nullptr, capacity, nullptr, nullptr);
}

namespace {

WORD upper_ascii_word(WORD unit) {
    return unit >= 'a' && unit <= 'z' ? static_cast<WORD>(unit - ('a' - 'A')) : unit;
}

// 0048D7E6. The class table is used only for the byte range.
WORD upper_locale_word(WORD unit) {
    if (unit == 0xffff) return unit;
    const auto locale = crt_ctype_locale_004ca074;
    if (!locale) return upper_ascii_word(unit);
    if (unit < 0x100 && !(crt_wide_classes_004c76a4[unit] & C1_LOWER)) return unit;
    const wchar_t input[]{static_cast<wchar_t>(unit), L'\0'};
    wchar_t output;
    return legacy_crt::map_wide(crt_wide_map_api_004ca090, crt_locale_page_004ca084, locale,
                               LCMAP_UPPERCASE, input, 1, &output, 1, 0) ? output : unit;
}

} // namespace

// 0048D772 uses the same reader count and lock as narrow case conversion.
WORD __cdecl upper_wide_0048d772(WORD unit) {
    if (!crt_ctype_locale_004ca074) return upper_ascii_word(unit);
    InterlockedIncrement(&crt_locale_users_004cb588);
    const bool locked = crt_locale_gate_004cb584 != 0;
    if (locked) {
        InterlockedDecrement(&crt_locale_users_004cb588);
        crt_lock_0048f5fe(19);
    }
    const auto result = upper_locale_word(unit);
    if (locked) crt_unlock_0048f65f(19);
    else InterlockedDecrement(&crt_locale_users_004cb588);
    return result;
}

namespace {

// 00495436. Replace lead bytes with spaces before one-byte case mapping.
void rebuild_multibyte_case() {
    CPINFO info;
    if (!GetCPInfo(crt_multibyte_page_004ca22c, &info)) {
        for (unsigned i = 0; i < 256; ++i) {
            BYTE mapped = 0;
            if (i >= 'A' && i <= 'Z') { crt_multibyte_flags_004ca341[i] |= 0x10; mapped = static_cast<BYTE>(i + 0x20); }
            else if (i >= 'a' && i <= 'z') { crt_multibyte_flags_004ca341[i] |= 0x20; mapped = static_cast<BYTE>(i - 0x20); }
            crt_multibyte_case_004ca240[i] = mapped;
        }
        return;
    }

    char bytes[256], lower[256]{}, upper[256]{};
    WORD types[256]{};
    bytes[0] = ' ';
    for (unsigned i = 1; i < 256; ++i) bytes[i] = static_cast<char>(i);
    walk_multibyte_ranges(info.LeadByte, [&](unsigned i) { bytes[i] = ' '; });
    const auto page = crt_multibyte_page_004ca22c;
    const auto locale = crt_multibyte_lcid_004ca444;
    crt_get_string_type_004969fa(CT_CTYPE1, bytes, 256, types, page, locale, 0);
    crt_map_string_00491104(locale, LCMAP_LOWERCASE, bytes, 256, lower, 256, page, 0);
    crt_map_string_00491104(locale, LCMAP_UPPERCASE, bytes, 256, upper, 256, page, 0);
    for (unsigned i = 0; i < 256; ++i) {
        BYTE mapped = 0;
        if (types[i] & C1_UPPER) { crt_multibyte_flags_004ca341[i] |= 0x10; mapped = static_cast<BYTE>(lower[i]); }
        else if (types[i] & C1_LOWER) { crt_multibyte_flags_004ca341[i] |= 0x20; mapped = static_cast<BYTE>(upper[i]); }
        crt_multibyte_case_004ca240[i] = mapped;
    }
}

} // namespace

// 004951E3. SierraUp and Main use the same five read-only byte profiles.
int crt_set_multibyte_page_004951e3(int request) {
    constexpr int lock = 25;
    crt_lock_0048f5fe(lock);
    UINT page = static_cast<UINT>(request);
    if (request == -2) page = GetOEMCP();
    else if (request == -3) page = GetACP();
    else if (request == -4) page = crt_locale_page_004ca084;
    if (page != crt_multibyte_page_004ca22c) {
        const BYTE* profile = nullptr;
        const auto& profiles = nr2003::core::crt_multibyte_profiles_007602e8;
        for (unsigned offset = 0; offset < sizeof profiles; offset += 48) {
            UINT code;
            std::memcpy(&code, profiles + offset, sizeof code);
            if (code == page) { profile = profiles + offset; break; }
        }
        CPINFO info{};
        if (page && !profile && !GetCPInfo(page, &info)) {
            if (request != -2 && request != -3 && request != -4) {
                crt_unlock_0048f65f(lock);
                return -1;
            }
            page = 0;
        }
        std::memset(crt_multibyte_flags_004ca341, 0, sizeof crt_multibyte_flags_004ca341);
        crt_multibyte_page_004ca22c = page;
        const bool multiple = page && info.MaxCharSize > 1;
        crt_multibyte_enabled_004ca23c = profile || multiple;
        crt_multibyte_lcid_004ca444 = profile || multiple ? multibyte_locale_for_page(page) : 0;
        if (profile) {
            std::memcpy(crt_multibyte_fullwidth_004ca230, profile + 4, sizeof crt_multibyte_fullwidth_004ca230);
            for (unsigned group = 0; group < 4; ++group)
                walk_multibyte_ranges(profile + 16 + group * 8, [group](unsigned i) {
                    crt_multibyte_flags_004ca341[i] |= static_cast<BYTE>(1u << group);
                });
        } else {
            std::memset(crt_multibyte_fullwidth_004ca230, 0, sizeof crt_multibyte_fullwidth_004ca230);
            if (multiple) {
                walk_multibyte_ranges(info.LeadByte, [](unsigned i) { crt_multibyte_flags_004ca341[i] |= 4; });
                for (unsigned i = 1; i < 255; ++i) crt_multibyte_flags_004ca341[i] |= 8;
            }
        }
        rebuild_multibyte_case();
    }
    crt_unlock_0048f65f(lock);
    return 0;
}

struct ExceptionAction {
    DWORD code;
    int signal;
    std::uintptr_t handler;
};

ExceptionAction crt_exception_actions_004c7560[10] = {
    {0xc0000005, 11, 0}, {0xc000001d, 4, 0}, {0xc0000096, 4, 0},
    {0xc000008d, 8, 0}, {0xc000008e, 8, 0}, {0xc000008f, 8, 0}, {0xc0000090, 8, 0},
    {0xc0000091, 8, 0}, {0xc0000092, 8, 0}, {0xc0000093, 8, 0},
};

struct CrtThread {
    DWORD id;
    HANDLE handle;
    int errorNumber;
    DWORD dosError;
    std::byte reserved10[4];
    unsigned randomSeed;
    std::byte reserved18[0x38];
    ExceptionAction* actions;
    EXCEPTION_POINTERS* exceptionInfo;
    int floatCode;
    std::byte reserved5c[4];
    Callback terminateHandler;
    std::byte reserved64[0x10];
};
static_assert(sizeof(CrtThread) == 0x74);
static_assert(offsetof(CrtThread, errorNumber) == 0x08 && offsetof(CrtThread, dosError) == 0x0c);
static_assert(offsetof(CrtThread, actions) == 0x50);
static_assert(offsetof(CrtThread, terminateHandler) == 0x60);

std::uintptr_t crt_interrupt_handler_004ca1ec;
std::uintptr_t crt_break_handler_004ca1f0;
std::uintptr_t crt_abort_handler_004ca1f4;
std::uintptr_t crt_terminate_signal_004ca1f8;
LPTOP_LEVEL_EXCEPTION_FILTER crt_previous_exception_filter_004ca068;

namespace {

// 0048FFC0 plus the caller's thread-id and handle stores.
void initialize_thread(CrtThread* thread) {
    thread->actions = crt_exception_actions_004c7560;
    thread->randomSeed = 1;
    const auto id = GetCurrentThreadId();
    thread->handle = INVALID_HANDLE_VALUE;
    thread->id = id;
}

// 0048FF6C; these failure branches don't undo TLS setup.
bool initialize_tls() {
    crt_initialize_locks_0048f5d5();
    crt_tls_slot_004c73f0 = TlsAlloc();
    if (crt_tls_slot_004c73f0 == TLS_OUT_OF_INDEXES) return false;
    auto* thread = static_cast<CrtThread*>(crt_calloc_004904b3(1, sizeof(CrtThread)));
    if (!thread || !TlsSetValue(crt_tls_slot_004c73f0, thread)) return false;
    initialize_thread(thread);
    return true;
}

// 0048FFD3: TlsGetValue must not change the caller's last error.
CrtThread* current_thread() {
    const auto error = GetLastError();
    auto* thread = static_cast<CrtThread*>(TlsGetValue(crt_tls_slot_004c73f0));
    if (!thread) {
        thread = static_cast<CrtThread*>(crt_calloc_004904b3(1, sizeof(CrtThread)));
        if (!thread || !TlsSetValue(crt_tls_slot_004c73f0, thread)) fatal_crt(0x10);
        else initialize_thread(thread);
    }
    SetLastError(error);
    return thread;
}

// 00490540/0049067E: lookup, reset one-shot handlers, then dispatch.
LONG filter_exception(DWORD code, EXCEPTION_POINTERS* info) {
    auto* thread = current_thread();
    auto* action = thread->actions;
    const auto* end = action + 10;
    while (action != end && action->code != code) ++action;
    if (action == end || !action->handler) return UnhandledExceptionFilter(info);
    const auto handler = action->handler;
    if (handler == 5) {
        action->handler = 0;
        return EXCEPTION_EXECUTE_HANDLER;
    }
    if (handler == 1) return EXCEPTION_CONTINUE_EXECUTION;

    auto* previous = thread->exceptionInfo;
    thread->exceptionInfo = info;
    if (action->signal == 8) {
        for (unsigned i = 3; i < 10; ++i) thread->actions[i].handler = 0;
        const int saved = thread->floatCode;
        switch (action->code) {
        case 0xc000008d: thread->floatCode = 0x82; break;
        case 0xc000008e: thread->floatCode = 0x83; break;
        case 0xc000008f: thread->floatCode = 0x86; break;
        case 0xc0000090: thread->floatCode = 0x81; break;
        case 0xc0000091: thread->floatCode = 0x84; break;
        case 0xc0000092: thread->floatCode = 0x8a; break;
        case 0xc0000093: thread->floatCode = 0x85; break;
        }
        reinterpret_cast<void (__cdecl*)(int, int)>(handler)(8, thread->floatCode);
        thread->floatCode = saved;
    } else {
        action->handler = 0;
        reinterpret_cast<void (__cdecl*)(int)>(handler)(action->signal);
    }
    thread->exceptionInfo = previous;
    return EXCEPTION_CONTINUE_EXECUTION;
}

LONG startup_filter(EXCEPTION_POINTERS* info, DWORD& code) {
    code = info->ExceptionRecord->ExceptionCode;
    return filter_exception(code, info);
}

} // namespace

// 004981BE. A process-wide signal snapshots its handler before taking lock 1.
int crt_raise_signal_004981be(int signal) {
    CrtThread* thread = nullptr;
    std::uintptr_t* slot;
    switch (signal) {
    case 2: slot = &crt_interrupt_handler_004ca1ec; break;
    case 15: slot = &crt_terminate_signal_004ca1f8; break;
    case 21: slot = &crt_break_handler_004ca1f0; break;
    case 22: slot = &crt_abort_handler_004ca1f4; break;
    case 4: case 8: case 11: {
        thread = current_thread();
        auto* action = thread->actions;
        while (action->signal != signal) ++action;
        slot = &action->handler;
        break;
    }
    default: return -1;
    }
    const auto handler = *slot;
    if (!thread) crt_lock_0048f5fe(1);
    if (handler == 1 || handler == 0) {
        if (!thread) crt_unlock_0048f65f(1);
        if (!handler) crt_quick_exit_004901cf(3);
        return 0;
    }

    EXCEPTION_POINTERS* previous = nullptr;
    int savedFloatCode = 0;
    if (thread) {
        previous = thread->exceptionInfo;
        thread->exceptionInfo = nullptr;
    }
    if (signal == 8) {
        savedFloatCode = thread->floatCode;
        thread->floatCode = 0x8c;
        for (unsigned i = 3; i < 10; ++i) thread->actions[i].handler = 0;
        reinterpret_cast<void (__cdecl*)(int, int)>(handler)(signal, thread->floatCode);
        thread->floatCode = savedFloatCode;
    } else {
        *slot = 0;
        if (!thread) crt_unlock_0048f65f(1);
        reinterpret_cast<void (__cdecl*)(int)>(handler)(signal);
    }
    if (thread) thread->exceptionInfo = previous;
    return 0;
}

// 004900DA. Ignore an exception thrown by the terminate callback.
void crt_terminate_handler_004900da() {
    if (current_thread()->terminateHandler) {
        __try {
            current_thread()->terminateHandler();
        } __except (EXCEPTION_EXECUTE_HANDLER) {}
    }
    crt_report_error_00490e59(10);
    crt_raise_signal_004981be(22);
    crt_quick_exit_004901cf(3);
}

// 004910A0. Only the original three-word C++ exception uses terminate here.
LONG WINAPI crt_unhandled_exception_004910a0(EXCEPTION_POINTERS* info) {
    const auto& record = *info->ExceptionRecord;
    if (record.ExceptionCode == 0xe06d7363u && record.NumberParameters == 3 &&
        record.ExceptionInformation[0] == 0x19930520u) {
        crt_terminate_handler_004900da();
        return EXCEPTION_CONTINUE_SEARCH;
    }
    const auto previous = crt_previous_exception_filter_004ca068;
#ifdef _MSC_VER
#pragma warning(suppress : 4996)
#endif
    if (previous && !IsBadCodePtr(reinterpret_cast<FARPROC>(previous))) return previous(info);
    return EXCEPTION_CONTINUE_SEARCH;
}

void __cdecl crt_install_exception_filter_004910e6() {
    crt_previous_exception_filter_004ca068 = SetUnhandledExceptionFilter(crt_unhandled_exception_004910a0);
}

void __cdecl crt_restore_exception_filter_004910f7() {
    SetUnhandledExceptionFilter(crt_previous_exception_filter_004ca068);
}

Callback const crt_terminators_004bf270[2]{nullptr, crt_restore_exception_filter_004910f7};

struct IoSlot {
    HANDLE volatile handle;
    volatile BYTE flags;
    BYTE pipeLookahead;
    std::byte reserved06[2];
    volatile LONG lockInitialized;
    CRITICAL_SECTION lock;
};
static_assert(sizeof(IoSlot) == 0x24);
static_assert(offsetof(IoSlot, flags) == 0x04 && offsetof(IoSlot, pipeLookahead) == 0x05 &&
              offsetof(IoSlot, lockInitialized) == 0x08 && offsetof(IoSlot, lock) == 0x0c);
IoSlot* crt_io_blocks_004ca460[64];
int crt_io_count_004ca560;

struct CrtStream {
    char* cursor;
    int count;
    char* buffer;
    int flags, descriptor, singleByte, size;
    char* temporaryName;
};
static_assert(sizeof(CrtStream) == 0x20 && offsetof(CrtStream, descriptor) == 0x10);
static_assert(offsetof(CrtStream, count) == 0x04 && offsetof(CrtStream, buffer) == 0x08 &&
              offsetof(CrtStream, flags) == 0x0c && offsetof(CrtStream, singleByte) == 0x14 &&
              offsetof(CrtStream, size) == 0x18 && offsetof(CrtStream, temporaryName) == 0x1c);

char crt_stdin_buffer_004ca580[4096];
CrtStream crt_standard_streams_004c6ff8[20]{
    {crt_stdin_buffer_004ca580, 0, crt_stdin_buffer_004ca580, 0x101, 0, 0, 4096, nullptr},
    {nullptr, 0, nullptr, 2, 1, 0, 0, nullptr},
    {nullptr, 0, nullptr, 2, 2, 0, 0, nullptr},
};
int crt_stream_count_004cb580;
CrtStream** crt_streams_004ca574;
FILETIME crt_clock_base_004c9eb0;

// 0048E8F0. The first 20 slots point into the original standard stream table.
void __cdecl crt_initialize_streams_0048e8f0() {
    if (!crt_stream_count_004cb580) crt_stream_count_004cb580 = 512;
    else if (crt_stream_count_004cb580 < 20) crt_stream_count_004cb580 = 20;
    crt_streams_004ca574 = static_cast<CrtStream**>(crt_calloc_004904b3(crt_stream_count_004cb580, sizeof(CrtStream*)));
    if (!crt_streams_004ca574) {
        crt_stream_count_004cb580 = 20;
        crt_streams_004ca574 = static_cast<CrtStream**>(crt_calloc_004904b3(20, sizeof(CrtStream*)));
        if (!crt_streams_004ca574) fatal_crt(0x1a);
    }
    for (unsigned i = 0; i < 20; ++i) crt_streams_004ca574[i] = crt_standard_streams_004c6ff8 + i;
    for (unsigned i = 0; i < 3; ++i) {
        const auto handle = crt_io_blocks_004ca460[0][i].handle;
        if (!handle || handle == INVALID_HANDLE_VALUE) crt_standard_streams_004c6ff8[i].descriptor = -1;
    }
}

namespace {

struct DynamicCrtStream {
    CrtStream stream;
    CRITICAL_SECTION lock;
};
static_assert(sizeof(DynamicCrtStream) == 0x38 && offsetof(DynamicCrtStream, lock) == 0x20);

constexpr int streamRead = 0x01, streamWrite = 0x02, streamInlineBuffer = 0x04,
              streamOwnedBuffer = 0x08, streamEof = 0x10, streamError = 0x20,
              streamString = 0x40, streamUpdate = 0x80, streamUserBuffer = 0x100,
              streamSetBuffer = 0x400, streamCtrlZ = 0x2000, streamCommit = 0x4000;
constexpr int streamActive = streamRead | streamWrite | streamUpdate;
constexpr int streamTableLock = 2, firstStreamLock = 28;
constexpr int streamLargeBuffer = streamOwnedBuffer | streamUserBuffer;
constexpr int streamAnyBuffer = streamLargeBuffer | streamInlineBuffer;
constexpr int defaultStreamBufferSize = 0x1000, seekStreamBufferSize = 0x200;
constexpr BYTE ioOpen = 0x01, ioEof = 0x02, ioCrLf = 0x04, ioPipe = 0x08,
               ioAppend = 0x20, ioDevice = 0x40, ioText = 0x80;

volatile DWORD crt_stream_activity_004c9e68;
volatile DWORD crt_default_stream_flags_004ca1e0;
volatile DWORD crt_default_file_mode_004ca200;
volatile DWORD crt_file_creation_mask_004c9f18;

void set_io_errors(int error, DWORD dosError) {
    auto& thread = *current_thread();
    thread.errorNumber = error;
    thread.dosError = dosError;
}

// 0049042E uses the first match in the ordered table at 004C73F8.
void map_io_error_0049042e(DWORD error) {
    struct Error { DWORD win32; int crt; };
    constexpr static Error errors[]{
        {1,22}, {2,2}, {3,2}, {4,24}, {5,13}, {6,9}, {7,12}, {8,12}, {9,12},
        {10,7}, {11,8}, {12,22}, {13,22}, {15,2}, {16,13}, {17,18}, {18,2},
        {33,13}, {53,2}, {65,13}, {67,2}, {80,17}, {82,13}, {83,13}, {87,22},
        {89,11}, {108,13}, {109,32}, {112,28}, {114,9}, {6,22}, {128,10},
        {129,10}, {130,9}, {131,22}, {132,13}, {145,41}, {158,13}, {161,2},
        {164,11}, {167,13}, {183,17}, {206,2}, {215,11}, {1816,12},
    };
    for (const auto& entry : errors) {
        if (entry.win32 == error) {
            set_io_errors(entry.crt, error);
            return;
        }
    }
    set_io_errors(error >= 19 && error <= 36 ? 13 : error >= 188 && error <= 202 ? 8 : 22, error);
}

IoSlot& io_slot(unsigned fd) {
    return crt_io_blocks_004ca460[fd / 32][fd % 32];
}

bool is_open_descriptor(unsigned fd) {
    return fd < static_cast<unsigned>(crt_io_count_004ca560) && (io_slot(fd).flags & ioOpen);
}

// 00496F68 / 00496FC7: initialize each descriptor lock under the CRT lock table.
void lock_descriptor_00496f68(unsigned fd) {
    auto& slot = io_slot(fd);
    if (!slot.lockInitialized) {
        crt_lock_0048f5fe(17);
        if (!slot.lockInitialized) {
            InitializeCriticalSection(&slot.lock);
            slot.lockInitialized = 1;
        }
        crt_unlock_0048f65f(17);
    }
    EnterCriticalSection(&io_slot(fd).lock);
}

void unlock_descriptor_00496fc7(unsigned fd) {
    LeaveCriticalSection(&io_slot(fd).lock);
}

HANDLE descriptor_handle_00496f26(unsigned fd) {
    if (is_open_descriptor(fd)) return io_slot(fd).handle;
    set_io_errors(9, 0);
    return INVALID_HANDLE_VALUE;
}

// 00496EA7: detaching these three descriptors can clear Win32's std handles.
void detach_descriptor_handle_00496ea7(unsigned fd) {
    if (!is_open_descriptor(fd) || io_slot(fd).handle == INVALID_HANDLE_VALUE) {
        set_io_errors(9, 0);
        return;
    }
    if (crt_error_mode_004c6de4 == 1 && fd < 3) SetStdHandle(STD_INPUT_HANDLE - fd, nullptr);
    io_slot(fd).handle = INVALID_HANDLE_VALUE;
}

// 004916B0: stdout and stderr may share one OS handle.
int close_descriptor_locked_004916b0(unsigned fd) {
    DWORD error = 0;
    if (descriptor_handle_00496f26(fd) != INVALID_HANDLE_VALUE) {
        bool shared = false;
        if (fd == 1 || fd == 2) {
            const auto stderrHandle = descriptor_handle_00496f26(2);
            shared = descriptor_handle_00496f26(1) == stderrHandle;
        }
        if (!shared && !CloseHandle(descriptor_handle_00496f26(fd))) error = GetLastError();
    }
    detach_descriptor_handle_00496ea7(fd);
    io_slot(fd).flags = 0;
    if (!error) return 0;
    map_io_error_0049042e(error);
    return -1;
}

int close_descriptor_00491653(unsigned fd) {
    if (!is_open_descriptor(fd)) {
        set_io_errors(9, 0);
        return -1;
    }
    lock_descriptor_00496f68(fd);
    const auto result = close_descriptor_locked_004916b0(fd);
    unlock_descriptor_00496fc7(fd);
    return result;
}

// 00494E3D: a successful seek clears the descriptor's Ctrl-Z marker.
int seek_descriptor_locked_00494e3d(unsigned fd, LONG offset, DWORD origin) {
    const auto handle = descriptor_handle_00496f26(fd);
    if (handle == INVALID_HANDLE_VALUE) {
        current_thread()->errorNumber = 9;
        return -1;
    }
    const auto position = SetFilePointer(handle, offset, nullptr, origin);
    if (position == INVALID_SET_FILE_POINTER) {
        if (const auto error = GetLastError()) {
            map_io_error_0049042e(error);
            return -1;
        }
    }
    io_slot(fd).flags &= static_cast<BYTE>(~ioEof);
    return static_cast<int>(position);
}

// 00494DD8 checks the open bit before taking the descriptor lock.
int seek_descriptor_00494dd8(unsigned fd, LONG offset, DWORD origin) {
    if (!is_open_descriptor(fd)) {
        set_io_errors(9, 0);
        return -1;
    }
    lock_descriptor_00496f68(fd);
    const auto result = seek_descriptor_locked_00494e3d(fd, offset, origin);
    unlock_descriptor_00496fc7(fd);
    return result;
}

// 00492FE1: read the original bytes, then translate text in place.
int read_descriptor_locked_00492fe1(unsigned fd, char* buffer, DWORD size) {
    if (!size) return 0;
    auto& slot = io_slot(fd);
    if (slot.flags & ioEof) return 0;

    auto* start = buffer;
    DWORD prefix = 0;
    if ((slot.flags & (ioPipe | ioDevice)) && slot.pipeLookahead != '\n') {
        *start++ = static_cast<char>(slot.pipeLookahead);
        slot.pipeLookahead = '\n';
        --size;
        prefix = 1;
    }

    DWORD received;
    if (!ReadFile(slot.handle, start, size, &received, nullptr)) {
        const auto error = GetLastError();
        if (error == ERROR_BROKEN_PIPE) return 0;
        if (error == ERROR_ACCESS_DENIED) set_io_errors(9, error);
        else map_io_error_0049042e(error);
        return -1;
    }
    if (!(slot.flags & ioText)) return static_cast<int>(prefix + received);

    if (received && *buffer == '\n') slot.flags |= ioCrLf;
    else slot.flags &= static_cast<BYTE>(~ioCrLf);
    const auto* end = buffer + (prefix + received);
    auto* out = buffer;
    for (const auto* in = buffer; in < end;) {
        const char byte = *in++;
        if (byte == '\x1a') {
            if (!(slot.flags & ioDevice)) slot.flags |= ioEof;
            break;
        }
        if (byte != '\r') {
            *out++ = byte;
        } else if (in < end) {
            if (*in == '\n') {
                *out++ = '\n';
                ++in;
            } else {
                *out++ = '\r';
            }
        } else {
            char next;
            // A failed peek leaves the CR in the result, without setting CRT errors.
            if ((!ReadFile(slot.handle, &next, 1, &received, nullptr) && GetLastError()) || !received) {
                *out++ = '\r';
            } else if (slot.flags & (ioPipe | ioDevice)) {
                *out++ = next == '\n' ? '\n' : '\r';
                if (next != '\n') slot.pipeLookahead = static_cast<BYTE>(next);
            } else if (out == buffer && next == '\n') {
                *out++ = '\n';
            } else {
                // Leave a peeked byte for the next disk read unless this call needs it to make progress.
                seek_descriptor_locked_00494e3d(fd, -1, FILE_CURRENT);
                if (next != '\n') *out++ = '\r';
            }
        }
    }
    return static_cast<int>(reinterpret_cast<std::uintptr_t>(out) - reinterpret_cast<std::uintptr_t>(buffer));
}

int read_descriptor_00492f7c(unsigned fd, char* buffer, DWORD size) {
    if (!is_open_descriptor(fd)) {
        set_io_errors(9, 0);
        return -1;
    }
    lock_descriptor_00496f68(fd);
    const auto result = read_descriptor_locked_00492fe1(fd, buffer, size);
    unlock_descriptor_00496fc7(fd);
    return result;
}

// 00494F15: count inserted CR bytes separately, including in a short final write.
int write_descriptor_locked_00494f15(unsigned fd, const char* input, DWORD size) {
    if (!size) return 0;
    auto& slot = io_slot(fd);
    if (slot.flags & ioAppend) seek_descriptor_locked_00494e3d(fd, 0, FILE_END);

    DWORD total = 0, inserted = 0, error = 0;
    if (slot.flags & ioText) {
        const auto* cursor = input;
        const auto* limit = input + size;
        char translated[0x401]; // A CR/LF pair can cross the 0x400-byte batch boundary.
        do {
            auto* out = translated;
            do {
                const auto byte = *cursor++;
                if (byte == '\n') {
                    *out++ = '\r';
                    ++inserted;
                }
                *out++ = byte;
            } while (cursor != limit && out - translated < 0x400);
            const auto count = static_cast<DWORD>(out - translated);
            DWORD written;
            if (!WriteFile(slot.handle, translated, count, &written, nullptr)) {
                error = GetLastError();
                break;
            }
            total += written;
            if (written < count) break;
        } while (cursor != limit);
    } else {
        DWORD written;
        if (WriteFile(slot.handle, input, size, &written, nullptr)) total = written;
        else error = GetLastError();
    }

    if (total) return static_cast<int>(total - inserted);
    if (error) {
        if (error == ERROR_ACCESS_DENIED) set_io_errors(9, error);
        else map_io_error_0049042e(error);
    } else {
        if ((slot.flags & ioDevice) && *input == '\x1a') return 0;
        set_io_errors(28, 0);
    }
    return -1;
}

int write_descriptor_00494eb0(unsigned fd, const char* input, DWORD size) {
    if (!is_open_descriptor(fd)) {
        set_io_errors(9, 0);
        return -1;
    }
    lock_descriptor_00496f68(fd);
    const auto result = write_descriptor_locked_00494f15(fd, input, size);
    unlock_descriptor_00496fc7(fd);
    return result;
}

// 00496FE9: commit rechecks the open bit under the lock. Only a Win32
// failure with a nonzero last error replaces the thread's DOS error.
int commit_descriptor_00496fe9(unsigned fd) {
    if (!is_open_descriptor(fd)) {
        current_thread()->errorNumber = 9;
        return -1;
    }
    lock_descriptor_00496f68(fd);
    int result = 0;
    if (!(io_slot(fd).flags & ioOpen)) {
        current_thread()->errorNumber = 9;
        result = -1;
    } else if (!FlushFileBuffers(descriptor_handle_00496f26(fd))) {
        if (const auto error = GetLastError()) {
            set_io_errors(9, error);
            result = -1;
        }
    }
    unlock_descriptor_00496fc7(fd);
    return result;
}

// 0048E9AC / 0048E9FE select by row address. The all-stream walk uses
// the index-based pair at 0048E9DB / 0048EA2D instead.
int stream_lock_index(CrtStream* stream) {
    const auto offset = reinterpret_cast<std::uintptr_t>(stream) -
                        reinterpret_cast<std::uintptr_t>(crt_standard_streams_004c6ff8);
    return offset <= 19 * sizeof(CrtStream) ? static_cast<int>(offset / sizeof(CrtStream)) : 20;
}

CRITICAL_SECTION& dynamic_stream_lock(CrtStream* stream) {
    return reinterpret_cast<DynamicCrtStream*>(stream)->lock;
}

void lock_stream(int index, CrtStream* stream) {
    if (index < 20) crt_lock_0048f5fe(firstStreamLock + index);
    else EnterCriticalSection(&dynamic_stream_lock(stream));
}

void unlock_stream(int index, CrtStream* stream) {
    if (index < 20) crt_unlock_0048f65f(firstStreamLock + index);
    else LeaveCriticalSection(&dynamic_stream_lock(stream));
}

// 0049178C: flush only pending buffered output, then reset the cursor and count.
int flush_stream_buffer_0049178c(CrtStream& stream) {
    int result = 0;
    if ((stream.flags & (streamRead | streamWrite)) == streamWrite &&
        (stream.flags & (streamOwnedBuffer | streamUserBuffer))) {
        const auto pending = static_cast<int>(reinterpret_cast<std::uintptr_t>(stream.cursor) -
                                              reinterpret_cast<std::uintptr_t>(stream.buffer));
        if (pending > 0) {
            if (write_descriptor_00494eb0(static_cast<unsigned>(stream.descriptor), stream.buffer,
                                          static_cast<DWORD>(pending)) != pending) {
                stream.flags |= streamError;
                result = -1;
            } else if (stream.flags & streamUpdate) {
                stream.flags &= ~streamWrite;
            }
        }
    }
    stream.count = 0;
    stream.cursor = stream.buffer;
    return result;
}

// 0049707C: the private heap owns the default buffer, but not the inline fallback.
void allocate_stream_buffer_0049707c(CrtStream& stream) {
    crt_stream_activity_004c9e68 = crt_stream_activity_004c9e68 + 1;
    stream.buffer = static_cast<char*>(crt_allocate_0048f0f1(defaultStreamBufferSize));
    if (stream.buffer) {
        stream.flags |= streamOwnedBuffer;
        stream.size = defaultStreamBufferSize;
    } else {
        stream.flags |= streamInlineBuffer;
        stream.buffer = reinterpret_cast<char*>(&stream.singleByte);
        stream.size = 2;
    }
    stream.count = 0;
    stream.cursor = stream.buffer;
}

// 00491895: refill the buffer and return its first byte as an unsigned value.
int refill_stream_00491895(CrtStream& stream) {
    if (!(stream.flags & streamActive) || (stream.flags & streamString)) return -1;
    if (stream.flags & streamWrite) {
        stream.flags |= streamError;
        return -1;
    }
    stream.flags |= streamRead;
    if (stream.flags & streamAnyBuffer) stream.cursor = stream.buffer;
    else allocate_stream_buffer_0049707c(stream);
    const auto received = read_descriptor_00492f7c(static_cast<unsigned>(stream.descriptor), stream.buffer,
                                                  static_cast<DWORD>(stream.size));
    stream.count = received;
    if (received == 0 || received == -1) {
        stream.flags |= received == 0 ? streamEof : streamError;
        stream.count = 0;
        return -1;
    }
    // For descriptor -1, the native sentinel at 004C75E8 has zero flags.
    if (!(stream.flags & (streamWrite | streamUpdate)) && stream.descriptor != -1 &&
        (io_slot(static_cast<unsigned>(stream.descriptor)).flags & (ioText | ioEof)) == (ioText | ioEof)) {
        stream.flags |= streamCtrlZ;
    }
    if (stream.size == seekStreamBufferSize && (stream.flags & streamOwnedBuffer) && !(stream.flags & streamSetBuffer)) {
        stream.size = defaultStreamBufferSize;
    }
    stream.count = static_cast<int>(static_cast<DWORD>(received) - 1);
    return static_cast<unsigned char>(*stream.cursor++);
}

// 0048E53B: account for unread bytes and text translation at the OS position.
LONG tell_stream_locked_0048e53b(CrtStream& stream) {
    const auto fd = static_cast<unsigned>(stream.descriptor);
    if (stream.count < 0) stream.count = 0;
    const auto position = seek_descriptor_00494dd8(fd, 0, FILE_CURRENT);
    if (position < 0) return -1;
    if (!(stream.flags & streamLargeBuffer)) return position - stream.count;

    const auto used = reinterpret_cast<std::uintptr_t>(stream.cursor) - reinterpret_cast<std::uintptr_t>(stream.buffer);
    DWORD consumed = static_cast<DWORD>(used);
    if (stream.flags & (streamRead | streamWrite)) {
        if (io_slot(fd).flags & ioText) {
            for (auto* byte = stream.buffer; byte < stream.cursor; ++byte) {
                if (*byte == '\n') ++consumed;
            }
        }
    } else if (!(stream.flags & streamUpdate)) {
        current_thread()->errorNumber = 22;
        return -1;
    }
    if (position == 0) return static_cast<LONG>(consumed);
    if (!(stream.flags & streamRead)) return static_cast<LONG>(position + consumed);
    if (!stream.count) return position;

    DWORD buffered = static_cast<DWORD>(used) + static_cast<DWORD>(stream.count);
    if (io_slot(fd).flags & ioText) {
        if (seek_descriptor_00494dd8(fd, 0, FILE_END) == position) {
            const auto* end = stream.buffer + buffered;
            for (auto* byte = stream.buffer; byte < end; ++byte) {
                if (*byte == '\n') ++buffered;
            }
            if (stream.flags & streamCtrlZ) ++buffered;
        } else {
            seek_descriptor_00494dd8(fd, position, FILE_BEGIN);
            buffered = buffered <= seekStreamBufferSize && (stream.flags & streamOwnedBuffer) &&
                       !(stream.flags & streamSetBuffer) ? seekStreamBufferSize : static_cast<DWORD>(stream.size);
            if (io_slot(fd).flags & ioCrLf) ++buffered;
        }
    }
    return static_cast<LONG>(position - buffered + consumed);
}

// 0048E6C8: turn a relative stream offset into an absolute descriptor offset.
int seek_stream_locked_0048e6c8(CrtStream& stream, LONG offset, int origin) {
    if (!(stream.flags & streamActive) || (origin != FILE_BEGIN && origin != FILE_CURRENT && origin != FILE_END)) {
        current_thread()->errorNumber = 22;
        return -1;
    }
    stream.flags &= ~streamEof;
    if (origin == FILE_CURRENT) {
        offset = static_cast<LONG>(static_cast<DWORD>(offset) + static_cast<DWORD>(tell_stream_locked_0048e53b(stream)));
        origin = FILE_BEGIN;
    }
    flush_stream_buffer_0049178c(stream);
    if (stream.flags & streamUpdate) {
        stream.flags &= ~(streamRead | streamWrite);
    } else if ((stream.flags & streamRead) && (stream.flags & streamOwnedBuffer) && !(stream.flags & streamSetBuffer)) {
        stream.size = seekStreamBufferSize;
    }
    return seek_descriptor_00494dd8(static_cast<unsigned>(stream.descriptor), offset, static_cast<DWORD>(origin)) == -1
        ? -1 : 0;
}

// 0048DB33: copy buffered bytes first, then read whole buffer-sized blocks directly.
std::size_t read_stream_locked_0048db33(void* output, std::size_t size, std::size_t count, CrtStream& stream) {
    const auto total = size * count; // The native size_t product wraps at 32 bits.
    if (!total) return 0;
    auto remaining = total;
    auto* out = static_cast<char*>(output);
    auto block = static_cast<std::size_t>(stream.flags & streamAnyBuffer ? stream.size : defaultStreamBufferSize);
    do {
        if ((stream.flags & streamAnyBuffer) && stream.count != 0) {
            const auto available = static_cast<std::size_t>(stream.count);
            const auto copied = remaining < available ? remaining : available;
            std::memmove(out, stream.cursor, copied);
            stream.count = static_cast<int>(static_cast<std::size_t>(stream.count) - copied);
            stream.cursor += copied;
            remaining -= copied;
            out += copied;
        } else if (remaining >= block) {
            const auto requested = block ? remaining - remaining % block : remaining;
            const auto received = read_descriptor_00492f7c(static_cast<unsigned>(stream.descriptor), out,
                                                            static_cast<DWORD>(requested));
            if (received == 0 || received == -1) {
                stream.flags |= received == 0 ? streamEof : streamError;
                return (total - remaining) / size;
            }
            const auto copied = static_cast<std::size_t>(received);
            remaining -= copied;
            out += copied;
        } else {
            const auto byte = refill_stream_00491895(stream);
            if (byte == -1) return (total - remaining) / size;
            *out++ = static_cast<char>(byte);
            --remaining;
            block = static_cast<std::size_t>(stream.size);
        }
    } while (remaining);
    return count;
}

int flush_stream_0049175e(CrtStream& stream) {
    if (flush_stream_buffer_0049178c(stream) != 0) return -1;
    if ((stream.flags & streamCommit) &&
        commit_descriptor_00496fe9(static_cast<unsigned>(stream.descriptor)) != 0) return -1;
    return 0;
}

// 004917F1: mode 1 counts successful flushes; mode 0 reports any output failure.
int flush_streams_004917f1(int mode) {
    int result = 0;
    crt_lock_0048f5fe(streamTableLock);
    for (int i = 0; i < crt_stream_count_004cb580; ++i) {
        auto* stream = crt_streams_004ca574[i];
        if (!stream || !(stream->flags & streamActive)) continue;
        lock_stream(i, stream);
        stream = crt_streams_004ca574[i];
        if (stream->flags & streamActive) {
            if (mode == 1) {
                if (flush_stream_0049175e(*stream) != -1) ++result;
            } else if (mode == 0 && (stream->flags & streamWrite)) {
                if (flush_stream_0049175e(*stream) == -1) result = -1;
            }
        }
        unlock_stream(i, crt_streams_004ca574[i]);
    }
    crt_unlock_0048f65f(streamTableLock);
    return result;
}

int flush_all_streams_004917e8() {
    return flush_streams_004917f1(1);
}

void release_stream_buffer_00491733(CrtStream& stream) {
    if (!(stream.flags & streamActive) || !(stream.flags & streamOwnedBuffer)) return;
    crt_free_0048f17d(stream.buffer);
    stream.flags &= ~(streamOwnedBuffer | streamSetBuffer);
    stream.cursor = nullptr;
    stream.buffer = nullptr;
    stream.count = 0;
}

int close_stream_locked_0048d8b6(CrtStream& stream) {
    int result = -1;
    if (stream.flags & streamActive) {
        result = flush_stream_buffer_0049178c(stream);
        release_stream_buffer_00491733(stream);
        if (close_descriptor_00491653(static_cast<unsigned>(stream.descriptor)) < 0) result = -1;
        else if (stream.temporaryName) {
            crt_free_0048f17d(stream.temporaryName);
            stream.temporaryName = nullptr;
        }
    }
    stream.flags = 0;
    return result;
}

int close_stream_0048d885(CrtStream* stream) {
    if (stream->flags & streamString) {
        stream->flags = 0;
        return -1;
    }
    const auto index = stream_lock_index(stream);
    lock_stream(index, stream);
    const auto result = close_stream_locked_0048d8b6(*stream);
    unlock_stream(index, stream);
    return result;
}

// 00496D08 returns a free descriptor with its lock held.
int reserve_descriptor_00496d08() {
    crt_lock_0048f5fe(18);
    int result = -1;
    for (unsigned block = 0; block < std::size(crt_io_blocks_004ca460); ++block) {
        if (!crt_io_blocks_004ca460[block]) {
            auto* slots = static_cast<IoSlot*>(crt_allocate_0048f0f1(32 * sizeof(IoSlot)));
            if (!slots) break;
            crt_io_count_004ca560 += 32;
            crt_io_blocks_004ca460[block] = slots;
            for (unsigned i = 0; i < 32; ++i) {
                slots[i].flags = 0;
                slots[i].handle = INVALID_HANDLE_VALUE;
                slots[i].lockInitialized = 0;
                slots[i].pipeLookahead = '\n';
            }
            result = static_cast<int>(block * 32);
            lock_descriptor_00496f68(result);
            break;
        }
        for (unsigned i = 0; i < 32; ++i) {
            const auto fd = block * 32 + i;
            if (io_slot(fd).flags & ioOpen) continue;
            lock_descriptor_00496f68(fd);
            if (!(io_slot(fd).flags & ioOpen)) {
                io_slot(fd).handle = INVALID_HANDLE_VALUE;
                result = static_cast<int>(fd);
                break;
            }
            unlock_descriptor_00496fc7(fd);
        }
        if (result >= 0) break;
    }
    crt_unlock_0048f65f(18);
    return result;
}

// 00492EB4 keeps the stream lock held until the caller publishes the open result.
CrtStream* reserve_stream_00492eb4() {
    crt_lock_0048f5fe(streamTableLock);
    CrtStream* result = nullptr;
    for (int i = 0; i < crt_stream_count_004cb580; ++i) {
        auto* stream = crt_streams_004ca574[i];
        if (stream) {
            if (stream->flags & streamActive) continue;
            lock_stream(i, stream);
            stream = crt_streams_004ca574[i];
            if (stream->flags & streamActive) {
                unlock_stream(i, stream);
                continue;
            }
        } else {
            auto* storage = static_cast<DynamicCrtStream*>(crt_allocate_0048f0f1(sizeof(DynamicCrtStream)));
            crt_streams_004ca574[i] = storage ? &storage->stream : nullptr;
            if (!storage) break;
            InitializeCriticalSection(&storage->lock);
            EnterCriticalSection(&storage->lock);
            stream = &storage->stream;
        }
        stream->descriptor = -1;
        stream->count = stream->flags = 0;
        stream->buffer = stream->cursor = stream->temporaryName = nullptr;
        result = stream;
        break;
    }
    crt_unlock_0048f65f(streamTableLock);
    return result;
}

// 0049837D keeps the original offset and writes explicit zeros when growing.
int resize_descriptor_0049837d(unsigned fd, LONG length) {
    const auto saved = seek_descriptor_locked_00494e3d(fd, 0, FILE_CURRENT);
    if (saved == -1) return -1;
    const auto end = seek_descriptor_locked_00494e3d(fd, 0, FILE_END);
    if (end == -1) return -1;
    auto remaining = static_cast<LONG>(static_cast<DWORD>(length) - static_cast<DWORD>(end));
    int status = 0;
    if (remaining > 0) {
        char zeroes[0x1000]{};
        auto& slot = io_slot(fd);
        const auto text = slot.flags & ioText;
        slot.flags &= static_cast<BYTE>(~ioText);
        while (remaining > 0) {
            const auto count = remaining < 0x1000 ? remaining : 0x1000;
            const auto written = write_descriptor_locked_00494f15(fd, zeroes, static_cast<DWORD>(count));
            if (written == -1) {
                if (current_thread()->dosError == ERROR_ACCESS_DENIED) current_thread()->errorNumber = 13;
                status = -1;
                break;
            }
            remaining -= written;
        }
        slot.flags = static_cast<BYTE>((slot.flags & ~ioText) | text);
    } else if (remaining < 0) {
        seek_descriptor_locked_00494e3d(fd, length, FILE_BEGIN);
        if (!SetEndOfFile(descriptor_handle_00496f26(fd))) {
            current_thread()->errorNumber = 13;
            current_thread()->dosError = GetLastError();
            status = -1;
        }
    }
    seek_descriptor_locked_00494e3d(fd, saved, FILE_BEGIN);
    return status;
}

// 004973F4 publishes the handle before the descriptor flags.
int open_descriptor_004973f4(const char* path, unsigned flags, unsigned sharing, unsigned permissions) {
    SECURITY_ATTRIBUTES security{sizeof security, nullptr, !(flags & _O_NOINHERIT)};
    BYTE slotFlags = ioOpen;
    if (flags & _O_NOINHERIT) slotFlags |= 0x10;
    if (!(flags & _O_BINARY) && ((flags & _O_TEXT) || crt_default_file_mode_004ca200 != _O_BINARY)) {
        slotFlags |= ioText;
    }

    DWORD access;
    switch (flags & 3) {
    case _O_RDONLY: access = GENERIC_READ; break;
    case _O_WRONLY: access = GENERIC_WRITE; break;
    case _O_RDWR: access = GENERIC_READ | GENERIC_WRITE; break;
    default: set_io_errors(22, 0); return -1;
    }
    DWORD share;
    switch (sharing) {
    case _SH_DENYRW: share = 0; break;
    case _SH_DENYWR: share = FILE_SHARE_READ; break;
    case _SH_DENYRD: share = FILE_SHARE_WRITE; break;
    case _SH_DENYNO: share = FILE_SHARE_READ | FILE_SHARE_WRITE; break;
    default: set_io_errors(22, 0); return -1;
    }
    DWORD creation;
    switch (flags & (_O_CREAT | _O_TRUNC | _O_EXCL)) {
    case 0: case _O_EXCL: creation = OPEN_EXISTING; break;
    case _O_CREAT: creation = OPEN_ALWAYS; break;
    case _O_TRUNC: case _O_TRUNC | _O_EXCL: creation = TRUNCATE_EXISTING; break;
    case _O_CREAT | _O_TRUNC: creation = CREATE_ALWAYS; break;
    default: creation = CREATE_NEW; break;
    }

    DWORD attributes = FILE_ATTRIBUTE_NORMAL;
    if ((flags & _O_CREAT) && !(permissions & ~crt_file_creation_mask_004c9f18 & 0x80)) {
        attributes = FILE_ATTRIBUTE_READONLY;
    }
    if (flags & _O_TEMPORARY) {
        access |= DELETE;
        attributes |= FILE_FLAG_DELETE_ON_CLOSE;
    }
    if (flags & _O_SHORT_LIVED) attributes |= FILE_ATTRIBUTE_TEMPORARY;
    if (flags & _O_SEQUENTIAL) attributes |= FILE_FLAG_SEQUENTIAL_SCAN;
    else if (flags & _O_RANDOM) attributes |= FILE_FLAG_RANDOM_ACCESS;

    const int fd = reserve_descriptor_00496d08();
    if (fd == -1) {
        set_io_errors(24, 0);
        return -1;
    }

    const auto file = CreateFileA(path, access, share, &security, creation, attributes, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        map_io_error_0049042e(GetLastError());
        unlock_descriptor_00496fc7(fd);
        return -1;
    }
    const auto type = GetFileType(file);
    if (type == FILE_TYPE_UNKNOWN) {
        CloseHandle(file);
        map_io_error_0049042e(GetLastError());
        unlock_descriptor_00496fc7(fd);
        return -1;
    }
    if (type == FILE_TYPE_CHAR) slotFlags |= ioDevice;
    else if (type == FILE_TYPE_PIPE) slotFlags |= ioPipe;
    if (fd < crt_io_count_004ca560 && io_slot(fd).handle == INVALID_HANDLE_VALUE) {
        if (crt_error_mode_004c6de4 == 1 && fd < 3) SetStdHandle(STD_INPUT_HANDLE - fd, file);
        io_slot(fd).handle = file;
    } else {
        set_io_errors(9, 0);
    }
    io_slot(fd).flags = slotFlags;

    const bool seekable = !(slotFlags & (ioDevice | ioPipe));
    int result = fd;
    if (seekable && (slotFlags & ioText) && (flags & _O_RDWR)) {
        const auto last = seek_descriptor_locked_00494e3d(fd, -1, FILE_END);
        if (last == -1) {
            if (current_thread()->dosError != ERROR_NEGATIVE_SEEK) result = -1;
        } else {
            char byte = 0;
            if (read_descriptor_locked_00492fe1(fd, &byte, 1) == 0 && byte == '\x1a' &&
                resize_descriptor_0049837d(fd, last) == -1) {
                result = -1;
            } else if (seek_descriptor_locked_00494e3d(fd, 0, FILE_BEGIN) == -1) {
                result = -1;
            }
        }
        if (result == -1) close_descriptor_00491653(fd);
    }
    if (result != -1 && seekable && (flags & _O_APPEND)) io_slot(fd).flags |= ioAppend;
    unlock_descriptor_00496fc7(fd);
    return result;
}

// 00492D44 still opens with the parsed flags after an invalid suffix.
CrtStream* open_locked_stream_00492d44(const char* path, const volatile char* mode,
                                      unsigned sharing, CrtStream* stream) {
    unsigned flags;
    int streamFlags = crt_default_stream_flags_004ca1e0;
    switch (*mode) {
    case 'r': flags = _O_RDONLY; streamFlags |= streamRead; break;
    case 'w': flags = _O_WRONLY | _O_CREAT | _O_TRUNC; streamFlags |= streamWrite; break;
    case 'a': flags = _O_WRONLY | _O_CREAT | _O_APPEND; streamFlags |= streamWrite; break;
    default: return nullptr;
    }
    bool valid = true, commitSelected = false, accessSelected = false;
    for (;;) {
        const auto option = *++mode;
        if (!option || !valid) break;
        switch (option) {
        case '+':
            if (flags & _O_RDWR) valid = false;
            else {
                flags = (flags & ~_O_WRONLY) | _O_RDWR;
                streamFlags = (streamFlags & ~(streamRead | streamWrite)) | streamUpdate;
            }
            break;
        case 'b': case 't':
            if (flags & (_O_BINARY | _O_TEXT)) valid = false;
            else flags |= option == 'b' ? _O_BINARY : _O_TEXT;
            break;
        case 'c': case 'n':
            if (commitSelected) valid = false;
            else {
                commitSelected = true;
                if (option == 'c') streamFlags |= streamCommit;
                else streamFlags &= ~streamCommit;
            }
            break;
        case 'S': case 'R':
            if (accessSelected) valid = false;
            else {
                accessSelected = true;
                flags |= option == 'S' ? _O_SEQUENTIAL : _O_RANDOM;
            }
            break;
        case 'D': case 'T': {
            const auto bit = option == 'D' ? _O_TEMPORARY : _O_SHORT_LIVED;
            if (flags & bit) valid = false;
            else flags |= bit;
            break;
        }
        default: valid = false; break;
        }
    }
    const auto descriptor = open_descriptor_004973f4(path, flags, sharing, 0x1a4);
    if (descriptor < 0) return nullptr;
    crt_stream_activity_004c9e68 = crt_stream_activity_004c9e68 + 1;
    stream->flags = streamFlags;
    stream->count = 0;
    stream->cursor = stream->buffer = stream->temporaryName = nullptr;
    stream->descriptor = descriptor;
    return stream;
}

// 0048DAC3 calls 0048DA92 with deny-none sharing.
CrtStream* __cdecl open_stream_0048dac3(const char* path, const char* mode) {
    auto* stream = reserve_stream_00492eb4();
    if (!stream) return nullptr;
    auto* result = open_locked_stream_00492d44(path, mode, _SH_DENYNO, stream);
    unlock_stream(stream_lock_index(stream), stream);
    return result;
}

// 00491971 runs when a buffered output byte doesn't fit in the current count.
int fill_output_byte_00491971(CrtStream& stream, char byte) {
    if (!(stream.flags & (streamWrite | streamUpdate)) || (stream.flags & streamString)) {
        stream.flags |= streamError;
        return -1;
    }
    if (stream.flags & streamRead) {
        stream.count = 0;
        if (!(stream.flags & streamEof)) {
            stream.flags |= streamError;
            return -1;
        }
        stream.cursor = stream.buffer;
        stream.flags &= ~streamRead;
    }
    stream.count = 0;
    stream.flags = (stream.flags & ~streamEof) | streamWrite;
    const auto fd = static_cast<unsigned>(stream.descriptor);
    if (!(stream.flags & streamAnyBuffer)) {
        const bool standardOutput = &stream == crt_standard_streams_004c6ff8 + 1 ||
                                    &stream == crt_standard_streams_004c6ff8 + 2;
        const bool isTerminal = fd < static_cast<unsigned>(crt_io_count_004ca560) && (io_slot(fd).flags & ioDevice);
        if (!standardOutput || !isTerminal) allocate_stream_buffer_0049707c(stream);
    }

    int count = 1;
    int written = 1;
    if (stream.flags & streamLargeBuffer) {
        count = static_cast<int>(stream.cursor - stream.buffer);
        stream.cursor = stream.buffer + 1;
        stream.count = stream.size - 1;
        if (count > 0) written = write_descriptor_00494eb0(fd, stream.buffer, static_cast<DWORD>(count));
        else {
            if (stream.descriptor != -1 && (io_slot(fd).flags & ioAppend)) seek_descriptor_00494dd8(fd, 0, FILE_END);
            written = 0;
        }
        stream.buffer[0] = byte;
    } else {
        written = write_descriptor_00494eb0(fd, &byte, 1);
    }
    if (written == count) return static_cast<unsigned char>(byte);
    stream.flags |= streamError;
    return -1;
}

void write_startup_log(const char* path, const char* format, std::va_list args) {
    auto* stream = open_stream_0048dac3(path, "at+");
    if (!stream) return;
    const auto index = stream_lock_index(stream);

    char text[0x2000];
    wvsprintfA(text, format, args);
    lock_stream(index, stream);
    for (auto* next = text; *next; ++next) {
        if (--stream->count >= 0) *stream->cursor++ = *next;
        else if (fill_output_byte_00491971(*stream, *next) == -1) break;
    }
    unlock_stream(index, stream);
    close_stream_0048d885(stream);
}

// 004950A0: keep the first three rows; release dynamic rows even when inactive.
int close_nonstandard_streams_004950a0() {
    int closed = 0;
    crt_lock_0048f5fe(streamTableLock);
    for (int i = 3; i < crt_stream_count_004cb580; ++i) {
        auto* stream = crt_streams_004ca574[i];
        if (!stream) continue;
        if ((stream->flags & streamActive) && close_stream_0048d885(stream) != -1) ++closed;
        if (i >= 20) {
            DeleteCriticalSection(&dynamic_stream_lock(crt_streams_004ca574[i]));
            crt_free_0048f17d(crt_streams_004ca574[i]);
            crt_streams_004ca574[i] = nullptr;
        }
    }
    crt_unlock_0048f65f(streamTableLock);
    return closed;
}

void __cdecl crt_shutdown_streams_0048e998() {
    flush_all_streams_004917e8();
    if (crt_callable_exit_004c9f50) close_nonstandard_streams_004950a0();
}

// 00499ECA closes two separate console handle cells, not the low-I/O table.
// Both start at -2. The stock image has no other direct references to them.
volatile std::intptr_t crt_console_output_004c88e4 = -2;
volatile std::intptr_t crt_console_input_004c88e8 = -2;

void __cdecl crt_close_console_handles_00499eca() {
    const auto input = crt_console_input_004c88e8;
    if (input != -1 && input != -2) CloseHandle(reinterpret_cast<HANDLE>(input));
    const auto output = crt_console_output_004c88e4;
    if (output != -1 && output != -2) CloseHandle(reinterpret_cast<HANDLE>(output));
}

} // namespace

// Each public stdio entry locks the stream before calling the matching worker.
LONG __cdecl tell_stream_0048e519(CrtStream* stream) {
    const auto index = stream_lock_index(stream);
    lock_stream(index, stream);
    const auto result = tell_stream_locked_0048e53b(*stream);
    unlock_stream(index, stream);
    return result;
}

int __cdecl seek_stream_0048e69c(CrtStream* stream, LONG offset, int origin) {
    const auto index = stream_lock_index(stream);
    lock_stream(index, stream);
    const auto result = seek_stream_locked_0048e6c8(*stream, offset, origin);
    unlock_stream(index, stream);
    return result;
}

std::size_t __cdecl read_stream_0048db04(void* output, std::size_t size, std::size_t count, CrtStream* stream) {
    const auto index = stream_lock_index(stream);
    lock_stream(index, stream);
    const auto result = read_stream_locked_0048db33(output, size, count, *stream);
    unlock_stream(index, stream);
    return result;
}

Callback const crt_preterminators_004bf260[3]{
    nullptr, crt_shutdown_streams_0048e998, crt_close_console_handles_00499eca,
};

// 0048F1C5. Save Win32's 100-nanosecond clock as two DWORDs.
void __cdecl crt_capture_clock_0048f1c5() {
    FILETIME timestamp;
    GetSystemTimeAsFileTime(&timestamp);
    crt_clock_base_004c9eb0 = timestamp;
}

namespace {

void initialize_io_block(IoSlot* slots) {
    for (int i = 0; i < 32; ++i) {
        slots[i].flags = 0;
        slots[i].handle = INVALID_HANDLE_VALUE;
        slots[i].lockInitialized = 0;
        slots[i].pipeLookahead = 10;
    }
}

// 00490C28: inherited handles start after the original, unclamped flag count.
void initialize_io() {
    auto* first = static_cast<IoSlot*>(crt_allocate_0048f0f1(32 * sizeof(IoSlot)));
    if (!first) fatal_crt(0x1b);
    crt_io_blocks_004ca460[0] = first;
    crt_io_count_004ca560 = 32;
    initialize_io_block(first);

    STARTUPINFOA info;
    GetStartupInfoA(&info);
    if (info.cbReserved2 && info.lpReserved2) {
        int count;
        std::memcpy(&count, info.lpReserved2, sizeof(count));
        const auto* flags = info.lpReserved2 + sizeof(count);
        const auto* handles = flags + count;
        if (count > 2048) count = 2048;
        while (crt_io_count_004ca560 < count) {
            auto* block = static_cast<IoSlot*>(crt_allocate_0048f0f1(32 * sizeof(IoSlot)));
            if (!block) { count = crt_io_count_004ca560; break; }
            crt_io_count_004ca560 += 32;
            crt_io_blocks_004ca460[crt_io_count_004ca560 / 32 - 1] = block;
            initialize_io_block(block);
        }
        for (int i = 0; i < count; ++i) {
            HANDLE handle;
            std::memcpy(&handle, handles + sizeof(handle) * i, sizeof(handle));
            const auto flag = flags[i];
            if (handle == INVALID_HANDLE_VALUE || (flag & 1) == 0) continue;
            if ((flag & 8) == 0 && GetFileType(handle) == 0) continue;
            auto& slot = crt_io_blocks_004ca460[i / 32][i % 32];
            slot.handle = handle;
            slot.flags = flag;
        }
    }

    for (int i = 0; i < 3; ++i) {
        auto& slot = crt_io_blocks_004ca460[0][i];
        if (slot.handle != INVALID_HANDLE_VALUE) { slot.flags |= 0x80; continue; }
        slot.flags = 0x81;
        const auto handle = GetStdHandle(STD_INPUT_HANDLE - i);
        if (handle == INVALID_HANDLE_VALUE) { slot.flags |= 0x40; continue; }
        const auto type = GetFileType(handle);
        if (!type) { slot.flags |= 0x40; continue; }
        slot.handle = handle;
        if ((type & 0xff) == FILE_TYPE_CHAR) slot.flags |= 0x40;
        if ((type & 0xff) == FILE_TYPE_PIPE) slot.flags |= 8;
    }
    SetHandleCount(crt_io_count_004ca560);
}

// 004955BB/0049692F. The first initialization result is ignored.
void ensure_multibyte() {
    if (!crt_multibyte_ready_004ca568) {
        crt_set_multibyte_page_004951e3(-3);
        crt_multibyte_ready_004ca568 = 1;
    }
}

bool is_lead_byte(char value) {
    return (crt_multibyte_flags_004ca341[static_cast<unsigned char>(value)] & 4) != 0;
}

// 00490798: WinMain gets a borrowed tail, not an argv join.
char* command_tail() {
    ensure_multibyte();
    auto* cursor = crt_command_line_004cb58c;
    if (*cursor == '"') {
        ++cursor;
        while (*cursor && *cursor != '"') cursor += is_lead_byte(*cursor) ? 2 : 1;
        if (*cursor == '"') ++cursor;
    } else {
        while (static_cast<unsigned char>(*cursor) > 0x20) ++cursor;
    }
    while (*cursor && static_cast<unsigned char>(*cursor) <= 0x20) ++cursor;
    return cursor;
}

// 004908A9: CRT argv owns one block containing the pointers and their bytes.
void initialize_arguments() {
    ensure_multibyte();
    GetModuleFileNameA(nullptr, crt_module_path_004c9f5c, MAX_PATH);
    crt_program_name_004c9f48 = crt_module_path_004c9f5c;
    const auto* input = *crt_command_line_004cb58c ? crt_command_line_004cb58c : crt_program_name_004c9f48;
    std::uint32_t slots, bytes;
    legacy_crt::parse_arguments(input, nullptr, nullptr, slots, bytes, is_lead_byte);
    auto** argv = static_cast<char**>(crt_allocate_0048f0f1(bytes + slots * 4u));
    if (!argv) fatal_crt(8);
    legacy_crt::parse_arguments(input, argv, reinterpret_cast<char*>(argv) + slots * 4u, slots, bytes, is_lead_byte);
    crt_argv_004c9f30 = argv;
    crt_argc_004c9f2c = static_cast<int>(slots - 1);
}

template <class Char>
const Char* environment_end(const Char* block) {
    while (*block) { do { ++block; } while (*block); ++block; }
    return block;
}

// 00490AF6: retain whichever Win32 environment entry worked first.
char* copy_environment() {
    const auto mode = crt_environment_mode_004ca060;
    LPWCH wide = nullptr;
    LPCH narrow = nullptr;
    if (!mode) {
        wide = GetEnvironmentStringsW();
        if (wide) crt_environment_mode_004ca060 = 1;
        else {
            narrow = GetEnvironmentStrings();
            if (!narrow) return nullptr;
            crt_environment_mode_004ca060 = 2;
        }
    }
    if (wide || mode == 1) {
        if (!wide) wide = GetEnvironmentStringsW();
        if (!wide) return nullptr;
        const auto units = static_cast<int>(environment_end(wide) - wide + 1);
        const int size = WideCharToMultiByte(CP_ACP, 0, wide, units, nullptr, 0, nullptr, nullptr);
        auto* copy = size ? static_cast<char*>(crt_allocate_0048f0f1(size)) : nullptr;
        if (copy && !WideCharToMultiByte(CP_ACP, 0, wide, units, copy, size, nullptr, nullptr)) {
            crt_free_0048f17d(copy);
            copy = nullptr;
        }
        FreeEnvironmentStringsW(wide);
        return copy;
    }
    if (mode != 0 && mode != 2) return nullptr;
    if (!narrow) narrow = GetEnvironmentStrings();
    if (!narrow) return nullptr;
    const auto size = static_cast<std::uint32_t>(environment_end(narrow) - narrow + 1);
    auto* copy = static_cast<char*>(crt_allocate_0048f0f1(size));
    if (copy) std::memcpy(copy, narrow, size);
    FreeEnvironmentStringsA(narrow);
    return copy;
}

// 004907F0: skip drive metadata; the CRT owns each retained string separately.
void initialize_environment() {
    ensure_multibyte();
    std::uint32_t count = 0;
    for (auto* input = crt_environment_block_004c9e44; *input; input += std::strlen(input) + 1) {
        if (*input != '=') ++count;
    }
    auto** output = static_cast<char**>(crt_allocate_0048f0f1(count * 4u + 4u));
    crt_environ_004c9f38 = output;
    if (!output) fatal_crt(9);
    for (auto* input = crt_environment_block_004c9e44; *input;) {
        const auto size = static_cast<std::uint32_t>(std::strlen(input) + 1);
        if (*input != '=') {
            *output = static_cast<char*>(crt_allocate_0048f0f1(size));
            if (!*output) fatal_crt(9);
            std::memcpy(*output++, input, size);
        }
        input += size;
    }
    crt_free_0048f17d(crt_environment_block_004c9e44);
    crt_environment_block_004c9e44 = nullptr;
    *output = nullptr;
    crt_environment_ready_004ca564 = 1;
}

// 00490191: float setup precedes both initializer tables.
void initialize_c() {
    if (const auto hook = crt_float_hook_004c6e58) hook();
    run_callbacks(crt_c_initializers_004bf244, crt_c_initializers_004bf244 + 6);
    run_callbacks(crt_cpp_initializers_004bf000, crt_cpp_initializers_004bf000 + 144);
}

} // namespace

Callback const crt_c_initializers_004bf244[6]{
    nullptr, crt_initialize_exit_list_0048c6fc, crt_initialize_streams_0048e8f0,
    crt_capture_clock_0048f1c5, ensure_multibyte, crt_install_exception_filter_004910e6,
};

struct App;
struct Window;
struct RootView;
struct UpdaterContext;
struct ResourceReader;
struct Object;
struct ResourceCollection {
    alignas(4) std::byte state[0x54];

    ResourceCollection* __thiscall construct_004272a0();
    void __thiscall destroy_00427570();
    Object* __thiscall load_entry_004282a0(WONAPI::ResourceEntry*, int type);
    signed char __thiscall bind_memory_reader_00427780(const void* data, DWORD size);
    signed char __thiscall parse_resource_collection_00427f50();
};
using Ref = Object*;
struct CountedString {
    using Unit = char;
    BYTE allocator;
    char* bytes;
    std::uint32_t length;
    std::uint32_t capacity;
};
static_assert(sizeof(CountedString) == 0x10 && offsetof(CountedString, bytes) == 4 &&
              offsetof(CountedString, length) == 8 && offsetof(CountedString, capacity) == 0xc);
void assign_string_00404580(CountedString&, const CountedString&, std::uint32_t, std::uint32_t);
struct WideStartupString {
    using Unit = wchar_t;
    BYTE allocator;
    wchar_t* bytes;
    std::uint32_t length;
    std::uint32_t capacity;
};
static_assert(sizeof(WideStartupString) == 0x10 && offsetof(WideStartupString, capacity) == 0xc);

struct StartupKeyState {
    CountedString seed, hashBuffer;
    sierra_detail::KeyDigest hashState;
    CountedString bufferB8;
    std::byte beforeIntegers[0x10];
    sierra_detail::IntegerStorage integers[6];
    std::int32_t reductionBits, modulusBytes;
    BYTE privateFieldsLoaded, loaded;

    void __thiscall destroy_00470a40();
    BYTE __thiscall clear_status_00488860();
};
static_assert(offsetof(StartupKeyState, seed) + offsetof(CountedString, bytes) == 0x04 &&
              offsetof(StartupKeyState, hashBuffer) + offsetof(CountedString, bytes) == 0x14 &&
              offsetof(StartupKeyState, bufferB8) + offsetof(CountedString, bytes) == 0xbc &&
              offsetof(StartupKeyState, hashState) == 0x20 &&
              offsetof(StartupKeyState, integers) == 0xd8 &&
              offsetof(StartupKeyState, reductionBits) == 0x198 &&
              offsetof(StartupKeyState, modulusBytes) == 0x19c &&
              offsetof(StartupKeyState, privateFieldsLoaded) == 0x1a0 &&
              offsetof(StartupKeyState, loaded) == 0x1a1);

StartupKeyState* __fastcall construct_key_base_0048b2e0(StartupKeyState*, void*);
sierra_detail::IntegerStorage* __fastcall make_key_reduction_00486e30(
    const sierra_detail::IntegerStorage*, void*, sierra_detail::IntegerStorage*, std::int32_t*);

extern const sierra_detail::IntegerMethods integerMethods_004ab0b8;
StartupKeyState key_state_004c8f98;
volatile BYTE key_exit_guard_004c9158;

struct CommandRefs {
    Ref primary;
    Ref secondary;

    BYTE __thiscall set_primary_text_00444160(const Ref& text);
    void __thiscall process_application_switches_00447e40(Ref* commandLine);
    BYTE __thiscall validate_00448770();
};
static_assert(sizeof(CommandRefs) == 8 && offsetof(CommandRefs, secondary) == 4);

// 0048C05B..0048C0B4: ThrowInfo 004B1848 names std::length_error.
[[noreturn]] void throw_string_length_0048c05b() {
    throw std::length_error("string too long"); // 004AB0F0, owned by logic_error
}

// 0048C119..0048C172: ThrowInfo 004BD618 names std::out_of_range.
[[noreturn]] void throw_string_position_0048c119() {
    throw std::out_of_range("invalid string position"); // 004AB110
}

// Application/framework owners: real object construction, resource I/O and UI.
extern UpdaterContext updater_context_004c8b18;
extern NativeMethod const root_handler_vtable_004a758c[];
extern NativeMethod const worker_primary_vtable_004a7570[];
extern NativeMethod const worker_base_vtable_004a9350[];
extern NativeMethod const worker_event_vtable_004a92d8[];
struct UpdateTransport;
extern UpdateTransport* update_transport_004c8910;
void __fastcall pump_transport_core_00438e10(UpdateTransport*, void*, DWORD, int);
extern NativeMethod const ref_base_vtable_004a7548[];
extern NativeMethod const root_handler_base_vtable_004a76c4[36];
// 004A7758..004A7807: 44 slots; slot 0 is 00406380 -> 00406550.
extern NativeMethod const root_view_vtable_004a7758[44];
App* construct_app_00436ab0(void* storage, HMODULE resourceModule);
Window* __fastcall construct_window_base_0041d4b0(void* storage);
Ref __fastcall construct_root_container_00411890(void* storage, void*, Window* window);
extern NativeMethod const root_container_vtable_004a879c[44];
extern NativeMethod const window_base_vtable_004a8da4[17];
extern NativeMethod const window_vtable_004a91e4[19];
Ref construct_wide_text_0041ba60(void* storage, const wchar_t* text);
BYTE __fastcall read_initial_switches_004448f0(CommandRefs*, void*, Ref* commandLine);
void __fastcall read_secondary_switches_00444e80(CommandRefs*, void*, Ref* commandLine);
CountedString* copy_context_error_00448630(UpdaterContext* context, CountedString* result);
// 00444770 returns false in AL and pops two words without reading them.
BYTE __fastcall report_context_error_00444770(CommandRefs*, void*, const CountedString&, const Ref&) {
    return 0;
}
BYTE load_startup_config_004442d0(CommandRefs& inputs, const CountedString& path);
BYTE validate_updater_00448770(CommandRefs& inputs);
void startup_log_00439070(const char* format, ...);
struct ResourceReader {
    HGLOBAL resource;
    ResourceCollection builtInResources, languageResources, customResources;
    BYTE resizable;
    LONG width, height;
    BYTE flags10c;

    Ref* __thiscall get_resource_text_0042f210(Ref* output, unsigned id);
    void __thiscall apply_resource_settings_004301c0(void* settings);
};
static_assert(sizeof(ResourceReader) == 0x110 && offsetof(ResourceReader, customResources) == 0xac &&
              offsetof(ResourceReader, resizable) == 0x100 && offsetof(ResourceReader, width) == 0x104 &&
              offsetof(ResourceReader, height) == 0x108 && offsetof(ResourceReader, flags10c) == 0x10c);

template <class Node>
struct UpdaterList {
    BYTE allocator;
    Node* head;
    DWORD count;
};

struct ResourceServerNode {
    ResourceServerNode* next;
    ResourceServerNode* previous;
    CountedString address;
};
using ResourceServerList = UpdaterList<ResourceServerNode>;
static_assert(sizeof(ResourceServerNode) == 0x18 && offsetof(ResourceServerNode, address) == 8 &&
              sizeof(ResourceServerList) == 0xc &&
              offsetof(ResourceServerList, head) == 4 && offsetof(ResourceServerList, count) == 8);

struct UpdaterPatchNode {
    UpdaterPatchNode* next;
    UpdaterPatchNode* previous;
    void* patch;
};
static_assert(sizeof(UpdaterPatchNode) == 0xc && offsetof(UpdaterPatchNode, patch) == 8);

// 004C8B18 is zero before the 004317A0 initializer.
struct UpdaterContext {
    Ref displayName;
    CountedString configuration[9];
    ResourceServerList* serverList;
    Ref settings;
    ResourceReader reader;
    UpdaterList<UpdaterPatchNode> patchList;
    void* selectedPatch;
    BYTE selectedPatchFlags[2];
    CountedString workPath, readerTag;
    DWORD timeouts[4];
    BYTE requestFlags[2];
    CountedString requestText[3];
    BYTE hasPatchSuccessCode;
    DWORD patchSuccessCode;
    CountedString restarterText;
    BYTE restarterFlags[2];
};
static_assert(sizeof(UpdaterContext) == 0x240 && offsetof(UpdaterContext, configuration) == 0x04 &&
              offsetof(UpdaterContext, serverList) == 0x94 && offsetof(UpdaterContext, settings) == 0x98 &&
              offsetof(UpdaterContext, reader) == 0x9c && offsetof(UpdaterContext, patchList) == 0x1ac &&
              offsetof(UpdaterContext, selectedPatch) == 0x1b8 && offsetof(UpdaterContext, workPath) == 0x1c0 &&
              offsetof(UpdaterContext, readerTag) == 0x1d0 && offsetof(UpdaterContext, timeouts) == 0x1e0 &&
              offsetof(UpdaterContext, hasPatchSuccessCode) == 0x224 && offsetof(UpdaterContext, patchSuccessCode) == 0x228 &&
              offsetof(UpdaterContext, requestText) == 0x1f4 && offsetof(UpdaterContext, restarterText) == 0x22c &&
              offsetof(UpdaterContext, restarterFlags) == 0x23c);
UpdaterContext updater_context_004c8b18;

// These providers operate on the native counted text objects, not C strings.
BYTE __cdecl replace_resource_text_0043ac70(Ref* text, const Ref* token, const Ref* replacement);
Ref* __cdecl format_resource_number_0043a610(Ref* output, int number);
struct Object {
    int __thiscall find_resource_text_0041c4c0(Ref token, unsigned start);
};
extern TextReference display_name_004c8a10, sierraup_version_004c8a14, host_text_004c8a18,
    patch_name_004c8a1c, current_version_004c8a20, patch_size_units_004c8a24,
    tcp_port_004c8a28, new_version_004c8a40, patch_size_004c8a44, host_name_004c8a48;
int __cdecl show_startup_message_00439110(Window* window, const Ref* message, const Ref* caption, unsigned flags);
// 0040E090 takes caption before message and returns an unretained MessageDlg.
Ref __fastcall construct_message_dialog_0040e090(Ref, void*, const Ref* caption,
    const Ref* message, const Ref* first, const Ref* second, const Ref* third);
void prepare_secondary_view_00403770();
void attach_secondary_view_004036b0(void* view);
LRESULT CALLBACK primary_window_proc_00403bd0(HWND, UINT, WPARAM, LPARAM);

// Dialog tables and AboutDlg's resource/layout initializer.
Ref __fastcall construct_ms_dialog_0040da80(Ref dialog, void*);
void __fastcall destroy_ms_dialog_00401130(Ref dialog, void*);
void* __fastcall delete_message_dialog_0040e770(Ref dialog, void*, unsigned flags);
extern NativeMethod const dialog_vtable_004a7824[44];
extern NativeMethod const ms_dialog_vtable_004a8070[44];
extern NativeMethod const message_dialog_vtable_004a83c8[44];
extern NativeMethod const about_dialog_vtable_004a73dc[45];
void __fastcall initialize_about_dialog_004012b0(Ref dialog, void*);
extern Ref update_control_004c8db8; // Published by 00442240, cleared by 00442320.

BYTE app_startup_flag_004bf7d8 = 1;
App* app_004c88f8;
Window* window_004c88f4;
void* secondary_view_004c88f0;
void* auxiliary_reference_004c88fc;
LONG previous_wndproc_004c8914;
void* worker_004c8918;
char reader_tag_text_004c8950[4];
BYTE command_seed_state_004c8954;
Ref command_seed_owner_004c8974;
Ref guarded_reference_004c8938;
volatile BYTE reference_guard_004c8940;
Ref guarded_reference_004c8958;
Ref guarded_reference_004c8960;
Ref guarded_reference_004c8970;
Ref guarded_reference_004c896c;
Ref guarded_reference_004c8964;
Ref guarded_reference_004c895c;
Ref seed_reference_004c8968;
volatile BYTE reference_guard_004c8978, reference_guard_004c8979, reference_guard_004c897a;
extern TextReference startup_config_path_004c8e58, working_folder_004c8e38, update_version_004c8e1c;
extern TextReference config_file_004c8df4, product_name_004c8df8, display_name_key_004c8dc0,
    patch_folder_004c8dc8, patch_types_004c8e64, current_version_key_004c8e28,
    validate_version_file_004c8e18, no_patch_url_004c8dd8, version_executable_004c8e30,
    patch_succeeded_value_004c8e04, motd_timeout_004c8e24, version_timeout_004c8dfc,
    patch_timeout_004c8dcc, patch_description_timeout_004c8de4, debug_key_004c8e08,
    auto_start_004c8df0, monitor_patch_004c8e0c, extra_config_004c8de8,
    launch_executable_004c8e5c, launch_parameters_004c8dec, directory_server_004c8e2c;

namespace {

template <class T, unsigned Offset>
T& field(void* object) {
    return *reinterpret_cast<T*>(static_cast<std::byte*>(object) + Offset);
}

template <class Fn, unsigned Offset>
Fn method(void* object) {
    return reinterpret_cast<Fn>(field<NativeMethod const*, 0>(object)[Offset / 4]);
}

using Method = void (__thiscall*)(void*);
using DeleteMethod = void* (__thiscall*)(void*, unsigned);

// 00401F00.
void* __fastcall delete_ref_base_00401f00(void* object, void*, unsigned flags) {
    field<NativeMethod const*, 0>(object) = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(object);
    return object;
}

// 0043CD50 receives the event subobject.
void* __fastcall delete_worker_event_0043cd50(void* event, void*, unsigned flags) {
    const auto handle = field<HANDLE, 4>(event);
    field<NativeMethod const*, 0>(event) = worker_event_vtable_004a92d8;
    CloseHandle(handle);
    if (flags & 1u) crt_free_0048f17d(event);
    return event;
}

void __fastcall worker_clear_running_0043ffd0(void* worker) { field<volatile BYTE, 5>(worker) = 0; }
void __fastcall worker_noop_00402370() {}
BYTE __fastcall worker_not_current_0043ffe0() { return 0; }
void __fastcall worker_pure_call_0048d388() { fatal_crt(0x19); }
BOOL __fastcall worker_signal_00440080(void* worker) { return SetEvent(field<HANDLE, 0xc>(worker)); }

// 00440010 restores both base tables before closing the event.
void destroy_worker_base_00440010(void* worker) {
    field<NativeMethod const*, 0>(worker) = worker_base_vtable_004a9350;
    const auto handle = field<HANDLE, 0xc>(worker);
    field<NativeMethod const*, 8>(worker) = worker_event_vtable_004a92d8;
    CloseHandle(handle);
}

void* __fastcall delete_worker_base_0043fff0(void* worker, void*, unsigned flags) {
    destroy_worker_base_00440010(worker);
    if (flags & 1u) crt_free_0048f17d(worker);
    return worker;
}

void __fastcall pump_primary_worker_004043f0(void* worker);
void* __fastcall delete_primary_worker_004044f0(void* worker, void*, unsigned flags);

// 00404360 is the cdecl callback of the CRT's _beginthread wrapper at 0048CA65.
void __cdecl primary_worker_entry_00404360(void* worker) {
    field<volatile DWORD, 0x14>(worker) = GetCurrentThreadId();
    method<Method, 0xc>(worker)(worker);
    const auto deleteOnExit = field<BYTE, 6>(worker);
    field<volatile BYTE, 5>(worker) = 0;
    if (deleteOnExit) method<DeleteMethod, 0x10>(worker)(worker, 1);
}

// 00404340 starts a CRT-owned thread; the CRT closes the handle on thread exit.
void __fastcall launch_primary_worker_00404340(void* worker) {
    const auto thread = _beginthread(primary_worker_entry_00404360, 0, worker);
    field<HANDLE, 0x10>(worker) = reinterpret_cast<HANDLE>(thread);
}

DWORD __fastcall join_primary_worker_00404390(void* worker) {
    return WaitForSingleObject(field<HANDLE, 0x10>(worker), INFINITE);
}

BYTE __fastcall is_primary_worker_thread_004043a0(void* worker) {
    return GetCurrentThreadId() == field<volatile DWORD, 0x14>(worker);
}

// 00402310, 00401CA0, 00443370. Replacement drops the old owner first.
template <class T>
T* retain(T* object) {
    if (object) InterlockedIncrement(&field<LONG, 4>(object));
    return object;
}
void release(void* object) {
    if (object && InterlockedDecrement(&field<LONG, 4>(object)) <= 0) {
        method<DeleteMethod, 0>(object)(object, 1);
    }
}
template <class T>
void assign_reference(T*& owner, T* incoming) {
    if (owner != incoming) {
        release(owner);
        owner = retain(incoming);
    }
}

// 00478E90: the reference byte belongs to the allocation, not the string.
template<class Char>
void drop_string_bytes(Char* bytes) {
    if (bytes) {
        auto* refs = reinterpret_cast<BYTE*>(bytes) - 1;
        if (*refs) --*refs;
        else crt_free_0048f17d(bytes - 1);
    }
}
template<class String>
void release_string(String& value) {
    drop_string_bytes(value.bytes);
    value.bytes = nullptr;
    value.length = value.capacity = 0;
}

constexpr std::uint32_t max_string_length = 0xfffffffdu;

bool string_is_shared(const CountedString& value) {
    return value.bytes && reinterpret_cast<const BYTE*>(value.bytes)[-1] != 0;
}

// 00404BB0 and 00422A50 retry at the exact size if the rounded allocation throws.
template<class String>
void grow_counted_string(String& value, std::uint32_t requested) {
    using Unit = typename String::Unit;
    constexpr auto limit = sizeof(Unit) == 1 ? max_string_length : 0x7ffffffdu;
    auto allocate = [](std::uint32_t capacity) {
        const auto size = capacity + 2u;
        return static_cast<Unit*>(cpp_allocate_0048c65e(
            static_cast<std::int32_t>(size) < 0 ? 0u : size * sizeof(Unit)));
    };
    auto capacity = requested | 0x1fu;
    if (capacity > limit) capacity = requested;
    Unit* allocation;
    try {
        allocation = allocate(capacity);
    } catch (...) {
        capacity = requested;
        allocation = allocate(capacity);
    }
    const auto length = value.length;
    if (length) std::memcpy(allocation + 1, value.bytes, length * sizeof(Unit));
    drop_string_bytes(value.bytes);
    value.bytes = allocation + 1;
    reinterpret_cast<BYTE*>(value.bytes)[-1] = 0;
    value.capacity = capacity;
    value.length = length;
    value.bytes[length] = 0;
}

// 00404920, keeping the existing contents.
bool reserve_counted_string(CountedString& value, std::uint32_t requested) {
    if (requested > max_string_length) throw_string_length_0048c05b();
    if (requested < value.length) value.length = requested;
    const bool shared = string_is_shared(value);
    if (!requested) {
        if (shared) release_string(value);
        else if (value.bytes) value.bytes[0] = 0;
        return false;
    }
    if (shared || value.capacity < requested) grow_counted_string(value, requested);
    return true;
}

void erase_counted_string(CountedString& value, std::uint32_t start, std::uint32_t count) {
    if (!count) return;
    if (string_is_shared(value)) reserve_counted_string(value, value.length);
    auto* destination = value.bytes + start;
    std::memmove(destination, destination + count, value.length - start - count);
    const auto remaining = value.length - count;
    if (reserve_counted_string(value, remaining)) value.bytes[remaining] = 0;
}

struct WideText {
    const void* volatile vtable;
    LONG references;
    wchar_t* units;
    WORD length;
    WORD capacity;
};
static_assert(sizeof(wchar_t) == 2 && sizeof(WideText) == 0x10 &&
              offsetof(WideText, references) == 4 && offsetof(WideText, units) == 8 &&
              offsetof(WideText, length) == 0xc && offsetof(WideText, capacity) == 0xe);

using WideTextDelete = void* (__fastcall*)(void*, void*, unsigned);
void* __fastcall delete_wide_text_0041b6e0(void* object, void*, unsigned flags);

// The only virtual slot is the scalar deleting destructor.
WideTextDelete const text_vtable_004a8d2c[]{delete_wide_text_0041b6e0};

void* __fastcall delete_wide_text_0041b6e0(void* object, void*, unsigned flags) {
    auto& text = *static_cast<WideText*>(object);
    text.vtable = text_vtable_004a8d2c;
    crt_free_0048f17d(text.units);
    text.vtable = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(object);
    return object;
}

WideText& begin_wide_text(void* storage) {
    auto& text = *::new (storage) WideText;
    text.references = 0;
    text.vtable = text_vtable_004a8d2c;
    text.capacity = 0;
    text.length = 0;
    text.units = nullptr;
    return text;
}

void reserve_wide_text(WideText& text, std::uint32_t length) {
    const auto elements = length + 1u;
    if (static_cast<std::int32_t>(elements) <= text.capacity) return;
    auto* old = text.units;
    text.units = static_cast<wchar_t*>(cpp_allocate_0048c65e(elements * sizeof(wchar_t)));
    if (old) {
        std::memcpy(text.units, old, (text.length + 1u) * sizeof(wchar_t));
        crt_free_0048f17d(old);
    }
    text.capacity = static_cast<WORD>(elements);
}

void reserve_new_wide_text(WideText& text, std::uint32_t length) {
    try {
        reserve_wide_text(text, length);
    } catch (...) {
        text.vtable = ref_base_vtable_004a7548;
        throw;
    }
}

// 0041BB90 widens unsigned bytes without consulting a code page.
Ref fill_byte_text(WideText& text, const char* bytes, std::uint32_t length) {
    reserve_new_wide_text(text, length);
    text.length = static_cast<WORD>(length);
    text.units[text.length] = 0;
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(length); ++i)
        text.units[i] = static_cast<unsigned char>(bytes[i]);
    return reinterpret_cast<Ref>(&text);
}

UpdaterContext* context_004345e0() { return &updater_context_004c8b18; }
ResourceReader* context_reader(UpdaterContext* context) { return &context->reader; }

// 0042E920: no short-circuit on a failed resource API.
signed char load_context_resource(ResourceReader* reader, HMODULE module, WORD id) {
    auto& handle = reader->resource;
    if (handle) FreeResource(handle);
    const auto resource = FindResourceA(module, MAKEINTRESOURCEA(id), MAKEINTRESOURCEA(10));
    handle = LoadResource(module, resource);
    const auto* bytes = LockResource(handle);
    const auto length = SizeofResource(module, resource);
    return reader->builtInResources.bind_memory_reader_00427780(bytes, length);
}

// 00436FD0 constructs MSWindow after its Window base.
Window* construct_window(void* storage) {
    auto* window = construct_window_base_0041d4b0(storage);
    field<NativeMethod const*, 0>(window) = window_vtable_004a91e4;
    field<HWND, 0xc4>(window) = nullptr;
    field<DWORD, 0xc8>(window) = 0;
    return window;
}

// 0041E210 borrows the caller's reference slot and owns a separate copy.
void __fastcall assign_window_caption_0041e210(Window* window, void*, const Ref* caption) {
    assign_reference(field<Ref, 0xa0>(window), *caption);
    if (field<DWORD, 8>(window) == 0) method<Method, 0x10>(window)(window);
}

// 004038A0: get the app bounds, create the frame, then capture its size.
void initialize_primary_window(Window* window) {
    using GetBounds = void (__thiscall*)(void*, RECT*);
    using SetBounds = void (__thiscall*)(void*, RECT*);
    using ReadBounds = void (__thiscall*)(void*, RECT*, int);
    RECT appBounds{};
    auto* app = app_004c88f8;
    method<GetBounds, 0x10>(app)(app, &appBounds);
    const auto setBounds = method<SetBounds, 0x28>(window);
    RECT initial{0, 0, 0x1cc, 0x140};
    field<DWORD, 0x70>(window) = 0x41;
    setBounds(window, &initial);
    RECT actual{};
    method<ReadBounds, 0x30>(window)(window, &actual, 0);
    field<LONG, 0x48>(window) = actual.right;
    field<LONG, 0x4c>(window) = actual.bottom;
}

// 0041C6D0 and 004043C0: mark before allocation, register cleanup once.
void release_command_seed() { release(command_seed_owner_004c8974); }
Ref get_command_seed() {
    if ((command_seed_state_004c8954 & 1) == 0) {
        command_seed_state_004c8954 |= 1;
        auto* storage = cpp_allocate_0048c65e(0x10);
        Ref seed = nullptr;
        if (storage) {
            try {
                seed = construct_wide_text_0041ba60(storage, L"");
            } catch (...) {
                crt_free_0048f17d(storage);
                throw;
            }
        }
        command_seed_owner_004c8974 = retain(seed);
        crt_register_exit_0048c6ea(release_command_seed);
    }
    return command_seed_owner_004c8974;
}

// 00403460: only the third cleanup path is conditional.
void delete_startup_files() {
    DeleteFileA("SierraUpRestarter.exe");
    DeleteFileA("SierraUpPsapi.dll");
    if (!field<BYTE, 0x23d>(context_004345e0())) DeleteFileA(".\\SierraUpRestarter.ini");
}

// 00403940.
void append_about_item() {
    const auto menu = GetSystemMenu(field<HWND, 0xc4>(window_004c88f4), FALSE);
    AppendMenuA(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuA(menu, MF_STRING, 0x110, "About");
}

// 0043FF90 is shared by the primary worker and the transport threads.
void construct_worker_base_0043ff90(void* worker) {
    field<NativeMethod const*, 8>(worker) = worker_event_vtable_004a92d8;
    field<HANDLE, 0xc>(worker) = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    field<NativeMethod const*, 0>(worker) = worker_base_vtable_004a9350;
    field<volatile BYTE, 4>(worker) = 1;
    field<volatile BYTE, 5>(worker) = 0;
    field<BYTE, 6>(worker) = 0;
}

void construct_worker(void* worker) {
    construct_worker_base_0043ff90(worker);
    field<NativeMethod const*, 0>(worker) = worker_primary_vtable_004a7570;
}

// 00440030 tail-dispatches +00 after publishing the running state.
void start_worker(void* worker) {
    if (!field<volatile BYTE, 5>(worker)) {
        const auto start = method<Method, 0>(worker);
        field<volatile BYTE, 4>(worker) = 0;
        field<volatile BYTE, 5>(worker) = 1;
        start(worker);
    }
}

// 00420420; Sierra's primary vtable slot +4 goes to the 00436F50 pump.
int run_application(App* app) {
    if (field<DWORD, 0xe0>(app) == 0) return -1;
    auto& depth = field<LONG, 0x94>(app);
    auto& limit = field<LONG, 0x98>(app);
    ++depth;
    limit = depth;
    do { method<Method, 4>(app)(app); } while (depth <= limit);
    --depth;
    return field<int, 0x9c>(app);
}

} // namespace

// 00405630 leaves the child-list link at +0C and padding at +2A untouched.
Ref __fastcall initialize_root_handler(Ref handler) {
    field<LONG, 4>(handler) = 0;
    field<NativeMethod const*, 0>(handler) = ref_base_vtable_004a7548;
    field<RECT, 0x10>(handler) = {};
    field<Ref, 0x2c>(handler) = nullptr;
    field<Ref, 0x30>(handler) = nullptr;
    field<Ref, 0x34>(handler) = nullptr;
    field<NativeMethod const*, 0>(handler) = root_handler_base_vtable_004a76c4;
    field<Ref, 0x08>(handler) = nullptr;
    field<DWORD, 0x20>(handler) = 0;
    field<BYTE, 0x28>(handler) = 0;
    field<DWORD, 0x24>(handler) = 0;
    field<void*, 0x38>(handler) = nullptr;
    field<BYTE, 0x29>(handler) = 0;
    return handler;
}

sierra_detail::IntegerStorage* __fastcall construct_integer_004868f0(
    sierra_detail::IntegerStorage* storage, void*) {
    sierra_detail::construct_integer(*storage, integerMethods_004ab0b8, 0);
    return storage;
}

namespace {
using sierra_detail::IntegerStorage;

using KeyDerReader = sierra_detail::KeyReader<CountedString>;
static_assert(sizeof(KeyDerReader) == 0x18 && offsetof(KeyDerReader, valid) == 0x14);

// 00489CF0: the native constructor owns a copy, including room for a terminator.
void construct_key_der_reader(KeyDerReader& reader, const void* data, std::uint32_t size, bool sequence) {
    reader.input.allocator = sequence;
    reader.input.bytes = nullptr;
    reader.input.length = reader.input.capacity = 0;
    if (size > max_string_length) throw_string_length_0048c05b();
    if (size) {
        grow_counted_string(reader.input, size);
        std::memcpy(reader.input.bytes, data, size);
        reader.input.length = size;
        reader.input.bytes[size] = 0;
    }
    reader.cursor = 0;
    reader.valid = 1;
    try {
        if (sequence && sierra_detail::key_byte<grow_counted_string<CountedString>>(reader, true) == 0x30)
            sierra_detail::skip_key_sequence_length<grow_counted_string<CountedString>>(reader);
    } catch (...) {
        release_string(reader.input);
        throw;
    }
}

// 004848B0 imports an unsigned, big-endian byte string into low words first.
void import_key_integer(IntegerStorage& value, const CountedString& bytes) {
    sierra_detail::import_integer_bytes<cpp_allocate_0048c65e, crt_free_0048f17d>(
        value, bytes.bytes, bytes.length);
}

// 0048A130 accepts the short form and at most two length bytes.
BYTE read_key_der_integer(KeyDerReader& reader, IntegerStorage& value) {
    return sierra_detail::read_key_integer<
        grow_counted_string<CountedString>, release_string<CountedString>, import_key_integer>(reader, value);
}

[[noreturn]] void throw_key_division_by_zero(const IntegerStorage& modulus);

// 00488890 and 00488A00 differ in the fifth field and the private status byte.
void load_key_state(StartupKeyState& state, const void* data, std::uint32_t size, bool privateFields) {
    state.clear_status_00488860();
    struct ReaderLifetime {
        KeyDerReader reader;
        ReaderLifetime(const void* data, std::uint32_t size) { construct_key_der_reader(reader, data, size, true); }
        ~ReaderLifetime() { release_string(reader.input); }
    } input(data, size);
    for (unsigned i = 0, fields = privateFields ? 5 : 4; i != fields; ++i) {
        if (!read_key_der_integer(input.reader, state.integers[i])) return;
    }

    state.modulusBytes = sierra_detail::integer_bit_length(state.integers[0]) / 8;
    {
        struct Reduction {
            IntegerStorage value;
            explicit Reduction(StartupKeyState& state) {
                make_key_reduction_00486e30(&state.integers[0], nullptr, &value, &state.reductionBits);
            }
            ~Reduction() { sierra_detail::destroy_integer<crt_free_0048f17d>(value, integerMethods_004ab0b8); }
        } reduction(state);
        sierra_detail::copy_integer<cpp_allocate_0048c65e, crt_free_0048f17d>(state.integers[5], reduction.value);
    }
    if (privateFields) state.privateFieldsLoaded = 1;
    state.loaded = 1;
}
} // namespace

// 00486E30 publishes the bit count before copy-constructing the caller's result.
sierra_detail::IntegerStorage* __fastcall make_key_reduction_00486e30(
    const IntegerStorage* modulus, void*, IntegerStorage* result, std::int32_t* reductionBits) {
    return sierra_detail::StartupReduction<cpp_allocate_0048c65e, crt_free_0048f17d,
        integerMethods_004ab0b8, throw_key_division_by_zero>::construct(*modulus, *result, *reductionBits);
}

namespace {

struct KeySeedText {
    CountedString value{};
    ~KeySeedText() { release_string(value); }
};

volatile std::uint32_t key_seed_counter_004c9a24;

// 0048B760 combines the disk count, high half of the tick and FILETIME.
void collect_startup_seed(CountedString& result) {
    KeySeedText packet;
    grow_counted_string(packet.value, 8);
    std::memset(packet.value.bytes, 0, 8);
    packet.value.length = 8;
    packet.value.bytes[8] = 0;

    const auto counter = key_seed_counter_004c9a24 + 1u;
    key_seed_counter_004c9a24 = counter;
    DWORD sectors = 0, bytes = 0, free = 0, total = 0;
    GetDiskFreeSpaceA(nullptr, &sectors, &bytes, &free, &total);
    const auto used = total - free;
    const auto disk = (used >= free ? used : free) * sectors * bytes;
    const auto timingWord = (disk & 0xffff0000u) | (GetTickCount() >> 16);
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    const auto fileTime = (std::uint64_t{now.dwHighDateTime} << 32) | (now.dwLowDateTime ^ timingWord);
    const auto sample = fileTime + static_cast<std::int32_t>(counter);
    std::memcpy(packet.value.bytes, &sample, sizeof sample);
    assign_string_00404580(result, packet.value, 0, 0xffffffffu);
}

// The startup caller feeds one eight-byte packet, then finalizes and resets.
void set_startup_seed(StartupKeyState& state, const CountedString& sample) {
    auto& buffer = state.hashBuffer;
    auto& digest = state.hashState;
    reserve_counted_string(buffer, sample.length);
    std::memcpy(buffer.bytes, sample.bytes, sample.length);
    buffer.length = sample.length;
    buffer.bytes[buffer.length] = 0;
    digest.bitCountLow = sample.length * 8;

    KeySeedText tail;
    assign_string_00404580(tail.value, buffer, 0, 0xffffffffu);
    erase_counted_string(buffer, 0, buffer.length);
    std::memcpy(digest.tail, tail.value.bytes, tail.value.length);
    digest.tail[tail.value.length] = 0x80;
    std::memset(digest.tail + tail.value.length + 1, 0, 55 - tail.value.length);
    std::memcpy(digest.message, digest.tail, 56);
    digest.message[14] = digest.bitCountLow;
    digest.message[15] = digest.bitCountHigh;
    digest.mix();

    KeySeedText output;
    grow_counted_string(output.value, 16);
    std::memcpy(output.value.bytes, digest.chain, 16);
    output.value.length = 16;
    output.value.bytes[16] = 0;
    digest.reset();
    assign_string_00404580(state.seed, output.value, 0, 0xffffffffu);
}

} // namespace

// 0048B2E0 initializes the three counted strings before collecting the seed.
StartupKeyState* __fastcall construct_key_base_0048b2e0(StartupKeyState* state, void*) {
    state->seed = {};
    state->hashBuffer = {};
    state->hashState.reset();
    state->bufferB8 = {};
    try {
        KeySeedText sample;
        collect_startup_seed(sample.value);
        set_startup_seed(*state, sample.value);
    } catch (...) {
        release_string(state->bufferB8);
        release_string(state->hashBuffer);
        release_string(state->seed);
        throw;
    }
    return state;
}

// 00488780 returns the receiver even when the key does not decode.
StartupKeyState* __fastcall construct_key_state_00488780(
    StartupKeyState* state, void*, const void* data, std::uint32_t size, bool privateFields) {
    construct_key_base_0048b2e0(state, nullptr);
    unsigned constructed = 0;
    try {
        for (auto& value : state->integers) {
            construct_integer_004868f0(&value, nullptr);
            ++constructed;
        }
        load_key_state(*state, data, size, privateFields);
    } catch (...) {
        while (constructed) {
            sierra_detail::destroy_integer<crt_free_0048f17d>(state->integers[--constructed], integerMethods_004ab0b8);
        }
        release_string(state->bufferB8);
        release_string(state->hashBuffer);
        release_string(state->seed);
        throw;
    }
    return state;
}

BYTE __thiscall StartupKeyState::clear_status_00488860() {
    privateFieldsLoaded = 0;
    loaded = 0;
    return 0;
}

void __thiscall StartupKeyState::destroy_00470a40() {
    for (auto i = sizeof(integers) / sizeof(integers[0]); i != 0; --i)
        sierra_detail::destroy_integer<crt_free_0048f17d>(integers[i - 1], integerMethods_004ab0b8);
    release_string(bufferB8);
    release_string(hashBuffer);
    release_string(seed);
}

void __cdecl finish_key_state_00471e60() {
    const auto flags = key_exit_guard_004c9158;
    if (flags & 1) return;
    key_exit_guard_004c9158 = flags | 1;
    key_state_004c8f98.destroy_00470a40();
}

int __cdecl register_key_state_exit_00471e50() {
    return crt_register_exit_0048c6ea(finish_key_state_00471e60);
}

// 00420ED0 clears the published slot. Its exit callback uses 0040E8C0.
template <auto& Owner, volatile BYTE* Guard = nullptr, BYTE Mask = 0>
static void __cdecl finish_startup_reference() {
    if constexpr (Guard != nullptr) {
        const auto flags = *Guard;
        if (flags & Mask) return;
        *Guard = flags | Mask;
    }
    release(Owner);
}

template <auto& Owner, volatile BYTE* Guard = nullptr, BYTE Mask = 0>
static void start_reference() {
    Owner = nullptr;
    crt_register_exit_0048c6ea(finish_startup_reference<Owner, Guard, Mask>);
}

void __cdecl start_guarded_reference_00413ca0() { start_reference<guarded_reference_004c8938, &reference_guard_004c8940, 1>(); }
void __cdecl start_app_reference_004024d0() { start_reference<app_004c88f8>(); }
void __cdecl start_window_reference_00402510() { start_reference<window_004c88f4>(); }
void __cdecl start_secondary_view_00402550() { start_reference<secondary_view_004c88f0>(); }
void __cdecl start_auxiliary_reference_00402590() { start_reference<auxiliary_reference_004c88fc>(); }

void __cdecl start_guarded_reference_0041a9f0() { start_reference<guarded_reference_004c8958, &reference_guard_004c8979, 1>(); }
void __cdecl start_guarded_reference_0041aa40() { start_reference<guarded_reference_004c8960, &reference_guard_004c8978, 1>(); }
void __cdecl start_guarded_reference_0041aa90() { start_reference<guarded_reference_004c8970, &reference_guard_004c8978, 2>(); }
void __cdecl start_guarded_reference_0041aae0() { start_reference<guarded_reference_004c896c, &reference_guard_004c8978, 4>(); }
void __cdecl start_guarded_reference_0041ab30() { start_reference<guarded_reference_004c8964, &reference_guard_004c8978, 8>(); }
void __cdecl start_guarded_reference_0041ab80() { start_reference<guarded_reference_004c895c, &reference_guard_004c8978, 0x10>(); }
void __cdecl start_seed_reference_0041b680() {
    seed_reference_004c8968 = retain(get_command_seed());
    crt_register_exit_0048c6ea(finish_startup_reference<seed_reference_004c8968, &reference_guard_004c897a, 1>);
}

NativeMethod const ref_base_vtable_004a7548[]{
    reinterpret_cast<NativeMethod>(delete_ref_base_00401f00),
};
NativeMethod const worker_event_vtable_004a92d8[]{
    reinterpret_cast<NativeMethod>(delete_worker_event_0043cd50),
};
NativeMethod const worker_base_vtable_004a9350[]{
    reinterpret_cast<NativeMethod>(worker_clear_running_0043ffd0),
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
    reinterpret_cast<NativeMethod>(worker_not_current_0043ffe0),
    reinterpret_cast<NativeMethod>(worker_pure_call_0048d388),
    reinterpret_cast<NativeMethod>(delete_worker_base_0043fff0),
    reinterpret_cast<NativeMethod>(worker_signal_00440080),
};

// PumpThread 004A7570..004A7587. 004A7588 is the next RTTI locator.
NativeMethod const worker_primary_vtable_004a7570[]{
    reinterpret_cast<NativeMethod>(launch_primary_worker_00404340),
    reinterpret_cast<NativeMethod>(join_primary_worker_00404390),
    reinterpret_cast<NativeMethod>(is_primary_worker_thread_004043a0),
    reinterpret_cast<NativeMethod>(pump_primary_worker_004043f0),
    reinterpret_cast<NativeMethod>(delete_primary_worker_004044f0),
    reinterpret_cast<NativeMethod>(worker_signal_00440080),
};

void assign_string_00404580(CountedString& target, const CountedString& source,
                            std::uint32_t offset, std::uint32_t count) {
    if (offset > source.length) throw_string_position_0048c119();
    const auto available = source.length - offset;
    const auto length = count < available ? count : available;
    if (&target == &source) {
        erase_counted_string(target, offset + length, available - length);
        erase_counted_string(target, 0, offset);
        return;
    }

    // The native byte test cannot select sharing: it compares 0..255 with -1.
    if (length > max_string_length) throw_string_length_0048c05b();
    target.length = 0;
    if (!length) {
        release_string(target);
        return;
    }
    if (string_is_shared(target)) {
        grow_counted_string(target, length);
    } else if (target.capacity > 0x1fu || target.capacity < length) {
        release_string(target);
        grow_counted_string(target, length);
    }
    const char* bytes = source.bytes ? source.bytes : "";
    std::memcpy(target.bytes, bytes + offset, length);
    target.length = length;
    target.bytes[length] = 0;
}

} // namespace nr2003::runtime::sierraup

// SierraUp's throw metadata names the legacy global type, not std::exception.
class exception {
public:
    exception() noexcept;
    exception(const exception& source);
    virtual ~exception() noexcept;
    virtual const char* what() const noexcept;

private:
    const char* message_;
    int ownsMessage_;
};
static_assert(sizeof(exception) == 0x0c);

// 0048D3CF, 0048D439, 0048D483 and 0048D499.
exception::exception() noexcept : message_(nullptr), ownsMessage_(0) {}

exception::exception(const exception& source) : ownsMessage_(source.ownsMessage_) {
    if (!ownsMessage_) {
        message_ = source.message_;
        return;
    }
    const auto length = std::strlen(source.message_) + 1;
    auto* message = static_cast<char*>(nr2003::runtime::sierraup::cpp_allocate_0048c65e(length));
    if (message) std::memcpy(message, source.message_, length);
    message_ = message;
}

exception::~exception() noexcept {
    if (ownsMessage_) nr2003::runtime::sierraup::crt_free_0048f17d(const_cast<char*>(message_));
}

const char* exception::what() const noexcept {
    return message_ ? message_ : "Unknown exception";
}

namespace WONAPI {

class FileReaderException : public ::exception {
public:
    explicit FileReaderException(const nr2003::runtime::sierraup::CountedString& source);
    FileReaderException(const FileReaderException& source);
    ~FileReaderException() noexcept override;

private:
    nr2003::runtime::sierraup::CountedString detail_;
};
static_assert(sizeof(FileReaderException) == 0x1c);

// ThrowInfo 004BCAE8 names a separate WONAPI type with the same counted detail.
class ArithmeticException : public ::exception {
public:
    explicit ArithmeticException(const nr2003::runtime::sierraup::CountedString& source);
    ArithmeticException(const ArithmeticException& source);
    ~ArithmeticException() noexcept override;

private:
    nr2003::runtime::sierraup::CountedString detail_;
};
static_assert(sizeof(ArithmeticException) == 0x1c);

// ThrowInfo 004B5058 names the packet reader's counted-detail exception.
class ReadBufferException : public ::exception {
public:
    explicit ReadBufferException(const nr2003::runtime::sierraup::CountedString&);
    ReadBufferException(const ReadBufferException&);
    ~ReadBufferException() noexcept override;
private:
    nr2003::runtime::sierraup::CountedString detail_;
};
static_assert(sizeof(ReadBufferException) == 0x1c);

namespace {
using nr2003::runtime::sierraup::CountedString;
using nr2003::runtime::sierraup::assign_string_00404580;
using nr2003::runtime::sierraup::release_string;

void copy_exception_detail(CountedString& detail, const CountedString& source) {
    try {
        assign_string_00404580(detail, source, 0, 0xffffffffu);
    } catch (...) {
        release_string(detail);
        throw;
    }
}
} // namespace

FileReaderException::FileReaderException(const CountedString& source)
    : detail_{source.allocator, nullptr, 0, 0} {
    copy_exception_detail(detail_, source);
}

// 00425540 and 00485650.
FileReaderException::FileReaderException(const FileReaderException& source)
    : exception(source), detail_{source.detail_.allocator, nullptr, 0, 0} {
    copy_exception_detail(detail_, source.detail_);
}

FileReaderException::~FileReaderException() noexcept {
    release_string(detail_);
}

ArithmeticException::ArithmeticException(const CountedString& source)
    : detail_{source.allocator, nullptr, 0, 0} {
    copy_exception_detail(detail_, source);
}

ArithmeticException::ArithmeticException(const ArithmeticException& source)
    : exception(source), detail_{source.detail_.allocator, nullptr, 0, 0} {
    copy_exception_detail(detail_, source.detail_);
}

ArithmeticException::~ArithmeticException() noexcept {
    release_string(detail_);
}

ReadBufferException::ReadBufferException(const CountedString& source)
    : detail_{source.allocator, nullptr, 0, 0} {
    copy_exception_detail(detail_, source);
}

ReadBufferException::ReadBufferException(const ReadBufferException& source)
    : exception(source), detail_{source.detail_.allocator, nullptr, 0, 0} {
    copy_exception_detail(detail_, source.detail_);
}

ReadBufferException::~ReadBufferException() noexcept {
    release_string(detail_);
}

struct ResourceEntry {
    const void* volatile vtable;
    LONG references;
    nr2003::runtime::sierraup::Ref name;
    DWORD id, field10;
    nr2003::runtime::sierraup::Ref text;
    DWORD type;
    nr2003::runtime::sierraup::Ref field1c, field20;
    DWORD dataOffset, dataSize, field2c;
};
static_assert(sizeof(ResourceEntry) == 0x30 && offsetof(ResourceEntry, references) == 4 &&
              offsetof(ResourceEntry, name) == 8 && offsetof(ResourceEntry, id) == 0xc &&
              offsetof(ResourceEntry, field10) == 0x10 && offsetof(ResourceEntry, text) == 0x14 &&
              offsetof(ResourceEntry, type) == 0x18 && offsetof(ResourceEntry, field1c) == 0x1c &&
              offsetof(ResourceEntry, field20) == 0x20 && offsetof(ResourceEntry, dataOffset) == 0x24 &&
              offsetof(ResourceEntry, dataSize) == 0x28 && offsetof(ResourceEntry, field2c) == 0x2c);

// The 004A8DF8 table has ComponentEvent -> WindowEventBase -> RefCount RTTI.
class RefCount {
public:
    virtual ~RefCount() noexcept(false) = default;
    static void operator delete(void* storage) {
        nr2003::runtime::sierraup::crt_free_0048f17d(storage);
    }
    LONG references = 0;
};

class WindowEventBase : public RefCount {
public:
    explicit WindowEventBase(DWORD event = 0) noexcept : type(event) {}
    virtual void deliver() = 0;
    DWORD type;
    nr2003::runtime::sierraup::Ref window = nullptr;
};

static_assert(offsetof(WindowEventBase, type) == 8 && offsetof(WindowEventBase, window) == 0xc);

class RootContainer;

// 004A8DEC uses the same base as ComponentEvent, with no extra fields.
class InputEvent : public WindowEventBase {
public:
    explicit InputEvent(DWORD event) noexcept : WindowEventBase(event) {}
    void deliver() override;
};
static_assert(sizeof(InputEvent) == 0x10);

class ComponentEvent : public WindowEventBase {
    using Ref = nr2003::runtime::sierraup::Ref;

public:
    // 0041E8E0 retains only the owning copy of the source.
    ComponentEvent(Ref view, DWORD event)
        : sourceOwner(nr2003::runtime::sierraup::retain(view)), code(event), source(view) {}

    // 0041E930 / 0040B4A0.
    ~ComponentEvent() noexcept(false) override {
        nr2003::runtime::sierraup::release(sourceOwner);
    }

    void deliver() override;
    Ref sourceOwner;
    DWORD code;
    BYTE broadcast = 0;
    Ref source;
};

static_assert(sizeof(RefCount) == 8 && sizeof(WindowEventBase) == 0x10 &&
              sizeof(ComponentEvent) == 0x20 && offsetof(ComponentEvent, sourceOwner) == 0x10 &&
              offsetof(ComponentEvent, code) == 0x14 && offsetof(ComponentEvent, broadcast) == 0x18 &&
              offsetof(ComponentEvent, source) == 0x1c);

} // namespace WONAPI

namespace nr2003::runtime::sierraup {

namespace {
[[noreturn]] void throw_key_division_by_zero(const IntegerStorage& modulus) {
    struct Detail {
        CountedString value;
        ~Detail() { release_string(value); }
    } detail{{static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&modulus)), nullptr, 0, 0}};
    constexpr char message[] = "div: Divide by zero";
    grow_counted_string(detail.value, sizeof(message) - 1);
    std::memcpy(detail.value.bytes, message, sizeof(message));
    detail.value.length = sizeof(message) - 1;
    throw WONAPI::ArithmeticException(detail.value);
}
} // namespace

// 00448630 copies the counted error at context+0x74, including embedded NULs.
CountedString* copy_context_error_00448630(UpdaterContext* context, CountedString* result) {
    const auto& source = field<CountedString, 0x74>(context);
    result->allocator = source.allocator;
    result->bytes = nullptr;
    result->length = 0;
    result->capacity = 0;
    assign_string_00404580(*result, source, 0, 0xffffffffu);
    return result;
}

Ref construct_narrow_text_0041ba00(void* storage, const char* bytes) {
    auto& text = begin_wide_text(storage);
    return fill_byte_text(text, bytes, static_cast<std::uint32_t>(std::strlen(bytes)));
}

Ref construct_wide_text_0041ba60(void* storage, const wchar_t* units) {
    auto& text = begin_wide_text(storage);
    const auto* end = units;
    while (*end) ++end;
    const auto length = static_cast<std::uint32_t>(end - units);
    reserve_new_wide_text(text, length);
    const auto storedLength = static_cast<WORD>(length);
    text.units[storedLength] = 0;
    text.length = storedLength;
    if (static_cast<std::int32_t>(length) > 0)
        std::memcpy(text.units, units, length * sizeof(wchar_t));
    return reinterpret_cast<Ref>(&text);
}

Ref construct_counted_text_0041bac0(void* storage, const CountedString& source) {
    auto& text = begin_wide_text(storage);
    return fill_byte_text(text, source.bytes ? source.bytes : "", source.length);
}

Ref clone_text_0041b820(void* storage, Ref source) {
    auto& text = begin_wide_text(storage);
    const auto& original = *reinterpret_cast<const WideText*>(source);
    const auto length = original.length;
    reserve_new_wide_text(text, length);
    text.length = length;
    text.units[length] = 0;
    std::memcpy(text.units, original.units, (length + 1u) * sizeof(wchar_t));
    return reinterpret_cast<Ref>(&text);
}

void erase_wide_text_0041bd80(Ref object, int start, int count) {
    auto& text = *reinterpret_cast<WideText*>(object);
    const int length = text.length;
    if (start < 0 || start > length) return;
    // Zero means erase to the end. A negative count is not clamped.
    auto end = static_cast<std::int32_t>(static_cast<std::uint32_t>(start) + static_cast<std::uint32_t>(count));
    if (!count || end > length) end = length;
    const auto tail = static_cast<std::uint32_t>(length) - static_cast<std::uint32_t>(end);
    if (tail) {
        const auto source = reinterpret_cast<std::uintptr_t>(text.units) +
                            static_cast<std::uint32_t>(end) * sizeof(wchar_t);
        std::memmove(text.units + start, reinterpret_cast<const void*>(source), tail * sizeof(wchar_t));
    }
    const auto remaining = tail + static_cast<std::uint32_t>(start);
    reserve_wide_text(text, remaining);
    text.length = static_cast<WORD>(remaining);
    text.units[text.length] = 0;
}

// 00436E50 stores the translated system palette.
void app_load_colors_00436e50(App* app) {
    constexpr int indices[]{0x15, 0x0f, 0x14, 0x10, 0, 0x12, 0x11, 0x0d,
                            0x0e, 0x18, 0x17, 4, 7, 5, 6};
    unsigned i = 0;
    for (const auto index : indices) {
        auto* settings = field<void*, 0x20>(app);
        const auto bgr = GetSysColor(index); // 0042EB30
        field<DWORD*, 0xc>(settings)[i++] =
            ((bgr & 0xffu) << 16) | (bgr & 0xff00u) | ((bgr >> 16) & 0xffu);
    }
}

// 00436FA0.
void app_screen_bounds_00436fa0(RECT& rect) {
    rect.left = rect.top = 0;
    rect.right = GetSystemMetrics(SM_CXSCREEN);
    rect.bottom = GetSystemMetrics(SM_CYSCREEN);
}

// 00436F50: even GetMessageA's -1 goes down the translation path.
void app_pump_00436f50(App* app) {
    MSG message;
    if (GetMessageA(&message, nullptr, 0, 0)) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    } else {
        field<LONG, 0x98>(app) = 0;
    }
}

// The index owners keep their native node layouts.

struct ResourceIdIndex {
    WONAPI::ResourceEntry*& __thiscall slot_0042b5e0(const DWORD* id);
};
struct ResourceNameIndex {
    WONAPI::ResourceEntry*& __thiscall slot_0042b670(const Ref* name);
};

namespace {

template <class Key, class Value = WONAPI::ResourceEntry*>
struct ResourceIndexNode {
    ResourceIndexNode* left;
    ResourceIndexNode* parent;
    ResourceIndexNode* right;
    Key key;
    Value entry;
    BYTE black, nil;

    ResourceIndexNode*& child(bool rightSide) { return rightSide ? right : left; }
};

template <class Tree, class Node>
void rotate_index_node(Tree& tree, Node* node, bool towardRight) {
    auto* pivot = node->child(!towardRight);
    auto* inner = pivot->child(towardRight);
    node->child(!towardRight) = inner;
    if (inner != tree.nil) inner->parent = node;
    auto* parent = node->parent;
    pivot->parent = parent;
    if (node == tree.header->parent) tree.header->parent = pivot;
    else parent->child(towardRight ? node == parent->right : node != parent->left) = pivot;
    pivot->child(towardRight) = node;
    node->parent = pivot;
}

template <class NodeType>
struct IndexTree {
    using Node = NodeType;

    BYTE allocator;
    BYTE comparator;
    Node* header;
    Node* nil;
    BYTE allowDuplicates;
    DWORD count;

    // 0042D2E0 and 00419AB0. Rotations do not move the stored entries.
    void rotate(Node* node, bool towardRight) { rotate_index_node(*this, node, towardRight); }

    void balance_insert(Node* node) {
        while (node != header->parent && !node->parent->black) {
            auto* parent = node->parent;
            auto* grandparent = parent->parent;
            const bool rightSide = parent != grandparent->left;
            auto* uncle = grandparent->child(!rightSide);
            if (!uncle->black) {
                parent->black = uncle->black = 1;
                grandparent->black = 0;
                node = grandparent;
            } else {
                if (node == parent->child(!rightSide)) {
                    node = parent;
                    rotate(node, rightSide);
                    parent = node->parent;
                }
                parent->black = 1;
                grandparent->black = 0;
                rotate(grandparent, !rightSide);
            }
        }
        header->parent->black = 1;
    }
};

template <class Key, class Value = WONAPI::ResourceEntry*>
using ResourceIndexTree = IndexTree<ResourceIndexNode<Key, Value>>;

using IdIndexNode = ResourceIndexNode<DWORD>;
using NameIndexNode = ResourceIndexNode<Ref>;
using IdIndexTree = ResourceIndexTree<DWORD>;
using NameIndexTree = ResourceIndexTree<Ref>;
static_assert(sizeof(IdIndexNode) == 0x18 && sizeof(NameIndexNode) == 0x18 &&
              offsetof(IdIndexNode, left) == 0 && offsetof(IdIndexNode, parent) == 4 &&
              offsetof(IdIndexNode, right) == 8 && offsetof(IdIndexNode, key) == 0xc &&
              offsetof(IdIndexNode, entry) == 0x10 && offsetof(NameIndexNode, key) == 0xc &&
              offsetof(NameIndexNode, entry) == 0x10 && offsetof(IdIndexNode, black) == 0x14 &&
              offsetof(IdIndexNode, nil) == 0x15);
static_assert(sizeof(IdIndexTree) == 0x14 && sizeof(NameIndexTree) == 0x14 &&
              offsetof(IdIndexTree, header) == 4 && offsetof(IdIndexTree, nil) == 8 &&
              offsetof(IdIndexTree, allowDuplicates) == 0xc && offsetof(IdIndexTree, count) == 0x10);

template<class Tree>
void construct_index_sentinels(Tree& tree) {
    using Node = typename Tree::Node;
    tree.allowDuplicates = 0;
    auto* const nil = ::new (cpp_allocate_0048c65e(sizeof(Node))) Node;
    nil->parent = nullptr;
    nil->black = 1;
    tree.nil = nil;
    nil->nil = 1;
    nil->left = nil->right = nullptr;
    auto* const header = ::new (cpp_allocate_0048c65e(sizeof(Node))) Node;
    header->parent = nil;
    header->black = header->nil = 0;
    tree.header = header;
    header->left = header->right = header;
    tree.count = 0;
}

template<class Tree>
void construct_startup_tree(Tree& tree, std::uint32_t previousCleanup) {
    tree.allocator = static_cast<BYTE>(previousCleanup >> 16);
    tree.comparator = static_cast<BYTE>(previousCleanup >> 24);
    construct_index_sentinels(tree);
}

struct DropIndexReference {
    Ref& reference;
    ~DropIndexReference() noexcept(false) { release(reference); }
};

// 0042B720 / 0042A370. The name key is released even if the entry destructor throws.
void release_startup_payload(DWORD&, WONAPI::ResourceEntry*& entry) { release(entry); }
void release_startup_payload(Ref& key, WONAPI::ResourceEntry*& entry) {
    DropIndexReference dropKey{key};
    release(entry);
}

void release_startup_payload(Ref& key, Ref& value) {
    DropIndexReference dropKey{key};
    release(value);
}

void release_startup_payload(Ref& key, std::array<Ref, 3>& value) {
    DropIndexReference dropKey{key}, first{value[0]}, second{value[1]};
    release(value[2]);
}

template<class Tree>
void release_startup_branch(Tree& tree, typename Tree::Node* node) {
    while (node != tree.nil) {
        release_startup_branch(tree, node->right);
        auto* const next = node->left;
        release_startup_payload(node->key, node->entry);
        crt_free_0048f17d(node);
        node = next;
    }
}

template<auto& Tree>
void __cdecl finish_startup_tree() {
    if (Tree.count) {
        release_startup_branch(Tree, Tree.header->parent);
        Tree.header->parent = Tree.nil;
        Tree.count = 0;
        Tree.header->left = Tree.header->right = Tree.header;
    }
    crt_free_0048f17d(Tree.header);
    Tree.header = nullptr;
    Tree.count = 0;
    crt_free_0048f17d(Tree.nil);
    Tree.nil = nullptr;
}

// 0047B7C0 decrements the native tree iterator.
template <class Node>
Node* previous_resource_node(Node* node) {
    if (!node->black && node->parent->parent == node) return node->right;
    if (!node->left->nil) {
        node = node->left;
        while (!node->right->nil) node = node->right;
        return node;
    }
    auto* parent = node->parent;
    while (node == parent->left) {
        node = parent;
        parent = node->parent;
    }
    return parent;
}

bool resource_key_less(DWORD left, DWORD right) {
    return static_cast<LONG>(left) < static_cast<LONG>(right);
}

// 00413DB0 reaches 0041C3D0. Compare all counted units, including NULs.
bool resource_key_less(Ref left, Ref right) {
    const auto& lhs = *reinterpret_cast<const WideText*>(left);
    const auto& rhs = *reinterpret_cast<const WideText*>(right);
    const auto length = lhs.length < rhs.length ? lhs.length : rhs.length;
    const auto* lhsUnits = lhs.units;
    const auto* rhsUnits = rhs.units;
    for (unsigned i = 0; i < length; ++i) {
        const WORD a = upper_wide_0048d772(lhsUnits[i]);
        const WORD b = upper_wide_0048d772(rhsUnits[i]);
        if (a != b) return a < b;
    }
    return lhs.length < rhs.length;
}

DWORD copy_resource_key(DWORD key) { return key; } // 0042E370
Ref copy_resource_key(Ref key) { return retain(key); } // 0042E1C0

// 0042D000 / 0042BE60. The unique paths link through 0042DC10 / 0042D750.
template <class Key>
WONAPI::ResourceEntry*& resource_slot(ResourceIndexTree<Key>& tree, Key key) {
    using Node = ResourceIndexNode<Key>;
    auto* parent = tree.header;
    auto* node = parent->parent;
    bool wentLeft = true;
    while (node != tree.nil) {
        parent = node;
        wentLeft = resource_key_less(key, node->key);
        node = node->child(!wentLeft);
    }

    if (!tree.allowDuplicates) {
        if (!wentLeft || parent != tree.header->left) {
            auto* previous = wentLeft ? previous_resource_node(parent) : parent;
            if (!resource_key_less(previous->key, key)) return previous->entry;
        }
    }

    auto* inserted = ::new (cpp_allocate_0048c65e(sizeof(Node))) Node;
    inserted->parent = parent;
    inserted->black = inserted->nil = 0;
    inserted->left = inserted->right = tree.nil;
    inserted->key = copy_resource_key(key);
    inserted->entry = nullptr;
    ++tree.count;

    if (parent == tree.header) {
        tree.header->left = tree.header->parent = tree.header->right = inserted;
    } else if (node != tree.nil || resource_key_less(key, parent->key)) {
        parent->left = inserted;
        if (parent == tree.header->left) tree.header->left = inserted;
    } else {
        parent->right = inserted;
        if (parent == tree.header->right) tree.header->right = inserted;
    }
    tree.balance_insert(inserted);
    return inserted->entry;
}

} // namespace

using StartupPairTree = ResourceIndexTree<Ref, Ref>;
using StartupTripleTree = ResourceIndexTree<Ref, std::array<Ref, 3>>;
static_assert(sizeof(StartupPairTree::Node) == 0x18 && sizeof(StartupTripleTree::Node) == 0x20);

extern "C" {
StartupPairTree startup_pair_tree_004c89d8;
StartupTripleTree startup_triple_tree_004c89a8, startup_triple_tree_004c89f0;
}

void __cdecl initialize_startup_tree_00425ae0() {
    construct_startup_tree(startup_pair_tree_004c89d8, 0x00402370);
    crt_register_exit_0048c6ea(finish_startup_tree<startup_pair_tree_004c89d8>);
}

void __cdecl initialize_startup_tree_00425c00() {
    construct_startup_tree(startup_triple_tree_004c89a8, 0x00425b20);
    crt_register_exit_0048c6ea(finish_startup_tree<startup_triple_tree_004c89a8>);
}

void __cdecl initialize_startup_tree_00425d20() {
    construct_startup_tree(startup_triple_tree_004c89f0, 0x00425c40);
    crt_register_exit_0048c6ea(finish_startup_tree<startup_triple_tree_004c89f0>);
}

WONAPI::ResourceEntry*& __thiscall ResourceIdIndex::slot_0042b5e0(const DWORD* id) {
    return resource_slot(field<IdIndexTree, 0>(this), *id);
}

WONAPI::ResourceEntry*& __thiscall ResourceNameIndex::slot_0042b670(const Ref* name) {
    struct KeyOwner {
        Ref key;
        ~KeyOwner() noexcept(false) { release(key); }
    } temporary{retain(*name)};
    return resource_slot(field<NameIndexTree, 0>(this), temporary.key);
}

namespace {

struct ScopedText {
    Ref object;
    ~ScopedText() noexcept(false) { release(object); }
};

struct ScopedCountedString {
    CountedString value;

    template <class Copy>
    explicit ScopedCountedString(Copy copy) { copy(value); }
    ~ScopedCountedString() noexcept(false) { release_string(value); }
};

[[noreturn]] void throw_reader_error(const char* text, BYTE allocator);

struct ReaderStream {
    CrtStream* file;
    const void* buffer;
    DWORD length, position;
    BYTE bufferOwned, lengthKnown;

    // 0043E110 leaves the buffer fields alone when the pointer is null.
    void close_0043e110() {
        if (buffer) {
            if (bufferOwned) crt_free_0048f17d(const_cast<void*>(buffer));
            buffer = nullptr;
            length = 0;
            position = 0;
            bufferOwned = 0;
        }
        if (file) {
            close_stream_0048d885(file);
            file = nullptr;
        }
        lengthKnown = 0;
    }

    // 0043E0B0 closes the prior reader even for an empty filename.
    bool open_binary_0043e0b0(const char* path) {
        close_0043e110();
        if (!*path) return false;
        file = open_stream_0048dac3(path, "rb");
        return file != nullptr;
    }

    // 0043E0F0 installs a borrowed view, even for a null pointer.
    void bind_buffer_0043e0f0(const void* data, DWORD size) {
        close_0043e110();
        buffer = data;
        length = size;
        lengthKnown = 1;
    }

    DWORD tell_0043e150() const {
        if (buffer) return position;
        return file ? static_cast<DWORD>(tell_stream_0048e519(file)) : 0;
    }

    DWORD size_0043e170() {
        if (!lengthKnown && file) {
            const DWORD saved = tell_0043e150();
            seek_stream_0048e69c(file, 0, FILE_END);
            length = tell_0043e150();
            lengthKnown = 1;
            seek_0043e1c0(saved);
        }
        return length;
    }

    void seek_0043e1c0(DWORD offset) {
        if (buffer) {
            if (offset >= length) {
                throw_reader_error("Attempt to setpos past end of mem buffer.", static_cast<BYTE>(offset));
            }
            position = offset;
        } else if (file && seek_stream_0048e69c(file, static_cast<LONG>(offset), FILE_BEGIN) != 0) {
            throw_reader_error("Attempt to setpos past end of file.", static_cast<BYTE>(offset));
        }
    }

    // 0043E630 advances the current position, including to the buffer end.
    void skip_0043e630(DWORD bytes) {
        if (buffer) {
            const DWORD next = position + bytes;
            if (next > length) {
                throw_reader_error("Attempt to read past end of mem buffer.", static_cast<BYTE>(bytes));
            }
            position = next;
        } else if (!file) {
            throw_reader_error("NULL File.", static_cast<BYTE>(bytes));
        } else if (seek_stream_0048e69c(file, static_cast<LONG>(bytes), FILE_CURRENT) != 0) {
            throw_reader_error("Attempt to read past end of file.", static_cast<BYTE>(bytes));
        }
    }

    void read_0043e370(void* output, DWORD size) {
        if (buffer) {
            if (position + size > length) {
                throw_reader_error("Attempt to read past end of mem buffer.", static_cast<BYTE>(size));
            }
            const auto* source = reinterpret_cast<const BYTE*>(reinterpret_cast<std::uintptr_t>(buffer) + position);
            auto* destination = static_cast<BYTE*>(output);
            // The native copy moves forward in dwords, then bytes.
            const DWORD bulk = size & ~3u;
            __movsd(reinterpret_cast<DWORD*>(destination), reinterpret_cast<const DWORD*>(source), bulk / 4);
            if (size != bulk) __movsb(destination + bulk, source + bulk, size - bulk);
            position += size;
        } else if (!file) {
            throw_reader_error("NULL File.", static_cast<BYTE>(size));
        } else if (read_stream_0048db04(output, 1, size, file) != size) {
            throw_reader_error("Attempt to read past end of file.", static_cast<BYTE>(size));
        }
    }

    BYTE read_byte_0043e8d0() {
        BYTE value;
        read_0043e370(&value, sizeof(value));
        return value;
    }

    WORD read_word_0043e8f0() {
        WORD value;
        read_0043e370(&value, sizeof(value));
        return value;
    }

    DWORD read_dword_0043e910() {
        DWORD value;
        read_0043e370(&value, sizeof(value));
        return value;
    }
};
static_assert(sizeof(ReaderStream) == 0x14 && offsetof(ReaderStream, file) == 0 &&
              offsetof(ReaderStream, buffer) == 4 && offsetof(ReaderStream, length) == 8 &&
              offsetof(ReaderStream, position) == 0xc && offsetof(ReaderStream, bufferOwned) == 0x10 &&
              offsetof(ReaderStream, lengthKnown) == 0x11);

CountedString default_version_004c8da8;

void fill_counted_text(CountedString& value, const char* text) {
    const auto length = static_cast<std::uint32_t>(std::strlen(text));
    if (!reserve_counted_string(value, length)) return;
    std::memcpy(value.bytes, text, length);
    value.length = length;
    value.bytes[length] = '\0';
}

[[noreturn]] void throw_reader_error(const char* text, BYTE allocator) {
    ScopedCountedString message([&](CountedString& value) {
        value = {allocator, nullptr, 0, 0};
        fill_counted_text(value, text);
    });
    throw WONAPI::FileReaderException(message.value);
}

void __cdecl release_default_version_004398e0() {
    release_string(default_version_004c8da8);
}

template <class Construct>
Ref allocate_text(Construct construct) {
    auto* storage = cpp_allocate_0048c65e(0x10);
    if (!storage) return nullptr;
    try {
        return construct(storage);
    } catch (...) {
        crt_free_0048f17d(storage);
        throw;
    }
}

template <class Action>
struct UpdaterCleanup {
    Action action;
    bool armed = true;

    ~UpdaterCleanup() noexcept(false) { if (armed) action(); }
    void dismiss() { armed = false; }
};

template <class Action>
UpdaterCleanup(Action) -> UpdaterCleanup<Action>;

// 0042E830 and 0042E8B0.
void construct_updater_reader(ResourceReader& reader) {
    reader.builtInResources.construct_004272a0();
    UpdaterCleanup builtIn{[&] { reader.builtInResources.destroy_00427570(); }};
    reader.languageResources.construct_004272a0();
    UpdaterCleanup language{[&] { reader.languageResources.destroy_00427570(); }};
    reader.customResources.construct_004272a0();
    reader.resource = nullptr;
    reader.resizable = 1;
    reader.width = 0;
    reader.height = 0;
    reader.flags10c = 1;
    language.dismiss();
    builtIn.dismiss();
}

void destroy_updater_reader(ResourceReader& reader) {
    UpdaterCleanup builtIn{[&] { reader.builtInResources.destroy_00427570(); }};
    UpdaterCleanup language{[&] { reader.languageResources.destroy_00427570(); }};
    if (reader.resource) FreeResource(reader.resource);
    reader.resource = nullptr;
    reader.customResources.destroy_00427570();
}

// 00418610, 00434820 and 004345F0 allocate only the links of the sentinel.
template <class Node>
void construct_updater_list(UpdaterList<Node>& list, BYTE allocator) {
    list.allocator = allocator;
    auto* head = ::new (cpp_allocate_0048c65e(sizeof(Node))) Node;
    head->next = head;
    head->previous = head;
    list.head = head;
    list.count = 0;
}

// 00417BE0 / 00402210, 004347A0 / 00434690, and 00434850.
template <class Node, class DestroyPayload>
void clear_updater_list(UpdaterList<Node>& list, DestroyPayload destroyPayload) {
    auto* const head = list.head;
    for (auto* node = head->next; node != head;) {
        auto* const next = node->next;
        node->previous->next = next;
        next->previous = node->previous;
        destroyPayload(*node);
        crt_free_0048f17d(node);
        --list.count;
        node = next;
    }
}

template <class Node>
void free_updater_list_head(UpdaterList<Node>& list) {
    crt_free_0048f17d(list.head);
    list.head = nullptr;
    list.count = 0;
}

void destroy_updater_patches(UpdaterList<UpdaterPatchNode>& list) {
    // The list owns the nodes, not their patch pointers.
    clear_updater_list(list, [](UpdaterPatchNode&) {});
    free_updater_list_head(list);
}

} // namespace

struct ServerContextListNode {
    ServerContextListNode* next;
    ServerContextListNode* previous;
    DWORD field08;
    CountedString text;
    std::byte tail[0x14];
};
struct ServerContextTreeNode {
    ServerContextTreeNode *left, *parent, *right;
    DWORD field0c;
    CountedString text;
    std::byte tail[0x18];
    BYTE black, nil;

    ServerContextTreeNode*& child(bool rightSide) { return rightSide ? right : left; }
};
static_assert(sizeof(ServerContextListNode) == 0x30 && offsetof(ServerContextListNode, text) == 0x0c &&
              sizeof(ServerContextTreeNode) == 0x3c && offsetof(ServerContextTreeNode, text) == 0x10 &&
              offsetof(ServerContextTreeNode, black) == 0x38 && offsetof(ServerContextTreeNode, nil) == 0x39);

struct ServerContextTree {
    BYTE allocator, comparator;
    ServerContextTreeNode* header;
    ServerContextTreeNode* nil;
    BYTE allowDuplicates;
    DWORD count;

    ServerContextTreeNode** __thiscall erase_node_00434890(ServerContextTreeNode** result,
                                                          ServerContextTreeNode* position);
};
static_assert(sizeof(ServerContextTree) == 0x14 && offsetof(ServerContextTree, header) == 4 &&
              offsetof(ServerContextTree, nil) == 8 && offsetof(ServerContextTree, count) == 0x10);

namespace {

struct ServerContext {
    const void* volatile vtable;
    LONG references;
    BYTE field08, field09;
    CRITICAL_SECTION lock;
    ServerContextTree tree;
    UpdaterList<ServerContextListNode> list;
};
static_assert(sizeof(ServerContext) == 0x44 && offsetof(ServerContext, references) == 4 &&
              offsetof(ServerContext, lock) == 0xc && offsetof(ServerContext, tree) == 0x24 &&
              offsetof(ServerContext, list) == 0x38);

// 00434620. A failed header allocation does not unwind the unfinished tree.
void construct_server_context_tree(ServerContextTree& tree, BYTE allocator, BYTE comparator) {
    tree.allocator = allocator;
    tree.comparator = comparator;
    tree.allowDuplicates = 0;
    auto* nil = ::new (cpp_allocate_0048c65e(sizeof(ServerContextTreeNode))) ServerContextTreeNode;
    nil->parent = nullptr;
    nil->black = 1;
    nil->nil = 0;
    tree.nil = nil;
    nil->nil = 1;
    nil->left = nullptr;
    nil->right = nullptr;
    auto* header = ::new (cpp_allocate_0048c65e(sizeof(ServerContextTreeNode))) ServerContextTreeNode;
    header->parent = nil;
    header->black = 0;
    header->nil = 0;
    tree.header = header;
    header->left = header;
    header->right = header;
    tree.count = 0;
}

// 00434CB0 / 0042DF20. The header is part of the iterator's parent chain.
template<class Node>
Node* next_index_node(Node* node) {
    if (!node->right->nil) {
        node = node->right;
        while (!node->left->nil) node = node->left;
        return node;
    }
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return node->right != parent ? parent : node;
}

// 00434C70 walks the right branch before freeing the node and continuing left.
void free_server_context_branch(ServerContextTree& tree, ServerContextTreeNode* node) {
    while (node != tree.nil) {
        free_server_context_branch(tree, node->right);
        auto* const left = node->left;
        release_string(node->text);
        crt_free_0048f17d(node);
        node = left;
    }
}

// 00431CF0 and the full-range call to 004346F0 in 00431DC0.
void destroy_server_context_tree(ServerContextTree& tree) {
    if (tree.count) {
        free_server_context_branch(tree, tree.header->parent);
        tree.header->parent = tree.nil;
        tree.count = 0;
        tree.header->left = tree.header;
        tree.header->right = tree.header;
    } else {
        auto* const end = tree.header;
        for (auto* node = end->left; node != end;) {
            auto* const erased = node;
            node = next_index_node(node);
            ServerContextTreeNode* result;
            tree.erase_node_00434890(&result, erased);
        }
    }
    crt_free_0048f17d(tree.header);
    auto* const nil = tree.nil;
    tree.header = nullptr;
    tree.count = 0;
    crt_free_0048f17d(nil);
    tree.nil = nullptr;
}

// 00431CD0 calls 00431DC0 before applying the scalar-delete flag.
void* __fastcall delete_server_context_00431cd0(void* object, void*, unsigned flags) {
    auto& settings = *static_cast<ServerContext*>(object);
    {
        UpdaterCleanup base{[&] { settings.vtable = ref_base_vtable_004a7548; }};
        UpdaterCleanup lock{[&] { DeleteCriticalSection(&settings.lock); }};
        UpdaterCleanup tree{[&] { destroy_server_context_tree(settings.tree); }};
        clear_updater_list(settings.list, [](ServerContextListNode& node) { release_string(node.text); });
        free_updater_list_head(settings.list);
    }
    if (flags & 1u) crt_free_0048f17d(object);
    return object;
}

const decltype(&delete_server_context_00431cd0) server_context_vtable_004a8ffc[]{
    delete_server_context_00431cd0,
};

Ref allocate_server_context() {
    auto* storage = cpp_allocate_0048c65e(sizeof(ServerContext));
    if (!storage) return nullptr;
    auto& settings = *::new (storage) ServerContext;
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
    settings.references = 0;
    settings.vtable = ref_base_vtable_004a7548;
    settings.field08 = 1;
    settings.field09 = 0;
    UpdaterCleanup base{[&] { settings.vtable = ref_base_vtable_004a7548; }};
    InitializeCriticalSection(&settings.lock);
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&settings.lock); }};
    // The native stack bytes denote empty allocator and comparator objects.
    construct_server_context_tree(settings.tree, 0, 0);
    UpdaterCleanup tree{[&] { destroy_server_context_tree(settings.tree); }};
    construct_updater_list(settings.list, 0);
    settings.vtable = server_context_vtable_004a8ffc;
    tree.dismiss();
    lock.dismiss();
    base.dismiss();
    allocation.dismiss();
    return reinterpret_cast<Ref>(&settings);
}

ResourceServerList* allocate_updater_servers() {
    auto* storage = cpp_allocate_0048c65e(sizeof(ResourceServerList));
    if (!storage) return nullptr;
    auto& servers = *::new (storage) ResourceServerList;
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
    construct_updater_list(servers, 0);
    allocation.dismiss();
    return &servers;
}

void destroy_updater_servers(UpdaterContext& context) {
    if (auto* const servers = context.serverList) {
        const auto releaseAddress = [](ResourceServerNode& node) { release_string(node.address); };
        clear_updater_list(*servers, releaseAddress);
        if (auto* const owner = context.serverList) {
            clear_updater_list(*owner, releaseAddress);
            free_updater_list_head(*owner);
            crt_free_0048f17d(owner);
        }
        context.serverList = nullptr;
    }
}

template <std::size_t Count>
void release_updater_strings(CountedString (&values)[Count]) {
    for (auto* end = values + Count; end != values;) release_string(*--end);
}

// 00478E90 with the release argument clear. The allocator is stateless.
void initialize_updater_string(CountedString& value) {
    value.bytes = nullptr;
    value.length = 0;
    value.capacity = 0;
}

// At these sites 00404B00 and 00404920(trim=true) both replace a new string.
void assign_initial_updater_tag(CountedString& value) {
    const auto length = static_cast<std::uint32_t>(std::strlen(reader_tag_text_004c8950));
    if (length > max_string_length) throw_string_length_0048c05b();
    value.length = 0;
    if (!length) {
        release_string(value);
        return;
    }
    if (string_is_shared(value)) {
        grow_counted_string(value, length);
    } else if (value.capacity > 0x1f || value.capacity < length) {
        release_string(value);
        grow_counted_string(value, length);
    }
    std::memcpy(value.bytes, reader_tag_text_004c8950, length);
    value.length = length;
    value.bytes[length] = '\0';
}

} // namespace

namespace {

// 00434890, 00452570, 00452C60 and 0042D330 move the successor node, not its payload.
template<class Tree, class Node>
Node* unlink_index_node(Tree& tree, Node* position) {
    auto* const header = tree.header;
    auto* const nil = tree.nil;
    auto* const successor = next_index_node(position);
    const auto replace = [&](Node* node, Node* replacement) {
        auto* const parent = node->parent;
        if (header->parent == node) header->parent = replacement;
        else parent->child(node != parent->left) = replacement;
    };
    Node* child;
    if (position->left == nil || position->right == nil) {
        child = position->left == nil ? position->right : position->left;
        child->parent = position->parent;
        replace(position, child);
        if (header->left == position) {
            auto* left = position->parent;
            if (position->right != nil) {
                left = child;
                while (!left->left->nil) left = left->left;
            }
            header->left = left;
        }
        if (header->right == position) {
            auto* right = position->parent;
            if (position->left != nil) {
                right = child;
                while (!right->right->nil) right = right->right;
            }
            header->right = right;
        }
    } else {
        child = successor->right;
        position->left->parent = successor;
        successor->left = position->left;
        if (successor == position->right) child->parent = successor;
        else {
            child->parent = successor->parent;
            successor->parent->left = child;
            successor->right = position->right;
            position->right->parent = successor;
        }
        replace(position, successor);
        successor->parent = position->parent;
        const BYTE displaced = successor->black;
        successor->black = position->black;
        position->black = displaced;
    }

    if (position->black == 1) {
        while (child != header->parent && child->black == 1) {
            auto* parent = child->parent;
            const bool rightSide = child != parent->left;
            auto* sibling = parent->child(!rightSide);
            if (!sibling->black) {
                sibling->black = 1;
                parent->black = 0;
                rotate_index_node(tree, parent, rightSide);
                parent = child->parent;
                sibling = parent->child(!rightSide);
            }
            if (sibling->child(rightSide)->black == 1 && sibling->child(!rightSide)->black == 1) {
                sibling->black = 0;
                child = parent;
                continue;
            }
            if (sibling->child(!rightSide)->black == 1) {
                sibling->child(rightSide)->black = 1;
                sibling->black = 0;
                rotate_index_node(tree, sibling, !rightSide);
                sibling = parent->child(!rightSide);
            }
            sibling->black = parent->black;
            parent->black = 1;
            sibling->child(!rightSide)->black = 1;
            rotate_index_node(tree, parent, rightSide);
            break;
        }
        child->black = 1;
    }
    return successor;
}

} // namespace

ServerContextTreeNode** __thiscall ServerContextTree::erase_node_00434890(
    ServerContextTreeNode** result, ServerContextTreeNode* position) {
    auto* const successor = unlink_index_node(*this, position);
    release_string(position->text);
    crt_free_0048f17d(position);
    --count;
    *result = successor;
    return result;
}

// 004317A0..00431CC9. ECX is the context, EAX returns the same pointer.
UpdaterContext* __fastcall construct_updater_context_004317a0(UpdaterContext* context, void*) {
    context->displayName = retain(get_command_seed());
    UpdaterCleanup display{[&] { release(context->displayName); }};

    for (auto& value : context->configuration) initialize_updater_string(value);
    UpdaterCleanup configuration{[&] { release_updater_strings(context->configuration); }};
    context->settings = nullptr;
    UpdaterCleanup settings{[&] { release(context->settings); }};
    construct_updater_reader(context->reader);
    UpdaterCleanup reader{[&] { destroy_updater_reader(context->reader); }};
    construct_updater_list(context->patchList, 0);
    UpdaterCleanup patches{[&] { destroy_updater_patches(context->patchList); }};

    initialize_updater_string(context->workPath);
    initialize_updater_string(context->readerTag);
    for (auto& value : context->requestText) initialize_updater_string(value);
    initialize_updater_string(context->restarterText);
    UpdaterCleanup strings{[&] {
        release_string(context->restarterText);
        release_updater_strings(context->requestText);
        release_string(context->readerTag);
        release_string(context->workPath);
    }};

    {
        ScopedText name{retain(allocate_text([](void* storage) {
            return construct_narrow_text_0041ba00(storage, reader_tag_text_004c8950);
        }))};
        assign_reference(context->displayName, name.object);
    }
    for (unsigned i = 0; i != 8; ++i) assign_initial_updater_tag(context->configuration[i]);

    // The constructor's unwind map does not release the installed server list.
    context->serverList = allocate_updater_servers();
    assign_reference(context->settings, allocate_server_context());
    context->selectedPatch = nullptr;
    context->selectedPatchFlags[0] = 0;
    context->selectedPatchFlags[1] = 0;
    assign_initial_updater_tag(context->readerTag);
    context->timeouts[0] = 60000;
    context->timeouts[2] = 60000;
    context->timeouts[3] = 60000;
    context->timeouts[1] = 120000;
    context->requestFlags[0] = 0;
    context->requestFlags[1] = 0;
    context->restarterFlags[0] = 0;
    context->restarterFlags[1] = 0;

    strings.dismiss();
    patches.dismiss();
    reader.dismiss();
    settings.dismiss();
    configuration.dismiss();
    display.dismiss();
    return context;
}

// 00431E80..004320BB. Install member cleanup before the server-list delete.
void __fastcall destroy_updater_context_00431e80(UpdaterContext* context, void*) {
    UpdaterCleanup display{[&] { release(context->displayName); }};
    UpdaterCleanup configuration{[&] { release_updater_strings(context->configuration); }};
    UpdaterCleanup settings{[&] { release(context->settings); }};
    UpdaterCleanup reader{[&] { destroy_updater_reader(context->reader); }};
    UpdaterCleanup patches{[&] { destroy_updater_patches(context->patchList); }};
    UpdaterCleanup strings{[&] {
        release_string(context->restarterText);
        release_updater_strings(context->requestText);
        release_string(context->readerTag);
        release_string(context->workPath);
    }};
    destroy_updater_servers(*context);
}

namespace {

void detach_shared_text(Ref& object) {
    if (field<DWORD, 4>(object) > 1) {
        assign_reference(object, allocate_text([&](void* storage) { return clone_text_0041b820(storage, object); }));
    }
}

int find_wide_character(Ref text, wchar_t delimiter) {
    const int length = field<WORD, 0xc>(text);
    if (length == 0) return -1;
    const auto* bytes = field<const wchar_t*, 8>(text);
    for (int i = 0; i < length; ++i) {
        if (bytes[i] == delimiter) return i;
    }
    return -1;
}

using WONAPI::ResourceEntry;

struct ScopedResourceEntry {
    ResourceEntry* object;
    ~ScopedResourceEntry() noexcept(false) { release(object); }
};

// 004281B0 and 004281D0: release the four fields in reverse order.
void* __fastcall delete_resource_entry_004281b0(void* object, void*, unsigned flags) {
    auto& record = *static_cast<ResourceEntry*>(object);
    {
        struct RestoreBaseTable {
            ResourceEntry& record;
            ~RestoreBaseTable() { record.vtable = ref_base_vtable_004a7548; }
        } base{record};
        struct DropField {
            Ref& owner;
            ~DropField() noexcept(false) { release(owner); }
        } name{record.name}, text{record.text}, field1c{record.field1c}, field20{record.field20};
    }
    if (flags & 1u) crt_free_0048f17d(object);
    return object;
}

void* (__fastcall* const resource_entry_vtable_004a8f90[])(void*, void*, unsigned){
    delete_resource_entry_004281b0,
};

ResourceEntry* allocate_resource_entry() {
    auto* storage = cpp_allocate_0048c65e(sizeof(ResourceEntry));
    if (!storage) return nullptr;

    auto* record = ::new (storage) ResourceEntry;
    record->vtable = ref_base_vtable_004a7548;
    record->references = 0;
    try {
        record->name = retain(get_command_seed());
        record->id = 0;
        record->field10 = 0;
        try {
            record->text = retain(get_command_seed());
        } catch (...) {
            release(record->name);
            throw;
        }
    } catch (...) {
        record->vtable = ref_base_vtable_004a7548;
        crt_free_0048f17d(record);
        throw;
    }
    record->type = 0xffffffffu;
    record->field1c = nullptr;
    record->field20 = nullptr;
    record->dataOffset = 0;
    record->dataSize = 0;
    record->field2c = 0;
    record->vtable = resource_entry_vtable_004a8f90;
    return retain(record);
}

// 0041B700 reserves for the input length, then clears the live text.
Ref construct_resource_text(void* storage, WORD length) {
    auto& text = begin_wide_text(storage);
    reserve_new_wide_text(text, length);
    text.length = length;
    text.units[length] = 0;
    reserve_new_wide_text(text, 0);
    text.length = 0;
    text.units[0] = 0;
    return reinterpret_cast<Ref>(&text);
}

void append_resource_unit(Ref& object, wchar_t unit) {
    detach_shared_text(object);
    auto& text = *reinterpret_cast<WideText*>(object);
    const unsigned length = text.length + 1u;
    reserve_wide_text(text, length);
    text.length = static_cast<WORD>(length);
    text.units[text.length] = 0;
    text.units[static_cast<int>(text.length) - 1] = unit;
}

// 00427D10 reads bytes. 00427B80 reads wide code units.
template <auto ReadUnit>
Ref read_resource_text(ReaderStream& stream) {
    const WORD length = stream.read_word_0043e8f0();
    ScopedText result{nullptr};
    {
        ScopedText text{retain(allocate_text([&](void* storage) {
            return construct_resource_text(storage, length);
        }))};
        for (unsigned i = 0; i < length; ++i) append_resource_unit(text.object, (stream.*ReadUnit)());
        result.object = retain(text.object);
    }
    const auto object = result.object;
    result.object = nullptr;
    return object;
}

// 00427EA0: update the ID index before the optional name index.
void index_resource_entry(ResourceCollection* collection, ResourceEntry* record) {
    auto& byId = field<ResourceIdIndex, 8>(collection);
    assign_reference(byId.slot_0042b5e0(&record->id), record);
    if (field<BYTE, 4>(collection)) {
        auto& byName = field<ResourceNameIndex, 0x1c>(collection);
        assign_reference(byName.slot_0042b670(&record->name), record);
    }
}

// 004279D0 uses a whole-tree erase when count is nonzero.
template <class Tree>
void clear_resource_index(Tree& tree) {
    auto* const end = tree.header;
    if (tree.count) {
        release_startup_branch(tree, end->parent);
        end->parent = tree.nil;
        tree.count = 0;
        end->left = end->right = end;
    } else {
        for (auto* node = end->left; node != end;) {
            auto* const erased = node;
            node = unlink_index_node(tree, erased);
            release_startup_payload(erased->key, erased->entry);
            crt_free_0048f17d(erased);
            --tree.count;
        }
    }
}

// 004273D0 / 004274A0 own both sentinels.
template <class Tree>
void destroy_resource_index(Tree& tree) {
    clear_resource_index(tree);
    crt_free_0048f17d(tree.header);
    tree.header = nullptr;
    tree.count = 0;
    crt_free_0048f17d(tree.nil);
    tree.nil = nullptr;
}

void __fastcall close_resources_004279d0(ResourceCollection* collection) {
    field<ReaderStream, 0x30>(collection).close_0043e110();
    clear_resource_index(field<IdIndexTree, 8>(collection));
    clear_resource_index(field<NameIndexTree, 0x1c>(collection));
}

// 004285A0: match the signed ID before asking the loader for a type.
ResourceEntry* find_resource_entry(ResourceCollection* collection, DWORD id, int type) {
    const auto& tree = field<IdIndexTree, 8>(collection);
    auto* match = tree.header;
    for (auto* node = match->parent; node != tree.nil;) {
        const bool less = resource_key_less(node->key, id);
        if (!less) match = node;
        node = node->child(less);
    }
    if (match == tree.header || match->key != id) return nullptr;
    collection->load_entry_004282a0(match->entry, type);
    return match->entry;
}

void* __fastcall delete_resources_004273b0(ResourceCollection* collection, void*, unsigned flags) {
    collection->destroy_00427570();
    if (flags & 1u) crt_free_0048f17d(collection);
    return collection;
}

Ref* __fastcall read_resource_image_00428620(ResourceCollection* collection, void*, Ref* output, DWORD id) {
    const auto* entry = find_resource_entry(collection, id, 0);
    *output = entry ? retain(entry->field1c) : nullptr;
    return output;
}

} // namespace

void copy_text_bytes_0041c0d0(Ref, CountedString*);

namespace {

// 004286B0 escapes the counted units without reading past the stored length.
Ref* __cdecl expand_resource_text_004286b0(Ref* output, const Ref* input) {
    const auto& source = *reinterpret_cast<const WideText*>(*input);
    ScopedText result{retain(allocate_text([&](void* storage) {
        return construct_resource_text(storage, source.length);
    }))};
    for (unsigned i = 0; i < source.length; ++i) {
        auto unit = source.units[i];
        switch (unit) {
        case L'\t': append_resource_unit(result.object, L'\\'); unit = L't'; break;
        case L'\n': append_resource_unit(result.object, L'\\'); unit = L'n'; break;
        case L'\\': append_resource_unit(result.object, L'\\'); break;
        }
        append_resource_unit(result.object, unit);
    }
    *output = retain(result.object);
    return output;
}

signed char __fastcall open_resource_file_00427880(ResourceCollection* collection, void*, const Ref* path) {
    method<Method, 8>(collection)(collection);
    assign_reference(field<Ref, 0x44>(collection), *path);
    const ScopedCountedString filename([&](CountedString& result) {
        const ScopedCountedString converted([&](CountedString& text) {
            copy_text_bytes_0041c0d0(*path, &text);
        });
        result = {converted.value.allocator, nullptr, 0, 0};
        assign_string_00404580(result, converted.value, 0, 0xffffffffu);
    });
    auto& stream = field<ReaderStream, 0x30>(collection);
    const auto* bytes = filename.value.bytes ? filename.value.bytes : "";
    return stream.open_binary_0043e0b0(bytes) ? collection->parse_resource_collection_00427f50() : 0;
}

Ref* __fastcall read_resource_text_00428900(ResourceCollection* collection, void*, Ref* output, DWORD id) {
    const auto* entry = find_resource_entry(collection, id, 1);
    if (!entry) {
        *output = retain(allocate_text([](void* storage) {
            return construct_narrow_text_0041ba00(storage, "Invalid String");
        }));
    } else if (field<BYTE, 0x50>(collection)) {
        expand_resource_text_004286b0(output, &entry->text);
    } else {
        *output = retain(entry->text);
    }
    return output;
}

DWORD __fastcall read_resource_color_004289e0(ResourceCollection* collection, void*, DWORD id) {
    const auto* entry = find_resource_entry(collection, id, 3);
    if (!entry) return 0;
    const auto* units = reinterpret_cast<const WideText*>(entry->text)->units;
    DWORD color = 0;
    for (unsigned i = 0; i < 6; ++i) {
        const auto byte = static_cast<signed char>(units[i]);
        int digit;
        if (byte >= '0' && byte <= '9') {
            digit = byte - '0';
        } else {
            const auto upper = static_cast<signed char>(upper_narrow_0048d4fd(byte));
            if (upper < 'A' || upper > 'F') return 0xffffffffu;
            digit = upper - 'A' + 10;
        }
        color = (color << 4) | digit;
        if (!units[i + 1]) return color << (20 - 4 * i);
    }
    return color;
}

NativeMethod const resource_vtable_004a8f74[]{
    reinterpret_cast<NativeMethod>(delete_resources_004273b0),
    reinterpret_cast<NativeMethod>(open_resource_file_00427880),
    reinterpret_cast<NativeMethod>(close_resources_004279d0),
    reinterpret_cast<NativeMethod>(read_resource_image_00428620),
    reinterpret_cast<NativeMethod>(read_resource_text_00428900),
    reinterpret_cast<NativeMethod>(read_resource_color_004289e0),
};

// 0043E0A0 closes only the file. 0043E110 handles the buffer as well.
void destroy_resource_stream(ReaderStream& stream) {
    if (stream.file) close_stream_0048d885(stream.file);
}

struct ResourceByteBuffer {
    const NativeMethod* table;
    LONG references;
    BYTE* bytes;
    DWORD size;
};
static_assert(sizeof(ResourceByteBuffer) == 0x10 && offsetof(ResourceByteBuffer, bytes) == 8);

// 0043DF60 / 0043E030: ByteBuffer owns the transferred packet allocation.
void* __fastcall delete_resource_bytes_0043df60(ResourceByteBuffer* buffer, void*, unsigned flags) {
    crt_free_0048f17d(buffer->bytes);
    buffer->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(buffer);
    return buffer;
}

NativeMethod const resource_byte_buffer_vtable_004a9330[]{
    reinterpret_cast<NativeMethod>(delete_resource_bytes_0043df60),
};

// 00440960 / 00440A00 / 00440A70: zero header bytes, one exact reservation.
// 00440C90 detaches the packet before allocating the 0043DF80 wrapper.
Ref read_resource_bytes(ReaderStream& stream, DWORD size) {
    auto* const bytes = size ? static_cast<BYTE*>(cpp_allocate_0048c65e(size)) : nullptr;
    UpdaterCleanup packet{[&] { crt_free_0048f17d(bytes); }};
    stream.read_0043e370(bytes, size);
    packet.dismiss();
    auto* const storage = cpp_allocate_0048c65e(sizeof(ResourceByteBuffer));
    if (!storage) return nullptr;
    auto* const buffer = ::new (storage) ResourceByteBuffer{
        resource_byte_buffer_vtable_004a9330, 0, bytes, size};
    return reinterpret_cast<Ref>(retain(buffer));
}

} // namespace

// 004272A0. The allocator and comparator have no state.
ResourceCollection* __thiscall ResourceCollection::construct_004272a0() {
    auto& byId = field<IdIndexTree, 8>(this);
    construct_index_sentinels(byId);
    UpdaterCleanup id{[&] { destroy_resource_index(byId); }};
    auto& byName = field<NameIndexTree, 0x1c>(this);
    construct_index_sentinels(byName);
    UpdaterCleanup name{[&] { destroy_resource_index(byName); }};
    auto& stream = *::new (&field<ReaderStream, 0x30>(this)) ReaderStream{};
    UpdaterCleanup reader{[&] { destroy_resource_stream(stream); }};
    field<Ref, 0x44>(this) = retain(get_command_seed());
    field<Ref, 0x48>(this) = nullptr;
    field<NativeMethod const*, 0>(this) = resource_vtable_004a8f74;
    field<BYTE, 4>(this) = 0;
    field<BYTE, 0x50>(this) = 0;
    field<DWORD, 0x4c>(this) = 0;
    reader.dismiss();
    name.dismiss();
    id.dismiss();
    return this;
}

// 00427570. Release the members in reverse order even if close throws.
void __thiscall ResourceCollection::destroy_00427570() {
    field<NativeMethod const*, 0>(this) = resource_vtable_004a8f74;
    UpdaterCleanup id{[&] { destroy_resource_index(field<IdIndexTree, 8>(this)); }};
    UpdaterCleanup name{[&] { destroy_resource_index(field<NameIndexTree, 0x1c>(this)); }};
    UpdaterCleanup reader{[&] { destroy_resource_stream(field<ReaderStream, 0x30>(this)); }};
    UpdaterCleanup tag{[&] { release(field<Ref, 0x44>(this)); }};
    UpdaterCleanup auxiliary{[&] { release(field<Ref, 0x48>(this)); }};
    close_resources_004279d0(this);
}

// 00427780 closes through the vtable before replacing the retained tag.
signed char __thiscall ResourceCollection::bind_memory_reader_00427780(const void* data, DWORD size) {
    method<Method, 8>(this)(this);
    {
        ScopedText tag{retain(allocate_text([](void* storage) {
            return construct_narrow_text_0041ba00(storage, reader_tag_text_004c8950);
        }))};
        assign_reference(field<Ref, 0x44>(this), tag.object);
    }
    field<ReaderStream, 0x30>(this).bind_buffer_0043e0f0(data, size);
    return parse_resource_collection_00427f50();
}

signed char __thiscall ResourceCollection::parse_resource_collection_00427f50() {
    auto& stream = field<ReaderStream, 0x30>(this);
    try {
        const DWORD size = stream.size_0043e170();
        if (size - stream.tell_0043e150() >= 7u) {
            char marker[3];
            stream.read_0043e370(marker, sizeof(marker));
            if (std::memcmp(marker, "WRS", sizeof(marker)) == 0) {
                field<DWORD, 0x4c>(this) = stream.read_dword_0043e910();
            } else {
                stream.seek_0043e1c0(0);
            }
        }

        const DWORD indexOffset = stream.read_dword_0043e910();
        stream.seek_0043e1c0(indexOffset);
        const auto count = static_cast<std::int32_t>(stream.read_dword_0043e910());
        DWORD* lastSize = nullptr;
        DWORD lastOffset = 0;
        for (std::int32_t i = 0; i < count; ++i) {
            ScopedResourceEntry owner{allocate_resource_entry()};
            auto* record = owner.object;
            record->id = stream.read_dword_0043e910();
            record->type = stream.read_word_0043e8f0();
            record->dataOffset = stream.read_dword_0043e910();
            {
                ScopedText name{read_resource_text<&ReaderStream::read_byte_0043e8d0>(stream)};
                assign_reference(record->name, name.object);
            }
            {
                ScopedText text{read_resource_text<&ReaderStream::read_word_0043e8f0>(stream)};
                assign_reference(record->text, text.object);
            }
            if (lastSize) *lastSize = record->dataOffset - lastOffset;
            lastOffset = record->dataOffset;
            lastSize = &record->dataSize;
            index_resource_entry(this, record);
        }
        if (lastSize) *lastSize = indexOffset - lastOffset;
        return 1;
    } catch (WONAPI::FileReaderException&) {
        return 0;
    }
}

// 00406160: only 004A879C has a RootContainer base, at offset zero.
WONAPI::RootContainer* __cdecl cast_root_container_via_0048ce19(Ref component) {
    if (!component || field<const NativeMethod*, 0>(component) != root_container_vtable_004a879c)
        return nullptr;
    return reinterpret_cast<WONAPI::RootContainer*>(component);
}
struct WindowManager;

static Ref default_window_0041da50();

// 00426820 uses the WON path split at 004404B0 and 00440660.
void __fastcall set_image_decoder_filename_00426820(void* decoder, void*, const char* filename) {
    constexpr std::uint32_t rest = 0xffffffffu;
    const auto empty = [](CountedString& value) { value = {}; };
    const auto find_last = [rest](const CountedString& value, char byte) -> std::uint32_t {
        for (auto i = value.length; i; --i)
            if (value.bytes[i - 1] == byte) return i - 1;
        return rest;
    };
    const auto copy_part = [&](CountedString& target, const CountedString& source,
                               std::uint32_t start, std::uint32_t count) {
        ScopedCountedString part(empty);
        assign_string_00404580(part.value, source, start, count);
        assign_string_00404580(target, part.value, 0, rest);
    };

    ScopedCountedString path(empty), folder(empty), basename(empty), stem(empty), suffix(empty);
    {
        ScopedCountedString input(empty);
        fill_counted_text(input.value, filename);
        assign_string_00404580(path.value, input.value, 0, rest);
        for (std::uint32_t i = 0; i < path.value.length; ++i)
            if (path.value.bytes[i] == '\\') path.value.bytes[i] = '/';
    }

    const auto slash = find_last(path.value, '/');
    if (slash != rest) copy_part(folder.value, path.value, 0, slash);
    copy_part(basename.value, path.value, slash == rest ? 0 : slash + 1, rest);

    const auto dot = find_last(basename.value, '.');
    if (dot != rest) {
        copy_part(suffix.value, basename.value, dot + 1, rest);
        copy_part(stem.value, basename.value, 0, dot);
    } else {
        assign_string_00404580(stem.value, basename.value, 0, rest);
    }
    assign_string_00404580(field<CountedString, 0x34>(decoder), suffix.value, 0, rest);
}

extern NativeMethod const image_decoder_vtable_004a8f34[4];

namespace {

struct ImageDisplay;
template <class Pointer>
struct PointerIndexNode {
    PointerIndexNode *left, *parent, *right;
    Pointer key;
    BYTE black, nil;

    PointerIndexNode*& child(bool rightSide) { return rightSide ? right : left; }
};
using DecoderOwnerNode = PointerIndexNode<void*>;
using ResourceDecoderNode = ResourceIndexNode<CountedString, void*>;
using DecoderOwnerTree = IndexTree<DecoderOwnerNode>;
using ResourceDecoderTree = IndexTree<ResourceDecoderNode>;
static_assert(sizeof(DecoderOwnerNode) == 0x14 && offsetof(DecoderOwnerNode, key) == 0xc &&
              offsetof(DecoderOwnerNode, black) == 0x10 && offsetof(DecoderOwnerNode, nil) == 0x11);
static_assert(sizeof(ResourceDecoderNode) == 0x24 && offsetof(ResourceDecoderNode, key) == 0xc &&
              offsetof(ResourceDecoderNode, entry) == 0x1c &&
              offsetof(ResourceDecoderNode, black) == 0x20 && offsetof(ResourceDecoderNode, nil) == 0x21);
static_assert(sizeof(DecoderOwnerTree) == 0x14 && sizeof(ResourceDecoderTree) == 0x14);

struct MultiImageDecoderState {
    NativeMethod const* table;
    ReaderStream* reader;
    DecoderOwnerTree owners;
    ResourceDecoderTree extensions;
    Ref raw;
    CountedString extension;
};
static_assert(sizeof(MultiImageDecoderState) == 0x44 && offsetof(MultiImageDecoderState, reader) == 4 &&
              offsetof(MultiImageDecoderState, owners) == 8 &&
              offsetof(MultiImageDecoderState, extensions) == 0x1c &&
              offsetof(MultiImageDecoderState, raw) == 0x30 &&
              offsetof(MultiImageDecoderState, extension) == 0x34);

extern NativeMethod const multi_image_decoder_vtable_004a8f48[5];
Ref* __fastcall clear_image_result_0041c810(void*, void*, Ref*);

// 0043FED0 folds counted signed bytes through the CRT's locale lock.
bool counted_text_less(const CountedString& left, const CountedString& right) {
    for (DWORD i = 0; left.bytes && right.bytes && i < left.length && i < right.length; ++i) {
        const auto lhs = static_cast<signed char>(left.bytes[i]);
        const auto rhs = static_cast<signed char>(right.bytes[i]);
        const int a = upper_narrow_0048d4fd(lhs);
        const int b = upper_narrow_0048d4fd(rhs);
        if (a != b) {
            const int first = upper_narrow_0048d4fd(lhs);
            return first < upper_narrow_0048d4fd(rhs);
        }
    }
    return left.length < right.length;
}

bool pointer_key_less(const void* left, const void* right) {
    return reinterpret_cast<std::uintptr_t>(left) < reinterpret_cast<std::uintptr_t>(right);
}

// 0042B890 / 0042C120 / 00479580: descend, then reject an equivalent predecessor.
template <class Tree, class Key, class Less, class CopyPayload>
typename Tree::Node* insert_index_entry(Tree& tree, const Key& key, Less less, CopyPayload copy) {
    using Node = typename Tree::Node;
    auto* const head = tree.header;
    auto* parent = head;
    bool wentLeft = true;
    for (auto* node = head->parent; node != tree.nil; node = parent->child(!wentLeft)) {
        parent = node;
        wentLeft = less(key, node->key);
    }
    if (!tree.allowDuplicates && (!wentLeft || parent != head->left)) {
        auto* const previous = wentLeft ? previous_resource_node(parent) : parent;
        if (!less(previous->key, key)) return previous;
    }

    auto* const inserted = ::new (cpp_allocate_0048c65e(sizeof(Node))) Node;
    inserted->parent = parent;
    inserted->black = inserted->nil = 0;
    inserted->left = inserted->right = tree.nil;
    copy(*inserted, key);
    ++tree.count;
    if (parent == head) {
        head->left = head->parent = head->right = inserted;
    } else if (less(key, parent->key)) {
        parent->left = inserted;
        if (parent == head->left) head->left = inserted;
    } else {
        parent->right = inserted;
        if (parent == head->right) head->right = inserted;
    }
    tree.balance_insert(inserted);
    return inserted;
}

// 0042C0E0 / 0042C770 free the nodes right-first after the deleting walk.
template <class Node>
void free_decoder_branch(Node* node, const Node* nil) {
    while (node != nil) {
        free_decoder_branch(node->right, nil);
        auto* const next = node->left;
        if constexpr (std::is_same_v<Node, ResourceDecoderNode>) release_string(node->key);
        crt_free_0048f17d(node);
        node = next;
    }
}

template <class Tree>
void destroy_decoder_index(Tree& tree) {
    auto* const head = tree.header;
    if (tree.count) {
        free_decoder_branch(head->parent, tree.nil);
        head->parent = tree.nil;
        tree.count = 0;
        head->left = head->right = head;
    }
    crt_free_0048f17d(head);
    tree.header = nullptr;
    tree.count = 0;
    crt_free_0048f17d(tree.nil);
    tree.nil = nullptr;
}

// 0042BCA0 finds the first not-less key, then tests the other direction.
template <class Tree>
typename Tree::Node* find_counted_index_entry(const Tree& tree, const CountedString& key) {
    auto* match = tree.header;
    for (auto* node = match->parent; node != tree.nil;) {
        if (counted_text_less(node->key, key)) {
            node = node->right;
        } else {
            match = node;
            node = node->left;
        }
    }
    if (match == tree.header || counted_text_less(key, match->key)) return nullptr;
    return match;
}

using DecodeImage = Ref* (__thiscall*)(void*, Ref*, ImageDisplay*);
using DecodeRawImage = Ref* (__thiscall*)(void*, Ref*);

// 00426120 / 00426100 restore the base table before optional scalar deletion.
void destroy_image_decoder_base_00426120(void* decoder) {
    field<NativeMethod const*, 0>(decoder) = image_decoder_vtable_004a8f34;
}

void* __fastcall delete_image_decoder_base_00426100(void* decoder, void*, unsigned flags) {
    destroy_image_decoder_base_00426120(decoder);
    if (flags & 1u) crt_free_0048f17d(decoder);
    return decoder;
}

// 00426130 decodes a raw object, then asks that object's display-conversion slot.
Ref* __fastcall decode_image_base_00426130(void* decoder, void*, Ref* output, ImageDisplay* display) {
    Ref raw = nullptr;
    method<DecodeRawImage, 4>(decoder)(decoder, &raw);
    const ScopedText owner{raw};
    if (raw) method<DecodeImage, 0xc>(raw)(raw, output, display);
    else *output = nullptr;
    return output;
}

// 00426260 / 004262A0 borrow the reader only when it is backed by a file or buffer.
void decode_image_reader_00426260(void* codec, Ref* output, ImageDisplay* display, ReaderStream& reader) {
    if (!reader.file && !reader.buffer) {
        *output = nullptr;
        return;
    }
    field<ReaderStream*, 4>(codec) = &reader;
    method<DecodeImage, 0>(codec)(codec, output, display);
}

void decode_raw_reader_004262a0(void* codec, Ref* output, ReaderStream& reader) {
    if (!reader.file && !reader.buffer) {
        *output = nullptr;
        return;
    }
    field<ReaderStream*, 4>(codec) = &reader;
    method<DecodeRawImage, 4>(codec)(codec, output);
}

void cache_codec_raw_image(Ref& raw, void* codec) {
    Ref decoded = nullptr;
    const auto* const output = method<DecodeRawImage, 0xc>(codec)(codec, &decoded);
    const ScopedText owner{decoded};
    assign_reference(raw, *output);
}

// 00426A10 / 00426B80 drop the cached raw image before lookup.
Ref* __fastcall decode_resource_image_00426a10(MultiImageDecoderState* decoder, void*,
                                              Ref* output, ImageDisplay* display) {
    release(decoder->raw);
    decoder->raw = nullptr;
    Ref result = nullptr;
    if (auto* const match = find_counted_index_entry(decoder->extensions, decoder->extension)) {
        decode_image_reader_00426260(match->entry, &result, display, *decoder->reader);
        const ScopedText image{result};
        if (result) cache_codec_raw_image(decoder->raw, match->entry);
        *output = retain(result);
    } else {
        *output = nullptr;
    }
    return output;
}

Ref* __fastcall decode_resource_raw_00426b80(MultiImageDecoderState* decoder, void*, Ref* output) {
    release(decoder->raw);
    decoder->raw = nullptr;
    Ref result = nullptr;
    if (auto* const match = find_counted_index_entry(decoder->extensions, decoder->extension)) {
        decode_raw_reader_004262a0(match->entry, &result, *decoder->reader);
        const ScopedText image{result};
        if (result) cache_codec_raw_image(decoder->raw, match->entry);
        *output = retain(result);
    } else {
        *output = nullptr;
    }
    return output;
}

Ref* __fastcall get_resource_raw_00426cf0(MultiImageDecoderState* decoder, void*, Ref* output,
                                         BYTE always) {
    auto* const raw = decoder->raw;
    *output = raw && (always || field<LONG, 0x10>(raw) > 1) ? retain(raw) : nullptr;
    return output;
}

} // namespace

NativeMethod const image_decoder_vtable_004a8f34[]{
    reinterpret_cast<NativeMethod>(decode_image_base_00426130),
    reinterpret_cast<NativeMethod>(worker_pure_call_0048d388),
    reinterpret_cast<NativeMethod>(delete_image_decoder_base_00426100),
    reinterpret_cast<NativeMethod>(clear_image_result_0041c810),
};

// 004262E0 / 004B2AE8 unwind only members whose construction finished.
void* __fastcall construct_multi_image_decoder_004262e0(void* storage, void*) {
    auto* const decoder = ::new (storage) MultiImageDecoderState;
    decoder->table = image_decoder_vtable_004a8f34;
    decoder->reader = nullptr;
    UpdaterCleanup base{[&] { destroy_image_decoder_base_00426120(decoder); }};
    decoder->owners.allocator = decoder->owners.comparator = 0;
    construct_index_sentinels(decoder->owners);
    UpdaterCleanup owners{[&] { destroy_decoder_index(decoder->owners); }};
    decoder->extensions.allocator = decoder->extensions.comparator = 0;
    construct_index_sentinels(decoder->extensions);
    decoder->raw = nullptr;
    decoder->extension = {};
    decoder->table = multi_image_decoder_vtable_004a8f48;
    owners.dismiss();
    base.dismiss();
    return decoder;
}

// 004264B0 / 004B2B18 delete each distinct codec in ascending address order.
void __fastcall destroy_multi_image_decoder_004264b0(void* storage, void*) {
    auto* const decoder = static_cast<MultiImageDecoderState*>(storage);
    decoder->table = multi_image_decoder_vtable_004a8f48;
    UpdaterCleanup base{[&] { destroy_image_decoder_base_00426120(decoder); }};
    UpdaterCleanup owners{[&] { destroy_decoder_index(decoder->owners); }};
    UpdaterCleanup extensions{[&] { destroy_decoder_index(decoder->extensions); }};
    UpdaterCleanup raw{[&] { release(decoder->raw); }};
    UpdaterCleanup extension{[&] { release_string(decoder->extension); }};
    auto* const end = decoder->owners.header;
    for (auto* node = end->left; node != end; node = next_index_node(node)) {
        if (auto* const codec = node->key) method<DeleteMethod, 8>(codec)(codec, 1);
    }
}

// 004266E0 publishes ownership before allocating the case-insensitive key.
void __fastcall register_image_decoder_004266e0(void* storage, void*, void* codec, const char* extension) {
    auto* const decoder = static_cast<MultiImageDecoderState*>(storage);
    insert_index_entry(decoder->owners, codec, pointer_key_less,
                       [](DecoderOwnerNode& node, void* key) { node.key = key; });

    const ScopedCountedString name([&](CountedString& value) {
        value = {static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(extension)), nullptr, 0, 0};
        fill_counted_text(value, extension);
    });
    ResourceDecoderNode* node;
    {
        const ScopedCountedString key([&](CountedString& value) {
            value = {name.value.allocator, nullptr, 0, 0};
            assign_string_00404580(value, name.value, 0, 0xffffffffu);
        });
        node = insert_index_entry(decoder->extensions, key.value, counted_text_less,
                                  [](ResourceDecoderNode& entry, const CountedString& source) {
            entry.key = {source.allocator, nullptr, 0, 0};
            assign_string_00404580(entry.key, source, 0, 0xffffffffu);
            entry.entry = nullptr;
        });
    }
    node->entry = codec;
}

namespace {

void* __fastcall delete_multi_image_decoder_004263d0(void* decoder, void*, unsigned flags) {
    destroy_multi_image_decoder_004264b0(decoder, nullptr);
    if (flags & 1u) crt_free_0048f17d(decoder);
    return decoder;
}

NativeMethod const multi_image_decoder_vtable_004a8f48[]{
    reinterpret_cast<NativeMethod>(decode_resource_image_00426a10),
    reinterpret_cast<NativeMethod>(decode_resource_raw_00426b80),
    reinterpret_cast<NativeMethod>(delete_multi_image_decoder_004263d0),
    reinterpret_cast<NativeMethod>(clear_image_result_0041c810),
    reinterpret_cast<NativeMethod>(get_resource_raw_00426cf0),
};

} // namespace

// 004282A0 / 0049CF00: the local file closes after the counted path is dropped.
Ref __thiscall ResourceCollection::load_entry_004282a0(ResourceEntry* entry, int type) {
    if (type != -1 && entry->type != static_cast<DWORD>(type)) return nullptr;
    if (entry->field1c) return entry->field1c;

    ReaderStream local{};
    UpdaterCleanup close{[&] { destroy_resource_stream(local); }};
    auto* stream = &field<ReaderStream, 0x30>(this);
    ScopedCountedString path([&](CountedString& value) {
        value = {static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(entry) >> 24), nullptr, 0, 0};
    });
    if (entry->type != 1) {
        {
            const ScopedCountedString converted([&](CountedString& value) {
                copy_text_bytes_0041c0d0(entry->text, &value);
            });
            assign_string_00404580(path.value, converted.value, 0, 0xffffffffu);
        }
        if (entry->field2c) {
            if (!local.open_binary_0043e0b0(path.value.bytes ? path.value.bytes : "")) return nullptr;
            stream = &local;
        } else {
            stream->seek_0043e1c0(entry->dataOffset);
        }
    }

    if (entry->type == 0) {
        auto& window = field<Ref, 0x48>(this);
        if (!window) assign_reference(window, default_window_0041da50());
        if (!window) return nullptr;
        auto* const display = field<ImageDisplay*, 0x28>(window);
        if (!display) return nullptr;

        auto* const manager = field<WindowManager*, 0x78>(window);
        auto* const decoder = &field<std::byte, 0x24>(manager);
        set_image_decoder_filename_00426820(decoder, nullptr, path.value.bytes ? path.value.bytes : "");
        Ref result = nullptr;
        decode_image_reader_00426260(decoder, &result, display, *stream);
        ScopedText loaded{result};
        assign_reference(entry->field1c, loaded.object);
    } else if (entry->type == 2) {
        try {
            ScopedText loaded{read_resource_bytes(*stream, entry->dataSize)};
            assign_reference(entry->field1c, loaded.object);
        } catch (WONAPI::FileReaderException&) {
            // 004B2EE8 / 0042845D: only packet construction and publication are guarded.
        }
    }
    return entry->field1c;
}

namespace {
// 00406160 asks RTTI to cast the top component, not each ancestor.
WONAPI::RootContainer* resolve_component_root_00406160(Ref view) {
    while (auto* parent = field<Ref, 8>(view)) view = parent;
    return cast_root_container_via_0048ce19(view);
}
} // namespace

// 00406190 / 0041DA50: only a failed root cast uses the manager.
Ref __fastcall resolve_view_context_00406190(Ref view, void*) {
    if (auto* root = resolve_component_root_00406160(view)) return field<Ref, 0xa8>(root);
    return default_window_0041da50();
}
RootView* construct_root_view_00406210(void* storage);
Ref construct_secondary_handler_00442240(void* storage);
void __cdecl secondary_view_action_004034a0();
BYTE __cdecl extract_restarter_00402780();
BYTE __cdecl launch_restarter_00402a10(const CountedString* updatePath);

namespace {
using LayoutNotice = void (__thiscall*)(void*, void*);
using CaptionCallback = void (__cdecl*)(const Ref*);
using EventNotice = void (__thiscall*)(void*, void*);
using WONAPI::ComponentEvent;

using WindowViewNode = PointerIndexNode<Ref>;
static_assert(offsetof(WindowViewNode, key) == 0xc && offsetof(WindowViewNode, nil) == 0x11);

// 0041DFE0 visits all children, even after one rejects activation.
bool approve_window_activation_0041dfe0(Ref window) {
    auto& head = field<WindowViewNode*, 0x84>(window);
    bool approved = true;
    for (auto* node = head->left; node != head; node = next_index_node(node)) {
        if (!approve_window_activation_0041dfe0(node->key)) approved = false;
    }
    if (!approved) return false;

    using Approve = BYTE (__thiscall*)(void*);
    auto* const root = field<Ref, 0xa8>(window);
    if (!method<Approve, 0x58>(root)(root)) return false;
    using Callback = BYTE (__cdecl*)(Ref);
    const auto callback = field<Callback, 0x98>(window);
    return !callback || callback(window) != 0;
}

struct WindowViewEntry {
    WindowViewEntry *next, *previous;
    Ref view;
};
static_assert(sizeof(WindowViewEntry) == 0xc);

// 00406AB0 and 00406020 translate the window's mouse position into view coordinates.
void update_view_mouse_00406ab0(Ref view) {
    auto* const window = resolve_view_context_00406190(view, nullptr);
    if (!field<BYTE, 0x1f>(window)) return;
    auto x = field<DWORD, 0x10>(window);
    auto y = field<DWORD, 0x14>(window);
    for (auto* parent = view; parent; parent = field<Ref, 8>(parent)) {
        x -= field<DWORD, 0x10>(parent);
        y -= field<DWORD, 0x14>(parent);
    }
    using MouseMove = void (__thiscall*)(void*, LONG, LONG);
    method<MouseMove, 0x30>(view)(view, static_cast<LONG>(x), static_cast<LONG>(y));
}

// 00406770 / 004067C0.
void update_view_modal_state(Ref view, bool blocked) {
    if (!blocked) {
        if (field<LONG, 0x90>(view) > 0) {
            field<DWORD, 0x90>(view) = 0;
            update_view_mouse_00406ab0(view);
        }
        return;
    }
    ++field<DWORD, 0x90>(view);
    if (auto* hovered = field<Ref, 0x3c>(view); hovered && !(field<DWORD, 0x20>(hovered) & 0x8000u)) {
        update_view_mouse_00406ab0(view);
    }
    if (auto* focused = field<Ref, 0x40>(view); focused && !(field<DWORD, 0x20>(focused) & 0x8000u)) {
        method<Method, 0x48>(focused)(focused);
        field<Ref, 0x40>(view) = nullptr;
    }
}

// 0041F940. The ancestors receive the modal-state notification, not the starting view.
void set_modal_view_path_0041f940(Ref view, bool enabled) {
    const auto setFlag = [enabled](Ref item) {
        auto& flags = field<DWORD, 0x20>(item);
        if (enabled) flags |= 0x8000u;
        else flags &= ~0x8000u;
    };
    setFlag(view);
    for (auto* parent = field<Ref, 8>(view); parent; parent = field<Ref, 8>(parent)) {
        setFlag(parent);
        update_view_modal_state(parent, enabled);
    }
}

// 0041E440 (caller 0041F8EB) applies modal state to the Window's root.
void __fastcall set_window_modal_state_0041e440(Ref window, void*, DWORD blocked) {
    update_view_modal_state(field<Ref, 0xa8>(window), static_cast<BYTE>(blocked) != 0);
}

// 00420BA0.
void broadcast_view_event_00420ba0(void* manager, ComponentEvent* event) {
    auto& head = field<WindowViewNode*, 0xfc>(manager);
    for (auto* node = head->left; node != head; node = next_index_node(node)) {
        auto* const view = node->key;
        method<EventNotice, 0x78>(view)(view, event);
    }
}

// 00405E40.
void bubble_view_event_00405e40(Ref view, ComponentEvent* event) {
    while (!event->broadcast) {
        if (auto* listener = field<void*, 0x30>(view)) {
            method<EventNotice, 4>(listener)(listener, event);
            return;
        }
        if (auto* parent = field<Ref, 8>(view)) {
            method<EventNotice, 0x78>(parent)(parent, event);
            return;
        }
        auto* const window = resolve_view_context_00406190(view, nullptr);
        if (!window) return;
        auto* const parentWindow = field<Ref, 0x7c>(window);
        if (!parentWindow) return;
        view = field<Ref, 0xa8>(parentWindow);
        if (!view) return;
    }
}

// 00405D90. Immediate dispatch keeps the event alive across callbacks.
void route_view_event_00405d90(Ref view, ComponentEvent* event, bool immediate) {
    auto* const window = resolve_view_context_00406190(view, nullptr);
    if (!immediate) {
        method<EventNotice, 0x40>(window)(window, event);
        return;
    }
    ScopedText owner{reinterpret_cast<Ref>(retain(event))};
    if (event->broadcast) {
        broadcast_view_event_00420ba0(field<void*, 0x78>(window), event);
    } else {
        bubble_view_event_00405e40(view, event);
    }
}

void notify_view_layout(void* view) {
    if (auto* owner = field<void*, 0x2c>(view)) method<LayoutNotice, 4>(owner)(owner, view);
}

// 004057B0 always calls the position hook, even when the coordinates match.
void set_view_position_004057b0(void* view, LONG x, LONG y, bool notify) {
    field<LONG, 0x10>(view) = x;
    field<LONG, 0x14>(view) = y;
    if (notify) notify_view_layout(view);
    method<Method, 4>(view)(view);
}

} // namespace

// 0041E080 sets the state before allocating and submits even a null event.
BYTE __fastcall activate_window_view_0041e080(Ref window, void*) {
    auto& state = field<DWORD, 8>(window);
    if (state) return 1;
    if (!approve_window_activation_0041dfe0(window)) return 0;

    state = 1;
    void* const storage = cpp_allocate_0048c65e(sizeof(WONAPI::InputEvent));
    auto* const event = storage ? ::new (storage) WONAPI::InputEvent(0xe) : nullptr;
    method<EventNotice, 0x40>(window)(window, event);
    return 1;
}

using WindowManagerTree = IndexTree<WindowViewNode>;
using ManagerResourceTree = ResourceIndexTree<CountedString, Ref>;
static_assert(sizeof(ManagerResourceTree::Node) == 0x24 &&
              offsetof(ManagerResourceTree::Node, entry) == 0x1c &&
              offsetof(ManagerResourceTree::Node, black) == 0x20);
static_assert(sizeof(WindowManagerTree) == 0x14 &&
              offsetof(WindowManagerTree, count) == 0x10);

struct PendingWindowEvent {
    PendingWindowEvent *next, *previous;
    Ref event;
};
static_assert(sizeof(PendingWindowEvent) == 0xc);

struct WindowManager {
    NativeMethod const* table;
    LONG references;
    CRITICAL_SECTION lock;
    Ref colorScheme;
    alignas(4) std::byte decoder[0x44];
    Ref defaultFont, resource6c;
    ManagerResourceTree namedFonts;
    DWORD tick;
    BYTE flag88, flag89, flag8a, flag8b;
    DWORD inputFlags;
    BYTE flag90;
    LONG loopDepth, loopLimit, exitCode;
    Ref modalWindow, modalView, retainedWindow, hoverWindow, retainedView;
    UpdaterList<WindowViewEntry> viewStack;
    Ref cursorWindow;
    void* cursorToken;
    Ref defaultWindow;
    DWORD windowCount;
    WindowManagerTree windows;
    UpdaterList<PendingWindowEvent> events;
    Ref listenerF0, listenerF4;
    WindowManagerTree broadcastWindows;
};
static_assert(sizeof(WindowManager) == 0x10c && offsetof(WindowManager, lock) == 8 &&
              offsetof(WindowManager, decoder) == 0x24 && offsetof(WindowManager, defaultFont) == 0x68 &&
              offsetof(WindowManager, namedFonts) == 0x70 &&
              offsetof(WindowManager, loopDepth) == 0x94 && offsetof(WindowManager, viewStack) == 0xb4 &&
              offsetof(WindowManager, defaultWindow) == 0xc8 && offsetof(WindowManager, windows) == 0xd0 &&
              offsetof(WindowManager, events) == 0xe4 && offsetof(WindowManager, broadcastWindows) == 0xf8);

// 0041EB68 is the sole store. The app owner is the intrusive slot 004C88F8.
WindowManager* window_manager_004c897c;

struct FontDescription {
    CountedString face;
    DWORD style;
    LONG points;
};
static_assert(sizeof(FontDescription) == 0x18 && offsetof(FontDescription, face) == 0 &&
              offsetof(FontDescription, style) == 0x10 && offsetof(FontDescription, points) == 0x14);

namespace {

using WindowChildIndex = IndexTree<WindowViewNode>;
using WindowFontCache = ResourceIndexTree<FontDescription, Ref>;

static_assert(sizeof(WindowChildIndex) == 0x14 && sizeof(WindowFontCache) == 0x14 &&
              sizeof(WindowFontCache::Node) == 0x2c &&
              offsetof(WindowFontCache::Node, key) == 0xc &&
              offsetof(WindowFontCache::Node, entry) == 0x24 &&
              offsetof(WindowFontCache::Node, black) == 0x28 &&
              offsetof(WindowFontCache::Node, nil) == 0x29);

struct RootDirtyRegion {
    DWORD word10, word14;
    Ref owner;
};

using RootDirtyIndex = ResourceIndexTree<DWORD, RootDirtyRegion>;
static_assert(sizeof(RootDirtyIndex) == 0x14 && sizeof(RootDirtyIndex::Node) == 0x20 &&
              offsetof(RootDirtyIndex::Node, key) == 0xc &&
              offsetof(RootDirtyIndex::Node, entry) + offsetof(RootDirtyRegion, owner) == 0x18 &&
              offsetof(RootDirtyIndex::Node, black) == 0x1c &&
              offsetof(RootDirtyIndex::Node, nil) == 0x1d);

// 00419300 drops the dirty entry's owner. 00418C20 borrows its pointer key.
// 004220D0 borrows child keys. 0041DD10 drops the cached font before the face.
template<bool OwnsPointerKey>
void drop_index_entry(WindowViewNode& node) {
    if constexpr (OwnsPointerKey) release(node.key);
}
template<bool>
void drop_index_entry(RootDirtyIndex::Node& node) { release(node.entry.owner); }
template<bool>
void drop_index_entry(WindowFontCache::Node& node) {
    UpdaterCleanup face{[&] { release_string(node.key.face); }};
    release(node.entry);
}

template <bool OwnsPointerKey, class Tree>
void free_window_branch(Tree& tree, typename Tree::Node* node) {
    while (node != tree.nil) {
        free_window_branch<OwnsPointerKey>(tree, node->right);
        auto* const next = node->left;
        drop_index_entry<OwnsPointerKey>(*node);
        crt_free_0048f17d(node);
        node = next;
    }
}

template <bool OwnsPointerKey = false, class Tree>
void clear_window_index(Tree& tree) {
    if (tree.count) {
        free_window_branch<OwnsPointerKey>(tree, tree.header->parent);
        tree.header->parent = tree.nil;
        tree.count = 0;
        tree.header->left = tree.header->right = tree.header;
    } else {
        for (auto* node = tree.header->left; node != tree.header;) {
            auto* const erased = node;
            node = unlink_index_node(tree, erased);
            drop_index_entry<OwnsPointerKey>(*erased);
            crt_free_0048f17d(erased);
            --tree.count;
        }
    }
}

// 0041D710 and 0041D7D0 / 00421150 clear the entries, then free header and nil.
template <bool OwnsPointerKey = false, class Tree>
void destroy_window_index(Tree& tree) {
    clear_window_index<OwnsPointerKey>(tree);
    crt_free_0048f17d(tree.header);
    tree.header = nullptr;
    tree.count = 0;
    crt_free_0048f17d(tree.nil);
    tree.nil = nullptr;
}

template <class Tree>
void construct_window_index(Tree& tree) {
    // The native empty allocator and comparator copy an unspecified stack byte.
    tree.allocator = tree.comparator = 0;
    construct_index_sentinels(tree);
}

} // namespace

struct Window {
    NativeMethod const* table;
    LONG references;
    DWORD state;
    Ref surface;
    DWORD pointerX, pointerY, word18;
    BYTE buttonState[4];
    Ref cursor;
    BYTE cursorVisible;
    Ref display;
    BYTE unknown2c[0xf];
    BYTE flag3b;
    BYTE unknown3c[8];
    DWORD tick44, width, height, limit50, limit54;
    BYTE pendingResize;
    DWORD pendingWidth, pendingHeight, resizeDelay, resizeTick, resizeDepth, style;
    BYTE flag74, flag75;
    WindowManager* manager;
    Window* parent;
    WindowChildIndex children;
    Ref ref94;
    DWORD word98;
    Ref icon, caption;
    BYTE flagA4;
    Ref root;
    WindowFontCache fonts;
    Ref refC0;
};
static_assert(sizeof(Window) == 0xc4 && offsetof(Window, references) == 4 &&
              offsetof(Window, state) == 8 && offsetof(Window, surface) == 0xc &&
              offsetof(Window, buttonState) == 0x1c && offsetof(Window, cursor) == 0x20 &&
              offsetof(Window, cursorVisible) == 0x24 && offsetof(Window, display) == 0x28 &&
              offsetof(Window, flag3b) == 0x3b && offsetof(Window, tick44) == 0x44 &&
              offsetof(Window, pendingResize) == 0x58 && offsetof(Window, pendingWidth) == 0x5c &&
              offsetof(Window, style) == 0x70 && offsetof(Window, flag74) == 0x74 &&
              offsetof(Window, manager) == 0x78 && offsetof(Window, parent) == 0x7c &&
              offsetof(Window, children) == 0x80 && offsetof(Window, ref94) == 0x94 &&
              offsetof(Window, icon) == 0x9c && offsetof(Window, caption) == 0xa0 &&
              offsetof(Window, flagA4) == 0xa4 && offsetof(Window, root) == 0xa8 &&
              offsetof(Window, fonts) == 0xac && offsetof(Window, refC0) == 0xc0);

namespace {
// 0041ACB0 orders by signed point size, signed style, then the folded face.
bool font_description_less(const FontDescription& left, const FontDescription& right) {
    if (left.points != right.points) return left.points < right.points;
    if (left.style != right.style) return static_cast<LONG>(left.style) < static_cast<LONG>(right.style);
    return counted_text_less(left.face, right.face);
}

// The native copies at 0041DBE0 and 00422C30 do not share the face buffer.
void copy_font_description(FontDescription& destination, const FontDescription& source) {
    destination.face = {source.face.allocator, nullptr, 0, 0};
    assign_string_00404580(destination.face, source.face, 0, 0xffffffffu);
    destination.style = source.style;
    destination.points = source.points;
}
} // namespace

// 0041DA60 inserts the key before dispatch. A null entry must try +04 again.
Ref* __fastcall cached_window_font_0041da60(Window* window, void*, Ref* output,
                                             const FontDescription* description) {
    WindowFontCache::Node* node;
    {
        FontDescription key;
        copy_font_description(key, *description);
        UpdaterCleanup face{[&] { release_string(key.face); }};
        node = insert_index_entry(window->fonts, key, font_description_less,
                                  [](WindowFontCache::Node& entry, const FontDescription& source) {
            copy_font_description(entry.key, source);
            entry.entry = nullptr;
        });
    }

    ScopedText font{retain(node->entry)};
    if (!font.object) {
        {
            using MakeFont = Ref* (__thiscall*)(Window*, Ref*, const FontDescription*);
            ScopedText created{nullptr};
            auto* const result = method<MakeFont, 4>(window)(window, &created.object, description);
            assign_reference(font.object, *result);
        }
        assign_reference(node->entry, font.object);
    }
    *output = retain(font.object);
    return output;
}

// 0041F260 returns the named entry even when its stored font is null.
Ref __fastcall lookup_manager_font_0041f260(WindowManager* manager, void*, const CountedString* name) {
    if (auto* const entry = find_counted_index_entry(manager->namedFonts, *name)) return entry->entry;
    if (!manager->defaultFont) {
        // 0041F2A5 reads the low byte of the argument slot, not of *name.
        FontDescription description{{static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(name)),
                                     nullptr, 0, 0}, 0, 8};
        UpdaterCleanup face{[&] { release_string(description.face); }};
        fill_counted_text(description.face, "Tahoma"); // 004C018C
        ScopedText font{nullptr};
        cached_window_font_0041da60(reinterpret_cast<Window*>(manager->defaultWindow), nullptr,
                                    &font.object, &description);
        assign_reference(manager->defaultFont, font.object);
    }
    return manager->defaultFont;
}

// 004061F0 borrows both the window context and the result.
Ref __fastcall lookup_component_font_004061f0(Ref component, void*, const CountedString* name) {
    auto* const window = reinterpret_cast<Window*>(resolve_view_context_00406190(component, nullptr));
    return lookup_manager_font_0041f260(window->manager, nullptr, name);
}

// 004B1E98: arm cleanup only after the corresponding member finishes construction.
Window* __fastcall construct_window_base_0041d4b0(void* storage) {
    auto& w = *::new (storage) Window;
    w.references = 0;
    w.table = ref_base_vtable_004a7548;
    UpdaterCleanup base{[&] { w.table = ref_base_vtable_004a7548; }};
    w.surface = nullptr;
    UpdaterCleanup surface{[&] { release(w.surface); }};
    w.display = nullptr;
    UpdaterCleanup display{[&] { release(w.display); }};
    construct_window_index(w.children); // 004187F0
    UpdaterCleanup children{[&] { destroy_window_index(w.children); }};
    w.ref94 = nullptr;
    UpdaterCleanup ref94{[&] { release(w.ref94); }};
    w.icon = nullptr;
    UpdaterCleanup icon{[&] { release(w.icon); }};
    w.caption = retain(get_command_seed());
    UpdaterCleanup caption{[&] { release(w.caption); }};
    w.root = nullptr;
    UpdaterCleanup root{[&] { release(w.root); }};
    construct_window_index(w.fonts); // 004227A0
    UpdaterCleanup fonts{[&] { destroy_window_index(w.fonts); }};
    w.refC0 = nullptr;
    UpdaterCleanup refC0{[&] { release(w.refC0); }};

    w.table = window_base_vtable_004a8da4;
    w.manager = window_manager_004c897c;
    w.parent = nullptr;
    Ref view = nullptr;
    if (auto* const raw = cpp_allocate_0048c65e(0xe8)) {
        UpdaterCleanup allocation{[&] { crt_free_0048f17d(raw); }};
        view = construct_root_container_00411890(raw, nullptr, &w);
        allocation.dismiss();
    }
    assign_reference(w.root, view);

    w.cursor = nullptr;
    w.buttonState[2] = w.buttonState[1] = w.buttonState[0] = w.buttonState[3] = 0;
    w.cursorVisible = 1;
    w.flag3b = 0;
    w.word18 = w.pointerY = w.pointerX = 0;
    w.tick44 = w.width = w.height = 0;
    w.limit50 = w.limit54 = 0xfa00;
    w.pendingResize = 0;
    w.pendingHeight = w.pendingWidth = w.resizeDelay = w.resizeTick = w.style = 0;
    w.state = 2;
    w.flagA4 = w.flag74 = w.flag75 = 0;
    w.resizeDepth = w.word98 = 0;

    Ref title = retain(allocate_text([](void* raw) {
        return construct_narrow_text_0041ba00(raw, "Sierra App"); // 004C00BC
    }));
    UpdaterCleanup temporary{[&] { release(title); }};
    assign_reference(w.caption, title);
    temporary.dismiss();
    release(title);

    refC0.dismiss();
    fonts.dismiss();
    root.dismiss();
    caption.dismiss();
    icon.dismiss();
    ref94.dismiss();
    children.dismiss();
    display.dismiss();
    surface.dismiss();
    base.dismiss();
    return &w;
}

// 0041D8A0 / 004B1F20: an owner that throws is not released twice.
void __fastcall destroy_window_base_0041d8a0(Window* window) {
    auto& w = *window;
    w.table = window_base_vtable_004a8da4;
    UpdaterCleanup base{[&] { w.table = ref_base_vtable_004a7548; }};
    DropIndexReference surface{w.surface}, display{w.display};
    UpdaterCleanup children{[&] { destroy_window_index(w.children); }};
    DropIndexReference ref94{w.ref94}, icon{w.icon}, caption{w.caption}, root{w.root};
    UpdaterCleanup fonts{[&] { destroy_window_index(w.fonts); }};
    release(w.refC0);
}

void* __fastcall delete_window_base_0041d6f0(Window* window, void*, unsigned flags) {
    destroy_window_base_0041d8a0(window);
    if (flags & 1u) crt_free_0048f17d(window);
    return window;
}

// 00437010 restores MSWindow dispatch before any window messages from User32.
void __fastcall destroy_ms_window_00437010(Window* window) {
    auto& hwnd = field<HWND volatile, 0xc4>(window);
    const auto handle = hwnd;
    field<NativeMethod const*, 0>(window) = window_vtable_004a91e4;
    window_detail::close_native_window(handle, hwnd);
    destroy_window_base_0041d8a0(window);
}

void* __fastcall delete_ms_window_00436ff0(Window* window, void*, unsigned flags) {
    destroy_ms_window_00437010(window);
    if (flags & 1u) crt_free_0048f17d(window);
    return window;
}

// 0041DA50 returns the borrowed window owned by the manager's window tree.
static Ref default_window_0041da50() {
    return window_manager_004c897c->defaultWindow;
}

namespace {

struct GifFrameNode {
    GifFrameNode* next;
    GifFrameNode* previous;
    Ref frame;
};

struct GifDictionaryEntry {
    GifDictionaryEntry* prefix;
    BYTE first;
    BYTE last;
    WORD length;
};

struct GifDecoderState {
    NativeMethod const* table;
    ReaderStream* reader;
    ImageDisplay* display;
    CountedString signature;
    WORD screenWidth, screenHeight;
    BYTE paletteBits, colorResolution, hasGlobalPalette, backgroundIndex;
    Ref globalPalette;
    UpdaterList<GifFrameNode> frames;
    WORD loopCount;
    DWORD frameWidth, frameHeight;
    LONG transparentIndex;
    BYTE interlaced;
    Ref framePalette;
    Ref pendingFrame;
    BYTE needsComposition, rawMode;
    Ref displayImage;
    Ref animation;
    GifDictionaryEntry dictionary[4096];
};

static_assert(sizeof(GifFrameNode) == 0xc && offsetof(GifFrameNode, frame) == 8);
static_assert(sizeof(GifDictionaryEntry) == 8 && offsetof(GifDictionaryEntry, first) == 4 &&
              offsetof(GifDictionaryEntry, last) == 5 && offsetof(GifDictionaryEntry, length) == 6);
static_assert(sizeof(GifDecoderState) == 0x805c && offsetof(GifDecoderState, reader) == 4 &&
              offsetof(GifDecoderState, display) == 8 && offsetof(GifDecoderState, signature) == 0xc &&
              offsetof(GifDecoderState, screenWidth) == 0x1c &&
              offsetof(GifDecoderState, paletteBits) == 0x20 &&
              offsetof(GifDecoderState, globalPalette) == 0x24 &&
              offsetof(GifDecoderState, frames) == 0x28 && offsetof(GifDecoderState, loopCount) == 0x34 &&
              offsetof(GifDecoderState, frameWidth) == 0x38 &&
              offsetof(GifDecoderState, transparentIndex) == 0x40 &&
              offsetof(GifDecoderState, interlaced) == 0x44 &&
              offsetof(GifDecoderState, framePalette) == 0x48 &&
              offsetof(GifDecoderState, pendingFrame) == 0x4c &&
              offsetof(GifDecoderState, needsComposition) == 0x50 &&
              offsetof(GifDecoderState, rawMode) == 0x51 &&
              offsetof(GifDecoderState, displayImage) == 0x54 &&
              offsetof(GifDecoderState, animation) == 0x58 &&
              offsetof(GifDecoderState, dictionary) == 0x5c);

} // namespace

// The stock animation asks the shared RTTI runtime for Image -> RawImage.
Ref __cdecl cast_raw_image_via_0048ce19(Ref image);
Ref* __fastcall make_native_image_004352e0(void* display, void*, Ref* output,
                                         LONG width, LONG height);

namespace {

struct GifAnimationFrame {
    NativeMethod const* table;
    LONG references;
    Ref image;
    DWORD delay, left, top, disposal;
};

struct GifAnimation {
    NativeMethod const* table;
    LONG references;
    UpdaterList<GifFrameNode> frames;
    GifFrameNode* current;
    DWORD loops, completedLoops;
    BYTE needsComposition, transparent;
    Ref compositionImage;
    LONG width, height;
};

static_assert(sizeof(GifAnimationFrame) == 0x1c &&
              offsetof(GifAnimationFrame, image) == 8 &&
              offsetof(GifAnimationFrame, left) == 0x10 &&
              offsetof(GifAnimationFrame, disposal) == 0x18);
static_assert(sizeof(GifAnimation) == 0x30 &&
              offsetof(GifAnimation, frames) == 8 &&
              offsetof(GifAnimation, loops) == 0x18 &&
              offsetof(GifAnimation, needsComposition) == 0x20 &&
              offsetof(GifAnimation, compositionImage) == 0x24);

void* __fastcall delete_gif_animation_frame_00422dd0(GifAnimationFrame* frame, void*, unsigned flags) {
    release(frame->image);
    frame->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(frame);
    return frame;
}

void* __fastcall delete_gif_animation_00422f00(GifAnimation* animation, void*, unsigned flags) {
    release(animation->compositionImage);
    clear_updater_list(animation->frames, [](GifFrameNode& node) { release(node.frame); });
    free_updater_list_head(animation->frames);
    animation->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(animation);
    return animation;
}

NativeMethod const gif_animation_frame_vtable_004a8e70[]{
    reinterpret_cast<NativeMethod>(delete_gif_animation_frame_00422dd0),
};
NativeMethod const gif_animation_vtable_004a8e78[]{
    reinterpret_cast<NativeMethod>(delete_gif_animation_00422f00),
};

// 00425435 and 0042B820 link the new tail before retaining its frame.
void append_gif_frame(UpdaterList<GifFrameNode>& frames, Ref frame) {
    auto* const head = frames.head;
    auto* const previous = head->previous;
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(GifFrameNode))) GifFrameNode;
    node->next = head;
    node->previous = previous ? previous : node;
    head->previous = node;
    node->previous->next = node;
    node->frame = retain(frame);
    ++frames.count;
}

GifAnimation* __fastcall construct_gif_animation_00422e50(void* storage, void*,
    const UpdaterList<GifFrameNode>* frames, LONG width, LONG height) {
    auto* const animation = ::new (storage) GifAnimation;
    animation->references = 0;
    animation->table = ref_base_vtable_004a7548;
    construct_updater_list(animation->frames, frames->allocator);
    UpdaterCleanup list{[&] {
        clear_updater_list(animation->frames, [](GifFrameNode& node) { release(node.frame); });
        free_updater_list_head(animation->frames);
    }};
    for (auto* node = frames->head->next; node != frames->head; node = node->next) {
        append_gif_frame(animation->frames, node->frame);
    }
    animation->compositionImage = nullptr;
    animation->table = gif_animation_vtable_004a8e78;
    animation->width = width;
    animation->height = height;
    animation->loops = 0;
    animation->current = animation->frames.head->next;
    animation->completedLoops = 0;
    animation->needsComposition = animation->transparent = 0;
    list.dismiss();
    return animation;
}

// The lists own separate nodes, but both retain the same frame objects.
void __fastcall prepare_gif_display_animation_00422fc0(GifAnimation* animation, void*, ImageDisplay* display) {
    auto& frames = animation->frames;
    if (!frames.count) return;
    auto* const first = reinterpret_cast<GifAnimationFrame*>(frames.head->next->frame);
    if (cast_raw_image_via_0048ce19(first->image)) {
        using ConvertImage = Ref* (__thiscall*)(Ref, Ref*, ImageDisplay*);
        for (auto* node = frames.head->next; node != frames.head; node = node->next) {
            auto* const frame = reinterpret_cast<GifAnimationFrame*>(node->frame);
            ScopedText converted{nullptr};
            const auto* const result = method<ConvertImage, 0xc>(frame->image)(
                frame->image, &converted.object, display);
            assign_reference(frame->image, *result);
        }
    }
    if (animation->needsComposition && !animation->transparent && !animation->compositionImage) {
        ScopedText composed{nullptr};
        const auto* const result = make_native_image_004352e0(display, nullptr, &composed.object,
            animation->width, animation->height);
        assign_reference(animation->compositionImage, *result);
    }
}

void __fastcall seed_gif_dictionary_00424600(GifDecoderState* decoder) {
    for (unsigned i = 0; i != 256; ++i) {
        auto& entry = decoder->dictionary[i];
        entry.last = entry.first = static_cast<BYTE>(i);
        entry.length = 1;
        entry.prefix = nullptr;
    }
}

void resize_gif_text(CountedString& text, DWORD length) {
    const auto previous = text.length;
    if (previous >= length) {
        erase_counted_string(text, length, previous - length);
    } else if (reserve_counted_string(text, length)) {
        std::memset(text.bytes + previous, 0, length - previous);
        text.length = length;
        text.bytes[length] = 0;
    }
}

bool __fastcall read_gif_signature_00424630(GifDecoderState* decoder) {
    auto& signature = decoder->signature;
    resize_gif_text(signature, 6);
    decoder->reader->read_0043e370(signature.bytes, signature.length);
    ScopedCountedString prefix{[&](CountedString& text) {
        text = {};
        assign_string_00404580(text, signature, 0, 3);
    }};
    ScopedCountedString expected{[](CountedString& text) {
        text = {};
        fill_counted_text(text, "GIF");
    }};
    for (unsigned i = 0; i != 3; ++i) {
        const auto lhs = static_cast<signed char>(prefix.value.bytes[i]);
        const auto rhs = static_cast<signed char>(expected.value.bytes[i]);
        const int left = upper_narrow_0048d4fd(lhs);
        if (left != upper_narrow_0048d4fd(rhs)) return true;
    }
    return false;
}

unsigned __cdecl take_gif_bits_00424930(DWORD* bits, unsigned count) {
    count &= 31u;
    const auto value = *bits & ((1u << count) - 1u);
    *bits >>= count;
    return value;
}

Ref* __fastcall read_gif_palette_00424960(GifDecoderState* decoder, void*, Ref* output, LONG count);

void __fastcall read_gif_screen_004247e0(GifDecoderState* decoder) {
    auto& reader = *decoder->reader;
    decoder->screenWidth = reader.read_word_0043e8f0();
    decoder->screenHeight = reader.read_word_0043e8f0();
    DWORD packed = reader.read_byte_0043e8d0();
    decoder->paletteBits = static_cast<BYTE>(take_gif_bits_00424930(&packed, 3) + 1);
    take_gif_bits_00424930(&packed, 1); // Sort flag.
    decoder->colorResolution = static_cast<BYTE>(take_gif_bits_00424930(&packed, 3) + 1);
    decoder->hasGlobalPalette = take_gif_bits_00424930(&packed, 1) != 0;
    decoder->backgroundIndex = reader.read_byte_0043e8d0();
    reader.read_byte_0043e8d0(); // Pixel aspect ratio.
    if (decoder->hasGlobalPalette) {
        ScopedText palette{nullptr};
        const auto* const result = read_gif_palette_00424960(
            decoder, nullptr, &palette.object, 1 << decoder->paletteBits);
        assign_reference(decoder->globalPalette, *result);
    }
}

void __fastcall read_gif_extension_00424a60(GifDecoderState* decoder) {
    auto& reader = *decoder->reader;
    const BYTE label = reader.read_byte_0043e8d0();
    BYTE blockSize = reader.read_byte_0043e8d0();
    if (label == 0xf9) {
        DWORD packed = reader.read_byte_0043e8d0();
        const bool transparent = take_gif_bits_00424930(&packed, 1) != 0;
        take_gif_bits_00424930(&packed, 1); // User input flag.
        const DWORD disposal = take_gif_bits_00424930(&packed, 3);
        const DWORD delay = reader.read_word_0043e8f0();
        const LONG index = reader.read_byte_0043e8d0();
        auto* const frame = reinterpret_cast<GifAnimationFrame*>(decoder->pendingFrame);
        frame->disposal = disposal < 4 ? disposal : 0;
        if (!delay) decoder->loopCount = 1;
        frame->delay = delay * 10;
        decoder->transparentIndex = transparent ? index : -1;
        blockSize = reader.read_byte_0043e8d0();
    } else if (label == 0xff) {
        constexpr char netscape[] = "NETSCAPE2.0";
        ScopedCountedString application{[](CountedString& text) {
            text = {};
            resize_gif_text(text, sizeof(netscape) - 1);
        }};
        auto& name = application.value;
        reader.read_0043e370(name.bytes, name.length);
        blockSize = reader.read_byte_0043e8d0();
        if (name.length == sizeof(netscape) - 1 && std::memcmp(name.bytes, netscape, name.length) == 0) {
            reader.read_byte_0043e8d0();
            const WORD loops = reader.read_word_0043e8f0();
            blockSize = reader.read_byte_0043e8d0();
            decoder->loopCount = loops;
        }
    }
    while (blockSize) {
        reader.skip_0043e630(blockSize);
        blockSize = reader.read_byte_0043e8d0();
    }
}

GifAnimationFrame* __fastcall construct_gif_animation_frame_00422d30(void* storage, void*, Ref image, DWORD delay) {
    auto* const frame = ::new (storage) GifAnimationFrame;
    frame->references = 0;
    frame->image = nullptr;
    frame->table = gif_animation_frame_vtable_004a8e70;
    assign_reference(frame->image, image);
    frame->disposal = 0;
    frame->delay = delay;
    frame->top = frame->left = 0;
    return frame;
}

void __fastcall reset_gif_pending_frame_004256a0(GifDecoderState* decoder) {
    decoder->frameHeight = decoder->frameWidth = 0;
    decoder->transparentIndex = -1;
    decoder->interlaced = 0;
    assign_reference(decoder->framePalette, static_cast<Ref>(nullptr));
    auto* const storage = cpp_allocate_0048c65e(sizeof(GifAnimationFrame));
    auto* const frame = storage ? construct_gif_animation_frame_00422d30(storage, nullptr, nullptr, 0) : nullptr;
    assign_reference(decoder->pendingFrame, reinterpret_cast<Ref>(frame));
}

void __fastcall read_gif_image_data_00424ce0(GifDecoderState* decoder);

void __fastcall read_gif_frame_00425250(GifDecoderState* decoder) {
    auto& reader = *decoder->reader;
    auto* const frame = reinterpret_cast<GifAnimationFrame*>(decoder->pendingFrame);
    frame->left = reader.read_word_0043e8f0();
    frame->top = reader.read_word_0043e8f0();
    decoder->frameWidth = reader.read_word_0043e8f0();
    decoder->frameHeight = reader.read_word_0043e8f0();
    // Throw record 004B2828 also names FileReaderException.
    if (static_cast<LONG>(decoder->frameWidth * decoder->frameHeight) > 0x895440) {
        throw_reader_error("Image too big.", 0);
    }
    if (!decoder->frameWidth || !decoder->frameHeight) throw_reader_error("Image too small.", 0);

    DWORD packed = reader.read_byte_0043e8d0();
    const unsigned paletteBits = take_gif_bits_00424930(&packed, 3) + 1;
    take_gif_bits_00424930(&packed, 3); // Reserved bits and sort flag.
    decoder->interlaced = take_gif_bits_00424930(&packed, 1) != 0;
    if (take_gif_bits_00424930(&packed, 1)) {
        ScopedText palette{nullptr};
        const auto* const result = read_gif_palette_00424960(
            decoder, nullptr, &palette.object, 1 << paletteBits);
        assign_reference(decoder->framePalette, *result);
    } else {
        assign_reference(decoder->framePalette, decoder->globalPalette);
    }
    read_gif_image_data_00424ce0(decoder);
    if (field<WORD, 8>(frame->image) != decoder->screenWidth ||
        field<WORD, 0xa>(frame->image) != decoder->screenHeight) {
        decoder->needsComposition = 1;
    }
    append_gif_frame(decoder->frames, decoder->pendingFrame);
    reset_gif_pending_frame_004256a0(decoder);
}

Ref* __fastcall decode_gif_frames_00425770(GifDecoderState* decoder, void*, Ref* output) {
    seed_gif_dictionary_00424600(decoder);
    assign_reference(decoder->displayImage, static_cast<Ref>(nullptr));
    assign_reference(decoder->animation, static_cast<Ref>(nullptr));
    decoder->needsComposition = 0;
    clear_updater_list(decoder->frames, [](GifFrameNode& node) { release(node.frame); });

    try {
        read_gif_signature_00424630(decoder); // Stock ignores the comparison.
        read_gif_screen_004247e0(decoder);
        reset_gif_pending_frame_004256a0(decoder);
        bool scanning = true;
        while (scanning) {
            switch (decoder->reader->read_byte_0043e8d0()) {
            case 0x21: read_gif_extension_00424a60(decoder); break;
            case 0x2c: read_gif_frame_00425250(decoder); break;
            case 0x3b: scanning = false; break;
            default: break;
            }
        }
    } catch (WONAPI::FileReaderException&) {
        // Publish frames already linked when the scan stops.
    }

    if (!decoder->frames.count) {
        *output = nullptr;
        return output;
    }
    auto* const first = reinterpret_cast<GifAnimationFrame*>(decoder->frames.head->next->frame);
    ScopedText image{retain(first->image)};
    auto* const storage = cpp_allocate_0048c65e(sizeof(GifAnimation));
    GifAnimation* animation = nullptr;
    if (storage) {
        UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
        animation = construct_gif_animation_00422e50(
            storage, nullptr, &decoder->frames, decoder->screenWidth, decoder->screenHeight);
        allocation.dismiss();
    }
    assign_reference(decoder->animation, reinterpret_cast<Ref>(animation));
    animation->loops = decoder->loopCount;
    animation->needsComposition = decoder->needsComposition;
    if (decoder->rawMode) {
        animation->transparent = field<LONG, 0x2c>(image.object) >= 0;
    } else {
        animation->transparent = field<DWORD, 0x14>(image.object) != 0;
        prepare_gif_display_animation_00422fc0(animation, nullptr, decoder->display);
    }
    *output = retain(image.object);
    return output;
}

Ref* __fastcall decode_gif_display_00425960(GifDecoderState* decoder, void*, Ref* output,
                                           ImageDisplay* display) {
    decoder->rawMode = 0;
    decoder->display = display;
    {
        ScopedText decoded{nullptr};
        const auto* const result = decode_gif_frames_00425770(decoder, nullptr, &decoded.object);
        assign_reference(decoder->displayImage, *result);
    }
    *output = retain(decoder->displayImage);
    return output;
}

Ref* __fastcall decode_gif_raw_00425a50(GifDecoderState* decoder, void*, Ref* output) {
    decoder->rawMode = 1;
    ScopedText decoded{nullptr};
    const auto* const result = decode_gif_frames_00425770(decoder, nullptr, &decoded.object);
    *output = retain(*result);
    return output;
}

// 00424480 releases the frame references before restoring the base table.
void* __fastcall delete_gif_decoder_00424460(GifDecoderState* decoder, void*, unsigned flags) {
    release(decoder->animation);
    release(decoder->displayImage);
    release(decoder->pendingFrame);
    release(decoder->framePalette);
    clear_updater_list(decoder->frames, [](GifFrameNode& node) { release(node.frame); });
    free_updater_list_head(decoder->frames);
    release(decoder->globalPalette);
    release_string(decoder->signature);
    destroy_image_decoder_base_00426120(decoder);
    if (flags & 1u) crt_free_0048f17d(decoder);
    return decoder;
}

Ref* __fastcall get_gif_animation_00424420(GifDecoderState* decoder, void*, Ref* output) {
    *output = retain(decoder->animation);
    return output;
}

NativeMethod const gif_decoder_vtable_004a8e80[]{
    reinterpret_cast<NativeMethod>(decode_gif_display_00425960),
    reinterpret_cast<NativeMethod>(decode_gif_raw_00425a50),
    reinterpret_cast<NativeMethod>(delete_gif_decoder_00424460),
    reinterpret_cast<NativeMethod>(get_gif_animation_00424420),
};

} // namespace

void* __fastcall construct_gif_decoder_00424360(void* storage, void*) {
    auto* const decoder = ::new (storage) GifDecoderState;
    decoder->table = image_decoder_vtable_004a8f34;
    decoder->reader = nullptr;
    decoder->signature.allocator = 0;
    initialize_updater_string(decoder->signature);
    UpdaterCleanup base{[&] {
        release_string(decoder->signature);
        destroy_image_decoder_base_00426120(decoder);
    }};
    decoder->globalPalette = nullptr;
    construct_updater_list(decoder->frames, 0);
    decoder->framePalette = decoder->pendingFrame = nullptr;
    decoder->displayImage = decoder->animation = nullptr;
    decoder->table = gif_decoder_vtable_004a8e80;
    decoder->loopCount = 0;
    base.dismiss();
    return decoder;
}

extern NativeMethod const bmp_decoder_vtable_004a8e20[];
extern NativeMethod const wim_decoder_vtable_004a8e0c[];
#include "sierraup-cursor-data.inc"
static_assert(sizeof(cursor_xor_004a9008) == 128 && sizeof(cursor_and_004a9088) == 128);

void __fastcall remove_window_view_00420190(void*, void*, Ref view);
void __fastcall dispatch_window_event_00420790(WindowManager*, void*, Ref event);

// 00420470 keeps a temporary reference while appending to the event list.
void __fastcall enqueue_window_event_00420470(WindowManager* manager, void*, WONAPI::WindowEventBase* event) {
    EnterCriticalSection(&manager->lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&manager->lock); }};
    ScopedText pending{retain(reinterpret_cast<Ref>(event))};

    auto& events = manager->events;
    auto* const head = events.head;
    auto* const previous = head->previous;
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(PendingWindowEvent))) PendingWindowEvent;
    node->next = head;
    node->previous = previous ? previous : node;
    head->previous = node;
    node->previous->next = node;
    node->event = retain(pending.object);
    ++events.count;
}

struct WindowTreeInsertion {
    WindowViewNode* node;
    BYTE inserted;
};
static_assert(sizeof(WindowTreeInsertion) == 8);

// 0041FB20 accepts optional filters for the active modal window and view.
void __fastcall finish_modal_loop_0041fb20(WindowManager* manager, void*, int result, Ref window, Ref view) {
    if ((window && window != manager->modalWindow) || (view && view != manager->modalView)) return;
    manager->exitCode = result;
    manager->loopLimit = static_cast<LONG>(static_cast<DWORD>(manager->loopLimit) - 1u);
}

namespace {

extern NativeMethod const window_manager_vtable_004a8e34[6];
extern NativeMethod const ms_window_manager_vtable_004a91c8[6];

using WindowNotice = void (__thiscall*)(void*);
using WindowTick = void (__thiscall*)(void*, DWORD);

// 00416D30 unlinks the event before releasing the list's copy.
void erase_pending_window_event(UpdaterList<PendingWindowEvent>& list, PendingWindowEvent* node) {
    node->previous->next = node->next;
    node->next->previous = node->previous;
    release(node->event);
    crt_free_0048f17d(node);
    --list.count;
}

void update_manager_timers(WindowManager& manager, DWORD now) {
    auto elapsed = now - manager.tick;
    if (elapsed < 50) return;
    if (elapsed > 1000) elapsed = 1000;
    manager.tick = now;

    if (!manager.flag8b || manager.cursorWindow == manager.hoverWindow || !(manager.inputFlags & 0x40)) {
        manager.flag88 = 0;
    } else if (manager.cursorWindow && field<BYTE, 0x74>(manager.cursorWindow)) {
        manager.flag88 = 0;
        method<WindowNotice, 0x34>(manager.hoverWindow)(manager.hoverWindow);
    } else if (manager.flag88) {
        remove_window_view_00420190(&manager, nullptr, nullptr);
    } else {
        manager.flag88 = 1;
    }

    for (auto* node = manager.windows.header->left; node != manager.windows.header; node = next_index_node(node)) {
        auto* const window = node->key;
        method<WindowTick, 0xc>(window)(window, elapsed);
    }
    if (auto* listener = manager.listenerF0) method<WindowNotice, 4>(listener)(listener);
}

// 00421DA0 / 004187F0 leave the sentinel and header payloads unconstructed.
template <class Tree>
void construct_manager_tree(Tree& tree) {
    tree.allocator = tree.comparator = 0;
    construct_index_sentinels(tree);
}

void drop_manager_entry(WindowViewNode& node) { release(node.key); }

// 00421210 releases the counted key even if the entry destructor throws.
void drop_manager_entry(ManagerResourceTree::Node& node) {
    UpdaterCleanup key{[&] { drop_string_bytes(node.key.bytes); }};
    release(node.entry);
}

template <class Tree>
void free_manager_branch(Tree& tree, typename Tree::Node* node) {
    while (node != tree.nil) {
        free_manager_branch(tree, node->right);
        auto* const next = node->left;
        drop_manager_entry(*node);
        crt_free_0048f17d(node);
        node = next;
    }
}

template <class Tree>
void erase_manager_range(Tree& tree, typename Tree::Node* first, typename Tree::Node* last) {
    if (tree.count && first == tree.header->left && last == tree.header) {
        free_manager_branch(tree, tree.header->parent);
        tree.header->parent = tree.nil;
        tree.count = 0;
        tree.header->left = tree.header->right = tree.header;
        return;
    }
    while (first != last) {
        auto* const next = unlink_index_node(tree, first);
        drop_manager_entry(*first);
        crt_free_0048f17d(first);
        --tree.count;
        first = next;
    }
}

template <class Tree>
void destroy_manager_index(Tree& tree) {
    erase_manager_range(tree, tree.header->left, tree.header);
    crt_free_0048f17d(tree.header);
    tree.header = nullptr;
    tree.count = 0;
    crt_free_0048f17d(tree.nil);
    tree.nil = nullptr;
}

// 004532D0 and 00422BD0 compare unsigned window addresses.
template <bool upper>
WindowViewNode* manager_window_bound(const WindowManagerTree& tree, Ref key) {
    auto* bound = tree.header;
    for (auto* node = bound->parent; node != tree.nil;) {
        const bool before = upper ? pointer_key_less(key, node->key) : !pointer_key_less(node->key, key);
        if (before) bound = node;
        node = node->child(!before);
    }
    return bound;
}

} // namespace

// 00420C60 checks the timer, drains pending events, then finishes each window.
void __fastcall service_window_timers_00420c60(WindowManager* manager, void*) {
    update_manager_timers(*manager, GetTickCount());
    auto& events = manager->events;
    while (events.count && manager->loopDepth <= manager->loopLimit) {
        ScopedText pending{nullptr};
        {
            EnterCriticalSection(&manager->lock);
            UpdaterCleanup unlock{[&] { LeaveCriticalSection(&manager->lock); }};
            auto* const node = events.head->next;
            pending.object = retain(node->event);
            erase_pending_window_event(events, node);
        }
        dispatch_window_event_00420790(manager, nullptr, pending.object);
    }

    for (auto* node = manager->windows.header->left; node != manager->windows.header; node = next_index_node(node)) {
        auto* const window = node->key;
        method<WindowNotice, 8>(window)(window);
    }
}

// 0041ED50 / 0041EE20 / 0041EEF0 clear each index before freeing its sentinels.
void __fastcall destroy_manager_resources_0041ed50(ManagerResourceTree* tree, void*) {
    destroy_manager_index(*tree);
}

void __fastcall destroy_manager_windows_0041ee20(WindowManagerTree* tree, void*) {
    destroy_manager_index(*tree);
}

void __fastcall destroy_manager_broadcast_windows_0041eef0(WindowManagerTree* tree, void*) {
    destroy_manager_index(*tree);
}

WindowTreeInsertion* __fastcall insert_manager_window_00479580(
    WindowManagerTree* tree, void*, WindowTreeInsertion* result, const Ref* key) {
    bool inserted = false;
    auto* const node = insert_index_entry(*tree, *key, pointer_key_less,
                                          [&](WindowViewNode& entry, Ref window) {
        entry.key = retain(window);
        inserted = true;
    });
    result->node = node;
    result->inserted = inserted;
    return result;
}

// 00421560 counts the range before releasing any references.
DWORD __fastcall erase_manager_window_00421560(WindowManagerTree* tree, void*, const Ref* key) {
    auto* const last = manager_window_bound<true>(*tree, *key);
    auto* const first = manager_window_bound<false>(*tree, *key);
    DWORD removed = 0;
    for (auto* node = first; node != last; node = next_index_node(node)) ++removed;
    erase_manager_range(*tree, first, last);
    return removed;
}

namespace {

struct ManagerColorScheme {
    NativeMethod const* table;
    LONG references;
    BYTE allocator;
    DWORD *colors, *end, *capacity;
};
static_assert(sizeof(ManagerColorScheme) == 0x18 && offsetof(ManagerColorScheme, colors) == 0xc);

// 0041ECE0 / 0041ED00.
void* __fastcall delete_color_scheme_0041ece0(ManagerColorScheme* scheme, void*, unsigned flags) {
    crt_free_0048f17d(scheme->colors);
    scheme->colors = scheme->end = scheme->capacity = nullptr;
    scheme->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(scheme);
    return scheme;
}

NativeMethod const color_scheme_vtable_004a8e04[]{
    reinterpret_cast<NativeMethod>(delete_color_scheme_0041ece0),
};

Ref make_manager_color_scheme() {
    auto* const storage = cpp_allocate_0048c65e(sizeof(ManagerColorScheme));
    if (!storage) return nullptr;
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
    auto* const scheme = ::new (storage) ManagerColorScheme;
    scheme->references = 0;
    scheme->allocator = 0;
    scheme->colors = scheme->end = scheme->capacity = nullptr;
    scheme->table = color_scheme_vtable_004a8e04;
    // 004212F0 / 00421310 grow the newly empty vector to 15 zero colors.
    scheme->colors = static_cast<DWORD*>(cpp_allocate_0048c65e(15 * sizeof(DWORD)));
    for (unsigned i = 0; i != 15; ++i) scheme->colors[i] = 0;
    scheme->end = scheme->capacity = scheme->colors + 15;
    allocation.dismiss();
    return reinterpret_cast<Ref>(scheme);
}

// 0041F1B0 applies the base palette after the scheme has been retained.
void set_manager_colors_0041f1b0(WindowManager* manager) {
    static constexpr DWORD colors[]{
        0, 0xd0d0d0, 0xffffff, 0x848484, 0xdedede, 0, 0x848484, 0x08246b,
        0xffffff, 0xffffdd, 0, 0xd0d0d0, 0, 0xffffff, 0,
    };
    std::memcpy(field<DWORD*, 0xc>(manager->colorScheme), colors, sizeof(colors));
}

void register_simple_decoder(WindowManager* manager, NativeMethod const* table, const char* extension) {
    // 004260F0 constructs the eight-byte ImageDecoder base.
    auto* const codec = cpp_allocate_0048c65e(8);
    if (codec) {
        field<NativeMethod const*, 0>(codec) = image_decoder_vtable_004a8f34;
        field<ReaderStream*, 4>(codec) = nullptr;
        field<NativeMethod const*, 0>(codec) = table;
    }
    register_image_decoder_004266e0(manager->decoder, nullptr, codec, extension);
}

// 0041E990 / 004B2010: member unwind is reverse construction order.
WindowManager* construct_window_manager_0041e990(void* storage) {
    auto* const manager = ::new (storage) WindowManager;
    auto& m = *manager;
    m.references = 0;
    m.table = ref_base_vtable_004a7548;
    UpdaterCleanup base{[&] { m.table = ref_base_vtable_004a7548; }};
    InitializeCriticalSection(&m.lock);
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&m.lock); }};
    m.colorScheme = nullptr;
    UpdaterCleanup scheme{[&] { release(m.colorScheme); }};
    construct_multi_image_decoder_004262e0(m.decoder, nullptr);
    UpdaterCleanup decoder{[&] { destroy_multi_image_decoder_004264b0(m.decoder, nullptr); }};
    m.defaultFont = m.resource6c = nullptr;
    UpdaterCleanup defaultFont{[&] { release(m.defaultFont); }};
    UpdaterCleanup resource6c{[&] { release(m.resource6c); }};
    construct_manager_tree(m.namedFonts);
    UpdaterCleanup namedFonts{[&] { destroy_manager_resources_0041ed50(&m.namedFonts, nullptr); }};
    m.retainedWindow = m.retainedView = nullptr;
    UpdaterCleanup retainedWindow{[&] { release(m.retainedWindow); }};
    UpdaterCleanup retainedView{[&] { release(m.retainedView); }};
    construct_updater_list(m.viewStack, 0);
    UpdaterCleanup stack{[&] {
        clear_updater_list(m.viewStack, [](WindowViewEntry&) {});
        free_updater_list_head(m.viewStack);
    }};
    construct_manager_tree(m.windows);
    UpdaterCleanup windows{[&] { destroy_manager_windows_0041ee20(&m.windows, nullptr); }};
    construct_updater_list(m.events, 0);
    UpdaterCleanup events{[&] {
        clear_updater_list(m.events, [](PendingWindowEvent& node) { release(node.event); });
        free_updater_list_head(m.events);
    }};
    m.listenerF0 = m.listenerF4 = nullptr;
    UpdaterCleanup listenerF0{[&] { release(m.listenerF0); }};
    UpdaterCleanup listenerF4{[&] { release(m.listenerF4); }};
    construct_manager_tree(m.broadcastWindows);
    UpdaterCleanup broadcasts{[&] { destroy_manager_broadcast_windows_0041eef0(&m.broadcastWindows, nullptr); }};
    m.table = window_manager_vtable_004a8e34;

    register_simple_decoder(manager, bmp_decoder_vtable_004a8e20, "bmp");
    void* gif = cpp_allocate_0048c65e(sizeof(GifDecoderState));
    if (gif) {
        UpdaterCleanup allocation{[&] { crt_free_0048f17d(gif); }};
        construct_gif_decoder_00424360(gif, nullptr);
        allocation.dismiss();
    }
    register_image_decoder_004266e0(m.decoder, nullptr, gif, "gif");
    register_simple_decoder(manager, wim_decoder_vtable_004a8e0c, "wim");

    window_manager_004c897c = manager;
    m.tick = GetTickCount();
    m.flag88 = 0;
    m.defaultWindow = nullptr;
    m.windowCount = 0;
    m.loopDepth = m.loopLimit = m.exitCode = 0;
    m.modalWindow = m.modalView = m.hoverWindow = m.cursorWindow = nullptr;
    m.cursorToken = nullptr;
    m.flag89 = 1;
    m.flag8a = 0;
    m.inputFlags = 0;
    m.flag8b = m.flag90 = 0;
    assign_reference(m.colorScheme, make_manager_color_scheme());
    set_manager_colors_0041f1b0(manager);

    broadcasts.dismiss();
    listenerF4.dismiss();
    listenerF0.dismiss();
    events.dismiss();
    windows.dismiss();
    stack.dismiss();
    retainedView.dismiss();
    retainedWindow.dismiss();
    namedFonts.dismiss();
    resource6c.dismiss();
    defaultFont.dismiss();
    decoder.dismiss();
    scheme.dismiss();
    lock.dismiss();
    base.dismiss();
    return manager;
}

// 0041F420 remembers whether to run the timer pass before taking the lock.
void close_manager_windows_0041f420(WindowManager* manager) {
    const bool hadWindows = manager->windows.count != 0;
    {
        EnterCriticalSection(&manager->lock);
        UpdaterCleanup unlock{[&] { LeaveCriticalSection(&manager->lock); }};
        for (auto* node = manager->windows.header->left; node != manager->windows.header;
             node = next_index_node(node)) {
            activate_window_view_0041e080(node->key, nullptr);
        }
    }
    if (hadWindows) service_window_timers_00420c60(manager, nullptr);
}

// 0041EFF0 does not clear 004C897C or release the borrowed +0xc8 slot.
void destroy_window_manager_0041eff0(WindowManager* manager) {
    auto& m = *manager;
    m.table = window_manager_vtable_004a8e34;
    UpdaterCleanup base{[&] { m.table = ref_base_vtable_004a7548; }};
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&m.lock); }};
    UpdaterCleanup scheme{[&] { release(m.colorScheme); }};
    UpdaterCleanup decoder{[&] { destroy_multi_image_decoder_004264b0(m.decoder, nullptr); }};
    UpdaterCleanup defaultFont{[&] { release(m.defaultFont); }};
    UpdaterCleanup resource6c{[&] { release(m.resource6c); }};
    UpdaterCleanup namedFonts{[&] { destroy_manager_resources_0041ed50(&m.namedFonts, nullptr); }};
    UpdaterCleanup retainedWindow{[&] { release(m.retainedWindow); }};
    UpdaterCleanup retainedView{[&] { release(m.retainedView); }};
    UpdaterCleanup stack{[&] {
        clear_updater_list(m.viewStack, [](WindowViewEntry&) {});
        free_updater_list_head(m.viewStack);
    }};
    UpdaterCleanup windows{[&] { destroy_manager_windows_0041ee20(&m.windows, nullptr); }};
    UpdaterCleanup events{[&] {
        clear_updater_list(m.events, [](PendingWindowEvent& node) { release(node.event); });
        free_updater_list_head(m.events);
    }};
    UpdaterCleanup listenerF0{[&] { release(m.listenerF0); }};
    UpdaterCleanup listenerF4{[&] { release(m.listenerF4); }};
    UpdaterCleanup broadcasts{[&] { destroy_manager_broadcast_windows_0041eef0(&m.broadcastWindows, nullptr); }};
    close_manager_windows_0041f420(manager);
}

void* __fastcall delete_window_manager_0041ed30(WindowManager* manager, void*, unsigned flags) {
    destroy_window_manager_0041eff0(manager);
    if (flags & 1u) crt_free_0048f17d(manager);
    return manager;
}

// 0041F520 borrows the first window; the tree owns its own reference.
BYTE __fastcall add_manager_window_0041f520(WindowManager* manager, void*, Ref window) {
    auto& m = *manager;
    EnterCriticalSection(&m.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&m.lock); }};
    if (!m.windows.count) m.defaultWindow = window;

    WindowTreeInsertion inserted;
    {
        ScopedText key{retain(window)};
        insert_manager_window_00479580(&m.windows, nullptr, &inserted, &key.object);
    }
    if (inserted.inserted) ++m.windowCount;
    return 1;
}

// 0041F610 reselects +0xc8 before dropping the removed window's queued events.
BYTE __fastcall remove_manager_window_0041f610(WindowManager* manager, void*, Ref window) {
    auto& m = *manager;
    EnterCriticalSection(&m.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&m.lock); }};
    DWORD removed;
    {
        ScopedText key{retain(window)};
        removed = erase_manager_window_00421560(&m.windows, nullptr, &key.object);
    }
    if (!removed) return 0;

    if (--m.windowCount == 0) m.loopLimit = 0;
    m.defaultWindow = m.windows.count ? m.windows.header->left->key : nullptr;
    auto* const head = m.events.head;
    for (auto* node = head->next; node != m.events.head;) {
        auto* const next = node->next;
        if (field<Ref, 0xc>(node->event) == window) {
            node->previous->next = next;
            next->previous = node->previous;
            release(node->event);
            crt_free_0048f17d(node);
            --m.events.count;
        }
        node = next;
    }
    if (window == m.modalWindow) finish_modal_loop_0041fb20(manager, nullptr, -1, nullptr, nullptr);
    if (window == m.retainedWindow) assign_reference(m.retainedWindow, Ref{});
    return 1;
}

void __fastcall wait_manager_00420410() { Sleep(20); }
void __fastcall base_manager_bounds_00401ee0(WindowManager*, void*, RECT*) {}

NativeMethod const window_manager_vtable_004a8e34[6]{
    reinterpret_cast<NativeMethod>(delete_window_manager_0041ed30),
    reinterpret_cast<NativeMethod>(wait_manager_00420410),
    reinterpret_cast<NativeMethod>(add_manager_window_0041f520),
    reinterpret_cast<NativeMethod>(remove_manager_window_0041f610),
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0), // Native ret 4.
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
};

// 00436DD0 / 00436DF0 restore the derived table before entering 0041EFF0.
void* __fastcall delete_ms_window_manager_00436dd0(WindowManager* manager, void*, unsigned flags) {
    manager->table = ms_window_manager_vtable_004a91c8;
    destroy_window_manager_0041eff0(manager);
    if (flags & 1u) crt_free_0048f17d(manager);
    return manager;
}

void __fastcall pump_ms_window_manager_00436f50(WindowManager* manager) {
    MSG message;
    if (GetMessageA(&message, nullptr, 0, 0)) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    } else {
        manager->loopLimit = 0;
    }
}

void __fastcall read_ms_manager_bounds_00436fa0(WindowManager*, void*, RECT* bounds) {
    bounds->top = bounds->left = 0;
    bounds->right = GetSystemMetrics(SM_CXSCREEN);
    bounds->bottom = GetSystemMetrics(SM_CYSCREEN);
}

// 00436E50 uses 0042EB30 to turn COLORREF into the stored RGB ordering.
void __fastcall read_ms_manager_colors_00436e50(WindowManager* manager) {
    static constexpr int indices[]{21, 15, 20, 16, 0, 18, 17, 13, 14, 24, 23, 4, 7, 5, 6};
    for (unsigned i = 0; i != sizeof(indices) / sizeof(indices[0]); ++i) {
        auto* const scheme = manager->colorScheme;
        const auto color = GetSysColor(indices[i]);
        field<DWORD*, 0xc>(scheme)[i] = (DWORD{GetRValue(color)} << 16) |
                                       (DWORD{GetGValue(color)} << 8) | GetBValue(color);
    }
}

NativeMethod const ms_window_manager_vtable_004a91c8[6]{
    reinterpret_cast<NativeMethod>(delete_ms_window_manager_00436dd0),
    reinterpret_cast<NativeMethod>(pump_ms_window_manager_00436f50),
    reinterpret_cast<NativeMethod>(add_manager_window_0041f520),
    reinterpret_cast<NativeMethod>(remove_manager_window_0041f610),
    reinterpret_cast<NativeMethod>(read_ms_manager_bounds_00436fa0),
    reinterpret_cast<NativeMethod>(read_ms_manager_colors_00436e50),
};

extern NativeMethod const cursor_base_vtable_004a8cb8[1];

// 0041AC40 restores the reference base even if the image release throws.
void destroy_cursor_base_0041ac40(void* cursor) {
    field<NativeMethod const*, 0>(cursor) = cursor_base_vtable_004a8cb8;
    const UpdaterCleanup base{[&] { field<NativeMethod const*, 0>(cursor) = ref_base_vtable_004a7548; }};
    release(field<Ref, 0xc>(cursor));
}

void* __fastcall delete_cursor_base_0041ac20(void* cursor, void*, unsigned flags) {
    destroy_cursor_base_0041ac40(cursor);
    if (flags & 1u) crt_free_0048f17d(cursor);
    return cursor;
}

NativeMethod const cursor_base_vtable_004a8cb8[1]{
    reinterpret_cast<NativeMethod>(delete_cursor_base_0041ac20),
};

// 00436E00 / 00436E20 / 0041AC40: only the CreateCursor handle is owned.
extern NativeMethod const ms_cursor_vtable_004a91c0[1];

void* __fastcall delete_ms_cursor_00436e00(void* cursor, void*, unsigned flags) {
    field<NativeMethod const*, 0>(cursor) = ms_cursor_vtable_004a91c0;
    if (field<BYTE, 0x1c>(cursor)) DestroyCursor(field<HCURSOR, 0x18>(cursor));
    destroy_cursor_base_0041ac40(cursor);
    if (flags & 1u) crt_free_0048f17d(cursor);
    return cursor;
}

NativeMethod const ms_cursor_vtable_004a91c0[1]{
    reinterpret_cast<NativeMethod>(delete_ms_cursor_00436e00),
};

template<class Load>
Ref make_ms_cursor(Load load, bool owned) {
    auto* const cursor = cpp_allocate_0048c65e(0x20);
    if (!cursor) return nullptr;
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(cursor); }};
    const auto handle = load();
    // 0041ABD0 receives a null image in each startup cursor constructor.
    field<LONG, 4>(cursor) = 0;
    field<NativeMethod const*, 0>(cursor) = ref_base_vtable_004a7548;
    field<Ref, 0xc>(cursor) = nullptr;
    field<NativeMethod const*, 0>(cursor) = cursor_base_vtable_004a8cb8;
    field<BYTE, 8>(cursor) = 0;
    field<DWORD, 0x10>(cursor) = field<DWORD, 0x14>(cursor) = 0;
    field<HCURSOR, 0x18>(cursor) = handle;
    field<BYTE, 0x1c>(cursor) = owned;
    field<NativeMethod const*, 0>(cursor) = ms_cursor_vtable_004a91c0;
    field<BYTE, 8>(cursor) = 1;
    allocation.dismiss();
    return static_cast<Ref>(cursor);
}

} // namespace

// 00436AB0 derives MSWindowManager at offset zero; 0049E160 unwinds that base.
App* construct_app_00436ab0(void* storage, HMODULE resourceModule) {
    auto* const manager = construct_window_manager_0041e990(storage);
    UpdaterCleanup base{[&] { destroy_window_manager_0041eff0(manager); }};
    manager->table = ms_window_manager_vtable_004a91c8;
    if (!resourceModule) resourceModule = GetModuleHandleA(nullptr);
    field<HMODULE, 0x10c>(manager) = resourceModule;
    assign_reference(guarded_reference_004c8960, make_ms_cursor([&] {
        return CreateCursor(resourceModule, 12, 4, 32, 32, cursor_and_004a9088, cursor_xor_004a9008);
    }, true));
    struct SystemCursor {
        Ref* owner;
        WORD id;
    };
    const SystemCursor cursors[]{
        {&guarded_reference_004c8958, 0x7f00}, {&guarded_reference_004c8970, 0x7f01},
        {&guarded_reference_004c896c, 0x7f84}, {&guarded_reference_004c8964, 0x7f85},
        {&guarded_reference_004c895c, 0x7f86},
    };
    for (const auto& cursor : cursors) {
        assign_reference(*cursor.owner, make_ms_cursor([&] {
            return LoadCursorA(nullptr, MAKEINTRESOURCEA(cursor.id));
        }, false));
    }
    base.dismiss();
    return static_cast<App*>(storage);
}

// 004057F0 clamps size before comparing it with the current value.
void set_view_extent_004057f0(void* view, LONG width, LONG height, bool notify) {
    if (width < 0) width = 0;
    if (height < 0) height = 0;
    auto& storedWidth = field<LONG, 0x18>(view);
    auto& storedHeight = field<LONG, 0x1c>(view);
    if (width == storedWidth && height == storedHeight) return;
    storedHeight = height;
    storedWidth = width;
    if (notify) notify_view_layout(view);
    method<Method, 8>(view)(view);
}

namespace {

struct ImageDisplay {
    NativeMethod const* table;
    LONG references;
    HDC dc;
    void* graphics;
};

struct NativeImage {
    NativeMethod const* table;
    LONG references;
    WORD width, height;
    void* graphics;
    ImageDisplay* display;
    Ref mask;
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ previousBitmap;
    BYTE selected;
};

struct GraphicsClip {
    GraphicsClip *next, *previous;
    RECT bounds;
};

struct ImageGraphics {
    NativeMethod const* table;
    ImageDisplay* display;
    LONG x, y;
    Ref font;
    DWORD color;
    BYTE clipAllocator;
    GraphicsClip* clips;
    unsigned clipCount;
    HDC dc;
    HGDIOBJ previousBrush, previousPen;
    HBRUSH brush, hollowBrush;
    HPEN pen;
};

static_assert(sizeof(ImageDisplay) == 0x10 && offsetof(ImageDisplay, dc) == 8);
static_assert(sizeof(NativeImage) == 0x28 && offsetof(NativeImage, display) == 0x10 &&
              offsetof(NativeImage, dc) == 0x18 && offsetof(NativeImage, selected) == 0x24);
static_assert(sizeof(GraphicsClip) == 0x18 && sizeof(ImageGraphics) == 0x3c &&
              offsetof(ImageGraphics, display) == 4 && offsetof(ImageGraphics, clips) == 0x1c &&
              offsetof(ImageGraphics, dc) == 0x24);

extern NativeMethod const native_image_vtable_004a91a4[];
extern NativeMethod const image_base_vtable_004a8d4c[];
extern NativeMethod const image_graphics_vtable_004a9130[];
extern NativeMethod const graphics_base_vtable_004a8ce4[];
extern NativeMethod const image_cursor_vtable_004a9194[];
extern NativeMethod const cursor_base_vtable_004a8d44[];
extern NativeMethod const image_mask_vtable_004a918c[];
extern NativeMethod const mask_base_vtable_004a8d3c[];

using ImageBlit = void (__thiscall*)(void*, ImageDisplay*, LONG, LONG, LONG, LONG,
                                      unsigned, unsigned);

// 0041CB70.
void* image_graphics_0041cb70(Ref image) {
    auto& graphics = field<void*, 0xc>(image);
    if (!graphics) {
        using MakeGraphics = void* (__thiscall*)(void*);
        using Attach = void (__thiscall*)(void*, ImageDisplay*);
        graphics = method<MakeGraphics, 0xc>(image)(image);
        method<Attach, 0x38>(graphics)(graphics, field<ImageDisplay*, 0x10>(image));
    }
    return graphics;
}

// 0041CAA0 / 0041C7D0.
void destroy_image_graphics_cache(void*& graphics) {
    if (graphics) method<DeleteMethod, 0x34>(graphics)(graphics, 1);
    graphics = nullptr;
}

void destroy_image_base_0041caa0(NativeImage* image) {
    image->table = image_base_vtable_004a8d4c;
    destroy_image_graphics_cache(image->graphics);
    release(image->mask);
    release(image->display);
    image->table = ref_base_vtable_004a7548;
}

void* __fastcall delete_image_base_0041ca80(NativeImage* image, void*, unsigned flags) {
    destroy_image_base_0041caa0(image);
    if (flags & 1u) crt_free_0048f17d(image);
    return image;
}

Ref* __fastcall clear_image_result_0041c810(void*, void*, Ref* output) {
    *output = nullptr;
    return output;
}

// 0041CB50 is a separate slot in the base table with the same behavior.
Ref* __fastcall clear_raw_image_result_0041cb50(void*, void*, Ref* output) {
    *output = nullptr;
    return output;
}

NativeMethod const image_base_vtable_004a8d4c[]{
    reinterpret_cast<NativeMethod>(delete_image_base_0041ca80),
    reinterpret_cast<NativeMethod>(worker_pure_call_0048d388),
    reinterpret_cast<NativeMethod>(clear_image_result_0041c810),
    reinterpret_cast<NativeMethod>(worker_pure_call_0048d388),
    reinterpret_cast<NativeMethod>(clear_image_result_0041c810),
    reinterpret_cast<NativeMethod>(clear_raw_image_result_0041cb50),
};

// 0041C9F0.
void construct_image_base_0041c9f0(NativeImage* image, ImageDisplay* display) {
    image->table = image_base_vtable_004a8d4c;
    image->references = 0;
    image->graphics = nullptr;
    image->display = retain(display);
    image->mask = nullptr;
}

// 00401F20. The display wrapper does not own its DC.
void* __fastcall delete_image_display_00401f20(void* display, void* unused, unsigned flags) {
    return delete_ref_base_00401f00(display, unused, flags);
}

NativeMethod const image_display_vtable_004a919c[]{
    reinterpret_cast<NativeMethod>(delete_image_display_00401f20),
};

// 00435D10.
void select_image_bitmap_00435d10(NativeImage* image, BYTE selected) {
    if (image->selected == selected) return;
    if (selected) image->previousBitmap = SelectObject(image->dc, image->bitmap);
    else SelectObject(image->dc, image->previousBitmap);
    image->selected = selected;
}

// 00435D50.
void init_native_bitmap_00435d50(NativeImage* image, ImageDisplay* display,
                                 HBITMAP bitmap, Ref mask) {
    image->bitmap = bitmap;
    assign_reference(image->mask, mask);
    image->selected = 0;
    image->dc = CreateCompatibleDC(display->dc);
    auto* storage = cpp_allocate_0048c65e(sizeof(ImageDisplay));
    auto* memoryDisplay = storage
        ? ::new (storage) ImageDisplay{image_display_vtable_004a919c, 0, image->dc, nullptr}
        : nullptr;
    assign_reference(image->display, memoryDisplay);
    select_image_bitmap_00435d10(image, 1);

    BITMAP info{};
    GetObjectA(image->bitmap, sizeof(info), &info);
    POINT size{info.bmWidth, info.bmHeight};
    DPtoLP(image->dc, &size, 1);
    image->width = static_cast<WORD>(size.x);
    image->height = static_cast<WORD>(size.y);
}

void finish_native_bitmap(NativeImage* image, ImageDisplay* display, HBITMAP bitmap, Ref mask) {
    try {
        init_native_bitmap_00435d50(image, display, bitmap, mask);
    } catch (...) {
        destroy_image_base_0041caa0(image);
        crt_free_0048f17d(image);
        throw;
    }
}

// 00435E70 takes ownership of an existing bitmap.
void construct_wrapped_image_00435e70(NativeImage* image, ImageDisplay* display,
                                      HBITMAP bitmap, Ref mask) {
    construct_image_base_0041c9f0(image, display);
    image->table = native_image_vtable_004a91a4;
    finish_native_bitmap(image, display, bitmap, mask);
}

// 00435ED0 / 00435F60.
void* __fastcall delete_native_image_00435ed0(NativeImage* image, void*, unsigned flags) {
    image->table = native_image_vtable_004a91a4;
    destroy_image_graphics_cache(image->graphics);
    DeleteDC(image->dc);
    DeleteObject(image->bitmap);
    destroy_image_base_0041caa0(image);
    if (flags & 1u) crt_free_0048f17d(image);
    return image;
}

// 00436040. A mask clears the destination before the color bitmap is merged.
void __fastcall blit_native_image_00436040(NativeImage* image, void*, ImageDisplay* display,
                                          LONG x, LONG y, LONG sourceX, LONG sourceY,
                                          unsigned width, unsigned height) {
    if (!image->selected) select_image_bitmap_00435d10(image, 1);
    const HDC target = display->dc;
    if (!image->mask) {
        BitBlt(target, x, y, width, height, image->dc, sourceX, sourceY, SRCCOPY);
        return;
    }

    const HDC maskDC = CreateCompatibleDC(target);
    SelectObject(maskDC, field<HBITMAP, 0xc>(image->mask));
    const auto oldText = SetTextColor(target, RGB(0, 0, 0));
    const auto oldBackground = SetBkColor(target, RGB(255, 255, 255));
    BitBlt(target, x, y, width, height, maskDC, sourceX, sourceY, SRCAND);
    BitBlt(target, x, y, width, height, image->dc, sourceX, sourceY, SRCPAINT);
    SetBkColor(target, oldBackground);
    SetTextColor(target, oldText);
    DeleteDC(maskDC);
}

// 00436430.
Ref* __fastcall copy_native_image_00436430(NativeImage* image, void*, Ref* output) {
    select_image_bitmap_00435d10(image, 1);
    const HDC dc = CreateCompatibleDC(image->dc);
    const auto bitmap = CreateCompatibleBitmap(image->dc, image->width, image->height);
    SelectObject(dc, bitmap);
    BitBlt(dc, 0, 0, image->width, image->height, image->dc, 0, 0, SRCCOPY);
    DeleteDC(dc);

    auto* storage = cpp_allocate_0048c65e(sizeof(NativeImage));
    auto* copy = storage ? ::new (storage) NativeImage : nullptr;
    if (copy) construct_wrapped_image_00435e70(copy, image->display, bitmap, image->mask);
    *output = reinterpret_cast<Ref>(retain(copy));
    return output;
}

// 0041C910 / 0041C980 and 0041C830 / 0041C8A0.
void destroy_image_handle_base(void* object, NativeMethod const* table) {
    field<NativeMethod const*, 0>(object) = table;
    release(field<ImageDisplay*, 8>(object));
    field<NativeMethod const*, 0>(object) = ref_base_vtable_004a7548;
}

void* __fastcall delete_cursor_base_0041c960(void* object, void*, unsigned flags) {
    destroy_image_handle_base(object, cursor_base_vtable_004a8d44);
    if (flags & 1u) crt_free_0048f17d(object);
    return object;
}

void* __fastcall delete_mask_base_0041c880(void* object, void*, unsigned flags) {
    destroy_image_handle_base(object, mask_base_vtable_004a8d3c);
    if (flags & 1u) crt_free_0048f17d(object);
    return object;
}

// 00435C00 / 00435BE0 and 00435BC0 / 00435BA0.
void* __fastcall delete_image_cursor_00435c00(void* object, void* unused, unsigned flags) {
    field<NativeMethod const*, 0>(object) = image_cursor_vtable_004a9194;
    DestroyIcon(field<HICON, 0xc>(object));
    return delete_cursor_base_0041c960(object, unused, flags);
}

void* __fastcall delete_image_mask_00435bc0(void* object, void* unused, unsigned flags) {
    field<NativeMethod const*, 0>(object) = image_mask_vtable_004a918c;
    DeleteObject(field<HBITMAP, 0xc>(object));
    return delete_mask_base_0041c880(object, unused, flags);
}

NativeMethod const cursor_base_vtable_004a8d44[]{
    reinterpret_cast<NativeMethod>(delete_cursor_base_0041c960),
};
NativeMethod const mask_base_vtable_004a8d3c[]{
    reinterpret_cast<NativeMethod>(delete_mask_base_0041c880),
};
NativeMethod const image_cursor_vtable_004a9194[]{
    reinterpret_cast<NativeMethod>(delete_image_cursor_00435c00),
};
NativeMethod const image_mask_vtable_004a918c[]{
    reinterpret_cast<NativeMethod>(delete_image_mask_00435bc0),
};

// 00436530.
Ref* __fastcall make_image_cursor_00436530(NativeImage* image, void*, Ref* output) {
    ICONINFO info{};
    info.fIcon = TRUE;
    if (image->mask) info.hbmMask = field<HBITMAP, 0xc>(image->mask);
    info.hbmColor = image->bitmap;
    const HICON icon = CreateIconIndirect(&info);
    auto* cursor = static_cast<Ref>(cpp_allocate_0048c65e(0x10));
    if (cursor) {
        field<NativeMethod const*, 0>(cursor) = image_cursor_vtable_004a9194;
        field<LONG, 4>(cursor) = 0;
        field<ImageDisplay*, 8>(cursor) = retain(image->display);
        field<HICON, 0xc>(cursor) = icon;
    }
    *output = retain(cursor);
    return output;
}

// 0041B080.
void __fastcall attach_graphics_display_0041b080(ImageGraphics* graphics, void*, ImageDisplay* display) {
    method<Method, 0x3c>(graphics)(graphics);
    assign_reference(graphics->display, display);
    graphics->display->graphics = graphics;
}

// 00435720.
void __fastcall detach_image_graphics_00435720(ImageGraphics* graphics, void*) {
    if (!graphics->dc) return;
    SelectObject(graphics->dc, graphics->previousBrush);
    SelectObject(graphics->dc, graphics->previousPen);
    DeleteObject(graphics->brush);
    DeleteObject(graphics->hollowBrush);
    DeleteObject(graphics->pen);
    graphics->dc = nullptr;
    release(graphics->display);
    graphics->display = nullptr;
}

// 00435690.
void __fastcall attach_image_graphics_00435690(ImageGraphics* graphics, void*, ImageDisplay* display) {
    attach_graphics_display_0041b080(graphics, nullptr, display);
    graphics->dc = display->dc;
    const LOGBRUSH hollow{BS_NULL, 0, 0};
    graphics->hollowBrush = CreateBrushIndirect(&hollow);
    graphics->color = 0;
    graphics->brush = CreateSolidBrush(0);
    graphics->pen = CreatePen(PS_SOLID, 0, 0);
    graphics->previousBrush = SelectObject(graphics->dc, graphics->brush);
    graphics->previousPen = SelectObject(graphics->dc, graphics->pen);
    SetBkMode(graphics->dc, TRANSPARENT);
}

// 0041AFB0 / 0041AF90 and 00435640 / 00435620.
void* __fastcall delete_graphics_base_0041af90(ImageGraphics* graphics, void*, unsigned flags) {
    graphics->table = graphics_base_vtable_004a8ce4;
    auto* const head = graphics->clips;
    for (auto* node = head->next; node != head;) {
        auto* const next = node->next;
        node->previous->next = next;
        next->previous = node->previous;
        crt_free_0048f17d(node);
        --graphics->clipCount;
        node = next;
    }
    crt_free_0048f17d(head);
    graphics->clips = nullptr;
    graphics->clipCount = 0;
    release(graphics->font);
    release(graphics->display);
    if (flags & 1u) crt_free_0048f17d(graphics);
    return graphics;
}

void* __fastcall delete_image_graphics_00435620(ImageGraphics* graphics, void* unused, unsigned flags) {
    graphics->table = image_graphics_vtable_004a9130;
    detach_image_graphics_00435720(graphics, nullptr);
    return delete_graphics_base_0041af90(graphics, unused, flags);
}

// 00435FE0, 00435600 and 0041AF10.
void* __fastcall make_image_graphics_00435fe0(void*, void*) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(ImageGraphics));
    if (!storage) return nullptr;
    auto* const graphics = ::new (storage) ImageGraphics;
    graphics->display = nullptr;
    graphics->font = nullptr;
    try {
        graphics->clips = static_cast<GraphicsClip*>(cpp_allocate_0048c65e(sizeof(GraphicsClip)));
    } catch (...) {
        crt_free_0048f17d(graphics);
        throw;
    }
    graphics->clips->next = graphics->clips;
    graphics->clips->previous = graphics->clips;
    graphics->clipCount = 0;
    graphics->x = 0;
    graphics->y = 0;
    graphics->table = image_graphics_vtable_004a9130;
    graphics->dc = nullptr;
    return graphics;
}

COLORREF image_gdi_color(DWORD color) {
    return ((color & 0xffu) << 16) | (color & 0xff00u) | (color >> 16);
}

// 0041B0F0 / 004357A0.
void __fastcall set_graphics_base_color_0041b0f0(ImageGraphics* graphics, void*, DWORD color) {
    graphics->color = color;
}

void __fastcall set_image_graphics_color_004357a0(ImageGraphics* graphics, void*, DWORD color) {
    if (graphics->color == color) return;
    graphics->color = color;
    const auto rgb = image_gdi_color(color);
    const auto brush = CreateSolidBrush(rgb);
    const auto pen = CreatePen(PS_SOLID, 0, rgb);
    SelectObject(graphics->dc, pen);
    SelectObject(graphics->dc, brush);
    DeleteObject(graphics->brush);
    DeleteObject(graphics->pen);
    graphics->pen = pen;
    graphics->brush = brush;
    SetTextColor(graphics->dc, rgb);
}

void __fastcall clear_image_clip_00435b60(ImageGraphics* graphics, void*) {
    SelectClipRgn(graphics->dc, nullptr);
}

void __fastcall intersect_image_clip_00435b70(ImageGraphics* graphics, void*,
                                              LONG x, LONG y, LONG width, LONG height) {
    IntersectClipRect(graphics->dc, x, y, x + width, y + height);
}

COLORREF __fastcall get_image_pixel_00435830(ImageGraphics* graphics, void*, LONG x, LONG y) {
    return GetPixel(graphics->dc, x, y);
}

COLORREF __fastcall set_image_pixel_00435850(ImageGraphics* graphics, void*, LONG x, LONG y, DWORD color) {
    return SetPixel(graphics->dc, x, y, image_gdi_color(color));
}

void __fastcall draw_image_line_00435890(ImageGraphics* graphics, void*, LONG x, LONG y, LONG endX, LONG endY) {
    const POINT points[]{ {x, y}, {endX, endY}, {endX + 1, endY} };
    Polyline(graphics->dc, points, 3);
}

void __fastcall draw_image_rect_004358e0(ImageGraphics* graphics, void*,
                                         LONG x, LONG y, LONG width, LONG height) {
    SelectObject(graphics->dc, graphics->hollowBrush);
    Rectangle(graphics->dc, x, y, x + width, y + height);
    SelectObject(graphics->dc, graphics->brush);
}

void __fastcall fill_image_rect_00435950(ImageGraphics* graphics, void*,
                                         LONG x, LONG y, LONG width, LONG height) {
    Rectangle(graphics->dc, x, y, x + width, y + height);
}

void __fastcall draw_image_polygon_00435980(ImageGraphics* graphics, void*, const POINT* points, int count) {
    SelectObject(graphics->dc, graphics->hollowBrush);
    Polygon(graphics->dc, points, count);
    SelectObject(graphics->dc, graphics->brush);
}

void __fastcall fill_image_polygon_004359c0(ImageGraphics* graphics, void*, const POINT* points, int count) {
    Polygon(graphics->dc, points, count);
}

void __fastcall draw_image_ellipse_004359e0(ImageGraphics* graphics, void*,
                                            LONG x, LONG y, LONG width, LONG height) {
    SelectObject(graphics->dc, graphics->hollowBrush);
    Ellipse(graphics->dc, x, y, x + width, y + height);
    SelectObject(graphics->dc, graphics->brush);
}

void __fastcall fill_image_ellipse_00435a30(ImageGraphics* graphics, void*,
                                            LONG x, LONG y, LONG width, LONG height) {
    Ellipse(graphics->dc, x, y, x + width, y + height);
}

// 00435A60 uses x87 sine and cosine and truncates through a 64-bit integer.
POINT image_arc_endpoint(LONG x, LONG y, LONG degrees) {
    static const double pi = 3.14159, degreesScale = 1.0 / 180.0, radius = 100.0;
    double radians;
    std::int64_t convertedX, convertedY;
    WORD oldControl, truncateControl;
    __asm {
        fild degrees
        fmul pi
        fmul degreesScale
        fstp radians
        fnstcw oldControl
        mov ax, oldControl
        or ax, 0c00h
        mov truncateControl, ax
        fild y
        fld radians
        fsin
        fmul radius
        fsubp st(1), st(0)
        fldcw truncateControl
        fistp convertedY
        fldcw oldControl
        fild x
        fld radians
        fcos
        fmul radius
        faddp st(1), st(0)
        fldcw truncateControl
        fistp convertedX
        fldcw oldControl
    }
    return {static_cast<LONG>(convertedX), static_cast<LONG>(convertedY)};
}

void __fastcall draw_image_arc_00435a60(ImageGraphics* graphics, void*, LONG x, LONG y,
                                        LONG width, LONG height, LONG start, LONG sweep) {
    SelectObject(graphics->dc, graphics->hollowBrush);
    const auto from = image_arc_endpoint(x + width / 2, y + height / 2, start);
    const auto to = image_arc_endpoint(x + width / 2, y + height / 2, start + sweep);
    Arc(graphics->dc, x, y, x + width, y + height, from.x, from.y, to.x, to.y);
    SelectObject(graphics->dc, graphics->brush);
}

// These base graphics slots return without drawing.
void __fastcall graphics_base_clip_00426f80(void*, void*, LONG, LONG, LONG, LONG) {}
COLORREF __fastcall graphics_base_get_pixel_0041af80(void*, void*, LONG, LONG) { return 0; }
void __fastcall graphics_base_set_pixel_00401e60(void*, void*, LONG, LONG, DWORD) {}
void __fastcall graphics_base_polygon_0041e350(void*, void*, const POINT*, int) {}
void __fastcall graphics_base_arc_0041b670(void*, void*, LONG, LONG, LONG, LONG, LONG, LONG) {}

using GraphicsLine = void (__thiscall*)(void*, LONG, LONG, LONG, LONG);
using GraphicsPixel = void (__thiscall*)(void*, LONG, LONG, DWORD);

// 0041B540.
void __fastcall draw_graphics_base_rect_0041b540(ImageGraphics* graphics, void*,
                                                 LONG x, LONG y, LONG width, LONG height) {
    const auto line = method<GraphicsLine, 0x10>(graphics);
    line(graphics, x, y, x + width, y);
    line(graphics, x + width, y, x + width, y + height);
    line(graphics, x + width, y + height, x, y + height);
    line(graphics, x, y + height, x, y);
}

// 0041B5A0.
void __fastcall draw_dotted_rect_0041b5a0(ImageGraphics* graphics, void*,
                                         LONG x, LONG y, LONG width, LONG height) {
    const auto pixel = method<GraphicsPixel, 0xc>(graphics);
    const auto horizontal = width > 0 ? (static_cast<unsigned>(width) + 1) / 2 : 0;
    for (unsigned i = 0; i < horizontal; ++i) {
        const LONG column = x + static_cast<LONG>(2 * i);
        pixel(graphics, column, y, graphics->color);
        pixel(graphics, column, y + height - 1, graphics->color);
    }
    const auto vertical = height > 0 ? (static_cast<unsigned>(height) + 1) / 2 : 0;
    for (unsigned i = 0; i < vertical; ++i) {
        const LONG row = y + static_cast<LONG>(2 * i);
        pixel(graphics, x, row, graphics->color);
        pixel(graphics, x + width - 1, row, graphics->color);
    }
}

// 00435930.
void __fastcall draw_image_dotted_rect_00435930(ImageGraphics* graphics, void* unused,
                                                LONG x, LONG y, LONG width, LONG height) {
    draw_dotted_rect_0041b5a0(graphics, unused, x, y, width, height);
}

// 0041B630.
void __fastcall fill_graphics_base_rect_0041b630(ImageGraphics* graphics, void*,
                                                 LONG x, LONG y, LONG width, LONG height) {
    const auto line = method<GraphicsLine, 0x10>(graphics);
    for (LONG i = 0; i < height; ++i) line(graphics, x, y + i, x + width, y + i);
}

NativeMethod const graphics_base_vtable_004a8ce4[]{
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
    reinterpret_cast<NativeMethod>(graphics_base_clip_00426f80),
    reinterpret_cast<NativeMethod>(graphics_base_get_pixel_0041af80),
    reinterpret_cast<NativeMethod>(graphics_base_set_pixel_00401e60),
    reinterpret_cast<NativeMethod>(graphics_base_clip_00426f80), // 0041E340
    reinterpret_cast<NativeMethod>(draw_graphics_base_rect_0041b540),
    reinterpret_cast<NativeMethod>(draw_dotted_rect_0041b5a0),
    reinterpret_cast<NativeMethod>(fill_graphics_base_rect_0041b630),
    reinterpret_cast<NativeMethod>(graphics_base_polygon_0041e350),
    reinterpret_cast<NativeMethod>(graphics_base_polygon_0041e350),
    reinterpret_cast<NativeMethod>(graphics_base_clip_00426f80), // 0041E340
    reinterpret_cast<NativeMethod>(graphics_base_clip_00426f80), // 0041E340
    reinterpret_cast<NativeMethod>(graphics_base_arc_0041b670),
    reinterpret_cast<NativeMethod>(delete_graphics_base_0041af90),
    reinterpret_cast<NativeMethod>(attach_graphics_display_0041b080),
    reinterpret_cast<NativeMethod>(worker_noop_00402370), // 004036A0
    reinterpret_cast<NativeMethod>(set_graphics_base_color_0041b0f0),
};

NativeMethod const image_graphics_vtable_004a9130[]{
    reinterpret_cast<NativeMethod>(clear_image_clip_00435b60),
    reinterpret_cast<NativeMethod>(intersect_image_clip_00435b70),
    reinterpret_cast<NativeMethod>(get_image_pixel_00435830),
    reinterpret_cast<NativeMethod>(set_image_pixel_00435850),
    reinterpret_cast<NativeMethod>(draw_image_line_00435890),
    reinterpret_cast<NativeMethod>(draw_image_rect_004358e0),
    reinterpret_cast<NativeMethod>(draw_image_dotted_rect_00435930),
    reinterpret_cast<NativeMethod>(fill_image_rect_00435950),
    reinterpret_cast<NativeMethod>(draw_image_polygon_00435980),
    reinterpret_cast<NativeMethod>(fill_image_polygon_004359c0),
    reinterpret_cast<NativeMethod>(draw_image_ellipse_004359e0),
    reinterpret_cast<NativeMethod>(fill_image_ellipse_00435a30),
    reinterpret_cast<NativeMethod>(draw_image_arc_00435a60),
    reinterpret_cast<NativeMethod>(delete_image_graphics_00435620),
    reinterpret_cast<NativeMethod>(attach_image_graphics_00435690),
    reinterpret_cast<NativeMethod>(detach_image_graphics_00435720),
    reinterpret_cast<NativeMethod>(set_image_graphics_color_004357a0),
};

struct RawPixels {
    NativeMethod const* table;
    LONG references;
    WORD width, height;
    DWORD format;
    BYTE *data, *end, *cursor, *rowEnd;
};

struct RawColorImage {
    RawPixels pixels;
    BYTE usesAlpha = 0;
};

struct RawMaskImage {
    RawPixels pixels;
    DWORD bit, rowGap, lastBit, pitch, rowBytes, fullBytes, partialBits;
};

struct ImageBitmapInfo {
    BITMAPINFOHEADER header;
    RGBQUAD colors[3];

    BITMAPINFO* info() { return reinterpret_cast<BITMAPINFO*>(this); }
};

static_assert(sizeof(RawPixels) == 0x20 && offsetof(RawPixels, cursor) == 0x18);
static_assert(sizeof(RawColorImage) == 0x24 && sizeof(RawMaskImage) == 0x3c);
static_assert(sizeof(ImageBitmapInfo) == 0x34);

extern NativeMethod const raw_color_vtable_004a8d68[];
extern NativeMethod const raw_mask_vtable_004a8d90[];

template <class T>
T* allocate_raw_image(WORD width, WORD height, const NativeMethod* table, DWORD format, DWORD bytes) {
    auto* storage = cpp_allocate_0048c65e(sizeof(T));
    if (!storage) return nullptr;
    auto* image = ::new (storage) T;
    auto& pixels = image->pixels;
    pixels.table = table;
    pixels.references = 0;
    pixels.width = width;
    pixels.height = height;
    pixels.format = format;
    try {
        pixels.data = static_cast<BYTE*>(cpp_allocate_0048c65e(bytes));
    } catch (...) {
        crt_free_0048f17d(image);
        throw;
    }
    pixels.end = reinterpret_cast<BYTE*>(reinterpret_cast<std::uintptr_t>(pixels.data) + bytes);
    return retain(image);
}

// 0041CCD0 / 0041CCF0 and 0041D440 / 0041D460.
void* __fastcall delete_raw_pixels(RawPixels* pixels, void*, unsigned flags) {
    crt_free_0048f17d(pixels->data);
    pixels->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(pixels);
    return pixels;
}

// 0041D360 and 00436870. GDI pads each one-bit row to four bytes.
RawMaskImage* make_raw_mask_0041d360(WORD width, WORD height) {
    const DWORD bytes = (static_cast<DWORD>(width) + 7u) / 8u;
    const DWORD pitch = (bytes + 3u) & ~3u;
    auto* image = allocate_raw_image<RawMaskImage>(width, height, raw_mask_vtable_004a8d90,
                                                   0, pitch * height);
    if (image) {
        image->pitch = pitch;
        image->rowBytes = bytes;
        image->fullBytes = width / 8u;
        image->partialBits = width & 7u;
        image->rowGap = pitch - image->fullBytes;
        image->lastBit = 1u << (8u - image->partialBits);
    }
    return image;
}

ImageBitmapInfo raw_bitmap_info(WORD width, WORD height, WORD depth) {
    ImageBitmapInfo info{};
    info.header.biSize = sizeof(info.header);
    info.header.biWidth = width;
    info.header.biHeight = -static_cast<LONG>(height);
    info.header.biPlanes = 1;
    info.header.biBitCount = depth;
    return info;
}

// 00436150 / 0041CC40. Mask bits of zero identify opaque pixels.
Ref* __fastcall read_native_image_00436150(NativeImage* image, void*, Ref* output) {
    const WORD width = image->width, height = image->height;
    const auto rowBytes = width * DWORD{4};
    auto* color = allocate_raw_image<RawColorImage>(width, height, raw_color_vtable_004a8d68,
                                                    2, rowBytes * height);
    ScopedText colorOwner{reinterpret_cast<Ref>(color)};
    select_image_bitmap_00435d10(image, 0);
    color->usesAlpha = 0;
    auto info = raw_bitmap_info(width, height, 32);
    GetDIBits(image->dc, image->bitmap, 0, height, color->pixels.data, info.info(), DIB_RGB_COLORS);
    if (image->mask) {
        color->usesAlpha = 1;
        auto* mask = make_raw_mask_0041d360(width, height);
        ScopedText maskOwner{reinterpret_cast<Ref>(mask)};
        info.header.biBitCount = 1;
        GetDIBits(image->dc, field<HBITMAP, 0xc>(image->mask), 0, height,
                  mask->pixels.data, info.info(), DIB_RGB_COLORS);
        auto& pixels = color->pixels;
        for (unsigned y = 0; y < height; ++y) {
            auto* row = reinterpret_cast<DWORD*>(pixels.data + y * rowBytes);
            const auto* maskRow = mask->pixels.data + y * mask->pitch;
            for (unsigned x = 0; x < width; ++x) {
                if (!(maskRow[x / 8] & (0x80u >> (x & 7u)))) row[x] |= 0xff000000u;
            }
        }
        pixels.cursor = pixels.end;
        pixels.rowEnd = reinterpret_cast<BYTE*>(reinterpret_cast<std::uintptr_t>(pixels.end) + rowBytes);
    }
    select_image_bitmap_00435d10(image, 1);
    *output = retain(colorOwner.object);
    return output;
}

// 00436890.
Ref* make_native_mask_00436890(RawMaskImage* image, Ref* output, ImageDisplay* display) {
    auto* storage = cpp_allocate_0048c65e(sizeof(ImageBitmapInfo));
    auto* info = ::new (storage) ImageBitmapInfo(
        raw_bitmap_info(image->pixels.width, image->pixels.height, 1));
    info->header.biClrUsed = 2;
    info->colors[1] = {255, 255, 255, 0};
    const auto bitmap = CreateDIBitmap(display->dc, &info->header, CBM_INIT, image->pixels.data,
                                      info->info(), DIB_RGB_COLORS);
    Ref mask;
    try {
        mask = static_cast<Ref>(cpp_allocate_0048c65e(0x10));
    } catch (...) {
        crt_free_0048f17d(info);
        throw;
    }
    if (mask) {
        field<NativeMethod const*, 0>(mask) = image_mask_vtable_004a918c;
        field<LONG, 4>(mask) = 0;
        field<ImageDisplay*, 8>(mask) = retain(display);
        field<HBITMAP, 0xc>(mask) = bitmap;
    }
    *output = retain(mask);
    crt_free_0048f17d(info);
    return output;
}

// 004365F0 and 0041CD60. GDI gets the color data before this code clears transparent pixels.
Ref* __fastcall realize_raw_color_0041cd60(RawColorImage* color, void*, Ref* output,
                                           ImageDisplay* display) {
    auto& pixels = color->pixels;
    auto info = raw_bitmap_info(pixels.width, pixels.height, 32);
    const auto bitmap = CreateDIBitmap(display->dc, &info.header, CBM_INIT, pixels.data,
                                      info.info(), DIB_RGB_COLORS);
    auto* storage = cpp_allocate_0048c65e(sizeof(NativeImage));
    auto* image = storage ? ::new (storage) NativeImage : nullptr;
    if (image) construct_wrapped_image_00435e70(image, display, bitmap, nullptr);
    ScopedText imageOwner{reinterpret_cast<Ref>(retain(image))};
    if (color->usesAlpha) {
        auto* mask = make_raw_mask_0041d360(pixels.width, pixels.height);
        ScopedText maskOwner{reinterpret_cast<Ref>(mask)};
        const auto rowBytes = pixels.width * DWORD{4};
        for (unsigned y = 0; y < pixels.height; ++y) {
            auto* row = reinterpret_cast<DWORD*>(pixels.data + y * rowBytes);
            auto* maskRow = mask->pixels.data + y * mask->pitch;
            for (unsigned x = 0; x < pixels.width; ++x) {
                if (!(x & 7u)) maskRow[x / 8] = 0;
                if (!(row[x] & 0xff000000u)) {
                    row[x] = 0;
                    maskRow[x / 8] |= static_cast<BYTE>(0x80u >> (x & 7u));
                }
            }
            pixels.rowEnd = pixels.data + (y + 1) * rowBytes;
            pixels.cursor = pixels.rowEnd;
        }
        ScopedText nativeMask{nullptr};
        make_native_mask_00436890(mask, &nativeMask.object, display);
        assign_reference(image->mask, nativeMask.object);
    }
    *output = retain(imageOwner.object);
    return output;
}

// 004369D0.
Ref* __fastcall realize_raw_mask_004369d0(RawMaskImage* mask, void*, Ref* output, ImageDisplay* display) {
    auto* storage = cpp_allocate_0048c65e(sizeof(NativeImage));
    if (!storage) {
        *output = nullptr;
        return output;
    }
    auto* image = ::new (storage) NativeImage;
    ScopedText nativeMask{nullptr};
    try {
        make_native_mask_00436890(mask, &nativeMask.object, display);
    } catch (...) {
        crt_free_0048f17d(image);
        throw;
    }
    construct_wrapped_image_00435e70(image, display, field<HBITMAP, 0xc>(nativeMask.object), nullptr);
    *output = reinterpret_cast<Ref>(retain(image));
    return output;
}

// 0041CBA0.
void __fastcall blit_raw_image_0041cba0(Ref raw, void*, ImageDisplay* display, LONG x, LONG y,
                                       LONG sourceX, LONG sourceY, unsigned width, unsigned height) {
    using Realize = Ref* (__thiscall*)(void*, Ref*, ImageDisplay*);
    ScopedText image{nullptr};
    method<Realize, 0xc>(raw)(raw, &image.object, display);
    method<ImageBlit, 4>(image.object)(image.object, display, x, y, sourceX, sourceY, width, height);
}

// 0041EFC0 enters 0041EFE0, which jumps to the same base destructor as 00426100.
void* __fastcall delete_builtin_image_decoder_0041efc0(void* codec, void*, unsigned flags) {
    return delete_image_decoder_base_00426100(codec, nullptr, flags);
}

Ref wrap_decoded_bitmap(ImageDisplay* display, HBITMAP bitmap) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(NativeImage));
    if (!storage) return nullptr;
    auto* const image = ::new (storage) NativeImage;
    construct_wrapped_image_00435e70(image, display, bitmap, nullptr);
    return reinterpret_cast<Ref>(retain(image));
}

// 00434D70 computes the pixel offset within the DIB, ignoring bfOffBits.
Ref* __fastcall decode_bmp_display_00434d70(void* codec, void*, Ref* output, ImageDisplay* display) {
    try {
        auto& reader = *field<ReaderStream*, 4>(codec);
        BITMAPFILEHEADER file;
        static_assert(sizeof(file) == 14);
        reader.read_0043e370(&file, sizeof(file));
        const auto bytes = static_cast<LONG>(file.bfSize - sizeof(file));
        if (file.bfType != 0x4d42 || bytes <= 0) return clear_image_result_0041c810(codec, nullptr, output);

        auto* const info = static_cast<BITMAPINFO*>(cpp_allocate_0048c65e(bytes));
        UpdaterCleanup dib{[&] { if (info) crt_free_0048f17d(info); }};
        reader.read_0043e370(info, bytes);
        const auto& h = info->bmiHeader;
        const DWORD colors = h.biBitCount <= 8
            ? (h.biClrUsed ? h.biClrUsed : 1u << h.biBitCount)
            : h.biClrUsed + (h.biCompression == BI_BITFIELDS ? 3u : 0u);
        const auto* const pixels = reinterpret_cast<const BYTE*>(info) + DWORD{40} + 4u * colors;
        const ScopedText image{wrap_decoded_bitmap(display, CreateDIBitmap(display->dc, &h,
            CBM_INIT, pixels, info, DIB_RGB_COLORS))};
        *output = retain(image.object);
        return output;
    } catch (const WONAPI::FileReaderException&) {
        return clear_image_result_0041c810(codec, nullptr, output);
    }
}

struct BmpPalette {
    NativeMethod const* table;
    LONG references;
    DWORD* colors;
    LONG count;
};

struct RawIndexedImage {
    RawPixels pixels;
    DWORD rowGap, pitch;
    BmpPalette* palette;
    LONG transparent;
};
static_assert(sizeof(BmpPalette) == 0x10 && offsetof(BmpPalette, colors) == 8 &&
              offsetof(BmpPalette, count) == 0xc);
static_assert(sizeof(RawIndexedImage) == 0x30 && offsetof(RawIndexedImage, pitch) == 0x24 &&
              offsetof(RawIndexedImage, palette) == 0x28 && offsetof(RawIndexedImage, transparent) == 0x2c);

void* __fastcall delete_bmp_palette_00413cf0(BmpPalette* palette, void*, unsigned flags);
NativeMethod const bmp_palette_vtable_004a8b10[]{reinterpret_cast<NativeMethod>(delete_bmp_palette_00413cf0)};

void* __fastcall delete_bmp_palette_00413cf0(BmpPalette* palette, void*, unsigned flags) {
    palette->table = bmp_palette_vtable_004a8b10;
    crt_free_0048f17d(palette->colors);
    palette->table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(palette);
    return palette;
}

Ref* __fastcall read_gif_palette_00424960(GifDecoderState* decoder, void*, Ref* output, LONG count) {
    BmpPalette* palette = nullptr;
    if (auto* const storage = cpp_allocate_0048c65e(sizeof(BmpPalette))) {
        UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
        palette = ::new (storage) BmpPalette{bmp_palette_vtable_004a8b10, 0, nullptr, count};
        palette->colors = static_cast<DWORD*>(cpp_allocate_0048c65e(4u * count));
        allocation.dismiss();
    }
    // As in stock, the palette is not retained until all colors have been read.
    auto& reader = *decoder->reader;
    for (LONG i = 0; i < count; ++i) {
        const DWORD red = reader.read_byte_0043e8d0();
        const DWORD green = reader.read_byte_0043e8d0();
        const DWORD blue = reader.read_byte_0043e8d0();
        palette->colors[i] = (red << 16) | (green << 8) | blue;
    }
    *output = reinterpret_cast<Ref>(retain(palette));
    return output;
}

extern NativeMethod const raw_indexed_vtable_004a8d7c[];

void* __fastcall delete_raw_indexed_0041d050(RawIndexedImage* image, void*, unsigned flags) {
    image->pixels.table = raw_indexed_vtable_004a8d7c;
    crt_free_0048f17d(image->pixels.data);
    release(image->palette);
    image->pixels.table = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(image);
    return image;
}

RawIndexedImage* __fastcall construct_raw_indexed_0041cf70(void* storage, void*,
    DWORD width, DWORD height, BmpPalette* palette) {
    auto* const image = ::new (storage) RawIndexedImage;
    auto& pixels = image->pixels;
    pixels.references = 0;
    pixels.format = 1;
    image->palette = nullptr;
    pixels.table = raw_indexed_vtable_004a8d7c;
    pixels.width = static_cast<WORD>(width);
    pixels.height = static_cast<WORD>(height);
    assign_reference(image->palette, palette);
    UpdaterCleanup members{[&] { release(image->palette); }};
    image->transparent = -1;
    image->pitch = (pixels.width + 3u) & ~3u;
    image->rowGap = image->pitch - pixels.width;
    const DWORD bytes = image->pitch * height;
    pixels.data = static_cast<BYTE*>(cpp_allocate_0048c65e(bytes));
    pixels.end = reinterpret_cast<BYTE*>(reinterpret_cast<std::uintptr_t>(pixels.data) + bytes);
    members.dismiss();
    return image;
}

RawIndexedImage* allocate_raw_indexed(DWORD width, DWORD height, BmpPalette* palette) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(RawIndexedImage));
    if (!storage) return nullptr;
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
    auto* const image = construct_raw_indexed_0041cf70(storage, nullptr, width, height, palette);
    allocation.dismiss();
    return image;
}

RawIndexedImage* make_raw_indexed(DWORD width, DWORD height, BmpPalette* palette) {
    return retain(allocate_raw_indexed(width, height, palette));
}

void seek_indexed_row_0041d110(RawIndexedImage* image, DWORD row) {
    auto& pixels = image->pixels;
    pixels.cursor = pixels.data + image->pitch * row;
    pixels.rowEnd = pixels.cursor + pixels.width;
}

// Emit each prefix chain backward into padded indexed rows.
void write_gif_pixels(RawIndexedImage* image, DWORD width, DWORD last, const GifDictionaryEntry* entry) {
    const DWORD row = last / width;
    DWORD column = last % width;
    seek_indexed_row_0041d110(image, row);
    DWORD offset = row * image->pitch + column;
    for (unsigned length = entry->length; length; --length) {
        image->pixels.data[offset--] = entry->last;
        entry = entry->prefix;
        if (column == 0) {
            offset -= image->rowGap;
            column = width - 1;
        } else {
            --column;
        }
    }
}

void __fastcall read_gif_image_data_00424ce0(GifDecoderState* decoder) {
    auto& reader = *decoder->reader;
    const BYTE minimumBits = reader.read_byte_0043e8d0();
    unsigned remaining = reader.read_byte_0043e8d0();
    const BYTE initialBits = static_cast<BYTE>(minimumBits + 1);
    BYTE codeBits = initialBits;
    DWORD mask = (1u << (codeBits & 31)) - 1;
    const DWORD clear = 1u << (minimumBits & 31);
    const DWORD end = clear + 1;
    DWORD next = clear + 2;

    const DWORD width = decoder->frameWidth;
    const DWORD height = decoder->frameHeight;
    auto* const palette = reinterpret_cast<BmpPalette*>(decoder->framePalette);
    auto* image = make_raw_indexed(width, height, palette);
    ScopedText owner{reinterpret_cast<Ref>(image)};
    const DWORD pixelCount = width * height;
    DWORD written = 0;
    unsigned buffered = 0;
    DWORD bits = 0;
    GifDictionaryEntry* previous = nullptr;
    bool havePrevious = false;
    bool haveBlock = remaining != 0;

    while (haveBlock) {
        if (buffered < codeBits) {
            if (remaining == 0) {
                remaining = reader.read_byte_0043e8d0();
                haveBlock = remaining != 0;
            } else {
                bits |= static_cast<DWORD>(reader.read_byte_0043e8d0()) << (buffered & 31);
                buffered += 8;
                --remaining;
            }
            continue;
        }

        const auto code = static_cast<WORD>(bits & mask);
        bits = static_cast<DWORD>(static_cast<LONG>(bits) >> (codeBits & 31));
        buffered -= codeBits;
        const auto index = static_cast<WORD>(next);
        if (code > index) break;
        if (code == static_cast<WORD>(clear)) {
            next = clear + 2;
            codeBits = initialBits;
            mask = (1u << (codeBits & 31)) - 1;
            havePrevious = false;
            continue;
        }
        if (code == static_cast<WORD>(end)) break;

        auto* const entry = &decoder->dictionary[code];
        if (code == index) {
            entry->prefix = previous;
            entry->last = previous->first;
            entry->length = static_cast<WORD>(previous->length + 1);
            entry->first = previous->first;
        }
        const DWORD last = written + entry->length - 1;
        if (last >= pixelCount) break;
        write_gif_pixels(image, width, last, entry);
        written = last + 1;

        if (havePrevious) {
            auto& added = decoder->dictionary[index];
            ++next;
            added.last = entry->first;
            added.prefix = previous;
            added.length = static_cast<WORD>(previous->length + 1);
            added.first = previous->first;
            if (static_cast<LONG>(static_cast<WORD>(next)) > static_cast<LONG>(mask) &&
                static_cast<WORD>(next) < 0x1000) {
                ++codeBits;
                mask = (1u << (codeBits & 31)) - 1;
            }
        }
        havePrevious = true;
        previous = entry;
    }
    reader.read_byte_0043e8d0(); // Stock consumes one byte on every loop exit.

    if (decoder->interlaced) {
        auto* const original = image;
        ScopedText interlaced{retain(owner.object)};
        image = allocate_raw_indexed(width, height, palette);
        assign_reference(owner.object, reinterpret_cast<Ref>(image));
        constexpr DWORD starts[]{0, 4, 2, 1};
        constexpr DWORD steps[]{8, 8, 4, 2};
        const DWORD pitch = image->pitch;
        const BYTE* source = original->pixels.data;
        for (unsigned pass = 0; pass != 4; ++pass) {
            for (DWORD row = starts[pass]; row < height; row += steps[pass]) {
                auto* const destination = image->pixels.data + row * pitch;
                __movsd(reinterpret_cast<DWORD*>(destination),
                    reinterpret_cast<const DWORD*>(source), pitch / 4);
                source += pitch;
            }
        }
    }
    image->transparent = decoder->transparentIndex;
    if (decoder->rawMode) {
        auto* const frame = reinterpret_cast<GifAnimationFrame*>(decoder->pendingFrame);
        assign_reference(frame->image, owner.object);
    } else {
        using ConvertImage = Ref* (__thiscall*)(Ref, Ref*, ImageDisplay*);
        ScopedText converted{nullptr};
        const auto* const result = method<ConvertImage, 0xc>(image)(
            owner.object, &converted.object, decoder->display);
        auto* const frame = reinterpret_cast<GifAnimationFrame*>(decoder->pendingFrame);
        assign_reference(frame->image, *result);
    }
}

// 0041D130 / 00436700 build a top-down DIB and an optional transparency mask.
Ref* __fastcall realize_raw_indexed_0041d130(RawIndexedImage* image, void*, Ref* output, ImageDisplay* display) {
    const auto count = image->palette->count;
    auto* const info = static_cast<BITMAPINFO*>(cpp_allocate_0048c65e(0x2cu + 4u * count));
    UpdaterCleanup dib{[&] { crt_free_0048f17d(info); }};
    auto& pixels = image->pixels;
    info->bmiHeader = raw_bitmap_info(pixels.width, pixels.height, 8).header;
    info->bmiHeader.biClrUsed = count;
    auto* const colors = reinterpret_cast<DWORD*>(reinterpret_cast<BYTE*>(info) + 0x28);
    for (LONG i = 0; i < count; ++i) colors[i] = image->palette->colors[i] & 0xffffffu;
    if (image->transparent != -1) colors[image->transparent] = 0;
    const ScopedText native{wrap_decoded_bitmap(display, CreateDIBitmap(display->dc,
        &info->bmiHeader, CBM_INIT, pixels.data, info, DIB_RGB_COLORS))};
    crt_free_0048f17d(info);
    dib.dismiss();
    if (image->transparent != -1) {
        auto* const mask = make_raw_mask_0041d360(pixels.width, pixels.height);
        const ScopedText maskOwner{reinterpret_cast<Ref>(mask)};
        for (unsigned y = 0; y < pixels.height; ++y) {
            seek_indexed_row_0041d110(image, y);
            mask->pixels.cursor = mask->pixels.data + y * mask->pitch;
            mask->pixels.rowEnd = mask->pixels.cursor + mask->fullBytes;
            mask->bit = 0x80;
            while (pixels.cursor < pixels.rowEnd) {
                auto& byte = *mask->pixels.cursor;
                const auto bit = static_cast<BYTE>(mask->bit);
                if (*pixels.cursor++ == image->transparent) byte |= bit;
                else byte &= static_cast<BYTE>(~bit);
                if (!(mask->bit >>= 1)) {
                    mask->bit = 0x80;
                    ++mask->pixels.cursor;
                }
            }
        }
        ScopedText nativeMask{nullptr};
        make_native_mask_00436890(mask, &nativeMask.object, display);
        assign_reference(field<Ref, 0x14>(native.object), nativeMask.object);
    }
    *output = retain(native.object);
    return output;
}

NativeMethod const raw_indexed_vtable_004a8d7c[]{
    reinterpret_cast<NativeMethod>(delete_raw_indexed_0041d050),
    reinterpret_cast<NativeMethod>(blit_raw_image_0041cba0),
    reinterpret_cast<NativeMethod>(clear_image_result_0041c810),
    reinterpret_cast<NativeMethod>(realize_raw_indexed_0041d130),
};

DWORD read_bgr(ReaderStream& reader) {
    const DWORD blue = reader.read_byte_0043e8d0();
    const DWORD green = reader.read_byte_0043e8d0();
    const DWORD red = reader.read_byte_0043e8d0();
    return blue | (green << 8) | (red << 16);
}

// 004237A0 reads either indexed 8-bit or BGR 24-bit rows.
Ref* __fastcall decode_bmp_raw_004237a0(void* codec, void*, Ref* output) {
    try {
        auto& reader = *field<ReaderStream*, 4>(codec);
        const auto type = reader.read_word_0043e8f0();
        reader.read_dword_0043e910(); // File size.
        reader.read_word_0043e8f0();
        reader.read_word_0043e8f0();
        reader.read_dword_0043e910(); // Pixel offset.
        if (type != 0x4d42) return clear_image_result_0041c810(codec, nullptr, output);

        const DWORD headerStart = reader.tell_0043e150();
        const DWORD headerSize = reader.read_dword_0043e910();
        const auto width = static_cast<LONG>(reader.read_dword_0043e910());
        const auto height = static_cast<LONG>(reader.read_dword_0043e910());
        reader.read_word_0043e8f0();
        const auto depth = static_cast<SHORT>(reader.read_word_0043e8f0());
        for (unsigned i = 0; i != 6; ++i) reader.read_dword_0043e910();
        reader.skip_0043e630(headerStart + headerSize - reader.tell_0043e150());

        ScopedText paletteOwner{nullptr};
        BmpPalette* palette = nullptr;
        if (depth <= 8) {
            const auto count = static_cast<LONG>(1u << (static_cast<unsigned>(depth) & 31u));
            if (auto* const storage = cpp_allocate_0048c65e(sizeof(BmpPalette))) {
                UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
                palette = ::new (storage) BmpPalette{bmp_palette_vtable_004a8b10, 0, nullptr, count};
                palette->colors = static_cast<DWORD*>(cpp_allocate_0048c65e(4u * count));
                paletteOwner.object = reinterpret_cast<Ref>(retain(palette));
                allocation.dismiss();
            }
            for (LONG i = 0; i < count; ++i) {
                const DWORD color = read_bgr(reader);
                reader.read_byte_0043e8d0();
                palette->colors[i] = color;
            }
        }
        if (depth != 8 && depth != 24) return clear_image_result_0041c810(codec, nullptr, output);

        const auto rows = height < 0 ? static_cast<LONG>(0u - static_cast<DWORD>(height)) : height;
        const auto step = height < 0 ? 1 : -1;
        auto row = height < 0 ? 0 : rows - 1;
        const auto rowBytes = static_cast<LONG>(static_cast<DWORD>(width) * (depth == 8 ? 1u : 3u));
        const auto remainder = rowBytes % 4;
        const auto padding = remainder ? 4 - remainder : 0;
        RawIndexedImage* indexed = nullptr;
        RawColorImage* color = nullptr;
        if (depth == 8) {
            indexed = make_raw_indexed(width, rows, palette);
        } else {
            color = allocate_raw_image<RawColorImage>(static_cast<WORD>(width), static_cast<WORD>(rows),
                raw_color_vtable_004a8d68, 2, 4u * width * rows);
        }
        const ScopedText raw{depth == 8 ? reinterpret_cast<Ref>(indexed) : reinterpret_cast<Ref>(color)};
        for (LONG y = 0; y < rows; ++y, row += step) {
            if (depth == 8) {
                seek_indexed_row_0041d110(indexed, row);
                for (LONG x = 0; x < width; ++x) *indexed->pixels.cursor++ = reader.read_byte_0043e8d0();
            } else {
                auto& pixels = color->pixels;
                const DWORD stride = 4u * pixels.width;
                pixels.cursor = pixels.data + stride * row; // 0041CD30
                pixels.rowEnd = pixels.cursor + stride;
                for (LONG x = 0; x < width; ++x) {
                    const DWORD value = read_bgr(reader);
                    *reinterpret_cast<DWORD*>(pixels.cursor) = value;
                    pixels.cursor += sizeof(value);
                }
            }
            for (LONG i = 0; i < padding; ++i) reader.read_byte_0043e8d0();
        }
        *output = retain(raw.object);
        return output;
    } catch (const WONAPI::FileReaderException&) {
        return clear_image_result_0041c810(codec, nullptr, output);
    }
}

// 0042A750 reads a 32-bit WIM into the same raw color owner as BMP.
Ref* __fastcall decode_wim_raw_0042a750(void* codec, void*, Ref* output) {
    try {
        auto& reader = *field<ReaderStream*, 4>(codec);
        char tag[3];
        reader.read_0043e370(tag, sizeof(tag));
        if (std::memcmp(tag, "WIM", sizeof(tag)) != 0 || reader.read_dword_0043e910() != 32)
            return clear_image_result_0041c810(codec, nullptr, output);
        const bool alpha = reader.read_byte_0043e8d0() != 0;
        const DWORD width = reader.read_dword_0043e910();
        const DWORD height = reader.read_dword_0043e910();
        const DWORD bytes = width * height * 4u;
        const DWORD size = reader.size_0043e170();
        if (size - reader.tell_0043e150() < bytes) return clear_image_result_0041c810(codec, nullptr, output);

        auto* const color = allocate_raw_image<RawColorImage>(static_cast<WORD>(width),
            static_cast<WORD>(height), raw_color_vtable_004a8d68, 2, bytes);
        const ScopedText raw{reinterpret_cast<Ref>(color)};
        color->usesAlpha = alpha;
        reader.read_0043e370(color->pixels.data, bytes);
        *output = retain(raw.object);
        return output;
    } catch (const WONAPI::FileReaderException&) {
        return clear_image_result_0041c810(codec, nullptr, output);
    }
}

}

// Each table ends before the next class's RTTI pointer.
NativeMethod const bmp_decoder_vtable_004a8e20[]{
    reinterpret_cast<NativeMethod>(decode_bmp_display_00434d70),
    reinterpret_cast<NativeMethod>(decode_bmp_raw_004237a0),
    reinterpret_cast<NativeMethod>(delete_builtin_image_decoder_0041efc0),
    reinterpret_cast<NativeMethod>(clear_image_result_0041c810),
};
NativeMethod const wim_decoder_vtable_004a8e0c[]{
    reinterpret_cast<NativeMethod>(decode_image_base_00426130),
    reinterpret_cast<NativeMethod>(decode_wim_raw_0042a750),
    reinterpret_cast<NativeMethod>(delete_builtin_image_decoder_0041efc0),
    reinterpret_cast<NativeMethod>(clear_image_result_0041c810),
};
static_assert(std::size(bmp_decoder_vtable_004a8e20) == 4 && std::size(wim_decoder_vtable_004a8e0c) == 4);

namespace {

NativeMethod const raw_color_vtable_004a8d68[]{
    reinterpret_cast<NativeMethod>(delete_raw_pixels),
    reinterpret_cast<NativeMethod>(blit_raw_image_0041cba0),
    reinterpret_cast<NativeMethod>(clear_image_result_0041c810),
    reinterpret_cast<NativeMethod>(realize_raw_color_0041cd60),
};
NativeMethod const raw_mask_vtable_004a8d90[]{
    reinterpret_cast<NativeMethod>(delete_raw_pixels),
    reinterpret_cast<NativeMethod>(blit_raw_image_0041cba0),
    reinterpret_cast<NativeMethod>(clear_image_result_0041c810),
    reinterpret_cast<NativeMethod>(realize_raw_mask_004369d0),
};

NativeMethod const native_image_vtable_004a91a4[]{
    reinterpret_cast<NativeMethod>(delete_native_image_00435ed0),
    reinterpret_cast<NativeMethod>(blit_native_image_00436040),
    reinterpret_cast<NativeMethod>(copy_native_image_00436430),
    reinterpret_cast<NativeMethod>(make_image_graphics_00435fe0),
    reinterpret_cast<NativeMethod>(make_image_cursor_00436530),
    reinterpret_cast<NativeMethod>(read_native_image_00436150),
};

static_assert(sizeof(native_image_vtable_004a91a4) == 0x18);

// 004A7564 ImageFilter and 004A7558 TransparentImageFilter are two-slot tables.
struct TransparentImageFilter {
    NativeMethod const* table;
    LONG references;
    DWORD color, corner;
    BYTE sampleCorner;
};
static_assert(sizeof(TransparentImageFilter) == 0x14 &&
              offsetof(TransparentImageFilter, references) == 4 &&
              offsetof(TransparentImageFilter, color) == 8 &&
              offsetof(TransparentImageFilter, corner) == 0xc &&
              offsetof(TransparentImageFilter, sampleCorner) == 0x10);

void* __fastcall delete_image_filter_00401f20(TransparentImageFilter* filter, void*, unsigned flags) {
    filter->table = ref_base_vtable_004a7548; // 004044B0
    if (flags & 1u) crt_free_0048f17d(filter);
    return filter;
}

Ref* __fastcall pass_image_filter_00403ba0(TransparentImageFilter*, void*, Ref* output, Ref raw) {
    *output = retain(raw);
    return output;
}

Ref* __fastcall apply_transparent_image_filter_00426d60(TransparentImageFilter* filter, void*,
                                                       Ref* output, Ref raw) {
    auto& pixels = *reinterpret_cast<RawPixels*>(raw);
    if (!pixels.format) return pass_image_filter_00403ba0(filter, nullptr, output, raw);
    const bool sampleCorner = filter->sampleCorner != 0;
    unsigned x = 0, y = 0;
    if (sampleCorner) {
        if (!(pixels.width && pixels.height)) return pass_image_filter_00403ba0(filter, nullptr, output, raw);
        const DWORD corner = filter->corner;
        if (corner == 1 || corner == 3) x = pixels.width - 1u;
        if (corner == 2 || corner == 3) y = pixels.height - 1u;
    }
    if (pixels.format == 1) {
        if (sampleCorner) {
            // 0041D0F0 reads an indexed pixel using the aligned byte pitch.
            field<DWORD, 0x2c>(raw) = pixels.data[y * field<DWORD, 0x24>(raw) + x];
        } else {
            auto* const palette = field<void*, 0x28>(raw);
            const auto count = field<LONG, 0xc>(palette);
            if (count > 0) {
                const auto* const entries = field<DWORD*, 8>(palette);
                for (LONG i = 0; i < count; ++i) {
                    if (entries[i] == filter->color) {
                        field<DWORD, 0x2c>(raw) = static_cast<DWORD>(i);
                        break;
                    }
                }
            }
        }
    } else if (pixels.format == 2) {
        // 0041CD10 reads a full color word, including its existing alpha bits.
        const DWORD color = sampleCorner ? reinterpret_cast<const DWORD*>(pixels.data)[y * pixels.width + x]
                                        : filter->color;
        reinterpret_cast<RawColorImage*>(raw)->usesAlpha = 1;
        const unsigned rowBytes = pixels.width * sizeof(DWORD);
        pixels.cursor = pixels.data;
        auto rowEnd = reinterpret_cast<std::uintptr_t>(pixels.data) + rowBytes; // 0041CD30
        pixels.rowEnd = reinterpret_cast<BYTE*>(rowEnd);
        const auto end = reinterpret_cast<std::uintptr_t>(pixels.end);
        while (rowEnd <= end) {
            while (reinterpret_cast<std::uintptr_t>(pixels.cursor) < rowEnd) {
                auto& pixel = *reinterpret_cast<DWORD*>(pixels.cursor);
                pixel = pixel == color ? 0 : pixel | 0xff000000u;
                pixels.cursor += sizeof(DWORD);
            }
            pixels.cursor = pixels.rowEnd;
            rowEnd += rowBytes;
            pixels.rowEnd = reinterpret_cast<BYTE*>(rowEnd);
        }
    }
    return pass_image_filter_00403ba0(filter, nullptr, output, raw);
}

NativeMethod const image_filter_vtable_004a7564[]{
    reinterpret_cast<NativeMethod>(delete_image_filter_00401f20),
    reinterpret_cast<NativeMethod>(pass_image_filter_00403ba0),
};
NativeMethod const transparent_image_filter_vtable_004a7558[]{
    reinterpret_cast<NativeMethod>(delete_image_filter_00401f20),
    reinterpret_cast<NativeMethod>(apply_transparent_image_filter_00426d60),
};

TransparentImageFilter* __fastcall construct_image_filter_00403b90(TransparentImageFilter* filter, void*) {
    filter->references = 0;
    filter->table = image_filter_vtable_004a7564;
    return filter;
}

// 0042E980 falls through only for null. Unlike 0042EB60, it has no fallback image ID.
Ref* lookup_resource_image_0042e980(ResourceReader& reader, Ref* output, DWORD id) {
    using Lookup = Ref* (__thiscall*)(ResourceCollection*, Ref*, DWORD);
    auto* const custom = &reader.customResources;
    Ref first;
    method<Lookup, 0xc>(custom)(custom, &first, id);
    ScopedText image{first};
    for (auto* collection : {&reader.languageResources, &reader.builtInResources}) {
        if (image.object) break;
        Ref next;
        const auto* const found = method<Lookup, 0xc>(collection)(collection, &next, id);
        const ScopedText candidate{next};
        assign_reference(image.object, *found);
    }
    *output = retain(image.object);
    return output;
}

Ref* get_resource_image_0042f1f0(ResourceReader& reader, Ref* output, DWORD id) {
    return lookup_resource_image_0042e980(reader, output, id);
}

void __fastcall set_window_icon_0041e270(Window* window, void*, Ref icon) {
    assign_reference(field<Ref, 0x9c>(window), icon);
    if (field<DWORD, 8>(window) == 0) method<Method, 0x14>(window)(window);
}

// 00403980 installs an icon from the WON resource collection, not a menu.
void install_window_icon_00403980() {
    Ref resource;
    get_resource_image_0042f1f0(context_004345e0()->reader, &resource, 11);
    ScopedText image{resource};
    if (!image.object) return;

    auto* storage = cpp_allocate_0048c65e(sizeof(TransparentImageFilter));
    auto* filter = storage ? construct_image_filter_00403b90(::new (storage) TransparentImageFilter, nullptr)
                           : nullptr;
    if (filter) {
        filter->table = transparent_image_filter_vtable_004a7558;
        filter->sampleCorner = 1;
        filter->corner = 0;
    }
    const ScopedText filterOwner{reinterpret_cast<Ref>(retain(filter))};
    {
        // Read the display from 004C88F4 before the image calls.
        auto* const display = field<ImageDisplay*, 0x28>(window_004c88f4);
        Ref raw;
        const auto* const read = method<DecodeRawImage, 0x14>(image.object)(image.object, &raw);
        const ScopedText rawOwner{raw};
        using Apply = Ref* (__thiscall*)(TransparentImageFilter*, Ref*, Ref);
        auto* const activeFilter = reinterpret_cast<TransparentImageFilter*>(filterOwner.object);
        Ref filtered;
        const auto* const applied = method<Apply, 4>(activeFilter)(activeFilter, &filtered, *read);
        const ScopedText filteredOwner{filtered};
        Ref realized;
        const auto* const native = method<DecodeImage, 0xc>(*applied)(*applied, &realized, display);
        const ScopedText realizedOwner{realized};
        assign_reference(image.object, *native); // 00443370
    }

    Ref icon;
    using MakeIcon = Ref* (__thiscall*)(void*, Ref*);
    method<MakeIcon, 0x10>(image.object)(image.object, &icon); // 00436530: MSNativeIcon
    const ScopedText iconOwner{icon};
    set_window_icon_0041e270(window_004c88f4, nullptr, icon);
    assign_reference(field<Ref, 0x6c>(app_004c88f8), icon);
}

// 0041B170 / 0041B120 / 0041C7E0.
void blit_image_to_graphics(void* target, Ref source, DWORD x = 0, DWORD y = 0) {
    method<ImageBlit, 4>(source)(source, field<ImageDisplay*, 4>(target),
                                static_cast<LONG>(x + field<DWORD, 8>(target)),
                                static_cast<LONG>(y + field<DWORD, 0xc>(target)), 0, 0,
                                field<WORD, 8>(source), field<WORD, 0xa>(source));
}

} // namespace

// The three RawImage tables share the Image base at offset zero.
Ref __cdecl cast_raw_image_via_0048ce19(Ref image) {
    if (!image) return nullptr;
    const auto* const table = field<const NativeMethod*, 0>(image);
    return table == raw_color_vtable_004a8d68 || table == raw_indexed_vtable_004a8d7c ||
           table == raw_mask_vtable_004a8d90 ? image : nullptr;
}

// 004A91E4 + 14: notify the MSWindow of its new small icon.
void __fastcall notify_ms_window_icon_00437480(Window* window, void*) {
    const auto icon = field<Ref, 0x9c>(window);
    const auto handle = icon ? field<HICON, 0xc>(icon) : nullptr;
    SendMessageA(field<HWND, 0xc4>(window), WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(handle));
}

// 004352E0 / 00435EF0.
Ref* __fastcall make_native_image_004352e0(void* display, void*, Ref* output,
                                           LONG width, LONG height) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(NativeImage));
    auto* const image = storage ? ::new (storage) NativeImage : nullptr;
    if (image) {
        auto* const context = static_cast<ImageDisplay*>(display);
        construct_image_base_0041c9f0(image, context);
        image->table = native_image_vtable_004a91a4;
        const auto bitmap = CreateCompatibleBitmap(context->dc, width, height);
        finish_native_bitmap(image, context, bitmap, nullptr);
    }
    *output = reinterpret_cast<Ref>(retain(image));
    return output;
}

namespace {

using WindowFlag = void (__thiscall*)(void*, DWORD);

// 0041E3A0 stores the low byte but passes the original word to slot +1C.
void __fastcall set_window_cursor_visibility_0041e3a0(void* window, void*, DWORD visible) {
    const auto show = method<WindowFlag, 0x1c>(window);
    field<BYTE, 0x24>(window) = static_cast<BYTE>(visible);
    show(window, visible);
}

// 0041E0E0, 0041DDD0, 0041CB70 and 0041B170/0041C7E0.
void apply_pending_window_resize_0041e0e0(Window* window, DWORD tick) {
    if (!field<BYTE, 0x58>(window) ||
        tick - field<DWORD, 0x68>(window) <= field<DWORD, 0x64>(window) ||
        field<LONG, 0x6c>(window) > 0) return;

    ScopedText surface{nullptr};
    make_native_image_004352e0(field<void*, 0x28>(window), nullptr, &surface.object,
                               field<LONG, 0x5c>(window), field<LONG, 0x60>(window));
    auto* const target = image_graphics_0041cb70(surface.object);
    auto& currentSurface = field<Ref, 0xc>(window);
    blit_image_to_graphics(target, currentSurface);
    assign_reference(currentSurface, surface.object);

    set_view_extent_004057f0(field<Ref, 0xa8>(window), field<LONG, 0x5c>(window),
                            field<LONG, 0x60>(window), true);
    auto* const root = field<Ref, 0xa8>(window);
    method<Method, 0x60>(root)(root);
    field<BYTE, 0x58>(window) = 0;
    field<DWORD, 0x68>(window) = GetTickCount();
}

// 0041E500.
void reset_window_pointer_0041e500(Window* window) {
    set_window_cursor_visibility_0041e3a0(window, nullptr, 1);
    auto* const root = field<Ref, 0xa8>(window);
    field<BYTE, 0x1f>(window) = 0;
    field<DWORD, 0x10>(window) = field<DWORD, 0x18>(root) + field<DWORD, 0x10>(root) + 1u;
    const auto y = field<DWORD, 0x1c>(root) + field<DWORD, 0x14>(root) + 1u;
    field<BYTE, 0x1e>(window) = 0;
    field<BYTE, 0x1d>(window) = 0;
    field<BYTE, 0x1c>(window) = 0;
    field<DWORD, 0x14>(window) = y;
    method<Method, 0x24>(root)(root);
    field<Ref, 0x20>(window) = nullptr;
}

// 0041E770; the tables at 0041E814 and 0041E828 dispatch just four event types.
void handle_window_input_0041e770(Window* window, WONAPI::InputEvent* event) {
    switch (event->type) {
    case 1: {
        const auto width = field<LONG, 0x18>(event);
        if (width == -1) return;
        const auto height = field<LONG, 0x1c>(event);
        if (height == -1) return;
        auto* const root = field<Ref, 0xa8>(window);
        if (width == field<LONG, 0x18>(root) && height == field<LONG, 0x1c>(root)) return;
        field<BYTE, 0x58>(window) = 1;
        field<LONG, 0x5c>(window) = width;
        field<LONG, 0x60>(window) = height;
        apply_pending_window_resize_0041e0e0(window, GetTickCount());
        return;
    }
    case 11: {
        auto* const root = field<Ref, 0xa8>(window);
        method<Method, 0x44>(root)(root);
        return;
    }
    case 12: {
        auto* const root = field<Ref, 0xa8>(window);
        method<Method, 0x48>(root)(root);
        return;
    }
    case 13: {
        const auto buttonDown = field<BYTE, 0x1c>(window);
        field<BYTE, 0x1f>(window) = 0;
        if (!buttonDown) reset_window_pointer_0041e500(window);
        return;
    }
    }
}

} // namespace

Ref __cdecl cast_container_via_0048ce19(Ref component);

namespace {

DWORD& event_word(Ref event, unsigned offset) {
    return *reinterpret_cast<DWORD*>(reinterpret_cast<BYTE*>(event) + offset);
}

using PointerPosition = void (__thiscall*)(void*, DWORD, DWORD);
using PointerButton = void (__thiscall*)(void*, DWORD, DWORD, DWORD);

// 0041E3B0 skips unchanged cursors unless the window forces a refresh.
void refresh_window_cursor_0041e3b0(Ref window, bool force) {
    auto* cursor = field<Ref, 0x84>(field<Ref, 0xa8>(window));
    if (!force && cursor == field<Ref, 0x20>(window)) return;
    field<Ref, 0x20>(window) = cursor;
    if (!cursor) cursor = guarded_reference_004c8958;
    const bool visible = field<BYTE, 8>(cursor) != 0;
    set_window_cursor_visibility_0041e3a0(window, nullptr, visible);
    if (visible) method<void (__thiscall*)(void*, Ref), 0x18>(window)(window, cursor);
}

Ref* __fastcall clear_window_font_result_0041d6d0(Window*, void*, Ref* output, const FontDescription*) {
    *output = nullptr;
    return output;
}

BYTE __fastcall refresh_active_window_0041e840(Window* window, void*) {
    if (window->state) return 0;
    refresh_window_cursor_0041e3b0(reinterpret_cast<Ref>(window), false);
    return 1;
}

void __fastcall tick_window_0041e860(Window* window, void*, DWORD elapsed) {
    if (window->buttonState[3] && window->tick44 &&
        !window->buttonState[0] && !window->buttonState[1] && !window->buttonState[2]) {
        const DWORD pointerElapsed = GetTickCount() - window->tick44;
        if (pointerElapsed >= 100) {
            auto* const root = window->root;
            method<void (__thiscall*)(Ref, DWORD), 0x3c>(root)(root, pointerElapsed);
        }
    }
    apply_pending_window_resize_0041e0e0(window, GetTickCount());
    auto* const root = window->root;
    if (field<BYTE, 0x29>(root)) {
        method<DWORD (__thiscall*)(Ref, Ref), 0x40>(root)(
            root, reinterpret_cast<Ref>(static_cast<std::uintptr_t>(elapsed)));
    }
}

void __fastcall window_ignore_one_004233f0(Window*, void*, DWORD) {}

void __fastcall close_window_base_0041ded0(Window* window, void*) {
    set_window_cursor_visibility_0041e3a0(window, nullptr, 1);
    auto* const parent = window->parent;
    window->state = 2;
    window->flagA4 = 0;
    if (!parent) return;

    // The parent index borrows children. Erasing a key does not release the window.
    auto& children = parent->children;
    const auto key = reinterpret_cast<Ref>(window);
    auto* first = manager_window_bound<false>(children, key);
    auto* const last = manager_window_bound<true>(children, key);
    if (children.count && first == children.header->left && last == children.header) {
        clear_window_index(children);
        return;
    }
    while (first != last) {
        auto* const removed = first;
        first = unlink_index_node(children, removed);
        crt_free_0048f17d(removed);
        --children.count;
    }
}

void __fastcall open_window_base_0041de20(Window* window, void*, const RECT* bounds) {
    if (!window->icon) assign_reference(window->icon, window->manager->resource6c);
    window->state = 0;
    const auto self = reinterpret_cast<Ref>(window);
    if (auto* const parent = window->parent) {
        insert_index_entry(parent->children, self, pointer_key_less,
                           [](WindowViewNode& node, Ref child) { node.key = child; });
    }
    set_view_extent_004057f0(window->root, bounds->right, bounds->bottom, true);
    auto* const manager = window->manager;
    method<BYTE (__thiscall*)(WindowManager*, Ref), 8>(manager)(manager, self);
}

void __fastcall window_ignore_bounds_0041e340(Window*, void*, LONG, LONG, LONG, LONG) {}

void __fastcall set_window_pointer_flag_0041e360(Window* window, void*, DWORD flag) {
    window->flagA4 = static_cast<BYTE>(flag);
    if (!window->flagA4 && (window->buttonState[3] || window->buttonState[0])) {
        reset_window_pointer_0041e500(window);
    }
    method<WindowFlag, 0x20>(window)(window, flag);
}

void __fastcall post_window_event_0041e4d0(Window* window, void*, WONAPI::WindowEventBase* event) {
    event->window = reinterpret_cast<Ref>(window);
    enqueue_window_event_00420470(window->manager, nullptr, event);
}

// 004043F0 constructs these type-zero UserEvents directly. The manager's default
// 00420B3F dispatch calls the second slot instead of inspecting their payload.
using WorkerCallback = void (__cdecl*)(void*);
struct WorkerCallbackEvent {
    NativeMethod const* table;
    LONG references;
    DWORD type;
    Ref window;
    WorkerCallback callback;
    void* argument;
};
static_assert(sizeof(WorkerCallbackEvent) == 0x18 && offsetof(WorkerCallbackEvent, callback) == 0x10 &&
              offsetof(WorkerCallbackEvent, argument) == 0x14);

void __fastcall invoke_worker_callback_004044a0(WorkerCallbackEvent* event) {
    event->callback(event->argument);
}

// 004A7620: 00401F20 has the same RefCount reset and free as 00401F00.
NativeMethod const worker_callback_event_vtable_004a7620[]{
    reinterpret_cast<NativeMethod>(delete_ref_base_00401f00),
    reinterpret_cast<NativeMethod>(invoke_worker_callback_004044a0),
};

void enqueue_worker_callback_004043f0(WorkerCallback callback) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(WorkerCallbackEvent));
    auto* const event = storage ? ::new (storage) WorkerCallbackEvent{
        worker_callback_event_vtable_004a7620, 0, 0, nullptr, callback, nullptr} : nullptr;
    auto* const window = window_004c88f4;
    using Post = void (__thiscall*)(Window*, WONAPI::WindowEventBase*);
    method<Post, 0x40>(window)(window, reinterpret_cast<WONAPI::WindowEventBase*>(event));
}

void __cdecl signal_worker_callback_004044c0(void*) {
    if (auto* const worker = worker_004c8918) {
        method<BOOL (__thiscall*)(void*), 0x14>(worker)(worker);
    }
}

void __cdecl pump_transport_callback_004044d0(void*) {
    if (auto* const transport = update_transport_004c8910) {
        pump_transport_core_00438e10(transport, nullptr, 0, 0);
    }
}

// 00438E90 forwards to 0043D030 with the transport's +4 queue subobject.
bool wait_for_transport_work_00438e90(UpdateTransport* transport, DWORD timeout) {
    auto* const queue = &field<std::byte, 4>(transport);
    auto& lock = field<CRITICAL_SECTION, 4>(queue);
    EnterCriticalSection(&lock);
    const bool pending = field<DWORD, 0x2c>(queue) != 0;
    LeaveCriticalSection(&lock);
    return pending || WaitForSingleObjectEx(field<HANDLE, 0x20>(queue), timeout, TRUE) == WAIT_OBJECT_0;
}

void __fastcall pump_primary_worker_004043f0(void* worker) {
    do {
        if (wait_for_transport_work_00438e90(update_transport_004c8910, 20)) {
            enqueue_worker_callback_004043f0(pump_transport_callback_004044d0);
            enqueue_worker_callback_004043f0(signal_worker_callback_004044c0);
            WaitForSingleObjectEx(field<HANDLE, 0xc>(worker), INFINITE, TRUE);
        }
    } while (!field<volatile BYTE, 4>(worker));
}

// 004400A0 rechecks +05 in 00440090 before calling virtual +08.
void join_worker_if_other_thread_004400a0(void* worker) {
    using IsCurrent = BYTE (__thiscall*)(void*);
    if (!field<volatile BYTE, 5>(worker)) return;
    const bool isCurrent = field<volatile BYTE, 5>(worker) && method<IsCurrent, 8>(worker)(worker);
    if (!isCurrent) method<DWORD (__thiscall*)(void*), 4>(worker)(worker);
}

// 00440050 signals first. The transport stops all three threads before joining.
void stop_worker_00440050(void* worker, bool wait) {
    auto& stopped = field<volatile BYTE, 4>(worker);
    if (stopped) return;
    stopped = 1;
    method<BOOL (__thiscall*)(void*), 0x14>(worker)(worker);
    if (wait) join_worker_if_other_thread_004400a0(worker);
}

void* __fastcall delete_primary_worker_004044f0(void* worker, void*, unsigned flags) {
    {
        field<NativeMethod const*, 0>(worker) = worker_primary_vtable_004a7570;
        UpdaterCleanup base{[&] { destroy_worker_base_00440010(worker); }};
        stop_worker_00440050(worker, true);
    }
    if (flags & 1u) crt_free_0048f17d(worker);
    return worker;
}

// 0041E5A0 records one double-click pair per button.
void press_window_button_0041e5a0(Ref window, Ref event) {
    const auto button = field<DWORD, 0x1c>(event);
    auto* bytes = reinterpret_cast<BYTE*>(window);
    bytes[0x1c + button] = 1;
    const auto type = field<DWORD, 8>(event);
    bool doubleClick = type == 4;
    if (type == 5) {
        if (!field<BYTE, 0x3b>(window)) {
            field<DWORD, 0x2c>(window) = field<DWORD, 0x30>(window) = field<DWORD, 0x34>(window) = 0;
            field<BYTE, 0x3b>(window) = 1;
            field<DWORD, 0x3c>(window) = field<DWORD, 0x10>(event);
            field<DWORD, 0x40>(window) = field<DWORD, 0x14>(event);
        }
        auto now = GetTickCount();
        if (!now) now = 1;
        auto& last = reinterpret_cast<DWORD*>(bytes + 0x2c)[button];
        doubleClick = last && now - last < 250;
        last = doubleClick ? 0 : now;
    }
    bytes[0x38 + button] = doubleClick;
    auto* const root = field<Ref, 0xa8>(window);
    method<PointerButton, 0x28>(root)(root, field<DWORD, 0x10>(window), field<DWORD, 0x14>(window), button);
}

// 0041E640 records pointer state before sending the event to the root view.
void deliver_window_pointer_0041e640(Ref window, Ref event) {
    field<DWORD, 0x10>(window) = field<DWORD, 0x10>(event);
    field<DWORD, 0x14>(window) = field<DWORD, 0x14>(event);
    field<DWORD, 0x18>(window) = field<DWORD, 0x18>(event);
    if (!field<BYTE, 0x1f>(window) && !field<BYTE, 0x1c>(window)) {
        field<BYTE, 0x1f>(window) = 1;
        auto* const root = field<Ref, 0xa8>(window);
        method<PointerPosition, 0x20>(root)(root, field<DWORD, 0x10>(window), field<DWORD, 0x14>(window));
        refresh_window_cursor_0041e3b0(window, true);
    }

    switch (field<DWORD, 8>(event)) {
    case 2: {
        field<DWORD, 0x44>(window) = GetTickCount();
        const auto x = field<DWORD, 0x10>(window);
        const auto y = field<DWORD, 0x14>(window);
        if ((field<BYTE, 0x3b>(window) && x != field<DWORD, 0x3c>(window)) ||
            y != field<DWORD, 0x40>(window)) field<BYTE, 0x3b>(window) = 0;
        auto* const root = field<Ref, 0xa8>(window);
        const auto move = field<BYTE, 0x1c>(window) ? method<PointerPosition, 0x34>(root)
                                                   : method<PointerPosition, 0x30>(root);
        move(root, x, y);
        break;
    }
    case 3: case 4: case 5:
        press_window_button_0041e5a0(window, event);
        break;
    case 6: {
        field<DWORD, 0x44>(window) = 0;
        const auto button = field<DWORD, 0x1c>(event);
        reinterpret_cast<BYTE*>(window)[0x1c + button] = 0;
        if (!button && !field<BYTE, 0x1f>(window)) {
            reset_window_pointer_0041e500(reinterpret_cast<Window*>(window));
        } else {
            auto* const root = field<Ref, 0xa8>(window);
            method<PointerButton, 0x2c>(root)(
                root, field<DWORD, 0x10>(window), field<DWORD, 0x14>(window), button);
        }
        break;
    }
    case 7: {
        auto* const root = field<Ref, 0xa8>(window);
        method<PointerButton, 0x38>(root)(
            root, field<DWORD, 0x1c>(event), field<DWORD, 0x10>(window), field<DWORD, 0x14>(window));
        break;
    }
    }
}

// 0041E550 sends the key or character to the root view.
void deliver_window_key_0041e550(Ref window, Ref event) {
    field<DWORD, 0x18>(window) = field<DWORD, 0x14>(event);
    auto* const root = field<Ref, 0xa8>(window);
    const auto key = field<DWORD, 0x10>(event);
    switch (field<DWORD, 8>(event)) {
    case 8: method<WindowFlag, 0x50>(root)(root, key); break;
    case 9: method<WindowFlag, 0x54>(root)(root, key); break;
    case 10: method<WindowFlag, 0x4c>(root)(root, key); break;
    }
}

// 00420C10 borrows the first queued event under the manager lock.
Ref peek_window_event_00420c10(WindowManager& manager) {
    EnterCriticalSection(&manager.lock);
    auto* const event = manager.events.count ? manager.events.head->next->event : nullptr;
    LeaveCriticalSection(&manager.lock);
    return event;
}

struct WindowBox { DWORD x, y, width, height; };
using ReadBox = void (__thiscall*)(void*, WindowBox*, DWORD);

void rebase_pointer_event(Ref event, Ref window, DWORD dx, DWORD dy) {
    field<Ref, 0xc>(event) = window;
    field<DWORD, 0x10>(event) -= dx;
    field<DWORD, 0x14>(event) -= dy;
}

// 00420580 retargets a pointer event only when a modal view captures it.
void route_modal_pointer_00420580(WindowManager& manager, Ref event) {
    if (!manager.flag8b || !manager.flag90) return;
    auto* const source = field<Ref, 0xc>(event);
    WindowBox original{};
    method<ReadBox, 0x30>(source)(source, &original, 1);
    auto* capture = static_cast<Ref>(manager.cursorToken);
    if (capture && field<BYTE, 0x1c>(capture)) {
        WindowBox box{};
        method<ReadBox, 0x30>(capture)(capture, &box, 1);
        rebase_pointer_event(event, static_cast<Ref>(manager.cursorToken), box.x - original.x, box.y - original.y);
        return;
    }
    for (auto* entry = manager.viewStack.head->previous; ; entry = entry->previous) {
        WindowBox box{};
        auto* const target = resolve_view_context_00406190(entry->view, nullptr);
        method<ReadBox, 0x30>(target)(target, &box, 1);
        box.x -= original.x;
        box.y -= original.y;
        const auto x = field<LONG, 0x10>(event), y = field<LONG, 0x14>(event);
        if (x >= static_cast<LONG>(box.x) && x < static_cast<LONG>(box.x + box.width) &&
            y >= static_cast<LONG>(box.y) && y < static_cast<LONG>(box.y + box.height)) {
            rebase_pointer_event(event, target, box.x, box.y);
            return;
        }
        if (entry == manager.viewStack.head->next) return;
    }
}

bool pointer_hits_active_view(const WindowManager& manager, Ref event) {
    auto x = field<DWORD, 0x10>(event), y = field<DWORD, 0x14>(event);
    auto* container = field<Ref, 0xa8>(field<Ref, 0xc>(event));
    do {
        x -= field<DWORD, 0x10>(container);
        y -= field<DWORD, 0x14>(container);
        auto* const hit = method<Ref (__thiscall*)(void*, DWORD, DWORD), 0x94>(container)(container, x, y);
        if (!hit) return false;
        auto* const active = manager.retainedView;
        if (hit == active || (field<DWORD, 0x20>(hit) & 0x10000u)) return true;
        if (!active) return false;
        container = cast_container_via_0048ce19(hit);
    } while (container);
    return false;
}

// 004206B0 may dismiss the active view before the button reaches the window.
bool dismiss_on_pointer_press_004206b0(WindowManager& manager, Ref event) {
    route_modal_pointer_00420580(manager, event);
    const auto button = field<DWORD, 0x1c>(event);
    if (!button) manager.cursorToken = field<Ref, 0xc>(event);
    if ((manager.inputFlags & (1u << (button & 31u))) && !pointer_hits_active_view(manager, event)) {
        const bool consumed = (manager.inputFlags & 0x800) != 0;
        remove_window_view_00420190(&manager, nullptr, nullptr);
        if (consumed) return true;
    }
    if (field<BYTE, 0x74>(field<Ref, 0xc>(event))) {
        method<WindowNotice, 0x34>(manager.hoverWindow)(manager.hoverWindow);
    }
    return false;
}

void deliver_window_lifecycle(Ref event) {
    handle_window_input_0041e770(reinterpret_cast<Window*>(field<Ref, 0xc>(event)),
                              reinterpret_cast<WONAPI::InputEvent*>(event));
}

} // namespace

// 00420790 dispatches event types 1 through 14 and coalesces a queued move or resize.
void __fastcall dispatch_window_event_00420790(WindowManager* manager, void*, Ref event) {
    const auto type = field<DWORD, 8>(event);
    switch (type) {
    case 1: {
        if (field<Ref, 0xc>(event) == manager->hoverWindow) {
            remove_window_view_00420190(manager, nullptr, nullptr);
        } else if (auto* next = peek_window_event_00420c10(*manager);
                   next && field<DWORD, 8>(next) == type && field<Ref, 0xc>(next) == field<Ref, 0xc>(event)) {
            for (unsigned offset = 0x10; offset <= 0x1c; offset += sizeof(DWORD)) {
                if (event_word(next, offset) == 0xffffffffu) event_word(next, offset) = event_word(event, offset);
            }
            return;
        }
        deliver_window_lifecycle(event);
        break;
    }
    case 2:
        if (auto* next = peek_window_event_00420c10(*manager);
            next && field<DWORD, 8>(next) == type && field<Ref, 0xc>(next) == field<Ref, 0xc>(event)) return;
        route_modal_pointer_00420580(*manager, event);
        if (manager->flag8b && field<DWORD, 8>(event) == 2 && (manager->inputFlags & 8)) {
            remove_window_view_00420190(manager, nullptr, nullptr);
        }
        deliver_window_pointer_0041e640(field<Ref, 0xc>(event), event);
        break;
    case 3: case 4: case 5: {
        if (manager->flag8b && dismiss_on_pointer_press_004206b0(*manager, event)) return;
        if (!field<DWORD, 0x1c>(event) && (!manager->flag8b || !manager->flag90)) {
            auto* const window = field<Ref, 0xc>(event);
            method<WindowFlag, 0x3c>(window)(window, 1);
        }
        auto* const window = field<Ref, 0xc>(event);
        if (field<BYTE, 0x1f>(window)) deliver_window_pointer_0041e640(window, event);
        break;
    }
    case 6: case 7: {
        route_modal_pointer_00420580(*manager, event);
        if (!field<DWORD, 0x1c>(event)) {
            manager->cursorToken = nullptr;
            if (!manager->flag8b || !manager->flag90) {
                auto* const window = field<Ref, 0xc>(event);
                method<WindowFlag, 0x3c>(window)(window, 0);
            }
        }
        deliver_window_pointer_0041e640(field<Ref, 0xc>(event), event);
        break;
    }
    case 8: case 9: case 10:
        if (manager->flag8b) {
            const auto flags = manager->inputFlags;
            if (type == 8 && ((flags & 0x10) || ((flags & 0x20) && field<DWORD, 0x10>(event) == 0x1b))) {
                remove_window_view_00420190(manager, nullptr, nullptr);
                return;
            }
            if (flags & 0x80) {
                field<Ref, 0xc>(event) = resolve_view_context_00406190(manager->viewStack.head->previous->view, nullptr);
            }
        }
        deliver_window_key_0041e550(field<Ref, 0xc>(event), event);
        break;
    case 11:
        manager->cursorWindow = field<Ref, 0xc>(event);
        deliver_window_lifecycle(event);
        if (manager->modalWindow && manager->modalWindow != field<Ref, 0xc>(event)) {
            method<WindowNotice, 0x34>(manager->modalWindow)(manager->modalWindow);
        }
        break;
    case 12:
        manager->cursorWindow = nullptr;
        deliver_window_lifecycle(event);
        break;
    case 13:
        deliver_window_lifecycle(event);
        break;
    case 14: {
        auto* const target = field<Ref, 0xc>(event);
        if (manager->flag8b && (target == manager->hoverWindow || field<BYTE, 0x74>(target))) {
            remove_window_view_00420190(manager, nullptr, nullptr);
        }
        if (manager->cursorWindow == field<Ref, 0xc>(event)) manager->cursorWindow = nullptr;
        if (manager->cursorToken == field<Ref, 0xc>(event)) manager->cursorToken = nullptr;
        auto* const window = field<Ref, 0xc>(event);
        method<WindowNotice, 0x24>(window)(window);
        ScopedText callback{retain(field<Ref, 0x94>(field<Ref, 0xc>(event)))};
        if (callback.object) {
            field<Ref, 0xc>(callback.object) = field<Ref, 0xc>(event);
            method<WindowNotice, 4>(callback.object)(callback.object);
        }
        method<BYTE (__thiscall*)(void*, Ref), 0xc>(manager)(manager, field<Ref, 0xc>(event));
        break;
    }
    default:
        method<WindowNotice, 4>(event)(event);
        break;
    }
}

// 00405840. The layout owner sees both position and size after their hooks.
void set_view_frame_00405840(void* view, LONG x, LONG y, LONG width, LONG height, bool notify) {
    set_view_position_004057b0(view, x, y, false);
    set_view_extent_004057f0(view, width, height, false);
    if (notify) notify_view_layout(view);
}

namespace {
struct RootLayoutRule {
    const NativeMethod* methods;
    LONG references;
    DWORD flags;
    Ref target;
    RootView* owner;
    DWORD xOffset, yOffset, widthOffset, heightOffset;
};
static_assert(sizeof(RootLayoutRule) == 0x24 && offsetof(RootLayoutRule, target) == 0xc);

// 00423F70 applies rules in ascending flag order.
void __fastcall apply_root_layout_00423f70(RootLayoutRule* rule, void*, RootView*) {
    auto* const owner = rule->owner;
    auto* const target = rule->target;
    const bool parent = owner == field<RootView*, 8>(target);
    const DWORD left = parent ? 0 : field<DWORD, 0x10>(owner);
    const DWORD top = parent ? 0 : field<DWORD, 0x14>(owner);
    const DWORD ownerWidth = field<DWORD, 0x18>(owner);
    const DWORD ownerHeight = field<DWORD, 0x1c>(owner);
    const DWORD right = left + ownerWidth, bottom = top + ownerHeight;
    auto x = field<DWORD, 0x10>(target), y = field<DWORD, 0x14>(target);
    auto w = field<DWORD, 0x18>(target), h = field<DWORD, 0x1c>(target);
    const auto flags = rule->flags;
    if (flags & 0x00001u) w = ownerWidth + rule->widthOffset;
    if (flags & 0x00002u) h = ownerHeight + rule->heightOffset;
    if (flags & 0x00100u) y = top + rule->yOffset - h;
    if (flags & 0x00200u) y = bottom + rule->yOffset;
    if (flags & 0x00400u) x = right + rule->xOffset;
    if (flags & 0x00800u) x = left + rule->xOffset - w;
    if (flags & 0x01000u) x = left + rule->xOffset;
    if (flags & 0x02000u) x = right + rule->xOffset - w;
    if (flags & 0x04000u) y = top + rule->yOffset;
    if (flags & 0x08000u) y = bottom + rule->yOffset - h;
    if (flags & 0x10000u) w = right + rule->widthOffset - x;
    if (flags & 0x20000u) w = left + rule->widthOffset - x;
    if (flags & 0x40000u) h = top + rule->heightOffset - y;
    if (flags & 0x80000u) h = bottom + rule->heightOffset - y;
    set_view_frame_00405840(target, static_cast<LONG>(x), static_cast<LONG>(y),
                            static_cast<LONG>(w), static_cast<LONG>(h), false);
}

int __fastcall root_layout_matches_00406730(const RootLayoutRule* rule, void*, const void* view) {
    return rule->target == view || rule->owner == view;
}

const NativeMethod root_layout_methods_004a7814[]{
    reinterpret_cast<NativeMethod>(delete_ref_base_00401f00), // Same base reset as 00401F20.
    reinterpret_cast<NativeMethod>(apply_root_layout_00423f70),
    reinterpret_cast<NativeMethod>(root_layout_matches_00406730),
};

struct ViewLayout {
    const NativeMethod* methods;
    LONG references;
    LONG parentWidth, parentHeight;
    LONG x, y, width, height;
    LONG xScale, yScale, widthScale, heightScale;
};
static_assert(sizeof(ViewLayout) == 0x30 && offsetof(ViewLayout, xScale) == 0x20);

void* __fastcall delete_view_layout_00401f20(void* layout, void*, unsigned flags) {
    field<NativeMethod const*, 0>(layout) = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(layout);
    return layout;
}

void __fastcall capture_view_layout_00426fd0(ViewLayout* layout, void*, void* view) {
    if (auto* parent = field<void*, 8>(view)) {
        layout->parentWidth = field<LONG, 0x18>(parent);
        layout->parentHeight = field<LONG, 0x1c>(parent);
        layout->x = field<LONG, 0x10>(view);
        layout->y = field<LONG, 0x14>(view);
        layout->width = field<LONG, 0x18>(view);
        layout->height = field<LONG, 0x1c>(view);
    }
}

void __fastcall adjust_view_layout_00426f80(void*, void*, LONG*, LONG*, LONG*, LONG*) {}

LONG scale_layout_delta(LONG base, LONG current, LONG previous, LONG percent) {
    const DWORD delta = static_cast<DWORD>(current) - static_cast<DWORD>(previous);
    const auto adjustment = static_cast<LONG>(delta * static_cast<DWORD>(percent)) / 100;
    return static_cast<LONG>(static_cast<DWORD>(base) + static_cast<DWORD>(adjustment));
}

void __fastcall apply_view_layout_00427010(ViewLayout* layout, void*, void* view) {
    auto* const parent = field<void*, 8>(view);
    if (!parent) return;
    const auto width = field<LONG, 0x18>(parent), height = field<LONG, 0x1c>(parent);
    LONG x = scale_layout_delta(layout->x, width, layout->parentWidth, layout->xScale);
    LONG y = scale_layout_delta(layout->y, height, layout->parentHeight, layout->yScale);
    LONG w = scale_layout_delta(layout->width, width, layout->parentWidth, layout->widthScale);
    LONG h = scale_layout_delta(layout->height, height, layout->parentHeight, layout->heightScale);
    using Adjust = void (__thiscall*)(void*, LONG*, LONG*, LONG*, LONG*);
    method<Adjust, 8>(layout)(layout, &x, &y, &w, &h);
    set_view_frame_00405840(view, x, y, w, h, false);
}

const NativeMethod view_layout_methods_004a8f60[]{
    reinterpret_cast<NativeMethod>(delete_view_layout_00401f20),
    reinterpret_cast<NativeMethod>(capture_view_layout_00426fd0),
    reinterpret_cast<NativeMethod>(adjust_view_layout_00426f80),
    reinterpret_cast<NativeMethod>(apply_view_layout_00427010),
};

void replace_view_layout_00405bb0(void* view, ViewLayout* layout) {
    assign_reference(field<ViewLayout*, 0x2c>(view), layout);
    if (layout) method<LayoutNotice, 4>(layout)(layout, view);
}

// 00423EF0. Keep both sentinels and release each unlinked entry before freeing it.
void clear_root_layout_00423ef0(void* layout) {
    struct Entry { Entry* next; Entry* previous; Ref object; };
    const auto clear = [](Entry* head, DWORD& size) {
        auto* next = head->next;
        while (next != head) {
            auto* const entry = next;
            next = entry->next;
            entry->previous->next = next;
            next->previous = entry->previous;
            release(entry->object);
            crt_free_0048f17d(entry);
            --size;
        }
    };
    clear(field<Entry*, 0xc>(layout), field<DWORD, 0x10>(layout));
    clear(field<Entry*, 0x18>(layout), field<DWORD, 0x1c>(layout));
}

void destroy_window_view_list_00479890(UpdaterList<WindowViewEntry>& list) {
    clear_updater_list(list, [](WindowViewEntry& node) { release(node.view); });
    free_updater_list_head(list);
}

void destroy_root_layout_00406470(void* layout) {
    UpdaterCleanup base{[&] { delete_ref_base_00401f00(layout, nullptr, 0); }};
    UpdaterCleanup first{[&] {
        destroy_window_view_list_00479890(field<UpdaterList<WindowViewEntry>, 8>(layout));
    }};
    destroy_window_view_list_00479890(field<UpdaterList<WindowViewEntry>, 0x14>(layout));
}

void* __fastcall delete_root_layout_00406530(void* layout, void*, unsigned flags) {
    destroy_root_layout_00406470(layout);
    if (flags & 1u) crt_free_0048f17d(layout);
    return layout;
}

const NativeMethod root_embedded_layout_vtable_004a780c[]{
    reinterpret_cast<NativeMethod>(delete_root_layout_00406530),
};

void construct_root_layout(void* layout) {
    field<LONG, 4>(layout) = 0;
    field<NativeMethod const*, 0>(layout) = ref_base_vtable_004a7548;
    UpdaterCleanup base{[&] { delete_ref_base_00401f00(layout, nullptr, 0); }};
    auto& first = field<UpdaterList<WindowViewEntry>, 8>(layout);
    construct_updater_list(first, 0);
    UpdaterCleanup firstList{[&] { destroy_window_view_list_00479890(first); }};
    construct_updater_list(field<UpdaterList<WindowViewEntry>, 0x14>(layout), 0);
    field<NativeMethod const*, 0>(layout) = root_embedded_layout_vtable_004a780c;
    firstList.dismiss();
    base.dismiss();
}

struct ComponentSnapshot {
    Ref image;
    DWORD x, y;
    BYTE dirty, captured;
    Ref window;
    std::uint64_t sequence;
};
static_assert(sizeof(ComponentSnapshot) == 0x20 && offsetof(ComponentSnapshot, dirty) == 0xc &&
              offsetof(ComponentSnapshot, captured) == 0xd && offsetof(ComponentSnapshot, window) == 0x10 &&
              offsetof(ComponentSnapshot, sequence) == 0x18);

// 004B0278: if the snapshot window release throws, drop its image but not its storage.
void release_component_members(void* view) {
    UpdaterCleanup layout{[&] { release(field<Ref, 0x2c>(view)); }};
    UpdaterCleanup listener{[&] { release(field<Ref, 0x30>(view)); }};
    UpdaterCleanup cursor{[&] { release(field<Ref, 0x34>(view)); }};
    if (auto* const snapshot = field<ComponentSnapshot*, 0x38>(view)) {
        UpdaterCleanup first{[&] { release(snapshot->image); }};
        release(snapshot->window);
        first.dismiss();
        release(snapshot->image);
        crt_free_0048f17d(snapshot);
    }
}

void destroy_root_handler_base_004056c0(void* view) {
    field<NativeMethod const*, 0>(view) = root_handler_base_vtable_004a76c4;
    UpdaterCleanup base{[&] { delete_ref_base_00401f00(view, nullptr, 0); }};
    release_component_members(view);
}

void* __fastcall delete_component_004056a0(Ref view, void*, unsigned flags) {
    destroy_root_handler_base_004056c0(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

void set_view_flags_00405eb0(void* view, DWORD mask, bool enabled) {
    auto& flags = field<DWORD, 0x20>(view);
    if (enabled) flags |= mask;
    else flags &= ~mask;
}

} // namespace

// 00406210; construction states and unwind edges are in 004B0338.
RootView* construct_root_view_00406210(void* storage) {
    auto* const root = static_cast<RootView*>(storage);
    initialize_root_handler(static_cast<Ref>(storage));
    UpdaterCleanup base{[&] { destroy_root_handler_base_004056c0(root); }};

    // Native empty allocators copy an unspecified stack byte.
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(root);
    construct_updater_list(children, 0);
    UpdaterCleanup childList{[&] { destroy_window_view_list_00479890(children); }};

    auto& tree = field<WindowChildIndex, 0x50>(root);
    tree.allocator = tree.comparator = 0;
    construct_index_sentinels(tree); // 004187F0
    UpdaterCleanup treeHead{[&] { destroy_window_index<true>(tree); }}; // 004063A0

    auto* const layout = &field<std::byte, 0x64>(root);
    construct_root_layout(layout);
    UpdaterCleanup rootLayout{[&] { destroy_root_layout_00406470(layout); }};

    auto& context = field<Ref, 0x84>(root);
    context = nullptr;
    field<NativeMethod const*, 0>(root) = root_view_vtable_004a7758;
    field<Ref, 0x3c>(root) = nullptr;
    field<Ref, 0x40>(root) = nullptr;
    UpdaterCleanup contextRef{[&] { release(context); }};
    assign_reference(field<Ref, 0x34>(root), static_cast<Ref>(nullptr));
    assign_reference(context, static_cast<Ref>(nullptr));

    field<BYTE, 0x88>(root) = 0;
    field<BYTE, 0x89>(root) = app_startup_flag_004bf7d8;
    field<BYTE, 0x8c>(root) = 0;
    field<BYTE, 0x8a>(root) = 0;
    field<BYTE, 0x8d>(root) = 0;
    field<BYTE, 0x8b>(root) = 0;
    field<DWORD, 0x90>(root) = 0;
    set_view_flags_00405eb0(root, 8, true);

    contextRef.dismiss();
    rootLayout.dismiss();
    treeHead.dismiss();
    childList.dismiss();
    base.dismiss();
    return root;
}

namespace {

// 00406550 and 004B03E0. The Container's +50 keys own their references.
void destroy_container_00406550(RootView* container) {
    field<NativeMethod const*, 0>(container) = root_view_vtable_004a7758;
    UpdaterCleanup component{[&] { destroy_root_handler_base_004056c0(container); }};
    UpdaterCleanup children{[&] {
        destroy_window_view_list_00479890(field<UpdaterList<WindowViewEntry>, 0x44>(container));
    }};
    auto& tree = field<WindowChildIndex, 0x50>(container);
    UpdaterCleanup index{[&] { destroy_window_index<true>(tree); }};
    auto* const layout = &field<std::byte, 0x64>(container);
    UpdaterCleanup embeddedLayout{[&] { destroy_root_layout_00406470(layout); }};
    release(field<Ref, 0x84>(container));
}

struct RootContainerStorage {
    alignas(4) std::byte container[0x94];
    RECT savedBounds; // x, y, width, height
    DWORD wordA4;
    Window* window;
    Ref cursorView; // Borrowed from the Container's child list.
    DWORD dragX, dragY;
    BYTE draggingWindow, allowWindowDrag;
    Ref listener;
    WindowChildIndex pointers;
    RootDirtyIndex dirty;
};
static_assert(sizeof(RootContainerStorage) == 0xe8 &&
              offsetof(RootContainerStorage, savedBounds) == 0x94 &&
              offsetof(RootContainerStorage, wordA4) == 0xa4 &&
              offsetof(RootContainerStorage, window) == 0xa8 &&
              offsetof(RootContainerStorage, cursorView) == 0xac &&
              offsetof(RootContainerStorage, dragX) == 0xb0 &&
              offsetof(RootContainerStorage, dragY) == 0xb4 &&
              offsetof(RootContainerStorage, draggingWindow) == 0xb8 &&
              offsetof(RootContainerStorage, allowWindowDrag) == 0xb9 &&
              offsetof(RootContainerStorage, listener) == 0xbc &&
              offsetof(RootContainerStorage, pointers) == 0xc0 &&
              offsetof(RootContainerStorage, dirty) == 0xd4);

} // namespace

// 004B1298: an incomplete tree does not unwind its nil allocation.
Ref __fastcall construct_root_container_00411890(void* storage, void*, Window* window) {
    auto& root = *::new (storage) RootContainerStorage;
    auto* const base = construct_root_view_00406210(root.container);
    UpdaterCleanup container{[&] { destroy_container_00406550(base); }};
    root.savedBounds = {};
    root.listener = nullptr;
    UpdaterCleanup listener{[&] { release(root.listener); }};
    const auto allocatorByte = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(window));
    root.pointers.allocator = root.pointers.comparator = allocatorByte;
    construct_index_sentinels(root.pointers); // 00453290
    UpdaterCleanup pointers{[&] { destroy_window_index(root.pointers); }}; // 00411A40
    root.dirty.allocator = root.dirty.comparator = allocatorByte;
    construct_index_sentinels(root.dirty); // 00419B10
    UpdaterCleanup dirty{[&] { destroy_window_index(root.dirty); }}; // 00411B00

    field<NativeMethod const*, 0>(base) = root_container_vtable_004a879c;
    root.wordA4 = 0;
    root.window = window;
    root.cursorView = nullptr;
    assign_reference(field<Ref, 0x34>(base), guarded_reference_004c8958);
    set_view_flags_00405eb0(base, 8, true);
    root.allowWindowDrag = 1;
    root.dragY = root.dragX = 0;
    root.draggingWindow = 0;

    dirty.dismiss();
    pointers.dismiss();
    listener.dismiss();
    container.dismiss();
    return static_cast<Ref>(storage);
}

// 004B12D8: a throwing dirty entry still unwinds the other three members.
void __fastcall destroy_root_container_00411bd0(void* storage) {
    auto& root = *static_cast<RootContainerStorage*>(storage);
    UpdaterCleanup container{[&] {
        destroy_container_00406550(reinterpret_cast<RootView*>(root.container));
    }};
    DropIndexReference listener{root.listener};
    UpdaterCleanup pointers{[&] { destroy_window_index(root.pointers); }};
    destroy_window_index(root.dirty);
}

void* __fastcall delete_root_container_00411a20(void* storage, void*, unsigned flags) {
    destroy_root_container_00411bd0(storage);
    if (flags & 1u) crt_free_0048f17d(storage);
    return storage;
}

namespace {
// 00418CC0 compares the low sequence word as a signed key.
RootDirtyIndex::Node* insert_root_dirty_node(RootDirtyIndex& tree, DWORD key) {
    auto* parent = tree.header;
    auto* node = parent->parent;
    bool left = true;
    while (node != tree.nil) {
        parent = node;
        left = resource_key_less(key, node->key);
        node = parent->child(!left);
    }
    if (!tree.allowDuplicates && (!left || parent != tree.header->left)) {
        auto* const previous = left ? previous_resource_node(parent) : parent;
        if (!resource_key_less(previous->key, key)) return previous;
    }

    auto* const inserted = ::new (cpp_allocate_0048c65e(sizeof(RootDirtyIndex::Node))) RootDirtyIndex::Node;
    inserted->parent = parent;
    inserted->black = inserted->nil = 0;
    inserted->left = inserted->right = tree.nil;
    inserted->key = key;
    inserted->entry = {};
    ++tree.count;
    if (parent == tree.header) {
        tree.header->left = tree.header->parent = tree.header->right = inserted;
    } else {
        parent->child(!left) = inserted;
        auto*& end = tree.header->child(!left);
        if (end == parent) end = inserted;
    }
    tree.balance_insert(inserted);
    return inserted;
}

void clear_component_snapshot_00423400(ComponentSnapshot& snapshot) {
    snapshot.dirty = 0;
    snapshot.captured = 0;
}
} // namespace

// 00411D40 publishes a captured dirty image to the root's +D4 tree.
void __fastcall publish_component_snapshot_00411d40(WONAPI::RootContainer* root, void*,
                                                    ComponentSnapshot* snapshot) {
    if (!snapshot || !snapshot->captured || !snapshot->dirty) return;
    const auto x = snapshot->x;
    const auto y = snapshot->y;
    const auto key = static_cast<DWORD>(snapshot->sequence);
    ScopedText image{retain(snapshot->image)};
    auto* const node = insert_root_dirty_node(field<RootDirtyIndex, 0xd4>(root), key);
    node->entry.word10 = x;
    node->entry.word14 = y;
    assign_reference(node->entry.owner, image.object);
    release(std::exchange(image.object, nullptr));
    clear_component_snapshot_00423400(*snapshot);
}

namespace {

template<bool RetainView = true>
WindowViewEntry* link_view_entry(UpdaterList<WindowViewEntry>& list, WindowViewEntry* position, Ref view) {
    auto* const previous = position->previous;
    auto* const entry = ::new (cpp_allocate_0048c65e(sizeof(WindowViewEntry))) WindowViewEntry;
    entry->next = position;
    entry->previous = previous;
    position->previous = entry;
    previous->next = entry;
    entry->view = RetainView ? retain(view) : view;
    ++list.count;
    return entry;
}

// 00406DD0 / 00406E20: insert before the trailing views marked 0x1000.
WindowViewEntry* root_handler_insert_position(const UpdaterList<WindowViewEntry>& children) {
    auto* const head = children.head;
    if (!children.count) return head;
    for (auto* tail = head->previous;; tail = tail->previous) {
        if (!(field<DWORD, 0x20>(tail->view) & 0x1000u)) return tail->next;
        if (tail == head->next) return tail;
    }
}

// 004066D0 applies the rule before adding it to the root's layout list.
void __fastcall insert_root_handler_004066d0(RootView* root, void*, Ref view, DWORD flags,
                                            RootView* owner, DWORD x, DWORD y, DWORD width, DWORD height) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(RootLayoutRule));
    auto* const rule = storage ? ::new (storage) RootLayoutRule{root_layout_methods_004a7814, 0,
        flags, view, owner, x, y, width, height} : nullptr;
    apply_root_layout_00423f70(rule, nullptr, root);
    ScopedText temporary{retain(reinterpret_cast<Ref>(rule))};
    auto& layout = field<UpdaterList<WindowViewEntry>, 0x6c>(root);
    link_view_entry(layout, layout.head, temporary.object);
}

void clear_root_children_00407190(RootView* root) {
    field<BYTE, 0x8d>(root) = 1;
    while (field<DWORD, 0x4c>(root)) {
        auto* const node = field<void*, 0>(field<void*, 0x48>(root));
        method<LayoutNotice, 0xa8>(root)(root, field<void*, 8>(node));
    }
    clear_root_layout_00423ef0(&field<std::byte, 0x64>(root));
    field<BYTE, 0x8d>(root) = 0;
    method<LayoutNotice, 0x74>(root)(root, nullptr);
}

void __fastcall select_root_handler_00406e40(RootView* root, void*, Ref handler) {
    auto*& parent = field<RootView*, 8>(handler);
    if (auto* previous = parent) method<LayoutNotice, 0xa8>(previous)(previous, handler);
    parent = root;
    {
        ScopedText temporary{retain(handler)};
        auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(root);
        field<WindowViewEntry*, 0xc>(handler) =
            link_view_entry(children, root_handler_insert_position(children), temporary.object);
    }
    method<Method, 0x68>(handler)(handler);
}

// 0041E420; direct callers include 00402113 and 0040374C.
void __fastcall attach_window_view_0041e420(Window* window, void*, Ref view) {
    select_root_handler_00406e40(field<RootView*, 0xa8>(window), nullptr, view);
}

// 0041E4C0; 004036CE passes null to drain the manager's stack.
void __fastcall remove_window_view_0041e4c0(Window* window, void*, Ref view) {
    remove_window_view_00420190(field<void*, 0x78>(window), nullptr, view);
}

template<class Construct>
auto allocate_view(std::uint32_t size, Construct construct) -> decltype(construct(nullptr)) {
    auto* storage = cpp_allocate_0048c65e(size);
    if (!storage) return nullptr;
    try {
        return construct(storage);
    } catch (...) {
        crt_free_0048f17d(storage);
        throw;
    }
}

// 00403680 forwards the counted caption to the main window.
void __cdecl set_secondary_caption_00403680(const Ref* caption) {
    assign_window_caption_0041e210(window_004c88f4, nullptr, caption);
}

} // namespace

} // namespace nr2003::runtime::sierraup

#include "sierraup_wrs_writer.inc"
#include "sierraup_wrs_save.inc"

// 0041E8D0 passes the event to the window recorded in its base.
void WONAPI::InputEvent::deliver() {
    nr2003::runtime::sierraup::handle_window_input_0041e770(
        reinterpret_cast<nr2003::runtime::sierraup::Window*>(window), this);
}

// 0041E950.
void WONAPI::ComponentEvent::deliver() {
    using namespace nr2003::runtime::sierraup;
    if (broadcast) {
        broadcast_view_event_00420ba0(field<void*, 0x78>(window), this);
    } else {
        bubble_view_event_00405e40(source, this);
    }
}

namespace nr2003::runtime::sierraup {

// 00405D20.
void __fastcall dispatch_view_event_00405d20(Ref view, void*, DWORD event, DWORD argument) {
    auto* const record = allocate_view(sizeof(ComponentEvent), [view, event](void* storage) {
        return ::new (storage) ComponentEvent(view, event);
    });
    route_view_event_00405d90(view, record, static_cast<BYTE>(argument) != 0);
}

// 0041F7D0 clears the old modal paths before applying the current stack.
void __fastcall refresh_window_view_stack_0041f7d0(void* manager, void*) {
    auto& overlay = field<Ref, 0xb0>(manager);
    auto& base = field<Ref, 0xa4>(manager);
    if (overlay) set_modal_view_path_0041f940(overlay, false);
    if (base) set_modal_view_path_0041f940(base, false);

    auto& active = field<BYTE, 0x8b>(manager);
    active = 0;
    bool blockOthers = false;
    if (field<DWORD, 0xbc>(manager)) {
        active = 1;
        auto& head = field<WindowViewEntry*, 0xb8>(manager);
        for (auto* entry = head->next; entry != head; entry = entry->next) {
            field<DWORD, 0x20>(entry->view) |= 0x18000u;
        }
        blockOthers = (field<DWORD, 0x8c>(manager) & 0x100u) != 0;
    }
    if (base) {
        if (!blockOthers) set_modal_view_path_0041f940(base, true);
        blockOthers = true;
    }
    if (overlay) {
        if (active) {
            set_modal_view_path_0041f940(overlay, true);
        } else {
            release(overlay);
            overlay = nullptr;
        }
    }

    // 0041F8EB dispatches to the Window helper for each managed window.
    auto& head = field<WindowViewNode*, 0xd4>(manager);
    for (auto* node = head->left; node != head; node = next_index_node(node)) {
        auto* const window = node->key;
        const bool exempt = window == field<Ref, 0xa0>(manager) && !active &&
                            base == field<Ref, 0xa8>(window);
        set_window_modal_state_0041e440(window, nullptr, blockOthers && !exempt);
    }
}

// 00420190 pops the stack through the requested view, or drains it for null.
void __fastcall remove_window_view_00420190(void* manager, void*, Ref view) {
    auto& count = field<DWORD, 0xbc>(manager);
    if (!count || (view && !(field<DWORD, 0x20>(view) & 0x10000u))) return;
    auto& head = field<WindowViewEntry*, 0xb8>(manager);
    while (count && head->previous->view != view) {
        remove_window_view_00420190(manager, nullptr, head->previous->view);
    }
    if (!count) return;
    const auto active = field<BYTE, 0x8b>(manager);
    field<BYTE, 0x88>(manager) = 0;
    if (!active) return;

    // The native unwind table releases these in reverse construction order.
    ScopedText removed{retain(head->previous->view)};
    ScopedText context{retain(resolve_view_context_00406190(removed.object, nullptr))};
    auto& primary = field<Ref, 0xac>(manager);
    ScopedText previousPrimary{retain(primary)};

    // 0046F6C0 erases a raw-pointer list entry without releasing its value.
    auto* const entry = head->previous;
    entry->previous->next = entry->next;
    entry->next->previous = entry->previous;
    crt_free_0048f17d(entry);
    --count;

    using FlagNotice = void (__thiscall*)(void*, DWORD);
    if (!count) {
        if (field<BYTE, 0x90>(manager)) method<FlagNotice, 0x3c>(primary)(primary, 0);
        primary = nullptr;
        field<void*, 0xc4>(manager) = nullptr;
    }

    if (context.object != previousPrimary.object) {
        field<BYTE, 0x74>(context.object) = 0;
        auto& retainedContext = field<Ref, 0xa8>(manager);
        if (!count) assign_reference(retainedContext, context.object);
        clear_root_children_00407190(field<RootView*, 0xa8>(context.object));
        if (retainedContext) {
            clear_root_children_00407190(field<RootView*, 0xa8>(context.object));
            if (!field<BYTE, 0x8a>(manager)) {
                method<FlagNotice, 0x38>(context.object)(context.object, 0);
            }
        } else {
            activate_window_view_0041e080(context.object, nullptr);
        }
        if (!count && (field<DWORD, 0x8c>(manager) & 0x80u)
                   && field<Ref, 0xc0>(manager) == previousPrimary.object) {
            auto* const root = field<RootView*, 0xa8>(previousPrimary.object);
            method<Method, 0x44>(root)(root);
        }
    } else {
        field<DWORD, 0x20>(removed.object) &= ~0x18000u; // 00405EB0, clear.
        auto* const root = field<RootView*, 0xa8>(context.object);
        method<LayoutNotice, 0xa8>(root)(root, removed.object);
    }

    if (field<DWORD, 0x8c>(manager) & 0x2000u) {
        dispatch_view_event_00405d20(removed.object, nullptr, 0x1d, 0);
    }
    refresh_window_view_stack_0041f7d0(manager, nullptr);
}

void* construct_view_layout_00426f90(void* storage, LONG x, LONG y, LONG width, LONG height) {
    return ::new (storage) ViewLayout{view_layout_methods_004a8f60, 0, 0, 0, 0, 0, 0, 0, x, y, width, height};
}

// 00442C10. Pass the retained page caption after releasing the lookup result.
void __fastcall refresh_secondary_page_00442c10(Ref handler, void*, DWORD page) {
    static constexpr unsigned captions[] = {0xc8b, 0x6a4, 0xee4, 0x1388, 0x1130, 0x125c, 0x578, 0x7d0, 0x1004};
    auto* const reader = context_reader(context_004345e0());
    ScopedText caption{retain(get_command_seed())};
    const auto index = page - 1u;
    if (index < sizeof captions / sizeof captions[0]) {
        ScopedText text{nullptr};
        const auto* const found = reader->get_resource_text_0042f210(&text.object, captions[index]);
        assign_reference(caption.object, *found);
    }
    if (const auto update = field<CaptionCallback, 0xc4>(handler)) update(&caption.object);
}

// The page classes and the socket schedulers are separate strong owners.
Ref __fastcall construct_welcome_page_00466700(void*, void*);
Ref __fastcall construct_proxy_page_00464f80(void*, void*);
Ref __fastcall construct_motd_page_00463d70(void*, void*);
Ref __fastcall construct_version_check_page_004626c0(void*, void*);
Ref __fastcall construct_optional_patch_page_00461950(void*, void*);
Ref __fastcall construct_patch_details_page_0045faf0(void*, void*);
Ref __fastcall construct_host_selection_page_0045db10(void*, void*);
Ref __fastcall construct_download_page_00459ee0(void*, void*);
Ref __fastcall construct_web_launch_page_00459170(void*, void*);
void __fastcall activate_welcome_page_004672e0(Ref, void*, BYTE);
void __fastcall activate_proxy_page_00466530(Ref, void*, BYTE);
void __fastcall activate_motd_page_00464680(Ref, void*, BYTE);
void __fastcall activate_version_check_page_00463c40(Ref, void*, BYTE);
void __fastcall activate_optional_patch_page_00462480(Ref, void*, BYTE);
void __fastcall activate_patch_details_page_00460520(Ref, void*, BYTE);
void __fastcall activate_host_selection_page_0045f320(Ref, void*, BYTE);
void __fastcall activate_download_page_0045b990(Ref, void*, BYTE);
void __fastcall activate_web_launch_page_00459a50(Ref, void*, BYTE);

namespace {

struct TransportWorkNode {
    TransportWorkNode* next;
    TransportWorkNode* previous;
    Ref operation;
};
static_assert(sizeof(TransportWorkNode) == 0xc);

struct TransportQueue {
    NativeMethod const* methods;
    CRITICAL_SECTION lock;
    NativeMethod const* eventMethods;
    HANDLE event;
    UpdaterList<TransportWorkNode> operations;
    Ref active;
    BYTE clearing;
};
static_assert(sizeof(TransportQueue) == 0x38 && offsetof(TransportQueue, lock) == 4 &&
              offsetof(TransportQueue, event) == 0x20 && offsetof(TransportQueue, operations) == 0x24 &&
              offsetof(TransportQueue, active) == 0x30 && offsetof(TransportQueue, clearing) == 0x34);

struct TransportThread {
    NativeMethod const* methods;
    volatile BYTE stopped, running;
    BYTE deleteOnExit;
    NativeMethod const* eventMethods;
    HANDLE event, handle;
    volatile DWORD id;
};
static_assert(sizeof(TransportThread) == 0x18 && offsetof(TransportThread, event) == 0xc);

using TransportTimerTree = ResourceIndexTree<DWORD, Ref>;
using TransportTimerNode = TransportTimerTree::Node;

struct TransportTimer {
    TransportThread thread;
    CRITICAL_SECTION lock;
    TransportTimerTree pending, rollover;
    DWORD lastTick;
};
static_assert(sizeof(TransportTimer) == 0x5c && offsetof(TransportTimer, lock) == 0x18 &&
              offsetof(TransportTimer, pending) == 0x30 && offsetof(TransportTimer, rollover) == 0x44 &&
              offsetof(TransportTimer, lastTick) == 0x58);

struct TransportSocketNode {
    TransportSocketNode *left, *parent, *right;
    Ref entry;
    BYTE black, nil;

    TransportSocketNode*& child(bool rightSide) { return rightSide ? right : left; }
};
using TransportSocketTree = IndexTree<TransportSocketNode>;

struct TransportSocketSimple {
    TransportThread thread;
    CRITICAL_SECTION lock;
    BYTE callerPumps;
    TransportSocketTree operations;
};
static_assert(sizeof(TransportSocketNode) == 0x14 && offsetof(TransportSocketNode, black) == 0x10 &&
              sizeof(TransportSocketSimple) == 0x48 && offsetof(TransportSocketSimple, lock) == 0x18 &&
              offsetof(TransportSocketSimple, callerPumps) == 0x30 &&
              offsetof(TransportSocketSimple, operations) == 0x34);

struct TransportSocketAddress {
    BYTE keepHostName;
    CountedString host;
    sockaddr_in address;
    BYTE valid;
};

struct TransportNativeSocket {
    NativeMethod const* methods;
    LONG references;
    CRITICAL_SECTION lock;
    SOCKET handle;
    int kind;
    TransportSocketAddress peer;
    BYTE mode, connectStarted, opened;
    DWORD lastReceive, sendErrorSince;
    UpdaterList<TransportWorkNode> queue;
    void (__cdecl* closeCallback)(TransportNativeSocket*);
    Ref hostOwner;
};
static_assert(sizeof(TransportSocketAddress) == 0x28 && offsetof(TransportSocketAddress, address) == 0x14 &&
              sizeof(TransportNativeSocket) == 0x70 && offsetof(TransportNativeSocket, lock) == 8 &&
              offsetof(TransportNativeSocket, handle) == 0x20 && offsetof(TransportNativeSocket, peer) == 0x28 &&
              offsetof(TransportNativeSocket, mode) == 0x50 && offsetof(TransportNativeSocket, queue) == 0x5c &&
              offsetof(TransportNativeSocket, closeCallback) == 0x68);

template<class T>
struct TransportSocketArray {
    T* data;
    int count, capacity;
};

struct TransportSelectSnapshot {
    int capacity;
    fd_set* storage;
    fd_set* selected;
};

using TransportInterestMap = ResourceIndexTree<SOCKET, Ref>;
struct TransportSocketEx {
    TransportThread thread;
    CRITICAL_SECTION lock;
    BYTE callerPumps;
    TransportInterestMap operations[3];
    TransportSocketArray<SOCKET> handles[3];
    TransportSocketArray<Ref> owners[3]; // Borrowed; only the maps retain operations.
    TransportNativeSocket* wake;
    TransportSelectSnapshot snapshots[3];
};
static_assert(sizeof(TransportInterestMap::Node) == 0x18 && sizeof(TransportInterestMap) == 0x14 &&
              sizeof(TransportSocketArray<SOCKET>) == 0xc && sizeof(TransportSelectSnapshot) == 0xc &&
              sizeof(TransportSocketEx) == 0xe0 && offsetof(TransportSocketEx, lock) == 0x18 &&
              offsetof(TransportSocketEx, callerPumps) == 0x30 && offsetof(TransportSocketEx, operations) == 0x34 &&
              offsetof(TransportSocketEx, handles) == 0x70 && offsetof(TransportSocketEx, owners) == 0x94 &&
              offsetof(TransportSocketEx, wake) == 0xb8 && offsetof(TransportSocketEx, snapshots) == 0xbc);

struct TransportInterestFields {
    int indices[3]; // +48 in the operation.
    TransportNativeSocket* socket;
    BYTE interests[3];
};
static_assert(offsetof(TransportInterestFields, socket) == 0xc && offsetof(TransportInterestFields, interests) == 0x10);

}

struct UpdateTransport {
    NativeMethod const* methods;
    TransportQueue queue;
    TransportTimer timer;
    void* socketThread;
    volatile BYTE started;
    BYTE separateSchedulerThreads, separatePumpThread;
    CountedString sdkVersion, versionPath;
    TransportThread pumpThread;
};
static_assert(sizeof(UpdateTransport) == 0xd8 && offsetof(UpdateTransport, queue) == 4 &&
              offsetof(UpdateTransport, timer) == 0x3c && offsetof(UpdateTransport, socketThread) == 0x98 &&
              offsetof(UpdateTransport, started) == 0x9c && offsetof(UpdateTransport, sdkVersion) == 0xa0 &&
              offsetof(UpdateTransport, versionPath) == 0xb0 && offsetof(UpdateTransport, pumpThread) == 0xc0);

// 00451660 owns the separate extended scheduler, including its UDP wake socket.
void* __fastcall construct_socket_thread_ex_00451660(void* storage);

// The core publishes this cell before the CRT publishes update_transport_004c8910.
UpdateTransport* volatile default_update_transport_004c8d9c;
void __fastcall queue_socket_operation_0043cf10(void*, void*, Ref);
void __cdecl queue_default_socket_operation_00438f60(Ref);

namespace {

constexpr DWORD transport_pending = 0x186a0;
constexpr DWORD transport_timed_out = 0x186a1;
constexpr DWORD transport_killed = 0x186a2;

int winsock_references_004c8e8c;
BYTE version_file_written_004c8da0;
BYTE default_version_path_guard_004c8d98;
CountedString default_version_path_004c8d88;

void __cdecl finish_default_version_path_00438f10() { release_string(default_version_path_004c8d88); }

const CountedString& transport_version_path_00438ea0() {
    if (!(default_version_path_guard_004c8d98 & 1)) {
        default_version_path_guard_004c8d98 |= 1;
        crt_register_exit_0048c6ea(finish_default_version_path_00438f10);
    }
    if (auto* const transport = default_update_transport_004c8d9c) return transport->versionPath;
    return default_version_path_004c8d88;
}

// 00438B60 tests for an existing file before opening it for writing.
void write_transport_version_file_00438b60(const UpdateTransport& transport) {
    if (version_file_written_004c8da0) return;
    version_file_written_004c8da0 = 1;
    const auto& directory = transport_version_path_00438ea0();
    constexpr char filename[] = "_wonapiversion.txt";
    ScopedCountedString path{[&](CountedString& value) {
        value.allocator = directory.allocator;
        value.bytes = nullptr;
        value.length = value.capacity = 0;
        if (directory.length > max_string_length - (sizeof filename - 1)) throw_string_length_0048c05b();
        const auto length = directory.length + sizeof filename - 1;
        grow_counted_string(value, length);
        if (directory.length) std::memcpy(value.bytes, directory.bytes, directory.length);
        std::memcpy(value.bytes + directory.length, filename, sizeof filename);
        value.length = length;
    }};
    if (auto* const existing = open_stream_0048dac3(path.value.bytes, "r")) {
        close_stream_0048d885(existing);
        if (auto* const file = open_stream_0048dac3(path.value.bytes, "w")) {
            const auto index = stream_lock_index(file);
            lock_stream(index, file);
            const auto put = [&](char ch) {
                if (--file->count < 0) return fill_output_byte_00491971(*file, ch);
                *file->cursor++ = ch;
                return static_cast<int>(static_cast<BYTE>(ch));
            };
            const char* next = transport.sdkVersion.bytes ? transport.sdkVersion.bytes : "";
            while (*next && put(*next) != -1) ++next;
            if (!*next) put('\n');
            unlock_stream(index, file);
            close_stream_0048d885(file);
        }
    }
}

int start_transport_winsock_0044d670() {
    if (!winsock_references_004c8e8c) {
        WSADATA data;
        if (const auto status = WSAStartup(MAKEWORD(1, 1), &data)) return status;
    }
    ++winsock_references_004c8e8c;
    return 0;
}

void stop_transport_winsock_0044d6b0() {
    if (winsock_references_004c8e8c > 0 && --winsock_references_004c8e8c == 0) WSACleanup();
}

// AsyncSocket's raw owner and I/O leaves, as used by the extended scheduler.
constexpr DWORD native_socket_not_open = 0x186af;
constexpr DWORD native_socket_short_datagram = 0x186b0;
constexpr DWORD native_socket_receive_closed = 0x186b3;
DWORD native_socket_default_bind_address_004c8e90;
CRITICAL_SECTION native_socket_stats_lock_004c8e70;
BYTE native_socket_stats_enabled_004c8e94;
DWORD native_socket_owner_count_004c8e98, native_socket_handle_count_004c8e9c;
std::uint64_t native_socket_bytes_sent_004c8ea0, native_socket_bytes_received_004c8ea8;

template<class Counter>
void add_native_socket_stat(Counter& counter, int amount) {
    if (!native_socket_stats_enabled_004c8e94) return;
    EnterCriticalSection(&native_socket_stats_lock_004c8e70);
    counter += static_cast<Counter>(amount);
    LeaveCriticalSection(&native_socket_stats_lock_004c8e70);
}

DWORD native_socket_error_0044d5f0() {
    const int error = WSAGetLastError();
    return error == WSAEWOULDBLOCK || error == WSAEINPROGRESS ? transport_timed_out : DWORD(error);
}

void close_native_socket_0044e1f0(TransportNativeSocket& owner) {
    if (owner.closeCallback) owner.closeCallback(&owner);
    EnterCriticalSection(&owner.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&owner.lock); }};
    method<Method, 8>(&owner)(&owner);
    if (owner.handle != INVALID_SOCKET) {
        shutdown(owner.handle, SD_SEND);
        if (closesocket(owner.handle) != 0 && native_socket_error_0044d5f0() == transport_timed_out) {
            const linger abortive{1, 0};
            setsockopt(owner.handle, SOL_SOCKET, SO_LINGER,
                       reinterpret_cast<const char*>(&abortive), sizeof(abortive));
            closesocket(owner.handle);
        }
        owner.handle = INVALID_SOCKET;
        add_native_socket_stat(native_socket_handle_count_004c8e9c, -1);
    }
    owner.connectStarted = 0;
    owner.opened = 0;
}

TransportNativeSocket* __fastcall allocate_same_native_socket_0044d200(const TransportNativeSocket*);
void* __fastcall delete_native_socket_0044d260(TransportNativeSocket*, void*, unsigned);
void* __fastcall delete_native_socket_base_00401f00(TransportNativeSocket*, void*, unsigned);
NativeMethod const native_socket_base_vtable_004a7548[]{
    reinterpret_cast<NativeMethod>(delete_native_socket_base_00401f00),
};
NativeMethod const native_socket_vtable_004a9514[]{
    reinterpret_cast<NativeMethod>(delete_native_socket_0044d260),
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
    reinterpret_cast<NativeMethod>(allocate_same_native_socket_0044d200),
};

void* __fastcall delete_native_socket_base_00401f00(TransportNativeSocket* owner, void*, unsigned flags) {
    owner->methods = native_socket_base_vtable_004a7548;
    if (flags & 1) crt_free_0048f17d(owner);
    return owner;
}

void* __fastcall delete_native_socket_0044d260(TransportNativeSocket* owner, void*, unsigned flags) {
    owner->methods = native_socket_vtable_004a9514;
    {
        UpdaterCleanup base{[&] { owner->methods = native_socket_base_vtable_004a7548; }};
        UpdaterCleanup lock{[&] { DeleteCriticalSection(&owner->lock); }};
        UpdaterCleanup peer{[&] { release_string(owner->peer.host); }};
        UpdaterCleanup queue{[&] {
            clear_updater_list(owner->queue, [](TransportWorkNode&) {});
            free_updater_list_head(owner->queue);
        }};
        UpdaterCleanup host{[&] { release(owner->hostOwner); }};
        close_native_socket_0044e1f0(*owner);
        const auto* const head = owner->queue.head;
        for (auto* node = head->next; node != head; node = node->next)
            if (auto* const operation = node->operation) method<DeleteMethod, 0>(operation)(operation, 1);
        add_native_socket_stat(native_socket_owner_count_004c8e98, -1);
    }
    if (flags & 1) crt_free_0048f17d(owner);
    return owner;
}

TransportNativeSocket* __fastcall construct_native_socket_0044d120(void* storage, void*, int kind) {
    auto* const owner = ::new (storage) TransportNativeSocket;
    owner->references = 0;
    owner->methods = native_socket_base_vtable_004a7548;
    InitializeCriticalSection(&owner->lock);
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&owner->lock); }};
    owner->peer = {};
    owner->peer.host.allocator = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&owner->peer) >> 24);
    construct_updater_list(owner->queue, static_cast<BYTE>(kind));
    owner->hostOwner = nullptr;
    owner->methods = native_socket_vtable_004a9514;
    owner->handle = INVALID_SOCKET;
    owner->mode = 4;
    owner->kind = kind;
    owner->connectStarted = 0;
    owner->opened = 0;
    owner->closeCallback = nullptr;
    owner->sendErrorSince = 0;
    owner->lastReceive = static_cast<DWORD>(_time32(nullptr)); // 0048EAA9's 32-bit time(NULL).
    add_native_socket_stat(native_socket_owner_count_004c8e98, 1);
    lock.dismiss();
    return owner;
}

TransportNativeSocket* allocate_native_socket(int kind) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(TransportNativeSocket));
    if (!storage) return nullptr;
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(storage); }};
    auto* const owner = construct_native_socket_0044d120(storage, nullptr, kind);
    allocation.dismiss();
    return owner;
}

TransportNativeSocket* __fastcall allocate_same_native_socket_0044d200(const TransportNativeSocket* owner) {
    return allocate_native_socket(owner->kind);
}

DWORD open_native_socket_0044d6e0(TransportNativeSocket& owner) {
    EnterCriticalSection(&owner.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&owner.lock); }};
    if (owner.handle != INVALID_SOCKET) close_native_socket_0044e1f0(owner);
    owner.opened = 1;
    if (owner.kind == 0) owner.handle = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (owner.kind == 1) owner.handle = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (owner.handle == INVALID_SOCKET) return native_socket_error_0044d5f0();
    add_native_socket_stat(native_socket_handle_count_004c8e9c, 1);
    if (owner.kind == 0) {
        const linger disabled{};
        if (setsockopt(owner.handle, SOL_SOCKET, SO_LINGER, reinterpret_cast<const char*>(&disabled),
                       sizeof(disabled)) == SOCKET_ERROR)
            return native_socket_error_0044d5f0();
    }
    if (owner.kind == 1) {
        const int enabled = 1;
        if (setsockopt(owner.handle, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char*>(&enabled),
                       sizeof(enabled)) == SOCKET_ERROR)
            return native_socket_error_0044d5f0();
    }
    u_long nonblocking = 1;
    if (ioctlsocket(owner.handle, FIONBIO, &nonblocking) == SOCKET_ERROR)
        return native_socket_error_0044d5f0();
    method<Method, 4>(&owner)(&owner);
    return 0;
}

DWORD bind_native_socket_0044d8c0(TransportNativeSocket& owner, const TransportSocketAddress& local, BYTE reuse) {
    EnterCriticalSection(&owner.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&owner.lock); }};
    if (owner.handle == INVALID_SOCKET)
        if (const auto status = open_native_socket_0044d6e0(owner)) return status;
    if (reuse) {
        const int enabled = 1;
        if (setsockopt(owner.handle, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&enabled),
                       sizeof(enabled)) != 0)
            return native_socket_error_0044d5f0();
    }
    return bind(owner.handle, reinterpret_cast<const sockaddr*>(&local.address), sizeof(local.address)) != 0
        ? native_socket_error_0044d5f0() : 0;
}

USHORT native_socket_port_0044d620(const TransportNativeSocket& owner) {
    if (owner.handle == INVALID_SOCKET) return 0;
    sockaddr_in local;
    int length = sizeof(local);
    return getsockname(owner.handle, reinterpret_cast<sockaddr*>(&local), &length) == 0 ? ntohs(local.sin_port) : 0;
}

DWORD connect_native_socket_0044da90(TransportNativeSocket& owner, const TransportSocketAddress& endpoint) {
    EnterCriticalSection(&owner.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&owner.lock); }};
    if (owner.kind == 0 && owner.connectStarted) close_native_socket_0044e1f0(owner);
    if (owner.handle == INVALID_SOCKET) {
        if (const auto status = open_native_socket_0044d6e0(owner)) return status;
        if (native_socket_default_bind_address_004c8e90) {
            TransportSocketAddress local{};
            local.address.sin_family = AF_INET;
            local.address.sin_addr.s_addr = htonl(native_socket_default_bind_address_004c8e90);
            local.valid = 1;
            if (const auto status = bind_native_socket_0044d8c0(owner, local, 0)) return status;
        }
    }
    owner.peer.keepHostName = endpoint.keepHostName;
    assign_string_00404580(owner.peer.host, endpoint.host, 0, 0xffffffffu);
    owner.peer.address = endpoint.address;
    owner.peer.valid = endpoint.valid;
    owner.connectStarted = 1;
    return connect(owner.handle, reinterpret_cast<const sockaddr*>(&endpoint.address), sizeof(endpoint.address))
        == SOCKET_ERROR ? native_socket_error_0044d5f0() : 0;
}

// 0044EBC0 / 0044ECC0: resolve the local hostname, without retaining it in the address.
void local_native_socket_address_0044ebc0(TransportSocketAddress& endpoint) {
    endpoint = {};
    char hostname[1024];
    if (gethostname(hostname, sizeof(hostname)) != 0) return;
    ScopedCountedString input{[](CountedString& value) { value = {}; }};
    const char* name = "";
    const auto length = static_cast<DWORD>(std::strlen(hostname));
    if (reserve_counted_string(input.value, length)) {
        std::memcpy(input.value.bytes, hostname, length + 1);
        input.value.length = length;
        name = input.value.bytes;
    }
    auto address = inet_addr(name);
    if (address == INADDR_NONE) {
        const auto* const host = gethostbyname(name);
        if (!host) return;
        std::memcpy(&address, host->h_addr_list[0], sizeof(address));
    }
    endpoint.address.sin_family = AF_INET;
    endpoint.address.sin_addr.s_addr = address;
    endpoint.valid = 1;
}

DWORD send_native_socket_0044de60(TransportNativeSocket& owner, const char* bytes, int size, int* transferred) {
    EnterCriticalSection(&owner.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&owner.lock); }};
    if (owner.handle == INVALID_SOCKET) return native_socket_not_open;
    const int count = send(owner.handle, bytes, size, 0);
    if (count < 0) {
        if (!owner.sendErrorSince) owner.sendErrorSince = static_cast<DWORD>(_time32(nullptr));
        return native_socket_error_0044d5f0();
    }
    owner.sendErrorSince = 0;
    add_native_socket_stat(native_socket_bytes_sent_004c8ea0, count);
    if (transferred) *transferred = count;
    if (count >= size) return 0;
    return owner.kind == 1 ? native_socket_short_datagram : transport_timed_out;
}

DWORD receive_native_socket_0044df80(TransportNativeSocket& owner, char* bytes, int size, int* transferred) {
    EnterCriticalSection(&owner.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&owner.lock); }};
    if (owner.handle == INVALID_SOCKET) return native_socket_not_open;
    const int count = recv(owner.handle, bytes, size, 0);
    if (count < 0) return native_socket_error_0044d5f0();
    if (!count) return native_socket_receive_closed;
    add_native_socket_stat(native_socket_bytes_received_004c8ea8, count);
    owner.lastReceive = static_cast<DWORD>(_time32(nullptr));
    if (transferred) *transferred = count;
    return count != size && owner.kind == 0 ? transport_timed_out : 0;
}

void __fastcall set_transport_operation_status_0043c880(Ref operation, void*, DWORD status) {
    auto& lock = field<CRITICAL_SECTION, 8>(operation);
    {
        EnterCriticalSection(&lock);
        UpdaterCleanup unlock{[&] { LeaveCriticalSection(&lock); }};
        auto& previous = field<DWORD, 0x34>(operation);
        if (previous != transport_pending) return;
        previous = status;
        field<BYTE, 0x38>(operation) = 1;
    }
    if (field<DWORD, 0x30>(operation) != 1) return;
    if (auto* const scheduler = field<void*, 0x24>(operation))
        queue_socket_operation_0043cf10(scheduler, nullptr, operation);
    else
        queue_default_socket_operation_00438f60(operation);
}

void __fastcall kill_transport_operation_0043c840(Ref operation, void*, BYTE finish) {
    field<BYTE, 0x39>(operation) = 1;
    if (finish) set_transport_operation_status_0043c880(operation, nullptr, transport_killed);
}

TransportTimerNode* erase_transport_timer_node_00452c60(TransportTimerTree& tree, TransportTimerNode* node) {
    auto* const next = unlink_index_node(tree, node);
    release(node->entry);
    crt_free_0048f17d(node);
    --tree.count;
    return next;
}

void detach_transport_timer_0043c7e0(Ref operation, bool erase) {
    if (auto*& tree = field<TransportTimerTree*, 0x3c>(operation)) {
        if (erase) erase_transport_timer_node_00452c60(*tree, field<TransportTimerNode*, 0x40>(operation));
        tree = nullptr;
    }
}

// 00438F80 / 0043DC60. The rollover tree holds deadlines past the tick wrap.
void schedule_transport_timeout(Ref operation, DWORD timeout) {
    auto* const transport = default_update_transport_004c8d9c;
    if (!(transport && transport->started)) {
        kill_transport_operation_0043c840(operation, nullptr, 1);
        return;
    }
    auto& timer = default_update_transport_004c8d9c->timer;
    EnterCriticalSection(&timer.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&timer.lock); }};
    const auto now = GetTickCount();
    const auto untilWrap = 0xfffffffful - now;
    auto& tree = timeout > untilWrap ? timer.rollover : timer.pending;
    const auto deadline = timeout > untilWrap ? timeout - untilWrap : now + timeout;
    detach_transport_timer_0043c7e0(operation, true);
    field<TransportTimerTree*, 0x3c>(operation) = &tree;
    const ScopedText temporary{retain(operation)};
    const ScopedText pair{retain(temporary.object)};
    auto* parent = tree.header;
    auto* position = parent->parent;
    bool toRight = false;
    while (position != tree.nil) {
        parent = position;
        toRight = deadline >= position->key;
        position = parent->child(toRight);
    }
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(TransportTimerNode))) TransportTimerNode{
        tree.nil, parent, tree.nil, deadline, retain(pair.object), 0, 0};
    if (parent == tree.header) tree.header->parent = tree.header->left = tree.header->right = node;
    else {
        parent->child(toRight) = node;
        if (parent == tree.header->child(toRight)) tree.header->child(toRight) = node;
    }
    ++tree.count;
    tree.balance_insert(node);
    field<TransportTimerNode*, 0x40>(operation) = node;
    method<BOOL (__thiscall*)(void*), 0x14>(&timer)(&timer);
}

void finish_transport_operation_0043c9d0(Ref operation) {
    auto& lock = field<CRITICAL_SECTION, 8>(operation);
    EnterCriticalSection(&lock);
    if (!field<BYTE, 0x38>(operation)) {
        LeaveCriticalSection(&lock);
        return;
    }
    field<BYTE, 0x38>(operation) = 0;
    const bool hasTimer = field<TransportTimerTree*, 0x3c>(operation) != nullptr;
    LeaveCriticalSection(&lock);
    if (hasTimer) {
        auto* const transport = default_update_transport_004c8d9c;
        if (transport && transport->started) {
            auto& timer = default_update_transport_004c8d9c->timer;
            EnterCriticalSection(&timer.lock);
            UpdaterCleanup unlock{[&] { LeaveCriticalSection(&timer.lock); }};
            detach_transport_timer_0043c7e0(operation, true);
        }
    }
    method<Method, 8>(operation)(operation);
    const ScopedText completion{retain(field<Ref, 0x20>(operation))};
    if (completion.object) {
        // The completion's +04 slot consumes this by-value retained argument.
        method<void (__thiscall*)(Ref, Ref), 4>(completion.object)(completion.object, retain(operation));
    }
}

void start_transport_operation_0043caf0(Ref operation) {
    method<Method, 4>(operation)(operation);
    if (field<DWORD, 0x34>(operation) != transport_pending) return;
    const auto timeout = field<DWORD, 0x2c>(operation);
    if (!timeout) set_transport_operation_status_0043c880(operation, nullptr, transport_timed_out);
    else if (timeout != INFINITE) schedule_transport_timeout(operation, timeout);
}

void pop_transport_queue_front_00416d30(TransportQueue& queue) {
    auto* const front = queue.operations.head->next;
    assign_reference(queue.active, front->operation);
    front->previous->next = front->next;
    front->next->previous = front->previous;
    release(front->operation);
    crt_free_0048f17d(front);
    --queue.operations.count;
}

// 0043CE70 drains without taking the lock. Keep the last active reference.
void clear_transport_queue_0043ce70(TransportQueue& queue) {
    queue.clearing = 1;
    while (queue.operations.count) {
        pop_transport_queue_front_00416d30(queue);
        if (field<DWORD, 0x34>(queue.active) == transport_pending)
            kill_transport_operation_0043c840(queue.active, nullptr, 1);
        finish_transport_operation_0043c9d0(queue.active);
    }
    queue.clearing = 0;
}

void* __fastcall delete_transport_queue_0043cd80(TransportQueue* queue, void*, unsigned flags);
NativeMethod const transport_queue_vtable_004a92d0[]{
    reinterpret_cast<NativeMethod>(delete_transport_queue_0043cd80),
};

void construct_transport_queue_0043cca0(TransportQueue& queue) {
    InitializeCriticalSection(&queue.lock);
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&queue.lock); }};
    queue.eventMethods = worker_event_vtable_004a92d8;
    queue.event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    UpdaterCleanup event{[&] { CloseHandle(queue.event); }};
    construct_updater_list(queue.operations, 0);
    queue.active = nullptr;
    queue.methods = transport_queue_vtable_004a92d0;
    queue.clearing = 0;
    event.dismiss();
    lock.dismiss();
}

void destroy_transport_queue_0043cda0(TransportQueue& queue) {
    queue.methods = transport_queue_vtable_004a92d0;
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&queue.lock); }};
    UpdaterCleanup event{[&] {
        queue.eventMethods = worker_event_vtable_004a92d8;
        CloseHandle(queue.event);
    }};
    UpdaterCleanup operations{[&] {
        clear_updater_list(queue.operations, [](auto& node) { release(node.operation); });
        free_updater_list_head(queue.operations);
    }};
    UpdaterCleanup active{[&] { release(queue.active); }};
    clear_transport_queue_0043ce70(queue);
}

void* __fastcall delete_transport_queue_0043cd80(TransportQueue* queue, void*, unsigned flags) {
    destroy_transport_queue_0043cda0(*queue);
    if (flags & 1) crt_free_0048f17d(queue);
    return queue;
}

// 0043D090 runs operations outside the queue lock, but replaces the active ref inside it.
void dispatch_transport_queue_0043d090(TransportQueue& queue, DWORD timeout, int count) {
    EnterCriticalSection(&queue.lock);
    bool locked = true;
    UpdaterCleanup unlock{[&] { if (locked) LeaveCriticalSection(&queue.lock); }};
    const auto started = GetTickCount();
    if (count < 0) count = static_cast<int>(queue.operations.count);
    if (!queue.operations.count && timeout) {
        LeaveCriticalSection(&queue.lock);
        locked = false;
        WaitForSingleObjectEx(queue.event, timeout, TRUE);
        EnterCriticalSection(&queue.lock);
        locked = true;
    }
    while (queue.operations.count) {
        pop_transport_queue_front_00416d30(queue);
        LeaveCriticalSection(&queue.lock);
        locked = false;
        if (field<DWORD, 0x34>(queue.active) == transport_pending)
            start_transport_operation_0043caf0(queue.active);
        if (field<BYTE, 0x38>(queue.active)) finish_transport_operation_0043c9d0(queue.active);
        EnterCriticalSection(&queue.lock);
        locked = true;
        if (count > 0 && --count == 0) break;
        if (timeout && GetTickCount() - started >= timeout) break;
    }
    release(queue.active);
    queue.active = nullptr;
}

template <class Tree>
void clear_transport_index_branch(Tree& tree, typename Tree::Node* node) {
    while (node != tree.nil) {
        clear_transport_index_branch(tree, node->right);
        auto* const next = node->left;
        release(node->entry);
        crt_free_0048f17d(node);
        node = next;
    }
}

// 00441020 / 004511E0 clear whole trees in right-branch-first order.
template <class Tree>
void clear_transport_index(Tree& tree) {
    if (!tree.count) return;
    clear_transport_index_branch(tree, tree.header->parent);
    tree.header->parent = tree.nil;
    tree.header->left = tree.header->right = tree.header;
    tree.count = 0;
}

template <class Tree>
void destroy_transport_index(Tree& tree) {
    clear_transport_index(tree);
    crt_free_0048f17d(tree.header);
    tree.header = nullptr;
    crt_free_0048f17d(tree.nil);
    tree.nil = nullptr;
}

TransportTimerNode* clone_transport_timer_branch(TransportTimerTree& tree, TransportTimerNode* parent,
                                                 const TransportTimerNode* node) {
    if (node->nil) return tree.nil;
    auto* const copy = ::new (cpp_allocate_0048c65e(sizeof(TransportTimerNode))) TransportTimerNode{
        tree.nil, parent, tree.nil, node->key, retain(node->entry), node->black, 0};
    copy->left = clone_transport_timer_branch(tree, copy, node->left);
    copy->right = clone_transport_timer_branch(tree, copy, node->right);
    return copy;
}

void clear_transport_timer_0043db30(TransportTimer& timer) {
    EnterCriticalSection(&timer.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&timer.lock); }};
    for (auto* tree : {&timer.pending, &timer.rollover}) {
        const auto* const end = tree->header;
        for (auto* node = tree->header->left; node != end; node = next_index_node(node)) {
            detach_transport_timer_0043c7e0(node->entry, false);
            kill_transport_operation_0043c840(node->entry, nullptr, 1);
        }
    }
    clear_transport_index(timer.pending);
    clear_transport_index(timer.rollover);
    timer.lastTick = 0;
}

// 0043DD60 times out the old epoch, then copies the rollover tree through 00440D80.
void pump_transport_timer_0043dd60(TransportTimer& timer) {
    EnterCriticalSection(&timer.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&timer.lock); }};
    const auto now = GetTickCount();
    auto& current = timer.pending;
    const auto expire = [](Ref operation) {
        detach_transport_timer_0043c7e0(operation, false);
        set_transport_operation_status_0043c880(operation, nullptr, transport_timed_out);
    };
    if (now < timer.lastTick) {
        for (auto* node = current.header->left; node != current.header; node = next_index_node(node))
            expire(node->entry);
        clear_transport_index(current);
        current.comparator = timer.rollover.comparator;
        current.header->parent = clone_transport_timer_branch(current, current.header, timer.rollover.header->parent);
        current.count = timer.rollover.count;
        if (current.count) {
            auto* first = current.header->parent;
            auto* last = first;
            while (!first->left->nil) first = first->left;
            while (!last->right->nil) last = last->right;
            current.header->left = first;
            current.header->right = last;
        }
        clear_transport_index(timer.rollover);
    }
    timer.lastTick = now;
    auto* node = current.header->left;
    while (node != current.header && node->key <= timer.lastTick) {
        expire(node->entry);
        node = erase_transport_timer_node_00452c60(current, node);
    }
}

DWORD transport_timer_delay_0043ded0(TransportTimer& timer) {
    EnterCriticalSection(&timer.lock);
    const auto tick = timer.lastTick;
    DWORD delay = 9ul - tick;
    if (timer.pending.count) {
        const auto next = timer.pending.header->left->key;
        delay = next <= tick ? 0 : next - tick;
    }
    LeaveCriticalSection(&timer.lock);
    return delay;
}

void __fastcall run_transport_timer_0043df20(TransportTimer* timer) {
    timer->lastTick = GetTickCount();
    for (;;) {
        WaitForSingleObjectEx(timer->thread.event, transport_timer_delay_0043ded0(*timer), TRUE);
        if (timer->thread.stopped) return;
        pump_transport_timer_0043dd60(*timer);
    }
}

void* __fastcall delete_transport_thread_00438a20(TransportThread*, void*, unsigned);
NativeMethod const worker_thread_vtable_004a9314[]{
    reinterpret_cast<NativeMethod>(launch_primary_worker_00404340),
    reinterpret_cast<NativeMethod>(join_primary_worker_00404390),
    reinterpret_cast<NativeMethod>(is_primary_worker_thread_004043a0),
    reinterpret_cast<NativeMethod>(worker_pure_call_0048d388),
    reinterpret_cast<NativeMethod>(delete_transport_thread_00438a20),
    reinterpret_cast<NativeMethod>(worker_signal_00440080),
};

void destroy_transport_timer_0043da50(TransportTimer& timer);
void* __fastcall delete_transport_timer_0043d960(TransportTimer* timer, void*, unsigned flags) {
    destroy_transport_timer_0043da50(*timer);
    if (flags & 1) crt_free_0048f17d(timer);
    return timer;
}

NativeMethod const transport_timer_vtable_004a92f8[]{
    reinterpret_cast<NativeMethod>(launch_primary_worker_00404340),
    reinterpret_cast<NativeMethod>(join_primary_worker_00404390),
    reinterpret_cast<NativeMethod>(is_primary_worker_thread_004043a0),
    reinterpret_cast<NativeMethod>(run_transport_timer_0043df20),
    reinterpret_cast<NativeMethod>(delete_transport_timer_0043d960),
    reinterpret_cast<NativeMethod>(worker_signal_00440080),
};

void construct_transport_timer_0043d840(TransportTimer& timer) {
    construct_worker_base_0043ff90(&timer);
    UpdaterCleanup base{[&] { destroy_worker_base_00440010(&timer); }};
    timer.thread.methods = worker_thread_vtable_004a9314;
    InitializeCriticalSection(&timer.lock);
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&timer.lock); }};
    timer.pending.allocator = timer.pending.comparator = 0;
    construct_index_sentinels(timer.pending);
    timer.pending.allowDuplicates = 1;
    UpdaterCleanup pending{[&] { destroy_transport_index(timer.pending); }};
    timer.rollover.allocator = timer.rollover.comparator = 0;
    construct_index_sentinels(timer.rollover);
    timer.rollover.allowDuplicates = 1;
    timer.thread.methods = transport_timer_vtable_004a92f8;
    timer.lastTick = 0;
    pending.dismiss();
    lock.dismiss();
    base.dismiss();
}

void destroy_transport_timer_0043da50(TransportTimer& timer) {
    timer.thread.methods = transport_timer_vtable_004a92f8;
    UpdaterCleanup base{[&] { destroy_worker_base_00440010(&timer); }};
    UpdaterCleanup lock{[&] { DeleteCriticalSection(&timer.lock); }};
    UpdaterCleanup pending{[&] { destroy_transport_index(timer.pending); }};
    UpdaterCleanup rollover{[&] { destroy_transport_index(timer.rollover); }};
    clear_transport_timer_0043db30(timer);
}

TransportSocketNode* erase_transport_socket_node_00452570(TransportSocketTree& tree, TransportSocketNode* node) {
    auto* const next = unlink_index_node(tree, node);
    release(node->entry);
    crt_free_0048f17d(node);
    --tree.count;
    return next;
}

void __fastcall add_transport_socket_operation_00451360(TransportSocketSimple* socket, void*, Ref operation) {
    EnterCriticalSection(&socket->lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&socket->lock); }};
    auto& tree = socket->operations;
    {
        const ScopedText temporary{retain(operation)};
        const auto key = reinterpret_cast<std::uintptr_t>(operation);
        auto* parent = tree.header;
        auto* position = parent->parent;
        bool toRight = false;
        while (position != tree.nil) {
            parent = position;
            const auto existing = reinterpret_cast<std::uintptr_t>(parent->entry);
            if (key == existing) break;
            toRight = key > existing;
            position = parent->child(toRight);
        }
        if (position == tree.nil) {
            auto* const node = ::new (cpp_allocate_0048c65e(sizeof(TransportSocketNode))) TransportSocketNode{
                tree.nil, parent, tree.nil, retain(temporary.object), 0, 0};
            if (parent == tree.header) tree.header->parent = tree.header->left = tree.header->right = node;
            else {
                parent->child(toRight) = node;
                if (parent == tree.header->child(toRight)) tree.header->child(toRight) = node;
            }
            ++tree.count;
            tree.balance_insert(node);
        }
    }
    field<BYTE, 0x44>(operation) = 1;
}

void __fastcall remove_transport_socket_operation_00451420(TransportSocketSimple* socket, void*, Ref operation) {
    EnterCriticalSection(&socket->lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&socket->lock); }};
    {
        const ScopedText temporary{retain(operation)};
        const auto key = reinterpret_cast<std::uintptr_t>(temporary.object);
        auto& tree = socket->operations;
        for (auto* node = tree.header->parent; node != tree.nil;) {
            const auto existing = reinterpret_cast<std::uintptr_t>(node->entry);
            if (key == existing) {
                erase_transport_socket_node_00452570(tree, node);
                break;
            }
            node = node->child(key > existing);
        }
    }
    field<BYTE, 0x44>(operation) = 0;
}

bool poll_transport_socket_operation_00450fb0(Ref operation) {
    auto& status = field<DWORD, 0x34>(operation);
    if (status == transport_pending) {
        const auto result = method<DWORD (__thiscall*)(Ref), 0x10>(operation)(operation);
        if (result != transport_timed_out) {
            field<BYTE, 0x44>(operation) = 0;
            set_transport_operation_status_0043c880(operation, nullptr, result);
        }
        if (status == transport_pending) return false;
    }
    field<BYTE, 0x44>(operation) = 0;
    return true;
}

void __fastcall pump_transport_socket_simple_00451530(TransportSocketSimple* socket, void*, DWORD timeout) {
    {
        EnterCriticalSection(&socket->lock);
        UpdaterCleanup unlock{[&] { LeaveCriticalSection(&socket->lock); }};
        auto& tree = socket->operations;
        auto* node = tree.header->left;
        while (node != tree.header) {
            if (poll_transport_socket_operation_00450fb0(node->entry))
                node = erase_transport_socket_node_00452570(tree, node);
            else
                node = next_index_node(node);
        }
    }
    if (timeout) WaitForSingleObjectEx(socket->thread.event, (std::min)(timeout, 20ul), TRUE);
}

void __fastcall run_transport_socket_simple_00451640(TransportSocketSimple* socket) {
    while (!socket->thread.stopped) method<void (__thiscall*)(void*, DWORD), 0x20>(socket)(socket, 20);
}

void __fastcall clear_transport_socket_simple_004511e0(TransportSocketSimple* socket) {
    auto& tree = socket->operations;
    for (auto* node = tree.header->left; node != tree.header; node = next_index_node(node)) {
        const ScopedText operation{retain(node->entry)};
        kill_transport_operation_0043c840(operation.object, nullptr, 1);
    }
    clear_transport_index(tree);
}

void __fastcall run_transport_socket_base_00450f90(void* socket) {
    while (!field<volatile BYTE, 4>(socket)) method<void (__thiscall*)(void*, DWORD), 0x20>(socket)(socket, 1000);
}

void destroy_transport_socket_base_00450f70(void* socket);
void* __fastcall delete_transport_socket_base_00450f50(void* socket, void*, unsigned flags) {
    destroy_transport_socket_base_00450f70(socket);
    if (flags & 1) crt_free_0048f17d(socket);
    return socket;
}

// These inherited slots are RET 4 and RET in the native base table.
void __fastcall transport_socket_base_one_arg_004233f0(void*, void*, DWORD) {}
BYTE __fastcall transport_socket_needs_thread_00401eb0() { return 1; }

NativeMethod const transport_socket_base_vtable_004a95c0[]{
    reinterpret_cast<NativeMethod>(launch_primary_worker_00404340),
    reinterpret_cast<NativeMethod>(join_primary_worker_00404390),
    reinterpret_cast<NativeMethod>(is_primary_worker_thread_004043a0),
    reinterpret_cast<NativeMethod>(run_transport_socket_base_00450f90),
    reinterpret_cast<NativeMethod>(delete_transport_socket_base_00450f50),
    reinterpret_cast<NativeMethod>(worker_signal_00440080),
    reinterpret_cast<NativeMethod>(transport_socket_base_one_arg_004233f0),
    reinterpret_cast<NativeMethod>(transport_socket_base_one_arg_004233f0),
    reinterpret_cast<NativeMethod>(transport_socket_base_one_arg_004233f0),
    reinterpret_cast<NativeMethod>(worker_noop_00402370),
    reinterpret_cast<NativeMethod>(transport_socket_needs_thread_00401eb0),
};

void* __fastcall delete_transport_socket_simple_00438a40(TransportSocketSimple* socket, void*, unsigned flags);
NativeMethod const transport_socket_simple_vtable_004a924c[]{
    reinterpret_cast<NativeMethod>(launch_primary_worker_00404340),
    reinterpret_cast<NativeMethod>(join_primary_worker_00404390),
    reinterpret_cast<NativeMethod>(is_primary_worker_thread_004043a0),
    reinterpret_cast<NativeMethod>(run_transport_socket_simple_00451640),
    reinterpret_cast<NativeMethod>(delete_transport_socket_simple_00438a40),
    reinterpret_cast<NativeMethod>(worker_signal_00440080),
    reinterpret_cast<NativeMethod>(add_transport_socket_operation_00451360),
    reinterpret_cast<NativeMethod>(remove_transport_socket_operation_00451420),
    reinterpret_cast<NativeMethod>(pump_transport_socket_simple_00451530),
    reinterpret_cast<NativeMethod>(clear_transport_socket_simple_004511e0),
    reinterpret_cast<NativeMethod>(transport_socket_needs_thread_00401eb0),
};

void destroy_transport_socket_base_00450f70(void* socket) {
    field<NativeMethod const*, 0>(socket) = transport_socket_base_vtable_004a95c0;
    DeleteCriticalSection(&field<CRITICAL_SECTION, 0x18>(socket));
    destroy_worker_base_00440010(socket);
}

void* __fastcall delete_transport_socket_simple_00438a40(TransportSocketSimple* socket, void*, unsigned flags) {
    {
        socket->thread.methods = transport_socket_simple_vtable_004a924c;
        UpdaterCleanup base{[&] { destroy_transport_socket_base_00450f70(socket); }};
        UpdaterCleanup tree{[&] { destroy_transport_index(socket->operations); }};
        clear_transport_socket_simple_004511e0(socket);
    }
    if (flags & 1) crt_free_0048f17d(socket);
    return socket;
}

TransportSocketSimple* allocate_transport_socket_simple(BYTE treePolicy) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(TransportSocketSimple));
    if (!storage) return nullptr;
    auto* const socket = ::new (storage) TransportSocketSimple;
    UpdaterCleanup allocation{[&] { crt_free_0048f17d(socket); }};
    construct_worker_base_0043ff90(socket);
    socket->thread.methods = worker_thread_vtable_004a9314;
    InitializeCriticalSection(&socket->lock);
    socket->thread.methods = transport_socket_base_vtable_004a95c0;
    socket->callerPumps = 0;
    UpdaterCleanup base{[&] { destroy_transport_socket_base_00450f70(socket); }};
    socket->operations.allocator = socket->operations.comparator = treePolicy;
    construct_index_sentinels(socket->operations);
    socket->thread.methods = transport_socket_simple_vtable_004a924c;
    base.dismiss();
    allocation.dismiss();
    return socket;
}

// The live arrays preserve insertion order until removal swaps in the last element.
template<class T>
void reserve_transport_socket_array_00452520(TransportSocketArray<T>& array, int capacity) {
    if (capacity <= array.capacity) return;
    auto* const old = array.data;
    array.data = static_cast<T*>(cpp_allocate_0048c65e(sizeof(T) * capacity));
    if (array.count) std::memcpy(array.data, old, sizeof(T) * array.count);
    crt_free_0048f17d(old);
    array.capacity = capacity;
}

template<class T>
void append_transport_socket_array(TransportSocketArray<T>& array, T value) {
    if (array.count == array.capacity)
        reserve_transport_socket_array_00452520(array, (std::max)(32, array.capacity * 2));
    array.data[array.count++] = value;
}

TransportInterestMap::Node* find_transport_interest_00479070(const TransportInterestMap& tree, SOCKET handle) {
    for (auto* node = tree.header->parent; node != tree.nil; node = node->child(handle > node->key))
        if (handle == node->key) return node;
    return tree.header;
}

TransportInterestMap::Node* insert_transport_interest(TransportInterestMap& tree, SOCKET handle, Ref operation) {
    using Node = TransportInterestMap::Node;
    auto* parent = tree.header;
    bool toRight = false;
    for (auto* node = parent->parent; node != tree.nil; node = node->child(toRight)) {
        if (handle == node->key) return node;
        parent = node;
        toRight = handle > node->key;
    }
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(Node))) Node{
        tree.nil, parent, tree.nil, handle, retain(operation), 0, 0};
    if (parent == tree.header) tree.header->parent = tree.header->left = tree.header->right = node;
    else {
        parent->child(toRight) = node;
        if (parent == tree.header->child(toRight)) tree.header->child(toRight) = node;
    }
    ++tree.count;
    tree.balance_insert(node);
    return node;
}

TransportInterestMap::Node* erase_transport_interest_00452c60(
    TransportInterestMap& tree, TransportInterestMap::Node* node) {
    auto* const next = unlink_index_node(tree, node);
    release(node->entry);
    crt_free_0048f17d(node);
    --tree.count;
    return next;
}

constexpr DWORD transport_socket_wake_packet_004c1e60 = 1;
char transport_socket_received_wake_004c8e68;

void __fastcall signal_transport_socket_ex_00452110(TransportSocketEx* scheduler) {
    send_native_socket_0044de60(*scheduler->wake,
        reinterpret_cast<const char*>(&transport_socket_wake_packet_004c1e60), 1, nullptr);
}

// The current channel's node belongs to the caller's iterator or replacement.
void remove_transport_socket_interests_00451fa0(TransportSocketEx& scheduler, Ref operation, int currentChannel) {
    EnterCriticalSection(&scheduler.lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&scheduler.lock); }};
    const ScopedText retained{retain(operation)};
    auto& fields = field<TransportInterestFields, 0x48>(operation);
    for (int channel = 0; channel != 3; ++channel) {
        auto& index = fields.indices[channel];
        if (!fields.interests[channel] || index < 0) continue;
        auto& handles = scheduler.handles[channel];
        auto& owners = scheduler.owners[channel];
        if (channel != currentChannel) {
            auto& tree = scheduler.operations[channel];
            auto* const node = find_transport_interest_00479070(tree, handles.data[index]);
            if (node != tree.header) erase_transport_interest_00452c60(tree, node);
        }
        const int last = handles.count - 1;
        if (index != last) {
            std::swap(handles.data[index], handles.data[last]);
            std::swap(owners.data[index], owners.data[last]);
            field<TransportInterestFields, 0x48>(owners.data[index]).indices[channel] = index;
        }
        --handles.count;
        --owners.count;
        index = -1;
    }
    field<BYTE, 0x44>(operation) = 0;
    method<Method, 0x14>(&scheduler)(&scheduler);
}

void __fastcall remove_transport_socket_ex_00451f90(TransportSocketEx* scheduler, void*, Ref operation) {
    remove_transport_socket_interests_00451fa0(*scheduler, operation, -1);
}

void __fastcall add_transport_socket_ex_00451d30(TransportSocketEx* scheduler, void*, Ref operation) {
    EnterCriticalSection(&scheduler->lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&scheduler->lock); }};
    auto& fields = field<TransportInterestFields, 0x48>(operation);
    const auto handle = fields.socket->handle;
    for (int channel = 0; channel != 3; ++channel) {
        if (!fields.interests[channel]) continue;
        auto& tree = scheduler->operations[channel];
        const auto oldCount = tree.count;
        TransportInterestMap::Node* node;
        {
            const ScopedText temporary{retain(operation)};
            const ScopedText pair{retain(temporary.object)};
            node = insert_transport_interest(tree, handle, pair.object);
        }
        if (tree.count == oldCount) {
            kill_transport_operation_0043c840(node->entry, nullptr, 1);
            remove_transport_socket_interests_00451fa0(*scheduler, node->entry, channel);
            assign_reference(node->entry, operation);
        }
        node = insert_transport_interest(tree, handle, nullptr);
        assign_reference(node->entry, operation);
        fields.indices[channel] = scheduler->handles[channel].count;
        append_transport_socket_array(scheduler->handles[channel], handle);
        append_transport_socket_array(scheduler->owners[channel], operation);
    }
    field<BYTE, 0x44>(operation) = 1;
    method<Method, 0x14>(scheduler)(scheduler);
}

// Winsock consumes a count followed by as many handles as the live array can hold.
SOCKET* transport_select_handles(fd_set* set) {
    return reinterpret_cast<SOCKET*>(reinterpret_cast<char*>(set) + offsetof(fd_set, fd_array));
}

void __fastcall pump_transport_socket_ex_00452130(TransportSocketEx* scheduler, void*, DWORD timeout) {
    {
        EnterCriticalSection(&scheduler->lock);
        UpdaterCleanup unlock{[&] { LeaveCriticalSection(&scheduler->lock); }};
        for (int channel = 0; channel != 3; ++channel) {
            auto& snapshot = scheduler->snapshots[channel];
            const auto& handles = scheduler->handles[channel];
            if (snapshot.capacity < handles.capacity) {
                crt_free_0048f17d(snapshot.storage);
                snapshot.storage = static_cast<fd_set*>(
                    cpp_allocate_0048c65e(offsetof(fd_set, fd_array) + sizeof(SOCKET) * handles.capacity));
                snapshot.selected = snapshot.storage;
                snapshot.capacity = handles.capacity;
            }
            std::memcpy(transport_select_handles(snapshot.selected), handles.data, sizeof(SOCKET) * handles.count);
            snapshot.selected->fd_count = handles.count;
        }
    }

    const timeval limit{static_cast<LONG>(timeout / 1000), static_cast<LONG>((timeout % 1000) * 1000)};
    const int ready = select(0, scheduler->snapshots[0].selected, scheduler->snapshots[1].selected,
        scheduler->snapshots[2].selected, &limit);
    if (!ready) return;
    {
        EnterCriticalSection(&scheduler->lock);
        UpdaterCleanup unlock{[&] { LeaveCriticalSection(&scheduler->lock); }};
        for (int channel = 0; channel != 3; ++channel) {
            auto& tree = scheduler->operations[channel];
            if (ready < 0) {
                for (auto* node = tree.header->left; node != tree.header;) {
                    if (poll_transport_socket_operation_00450fb0(node->entry)) {
                        remove_transport_socket_interests_00451fa0(*scheduler, node->entry, channel);
                        node = erase_transport_interest_00452c60(tree, node);
                    } else {
                        node = next_index_node(node);
                    }
                }
                continue;
            }
            auto* const set = scheduler->snapshots[channel].selected;
            const auto* const handles = transport_select_handles(set);
            for (u_int index = 0; index < set->fd_count; ++index) {
                auto* const node = find_transport_interest_00479070(tree, handles[index]);
                if (node == tree.header || !poll_transport_socket_operation_00450fb0(node->entry)) continue;
                remove_transport_socket_interests_00451fa0(*scheduler, node->entry, channel);
                erase_transport_interest_00452c60(tree, node);
            }
        }
    }
    if (ready > 0) {
        while (!receive_native_socket_0044df80(*scheduler->wake, &transport_socket_received_wake_004c8e68,
                                               1, nullptr)) {}
    }
}

void __fastcall clear_transport_socket_ex_00451b70(TransportSocketEx* scheduler) {
    for (int channel = 0; channel != 3; ++channel) {
        auto& tree = scheduler->operations[channel];
        for (auto* node = tree.header->left; node != tree.header; node = next_index_node(node)) {
            auto& queued = field<BYTE, 0x44>(node->entry);
            if (!queued) continue;
            queued = 0;
            kill_transport_operation_0043c840(node->entry, nullptr, 1);
        }
        clear_transport_index(tree);
        if (channel) {
            scheduler->handles[channel].count = 0;
            scheduler->owners[channel].count = 0;
        }
    }
    // Read entry zero is the wake socket; it is never in an operation map.
    reserve_transport_socket_array_00452520(scheduler->handles[0], 1);
    scheduler->handles[0].count = 1;
    reserve_transport_socket_array_00452520(scheduler->owners[0], 1);
    scheduler->owners[0].count = 1;
}

void* __fastcall delete_transport_socket_ex_00451970(TransportSocketEx*, void*, unsigned);
NativeMethod const transport_socket_ex_vtable_004a95f0[]{
    reinterpret_cast<NativeMethod>(launch_primary_worker_00404340),
    reinterpret_cast<NativeMethod>(join_primary_worker_00404390),
    reinterpret_cast<NativeMethod>(is_primary_worker_thread_004043a0),
    reinterpret_cast<NativeMethod>(run_transport_socket_base_00450f90),
    reinterpret_cast<NativeMethod>(delete_transport_socket_ex_00451970),
    reinterpret_cast<NativeMethod>(signal_transport_socket_ex_00452110),
    reinterpret_cast<NativeMethod>(add_transport_socket_ex_00451d30),
    reinterpret_cast<NativeMethod>(remove_transport_socket_ex_00451f90),
    reinterpret_cast<NativeMethod>(pump_transport_socket_ex_00452130),
    reinterpret_cast<NativeMethod>(clear_transport_socket_ex_00451b70),
    reinterpret_cast<NativeMethod>(transport_socket_needs_thread_00401eb0),
};
static_assert(sizeof(transport_socket_ex_vtable_004a95f0) == 0x2c);

void destroy_transport_socket_ex_maps(TransportSocketEx& scheduler, int maps) {
    while (maps) destroy_transport_index(scheduler.operations[--maps]);
}

void destroy_transport_socket_ex_arrays(TransportSocketEx& scheduler) {
    UpdaterCleanup arrays{[&] {
        for (int channel = 2; channel >= 0; --channel) crt_free_0048f17d(scheduler.owners[channel].data);
        for (int channel = 2; channel >= 0; --channel) crt_free_0048f17d(scheduler.handles[channel].data);
    }};
    for (int channel = 2; channel >= 0; --channel) crt_free_0048f17d(scheduler.snapshots[channel].storage);
    release(scheduler.wake);
}

void* __fastcall delete_transport_socket_ex_00451970(TransportSocketEx* scheduler, void*, unsigned flags) {
    scheduler->thread.methods = transport_socket_ex_vtable_004a95f0;
    {
        UpdaterCleanup base{[&] { destroy_transport_socket_base_00450f70(scheduler); }};
        UpdaterCleanup maps{[&] { destroy_transport_socket_ex_maps(*scheduler, 3); }};
        UpdaterCleanup arrays{[&] { destroy_transport_socket_ex_arrays(*scheduler); }};
        clear_transport_socket_ex_00451b70(scheduler);
        stop_transport_winsock_0044d6b0();
    }
    if (flags & 1) crt_free_0048f17d(scheduler);
    return scheduler;
}

void __fastcall start_transport_core_00438c30(UpdateTransport* transport) {
    if (transport->started) return;
    transport->started = 1;
    write_transport_version_file_00438b60(*transport);
    if (!transport->socketThread) transport->socketThread = allocate_transport_socket_simple(0);
    auto* const socket = transport->socketThread;
    field<BYTE, 0x30>(socket) = !transport->separateSchedulerThreads;
    if (transport->separateSchedulerThreads) {
        if (method<BYTE (__thiscall*)(void*), 0x28>(socket)(socket)) start_worker(socket);
        start_worker(&transport->timer);
    }
    if (transport->separatePumpThread) start_worker(&transport->pumpThread);
}

void __fastcall stop_transport_core_00438d70(UpdateTransport* transport) {
    if (!transport->started) return;
    transport->started = 0;
    stop_worker_00440050(&transport->pumpThread, false);
    stop_worker_00440050(&transport->timer, false);
    stop_worker_00440050(transport->socketThread, false);
    join_worker_if_other_thread_004400a0(&transport->pumpThread);
    join_worker_if_other_thread_004400a0(&transport->timer);
    join_worker_if_other_thread_004400a0(transport->socketThread);
    clear_transport_timer_0043db30(transport->timer);
    method<Method, 0x24>(transport->socketThread)(transport->socketThread);
    clear_transport_queue_0043ce70(transport->queue);
}

void __fastcall run_transport_pump_thread_00439020(TransportThread* thread) {
    auto* const transport = default_update_transport_004c8d9c;
    do { pump_transport_core_00438e10(transport, nullptr, 20, 0); } while (!thread->stopped);
}

void* __fastcall delete_transport_thread_00438a20(TransportThread* thread, void*, unsigned flags) {
    destroy_worker_base_00440010(thread);
    if (flags & 1) crt_free_0048f17d(thread);
    return thread;
}

NativeMethod const transport_pump_thread_vtable_004a928c[]{
    reinterpret_cast<NativeMethod>(launch_primary_worker_00404340),
    reinterpret_cast<NativeMethod>(join_primary_worker_00404390),
    reinterpret_cast<NativeMethod>(is_primary_worker_thread_004043a0),
    reinterpret_cast<NativeMethod>(run_transport_pump_thread_00439020),
    reinterpret_cast<NativeMethod>(delete_transport_thread_00438a20),
    reinterpret_cast<NativeMethod>(worker_signal_00440080),
};

void* __fastcall delete_transport_core_00438a00(UpdateTransport* transport, void*, unsigned flags);
NativeMethod const transport_core_vtable_004a927c[]{
    reinterpret_cast<NativeMethod>(delete_transport_core_00438a00),
    reinterpret_cast<NativeMethod>(start_transport_core_00438c30),
    reinterpret_cast<NativeMethod>(stop_transport_core_00438d70),
};

void* __fastcall delete_transport_core_00438a00(UpdateTransport* transport, void*, unsigned flags) {
    {
        transport->methods = transport_core_vtable_004a927c;
        UpdaterCleanup queue{[&] { destroy_transport_queue_0043cda0(transport->queue); }};
        UpdaterCleanup timer{[&] { destroy_transport_timer_0043da50(transport->timer); }};
        UpdaterCleanup sdkVersion{[&] { release_string(transport->sdkVersion); }};
        UpdaterCleanup versionPath{[&] { release_string(transport->versionPath); }};
        UpdaterCleanup pump{[&] { destroy_worker_base_00440010(&transport->pumpThread); }};
        stop_transport_core_00438d70(transport);
        if (auto* const socket = transport->socketThread) method<DeleteMethod, 0x10>(socket)(socket, 1);
        stop_transport_winsock_0044d6b0();
        default_update_transport_004c8d9c = nullptr;
    }
    if (flags & 1) crt_free_0048f17d(transport);
    return transport;
}
}

void __cdecl add_default_socket_interest_00438fd0(Ref operation) {
    if (auto* const transport = default_update_transport_004c8d9c; transport && transport->started) {
        auto* const scheduler = default_update_transport_004c8d9c->socketThread;
        method<void (__thiscall*)(void*, Ref), 0x18>(scheduler)(scheduler, operation);
    } else {
        kill_transport_operation_0043c840(operation, nullptr, 1);
    }
}

void __cdecl remove_default_socket_interest_00439000(Ref operation) {
    if (auto* const transport = default_update_transport_004c8d9c; transport && transport->started) {
        auto* const scheduler = default_update_transport_004c8d9c->socketThread;
        method<void (__thiscall*)(void*, Ref), 0x1c>(scheduler)(scheduler, operation);
    }
}

void __fastcall start_socket_operation_00450ec0(Ref operation) {
    if (!field<TransportInterestFields, 0x48>(operation).socket)
        set_transport_operation_status_0043c880(operation, nullptr, 0x186b5);
    auto result = method<DWORD (__thiscall*)(Ref), 0xc>(operation)(operation);
    if (result == transport_timed_out) {
        if (field<DWORD, 0x30>(operation) == 1) {
            add_default_socket_interest_00438fd0(operation);
            return;
        }
        result = method<DWORD (__thiscall*)(Ref), 0x10>(operation)(operation);
    }
    set_transport_operation_status_0043c880(operation, nullptr, result);
}

void __fastcall cleanup_socket_operation_00450f10(Ref operation) {
    if (field<BYTE, 0x44>(operation)) remove_default_socket_interest_00439000(operation);
}

// 00451660: ECX is the 0xE0 allocation, no stack arguments, EAX returns this.
void* __fastcall construct_socket_thread_ex_00451660(void* storage) {
    auto* const scheduler = ::new (storage) TransportSocketEx;
    construct_worker_base_0043ff90(scheduler);
    scheduler->thread.methods = worker_thread_vtable_004a9314;
    InitializeCriticalSection(&scheduler->lock);
    scheduler->thread.methods = transport_socket_base_vtable_004a95c0;
    scheduler->callerPumps = 0;
    UpdaterCleanup base{[&] { destroy_transport_socket_base_00450f70(scheduler); }};
    int constructedMaps = 0;
    UpdaterCleanup maps{[&] { destroy_transport_socket_ex_maps(*scheduler, constructedMaps); }};
    for (auto& tree : scheduler->operations) {
        tree.allocator = tree.comparator = 0;
        construct_index_sentinels(tree);
        ++constructedMaps;
    }
    for (auto& handles : scheduler->handles) handles = {};
    for (auto& owners : scheduler->owners) owners = {};
    scheduler->wake = nullptr;
    for (auto& snapshot : scheduler->snapshots) snapshot = {};
    UpdaterCleanup arrays{[&] { destroy_transport_socket_ex_arrays(*scheduler); }};
    scheduler->thread.methods = transport_socket_ex_vtable_004a95f0;
    start_transport_winsock_0044d670();

    scheduler->wake = retain(allocate_native_socket(1));
    TransportSocketAddress endpoint;
    local_native_socket_address_0044ebc0(endpoint);
    UpdaterCleanup address{[&] { release_string(endpoint.host); }};
    endpoint.address.sin_port = htons(0);
    // Stock passes a null wake owner through on allocation failure and does not test
    // the socket statuses. It binds and connects the same socket to its own local address.
    bind_native_socket_0044d8c0(*scheduler->wake, endpoint, 0);
    endpoint.address.sin_port = htons(native_socket_port_0044d620(*scheduler->wake));
    connect_native_socket_0044da90(*scheduler->wake, endpoint);
    for (int channel = 0; channel != 3; ++channel) {
        reserve_transport_socket_array_00452520(scheduler->handles[channel], 64);
        reserve_transport_socket_array_00452520(scheduler->owners[channel], 64);
    }
    append_transport_socket_array(scheduler->handles[0], scheduler->wake->handle);
    append_transport_socket_array(scheduler->owners[0], Ref{});
    arrays.dismiss();
    maps.dismiss();
    base.dismiss();
    return scheduler;
}

// 00438850, ECX = storage and three byte arguments in stack words (RET 0C).
UpdateTransport* __fastcall construct_update_transport_00438850(
    void* storage, void*, BYTE separatePumpThread, BYTE separateSchedulerThreads, BYTE extendedSocket) {
    auto* const transport = ::new (storage) UpdateTransport;
    construct_transport_queue_0043cca0(transport->queue);
    UpdaterCleanup queue{[&] { destroy_transport_queue_0043cda0(transport->queue); }};
    construct_transport_timer_0043d840(transport->timer);
    UpdaterCleanup timer{[&] { destroy_transport_timer_0043da50(transport->timer); }};
    transport->sdkVersion = {separatePumpThread, nullptr, 0, 0};
    UpdaterCleanup sdkVersion{[&] { release_string(transport->sdkVersion); }};
    transport->versionPath = {separatePumpThread, nullptr, 0, 0};
    UpdaterCleanup versionPath{[&] { release_string(transport->versionPath); }};
    construct_worker_base_0043ff90(&transport->pumpThread);
    transport->pumpThread.methods = transport_pump_thread_vtable_004a928c;
    UpdaterCleanup pump{[&] { destroy_worker_base_00440010(&transport->pumpThread); }};
    transport->methods = transport_core_vtable_004a927c;

    // 00438770 publishes the default before startup. The CRT publishes the worker pointer later.
    constexpr char sdkVersionText[] = "wonapi121401";
    auto& version = transport->sdkVersion;
    grow_counted_string(version, sizeof sdkVersionText - 1);
    std::memcpy(version.bytes, sdkVersionText, sizeof sdkVersionText);
    version.length = sizeof sdkVersionText - 1;
    default_update_transport_004c8d9c = transport;
    transport->started = 0;
    transport->separatePumpThread = 0;
    transport->separateSchedulerThreads = 1;
    transport->socketThread = nullptr;
    start_transport_winsock_0044d670();

    transport->separateSchedulerThreads = separateSchedulerThreads;
    transport->separatePumpThread = separatePumpThread;
    if (extendedSocket) {
        if (auto* const extended = cpp_allocate_0048c65e(0xe0)) {
            UpdaterCleanup releaseStorage{[&] { crt_free_0048f17d(extended); }};
            transport->socketThread = construct_socket_thread_ex_00451660(extended);
            releaseStorage.dismiss();
        }
    } else {
        transport->socketThread = allocate_transport_socket_simple(separatePumpThread);
    }
    start_transport_core_00438c30(transport);
    pump.dismiss();
    versionPath.dismiss();
    sdkVersion.dismiss();
    timer.dismiss();
    queue.dismiss();
    return transport;
}

// 00438E10 runs at least once, even with a zero budget.
void __fastcall pump_transport_core_00438e10(UpdateTransport* transport, void*, DWORD timeout, int count) {
    const auto started = GetTickCount();
    DWORD elapsed = 0;
    do {
        const DWORD remaining = timeout - elapsed;
        if (transport->separateSchedulerThreads) {
            dispatch_transport_queue_0043d090(transport->queue, remaining, count);
        } else {
            const auto delay = (std::min)(transport_timer_delay_0043ded0(transport->timer), remaining);
            auto* const socket = transport->socketThread;
            method<void (__thiscall*)(void*, DWORD), 0x20>(socket)(socket, delay);
            pump_transport_timer_0043dd60(transport->timer);
            dispatch_transport_queue_0043d090(transport->queue, 0, count);
        }
        elapsed = GetTickCount() - started;
    } while (elapsed < timeout);
}

// 0043CF10 holds the queue lock through the insertion and signal.
void __fastcall queue_socket_operation_0043cf10(void* queue, void*, Ref operation) {
    auto& lock = field<CRITICAL_SECTION, 4>(queue);
    EnterCriticalSection(&lock);
    UpdaterCleanup unlock{[&] { LeaveCriticalSection(&lock); }};
    if (operation == field<Ref, 0x30>(queue) &&
        (field<DWORD, 0x34>(operation) != 0x186a0 || field<BYTE, 0x34>(queue)))
        return;

    auto& list = field<UpdaterList<TransportWorkNode>, 0x24>(queue);
    {
        const ScopedText pending{retain(operation)};
        auto* const head = list.head;
        auto* const last = head->previous;
        auto* const node = ::new (cpp_allocate_0048c65e(sizeof(TransportWorkNode))) TransportWorkNode;
        node->next = head;
        node->previous = last;
        head->previous = node;
        node->previous->next = node;
        node->operation = retain(pending.object);
        ++list.count;
    }
    if (list.count == 1) SetEvent(field<HANDLE, 0x20>(queue));
}

// 00438F60 reads the default instance again after the started check at 00438DF0.
void __cdecl queue_default_socket_operation_00438f60(Ref operation) {
    auto* const current = default_update_transport_004c8d9c;
    if (current && field<volatile BYTE, 0x9c>(current)) {
        auto* const queue = &field<std::byte, 4>(default_update_transport_004c8d9c);
        queue_socket_operation_0043cf10(queue, nullptr, operation);
    }
}

Ref update_control_004c8db8;
void* update_control_workers_004c8f10;

namespace {

extern NativeMethod const update_control_vtable_004a9374[44];
void set_component_visible_00405ee0(Ref, BYTE);

struct UpdateControlListenerNode {
    UpdateControlListenerNode *next, *previous;
    void* callback; // Borrowed; 00402210 frees only the list nodes.
};
static_assert(sizeof(UpdateControlListenerNode) == 0xc);

struct UpdateControlListeners {
    UpdaterList<UpdateControlListenerNode> list;

    UpdateControlListeners() { construct_updater_list(list, 0); }
    ~UpdateControlListeners() {
        clear_updater_list(list, [](UpdateControlListenerNode&) {});
        free_updater_list_head(list);
    }
};

struct UpdateControlRequest {
    UpdateControlListeners listeners;
    ScopedText operation, text;

    // 00453CC0 replaces the initial text with a fresh narrow copy.
    UpdateControlRequest(bool seed)
        : operation{nullptr}, text{seed ? retain(get_command_seed()) : nullptr} {
        ScopedText initial{retain(allocate_text([](void* storage) {
            return construct_narrow_text_0041ba00(storage, reader_tag_text_004c8950);
        }))};
        assign_reference(text.object, initial.object);
    }
};
static_assert(sizeof(UpdateControlRequest) == 0x14 &&
              offsetof(UpdateControlRequest, operation) == 0xc &&
              offsetof(UpdateControlRequest, text) == 0x10);

// 0043C840 / 0043C880 / 0043C860: publish cancellation under the operation lock.
void stop_update_control_operation(Ref operation) {
    kill_transport_operation_0043c840(operation, nullptr, 1);
}

struct UpdateControlWorkers {
    UpdateControlRequest requests[5];
    DWORD firstSelection, secondSelection;
    ScopedText firstSettings, secondSettings;
    BYTE flag74, stopping;

    // 004539C0 uses the same settings object as the updater context (00453BE0).
    UpdateControlWorkers()
        : requests{{true}, {true}, {true}, {false}, {true}},
          firstSettings{nullptr}, secondSettings{nullptr} {
        update_control_workers_004c8f10 = this;
        flag74 = 0;
        stopping = 0;
        firstSelection = 0xffffffffu;
        secondSelection = 0xffffffffu;
        assign_reference(firstSettings.object, allocate_server_context());
        assign_reference(secondSettings.object, allocate_server_context());
    }

    // 00453E90 / 00456390. Members release in reverse order after cancellation.
    ~UpdateControlWorkers() noexcept(false) {
        stopping = 1;
        for (auto& request : requests)
            if (request.operation.object) stop_update_control_operation(request.operation.object);
        update_control_workers_004c8f10 = nullptr;
    }
};
static_assert(sizeof(UpdateControlWorkers) == 0x78 &&
              offsetof(UpdateControlWorkers, firstSelection) == 0x64 &&
              offsetof(UpdateControlWorkers, secondSelection) == 0x68 &&
              offsetof(UpdateControlWorkers, firstSettings) == 0x6c &&
              offsetof(UpdateControlWorkers, secondSettings) == 0x70 &&
              offsetof(UpdateControlWorkers, stopping) == 0x75);

struct UpdateControlPages {
    ScopedText page[9];
};
static_assert(sizeof(UpdateControlPages) == 0x24 && 0xcc + sizeof(UpdateControlWorkers) == 0x144);

// 00442F00 returns a borrowed page only for indices 1 through 9.
Ref current_update_page(Ref control) {
    const auto index = field<DWORD, 0x94>(control) - 1u;
    return index < 9 ? field<UpdateControlPages, 0x9c>(control).page[index].object : nullptr;
}

struct UpdateControlPageSpec {
    using Construct = Ref (__fastcall*)(void*, void*);
    using Activate = void (__fastcall*)(Ref, void*, BYTE);
    Construct construct;
    Activate activate;
    BYTE size;
    BYTE firstButton;
    BYTE secondButton;
};

constexpr UpdateControlPageSpec updateControlPages[] = {
    {construct_welcome_page_00466700, activate_welcome_page_004672e0, 0xa8, 0xa0, 0xa4},
    {construct_proxy_page_00464f80, activate_proxy_page_00466530, 0xb8, 0xb0, 0xb4},
    {construct_motd_page_00463d70, activate_motd_page_00464680, 0xa4, 0x9c, 0xa0},
    {construct_version_check_page_004626c0, activate_version_check_page_00463c40, 0xb4, 0xa4, 0xa8},
    {construct_optional_patch_page_00461950, activate_optional_patch_page_00462480, 0xa8, 0xa0, 0xa4},
    {construct_patch_details_page_0045faf0, activate_patch_details_page_00460520, 0xd0, 0x9c, 0xa0},
    {construct_host_selection_page_0045db10, activate_host_selection_page_0045f320, 0xb8, 0xa8, 0xac},
    {construct_download_page_00459ee0, activate_download_page_0045b990, 0xf0, 0xb0, 0xb4},
    {construct_web_launch_page_00459170, activate_web_launch_page_00459a50, 0xa4, 0, 0},
};

// 00442F80 runs all nine page handlers before changing the caption or invalidating.
void select_update_control_page_00442f80(Ref control, DWORD page) {
    auto& pages = field<UpdateControlPages, 0x9c>(control).page;
    for (DWORD i = 0; i < 9; ++i)
        updateControlPages[i].activate(pages[i].object, nullptr, page == i + 1);
    field<DWORD, 0x98>(control) = field<DWORD, 0x94>(control);
    field<DWORD, 0x94>(control) = page;
    refresh_secondary_page_00442c10(control, nullptr, page);
    method<Method, 0x60>(control)(control);
}

// 00427B10 with close=1 loads entries in ID order before closing only the stream.
void preload_update_control_resources(ResourceCollection& collection) {
    const auto* const end = field<IdIndexTree, 8>(&collection).header;
    for (auto* node = end->left; node != end; node = next_index_node(node))
        collection.load_entry_004282a0(node->entry, -1);
    field<ReaderStream, 0x30>(&collection).close_0043e110();
}

Ref update_control_button(Ref page, BYTE offset) {
    return *reinterpret_cast<Ref*>(reinterpret_cast<std::byte*>(page) + offset);
}

// 00442550 / 0049EF43: each allocation has its own unconstructed-storage cleanup.
void initialize_update_control_00442550(Ref control, RootView* container) {
    auto& reader = *context_reader(context_004345e0());
    preload_update_control_resources(reader.builtInResources);
    preload_update_control_resources(reader.languageResources);
    preload_update_control_resources(reader.customResources);

    auto& pages = field<UpdateControlPages, 0x9c>(control).page;
    const auto addPage = [&](unsigned i) {
        const auto& spec = updateControlPages[i];
        auto& page = pages[i].object;
        assign_reference(page, allocate_view(spec.size, [&](void* storage) {
            return spec.construct(storage, nullptr);
        }));
        insert_root_handler_004066d0(container, nullptr, page, 3, container, 0, 0, 0, 0);
        select_root_handler_00406e40(container, nullptr, page);
        set_component_visible_00405ee0(page, 0);
        return page;
    };

    auto* const welcome = addPage(0);
    LONG firstWidth = field<LONG, 0x18>(update_control_button(welcome, updateControlPages[0].firstButton));
    LONG secondWidth = field<LONG, 0x18>(update_control_button(welcome, updateControlPages[0].secondButton));
    // Proxy through Download use their first button for both maxima.
    for (unsigned i = 1; i < 8; ++i) {
        const auto page = addPage(i);
        const LONG width = field<LONG, 0x18>(update_control_button(page, updateControlPages[i].firstButton));
        firstWidth = (std::max)(firstWidth, width);
        secondWidth = (std::max)(secondWidth, width);
    }
    addPage(8); // WebLaunch does not contribute a maximum.

    const auto resize = [](Ref button, LONG width) {
        set_view_extent_004057f0(button, width, field<LONG, 0x1c>(button), true);
    };
    for (unsigned i = 0; i < 8; ++i) {
        auto* const page = pages[i].object;
        const auto& spec = updateControlPages[i];
        resize(update_control_button(page, spec.firstButton), firstWidth);
        resize(update_control_button(page, spec.secondButton), i == 5 ? firstWidth : secondWidth);
    }
    select_update_control_page_00442f80(control, 1);
}

void destroy_update_control_00442320(Ref control) {
    field<NativeMethod const*, 0>(control) = update_control_vtable_004a9374;
    update_control_004c8db8 = nullptr;
    field<void (__cdecl*)(), 0xc0>(control) = nullptr;
    UpdaterCleanup container{[&] { destroy_container_00406550(reinterpret_cast<RootView*>(control)); }};
    UpdaterCleanup pages{[&] { field<UpdateControlPages, 0x9c>(control).~UpdateControlPages(); }};
    field<UpdateControlWorkers, 0xcc>(control).~UpdateControlWorkers();
}

void* __fastcall delete_update_control_00442300(Ref control, void*, unsigned flags) {
    destroy_update_control_00442320(control);
    if (flags & 1u) crt_free_0048f17d(control);
    return control;
}

// 00442530 snapshots the selected page before publishing the caption callback.
void set_update_control_caption_00442530(Ref control, CaptionCallback caption) {
    const auto page = field<DWORD, 0x94>(control);
    field<CaptionCallback, 0xc4>(control) = caption;
    refresh_secondary_page_00442c10(control, nullptr, page);
}

} // namespace

Ref get_update_control_00442230() { return update_control_004c8db8; }

// 00442240 / 004B5210: a failed page initializer unwinds members, not this destructor.
Ref construct_secondary_handler_00442240(void* storage) {
    auto* const base = construct_root_view_00406210(storage);
    UpdaterCleanup container{[&] { destroy_container_00406550(base); }};
    auto* const control = static_cast<Ref>(storage);
    auto* const pages = ::new (&field<std::byte, 0x9c>(control)) UpdateControlPages{};
    UpdaterCleanup pageOwners{[&] { pages->~UpdateControlPages(); }};
    auto* const workers = ::new (&field<std::byte, 0xcc>(control)) UpdateControlWorkers;
    UpdaterCleanup workerOwner{[&] { workers->~UpdateControlWorkers(); }};

    field<NativeMethod const*, 0>(control) = update_control_vtable_004a9374;
    update_control_004c8db8 = control;
    field<DWORD, 0x94>(control) = 0;
    field<DWORD, 0x98>(control) = 0;
    field<void (__cdecl*)(), 0xc0>(control) = nullptr;
    field<CaptionCallback, 0xc4>(control) = nullptr;
    field<DWORD, 0xc8>(control) = 0xffffffffu;
    initialize_update_control_00442550(control, base);
    workerOwner.dismiss();
    pageOwners.dismiss();
    container.dismiss();
    return control;
}

// 004036B0 removes the old children before attaching the new full-size view.
void attach_secondary_view_004036b0(void* view) {
    remove_window_view_0041e4c0(window_004c88f4, nullptr, nullptr);
    clear_root_children_00407190(field<RootView*, 0xa8>(window_004c88f4));
    auto* const root = field<RootView*, 0xa8>(window_004c88f4);
    set_view_frame_00405840(view, 0, 0, field<LONG, 0x18>(root), field<LONG, 0x1c>(root), true);
    auto* layout = allocate_view(sizeof(ViewLayout), [](void* storage) {
        return static_cast<ViewLayout*>(construct_view_layout_00426f90(storage, 0, 0, 100, 100));
    });
    replace_view_layout_00405bb0(view, layout);
    attach_window_view_0041e420(window_004c88f4, nullptr, static_cast<Ref>(view));
}

// 00403770 captures the primary size before allocating the secondary root and handler.
void prepare_secondary_view_00403770() {
    auto* const root = field<RootView*, 0xa8>(window_004c88f4);
    const auto width = field<LONG, 0x18>(root), height = field<LONG, 0x1c>(root);
    auto* view = allocate_view(0x94, construct_root_view_00406210);
    assign_reference(secondary_view_004c88f0, static_cast<void*>(view));
    set_view_extent_004057f0(secondary_view_004c88f0, width, height, true);
    ScopedText handler{retain(allocate_view(0x144, construct_secondary_handler_00442240))};
    auto* const secondary = static_cast<RootView*>(secondary_view_004c88f0);
    insert_root_handler_004066d0(secondary, nullptr, handler.object, 3, secondary, 0, 0, 0, 0);
    using Action = void (__cdecl*)();
    field<Action, 0xc0>(handler.object) = secondary_view_action_004034a0;
    set_update_control_caption_00442530(handler.object, set_secondary_caption_00403680);
    select_root_handler_00406e40(static_cast<RootView*>(secondary_view_004c88f0), nullptr, handler.object);
}

// Slot 54. The allocator byte comes from the high byte of the incoming ECX.
void __fastcall initialize_default_version_004397e0(std::uint32_t caller_word, void*) {
    auto& value = default_version_004c8da8;
    value.allocator = static_cast<BYTE>(caller_word >> 24);
    value.bytes = nullptr;
    value.length = 0;
    value.capacity = 0;
    fill_counted_text(value, "0.0.0.0");
    crt_register_exit_0048c6ea(release_default_version_004398e0);
}

// 00490297 leaves ECX alone between callbacks. The preceding registrar leaves
// a cleanup address below 01000000 in ECX on this fixed-base image.
void __cdecl start_counted_text_004397e0() { initialize_default_version_004397e0(0, nullptr); }

volatile BYTE counted_guard_004c8d58, counted_guard_004c8a50;
volatile BYTE counted_guard_004c91d0, counted_guard_004c91d1;

namespace {
void fill_startup_text(CountedString& value, const char* literal) {
    if (literal) fill_counted_text(value, literal);
}

void fill_startup_text(WideStartupString& value, const wchar_t* literal) {
    const auto length = static_cast<std::uint32_t>(std::wcslen(literal));
    if (length > 0x7ffffffdu) throw_string_length_0048c05b();
    grow_counted_string(value, length);
    std::memcpy(value.bytes, literal, (length + 1u) * sizeof(wchar_t));
    value.length = length;
}

template<auto& Owner, volatile BYTE* Guard, BYTE Mask>
void __cdecl finish_startup_counted_text() {
    if constexpr (Guard != nullptr) {
        const BYTE flags = *Guard;
        if (flags & Mask) return;
        *Guard = flags | Mask;
    }
    release_string(Owner);
}
}

#define START_TEXT(entry, type, owner, literal, guard, mask) \
    type owner; \
    void __cdecl start_counted_text_##entry() { \
        owner.allocator = 0; \
        owner.bytes = nullptr; \
        owner.length = owner.capacity = 0; \
        fill_startup_text(owner, literal); \
        crt_register_exit_0048c6ea(finish_startup_counted_text<owner, guard, mask>); \
    }
#define NARROW(entry, owner, text) START_TEXT(entry, CountedString, owner, text, nullptr, 0)
#define BLANK(entry, owner, guard, mask) START_TEXT(entry, CountedString, owner, nullptr, &guard, mask)

NARROW(00402380, startup_text_004c8900, "0.0.0.0")
NARROW(0040ee20, startup_text_004c8928, nullptr)
NARROW(0042e460, startup_text_004c8a30, "0.0.0.0")
NARROW(00430e80, startup_text_004c8b08, "0.0.0.0")
NARROW(00430fd0, patch_settings_path_004c8a58, "PatchSettings.cfg")
BLANK(00431160, startup_text_004c8a68, counted_guard_004c8d58, 0x01)
BLANK(00431200, startup_text_004c8a98, counted_guard_004c8d58, 0x02)
BLANK(004312a0, startup_text_004c8af8, counted_guard_004c8d58, 0x04)
BLANK(00431340, startup_text_004c8a78, counted_guard_004c8d58, 0x08)
BLANK(004313e0, startup_text_004c8ac8, counted_guard_004c8d58, 0x10)
BLANK(00431480, startup_text_004c8a88, counted_guard_004c8d58, 0x20)
BLANK(00431520, startup_text_004c8aa8, counted_guard_004c8d58, 0x40)
BLANK(004315c0, startup_text_004c8ab8, counted_guard_004c8d58, 0x80)
BLANK(00431660, startup_text_004c8ae8, counted_guard_004c8a50, 0x01)
BLANK(00431700, startup_text_004c8ad8, counted_guard_004c8a50, 0x02)
NARROW(00443400, startup_text_004c8e48, "0.0.0.0")
NARROW(00453330, startup_text_004c8ec0, "0.0.0.0")
START_TEXT(00453480, WideStartupString, patch_server_name_004c8ef0, L"Patch Server", nullptr, 0)
START_TEXT(004535d0, WideStartupString, patch_server_path_004c8f00, L"/SierraUp/Patch", nullptr, 0)
NARROW(00453720, updater_name_004c8ed0, "SierraUp")
NARROW(00453870, language_code_004c8ee0, "EN")
NARROW(00459c10, startup_text_004c8f28, "0.0.0.0")
NARROW(0045d9c0, startup_text_004c8f48, "0.0.0.0")
NARROW(0045f9a0, startup_text_004c8f60, "0.0.0.0")
NARROW(004674d0, startup_text_004c8f80, "0.0.0.0")
START_TEXT(0047daf0, CountedString, message_host_004c9178, "www.sierra.com", &counted_guard_004c91d1, 1)
START_TEXT(0047dc50, CountedString, message_path_004c9198, "/motd/", &counted_guard_004c91d1, 2)
BLANK(0047ea10, startup_text_004c9188, counted_guard_004c91d0, 1)
NARROW(0047eab0, proxy_file_name_004c91a8, "_wonwebproxy.txt")

#undef BLANK
#undef NARROW
#undef START_TEXT

// 0043C350 reads the four unsigned words of the fixed file version.
CountedString* read_file_version_0043c350(CountedString* output, const CountedString* path) {
    ScopedCountedString version([](CountedString& value) {
        value = {default_version_004c8da8.allocator, nullptr, 0, 0};
        assign_string_00404580(value, default_version_004c8da8, 0, 0xffffffffu);
    });
    const auto* filename = path->bytes ? path->bytes : "";
    DWORD ignored;
    const auto size = GetFileVersionInfoSizeA(filename, &ignored);
    void* data = nullptr;
    if (size) {
        data = cpp_allocate_0048c65e(size);
        void* result;
        UINT extent;
        if (GetFileVersionInfoA(filename, ignored, size, data) && VerQueryValueA(data, "\\", &result, &extent)) {
            const auto* version_info = static_cast<const VS_FIXEDFILEINFO*>(result);
            char text[24];
            wsprintfA(text, "%d.%d.%d.%d", HIWORD(version_info->dwFileVersionMS), LOWORD(version_info->dwFileVersionMS),
                HIWORD(version_info->dwFileVersionLS), LOWORD(version_info->dwFileVersionLS));
            fill_counted_text(version.value, text);
        }
    }
    crt_free_0048f17d(data);
    output->allocator = version.value.allocator;
    output->bytes = nullptr;
    output->length = 0;
    output->capacity = 0;
    assign_string_00404580(*output, version.value, 0, 0xffffffffu);
    return output;
}

// 0043C500 looks up the version of the current executable.
CountedString* executable_version_0043c500(CountedString* output) {
    char filename[MAX_PATH];
    filename[0] = '\0';
    GetModuleFileNameA(nullptr, filename, MAX_PATH);
    ScopedCountedString path([&](CountedString& value) {
        value = {0, nullptr, 0, 0};
        fill_counted_text(value, filename);
    });
    return read_file_version_0043c350(output, &path.value);
}

// 00439E50. A directory or wildcard match also counts.
BYTE probe_config_path_00439e50(const CountedString& path) {
    if (!path.length) return 0;
    WIN32_FIND_DATAA found;
    const auto search = FindFirstFileA(path.bytes ? path.bytes : "", &found);
    if (search == INVALID_HANDLE_VALUE) return 0;
    FindClose(search);
    return 1;
}

// 00425D70 retains the new wide text before publishing it.
TextReference* __thiscall TextReference::construct_00425d70(const char* bytes) {
    value = retain(allocate_text([bytes](void* storage) {
        return construct_narrow_text_0041ba00(storage, bytes);
    }));
    return this;
}

// 0040E8C0 releases the reference without clearing its slot.
void __thiscall TextReference::dispose_0040e8c0() const {
    release(value);
}

void copy_text_bytes_0041c0d0(Ref object, CountedString* result) {
    const auto& text = *reinterpret_cast<const WideText*>(object);
    // 0041C0E8 reads the low byte of the hidden result pointer.
    const auto allocator = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(result));
    ScopedCountedString converted([&](CountedString& value) {
        value = {allocator, nullptr, 0, 0};
        const auto length = text.length;
        if (reserve_counted_string(value, length)) {
            for (unsigned i = 0; i < length; ++i) {
                const auto unit = text.units[i];
                reinterpret_cast<unsigned char*>(value.bytes)[i] =
                    unit < 0x100 ? static_cast<unsigned char>(unit) : static_cast<unsigned char>('?');
            }
            value.length = length;
            value.bytes[length] = 0;
        }
    });
    result->allocator = allocator;
    result->bytes = nullptr;
    result->length = 0;
    result->capacity = 0;
    assign_string_00404580(*result, converted.value, 0, 0xffffffffu);
}

namespace {

WideStartupString copy_counted_wide_text(const WideText& source) {
    WideStartupString copy{};
    if (source.length) {
        grow_counted_string(copy, source.length);
        std::memcpy(copy.bytes, source.units, source.length * sizeof(wchar_t));
        copy.length = source.length;
        copy.bytes[copy.length] = 0;
    }
    return copy;
}

// 0041BB50 only folds units that fit in one byte.
void lowercase_resource_text(Ref object) {
    auto& text = *reinterpret_cast<WideText*>(object);
    for (unsigned i = 0; i < text.length; ++i) {
        auto& unit = text.units[i];
        if (unit < 0x100) unit = static_cast<wchar_t>(lower_float_character(unit));
    }
}

// 0041BE50.
void insert_resource_text(Ref object, unsigned index, Ref value) {
    auto& target = *reinterpret_cast<WideText*>(object);
    const auto& source = *reinterpret_cast<const WideText*>(value);
    const unsigned old_length = target.length;
    if (index > old_length) return;
    reserve_wide_text(target, old_length + source.length);
    target.length = static_cast<WORD>(old_length + source.length);
    target.units[target.length] = 0;
    if (index != old_length)
        std::memmove(target.units + index + source.length, target.units + index,
                     (old_length - index) * sizeof(wchar_t));
    if (source.length)
        std::memcpy(target.units + index, source.units, source.length * sizeof(wchar_t));
}

Ref make_resource_text(const char* bytes) {
    TextReference text;
    return text.construct_00425d70(bytes)->value;
}

// 0041C340 compares the stored units and length, not the terminating zero.
bool is_invalid_resource_text(Ref object) {
    const ScopedText invalid{make_resource_text("Invalid String")};
    const auto& left = *reinterpret_cast<const WideText*>(object);
    const auto& right = *reinterpret_cast<const WideText*>(invalid.object);
    return left.length == right.length &&
           std::memcmp(left.units, right.units, left.length * sizeof(wchar_t)) == 0;
}

// The collection's virtual slot (00428900 on 004A8F74) requests type 1.
Ref* read_collection_text(ResourceCollection& collection, Ref* output, unsigned id) {
    using ReadText = Ref* (__thiscall*)(ResourceCollection*, Ref*, unsigned);
    return method<ReadText, 0x10>(&collection)(&collection, output, id);
}

void replace_with_bytes(Ref& text, const TextReference& token, const char* bytes) {
    const ScopedText replacement{make_resource_text(bytes)};
    replace_resource_text_0043ac70(&text, &token.value, &replacement.object);
}

void replace_with_counted(Ref& text, const TextReference& token, const CountedString& value) {
    const ScopedText replacement{retain(allocate_text([&](void* storage) {
        return construct_counted_text_0041bac0(storage, value);
    }))};
    replace_resource_text_0043ac70(&text, &token.value, &replacement.object);
}

// 0042FC20, 0042FD60, 00403DB0 and 00448A10 make the same counted-string copy.
void copy_resource_context_string(CountedString& result, const CountedString& source) {
    result = {source.allocator, nullptr, 0, 0};
    assign_string_00404580(result, source, 0, 0xffffffffu);
}

// 00403540 constructs a fresh counted copy from context +0x1d0.
CountedString* __fastcall copy_secondary_update_path_00403540(
    const UpdaterContext* context, void*, CountedString* result) {
    copy_resource_context_string(*result, context->readerTag);
    return result;
}

// 0043A140 treats "." as a complete path and "..\\" / ".\\" as prefixes.
// It prepends the current directory to the prefixed forms without resolving "..".
CountedString* __cdecl expand_patch_folder_0043a140(CountedString* output, const CountedString& source) {
    ScopedCountedString expanded([&](CountedString& value) { copy_resource_context_string(value, source); });
    if (expanded.value.length && expanded.value.bytes[0] == '.') {
        char directory[MAX_PATH + 1]; // Includes room for the separator added by 0043A140.
        {
            // 0048DD67 calls the drive-zero branch of 0048DD8E under CRT lock 12.
            // Its destination is written only on success; 0043A140 ignores the result.
            char current[MAX_PATH];
            crt_lock_0048f5fe(12);
            const auto length = GetCurrentDirectoryA(MAX_PATH, current);
            if (length && length < MAX_PATH) std::memcpy(directory, current, length + 1);
            crt_unlock_0048f65f(12);
        }
        auto length = static_cast<std::uint32_t>(std::strlen(directory));
        if (length && directory[length - 1] != '\\') {
            directory[length++] = '\\';
            directory[length] = '\0';
        }
        // This is a borrowed byte span; counted assignment only reads its bytes and length.
        const CountedString prefix{0, directory, length, length};
        const auto prepend_directory = [&](const CountedString& tail) {
            // 00404CA0 constructs the prefix, appends the counted tail, then copies the result.
            ScopedCountedString joined([&](CountedString& value) { copy_resource_context_string(value, prefix); });
            if (tail.length) {
                auto& value = joined.value;
                if (tail.length > max_string_length - value.length) throw_string_length_0048c05b();
                const auto end = value.length + tail.length;
                reserve_counted_string(value, end);
                std::memcpy(value.bytes + value.length, tail.bytes, tail.length);
                value.length = end;
                value.bytes[end] = '\0';
            }
            const ScopedCountedString combined([&](CountedString& value) {
                copy_resource_context_string(value, joined.value);
            });
            assign_string_00404580(expanded.value, combined.value, 0, 0xffffffffu);
        };

        if (source.length == 1) {
            assign_string_00404580(expanded.value, prefix, 0, 0xffffffffu);
        } else if (source.length >= 3 && source.bytes[1] == '.' && source.bytes[2] == '\\') {
            prepend_directory(source);
        } else if (source.bytes[1] == '\\') {
            ScopedCountedString tail([&](CountedString& value) { copy_resource_context_string(value, source); });
            erase_counted_string(tail.value, 0, 2);
            prepend_directory(tail.value);
        }
    }
    copy_resource_context_string(*output, expanded.value);
    return output;
}

// 00433DB0 assigns the expanded path before ensuring a trailing backslash.
void __fastcall set_patch_folder_00433db0(UpdaterContext* context, void*, const CountedString& source) {
    auto& folder = field<CountedString, 0x24>(context);
    {
        const ScopedCountedString expanded([&](CountedString& value) {
            expand_patch_folder_0043a140(&value, source);
        });
        assign_string_00404580(folder, expanded.value, 0, 0xffffffffu);
    }
    if (folder.length && folder.bytes[folder.length - 1] != '\\') {
        const auto end = folder.length + 1;
        reserve_counted_string(folder, end);
        folder.bytes[folder.length] = '\\';
        folder.length = end;
        folder.bytes[end] = '\0';
    }
}

// 00433F00 uses the live context cache, populated from GetTempPathA when empty.
CountedString* __fastcall copy_patch_folder_00433f00(UpdaterContext* context, void*, CountedString* output) {
    auto& folder = field<CountedString, 0x24>(context);
    if (!folder.length) {
        char temp[MAX_PATH];
        GetTempPathA(MAX_PATH, temp); // The native caller does not test the returned length.
        const ScopedCountedString fallback([&](CountedString& value) {
            value = {0, nullptr, 0, 0};
            fill_counted_text(value, temp);
        });
        set_patch_folder_00433db0(context, nullptr, fallback.value);
    }
    copy_resource_context_string(*output, folder);
    return output;
}

// 0048DCE2 reads a signed decimal prefix. Its x86 accumulator wraps at 32 bits.
std::uint32_t parse_resource_decimal_0048dce2(const char* bytes) {
    auto next = [&] { return static_cast<unsigned char>(*bytes++); };
    auto unit = next();
    while (classify_float_character(unit, 8)) unit = next();
    const bool negative = unit == '-';
    if (negative || unit == '+') unit = next();
    std::uint32_t value = 0;
    while (classify_float_character(unit, 4)) {
        value = value * 10u + unit - '0';
        unit = next();
    }
    return negative ? 0u - value : value;
}

std::uint32_t parse_resource_text_decimal(Ref object) {
    const ScopedCountedString converted([&](CountedString& value) {
        copy_text_bytes_0041c0d0(object, &value);
    });
    const ScopedCountedString copy([&](CountedString& value) {
        copy_resource_context_string(value, converted.value);
    });
    return parse_resource_decimal_0048dce2(copy.value.bytes ? copy.value.bytes : "");
}

bool is_palette_digit(wchar_t unit) {
    return unit >= L'0' && unit <= L'9';
}

void discard_palette_prefix(Ref& object, bool digits) {
    for (;;) {
        const auto first = field<const wchar_t*, 8>(object)[0];
        if (!first || is_palette_digit(first) != digits) return;
        detach_shared_text(object);
        erase_wide_text_0041bd80(object, 0, 1);
    }
}

// 0043B7B0 tests for three digit runs. It does not check separators, ranges,
// or trailing text. The native tests use stored length after each scan.
bool __cdecl has_palette_components_0043b7b0(const Ref& source) {
    ScopedText text{retain(source)};
    discard_palette_prefix(text.object, false);
    bool present = field<WORD, 0xc>(text.object) != 0;
    for (unsigned i = 0; i != 2; ++i) {
        discard_palette_prefix(text.object, true);
        discard_palette_prefix(text.object, false);
        if (!field<WORD, 0xc>(text.object)) present = false;
    }
    return present;
}

// 0043B9E0 skips any signs before each run and does not mask the parts.
std::uint32_t __cdecl pack_palette_components_0043b9e0(const Ref& source) {
    ScopedText text{retain(source)};
    discard_palette_prefix(text.object, false);
    auto packed = parse_resource_text_decimal(text.object);
    for (unsigned i = 0; i != 2; ++i) {
        discard_palette_prefix(text.object, true);
        discard_palette_prefix(text.object, false);
        packed = (packed << 8) | parse_resource_text_decimal(text.object);
    }
    return packed;
}

bool resource_settings_text_equals(Ref object, Ref literal) {
    const auto& left = *reinterpret_cast<const WideText*>(object);
    const auto& right = *reinterpret_cast<const WideText*>(literal);
    return left.length == right.length &&
           (!left.length || std::memcmp(left.units, right.units, left.length * sizeof(wchar_t)) == 0);
}

void replace_resource_ports(Ref& text, UpdaterContext* context) {
    if (text->find_resource_text_0041c4c0(tcp_port_004c8a28.value, 0) == -1) return;
    const auto* servers = field<const ResourceServerList*, 0x94>(context);
    if (!servers) {
        replace_with_bytes(text, tcp_port_004c8a28, "<Unknown>");
        return;
    }

    char ports[1024] = "21, 15101";
    const DWORD bytes = servers->count * 2u + 4u;
    auto* seen = static_cast<WORD*>(cpp_allocate_0048c65e(bytes));
    std::memset(seen, 0, bytes);
    seen[0] = 21;
    seen[1] = 15101;
    unsigned count = 2;
    for (auto* server = servers->head->next; server != servers->head; server = server->next) {
        ScopedText address{retain(allocate_text([&](void* storage) {
            return construct_counted_text_0041bac0(storage, server->address);
        }))};
        const int colon = find_wide_character(address.object, L':');
        if (colon == -1) continue;
        detach_shared_text(address.object);
        erase_wide_text_0041bd80(address.object, 0, colon + 1);

        WORD port;
        {
            const ScopedCountedString converted([&](CountedString& value) {
                copy_text_bytes_0041c0d0(address.object, &value);
            });
            const ScopedCountedString copy([&](CountedString& value) {
                value = {converted.value.allocator, nullptr, 0, 0};
                assign_string_00404580(value, converted.value, 0, 0xffffffffu);
            });
            port = static_cast<WORD>(parse_resource_decimal_0048dce2(copy.value.bytes ? copy.value.bytes : ""));
        }
        bool duplicate = false;
        for (unsigned i = 0; i < count; ++i) {
            if (seen[i] == port) duplicate = true;
        }
        if (duplicate) continue;
        seen[count++] = port;
        char decimal[32];
        wsprintfA(decimal, count == 1 ? "%hd" : ", %hd", static_cast<int>(port));
        std::strcat(ports, decimal);
    }
    replace_with_bytes(text, tcp_port_004c8a28, ports);
    crt_free_0048f17d(seen);
}

} // namespace

// 0041C4C0 searches counted copies, including any embedded zero units.
int __thiscall Object::find_resource_text_0041c4c0(Ref token, unsigned start) {
    struct TextCopy {
        WideStartupString value;
        ~TextCopy() { release_string(value); }
    };
    const TextCopy text{copy_counted_wide_text(*reinterpret_cast<const WideText*>(this))};
    const TextCopy search{copy_counted_wide_text(*reinterpret_cast<const WideText*>(token))};
    const auto& source = text.value;
    const auto& needle = search.value;
    if (start > source.length || needle.length > source.length - start) return -1;
    if (!needle.length) return static_cast<int>(start);
    const auto last = source.length - needle.length;
    for (auto i = start; i <= last; ++i) {
        if (source.bytes[i] == needle.bytes[0] &&
            std::memcmp(source.bytes + i + 1, needle.bytes + 1, (needle.length - 1) * sizeof(wchar_t)) == 0)
            return static_cast<int>(i);
    }
    return -1;
}

// 0043AC70 restarts the folded search from zero after each change.
BYTE __cdecl replace_resource_text_0043ac70(Ref* text, const Ref* token, const Ref* replacement) {
    ScopedText folded_text{retain(*text)};
    detach_shared_text(folded_text.object);
    lowercase_resource_text(folded_text.object);
    ScopedText folded_token{retain(*token)};
    detach_shared_text(folded_token.object);
    lowercase_resource_text(folded_token.object);
    for (auto index = folded_text.object->find_resource_text_0041c4c0(folded_token.object, 0); index != -1;
         index = folded_text.object->find_resource_text_0041c4c0(folded_token.object, 0)) {
        const auto length = field<WORD, 0xc>(*token);
        detach_shared_text(*text);
        erase_wide_text_0041bd80(*text, index, length);
        detach_shared_text(*text);
        insert_resource_text(*text, index, *replacement);
        assign_reference(folded_text.object, *text);
        detach_shared_text(folded_text.object);
        lowercase_resource_text(folded_text.object);
    }
    return 0;
}

Ref* __cdecl format_resource_number_0043a610(Ref* output, int number) {
    const auto newText = [](const char* bytes) {
        return retain(allocate_text([bytes](void* storage) {
            return construct_narrow_text_0041ba00(storage, bytes);
        }));
    };
    if (!number) {
        *output = newText("0");
        return output;
    }
    if (number < 0) {
        ScopedText prefix{newText("-")};
        {
            ScopedText magnitude{nullptr};
            // Match x86 NEG, including the nonterminating recursion for INT_MIN.
            const auto negated = static_cast<int>(0u - static_cast<unsigned>(number));
            format_resource_number_0043a610(&magnitude.object, negated);
            const auto& source = *reinterpret_cast<const WideText*>(magnitude.object);
            const auto count = source.length;
            detach_shared_text(prefix.object);
            // 00409320 appends from offset zero.
            auto& target = *reinterpret_cast<WideText*>(prefix.object);
            const unsigned start = target.length;
            reserve_wide_text(target, start + count);
            target.length = static_cast<WORD>(start + count);
            target.units[target.length] = 0;
            std::memcpy(target.units + start, source.units, count * sizeof(wchar_t));
        }
        *output = retain(prefix.object);
        return output;
    }

    const int units = number % 1000;
    const int thousands = number / 1000 % 1000;
    const int millions = number / 1000000 % 1000;
    const int billions = number / 1000000000;
    crt_set_locale_0048dea0(0, reader_tag_text_004c8950); // Private LC_ALL, "".
    const int separator = static_cast<signed char>(crt_locale_conv_0048de9a()->monetaryThousandsSeparator[0]);
    char bytes[32];
    if (billions) {
        wsprintfA(bytes, "%d%c%03d%c%03d%c%03d", billions, separator, millions, separator, thousands, separator, units);
    } else if (millions) {
        wsprintfA(bytes, "%d%c%03d%c%03d", millions, separator, thousands, separator, units);
    } else if (thousands) {
        wsprintfA(bytes, "%d%c%03d", thousands, separator, units);
    } else {
        wsprintfA(bytes, "%d", units);
    }
    *output = newText(bytes);
    return output;
}

// 0042F210: custom, language, then built-in text. The sentinel, not a null result,
// triggers a fallback. Formatting still runs when all three return the sentinel.
Ref* __thiscall ResourceReader::get_resource_text_0042f210(Ref* output, unsigned id) {
    auto* context = context_004345e0();
    ScopedText text{nullptr};
    read_collection_text(customResources, &text.object, id);
    if (is_invalid_resource_text(text.object)) {
        ScopedText language{nullptr};
        const auto* found = read_collection_text(languageResources, &language.object, id);
        assign_reference(text.object, *found);
    }
    if (is_invalid_resource_text(text.object)) {
        ScopedText builtIn{nullptr};
        const auto* found = read_collection_text(builtInResources, &builtIn.object, id);
        assign_reference(text.object, *found);
    }
    {
        const ScopedText display{retain(field<Ref, 0>(context))};
        replace_resource_text_0043ac70(&text.object, &display_name_004c8a10.value, &display.object);
    }
    const auto replaceContextString = [&](const TextReference& token, const CountedString& source) {
        const ScopedCountedString value([&](CountedString& copy) { copy_resource_context_string(copy, source); });
        replace_with_counted(text.object, token, value.value);
    };
    replaceContextString(current_version_004c8a20, field<CountedString, 0x54>(context));
    replaceContextString(new_version_004c8a40, field<CountedString, 0x64>(context));
    replaceContextString(sierraup_version_004c8a14, field<CountedString, 0x84>(context));
    replace_resource_ports(text.object, context);

    if (auto* patch = field<void*, 0x1b8>(context)) {
        replace_with_counted(text.object, patch_name_004c8a1c, field<CountedString, 0>(patch));
        replace_with_counted(text.object, host_name_004c8a48, field<CountedString, 0x10>(patch));
        replace_with_counted(text.object, host_text_004c8a18, field<CountedString, 0x30>(patch));
        if (text.object->find_resource_text_0041c4c0(patch_size_004c8a44.value, 0) != -1) {
            ScopedText units{nullptr};
            get_resource_text_0042f210(&units.object, 0x237e);
            auto size = field<std::int32_t, 0x74>(patch);
            for (unsigned unitId = 0x237f; unitId <= 0x2380 && size > 0x2800; ++unitId) {
                {
                    ScopedText larger{nullptr};
                    const auto* found = get_resource_text_0042f210(&larger.object, unitId);
                    assign_reference(units.object, *found);
                }
                size = static_cast<std::int32_t>(static_cast<std::uint32_t>(size) + 0x3ffu) / 1024;
            }
            ScopedText number{nullptr};
            format_resource_number_0043a610(&number.object, size);
            replace_resource_text_0043ac70(&text.object, &patch_size_004c8a44.value, &number.object);
            replace_resource_text_0043ac70(&text.object, &patch_size_units_004c8a24.value, &units.object);
        }
    }
    *output = retain(text.object);
    return output;
}

// 00403932 enters with the reader in ECX and the settings owner on the stack.
void __thiscall ResourceReader::apply_resource_settings_004301c0(void* settings) {
    using RefreshColors = void (__thiscall*)(WindowManager*);
    auto* const manager = window_manager_004c897c;
    method<RefreshColors, 0x14>(manager)(manager);

    ScopedText color{nullptr};
    get_resource_text_0042f210(&color.object, 0x4b0);
    // 00430227 through 004306E0 write consecutive words of the palette at +0x0c.
    for (unsigned i = 0; i != 15; ++i) {
        if (i) {
            ScopedText next{nullptr};
            get_resource_text_0042f210(&next.object, 0x4b0 + i);
            assign_reference(color.object, next.object);
        }
        if (has_palette_components_0043b7b0(color.object)) {
            const auto packed = pack_palette_components_0043b9e0(color.object);
            field<DWORD*, 0xc>(settings)[i] = packed;
        }
    }

    ScopedText option{nullptr};
    get_resource_text_0042f210(&option.object, 0x2ee0);
    detach_shared_text(option.object);
    lowercase_resource_text(option.object);
    bool disableResize;
    {
        const ScopedText zero{make_resource_text("0")};
        const auto matches = [&](const char* bytes) {
            const ScopedText literal{make_resource_text(bytes)};
            return resource_settings_text_equals(option.object, literal.object);
        };
        disableResize = resource_settings_text_equals(option.object, zero.object) ||
                        matches("false") || matches("no");
    }
    if (disableResize) resizable = 0;

    const auto loadOption = [&](unsigned id) {
        ScopedText next{nullptr};
        get_resource_text_0042f210(&next.object, id);
        assign_reference(option.object, next.object);
    };
    const auto loadDimension = [&](unsigned id, LONG& dimension) {
        loadOption(id);
        bool empty;
        {
            const ScopedText blank{make_resource_text("")}; // 004C8950
            empty = resource_settings_text_equals(option.object, blank.object);
        }
        if (!empty) dimension = static_cast<LONG>(parse_resource_text_decimal(option.object));
    };
    loadDimension(0x2ee2, width);
    loadDimension(0x2ee3, height);

    loadOption(0x2ee1);
    detach_shared_text(option.object);
    lowercase_resource_text(option.object);
    bool clearFlag;
    {
        const ScopedText ul{make_resource_text("ul")}; // Bytes at 004C1054: 75 6C 00.
        clearFlag = resource_settings_text_equals(option.object, ul.object);
    }
    if (clearFlag) flags10c = 0;
}

// 00444160 replaces the primary owner, then tests the new text's word length.
BYTE __thiscall CommandRefs::set_primary_text_00444160(const Ref& text) {
    assign_reference(primary, text);
    return field<volatile WORD, 0xc>(primary) == 0;
}

namespace {

bool startup_option_space(wchar_t unit) {
    return unit == L' ' || unit == L'\t' || unit == L'\r' || unit == L'\n';
}

wchar_t fold_startup_option(wchar_t unit) {
    return unit < 0x100 ? static_cast<wchar_t>(lower_float_character(unit)) : unit;
}

// 0043AF20 reads a counted value and removes the consumed option.
Ref take_startup_option_0043af20(Ref& command, Ref option, Ref fallback) {
    const auto& source = *reinterpret_cast<const WideText*>(command);
    const auto& key = *reinterpret_cast<const WideText*>(option);
    const std::wstring_view units{source.units, source.length};
    const auto* limit = units.data() + units.size();
    const auto* origin = units.data();
    const auto* position = origin;
    if (key.length) {
        for (;;) {
            position = std::search(origin, limit, key.units, key.units + key.length,
                [](wchar_t left, wchar_t right) {
                    return left == right || fold_startup_option(left) == fold_startup_option(right);
                });
            if (position == limit) return retain(fallback);
            if (position == origin || startup_option_space(position[-1])) break;
            origin = position + key.length;
        }
    }
    const auto offset = static_cast<int>(position - units.data());
    const auto length = static_cast<int>(units.size());
    const auto skip_space = [&](int at) {
        while (at < length && startup_option_space(units[at])) ++at;
        return at;
    };
    int begin = skip_space(offset + key.length), end = begin, next;
    if (begin < length && units[begin] == L'"') {
        const auto quote = units.find(L'"', ++begin);
        if (quote == units.npos) return retain(fallback);
        end = static_cast<int>(quote);
        next = skip_space(end + 1);
    } else {
        while (end < length && !startup_option_space(units[end])) ++end;
        next = skip_space(end);
    }
    if (next < length && (units[next] == L';' || units.substr(next, 2) == L"//")) {
        const auto find = [&](wchar_t unit) {
            const auto index = units.find(unit, next);
            return index == units.npos ? -1 : static_cast<int>(index);
        };
        const int cr = find(L'\r'), lf = find(L'\n');
        const int lineEnd = cr == -1 || lf < cr ? lf : cr;
        if (lineEnd != -1) next = skip_space(lineEnd);
    }

    ScopedText result{retain(allocate_text([&](void* storage) {
        auto& text = begin_wide_text(storage);
        const auto count = static_cast<unsigned>(end - begin);
        reserve_new_wide_text(text, count);
        text.length = static_cast<WORD>(count);
        if (count) std::memcpy(text.units, units.data() + begin, count * sizeof(wchar_t));
        text.units[count] = 0;
        return reinterpret_cast<Ref>(&text);
    }))};
    detach_shared_text(command);
    erase_wide_text_0041bd80(command, offset, next - offset);
    return std::exchange(result.object, nullptr);
}

// 00443E90 removes only full lines beginning with ';' or '//'.
void strip_startup_comments_00443e90(Ref& text) {
    unsigned start = 0;
    for (;;) {
        const auto& view = *reinterpret_cast<const WideText*>(text);
        auto i = start;
        for (; i < view.length; ++i) {
            if (i && view.units[i - 1] != L'\n' && view.units[i - 1] != L'\r') continue;
            if (view.units[i] == L';' || (view.units[i] == L'/' && view.units[i + 1] == L'/')) break;
        }
        if (i == view.length) return;
        auto end = i;
        while (view.units[end] && view.units[end] != L'\n' && view.units[end] != L'\r') ++end;
        if (view.units[end]) ++end;
        detach_shared_text(text);
        erase_wide_text_0041bd80(text, i, end - i);
        start = i;
    }
}

std::wstring_view startup_units(Ref text) {
    const auto& counted = *reinterpret_cast<const WideText*>(text);
    return {counted.units, counted.length};
}

int next_startup_line_0043a8f0(std::wstring_view text, int start) {
    if (start < 0) return -1;
    const auto end = text.find_first_of(L"\r\n", static_cast<std::size_t>(start));
    return end == text.npos ? -1 : static_cast<int>(end) + 1;
}

void filter_startup_sections_00443f60(Ref& text) {
    constexpr std::wstring_view target = L"[SierraUp]";
    int foreignStart = -1;
    for (int line = 0; line != -1;) {
        auto units = startup_units(text);
        if (static_cast<std::size_t>(line) < units.size() && units[line] == L'[') {
            if (units.substr(line, target.size()) != target) {
                if (foreignStart == -1) foreignStart = line;
            } else if (foreignStart != -1) {
                line = next_startup_line_0043a8f0(units, line);
                detach_shared_text(text);
                // The native intermediate erase starts after the accepted header.
                erase_wide_text_0041bd80(text, line, line - foreignStart);
                foreignStart = -1;
                units = startup_units(text);
            }
        }
        line = next_startup_line_0043a8f0(units, line);
    }
    if (foreignStart != -1) {
        const auto length = static_cast<int>(startup_units(text).size());
        detach_shared_text(text);
        erase_wide_text_0041bd80(text, foreignStart, length - foreignStart);
    }
}

// 00447F0F..00448186 tests a copy with spaces removed, but logs the original.
void log_unused_startup_options_00447f0f(const CommandRefs& inputs, Ref text) {
    if (field<WORD, 0xc>(inputs.primary)) return;
    const auto units = startup_units(text);
    if (std::all_of(units.begin(), units.end(), startup_option_space)) return;
    ScopedText format{nullptr};
    context_reader(context_004345e0())->get_resource_text_0042f210(&format.object, 0x2349);
    const ScopedCountedString formatBytes([&](CountedString& output) {
        copy_text_bytes_0041c0d0(format.object, &output);
    });
    const ScopedCountedString argument([&](CountedString& output) {
        copy_text_bytes_0041c0d0(text, &output);
    });
    startup_log_00439070(formatBytes.value.bytes ? formatBytes.value.bytes : "",
                        argument.value.bytes ? argument.value.bytes : "");
    startup_log_00439070("\n");
}

void report_config_file_004441d0(CommandRefs& inputs, ResourceReader& reader, unsigned id, Ref path) {
    ScopedText message{nullptr};
    reader.get_resource_text_0042f210(&message.object, id);
    assign_reference(inputs.primary, message.object);
    const ScopedText token{make_resource_text("%FILE%")};
    replace_resource_text_0043ac70(&inputs.primary, &token.object, &path);
}

void report_config_file_004441d0(CommandRefs& inputs, ResourceReader& reader, unsigned id,
                                const CountedString& path) {
    const ScopedText wide{retain(allocate_text([&](void* storage) {
        return construct_counted_text_0041bac0(storage, path);
    }))};
    report_config_file_004441d0(inputs, reader, id, wide.object);
}

void assign_startup_string(CountedString& destination, Ref option) {
    const ScopedCountedString bytes([&](CountedString& result) { copy_text_bytes_0041c0d0(option, &result); });
    assign_string_00404580(destination, bytes.value, 0, 0xffffffffu);
}

void read_startup_string(Ref& command, const TextReference& key, CountedString& destination) {
    const ScopedText value{take_startup_option_0043af20(command, key.value, get_command_seed())};
    if (field<WORD, 0xc>(value.object)) assign_startup_string(destination, value.object);
}

Ref take_empty_startup_option(Ref& command, const TextReference& key) {
    const ScopedText empty{make_resource_text(reader_tag_text_004c8950)};
    return take_startup_option_0043af20(command, key.value, empty.object);
}

// 0043B490 tests only the left boundary. After an embedded match it searches
// from the end of that match, treating the new origin as a boundary.
bool take_startup_flag_0043b490(Ref& command, const TextReference& option) {
    const auto& source = *reinterpret_cast<const WideText*>(command);
    const auto& key = *reinterpret_cast<const WideText*>(option.value);
    const auto* const end = source.units + source.length;
    const auto* origin = static_cast<const wchar_t*>(source.units);
    for (;;) {
        const auto* match = std::search(origin, end, key.units, key.units + key.length,
            [](wchar_t left, wchar_t right) {
                return left == right || fold_startup_option(left) == fold_startup_option(right);
            });
        if (match == end) return false;
        if (match == origin || startup_option_space(match[-1])) {
            const auto* after = match + key.length;
            while (after != end && startup_option_space(*after)) ++after;
            const auto offset = static_cast<int>(match - source.units);
            const auto length = static_cast<int>(after - match);
            detach_shared_text(command);
            erase_wide_text_0041bd80(command, offset, length);
            return true;
        }
        origin = match + key.length;
    }
}

// 0048DCE2/0048DC57: decimal prefix, optional sign, 32-bit wrap.
DWORD startup_option_number(Ref text) {
    const ScopedCountedString bytes([&](CountedString& result) { copy_text_bytes_0041c0d0(text, &result); });
    auto* p = bytes.value.bytes ? bytes.value.bytes : "";
    while (*p == ' ' || (*p >= '\t' && *p <= '\r')) ++p;
    const bool negative = *p == '-';
    if (negative || *p == '+') ++p;
    DWORD value = 0;
    while (*p >= '0' && *p <= '9') value = value * 10 + static_cast<DWORD>(*p++ - '0');
    return negative ? 0u - value : value;
}

void read_startup_timeout(Ref& command, const TextReference& key, DWORD& destination) {
    const ScopedText value{take_startup_option_0043af20(command, key.value, get_command_seed())};
    if (field<WORD, 0xc>(value.object)) destination = startup_option_number(value.object);
}

} // namespace

BYTE __fastcall read_config_file_switch_00444780(CommandRefs* inputs, void*, Ref* commandLine) {
    const ScopedText path{take_startup_option_0043af20(*commandLine, config_file_004c8df4.value, get_command_seed())};
    if (!field<WORD, 0xc>(path.object)) return 1;
    const ScopedCountedString bytes([&](CountedString& result) { copy_text_bytes_0041c0d0(path.object, &result); });
    return load_startup_config_004442d0(*inputs, bytes.value);
}

void __stdcall read_product_name_switch_00444ab0(Ref* commandLine) {
    read_startup_string(*commandLine, product_name_004c8df8, context_004345e0()->configuration[0]);
}

void __stdcall read_display_name_switch_00444c00(Ref* commandLine) {
    const ScopedText value{take_startup_option_0043af20(*commandLine, display_name_key_004c8dc0.value, get_command_seed())};
    if (field<WORD, 0xc>(value.object)) assign_reference(context_004345e0()->displayName, value.object);
}

void __stdcall read_patch_folder_switch_00444d40(Ref* commandLine) {
    const ScopedText folder{take_startup_option_0043af20(*commandLine, patch_folder_004c8dc8.value, get_command_seed())};
    if (!field<WORD, 0xc>(folder.object)) return;
    const ScopedCountedString bytes([&](CountedString& result) { copy_text_bytes_0041c0d0(folder.object, &result); });
    set_patch_folder_00433db0(context_004345e0(), nullptr, bytes.value);
}

void __stdcall read_patch_types_switch_00444fd0(Ref* commandLine) {
    read_startup_string(*commandLine, patch_types_004c8e64, context_004345e0()->configuration[3]);
}

void __stdcall read_current_version_switch_00445120(Ref* commandLine) {
    read_startup_string(*commandLine, current_version_key_004c8e28, context_004345e0()->configuration[5]);
}

// 00448B50 inserts before the list sentinel. A consumed empty value stops
// this pass even if more DirectoryServer options follow it.
void __stdcall read_directory_servers_switch_00445270(Ref* commandLine) {
    for (;;) {
        const ScopedText server{take_startup_option_0043af20(*commandLine, directory_server_004c8e2c.value, get_command_seed())};
        if (!field<WORD, 0xc>(server.object)) return;
        ScopedCountedString bytes([&](CountedString& value) { copy_text_bytes_0041c0d0(server.object, &value); });
        auto& servers = *context_004345e0()->serverList;
        auto* const head = servers.head;
        auto* const node = ::new (cpp_allocate_0048c65e(sizeof(ResourceServerNode)))
            ResourceServerNode{head, head->previous, std::exchange(bytes.value, CountedString{})};
        node->previous->next = node;
        head->previous = node;
        ++servers.count;
    }
}

#include "sierraup_help_options.inc"

void __stdcall read_extra_config_switch_00445e40(Ref* commandLine) {
    const ScopedText value{take_startup_option_0043af20(*commandLine, extra_config_004c8de8.value, get_command_seed())};
    if (field<WORD, 0xc>(value.object)) {
        assign_startup_string(context_004345e0()->configuration[1], value.object);
        return;
    }
    const ScopedText legacyKey{make_resource_text("Language")};
    const ScopedText legacy{take_startup_option_0043af20(*commandLine, legacyKey.object, get_command_seed())};
    if (!field<WORD, 0xc>(legacy.object)) return;
    startup_log_00439070("Old parameter 'Language' specified, should be changed to 'ExtraConfig'\n");
    assign_startup_string(context_004345e0()->configuration[1], legacy.object);
}

void __stdcall read_auto_start_switch_004460b0(Ref* commandLine) {
    if (take_startup_flag_0043b490(*commandLine, auto_start_004c8df0)) context_004345e0()->requestFlags[0] = 1;
}

void __stdcall read_monitor_patch_switch_004460e0(Ref* commandLine) {
    if (take_startup_flag_0043b490(*commandLine, monitor_patch_004c8e0c)) context_004345e0()->requestFlags[1] = 1;
}

void __stdcall read_patch_success_switch_00446110(Ref* commandLine) {
    const ScopedText value{take_startup_option_0043af20(*commandLine, patch_succeeded_value_004c8e04.value, get_command_seed())};
    if (!field<WORD, 0xc>(value.object)) return;
    const auto code = startup_option_number(value.object);
    auto* const context = context_004345e0();
    context->patchSuccessCode = code;
    context->hasPatchSuccessCode = 1;
}

void __stdcall read_version_executable_switch_004462b0(Ref* commandLine) {
    read_startup_string(*commandLine, version_executable_004c8e30, context_004345e0()->requestText[0]);
}

void __stdcall read_launch_switches_00446400(Ref* commandLine) {
    auto* const context = context_004345e0();
    read_startup_string(*commandLine, launch_executable_004c8e5c, context->requestText[1]);
    const ScopedText parameters{take_startup_option_0043af20(*commandLine, launch_parameters_004c8dec.value, get_command_seed())};
    if (!field<WORD, 0xc>(parameters.object)) return;
    const ScopedCountedString bytes([&](CountedString& result) { copy_text_bytes_0041c0d0(parameters.object, &result); });
    auto& destination = context->requestText[2];
    const auto append = [&](const char* data, DWORD count) {
        if (!count) return;
        if (count > max_string_length - destination.length) throw_string_length_0048c05b();
        const auto total = destination.length + count;
        reserve_counted_string(destination, total);
        std::memcpy(destination.bytes + destination.length, data, count);
        destination.length = total;
        destination.bytes[total] = 0;
    };
    if (destination.length) append(" ", 1);
    append(bytes.value.bytes, bytes.value.length);
}

#include "sierraup_legacy_resources.inc"
#include "sierraup_resource_switches.inc"

void __stdcall read_validate_version_switch_004475c0(Ref* commandLine) {
    read_startup_string(*commandLine, validate_version_file_004c8e18, context_004345e0()->restarterText);
}

void __stdcall read_no_patch_url_switch_00447710(Ref* commandLine) {
    read_startup_string(*commandLine, no_patch_url_004c8dd8, context_004345e0()->configuration[4]);
}

void __stdcall read_timeout_switches_00447860(Ref* commandLine) {
    auto* const context = context_004345e0();
    read_startup_timeout(*commandLine, motd_timeout_004c8e24, context->timeouts[0]);
    read_startup_timeout(*commandLine, version_timeout_004c8dfc, context->timeouts[1]);
    read_startup_timeout(*commandLine, patch_timeout_004c8dcc, context->timeouts[2]);
    read_startup_timeout(*commandLine, patch_description_timeout_004c8de4, context->timeouts[3]);
}

void __fastcall read_debug_switch_00447cc0(CommandRefs* inputs, void*, Ref* commandLine) {
    auto* const context = context_004345e0();
    if (context->restarterFlags[1] || !take_startup_flag_0043b490(*commandLine, debug_key_004c8e08)) return;
    context->restarterFlags[1] = 1;
    const ScopedCountedString version([](CountedString& result) { executable_version_0043c500(&result); });
    startup_log_00439070("======================================================================\n");
    startup_log_00439070("Starting SierraUpdate, Version %s\n", version.value.bytes ? version.value.bytes : "");
    const ScopedCountedString original([&](CountedString& result) { copy_text_bytes_0041c0d0(inputs->secondary, &result); });
    startup_log_00439070("Command Line: %s\n", original.value.bytes ? original.value.bytes : "");
}

void __thiscall CommandRefs::process_application_switches_00447e40(Ref* commandLine) {
    filter_startup_sections_00443f60(*commandLine);
    read_debug_switch_00447cc0(this, nullptr, commandLine);
    read_config_file_switch_00444780(this, nullptr, commandLine);
    read_resource_switches_00447570(this, commandLine);
    read_product_name_switch_00444ab0(commandLine);
    read_display_name_switch_00444c00(commandLine);
    read_patch_folder_switch_00444d40(commandLine);
    read_patch_types_switch_00444fd0(commandLine);
    read_current_version_switch_00445120(commandLine);
    read_directory_servers_switch_00445270(commandLine);
    read_help_switches_00445480(this, nullptr, commandLine);
    read_extra_config_switch_00445e40(commandLine);
    read_auto_start_switch_004460b0(commandLine);
    read_monitor_patch_switch_004460e0(commandLine);
    read_patch_success_switch_00446110(commandLine);
    read_version_executable_switch_004462b0(commandLine);
    read_launch_switches_00446400(commandLine);
    read_validate_version_switch_004475c0(commandLine);
    read_no_patch_url_switch_00447710(commandLine);
    read_timeout_switches_00447860(commandLine);
    strip_startup_comments_00443e90(*commandLine);
    // 00443F10 never turns its strictly advancing line index into an erase.
    log_unused_startup_options_00447f0f(*this, *commandLine);
}

// 004448F0 changes the process directory only for a nonempty value.
BYTE __fastcall read_initial_switches_004448f0(CommandRefs*, void*, Ref* commandLine) {
    const ScopedText folder{take_startup_option_0043af20(*commandLine, working_folder_004c8e38.value,
        get_command_seed())};
    if (!field<WORD, 0xc>(folder.object)) return 1;
    const ScopedCountedString bytes([&](CountedString& value) { copy_text_bytes_0041c0d0(folder.object, &value); });
    return SetCurrentDirectoryA(bytes.value.bytes ? bytes.value.bytes : "") == TRUE;
}

void __fastcall read_secondary_switches_00444e80(CommandRefs*, void*, Ref* commandLine) {
    const ScopedText version{take_startup_option_0043af20(*commandLine, update_version_004c8e1c.value,
        get_command_seed())};
    if (!field<WORD, 0xc>(version.object)) return;
    const ScopedCountedString bytes([&](CountedString& value) { copy_text_bytes_0041c0d0(version.object, &value); });
    assign_string_00404580(context_004345e0()->configuration[7], bytes.value, 0, 0xffffffffu);
}

// 004442D0 treats a full read as too large, even if EOF follows it.
BYTE load_startup_config_004442d0(CommandRefs& inputs, const CountedString& path) {
    auto& reader = *context_reader(context_004345e0());
    auto* const file = open_stream_0048dac3(path.bytes ? path.bytes : "", "rt");
    if (!file) {
        report_config_file_004441d0(inputs, reader, 0x2343, path);
        return 0;
    }
    constexpr unsigned limit = 0x1387f;
    char contents[limit + 1];
    const auto length = read_stream_0048db04(contents, 1, limit, file);
    if (length == limit) {
        ScopedText message{nullptr};
        reader.get_resource_text_0042f210(&message.object, 0x2341);
        {
            const ScopedText token{make_resource_text("%FILE%")};
            replace_with_counted(message.object, TextReference{token.object}, path);
        }
        char size[16];
        wsprintfA(size, "%d", static_cast<int>(length));
        {
            const ScopedText token{make_resource_text("%SIZE%")};
            replace_with_bytes(message.object, TextReference{token.object}, size);
        }
        inputs.set_primary_text_00444160(message.object);
        close_stream_0048d885(file);
        return 0;
    }
    if (!length) {
        report_config_file_004441d0(inputs, reader, 0x2342, path);
        close_stream_0048d885(file);
        return 0;
    }
    contents[length] = 0;
    ScopedText text{make_resource_text(contents)};
    strip_startup_comments_00443e90(text.object);
    inputs.process_application_switches_00447e40(&text.object);
    close_stream_0048d885(file);
    return field<WORD, 0xc>(inputs.primary) == 0;
}

// 00448770 takes CommandRefs in ECX, returns in AL, and stops at the first failed check.
BYTE __thiscall CommandRefs::validate_00448770() {
    auto* const context = context_004345e0();
    auto* const reader = context_reader(context);
    const auto report = [&](unsigned id) {
        Ref text;
        const auto* result = reader->get_resource_text_0042f210(&text, id);
        const ScopedText owned{text};
        return set_primary_text_00444160(*result);
    };

    const auto empty_context_string = [&](const CountedString& source) {
        const ScopedCountedString copy([&](CountedString& value) { copy_resource_context_string(value, source); });
        return !copy.value.length;
    };
    if (empty_context_string(field<CountedString, 4>(context))) return report(0x234a); // 00448A10
    bool noDisplayName;
    {
        const ScopedText display{retain(field<Ref, 0>(context))}; // 0042FBE0
        noDisplayName = field<WORD, 0xc>(display.object) == 0;
    }
    if (noDisplayName) return report(0x234b);
    bool noPatchFolder;
    {
        const ScopedCountedString folder([&](CountedString& value) {
            copy_patch_folder_00433f00(context, nullptr, &value);
        });
        noPatchFolder = folder.value.length == 0;
    }
    if (noPatchFolder) return report(0x234c);
    if (empty_context_string(field<CountedString, 0x54>(context))) return report(0x234d); // 0042FC20
    if (!field<const ResourceServerList*, 0x94>(context)->count) return report(0x234e);
    return 1;
}

// Keep the recovered startup caller's C++ provider symbol separate from the native thiscall entry.
BYTE __cdecl validate_updater_00448770(CommandRefs& inputs) {
    return inputs.validate_00448770();
}

// 00448190: this is the separate updater pass over the full wide command line.
bool prepare_application_command_00448190(CommandRefs& inputs, const Ref& commandLine) {
    ScopedText work{retain(commandLine)};
    {
        ScopedText empty{retain(allocate_text([](void* storage) {
            return construct_narrow_text_0041ba00(storage, "");
        }))};
        inputs.set_primary_text_00444160(empty.object);
    }
    wchar_t delimiter = L' ';
    if (*field<const wchar_t*, 8>(work.object) == L'"') {
        detach_shared_text(work.object);
        erase_wide_text_0041bd80(work.object, 0, 1);
        delimiter = L'"';
    }
    // The native caller substitutes the full length, not the index it found.
    const int count = find_wide_character(work.object, delimiter) == -1 ? -1 : field<WORD, 0xc>(work.object);
    detach_shared_text(work.object);
    erase_wide_text_0041bd80(work.object, 0, count);
    inputs.process_application_switches_00447e40(&work.object);
    return field<WORD, 0xc>(inputs.primary) == 0;
}

// 00439070 only logs when the live updater context enables it.
void startup_log_00439070(const char* format, ...) {
    if (!field<volatile BYTE, 0x23d>(context_004345e0())) return;
    std::va_list args;
    va_start(args, format);
    write_startup_log("C:\\SierraUpdate.log", format, args);
    va_end(args);
}

// 00448340: propagate the first failed context/configuration gate.
BYTE initialize_updater_00448340(CommandRefs& inputs, const Ref& commandLine) {
    assign_reference(inputs.secondary, commandLine);
    const auto context = context_004345e0();
    ScopedText work{retain(commandLine)};
    read_initial_switches_004448f0(&inputs, nullptr, &work.object);
    read_secondary_switches_00444e80(&inputs, nullptr, &work.object);

    bool hasError;
    {
        ScopedCountedString error([&](CountedString& result) { copy_context_error_00448630(context, &result); });
        hasError = error.value.length != 0;
    }
    if (hasError) {
        ScopedCountedString error([&](CountedString& result) { copy_context_error_00448630(context, &result); });
        ScopedText object{retain(allocate_text([&](void* storage) {
            return construct_counted_text_0041bac0(storage, error.value);
        }))};
        ScopedCountedString path([](CountedString& result) { copy_text_bytes_0041c0d0(startup_config_path_004c8e58.value, &result); });
        report_context_error_00444770(&inputs, nullptr, path.value, object.object);
        return 0;
    }

    bool hasConfig;
    {
        ScopedCountedString path([](CountedString& result) { copy_text_bytes_0041c0d0(startup_config_path_004c8e58.value, &result); });
        hasConfig = probe_config_path_00439e50(path.value) != 0;
    }
    if (hasConfig) {
        ScopedCountedString path([](CountedString& result) { copy_text_bytes_0041c0d0(startup_config_path_004c8e58.value, &result); });
        if (!load_startup_config_004442d0(inputs, path.value)) return 0;
    }
    if (!prepare_application_command_00448190(inputs, work.object)) return 0;
    if (!validate_updater_00448770(inputs)) {
        ScopedCountedString message([&](CountedString& result) { copy_text_bytes_0041c0d0(inputs.primary, &result); });
        ScopedCountedString copy([&](CountedString& result) {
            result.allocator = message.value.allocator;
            result.bytes = nullptr;
            result.length = result.capacity = 0;
            assign_string_00404580(result, message.value, 0, 0xffffffffu);
        });
        startup_log_00439070("%s\n", copy.value.bytes ? copy.value.bytes : "");
        return 0;
    }
    return 1;
}

namespace {

// 00407C10 initializes Dialog over the completed Container. +9C is set by +08.
Ref __fastcall construct_dialog_00407c10(Ref dialog, void*) {
    construct_root_view_00406210(dialog);
    field<Ref, 0xa4>(dialog) = nullptr;
    field<NativeMethod const*, 0>(dialog) = dialog_vtable_004a7824;
    field<DWORD, 0x98>(dialog) = 0;
    field<DWORD, 0x94>(dialog) = 0;
    set_view_flags_00405eb0(dialog, 0x118u, true);
    field<BYTE, 0x9d>(dialog) = 1;
    field<BYTE, 0x9e>(dialog) = 1;
    field<BYTE, 0x8a>(dialog) = 1;
    field<BYTE, 0x9f>(dialog) = 0;
    field<int, 0xa0>(dialog) = -1;
    return dialog;
}

// 00407C90 and 00401130 do not replace the table before dropping +A4.
void __fastcall destroy_dialog_00407c90(Ref dialog, void*) {
    const UpdaterCleanup container{[&] {
        destroy_container_00406550(reinterpret_cast<RootView*>(dialog));
    }};
    release(field<Ref, 0xa4>(dialog));
}

} // namespace

void __fastcall destroy_ms_dialog_00401130(Ref dialog, void*) {
    destroy_dialog_00407c90(dialog, nullptr);
}

// 0040DA80: the layout rule borrows MSDlgBack; the child list owns it.
Ref __fastcall construct_ms_dialog_0040da80(Ref dialog, void*) {
    construct_dialog_00407c10(dialog, nullptr);
    UpdaterCleanup base{[&] { destroy_dialog_00407c90(dialog, nullptr); }};
    field<NativeMethod const*, 0>(dialog) = ms_dialog_vtable_004a8070;
    {
        const ScopedText background{retain(allocate_view(0x3c, [](void* storage) {
            auto* const view = initialize_root_handler(static_cast<Ref>(storage));
            field<NativeMethod const*, 0>(view) = root_handler_vtable_004a758c;
            return view;
        }))};
        auto* const container = reinterpret_cast<RootView*>(dialog);
        insert_root_handler_004066d0(container, nullptr, background.object, 3, container, 0, 0, 0, 0);
        select_root_handler_00406e40(container, nullptr, background.object);
    }
    base.dismiss();
    return dialog;
}

namespace {

// 00401000: the base is complete before the seed access can throw.
Ref construct_about_dialog(void* storage, const Ref& version) {
    auto* const dialog = static_cast<Ref>(storage);
    construct_ms_dialog_0040da80(dialog, nullptr);
    UpdaterCleanup base{[&] { destroy_ms_dialog_00401130(dialog, nullptr); }};

    auto& text = field<Ref, 0xa8>(dialog);
    auto& first = field<Ref, 0xac>(dialog);
    auto& second = field<Ref, 0xb0>(dialog);
    auto& button = field<Ref, 0xb4>(dialog);
    text = retain(get_command_seed());
    first = nullptr;
    second = nullptr;
    button = nullptr;
    UpdaterCleanup textOwner{[&] { release(text); }};
    UpdaterCleanup firstOwner{[&] { release(first); }};
    UpdaterCleanup secondOwner{[&] { release(second); }};
    UpdaterCleanup buttonOwner{[&] { release(button); }};
    field<NativeMethod const*, 0>(dialog) = about_dialog_vtable_004a73dc;
    assign_reference(text, version);
    initialize_about_dialog_004012b0(dialog, nullptr);
    buttonOwner.dismiss();
    secondOwner.dismiss();
    firstOwner.dismiss();
    textOwner.dismiss();
    base.dismiss();
    return dialog;
}

// 00406100 requests focus only for visible, enabled views on the active path.
void request_view_focus_00406100(Ref view) {
    const auto flags = field<DWORD, 0x20>(view);
    if ((flags & 0x99u) != 8u) return;
    auto* const parent = field<Ref, 8>(view);
    if (parent && field<LONG, 0x90>(parent) > 0 && !(flags & 0x8000u)) return;
    if (parent) {
        using FocusChild = void (__thiscall*)(void*, Ref);
        method<FocusChild, 0x98>(parent)(parent, view);
    } else {
        method<Method, 0x44>(view)(view);
    }
}

// 0041F9B0 borrows both modal slots while their previous owners stay alive.
int run_modal_window_0041f9b0(void* manager, Window* window, Ref view) {
    auto& activeWindow = field<Ref, 0xa0>(manager);
    auto& activeView = field<Ref, 0xa4>(manager);
    const ScopedText previousView{retain(activeView)};
    const ScopedText previousWindow{retain(activeWindow)};
    field<LONG, 0x9c>(manager) = 0;
    if (previousView.object) set_view_flags_00405eb0(previousView.object, 0x8000u, false);
    if (!view) view = field<Ref, 0xa8>(window);
    if (activeView) set_modal_view_path_0041f940(activeView, false);

    activeWindow = reinterpret_cast<Ref>(window);
    activeView = view;
    refresh_window_view_stack_0041f7d0(manager, nullptr);
    method<Method, 0x34>(activeWindow)(activeWindow);
    request_view_focus_00406100(view);
    run_application(static_cast<App*>(manager));

    set_modal_view_path_0041f940(activeView, false);
    activeWindow = previousWindow.object;
    activeView = previousView.object;
    refresh_window_view_stack_0041f7d0(manager, nullptr);
    if (activeWindow) method<Method, 0x34>(activeWindow)(activeWindow);
    return field<LONG, 0x9c>(manager);
}

// 0041E460; 00402128 enters the manager on behalf of the dialog Window.
int __fastcall enter_window_modal_loop_0041e460(Window* window, void*, Ref view) {
    return run_modal_window_0041f9b0(field<void*, 0x78>(window), window, view);
}

} // namespace

// 00401FE0 centers the dialog, attaches it to the new window, and runs it.
int __fastcall run_about_dialog_00401fe0(Ref dialog, void*, Window* parent) {
    auto* const window = allocate_view(0xcc, construct_window);
    const ScopedText windowOwner{retain(reinterpret_cast<Ref>(window))};
    field<Window*, 0x7c>(window) = parent;
    {
        ScopedText caption{nullptr};
        context_reader(context_004345e0())->get_resource_text_0042f210(&caption.object, 0xdae);
        assign_window_caption_0041e210(window, nullptr, &caption.object);
    }
    field<DWORD, 0x70>(window) = 0x50;
    auto* const manager = field<void*, 0x78>(window);
    RECT bounds{};
    if (parent) {
        using ReadBounds = void (__thiscall*)(void*, RECT*, int);
        method<ReadBounds, 0x30>(parent)(parent, &bounds, 0);
    } else {
        using ReadBounds = void (__thiscall*)(void*, RECT*);
        method<ReadBounds, 0x10>(manager)(manager, &bounds);
    }
    const auto center = [](LONG position, LONG outer, LONG inner) {
        const auto gap = static_cast<LONG>(static_cast<DWORD>(outer) - static_cast<DWORD>(inner));
        return static_cast<LONG>(static_cast<DWORD>(position) + static_cast<DWORD>(gap / 2));
    };
    const auto width = field<LONG, 0x18>(dialog);
    const auto height = field<LONG, 0x1c>(dialog);
    RECT frame{center(bounds.left, bounds.right, width), center(bounds.top, bounds.bottom, height), width, height};
    using SetBounds = void (__thiscall*)(void*, const RECT*);
    method<SetBounds, 0x28>(window)(window, &frame);
    attach_window_view_0041e420(window, nullptr, dialog);
    request_view_focus_00406100(field<Ref, 0xb4>(dialog));
    const auto result = enter_window_modal_loop_0041e460(window, nullptr, dialog);
    activate_window_view_0041e080(reinterpret_cast<Ref>(window), nullptr);
    return result;
}

namespace {

// 00405940 / 004233D0. Leave padding and the sequence untouched until capture.
bool prepare_component_snapshot_00405940(Ref view) {
    if (!(field<DWORD, 0x20>(view) & 0x300u)) return false;
    auto*& snapshot = field<ComponentSnapshot*, 0x38>(view);
    if (!snapshot) {
        auto* const storage = cpp_allocate_0048c65e(sizeof(ComponentSnapshot));
        if (storage) {
            auto* const state = ::new (storage) ComponentSnapshot;
            state->image = state->window = nullptr;
            state->x = state->y = 0;
            clear_component_snapshot_00423400(*state);
            snapshot = state;
        }
    }
    return true;
}

// 00405F80 / 00405FD0 add or subtract this origin from a supplied point.
POINT component_screen_origin(Ref view) {
    DWORD x = 0, y = 0;
    do {
        x += field<DWORD, 0x10>(view);
        y += field<DWORD, 0x14>(view);
        view = field<Ref, 8>(view);
    } while (view);
    return {static_cast<LONG>(x), static_cast<LONG>(y)};
}

Ref construct_tiled_image_view_00413aa0(Ref view, Ref image, BYTE tiled);
std::uint64_t component_snapshot_sequence_004c8a08;

// 00423470 captures the region once until 00423400 or 00423410 clears it.
void capture_component_snapshot_00423470(ComponentSnapshot& snapshot, Ref view, ImageGraphics* graphics) {
    if (snapshot.captured) return;
    snapshot.sequence = component_snapshot_sequence_004c8a08++;
    const auto width = field<LONG, 0x18>(view);
    const auto height = field<LONG, 0x1c>(view);
    if (!snapshot.image || field<WORD, 8>(snapshot.image) != width ||
        field<WORD, 0xa>(snapshot.image) != height) {
        {
            auto* const window = resolve_view_context_00406190(view, nullptr);
            ScopedText image{nullptr};
            make_native_image_004352e0(field<void*, 0x28>(window), nullptr, &image.object, width, height);
            assign_reference(snapshot.image, image.object);
        }
        if ((field<DWORD, 0x20>(view) & 0x20000u) && !snapshot.window) {
            auto* const window = allocate_view(0xcc, construct_window);
            assign_reference(snapshot.window, reinterpret_cast<Ref>(window));
            field<Ref, 0x7c>(snapshot.window) = resolve_view_context_00406190(view, nullptr);
            field<DWORD, 0x70>(snapshot.window) = 0x40;
            const RECT bounds{0, 0, field<WORD, 8>(snapshot.image), field<WORD, 0xa>(snapshot.image)};
            method<void (__thiscall*)(void*, const RECT*), 0x28>(snapshot.window)(snapshot.window, &bounds);
        }
        if (auto* const window = snapshot.window) {
            clear_root_children_00407190(field<RootView*, 0xa8>(window));
            const auto image = allocate_view(0x44, [&](void* storage) {
                return construct_tiled_image_view_00413aa0(static_cast<Ref>(storage), snapshot.image, 0);
            });
            attach_window_view_0041e420(reinterpret_cast<Window*>(snapshot.window), nullptr, image);
            const auto origin = component_screen_origin(view);
            auto* const owner = resolve_view_context_00406190(view, nullptr);
            RECT bounds{};
            method<void (__thiscall*)(void*, RECT*, int), 0x30>(owner)(owner, &bounds, 0);
            auto* const popup = snapshot.window;
            method<void (__thiscall*)(void*, LONG, LONG, LONG, LONG), 0x2c>(popup)(
                popup, static_cast<LONG>(static_cast<DWORD>(origin.x) + bounds.left),
                static_cast<LONG>(static_cast<DWORD>(origin.y) + bounds.top), -1, -1);
        }
    }

    auto* const window = resolve_view_context_00406190(view, nullptr);
    const auto surface = field<Ref, 0xc>(window);
    const auto origin = component_screen_origin(view);
    blit_image_to_graphics(image_graphics_0041cb70(snapshot.image), surface,
                           0u - static_cast<DWORD>(origin.x), 0u - static_cast<DWORD>(origin.y));
    const auto storedOrigin = component_screen_origin(view);
    snapshot.x = static_cast<DWORD>(storedOrigin.x);
    snapshot.y = static_cast<DWORD>(storedOrigin.y);
    if (auto* const popup = snapshot.window) {
        auto* const root = field<Ref, 0xa8>(popup);
        method<Method, 0x60>(root)(root);
    }
    snapshot.captured = 1;
    if (field<DWORD, 0x20>(view) & 0x200u) {
        Ref raw;
        auto* const image = snapshot.image;
        method<DecodeRawImage, 0x14>(image)(image, &raw);
        const ScopedText owner{raw};
        auto* pixels = field<DWORD*, 0x10>(raw);
        const auto count = static_cast<DWORD>(field<WORD, 8>(raw)) * field<WORD, 0xa>(raw);
        const auto* const end = pixels + count;
        do {
            *pixels = (*pixels >> 1) & 0xff7f7f7fu;
        } while (++pixels != end);
        blit_image_to_graphics(graphics, raw);
    }
}

// 004036A0 and the 00401E60 family are native default virtual bodies.
void __fastcall component_position_changed_004036a0(Ref, void*) {}
void __fastcall component_ignore_three_00401e60(Ref, void*, DWORD, DWORD, DWORD) {}
void __fastcall component_ignore_two_00401e70(Ref, void*, DWORD, DWORD) {}
BYTE __fastcall component_reject_three_00401e80(Ref, void*, DWORD, DWORD, DWORD) { return 0; }
BYTE __fastcall component_accept_one_00401e90(Ref, void*, DWORD) { return 1; }
BYTE __fastcall component_reject_one_00401ea0(Ref, void*, DWORD) { return 0; }
BYTE __fastcall component_approve_00401eb0(Ref, void*) { return 1; }
DWORD __fastcall component_default_zero_00401ec0(Ref, void*) { return 0; }
DWORD __fastcall component_default_ffff_004010d0(Ref, void*) { return 0xffff; }

void __fastcall component_extent_changed_004059d0(Ref view, void*) {
    prepare_component_snapshot_00405940(view); // The following native 004233F0 is ret 4.
}

void __fastcall component_apply_layout_004059f0(Ref view, void*) {
    if (auto* const layout = field<void*, 0x2c>(view)) method<LayoutNotice, 0xc>(layout)(layout, view);
}

BYTE __fastcall component_needs_paint_00405a00(Ref view, void*) {
    if (!field<BYTE, 0x28>(view)) return 0;
    if (!(field<DWORD, 0x20>(view) & 1u)) return 1;
    if (!prepare_component_snapshot_00405940(view)) return 0;
    const auto* const snapshot = field<ComponentSnapshot*, 0x38>(view);
    return snapshot->captured && snapshot->dirty;
}

void __fastcall component_restore_snapshot_00405a50(Ref view, void*, ImageGraphics* graphics) {
    if (!prepare_component_snapshot_00405940(view)) return;
    auto& snapshot = *field<ComponentSnapshot*, 0x38>(view);
    if (!snapshot.captured || !snapshot.dirty) return; // 00423410
    const auto origin = component_screen_origin(view);
    blit_image_to_graphics(graphics, snapshot.image, snapshot.x - static_cast<DWORD>(origin.x),
                           snapshot.y - static_cast<DWORD>(origin.y));
    snapshot.captured = 0;
    snapshot.dirty = 0;
}

void __fastcall component_draw_00405a70(Ref view, void*, ImageGraphics* graphics) {
    field<BYTE, 0x28>(view) = 0;
    if (prepare_component_snapshot_00405940(view)) {
        capture_component_snapshot_00423470(*field<ComponentSnapshot*, 0x38>(view), view, graphics);
    }
}

DWORD __fastcall component_accept_point_00405aa0(Ref view, void*, LONG, LONG) {
    return !(field<DWORD, 0x20>(view) & 0x801u);
}

using ComponentCursor = void (__thiscall*)(Ref, Ref);

void __fastcall component_enter_pointer_00405930(Ref view, void*, LONG, LONG) {
    method<ComponentCursor, 0x74>(view)(view, field<Ref, 0x34>(view));
}

void __fastcall component_forward_cursor_004058b0(Ref view, void*, Ref cursor) {
    if (auto* const parent = field<Ref, 8>(view)) method<ComponentCursor, 0x74>(parent)(parent, cursor);
}

void __fastcall component_gain_focus_00406140(Ref view, void*) { set_view_flags_00405eb0(view, 0x10, true); }
void __fastcall component_lose_focus_00406150(Ref view, void*) { set_view_flags_00405eb0(view, 0x10, false); }

using ComponentInvalidate = void (__thiscall*)(Ref, RECT*);

void __fastcall component_forward_bounds_00405b30(Ref view, void*, RECT* bounds) {
    if (!field<Ref, 8>(view)) return;
    bounds->left = static_cast<LONG>(static_cast<DWORD>(bounds->left) + field<DWORD, 0x10>(view));
    bounds->top = static_cast<LONG>(static_cast<DWORD>(bounds->top) + field<DWORD, 0x14>(view));
    auto* const parent = field<Ref, 8>(view);
    method<ComponentInvalidate, 0x5c>(parent)(parent, bounds);
}

void __fastcall component_invalidate_00405b60(Ref view, void*) {
    if (field<BYTE, 0x28>(view) == 2) return;
    RECT bounds{0, 0, field<LONG, 0x18>(view), field<LONG, 0x1c>(view)};
    method<ComponentInvalidate, 0x5c>(view)(view, &bounds);
    if (auto* const parent = field<Ref, 8>(view)) method<LayoutNotice, 0xa4>(parent)(parent, view);
    method<Method, 0x64>(view)(view);
}

void __fastcall component_mark_dirty_00405c80(Ref view, void*) {
    field<BYTE, 0x28>(view) = 2;
    if (!prepare_component_snapshot_00405940(view)) return;
    auto* const snapshot = field<ComponentSnapshot*, 0x38>(view);
    if (snapshot->captured) snapshot->dirty = 1; // 00423790
    if (auto* const root = resolve_component_root_00406160(view)) {
        publish_component_snapshot_00411d40(root, nullptr, field<ComponentSnapshot*, 0x38>(view));
    }
}

void __fastcall component_attach_00405c10(Ref view, void*) {
    notify_view_layout(view);
    if (field<DWORD, 0x20>(view) & 0x10u) {
        auto* const parent = field<Ref, 8>(view);
        method<LayoutNotice, 0x98>(parent)(parent, view);
    }
    if (field<BYTE, 0x29>(view)) {
        auto* const parent = field<Ref, 8>(view);
        method<LayoutNotice, 0x9c>(parent)(parent, view);
    }
    field<BYTE, 0x28>(view) = 0;
    method<Method, 0x60>(view)(view);
}

void __fastcall component_drop_snapshot_00405c60(Ref view, void*) {
    if (prepare_component_snapshot_00405940(view)) {
        clear_component_snapshot_00423400(*field<ComponentSnapshot*, 0x38>(view));
    }
}

void __fastcall component_event_00405ea0(Ref view, void*, ComponentEvent* event) {
    bubble_view_event_00405e40(view, event);
}

// 0040DC60 calls the 00401ED0 tail jump to the Component destructor.
void* __fastcall delete_root_handler_0040dc60(Ref view, void* unused, unsigned flags) {
    return delete_component_004056a0(view, unused, flags);
}

// 0040DA40 paints the Component, then fills its bounds with manager color 1.
void __fastcall paint_root_handler_0040da40(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    const auto window = resolve_view_context_00406190(view, nullptr);
    const auto* const manager = field<WindowManager*, 0x78>(window);
    const auto* const scheme = reinterpret_cast<const ManagerColorScheme*>(manager->colorScheme);
    method<void (__thiscall*)(ImageGraphics*, DWORD), 0x40>(graphics)(graphics, scheme->colors[1]);
    // 0041B280 adds the graphics origin to x/y before calling +1C.
    method<GraphicsLine, 0x1c>(graphics)(
        graphics, graphics->x, graphics->y, field<LONG, 0x18>(view), field<LONG, 0x1c>(view));
}

} // namespace

#define SIERRAUP_COMPONENT_SLOTS(deleter, paint) \
    reinterpret_cast<NativeMethod>(deleter), \
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0), \
    reinterpret_cast<NativeMethod>(component_extent_changed_004059d0), \
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0), \
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00), /* 10 */ \
    reinterpret_cast<NativeMethod>(component_restore_snapshot_00405a50), \
    reinterpret_cast<NativeMethod>(paint), \
    reinterpret_cast<NativeMethod>(component_accept_point_00405aa0), \
    reinterpret_cast<NativeMethod>(component_enter_pointer_00405930), /* 20 */ \
    reinterpret_cast<NativeMethod>(worker_noop_00402370), \
    reinterpret_cast<NativeMethod>(component_ignore_three_00401e60), \
    reinterpret_cast<NativeMethod>(component_ignore_three_00401e60), \
    reinterpret_cast<NativeMethod>(component_ignore_two_00401e70), /* 30 */ \
    reinterpret_cast<NativeMethod>(component_ignore_two_00401e70), \
    reinterpret_cast<NativeMethod>(component_reject_three_00401e80), \
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0), \
    reinterpret_cast<NativeMethod>(component_accept_one_00401e90), /* 40 */ \
    reinterpret_cast<NativeMethod>(component_gain_focus_00406140), \
    reinterpret_cast<NativeMethod>(component_lose_focus_00406150), \
    reinterpret_cast<NativeMethod>(component_reject_one_00401ea0), \
    reinterpret_cast<NativeMethod>(component_reject_one_00401ea0), /* 50 */ \
    reinterpret_cast<NativeMethod>(component_reject_one_00401ea0), \
    reinterpret_cast<NativeMethod>(component_approve_00401eb0), \
    reinterpret_cast<NativeMethod>(component_forward_bounds_00405b30), \
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60), /* 60 */ \
    reinterpret_cast<NativeMethod>(component_mark_dirty_00405c80), \
    reinterpret_cast<NativeMethod>(component_attach_00405c10), \
    reinterpret_cast<NativeMethod>(component_drop_snapshot_00405c60), \
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0), /* 70 */ \
    reinterpret_cast<NativeMethod>(component_forward_cursor_004058b0), \
    reinterpret_cast<NativeMethod>(component_event_00405ea0), \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), /* 80 */ \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), \
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0), \
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0)

NativeMethod const root_handler_base_vtable_004a76c4[36]{
    SIERRAUP_COMPONENT_SLOTS(delete_component_004056a0, component_draw_00405a70)
};
NativeMethod const root_handler_vtable_004a758c[36]{
    SIERRAUP_COMPONENT_SLOTS(delete_root_handler_0040dc60, paint_root_handler_0040da40)
};
namespace {
void __fastcall paint_page_separator_0040dbc0(Ref, void*, ImageGraphics*);
NativeMethod const page_separator_vtable_004a8124[36]{
    SIERRAUP_COMPONENT_SLOTS(delete_root_handler_0040dc60, paint_page_separator_0040dbc0)
};
}
#undef SIERRAUP_COMPONENT_SLOTS

namespace {

// 0041B3E0 recomputes the intersection of the graphics clip stack.
void refresh_dialog_graphics_clip_0041b3e0(ImageGraphics* graphics) {
    method<Method, 0>(graphics)(graphics);
    const auto* const head = graphics->clips;
    if (!graphics->clipCount) return;
    auto clip = head->next->bounds;
    for (auto* node = head->next->next; node != head; node = node->next) {
        const auto& next = node->bounds;
        const LONG right = (std::min)(clip.left + clip.right, next.left + next.right);
        const LONG bottom = (std::min)(clip.top + clip.bottom, next.top + next.bottom);
        clip.left = (std::max)(clip.left, next.left);
        clip.top = (std::max)(clip.top, next.top);
        clip.right = (std::max)(0L, right - clip.left);
        clip.bottom = (std::max)(0L, bottom - clip.top);
    }
    method<GraphicsLine, 4>(graphics)(graphics, clip.left, clip.top, clip.right, clip.bottom);
}

using ContainerPoint = void (__thiscall*)(Ref, DWORD, DWORD);
using ContainerHit = Ref (__thiscall*)(Ref, DWORD, DWORD);
using ContainerPaint = void (__thiscall*)(Ref, ImageGraphics*);

void* __fastcall delete_container_00406380(RootView* view, void*, unsigned flags) {
    destroy_container_00406550(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

void __fastcall container_resize_004067e0(Ref view, void*) {
    component_extent_changed_004059d0(view, nullptr);
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(view);
    for (auto* node = children.head->next; node != children.head; node = node->next) {
        method<Method, 0xc>(node->view)(node->view);
    }
    // 00423CA0 applies each embedded layout rule to the container.
    auto& rules = field<UpdaterList<WindowViewEntry>, 0x6c>(view);
    for (auto* node = rules.head->next; node != rules.head; node = node->next) {
        method<LayoutNotice, 4>(node->view)(node->view, view);
    }
}

void erase_container_list_node(UpdaterList<WindowViewEntry>& list, WindowViewEntry* node) {
    node->previous->next = node->next;
    node->next->previous = node->previous;
    release(node->view);
    crt_free_0048f17d(node);
    --list.count;
}

// 0041B100 adds two 32-bit coordinates to the drawing origin.
void translate_container_graphics(ImageGraphics* graphics, DWORD x, DWORD y) {
    graphics->x = static_cast<LONG>(static_cast<DWORD>(graphics->x) + x);
    graphics->y = static_cast<LONG>(static_cast<DWORD>(graphics->y) + y);
}

void __fastcall container_restore_00406810(Ref view, void*, ImageGraphics* graphics) {
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(view);
    if (children.count) {
        auto* node = children.head;
        do {
            node = node->previous;
            auto* const child = node->view;
            if (!method<BYTE (__thiscall*)(Ref), 0x10>(child)(child)) continue;
            translate_container_graphics(graphics, field<DWORD, 0x10>(child), field<DWORD, 0x14>(child));
            method<ContainerPaint, 0x14>(child)(child, graphics);
            translate_container_graphics(graphics, 0u - field<DWORD, 0x10>(child),
                                         0u - field<DWORD, 0x14>(child));
            if (field<DWORD, 0x20>(child) & 0x4000u) {
                field<Ref, 8>(child) = nullptr;
                auto* const removed = node;
                const bool first = node == children.head->next;
                if (!first) node = node->previous;
                erase_container_list_node(children, removed);
                if (first) node = children.head->next;
            }
        } while (node != children.head->next);
    }
    component_restore_snapshot_00405a50(view, nullptr, graphics);
}

// 0041B460 / 0041B500.
void push_container_clip(ImageGraphics* graphics, LONG x, LONG y, LONG width, LONG height) {
    const RECT bounds{
        static_cast<LONG>(static_cast<DWORD>(graphics->x) + static_cast<DWORD>(x)),
        static_cast<LONG>(static_cast<DWORD>(graphics->y) + static_cast<DWORD>(y)),
        width, height};
    auto* const head = graphics->clips;
    auto* const previous = head->previous;
    auto* const clip = ::new (cpp_allocate_0048c65e(sizeof(GraphicsClip))) GraphicsClip{
        head, previous, bounds};
    head->previous = clip;
    previous->next = clip;
    ++graphics->clipCount;
    refresh_dialog_graphics_clip_0041b3e0(graphics);
}

void pop_container_clip(ImageGraphics* graphics) {
    if (graphics->clipCount) {
        auto* const clip = graphics->clips->previous;
        clip->previous->next = clip->next;
        clip->next->previous = clip->previous;
        crt_free_0048f17d(clip);
        --graphics->clipCount;
    }
    refresh_dialog_graphics_clip_0041b3e0(graphics);
}

void __fastcall container_paint_004068e0(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(view);
    for (auto* node = children.head->next; node != children.head; node = node->next) {
        auto* const child = node->view;
        if (!field<BYTE, 0x28>(child) || (field<DWORD, 0x20>(child) & 1u)) continue;
        translate_container_graphics(graphics, field<DWORD, 0x10>(child), field<DWORD, 0x14>(child));
        if (field<DWORD, 0x20>(child) & 0x2000u) {
            push_container_clip(graphics, 0, 0, field<LONG, 0x18>(child), field<LONG, 0x1c>(child));
        }
        method<ContainerPaint, 0x18>(child)(child, graphics);
        if (field<DWORD, 0x20>(child) & 0x2000u) pop_container_clip(graphics);
        translate_container_graphics(graphics, 0u - field<DWORD, 0x10>(child),
                                     0u - field<DWORD, 0x14>(child));
    }
}

BYTE __fastcall container_accept_point_00406980(Ref view, void*, DWORD x, DWORD y) {
    if (field<BYTE, 0x8c>(view) && !method<ContainerHit, 0x90>(view)(view, x, y)) return 0;
    return static_cast<BYTE>(component_accept_point_00405aa0(view, nullptr, x, y));
}

// 00405AD0 uses signed bounds with exclusive right and bottom edges.
bool component_contains_point_00405ad0(Ref view, DWORD x, DWORD y) {
    const auto left = field<DWORD, 0x10>(view), top = field<DWORD, 0x14>(view);
    return static_cast<LONG>(x) >= static_cast<LONG>(left) &&
           static_cast<LONG>(x) < static_cast<LONG>(left + field<DWORD, 0x18>(view)) &&
           static_cast<LONG>(y) >= static_cast<LONG>(top) &&
           static_cast<LONG>(y) < static_cast<LONG>(top + field<DWORD, 0x1c>(view));
}

Ref __fastcall container_hit_test_004069c0(Ref view, void*, DWORD x, DWORD y) {
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(view);
    if (!children.count) return nullptr;
    auto* node = children.head;
    do {
        node = node->previous;
        auto* const child = node->view;
        if (!component_contains_point_00405ad0(child, x, y)) continue;
        if (!method<BYTE (__thiscall*)(Ref, DWORD, DWORD), 0x1c>(child)(
                child, x - field<DWORD, 0x10>(child), y - field<DWORD, 0x14>(child))) continue;
        const auto flags = field<DWORD, 0x20>(child);
        if ((flags & 0x80u) || (field<LONG, 0x90>(view) > 0 && !(flags & 0x8000u))) return nullptr;
        return child;
    } while (node != children.head->next);
    return nullptr;
}

Ref __fastcall container_forward_hit_004010e0(Ref view, void*, DWORD x, DWORD y) {
    return method<ContainerHit, 0x90>(view)(view, x, y);
}

Ref __fastcall container_hovered_00401100(Ref view, void*) { return field<Ref, 0x3c>(view); }

void update_container_hover_00406a50(Ref view, DWORD x, DWORD y) {
    auto* const hit = method<ContainerHit, 0x90>(view)(view, x, y);
    auto& hovered = field<Ref, 0x3c>(view);
    if (hit == hovered) return;
    if (auto* const previous = hovered) {
        method<Method, 0x24>(previous)(previous);
        hovered = hit;
        method<ComponentCursor, 0x74>(view)(view, field<Ref, 0x34>(view));
    } else {
        hovered = hit;
    }
    if (hit) method<ContainerPoint, 0x20>(hit)(hit, x - field<DWORD, 0x10>(hit),
                                               y - field<DWORD, 0x14>(hit));
}

void __fastcall container_pointer_enter_00406af0(Ref view, void*, DWORD x, DWORD y) {
    component_enter_pointer_00405930(view, nullptr, x, y);
    update_container_hover_00406a50(view, x, y);
}

void __fastcall container_pointer_leave_00406b20(Ref view, void*) {
    auto& hovered = field<Ref, 0x3c>(view);
    if (auto* const previous = hovered) {
        method<Method, 0x24>(previous)(previous);
        hovered = nullptr;
    }
    assign_reference(field<Ref, 0x84>(view), Ref{});
}

template <unsigned Slot>
void container_send_point(Ref child, DWORD x, DWORD y) {
    method<ContainerPoint, Slot>(child)(child, x - field<DWORD, 0x10>(child),
                                        y - field<DWORD, 0x14>(child));
}

template <unsigned Slot>
void container_send_button(Ref child, DWORD x, DWORD y, DWORD button) {
    method<void (__thiscall*)(Ref, DWORD, DWORD, DWORD), Slot>(child)(
        child, x - field<DWORD, 0x10>(child), y - field<DWORD, 0x14>(child), button);
}

void __fastcall container_pointer_move_00406b70(Ref view, void*, DWORD x, DWORD y) {
    update_container_hover_00406a50(view, x, y);
    if (auto* const child = field<Ref, 0x3c>(view)) container_send_point<0x30>(child, x, y);
}

BYTE __fastcall container_forward_wheel_00406bb0(Ref view, void*, DWORD delta, DWORD x, DWORD y) {
    const auto child = field<BYTE, 0x89>(view) ? field<Ref, 0x40>(view) : field<Ref, 0x3c>(view);
    if (!child) return 0;
    return method<BYTE (__thiscall*)(Ref, DWORD, DWORD, DWORD), 0x38>(child)(
        child, delta, x - field<DWORD, 0x10>(child), y - field<DWORD, 0x14>(child));
}

void __fastcall container_forward_pointer_notice_00406bf0(Ref view, void*, DWORD word) {
    if (auto* const child = field<Ref, 0x3c>(view)) {
        method<void (__thiscall*)(Ref, DWORD), 0x3c>(child)(child, word);
    }
}

void __fastcall container_drag_00406c10(Ref view, void*, DWORD x, DWORD y) {
    if (auto* const child = field<Ref, 0x3c>(view)) container_send_point<0x34>(child, x, y);
}

void __fastcall container_button_up_00406c40(Ref view, void*, DWORD x, DWORD y, DWORD button) {
    auto* const previous = field<Ref, 0x3c>(view);
    update_container_hover_00406a50(view, x, y);
    if (auto* const child = field<Ref, 0x3c>(view); child && child == previous) {
        container_send_button<0x2c>(child, x, y, button);
    }
}

void __fastcall container_button_down_00406c80(Ref view, void*, DWORD x, DWORD y, DWORD button) {
    update_container_hover_00406a50(view, x, y);
    if (auto* const child = field<Ref, 0x3c>(view)) container_send_button<0x28>(child, x, y, button);
}

// 00405B10 / 00427250 use an inclusive far edge for the first rectangle.
bool container_invalidation_overlaps(Ref first, Ref second) {
    const auto x = field<DWORD, 0x10>(first), y = field<DWORD, 0x14>(first);
    const auto otherX = field<DWORD, 0x10>(second), otherY = field<DWORD, 0x14>(second);
    return static_cast<LONG>(x + field<DWORD, 0x18>(first)) >= static_cast<LONG>(otherX) &&
           static_cast<LONG>(x) < static_cast<LONG>(otherX + field<DWORD, 0x18>(second)) &&
           static_cast<LONG>(y + field<DWORD, 0x1c>(first)) >= static_cast<LONG>(otherY) &&
           static_cast<LONG>(y) < static_cast<LONG>(otherY + field<DWORD, 0x1c>(second));
}

BYTE __fastcall container_invalidate_behind_00406cc0(Ref view, void*, Ref stop) {
    auto& state = field<BYTE, 0x28>(view);
    if (state == 2) return 0;
    state = 1;
    BYTE invalidated = 0;
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(view);
    for (auto* node = children.head; node != children.head->next;) {
        node = node->previous;
        auto* const child = node->view;
        if (child == stop) break;
        if (container_invalidation_overlaps(child, stop) && !(field<DWORD, 0x20>(child) & 1u)) {
            method<Method, 0x60>(child)(child);
            invalidated = 1;
        }
    }
    if (auto* const parent = field<Ref, 8>(view)) {
        method<BYTE (__thiscall*)(Ref, Ref), 0xa4>(parent)(parent, view);
    }
    return invalidated;
}

void __fastcall container_mark_dirty_00406d40(Ref view, void*) {
    auto& state = field<BYTE, 0x28>(view);
    if (state == 2) return;
    component_mark_dirty_00405c80(view, nullptr);
    state = 2;
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(view);
    for (auto* node = children.head->next; node != children.head; node = node->next) {
        method<Method, 0x64>(node->view)(node->view);
    }
}

void __fastcall container_attach_00406d80(Ref view, void*) {
    component_attach_00405c10(view, nullptr);
    field<BYTE, 0x8b>(view) = 0;
}

void __fastcall container_drop_snapshots_00406da0(Ref view, void*) {
    component_drop_snapshot_00405c60(view, nullptr);
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(view);
    for (auto* node = children.head->next; node != children.head; node = node->next) {
        method<Method, 0x6c>(node->view)(node->view);
    }
}

void __fastcall container_remove_child_00407070(Ref view, void*, Ref child) {
    if (field<Ref, 8>(child) != view) return;
    auto& clearing = field<BYTE, 0x8d>(view);
    if (!clearing && (field<DWORD, 0x20>(child) & 0x100u)) {
        method<Method, 0x60>(child)(child);
        if (auto* const root = resolve_component_root_00406160(view)) {
            publish_component_snapshot_00411d40(root, nullptr, field<ComponentSnapshot*, 0x38>(child));
        }
    } else {
        method<Method, 0x60>(view)(view);
    }
    ScopedText keepChild{retain(child)};
    auto* const node = field<WindowViewEntry*, 0xc>(child);
    field<Ref, 8>(child) = nullptr;
    erase_container_list_node(field<UpdaterList<WindowViewEntry>, 0x44>(view), node);
    if (!clearing) {
        // 00423E90 removes every embedded layout rule for this child.
        auto& rules = field<UpdaterList<WindowViewEntry>, 0x6c>(view);
        for (auto* rule = rules.head->next; rule != rules.head;) {
            auto* const entry = rule->view;
            const bool matches = method<BYTE (__thiscall*)(Ref, Ref), 8>(entry)(entry, child) != 0;
            auto* const current = rule;
            rule = rule->next;
            if (matches) erase_container_list_node(rules, current);
        }
    }
    if (field<Ref, 0x40>(view) == child) field<Ref, 0x40>(view) = nullptr;
    if (field<Ref, 0x3c>(view) == child) {
        field<Ref, 0x3c>(view) = nullptr;
        update_view_mouse_00406ab0(view);
    }
}

void __fastcall container_track_owner_004074f0(Ref view, void*, Ref child) {
    if (!field<BYTE, 0x29>(child)) return;
    ScopedText key{retain(child)};
    WindowTreeInsertion inserted;
    insert_manager_window_00479580(&field<WindowChildIndex, 0x50>(view), nullptr, &inserted, &key.object);
    release(std::exchange(key.object, nullptr));
    auto& state = field<BYTE, 0x29>(view);
    const bool wasClear = state == 0;
    state |= 1u;
    if (wasClear) {
        if (auto* const parent = field<Ref, 8>(view)) method<LayoutNotice, 0x9c>(parent)(parent, view);
    }
}

DWORD __fastcall container_scan_owners_004075b0(Ref view, void*, Ref request) {
    auto& owners = field<WindowChildIndex, 0x50>(view);
    bool kept = false;
    for (auto* node = owners.header->left; node != owners.header;) {
        auto* const child = node->key;
        auto& state = field<BYTE, 0x29>(child);
        if (state && field<Ref, 8>(child) == view &&
            method<BYTE (__thiscall*)(Ref, Ref), 0x40>(child)(child, request)) {
            kept = true;
            node = next_index_node(node);
            continue;
        }
        // 00406080 clears the explicit-owner bit and notifies the parent.
        if (state) {
            state &= ~2u;
            if (auto* const parent = field<Ref, 8>(child)) {
                method<LayoutNotice, 0x9c>(parent)(parent, child);
            }
        }
        auto* const removed = node;
        node = unlink_index_node(owners, removed);
        release(removed->key);
        crt_free_0048f17d(removed);
        --owners.count;
    }
    auto& state = field<BYTE, 0x29>(view);
    if (!kept) state &= ~1u;
    return state != 0;
}

void __fastcall container_set_cursor_00407690(Ref view, void*, Ref cursor) {
    const auto fallback = field<Ref, 0x34>(view);
    auto& current = field<Ref, 0x84>(view);
    if (auto* const hovered = field<Ref, 0x3c>(view); hovered && (field<DWORD, 0x20>(hovered) & 0x40u)) {
        if (current != fallback) {
            auto* const parent = field<Ref, 8>(view);
            method<ComponentCursor, 0x74>(parent)(parent, fallback);
        }
        return;
    }
    if (!cursor) cursor = fallback;
    if (current == cursor) return;
    assign_reference(current, cursor);
    if (auto* const parent = field<Ref, 8>(view)) method<ComponentCursor, 0x74>(parent)(parent, cursor);
}

void __fastcall container_gain_focus_00407730(Ref view, void*) {
    component_gain_focus_00406140(view, nullptr);
    if (auto* const child = field<Ref, 0x40>(view)) method<Method, 0x44>(child)(child);
}

void __fastcall container_lose_focus_00407750(Ref view, void*) {
    component_lose_focus_00406150(view, nullptr);
    if (auto* const child = field<Ref, 0x40>(view)) method<Method, 0x48>(child)(child);
}

void __fastcall container_focus_child_00407770(Ref view, void*, Ref child) {
    const auto flags = field<DWORD, 0x20>(view);
    if (flags & 0x81u) return;
    auto& focus = field<Ref, 0x40>(view);
    if (focus == child && (flags & 0x10u)) return;
    if (focus && (flags & 0x10u)) method<Method, 0x48>(focus)(focus);
    focus = child;
    if (!child) return;
    if (!(field<DWORD, 0x20>(view) & 0x10u)) {
        if (auto* const parent = field<Ref, 8>(view)) {
            method<LayoutNotice, 0x98>(parent)(parent, view);
            return;
        }
    }
    set_view_flags_00405eb0(view, 0x10, true);
    method<Method, 0x44>(child)(child);
}

void __fastcall container_child_visibility_004077f0(Ref view, void*, Ref child) {
    const bool unavailable = (field<DWORD, 0x20>(child) & 0x81u) != 0;
    auto& focus = field<Ref, 0x40>(view);
    if (focus == child && unavailable) {
        method<Method, 0x48>(child)(child);
        focus = nullptr;
    }
    // 00406020 translates the window mouse point even when it is outside the window.
    auto* const window = resolve_view_context_00406190(view, nullptr);
    auto x = field<DWORD, 0x10>(window), y = field<DWORD, 0x14>(window);
    for (auto* parent = view; parent; parent = field<Ref, 8>(parent)) {
        x -= field<DWORD, 0x10>(parent);
        y -= field<DWORD, 0x14>(parent);
    }
    if (component_contains_point_00405ad0(child, x, y) ||
        (field<Ref, 0x3c>(view) == child && unavailable)) {
        update_container_hover_00406a50(view, x, y);
    }
}

// 004060C0 checks focus eligibility against the parent's modal count.
bool component_can_focus_004060c0(Ref view) {
    const auto flags = field<DWORD, 0x20>(view);
    if ((flags & 0x89u) != 8u) return false;
    const auto parent = field<Ref, 8>(view);
    return !parent || field<LONG, 0x90>(parent) <= 0 || (flags & 0x8000u);
}

void request_component_focus_00406100(Ref view) {
    if ((field<DWORD, 0x20>(view) & 0x10u) || !component_can_focus_004060c0(view)) return;
    if (auto* const parent = field<Ref, 8>(view)) method<LayoutNotice, 0x98>(parent)(parent, view);
    else method<Method, 0x44>(view)(view);
}

Ref adjacent_container_child_00405cc0(Ref child, bool forward, bool wrap) {
    const auto parent = field<Ref, 8>(child);
    if (!parent) return nullptr;
    const auto head = field<UpdaterList<WindowViewEntry>, 0x44>(parent).head;
    const auto node = field<WindowViewEntry*, 0xc>(child);
    const auto adjacent = forward ? node->next : node->previous;
    if (adjacent != head) return adjacent->view;
    if (!wrap) return nullptr;
    return (forward ? head->next : head->previous)->view;
}

bool advance_container_focus_00407880(Ref view, bool forward, bool wrap) {
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(view);
    if (!field<BYTE, 0x8a>(view) || !children.count || !component_can_focus_004060c0(view)) return false;
    auto* child = field<Ref, 0x40>(view);
    field<BYTE, 0x8b>(view) = 1;
    if (!child) {
        child = (forward ? children.head->next : children.head->previous)->view;
    } else {
        if (auto* const nested = cast_container_via_0048ce19(child)) {
            if (advance_container_focus_00407880(nested, forward, false)) return true;
        }
        child = adjacent_container_child_00405cc0(child, forward, wrap);
    }
    for (DWORD visited = 0; visited < children.count; ++visited) {
        if (!child) return false;
        if (component_can_focus_004060c0(child)) {
            if (auto* const nested = cast_container_via_0048ce19(child)) {
                if (field<BYTE, 0x8a>(nested)) method<LayoutNotice, 0x98>(nested)(nested, nullptr);
                if (advance_container_focus_00407880(nested, forward, false)) return true;
            }
            break;
        }
        child = adjacent_container_child_00405cc0(child, forward, wrap);
    }
    if (!child) return false;
    request_component_focus_00406100(child);
    return true;
}

BYTE __fastcall container_key_down_004079e0(Ref view, void*, DWORD key) {
    if (key == 9) {
        const auto window = resolve_view_context_00406190(view, nullptr);
        if (advance_container_focus_00407880(view, !(field<DWORD, 0x18>(window) & 1u), true)) return 1;
    }
    const auto child = field<Ref, 0x40>(view);
    return child ? method<BYTE (__thiscall*)(Ref, DWORD), 0x50>(child)(child, key) : 0;
}

// 00407AA0 visits by breadth, borrowing the queue's component pointers.
Ref __fastcall container_find_tag_00407aa0(Ref view, void*, DWORD tag) {
    UpdaterList<WindowViewEntry> queue;
    construct_updater_list(queue, static_cast<BYTE>(tag));
    UpdaterCleanup cleanup{[&] {
        clear_updater_list(queue, [](WindowViewEntry&) {});
        free_updater_list_head(queue);
    }};
    const auto append = [&](Ref component) {
        auto* const head = queue.head;
        auto* const previous = head->previous;
        auto* const node = ::new (cpp_allocate_0048c65e(sizeof(WindowViewEntry))) WindowViewEntry{
            head, previous, component};
        head->previous = node;
        previous->next = node;
        ++queue.count;
    };
    append(view);
    for (auto* node = queue.head->next; node != queue.head; node = node->next) {
        auto* const component = node->view;
        if (field<DWORD, 0x24>(component) == tag) return component;
        if (auto* const nested = cast_container_via_0048ce19(component)) {
            auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(nested);
            for (auto* child = children.head->next; child != children.head; child = child->next) append(child->view);
        }
    }
    return nullptr;
}

BYTE __fastcall container_forward_key_up_00407a30(Ref view, void*, DWORD key) {
    auto* const child = field<Ref, 0x40>(view);
    if (!child) return 0;
    method<BYTE (__thiscall*)(Ref, DWORD), 0x54>(child)(child, key);
    return 1;
}

BYTE __fastcall container_forward_key_char_00407a50(Ref view, void*, DWORD word) {
    auto* const child = field<Ref, 0x40>(view);
    return child ? method<BYTE (__thiscall*)(Ref, DWORD), 0x4c>(child)(child, word) : 0;
}

BYTE __fastcall container_approve_children_00407a70(Ref view, void*) {
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(view);
    for (auto* node = children.head->next; node != children.head; node = node->next) {
        if (!method<BYTE (__thiscall*)(Ref), 0x58>(node->view)(node->view)) return 0;
    }
    return 1;
}

void* __fastcall delete_dialog_00407c70(Ref dialog, void*, unsigned flags) {
    destroy_dialog_00407c90(dialog, nullptr);
    if (flags & 1u) crt_free_0048f17d(dialog);
    return dialog;
}

void* __fastcall delete_ms_dialog_0040db40(Ref dialog, void*, unsigned flags) {
    destroy_ms_dialog_00401130(dialog, nullptr);
    if (flags & 1u) crt_free_0048f17d(dialog);
    return dialog;
}

void destroy_about_dialog_004011a0(Ref dialog) {
    field<NativeMethod const*, 0>(dialog) = about_dialog_vtable_004a73dc;
    const UpdaterCleanup base{[&] { destroy_ms_dialog_00401130(dialog, nullptr); }};
    const UpdaterCleanup text{[&] { release(field<Ref, 0xa8>(dialog)); }};
    const UpdaterCleanup first{[&] { release(field<Ref, 0xac>(dialog)); }};
    const UpdaterCleanup second{[&] { release(field<Ref, 0xb0>(dialog)); }};
    release(field<Ref, 0xb4>(dialog));
}

void* __fastcall delete_about_dialog_00401110(Ref dialog, void*, unsigned flags) {
    destroy_about_dialog_004011a0(dialog);
    if (flags & 1u) crt_free_0048f17d(dialog);
    return dialog;
}

// 004071E0 replaces only the list link; it does not detach or reattach the view.
void raise_dialog_004071e0(Ref parent, Ref dialog) {
    if (field<Ref, 8>(dialog) != parent) return;
    const ScopedText keepDialog{retain(dialog)};
    auto* const snapshot = field<ComponentSnapshot*, 0x38>(dialog);
    auto* const root = resolve_component_root_00406160(parent);
    if (snapshot) {
        method<Method, 0x60>(dialog)(dialog);
        publish_component_snapshot_00411d40(root, nullptr, snapshot);
    }
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(parent);
    erase_container_list_node(children, field<WindowViewEntry*, 0xc>(dialog));
    {
        const ScopedText incoming{retain(dialog)};
        field<WindowViewEntry*, 0xc>(dialog) =
            link_view_entry(children, root_handler_insert_position(children), incoming.object);
    }
    if (!snapshot) method<Method, 0x60>(parent)(parent);
}

void __fastcall dialog_resize_00407db0(Ref dialog, void*) {
    field<BYTE, 0x9c>(dialog) = 0;
    container_resize_004067e0(dialog, nullptr);
}

void __fastcall dialog_pointer_leave_00407e70(Ref dialog, void*) {
    container_pointer_leave_00406b20(dialog, nullptr);
    field<BYTE, 0x9c>(dialog) = 0;
}

void __fastcall dialog_button_down_00407dc0(Ref dialog, void*, DWORD x, DWORD y, DWORD button) {
    container_button_down_00406c80(dialog, nullptr, x, y, button);
    if (button != 0) return;
    request_component_focus_00406100(dialog);
    if (!field<BYTE, 0x9d>(dialog)) return;
    if (adjacent_container_child_00405cc0(dialog, true, false)) {
        raise_dialog_004071e0(field<Ref, 8>(dialog), dialog);
    }
    const auto hovered = field<Ref, 0x3c>(dialog);
    if (!hovered || !(field<DWORD, 0x20>(hovered) & 0x20u)) return;
    field<BYTE, 0x9c>(dialog) = 1;
    field<DWORD, 0x94>(dialog) = x;
    field<DWORD, 0x98>(dialog) = y;
}

void __fastcall dialog_button_up_00407e40(Ref dialog, void*, DWORD x, DWORD y, DWORD button) {
    container_button_up_00406c40(dialog, nullptr, x, y, button);
    if (button == 0) field<BYTE, 0x9c>(dialog) = 0;
}

void __fastcall dialog_drag_00407e90(Ref dialog, void*, DWORD x, DWORD y) {
    if (!field<BYTE, 0x9c>(dialog)) {
        container_drag_00406c10(dialog, nullptr, x, y);
        return;
    }
    auto* const root = resolve_component_root_00406160(dialog);
    auto left = static_cast<LONG>(field<DWORD, 0x10>(dialog) - field<DWORD, 0x94>(dialog) + x);
    auto top = static_cast<LONG>(field<DWORD, 0x14>(dialog) - field<DWORD, 0x98>(dialog) + y);
    if (field<BYTE, 0x9e>(dialog)) {
        const auto clamp = [](LONG position, DWORD size, DWORD outer) {
            if (static_cast<LONG>(static_cast<DWORD>(position) + size) > static_cast<LONG>(outer)) {
                position = static_cast<LONG>(outer - size);
            }
            return (std::max)(0L, position);
        };
        left = clamp(left, field<DWORD, 0x18>(dialog), field<DWORD, 0x18>(root));
        top = clamp(top, field<DWORD, 0x1c>(dialog), field<DWORD, 0x1c>(root));
    }
    if (left == field<LONG, 0x10>(dialog) && top == field<LONG, 0x14>(dialog)) return;
    RECT bounds{0, 0, field<LONG, 0x18>(dialog), field<LONG, 0x1c>(dialog)};
    auto* const parent = field<Ref, 8>(dialog);
    method<BYTE (__thiscall*)(Ref, Ref), 0xa4>(parent)(parent, dialog);
    method<ComponentInvalidate, 0x5c>(dialog)(dialog, &bounds);
    set_view_position_004057b0(dialog, left, top, true);
    method<ComponentInvalidate, 0x5c>(dialog)(dialog, &bounds);
    method<Method, 0x60>(dialog)(dialog);
}

// 0041E480 keeps the Window filter and forwards the optional view filter.
void finish_dialog_modal_0041e480(Ref window, int result, Ref dialog) {
    finish_modal_loop_0041fb20(field<WindowManager*, 0x78>(window), nullptr, result, window, dialog);
}

BYTE __fastcall dialog_key_down_00407f80(Ref dialog, void*, DWORD key) {
    if (container_key_down_004079e0(dialog, nullptr, key)) return 1;
    if (key != 0x1b || !field<BYTE, 0x9f>(dialog)) return 0;
    const auto result = field<int, 0xa0>(dialog);
    finish_dialog_modal_0041e480(resolve_view_context_00406190(dialog, nullptr), result, dialog);
    return 1;
}

BYTE __fastcall dialog_approve_00407fd0(Ref dialog, void*) {
    const auto window = resolve_view_context_00406190(dialog, nullptr);
    if (!container_approve_children_00407a70(dialog, nullptr)) return 0;
    if (field<WindowManager*, 0x78>(window)->modalView == dialog) {
        if (!field<BYTE, 0x9f>(dialog)) return 0;
        finish_dialog_modal_0041e480(window, field<int, 0xa0>(dialog), nullptr);
    }
    return 1;
}

void __fastcall dialog_event_00408020(Ref dialog, void*, ComponentEvent* event) {
    if (event->code == 0x14) {
        const auto button = field<Ref, 0xa4>(dialog);
        if (button && !(field<DWORD, 0x20>(button) & 0x80u)) {
            method<Method, 0x90>(button)(button);
            return;
        }
    }
    if (event->code == 0xf && (field<DWORD, 0x3c>(event->source) & 0x100u)) {
        const auto result = field<int, 0x24>(event->source);
        finish_dialog_modal_0041e480(resolve_view_context_00406190(dialog, nullptr), result, nullptr);
        return;
    }
    component_event_00405ea0(dialog, nullptr, event);
}

// 004021B0 handles only a press event from AboutDlg's own button (00402180).
void __fastcall about_dialog_event_004021b0(Ref dialog, void*, ComponentEvent* event) {
    if (event->source == field<Ref, 0xb4>(dialog) && event->code == 0xf) {
        finish_dialog_modal_0041e480(resolve_view_context_00406190(dialog, nullptr), -1, nullptr);
        return;
    }
    dialog_event_00408020(dialog, nullptr, event);
}

} // namespace

// 004A7758..004A7807. Focus and tag traversal call the native Container cast.
NativeMethod const root_view_vtable_004a7758[44]{
    reinterpret_cast<NativeMethod>(delete_container_00406380),                // 00
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),      // 04
    reinterpret_cast<NativeMethod>(container_resize_004067e0),                 // 08
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0),           // 0C
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00),             // 10
    reinterpret_cast<NativeMethod>(container_restore_00406810),                // 14
    reinterpret_cast<NativeMethod>(container_paint_004068e0),                  // 18
    reinterpret_cast<NativeMethod>(container_accept_point_00406980),           // 1C
    reinterpret_cast<NativeMethod>(container_pointer_enter_00406af0),          // 20
    reinterpret_cast<NativeMethod>(container_pointer_leave_00406b20),          // 24
    reinterpret_cast<NativeMethod>(container_button_down_00406c80),            // 28
    reinterpret_cast<NativeMethod>(container_button_up_00406c40),              // 2C
    reinterpret_cast<NativeMethod>(container_pointer_move_00406b70),           // 30
    reinterpret_cast<NativeMethod>(container_drag_00406c10),                    // 34
    reinterpret_cast<NativeMethod>(container_forward_wheel_00406bb0),           // 38
    reinterpret_cast<NativeMethod>(container_forward_pointer_notice_00406bf0), // 3C
    reinterpret_cast<NativeMethod>(container_scan_owners_004075b0),             // 40
    reinterpret_cast<NativeMethod>(container_gain_focus_00407730),             // 44
    reinterpret_cast<NativeMethod>(container_lose_focus_00407750),             // 48
    reinterpret_cast<NativeMethod>(container_forward_key_char_00407a50),        // 4C
    reinterpret_cast<NativeMethod>(container_key_down_004079e0),               // 50
    reinterpret_cast<NativeMethod>(container_forward_key_up_00407a30),          // 54
    reinterpret_cast<NativeMethod>(container_approve_children_00407a70),        // 58
    reinterpret_cast<NativeMethod>(component_forward_bounds_00405b30),         // 5C
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60),             // 60: 00406D70 jumps here
    reinterpret_cast<NativeMethod>(container_mark_dirty_00406d40),             // 64
    reinterpret_cast<NativeMethod>(container_attach_00406d80),                // 68
    reinterpret_cast<NativeMethod>(container_drop_snapshots_00406da0),         // 6C
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0),              // 70
    reinterpret_cast<NativeMethod>(container_set_cursor_00407690),            // 74
    reinterpret_cast<NativeMethod>(component_event_00405ea0),                  // 78
    reinterpret_cast<NativeMethod>(container_hovered_00401100),                // 7C
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),           // 80
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),           // 84
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),           // 88
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),           // 8C
    reinterpret_cast<NativeMethod>(container_hit_test_004069c0),               // 90
    reinterpret_cast<NativeMethod>(container_forward_hit_004010e0),           // 94
    reinterpret_cast<NativeMethod>(container_focus_child_00407770),            // 98
    reinterpret_cast<NativeMethod>(container_track_owner_004074f0),            // 9C
    reinterpret_cast<NativeMethod>(container_child_visibility_004077f0),       // A0
    reinterpret_cast<NativeMethod>(container_invalidate_behind_00406cc0),      // A4
    reinterpret_cast<NativeMethod>(container_remove_child_00407070),           // A8
    reinterpret_cast<NativeMethod>(container_find_tag_00407aa0),               // AC
};

namespace {

void __fastcall resize_update_control_00442520(Ref control, void*) {
    container_resize_004067e0(control, nullptr);
}

BYTE __fastcall update_control_key_down_00443270(Ref control, void*, DWORD key) {
    const auto index = field<DWORD, 0x94>(control) - 1u;
    if (key == VK_ESCAPE && index < 9) {
        auto* const page = current_update_page(control);
        method<Method, 0xb0>(page)(page);
        return 1;
    }
    return container_key_down_004079e0(control, nullptr, key);
}

void __fastcall update_control_event_00442510(Ref control, void*, ComponentEvent* event) {
    component_event_00405ea0(control, nullptr, event);
}

// 004A9374..004A9423. Four slots differ from the Container table.
NativeMethod const update_control_vtable_004a9374[44]{
    reinterpret_cast<NativeMethod>(delete_update_control_00442300),          // 00
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),     // 04
    reinterpret_cast<NativeMethod>(resize_update_control_00442520),          // 08
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0),         // 0C
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00),           // 10
    reinterpret_cast<NativeMethod>(container_restore_00406810),              // 14
    reinterpret_cast<NativeMethod>(container_paint_004068e0),                 // 18
    reinterpret_cast<NativeMethod>(container_accept_point_00406980),         // 1C
    reinterpret_cast<NativeMethod>(container_pointer_enter_00406af0),         // 20
    reinterpret_cast<NativeMethod>(container_pointer_leave_00406b20),         // 24
    reinterpret_cast<NativeMethod>(container_button_down_00406c80),           // 28
    reinterpret_cast<NativeMethod>(container_button_up_00406c40),             // 2C
    reinterpret_cast<NativeMethod>(container_pointer_move_00406b70),          // 30
    reinterpret_cast<NativeMethod>(container_drag_00406c10),                  // 34
    reinterpret_cast<NativeMethod>(container_forward_wheel_00406bb0),         // 38
    reinterpret_cast<NativeMethod>(container_forward_pointer_notice_00406bf0), // 3C
    reinterpret_cast<NativeMethod>(container_scan_owners_004075b0),           // 40
    reinterpret_cast<NativeMethod>(container_gain_focus_00407730),            // 44
    reinterpret_cast<NativeMethod>(container_lose_focus_00407750),            // 48
    reinterpret_cast<NativeMethod>(container_forward_key_char_00407a50),     // 4C
    reinterpret_cast<NativeMethod>(update_control_key_down_00443270),        // 50
    reinterpret_cast<NativeMethod>(container_forward_key_up_00407a30),       // 54
    reinterpret_cast<NativeMethod>(container_approve_children_00407a70),    // 58
    reinterpret_cast<NativeMethod>(component_forward_bounds_00405b30),      // 5C
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60),           // 60: 00406D70 jumps here
    reinterpret_cast<NativeMethod>(container_mark_dirty_00406d40),           // 64
    reinterpret_cast<NativeMethod>(container_attach_00406d80),               // 68
    reinterpret_cast<NativeMethod>(container_drop_snapshots_00406da0),       // 6C
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0),            // 70
    reinterpret_cast<NativeMethod>(container_set_cursor_00407690),           // 74
    reinterpret_cast<NativeMethod>(update_control_event_00442510),           // 78
    reinterpret_cast<NativeMethod>(container_hovered_00401100),              // 7C
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),         // 80
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),         // 84
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),         // 88
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),         // 8C
    reinterpret_cast<NativeMethod>(container_hit_test_004069c0),             // 90
    reinterpret_cast<NativeMethod>(container_forward_hit_004010e0),         // 94
    reinterpret_cast<NativeMethod>(container_focus_child_00407770),         // 98
    reinterpret_cast<NativeMethod>(container_track_owner_004074f0),          // 9C
    reinterpret_cast<NativeMethod>(container_child_visibility_004077f0),    // A0
    reinterpret_cast<NativeMethod>(container_invalidate_behind_00406cc0),    // A4
    reinterpret_cast<NativeMethod>(container_remove_child_00407070),         // A8
    reinterpret_cast<NativeMethod>(container_find_tag_00407aa0),             // AC
};

} // namespace

// The Dialog tables have the same 44-slot prefix except for +00 and +78.
#define SIERRAUP_DIALOG_SLOTS(deleter, event) \
    reinterpret_cast<NativeMethod>(deleter), /* 00 */ \
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0), \
    reinterpret_cast<NativeMethod>(dialog_resize_00407db0), \
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0), \
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00), /* 10 */ \
    reinterpret_cast<NativeMethod>(container_restore_00406810), \
    reinterpret_cast<NativeMethod>(container_paint_004068e0), \
    reinterpret_cast<NativeMethod>(container_accept_point_00406980), \
    reinterpret_cast<NativeMethod>(container_pointer_enter_00406af0), /* 20 */ \
    reinterpret_cast<NativeMethod>(dialog_pointer_leave_00407e70), \
    reinterpret_cast<NativeMethod>(dialog_button_down_00407dc0), \
    reinterpret_cast<NativeMethod>(dialog_button_up_00407e40), \
    reinterpret_cast<NativeMethod>(container_pointer_move_00406b70), /* 30 */ \
    reinterpret_cast<NativeMethod>(dialog_drag_00407e90), \
    reinterpret_cast<NativeMethod>(container_forward_wheel_00406bb0), \
    reinterpret_cast<NativeMethod>(container_forward_pointer_notice_00406bf0), \
    reinterpret_cast<NativeMethod>(container_scan_owners_004075b0), /* 40 */ \
    reinterpret_cast<NativeMethod>(container_gain_focus_00407730), \
    reinterpret_cast<NativeMethod>(container_lose_focus_00407750), \
    reinterpret_cast<NativeMethod>(container_forward_key_char_00407a50), \
    reinterpret_cast<NativeMethod>(dialog_key_down_00407f80), /* 50 */ \
    reinterpret_cast<NativeMethod>(container_forward_key_up_00407a30), \
    reinterpret_cast<NativeMethod>(dialog_approve_00407fd0), \
    reinterpret_cast<NativeMethod>(component_forward_bounds_00405b30), \
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60), /* 60: 00406D70 jumps here */ \
    reinterpret_cast<NativeMethod>(container_mark_dirty_00406d40), \
    reinterpret_cast<NativeMethod>(container_attach_00406d80), \
    reinterpret_cast<NativeMethod>(container_drop_snapshots_00406da0), \
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0), /* 70 */ \
    reinterpret_cast<NativeMethod>(container_set_cursor_00407690), \
    reinterpret_cast<NativeMethod>(event), \
    reinterpret_cast<NativeMethod>(container_hovered_00401100), \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), /* 80 */ \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), \
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0), \
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0), \
    reinterpret_cast<NativeMethod>(container_hit_test_004069c0), /* 90 */ \
    reinterpret_cast<NativeMethod>(container_forward_hit_004010e0), \
    reinterpret_cast<NativeMethod>(container_focus_child_00407770), \
    reinterpret_cast<NativeMethod>(container_track_owner_004074f0), \
    reinterpret_cast<NativeMethod>(container_child_visibility_004077f0), /* A0 */ \
    reinterpret_cast<NativeMethod>(container_invalidate_behind_00406cc0), \
    reinterpret_cast<NativeMethod>(container_remove_child_00407070), \
    reinterpret_cast<NativeMethod>(container_find_tag_00407aa0)

NativeMethod const dialog_vtable_004a7824[44]{
    SIERRAUP_DIALOG_SLOTS(delete_dialog_00407c70, dialog_event_00408020)
};
NativeMethod const ms_dialog_vtable_004a8070[44]{
    SIERRAUP_DIALOG_SLOTS(delete_ms_dialog_0040db40, dialog_event_00408020)
};
NativeMethod const message_dialog_vtable_004a83c8[44]{
    SIERRAUP_DIALOG_SLOTS(delete_message_dialog_0040e770, dialog_event_00408020)
};
NativeMethod const about_dialog_vtable_004a73dc[45]{
    SIERRAUP_DIALOG_SLOTS(delete_about_dialog_00401110, about_dialog_event_004021b0),
    reinterpret_cast<NativeMethod>(initialize_about_dialog_004012b0), // B0
};
#undef SIERRAUP_DIALOG_SLOTS

namespace {
extern NativeMethod const scroll_inner_vtable_004a86ac[44];
extern NativeMethod const scroll_area_vtable_004a8850[47];
extern NativeMethod const ms_scroll_container_vtable_004a7fb8[45];
extern NativeMethod const scrollbar_scroller_vtable_004a8910[45];
extern NativeMethod const ms_scrollbar_vtable_004a7f04[44];
extern NativeMethod const scrollbar_vtable_004a89c8[44];
extern NativeMethod const text_area_vtable_004a8bc8[48];
extern NativeMethod const welcome_page_vtable_004a9d70[46];
extern NativeMethod const web_launch_page_vtable_004a9654[46];
extern NativeMethod const optional_patch_page_vtable_004a9a50[46];
extern NativeMethod const motd_page_vtable_004a9be0[46];
extern NativeMethod const version_check_page_vtable_004a9b18[47];
extern NativeMethod const proxy_page_vtable_004a9ca0[47];
extern NativeMethod const patch_details_page_vtable_004a9984[47];
extern NativeMethod const host_selection_page_vtable_004a9888[47];
extern const std::array<NativeMethod, 47> download_page_vtable_004a9714;
extern NativeMethod const report_list_vtable_004a8300[45];
extern NativeMethod const report_header_vtable_004a824c[44];
extern NativeMethod const report_area_vtable_004a85e4[49];
}

// These rebuilt Container tables use offset-zero bases and have no RTTI slot.
Ref __cdecl cast_container_via_0048ce19(Ref component) {
    if (!component) return nullptr;
    const auto* table = field<NativeMethod const*, 0>(component);
    if (table == root_view_vtable_004a7758 || table == root_container_vtable_004a879c ||
        table == dialog_vtable_004a7824 || table == ms_dialog_vtable_004a8070 ||
        table == message_dialog_vtable_004a83c8 || table == about_dialog_vtable_004a73dc ||
        table == update_control_vtable_004a9374 || table == scroll_inner_vtable_004a86ac ||
        table == scroll_area_vtable_004a8850 || table == ms_scroll_container_vtable_004a7fb8 ||
        table == scrollbar_scroller_vtable_004a8910 || table == ms_scrollbar_vtable_004a7f04 ||
        table == scrollbar_vtable_004a89c8 || table == text_area_vtable_004a8bc8 ||
        table == welcome_page_vtable_004a9d70 || table == web_launch_page_vtable_004a9654 ||
        table == optional_patch_page_vtable_004a9a50 || table == motd_page_vtable_004a9be0 ||
        table == version_check_page_vtable_004a9b18 || table == proxy_page_vtable_004a9ca0 ||
        table == patch_details_page_vtable_004a9984 || table == host_selection_page_vtable_004a9888 ||
        table == download_page_vtable_004a9714.data() || table == report_list_vtable_004a8300 ||
        table == report_header_vtable_004a824c || table == report_area_vtable_004a85e4) {
        return component;
    }
    return nullptr;
}

namespace {

RootContainerStorage& root_container_storage(Ref view) {
    return *reinterpret_cast<RootContainerStorage*>(view);
}

Ref __fastcall root_hit_test_00411ef0(Ref view, void*, DWORD x, DWORD y) {
    return container_hit_test_004069c0(view, nullptr, x, y);
}

void __fastcall root_resize_00411f10(Ref view, void*) {
    container_resize_004067e0(view, nullptr);
    root_container_storage(view).savedBounds = {
        field<LONG, 0x10>(view), field<LONG, 0x14>(view),
        field<LONG, 0x18>(view), field<LONG, 0x1c>(view)};
}

void __fastcall root_restore_00411f40(Ref view, void*, ImageGraphics* graphics) {
    container_restore_00406810(view, nullptr, graphics);
    auto& dirty = root_container_storage(view).dirty;
    // Start at the header and walk backward by sequence, then release the entries.
    for (auto* node = dirty.header; node != dirty.header->left;) {
        node = previous_resource_node(node);
        blit_image_to_graphics(graphics, node->entry.owner, node->entry.word10, node->entry.word14);
    }
    clear_window_index(dirty);
}

void __fastcall root_paint_00412080(Ref view, void*, ImageGraphics* graphics) {
    auto& bounds = root_container_storage(view).savedBounds;
    push_container_clip(graphics, bounds.left, bounds.top, bounds.right, bounds.bottom);
    container_paint_004068e0(view, nullptr, graphics);
    pop_container_clip(graphics);
    bounds = {};
}

BYTE __fastcall root_invalidate_behind_004120e0(Ref view, void*, Ref child) {
    return container_invalidate_behind_00406cc0(view, nullptr, child);
}

// 004271B0 uses zero width or height to identify empty saved bounds.
void __fastcall root_extend_bounds_004120f0(Ref view, void*, const RECT* added) {
    auto& bounds = root_container_storage(view).savedBounds;
    if (!bounds.right || !bounds.bottom) {
        bounds = *added;
        return;
    }
    const auto farEdge = [](LONG origin, LONG extent) {
        return static_cast<LONG>(static_cast<DWORD>(origin) + static_cast<DWORD>(extent));
    };
    const LONG right = (std::max)(farEdge(bounds.left, bounds.right), farEdge(added->left, added->right));
    const LONG bottom = (std::max)(farEdge(bounds.top, bounds.bottom), farEdge(added->top, added->bottom));
    bounds.left = (std::min)(bounds.left, added->left);
    bounds.top = (std::min)(bounds.top, added->top);
    bounds.right = static_cast<LONG>(static_cast<DWORD>(right) - static_cast<DWORD>(bounds.left));
    bounds.bottom = static_cast<LONG>(static_cast<DWORD>(bottom) - static_cast<DWORD>(bounds.top));
}

void notify_root_key_listener(Ref listener, DWORD key, DWORD kind) {
    if (listener) method<void (__thiscall*)(Ref, DWORD, DWORD), 4>(listener)(listener, key, kind);
}

BYTE __fastcall root_key_down_00412110(Ref view, void*, DWORD key) {
    container_key_down_004079e0(view, nullptr, key);
    notify_root_key_listener(root_container_storage(view).listener, key, 0);
    return 1;
}

BYTE __fastcall root_key_up_00412140(Ref view, void*, DWORD key) {
    container_forward_key_up_00407a30(view, nullptr, key);
    notify_root_key_listener(root_container_storage(view).listener, key, 1);
    return 1;
}

BYTE __fastcall root_key_char_00412170(Ref view, void*, DWORD key) {
    container_forward_key_char_00407a50(view, nullptr, key);
    notify_root_key_listener(root_container_storage(view).listener, key, 2);
    return 1;
}

void move_root_cursor_view(Ref view, DWORD x, DWORD y) {
    auto& root = root_container_storage(view);
    if (!root.cursorView) return;
    method<Method, 0x60>(root.cursorView)(root.cursorView);
    auto* const cursor = field<Ref, 0x84>(view);
    const LONG left = static_cast<LONG>(x - field<DWORD, 0x10>(cursor));
    const LONG top = static_cast<LONG>(y - field<DWORD, 0x14>(cursor));
    set_view_position_004057b0(root.cursorView, left, top, false);
    RECT moved{left, top, field<LONG, 0x18>(root.cursorView), field<LONG, 0x1c>(root.cursorView)};
    method<ComponentInvalidate, 0x5c>(view)(view, &moved);
}

void __fastcall root_pointer_move_004121a0(Ref view, void*, DWORD x, DWORD y) {
    container_pointer_move_00406b70(view, nullptr, x, y);
    move_root_cursor_view(view, x, y);
}

void __fastcall root_drag_00412220(Ref view, void*, DWORD x, DWORD y) {
    auto& root = root_container_storage(view);
    if (!root.draggingWindow) {
        container_drag_00406c10(view, nullptr, x, y);
        move_root_cursor_view(view, x, y);
        return;
    }
    const DWORD originX = field<DWORD, 0x10>(view), originY = field<DWORD, 0x14>(view);
    const DWORD left = originX - root.dragX + x, top = originY - root.dragY + y;
    if (left == originX && top == originY) return;
    auto* const window = root.window;
    RECT frame{};
    method<void (__thiscall*)(Window*, RECT*, DWORD), 0x30>(window)(window, &frame, 0);
    method<void (__thiscall*)(Window*, DWORD, DWORD, LONG, LONG), 0x2c>(window)(
        window, left + static_cast<DWORD>(frame.left), top + static_cast<DWORD>(frame.top), -1, -1);
}

void __fastcall root_button_down_00412310(Ref view, void*, DWORD x, DWORD y, DWORD button) {
    container_button_down_00406c80(view, nullptr, x, y, button);
    auto& root = root_container_storage(view);
    if (button || !root.allowWindowDrag) return;
    auto* hovered = field<Ref, 0x3c>(view);
    if (root.window->flag75 && hovered) hovered = method<Ref (__thiscall*)(Ref), 0x7c>(hovered)(hovered);
    if (!hovered || !(field<DWORD, 0x20>(hovered) & 0x20u)) return;
    root.draggingWindow = 1;
    root.dragX = x;
    root.dragY = y;
}

void __fastcall root_pointer_enter_00412380(Ref view, void*, DWORD x, DWORD y) {
    container_pointer_enter_00406af0(view, nullptr, x, y);
}

void __fastcall root_pointer_leave_004123a0(Ref view, void*) {
    container_pointer_leave_00406b20(view, nullptr);
    auto& root = root_container_storage(view);
    root.draggingWindow = 0;
    if (root.cursorView) method<ComponentCursor, 0xa8>(view)(view, root.cursorView);
}

void __fastcall root_button_up_004123d0(Ref view, void*, DWORD x, DWORD y, DWORD button) {
    container_button_up_00406c40(view, nullptr, x, y, button);
    if (!button) root_container_storage(view).draggingWindow = 0;
}

void __fastcall root_remove_child_00412400(Ref view, void*, Ref child) {
    auto& root = root_container_storage(view);
    if (child != root.cursorView) {
        container_remove_child_00407070(view, nullptr, child);
        return;
    }
    // 0041DE10 takes the graphics object from the Window's backing image.
    auto* const graphics = static_cast<ImageGraphics*>(image_graphics_0041cb70(root.window->surface));
    translate_container_graphics(graphics, field<DWORD, 0x10>(child), field<DWORD, 0x14>(child));
    method<Method, 0x60>(child)(child);
    method<ContainerPaint, 0x14>(child)(child, graphics);
    translate_container_graphics(graphics, 0u - field<DWORD, 0x10>(child), 0u - field<DWORD, 0x14>(child));
    root.cursorView = nullptr;
    field<Ref, 8>(child) = nullptr;
    erase_container_list_node(field<UpdaterList<WindowViewEntry>, 0x44>(view),
                              field<WindowViewEntry*, 0xc>(child));
}

void set_component_visible_00405ee0(Ref view, BYTE visible) {
    const auto wasVisible = static_cast<BYTE>((field<DWORD, 0x20>(view) & 1u) == 0);
    if (visible == wasVisible) return;
    set_view_flags_00405eb0(view, 1, !visible);
    field<BYTE, 0x28>(view) = 0;
    if (auto* const parent = field<Ref, 8>(view)) method<ComponentCursor, 0xa0>(parent)(parent, view);
    method<Method, 0x60>(view)(view);
}

// 00405890 forwards to 00407370, which moves the other child before this one.
void place_component_after_00405890(Ref child, Ref preceding) {
    const auto parent = field<Ref, 8>(child);
    if (!parent || field<Ref, 8>(preceding) != parent) return;
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(parent);
    auto* const from = field<WindowViewEntry*, 0xc>(preceding);
    const auto* const to = field<WindowViewEntry*, 0xc>(child);
    auto* node = from;
    while (node != to && node != children.head) node = node->next;
    if (node != children.head) return;
    ScopedText keepPreceding{retain(preceding)};
    erase_container_list_node(children, from);
    ScopedText entryOwner{retain(preceding)};
    field<WindowViewEntry*, 0xc>(preceding) =
        link_view_entry(children, field<WindowViewEntry*, 0xc>(child), entryOwner.object);
}

void __fastcall root_set_cursor_004124a0(Ref view, void*, Ref cursor) {
    container_set_cursor_00407690(view, nullptr, cursor);
    auto& root = root_container_storage(view);
    if (!cursor) cursor = field<Ref, 0x34>(view);
    auto* const next = cursor ? field<Ref, 0xc>(cursor) : nullptr;
    if (root.cursorView == next) return;
    if (root.cursorView) method<ComponentCursor, 0xa8>(view)(view, root.cursorView);
    root.cursorView = next;
    if (!next) return;
    set_view_flags_00405eb0(next, 0x1900, true);
    set_component_visible_00405ee0(next, 1);
    cursor = field<Ref, 0x84>(view);
    const LONG x = static_cast<LONG>(root.window->pointerX - field<DWORD, 0x10>(cursor));
    const LONG y = static_cast<LONG>(root.window->pointerY - field<DWORD, 0x14>(cursor));
    set_view_position_004057b0(next, x, y, false);
    select_root_handler_00406e40(reinterpret_cast<RootView*>(view), nullptr, next);
    const auto last = field<UpdaterList<WindowViewEntry>, 0x44>(view).head->previous->view;
    if (last != next) place_component_after_00405890(next, last);
}

} // namespace

// 004A879C..004A884B. Unchanged slots use the same bodies as Container.
NativeMethod const root_container_vtable_004a879c[44]{
    reinterpret_cast<NativeMethod>(delete_root_container_00411a20),           // 00
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),     // 04
    reinterpret_cast<NativeMethod>(root_resize_00411f10),                      // 08
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0),          // 0C
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00),            // 10
    reinterpret_cast<NativeMethod>(root_restore_00411f40),                     // 14
    reinterpret_cast<NativeMethod>(root_paint_00412080),                       // 18
    reinterpret_cast<NativeMethod>(container_accept_point_00406980),          // 1C
    reinterpret_cast<NativeMethod>(root_pointer_enter_00412380),               // 20
    reinterpret_cast<NativeMethod>(root_pointer_leave_004123a0),               // 24
    reinterpret_cast<NativeMethod>(root_button_down_00412310),                 // 28
    reinterpret_cast<NativeMethod>(root_button_up_004123d0),                   // 2C
    reinterpret_cast<NativeMethod>(root_pointer_move_004121a0),                // 30
    reinterpret_cast<NativeMethod>(root_drag_00412220),                         // 34
    reinterpret_cast<NativeMethod>(container_forward_wheel_00406bb0),          // 38
    reinterpret_cast<NativeMethod>(container_forward_pointer_notice_00406bf0), // 3C
    reinterpret_cast<NativeMethod>(container_scan_owners_004075b0),            // 40
    reinterpret_cast<NativeMethod>(container_gain_focus_00407730),             // 44
    reinterpret_cast<NativeMethod>(container_lose_focus_00407750),             // 48
    reinterpret_cast<NativeMethod>(root_key_char_00412170),                    // 4C
    reinterpret_cast<NativeMethod>(root_key_down_00412110),                    // 50
    reinterpret_cast<NativeMethod>(root_key_up_00412140),                      // 54
    reinterpret_cast<NativeMethod>(container_approve_children_00407a70),       // 58
    reinterpret_cast<NativeMethod>(root_extend_bounds_004120f0),               // 5C
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60),             // 60: 00406D70 jumps here
    reinterpret_cast<NativeMethod>(container_mark_dirty_00406d40),            // 64
    reinterpret_cast<NativeMethod>(container_attach_00406d80),                // 68
    reinterpret_cast<NativeMethod>(container_drop_snapshots_00406da0),        // 6C
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0),              // 70
    reinterpret_cast<NativeMethod>(root_set_cursor_004124a0),                  // 74
    reinterpret_cast<NativeMethod>(component_event_00405ea0),                  // 78
    reinterpret_cast<NativeMethod>(container_hovered_00401100),                // 7C
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),          // 80
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),          // 84
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),          // 88
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0),          // 8C
    reinterpret_cast<NativeMethod>(root_hit_test_00411ef0),                    // 90
    reinterpret_cast<NativeMethod>(container_forward_hit_004010e0),           // 94
    reinterpret_cast<NativeMethod>(container_focus_child_00407770),           // 98
    reinterpret_cast<NativeMethod>(container_track_owner_004074f0),           // 9C
    reinterpret_cast<NativeMethod>(container_child_visibility_004077f0),       // A0
    reinterpret_cast<NativeMethod>(root_invalidate_behind_004120e0),           // A4
    reinterpret_cast<NativeMethod>(root_remove_child_00412400),                // A8
    reinterpret_cast<NativeMethod>(container_find_tag_00407aa0),              // AC
};

// 004A8DA4..004A8DE7. The base constructor and destructor both install this table.
NativeMethod const window_base_vtable_004a8da4[17]{
    reinterpret_cast<NativeMethod>(delete_window_base_0041d6f0),             // 00
    reinterpret_cast<NativeMethod>(clear_window_font_result_0041d6d0),      // 04
    reinterpret_cast<NativeMethod>(refresh_active_window_0041e840),         // 08
    reinterpret_cast<NativeMethod>(tick_window_0041e860),                   // 0C
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),    // 10
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),    // 14
    reinterpret_cast<NativeMethod>(window_ignore_one_004233f0),             // 18
    reinterpret_cast<NativeMethod>(window_ignore_one_004233f0),             // 1C
    reinterpret_cast<NativeMethod>(window_ignore_one_004233f0),             // 20
    reinterpret_cast<NativeMethod>(close_window_base_0041ded0),              // 24
    reinterpret_cast<NativeMethod>(open_window_base_0041de20),               // 28
    reinterpret_cast<NativeMethod>(window_ignore_bounds_0041e340),          // 2C
    reinterpret_cast<NativeMethod>(graphics_base_polygon_0041e350),         // 30
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0),    // 34
    reinterpret_cast<NativeMethod>(set_window_pointer_flag_0041e360),        // 38
    reinterpret_cast<NativeMethod>(window_ignore_one_004233f0),             // 3C
    reinterpret_cast<NativeMethod>(post_window_event_0041e4d0),              // 40
};

namespace {

struct Font {
    NativeMethod const* table;
    LONG references;
    FontDescription description;
};

struct MSFont {
    Font base;
    HFONT handle;
    HDC dc;
    TEXTMETRICA metrics;
};

static_assert(sizeof(Font) == 0x20 && offsetof(Font, references) == 4 &&
              offsetof(Font, description) == 8);
static_assert(sizeof(MSFont) == 0x60 && offsetof(MSFont, base) == 0 &&
              offsetof(MSFont, handle) == 0x20 && offsetof(MSFont, dc) == 0x24 &&
              offsetof(MSFont, metrics) == 0x28 &&
              offsetof(TEXTMETRICA, tmHeight) == 0 && offsetof(TEXTMETRICA, tmAscent) == 4 &&
              offsetof(TEXTMETRICA, tmDescent) == 8);

extern NativeMethod const font_base_vtable_004a8cc0[8];
extern NativeMethod const ms_font_vtable_004a910c[8];

Font* __fastcall construct_font_base_0041ad00(Font* font, void*, ImageDisplay*,
                                             const FontDescription* description) {
    font->references = 0;
    font->table = ref_base_vtable_004a7548;
    auto& face = font->description.face;
    face.allocator = description->face.allocator;
    initialize_updater_string(face);
    assign_string_00404580(face, description->face, 0, 0xffffffffu);
    font->description.style = description->style;
    font->description.points = description->points;
    font->table = font_base_vtable_004a8cc0;
    return font;
}

void destroy_font_base_0041aec0(Font* font) {
    font->table = font_base_vtable_004a8cc0;
    release_string(font->description.face);
    font->table = ref_base_vtable_004a7548;
}

Font* __fastcall delete_font_base_0041aea0(Font* font, void*, unsigned flags) {
    destroy_font_base_0041aec0(font);
    if (flags & 1u) crt_free_0048f17d(font);
    return font;
}

void __fastcall draw_font_base_0041ae70(Font*, void*, ImageDisplay*, const WideText* const*,
                                      WORD, WORD, LONG, LONG) {}

LONG __fastcall measure_font_base_0041ae80(Font*, void*, const WideText* const*, WORD, WORD) { return 0; }
LONG __fastcall font_base_char_width_0041ae90(Font*, void*, UINT) { return 0; }

NativeMethod const font_base_vtable_004a8cc0[8]{
    reinterpret_cast<NativeMethod>(delete_font_base_0041aea0),
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0),
    reinterpret_cast<NativeMethod>(draw_font_base_0041ae70),
    reinterpret_cast<NativeMethod>(measure_font_base_0041ae80),
    reinterpret_cast<NativeMethod>(font_base_char_width_0041ae90),
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0),
};

MSFont* __fastcall construct_ms_font_00435370(void* storage, void*, ImageDisplay* display,
                                              const FontDescription* description) {
    auto* const font = ::new (storage) MSFont;
    construct_font_base_0041ad00(&font->base, nullptr, display, description);
    font->base.table = ms_font_vtable_004a910c;
    font->dc = CreateCompatibleDC(display->dc);
    const int height = -MulDiv(description->points, 96, 72);
    const DWORD style = description->style;
    const char* const face = description->face.bytes;
    font->handle = CreateFontA(height, 0, 0, 0, style & 1u ? FW_BOLD : FW_NORMAL,
                               (style >> 1) & 1u, FALSE, FALSE, ANSI_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                               DEFAULT_PITCH, face ? face : "");
    SelectObject(font->dc, font->handle);
    GetTextMetricsA(font->dc, &font->metrics);
    return font;
}

void destroy_ms_font_00435440(MSFont* font) {
    font->base.table = ms_font_vtable_004a910c;
    DeleteObject(font->handle);
    DeleteDC(font->dc);
    destroy_font_base_0041aec0(&font->base);
}

MSFont* __fastcall delete_ms_font_00435420(MSFont* font, void*, unsigned flags) {
    destroy_ms_font_00435440(font);
    if (flags & 1u) crt_free_0048f17d(font);
    return font;
}

HGDIOBJ __fastcall select_ms_font_00435470(MSFont* font, void*, ImageDisplay* display) {
    return SelectObject(display->dc, font->handle);
}

void __fastcall draw_ms_font_00435490(MSFont* font, void*, ImageDisplay* display,
                                     const WideText* const* text, WORD offset, WORD count,
                                     LONG x, LONG y) {
    TextOutW(display->dc, x, y, (*text)->units + offset, count);
    if (!(font->base.description.style & 4u)) return;
    auto* const graphics = display->graphics;
    if (!graphics) return;

    using Metric = LONG (__thiscall*)(MSFont*);
    using Measure = LONG (__thiscall*)(MSFont*, const WideText* const*, WORD, WORD);
    const LONG descent = method<Metric, 0x1c>(font)(font);
    const LONG inset = descent < 3 ? 0 : descent / 2;
    const LONG height = method<Metric, 0x14>(font)(font);
    const LONG underlineY = static_cast<LONG>(static_cast<DWORD>(y) - inset + height - 1u);
    const auto line = method<GraphicsLine, 0x10>(graphics);
    const LONG width = method<Measure, 0x0c>(font)(font, text, offset, count);
    line(graphics, x, underlineY, static_cast<LONG>(static_cast<DWORD>(x) + width), underlineY);
}

LONG __fastcall measure_ms_font_00435550(MSFont* font, void*, const WideText* const* text,
                                        WORD offset, WORD count) {
    if (!count) return 0;
    SIZE extent;
    GetTextExtentPoint32W(font->dc, (*text)->units + offset, count, &extent);
    return extent.cx;
}

LONG __fastcall ms_font_char_width_004355a0(MSFont* font, void*, UINT character) {
    int width = 0;
    GetCharWidthW(font->dc, character, character, &width);
    return width;
}

LONG __fastcall ms_font_height_004355d0(MSFont* font, void*) { return font->metrics.tmHeight; }
LONG __fastcall ms_font_ascent_004355e0(MSFont* font, void*) { return font->metrics.tmAscent; }
LONG __fastcall ms_font_descent_004355f0(MSFont* font, void*) { return font->metrics.tmDescent; }

NativeMethod const ms_font_vtable_004a910c[8]{
    reinterpret_cast<NativeMethod>(delete_ms_font_00435420),
    reinterpret_cast<NativeMethod>(select_ms_font_00435470),
    reinterpret_cast<NativeMethod>(draw_ms_font_00435490),
    reinterpret_cast<NativeMethod>(measure_ms_font_00435550),
    reinterpret_cast<NativeMethod>(ms_font_char_width_004355a0),
    reinterpret_cast<NativeMethod>(ms_font_height_004355d0),
    reinterpret_cast<NativeMethod>(ms_font_ascent_004355e0),
    reinterpret_cast<NativeMethod>(ms_font_descent_004355f0),
};

using WindowBounds = void (__thiscall*)(Window*, RECT*, DWORD);
using MoveWindowBounds = void (__thiscall*)(Window*, LONG, LONG, LONG, LONG);

DWORD window_class_serial_004c8d84;

HWND& ms_window_handle(Window* window) {
    return field<HWND, 0xc4>(window);
}

} // namespace
} // namespace nr2003::runtime::sierraup

namespace WONAPI {

class SizeEvent final : public InputEvent {
public:
    SizeEvent(LONG x, LONG y, LONG width, LONG height) noexcept
        : InputEvent(1), x(x), y(y), width(width), height(height) {}

    LONG x, y, width, height;
};

class KeyEvent final : public InputEvent {
public:
    KeyEvent(DWORD type, DWORD key, DWORD modifiers) noexcept
        : InputEvent(type), key(key), modifiers(modifiers) {}

    void deliver() override {
        using namespace nr2003::runtime::sierraup;
        deliver_window_key_0041e550(window, reinterpret_cast<Ref>(this));
    }

    DWORD key, modifiers;
};

class MouseEvent final : public InputEvent {
public:
    MouseEvent(DWORD type, LONG x, LONG y, DWORD modifiers, LONG detail) noexcept
        : InputEvent(type), x(x), y(y), modifiers(modifiers), detail(detail) {}

    void deliver() override {
        using namespace nr2003::runtime::sierraup;
        deliver_window_pointer_0041e640(window, reinterpret_cast<Ref>(this));
    }

    LONG x, y;
    DWORD modifiers;
    LONG detail;
};

static_assert(sizeof(SizeEvent) == 0x20 && offsetof(SizeEvent, x) == 0x10 &&
              offsetof(SizeEvent, y) == 0x14 && offsetof(SizeEvent, width) == 0x18 &&
              offsetof(SizeEvent, height) == 0x1c);
static_assert(sizeof(KeyEvent) == 0x18 && offsetof(KeyEvent, key) == 0x10 &&
              offsetof(KeyEvent, modifiers) == 0x14);
static_assert(sizeof(MouseEvent) == 0x20 && offsetof(MouseEvent, x) == 0x10 &&
              offsetof(MouseEvent, y) == 0x14 && offsetof(MouseEvent, modifiers) == 0x18 &&
              offsetof(MouseEvent, detail) == 0x1c);

} // namespace WONAPI

namespace nr2003::runtime::sierraup {
namespace {

BYTE __fastcall is_other_modal_window_0041f990(WindowManager* manager, void*, Window* window) {
    return manager->modalWindow && manager->modalWindow != reinterpret_cast<Ref>(window);
}

void __fastcall update_ms_window_modifiers_004376a0(Window* window, void*) {
    auto& modifiers = field<DWORD, 0xc8>(window);
    modifiers = GetKeyState(VK_SHIFT) < 0 ? 1u : 0u;
    modifiers |= GetKeyState(VK_MENU) < 0 ? 2u : 0u;
    modifiers |= GetKeyState(VK_CONTROL) < 0 ? 4u : 0u;
}

void __fastcall post_ms_window_mouse_00437700(Window* window, void*, DWORD type, LONG detail,
                                              LPARAM position) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(WONAPI::MouseEvent));
    auto* const event = storage ? ::new (storage) WONAPI::MouseEvent(
        type, static_cast<SHORT>(LOWORD(position)), static_cast<SHORT>(HIWORD(position)),
        field<DWORD, 0xc8>(window), detail) : nullptr;
    method<EventNotice, 0x40>(window)(window, event);
}

} // namespace

LRESULT __fastcall handle_ms_window_message_004377a0(Window* window, void*, HWND handle, UINT message,
                                                     WPARAM wparam, LPARAM lparam) {
    const auto service = [&]() -> LRESULT {
        service_window_timers_00420c60(window->manager, nullptr);
        return 1;
    };
    const auto post = [&](WONAPI::WindowEventBase* event) {
        method<EventNotice, 0x40>(window)(window, event);
        return service();
    };
    const auto mouse = [&](DWORD type, LONG detail) {
        post_ms_window_mouse_00437700(window, nullptr, type, detail, lparam);
        return service();
    };
    const auto difference = [](LONG end, LONG start) {
        return static_cast<LONG>(static_cast<DWORD>(end) - start);
    };

    switch (message) {
    case WM_CREATE:
        method<WindowNotice, 0x48>(window)(window);
        return service();
    case WM_DESTROY:
        SetWindowLongA(handle, GWL_USERDATA, 0);
        ms_window_handle(window) = nullptr;
        activate_window_view_0041e080(reinterpret_cast<Ref>(window), nullptr);
        return service();
    case WM_MOVE:
    case WM_SIZE: {
        const bool size = message == WM_SIZE;
        if (size && wparam != SIZE_RESTORED && wparam != SIZE_MAXIMIZED) return service();
        auto* const storage = cpp_allocate_0048c65e(sizeof(WONAPI::SizeEvent));
        if (!storage) return post(nullptr);
        const LONG x = static_cast<SHORT>(LOWORD(lparam));
        const LONG y = static_cast<SHORT>(HIWORD(lparam));
        return post(size ? ::new (storage) WONAPI::SizeEvent(-1, -1, x, y)
                         : ::new (storage) WONAPI::SizeEvent(x, y, -1, -1));
    }
    case WM_ACTIVATE:
        if (LOWORD(wparam) && is_other_modal_window_0041f990(window->manager, nullptr, window)) {
            ShowWindow(ms_window_handle(reinterpret_cast<Window*>(window->manager->modalWindow)), SW_SHOW);
            return 0;
        }
        break;
    case WM_SETFOCUS:
    case WM_KILLFOCUS: {
        const bool focus = message == WM_SETFOCUS;
        if (focus) update_ms_window_modifiers_004376a0(window, nullptr);
        auto* const storage = cpp_allocate_0048c65e(sizeof(WONAPI::InputEvent));
        return post(storage ? ::new (storage) WONAPI::InputEvent(focus ? 11 : 12) : nullptr);
    }
    case WM_PAINT:
        method<WindowNotice, 0x44>(window)(window);
        return service();
    case WM_CLOSE:
        activate_window_view_0041e080(reinterpret_cast<Ref>(window), nullptr);
        return 1;
    case WM_SYSCOLORCHANGE:
    case WM_TIMER:
        return service();
    case WM_MOUSEACTIVATE:
        if (window->flag74) return MA_NOACTIVATE;
        break;
    case WM_NCLBUTTONDOWN:
    case WM_NCLBUTTONDBLCLK:
    case WM_NCRBUTTONDOWN:
    case WM_NCRBUTTONDBLCLK:
    case WM_NCMBUTTONDOWN:
    case WM_NCMBUTTONDBLCLK:
        remove_window_view_0041e4c0(window, nullptr, nullptr);
        if (is_other_modal_window_0041f990(window->manager, nullptr, window)) return 0;
        break;
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_CHAR: {
        if (message != WM_CHAR) update_ms_window_modifiers_004376a0(window, nullptr);
        auto* const storage = cpp_allocate_0048c65e(sizeof(WONAPI::KeyEvent));
        return post(storage ? ::new (storage) WONAPI::KeyEvent(
            message == WM_KEYDOWN ? 8 : message == WM_KEYUP ? 9 : 10,
            static_cast<DWORD>(wparam), field<DWORD, 0xc8>(window)) : nullptr);
    }
    case WM_SYSCOMMAND: {
        if (wparam != SC_MAXIMIZE) break;
        const LONG maxWidth = GetSystemMetrics(SM_CXMAXIMIZED);
        const LONG maxHeight = GetSystemMetrics(SM_CYMAXIMIZED);
        const bool limitSize = static_cast<LONG>(window->limit50) < maxWidth ||
                               static_cast<LONG>(window->limit54) < maxHeight;
        const LRESULT result = DefWindowProcA(handle, message, wparam, lparam);
        if (!limitSize) return result;

        const LONG width = (std::min)(maxWidth, static_cast<LONG>(window->limit50));
        const LONG height = (std::min)(maxHeight, static_cast<LONG>(window->limit54));
        SetWindowPos(handle, nullptr, difference(maxWidth, width) / 2,
                     difference(maxHeight, height) / 2, width, height, SWP_NOZORDER);
        return service();
    }
    case WM_MOUSEMOVE:      return mouse(2, 0);
    case WM_LBUTTONDOWN:   return mouse(3, 0);
    case WM_LBUTTONUP:     return mouse(6, 0);
    case WM_LBUTTONDBLCLK: return mouse(4, 0);
    case WM_RBUTTONDOWN:   return mouse(3, 2);
    case WM_RBUTTONUP:     return mouse(6, 2);
    case WM_RBUTTONDBLCLK: return mouse(4, 2);
    case WM_MBUTTONDOWN:   return mouse(3, 1);
    case WM_MBUTTONUP:     return mouse(6, 1);
    case WM_MBUTTONDBLCLK: return mouse(4, 1);
    case WM_MOUSEWHEEL:    return mouse(7, static_cast<SHORT>(HIWORD(wparam)));
    case WM_SIZING: {
        auto& bounds = *reinterpret_cast<RECT*>(lparam);
        const auto edge = [](LONG origin, DWORD extent) {
            return static_cast<LONG>(static_cast<DWORD>(origin) + extent);
        };
        const LONG left = bounds.left;
        if (difference(bounds.right, left) < static_cast<LONG>(window->width)) {
            bounds.right = edge(left, window->width);
        }
        const LONG top = bounds.top;
        if (difference(bounds.bottom, top) < static_cast<LONG>(window->height)) {
            bounds.bottom = edge(top, window->height);
        }
        if (difference(bounds.right, left) > static_cast<LONG>(window->limit50)) {
            bounds.right = edge(left, window->limit50);
        }
        if (difference(bounds.bottom, top) > static_cast<LONG>(window->limit54)) {
            bounds.bottom = edge(top, window->limit54);
        }
        return service();
    }
    }
    return DefWindowProcA(handle, message, wparam, lparam);
}

namespace {

LRESULT CALLBACK ms_window_proc_00437630(HWND handle, UINT message, WPARAM wparam, LPARAM lparam) {
    auto* window = reinterpret_cast<Window*>(GetWindowLongA(handle, GWL_USERDATA));
    if (!window) {
        if (message != WM_CREATE && message != WM_NCCREATE) {
            return DefWindowProcA(handle, message, wparam, lparam);
        }
        window = static_cast<Window*>(reinterpret_cast<const CREATESTRUCTA*>(lparam)->lpCreateParams);
        ms_window_handle(window) = handle;
        SetWindowLongA(handle, GWL_USERDATA, static_cast<LONG>(reinterpret_cast<LONG_PTR>(window)));
    }
    return handle_ms_window_message_004377a0(window, nullptr, handle, message, wparam, lparam);
}

Ref* __fastcall make_ms_window_font_00437050(Window* window, void*, Ref* output,
                                            const FontDescription* description) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(MSFont));
    Ref font = nullptr;
    if (storage) {
        UpdaterCleanup freeStorage{[&] { crt_free_0048f17d(storage); }};
        font = reinterpret_cast<Ref>(construct_ms_font_00435370(
            storage, nullptr, reinterpret_cast<ImageDisplay*>(window->display), description));
        freeStorage.dismiss();
    }
    *output = retain(font);
    return output;
}

// The root stores an origin and size. User32 takes two corners.
RECT ms_window_dirty_rect(Ref root) {
    const DWORD left = field<DWORD, 0x94>(root), top = field<DWORD, 0x98>(root);
    return {static_cast<LONG>(left), static_cast<LONG>(top),
            static_cast<LONG>(left + field<DWORD, 0x9c>(root)),
            static_cast<LONG>(top + field<DWORD, 0xa0>(root))};
}

BYTE __fastcall refresh_ms_window_00437f80(Window* window, void*) {
    if (!refresh_active_window_0041e840(window, nullptr)) return 0;
    const auto root = window->root;
    if (field<BYTE, 0x28>(root)) {
        const RECT dirty = ms_window_dirty_rect(root);
        InvalidateRect(ms_window_handle(window), &dirty, FALSE);
    }
    return 1;
}

void __fastcall tick_ms_window_00438000(Window* window, void*, DWORD elapsed) {
    tick_window_0041e860(window, nullptr, elapsed);
    if (!window->buttonState[3]) return;

    POINT cursor;
    GetCursorPos(&cursor);
    const HWND underCursor = WindowFromPoint(cursor);
    ScreenToClient(ms_window_handle(window), &cursor);
    if (underCursor == ms_window_handle(window) &&
        component_contains_point_00405ad0(window->root, cursor.x, cursor.y)) return;

    auto* const storage = cpp_allocate_0048c65e(sizeof(WONAPI::InputEvent));
    auto* const event = storage ? ::new (storage) WONAPI::InputEvent(13) : nullptr;
    method<EventNotice, 0x40>(window)(window, event);
}

void __fastcall set_ms_window_caption_004373a0(Window* window, void*) {
    CountedString title{};
    const UpdaterCleanup releaseTitle{[&] { release_string(title); }};
    {
        const ScopedCountedString bytes([&](CountedString& value) {
            copy_text_bytes_0041c0d0(window->caption, &value);
        });
        copy_resource_context_string(title, bytes.value);
    }
    SetWindowTextA(ms_window_handle(window), title.bytes ? title.bytes : "");
}

void __fastcall apply_ms_window_cursor_004375f0(Window*, void*, Ref cursor) {
    SetCursor(field<HCURSOR, 0x18>(cursor));
}

void __fastcall show_ms_window_cursor_00437610(Window*, void*, DWORD visible) {
    if (!static_cast<BYTE>(visible)) SetCursor(nullptr);
}

void __fastcall show_ms_window_004375c0(Window* window, void*, DWORD visible) {
    ShowWindow(ms_window_handle(window), !static_cast<BYTE>(visible) ? SW_HIDE :
               window->flag74 ? SW_SHOWNA : SW_SHOW);
}

void __fastcall close_ms_window_00437370(Window* window, void*) {
    close_window_base_0041ded0(window, nullptr);
    if (const HWND handle = ms_window_handle(window)) {
        DestroyWindow(handle);
        ms_window_handle(window) = nullptr;
    }
}

void __fastcall center_window_0041e2d0(Window* window) {
    RECT desktop{}, bounds{};
    auto* const manager = window->manager;
    method<void (__thiscall*)(WindowManager*, RECT*), 0x10>(manager)(manager, &desktop);
    method<WindowBounds, 0x30>(window)(window, &bounds, 0);
    method<MoveWindowBounds, 0x2c>(window)(window, (desktop.right - bounds.right) / 2,
                                          (desktop.bottom - bounds.bottom) / 2,
                                          bounds.right, bounds.bottom);
}

void __fastcall open_ms_window_004370e0(Window* window, void*, const RECT* bounds) {
    open_window_base_0041de20(window, nullptr, bounds);

    char className[32];
    const auto serial = window_class_serial_004c8d84++;
    std::snprintf(className, sizeof(className), "WndClass%d", static_cast<int>(serial));
    WNDCLASSA cls{};
    cls.lpfnWndProc = ms_window_proc_00437630;
    cls.hInstance = field<HINSTANCE, 0x10c>(window->manager);
    cls.hCursor = LoadCursorA(nullptr, MAKEINTRESOURCEA(32512));
    cls.lpszClassName = className;
    RegisterClassA(&cls);

    HWND parent = nullptr;
    DWORD style = WS_OVERLAPPEDWINDOW;
    if (window->parent) {
        parent = ms_window_handle(window->parent);
        style |= WS_POPUP;
    }
    const DWORD flags = window->style;
    if (flags & 0x20) style = WS_POPUP;
    if (flags & 0x04) style &= ~WS_SYSMENU;
    if (flags & 0x08) style &= ~WS_MINIMIZEBOX;
    if (flags & 0x10) style &= ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
    const LONG x = flags & 0x80 ? CW_USEDEFAULT : bounds->left;
    const LONG y = flags & 0x80 ? CW_USEDEFAULT : bounds->top;

    const ScopedCountedString title([&](CountedString& value) {
        const ScopedCountedString bytes([&](CountedString& converted) {
            copy_text_bytes_0041c0d0(window->caption, &converted);
        });
        copy_resource_context_string(value, bytes.value);
    });
    const auto instance = field<HINSTANCE, 0x10c>(window->manager);
    const HWND created = CreateWindowExA(0, className, title.value.bytes ? title.value.bytes : "",
                                         style, x, y, bounds->right, bounds->bottom,
                                         parent, nullptr, instance, window);
    if (created && (window->style & 0x60) == 0x40) {
        RECT outer{}, client{};
        method<WindowBounds, 0x30>(window)(window, &outer, 0);
        method<WindowBounds, 0x30>(window)(window, &client, 1);
        method<MoveWindowBounds, 0x2c>(window)(window, outer.left, outer.top,
            bounds->right - client.right + outer.right, bounds->bottom - client.bottom + outer.bottom);
    }
    if (window->style & 1) center_window_0041e2d0(window);
    if (!(window->style & 2)) method<WindowFlag, 0x20>(window)(window, 1);
    if (window->icon) method<Method, 0x14>(window)(window);
}

void __fastcall move_ms_window_004374b0(Window* window, void*, LONG x, LONG y,
                                       LONG width, LONG height) {
    if (width == -1 || height == -1) {
        RECT bounds{};
        method<WindowBounds, 0x30>(window)(window, &bounds, 0);
        if (width == -1) width = bounds.right;
        if (height == -1) height = bounds.bottom;
    }
    MoveWindow(ms_window_handle(window), x, y, width, height, TRUE);
}

void __fastcall get_ms_window_bounds_00437520(Window* window, void*, RECT* output, DWORD client) {
    RECT rect;
    if (static_cast<BYTE>(client)) {
        GetClientRect(ms_window_handle(window), &rect);
        POINT origin{rect.left, rect.top};
        ClientToScreen(ms_window_handle(window), &origin);
        output->left = origin.x;
        output->top = origin.y;
    } else {
        GetWindowRect(ms_window_handle(window), &rect);
        output->left = rect.left;
        output->top = rect.top;
    }
    output->right = static_cast<LONG>(static_cast<DWORD>(rect.right) - rect.left);
    output->bottom = static_cast<LONG>(static_cast<DWORD>(rect.bottom) - rect.top);
}

void __fastcall focus_ms_window_004375b0(Window* window, void*) {
    SetFocus(ms_window_handle(window));
}

void __fastcall capture_ms_window_pointer_00437770(Window* window, void*, DWORD capture) {
    if (static_cast<BYTE>(capture)) SetCapture(ms_window_handle(window));
    else ReleaseCapture();
}

void __fastcall paint_ms_window_004381f0(Window* window, void*) {
    PAINTSTRUCT paint;
    BeginPaint(ms_window_handle(window), &paint);
    if (field<BYTE, 0x28>(window->root)) {
        const RECT dirty = ms_window_dirty_rect(window->root);
        const RECT& update = paint.rcPaint;
        if (dirty.left < update.left || dirty.top < update.top ||
            dirty.right > update.right || dirty.bottom > update.bottom) {
            InvalidateRect(ms_window_handle(window), &dirty, FALSE);
        }
        auto root = window->root;
        const auto prepare = method<ContainerPaint, 0x14>(root);
        prepare(root, static_cast<ImageGraphics*>(image_graphics_0041cb70(window->surface)));
        root = window->root;
        const auto draw = method<ContainerPaint, 0x18>(root);
        draw(root, static_cast<ImageGraphics*>(image_graphics_0041cb70(window->surface)));
    }
    const auto surface = window->surface;
    method<ImageBlit, 4>(surface)(surface, reinterpret_cast<ImageDisplay*>(window->display),
        0, 0, 0, 0, field<WORD, 8>(surface), field<WORD, 0xa>(surface));
    EndPaint(ms_window_handle(window), &paint);
}

void __fastcall create_ms_window_display_004380c0(Window* window, void*) {
    auto* const storage = cpp_allocate_0048c65e(sizeof(ImageDisplay));
    Ref display = nullptr;
    if (storage) {
        UpdaterCleanup freeStorage{[&] { crt_free_0048f17d(storage); }};
        const HDC dc = GetDC(ms_window_handle(window));
        display = reinterpret_cast<Ref>(::new (storage) ImageDisplay{image_display_vtable_004a919c, 0, dc, nullptr});
        freeStorage.dismiss();
    }
    assign_reference(window->display, display);
    {
        ScopedText surface{nullptr};
        const auto root = window->root;
        make_native_image_004352e0(reinterpret_cast<ImageDisplay*>(window->display), nullptr,
                                  &surface.object, field<LONG, 0x18>(root), field<LONG, 0x1c>(root));
        assign_reference(window->surface, surface.object);
    }
    SetTimer(ms_window_handle(window), 0, 50, nullptr);
}

} // namespace

// 004A91E4..004A922F. The last two slots are specific to MSWindow.
NativeMethod const window_vtable_004a91e4[19]{
    reinterpret_cast<NativeMethod>(delete_ms_window_00436ff0),          // 00
    reinterpret_cast<NativeMethod>(make_ms_window_font_00437050),       // 04
    reinterpret_cast<NativeMethod>(refresh_ms_window_00437f80),        // 08
    reinterpret_cast<NativeMethod>(tick_ms_window_00438000),           // 0C
    reinterpret_cast<NativeMethod>(set_ms_window_caption_004373a0),    // 10
    reinterpret_cast<NativeMethod>(notify_ms_window_icon_00437480),    // 14
    reinterpret_cast<NativeMethod>(apply_ms_window_cursor_004375f0),    // 18
    reinterpret_cast<NativeMethod>(show_ms_window_cursor_00437610),     // 1C
    reinterpret_cast<NativeMethod>(show_ms_window_004375c0),            // 20
    reinterpret_cast<NativeMethod>(close_ms_window_00437370),           // 24
    reinterpret_cast<NativeMethod>(open_ms_window_004370e0),            // 28
    reinterpret_cast<NativeMethod>(move_ms_window_004374b0),           // 2C
    reinterpret_cast<NativeMethod>(get_ms_window_bounds_00437520),      // 30
    reinterpret_cast<NativeMethod>(focus_ms_window_004375b0),          // 34
    reinterpret_cast<NativeMethod>(set_window_pointer_flag_0041e360),  // 38
    reinterpret_cast<NativeMethod>(capture_ms_window_pointer_00437770), // 3C
    reinterpret_cast<NativeMethod>(post_window_event_0041e4d0),        // 40
    reinterpret_cast<NativeMethod>(paint_ms_window_004381f0),           // 44
    reinterpret_cast<NativeMethod>(create_ms_window_display_004380c0), // 48
};

namespace {

struct OverlayPlacement {
    Window* window;
    Ref view, modalView;
    DWORD flags;
    LONG x, y;
    RECT avoid;
};
static_assert(sizeof(OverlayPlacement) == 0x28 && offsetof(OverlayPlacement, avoid) == 0x18);

LONG add_screen_coordinate(LONG left, LONG right) {
    return static_cast<LONG>(static_cast<DWORD>(left) + static_cast<DWORD>(right));
}

LONG subtract_screen_coordinate(LONG left, LONG right) {
    return static_cast<LONG>(static_cast<DWORD>(left) - static_cast<DWORD>(right));
}

// 0041FB60 uses RECT fields as origin and extent. Avoidance follows the clamp.
void fit_overlay_0041fb60(WindowManager* manager, Window* window, Ref view, bool desktop,
                          const RECT& avoid) {
    RECT area{}, originalAvoid = avoid;
    if (desktop) {
        method<void (__thiscall*)(WindowManager*, RECT*), 0x10>(manager)(manager, &area);
        RECT client{};
        method<WindowBounds, 0x30>(window)(window, &client, 1);
        area.left = subtract_screen_coordinate(area.left, client.left);
        area.top = subtract_screen_coordinate(area.top, client.top);
    } else {
        area = field<RECT, 0x10>(window->root);
    }

    const auto fit = [&](LONG& coordinate, const LONG& extent, LONG lower, LONG span,
                         const LONG& avoidAt, const LONG& avoidSpan, LONG before, LONG gap,
                         auto move) {
        const LONG upper = add_screen_coordinate(lower, span);
        const bool overflow = add_screen_coordinate(coordinate, extent) > upper;
        if (overflow) move(subtract_screen_coordinate(upper, extent));
        else if (coordinate < lower) move(lower);
        else return;
        if (gap <= 0 || coordinate > add_screen_coordinate(avoidAt, avoidSpan) ||
            add_screen_coordinate(coordinate, extent) < avoidAt) return;
        move(overflow ? subtract_screen_coordinate(before, extent) : add_screen_coordinate(before, gap));
    };
    auto& bounds = field<RECT, 0x10>(view);
    fit(bounds.left, bounds.right, area.left, area.right, avoid.left, avoid.right,
        originalAvoid.left, originalAvoid.right,
        [&](LONG x) { set_view_position_004057b0(view, x, bounds.top, true); });
    fit(bounds.top, bounds.bottom, area.top, area.bottom, avoid.top, avoid.bottom,
        originalAvoid.top, originalAvoid.bottom,
        [&](LONG y) { set_view_position_004057b0(view, bounds.left, y, true); });
}

// 0041FDB0 keeps the stack entry borrowed. The root owns the attached view.
void attach_manager_overlay_0041fdb0(WindowManager* manager, const OverlayPlacement& placement) {
    ScopedText window{retain(reinterpret_cast<Ref>(placement.window))};
    ScopedText view{retain(placement.view)};
    if (manager->flag8a) return;
    const bool nested = (placement.flags & 0x1000u) && manager->viewStack.count;
    if (manager->cursorWindow != (nested ? manager->hoverWindow : window.object)) return;
    manager->flag8a = 1;
    if (manager->flag8b && !nested) remove_window_view_00420190(manager, nullptr, nullptr);

    auto* const owner = reinterpret_cast<Window*>(window.object);
    const LONG x = placement.x == -1 ? static_cast<LONG>(owner->pointerX) : placement.x;
    const LONG y = placement.y == -1 ? static_cast<LONG>(owner->pointerY) : placement.y;
    set_view_position_004057b0(view.object, x, y, true);
    manager->flag88 = 0;
    if (!nested) {
        manager->inputFlags = placement.flags;
        manager->hoverWindow = window.object;
        assign_reference(manager->retainedView, placement.modalView);
    }
    link_view_entry<false>(manager->viewStack, manager->viewStack.head, view.object);
    const bool popup = (manager->inputFlags & 0x400u) != 0;
    if (manager->inputFlags & 0x200u) fit_overlay_0041fb60(manager, owner, view.object, popup, placement.avoid);

    ScopedText host{nullptr};
    using Flag = void (__thiscall*)(Window*, DWORD);
    if (popup) {
        RECT bounds{};
        method<WindowBounds, 0x30>(owner)(owner, &bounds, 1);
        const auto& at = field<RECT, 0x10>(view.object);
        bounds.left = add_screen_coordinate(bounds.left, at.left);
        bounds.top = add_screen_coordinate(bounds.top, at.top);
        bounds.right = at.right;
        bounds.bottom = at.bottom;
        if (auto* pending = reinterpret_cast<Window*>(manager->retainedWindow)) {
            if (pending->parent == owner) {
                method<MoveWindowBounds, 0x2c>(pending)(pending, bounds.left, bounds.top, bounds.right, bounds.bottom);
                pending->flag74 = 1;
                method<Flag, 0x38>(pending)(pending, 1);
                host.object = retain(reinterpret_cast<Ref>(pending));
            } else {
                activate_window_view_0041e080(reinterpret_cast<Ref>(pending), nullptr);
            }
            assign_reference(manager->retainedWindow, static_cast<Ref>(nullptr));
        }
        if (!host.object) {
            host.object = retain(reinterpret_cast<Ref>(allocate_view(0xcc, construct_window)));
            auto* const newWindow = reinterpret_cast<Window*>(host.object);
            newWindow->flag75 = 1;
            newWindow->style = 0x20;
            newWindow->parent = owner;
            newWindow->flag74 = 1;
            method<void (__thiscall*)(Window*, const RECT*), 0x28>(newWindow)(newWindow, &bounds);
        }
        field<BYTE, 0x74>(host.object) = 1;
        if (manager->inputFlags & 0x80u) {
            method<Method, 0x34>(manager->hoverWindow)(manager->hoverWindow);
            auto* const root = field<Ref, 0xa8>(manager->hoverWindow);
            method<Method, 0x48>(root)(root);
        }
        set_view_position_004057b0(view.object, 0, 0, true);
    } else {
        host.object = retain(window.object);
    }
    set_view_flags_00405eb0(view.object, 0x1000, true);
    attach_window_view_0041e420(reinterpret_cast<Window*>(host.object), nullptr, view.object);
    if (manager->inputFlags & 0x80u) request_component_focus_00406100(view.object);
    if (manager->flag90) {
        auto* const target = reinterpret_cast<Window*>(manager->hoverWindow);
        method<Flag, 0x3c>(target)(target, 1);
    }
    manager->flag8a = 0;
    refresh_window_view_stack_0041f7d0(manager, nullptr);
}

// 0041C790 and 0041E4A0 supply a zero avoidance rectangle for Button tooltips.
void show_button_tooltip(Ref button, Ref tooltip) {
    auto* const window = reinterpret_cast<Window*>(resolve_view_context_00406190(button, nullptr));
    const OverlayPlacement placement{window, tooltip, nullptr, 0x2647,
        add_screen_coordinate(static_cast<LONG>(window->pointerX), 15),
        add_screen_coordinate(static_cast<LONG>(window->pointerY), 15), {}};
    attach_manager_overlay_0041fdb0(window->manager, placement);
}

} // namespace

namespace {
struct TextModelLine {
    TextModelLine* next;
    TextModelLine* previous;
    WORD end, nextStart, width;
};
struct TextControlModel {
    const void* vtable;
    LONG references;
    Ref text;
    Ref font;
    Ref embedded;
    UpdaterList<TextModelLine> lines;
    LONG width, height, wrapWidth;
    BYTE wrap, centerLines;
};
static_assert(sizeof(TextModelLine) == 0x10 && offsetof(TextModelLine, end) == 8);
static_assert(sizeof(TextControlModel) == 0x30 && offsetof(TextControlModel, references) == 4 &&
              offsetof(TextControlModel, text) == 8 &&
              offsetof(TextControlModel, font) == 0xc && offsetof(TextControlModel, embedded) == 0x10 &&
              offsetof(TextControlModel, lines) == 0x14 && offsetof(TextControlModel, width) == 0x20 &&
              offsetof(TextControlModel, height) == 0x24 && offsetof(TextControlModel, wrapWidth) == 0x28 &&
              offsetof(TextControlModel, wrap) == 0x2c && offsetof(TextControlModel, centerLines) == 0x2d);

// 0042AB40 leaves the derived table in place until all members are gone.
void destroy_wrapped_text_0042ab40(TextControlModel& model) {
    UpdaterCleanup base{[&] { model.vtable = ref_base_vtable_004a7548; }};
    UpdaterCleanup text{[&] { release(model.text); }};
    UpdaterCleanup font{[&] { release(model.font); }};
    UpdaterCleanup embedded{[&] { release(model.embedded); }};
    clear_updater_list(model.lines, [](TextModelLine&) {});
    free_updater_list_head(model.lines);
}

TextControlModel* __fastcall delete_wrapped_text_0042ab20(TextControlModel* model, void*, unsigned flags) {
    destroy_wrapped_text_0042ab40(*model);
    if (flags & 1u) crt_free_0048f17d(model);
    return model;
}

// The next word in stock is the start of "PatchList", not a method.
NativeMethod const wrapped_text_vtable_004a8fb4[]{
    reinterpret_cast<NativeMethod>(delete_wrapped_text_0042ab20),
};

using TextDimension = LONG (__thiscall*)(Ref);

LONG add_text_width(LONG left, LONG right) {
    return static_cast<LONG>(static_cast<DWORD>(left) + static_cast<DWORD>(right));
}

LONG subtract_text_width(LONG left, LONG right) {
    return static_cast<LONG>(static_cast<DWORD>(left) - static_cast<DWORD>(right));
}

// 0047A020 and 0042E1A0 leave the final two bytes of each node untouched.
void append_text_line(UpdaterList<TextModelLine>& lines, LONG end, LONG nextStart, LONG width) {
    auto* const head = lines.head;
    auto* const previous = head->previous;
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(TextModelLine))) TextModelLine;
    node->next = head;
    node->previous = previous ? previous : node;
    head->previous = node;
    node->previous->next = node;
    node->end = static_cast<WORD>(end);
    node->nextStart = static_cast<WORD>(nextStart);
    node->width = static_cast<WORD>(width);
    ++lines.count;
}

// 0042AC40 measures an embedded view or breaks counted text into lines.
void rebuild_text_control_0042ac40(TextControlModel& model) {
    if (!model.font) return;
    if (auto* const view = model.embedded) {
        LONG width = model.wrapWidth;
        using SetWidth = void (__thiscall*)(Ref, LONG);
        if (model.wrap) {
            if (!width) return;
            method<SetWidth, 0x6c>(view)(view, width);
        } else {
            const auto setWidth = method<SetWidth, 0x6c>(view);
            width = add_text_width(method<TextDimension, 0xc>(view)(view), 10);
            setWidth(view, width);
        }
        model.width = method<TextDimension, 4>(model.embedded)(model.embedded);
        model.height = method<TextDimension, 0x10>(model.embedded)(model.embedded);
        return;
    }
    if (!model.wrap) {
        using Measure = LONG (__thiscall*)(Ref, Ref*, DWORD, DWORD);
        const auto length = field<WORD, 0xc>(model.text);
        const auto count = (reinterpret_cast<DWORD>(model.text) & 0xffff0000u) | length;
        model.width = method<Measure, 0xc>(model.font)(model.font, &model.text, 0, count);
        model.height = method<TextDimension, 0x14>(model.font)(model.font);
        return;
    }
    if (!model.wrapWidth) return;
    clear_updater_list(model.lines, [](TextModelLine&) {});

    LONG longest = 0, width = 0, space = -1, beforeSpace = 0;
    for (LONG index = 0; index < field<WORD, 0xc>(model.text);) {
        const auto unit = field<const wchar_t*, 8>(model.text)[index];
        using GlyphWidth = LONG (__thiscall*)(Ref, DWORD);
        const LONG glyphWidth = method<GlyphWidth, 0x10>(model.font)(model.font, unit);
        if (unit == L'\r' || unit == L'\n') {
            const LONG end = index++;
            if (unit == L'\r' && field<const wchar_t*, 8>(model.text)[index] == L'\n') ++index;
            append_text_line(model.lines, end, index, width);
            if (width > beforeSpace) longest = width;
        } else {
            if (unit == L' ') {
                space = index;
                beforeSpace = width;
            }
            const auto nextWidth = add_text_width(width, glyphWidth);
            if (nextWidth <= model.wrapWidth) {
                width = nextWidth;
                ++index;
                continue;
            }
            if (space >= 0) {
                append_text_line(model.lines, space, space + 1, beforeSpace);
                // Native compares the two packed indices to the width before the space.
                const auto indices = static_cast<LONG>((static_cast<DWORD>(space + 1) << 16) |
                                                       static_cast<WORD>(space));
                if (indices > beforeSpace) longest = indices;
                index = space + 1;
            } else {
                append_text_line(model.lines, index, index, width);
                if (width > beforeSpace) longest = width;
                if (width <= 0) ++index;
            }
        }
        width = beforeSpace = 0;
        space = -1;
    }
    model.width = width > longest ? width : longest;
    const DWORD lineCount = model.lines.count + 1;
    model.height = static_cast<LONG>(lineCount * static_cast<DWORD>(
        method<TextDimension, 0x14>(model.font)(model.font)));
}
} // namespace

// 0042AA80 owns the shared empty text and the line sentinel, even without a font.
Ref __fastcall construct_wrapped_text_0042aa80(void* storage, void*) {
    auto& model = *::new (storage) TextControlModel;
    model.references = 0;
    model.vtable = ref_base_vtable_004a7548;
    model.text = retain(get_command_seed()); // 0041C6D0
    UpdaterCleanup text{[&] { release(model.text); }};
    model.font = nullptr;
    model.embedded = nullptr;
    // Stock copies an unspecified allocator byte. Only the two links carry state.
    auto* const head = ::new (cpp_allocate_0048c65e(sizeof(TextModelLine))) TextModelLine;
    head->next = head;
    head->previous = head;
    model.lines.head = head;
    model.lines.count = 0;
    model.vtable = wrapped_text_vtable_004a8fb4;
    model.wrap = 1;
    model.centerLines = 0;
    model.wrapWidth = model.height = model.width = 0; // 0042AA60
    text.dismiss();
    return reinterpret_cast<Ref>(&model);
}

void __fastcall set_control_model_text_0042af40(void* storage, void*, const Ref* text) {
    auto& model = *static_cast<TextControlModel*>(storage);
    assign_reference(model.text, *text);
    rebuild_text_control_0042ac40(model);
}

void __fastcall set_control_model_wrap_0042afa0(void* storage, void*, BYTE wrap) {
    auto& model = *static_cast<TextControlModel*>(storage);
    if (model.wrap == wrap) return;
    model.wrap = wrap;
    rebuild_text_control_0042ac40(model);
}

void __fastcall set_control_model_font_0042afd0(void* storage, void*, Ref font) {
    auto& model = *static_cast<TextControlModel*>(storage);
    assign_reference(model.font, font);
    rebuild_text_control_0042ac40(model);
}

void __fastcall set_control_model_wrap_width_0042b030(void* storage, void*, LONG width) {
    auto& model = *static_cast<TextControlModel*>(storage);
    if (width < 0) width = 0;
    const LONG oldWidth = model.wrapWidth;
    if (width == oldWidth) return;
    model.wrapWidth = width;
    if (model.wrap && (model.embedded || !oldWidth || model.lines.count || width < oldWidth))
        rebuild_text_control_0042ac40(model);
}

void __fastcall measure_ms_button_base_0040c2b0(Ref control, void*, LONG extraWidth, LONG extraHeight) {
    const auto& model = *field<TextControlModel*, 0x60>(control);
    const LONG vertical = field<BYTE, 0x6b>(control) + field<BYTE, 0x6c>(control);
    const LONG horizontal = field<BYTE, 0x6d>(control) + field<BYTE, 0x6e>(control);
    set_view_extent_004057f0(control, add_text_width(model.width, add_text_width(horizontal, extraWidth)),
                           add_text_width(model.height, add_text_width(vertical, extraHeight)), true);
}

void __fastcall update_control_height_0040c3a0(Ref control, void*) {
    if (!field<BYTE, 0x75>(control)) return;
    const LONG vertical = field<BYTE, 0x6b>(control) + field<BYTE, 0x6c>(control);
    const LONG height = add_text_width(field<TextControlModel*, 0x60>(control)->height, vertical);
    if (height != field<LONG, 0x1c>(control))
        set_view_extent_004057f0(control, field<LONG, 0x18>(control), height, true);
}

void __fastcall resize_ms_button_base_0040c400(Ref control, void*) {
    component_extent_changed_004059d0(control, nullptr);
    const auto width = static_cast<LONG>(field<DWORD, 0x18>(control) -
        field<BYTE, 0x6e>(control) - field<BYTE, 0x6d>(control));
    set_control_model_wrap_width_0042b030(field<TextControlModel*, 0x60>(control), nullptr, width);
    update_control_height_0040c3a0(control, nullptr);
}

namespace {

struct EmbeddedTextBounds {
    LONG x, y, width, height;
    LONG inheritedColors[4];
};
static_assert(sizeof(EmbeddedTextBounds) == 0x20);

// 0042B070 draws a retained embedded view or paints the counted line slices.
void __fastcall paint_wrapped_text_0042b070(TextControlModel* model, void*, ImageGraphics* graphics,
                                           LONG x, LONG y) {
    if (auto* view = model->embedded) {
        EmbeddedTextBounds bounds{x, y, model->width, model->height, {-1, -1, -1, -1}};
        using Paint = void (__thiscall*)(Ref, ImageGraphics*, LONG, LONG, EmbeddedTextBounds*);
        method<Paint, 0x64>(view)(view, graphics, x, y, &bounds);
        return;
    }
    if (!model->font) return;

    if (graphics->font != model->font) {
        assign_reference(graphics->font, model->font);
        using Select = void (__thiscall*)(Ref, ImageDisplay*);
        method<Select, 4>(graphics->font)(graphics->font, graphics->display); // 0041B300
    }
    const auto draw = [&](WORD start, WORD count, LONG lineX) {
        using Draw = void (__thiscall*)(Ref, ImageDisplay*, const Ref*, WORD, WORD, LONG, LONG);
        auto* font = graphics->font;
        method<Draw, 8>(font)(font, graphics->display, &model->text, start, count,
                              add_text_width(lineX, graphics->x), add_text_width(y, graphics->y));
    };
    WORD start = 0;
    for (auto* line = model->lines.head->next; line != model->lines.head; line = line->next) {
        if (start >= field<WORD, 0xc>(model->text)) break;
        const LONG lineX = model->centerLines ? add_text_width(x, subtract_text_width(model->width, line->width) / 2) : x;
        draw(start, static_cast<WORD>(line->end - start), lineX);
        y = add_text_width(y, method<TextDimension, 0x14>(model->font)(model->font));
        start = line->nextStart;
    }
    if (const auto count = field<WORD, 0xc>(model->text); start < count) {
        LONG lineX = x;
        if (model->centerLines && model->lines.count) {
            using Measure = LONG (__thiscall*)(Ref, const Ref*, WORD, WORD);
            const auto width = method<Measure, 0xc>(model->font)(model->font, &model->text,
                                                               start, static_cast<WORD>(count - start));
            lineX = add_text_width(lineX, subtract_text_width(model->width, width) / 2);
        }
        draw(start, static_cast<WORD>(field<WORD, 0xc>(model->text) - start), lineX);
    }
}

LONG align_control_text(LONG spare, BYTE alignment) {
    return alignment == 1 ? spare / 2 : alignment == 2 ? spare : 0;
}

// 0040C430 paints the disabled shadow first, then text and the focus mark.
void __fastcall paint_ms_button_text_0040c430(Ref control, void*, ImageGraphics* graphics,
                                              LONG x, LONG y, const ManagerColorScheme* scheme) {
    const auto* model = field<TextControlModel*, 0x60>(control);
    const LONG width = model->width, height = model->height;
    const LONG left = field<BYTE, 0x6d>(control), top = field<BYTE, 0x6b>(control);
    const LONG spareWidth = subtract_text_width(field<LONG, 0x18>(control), left + field<BYTE, 0x6e>(control));
    const LONG spareHeight = subtract_text_width(field<LONG, 0x1c>(control), top + field<BYTE, 0x6c>(control));
    const LONG dx = align_control_text(subtract_text_width(spareWidth, width), field<BYTE, 0x68>(control));
    const LONG dy = align_control_text(subtract_text_width(spareHeight, height), field<BYTE, 0x69>(control));
    x = add_text_width(add_text_width(x, left), dx);
    y = add_text_width(add_text_width(y, top), dy);
    const auto color = [&](DWORD value) {
        using SetColor = void (__thiscall*)(ImageGraphics*, DWORD);
        method<SetColor, 0x40>(graphics)(graphics, value);
    };
    if (field<DWORD, 0x20>(control) & 0x80) {
        color(scheme->colors[2]);
        paint_wrapped_text_0042b070(field<TextControlModel*, 0x60>(control), nullptr, graphics,
                                     add_text_width(x, 1), add_text_width(y, 1));
        color(scheme->colors[6]);
    } else {
        color(field<DWORD, 0x64>(control));
    }
    paint_wrapped_text_0042b070(field<TextControlModel*, 0x60>(control), nullptr, graphics, x, y);

    auto* parent = field<Ref, 8>(control);
    if (!(field<DWORD, 0x20>(control) & 0x10) || !parent || !field<BYTE, 0x8b>(parent)) return;
    color(field<DWORD, 0x64>(control));
    const auto dotted = [&](LONG leftEdge, LONG topEdge, LONG w, LONG h) {
        method<GraphicsLine, 0x18>(graphics)(graphics, add_text_width(leftEdge, graphics->x),
                                            add_text_width(topEdge, graphics->y), w, h);
    };
    if (field<BYTE, 0x6a>(control) == 1) {
        dotted(4, 3, subtract_text_width(field<LONG, 0x18>(control), 8),
               subtract_text_width(field<LONG, 0x1c>(control), 7));
    } else if (field<BYTE, 0x6a>(control) == 2) {
        dotted(subtract_text_width(x, 1), subtract_text_width(y, 1),
               add_text_width(width, 2), add_text_width(height, 2));
    }
}

} // namespace

void __fastcall initialize_ms_button_0040c5b0(Ref button, void*) {
    field<BYTE, 0x6e>(button) = 8;
    field<BYTE, 0x6d>(button) = 8;
    field<BYTE, 0x6c>(button) = 4;
    field<BYTE, 0x6b>(button) = 4;
    set_view_flags_00405eb0(button, 8, true);
    field<BYTE, 0x78>(button) = 0;
}

namespace {
extern NativeMethod const button_vtable_004a762c[37];
extern NativeMethod const ms_button_base_vtable_004a7b68[38];
extern NativeMethod const ms_button_vtable_004a7c04[38];
extern NativeMethod const ms_label_vtable_004a7e68[38];

enum ButtonFlag : DWORD {
    ButtonHoverPaint = 1, ButtonRepeat = 2, ButtonSelected = 4, ButtonGroup = 8,
    ButtonHover = 0x10, ButtonPressed = 0x20, ButtonFireOnPress = 0x40,
    ButtonDefault = 0x80, ButtonDialogResult = 0x100, ButtonLabel = 0x200
};

DWORD& button_flags(Ref view) { return field<DWORD, 0x3c>(view); }

void set_button_flags_00405050(Ref view, DWORD mask, bool enabled) {
    auto& flags = button_flags(view);
    if (enabled) flags |= mask;
    else flags &= ~mask;
    if (flags & ButtonGroup) set_view_flags_00405eb0(view, 8, (flags & ButtonSelected) != 0);
}

void update_button_timer_00406080(Ref view, bool enabled) {
    auto& flags = field<BYTE, 0x29>(view);
    if ((flags != 0) == enabled) return;
    flags = enabled ? flags | 2u : flags & ~2u;
    if (auto* parent = field<Ref, 8>(view)) method<LayoutNotice, 0x9c>(parent)(parent, view);
}

void invalidate_button(Ref view) { method<Method, 0x60>(view)(view); }
void fire_button(Ref view) { method<Method, 0x90>(view)(view); }

Ref adjacent_group_button_00405170(Ref view, bool forward) {
    auto* neighbor = adjacent_container_child_00405cc0(view, forward, false);
    if (!neighbor) return nullptr;
    const auto* table = field<NativeMethod const*, 0>(neighbor);
    // 0048CE19 returns the zero-offset Button base for these rebuilt tables.
    if (table != button_vtable_004a762c && table != ms_button_base_vtable_004a7b68 &&
        table != ms_button_vtable_004a7c04 && table != ms_label_vtable_004a7e68) return nullptr;
    return button_flags(neighbor) & ButtonGroup ? neighbor : nullptr;
}

Ref edge_group_button_004051b0(Ref view, bool forward) {
    while (auto* next = adjacent_group_button_00405170(view, forward)) view = next;
    return view;
}

void select_button_004051d0(Ref view, bool selected) {
    if (button_flags(view) & ButtonGroup) {
        set_view_flags_00405eb0(view, 8, selected);
        if (selected) {
            for (auto* peer = edge_group_button_004051b0(view, false); peer;
                 peer = adjacent_group_button_00405170(peer, true)) {
                if (peer == view) continue;
                set_view_flags_00405eb0(peer, 8, false);
                if (button_flags(peer) & ButtonSelected) {
                    set_button_flags_00405050(peer, ButtonSelected, false);
                    invalidate_button(peer);
                }
            }
            request_component_focus_00406100(view);
        }
    }
    if (((button_flags(view) & ButtonSelected) != 0) == selected) return;
    set_button_flags_00405050(view, ButtonSelected, selected);
    invalidate_button(view);
}

void __fastcall activate_button_00405110(Ref view, void*) {
    const auto flags = button_flags(view);
    if ((field<DWORD, 0x20>(view) & 0x80u) || (flags & ButtonLabel)) return;
    select_button_004051d0(view, (flags & ButtonGroup) || !(flags & ButtonSelected));
    dispatch_view_event_00405d20(view, nullptr, 0xf, 0);
}

void press_button_00405330(Ref view) {
    if (button_flags(view) & ButtonPressed) return;
    if (auto* sound = field<Ref, 0x58>(view)) {
        method<void (__thiscall*)(Ref, DWORD), 4>(sound)(sound, 1);
    }
    set_button_flags_00405050(view, ButtonPressed, true);
    invalidate_button(view);
    if (button_flags(view) & ButtonRepeat) {
        field<DWORD, 0x44>(view) = 0;
        update_button_timer_00406080(view, true);
        fire_button(view);
    }
    if (button_flags(view) & ButtonFireOnPress) fire_button(view);
    request_component_focus_00406100(view);
}

void release_button_004053a0(Ref view, bool activate) {
    if (!(button_flags(view) & ButtonPressed)) return;
    const auto pointerState = field<BYTE, 0x5c>(view);
    if (pointerState == 2 || field<BYTE, 0x40>(view)) return;
    set_button_flags_00405050(view, ButtonPressed, false);
    invalidate_button(view);
    const auto flags = button_flags(view);
    if (flags & ButtonRepeat) update_button_timer_00406080(view, false);
    else if (activate && pointerState != 1 && !(flags & ButtonFireOnPress)) fire_button(view);
}

void __fastcall button_enter_00405270(Ref view, void*, LONG x, LONG y) {
    component_enter_pointer_00405930(view, nullptr, x, y);
    set_button_flags_00405050(view, ButtonHover, true);
    if (button_flags(view) & ButtonHoverPaint) invalidate_button(view);
}

void __fastcall button_down_004052a0(Ref view, void*, LONG, LONG, DWORD button) {
    if (button) return;
    field<BYTE, 0x5c>(view) = 2;
    press_button_00405330(view);
}

void __fastcall button_up_004052c0(Ref view, void*, LONG, LONG, DWORD button) {
    if (button) return;
    field<BYTE, 0x5c>(view) = 0;
    release_button_004053a0(view, true);
}

void remove_button_tooltip(Ref view, Ref tooltip) {
    auto* window = reinterpret_cast<Window*>(resolve_view_context_00406190(view, nullptr));
    remove_window_view_0041e4c0(window, nullptr, tooltip);
}

void __fastcall button_leave_004052e0(Ref view, void*) {
    field<BYTE, 0x5c>(view) = 0;
    release_button_004053a0(view, false);
    const auto flags = button_flags(view);
    if ((flags & (ButtonHover | ButtonHoverPaint)) == (ButtonHover | ButtonHoverPaint)) invalidate_button(view);
    set_button_flags_00405050(view, ButtonHover, false);
    auto* tooltip = field<Ref, 0x48>(view);
    field<BYTE, 0x54>(view) = 0;
    if (tooltip) remove_button_tooltip(view, tooltip);
}

void __fastcall button_drag_00405410(Ref view, void*, LONG x, LONG y) {
    auto& pointerState = field<BYTE, 0x5c>(view);
    if (!pointerState) return;
    if (x < 0 || y < 0 || x >= field<LONG, 0x18>(view) || y >= field<LONG, 0x1c>(view)) {
        pointerState = 1;
        release_button_004053a0(view, false);
    } else {
        pointerState = 2;
        if (!(button_flags(view) & ButtonPressed)) {
            press_button_00405330(view);
            field<DWORD, 0x44>(view) = 500;
        }
    }
}

void __fastcall button_gain_focus_00405470(Ref view, void*) {
    component_gain_focus_00406140(view, nullptr);
    invalidate_button(view);
}

void __fastcall button_lose_focus_00405490(Ref view, void*) {
    component_lose_focus_00406150(view, nullptr);
    auto& held = field<BYTE, 0x40>(view);
    if (held) {
        held = 0;
        release_button_004053a0(view, false);
    }
    invalidate_button(view);
}

BYTE __fastcall button_key_down_004054c0(Ref view, void*, DWORD key) {
    if (key == VK_RETURN) {
        fire_button(view);
        return 1;
    }
    auto& held = field<BYTE, 0x40>(view);
    if (key == VK_SPACE && !held) {
        held = 1;
        press_button_00405330(view);
        return 1;
    }
    if (!(button_flags(view) & ButtonGroup) || key < VK_LEFT || key > VK_DOWN) return 0;
    if (auto* parent = field<Ref, 8>(view)) field<BYTE, 0x8b>(parent) = 1;
    if (auto* next = adjacent_group_button_00405170(view, key == VK_RIGHT || key == VK_DOWN)) {
        fire_button(next);
        request_component_focus_00406100(next);
    }
    return 1;
}

BYTE __fastcall button_key_up_00405560(Ref view, void*, DWORD key) {
    if (key != VK_SPACE) return 0;
    field<BYTE, 0x40>(view) = 0;
    release_button_004053a0(view, true);
    return 1;
}

BYTE __fastcall repeat_button_00405580(Ref view, void*, DWORD elapsed) {
    auto& accumulated = field<DWORD, 0x44>(view);
    accumulated += elapsed;
    if (static_cast<LONG>(accumulated) > 500) {
        accumulated -= 100;
        fire_button(view);
    }
    return 1;
}

void __fastcall tick_button_tooltip_004055b0(Ref view, void*, DWORD elapsed) {
    auto* tooltip = field<Ref, 0x48>(view);
    if (!tooltip) return;
    const auto delay = field<DWORD, 0x4c>(view);
    auto& shown = field<BYTE, 0x54>(view);
    if (elapsed >= delay && !shown) {
        show_button_tooltip(view, tooltip);
        shown = 1;
    } else if (elapsed >= delay + field<DWORD, 0x50>(view)) {
        remove_button_tooltip(view, tooltip);
    }
}

void __fastcall attach_button_004050a0(Ref view, void*) {
    component_attach_00405c10(view, nullptr);
    const auto flags = button_flags(view);
    if (!(flags & ButtonGroup)) return;
    select_button_004051d0(view, (flags & ButtonSelected) != 0);
    if (component_can_focus_004060c0(view)) return;
    for (auto* peer = edge_group_button_004051b0(view, false); peer;
         peer = adjacent_group_button_00405170(peer, true)) {
        if (component_can_focus_004060c0(peer)) return;
    }
    set_view_flags_00405eb0(view, 8, true);
}

Ref construct_button_00404f60(Ref view) {
    initialize_root_handler(view);
    field<Ref, 0x48>(view) = field<Ref, 0x58>(view) = nullptr;
    button_flags(view) = 0;
    field<BYTE, 0x40>(view) = field<BYTE, 0x5c>(view) = field<BYTE, 0x54>(view) = 0;
    field<NativeMethod const*, 0>(view) = button_vtable_004a762c;
    return view;
}

void destroy_button_00404fb0(Ref view) {
    field<NativeMethod const*, 0>(view) = button_vtable_004a762c;
    UpdaterCleanup base{[&] { destroy_root_handler_base_004056c0(view); }};
    UpdaterCleanup tooltip{[&] { release(field<Ref, 0x48>(view)); }};
    release(field<Ref, 0x58>(view));
}

Ref __fastcall delete_button_00404f90(Ref view, void*, unsigned flags) {
    destroy_button_00404fb0(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

const ManagerColorScheme* button_color_scheme(Ref view) {
    if (auto* scheme = field<Ref, 0x70>(view)) return reinterpret_cast<ManagerColorScheme*>(scheme);
    const auto* window = reinterpret_cast<const Window*>(resolve_view_context_00406190(view, nullptr));
    return reinterpret_cast<ManagerColorScheme*>(window->manager->colorScheme);
}

Ref construct_ms_button_base_0040c0f0(Ref view) {
    construct_button_00404f60(view);
    UpdaterCleanup base{[&] { destroy_button_00404fb0(view); }};
    auto& text = field<Ref, 0x60>(view);
    text = nullptr;
    UpdaterCleanup model{[&] { release(text); }};
    auto& scheme = field<Ref, 0x70>(view);
    scheme = nullptr;
    UpdaterCleanup palette{[&] { release(scheme); }};
    field<NativeMethod const*, 0>(view) = ms_button_base_vtable_004a7b68;
    assign_reference(text, allocate_view(0x30, [](void* storage) {
        return construct_wrapped_text_0042aa80(storage, nullptr);
    }));
    set_control_model_wrap_0042afa0(text, nullptr, 0);
    {
        CountedString name{};
        UpdaterCleanup releaseName{[&] { release_string(name); }};
        fill_counted_text(name, "MSButton"); // 004BFA2C
        set_control_model_font_0042afd0(text, nullptr, lookup_component_font_004061f0(view, nullptr, &name));
    }
    field<DWORD, 0x64>(view) = button_color_scheme(view)->colors[5];
    field<BYTE, 0x68>(view) = field<BYTE, 0x69>(view) = field<BYTE, 0x6a>(view) = 1;
    field<BYTE, 0x6e>(view) = field<BYTE, 0x6d>(view) =
        field<BYTE, 0x6c>(view) = field<BYTE, 0x6b>(view) = 2;
    field<BYTE, 0x74>(view) = field<BYTE, 0x75>(view) = 0;
    palette.dismiss();
    model.dismiss();
    base.dismiss();
    return view;
}

void destroy_ms_button_base_0040c300(Ref view) {
    field<NativeMethod const*, 0>(view) = ms_button_base_vtable_004a7b68;
    UpdaterCleanup base{[&] { destroy_button_00404fb0(view); }};
    UpdaterCleanup model{[&] { release(field<Ref, 0x60>(view)); }};
    release(field<Ref, 0x70>(view));
}

Ref __fastcall delete_ms_button_base_0040c280(Ref view, void*, unsigned flags) {
    destroy_ms_button_base_0040c300(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

Ref __fastcall delete_ms_label_0040cff0(Ref view, void*, unsigned flags) {
    destroy_ms_button_base_0040c300(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

Ref __fastcall delete_ms_button_0040c5e0(Ref view, void*, unsigned flags) {
    field<NativeMethod const*, 0>(view) = ms_button_vtable_004a7c04;
    destroy_ms_button_base_0040c300(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

void set_button_paint_color(ImageGraphics* graphics, DWORD color) {
    method<void (__thiscall*)(ImageGraphics*, DWORD), 0x40>(graphics)(graphics, color);
}

template<unsigned Slot>
void draw_button_rectangle(ImageGraphics* graphics, LONG width, LONG height) {
    method<GraphicsLine, Slot>(graphics)(graphics, graphics->x, graphics->y, width, height);
}

void draw_button_edge(ImageGraphics* graphics, LONG x1, LONG y1, LONG x2, LONG y2) {
    method<GraphicsLine, 0x10>(graphics)(graphics,
        add_text_width(graphics->x, x1), add_text_width(graphics->y, y1),
        add_text_width(graphics->x, x2), add_text_width(graphics->y, y2));
}

void translate_button_paint(ImageGraphics* graphics, LONG inset) {
    graphics->x = add_text_width(graphics->x, inset);
    graphics->y = add_text_width(graphics->y, inset);
}

void draw_button_bevel_0040bdb0(ImageGraphics* graphics, LONG inset, LONG w, LONG h, bool pressed,
                                const ManagerColorScheme& scheme) {
    translate_button_paint(graphics, inset);
    const auto edge = [&](LONG x1, LONG y1, LONG x2, LONG y2) { draw_button_edge(graphics, x1, y1, x2, y2); };
    set_button_paint_color(graphics, scheme.colors[2]);
    draw_button_rectangle<0x14>(graphics, w, h);
    set_button_paint_color(graphics, scheme.colors[0]);
    const LONG right = subtract_text_width(w, 1), bottom = subtract_text_width(h, 1);
    const LONG innerRight = subtract_text_width(w, 2), innerBottom = subtract_text_width(h, 2);
    if (pressed) {
        edge(0, 0, right, 0);
        edge(0, 0, 0, bottom);
        set_button_paint_color(graphics, scheme.colors[1]);
        edge(innerRight, 1, innerRight, innerBottom);
        edge(innerRight, innerBottom, 2, innerBottom);
        set_button_paint_color(graphics, scheme.colors[3]);
        edge(1, 1, innerRight, 1);
        edge(1, 1, 1, innerBottom);
    } else {
        edge(right, 0, right, bottom);
        edge(0, bottom, right, bottom);
        set_button_paint_color(graphics, scheme.colors[3]);
        edge(1, innerBottom, innerRight, innerBottom);
        edge(innerRight, innerBottom, innerRight, 1);
    }
    translate_button_paint(graphics, -inset);
}

void draw_button_alternate_bevel_0040bef0(ImageGraphics* graphics, LONG inset, LONG w, LONG h, bool pressed,
                                          const ManagerColorScheme& scheme) {
    translate_button_paint(graphics, inset);
    if (pressed) {
        set_button_paint_color(graphics, scheme.colors[3]);
        draw_button_rectangle<0x14>(graphics, w, h);
    } else {
        const auto edge = [&](LONG x1, LONG y1, LONG x2, LONG y2) { draw_button_edge(graphics, x1, y1, x2, y2); };
        set_button_paint_color(graphics, scheme.colors[0]);
        const LONG right = subtract_text_width(w, 1), bottom = subtract_text_width(h, 1);
        edge(right, 0, right, bottom);
        edge(0, bottom, right, bottom);
        set_button_paint_color(graphics, scheme.colors[2]);
        const LONG innerRight = subtract_text_width(w, 2), innerBottom = subtract_text_width(h, 2);
        edge(1, 1, 1, innerBottom);
        edge(1, 1, innerRight, 1);
        set_button_paint_color(graphics, scheme.colors[3]);
        edge(1, innerBottom, innerRight, innerBottom);
        edge(innerRight, innerBottom, innerRight, 1);
    }
    translate_button_paint(graphics, -inset);
}

void __fastcall paint_ms_button_0040c680(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    const auto* const scheme = button_color_scheme(view);
    const bool pressed = (button_flags(view) & ButtonPressed) != 0;
    set_button_paint_color(graphics, scheme->colors[1]);
    if (!field<BYTE, 0x74>(view))
        draw_button_rectangle<0x1c>(graphics, field<LONG, 0x18>(view), field<LONG, 0x1c>(view));
    LONG width = field<LONG, 0x18>(view), height = field<LONG, 0x1c>(view);
    const bool alternate = field<BYTE, 0x78>(view) != 0;
    const bool defaultButton = (button_flags(view) & ButtonDefault) != 0;
    if (defaultButton) {
        set_button_paint_color(graphics, scheme->colors[0]);
        draw_button_rectangle<0x14>(graphics, field<LONG, 0x18>(view), field<LONG, 0x1c>(view));
        width = subtract_text_width(width, 2);
        height = subtract_text_width(height, 2);
    }
    if (alternate || (defaultButton && pressed))
        draw_button_alternate_bevel_0040bef0(graphics, defaultButton, width, height, pressed, *scheme);
    else
        draw_button_bevel_0040bdb0(graphics, defaultButton, width, height, pressed, *scheme);
    paint_ms_button_text_0040c430(view, nullptr, graphics, pressed, pressed, scheme);
}


void __fastcall paint_ms_label_0040d0c0(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    const auto* const scheme = button_color_scheme(view);
    set_button_paint_color(graphics, scheme->colors[1]);
    if (!field<BYTE, 0x74>(view)) {
        draw_button_rectangle<0x1c>(graphics, field<LONG, 0x18>(view), field<LONG, 0x1c>(view));
    }
    paint_ms_button_text_0040c430(view, nullptr, graphics, 0, 0, scheme);
}

#define SIERRAUP_BUTTON_SLOTS(deleter, resize, draw) \
    reinterpret_cast<NativeMethod>(deleter), /* 00 */ \
    reinterpret_cast<NativeMethod>(component_position_changed_004036a0), \
    reinterpret_cast<NativeMethod>(resize), \
    reinterpret_cast<NativeMethod>(component_apply_layout_004059f0), \
    reinterpret_cast<NativeMethod>(component_needs_paint_00405a00), /* 10 */ \
    reinterpret_cast<NativeMethod>(component_restore_snapshot_00405a50), \
    reinterpret_cast<NativeMethod>(draw), \
    reinterpret_cast<NativeMethod>(component_accept_point_00405aa0), \
    reinterpret_cast<NativeMethod>(button_enter_00405270), /* 20 */ \
    reinterpret_cast<NativeMethod>(button_leave_004052e0), \
    reinterpret_cast<NativeMethod>(button_down_004052a0), \
    reinterpret_cast<NativeMethod>(button_up_004052c0), \
    reinterpret_cast<NativeMethod>(component_ignore_two_00401e70), /* 30 */ \
    reinterpret_cast<NativeMethod>(button_drag_00405410), \
    reinterpret_cast<NativeMethod>(component_reject_three_00401e80), \
    reinterpret_cast<NativeMethod>(tick_button_tooltip_004055b0), \
    reinterpret_cast<NativeMethod>(repeat_button_00405580), /* 40 */ \
    reinterpret_cast<NativeMethod>(button_gain_focus_00405470), \
    reinterpret_cast<NativeMethod>(button_lose_focus_00405490), \
    reinterpret_cast<NativeMethod>(component_reject_one_00401ea0), \
    reinterpret_cast<NativeMethod>(button_key_down_004054c0), /* 50 */ \
    reinterpret_cast<NativeMethod>(button_key_up_00405560), \
    reinterpret_cast<NativeMethod>(component_approve_00401eb0), \
    reinterpret_cast<NativeMethod>(component_forward_bounds_00405b30), \
    reinterpret_cast<NativeMethod>(component_invalidate_00405b60), /* 60 */ \
    reinterpret_cast<NativeMethod>(component_mark_dirty_00405c80), \
    reinterpret_cast<NativeMethod>(attach_button_004050a0), \
    reinterpret_cast<NativeMethod>(component_drop_snapshot_00405c60), \
    reinterpret_cast<NativeMethod>(base_manager_bounds_00401ee0), /* 70 */ \
    reinterpret_cast<NativeMethod>(component_forward_cursor_004058b0), \
    reinterpret_cast<NativeMethod>(component_event_00405ea0), \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), /* 80 */ \
    reinterpret_cast<NativeMethod>(component_default_zero_00401ec0), \
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0), \
    reinterpret_cast<NativeMethod>(component_default_ffff_004010d0), \
    reinterpret_cast<NativeMethod>(activate_button_00405110) /* 90 */

NativeMethod const button_vtable_004a762c[37]{
    SIERRAUP_BUTTON_SLOTS(delete_button_00404f90, component_extent_changed_004059d0, component_draw_00405a70)
};
NativeMethod const ms_button_base_vtable_004a7b68[38]{
    SIERRAUP_BUTTON_SLOTS(delete_ms_button_base_0040c280, resize_ms_button_base_0040c400, component_draw_00405a70),
    reinterpret_cast<NativeMethod>(measure_ms_button_base_0040c2b0)
};
NativeMethod const ms_button_vtable_004a7c04[38]{
    SIERRAUP_BUTTON_SLOTS(delete_ms_button_0040c5e0, resize_ms_button_base_0040c400, paint_ms_button_0040c680),
    reinterpret_cast<NativeMethod>(measure_ms_button_base_0040c2b0)
};
NativeMethod const ms_label_vtable_004a7e68[38]{
    SIERRAUP_BUTTON_SLOTS(delete_ms_label_0040cff0, resize_ms_button_base_0040c400, paint_ms_label_0040d0c0),
    reinterpret_cast<NativeMethod>(measure_ms_button_base_0040c2b0)
};
#undef SIERRAUP_BUTTON_SLOTS
} // namespace

static void initialize_ms_label(Ref view) {
    field<NativeMethod const*, 0>(view) = ms_label_vtable_004a7e68;
    field<DWORD, 0x64>(view) = button_color_scheme(view)->colors[14];
    field<BYTE, 0x6c>(view) = field<BYTE, 0x6d>(view) =
        field<BYTE, 0x6e>(view) = field<BYTE, 0x6b>(view) = 0;
    set_button_flags_00405050(view, ButtonLabel, true);
}

// 0040CF70 keeps the base text model.
Ref __fastcall construct_ms_label_0040cf70(Ref view, void*) {
    construct_ms_button_base_0040c0f0(view);
    UpdaterCleanup base{[&] { destroy_ms_button_base_0040c300(view); }};
    initialize_ms_label(view);
    field<BYTE, 0x68>(view) = 0;
    base.dismiss();
    return view;
}

static Ref construct_ms_label_0040d020(Ref view, const Ref* text) {
    construct_ms_button_base_0040c0f0(view);
    UpdaterCleanup base{[&] { destroy_ms_button_base_0040c300(view); }};
    initialize_ms_label(view);
    set_control_model_text_0042af40(field<TextControlModel*, 0x60>(view), nullptr, text);
    update_control_height_0040c3a0(view, nullptr);
    measure_ms_button_base_0040c2b0(view, nullptr, 0, 0);
    base.dismiss();
    return view;
}

Ref __fastcall construct_ms_button_0040c600(Ref view, void*, const Ref* text) {
    construct_ms_button_base_0040c0f0(view);
    UpdaterCleanup base{[&] { destroy_ms_button_base_0040c300(view); }};
    field<NativeMethod const*, 0>(view) = ms_button_vtable_004a7c04;
    initialize_ms_button_0040c5b0(view, nullptr);
    set_control_model_text_0042af40(field<TextControlModel*, 0x60>(view), nullptr, text);
    measure_ms_button_base_0040c2b0(view, nullptr, 0, 0);
    base.dismiss();
    return view;
}

namespace {

// 00413C00 calls the inherited paint first, then clips the tiled image to the view.
void __fastcall paint_tiled_image_view_00413c00(Ref view, void*, ImageGraphics* graphics) {
    component_draw_00405a70(view, nullptr, graphics);
    auto* const image = field<Ref, 0x3c>(view);
    if (!image) return;
    const auto blit = [&](LONG x, LONG y) {
        method<ImageBlit, 4>(image)(image, graphics->display, x + graphics->x,
            y + graphics->y, 0, 0, field<WORD, 8>(image), field<WORD, 0xa>(image));
    };
    if (!field<BYTE, 0x40>(view)) {
        blit(0, 0);
        return;
    }
    const auto width = field<LONG, 0x18>(view), height = field<LONG, 0x1c>(view);
    auto* const head = graphics->clips;
    auto* const clip = ::new (cpp_allocate_0048c65e(sizeof(GraphicsClip))) GraphicsClip{
        head, head->previous, {graphics->x, graphics->y, width, height}};
    head->previous->next = clip;
    head->previous = clip;
    ++graphics->clipCount;
    refresh_dialog_graphics_clip_0041b3e0(graphics);
    for (LONG x = 0; x < width; x += field<WORD, 8>(image)) {
        for (LONG y = 0; y < height; y += field<WORD, 0xa>(image)) blit(x, y);
    }
    head->previous = clip->previous;
    clip->previous->next = head;
    crt_free_0048f17d(clip);
    --graphics->clipCount;
    refresh_dialog_graphics_clip_0041b3e0(graphics);
}

void* __fastcall delete_tiled_image_view_00413b00(Ref view, void*, unsigned flags) {
    UpdaterCleanup base{[&] { destroy_root_handler_base_004056c0(view); }};
    release(field<Ref, 0x3c>(view));
    base.dismiss();
    destroy_root_handler_base_004056c0(view);
    if (flags & 1u) crt_free_0048f17d(view);
    return view;
}

Ref construct_tiled_image_view_00413aa0(Ref view, Ref image, BYTE tiled) {
    // The 36 slots at 004A8A7C differ from 004A76C4 only in deleting and painting.
    static const auto table = [] {
        std::array<NativeMethod, 36> slots;
        for (unsigned i = 0; i < slots.size(); ++i) slots[i] = root_handler_base_vtable_004a76c4[i];
        slots[0] = reinterpret_cast<NativeMethod>(delete_tiled_image_view_00413b00);
        slots[6] = reinterpret_cast<NativeMethod>(paint_tiled_image_view_00413c00);
        return slots;
    }();
    initialize_root_handler(view);
    auto& owner = field<Ref, 0x3c>(view);
    owner = nullptr;
    field<NativeMethod const*, 0>(view) = table.data();
    UpdaterCleanup cleanup{[&] { delete_tiled_image_view_00413b00(view, nullptr, 0); }};
    owner = retain(image);
    field<BYTE, 0x40>(view) = tiled;
    if (image) set_view_extent_004057f0(view, field<WORD, 8>(image), field<WORD, 0xa>(image), true);
    cleanup.dismiss();
    return view;
}

// 0042EB60 tries the requested image and then 0x515 in each collection.
Ref* get_dialog_image_0042eb60(ResourceReader& reader, Ref* output, DWORD id) {
    using Lookup = Ref* (__thiscall*)(ResourceCollection*, Ref*, DWORD);
    ScopedText image{nullptr};
    for (auto* collection : {&reader.customResources, &reader.languageResources, &reader.builtInResources}) {
        const auto lookup = method<Lookup, 0xc>(collection);
        {
            ScopedText requested{nullptr};
            assign_reference(image.object, *lookup(collection, &requested.object, id));
        }
        if (image.object) break;
        {
            ScopedText fallback{nullptr};
            assign_reference(image.object, *lookup(collection, &fallback.object, 0x515));
        }
        if (image.object) break;
    }
    if (!image.object) {
        // 0042ECF1 synthesizes a solid system button-face image, not a stock bitmap.
        {
            ScopedText face{nullptr};
            auto* const display = field<void*, 0x28>(default_window_0041da50());
            make_native_image_004352e0(display, nullptr, &face.object, 100, 100);
            assign_reference(image.object, face.object);
        }
        auto* const graphics = image_graphics_0041cb70(image.object);
        const auto bgr = GetSysColor(COLOR_BTNFACE);
        const auto rgb = ((bgr & 0xff) << 16) | (bgr & 0xff00) | ((bgr >> 16) & 0xff);
        method<void (__thiscall*)(void*, DWORD), 0x40>(graphics)(graphics, rgb);
        auto* const target = static_cast<ImageGraphics*>(graphics);
        method<GraphicsLine, 0x1c>(target)(target, target->x, target->y, 100, 100);
    }
    *output = retain(image.object);
    return output;
}

// 0042F040 uses the regular image search with a fixed ID and no fallback.
Ref* get_about_logo_0042f040(ResourceReader& reader, Ref* output) {
    return lookup_resource_image_0042e980(reader, output, 0x517);
}

Ref construct_about_layout_point(void* storage) {
    // 004A74B4 differs from the Component table only in the deleting slot.
    static const auto methods = [] {
        std::array<NativeMethod, 36> slots;
        std::copy_n(root_handler_base_vtable_004a76c4, slots.size(), slots.begin());
        slots[0] = reinterpret_cast<NativeMethod>(delete_root_handler_0040dc60);
        return slots;
    }();
    auto* const point = initialize_root_handler(static_cast<Ref>(storage));
    field<NativeMethod const*, 0>(point) = methods.data();
    UpdaterCleanup base{[&] { destroy_root_handler_base_004056c0(point); }};
    set_view_frame_00405840(point, 0, 0, 0, 0, true);
    base.dismiss();
    return point;
}

struct CenterLayoutNode {
    CenterLayoutNode* next;
    CenterLayoutNode* previous;
    Ref child;
};

struct CenterLayout {
    const NativeMethod* methods;
    LONG references;
    BYTE horizontal, vertical;
    Ref owner;
    UpdaterList<CenterLayoutNode> children; // Borrows each child.
};
static_assert(sizeof(CenterLayout) == 0x1c && offsetof(CenterLayout, children) == 0x10);

void* __fastcall delete_center_layout_00401f40(CenterLayout* rule, void*, unsigned flags) {
    clear_updater_list(rule->children, [](CenterLayoutNode&) {});
    free_updater_list_head(rule->children);
    field<NativeMethod const*, 0>(rule) = ref_base_vtable_004a7548;
    if (flags & 1u) crt_free_0048f17d(rule);
    return rule;
}

// 00424140 centers the union of the members inside the layout owner.
void __fastcall apply_center_layout_00424140(CenterLayout* rule, void*, Ref container) {
    auto& children = rule->children;
    if (!children.count) return;
    RECT bounds{};
    const auto add = [](LONG left, LONG right) {
        return static_cast<LONG>(static_cast<DWORD>(left) + static_cast<DWORD>(right));
    };
    const auto subtract = [](LONG left, LONG right) {
        return static_cast<LONG>(static_cast<DWORD>(left) - static_cast<DWORD>(right));
    };
    for (auto* node = children.head->next; node != children.head; node = node->next) {
        const auto& next = field<RECT, 0x10>(node->child);
        if (!bounds.right || !bounds.bottom) {
            bounds = next;
        } else {
            const auto right = (std::max)(add(bounds.left, bounds.right), add(next.left, next.right));
            const auto bottom = (std::max)(add(bounds.top, bounds.bottom), add(next.top, next.bottom));
            bounds.left = (std::min)(bounds.left, next.left);
            bounds.top = (std::min)(bounds.top, next.top);
            bounds.right = subtract(right, bounds.left);
            bounds.bottom = subtract(bottom, bounds.top);
        }
    }
    const auto owner = rule->owner ? rule->owner : container;
    const auto& frame = field<RECT, 0x10>(owner);
    const auto x = rule->horizontal ? add(owner == container ? 0 : frame.left,
        subtract(subtract(frame.right, bounds.right) / 2, bounds.left)) : 0;
    const auto y = rule->vertical ? add(owner == container ? 0 : frame.top,
        subtract(subtract(frame.bottom, bounds.bottom) / 2, bounds.top)) : 0;
    if (!x && !y) return;
    for (auto* node = children.head->next; node != children.head; node = node->next) {
        const auto child = node->child;
        set_view_position_004057b0(child, add(field<LONG, 0x10>(child), x),
            add(field<LONG, 0x14>(child), y), true);
    }
}

void append_layout_child(UpdaterList<CenterLayoutNode>& children, Ref child) {
    auto* const head = children.head;
    auto* const previous = head->previous;
    auto* const node = ::new (cpp_allocate_0048c65e(sizeof(CenterLayoutNode)))
        CenterLayoutNode{head, previous, child};
    head->previous = node;
    previous->next = node;
    ++children.count;
}

Ref construct_center_layout(void* storage, Ref owner, Ref child, bool vertical) {
    static const NativeMethod methods[]{
        reinterpret_cast<NativeMethod>(delete_center_layout_00401f40),
        reinterpret_cast<NativeMethod>(apply_center_layout_00424140),
        reinterpret_cast<NativeMethod>(component_reject_one_00401ea0),
    };
    auto& rule = *::new (storage) CenterLayout;
    rule.references = 0;
    rule.horizontal = 1;
    rule.vertical = vertical;
    rule.owner = owner;
    construct_updater_list(rule.children, 0); // 004021E0
    rule.methods = methods;
    UpdaterCleanup list{[&] { delete_center_layout_00401f40(&rule, nullptr, 0); }};
    append_layout_child(rule.children, child);
    list.dismiss();
    return reinterpret_cast<Ref>(&rule);
}

struct EqualExtentLayout {
    const NativeMethod* methods;
    LONG references;
    UpdaterList<CenterLayoutNode> children;
    BYTE width, height;
};
static_assert(sizeof(EqualExtentLayout) == 0x18 &&
              offsetof(EqualExtentLayout, children) == 8 &&
              offsetof(EqualExtentLayout, width) == 0x14);

void* __fastcall delete_equal_extent_layout_0040e6d0(EqualExtentLayout* rule, void*, unsigned flags) {
    clear_updater_list(rule->children, [](CenterLayoutNode&) {});
    free_updater_list_head(rule->children);
    rule->methods = ref_base_vtable_004a7548;
    if (flags & 1) crt_free_0048f17d(rule);
    return rule;
}

void __fastcall apply_equal_extent_layout_00424270(EqualExtentLayout* rule, void*, Ref) {
    if (!rule->width && !rule->height) return;
    LONG width = 0, height = 0;
    auto* const head = rule->children.head;
    for (auto* node = head->next; node != head; node = node->next) {
        if (rule->width) width = (std::max)(width, field<LONG, 0x18>(node->child));
        if (rule->height) height = (std::max)(height, field<LONG, 0x1c>(node->child));
    }
    for (auto* node = head->next; node != head; node = node->next) {
        auto* const child = node->child;
        // The native height-only branch uses the width accumulator.
        set_view_extent_004057f0(child, rule->width ? width : field<LONG, 0x18>(child),
            rule->height ? (rule->width ? height : width) : field<LONG, 0x1c>(child), true);
    }
}

Ref construct_equal_button_extents(void* storage, Ref first, Ref second, Ref third) {
    static const NativeMethod methods[]{
        reinterpret_cast<NativeMethod>(delete_equal_extent_layout_0040e6d0),
        reinterpret_cast<NativeMethod>(apply_equal_extent_layout_00424270),
        reinterpret_cast<NativeMethod>(component_reject_one_00401ea0),
    };
    auto& rule = *::new (storage) EqualExtentLayout;
    rule.references = 0;
    construct_updater_list(rule.children, 0);
    rule.width = rule.height = 1;
    rule.methods = methods;
    UpdaterCleanup list{[&] { delete_equal_extent_layout_0040e6d0(&rule, nullptr, 0); }};
    append_layout_child(rule.children, first);
    append_layout_child(rule.children, second);
    append_layout_child(rule.children, third);
    list.dismiss();
    return reinterpret_cast<Ref>(&rule);
}

struct MessageDialogChildren {
    Ref first, second, third, label, caption;
};
static_assert(sizeof(MessageDialogChildren) == 0x14 && offsetof(MessageDialogChildren, caption) == 0x10);

void destroy_message_dialog_0040e790(Ref dialog) {
    UpdaterCleanup base{[&] { destroy_ms_dialog_00401130(dialog, nullptr); }};
    const auto& children = field<MessageDialogChildren, 0xa8>(dialog);
    const ScopedText first{children.first}, second{children.second}, third{children.third},
        label{children.label}, caption{children.caption};
}

void set_dialog_default_button_00407d20(Ref dialog, Ref next) {
    auto& button = field<Ref, 0xa4>(dialog);
    if (button) {
        set_button_flags_00405050(button, ButtonDefault, false);
        invalidate_button(button);
    }
    assign_reference(button, next);
    if (next) {
        set_button_flags_00405050(next, ButtonDefault, true);
        invalidate_button(next);
    }
}

void register_center_layout_00406750(Ref dialog, Ref rule) {
    method<LayoutNotice, 4>(rule)(rule, dialog);
    const ScopedText temporary{retain(rule)};
    auto& list = field<UpdaterList<WindowViewEntry>, 0x6c>(dialog);
    link_view_entry(list, list.head, temporary.object);
}

void register_about_point_004066b0(Ref dialog, Ref point) {
    field<Ref, 8>(point) = dialog;
    const ScopedText temporary{retain(point)};
    auto& list = field<UpdaterList<WindowViewEntry>, 0x78>(dialog);
    link_view_entry(list, list.head, temporary.object);
}

void append_about_version_00401cc0(Ref& caption, Ref version) {
    const auto length = field<WORD, 0xc>(version);
    detach_shared_text(caption); // 00401DA0
    auto& text = *reinterpret_cast<WideText*>(caption);
    const unsigned offset = text.length;
    reserve_wide_text(text, offset + length);
    text.length = static_cast<WORD>(offset + length);
    text.units[text.length] = 0;
    if (length) std::memcpy(text.units + offset, field<const wchar_t*, 8>(version),
                           length * sizeof(wchar_t));
}

void set_about_label_text(Ref label, const Ref* text) {
    auto* const model = field<void*, 0x60>(label);
    set_control_model_text_0042af40(model, nullptr, text);
    update_control_height_0040c3a0(label, nullptr);
}

void measure_about_control(Ref control) {
    method<void (__thiscall*)(Ref, LONG, LONG), 0x94>(control)(control, 0, 0);
}

// 00406F50 with index zero advances past the first child, then 00406DD0
// steps back over any preceding 0x1000 views.
void insert_dialog_background_00406f50(RootView* parent, Ref child) {
    auto*& previous = field<RootView*, 8>(child);
    if (previous) method<LayoutNotice, 0xa8>(previous)(previous, child);
    previous = parent;
    auto& children = field<UpdaterList<WindowViewEntry>, 0x44>(parent);
    auto* position = children.head;
    if (children.count) {
        auto* const first = children.head->next;
        position = (field<DWORD, 0x20>(first->view) & 0x1000u) ? first : first->next;
    }
    {
        const ScopedText temporary{retain(child)};
        field<WindowViewEntry*, 0xc>(child) = link_view_entry(children, position, temporary.object);
    }
    method<Method, 0x68>(child)(child);
}

// 0040E8F0 publishes a second window owner only after layout and focus succeed.
Ref* prepare_message_window_0040e8f0(Ref dialog, Ref* output, Window* parent) {
    auto* const window = allocate_view(0xcc, construct_window);
    const ScopedText local{retain(reinterpret_cast<Ref>(window))};
    field<Window*, 0x7c>(window) = parent; // 0041DA40
    assign_window_caption_0041e210(window, nullptr, &field<Ref, 0xb8>(dialog));
    field<DWORD, 0x70>(window) = 0x58;
    RECT bounds{};
    if (parent) {
        method<void (__thiscall*)(void*, RECT*, int), 0x30>(parent)(parent, &bounds, 0);
    } else {
        auto* const manager = field<void*, 0x78>(window);
        method<void (__thiscall*)(void*, RECT*), 0x10>(manager)(manager, &bounds);
    }
    const auto center = [](LONG position, LONG outer, LONG inner) {
        const auto gap = static_cast<LONG>(static_cast<DWORD>(outer) - static_cast<DWORD>(inner));
        return static_cast<LONG>(static_cast<DWORD>(position) + static_cast<DWORD>(gap / 2));
    };
    const auto width = field<LONG, 0x18>(dialog), height = field<LONG, 0x1c>(dialog);
    const RECT frame{center(bounds.left, bounds.right, width), center(bounds.top, bounds.bottom, height), width, height};
    method<void (__thiscall*)(void*, const RECT*), 0x28>(window)(window, &frame);
    attach_window_view_0041e420(window, nullptr, dialog);
    request_view_focus_00406100(field<Ref, 0xa8>(dialog));
    *output = retain(local.object);
    return output;
}

// 0040EA60 releases the window on unwind; 0041E080 runs only after modal return.
int run_message_dialog_0040ea60(Ref dialog, Window* parent) {
    ScopedText window{nullptr};
    prepare_message_window_0040e8f0(dialog, &window.object, parent);
    const auto result = enter_window_modal_loop_0041e460(reinterpret_cast<Window*>(window.object), nullptr, dialog);
    activate_window_view_0041e080(window.object, nullptr);
    return result;
}

} // namespace

#include "sierraup_pages.inc"
#include "sierraup_scroll_widgets.inc"
#include "sierraup_text_area.inc"
#include "sierraup_wizard_pages.inc"
#include "sierraup_web_launch_page.inc"
#include "sierraup_optional_page.inc"
#include "sierraup_motd_page.inc"
#include "sierraup_async_children.inc"
#include "sierraup_version_workers.inc"
#include "sierraup_version_page.inc"
#include "sierraup_input_box.inc"
#include "sierraup_proxy_page.inc"
#include "sierraup_patch_details_page.inc"
#include "sierraup_socket_operations.inc"
#include "sierraup_server_request.inc"
#include "sierraup_directory_worker.inc"
#include "sierraup_version_operation.inc"
#include "sierraup_http_operation.inc"
#include "sierraup_ftp_operation.inc"
#include "sierraup_patch_validation.inc"
#include "sierraup_motd_operation.inc"
#include "sierraup_host_page.inc"
#include "sierraup_report_list.inc"
#include "sierraup_download_page.inc"
#undef SIERRAUP_SCROLL_SLOTS

void* __fastcall delete_message_dialog_0040e770(Ref dialog, void*, unsigned flags) {
    destroy_message_dialog_0040e790(dialog);
    if (flags & 1) crt_free_0048f17d(dialog);
    return dialog;
}

Ref __fastcall construct_message_dialog_0040e090(Ref dialog, void*, const Ref* caption,
    const Ref* message, const Ref* first, const Ref* second, const Ref* third) {
    construct_ms_dialog_0040da80(dialog, nullptr);
    auto& children = field<MessageDialogChildren, 0xa8>(dialog);
    children = {};
    UpdaterCleanup lifetime{[&] { destroy_message_dialog_0040e790(dialog); }};
    children.caption = retain(get_command_seed());
    field<NativeMethod const*, 0>(dialog) = message_dialog_vtable_004a83c8;
    assign_reference(children.caption, *caption);

    ScopedText text{retain(*message)};
    if (field<WORD, 0xc>(text.object) == 0) assign_reference(text.object, *caption);
    children.label = retain(allocate_view(0x78, [&](void* storage) {
        return construct_ms_label_0040d020(static_cast<Ref>(storage), &text.object);
    }));
    auto* const model = field<TextControlModel*, 0x60>(children.label);
    field<BYTE, 0x68>(children.label) = 1;
    model->centerLines = 1; // 0042AFC0
    field<BYTE, 0x75>(children.label) = 1; // 0040C3E0
    update_control_height_0040c3a0(children.label, nullptr);
    set_control_model_wrap_0042afa0(model, nullptr, 1);

    assign_reference(text.object, *first);
    if (field<WORD, 0xc>(text.object) == 0) {
        assign_reference(text.object, allocate_view(0x10, [](void* storage) {
            return construct_narrow_text_0041ba00(storage, "Ok");
        }));
    }
    const auto make_button = [](const Ref* name) {
        return retain(allocate_view(0x7c, [&](void* storage) {
            return construct_ms_button_0040c600(static_cast<Ref>(storage), nullptr, name);
        }));
    };
    children.first = make_button(&text.object);
    children.second = make_button(second);
    children.third = make_button(third);
    const bool showSecond = field<WORD, 0xc>(*second) != 0;
    const bool showThird = showSecond && field<WORD, 0xc>(*third) != 0;

    const ScopedText equal{retain(allocate_view(sizeof(EqualExtentLayout), [&](void* storage) {
        return construct_equal_button_extents(storage, children.first, children.second, children.third);
    }))};
    auto* const root = reinterpret_cast<RootView*>(dialog);
    method<LayoutNotice, 4>(equal.object)(equal.object, root);

    LONG width = std::clamp(model->width, LONG{140}, LONG{400});
    LONG buttonWidth = field<LONG, 0x18>(children.first);
    if (buttonWidth < 80) {
        buttonWidth = 80;
        set_view_extent_004057f0(children.first, buttonWidth, field<LONG, 0x1c>(children.first), true);
    }
    LONG rowWidth = buttonWidth;
    if (showSecond) rowWidth = add_text_width(rowWidth, add_text_width(buttonWidth, 20));
    if (showThird) rowWidth = add_text_width(rowWidth, add_text_width(buttonWidth, 20));
    width = (std::max)(width, rowWidth);

    set_dialog_default_button_00407d20(dialog, children.first);
    DWORD result = 1;
    for (auto* button : {children.first, children.second, children.third}) {
        set_button_flags_00405050(button, ButtonDialogResult, true);
        field<DWORD, 0x24>(button) = result++;
    }
    field<BYTE, 0x9f>(dialog) = 1; // 00407D00
    field<int, 0xa0>(dialog) = showThird ? 3 : showSecond ? 2 : 1;
    set_view_extent_004057f0(dialog, add_text_width(width, 20), field<LONG, 0x1c>(dialog), true);
    set_view_position_004057b0(children.label, 10, 10, true);
    insert_root_handler_004066d0(root, nullptr, children.label, 1, root, 0, 0,
        static_cast<DWORD>(-20), 0);

    const ScopedText center{retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
        return construct_center_layout(storage, dialog, children.first, false);
    }))};
    insert_root_handler_004066d0(root, nullptr, children.first, 0x200,
        reinterpret_cast<RootView*>(children.label), 0, 20, 0, 0);
    if (showSecond) {
        insert_root_handler_004066d0(root, nullptr, children.second, 0x4403,
            reinterpret_cast<RootView*>(children.first), 10, 0, 0, 0);
        append_layout_child(field<CenterLayout, 0>(center.object).children, children.second);
    }
    if (showThird) {
        insert_root_handler_004066d0(root, nullptr, children.third, 0x4403,
            reinterpret_cast<RootView*>(children.second), 10, 0, 0, 0);
        append_layout_child(field<CenterLayout, 0>(center.object).children, children.third);
    }
    register_center_layout_00406750(dialog, center.object);
    const auto bottom = add_text_width(field<LONG, 0x14>(children.first), field<LONG, 0x1c>(children.first));
    set_view_extent_004057f0(dialog, field<LONG, 0x18>(dialog), add_text_width(bottom, 10), true);

    select_root_handler_00406e40(root, nullptr, children.label);
    select_root_handler_00406e40(root, nullptr, children.first);
    if (showSecond) select_root_handler_00406e40(root, nullptr, children.second);
    if (showThird) select_root_handler_00406e40(root, nullptr, children.third);
    lifetime.dismiss();
    return dialog;
}

// 004012B0: only the five visible children enter the child list.
void __fastcall initialize_about_dialog_004012b0(Ref dialog, void*) {
    auto& reader = *context_reader(context_004345e0());
    resolve_view_context_00406190(dialog, nullptr);
    auto* const root = reinterpret_cast<RootView*>(dialog);
    auto& first = field<Ref, 0xac>(dialog);
    auto& second = field<Ref, 0xb0>(dialog);
    auto& button = field<Ref, 0xb4>(dialog);

    const auto width = [](Ref view) { return field<LONG, 0x18>(view); };
    const auto height = [](Ref view) { return field<LONG, 0x1c>(view); };
    const auto imageView = [](Ref image, BYTE tiled) {
        return retain(allocate_view(0x44, [&](void* storage) {
            return construct_tiled_image_view_00413aa0(static_cast<Ref>(storage), image, tiled);
        }));
    };
    const auto point = [] { return retain(allocate_view(0x3c, construct_about_layout_point)); };
    const auto center = [](Ref owner, Ref child) {
        return retain(allocate_view(sizeof(CenterLayout), [&](void* storage) {
            return construct_center_layout(storage, owner, child, true);
        }));
    };
    const auto makeLabel = [] {
        return allocate_view(0x78, [](void* storage) {
            return construct_ms_label_0040cf70(static_cast<Ref>(storage), nullptr);
        });
    };
    const auto placeRow = [&](Ref row, Ref previous, Ref child, DWORD gap) {
        set_view_extent_004057f0(row, width(row), height(child), true);
        insert_root_handler_004066d0(root, nullptr, row, 0x200,
            reinterpret_cast<RootView*>(previous), 0, gap, 0, 0);
        insert_root_handler_004066d0(root, nullptr, row, 0x11000, root, 0, 0, 0, 0);
        register_about_point_004066b0(dialog, row);
    };

    ScopedText backgroundImage{nullptr};
    get_dialog_image_0042eb60(reader, &backgroundImage.object, 0xe75);
    const ScopedText background{imageView(backgroundImage.object, 1)};
    insert_root_handler_004066d0(root, nullptr, background.object, 3, root, 0, 0, 0, 0);
    ScopedText logoImage{nullptr};
    get_about_logo_0042f040(reader, &logoImage.object);
    const ScopedText logo{imageView(logoImage.object, 0)};
    const ScopedText header{point()};
    const auto logoHeight = height(logo.object);
    LONG widest = 0;
    if (logoHeight) widest = width(logo.object);
    set_view_extent_004057f0(header.object, width(header.object),
        logoHeight ? static_cast<LONG>(static_cast<DWORD>(logoHeight) + 20u) : 10L, true);
    insert_root_handler_004066d0(root, nullptr, header.object, 0x15000, root, 0, 0, 0, 0);
    register_about_point_004066b0(dialog, header.object);
    const ScopedText logoRule{center(header.object, logo.object)};
    register_center_layout_00406750(dialog, logoRule.object);

    assign_reference(first, makeLabel());
    ScopedText firstText{nullptr};
    reader.get_resource_text_0042f210(&firstText.object, 0xdac);
    append_about_version_00401cc0(firstText.object, field<Ref, 0xa8>(dialog));
    set_about_label_text(first, &firstText.object);
    measure_about_control(first);
    field<BYTE, 0x74>(first) = 1; // 0040C2A0
    widest = (std::max)(widest, width(first));
    const ScopedText firstRow{point()};
    placeRow(firstRow.object, header.object, first, 0);
    const ScopedText firstRule{center(firstRow.object, first)};
    register_center_layout_00406750(dialog, firstRule.object);

    assign_reference(second, makeLabel());
    {
        ScopedText text{nullptr};
        const auto* found = reader.get_resource_text_0042f210(&text.object, 0xdad);
        set_about_label_text(second, found);
    }
    measure_about_control(second);
    field<BYTE, 0x74>(second) = 1;
    widest = (std::max)(widest, width(second));
    const ScopedText secondRow{point()};
    placeRow(secondRow.object, firstRow.object, second, 4);
    const ScopedText secondRule{center(secondRow.object, second)};
    register_center_layout_00406750(dialog, secondRule.object);

    {
        ScopedText text{nullptr};
        assign_reference(button, allocate_view(0x7c, [&](void* storage) {
            const auto* found = reader.get_resource_text_0042f210(&text.object, 0x454);
            return construct_ms_button_0040c600(static_cast<Ref>(storage), nullptr, found);
        }));
    }
    measure_about_control(button);
    widest = (std::max)(widest, width(button));
    const ScopedText buttonRow{point()};
    placeRow(buttonRow.object, secondRow.object, button, 10);
    const ScopedText buttonRule{center(buttonRow.object, button)};
    register_center_layout_00406750(dialog, buttonRule.object);

    field<BYTE, 0x9f>(dialog) = 1; // 00407D00
    field<int, 0xa0>(dialog) = 1;
    const auto totalHeight = static_cast<LONG>(static_cast<DWORD>(height(header.object)) +
        static_cast<DWORD>(height(first)) + static_cast<DWORD>(height(second)) +
        static_cast<DWORD>(height(button)) + 24u);
    set_view_extent_004057f0(dialog, static_cast<LONG>(static_cast<DWORD>(widest) + 20u),
        totalHeight, true);
    select_root_handler_00406e40(root, nullptr, background.object);
    select_root_handler_00406e40(root, nullptr, logo.object);
    select_root_handler_00406e40(root, nullptr, first);
    select_root_handler_00406e40(root, nullptr, second);
    select_root_handler_00406e40(root, nullptr, button);
}

// 00439110 returns an int (caller pops all four arguments). 0049E396 owns
// the three label slots, each lookup temporary, constructor storage, then
// dialog, image and view; allocate_view frees storage if construction throws.
int __cdecl show_startup_message_00439110(Window* window, const Ref* message, const Ref* caption, unsigned flags) {
    auto& reader = *context_reader(context_004345e0());
    ScopedText first{retain(seed_reference_004c8968)};
    ScopedText second{retain(seed_reference_004c8968)};
    ScopedText third{retain(seed_reference_004c8968)};
    const auto load = [&](ScopedText& label, unsigned id) {
        ScopedText lookup{nullptr};
        assign_reference(label.object, *reader.get_resource_text_0042f210(&lookup.object, id));
    };
    const auto type = flags & 0xf;
    switch (type) { // 00439788
    case 1: load(first, 0x44e); break;
    case 2: load(second, 0x44f); load(first, 0x44e); break;
    case 3: load(first, 0x44c); load(second, 0x44d); break;
    case 4: load(third, 0x44f); load(first, 0x44c); load(second, 0x44d); break;
    case 5: load(first, 0xb54); break;
    }
    const ScopedText dialog{retain(allocate_view(0xc0, [&](void* storage) {
        return construct_message_dialog_0040e090(static_cast<Ref>(storage), nullptr,
            caption, message, &first.object, &second.object, &third.object);
    }))};
    ScopedText image{nullptr};
    get_dialog_image_0042eb60(reader, &image.object, 0xaf1);
    const ScopedText background{retain(allocate_view(0x44, [&](void* storage) {
        return construct_tiled_image_view_00413aa0(static_cast<Ref>(storage), image.object, 1);
    }))};

    // 0040C2A0 sets the message text's +74 byte. The native path does not
    // turn a null allocation into a modal result or an alternate dialog.
    field<BYTE, 0x74>(field<Ref, 0xb4>(dialog.object)) = 1;
    auto* const root = reinterpret_cast<RootView*>(dialog.object);
    insert_root_handler_004066d0(root, nullptr, background.object, 3, root, 0, 0, 0, 0);
    insert_dialog_background_00406f50(root, background.object);
    const auto result = run_message_dialog_0040ea60(dialog.object, window);

    switch (type) { // 0043979C
    case 1:
    case 2:
        return result == 2 ? 2 : 1;
    case 3:
    case 4:
        if (result == 1) return 3;
        if (result == 2) return 4;
        return result == 3 ? 2 : 1;
    case 5:
        return result == 1 ? 5 : result;
    default:
        return 1;
    }
}

namespace {
// 00402650 checks the byte count, and releases the resource only on success.
bool extract_embedded_file_00402650(unsigned id, const char* path) {
    const auto module = field<HMODULE, 0x10c>(app_004c88f8);
    const auto resource = FindResourceA(module, MAKEINTRESOURCEA(id), MAKEINTRESOURCEA(10));
    if (!resource) {
        startup_log_00439070("Error - Unable to locate embedded resource file %d -> %s ", id, path);
        return false;
    }

    const DWORD size = SizeofResource(module, resource);
    const auto loaded = LoadResource(module, resource);
    const auto* bytes = LockResource(loaded);
    const auto file = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ,
        nullptr, CREATE_ALWAYS, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        startup_log_00439070("Error - Unable to create file %s for resource extraction", path);
        return false;
    }

    DWORD written = 0;
    if (!WriteFile(file, bytes, size, &written, nullptr)) written = 0xffffffffu;
    const bool complete = written == size;
    if (!complete) startup_log_00439070("Error - Unable to write file %s for resource extraction", path);
    CloseHandle(file);
    if (complete) FreeResource(loaded);
    return complete;
}

bool extract_restarter_file(unsigned id, const char* name) {
    const ScopedCountedString path([name](CountedString& value) {
        initialize_updater_string(value);
        const auto length = static_cast<DWORD>(std::strlen(name));
        if (reserve_counted_string(value, length)) {
            std::memcpy(value.bytes, name, length + 1);
            value.length = length;
        }
    });
    return extract_embedded_file_00402650(id, path.value.bytes ? path.value.bytes : "");
}

BYTE report_restarter_extract_error(ResourceReader& reader, unsigned messageId) {
    ScopedText caption{nullptr}, message{nullptr};
    const auto* const captionRef = reader.get_resource_text_0042f210(&caption.object, 0x237c);
    const auto* const messageRef = reader.get_resource_text_0042f210(&message.object, messageId);
    show_startup_message_00439110(window_004c88f4, messageRef, captionRef, 0);
    return 0;
}

const char* restarter_bytes(const CountedString& value) {
    return value.bytes ? value.bytes : "";
}

std::string_view restarter_view(const CountedString& value) {
    return {restarter_bytes(value), value.length};
}

// 00404A40 appends raw bytes, and 00404B00 uses the same write on a new string.
void append_restarter_bytes(CountedString& value, const char* bytes) {
    const auto count = static_cast<DWORD>(std::strlen(bytes));
    if (count > max_string_length - value.length) throw_string_length_0048c05b();
    if (!count) return;
    const auto end = value.length + count;
    reserve_counted_string(value, end);
    std::memcpy(value.bytes + value.length, bytes, count);
    value.length = end;
    value.bytes[end] = '\0';
}

void construct_restarter_string(CountedString& value, const char* bytes) {
    value = {};
    append_restarter_bytes(value, bytes);
}

// 0043FDA0..0043FECC folds each signed byte with the SierraUp CRT locale.
CountedString* __cdecl lowercase_restarter_bytes_0043fda0(CountedString* output, const CountedString& source) {
    ScopedCountedString folded([](CountedString& value) { value = {}; });
    auto& value = folded.value;
    if (reserve_counted_string(value, source.length)) {
        for (DWORD index = 0; index < source.length; ++index) {
            const auto byte = static_cast<signed char>(source.bytes[index]);
            value.bytes[index] = static_cast<char>(lower_float_character(byte));
        }
        value.length = source.length;
        value.bytes[value.length] = '\0';
    }
    copy_resource_context_string(*output, value);
    return output;
}

// 0043AE40..0043AF10 formats a signed decimal before replacing the token.
BYTE __cdecl replace_restarter_error_0043ae40(Ref* message, const Ref* token, DWORD error) {
    char number[64];
    wsprintfA(number, "%d", static_cast<int>(error));
    const ScopedText replacement{make_resource_text(number)};
    return replace_resource_text_0043ac70(message, token, &replacement.object);
}
}

// 00402780 reports the first failed extraction and leaves any written file in place.
BYTE __cdecl extract_restarter_00402780() {
    auto& reader = *context_reader(context_004345e0());
    startup_log_00439070("Preparing to extract restarter\n");
    if (!extract_restarter_file(0x27a6, "SierraUpRestarter.exe"))
        return report_restarter_extract_error(reader, 0x237b);
    if (!extract_restarter_file(0x27a7, "SierraUpPsapi.dll"))
        return report_restarter_extract_error(reader, 0x237a);
    return 1;
}

// 00402A10..00403430: write the restart profile, then launch the detached child.
BYTE __cdecl launch_restarter_00402a10(const CountedString* updatePath) {
    auto& reader = *context_reader(context_004345e0());
    startup_log_00439070("Preparing to launch restarter (applying update file: %s)\n", restarter_bytes(*updatePath));

    char module[MAX_PATH];
    char directory[MAX_PATH + 1];
    GetModuleFileNameA(nullptr, module, MAX_PATH);
    GetCurrentDirectoryA(MAX_PATH, directory);
    // 00402A86 normalizes this buffer, but the launch never uses it as the child's directory.
    if (const auto length = std::strlen(directory); length && directory[length - 1] != '\\') {
        directory[length] = '\\';
        directory[length + 1] = '\0';
    }

    ScopedCountedString folder([&](CountedString& value) { construct_restarter_string(value, module); });
    // The native unsigned index plus one is zero when there is no separator.
    const auto basename = restarter_view(folder.value).rfind('\\') + 1;
    erase_counted_string(folder.value, basename, folder.value.length - basename);
    startup_log_00439070("SierraUpdate folder: %s\n", restarter_bytes(folder.value));

    ScopedCountedString executable([&](CountedString& value) { construct_restarter_string(value, module); });
    erase_counted_string(executable.value, 0, basename);
    const ScopedCountedString foldedExecutable([&](CountedString& value) {
        lowercase_restarter_bytes_0043fda0(&value, executable.value);
    });
    startup_log_00439070("SierraUpdate executable: %s\n", restarter_bytes(executable.value));

    const auto* const commandLine = GetCommandLineA();
    const ScopedCountedString original([&](CountedString& value) { construct_restarter_string(value, commandLine); });
    const ScopedCountedString foldedOriginal([&](CountedString& value) {
        lowercase_restarter_bytes_0043fda0(&value, original.value);
    });
    ScopedCountedString restart([&](CountedString& value) { copy_resource_context_string(value, original.value); });
    startup_log_00439070("Original Command Line = '%s'\n", restarter_bytes(original.value));

    const auto name = restarter_view(foldedExecutable.value);
    const auto match = restarter_view(foldedOriginal.value).find(name);
    if (match != std::string_view::npos) {
        erase_counted_string(restart.value, 0, (std::min)(match + name.size(), restarter_view(restart.value).size()));
        // 00402DC5 removes a closing quote if present, then exactly one more byte.
        if (restart.value.length && restarter_bytes(restart.value)[0] == '"')
            erase_counted_string(restart.value, 0, 1);
        if (restart.value.length) erase_counted_string(restart.value, 0, 1);
    }
    startup_log_00439070("New Command Line (for restart) = '%s'\n", restarter_bytes(restart.value));

    const ScopedCountedString fullUpdatePath([&](CountedString& value) { expand_patch_folder_0043a140(&value, *updatePath); });
    startup_log_00439070("Full update path = '%s'\n", restarter_bytes(fullUpdatePath.value));

    constexpr char section[] = "Restart";
    constexpr char profile[] = ".\\SierraUpRestarter.ini";
    WritePrivateProfileStringA(section, "WaitTime", "1000", profile);
    WritePrivateProfileStringA(section, "WaitApp", module, profile);
    WritePrivateProfileStringA(section, "RestartParams", restarter_bytes(restart.value), profile);
    WritePrivateProfileStringA(section, "UpdateApp", restarter_bytes(fullUpdatePath.value), profile);
    WritePrivateProfileStringA(section, "UpdateParams", restarter_bytes(folder.value), profile);
    WritePrivateProfileStringA(section, "Debug", context_004345e0()->restarterFlags[1] ? "1" : "0", profile);

    ScopedCountedString command([](CountedString& value) { construct_restarter_string(value, "\""); });
    append_restarter_bytes(command.value, "SierraUpRestarter.exe");
    append_restarter_bytes(command.value, "\" ");
    append_restarter_bytes(command.value, profile);
    STARTUPINFOA startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process;
    startup_log_00439070("Launching SierraUpRestarter\n");
    if (CreateProcessA(nullptr, command.value.bytes, nullptr, nullptr, FALSE, DETACHED_PROCESS,
                       nullptr, nullptr, &startup, &process)) {
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
        return 1;
    }

    ScopedText message{retain(get_command_seed())};
    // 0040319F samples after retaining the seed. The other-error branch samples again.
    const bool fileNotFound = GetLastError() == ERROR_FILE_NOT_FOUND;
    {
        ScopedText loaded{nullptr};
        reader.get_resource_text_0042f210(&loaded.object, fileNotFound ? 0x2375 : 0x2376);
        assign_reference(message.object, loaded.object);
    }
    if (!fileNotFound) {
        const ScopedText token{make_resource_text("%ERROR%")};
        const auto error = GetLastError();
        replace_restarter_error_0043ae40(&message.object, &token.object, error);
    }
    {
        // 00403440 forwards the referenced text to the counted byte converter.
        const ScopedCountedString bytes([&](CountedString& value) { copy_text_bytes_0041c0d0(message.object, &value); });
        const ScopedCountedString log([&](CountedString& value) { copy_resource_context_string(value, bytes.value); });
        startup_log_00439070("Error Starting SierraUpRestarter: %s\n", restarter_bytes(log.value));
    }
    ScopedText caption{nullptr};
    reader.get_resource_text_0042f210(&caption.object, 0x2377);
    show_startup_message_00439110(window_004c88f4, &message.object, &caption.object, 0);
    return 0;
}

// 004034A0 releases the counted path before activating the window.
void __cdecl secondary_view_action_004034a0() {
    if (field<DWORD, 0xc8>(get_update_control_00442230()) == 5 && extract_restarter_00402780()) {
        CountedString path;
        auto* const result = copy_secondary_update_path_00403540(context_004345e0(), nullptr, &path);
        const UpdaterCleanup cleanup{[&] { release_string(path); }};
        launch_restarter_00402a10(result);
    }
    activate_window_view_0041e080(reinterpret_cast<Ref>(window_004c88f4), nullptr);
}

// 00403BD0..00403DA4: the close branch and Win32 thunk follow the shared epilogue.
LRESULT CALLBACK primary_window_proc_00403bd0(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_SYSCOMMAND) {
        switch (wparam & 0xfff0u) {
        case 0x110: {
            auto* const context = context_004345e0();
            ScopedText dialog{nullptr};
            if (auto* storage = cpp_allocate_0048c65e(0xb8)) {
                UpdaterCleanup unconstructed{[&] { crt_free_0048f17d(storage); }};
                ScopedCountedString version([&](CountedString& value) {
                    copy_resource_context_string(value, field<CountedString, 0x84>(context));
                });
                const ScopedText title{retain(allocate_text([&](void* textStorage) {
                    return construct_counted_text_0041bac0(textStorage, version.value);
                }))};
                dialog.object = retain(construct_about_dialog(storage, title.object));
                unconstructed.dismiss();
            }
            run_about_dialog_00401fe0(dialog.object, nullptr, window_004c88f4);
            return 0;
        }
        case SC_CLOSE:
            if (field<DWORD, 0x94>(update_control_004c8db8) == 8) {
                // 00442F44 selects +0xb8; DownloadCtrl's +0xb0 slot is 00459FF0.
                auto* const page = current_update_page(update_control_004c8db8);
                method<Method, 0xb0>(page)(page);
                return 0;
            }
            break;
        }
    }
    const auto previous = previous_wndproc_004c8914;
    return previous ? CallWindowProcA(reinterpret_cast<WNDPROC>(previous), hwnd, message, wparam, lparam) : 0;
}

// 00403EF0: four stdcall inputs are unused by this WinMain body.
extern "C" int WINAPI sierraup_winmain_00403ef0(HINSTANCE, HINSTANCE, LPSTR, int) {
    app_startup_flag_004bf7d8 = 0;
    auto* storage = cpp_allocate_0048c65e(0x110);
    assign_reference(app_004c88f8, storage ? construct_app_00436ab0(storage, nullptr) : nullptr);
    storage = cpp_allocate_0048c65e(0xcc);
    assign_reference(window_004c88f4, storage ? construct_window(storage) : nullptr);
    // 004036A0, called here by WinMain, immediately returns.

    CountedString version;
    const auto* versionResult = executable_version_0043c500(&version);
    assign_string_00404580(field<CountedString, 0x84>(context_004345e0()), *versionResult, 0, 0xffffffffu);
    release_string(version);
    auto* reader = context_reader(context_004345e0());
    load_context_resource(reader, field<HMODULE, 0x10c>(app_004c88f8), 0x27a8);

    initialize_primary_window(window_004c88f4);
    storage = cpp_allocate_0048c65e(0x10);
    const Ref caption = retain(storage ? construct_narrow_text_0041ba00(storage, "SierraUpdate") : nullptr);
    assign_window_caption_0041e210(window_004c88f4, nullptr, &caption);
    release(caption);
    auto* app = app_004c88f8;
    method<Method, 0x14>(app)(app);

    storage = cpp_allocate_0048c65e(0x3c);
    const auto handler = static_cast<Ref>(storage);
    if (handler) {
        initialize_root_handler(handler);
        field<NativeMethod const*, 0>(handler) = root_handler_vtable_004a758c;
        retain(handler);
    }
    auto* root = field<RootView*, 0xa8>(window_004c88f4);
    insert_root_handler_004066d0(root, nullptr, handler, 3, root, 0, 0, 0, 0);
    select_root_handler_00406e40(root, nullptr, handler);

    CommandRefs inputs{retain(get_command_seed()), retain(get_command_seed())};
    const auto* wide = GetCommandLineW();
    storage = cpp_allocate_0048c65e(0x10);
    const Ref commandLine = retain(storage ? construct_wide_text_0041ba60(storage, wide) : nullptr);
    const auto initialized = initialize_updater_00448340(inputs, commandLine);
    release(commandLine);
    delete_startup_files();
    context_reader(context_004345e0())->apply_resource_settings_004301c0(field<void*, 0x20>(app_004c88f8));

    const auto& resources = context_004345e0()->reader;
    if (!resources.resizable) {
        const auto window = field<HWND, 0xc4>(window_004c88f4);
        const auto style = GetWindowLongA(window, GWL_STYLE);
        SetWindowLongA(window, GWL_STYLE, style & ~(WS_MAXIMIZEBOX | WS_THICKFRAME));
        SetWindowPos(window, nullptr, 0, 0, 0, 0, 0x27);
    }
    const auto width = resources.width;
    const auto height = resources.height;
    if (width && height) {
        const auto window = field<HWND, 0xc4>(window_004c88f4);
        const auto x = (GetSystemMetrics(SM_CXSCREEN) - width) / 2;
        const auto y = (GetSystemMetrics(SM_CYSCREEN) - height) / 2;
        SetWindowPos(window, nullptr, x, y, width, height, SWP_NOZORDER);
    }

    if (!initialized) {
        auto* window = window_004c88f4;
        Ref text;
        const auto* found = reader->get_resource_text_0042f210(&text, 0x2340);
        const Ref message = retain(inputs.primary); // 0042FBE0
        show_startup_message_00439110(window, &message, found, 1);
        release(message);
        release(text);
        release(inputs.secondary);
        release(inputs.primary);
        release(handler);
        return 0;
    }

    prepare_secondary_view_00403770();
    attach_secondary_view_004036b0(secondary_view_004c88f0);
    append_about_item();
    install_window_icon_00403980();
    const auto hwnd = field<HWND, 0xc4>(window_004c88f4);
    previous_wndproc_004c8914 = GetWindowLongA(hwnd, GWL_WNDPROC);
    SetWindowLongA(hwnd, GWL_WNDPROC, reinterpret_cast<LONG>(primary_window_proc_00403bd0));
    auto* worker = cpp_allocate_0048c65e(0x18);
    if (worker) construct_worker(worker);
    worker_004c8918 = worker;
    start_worker(worker);
    const auto result = run_application(app_004c88f8);
    release(inputs.secondary);
    release(inputs.primary);
    release(handler);
    return result;
}

// 0048CC55: use the compiler's SEH frame, not stock handler addresses.
extern "C" void __cdecl sierraup_crt_entry_0048cc55() {
    const auto version = GetVersion();
    crt_win_minor_004c9f28 = HIBYTE(LOWORD(version));
    crt_win_major_004c9f24 = LOBYTE(LOWORD(version));
    crt_win_version_004c9f20 = (crt_win_major_004c9f24 << 8) + crt_win_minor_004c9f28;
    crt_os_version_004c9f1c = HIWORD(version);
    if (!initialize_heap(1)) fatal_early(0x1c);
    if (!initialize_tls()) fatal_early(0x10);

    DWORD exceptionCode = 0;
    __try {
        initialize_io();
        crt_command_line_004cb58c = GetCommandLineA();
        crt_environment_block_004c9e44 = copy_environment();
        initialize_arguments();
        initialize_environment();
        initialize_c();

        STARTUPINFOA info;
        info.dwFlags = 0;
        GetStartupInfoA(&info);
        auto* tail = command_tail();
        const int show = (info.dwFlags & STARTF_USESHOWWINDOW) ? info.wShowWindow : SW_SHOWDEFAULT;
        const auto instance = GetModuleHandleA(nullptr);
        crt_exit_004901be(sierraup_winmain_00403ef0(instance, nullptr, tail, show));
    } __except (startup_filter(GetExceptionInformation(), exceptionCode)) {
        crt_quick_exit_004901cf(static_cast<int>(exceptionCode));
    }
}

} // namespace nr2003::runtime::sierraup
