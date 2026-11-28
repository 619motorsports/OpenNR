#include <winsock2.h>

#include "crt_arguments.h"
#include "crt_error_messages.h"
#include "sierrapt_config.h"
#include "core/crt_narrow_format_engine.h"
#include "core/crt_small_heap.h"
#include "physics/rts_native_float_binary.h"

#include <algorithm>
#include <array>
#include <initializer_list>
#include <charconv>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <intrin.h>
#include <malloc.h>
#include <new>
#include <share.h>
#include <string_view>
#include <type_traits>
#include <utility>
#include <windows.h>

#undef GetEnvironmentStrings
extern "C" __declspec(dllimport) LPCH WINAPI GetEnvironmentStrings();

namespace sierra_pt {

using DllCallback = BOOL (WINAPI*)(HINSTANCE, DWORD, LPVOID);

DllCallback raw_dll_callback_10084a68;
LONG crt_attach_count_10083330;
DWORD crt_os_version_10083394;
DWORD crt_win_version_10083398;
DWORD crt_win_major_1008339c;
DWORD crt_win_minor_100833a0;
char* crt_command_line_10084a64;
char* crt_environment_block_10083334;

int crt_argc_100833a4;
char** crt_argv_100833a8;
char* crt_program_path_100833c0;
char crt_module_path_100834c8[MAX_PATH];
alignas(4) BYTE crt_multibyte_type_10083940[257];
UINT crt_multibyte_page_10083824;
WORD crt_multibyte_fullwidth_10083830[6];
int crt_multibyte_enabled_1008383c;
BYTE crt_multibyte_case_10083840[256];
LCID crt_multibyte_locale_10083a44;
int crt_multibyte_system_page_100833d4;
LCID crt_ctype_locale_10083464;
UINT crt_locale_page_10083474;
int crt_type_api_100836a4;
int crt_map_api_100834c4;

void* __cdecl crt_allocate_1004bd78(std::uint32_t);
void __cdecl crt_free_1004be04(void*);
void* __cdecl crt_calloc_1004ef08(std::uint32_t, std::uint32_t);
void __cdecl crt_fatal_1004ad09(int);

using SmallBlockRegion = nr2003::core::CrtSmallHeader;
static_assert(sizeof(SmallBlockRegion) == 0x14);
HANDLE crt_heap_10083704;
SmallBlockRegion* crt_small_blocks_10083700;
SmallBlockRegion* crt_small_block_cursor_100836f4;
int crt_small_block_count_100836fc;
int crt_small_block_capacity_100836ec;
SmallBlockRegion* crt_small_block_state_100836f8;
std::uint32_t crt_small_deferred_group_100836f0;
std::uint32_t crt_small_threshold_1007fb84 = 0x3f8;
int crt_new_mode_1008369c;
int (__cdecl* crt_new_handler_100836a0)(std::uint32_t);
int crt_environment_mode_100835cc;
DWORD crt_tls_index_1007eff0 = TLS_OUT_OF_INDEXES;

extern CrtCallback crt_cpp_initializers_1007a000[100];
void __cdecl crt_initialize_float_100495c9();
int __cdecl crt_set_multibyte_page_1004c890(int);
LONG WINAPI crt_unhandled_filter_10052a3f(EXCEPTION_POINTERS*);
void __cdecl crt_quick_exit_1004c6e3(int);

DWORD crt_termination_started_100833cc;
DWORD crt_termination_finished_100833d0;
BYTE crt_returns_from_exit_100833c8;
DWORD crt_application_type_1008333c;
DWORD crt_error_mode_10083340;
DWORD crt_multibyte_ready_10083a4c;
CrtCallback crt_error_report_hook_100835d0;
CrtCallback crt_float_hook_1007e6c8 = crt_initialize_float_100495c9;
CrtCallback* crt_exit_begin_10083a54;
CrtCallback* crt_exit_end_10083a50;
LPTOP_LEVEL_EXCEPTION_FILTER crt_previous_filter_10083694;
volatile std::uintptr_t crt_interrupt_signal_100836c4;
volatile std::uintptr_t crt_break_signal_100836c8;
volatile std::uintptr_t crt_abort_signal_100836cc;
volatile std::uintptr_t crt_terminate_signal_100836d0;
FILETIME crt_start_time_10083388;
std::intptr_t crt_console_first_10080228 = -2;
std::intptr_t crt_console_second_10080224 = -2;

struct CrtDescriptor {
    HANDLE handle;
    BYTE flags;
    BYTE pipeLookahead;
    BYTE reserved06[2];
    LONG lockInitialized;
    CRITICAL_SECTION lock;
};
static_assert(sizeof(CrtDescriptor) == 0x24 && offsetof(CrtDescriptor, flags) == 0x04 &&
              offsetof(CrtDescriptor, pipeLookahead) == 0x05 &&
              offsetof(CrtDescriptor, lockInitialized) == 0x08 && offsetof(CrtDescriptor, lock) == 0x0c);
CrtDescriptor* volatile crt_descriptor_blocks_10083720[64];
volatile int crt_descriptor_count_10083820;

struct CrtStream {
    char* cursor;
    int count;
    char* buffer;
    int flags;
    int descriptor;
    int singleByte;
    int size;
    char* temporaryName;
};
static_assert(sizeof(CrtStream) == 0x20 && offsetof(CrtStream, count) == 0x04 &&
              offsetof(CrtStream, buffer) == 0x08 && offsetof(CrtStream, flags) == 0x0c &&
              offsetof(CrtStream, descriptor) == 0x10 && offsetof(CrtStream, singleByte) == 0x14 &&
              offsetof(CrtStream, size) == 0x18 && offsetof(CrtStream, temporaryName) == 0x1c);
char crt_stdin_buffer_10083a60[4096];
CrtStream crt_static_streams_1007e978[20]{
    {crt_stdin_buffer_10083a60, 0, crt_stdin_buffer_10083a60, 0x101, 0, 0, 4096, nullptr},
    {nullptr, 0, nullptr, 2, 1, 0, 0, nullptr},
    {nullptr, 0, nullptr, 2, 2, 0, 0, nullptr},
};
volatile int crt_stream_count_10084a60;
CrtStream* volatile* volatile crt_stream_table_10083a58;
int crt_stream_open_count_10083384;
int crt_file_creation_mask_10083390;
int crt_stream_default_flags_100836a8;
int crt_default_file_mode_100836d8;

char** crt_environment_100833b0;
wchar_t** crt_wide_environment_100833b8;
DWORD crt_environment_ready_10083a48;

int __cdecl crt_write_descriptor_100513ea(int descriptor, const void* data, unsigned size);
int __cdecl crt_commit_descriptor_100543cc(int descriptor);
int __cdecl crt_close_descriptor_1004e0eb(int descriptor);

namespace {

CRITICAL_SECTION io_lock, heap_lock, exit_lock, lock_table_lock;
CRITICAL_SECTION* volatile crt_locks_1007ef14[48]{
    nullptr, &io_lock, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, &heap_lock, nullptr, nullptr, nullptr, &exit_lock, nullptr, nullptr,
    nullptr, &lock_table_lock,
};

struct ExceptionAction {
    DWORD exception;
    int signal;
    std::uintptr_t handler;
};
ExceptionAction crt_exception_actions_1007f230[]{
    {EXCEPTION_ACCESS_VIOLATION, 11},
    {EXCEPTION_ILLEGAL_INSTRUCTION, 4},
    {EXCEPTION_PRIV_INSTRUCTION, 4},
    {EXCEPTION_FLT_DENORMAL_OPERAND, 8},
    {EXCEPTION_FLT_DIVIDE_BY_ZERO, 8},
    {EXCEPTION_FLT_INEXACT_RESULT, 8},
    {EXCEPTION_FLT_INVALID_OPERATION, 8},
    {EXCEPTION_FLT_OVERFLOW, 8},
    {EXCEPTION_FLT_STACK_CHECK, 8},
    {EXCEPTION_FLT_UNDERFLOW, 8},
};
static_assert(sizeof(ExceptionAction) == 12);

using CrtThreadEntry = unsigned (__stdcall*)(void*);

struct CrtThreadData {
    DWORD threadId, threadHandle;
    int errorNumber;
    DWORD dosError, reserved10;
    int randomSeed;
    BYTE parameterState[0xc];
    void* errorBuffer;
    void* temporaryName;
    DWORD reserved2c;
    void* wideTemporaryName;
    DWORD reserved34;
    void* timeBuffer;
    DWORD reserved3c;
    void* wideTimeBuffer;
    void* conversionBuffer;
    union {
        CrtThreadEntry entry;
        void (__cdecl* legacyEntry)(void*);
    };
    void* argument;
    ExceptionAction* exceptions;
    EXCEPTION_POINTERS* exceptionInfo;
    int floatCode;
    DWORD reserved5c;
    CrtCallback terminateHandler;
    BYTE exceptionTail[0x10];
};
static_assert(sizeof(CrtThreadData) == 0x74 && offsetof(CrtThreadData, exceptions) == 0x50);
static_assert(offsetof(CrtThreadData, entry) == 0x48 && offsetof(CrtThreadData, argument) == 0x4c);
static_assert(offsetof(CrtThreadData, errorNumber) == 8 && offsetof(CrtThreadData, dosError) == 0x0c);
static_assert(offsetof(CrtThreadData, exceptionInfo) == 0x54 && offsetof(CrtThreadData, floatCode) == 0x58 &&
              offsetof(CrtThreadData, terminateHandler) == 0x60);

// 1004D8CE. Both allocation paths start with the shared exception table.
void initialize_thread_defaults(CrtThreadData& thread) {
    thread.exceptions = crt_exception_actions_1007f230;
    thread.randomSeed = 1;
}

void map_descriptor_error(DWORD error);

CrtThreadData* allocate_thread_data() {
    auto* const thread = static_cast<CrtThreadData*>(crt_calloc_1004ef08(1, sizeof(CrtThreadData)));
    if (!thread || !TlsSetValue(crt_tls_index_1007eff0, thread)) return nullptr;
    initialize_thread_defaults(*thread);
    const auto id = GetCurrentThreadId();
    thread->threadHandle = 0xffffffff;
    thread->threadId = id;
    return thread;
}

template<class Char>
int environment_length(const Char* first) {
    const auto* end = first;
    while (*end) {
        while (*end++) {}
    }
    return static_cast<int>(end - first + 1);
}

} // namespace

// 10050FD3 and 10052B3F. Create the heap before allocating the region table.
BOOL __cdecl crt_create_heap_10050fd3(int multithreaded) {
    crt_heap_10083704 = HeapCreate(multithreaded ? 0 : HEAP_NO_SERIALIZE, 0x1000, 0);
    if (!crt_heap_10083704) return FALSE;
    crt_small_blocks_10083700 = static_cast<SmallBlockRegion*>(HeapAlloc(crt_heap_10083704, 0, 0x140));
    if (!crt_small_blocks_10083700) {
        HeapDestroy(crt_heap_10083704);
        return FALSE;
    }
    crt_small_block_state_100836f8 = nullptr;
    crt_small_block_count_100836fc = 0;
    crt_small_block_cursor_100836f4 = crt_small_blocks_10083700;
    crt_small_block_capacity_100836ec = 16;
    return TRUE;
}

// 1005100F. Release the small-block ranges before destroying the heap.
void __cdecl crt_destroy_heap_1005100f() {
    auto* region = crt_small_blocks_10083700;
    for (int i = 0; i < crt_small_block_count_100836fc; ++i, ++region) {
        VirtualFree(region->reservation, 0x100000, MEM_DECOMMIT);
        VirtualFree(region->reservation, 0, MEM_RELEASE);
        HeapFree(crt_heap_10083704, 0, region->region);
    }
    HeapFree(crt_heap_10083704, 0, crt_small_blocks_10083700);
    HeapDestroy(crt_heap_10083704);
}

// 1004CEFE / 1004CF5F. Only the four startup locks have static storage.
void __cdecl crt_unlock_1004cf5f(int slot) {
    LeaveCriticalSection(crt_locks_1007ef14[slot]);
}

void __cdecl crt_lock_1004cefe(int slot) {
    auto& lock = crt_locks_1007ef14[slot];
    if (!lock) {
        auto* const fresh = static_cast<CRITICAL_SECTION*>(crt_allocate_1004bd78(sizeof(CRITICAL_SECTION)));
        if (!fresh) crt_fatal_1004ad09(17);
        EnterCriticalSection(crt_locks_1007ef14[17]);
        if (!lock) {
            InitializeCriticalSection(fresh);
            lock = fresh;
        } else {
            crt_free_1004be04(fresh);
        }
        crt_unlock_1004cf5f(17);
    }
    EnterCriticalSection(lock);
}

namespace {

struct CrtMultibyteProfile {
    UINT page;
    WORD fullwidth[6];
    BYTE ranges[4][8];
};
static_assert(sizeof(CrtMultibyteProfile) == 48 && offsetof(CrtMultibyteProfile, ranges) == 16);

constexpr BYTE crt_multibyte_masks_1007ec00[]{1, 2, 4, 8};
constexpr CrtMultibyteProfile crt_multibyte_profiles_1007ec08[]{
    {932, {0x8260, 0x8279, 0x21}, {{0xa6, 0xdf}, {0xa1, 0xa5}, {0x81, 0x9f, 0xe0, 0xfc}, {0x40, 0x7e, 0x80, 0xfc}}},
    {936, {0xa3c1, 0xa3da, 0x20}, {{}, {}, {0x81, 0xfe}, {0x40, 0xfe}}},
    {949, {0xa3c1, 0xa3da, 0x20}, {{}, {}, {0x81, 0xfe}, {0x41, 0xfe}}},
    {950, {0xa2cf, 0xa2e4, 0x1a, 0xa2e5, 0xa2e8, 0x5b}, {{}, {}, {0x81, 0xfe}, {0x40, 0x7e, 0xa1, 0xfe}}},
    {1361, {0xda51, 0xda5e, 0x20, 0xda5f, 0xda6a, 0x32}, {{}, {}, {0x81, 0xd3, 0xd8, 0xde, 0xe0, 0xf9}, {0x31, 0x7e, 0x81, 0xfe}}},
};

// 1004CA3D. Resolve each request under lock 25, even when the page does not change.
UINT resolve_multibyte_page(int request) {
    crt_multibyte_system_page_100833d4 = 0;
    switch (request) {
    case -2: crt_multibyte_system_page_100833d4 = 1; return GetOEMCP();
    case -3: crt_multibyte_system_page_100833d4 = 1; return GetACP();
    case -4: crt_multibyte_system_page_100833d4 = 1; return crt_locale_page_10083474;
    default: return static_cast<UINT>(request);
    }
}

// 1004CA87.
LCID multibyte_locale_for_page(UINT page) {
    switch (page) {
    case 932: return 0x411;
    case 936: return 0x804;
    case 949: return 0x412;
    case 950: return 0x404;
    default: return 0;
    }
}

// 1004CABA.
void reset_multibyte_tables() {
    std::memset(crt_multibyte_type_10083940, 0, sizeof crt_multibyte_type_10083940);
    crt_multibyte_page_10083824 = 0;
    crt_multibyte_enabled_1008383c = 0;
    crt_multibyte_locale_10083a44 = 0;
    std::memset(crt_multibyte_fullwidth_10083830, 0, sizeof crt_multibyte_fullwidth_10083830);
}

template<std::size_t size, class Apply>
void walk_multibyte_ranges(const BYTE (&ranges)[size], bool stop_on_zero_end, Apply apply) {
    for (std::size_t pair = 0; pair < size && ranges[pair]; pair += 2) {
        const unsigned last = ranges[pair + 1];
        if (stop_on_zero_end && !last) break;
        for (unsigned byte = ranges[pair]; byte <= last; ++byte) apply(byte);
    }
}

// 1005648B. The final read also occurs at text[count] if no earlier byte is zero.
int bounded_mapping_count(const char* text, int count) {
    const auto* start = static_cast<const volatile char*>(text);
    const auto* cursor = start;
    while (cursor - start < count && *cursor) ++cursor;
    return *cursor ? count : static_cast<int>(cursor - start);
}

} // namespace

// 10053787. Probe the wide API first; strict conversion applies only to sizing.
BOOL __cdecl crt_get_string_type_10053787(DWORD kind, const char* text, int count, WORD* types,
                                          UINT page, LCID locale, int strict) {
    if (!crt_type_api_100836a4) {
        WORD probe;
        if (GetStringTypeW(CT_CTYPE1, L"", 1, &probe)) crt_type_api_100836a4 = 1;
        else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &probe)) crt_type_api_100836a4 = 2;
        else return FALSE;
    }
    if (crt_type_api_100836a4 == 2)
        return GetStringTypeA(locale ? locale : crt_ctype_locale_10083464, kind, text, count, types);
    if (crt_type_api_100836a4 != 1) return FALSE;

    if (!page) page = crt_locale_page_10083474;
    const int length = MultiByteToWideChar(page, MB_PRECOMPOSED | (strict ? MB_ERR_INVALID_CHARS : 0),
                                           text, count, nullptr, 0);
    if (!length) return FALSE;
    const auto bytes = static_cast<std::size_t>(length) * sizeof(wchar_t);
    wchar_t* wide;
    __try {
        wide = static_cast<wchar_t*>(_alloca(bytes));
        std::memset(wide, 0, bytes);
    } __except (EXCEPTION_EXECUTE_HANDLER) { return FALSE; }
    const int written = MultiByteToWideChar(page, MB_PRECOMPOSED, text, count, wide, length);
    return written ? GetStringTypeW(kind, wide, written, types) : FALSE;
}

// 10050767. Sort keys are bytes even on the wide path.
int __cdecl crt_map_string_10050767(LCID locale, DWORD flags, const char* text, int count,
                                    char* output, int capacity, UINT page, int strict) {
    if (!crt_map_api_100834c4) {
        if (LCMapStringW(0, LCMAP_LOWERCASE, L"", 1, nullptr, 0)) crt_map_api_100834c4 = 1;
        else if (LCMapStringA(0, LCMAP_LOWERCASE, "", 1, nullptr, 0)) crt_map_api_100834c4 = 2;
        else return 0;
    }
    if (count > 0) count = bounded_mapping_count(text, count);
    if (crt_map_api_100834c4 == 2) return LCMapStringA(locale, flags, text, count, output, capacity);
    if (crt_map_api_100834c4 != 1) return 0;

    if (!page) page = crt_locale_page_10083474;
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

#pragma runtime_checks("", off)
__forceinline BYTE read_case_byte(const void* address) {
    BYTE value;
    __asm {
        mov eax, address
        mov cl, [eax]
        mov value, cl
    }
    return value;
}

// 1004CAE3. Keep CPINFO next to the text for the map wrapper's boundary read.
void rebuild_multibyte_case() {
    struct {
        char bytes[256];
        CPINFO info;
    } input;
    const auto page = crt_multibyte_page_10083824;
    if (GetCPInfo(page, &input.info) != 1) {
        for (unsigned byte = 0; byte < 256; ++byte) {
            BYTE mapped = 0;
            if (byte >= 'A' && byte <= 'Z') {
                crt_multibyte_type_10083940[byte + 1] |= 0x10;
                mapped = static_cast<BYTE>(byte + 0x20);
            } else if (byte >= 'a' && byte <= 'z') {
                crt_multibyte_type_10083940[byte + 1] |= 0x20;
                mapped = static_cast<BYTE>(byte - 0x20);
            }
            crt_multibyte_case_10083840[byte] = mapped;
        }
        return;
    }

    input.bytes[0] = ' ';
    for (unsigned byte = 1; byte < 256; ++byte) input.bytes[byte] = static_cast<char>(byte);
    walk_multibyte_ranges(input.info.LeadByte, false, [&](unsigned byte) { input.bytes[byte] = ' '; });

    WORD types[256];
    char lower[256], upper[256];
    const auto locale = crt_multibyte_locale_10083a44;
    const auto* text = reinterpret_cast<const char*>(&input);
    crt_get_string_type_10053787(CT_CTYPE1, text, 256, types, page, locale, 0);
    crt_map_string_10050767(locale, LCMAP_LOWERCASE, text, 256, lower, 256, page, 0);
    crt_map_string_10050767(locale, LCMAP_UPPERCASE, text, 256, upper, 256, page, 0);

    // Native code reads these buffers even when a wrapper leaves them unwritten.
    const auto* typeBytes = reinterpret_cast<const BYTE*>(types);
    for (unsigned byte = 0; byte < 256; ++byte) {
        const auto type = read_case_byte(typeBytes + 2 * byte);
        auto& flags = crt_multibyte_type_10083940[byte + 1];
        BYTE mapped = 0;
        if (type & C1_UPPER) {
            flags |= 0x10;
            mapped = read_case_byte(lower + byte);
        } else if (type & C1_LOWER) {
            flags |= 0x20;
            mapped = read_case_byte(upper + byte);
        }
        crt_multibyte_case_10083840[byte] = mapped;
    }
}
#pragma runtime_checks("", restore)

} // namespace

// 1004C890. Keep the previous tables when an explicit page is rejected.
int __cdecl crt_set_multibyte_page_1004c890(int request) {
    crt_lock_1004cefe(25);
    const UINT page = resolve_multibyte_page(request);
    if (page == crt_multibyte_page_10083824) {
        crt_unlock_1004cf5f(25);
        return 0;
    }

    const CrtMultibyteProfile* profile = nullptr;
    for (const auto& candidate : crt_multibyte_profiles_1007ec08) {
        if (candidate.page == page) {
            profile = &candidate;
            break;
        }
    }
    if (!page) {
        reset_multibyte_tables();
    } else if (profile) {
        std::memset(crt_multibyte_type_10083940, 0, sizeof crt_multibyte_type_10083940);
        for (unsigned group = 0; group < 4; ++group) {
            const BYTE mask = crt_multibyte_masks_1007ec00[group];
            walk_multibyte_ranges(profile->ranges[group], true, [mask](unsigned byte) {
                crt_multibyte_type_10083940[byte + 1] |= mask;
            });
        }
        crt_multibyte_enabled_1008383c = 1;
        crt_multibyte_page_10083824 = page;
        crt_multibyte_locale_10083a44 = multibyte_locale_for_page(page);
        std::memcpy(crt_multibyte_fullwidth_10083830, profile->fullwidth, sizeof crt_multibyte_fullwidth_10083830);
    } else {
        CPINFO info;
        if (GetCPInfo(page, &info) == 1) {
            crt_multibyte_locale_10083a44 = 0;
            std::memset(crt_multibyte_type_10083940, 0, sizeof crt_multibyte_type_10083940);
            crt_multibyte_page_10083824 = page;
            if (info.MaxCharSize > 1) {
                walk_multibyte_ranges(info.LeadByte, true, [](unsigned byte) {
                    crt_multibyte_type_10083940[byte + 1] |= 4;
                });
                for (unsigned byte = 1; byte < 255; ++byte) crt_multibyte_type_10083940[byte + 1] |= 8;
                crt_multibyte_locale_10083a44 = multibyte_locale_for_page(page);
                crt_multibyte_enabled_1008383c = 1;
            } else {
                crt_multibyte_enabled_1008383c = 0;
            }
            std::memset(crt_multibyte_fullwidth_10083830, 0, sizeof crt_multibyte_fullwidth_10083830);
        } else if (crt_multibyte_system_page_100833d4) {
            reset_multibyte_tables();
        } else {
            crt_unlock_1004cf5f(25);
            return -1;
        }
    }
    rebuild_multibyte_case();
    crt_unlock_1004cf5f(25);
    return 0;
}

namespace {
using nr2003::core::CrtSmallBin;
using nr2003::core::CrtSmallRegion;
using Byte = std::uint8_t;
using Word = std::uint32_t;
static_assert(sizeof(void*) == sizeof(Word));

constexpr Word region_size = 0x100000;
constexpr Word group_size = 0x8000;
constexpr Word page_size = 0x1000;
constexpr Word last_bin = 63;

Word heap_address(const void* p) { return reinterpret_cast<Word>(p); }
Word bit(Word index) { return 0x80000000u >> (index & 31u); }
Word first_set(Word mask) {
    unsigned long highest;
    _BitScanReverse(&highest, mask);
    return 31u - highest;
}
Word bin_for(Word size) {
    const auto bin = (size >> 4) - 1u;
    return bin < last_bin ? bin : last_bin;
}

Byte* bytes(void* pointer) { return static_cast<Byte*>(pointer); }
Word& tag(Byte* block) { return *reinterpret_cast<Word*>(block); }
CrtSmallBin& links(void* block) { return *reinterpret_cast<CrtSmallBin*>(bytes(block) + 4); }
Byte* head(CrtSmallRegion& region, Word group, Word bin) {
    return reinterpret_cast<Byte*>(&region.groups[group].bins[bin]) - 4;
}
Word& group_mask(CrtSmallRegion& region, Word group, Word bin) {
    return bin < 32 ? region.first_masks[group] : region.second_masks[group];
}
Word& region_mask(SmallBlockRegion& header, Word bin) {
    return bin < 32 ? header.first_bins : header.second_bins;
}

void unlink(SmallBlockRegion& header, Word group, Word bin, Byte* block) {
    auto& region = *header.region;
    const auto link = links(block);
    if (link.next == link.previous) {
        group_mask(region, group, bin) &= ~bit(bin);
        if (--region.bin_group_counts[bin] == 0) region_mask(header, bin) &= ~bit(bin);
    }
    links(link.previous).next = link.next;
    links(link.next).previous = link.previous;
}

void insert(SmallBlockRegion& header, Word group, Word bin, Byte* block) {
    auto& region = *header.region;
    auto* sentinel = head(region, group, bin);
    auto& list = links(sentinel);
    auto& entry = links(block);
    entry = {list.next, sentinel};
    list.next = block;
    links(entry.next).previous = block;
    if (entry.next == entry.previous) {
        if (region.bin_group_counts[bin]++ == 0) region_mask(header, bin) |= bit(bin);
        group_mask(region, group, bin) |= bit(bin);
    }
}

void write_tags(Byte* block, Word size, Word allocated) {
    tag(block) = size + allocated;
    tag(block + size - 4) = size + allocated;
}

// 100531DC. A descriptor owns separate heap metadata and virtual pages.
SmallBlockRegion* create_region() {
    if (crt_small_block_count_100836fc == crt_small_block_capacity_100836ec) {
        const auto cursor_index = crt_small_block_cursor_100836f4 - crt_small_blocks_10083700;
        const auto deferred_index = crt_small_block_state_100836f8
            ? crt_small_block_state_100836f8 - crt_small_blocks_10083700 : -1;
        const auto capacity = crt_small_block_capacity_100836ec + 16;
        auto* resized = static_cast<SmallBlockRegion*>(HeapReAlloc(
            crt_heap_10083704, 0, crt_small_blocks_10083700, capacity * sizeof(SmallBlockRegion)));
        if (!resized) return nullptr;
        crt_small_blocks_10083700 = resized;
        crt_small_block_capacity_100836ec = capacity;
        // Keep both descriptor references valid if the table moves.
        crt_small_block_cursor_100836f4 = resized + cursor_index;
        if (deferred_index >= 0) crt_small_block_state_100836f8 = resized + deferred_index;
    }
    auto* header = crt_small_blocks_10083700 + crt_small_block_count_100836fc;
    header->region = static_cast<CrtSmallRegion*>(HeapAlloc(crt_heap_10083704, HEAP_ZERO_MEMORY, sizeof(CrtSmallRegion)));
    if (!header->region) return nullptr;
    header->reservation = static_cast<Byte*>(VirtualAlloc(nullptr, region_size, MEM_RESERVE, PAGE_READWRITE));
    if (!header->reservation) {
        HeapFree(crt_heap_10083704, 0, header->region);
        return nullptr;
    }
    header->available_groups = UINT32_MAX;
    header->first_bins = header->second_bins = 0;
    ++crt_small_block_count_100836fc;
    header->region->active_group = -1;
    return header;
}

// 1005328D. Each committed group contains eight separately fenced pages.
int commit_group(SmallBlockRegion& header) {
    auto& region = *header.region;
    const auto group = first_set(header.available_groups);
    for (Word bin = 0; bin < last_bin; ++bin) {
        auto* sentinel = head(region, group, bin);
        links(sentinel) = {sentinel, sentinel};
    }
    auto* pages = header.reservation + group * group_size;
    if (!VirtualAlloc(pages, group_size, MEM_COMMIT, PAGE_READWRITE)) return -1;
    auto* sentinel = head(region, group, last_bin);
    auto* previous = sentinel;
    for (Word offset = 0; offset < group_size; offset += page_size) {
        auto* page = pages + offset;
        auto* block = page + 12;
        tag(page + 8) = tag(page + page_size - 4) = UINT32_MAX;
        write_tags(block, 0xff0, 0);
        links(previous).next = block;
        links(block).previous = previous;
        previous = block;
    }
    links(previous).next = sentinel;
    links(sentinel).previous = previous;
    region.first_masks[group] = 0;
    region.second_masks[group] = 1;
    if (region.bin_group_counts[last_bin]++ == 0) header.second_bins |= 1;
    header.available_groups &= ~bit(group);
    return static_cast<int>(group);
}

} // namespace

// 10052ED3. Try committed space before committing a group or reserving a region.
void* __cdecl crt_allocate_small_10052ed3(Word requested) {
    const auto total = (requested + 23u) & ~15u;
    const auto bin = bin_for(total);
    const Word first_mask = bin < 32 ? UINT32_MAX >> bin : 0;
    const Word second_mask = bin < 32 ? UINT32_MAX : UINT32_MAX >> (bin - 32);
    auto* const first = crt_small_blocks_10083700;
    auto* const end = first + crt_small_block_count_100836fc;
    auto* const cursor = crt_small_block_cursor_100836f4;
    const auto fits = [=](const SmallBlockRegion& header) {
        return (header.first_bins & first_mask) || (header.second_bins & second_mask);
    };
    auto* header = cursor;
    while (header != end && !fits(*header)) ++header;
    if (header == end) {
        header = first;
        while (header != cursor && !fits(*header)) ++header;
        if (header == cursor) {
            while (header != end && !header->available_groups) ++header;
            if (header == end) {
                header = first;
                while (header != cursor && !header->available_groups) ++header;
                if (header == cursor) header = create_region();
            }
            if (!header) return nullptr;
            header->region->active_group = commit_group(*header);
            if (header->region->active_group == -1) return nullptr;
        }
    }
    crt_small_block_cursor_100836f4 = header;
    auto& region = *header->region;
    const auto group_fits = [&](Word group) {
        return (region.first_masks[group] & first_mask) || (region.second_masks[group] & second_mask);
    };
    Word group = static_cast<Word>(region.active_group);
    if (group == UINT32_MAX || !group_fits(group)) {
        group = 0;
        while (!group_fits(group)) ++group;
    }
    const auto low = region.first_masks[group] & first_mask;
    const auto selected = low ? first_set(low) : 32u + first_set(region.second_masks[group] & second_mask);
    auto* block = bytes(region.groups[group].bins[selected].next);
    const auto remainder = tag(block) - total;
    const auto next_bin = bin_for(remainder);
    if (!remainder || next_bin != selected) {
        unlink(*header, group, selected, block);
        if (remainder) insert(*header, group, next_bin, block);
    }
    if (remainder) write_tags(block, remainder, 0);
    auto* allocated = block + remainder;
    write_tags(allocated, total, 1);
    if (region.groups[group].allocation_count++ == 0 && header == crt_small_block_state_100836f8 && group == crt_small_deferred_group_100836f0)
        crt_small_block_state_100836f8 = nullptr;
    region.active_group = static_cast<int>(group);
    return allocated + 4;
}

namespace {

void defer_empty_group(SmallBlockRegion* header, Word group) {
    if (auto* old = crt_small_block_state_100836f8) {
        const auto old_group = crt_small_deferred_group_100836f0;
        VirtualFree(old->reservation + old_group * group_size, group_size, MEM_DECOMMIT);
        old->available_groups |= bit(old_group);
        old->region->second_masks[old_group] = 0;
        if (--old->region->bin_group_counts[last_bin] == 0) old->second_bins &= ~1u;
        if (old->available_groups == UINT32_MAX) {
            VirtualFree(old->reservation, 0, MEM_RELEASE);
            HeapFree(crt_heap_10083704, 0, old->region);
            auto* const end = crt_small_blocks_10083700 + crt_small_block_count_100836fc;
            std::memmove(old, old + 1, (end - (old + 1)) * sizeof(SmallBlockRegion));
            --crt_small_block_count_100836fc;
            if (header > old) --header;
            crt_small_block_cursor_100836f4 = crt_small_blocks_10083700;
        }
    }
    crt_small_block_state_100836f8 = header;
    crt_small_deferred_group_100836f0 = group;
}

} // namespace

// 10052BA8. The caller supplies a live allocation and holds lock 9.
void __cdecl crt_release_small_10052ba8(SmallBlockRegion* header, void* pointer) {
    const auto group = (heap_address(pointer) - heap_address(header->reservation)) / group_size;
    auto* block = bytes(pointer) - 4;
    auto size = tag(block) - 1;
    auto* next = block + size;
    const auto previous_size = tag(block - 4);
    const auto next_size = tag(next);
    if (!(next_size & 1u)) {
        unlink(*header, group, bin_for(next_size), next);
        size += next_size;
    }
    auto bin = bin_for(size);
    bool needs_insert = true;
    if (!(previous_size & 1u)) {
        block -= previous_size;
        size += previous_size;
        const auto previous_bin = bin_for(previous_size);
        bin = bin_for(size);
        needs_insert = previous_bin != bin;
        if (needs_insert) unlink(*header, group, previous_bin, block);
    }
    if (needs_insert) insert(*header, group, bin, block);
    write_tags(block, size, 0);
    if (--header->region->groups[group].allocation_count == 0) defer_empty_group(header, group);
}

// 10053388. Resize within the current page without moving its payload.
int __cdecl crt_resize_small_10053388(SmallBlockRegion* owner, void* pointer, Word requested) {
    auto& header = *owner;
    auto* block = bytes(pointer) - 4;
    const auto old_size = tag(block) - 1;
    const auto new_size = (requested + 23u) & ~15u;
    auto* next = block + old_size;
    const auto next_tag = tag(next);
    if (new_size == old_size) return true;
    if (new_size > old_size && ((next_tag & 1u) || old_size + next_tag < new_size))
        return false;

    const auto group = (heap_address(pointer) - heap_address(header.reservation)) / group_size;
    if (new_size < old_size) write_tags(block, new_size, 1);
    Word tail_size = old_size - new_size;
    if (!(next_tag & 1u)) {
        unlink(header, group, bin_for(next_tag), next);
        tail_size += next_tag;
    }
    if (tail_size) {
        auto* tail = block + new_size;
        insert(header, group, bin_for(tail_size), tail);
        write_tags(tail, tail_size, 0);
    }
    if (new_size > old_size) write_tags(block, new_size, 1);
    return true;
}


namespace {
constexpr std::uint32_t max_allocation = 0xffffffe0u;

// 10052B7D. Each region reserves one MiB; compare the unsigned address delta.
SmallBlockRegion* find_small_region(const void* memory) {
    const auto address = reinterpret_cast<std::uintptr_t>(memory);
    auto* region = crt_small_blocks_10083700;
    for (int i = 0; i < crt_small_block_count_100836fc; ++i, ++region) {
        if (address - reinterpret_cast<std::uintptr_t>(region->reservation) < region_size) return region;
    }
    return nullptr;
}

std::uint32_t aligned_allocation(std::uint32_t size) {
    return ((size ? size : 1u) + 15u) & ~15u;
}

std::uint32_t small_size_word(const void* memory) {
    return static_cast<const std::uint32_t*>(memory)[-1];
}

bool retry_allocation(std::uint32_t size) {
    const auto handler = crt_new_handler_100836a0;
    return handler && handler(size) != 0;
}

} // namespace

// 1004BD78 / 1004BD8A / 1004BDB6. Try the small heap before the Win32 heap.
void* __cdecl crt_allocate_1004bd78(std::uint32_t size) {
    const bool retry = crt_new_mode_1008369c != 0;
    if (size > max_allocation) return nullptr;
    do {
        if (size <= crt_small_threshold_1007fb84) {
            crt_lock_1004cefe(9);
            auto* const small = crt_allocate_small_10052ed3(size);
            crt_unlock_1004cf5f(9);
            if (small) return small;
        }
        if (auto* const memory = HeapAlloc(crt_heap_10083704, 0, aligned_allocation(size))) return memory;
    } while (retry && retry_allocation(size));
    return nullptr;
}

// 1004BE04. Only the small-block path frees under CRT lock 9.
void __cdecl crt_free_1004be04(void* memory) {
    if (!memory) return;
    crt_lock_1004cefe(9);
    if (auto* const region = find_small_region(memory)) {
        crt_release_small_10052ba8(region, memory);
        crt_unlock_1004cf5f(9);
        return;
    }
    crt_unlock_1004cf5f(9);
    HeapFree(crt_heap_10083704, 0, memory);
}

// 1004EF08. The native DWORD product wraps before size selection.
void* __cdecl crt_calloc_1004ef08(std::uint32_t count, std::uint32_t element) {
    const auto requested = count * element;
    const auto bytes = requested > max_allocation ? requested : aligned_allocation(requested);
    do {
        if (bytes <= max_allocation) {
            if (requested <= crt_small_threshold_1007fb84) {
                crt_lock_1004cefe(9);
                auto* const small = crt_allocate_small_10052ed3(requested);
                crt_unlock_1004cf5f(9);
                if (small) {
                    std::memset(small, 0, requested);
                    return small;
                }
            }
            if (auto* const memory = HeapAlloc(crt_heap_10083704, HEAP_ZERO_MEMORY, bytes)) return memory;
        }
    } while (crt_new_mode_1008369c && retry_allocation(bytes));
    return nullptr;
}

// 1004C7D4. Small blocks encode one busy bit and eight bytes of overhead.
std::uint32_t __cdecl crt_heap_size_1004c7d4(void* memory) {
    crt_lock_1004cefe(9);
    if (find_small_region(memory)) {
        const auto size = small_size_word(memory) - 9u;
        crt_unlock_1004cf5f(9);
        return size;
    }
    crt_unlock_1004cf5f(9);
    return HeapSize(crt_heap_10083704, 0, memory);
}

// 1004C819. Never move the old block or call the new handler.
void* __cdecl crt_expand_1004c819(void* memory, std::uint32_t size) {
    if (size > max_allocation) return nullptr;
    crt_lock_1004cefe(9);
    if (auto* const region = find_small_region(memory)) {
        const bool resized = size <= crt_small_threshold_1007fb84 &&
                             crt_resize_small_10053388(region, memory, size);
        crt_unlock_1004cf5f(9);
        return resized ? memory : nullptr;
    }
    crt_unlock_1004cf5f(9);
    return HeapReAlloc(crt_heap_10083704, HEAP_REALLOC_IN_PLACE_ONLY, memory,
                       aligned_allocation(size));
}

// 1004DA9F. An unsuccessful resize leaves the original allocation intact.
void* __cdecl crt_reallocate_1004da9f(void* memory, std::uint32_t size) {
    if (!memory) return crt_allocate_1004bd78(size);
    if (!size) {
        crt_free_1004be04(memory);
        return nullptr;
    }
    do {
        if (size > max_allocation) continue;
        crt_lock_1004cefe(9);
        if (auto* const region = find_small_region(memory)) {
            void* result = nullptr;
            const auto region_index = region - crt_small_blocks_10083700;
            if (size <= crt_small_threshold_1007fb84) {
                if (crt_resize_small_10053388(region, memory, size)) {
                    crt_unlock_1004cf5f(9);
                    return memory;
                }
                result = crt_allocate_small_10052ed3(size);
            }
            if (!result) {
                size = aligned_allocation(size);
                result = HeapAlloc(crt_heap_10083704, 0, size);
            }
            if (result) {
                const auto oldSize = small_size_word(memory) - 1u;
                std::memcpy(result, memory, oldSize < size ? oldSize : size);
                crt_release_small_10052ba8(crt_small_blocks_10083700 + region_index, memory);
            }
            crt_unlock_1004cf5f(9);
            if (result) return result;
        } else {
            crt_unlock_1004cf5f(9);
            size = aligned_allocation(size);
            if (auto* const result = HeapReAlloc(crt_heap_10083704, 0, memory, size)) return result;
        }
    } while (crt_new_mode_1008369c && retry_allocation(size));
    return nullptr;
}

// 1004D85C / 1004D8B0. Attach failure leaves rollback to the caller.
BOOL __cdecl crt_initialize_thread_storage_1004d85c() {
    for (int slot : {17, 13, 9, 1}) InitializeCriticalSection(crt_locks_1007ef14[slot]);
    crt_tls_index_1007eff0 = TlsAlloc();
    return crt_tls_index_1007eff0 != TLS_OUT_OF_INDEXES && allocate_thread_data() != nullptr;
}

void __cdecl crt_destroy_thread_storage_1004d8b0() {
    for (int slot = 0; slot != 48; ++slot) {
        if (auto* const lock = crt_locks_1007ef14[slot];
            lock && slot != 17 && slot != 13 && slot != 9 && slot != 1) {
            DeleteCriticalSection(lock);
            crt_free_1004be04(crt_locks_1007ef14[slot]);
        }
    }
    for (int slot : {9, 13, 17, 1}) DeleteCriticalSection(crt_locks_1007ef14[slot]);
    if (crt_tls_index_1007eff0 != TLS_OUT_OF_INDEXES) {
        TlsFree(crt_tls_index_1007eff0);
        crt_tls_index_1007eff0 = TLS_OUT_OF_INDEXES;
    }
}

// 1004D8E1 / 1004D948. A lookup must not change the Win32 last error.
CrtThreadData* __cdecl crt_get_thread_data_1004d8e1() {
    const auto error = GetLastError();
    auto* thread = static_cast<CrtThreadData*>(TlsGetValue(crt_tls_index_1007eff0));
    if (!thread) {
        thread = allocate_thread_data();
        if (!thread) crt_fatal_1004ad09(16);
    }
    SetLastError(error);
    return thread;
}

int* __cdecl crt_errno_1004ccf7() {
    return &crt_get_thread_data_1004d8e1()->errorNumber;
}

void __cdecl crt_release_thread_data_1004d948(void* data) {
    const auto slot = crt_tls_index_1007eff0;
    if (slot == TLS_OUT_OF_INDEXES) return;
    auto* thread = static_cast<CrtThreadData*>(data ? data : TlsGetValue(slot));
    if (thread) {
        for (auto* field : {&thread->errorBuffer, &thread->temporaryName, &thread->wideTemporaryName,
                            &thread->timeBuffer, &thread->wideTimeBuffer, &thread->conversionBuffer}) {
            if (*field) crt_free_1004be04(*field);
        }
        if (thread->exceptions != crt_exception_actions_1007f230) crt_free_1004be04(thread->exceptions);
        crt_free_1004be04(thread);
    }
    TlsSetValue(crt_tls_index_1007eff0, nullptr);
}

// 1004EF95 and 1004F0D3. Signal handlers are one-shot except for ignore.
int __cdecl crt_exception_filter_1004ef95(DWORD code, EXCEPTION_POINTERS* info) {
    auto& thread = *crt_get_thread_data_1004d8e1();
    auto* entry = thread.exceptions;
    const auto* end = entry + std::size(crt_exception_actions_1007f230);
    while (entry != end && entry->exception != code) ++entry;
    if (entry == end || !entry->handler) return ::UnhandledExceptionFilter(info);
    const auto handler = entry->handler;
    if (handler == 5) {
        entry->handler = 0;
        return EXCEPTION_EXECUTE_HANDLER;
    }
    if (handler == 1) return EXCEPTION_CONTINUE_EXECUTION;

    auto* previous = thread.exceptionInfo;
    thread.exceptionInfo = info;
    if (entry->signal == 8) {
        for (std::size_t i = 3; i < std::size(crt_exception_actions_1007f230); ++i)
            thread.exceptions[i].handler = 0;
        const auto reason = thread.floatCode;
        switch (entry->exception) {
        case EXCEPTION_FLT_DENORMAL_OPERAND: thread.floatCode = 0x82; break;
        case EXCEPTION_FLT_DIVIDE_BY_ZERO: thread.floatCode = 0x83; break;
        case EXCEPTION_FLT_INEXACT_RESULT: thread.floatCode = 0x86; break;
        case EXCEPTION_FLT_INVALID_OPERATION: thread.floatCode = 0x81; break;
        case EXCEPTION_FLT_OVERFLOW: thread.floatCode = 0x84; break;
        case EXCEPTION_FLT_STACK_CHECK: thread.floatCode = 0x8a; break;
        case EXCEPTION_FLT_UNDERFLOW: thread.floatCode = 0x85; break;
        }
        reinterpret_cast<void (__cdecl*)(int, int)>(handler)(8, thread.floatCode);
        thread.floatCode = reason;
    } else {
        entry->handler = 0;
        reinterpret_cast<void (__cdecl*)(int)>(handler)(entry->signal);
    }
    thread.exceptionInfo = previous;
    return EXCEPTION_CONTINUE_EXECUTION;
}

namespace {

// 100495E0 is a single RET, used by both initial hook cells.
void __cdecl thread_hook_empty_100495e0() {}

}

CrtCallback volatile crt_thread_begin_hook_1007e6cc = thread_hook_empty_100495e0;
CrtCallback volatile crt_thread_end_hook_1007e6d0 = thread_hook_empty_100495e0;

// 1004A365. The caller owns the Windows thread handle.
[[noreturn]] void __cdecl crt_end_thread_ex_1004a365(unsigned status) {
    if (const auto end = crt_thread_end_hook_1007e6d0) end();
    auto* const thread = crt_get_thread_data_1004d8e1();
    if (!thread) crt_fatal_1004ad09(16);
    crt_release_thread_data_1004d948(thread);
    ExitThread(status);
}

namespace {

DWORD WINAPI crt_thread_entry_1004a2c9(void* input) {
    auto* thread = static_cast<CrtThreadData*>(input);
    if (!TlsSetValue(crt_tls_index_1007eff0, thread)) crt_fatal_1004ad09(16);
    thread->threadId = GetCurrentThreadId();
    if (const auto begin = crt_thread_begin_hook_1007e6cc) begin();
    __try {
        crt_end_thread_ex_1004a365(thread->entry(thread->argument));
    } __except (crt_exception_filter_1004ef95(GetExceptionCode(), GetExceptionInformation())) {
        crt_quick_exit_1004c6e3(static_cast<int>(GetExceptionCode()));
    }
    return 0;
}

}

// 1004A25E. On success the thread owns its record, even if it has already exited.
std::uintptr_t __cdecl crt_begin_thread_ex_1004a25e(void* security, unsigned stackSize,
    CrtThreadEntry entry, void* argument, unsigned flags, unsigned* threadId) {
    auto* thread = static_cast<CrtThreadData*>(crt_calloc_1004ef08(1, sizeof(CrtThreadData)));
    DWORD error = 0;
    if (thread) {
        initialize_thread_defaults(*thread);
        thread->threadHandle = 0xffffffffu;
        thread->entry = entry;
        thread->argument = argument;
        const auto handle = CreateThread(static_cast<SECURITY_ATTRIBUTES*>(security), stackSize,
            crt_thread_entry_1004a2c9, thread, flags, reinterpret_cast<DWORD*>(threadId));
        if (handle) return reinterpret_cast<std::uintptr_t>(handle);
        error = GetLastError();
    }
    crt_free_1004be04(thread);
    if (error) map_descriptor_error(error);
    return 0;
}

// 10050EA1. Pick the wide or ANSI source once; the copy belongs to the CRT heap.
char* __cdecl crt_copy_environment_10050ea1() {
    wchar_t* wide = nullptr;
    char* ansi = nullptr;
    if (!crt_environment_mode_100835cc) {
        wide = GetEnvironmentStringsW();
        if (wide) crt_environment_mode_100835cc = 1;
        else if ((ansi = GetEnvironmentStrings())) crt_environment_mode_100835cc = 2;
        else return nullptr;
    }
    if (crt_environment_mode_100835cc == 1) {
        if (!wide && !(wide = GetEnvironmentStringsW())) return nullptr;
        const auto chars = environment_length(wide);
        const auto bytes = WideCharToMultiByte(CP_ACP, 0, wide, chars, nullptr, 0, nullptr, nullptr);
        auto* copy = bytes ? static_cast<char*>(crt_allocate_1004bd78(bytes)) : nullptr;
        if (copy && !WideCharToMultiByte(CP_ACP, 0, wide, chars, copy, bytes, nullptr, nullptr)) {
            crt_free_1004be04(copy);
            copy = nullptr;
        }
        FreeEnvironmentStringsW(wide);
        return copy;
    }
    if (crt_environment_mode_100835cc != 2 || (!ansi && !(ansi = GetEnvironmentStrings()))) return nullptr;
    const auto bytes = environment_length(ansi);
    auto* copy = static_cast<char*>(crt_allocate_1004bd78(bytes));
    if (copy) std::memcpy(copy, ansi, bytes);
    FreeEnvironmentStringsA(ansi);
    return copy;
}

namespace {

bool console_errors() {
    return crt_application_type_1008333c == 1 ||
        (!crt_application_type_1008333c && crt_error_mode_10083340 == 1);
}

// 10054D41. Resolve the user32 callbacks on the first display.
void show_runtime_message(const char* body) {
    using MessageBox = int (WINAPI*)(HWND, LPCSTR, LPCSTR, UINT);
    using ActiveWindow = HWND (WINAPI*)();
    using LastPopup = HWND (WINAPI*)(HWND);
    static MessageBox messageBox;
    static ActiveWindow activeWindow;
    static LastPopup lastPopup;
    if (!messageBox) {
        const auto user = LoadLibraryA("user32.dll");
        if (!user) return;
        messageBox = reinterpret_cast<MessageBox>(GetProcAddress(user, "MessageBoxA"));
        if (!messageBox) return;
        activeWindow = reinterpret_cast<ActiveWindow>(GetProcAddress(user, "GetActiveWindow"));
        lastPopup = reinterpret_cast<LastPopup>(GetProcAddress(user, "GetLastActivePopup"));
    }
    auto owner = activeWindow ? activeWindow() : nullptr;
    if (owner && lastPopup) owner = lastPopup(owner);
    messageBox(owner, body, "Microsoft Visual C++ Runtime Library", MB_ICONHAND | MB_TASKMODAL | MB_SETFOREGROUND);
}

// 10049426. Allocate the exit list before the other CRT callbacks.
void initialize_exit_list() {
    crt_exit_begin_10083a54 = static_cast<CrtCallback*>(crt_allocate_1004bd78(0x80));
    if (!crt_exit_begin_10083a54) crt_fatal_1004ad09(24);
    *crt_exit_begin_10083a54 = nullptr;
    crt_exit_end_10083a50 = crt_exit_begin_10083a54;
}

void capture_clock_1004beb1() {
    FILETIME time;
    GetSystemTimeAsFileTime(&time);
    auto& start = static_cast<volatile FILETIME&>(crt_start_time_10083388);
    start.dwLowDateTime = time.dwLowDateTime;
    start.dwHighDateTime = time.dwHighDateTime;
}

void initialize_code_page_1004cc68() {
    if (!crt_multibyte_ready_10083a4c) {
        crt_set_multibyte_page_1004c890(-3);
        crt_multibyte_ready_10083a4c = 1;
    }
}

void install_filter_10052a85() {
    crt_previous_filter_10083694 = SetUnhandledExceptionFilter(crt_unhandled_filter_10052a3f);
}

void restore_filter_10052a96() {
    SetUnhandledExceptionFilter(crt_previous_filter_10083694);
}

void close_console_100572cf() {
    const auto first = crt_console_first_10080228;
    if (first != -2 && first != -1) CloseHandle(reinterpret_cast<HANDLE>(first));
    const auto second = crt_console_second_10080224;
    if (second != -2 && second != -1) CloseHandle(reinterpret_cast<HANDLE>(second));
}

// 1004C7BA. Bounds exclude the cell at the end address.
void run_callbacks(CrtCallback volatile* first, CrtCallback volatile* end) {
    while (first != end) {
        if (const auto callback = *first++) callback();
    }
}

} // namespace

// 100510BD. Console mode writes only the message; GUI mode adds the program name.
void __cdecl crt_write_runtime_error_100510bd(int code) {
    for (const auto& error : legacy_crt::runtime_errors) {
        if (error.code != code) continue;
        if (console_errors()) {
            const auto size = static_cast<DWORD>(std::strlen(error.text));
            DWORD written;
            WriteFile(GetStdHandle(STD_ERROR_HANDLE), error.text, size, &written, nullptr);
        } else if (code != 252) {
            char path[MAX_PATH];
            if (!GetModuleFileNameA(nullptr, path, MAX_PATH)) std::strcpy(path, "<program name unknown>");
            const auto size = std::strlen(path);
            auto* shortPath = path;
            if (size >= 60) {
                shortPath += size - 59;
                std::memcpy(shortPath, "...", 3);
            }
            char body[160] = "Runtime Error!\n\nProgram: ";
            std::strcat(body, shortPath);
            std::strcat(body, "\n\n");
            std::strcat(body, error.text);
            show_runtime_message(body);
        }
        return;
    }
}

namespace {

int crt_first_float_action_1007f2a8 = 3;
int crt_float_action_count_1007f2ac = 7;
int crt_exception_action_count_1007f2b4 = 10;

// 100551CC. Use the first action with this signal number.
ExceptionAction* find_signal_action(int signal, ExceptionAction* action) {
    const auto* end = action + crt_exception_action_count_1007f2b4;
    while (action < end && action->signal != signal) ++action;
    return action < end ? action : nullptr;
}

} // namespace

// 1005504A. Read process handlers before taking lock 1.
int __cdecl crt_raise_signal_1005504a(int signal) {
    CrtThreadData* thread = nullptr;
    volatile std::uintptr_t* slot;
    switch (signal) {
    case 2: slot = &crt_interrupt_signal_100836c4; break;
    case 15: slot = &crt_terminate_signal_100836d0; break;
    case 21: slot = &crt_break_signal_100836c8; break;
    case 22: slot = &crt_abort_signal_100836cc; break;
    case 4: case 8: case 11: {
        thread = crt_get_thread_data_1004d8e1();
        slot = &find_signal_action(signal, thread->exceptions)->handler;
        break;
    }
    default: return -1;
    }

    const auto handler = *slot;
    if (!thread) crt_lock_1004cefe(1);
    if (handler <= 1) {
        if (!thread) crt_unlock_1004cf5f(1);
        if (!handler) crt_quick_exit_1004c6e3(3);
        return 0;
    }

    auto* previousInfo = thread ? thread->exceptionInfo : nullptr;
    if (thread) thread->exceptionInfo = nullptr;
    if (signal == 8) {
        const auto savedCode = thread->floatCode;
        thread->floatCode = 0x8c;
        const auto first = crt_first_float_action_1007f2a8;
        for (int i = first; i < crt_first_float_action_1007f2a8 + crt_float_action_count_1007f2ac; ++i)
            thread->exceptions[i].handler = 0;
        reinterpret_cast<void (__cdecl*)(int, int)>(handler)(signal, thread->floatCode);
        thread->floatCode = savedCode;
    } else {
        *slot = 0;
        if (!thread) crt_unlock_1004cf5f(1);
        reinterpret_cast<void (__cdecl*)(int)>(handler)(signal);
    }
    if (thread) thread->exceptionInfo = previousInfo;
    return 0;
}

// 1004D9E8 / 100539F0. Abort even if the terminate callback raises an exception.
void __cdecl crt_terminate_handler_1004d9e8() {
    if (crt_get_thread_data_1004d8e1()->terminateHandler) {
        __try {
            crt_get_thread_data_1004d8e1()->terminateHandler();
        } __except (EXCEPTION_EXECUTE_HANDLER) {}
    }
    crt_write_runtime_error_100510bd(10);
    crt_raise_signal_1005504a(22);
    crt_quick_exit_1004c6e3(3);
}

// 10052A3F. Only the native three-word C++ record goes to terminate.
LONG WINAPI crt_unhandled_filter_10052a3f(EXCEPTION_POINTERS* pointers) {
    const auto* record = pointers->ExceptionRecord;
    if (record->ExceptionCode == 0xe06d7363u && record->NumberParameters == 3 &&
        record->ExceptionInformation[0] == 0x19930520u) {
        crt_terminate_handler_1004d9e8();
        return EXCEPTION_CONTINUE_SEARCH;
    }
    auto& previous = static_cast<LPTOP_LEVEL_EXCEPTION_FILTER volatile&>(crt_previous_filter_10083694);
    const auto callback = previous;
#pragma warning(suppress : 4191 4996)
    if (!callback || IsBadCodePtr(reinterpret_cast<FARPROC>(callback))) return EXCEPTION_CONTINUE_SEARCH;
    return previous(pointers);
}

// 10049396. Grow by four callback cells and retain the old list on failure.
CrtCallback __cdecl crt_onexit_10049396(CrtCallback callback) {
    crt_lock_1004cefe(13);
    auto& begin = static_cast<CrtCallback* volatile&>(crt_exit_begin_10083a54);
    auto& end = static_cast<CrtCallback* volatile&>(crt_exit_end_10083a50);
    const auto used = [&] { return reinterpret_cast<std::uintptr_t>(end) -
                                    reinterpret_cast<std::uintptr_t>(begin); };
    if (crt_heap_size_1004c7d4(begin) < used() + sizeof(CrtCallback)) {
        const auto bytes = crt_heap_size_1004c7d4(begin);
        auto* const expanded = static_cast<CrtCallback*>(crt_reallocate_1004da9f(begin, bytes + 16u));
        if (!expanded) {
            crt_unlock_1004cf5f(13);
            return nullptr;
        }
        const auto entries = used() / sizeof(CrtCallback);
        begin = expanded;
        end = expanded + entries;
    }
    *end = callback;
    end = end + 1;
    crt_unlock_1004cf5f(13);
    return callback;
}

// 10049414. A null callback consumes a slot but reports failure.
int __cdecl crt_atexit_10049414(CrtCallback callback) {
    return crt_onexit_10049396(callback) ? 0 : -1;
}

namespace {

constexpr int descriptors_per_block = 32;
constexpr int descriptor_limit = 64 * descriptors_per_block;
constexpr auto descriptor_block_size = descriptors_per_block * sizeof(CrtDescriptor);
static_assert(descriptor_block_size == 0x480);

constexpr BYTE descriptor_open = 0x01, descriptor_eof = 0x02, descriptor_pipe = 0x08,
               descriptor_append = 0x20, descriptor_device = 0x40, descriptor_text = 0x80;
constexpr BYTE descriptor_first_lf = 0x04, descriptor_no_inherit = 0x10;

#pragma pack(push, 1)
struct InheritedHandle {
    HANDLE value;
};
#pragma pack(pop)
static_assert(sizeof(InheritedHandle) == 4 && alignof(InheritedHandle) == 1);
static_assert(offsetof(STARTUPINFOA, cbReserved2) == 0x32 && offsetof(STARTUPINFOA, lpReserved2) == 0x34);

void initialize_descriptor_block(CrtDescriptor* volatile& block) {
    auto* row = static_cast<volatile CrtDescriptor*>(block);
    for (; row < block + descriptors_per_block; ++row) {
        row->flags = 0;
        row->handle = INVALID_HANDLE_VALUE;
        row->lockInitialized = 0;
        row->pipeLookahead = '\n';
    }
}

void set_descriptor_error(int error, DWORD dosError) {
    auto& thread = *crt_get_thread_data_1004d8e1();
    thread.errorNumber = error;
    thread.dosError = dosError;
}

// 1004CC84. The first matching row at 1007ECF8 wins.
void map_descriptor_error(DWORD error) {
    struct Entry { DWORD win32; int crt; };
    static constexpr Entry errors[]{
        {1,22}, {2,2}, {3,2}, {4,24}, {5,13}, {6,9}, {7,12}, {8,12}, {9,12},
        {10,7}, {11,8}, {12,22}, {13,22}, {15,2}, {16,13}, {17,18}, {18,2},
        {33,13}, {53,2}, {65,13}, {67,2}, {80,17}, {82,13}, {83,13}, {87,22},
        {89,11}, {108,13}, {109,32}, {112,28}, {114,9}, {6,22}, {128,10},
        {129,10}, {130,9}, {131,22}, {132,13}, {145,41}, {158,13}, {161,2},
        {164,11}, {167,13}, {183,17}, {206,2}, {215,11}, {1816,12},
    };
    for (const auto& entry : errors) {
        if (entry.win32 == error) {
            set_descriptor_error(entry.crt, error);
            return;
        }
    }
    set_descriptor_error(error >= 19 && error <= 36 ? 13 : error >= 188 && error <= 202 ? 8 : 22, error);
}

CrtDescriptor& descriptor_row(unsigned index) {
    return crt_descriptor_blocks_10083720[index / descriptors_per_block][index % descriptors_per_block];
}

bool is_descriptor_open(unsigned index) {
    return index < static_cast<unsigned>(crt_descriptor_count_10083820) &&
           (static_cast<const volatile CrtDescriptor&>(descriptor_row(index)).flags & descriptor_open);
}

// 1005434B / 100543AA. Make the row lock under the shared lock table.
void lock_descriptor(unsigned index) {
    auto& row = descriptor_row(index);
    if (!static_cast<volatile LONG&>(row.lockInitialized)) {
        crt_lock_1004cefe(17);
        if (!row.lockInitialized) {
            InitializeCriticalSection(&row.lock);
            ++row.lockInitialized;
        }
        crt_unlock_1004cf5f(17);
    }
    EnterCriticalSection(&descriptor_row(index).lock);
}

// 100540EB returns the next free descriptor with its row locked.
int reserve_descriptor_100540eb() {
    constexpr int descriptor_table_lock = 18;
    crt_lock_1004cefe(descriptor_table_lock);
    int result = -1;
    for (unsigned block = 0; block < std::size(crt_descriptor_blocks_10083720); ++block) {
        auto& rows = crt_descriptor_blocks_10083720[block];
        if (!rows) {
            auto* const storage = static_cast<CrtDescriptor*>(crt_allocate_1004bd78(descriptor_block_size));
            if (!storage) break;
            crt_descriptor_count_10083820 += descriptors_per_block;
            rows = storage;
            initialize_descriptor_block(rows);
            result = block * descriptors_per_block;
            lock_descriptor(result);
            break;
        }
        for (unsigned row = 0; row != descriptors_per_block; ++row) {
            const auto index = block * descriptors_per_block + row;
            auto& flags = static_cast<volatile BYTE&>(descriptor_row(index).flags);
            if (flags & descriptor_open) continue;
            lock_descriptor(index);
            if (flags & descriptor_open) {
                LeaveCriticalSection(&descriptor_row(index).lock);
                continue;
            }
            descriptor_row(index).handle = INVALID_HANDLE_VALUE;
            result = index;
            break;
        }
        if (result != -1) break;
    }
    crt_unlock_1004cf5f(descriptor_table_lock);
    return result;
}

// 1005420E updates the Win32 standard handle for a console CRT row.
int attach_descriptor_1005420e(unsigned index, HANDLE handle) {
    if (index >= static_cast<unsigned>(crt_descriptor_count_10083820) ||
        descriptor_row(index).handle != INVALID_HANDLE_VALUE) {
        set_descriptor_error(9, 0);
        return -1;
    }
    if (crt_error_mode_10083340 == 1 && index < 3) SetStdHandle(STD_INPUT_HANDLE - index, handle);
    descriptor_row(index).handle = handle;
    return 0;
}

// 10054309.
HANDLE get_descriptor_handle(unsigned index) {
    if (is_descriptor_open(index)) return descriptor_row(index).handle;
    set_descriptor_error(9, 0);
    return INVALID_HANDLE_VALUE;
}

// 1005428A.
void detach_descriptor(unsigned index) {
    if (!is_descriptor_open(index) || descriptor_row(index).handle == INVALID_HANDLE_VALUE) {
        set_descriptor_error(9, 0);
        return;
    }
    if (crt_error_mode_10083340 == 1 && index < 3) SetStdHandle(STD_INPUT_HANDLE - index, nullptr);
    descriptor_row(index).handle = INVALID_HANDLE_VALUE;
}

// 100529CC. A successful seek clears the Ctrl-Z marker.
LONG seek_descriptor_locked_100529cc(unsigned index, LONG offset, DWORD origin) {
    const auto handle = get_descriptor_handle(index);
    if (handle == INVALID_HANDLE_VALUE) {
        crt_get_thread_data_1004d8e1()->errorNumber = 9;
        return -1;
    }
    const auto position = SetFilePointer(handle, offset, nullptr, origin);
    if (position == INVALID_SET_FILE_POINTER) {
        if (const auto error = GetLastError()) {
            map_descriptor_error(error);
            return -1;
        }
    }
    descriptor_row(index).flags &= ~descriptor_eof;
    return static_cast<LONG>(position);
}

// 100521CC reads text in place. A pipe can hold one byte from the previous read.
int read_descriptor_locked_100521cc(unsigned index, char* buffer, DWORD size) {
    if (!size) return 0;
    auto& row = descriptor_row(index);
    if (row.flags & descriptor_eof) return 0;
    constexpr BYTE pipe_or_device = descriptor_pipe | descriptor_device;
    DWORD prefix = 0;
    if ((row.flags & pipe_or_device) && row.pipeLookahead != '\n') {
        *buffer = static_cast<char>(row.pipeLookahead);
        row.pipeLookahead = '\n';
        --size;
        prefix = 1;
    }

    DWORD received;
    if (!ReadFile(row.handle, buffer + prefix, size, &received, nullptr)) {
        const auto error = GetLastError();
        if (error == ERROR_BROKEN_PIPE) return 0;
        if (error == ERROR_ACCESS_DENIED) set_descriptor_error(9, error);
        else map_descriptor_error(error);
        return -1;
    }
    if (!(row.flags & descriptor_text)) return static_cast<int>(prefix + received);
    if (received && *buffer == '\n') row.flags |= descriptor_first_lf;
    else row.flags &= ~descriptor_first_lf;

    const auto* const end = buffer + prefix + received;
    auto* output = buffer;
    for (const auto* input = buffer; input != end;) {
        const char byte = *input++;
        if (byte == '\x1a') {
            if (!(row.flags & descriptor_device)) row.flags |= descriptor_eof;
            break;
        }
        if (byte != '\r') {
            *output++ = byte;
        } else if (input != end) {
            if (*input == '\n') {
                ++input;
                *output++ = '\n';
            } else {
                *output++ = '\r';
            }
        } else {
            char next;
            if ((!ReadFile(row.handle, &next, 1, &received, nullptr) && GetLastError()) || !received) {
                *output++ = '\r';
            } else if (row.flags & pipe_or_device) {
                *output++ = next == '\n' ? '\n' : '\r';
                if (next != '\n') row.pipeLookahead = static_cast<BYTE>(next);
            } else if (output == buffer && next == '\n') {
                *output++ = '\n';
            } else {
                seek_descriptor_locked_100529cc(index, -1, FILE_CURRENT);
                if (next != '\n') *output++ = '\r';
            }
        }
    }
    return static_cast<int>(output - buffer);
}

// 1005144F. Text writes count inserted CR bytes even in the last partial batch.
int write_descriptor_locked(unsigned index, const void* data, unsigned size) {
    if (!size) return 0;
    auto& row = descriptor_row(index);
    if (row.flags & descriptor_append) seek_descriptor_locked_100529cc(index, 0, FILE_END);

    const auto* input = static_cast<const char*>(data);
    DWORD total = 0, inserted = 0, error = 0;
    if (row.flags & descriptor_text) {
        const auto* cursor = input;
        const auto* end = input + size;
        char translated[0x401];
        do {
            auto* out = translated;
            do {
                const auto byte = *cursor++;
                if (byte == '\n') {
                    *out++ = '\r';
                    ++inserted;
                }
                *out++ = byte;
            } while (cursor != end && out - translated < 0x400);
            const auto count = static_cast<DWORD>(out - translated);
            DWORD written;
            if (!WriteFile(row.handle, translated, count, &written, nullptr)) {
                error = GetLastError();
                break;
            }
            total += written;
            if (written < count) break;
        } while (cursor != end);
    } else if (!WriteFile(row.handle, data, size, &total, nullptr)) {
        error = GetLastError();
        total = 0;
    }

    if (total) return static_cast<int>(total - inserted);
    if (error == ERROR_ACCESS_DENIED) set_descriptor_error(9, error);
    else if (error) map_descriptor_error(error);
    else if ((row.flags & descriptor_device) && *input == '\x1a') return 0;
    else set_descriptor_error(28, 0);
    return -1;
}

// 1004E148. Do not close a handle still used by stdout or stderr.
int close_descriptor_locked(unsigned index) {
    DWORD error = 0;
    if (get_descriptor_handle(index) != INVALID_HANDLE_VALUE) {
        bool shared = false;
        if (index == 1 || index == 2) {
            const auto stderrHandle = get_descriptor_handle(2);
            shared = get_descriptor_handle(1) == stderrHandle;
        }
        if (!shared && !CloseHandle(get_descriptor_handle(index))) error = GetLastError();
    }
    detach_descriptor(index);
    descriptor_row(index).flags = 0;
    if (!error) return 0;
    map_descriptor_error(error);
    return -1;
}

// 10055B0E restores the file position even when a resize fails.
int resize_descriptor_locked_10055b0e(unsigned index, LONG length) {
    const auto saved = seek_descriptor_locked_100529cc(index, 0, FILE_CURRENT);
    if (saved == -1) return -1;
    const auto end = seek_descriptor_locked_100529cc(index, 0, FILE_END);
    if (end == -1) return -1;
    auto remaining = static_cast<LONG>(static_cast<DWORD>(length) - static_cast<DWORD>(end));
    int result = 0;
    if (remaining > 0) {
        char zeroes[0x1000]{};
        auto& flags = descriptor_row(index).flags;
        const auto text = flags & descriptor_text;
        flags &= ~descriptor_text;
        do {
            const auto count = remaining < static_cast<LONG>(sizeof zeroes) ? remaining : sizeof zeroes;
            const auto written = write_descriptor_locked(index, zeroes, count);
            if (written == -1) {
                auto* const data = crt_get_thread_data_1004d8e1();
                if (data->dosError == ERROR_ACCESS_DENIED) data->errorNumber = 13;
                result = -1;
                break;
            }
            remaining -= written;
        } while (remaining > 0);
        flags = static_cast<BYTE>((flags & ~descriptor_text) | text);
    } else if (remaining < 0) {
        seek_descriptor_locked_100529cc(index, length, FILE_BEGIN);
        if (!SetEndOfFile(get_descriptor_handle(index))) {
            crt_get_thread_data_1004d8e1()->errorNumber = 13;
            crt_get_thread_data_1004d8e1()->dosError = GetLastError();
            result = -1;
        }
    }
    seek_descriptor_locked_100529cc(index, saved, FILE_BEGIN);
    return result;
}

// 100545DC maps CRT open flags to Win32 and removes a trailing text EOF marker.
int open_shared_descriptor_100545dc(const char* path, int flags, int sharing, int permission) {
    SECURITY_ATTRIBUTES security{sizeof security, nullptr, !(flags & _O_NOINHERIT)};
    BYTE descriptor = security.bInheritHandle ? 0 : descriptor_no_inherit;
    if (!(flags & _O_BINARY) && ((flags & _O_TEXT) || crt_default_file_mode_100836d8 != _O_BINARY)) {
        descriptor |= descriptor_text;
    }

    const auto invalid = [] {
        set_descriptor_error(22, 0);
        return -1;
    };
    DWORD access;
    switch (flags & 3) {
    case _O_RDONLY: access = GENERIC_READ; break;
    case _O_WRONLY: access = GENERIC_WRITE; break;
    case _O_RDWR: access = GENERIC_READ | GENERIC_WRITE; break;
    default: return invalid();
    }
    DWORD share;
    switch (sharing) {
    case _SH_DENYRW: share = 0; break;
    case _SH_DENYWR: share = FILE_SHARE_READ; break;
    case _SH_DENYRD: share = FILE_SHARE_WRITE; break;
    case _SH_DENYNO: share = FILE_SHARE_READ | FILE_SHARE_WRITE; break;
    default: return invalid();
    }
    DWORD creation;
    switch (flags & (_O_CREAT | _O_TRUNC | _O_EXCL)) {
    case 0:
    case _O_EXCL: creation = OPEN_EXISTING; break;
    case _O_CREAT: creation = OPEN_ALWAYS; break;
    case _O_TRUNC:
    case _O_TRUNC | _O_EXCL: creation = TRUNCATE_EXISTING; break;
    case _O_CREAT | _O_TRUNC: creation = CREATE_ALWAYS; break;
    default: creation = CREATE_NEW; break;
    }
    DWORD attrs = FILE_ATTRIBUTE_NORMAL;
    if ((flags & _O_CREAT) && !(permission & ~crt_file_creation_mask_10083390 & _S_IWRITE)) {
        attrs = FILE_ATTRIBUTE_READONLY;
    }
    if (flags & _O_TEMPORARY) {
        attrs |= FILE_FLAG_DELETE_ON_CLOSE;
        access |= DELETE;
    }
    if (flags & _O_SHORT_LIVED) attrs |= FILE_ATTRIBUTE_TEMPORARY;
    if (flags & _O_SEQUENTIAL) attrs |= FILE_FLAG_SEQUENTIAL_SCAN;
    else if (flags & _O_RANDOM) attrs |= FILE_FLAG_RANDOM_ACCESS;

    const auto index = reserve_descriptor_100540eb();
    if (index == -1) {
        set_descriptor_error(24, 0);
        return -1;
    }
    const auto file = CreateFileA(path, access, share, &security, creation, attrs, nullptr);
    int result = -1;
    if (file == INVALID_HANDLE_VALUE) {
        map_descriptor_error(GetLastError());
    } else {
        const auto type = GetFileType(file);
        if (type == FILE_TYPE_UNKNOWN) {
            CloseHandle(file);
            map_descriptor_error(GetLastError());
        } else {
            if (type == FILE_TYPE_CHAR) descriptor |= descriptor_device;
            else if (type == FILE_TYPE_PIPE) descriptor |= descriptor_pipe;
            attach_descriptor_1005420e(index, file);
            auto& row = descriptor_row(index);
            row.flags = descriptor | descriptor_open;
            result = index;
            if (!(descriptor & (descriptor_pipe | descriptor_device))) {
                if ((descriptor & descriptor_text) && (flags & _O_RDWR)) {
                    const auto last = seek_descriptor_locked_100529cc(index, -1, FILE_END);
                    if (last == -1) {
                        if (crt_get_thread_data_1004d8e1()->dosError != ERROR_NEGATIVE_SEEK) result = -1;
                    } else {
                        char byte = 0;
                        if (read_descriptor_locked_100521cc(index, &byte, 1) == 0 && byte == '\x1a' &&
                            resize_descriptor_locked_10055b0e(index, last) == -1) {
                            result = -1;
                        } else if (seek_descriptor_locked_100529cc(index, 0, FILE_BEGIN) == -1) {
                            result = -1;
                        }
                    }
                }
                if (result == -1) crt_close_descriptor_1004e0eb(index);
                else if (flags & _O_APPEND) row.flags |= descriptor_append;
            }
        }
    }
    LeaveCriticalSection(&descriptor_row(index).lock);
    return result;
}

constexpr int static_stream_count = 20;
constexpr int standard_stream_count = 3;
constexpr int stream_table_lock = 2, first_stream_lock = 28;
constexpr int stream_read = 0x01, stream_write = 0x02, stream_owned_buffer = 0x08,
              stream_error = 0x20, stream_string = 0x40, stream_update = 0x80,
              stream_user_buffer = 0x100, stream_set_buffer = 0x400, stream_commit = 0x4000;
constexpr int stream_active = stream_read | stream_write | stream_update;
constexpr int stream_unbuffered = 0x04, stream_eof = 0x10, stream_temporary_buffer = 0x1000;
constexpr int stream_buffered = stream_owned_buffer | stream_user_buffer;
constexpr int stream_buffer_mask = stream_unbuffered | stream_buffered;
constexpr int output_buffer_size = 0x1000;
char* crt_standard_buffer_cache_10083438[2];

struct DynamicCrtStream {
    CrtStream stream;
    CRITICAL_SECTION lock;
};
static_assert(sizeof(DynamicCrtStream) == 0x38 && offsetof(DynamicCrtStream, lock) == 0x20);

CRITICAL_SECTION* dynamic_stream_lock(CrtStream* stream) {
    return &reinterpret_cast<DynamicCrtStream*>(stream)->lock;
}

void lock_stream(int index, CrtStream* stream) {
    if (index < static_stream_count) crt_lock_1004cefe(first_stream_lock + index);
    else EnterCriticalSection(dynamic_stream_lock(stream));
}

void unlock_stream(int index, CrtStream* stream) {
    if (index < static_stream_count) crt_unlock_1004cf5f(first_stream_lock + index);
    else LeaveCriticalSection(dynamic_stream_lock(stream));
}

int stream_lock_index(const CrtStream* stream) {
    const auto offset = reinterpret_cast<std::uintptr_t>(stream) -
                        reinterpret_cast<std::uintptr_t>(crt_static_streams_1007e978);
    constexpr auto last = sizeof(CrtStream) * (static_stream_count - 1);
    return offset <= last ? static_cast<int>(offset / sizeof(CrtStream)) : static_stream_count;
}

// 1004E224. Reset the buffer even if the write fails.
int flush_stream_buffer(CrtStream& stream) {
    int result = 0;
    if ((stream.flags & (stream_read | stream_write)) == stream_write &&
        (stream.flags & (stream_owned_buffer | stream_user_buffer))) {
        const auto size = static_cast<int>(reinterpret_cast<std::uintptr_t>(stream.cursor) -
                                           reinterpret_cast<std::uintptr_t>(stream.buffer));
        if (size > 0) {
            if (crt_write_descriptor_100513ea(stream.descriptor, stream.buffer, size) != size) {
                stream.flags |= stream_error;
                result = -1;
            } else if (stream.flags & stream_update) {
                stream.flags &= ~stream_write;
            }
        }
    }
    stream.count = 0;
    stream.cursor = stream.buffer;
    return result;
}

int standard_output_slot(const CrtStream& stream) {
    if (&stream == &crt_static_streams_1007e978[1]) return 0;
    if (&stream == &crt_static_streams_1007e978[2]) return 1;
    return -1;
}

// 1005445F tests the device bit without testing the open bit or taking a lock.
bool descriptor_is_device_1005445f(unsigned descriptor) {
    return descriptor < static_cast<unsigned>(crt_descriptor_count_10083820) &&
           (static_cast<const volatile CrtDescriptor&>(descriptor_row(descriptor)).flags & descriptor_device);
}

// 1004E32D. Only the two standard output rows can borrow a cached buffer.
bool begin_temporary_buffer_1004e32d(CrtStream& stream) {
    if (!descriptor_is_device_1005445f(stream.descriptor)) return false;
    const int slot = standard_output_slot(stream);
    if (slot < 0) return false;
    ++crt_stream_open_count_10083384;
    if (stream.flags & stream_buffer_mask) return false;

    auto& cached = crt_standard_buffer_cache_10083438[slot];
    if (!cached) cached = static_cast<char*>(crt_allocate_1004bd78(output_buffer_size));
    if (cached) {
        stream.size = output_buffer_size;
        stream.buffer = stream.cursor = cached;
        stream.count = output_buffer_size;
    } else {
        stream.buffer = stream.cursor = reinterpret_cast<char*>(&stream.singleByte);
        stream.size = stream.count = 2;
    }
    stream.flags |= stream_temporary_buffer | stream_user_buffer | stream_write;
    return true;
}

// 1004E3BA. The format count is not replaced by a final flush failure.
void end_temporary_buffer_1004e3ba(bool temporary, CrtStream& stream) {
    if (!temporary || !(stream.flags & stream_temporary_buffer)) return;
    flush_stream_buffer(stream);
    stream.flags &= ~(stream_temporary_buffer | stream_user_buffer);
    stream.size = 0;
    stream.cursor = nullptr;
    stream.buffer = nullptr;
}

// 10054DCA. On allocation failure the row owns no heap buffer.
void allocate_stream_buffer_10054dca(CrtStream& stream) {
    ++crt_stream_open_count_10083384;
    stream.buffer = static_cast<char*>(crt_allocate_1004bd78(output_buffer_size));
    if (stream.buffer) {
        stream.flags |= stream_owned_buffer;
        stream.size = output_buffer_size;
    } else {
        stream.flags |= stream_unbuffered;
        stream.buffer = reinterpret_cast<char*>(&stream.singleByte);
        stream.size = 2;
    }
    stream.count = 0;
    stream.cursor = stream.buffer;
}

// 10052967. The descriptor wrapper owns the row lock, not the stream lock.
LONG seek_descriptor_10052967(unsigned descriptor, LONG offset, DWORD origin) {
    if (!is_descriptor_open(descriptor)) {
        set_descriptor_error(9, 0);
        return -1;
    }
    lock_descriptor(descriptor);
    const auto position = seek_descriptor_locked_100529cc(descriptor, offset, origin);
    LeaveCriticalSection(&descriptor_row(descriptor).lock);
    return position;
}

// 100512D2. Reserve space for the next byte before writing the old buffer.
int flush_character_100512d2(char byte, CrtStream& stream) {
    const int descriptor = stream.descriptor;
    const auto fail = [&stream] { stream.flags |= stream_error; return -1; };
    if (!(stream.flags & (stream_write | stream_update)) || (stream.flags & stream_string)) return fail();
    if (stream.flags & stream_read) {
        stream.count = 0;
        if (!(stream.flags & stream_eof)) return fail();
        stream.cursor = stream.buffer;
        stream.flags &= ~stream_read;
    }
    stream.count = 0;
    stream.flags = (stream.flags & ~stream_eof) | stream_write;
    if (!(stream.flags & stream_buffer_mask) &&
        (standard_output_slot(stream) < 0 || !descriptor_is_device_1005445f(descriptor))) {
        allocate_stream_buffer_10054dca(stream);
    }

    int expected = 1;
    int written;
    if (stream.flags & stream_buffered) {
        auto* const buffer = stream.buffer;
        expected = static_cast<int>(reinterpret_cast<std::uintptr_t>(stream.cursor) -
                                    reinterpret_cast<std::uintptr_t>(buffer));
        stream.cursor = buffer + 1;
        stream.count = static_cast<int>(static_cast<unsigned>(stream.size) - 1u);
        written = 0;
        if (expected > 0) {
            written = crt_write_descriptor_100513ea(descriptor, buffer, expected);
        } else if (descriptor != -1 &&
                   (static_cast<const volatile CrtDescriptor&>(descriptor_row(descriptor)).flags & descriptor_append)) {
            // The row at 1007FA38 supplies zero flags for descriptor -1.
            seek_descriptor_10052967(descriptor, 0, FILE_END);
        }
        *stream.buffer = byte;
    } else {
        written = crt_write_descriptor_100513ea(descriptor, &byte, 1);
    }
    return written == expected ? static_cast<unsigned char>(byte) : fail();
}

// 1004E1F6. Commit only after flushing the buffer.
int flush_stream(CrtStream& stream) {
    if (flush_stream_buffer(stream) != 0) return -1;
    if ((stream.flags & stream_commit) && crt_commit_descriptor_100543cc(stream.descriptor) != 0) return -1;
    return 0;
}

// 1004E289. Mode 1 counts success. Mode 0 only flushes output.
int flush_streams(int mode) {
    int result = 0;
    crt_lock_1004cefe(stream_table_lock);
    for (int i = 0; i < crt_stream_count_10084a60; ++i) {
        auto* stream = crt_stream_table_10083a58[i];
        if (!stream || !(stream->flags & stream_active)) continue;
        lock_stream(i, stream);
        stream = crt_stream_table_10083a58[i];
        if (stream->flags & stream_active) {
            if (mode == 1) {
                if (flush_stream(*stream) != -1) ++result;
            } else if (mode == 0 && (stream->flags & stream_write)) {
                if (flush_stream(*stream) == -1) result = -1;
            }
        }
        unlock_stream(i, crt_stream_table_10083a58[i]);
    }
    crt_unlock_1004cf5f(stream_table_lock);
    return result;
}

// 1004967F. Closing flushes the buffer without a commit.
int close_stream(CrtStream& stream) {
    if (stream.flags & stream_string) {
        stream.flags = 0;
        return -1;
    }
    const int index = stream_lock_index(&stream);
    lock_stream(index, &stream);
    int result = -1;
    if (stream.flags & stream_active) {
        result = flush_stream_buffer(stream);
        if ((stream.flags & stream_active) && (stream.flags & stream_owned_buffer)) {
            crt_free_1004be04(stream.buffer);
            stream.flags &= ~(stream_owned_buffer | stream_set_buffer);
            stream.cursor = nullptr;
            stream.buffer = nullptr;
            stream.count = 0;
        }
        if (crt_close_descriptor_1004e0eb(stream.descriptor) < 0) {
            result = -1;
        } else if (stream.temporaryName) {
            crt_free_1004be04(stream.temporaryName);
            stream.temporaryName = nullptr;
        }
    }
    stream.flags = 0;
    unlock_stream(index, &stream);
    return result;
}

// 10052AA3. Keep the standard streams and release every dynamic row.
int close_nonstandard_streams() {
    int closed = 0;
    crt_lock_1004cefe(stream_table_lock);
    for (int i = standard_stream_count; i < crt_stream_count_10084a60; ++i) {
        auto* stream = crt_stream_table_10083a58[i];
        if (!stream) continue;
        if ((stream->flags & stream_active) && close_stream(*stream) != -1) ++closed;
        if (i >= static_stream_count) {
            DeleteCriticalSection(dynamic_stream_lock(crt_stream_table_10083a58[i]));
            crt_free_1004be04(crt_stream_table_10083a58[i]);
            crt_stream_table_10083a58[i] = nullptr;
        }
    }
    crt_unlock_1004cf5f(stream_table_lock);
    return closed;
}

} // namespace

int __cdecl crt_unlink_1004b5d6(const char* path) {
    if (DeleteFileA(path)) return 0;
    const auto error = GetLastError();
    if (!error) return 0;
    map_descriptor_error(error);
    return -1;
}

int __cdecl crt_close_stream_1004967f(CrtStream* stream) {
    return close_stream(*stream);
}

// 1004ED5E. Return an unused stream with its row lock held.
CrtStream* __cdecl crt_allocate_stream_1004ed5e() {
    crt_lock_1004cefe(stream_table_lock);
    CrtStream* result = nullptr;
    for (int i = 0; i < crt_stream_count_10084a60; ++i) {
        auto* stream = crt_stream_table_10083a58[i];
        if (!stream) {
            auto* row = static_cast<DynamicCrtStream*>(crt_allocate_1004bd78(sizeof(DynamicCrtStream)));
            if (!row) break;
            stream = &row->stream;
            crt_stream_table_10083a58[i] = stream;
            InitializeCriticalSection(&row->lock);
            EnterCriticalSection(&row->lock);
        } else {
            const auto& flags = static_cast<const volatile CrtStream&>(*stream).flags;
            if (flags & stream_active) continue;
            lock_stream(i, stream);
            if (flags & stream_active) {
                unlock_stream(i, stream);
                continue;
            }
        }
        stream->descriptor = -1;
        stream->count = 0;
        stream->flags = 0;
        stream->buffer = nullptr;
        stream->cursor = nullptr;
        stream->temporaryName = nullptr;
        result = stream;
        break;
    }
    crt_unlock_1004cf5f(stream_table_lock);
    return result;
}

namespace {
// 1004EBEE stops at the first duplicate or unknown mode character.
CrtStream* open_stream_locked_1004ebee(const char* path, const char* mode, int sharing, CrtStream* stream) {
    int stream_flags = crt_stream_default_flags_100836a8;
    int flags;
    switch (*mode++) {
    case 'r': flags = _O_RDONLY; stream_flags |= stream_read; break;
    case 'w': flags = _O_WRONLY | _O_CREAT | _O_TRUNC; stream_flags |= stream_write; break;
    case 'a': flags = _O_WRONLY | _O_CREAT | _O_APPEND; stream_flags |= stream_write; break;
    default: return nullptr;
    }
    bool commit = false;
    bool hint = false;
    for (bool parsing = true;;) {
        const char modifier = *static_cast<const volatile char*>(mode++);
        if (!modifier || !parsing) break;
        switch (modifier) {
        case '+':
            if (flags & _O_RDWR) { parsing = false; break; }
            flags = (flags & ~_O_WRONLY) | _O_RDWR;
            stream_flags = (stream_flags & ~(stream_read | stream_write)) | stream_update;
            break;
        case 'b':
        case 't':
            if (flags & (_O_BINARY | _O_TEXT)) { parsing = false; break; }
            flags |= modifier == 'b' ? _O_BINARY : _O_TEXT;
            break;
        case 'c':
        case 'n':
            if (commit) { parsing = false; break; }
            commit = true;
            if (modifier == 'c') stream_flags |= stream_commit;
            else stream_flags &= ~stream_commit;
            break;
        case 'S':
        case 'R':
            if (hint) { parsing = false; break; }
            hint = true;
            flags |= modifier == 'S' ? _O_SEQUENTIAL : _O_RANDOM;
            break;
        case 'T':
            if (flags & _O_SHORT_LIVED) { parsing = false; break; }
            flags |= _O_SHORT_LIVED;
            break;
        case 'D':
            if (flags & _O_TEMPORARY) { parsing = false; break; }
            flags |= _O_TEMPORARY;
            break;
        default:
            parsing = false;
            break;
        }
    }
    const auto descriptor = open_shared_descriptor_100545dc(path, flags, sharing, 0x1a4);
    if (descriptor < 0) return nullptr;
    ++crt_stream_open_count_10083384;
    stream->flags = stream_flags;
    stream->count = 0;
    stream->cursor = nullptr;
    stream->buffer = nullptr;
    stream->temporaryName = nullptr;
    stream->descriptor = descriptor;
    return stream;
}
} // namespace

// 10049769 and 10049738 open a private stream without denying reads or writes.
CrtStream* __cdecl crt_open_stream_10049769(const char* path, const char* mode) {
    auto* const stream = crt_allocate_stream_1004ed5e();
    if (!stream) return nullptr;
    auto* const result = open_stream_locked_1004ebee(path, mode, _SH_DENYNO, stream);
    unlock_stream(stream_lock_index(stream), stream);
    return result;
}

namespace {
// 10052167 wraps the existing descriptor reader and its text translation.
int read_stream_descriptor(unsigned descriptor, char* destination, unsigned size) {
    if (!is_descriptor_open(descriptor)) {
        set_descriptor_error(9, 0);
        return -1;
    }
    lock_descriptor(descriptor);
    const int received = read_descriptor_locked_100521cc(descriptor, destination, size);
    LeaveCriticalSection(&descriptor_row(descriptor).lock);
    return received;
}

int refill_stream_1005208b(CrtStream& stream) {
    if (!(stream.flags & stream_active) || (stream.flags & stream_string)) return -1;
    if (stream.flags & stream_write) {
        stream.flags |= stream_error;
        return -1;
    }
    stream.flags |= stream_read;
    if (!(stream.flags & stream_buffer_mask)) allocate_stream_buffer_10054dca(stream);
    else stream.cursor = stream.buffer;
    const int received = read_stream_descriptor(stream.descriptor, stream.buffer, stream.size);
    if (received <= 0) {
        stream.flags |= received == 0 ? stream_eof : stream_error;
        stream.count = 0;
        return -1;
    }
    if (!(stream.flags & (stream_write | stream_update))) {
        const auto descriptor = static_cast<unsigned>(stream.descriptor);
        if (descriptor < static_cast<unsigned>(crt_descriptor_count_10083820) &&
            (descriptor_row(descriptor).flags & (descriptor_text | descriptor_eof)) ==
                (descriptor_text | descriptor_eof)) {
            stream.flags |= 0x2000;
        }
    }
    if (stream.size == 0x200 && (stream.flags & stream_owned_buffer) && !(stream.flags & stream_set_buffer))
        stream.size = output_buffer_size;
    stream.count = received - 1;
    return static_cast<unsigned char>(*stream.cursor++);
}

int get_stream_char_locked(CrtStream& stream) {
    if (--stream.count < 0) return refill_stream_1005208b(stream);
    return static_cast<unsigned char>(*stream.cursor++);
}
} // namespace

int __cdecl crt_get_stream_char_1004b48e(CrtStream* stream) {
    const int index = stream_lock_index(stream);
    lock_stream(index, stream);
    const int result = get_stream_char_locked(*stream);
    unlock_stream(index, stream);
    return result;
}

char* __cdecl crt_get_stream_line_1004b42c(char* destination, int capacity, CrtStream* stream) {
    if (capacity < 1) return nullptr;
    const int index = stream_lock_index(stream);
    lock_stream(index, stream);
    auto* cursor = destination;
    while (--capacity) {
        const int byte = get_stream_char_locked(*stream);
        if (byte == -1) {
            if (cursor == destination) destination = nullptr;
            break;
        }
        *cursor++ = static_cast<char>(byte);
        if (byte == '\n') break;
    }
    if (destination) *cursor = '\0';
    unlock_stream(index, stream);
    return destination;
}

unsigned __cdecl crt_read_stream_1004b4bf(void* destination, unsigned size, unsigned count, CrtStream* stream) {
    const int index = stream_lock_index(stream);
    lock_stream(index, stream);
    auto* cursor = static_cast<char*>(destination);
    const unsigned total = size * count;
    unsigned remaining = total;
    auto bufferSize = stream->flags & stream_buffer_mask ? static_cast<unsigned>(stream->size) : 0x1000u;
    while (remaining) {
        if ((stream->flags & stream_buffer_mask) && stream->count) {
            const auto copy = (std::min)(remaining, static_cast<unsigned>(stream->count));
            std::memcpy(cursor, stream->cursor, copy);
            stream->count -= copy;
            stream->cursor += copy;
            cursor += copy;
            remaining -= copy;
        } else if (remaining < bufferSize) {
            const int byte = refill_stream_1005208b(*stream);
            if (byte == -1) break;
            *cursor++ = static_cast<char>(byte);
            --remaining;
            bufferSize = stream->size;
        } else {
            const auto request = bufferSize ? remaining - remaining % bufferSize : remaining;
            const int received = read_stream_descriptor(stream->descriptor, cursor, request);
            if (received <= 0) {
                stream->flags |= received == 0 ? stream_eof : stream_error;
                break;
            }
            cursor += received;
            remaining -= received;
        }
    }
    unlock_stream(index, stream);
    return total ? (remaining ? (total - remaining) / size : count) : 0;
}

// 1004AF27: fwrite uses the private stream buffer and descriptor locks.
unsigned __cdecl crt_write_stream_1004af27(const char* source, unsigned size, unsigned count, CrtStream* stream) {
    const int index = stream_lock_index(stream);
    lock_stream(index, stream);
    const unsigned total = size * count;
    unsigned remaining = total;
    unsigned blockSize = stream->flags & stream_buffer_mask ? stream->size : 0x1000u;
    while (remaining) {
        const bool buffered = (stream->flags & stream_buffered) != 0;
        if (buffered && stream->count) {
            const auto copied = (std::min)(remaining, static_cast<unsigned>(stream->count));
            std::memcpy(stream->cursor, source, copied);
            stream->count -= copied;
            stream->cursor += copied;
            source += copied;
            remaining -= copied;
        } else if (remaining >= blockSize) {
            if (buffered && flush_stream_buffer(*stream)) break;
            const unsigned bytes = blockSize ? remaining - remaining % blockSize : remaining;
            const int written = crt_write_descriptor_100513ea(stream->descriptor, source, bytes);
            if (written >= 0) {
                remaining -= written;
                source += written;
                if (static_cast<unsigned>(written) >= bytes) continue;
            }
            stream->flags |= stream_error;
            break;
        } else {
            if (flush_character_100512d2(*source, *stream) == -1) break;
            ++source;
            --remaining;
            blockSize = stream->size > 0 ? stream->size : 1;
        }
    }
    unlock_stream(index, stream);
    return total ? (remaining ? (total - remaining) / size : count) : 0;
}

// 100513EA.
int __cdecl crt_write_descriptor_100513ea(int descriptor, const void* data, unsigned size) {
    if (!is_descriptor_open(descriptor)) {
        set_descriptor_error(9, 0);
        return -1;
    }
    lock_descriptor(descriptor);
    const auto result = write_descriptor_locked(descriptor, data, size);
    LeaveCriticalSection(&descriptor_row(descriptor).lock);
    return result;
}

// 100543CC. A closed row sets errno but leaves the DOS error alone.
int __cdecl crt_commit_descriptor_100543cc(int descriptor) {
    if (!is_descriptor_open(descriptor)) {
        crt_get_thread_data_1004d8e1()->errorNumber = 9;
        return -1;
    }
    lock_descriptor(descriptor);
    int result = 0;
    if (!is_descriptor_open(descriptor)) {
        crt_get_thread_data_1004d8e1()->errorNumber = 9;
        result = -1;
    } else if (!FlushFileBuffers(get_descriptor_handle(descriptor))) {
        if (const auto error = GetLastError()) {
            set_descriptor_error(9, error);
            result = -1;
        }
    }
    LeaveCriticalSection(&descriptor_row(descriptor).lock);
    return result;
}

// 1004E0EB.
int __cdecl crt_close_descriptor_1004e0eb(int descriptor) {
    if (!is_descriptor_open(descriptor)) {
        set_descriptor_error(9, 0);
        return -1;
    }
    lock_descriptor(descriptor);
    const auto result = close_descriptor_locked(descriptor);
    LeaveCriticalSection(&descriptor_row(descriptor).lock);
    return result;
}

// 1005098B. The inherited handles follow the full, unclamped flag array.
void __cdecl crt_initialize_descriptors_1005098b() {
    auto* first = static_cast<CrtDescriptor*>(crt_allocate_1004bd78(descriptor_block_size));
    if (!first) crt_fatal_1004ad09(27);
    crt_descriptor_blocks_10083720[0] = first;
    crt_descriptor_count_10083820 = descriptors_per_block;
    initialize_descriptor_block(crt_descriptor_blocks_10083720[0]);

    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    if (startup.cbReserved2 && startup.lpReserved2) {
        std::uint32_t rawCount;
        std::memcpy(&rawCount, startup.lpReserved2, sizeof(rawCount));
        const volatile BYTE* flags = startup.lpReserved2 + sizeof(rawCount);
        auto* handles = reinterpret_cast<const volatile InheritedHandle*>(
            reinterpret_cast<std::uintptr_t>(flags) + rawCount);
        auto inherited = static_cast<std::int32_t>(rawCount);
        if (inherited > descriptor_limit) inherited = descriptor_limit;

        for (int block = 1; crt_descriptor_count_10083820 < inherited; ++block) {
            auto* next = static_cast<CrtDescriptor*>(crt_allocate_1004bd78(descriptor_block_size));
            if (!next) {
                inherited = crt_descriptor_count_10083820;
                break;
            }
            crt_descriptor_count_10083820 += descriptors_per_block;
            crt_descriptor_blocks_10083720[block] = next;
            initialize_descriptor_block(crt_descriptor_blocks_10083720[block]);
        }
        for (int fd = 0; fd < inherited; ++fd, ++flags, ++handles) {
            const auto handle = handles->value;
            if (handle == INVALID_HANDLE_VALUE) continue;
            const auto flag = *flags;
            if (!(flag & descriptor_open)) continue;
            if (!(flag & descriptor_pipe) && GetFileType(handle) == FILE_TYPE_UNKNOWN) continue;
            auto& row = crt_descriptor_blocks_10083720[fd / descriptors_per_block][fd % descriptors_per_block];
            row.handle = handles->value;
            row.flags = *flags;
        }
    }

    for (DWORD fd = 0; fd < standard_stream_count; ++fd) {
        auto& row = crt_descriptor_blocks_10083720[0][fd];
        if (row.handle != INVALID_HANDLE_VALUE) {
            row.flags |= descriptor_text;
            continue;
        }
        row.flags = descriptor_open | descriptor_text;
        const auto handle = GetStdHandle(STD_INPUT_HANDLE - fd);
        const auto type = handle == INVALID_HANDLE_VALUE ? FILE_TYPE_UNKNOWN : GetFileType(handle);
        if (type == FILE_TYPE_UNKNOWN) {
            row.flags |= descriptor_device;
        } else {
            row.handle = handle;
            if ((type & 0xff) == FILE_TYPE_CHAR) row.flags |= descriptor_device;
            else if ((type & 0xff) == FILE_TYPE_PIPE) row.flags |= descriptor_pipe;
        }
    }
    SetHandleCount(crt_descriptor_count_10083820);
}

// 10050B47. Release storage and initialized locks, not operating-system handles.
void __cdecl crt_destroy_descriptors_10050b47() {
    for (auto& block : crt_descriptor_blocks_10083720) {
        auto* row = block;
        if (!row) continue;
        for (; row < block + descriptors_per_block; ++row) {
            if (row->lockInitialized) DeleteCriticalSection(&row->lock);
        }
        crt_free_1004be04(block);
        block = nullptr;
    }
}

// 10050B9B. Build envp without the hidden drive-directory entries.
void __cdecl crt_initialize_environment_10050b9b() {
    if (!crt_multibyte_ready_10083a4c) initialize_code_page_1004cc68();
    std::size_t count = 0;
    for (auto* entry = crt_environment_block_10083334; *entry; entry += std::strlen(entry) + 1) {
        if (*entry != '=') ++count;
    }
    auto** slot = static_cast<char**>(crt_allocate_1004bd78((count + 1) * sizeof(char*)));
    crt_environment_100833b0 = slot;
    if (!slot) crt_fatal_1004ad09(9);
    for (auto* entry = crt_environment_block_10083334; *entry;) {
        const auto bytes = std::strlen(entry) + 1;
        if (*entry != '=') {
            *slot = static_cast<char*>(crt_allocate_1004bd78(bytes));
            if (!*slot) crt_fatal_1004ad09(9);
            std::strcpy(*slot++, entry);
        }
        entry += bytes;
    }
    crt_free_1004be04(crt_environment_block_10083334);
    crt_environment_block_10083334 = nullptr;
    *slot = nullptr;
    crt_environment_ready_10083a48 = 1;
}

// 10050C54 / 10050CED. Keep the argument pointers and text in one allocation.
void __cdecl crt_initialize_arguments_10050c54() {
    initialize_code_page_1004cc68();
    GetModuleFileNameA(nullptr, crt_module_path_100834c8, MAX_PATH);
    crt_program_path_100833c0 = crt_module_path_100834c8;
    const auto* command = *crt_command_line_10084a64 ? crt_command_line_10084a64 : crt_module_path_100834c8;
    const auto lead = [](char byte) { return (crt_multibyte_type_10083940[static_cast<BYTE>(byte) + 1] & 4) != 0; };
    std::uint32_t slots, bytes;
    legacy_crt::parse_arguments(command, nullptr, nullptr, slots, bytes, lead);
    auto** argv = static_cast<char**>(crt_allocate_1004bd78(bytes + slots * sizeof(char*)));
    if (!argv) crt_fatal_1004ad09(8);
    legacy_crt::parse_arguments(command, argv, reinterpret_cast<char*>(argv + slots), slots, bytes, lead);
    crt_argv_100833a8 = argv;
    crt_argc_100833a4 = slots - 1;
}

// 1004BC18. The pointer table can grow beyond the twenty built-in rows.
void __cdecl crt_initialize_streams_1004bc18() {
    auto count = crt_stream_count_10084a60;
    if (!count) crt_stream_count_10084a60 = count = 512;
    else if (count < static_stream_count) crt_stream_count_10084a60 = count = static_stream_count;
    crt_stream_table_10083a58 = static_cast<CrtStream**>(crt_calloc_1004ef08(count, sizeof(CrtStream*)));
    if (!crt_stream_table_10083a58) {
        crt_stream_count_10084a60 = static_stream_count;
        crt_stream_table_10083a58 =
            static_cast<CrtStream**>(crt_calloc_1004ef08(static_stream_count, sizeof(CrtStream*)));
        if (!crt_stream_table_10083a58) crt_fatal_1004ad09(26);
    }
    for (int i = 0; i < static_stream_count; ++i) crt_stream_table_10083a58[i] = crt_static_streams_1007e978 + i;
    for (int i = 0; i < standard_stream_count; ++i) {
        const auto handle = crt_descriptor_blocks_10083720[0][i].handle;
        if (!handle || handle == INVALID_HANDLE_VALUE) crt_static_streams_1007e978[i].descriptor = -1;
    }
}

void __cdecl crt_shutdown_streams_1004bcc0() {
    flush_streams(1);
    if (crt_returns_from_exit_100833c8) close_nonstandard_streams();
}

volatile int crt_character_width_1007f204 = 1;
volatile std::uint32_t crt_decimal_point_1007f208 = '.';
volatile std::uint32_t crt_fdiv_flag_1008331c;
volatile LONG crt_locale_writers_10084a6c;
volatile LONG crt_locale_readers_10084a70;

namespace {

// 1007F000 is the EOF row. The pointer at 1007EFF8 starts at character zero.
constexpr auto c_locale_classes_1007f000 = [] {
    std::array<WORD, 257> classes{};
    for (int c = 0; c <= 127; ++c) {
        auto& flags = classes[c + 1];
        if (c < ' ' || c == 127) flags = C1_CNTRL;
        else if (c == ' ') flags = C1_SPACE | C1_BLANK;
        else if (c >= '0' && c <= '9') flags = C1_DIGIT | C1_XDIGIT;
        else if (c >= 'A' && c <= 'Z') flags = C1_UPPER | (c <= 'F' ? C1_XDIGIT : 0);
        else if (c >= 'a' && c <= 'z') flags = C1_LOWER | (c <= 'f' ? C1_XDIGIT : 0);
        else flags = C1_PUNCT;
        if (c >= '\t' && c <= '\r') flags |= C1_SPACE;
    }
    return classes;
}();

} // namespace

const WORD* volatile crt_character_classes_1007eff8 = c_locale_classes_1007f000.data() + 1;

namespace {

namespace digits = nr::physics;
using digits::RtsExtended12;
using digits::RtsFloatDescriptor;
using digits::RtsStrflt;
using digits::RtsWord96;
using digits::rts_float_add;
using digits::rts_float_offset;
using digits::rts_float_read;

char float_decimal_point() {
    return *reinterpret_cast<const volatile char*>(&crt_decimal_point_1007f208);
}

int pack_locale_character(int character, char (&bytes)[3]) {
    const auto high = static_cast<BYTE>(static_cast<unsigned>(character) >> 8);
    const auto low = static_cast<char>(character);
    if (crt_character_classes_1007eff8[high] & 0x8000) {
        bytes[0] = static_cast<char>(high);
        bytes[1] = low;
        bytes[2] = '\0';
        return 2;
    }
    bytes[0] = low;
    bytes[1] = '\0';
    return 1;
}

} // namespace

int __cdecl crt_classify_1004dbd7(int character, int mask) {
    if (static_cast<unsigned>(character) + 1 <= 0x100)
        return crt_character_classes_1007eff8[character] & mask;
    char bytes[3];
    const int count = pack_locale_character(character, bytes);
    WORD type;
    return crt_get_string_type_10053787(CT_CTYPE1, bytes, count, &type, 0, 0, 1) ? type & mask : 0;
}

namespace {

int float_character_type(int character, int mask) {
    if (crt_character_width_1007f204 > 1) return crt_classify_1004dbd7(character, mask);
    return *reinterpret_cast<const volatile BYTE*>(crt_character_classes_1007eff8 + character) & mask;
}

template<bool Upper>
int convert_ascii_case(int character) {
    if constexpr (Upper) {
        return character >= 'a' && character <= 'z' ? character - ('a' - 'A') : character;
    } else {
        return character >= 'A' && character <= 'Z' ? character + ('a' - 'A') : character;
    }
}

// 1004BB4D and 1004AA9F differ only in the case they query and request.
template<bool Upper>
int convert_locale_case(int character) {
    if (!crt_ctype_locale_10083464) return convert_ascii_case<Upper>(character);
    if (character < 0x100 && !float_character_type(character, Upper ? C1_LOWER : C1_UPPER))
        return character;
    char bytes[3];
    const int count = pack_locale_character(character, bytes);
    unsigned char mapped[3];
    const int written = crt_map_string_10050767(crt_ctype_locale_10083464, Upper ? LCMAP_UPPERCASE : LCMAP_LOWERCASE,
                                               bytes, count, reinterpret_cast<char*>(mapped), 3, 0, 1);
    if (!written) return character;
    return written == 1 ? mapped[0] : (mapped[1] << 8) | mapped[0];
}

template<bool Upper>
int convert_crt_case(int character) {
    if (!crt_ctype_locale_10083464) return convert_ascii_case<Upper>(character);
    InterlockedIncrement(&crt_locale_readers_10084a70);
    const bool locked = crt_locale_writers_10084a6c != 0;
    if (locked) {
        InterlockedDecrement(&crt_locale_readers_10084a70);
        crt_lock_1004cefe(19);
    }
    const int result = convert_locale_case<Upper>(character);
    if (locked) crt_unlock_1004cf5f(19);
    else InterlockedDecrement(&crt_locale_readers_10084a70);
    return result;
}
} // namespace

int __cdecl crt_lowercase_1004bade(int character) {
    return convert_crt_case<false>(character);
}

int __cdecl crt_uppercase_1004aa30(int character) {
    return convert_crt_case<true>(character);
}

namespace {

std::uint32_t probe_fdiv_1004dc5e() {
    static const double divisor = 3145727.0;
    static const double dividend = 4195835.0;
    static const double limit = 1.0;
    double divisor_home, dividend_home, difference;
    std::uint16_t status;
    __asm {
        fld qword ptr [divisor]
        fstp qword ptr [divisor_home]
        fld qword ptr [dividend]
        fstp qword ptr [dividend_home]
        fld qword ptr [dividend_home]
        fdiv qword ptr [divisor_home]
        fmul qword ptr [divisor_home]
        fsubr qword ptr [dividend_home]
        fstp qword ptr [difference]
        fld qword ptr [difference]
        fcomp qword ptr [limit]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x4100) == 0;
}

std::uint32_t detect_fdiv_1004dc9c() {
    if (const auto kernel = GetModuleHandleA("KERNEL32")) {
        if (const auto proc = GetProcAddress(kernel, "IsProcessorFeaturePresent")) {
            using Query = BOOL (WINAPI*)(DWORD);
#pragma warning(suppress : 4191)
            return static_cast<std::uint32_t>(reinterpret_cast<Query>(proc)(0));
        }
    }
    return probe_fdiv_1004dc5e();
}

void initialize_precision_1004dc4c() {
    std::uint16_t control;
    __asm fstcw control
    // Retain the exception masks, rounding, and infinity control on the flag round trip.
    control = static_cast<std::uint16_t>((control & 0x1c3f) | 0x0200);
    __asm fldcw control
}

// 10053FD0 and its stateless digit providers match the RTS bodies.
void load_float_digits(const double* input, RtsStrflt& record, char* scratch) {
    double staged;
    __asm {
        mov eax, input
        fld qword ptr [eax]
        fstp qword ptr [staged]
    }
    digits::rts_fltout_1001f287(staged, &record, scratch);
}

char* finish_exponential_1004de24(char* text, int precision, int capitals,
                                  const RtsStrflt& record, bool general) {
    const bool negative = record.sign == '-';
    auto* cursor = text + negative;
    if (general) digits::rts_float_insert_1001a31a(cursor, precision > 0);
    if (negative) *text = '-';
    if (precision > 0) {
        *cursor = cursor[1];
        *++cursor = float_decimal_point();
    }
    auto* tail = digits::rts_strcpy(rts_float_offset(cursor, rts_float_add(precision, !general)),
                                   digits::rts_exponent_template_100255f8);
    if (capitals) *tail = 'E';
    if (*record.digits != '0') {
        int exponent = record.decimal_point - 1;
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

char* finish_fixed_1004df3b(char* text, int precision, const RtsStrflt& record, bool general) {
    auto* cursor = text + (record.sign == '-');
    const int point = record.decimal_point;
    if (general && point - 1 == precision) {
        auto* end = rts_float_offset(cursor, point - 1);
        end[0] = '0';
        end[1] = '\0';
    }
    if (record.sign == '-') *text = '-';
    if (point <= 0) {
        digits::rts_float_insert_1001a31a(cursor, 1);
        *cursor++ = '0';
    } else {
        cursor = rts_float_offset(cursor, point);
    }
    if (precision > 0) {
        digits::rts_float_insert_1001a31a(cursor, 1);
        *cursor++ = float_decimal_point();
        if (point < 0) {
            const int zeros = general || precision >= -point ? -point : precision;
            digits::rts_float_insert_1001a31a(cursor, zeros);
            digits::rts_profile_fill_bytes_1001e930(cursor, '0', static_cast<std::uint32_t>(zeros));
        }
    }
    return text;
}

char* format_exponential_1004ddc3(const double* input, char* text, int precision, int capitals) {
    char scratch[24];
    RtsStrflt record;
    load_float_digits(input, record, scratch);
    digits::rts_fptostr_1001f210(text + (record.sign == '-') + (precision > 0),
                                 rts_float_add(precision, 1), &record);
    return finish_exponential_1004de24(text, precision, capitals, record, false);
}

char* format_fixed_1004dee6(const double* input, char* text, int precision) {
    char scratch[24];
    RtsStrflt record;
    load_float_digits(input, record, scratch);
    digits::rts_fptostr_1001f210(text + (record.sign == '-'), rts_float_add(record.decimal_point, precision),
                                 &record);
    return finish_fixed_1004df3b(text, precision, record, false);
}

char* format_general_1004dfe2(const double* input, char* text, int precision, int capitals) {
    char scratch[24];
    RtsStrflt record;
    load_float_digits(input, record, scratch);
    const int before = record.decimal_point - 1;
    auto* rounded = text + (record.sign == '-');
    digits::rts_fptostr_1001f210(rounded, precision, &record);
    const int after = record.decimal_point - 1;
    if (after < -4 || after >= precision)
        return finish_exponential_1004de24(text, precision, capitals, record, true);
    if (before < after) {
        while (rts_float_read(rounded) != '\0') ++rounded;
        rounded[-1] = '\0';
    }
    return finish_fixed_1004df3b(text, precision, record, true);
}

constexpr RtsFloatDescriptor double_format_1007fb90{{1024, -1023, 53, 11, 64, 1023}};
constexpr RtsFloatDescriptor single_format_1007fba8{{128, -127, 24, 8, 32, 127}};

// The two callers of 100553AA pass zero for all four flags and discard the end and status.
void scan_assignment_float_100553aa(const char* text, RtsWord96& value) {
    auto* cursor = reinterpret_cast<const volatile BYTE*>(text);
    auto character = *cursor++;
    while (character == ' ' || character == '\t' || character == '\n' || character == '\r')
        character = *cursor++;
    const auto nonzero_digit = [](BYTE c) { return c >= '1' && c <= '9'; };
    const auto is_digit = [](BYTE c) { return float_character_type(c, C1_DIGIT) != 0; };
    const auto is_point = [](BYTE c) { return c == static_cast<BYTE>(float_decimal_point()); };
    std::uint32_t sign = 0;
    bool integer = nonzero_digit(character);
    bool point = !integer && is_point(character);
    if (!integer && !point && (character == '+' || character == '-')) {
        if (character == '-') sign = 0x80000000u;
        character = *cursor++;
        integer = nonzero_digit(character);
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
                integer = nonzero_digit(character);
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
            if (count < sizeof mantissa) mantissa[count++] = static_cast<std::int8_t>(character - '0');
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
        if (!count) {
            while (character == '0') {
                scale = rts_float_add(scale, -1);
                character = *cursor++;
            }
        }
        while (is_digit(character)) {
            if (count < sizeof mantissa) {
                mantissa[count++] = static_cast<std::int8_t>(character - '0');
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
        // The scanner rounds from digit 24 itself before it drops digit 25.
        if (mantissa[23] >= 5) ++mantissa[23];
        --count;
        scale = rts_float_add(scale, 1);
    }
    while (count && mantissa[count - 1] == 0) {
        --count;
        scale = rts_float_add(scale, 1);
    }
    power = rts_float_add(power, scale);
    if (!count || power < -5200) value = {{0, 0, 0}};
    else if (power > 5200) value = {{0, 0, 0x7fff8000}};
    else {
        digits::rts_digits12_1002217c(mantissa, count, &value);
        digits::rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&value), power, 0);
    }
    value.words[2] |= sign;
}

#pragma pack(push, 1)
struct CrtUnalignedWord { std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(CrtUnalignedWord) == 4 && alignof(CrtUnalignedWord) == 1);

} // namespace

int __cdecl crt_parse_double_10053eff(void* output, const char* text) {
    RtsWord96 value;
    scan_assignment_float_100553aa(text, value);
    return digits::rts_ld12cvt_1001ef76(reinterpret_cast<const RtsExtended12*>(&value), output,
                                        &double_format_1007fb90);
}

int __cdecl crt_parse_float_10053f2c(void* output, const char* text) {
    RtsWord96 value;
    scan_assignment_float_100553aa(text, value);
    return digits::rts_ld12cvt_1001ef76(reinterpret_cast<const RtsExtended12*>(&value), output,
                                        &single_format_1007fba8);
}

// 1004E075 writes through text. The formatter does not use EAX.
void __cdecl crt_float_convert_1004e075(const double* input, char* text, int format, int precision, int capitals) {
    if (format == 'e' || format == 'E') format_exponential_1004ddc3(input, text, precision, capitals);
    else if (format == 'f') format_fixed_1004dee6(input, text, precision);
    else format_general_1004dfe2(input, text, precision, capitals);
}

void __cdecl crt_float_trim_1004dd1f(char* text) {
    const char decimal = float_decimal_point();
    while (*text && *text != decimal) ++text;
    if (!*text) return;
    auto* tail = text + 1;
    while (*tail && *tail != 'e' && *tail != 'E') ++tail;
    auto* out = tail;
    while (out[-1] == '0') --out;
    if (out[-1] == decimal) --out;
    while ((*out++ = *tail++) != '\0') {}
}

void* __cdecl crt_float_assign_1004dd85(int wide, void* output, const char* text) {
    auto* destination = static_cast<volatile CrtUnalignedWord*>(output);
    if (wide) {
        std::uint32_t bits[2];
        crt_parse_double_10053eff(bits, text);
        destination[0].value = bits[0];
        destination[1].value = bits[1];
    } else {
        std::uint32_t bits;
        crt_parse_float_10053f2c(&bits, text);
        destination[0].value = bits;
    }
    return output;
}

void __cdecl crt_float_decimal_1004dcc5(char* text) {
    if (crt_lowercase_1004bade(static_cast<signed char>(*text)) != 'e') {
        do {
            ++text;
        } while (float_character_type(static_cast<signed char>(*text), C1_DIGIT));
    }
    auto* out = static_cast<volatile char*>(text);
    const char decimal = float_decimal_point();
    char previous = *out;
    *out++ = decimal;
    // The last iteration reads the byte where it moves the NUL.
    for (;;) {
        const char next = *out;
        *out++ = previous;
        if (!previous) break;
        previous = next;
    }
}

int __cdecl crt_float_nonnegative_1004dd6d(const double* input) {
    static const double zero = 0.0;
    std::uint16_t status;
    __asm {
        mov eax, input
        fld qword ptr [eax]
        fcomp qword ptr [zero]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x0100) == 0;
}

void __cdecl crt_float_unavailable_100540e2() {
    crt_fatal_1004ad09(2);
}

CrtCallback volatile crt_float_entries_1007f210[6]{
    crt_float_unavailable_100540e2, crt_float_unavailable_100540e2, crt_float_unavailable_100540e2,
    crt_float_unavailable_100540e2, crt_float_unavailable_100540e2, crt_float_unavailable_100540e2,
};

void __cdecl crt_install_float_entries_100495e1() {
    const auto convert = reinterpret_cast<CrtCallback>(crt_float_convert_1004e075);
    crt_float_entries_1007f210[1] = reinterpret_cast<CrtCallback>(crt_float_trim_1004dd1f);
    crt_float_entries_1007f210[0] = convert;
    crt_float_entries_1007f210[2] = reinterpret_cast<CrtCallback>(crt_float_assign_1004dd85);
    crt_float_entries_1007f210[3] = reinterpret_cast<CrtCallback>(crt_float_decimal_1004dcc5);
    crt_float_entries_1007f210[4] = reinterpret_cast<CrtCallback>(crt_float_nonnegative_1004dd6d);
    crt_float_entries_1007f210[5] = convert;
}

void __cdecl crt_initialize_float_100495c9() {
    crt_install_float_entries_100495e1();
    crt_fdiv_flag_1008331c = detect_fdiv_1004dc9c();
    initialize_precision_1004dc4c();
    __asm fnclex
}

namespace {

const char* volatile crt_null_text_1007f228 = "(null)";
const wchar_t* volatile crt_null_wide_1007f22c = L"(null)";

// 100544E1. Use the private locale, not the host C library's locale.
int wide_character_unlocked_100544e1(char* output, std::uint16_t unit) {
    if (!output) return 0;
    if (!crt_ctype_locale_10083464) {
        if (unit <= 0xff) {
            *output = static_cast<char>(unit);
            return 1;
        }
    } else {
        const auto input = static_cast<wchar_t>(unit);
        BOOL used_default = FALSE;
        const int written = WideCharToMultiByte(crt_locale_page_10083474, WC_COMPOSITECHECK | WC_SEPCHARS,
                                               &input, 1, output, crt_character_width_1007f204, nullptr, &used_default);
        if (written && !used_default) return written;
    }
    crt_get_thread_data_1004d8e1()->errorNumber = 42;
    return -1;
}

// 10054488 counts the read even when the locale is "C".
int __cdecl wide_character_10054488(char* output, std::uint16_t unit) {
    InterlockedIncrement(&crt_locale_readers_10084a70);
    const bool locked = crt_locale_writers_10084a6c != 0;
    if (locked) {
        InterlockedDecrement(&crt_locale_readers_10084a70);
        crt_lock_1004cefe(19);
    }
    const int result = wide_character_unlocked_100544e1(output, unit);
    if (locked) crt_unlock_1004cf5f(19);
    else InterlockedDecrement(&crt_locale_readers_10084a70);
    return result;
}

struct FormatStreamOutput {
    CrtStream& stream;

    // 1004EB25. Decrement capacity before deciding whether to flush.
    void put(int byte, std::int32_t& count) {
        const auto remaining = static_cast<int>(static_cast<unsigned>(stream.count) - 1u);
        stream.count = remaining;
        if (remaining < 0) {
            if (flush_character_100512d2(static_cast<char>(byte), stream) == -1) {
                count = -1;
                return;
            }
        } else {
            *stream.cursor++ = static_cast<char>(byte);
        }
        count = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) + 1u);
    }

    // 1004EB5A and 1004EB8B test for failure after each byte.
    void repeat(int byte, std::int32_t length, std::int32_t& count) {
        for (; length > 0; --length) {
            put(byte, count);
            if (count == -1) break;
        }
    }

    void span(const char* text, std::int32_t length, std::int32_t& count) {
        for (; length > 0; --length) {
            put(static_cast<std::int8_t>(*static_cast<const volatile char*>(text++)), count);
            if (count == -1) break;
        }
    }
};

// 1004E3E4 and table 1006C7D0 match Main's branches and table bytes.
int format_stream_1004e3e4(CrtStream& stream, const char* format, const void* arguments) {
    static constexpr nr2003::core::NarrowFormatLocale locale{
        &crt_character_classes_1007eff8, &crt_null_text_1007f228, &crt_null_wide_1007f22c,
        wide_character_10054488, crt_float_entries_1007f210,
    };
    FormatStreamOutput output{stream};
    return nr2003::core::narrow_format::print(output, format, arguments, locale);
}

} // namespace

// 100496FC. Keep the format and final flush under the same stream lock.
int __cdecl crt_print_stream_100496fc(CrtStream* stream, const char* format, ...) {
    const int index = stream_lock_index(stream);
    lock_stream(index, stream); // 1004BCD4
    const bool temporary = begin_temporary_buffer_1004e32d(*stream);
    va_list arguments;
    va_start(arguments, format);
    const int count = format_stream_1004e3e4(*stream, format, arguments);
    va_end(arguments);
    end_temporary_buffer_1004e3ba(temporary, *stream);
    unlock_stream(index, stream); // 1004BD26
    return count;
}

CrtCallback crt_c_initializers_1007a194[]{
    nullptr, initialize_exit_list, crt_initialize_streams_1004bc18, capture_clock_1004beb1,
    initialize_code_page_1004cc68, install_filter_10052a85,
};
CrtCallback crt_preterminators_1007a1b0[]{nullptr, crt_shutdown_streams_1004bcc0, close_console_100572cf};
CrtCallback crt_terminators_1007a1c0[]{nullptr, restore_filter_10052a96};

// 1004C6B6. The optional float hook runs before the C and C++ lists.
void __cdecl crt_run_initializers_1004c6b6() {
    if (const auto callback = static_cast<CrtCallback volatile&>(crt_float_hook_1007e6c8)) callback();
    run_callbacks(crt_c_initializers_1007a194, crt_c_initializers_1007a194 + 6);
    auto* const table = crt_cpp_initializers_1007a000;
    run_callbacks(table, table + 100);
}

// 1004C703. Returning cleanup leaves the process alive and releases the lock.
void __cdecl crt_terminate_1004c703(int code, int quick, int returns) {
    crt_lock_1004cefe(13);
    if (crt_termination_finished_100833d0 == 1) TerminateProcess(GetCurrentProcess(), code);
    crt_termination_started_100833cc = 1;
    crt_returns_from_exit_100833c8 = static_cast<BYTE>(returns);
    if (!quick) {
        auto& begin = static_cast<CrtCallback* volatile&>(crt_exit_begin_10083a54);
        if (begin) {
            auto current = reinterpret_cast<std::uintptr_t>(crt_exit_end_10083a50) - sizeof(CrtCallback);
            while (current >= reinterpret_cast<std::uintptr_t>(begin)) {
                if (const auto callback = *reinterpret_cast<CrtCallback volatile*>(current)) callback();
                current -= sizeof(CrtCallback);
            }
        }
        run_callbacks(crt_preterminators_1007a1b0, crt_preterminators_1007a1b0 + 3);
    }
    run_callbacks(crt_terminators_1007a1c0, crt_terminators_1007a1c0 + 2);
    if (returns) {
        crt_unlock_1004cf5f(13);
    } else {
        crt_termination_finished_100833d0 = 1;
        ExitProcess(code);
    }
}

void __cdecl crt_run_terminators_1004c6f4() { crt_terminate_1004c703(0, 0, 1); }
void __cdecl crt_quick_exit_1004c6e3(int code) { crt_terminate_1004c703(code, 1, 0); }
void (__cdecl* crt_fatal_exit_1007e8d0)(int) = crt_quick_exit_1004c6e3;

// 1004AD09 / 10051084. The banner is separate from the caller's diagnostic.
void __cdecl crt_fatal_1004ad09(int code) {
    if (console_errors()) {
        crt_write_runtime_error_100510bd(252);
        if (const auto report = crt_error_report_hook_100835d0) report();
        crt_write_runtime_error_100510bd(255);
    }
    crt_write_runtime_error_100510bd(code);
    crt_fatal_exit_1007e8d0(255);
}

struct FrameworkThread {
    DWORD reserved[2];
    void* activeModule;
};
struct FrameworkModule {
    DWORD reserved;
    FrameworkApp* app;
};
FrameworkThread* __cdecl framework_thread_1005f489();
FrameworkModule* __cdecl framework_module_1005f6c0();
BOOL WINAPI initialize_framework_1005f77a(HINSTANCE instance, HINSTANCE previous,
                                         const char* commandLine, int show);
void WINAPI register_framework_module_1005f384(HINSTANCE instance);
void WINAPI unregister_framework_module_1005f39a(HINSTANCE instance, BOOL detach);
void __cdecl terminate_framework_1005fe66();
void __cdecl retain_framework_locks_1005cb0d();
BOOL WINAPI release_framework_locks_1005cb16(int kind);
void WINAPI detach_framework_thread_1005c568(HINSTANCE instance);

namespace {

template<class Result>
Result app_method(FrameworkApp* app, unsigned offset) {
    using Method = Result (__thiscall*)(FrameworkApp*);
    return reinterpret_cast<Method>(app->methods[offset / 4])(app);
}

} // namespace

// 10048810. The framework owns module state and its application object.
BOOL WINAPI sierrapt_application_main_10048810(HINSTANCE instance, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        auto* thread = framework_thread_1005f489();
        auto* previousModule = thread->activeModule;
        bool started = initialize_framework_1005f77a(instance, nullptr, "", 0) != FALSE;
        if (started) {
            if (auto* app = framework_module_1005f6c0()->app; app && !app_method<BOOL>(app, 0x50)) {
                app_method<int>(app, 0x68);
                started = false;
            }
        }
        if (started) {
            thread->activeModule = previousModule;
            register_framework_module_1005f384(instance);
        } else {
            terminate_framework_1005fe66();
        }
        thread->activeModule = previousModule;
        return started;
    }
    if (reason == DLL_PROCESS_DETACH) {
        if (auto* app = framework_module_1005f6c0()->app) app_method<int>(app, 0x68);
        retain_framework_locks_1005cb0d();
        release_framework_locks_1005cb16(-1);
        terminate_framework_1005fe66();
        unregister_framework_module_1005f39a(instance, TRUE);
    } else if (reason == DLL_THREAD_DETACH) {
        retain_framework_locks_1005cb0d();
        release_framework_locks_1005cb16(-1);
        detach_framework_thread_1005c568(instance);
    }
    return TRUE;
}

// 1004AB93. A failed TLS start releases only the heap at this layer.
BOOL WINAPI sierrapt_crt_main_1004ab93(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
#pragma warning(suppress: 4996)
        crt_os_version_10083394 = GetVersion();
        if (!crt_create_heap_10050fd3(1)) return FALSE;
        const auto version = crt_os_version_10083394;
        crt_os_version_10083394 = version >> 16;
        crt_win_major_1008339c = version & 0xff;
        crt_win_minor_100833a0 = (version >> 8) & 0xff;
        crt_win_version_10083398 = (crt_win_major_1008339c << 8) + crt_win_minor_100833a0;
        if (!crt_initialize_thread_storage_1004d85c()) {
            crt_destroy_heap_1005100f();
            return FALSE;
        }
        crt_command_line_10084a64 = GetCommandLineA();
        crt_environment_block_10083334 = crt_copy_environment_10050ea1();
        crt_initialize_descriptors_1005098b();
        crt_initialize_arguments_10050c54();
        crt_initialize_environment_10050b9b();
        crt_run_initializers_1004c6b6();
        ++crt_attach_count_10083330;
    } else if (reason == DLL_PROCESS_DETACH) {
        if (crt_attach_count_10083330 <= 0) return FALSE;
        --crt_attach_count_10083330;
        if (!crt_termination_started_100833cc) crt_run_terminators_1004c6f4();
        crt_destroy_descriptors_10050b47();
        crt_destroy_thread_storage_1004d8b0();
        crt_destroy_heap_1005100f();
    } else if (reason == DLL_THREAD_DETACH) {
        crt_release_thread_data_1004d948(nullptr);
    }
    return TRUE;
}

struct UpdateTransport;
struct TransportThread;
struct TransportSocket;
struct TransportTimer;
struct TransportTree;
struct TransportList;
struct TransportListNode;
struct TransportSocketOp;
struct TransportOperation;

using TransportThreadAction = void (__fastcall*)(TransportThread*);
using TransportThreadTest = BYTE (__fastcall*)(TransportThread*);
using TransportThreadDelete = TransportThread* (__fastcall*)(TransportThread*, void*, unsigned);
struct TransportThreadMethods {
    TransportThreadAction start;
    TransportThreadAction join;
    TransportThreadTest isCurrent;
    TransportThreadAction run;
    TransportThreadDelete destroy;
    TransportThreadAction signal;
};
struct TransportSocketMethods {
    TransportThreadMethods thread;
    void (__fastcall* add)(TransportThread*, void*, TransportSocketOp*);
    void (__fastcall* remove)(TransportThread*, void*, TransportSocketOp*);
    void (__fastcall* pump)(TransportThread*, void*, DWORD);
    TransportThreadAction clear;
    TransportThreadTest needsThread;
};
static_assert(offsetof(TransportThreadMethods, destroy) == 0x10 &&
              offsetof(TransportThreadMethods, signal) == 0x14 &&
              offsetof(TransportSocketMethods, pump) == 0x20 &&
              offsetof(TransportSocketMethods, clear) == 0x24 &&
              offsetof(TransportSocketMethods, needsThread) == 0x28);

struct TransportEvent;
using TransportEventDelete = TransportEvent* (__fastcall*)(TransportEvent*, void*, unsigned);
struct TransportEvent {
    const TransportEventDelete* methods;
    HANDLE handle;
};
struct TransportThread {
    const TransportThreadMethods* methods;
    volatile BYTE stopped, running;
    TransportEvent event;
    HANDLE handle;
    DWORD threadId;
};
struct TransportTreeNode {
    TransportTreeNode* left;
    TransportTreeNode* parent;
    TransportTreeNode* right;
};
template <std::size_t Payload>
struct TransportSentinel {
    TransportTreeNode links;
    std::byte payload[Payload];
    BYTE color, nil;
};
struct TransportTree {
    BYTE allocator, compare;
    TransportTreeNode* head;
    TransportTreeNode* nil;
    BYTE allowEqualKeys;
    DWORD size;
};
struct TransportTimer {
    TransportThread thread;
    CRITICAL_SECTION lock;
    TransportTree pending;
    TransportTree ready;
    DWORD tick;
};
struct TransportSocket {
    TransportThread thread;
    CRITICAL_SECTION lock;
    BYTE pumpInCaller;
};
struct TransportSimpleSocket {
    TransportSocket socket;
    TransportTree operations;
};

struct TransportNativeSocketHeader;
struct TransportNativeSocketMethods {
    TransportNativeSocketHeader* (__fastcall* destroy)(TransportNativeSocketHeader*, void*, unsigned);
    void (__fastcall* opened)(TransportNativeSocketHeader*);
    void (__fastcall* closing)(TransportNativeSocketHeader*);
    void (__fastcall* reset)(TransportNativeSocketHeader*);
    TransportNativeSocketHeader* (__fastcall* createSameKind)(const TransportNativeSocketHeader*);
};
static_assert(sizeof(TransportNativeSocketMethods) == 0x14);
struct TransportNativeSocketAddress {
    BYTE keepHostName;
    SierraCountedString host;
    sockaddr_in address;
    BYTE valid;
};
static_assert(sizeof(TransportNativeSocketAddress) == 0x28 &&
              offsetof(TransportNativeSocketAddress, address) == 0x14);

// 1001E9D0 initializes an address without retaining the input host string.
TransportNativeSocketAddress* __fastcall construct_native_socket_address_1001e9d0(
    TransportNativeSocketAddress* output, void*, const SierraCountedString* input, USHORT port) {
    auto& result = *output;
    const auto& host = *input;
    result.keepHostName = 0;
    result.host = {host.allocator, nullptr, 0, 0};
    result.address = {};
    result.valid = 0;
    const auto* const name = host.bytes ? host.bytes : "";
    auto address = inet_addr(name);
    if (address == INADDR_NONE) {
        const auto* const entry = gethostbyname(name);
        if (!entry) return output;
        std::memcpy(&address, entry->h_addr_list[0], sizeof(address));
    }
    result.address.sin_family = AF_INET;
    result.address.sin_addr.s_addr = address;
    result.address.sin_port = htons(port);
    result.valid = 1;
    return output;
}

struct NativeSocketOwnedObject;
using NativeSocketOwnedDelete =
    void* (__fastcall*)(NativeSocketOwnedObject*, void*, unsigned);
struct NativeSocketOwnedObject {
    const NativeSocketOwnedDelete* methods;
    volatile LONG references;
};
struct NativeSocketQueueNode {
    NativeSocketQueueNode* next;
    NativeSocketQueueNode* previous;
    NativeSocketOwnedObject* operation;
};

// Stock RTTI calls this owner AsyncSocket@WONAPI; SocketThreadEx holds one strong reference.
struct TransportNativeSocketHeader {
    const TransportNativeSocketMethods* methods;
    volatile LONG references;
    CRITICAL_SECTION lock;
    SOCKET handle;
    int kind;
    TransportNativeSocketAddress peer;
    BYTE mode, connectStarted, opened;
    DWORD lastReceive, sendErrorSince;
    BYTE queueAllocator;
    NativeSocketQueueNode* queueHead;
    DWORD queueSize;
    void (__cdecl* closeCallback)(TransportNativeSocketHeader*);
    NativeSocketOwnedObject* hostOwner;
};
static_assert(sizeof(NativeSocketQueueNode) == 0x0c &&
              sizeof(TransportNativeSocketHeader) == 0x70 &&
              offsetof(TransportNativeSocketHeader, references) == 4 &&
              offsetof(TransportNativeSocketHeader, lock) == 8 &&
              offsetof(TransportNativeSocketHeader, handle) == 0x20 &&
              offsetof(TransportNativeSocketHeader, kind) == 0x24 &&
              offsetof(TransportNativeSocketHeader, peer) == 0x28 &&
              offsetof(TransportNativeSocketHeader, mode) == 0x50 &&
              offsetof(TransportNativeSocketHeader, lastReceive) == 0x54 &&
              offsetof(TransportNativeSocketHeader, sendErrorSince) == 0x58 &&
              offsetof(TransportNativeSocketHeader, queueAllocator) == 0x5c &&
              offsetof(TransportNativeSocketHeader, queueHead) == 0x60 &&
              offsetof(TransportNativeSocketHeader, closeCallback) == 0x68 &&
              offsetof(TransportNativeSocketHeader, hostOwner) == 0x6c);

template<class T>
struct ExtendedSocketArray {
    T* entries;
    int count, capacity;
};
struct ExtendedSocketSnapshot {
    int capacity;
    fd_set* storage;
    fd_set* selected;
};
struct TransportExtendedSocket {
    TransportSocket socket;
    TransportTree operations[3];
    ExtendedSocketArray<SOCKET> handles[3];
    ExtendedSocketArray<TransportSocketOp*> owners[3];
    TransportNativeSocketHeader* wake;
    ExtendedSocketSnapshot snapshots[3];
};
static_assert(sizeof(TransportExtendedSocket) == 0xe0 &&
              offsetof(TransportExtendedSocket, operations) == 0x34 &&
              offsetof(TransportExtendedSocket, handles) == 0x70 &&
              offsetof(TransportExtendedSocket, owners) == 0x94 &&
              offsetof(TransportExtendedSocket, wake) == 0xb8 &&
              offsetof(TransportExtendedSocket, snapshots) == 0xbc);
struct TransportListNode {
    TransportListNode* next;
    TransportListNode* previous;
    TransportOperation* operation;
};
struct TransportList {
    BYTE allocator;
    TransportListNode* head;
    DWORD size;
};
struct TransportCompletion;
struct TransportCompletionMethods {
    void* (__fastcall* destroy)(TransportCompletion*, void*, unsigned);
    void (__fastcall* complete)(TransportCompletion*, void*, TransportOperation*);
};
struct TransportCompletion {
    const TransportCompletionMethods* methods;
    volatile LONG references;
};
struct TransportOperationMethods {
    void* (__fastcall* destroy)(TransportOperation*, void*, unsigned);
    void (__fastcall* start)(TransportOperation*);
    void (__fastcall* complete)(TransportOperation*);
};
extern const decltype(TransportOperationMethods::destroy) transport_reference_methods_100687f0[];
struct TransportContainer;

struct TransportOperation {
    const TransportOperationMethods* methods;
    volatile LONG references;
    CRITICAL_SECTION lock;
    TransportCompletion* completion;
    TransportContainer* owner;
    DWORD startTick, timeout, runMode;
    DWORD status;
    BYTE completionReady, killed;
    TransportTree* timerTree;
    TransportTreeNode* timerNode;
};
static_assert(sizeof(TransportOperation) == 0x44 && offsetof(TransportOperation, lock) == 8 &&
              offsetof(TransportOperation, completion) == 0x20 && offsetof(TransportOperation, runMode) == 0x30 &&
              offsetof(TransportOperation, status) == 0x34 && offsetof(TransportOperation, completionReady) == 0x38 &&
              offsetof(TransportOperation, timerTree) == 0x3c && offsetof(TransportOperation, timerNode) == 0x40);
struct TransportSocketOp {
    TransportOperation operation;
    BYTE queued;
};
// SocketThreadEx reads these fields from the derived operation, not the AsyncOp base.
struct TransportExtendedSocketOp {
    TransportSocketOp socketOp;
    int indices[3];
    TransportNativeSocketHeader* socket;
    BYTE interests[3];
};
static_assert(offsetof(TransportExtendedSocketOp, indices) == 0x48 &&
              offsetof(TransportExtendedSocketOp, socket) == 0x54 &&
              offsetof(TransportExtendedSocketOp, interests) == 0x58);
struct TransportSocketOpMethods {
    TransportOperationMethods operation;
    DWORD (__fastcall* begin)(TransportSocketOp*);
    DWORD (__fastcall* poll)(TransportSocketOp*);
};
static_assert(offsetof(TransportSocketOp, queued) == 0x44 && offsetof(TransportSocketOpMethods, begin) == 0xc &&
              offsetof(TransportSocketOpMethods, poll) == 0x10);

using TransportContainerDelete =
    TransportContainer* (__fastcall*)(TransportContainer*, void*, unsigned);
struct TransportContainer {
    const TransportContainerDelete* methods;
    CRITICAL_SECTION lock;
    TransportEvent event;
    TransportList list;
    TransportOperation* current;
    BYTE draining;
};
using TransportString = SierraCountedString;
struct TransportMethods {
    UpdateTransport* (__fastcall* destroy)(UpdateTransport*, void*, unsigned);
    void (__fastcall* start)(UpdateTransport*);
    void (__fastcall* stop)(UpdateTransport*);
};
struct UpdateTransport {
    const TransportMethods* methods;
    TransportContainer operations;
    TransportTimer timer;
    TransportSocket* socket;
    BYTE started, startSocketAndTimer, startPump;
    TransportString version;
    TransportString versionPath;
    TransportThread pump;
};
static_assert(sizeof(TransportThread) == 0x18 && offsetof(TransportThread, event) == 8 &&
              offsetof(TransportThread, handle) == 0x10 && offsetof(TransportThread, threadId) == 0x14);
static_assert(sizeof(TransportTree) == 0x14 && offsetof(TransportTree, head) == 4 &&
              offsetof(TransportTree, nil) == 8 && offsetof(TransportTree, allowEqualKeys) == 0x0c &&
              offsetof(TransportTree, size) == 0x10);
static_assert(sizeof(TransportTreeNode) == 0x0c && offsetof(TransportTreeNode, left) == 0 &&
              offsetof(TransportTreeNode, parent) == 4 && offsetof(TransportTreeNode, right) == 8);
static_assert(sizeof(TransportSentinel<4>) == 0x14 &&
              offsetof(TransportSentinel<4>, payload) == 0x0c &&
              offsetof(TransportSentinel<4>, color) == 0x10 && offsetof(TransportSentinel<4>, nil) == 0x11);
static_assert(sizeof(TransportSentinel<8>) == 0x18 &&
              offsetof(TransportSentinel<8>, payload) == 0x0c &&
              offsetof(TransportSentinel<8>, color) == 0x14 && offsetof(TransportSentinel<8>, nil) == 0x15);
static_assert(sizeof(TransportListNode) == 0x0c && sizeof(TransportContainer) == 0x38 &&
              offsetof(TransportContainer, event) == 0x1c && offsetof(TransportContainer, list) == 0x24 &&
              offsetof(TransportContainer, draining) == 0x34);
static_assert(sizeof(TransportTimer) == 0x5c && offsetof(TransportTimer, pending) == 0x30 &&
              offsetof(TransportTimer, ready) == 0x44 && offsetof(TransportTimer, tick) == 0x58);
static_assert(offsetof(TransportSocket, pumpInCaller) == 0x30 &&
              offsetof(TransportSimpleSocket, operations) == 0x34 && sizeof(TransportSimpleSocket) == 0x48);
static_assert(sizeof(TransportString) == 0x10 && offsetof(TransportString, bytes) == 4 &&
              sizeof(UpdateTransport) == 0xd8 && offsetof(UpdateTransport, operations) == 4 &&
              offsetof(UpdateTransport, timer) == 0x3c && offsetof(UpdateTransport, socket) == 0x98 &&
              offsetof(UpdateTransport, started) == 0x9c && offsetof(UpdateTransport, startPump) == 0x9e &&
              offsetof(UpdateTransport, version) == 0xa0 && offsetof(UpdateTransport, versionPath) == 0xb0 &&
              offsetof(UpdateTransport, pump) == 0xc0);

UpdateTransport* won_api_core_10080ccc;
int winsock_users_1008080c;
extern CRITICAL_SECTION socket_stats_lock_100807f0;
DWORD default_bind_address_10080810;
BYTE socket_stats_enabled_10080814;
DWORD socket_owner_count_10080818;
DWORD socket_handle_count_1008081c;
// Two 32-bit cells per byte total in the native image.
std::uint64_t socket_bytes_sent_10080820;
std::uint64_t socket_bytes_received_10080828;

void* __cdecl framework_allocate_1005c1eb(std::uint32_t);

constexpr DWORD transportPending = 0x186a0;
constexpr DWORD transportTimedOut = 0x186a1;
constexpr DWORD transportKilled = 0x186a2;
constexpr DWORD transportAwaitingCompletion = 0x186a5;

void __fastcall kill_transport_op_1002faa0(TransportOperation*, void*, BYTE);
void __fastcall complete_transport_op_1002fc30(TransportOperation*);
void __fastcall pump_transport_ops_10030280(TransportContainer*, void*, DWORD, int);

void __fastcall pump_transport_timers_10030f50(TransportTimer*);

// Shared WONSocket owner and endpoint leaves. Each takes ECX plus stack arguments.
TransportNativeSocketHeader* __fastcall construct_native_socket_1001d0d0(void*, void*, int);
DWORD __fastcall bind_native_socket_1001d870(TransportNativeSocketHeader*, void*, USHORT, BYTE);
DWORD __fastcall connect_native_socket_1001d9c0(
    TransportNativeSocketHeader*, void*, const TransportNativeSocketAddress*);
DWORD __fastcall send_native_socket_1001dd90(
    TransportNativeSocketHeader*, void*, const char*, int, int*);
DWORD __fastcall receive_native_socket_1001deb0(
    TransportNativeSocketHeader*, void*, char*, int, int*);
void __fastcall add_simple_socket_op_10020fb0(TransportThread*, void*, TransportSocketOp*);
void __fastcall remove_simple_socket_op_10021070(TransportThread*, void*, TransportSocketOp*);
void __fastcall pump_simple_socket_10021180(TransportThread*, void*, DWORD);
void __fastcall clear_simple_socket_10020e30(TransportThread*);

void __fastcall destroy_timer_tree_10030b70(TransportTree*);
TransportTreeNode** __fastcall erase_timer_tree_range_10032540(
    TransportTree*, void*, TransportTreeNode**, TransportTreeNode*, TransportTreeNode*);
void __fastcall destroy_simple_socket_tree_10020d60(TransportTree*);

BYTE __fastcall transport_native_socket_has_handle_1001d5c0(const TransportNativeSocketHeader* socket) {
    return socket->handle != INVALID_SOCKET;
}

// 1002140D queries the host-order port of the bound wake socket.
USHORT __fastcall transport_native_socket_port_1001d5d0(const TransportNativeSocketHeader* socket) {
    if (!transport_native_socket_has_handle_1001d5c0(socket)) return 0;
    sockaddr_in address;
    int length = sizeof(address);
    if (getsockname(socket->handle, reinterpret_cast<sockaddr*>(&address), &length) != 0) return 0;
    return ntohs(address.sin_port);
}

namespace {

void destroy_simple_socket_10020c20(TransportThread*);
void drain_transport_ops_100300c0(TransportContainer*);
DWORD next_transport_timer_delay_100310c0(TransportTimer*);
void cancel_transport_timers_10030d20(TransportTimer*);
void __fastcall pump_transport_core_100337f0(UpdateTransport*, void*, DWORD, int);

// 1004B060 creates a suspended thread and gives its private CRT record to 1004B0D7.
DWORD WINAPI transport_crt_thread_entry_1004b0d7(void* storage) {
    auto* const thread = static_cast<CrtThreadData*>(storage);
    if (!TlsSetValue(crt_tls_index_1007eff0, thread)) crt_fatal_1004ad09(16);
    if (const auto begin = crt_thread_begin_hook_1007e6cc) begin();
    __try {
        thread->legacyEntry(thread->argument);
        if (const auto end = crt_thread_end_hook_1007e6d0) end();
        auto* const current = crt_get_thread_data_1004d8e1();
        if (!current) crt_fatal_1004ad09(16);
        if (current->threadHandle != 0xffffffffu) {
            CloseHandle(reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(current->threadHandle)));
        }
        crt_release_thread_data_1004d948(current);
        ExitThread(0);
    } __except (crt_exception_filter_1004ef95(GetExceptionCode(), GetExceptionInformation())) {
        crt_quick_exit_1004c6e3(static_cast<int>(GetExceptionCode()));
    }
    return 0;
}

HANDLE __cdecl begin_transport_crt_thread_1004b060(void (__cdecl* entry)(void*), DWORD stack, void* arg) {
    auto* const thread = static_cast<CrtThreadData*>(crt_calloc_1004ef08(1, sizeof(CrtThreadData)));
    DWORD error = 0;
    if (thread) {
        initialize_thread_defaults(*thread);
        thread->legacyEntry = entry;
        thread->argument = arg;
        const auto handle = CreateThread(nullptr, stack, transport_crt_thread_entry_1004b0d7,
            thread, CREATE_SUSPENDED, &thread->threadId);
        thread->threadHandle = static_cast<DWORD>(reinterpret_cast<std::uintptr_t>(handle));
        if (handle && ResumeThread(handle) != DWORD(-1)) return handle;
        error = GetLastError();
    }
    crt_free_1004be04(thread);
    if (error) map_descriptor_error(error);
    return INVALID_HANDLE_VALUE;
}

void __cdecl transport_thread_entry_10020af0(void* storage) {
    auto* const thread = static_cast<TransportThread*>(storage);
    thread->threadId = GetCurrentThreadId();
    thread->methods->run(thread);
    thread->running = 0;
}

void __fastcall start_transport_thread_10020ad0(TransportThread* thread) {
    thread->handle = begin_transport_crt_thread_1004b060(transport_thread_entry_10020af0, 0, thread);
}
void __fastcall join_transport_thread_10020b10(TransportThread* thread) {
    WaitForSingleObject(thread->handle, INFINITE);
}
BYTE __fastcall is_transport_thread_current_10020b20(TransportThread* thread) {
    return GetCurrentThreadId() == thread->threadId;
}
void __fastcall reject_abstract_transport_run_1004ad3c(TransportThread*) {
    crt_fatal_1004ad09(25);
}
void __fastcall clear_transport_running_10031d20(TransportThread* thread) { thread->running = 0; }
void __fastcall ignore_transport_join_10004d10(TransportThread*) {} // Native single RET.
BYTE __fastcall transport_thread_not_current_10031d30(TransportThread*) { return 0; }
void __fastcall signal_transport_event_10031dd0(TransportThread* thread) {
    SetEvent(thread->event.handle);
}

void destroy_transport_event_1002ff80(TransportEvent&);
void destroy_transport_thread_base_10031d60(TransportThread*);
void destroy_socket_base_10020b90(TransportSocket*);
void destroy_transport_timer_10030c40(TransportTimer*);
void destroy_transport_container_1002fff0(TransportContainer*);
void destroy_transport_10033440(UpdateTransport*);
void __fastcall start_transport_10033610(UpdateTransport*);
void __fastcall stop_transport_10033750(UpdateTransport*);

TransportEvent* __fastcall delete_transport_event_1002ffa0(TransportEvent* event, void*, unsigned flags) {
    destroy_transport_event_1002ff80(*event);
    if (flags & 1) crt_free_1004be04(event);
    return event;
}
TransportThread* __fastcall delete_transport_thread_base_10031d40(TransportThread* thread, void*, unsigned flags) {
    destroy_transport_thread_base_10031d60(thread);
    if (flags & 1) crt_free_1004be04(thread);
    return thread;
}
TransportThread* __fastcall delete_transport_thread_10020b70(TransportThread* thread, void*, unsigned flags) {
    destroy_transport_thread_base_10031d60(thread); // 10033430 is a direct jump to 10031D60.
    if (flags & 1) crt_free_1004be04(thread);
    return thread;
}
TransportThread* __fastcall delete_socket_base_10020b50(TransportThread* thread, void*, unsigned flags) {
    destroy_socket_base_10020b90(reinterpret_cast<TransportSocket*>(thread));
    if (flags & 1) crt_free_1004be04(thread);
    return thread;
}
TransportThread* __fastcall delete_simple_socket_10020d40(TransportThread* thread, void*, unsigned flags) {
    destroy_simple_socket_10020c20(thread);
    if (flags & 1) crt_free_1004be04(thread);
    return thread;
}
TransportThread* __fastcall delete_transport_timer_10030b50(TransportThread* thread, void*, unsigned flags) {
    destroy_transport_timer_10030c40(reinterpret_cast<TransportTimer*>(thread));
    if (flags & 1) crt_free_1004be04(thread);
    return thread;
}
TransportContainer* __fastcall delete_transport_container_1002ffd0(
    TransportContainer* container, void*, unsigned flags) {
    destroy_transport_container_1002fff0(container);
    if (flags & 1) crt_free_1004be04(container);
    return container;
}
UpdateTransport* __fastcall delete_transport_10033410(UpdateTransport* core, void*, unsigned flags) {
    destroy_transport_10033440(core);
    if (flags & 1) crt_free_1004be04(core);
    return core;
}

const TransportEventDelete transport_event_methods_1006a0a4[]{delete_transport_event_1002ffa0};
const TransportContainerDelete transport_container_methods_1006a09c[]{delete_transport_container_1002ffd0};
const TransportThreadMethods transport_thread_base_methods_1006a0e8{
    clear_transport_running_10031d20, ignore_transport_join_10004d10, transport_thread_not_current_10031d30,
    reject_abstract_transport_run_1004ad3c, delete_transport_thread_base_10031d40, signal_transport_event_10031dd0
};
const TransportThreadMethods transport_thread_methods_10069f84{
    start_transport_thread_10020ad0, join_transport_thread_10020b10, is_transport_thread_current_10020b20,
    reject_abstract_transport_run_1004ad3c, delete_transport_thread_10020b70, signal_transport_event_10031dd0
};
void __fastcall run_transport_timer_10031110(TransportThread* thread) {
    auto* const timer = reinterpret_cast<TransportTimer*>(thread);
    timer->tick = GetTickCount();
    do {
        const auto delay = next_transport_timer_delay_100310c0(timer);
        WaitForSingleObjectEx(thread->event.handle, delay, TRUE);
        if (thread->stopped) return;
        pump_transport_timers_10030f50(timer);
    } while (true);
}

void __fastcall run_transport_pump_100339f0(TransportThread* thread) {
    auto* const core = won_api_core_10080ccc;
    do {
        pump_transport_core_100337f0(core, nullptr, 0x14, 0);
    } while (!thread->stopped);
}

void __fastcall run_simple_socket_10021290(TransportThread* thread) {
    while (!thread->stopped) {
        reinterpret_cast<const TransportSocketMethods*>(thread->methods)->pump(thread, nullptr, 0x14);
    }
}

void __fastcall run_socket_base_10020bc0(TransportThread* thread) {
    while (!thread->stopped) {
        reinterpret_cast<const TransportSocketMethods*>(thread->methods)->pump(thread, nullptr, 0x3e8);
    }
}

void __fastcall ignore_socket_op_10020bb0(TransportThread*, void*, TransportSocketOp*) {} // Native RET 4.
void __fastcall ignore_socket_pump_10020bb0(TransportThread*, void*, DWORD) {} // Same native RET 4.
void __fastcall ignore_socket_clear_10002560(TransportThread*) {} // Native single RET.
BYTE __fastcall socket_needs_thread_10020b40(TransportThread*) { return 1; }

const TransportThreadMethods transport_timer_methods_1006a0b8{
    start_transport_thread_10020ad0, join_transport_thread_10020b10, is_transport_thread_current_10020b20,
    run_transport_timer_10031110, delete_transport_timer_10030b50, signal_transport_event_10031dd0
};
const TransportThreadMethods transport_pump_methods_1006a11c{
    start_transport_thread_10020ad0, join_transport_thread_10020b10, is_transport_thread_current_10020b20,
    run_transport_pump_100339f0, delete_transport_thread_10020b70, signal_transport_event_10031dd0
};
const TransportSocketMethods transport_socket_base_methods_10069f54{
    {start_transport_thread_10020ad0, join_transport_thread_10020b10, is_transport_thread_current_10020b20,
     run_socket_base_10020bc0, delete_socket_base_10020b50, signal_transport_event_10031dd0},
    ignore_socket_op_10020bb0, ignore_socket_op_10020bb0, ignore_socket_pump_10020bb0,
    ignore_socket_clear_10002560, socket_needs_thread_10020b40
};
const TransportSocketMethods transport_simple_socket_methods_10069fa0{
    {start_transport_thread_10020ad0, join_transport_thread_10020b10, is_transport_thread_current_10020b20,
     run_simple_socket_10021290, delete_simple_socket_10020d40, signal_transport_event_10031dd0},
    add_simple_socket_op_10020fb0, remove_simple_socket_op_10021070, pump_simple_socket_10021180,
    clear_simple_socket_10020e30, socket_needs_thread_10020b40
};
const TransportMethods transport_methods_1006a10c{
    delete_transport_10033410, start_transport_10033610, stop_transport_10033750
};

void construct_transport_event(TransportEvent& event) {
    event.methods = transport_event_methods_1006a0a4;
    event.handle = CreateEventA(nullptr, FALSE, FALSE, nullptr);
}
void destroy_transport_event_1002ff80(TransportEvent& event) {
    event.methods = transport_event_methods_1006a0a4;
    CloseHandle(event.handle);
}
void construct_transport_thread_base_10031cf0(TransportThread* thread) {
    construct_transport_event(thread->event);
    thread->methods = &transport_thread_base_methods_1006a0e8;
    thread->stopped = 1;
    thread->running = 0;
}
void destroy_transport_thread_base_10031d60(TransportThread* thread) {
    thread->methods = &transport_thread_base_methods_1006a0e8;
    destroy_transport_event_1002ff80(thread->event);
}
void start_transport_thread_if_idle_10031d80(TransportThread* thread) {
    if (!thread->running) {
        const auto* methods = thread->methods;
        thread->stopped = 0;
        thread->running = 1;
        methods->start(thread);
    }
}
void wait_transport_thread_10031df0(TransportThread* thread) {
    if (thread->running) {
        if (thread->running && thread->methods->isCurrent(thread)) return;
        thread->methods->join(thread);
    }
}
void request_transport_thread_stop_10031da0(TransportThread* thread) {
    if (!thread->stopped) {
        const auto* methods = thread->methods;
        thread->stopped = 1;
        methods->signal(thread);
    }
}

void construct_transport_container_1002fef0(TransportContainer* container) {
    InitializeCriticalSection(&container->lock);
    construct_transport_event(container->event);
    try {
        auto* const head = static_cast<TransportListNode*>(framework_allocate_1005c1eb(0x0c));
        head->next = head;
        head->previous = head;
        container->list.head = head;
        container->list.size = 0;
        container->current = nullptr;
        container->methods = transport_container_methods_1006a09c;
        container->draining = 0;
    } catch (...) {
        destroy_transport_event_1002ff80(container->event);
        DeleteCriticalSection(&container->lock);
        throw;
    }
}

template<class Ref>
void release_transport_reference(Ref* object) {
    if (object && InterlockedDecrement(&object->references) <= 0)
        object->methods->destroy(object, nullptr, 1);
}

void release_transport_op(TransportOperation* operation) { release_transport_reference(operation); }

template<class Ref>
struct TransportReference {
    Ref* object;
    explicit TransportReference(Ref* value) : object(value) {
        if (object) InterlockedIncrement(&object->references);
    }
    ~TransportReference() { release_transport_reference(object); }
};

struct TransportSectionLock {
    CRITICAL_SECTION& section;
    bool held = false;
    explicit TransportSectionLock(CRITICAL_SECTION& lock) : section(lock) { enter(); }
    ~TransportSectionLock() { if (held) leave(); }
    void enter() {
        EnterCriticalSection(&section);
        held = true;
    }
    void leave() {
        LeaveCriticalSection(&section);
        held = false;
    }
};

// 10030160 adds a completion to the owner's queue with the list lock held.
void enqueue_transport_completion_10030160(TransportContainer* container, TransportOperation* operation) {
    const TransportSectionLock lock(container->lock);
    if (operation == container->current &&
        (operation->status != transportPending || container->draining)) return;
    auto& list = container->list;
    auto* const head = list.head;
    {
        const TransportReference pending(operation);
        auto* const tail = head->previous;
        auto* const node = ::new (framework_allocate_1005c1eb(sizeof(TransportListNode))) TransportListNode;
        node->next = head;
        node->previous = tail ? tail : node;
        head->previous = node;
        node->previous->next = node;
        if (operation) InterlockedIncrement(&operation->references);
        node->operation = operation;
        ++list.size;
    }
    if (list.size == 1) SetEvent(container->event.handle);
}

// 1002FAC0/10033930: prefer the explicit owner over the running WON core.
void queue_transport_operation_1002fac0(TransportOperation* operation) {
    if (auto* const owner = operation->owner) {
        enqueue_transport_completion_10030160(owner, operation);
    } else if (auto* const core = won_api_core_10080ccc; core && core->started) {
        enqueue_transport_completion_10030160(&core->operations, operation);
    }
}

} // namespace

// 1002FAE0 publishes the result before it drops the operation lock.
void __fastcall finish_transport_operation_1002fae0(TransportOperation* operation, void*, DWORD status) {
    {
        const TransportSectionLock lock(operation->lock);
        if (operation->status != transportPending) return;
        operation->status = status;
        operation->completionReady = 1;
    }
    if (operation->runMode == 1) queue_transport_operation_1002fac0(operation);
}

namespace {

void erase_transport_list_node_1003d910(TransportList& list, TransportListNode* node) {
    node->previous->next = node->next;
    node->next->previous = node->previous;
    release_transport_op(node->operation);
    crt_free_1004be04(node);
    --list.size;
}

// 10012FB0 releases the old owner before retaining the new one.
void assign_transport_operation_10012fb0(TransportOperation*& destination, TransportOperation* source) {
    if (destination == source) return;
    release_transport_op(destination);
    if (source) InterlockedIncrement(&source->references);
    destination = source;
}

void drain_transport_ops_100300c0(TransportContainer* container) {
    container->draining = 1;
    while (container->list.size) {
        assign_transport_operation_10012fb0(container->current, container->list.head->next->operation);
        erase_transport_list_node_1003d910(container->list, container->list.head->next);
        if (container->current->status == transportPending) {
            kill_transport_op_1002faa0(container->current, nullptr, 1);
        }
        complete_transport_op_1002fc30(container->current);
    }
    container->draining = 0;
}

void destroy_transport_list(TransportList& list) {
    auto* const head = list.head;
    for (auto* node = head->next; node != head;) {
        auto* const old = node;
        node = node->next;
        erase_transport_list_node_1003d910(list, old);
    }
    crt_free_1004be04(list.head);
    list.head = nullptr;
    list.size = 0;
}
void destroy_transport_container_1002fff0(TransportContainer* container) {
    container->methods = transport_container_methods_1006a09c;
    try {
        try {
            try {
                drain_transport_ops_100300c0(container);
            } catch (...) {
                release_transport_op(container->current);
                throw;
            }
            release_transport_op(container->current);
        } catch (...) {
            destroy_transport_list(container->list);
            throw;
        }
        destroy_transport_list(container->list);
    } catch (...) {
        destroy_transport_event_1002ff80(container->event);
        DeleteCriticalSection(&container->lock);
        throw;
    }
    destroy_transport_event_1002ff80(container->event);
    DeleteCriticalSection(&container->lock);
}

template <std::size_t Payload>
void construct_transport_tree(TransportTree& tree, BYTE allowEqualKeys) {
    tree.allowEqualKeys = allowEqualKeys;
    auto* const nil = static_cast<TransportSentinel<Payload>*>(
        framework_allocate_1005c1eb(sizeof(TransportSentinel<Payload>)));
    nil->links.parent = nullptr;
    nil->color = 1;
    nil->nil = 0;
    tree.nil = &nil->links;
    nil->nil = 1;
    nil->links.left = nullptr;
    nil->links.right = nullptr;
    auto* const head = static_cast<TransportSentinel<Payload>*>(
        framework_allocate_1005c1eb(sizeof(TransportSentinel<Payload>)));
    head->links.parent = tree.nil;
    head->color = 0;
    head->nil = 0;
    tree.head = &head->links;
    head->links.left = &head->links;
    head->links.right = &head->links;
    tree.size = 0;
}

void construct_transport_timer_10030a30(TransportTimer* timer) {
    construct_transport_thread_base_10031cf0(&timer->thread);
    timer->thread.methods = &transport_thread_methods_10069f84;
    try {
        InitializeCriticalSection(&timer->lock);
        try {
            // Stock copies an unspecified stack byte into the empty allocator and comparator.
            std::memcpy(&timer->pending.compare, &timer->pending.allocator, 1);
            construct_transport_tree<8>(timer->pending, 1);
            try {
                std::memcpy(&timer->ready.allocator, &timer->pending.allocator, 1);
                std::memcpy(&timer->ready.compare, &timer->pending.allocator, 1);
                construct_transport_tree<8>(timer->ready, 1);
            } catch (...) {
                destroy_timer_tree_10030b70(&timer->pending);
                throw;
            }
        } catch (...) {
            DeleteCriticalSection(&timer->lock);
            throw;
        }
    } catch (...) {
        destroy_transport_thread_base_10031d60(&timer->thread);
        throw;
    }
    timer->thread.methods = &transport_timer_methods_1006a0b8;
    timer->tick = 0;
}

struct TransportTimerPayload {
    DWORD tick;
    TransportOperation* operation;
};
static_assert(sizeof(TransportTimerPayload) == 8);

TransportTimerPayload timer_payload(TransportTreeNode* node) {
    TransportTimerPayload payload;
    std::memcpy(&payload, reinterpret_cast<TransportSentinel<8>*>(node)->payload, sizeof(payload));
    return payload;
}

DWORD next_transport_timer_delay_100310c0(TransportTimer* timer) {
    EnterCriticalSection(&timer->lock);
    const auto tick = timer->tick;
    DWORD delay = 9 - tick;
    if (timer->pending.size) {
        const auto deadline = timer_payload(timer->pending.head->left).tick;
        delay = deadline > tick ? deadline - tick : 0;
    }
    LeaveCriticalSection(&timer->lock);
    return delay;
}

// 100230B0 (timer) and 1003E7C0 (socket) test the nil byte, not head identity.
template <std::size_t Payload, bool Left>
TransportTreeNode* transport_tree_extreme(TransportTreeNode* node) {
    auto* child = Left ? node->left : node->right;
    while (!reinterpret_cast<TransportSentinel<Payload>*>(child)->nil) {
        node = child;
        child = Left ? node->left : node->right;
    }
    return node;
}

template <std::size_t Payload>
TransportTreeNode* next_transport_tree_node(TransportTreeNode* node) {
    if (!reinterpret_cast<TransportSentinel<Payload>*>(node->right)->nil)
        return transport_tree_extreme<Payload, true>(node->right);
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return node->right == parent ? node : parent;
}

template <std::size_t Payload>
BYTE& transport_tree_color(TransportTreeNode* node) {
    return reinterpret_cast<TransportSentinel<Payload>*>(node)->color;
}

// 1002FA20/1000C0B0 release the owned reference at timer +0x10 / socket +0x0c.
template <std::size_t Payload, int ReferenceOffset = Payload - sizeof(TransportOperation*)>
void dispose_transport_tree_node(TransportTreeNode* node) {
    if constexpr (ReferenceOffset >= 0) {
        const auto& value = reinterpret_cast<TransportSentinel<Payload>*>(node)->payload;
        TransportOperation* operation;
        std::memcpy(&operation, value + ReferenceOffset, sizeof(operation));
        release_transport_op(operation);
    }
    crt_free_1004be04(node); // 1005C214
}

// 10032B40/10023140 recurse right, save left, then release the value and free the node.
template <std::size_t Payload, int ReferenceOffset = Payload - sizeof(TransportOperation*)>
void erase_transport_subtree(TransportTree& tree, TransportTreeNode* node) {
    while (node != tree.nil) {
        erase_transport_subtree<Payload, ReferenceOffset>(tree, node->right);
        auto* const left = node->left;
        dispose_transport_tree_node<Payload, ReferenceOffset>(node);
        node = left;
    }
}

void replace_transport_tree_link(TransportTree& tree, TransportTreeNode* node,
                                 TransportTreeNode* replacement) {
    if (node == tree.head->parent) tree.head->parent = replacement;
    else if (node == node->parent->left) node->parent->left = replacement;
    else node->parent->right = replacement;
}

// Each rotation leaves the shared nil's temporary parent untouched.
template <bool Left>
void rotate_transport_tree(TransportTree& tree, TransportTreeNode* node) {
    auto& outer = Left ? node->right : node->left;
    auto* const pivot = outer;
    auto& inner = Left ? pivot->left : pivot->right;
    outer = inner;
    if (outer != tree.nil) outer->parent = node;
    pivot->parent = node->parent;
    replace_transport_tree_link(tree, node, pivot);
    inner = node;
    node->parent = pivot;
}

template <std::size_t Payload, bool Left>
bool repair_transport_erase_side(TransportTree& tree, TransportTreeNode*& node) {
    auto* const parent = node->parent;
    auto& siblingLink = Left ? parent->right : parent->left;
    auto* sibling = siblingLink;
    const auto color = transport_tree_color<Payload>;
    if (color(sibling) == 0) {
        color(sibling) = 1;
        color(parent) = 0;
        rotate_transport_tree<Left>(tree, parent);
        sibling = siblingLink;
    }
    auto* const nearChild = Left ? sibling->left : sibling->right;
    auto* const farChild = Left ? sibling->right : sibling->left;
    if (color(nearChild) == 1 && color(farChild) == 1) {
        color(sibling) = 0;
        node = parent;
        return true;
    }
    if (color(farChild) == 1) {
        color(nearChild) = 1;
        color(sibling) = 0;
        rotate_transport_tree<!Left>(tree, sibling);
        sibling = siblingLink;
    }
    color(sibling) = color(parent);
    color(parent) = 1;
    color(Left ? sibling->right : sibling->left) = 1;
    rotate_transport_tree<Left>(tree, parent);
    return false;
}

// 10022B00/10022410 splice the successor itself; the erased node retains its value.
template <std::size_t Payload, int ReferenceOffset = Payload - sizeof(TransportOperation*)>
void erase_transport_tree_node(TransportTree& tree, TransportTreeNode* node,
                               TransportTreeNode* next) {
    TransportTreeNode* replacement;
    const auto color = transport_tree_color<Payload>;
    if (node->left == tree.nil || node->right == tree.nil) {
        replacement = node->left == tree.nil ? node->right : node->left;
        replacement->parent = node->parent; // Includes the leaf sentinel.
        replace_transport_tree_link(tree, node, replacement);
        if (tree.head->left == node) {
            tree.head->left = node->right == tree.nil ? node->parent
                : transport_tree_extreme<Payload, true>(replacement);
        }
        if (tree.head->right == node) {
            tree.head->right = node->left == tree.nil ? node->parent
                : transport_tree_extreme<Payload, false>(replacement);
        }
    } else {
        auto* const successor = next;
        replacement = successor->right;
        node->left->parent = successor;
        successor->left = node->left;
        if (successor == node->right) {
            replacement->parent = successor;
        } else {
            replacement->parent = successor->parent;
            successor->parent->left = replacement;
            successor->right = node->right;
            node->right->parent = successor;
        }
        replace_transport_tree_link(tree, node, successor);
        successor->parent = node->parent;
        const auto originalColor = color(node);
        color(node) = color(successor);
        color(successor) = originalColor;
    }
    if (color(node) == 1) {
        while (replacement != tree.head->parent && color(replacement) == 1) {
            const bool left = replacement == replacement->parent->left;
            if (!(left ? repair_transport_erase_side<Payload, true>(tree, replacement)
                       : repair_transport_erase_side<Payload, false>(tree, replacement))) break;
        }
        color(replacement) = 1;
    }
    dispose_transport_tree_node<Payload, ReferenceOffset>(node);
    --tree.size; // Native releases the value before committing the count change.
}

template <std::size_t Payload, int ReferenceOffset = Payload - sizeof(TransportOperation*)>
TransportTreeNode* erase_transport_tree_range(TransportTree& tree, TransportTreeNode* first,
                                              TransportTreeNode* last) {
    if (tree.size && first == tree.head->left && last == tree.head) {
        erase_transport_subtree<Payload, ReferenceOffset>(tree, tree.head->parent);
        tree.head->parent = tree.nil;
        tree.size = 0;
        tree.head->left = tree.head;
        tree.head->right = tree.head;
        return tree.head->left;
    }
    while (first != last) {
        auto* const erased = first;
        first = next_transport_tree_node<Payload>(first);
        erase_transport_tree_node<Payload, ReferenceOffset>(tree, erased, first);
    }
    return first;
}

template<std::size_t Width>
std::uint32_t transport_tree_key(TransportTreeNode* node) {
    std::uint32_t key;
    std::memcpy(&key, reinterpret_cast<TransportSentinel<Width>*>(node)->payload, sizeof(key));
    return key;
}

template<std::size_t width, class Compare, class Construct>
TransportTreeNode* insert_transport_tree_value(TransportTree& tree, Compare compare, Construct construct) {
    auto* const head = tree.head;
    auto* parent = head;
    bool left = true;
    for (auto* child = head->parent; child != tree.nil;) {
        parent = child;
        left = compare(parent) < 0;
        child = left ? parent->left : parent->right;
    }
    if (!tree.allowEqualKeys && (!left || parent != head->left)) {
        auto* previous = parent;
        if (left) {
            auto* child = parent;
            previous = child->parent;
            while (child == previous->left) {
                child = previous;
                previous = previous->parent;
            }
        }
        if (compare(previous) <= 0) return previous;
    }
    auto* const entry = construct(parent, tree.nil);
    ++tree.size;
    auto* const inserted = &entry->links;
    if (parent == head) {
        head->left = head->parent = head->right = inserted;
    } else if (left) {
        parent->left = inserted;
        if (parent == head->left) head->left = inserted;
    } else {
        parent->right = inserted;
        if (parent == head->right) head->right = inserted;
    }
    const auto color = transport_tree_color<width>;
    auto* node = inserted;
    while (node != head->parent && color(node->parent) == 0) {
        auto* const up = node->parent;
        auto* const grand = up->parent;
        const bool parentLeft = up == grand->left;
        auto* const uncle = parentLeft ? grand->right : grand->left;
        if (color(uncle) == 0) {
            color(up) = color(uncle) = 1;
            color(grand) = 0;
            node = grand;
        } else {
            if (node == (parentLeft ? up->right : up->left)) {
                node = up;
                if (parentLeft) rotate_transport_tree<true>(tree, node);
                else rotate_transport_tree<false>(tree, node);
            }
            color(node->parent) = 1;
            auto* const root = node->parent->parent;
            color(root) = 0;
            if (parentLeft) rotate_transport_tree<false>(tree, root);
            else rotate_transport_tree<true>(tree, root);
        }
    }
    color(head->parent) = 1;
    return inserted;
}

// 100228A0 and 1003E4B0 compare the first payload word as an unsigned key.
template<int ReferenceOffset = -2, class Value>
TransportTreeNode* insert_transport_tree_node(TransportTree& tree, const Value& value) {
    std::uint32_t key;
    std::memcpy(&key, &value, sizeof(key));
    return insert_transport_tree_value<sizeof(Value)>(tree,
        [&](TransportTreeNode* node) {
            const auto other = transport_tree_key<sizeof(Value)>(node);
            return key < other ? -1 : key != other;
        },
        [&](TransportTreeNode* parent, TransportTreeNode* nil) {
            using Node = TransportSentinel<sizeof(Value)>;
            auto* const entry = ::new (framework_allocate_1005c1eb(sizeof(Node))) Node;
            entry->links = {nil, parent, nil};
            entry->color = entry->nil = 0;
            if constexpr (ReferenceOffset != -1) {
                constexpr auto offset = ReferenceOffset == -2 ? sizeof(Value) - sizeof(TransportOperation*) :
                    static_cast<std::size_t>(ReferenceOffset);
                TransportOperation* operation;
                std::memcpy(&operation, reinterpret_cast<const std::byte*>(&value) + offset, sizeof(operation));
                if (operation) InterlockedIncrement(&operation->references);
            }
            std::memcpy(entry->payload, &value, sizeof(value));
            return entry;
        });
}

// 1002FA50 unlinks the saved iterator before clearing its tree pointer.
void remove_timer_operation_1002fa50(TransportOperation* operation) {
    if (auto* const tree = operation->timerTree) {
        auto* const node = operation->timerNode;
        erase_transport_tree_node<8>(*tree, node, next_transport_tree_node<8>(node));
        operation->timerTree = nullptr;
    }
}

// 1002F940 retains both the incoming reference and the pair's value.
void insert_timer_operation_1002f940(TransportOperation* operation, TransportTree& tree, DWORD tick) {
    remove_timer_operation_1002fa50(operation);
    operation->timerTree = &tree;
    const TransportReference input(operation);
    const TransportReference value(input.object);
    operation->timerNode = insert_transport_tree_node(tree, TransportTimerPayload{tick, value.object});
}

// 10032AB0 copies the node's color, then recurses left before right.
TransportTreeNode* copy_timer_node_10032ab0(TransportTree& tree, TransportTreeNode* source,
                                           TransportTreeNode* parent) {
    auto* const original = reinterpret_cast<TransportSentinel<8>*>(source);
    if (original->nil) return tree.nil;
    auto* const entry = ::new (framework_allocate_1005c1eb(sizeof(TransportSentinel<8>))) TransportSentinel<8>;
    entry->links.parent = parent;
    entry->color = original->color;
    entry->nil = 0;
    const auto payload = timer_payload(source);
    if (payload.operation) InterlockedIncrement(&payload.operation->references);
    std::memcpy(entry->payload, &payload, sizeof(payload));
    entry->links.left = entry->links.right = tree.nil;
    entry->links.left = copy_timer_node_10032ab0(tree, source->left, &entry->links);
    entry->links.right = copy_timer_node_10032ab0(tree, source->right, &entry->links);
    return &entry->links;
}

// 10032240 replaces nodes, not the destination's sentinels.
void assign_timer_tree_10032240(TransportTree& destination, const TransportTree& source) {
    erase_transport_tree_range<8>(destination, destination.head->left, destination.head);
    destination.compare = source.compare;
    auto* const head = destination.head;
    auto* const root = copy_timer_node_10032ab0(destination, source.head->parent, head);
    head->parent = root;
    destination.size = source.size;
    head->left = root == destination.nil ? head : transport_tree_extreme<8, true>(root);
    head->right = root == destination.nil ? head : transport_tree_extreme<8, false>(root);
}

void free_transport_tree_sentinels(TransportTree& tree) {
    crt_free_1004be04(tree.head);
    auto* const nil = tree.nil;
    tree.head = nullptr;
    tree.size = 0;
    crt_free_1004be04(nil);
    tree.nil = nullptr;
}

void cancel_transport_timers_10030d20(TransportTimer* timer) {
    EnterCriticalSection(&timer->lock);
    try {
        for (auto* tree : {&timer->pending, &timer->ready}) {
            for (auto* node = tree->head->left; node != tree->head; node = next_transport_tree_node<8>(node)) {
                auto* const operation = timer_payload(node).operation;
                operation->timerTree = nullptr; // 1002FA50 with its erase flag clear.
                kill_transport_op_1002faa0(operation, nullptr, 1);
            }
        }
        TransportTreeNode* result;
        for (auto* tree : {&timer->pending, &timer->ready}) {
            erase_timer_tree_range_10032540(tree, nullptr, &result, tree->head->left, tree->head);
        }
        timer->tick = 0;
    } catch (...) {
        LeaveCriticalSection(&timer->lock);
        throw;
    }
    LeaveCriticalSection(&timer->lock);
}

void __fastcall pump_transport_core_100337f0(UpdateTransport* core, void*, DWORD timeout, int limit) {
    const auto start = GetTickCount();
    DWORD elapsed = 0;
    do {
        auto remaining = timeout - elapsed;
        if (!core->startSocketAndTimer) {
            const auto delay = next_transport_timer_delay_100310c0(&core->timer);
            if (delay < remaining) remaining = delay;
            auto* const socket = &core->socket->thread;
            reinterpret_cast<const TransportSocketMethods*>(socket->methods)->pump(socket, nullptr, remaining);
            pump_transport_timers_10030f50(&core->timer);
            remaining = 0;
        }
        pump_transport_ops_10030280(&core->operations, nullptr, remaining, limit);
        elapsed = GetTickCount() - start;
    } while (elapsed < timeout);
}

void erase_and_free_timer_tree(TransportTree& tree) {
    TransportTreeNode* result;
    erase_timer_tree_range_10032540(&tree, nullptr, &result, tree.head->left, tree.head);
    free_transport_tree_sentinels(tree);
}

void destroy_transport_timer_10030c40(TransportTimer* timer) {
    timer->thread.methods = &transport_timer_methods_1006a0b8;
    try {
        try {
            try {
                cancel_transport_timers_10030d20(timer);
            } catch (...) {
                destroy_timer_tree_10030b70(&timer->ready);
                throw;
            }
            erase_and_free_timer_tree(timer->ready);
        } catch (...) {
            destroy_timer_tree_10030b70(&timer->pending);
            throw;
        }
        erase_and_free_timer_tree(timer->pending);
    } catch (...) {
        DeleteCriticalSection(&timer->lock);
        destroy_transport_thread_base_10031d60(&timer->thread);
        throw;
    }
    DeleteCriticalSection(&timer->lock);
    destroy_transport_thread_base_10031d60(&timer->thread);
}

void construct_socket_base_10020aa0(TransportSocket* socket) {
    construct_transport_thread_base_10031cf0(&socket->thread);
    socket->thread.methods = &transport_thread_methods_10069f84;
    InitializeCriticalSection(&socket->lock);
    socket->thread.methods = &transport_socket_base_methods_10069f54.thread;
    socket->pumpInCaller = 0;
}
void destroy_socket_base_10020b90(TransportSocket* socket) {
    socket->thread.methods = &transport_socket_base_methods_10069f54.thread;
    DeleteCriticalSection(&socket->lock);
    destroy_transport_thread_base_10031d60(&socket->thread);
}
void destroy_simple_socket_10020c20(TransportThread* thread) {
    auto* const simple = reinterpret_cast<TransportSimpleSocket*>(thread);
    thread->methods = &transport_simple_socket_methods_10069fa0.thread;
    try {
        try {
            clear_simple_socket_10020e30(thread);
        } catch (...) {
            destroy_simple_socket_tree_10020d60(&simple->operations);
            throw;
        }
        destroy_simple_socket_tree_10020d60(&simple->operations);
    } catch (...) {
        destroy_socket_base_10020b90(&simple->socket);
        throw;
    }
    destroy_socket_base_10020b90(&simple->socket);
}
TransportSocket* allocate_simple_socket(const BYTE* allocator) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(TransportSimpleSocket));
    if (!storage) return nullptr;
    auto* const simple = ::new (storage) TransportSimpleSocket;
    try {
        construct_socket_base_10020aa0(&simple->socket);
        try {
            if (allocator) simple->operations.allocator = *allocator;
            // 10033610's fallback uses an unspecified stack byte. Do not invent a value.
            std::memcpy(&simple->operations.compare, &simple->operations.allocator, 1);
            construct_transport_tree<4>(simple->operations, 0);
            simple->socket.thread.methods = &transport_simple_socket_methods_10069fa0.thread;
        } catch (...) {
            destroy_socket_base_10020b90(&simple->socket);
            throw;
        }
    } catch (...) {
        crt_free_1004be04(simple);
        throw;
    }
    return &simple->socket;
}
} // namespace

namespace {
struct TrackedTransportOwner {
    CRITICAL_SECTION lock;
    TransportTree byIndex, byOperation;
    BYTE duplicateIndices, duplicateOperations;
};
static_assert(sizeof(TrackedTransportOwner) == 0x44 &&
              offsetof(TrackedTransportOwner, byIndex) == 0x18 &&
              offsetof(TrackedTransportOwner, byOperation) == 0x2c &&
              offsetof(TrackedTransportOwner, duplicateIndices) == 0x40);

struct TrackedTransportRecord {
    TransportOperation* operation;
    TransportTreeNode* reverse;
};
struct TrackedIndexPayload {
    DWORD index;
    TrackedTransportRecord* record;
};
struct TrackedReversePayload {
    TransportOperation* operation;
    TransportTreeNode* forward;
};
static_assert(sizeof(TrackedIndexPayload) == 8 && sizeof(TrackedReversePayload) == 8);

// The tracked owner follows the AsyncOp prefix at +0x44.
TrackedTransportOwner& transport_tracker(TransportOperation* operation) {
    return *reinterpret_cast<TrackedTransportOwner*>(operation + 1);
}

template<class Value>
Value tracked_transport_value(TransportTreeNode* node) {
    Value value;
    std::memcpy(&value, reinterpret_cast<TransportSentinel<sizeof(Value)>*>(node)->payload, sizeof(value));
    return value;
}

TransportTreeNode* find_tracked_transport_node(const TransportTree& tree, DWORD key) {
    auto* found = tree.head;
    for (auto* node = tree.head->parent; node != tree.nil;) {
        const auto candidate = transport_tree_key<8>(node);
        if (candidate >= key) {
            if (candidate == key) found = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return found;
}

void dispose_tracked_transport_record(TrackedTransportRecord* record) {
    if (!record) return;
    release_transport_op(record->operation);
    crt_free_1004be04(record);
}

void erase_tracked_transport_record(TrackedTransportOwner& owner, TransportTreeNode* forward) {
    auto* const record = tracked_transport_value<TrackedIndexPayload>(forward).record;
    auto* const reverse = record->reverse;
    erase_transport_tree_node<8, -1>(owner.byIndex, forward, next_transport_tree_node<8>(forward));
    erase_transport_tree_node<8, 0>(owner.byOperation, reverse, next_transport_tree_node<8>(reverse));
    dispose_tracked_transport_record(record);
}

void __fastcall ignore_transport_op_10004d10(TransportOperation*) {} // Native RET.
void* __fastcall delete_transport_reference_base_100032d0(TransportOperation*, void*, unsigned);
void* __fastcall delete_async_transport_op_1002f8b0(TransportOperation*, void*, unsigned);
const TransportOperationMethods async_transport_methods_1006a08c{
    delete_async_transport_op_1002f8b0, ignore_transport_op_10004d10, ignore_transport_op_10004d10};

void* __fastcall delete_transport_reference_base_100032d0(TransportOperation* operation, void*, unsigned flags) {
    operation->methods = reinterpret_cast<const TransportOperationMethods*>(transport_reference_methods_100687f0);
    if (flags & 1) crt_free_1004be04(operation);
    return operation;
}
} // namespace

const decltype(TransportOperationMethods::destroy) transport_reference_methods_100687f0[]{
    delete_transport_reference_base_100032d0};

TransportOperation* __fastcall construct_async_transport_op_1002f860(TransportOperation* storage) {
    auto* const operation = ::new (storage) TransportOperation;
    operation->references = 0;
    operation->methods = reinterpret_cast<const TransportOperationMethods*>(transport_reference_methods_100687f0);
    InitializeCriticalSection(&operation->lock);
    operation->completion = nullptr;
    operation->methods = &async_transport_methods_1006a08c;
    operation->startTick = 0;
    operation->timeout = INFINITE;
    operation->runMode = 1;
    operation->status = 0x186a4;
    operation->completionReady = operation->killed = 0;
    operation->timerTree = nullptr;
    operation->owner = nullptr;
    return operation;
}

void __fastcall destroy_async_transport_op_1002f8d0(TransportOperation* operation) {
    operation->methods = &async_transport_methods_1006a08c;
    release_transport_reference(operation->completion);
    DeleteCriticalSection(&operation->lock);
    operation->methods = reinterpret_cast<const TransportOperationMethods*>(transport_reference_methods_100687f0);
}

void* __fastcall construct_tracked_transport_owner_10024be0(void* storage) {
    auto& owner = *::new (storage) TrackedTransportOwner;
    InitializeCriticalSection(&owner.lock);
    try {
        // Stock seeds both allocator/comparator bytes from unspecified stack bytes.
        std::memcpy(&owner.byIndex.compare, &owner.byIndex.allocator, 1);
        construct_transport_tree<8>(owner.byIndex, 1);
        try {
            std::memcpy(&owner.byOperation.compare, &owner.byOperation.allocator, 1);
            construct_transport_tree<8>(owner.byOperation, 1);
        } catch (...) {
            free_transport_tree_sentinels(owner.byIndex);
            throw;
        }
        owner.duplicateIndices = 1;
        owner.duplicateOperations = 0;
    } catch (...) {
        DeleteCriticalSection(&owner.lock);
        throw;
    }
    return storage;
}

void __fastcall destroy_tracked_transport_op_10018dd0(TransportOperation* operation) {
    auto& owner = transport_tracker(operation);
    auto& index = owner.byIndex;
    auto& reverse = owner.byOperation;
    for (auto* node = index.head->left; node != index.head; node = next_transport_tree_node<8>(node))
        dispose_tracked_transport_record(tracked_transport_value<TrackedIndexPayload>(node).record);
    erase_transport_tree_range<8, 0>(reverse, reverse.head->left, reverse.head);
    free_transport_tree_sentinels(reverse);
    erase_transport_tree_range<8, -1>(index, index.head->left, index.head);
    free_transport_tree_sentinels(index);
    DeleteCriticalSection(&owner.lock);
    destroy_async_transport_op_1002f8d0(operation);
}

void __fastcall clear_tracked_transport_owner_10030710(void* storage) {
    auto& owner = *static_cast<TrackedTransportOwner*>(storage);
    const TransportSectionLock lock(owner.lock);
    const auto* const head = owner.byIndex.head;
    while (owner.byIndex.head->left != head) {
        auto* const node = owner.byIndex.head->left;
        const auto child = tracked_transport_value<TrackedIndexPayload>(node).record->operation;
        const TransportReference retained(child);
        erase_tracked_transport_record(owner, node);
        kill_transport_op_1002faa0(child, nullptr, 1);
    }
}

void __fastcall clear_tracked_transport_op_10030a20(TransportOperation* operation) {
    clear_tracked_transport_owner_10030710(&transport_tracker(operation));
}

namespace {
struct TrackedTransportMethods {
    TransportOperationMethods operation;
    BYTE (__fastcall* childCompleted)(TransportOperation*, void*, TransportOperation*, DWORD);
};
static_assert(offsetof(TrackedTransportMethods, childCompleted) == 0xc);

void* __fastcall delete_tracked_transport_op_10024bc0(TransportOperation* operation, void*, unsigned flags) {
    destroy_tracked_transport_op_10018dd0(operation);
    if (flags & 1) crt_free_1004be04(operation);
    return operation;
}

BYTE __fastcall ignore_tracked_child_10019d60(TransportOperation*, void*, TransportOperation*, DWORD) {
    return 0;
}

const TrackedTransportMethods tracked_transport_methods_1006a028{
    {delete_tracked_transport_op_10024bc0, ignore_transport_op_10004d10, clear_tracked_transport_op_10030a20},
    ignore_tracked_child_10019d60};
} // namespace

void __fastcall install_tracked_transport_methods_1006a028(TransportOperation* operation) {
    operation->methods = &tracked_transport_methods_1006a028.operation;
}

namespace {
void* __fastcall delete_async_transport_op_1002f8b0(TransportOperation* operation, void*, unsigned flags) {
    destroy_async_transport_op_1002f8d0(operation);
    if (flags & 1) crt_free_1004be04(operation);
    return operation;
}

TransportOperation* __fastcall insert_tracked_transport_op_10030400(
    TrackedTransportOwner* owner, void*, TransportOperation* child, DWORD index) {
    const TransportSectionLock lock(owner->lock);
    const TransportReference retained(child);
    const auto key = reinterpret_cast<DWORD>(child);
    if ((!owner->duplicateIndices &&
         find_tracked_transport_node(owner->byIndex, index) != owner->byIndex.head) ||
        (!owner->duplicateOperations &&
         find_tracked_transport_node(owner->byOperation, key) != owner->byOperation.head)) return child;

    TransportTreeNode* reverse;
    {
        const TransportReference pairValue(child);
        reverse = insert_transport_tree_node<0>(owner->byOperation, TrackedReversePayload{child, owner->byIndex.head});
    }
    auto* record = static_cast<TrackedTransportRecord*>(framework_allocate_1005c1eb(sizeof(TrackedTransportRecord)));
    if (record) {
        if (child) InterlockedIncrement(&child->references);
        ::new (record) TrackedTransportRecord{child, reverse};
    }
    auto* const forward = insert_transport_tree_node<-1>(owner->byIndex, TrackedIndexPayload{index, record});
    std::memcpy(reinterpret_cast<TransportSentinel<8>*>(reverse)->payload + 4, &forward, sizeof(forward));
    return child;
}

BYTE __fastcall remove_tracked_transport_op_100305a0(TrackedTransportOwner* owner, void*, TransportOperation* child) {
    const TransportSectionLock lock(owner->lock);
    const TransportReference retained(child);
    const auto key = reinterpret_cast<DWORD>(child);
    auto* node = find_tracked_transport_node(owner->byOperation, key);
    if (node == owner->byOperation.head) return 0;
    do {
        auto* const next = next_transport_tree_node<8>(node);
        erase_tracked_transport_record(*owner, tracked_transport_value<TrackedReversePayload>(node).forward);
        node = next;
    } while (owner->duplicateOperations && node != owner->byOperation.head && transport_tree_key<8>(node) == key);
    return 1;
}

struct TrackedTransportCompletion {
    TransportCompletion completion;
    TransportOperation* parent;
    DWORD index;
};
static_assert(sizeof(TrackedTransportCompletion) == 0x10);

void* __fastcall delete_tracked_completion_100309a0(TransportCompletion* completion, void*, unsigned flags) {
    auto* const callback = reinterpret_cast<TrackedTransportCompletion*>(completion);
    release_transport_op(callback->parent);
    if (flags & 1) crt_free_1004be04(callback);
    return callback;
}

void __fastcall complete_tracked_child_10030930(TransportCompletion* completion, void*, TransportOperation* child) {
    struct OwnedArgument {
        TransportOperation* operation;
        ~OwnedArgument() { release_transport_op(operation); }
    } argument{child};
    const auto& callback = *reinterpret_cast<TrackedTransportCompletion*>(completion);
    auto* const parent = callback.parent;
    if (parent->status != transportPending ||
        !remove_tracked_transport_op_100305a0(&transport_tracker(parent), nullptr, child)) return;
    using CompleteChild = BYTE (__fastcall*)(TransportOperation*, void*, TransportOperation*, DWORD);
    CompleteChild method;
    std::memcpy(&method, reinterpret_cast<const std::byte*>(parent->methods) + 0xc, sizeof(method));
    method(parent, nullptr, child, callback.index);
}

const TransportCompletionMethods tracked_completion_methods_1006a0ac{
    delete_tracked_completion_100309a0, complete_tracked_child_10030930};
} // namespace

void __fastcall track_transport_child_10030890(
    TransportOperation* parent, void*, TransportOperation* child, DWORD index) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(TrackedTransportCompletion));
    TransportCompletion* completion = nullptr;
    if (storage) {
        if (parent) InterlockedIncrement(&parent->references);
        completion = &(::new (storage) TrackedTransportCompletion{
            {&tracked_completion_methods_1006a0ac, 0}, parent, index})->completion;
    }
    if (child->completion != completion) {
        release_transport_reference(child->completion);
        if (completion) InterlockedIncrement(&completion->references);
        child->completion = completion;
    }
    insert_tracked_transport_op_10030400(&transport_tracker(parent), nullptr, child, index);
}

// 1002FAA0 marks the operation even if completion is deferred.
void __fastcall kill_transport_op_1002faa0(TransportOperation* operation, void*, BYTE finish) {
    operation->killed = 1;
    if (finish) finish_transport_operation_1002fae0(operation, nullptr, transportKilled);
}

// 1002FC30 consumes one ready bit and calls the retained completion outside the lock.
void __fastcall complete_transport_op_1002fc30(TransportOperation* operation) {
    bool hasTimer;
    {
        const TransportSectionLock lock(operation->lock);
        if (!operation->completionReady) return;
        hasTimer = operation->timerTree != nullptr;
        operation->completionReady = 0;
    }
    if (hasTimer) {
        if (auto* const core = won_api_core_10080ccc; core && core->started) {
            const TransportSectionLock lock(core->timer.lock);
            remove_timer_operation_1002fa50(operation);
        }
    }
    operation->methods->complete(operation);
    const TransportReference callback(operation->completion);
    if (auto* const completion = callback.object) {
        // The completion takes ownership of one AsyncOpPtr stack word.
        InterlockedIncrement(&operation->references);
        completion->methods->complete(completion, nullptr, operation);
    }
}

// 1002FD90 sets up queued runs or calls the operation directly in blocking mode.
DWORD __fastcall start_transport_op_1002fd90(TransportOperation* operation, void*, DWORD mode, DWORD timeout) {
    {
        const TransportSectionLock lock(operation->lock);
        if (operation->status == transportPending) return transportPending;
        if (operation->completionReady) return transportAwaitingCompletion;
        operation->status = transportPending;
        operation->killed = 0;
    }
    operation->startTick = GetTickCount();
    operation->timeout = timeout;
    operation->runMode = mode;
    if (mode == 1) {
        queue_transport_operation_1002fac0(operation);
    } else {
        operation->methods->start(operation);
        complete_transport_op_1002fc30(operation);
    }
    return operation->status;
}

namespace {
// 1002FD50/10033950/10030E50: register only finite pending runs.
void run_queued_transport_op_1002fd50(TransportOperation* operation) {
    operation->methods->start(operation);
    if (operation->status != transportPending) return;
    const auto timeout = operation->timeout;
    if (!timeout) {
        finish_transport_operation_1002fae0(operation, nullptr, transportTimedOut);
    } else if (timeout != INFINITE) {
        if (auto* const core = won_api_core_10080ccc; core && core->started) {
            auto& timer = core->timer;
            const TransportSectionLock lock(timer.lock);
            const auto tick = GetTickCount();
            const auto remaining = MAXDWORD - tick;
            if (timeout > remaining) {
                insert_timer_operation_1002f940(operation, timer.ready, timeout - remaining);
            } else {
                insert_timer_operation_1002f940(operation, timer.pending, tick + timeout);
            }
            timer.thread.methods->signal(&timer.thread);
        } else {
            kill_transport_op_1002faa0(operation, nullptr, 1);
        }
    }
}
} // namespace

// 10030280..100303FA. The queue is unlocked while waiting and during operation callbacks.
void __fastcall pump_transport_ops_10030280(TransportContainer* container, void*, DWORD timeout, int limit) {
    TransportSectionLock lock(container->lock);
    const auto start = GetTickCount();
    auto& list = container->list;
    if (limit < 0) limit = static_cast<int>(list.size);
    if (list.size == 0 && timeout) {
        lock.leave();
        WaitForSingleObjectEx(container->event.handle, timeout, TRUE);
        lock.enter();
    }
    while (list.size) {
        assign_transport_operation_10012fb0(container->current, list.head->next->operation);
        erase_transport_list_node_1003d910(list, list.head->next);
        lock.leave();
        if (container->current->status == transportPending) run_queued_transport_op_1002fd50(container->current);
        if (container->current->completionReady) complete_transport_op_1002fc30(container->current);
        lock.enter();
        if (limit > 0 && --limit == 0) break;
        if (timeout && GetTickCount() - start >= timeout) break;
    }
    assign_transport_operation_10012fb0(container->current, nullptr);
}

// 10030F50 expires the old queue before it copies the rollover queue.
void __fastcall pump_transport_timers_10030f50(TransportTimer* timer) {
    const TransportSectionLock lock(timer->lock);
    const auto now = GetTickCount();
    auto& pending = timer->pending;
    if (now < timer->tick) {
        for (auto* node = pending.head->left; node != pending.head; node = next_transport_tree_node<8>(node)) {
            auto* const operation = timer_payload(node).operation;
            operation->timerTree = nullptr;
            finish_transport_operation_1002fae0(operation, nullptr, transportTimedOut);
        }
        assign_timer_tree_10032240(pending, timer->ready);
        erase_transport_tree_range<8>(timer->ready, timer->ready.head->left, timer->ready.head);
    }
    timer->tick = now;
    auto* node = pending.head->left;
    while (node != pending.head) {
        const auto value = timer_payload(node);
        if (value.tick > timer->tick) break;
        value.operation->timerTree = nullptr;
        finish_transport_operation_1002fae0(value.operation, nullptr, transportTimedOut);
        auto* const next = next_transport_tree_node<8>(node);
        erase_transport_tree_node<8>(pending, node, next);
        node = next;
    }
}

namespace {
TransportSocketOp* socket_operation(TransportTreeNode* node) {
    TransportSocketOp* value;
    std::memcpy(&value, reinterpret_cast<TransportSentinel<4>*>(node)->payload, sizeof(value));
    return value;
}

template<bool Upper>
TransportTreeNode* socket_operation_bound(const TransportTree& tree, std::uintptr_t key) {
    auto* bound = tree.head;
    for (auto* node = tree.head->parent; node != tree.nil;) {
        const auto candidate = transport_tree_key<4>(node);
        if (Upper ? key < candidate : key <= candidate) {
            bound = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return bound;
}

// Both socket backends use 10020BE0; a poll result of 0x186A1 leaves the op pending.
bool poll_transport_socket_op_10020be0(TransportSocketOp* socket) {
    auto& operation = socket->operation;
    if (operation.status == transportPending) {
        const auto status = reinterpret_cast<const TransportSocketOpMethods*>(operation.methods)->poll(socket);
        if (status != transportTimedOut) {
            socket->queued = 0;
            finish_transport_operation_1002fae0(&operation, nullptr, status);
        }
        if (operation.status == transportPending) return false;
    }
    socket->queued = 0;
    return true;
}
} // namespace

// 10020FB0 and 10021070 keep the caller's reference until the tree update returns.
void __fastcall add_simple_socket_op_10020fb0(TransportThread* thread, void*, TransportSocketOp* operation) {
    auto& socket = *reinterpret_cast<TransportSimpleSocket*>(thread);
    const TransportSectionLock lock(socket.socket.lock);
    {
        const TransportReference pending(operation ? &operation->operation : nullptr);
        insert_transport_tree_node(socket.operations, pending.object);
    }
    operation->queued = 1;
}

void __fastcall remove_simple_socket_op_10021070(TransportThread* thread, void*, TransportSocketOp* operation) {
    auto& socket = *reinterpret_cast<TransportSimpleSocket*>(thread);
    const TransportSectionLock lock(socket.socket.lock);
    {
        const TransportReference pending(operation ? &operation->operation : nullptr);
        auto& tree = socket.operations;
        const auto key = reinterpret_cast<std::uintptr_t>(pending.object);
        const auto first = socket_operation_bound<false>(tree, key);
        const auto last = socket_operation_bound<true>(tree, key);
        erase_transport_tree_range<4>(tree, first, last);
    }
    operation->queued = 0;
}

// 10021180 drops completed nodes under the lock, then waits outside it.
void __fastcall pump_simple_socket_10021180(TransportThread* thread, void*, DWORD timeout) {
    auto& socket = *reinterpret_cast<TransportSimpleSocket*>(thread);
    auto& tree = socket.operations;
    {
        const TransportSectionLock lock(socket.socket.lock);
        for (auto* node = tree.head->left; node != tree.head;) {
            const bool done = poll_transport_socket_op_10020be0(socket_operation(node));
            auto* const next = next_transport_tree_node<4>(node);
            if (done) erase_transport_tree_node<4>(tree, node, next);
            node = next;
        }
    }
    if (timeout) WaitForSingleObjectEx(thread->event.handle, timeout < 20 ? timeout : 20, TRUE);
}

// 10020E30 cancels in pointer order without clearing the per-operation queue byte.
void __fastcall clear_simple_socket_10020e30(TransportThread* thread) {
    auto& tree = reinterpret_cast<TransportSimpleSocket*>(thread)->operations;
    for (auto* node = tree.head->left; node != tree.head;) {
        const TransportReference pending(&socket_operation(node)->operation);
        kill_transport_op_1002faa0(pending.object, nullptr, 1);
        node = next_transport_tree_node<4>(node);
    }
    erase_transport_tree_range<4>(tree, tree.head->left, tree.head);
}

// 10032540–100325ED: publish the caller's result only after all erasures succeed.
TransportTreeNode** __fastcall erase_timer_tree_range_10032540(
    TransportTree* tree, void*, TransportTreeNode** result, TransportTreeNode* first, TransportTreeNode* last) {
    *result = erase_transport_tree_range<8>(*tree, first, last);
    return result;
}

// 10030B70–10030C37 and 10020D60–10020E27: the inline value-deleting
// wrappers use flag zero, so their only effect is the same owned-reference release.
void __fastcall destroy_timer_tree_10030b70(TransportTree* tree) {
    erase_transport_tree_range<8>(*tree, tree->head->left, tree->head);
    free_transport_tree_sentinels(*tree);
}

void __fastcall destroy_simple_socket_tree_10020d60(TransportTree* tree) {
    erase_transport_tree_range<4>(*tree, tree->head->left, tree->head);
    free_transport_tree_sentinels(*tree);
}

void reset_counted_string_10017be0(SierraCountedString& text) {
    if (text.bytes) {
        auto* const references = reinterpret_cast<BYTE*>(text.bytes) - 1;
        if (*references) --*references;
        else crt_free_1004be04(references);
    }
    text.bytes = nullptr;
    text.length = 0;
    text.capacity = 0;
}

void grow_counted_string_10017af0(SierraCountedString& text, std::uint32_t length) {
    auto capacity = length | 0x1f;
    if (capacity > 0xfffffffd) capacity = length;
    const auto allocate = [](std::uint32_t count) {
        return static_cast<char*>(framework_allocate_1005c1eb(count + 2 <= 0x7fffffff ? count + 2 : 0));
    };
    char* buffer;
    try {
        buffer = allocate(capacity);
    } catch (...) {
        capacity = length;
        buffer = allocate(capacity);
    }
    const auto oldLength = text.length;
    if (oldLength) std::memcpy(buffer + 1, text.bytes, oldLength);
    reset_counted_string_10017be0(text);
    text.bytes = buffer + 1;
    buffer[0] = 0;
    text.capacity = capacity;
    text.length = oldLength;
    text.bytes[oldLength] = '\0';
}

void assign_transport_text(SierraCountedString& text, const char* bytes, std::uint32_t length) {
    if (length > 0xfffffffd) throw_transport_string_length_10056720();
    text.length = 0;
    if (!length) {
        reset_counted_string_10017be0(text);
        return;
    }
    if (text.bytes && static_cast<BYTE>(text.bytes[-1])) {
        grow_counted_string_10017af0(text, length);
    } else if (text.capacity > 0x1f || text.capacity < length) {
        reset_counted_string_10017be0(text);
        grow_counted_string_10017af0(text, length);
    }
    std::memcpy(text.bytes, bytes, length);
    text.length = length;
    text.bytes[length] = '\0';
}

DWORD __cdecl crt_time_1004ad45(DWORD*);

namespace {

constexpr int nativeStreamSocket = 0;
constexpr int nativeDatagramSocket = 1;
constexpr DWORD nativeSocketNotOpen = 0x186af;
constexpr DWORD nativeSocketShortDatagram = 0x186b0;
constexpr DWORD nativeSocketReceiveClosed = 0x186b3;

template<class Counter>
void add_native_socket_stat(Counter& counter, int delta) {
    if (!socket_stats_enabled_10080814) return;
    TransportSectionLock lock(socket_stats_lock_100807f0);
    counter += static_cast<Counter>(delta);
}

DWORD native_socket_time() {
    return crt_time_1004ad45(nullptr);
}

DWORD native_socket_error_1001d5a0() {
    const int error = WSAGetLastError();
    return error == WSAEWOULDBLOCK || error == WSAEINPROGRESS ? transportTimedOut : DWORD(error);
}

void close_native_socket_handle_1001e060(TransportNativeSocketHeader& socket) {
    if (socket.handle != INVALID_SOCKET) {
        shutdown(socket.handle, SD_SEND);
        if (closesocket(socket.handle) != 0 && native_socket_error_1001d5a0() == transportTimedOut) {
            const linger abortive{1, 0};
            setsockopt(socket.handle, SOL_SOCKET, SO_LINGER,
                       reinterpret_cast<const char*>(&abortive), sizeof(abortive));
            closesocket(socket.handle);
        }
        socket.handle = INVALID_SOCKET;
        add_native_socket_stat(socket_handle_count_1008081c, -1);
    }
    socket.connectStarted = 0;
    socket.opened = 0;
}

void close_native_socket_1001e120(TransportNativeSocketHeader& socket) {
    if (socket.closeCallback) socket.closeCallback(&socket);
    TransportSectionLock lock(socket.lock);
    socket.methods->closing(&socket);
    close_native_socket_handle_1001e060(socket);
}

void disconnect_native_socket_1001dfd0(TransportNativeSocketHeader& socket) {
    TransportSectionLock lock(socket.lock);
    const sockaddr_in empty{};
    if (socket.kind == nativeStreamSocket ||
        connect(socket.handle, reinterpret_cast<const sockaddr*>(&empty), sizeof(empty)) != 0)
        close_native_socket_1001e120(socket);
}

DWORD open_native_socket_1001d690(TransportNativeSocketHeader& socket) {
    TransportSectionLock lock(socket.lock);
    if (socket.handle != INVALID_SOCKET) close_native_socket_1001e120(socket);
    socket.opened = 1;
    if (socket.kind == nativeStreamSocket) socket.handle = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (socket.kind == nativeDatagramSocket) socket.handle = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (socket.handle == INVALID_SOCKET) return native_socket_error_1001d5a0();
    add_native_socket_stat(socket_handle_count_1008081c, 1);
    if (socket.kind == nativeStreamSocket) {
        const linger disabled{};
        if (setsockopt(socket.handle, SOL_SOCKET, SO_LINGER,
                       reinterpret_cast<const char*>(&disabled), sizeof(disabled)) == SOCKET_ERROR)
            return native_socket_error_1001d5a0();
    }
    if (socket.kind == nativeDatagramSocket) {
        const int enabled = 1;
        if (setsockopt(socket.handle, SOL_SOCKET, SO_BROADCAST,
                       reinterpret_cast<const char*>(&enabled), sizeof(enabled)) == SOCKET_ERROR)
            return native_socket_error_1001d5a0();
    }
    u_long nonblocking = 1;
    if (ioctlsocket(socket.handle, FIONBIO, &nonblocking) == SOCKET_ERROR)
        return native_socket_error_1001d5a0();
    socket.methods->opened(&socket);
    return 0;
}

TransportNativeSocketHeader* __fastcall delete_native_socket_base_100032d0(
    TransportNativeSocketHeader*, void*, unsigned);
const decltype(TransportNativeSocketMethods::destroy) native_socket_base_methods_100687f0 =
    delete_native_socket_base_100032d0;

void restore_native_socket_base(TransportNativeSocketHeader& socket) {
    socket.methods = reinterpret_cast<const TransportNativeSocketMethods*>(&native_socket_base_methods_100687f0);
}

TransportNativeSocketHeader* __fastcall delete_native_socket_base_100032d0(
    TransportNativeSocketHeader* socket, void*, unsigned flags) {
    restore_native_socket_base(*socket);
    if (flags & 1) crt_free_1004be04(socket);
    return socket;
}

// These three hooks share the native RET at 10004D10.
void __fastcall native_socket_hook_10004d10(TransportNativeSocketHeader*) {}
TransportNativeSocketHeader* __fastcall delete_native_socket_1001d210(
    TransportNativeSocketHeader*, void*, unsigned);

TransportNativeSocketHeader* __fastcall create_native_socket_same_kind_1001d1b0(
    const TransportNativeSocketHeader* socket) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(TransportNativeSocketHeader));
    if (!storage) return nullptr;
    try {
        return construct_native_socket_1001d0d0(storage, nullptr, socket->kind);
    } catch (...) {
        crt_free_1004be04(storage);
        throw;
    }
}

const TransportNativeSocketMethods native_socket_methods_10069ea8{
    delete_native_socket_1001d210, native_socket_hook_10004d10, native_socket_hook_10004d10,
    native_socket_hook_10004d10, create_native_socket_same_kind_1001d1b0
};

void destroy_native_socket_members(TransportNativeSocketHeader& socket) {
    auto* const head = socket.queueHead;
    for (auto* node = head->next; node != head;) {
        auto* const next = node->next;
        crt_free_1004be04(node);
        node = next;
    }
    crt_free_1004be04(head);
    socket.queueHead = nullptr;
    socket.queueSize = 0;
    reset_counted_string_10017be0(socket.peer.host);
    DeleteCriticalSection(&socket.lock);
    restore_native_socket_base(socket);
}

struct NativeSocketMemberCleanup {
    TransportNativeSocketHeader& socket;
    ~NativeSocketMemberCleanup() { destroy_native_socket_members(socket); }
};
struct NativeSocketHostCleanup {
    NativeSocketOwnedObject* const& owner;
    ~NativeSocketHostCleanup() noexcept(false) {
        if (owner && InterlockedDecrement(&owner->references) <= 0)
            (*owner->methods)(owner, nullptr, 1);
    }
};

// 1001D230 destroys the queued payloads before erasing their list nodes.
TransportNativeSocketHeader* __fastcall delete_native_socket_1001d210(
    TransportNativeSocketHeader* socket, void*, unsigned flags) {
    socket->methods = &native_socket_methods_10069ea8;
    {
        NativeSocketMemberCleanup members{*socket};
        NativeSocketHostCleanup host{socket->hostOwner};
        close_native_socket_1001e120(*socket);
        const auto* const head = socket->queueHead;
        for (auto* node = head->next; node != head; node = node->next)
            if (auto* payload = node->operation) (*payload->methods)(payload, nullptr, 1);
        add_native_socket_stat(socket_owner_count_10080818, -1);
    }
    if (flags & 1) crt_free_1004be04(socket);
    return socket;
}

} // namespace

TransportNativeSocketHeader* __fastcall construct_native_socket_1001d0d0(void* storage, void*, int kind) {
    auto* const socket = ::new (storage) TransportNativeSocketHeader;
    socket->references = 0;
    restore_native_socket_base(*socket);
    InitializeCriticalSection(&socket->lock);
    socket->peer.keepHostName = 0;
    socket->peer.host = {
        static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&socket->peer) >> 24), nullptr, 0, 0
    };
    socket->peer.address = {};
    socket->peer.valid = 0;
    socket->queueAllocator = static_cast<BYTE>(kind);
    try {
        auto* const head = ::new (framework_allocate_1005c1eb(sizeof(NativeSocketQueueNode))) NativeSocketQueueNode;
        head->next = head;
        head->previous = head;
        socket->queueHead = head;
    } catch (...) {
        reset_counted_string_10017be0(socket->peer.host);
        DeleteCriticalSection(&socket->lock);
        throw;
    }
    socket->queueSize = 0;
    socket->hostOwner = nullptr;
    socket->methods = &native_socket_methods_10069ea8;
    socket->handle = INVALID_SOCKET;
    socket->mode = 4;
    socket->kind = kind;
    socket->connectStarted = 0;
    socket->opened = 0;
    socket->closeCallback = nullptr;
    socket->sendErrorSince = 0;
    socket->lastReceive = native_socket_time();
    add_native_socket_stat(socket_owner_count_10080818, 1);
    return socket;
}

DWORD __fastcall bind_native_socket_1001d870(TransportNativeSocketHeader* socket, void*, USHORT port, BYTE reuse) {
    TransportSectionLock lock(socket->lock);
    if (socket->handle == INVALID_SOCKET)
        if (const auto status = open_native_socket_1001d690(*socket)) return status;
    if (reuse) {
        const int enabled = 1;
        if (setsockopt(socket->handle, SOL_SOCKET, SO_REUSEADDR,
                       reinterpret_cast<const char*>(&enabled), sizeof(enabled)) != 0)
            return native_socket_error_1001d5a0();
    }
    sockaddr_in local{};
    if (socket->kind == nativeStreamSocket || socket->kind == nativeDatagramSocket) {
        local.sin_family = AF_INET;
        local.sin_addr.s_addr = htonl(default_bind_address_10080810);
        local.sin_port = htons(port);
    }
    return bind(socket->handle, reinterpret_cast<const sockaddr*>(&local), sizeof(local)) != 0
        ? native_socket_error_1001d5a0() : 0;
}

DWORD __fastcall connect_native_socket_1001d9c0(
    TransportNativeSocketHeader* socket, void*, const TransportNativeSocketAddress* endpoint) {
    TransportSectionLock lock(socket->lock);
    if (socket->kind == nativeStreamSocket && socket->connectStarted)
        disconnect_native_socket_1001dfd0(*socket);
    if (socket->handle == INVALID_SOCKET) {
        if (const auto status = open_native_socket_1001d690(*socket)) return status;
        if (default_bind_address_10080810)
            if (const auto status = bind_native_socket_1001d870(socket, nullptr, 0, 0)) return status;
    }
    socket->peer.keepHostName = endpoint->keepHostName;
    if (&socket->peer != endpoint)
        assign_transport_text(socket->peer.host, endpoint->host.bytes, endpoint->host.length);
    socket->peer.address = endpoint->address;
    socket->peer.valid = endpoint->valid;
    socket->connectStarted = 1;
    return connect(socket->handle, reinterpret_cast<const sockaddr*>(&endpoint->address), sizeof(endpoint->address))
        == SOCKET_ERROR ? native_socket_error_1001d5a0() : 0;
}

namespace {
// 1001DCE0 and 1001DC30 differ only in the select set.
void wait_native_socket_ready(TransportNativeSocketHeader* socket, DWORD milliseconds, bool writable) {
    if (!milliseconds) return;
    SOCKET handle;
    {
        TransportSectionLock lock(socket->lock);
        handle = socket->handle;
        if (handle == INVALID_SOCKET) return;
    }
    fd_set handles;
    handles.fd_count = 1;
    handles.fd_array[0] = handle;
    const timeval timeout{static_cast<LONG>(milliseconds / 1000),
                          static_cast<LONG>(milliseconds % 1000 * 1000)};
    select(FD_SETSIZE, writable ? nullptr : &handles, writable ? &handles : nullptr, nullptr, &timeout);
}
} // namespace

void __fastcall wait_native_socket_readable_1001dce0(
    TransportNativeSocketHeader* socket, void*, DWORD milliseconds) {
    wait_native_socket_ready(socket, milliseconds, false);
}

DWORD __fastcall send_native_socket_1001dd90(
    TransportNativeSocketHeader* socket, void*, const char* bytes, int size, int* transferred) {
    TransportSectionLock lock(socket->lock);
    if (socket->handle == INVALID_SOCKET) return nativeSocketNotOpen;
    const int count = send(socket->handle, bytes, size, 0);
    if (count < 0) {
        if (!socket->sendErrorSince) socket->sendErrorSince = native_socket_time();
        return native_socket_error_1001d5a0();
    }
    socket->sendErrorSince = 0;
    add_native_socket_stat(socket_bytes_sent_10080820, count);
    if (transferred) *transferred = count;
    if (count >= size) return 0;
    return socket->kind == nativeDatagramSocket ? nativeSocketShortDatagram : transportTimedOut;
}

DWORD __fastcall receive_native_socket_1001deb0(
    TransportNativeSocketHeader* socket, void*, char* bytes, int size, int* transferred) {
    TransportSectionLock lock(socket->lock);
    if (socket->handle == INVALID_SOCKET) return nativeSocketNotOpen;
    const int count = recv(socket->handle, bytes, size, 0);
    if (count < 0) return native_socket_error_1001d5a0();
    if (!count) return nativeSocketReceiveClosed;
    add_native_socket_stat(socket_bytes_received_10080828, count);
    socket->lastReceive = native_socket_time();
    if (transferred) *transferred = count;
    return count != size && socket->kind == nativeStreamSocket ? transportTimedOut : 0;
}

namespace {
struct TransportStreamSocket {
    TransportNativeSocketHeader base;
    TransportCompletion* owners[4];
    TransportOperation* pending[3];
    BYTE queueAllocator;
    TransportListNode* queueHead;
    DWORD queueSize;
};
static_assert(sizeof(TransportStreamSocket) == 0x98 &&
    offsetof(TransportStreamSocket, owners) == 0x70 && offsetof(TransportStreamSocket, pending) == 0x80 &&
    offsetof(TransportStreamSocket, queueAllocator) == 0x8c &&
    offsetof(TransportStreamSocket, queueHead) == 0x90);

TransportStreamSocket& stream_socket(TransportNativeSocketHeader* base) {
    return *reinterpret_cast<TransportStreamSocket*>(base);
}

void release_socket_owner(NativeSocketOwnedObject* owner) {
    if (owner && InterlockedDecrement(&owner->references) <= 0)
        (*owner->methods)(owner, nullptr, 1);
}

template<class Ref>
void assign_stream_reference(Ref*& slot, Ref* value) {
    if (slot == value) return;
    release_transport_reference(slot);
    if (value) InterlockedIncrement(&value->references);
    slot = value;
}

// 1001B7E0 unlinks before releasing the operation and decrements the count after freeing.
void erase_stream_queue(TransportStreamSocket& socket) {
    auto* const head = socket.queueHead;
    for (auto* node = head->next; node != head;) {
        auto* const next = node->next;
        node->previous->next = next;
        next->previous = node->previous;
        release_transport_op(node->operation);
        crt_free_1004be04(node);
        --socket.queueSize;
        node = next;
    }
}

void __fastcall close_stream_socket_ops_1001fb70(TransportNativeSocketHeader* base) {
    auto& socket = stream_socket(base);
    for (unsigned i = 0; i != 2; ++i) {
        if (auto* const operation = socket.pending[i]) {
            auto& completion = operation->completion;
            assign_stream_reference(completion, socket.owners[2 - i]);
            kill_transport_op_1002faa0(socket.pending[i], nullptr, 1);
            assign_stream_reference(socket.pending[i], static_cast<TransportOperation*>(nullptr));
            if (i == 1 && socket.owners[1]) {
                release_transport_reference(socket.owners[1]);
                socket.owners[1] = nullptr;
            }
        }
    }
    for (auto* node = socket.queueHead->next; node != socket.queueHead; node = node->next)
        kill_transport_op_1002faa0(node->operation, nullptr, 1);
    if (auto* const operation = socket.pending[2]) {
        kill_transport_op_1002faa0(operation, nullptr, 1);
        if (auto* const live = socket.pending[2]) {
            release_transport_op(live);
            socket.pending[2] = nullptr;
        }
    }
    erase_stream_queue(socket);
}

void __fastcall reset_stream_socket_ops_1001fc90(TransportNativeSocketHeader* base) {
    for (auto& slot : stream_socket(base).owners) {
        if (auto* const owner = slot) {
            release_transport_reference(owner);
            slot = nullptr;
        }
    }
}

// 10019050 and 1001F1C0 release the derived queue and references before the base.
TransportNativeSocketHeader* __fastcall delete_stream_socket_1001e240(
    TransportNativeSocketHeader* base, void*, unsigned flags) {
    auto& socket = stream_socket(base);
    erase_stream_queue(socket);
    crt_free_1004be04(socket.queueHead);
    socket.queueHead = nullptr;
    socket.queueSize = 0;
    for (unsigned i = 3; i != 0; --i) release_transport_op(socket.pending[i - 1]);
    for (unsigned i = 4; i != 0; --i) release_transport_reference(socket.owners[i - 1]);
    return delete_native_socket_1001d210(base, nullptr, flags);
}

TransportNativeSocketHeader* __fastcall delete_stream_socket_base_1001f1a0(
    TransportNativeSocketHeader* base, void* unused, unsigned flags) {
    return delete_stream_socket_1001e240(base, unused, flags);
}

TransportNativeSocketHeader* construct_stream_socket(void* storage, int kind, bool http);

template<bool http>
TransportNativeSocketHeader* __fastcall create_stream_socket(const TransportNativeSocketHeader* socket) {
    void* const storage = framework_allocate_1005c1eb(sizeof(TransportStreamSocket));
    if (!storage) return nullptr;
    try {
        return construct_stream_socket(storage, socket->kind, http);
    } catch (...) {
        crt_free_1004be04(storage);
        throw;
    }
}

const TransportNativeSocketMethods stream_socket_methods_10069ef4{
    delete_stream_socket_base_1001f1a0, native_socket_hook_10004d10, close_stream_socket_ops_1001fb70,
    reset_stream_socket_ops_1001fc90, create_stream_socket<false>
};
const TransportNativeSocketMethods http_socket_methods_10069ec0{
    delete_stream_socket_1001e240, native_socket_hook_10004d10, close_stream_socket_ops_1001fb70,
    reset_stream_socket_ops_1001fc90, create_stream_socket<true>
};

// 1001F090 constructs the stream owner; 1001E220 changes only its method table.
TransportNativeSocketHeader* construct_stream_socket(void* storage, int kind, bool http) {
    auto& socket = *::new (storage) TransportStreamSocket;
    construct_native_socket_1001d0d0(&socket.base, nullptr, kind);
    for (auto& owner : socket.owners) owner = nullptr;
    for (auto& operation : socket.pending) operation = nullptr;
    socket.queueAllocator = static_cast<BYTE>(kind);
    try {
        auto* const head = ::new (framework_allocate_1005c1eb(sizeof(TransportListNode))) TransportListNode;
        head->next = head;
        head->previous = head;
        socket.queueHead = head;
    } catch (...) {
        delete_native_socket_1001d210(&socket.base, nullptr, 0);
        throw;
    }
    socket.queueSize = 0;
    socket.base.methods = &stream_socket_methods_10069ef4;
    if (http) socket.base.methods = &http_socket_methods_10069ec0;
    return &socket.base;
}
} // namespace

TransportNativeSocketHeader* __fastcall construct_http_socket_1001e220(void* storage, void*, int kind) {
    return construct_stream_socket(storage, kind, true);
}

namespace {

TransportString default_version_path_10080cb8;
BYTE version_path_guard_10080cc8;
BYTE version_file_written_10080cd0;

void __cdecl destroy_default_version_path_100338e0() {
    reset_counted_string_10017be0(default_version_path_10080cb8);
}
} // namespace

const SierraCountedString& __cdecl transport_version_path_10033870() {
    if (!(version_path_guard_10080cc8 & 1)) {
        version_path_guard_10080cc8 |= 1;
        default_version_path_10080cb8.bytes = nullptr;
        default_version_path_10080cb8.length = 0;
        default_version_path_10080cb8.capacity = 0;
        crt_atexit_10049414(destroy_default_version_path_100338e0);
    }
    return won_api_core_10080ccc ? won_api_core_10080ccc->versionPath : default_version_path_10080cb8;
}

struct CountedStartupText : SierraCountedString {};
void initialize_http_proxy_10029df0();
const SierraCountedString& http_proxy_address_10080c80();

// These providers own the socket operations and the request and response protocol.
DWORD __fastcall receive_http_line_1001e670(
    TransportNativeSocketHeader*, void*, NativeSocketOwnedObject**, DWORD);
int __cdecl crt_scan_text_1004b31f(const char*, const char*, ...);
struct CrtCalendarTime {
    std::int32_t second, minute, hour, day, month, year, weekday, yearDay, daylight;
};
static_assert(sizeof(CrtCalendarTime) == 0x24 && offsetof(CrtCalendarTime, daylight) == 0x20 &&
              offsetof(CrtThreadData, wideTimeBuffer) == 0x40);
std::int32_t crt_timezone_1007e8e0 = 28800;
std::int32_t crt_daylight_1007e8e4 = 1;
std::int32_t crt_daylight_bias_1007e8e8 = -3600;
int crt_system_timezone_100835d8;
TIME_ZONE_INFORMATION crt_timezone_rules_100835e0;
char* __cdecl crt_get_environment_10054fcd(const char*);
int __cdecl crt_is_daylight_1005265a(const CrtCalendarTime*);

std::int32_t __cdecl crt_decimal_100494e0(const char* text) {
    while (float_character_type(static_cast<BYTE>(*text), C1_SPACE)) ++text;
    const bool negative = *text == '-';
    if (negative || *text == '+') ++text;
    std::uint32_t value = 0;
    for (auto byte = static_cast<BYTE>(*text); float_character_type(byte, C1_DIGIT);
         byte = static_cast<BYTE>(*++text)) {
        value = value * 10 + byte - '0';
    }
    return static_cast<std::int32_t>(negative ? 0u - value : value);
}

namespace {
constexpr int crt_month_end_1007fb50[]{-1, 30, 58, 89, 119, 150, 180, 211, 242, 272, 303, 333, 364};
constexpr int crt_leap_month_end_1007fb1c[]{-1, 30, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365};

struct TimezoneTransition {
    int year = -1;
    int day;
    int millis;
};
static_assert(sizeof(TimezoneTransition) == 12);
TimezoneTransition daylight_begin_1007fb00{};
TimezoneTransition daylight_end_1007fb10{};

// 10052827 caches a fixed date or the nth weekday of the month.
void cache_timezone_transition(TimezoneTransition& result, bool begins, int year, const SYSTEMTIME& rule) {
    const auto* const monthEnd = (year & 3) ? crt_month_end_1007fb50 : crt_leap_month_end_1007fb1c;
    int day = monthEnd[rule.wMonth - 1] + rule.wDay;
    if (!rule.wYear) {
        const int first = monthEnd[rule.wMonth - 1] + 1;
        const int firstWeekday = (year * 365 + ((year - 1) >> 2) + first - 0x63db) % 7;
        day = first + 7 * rule.wDay + rule.wDayOfWeek - firstWeekday;
        if (firstWeekday <= rule.wDayOfWeek) day -= 7;
        if (rule.wDay == 5 && day > monthEnd[rule.wMonth]) day -= 7;
    }
    auto seconds = (static_cast<std::uint32_t>(rule.wHour) * 60 + rule.wMinute) * 60 + rule.wSecond;
    if (!begins) seconds += static_cast<std::uint32_t>(crt_daylight_bias_1007e8e8);
    auto millis = static_cast<int>(seconds * 1000 + rule.wMilliseconds);
    if (!begins) {
        constexpr int dayMillis = 86400000;
        if (millis < 0) {
            --day;
            millis += dayMillis;
        } else if (millis >= dayMillis) {
            ++day;
            millis -= dayMillis;
        }
    }
    result = {year, day, millis};
}

int classify_daylight(const CrtCalendarTime& date) {
    auto& begin = daylight_begin_1007fb00;
    auto& end = daylight_end_1007fb10;
    if (date.year != begin.year || date.year != end.year) {
        constexpr SYSTEMTIME spring{0, 4, 0, 1, 2, 0, 0, 0};
        constexpr SYSTEMTIME autumn{0, 10, 0, 5, 2, 0, 0, 0};
        cache_timezone_transition(begin, true, date.year,
            crt_system_timezone_100835d8 ? crt_timezone_rules_100835e0.DaylightDate : spring);
        cache_timezone_transition(end, false, date.year,
            crt_system_timezone_100835d8 ? crt_timezone_rules_100835e0.StandardDate : autumn);
    }
    const auto day = date.yearDay;
    if (begin.day < end.day) {
        if (day < begin.day || day > end.day) return 0;
        if (day > begin.day && day < end.day) return 1;
    } else {
        if (day < end.day || day > begin.day) return 1;
        if (day > end.day && day < begin.day) return 0;
    }
    const auto seconds = (static_cast<std::uint32_t>(date.hour) * 60 + date.minute) * 60 + date.second;
    const auto millis = static_cast<std::int32_t>(seconds * 1000);
    return day == begin.day ? millis >= begin.millis : millis < end.millis;
}

std::int32_t crt_time_add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

std::int32_t crt_time_subtract(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}

volatile std::uint32_t timezone_once_10083690;
char* previous_timezone_1008368c;
char timezone_standard_name_1007e8ec[64] = "PST";
char timezone_daylight_name_1007e92c[64] = "PDT";
char* timezone_names_1007e96c[2]{timezone_standard_name_1007e8ec, timezone_daylight_name_1007e92c};

// 10052430 applies the Win32 bias and names when private TZ is absent.
void apply_system_timezone() {
    auto& info = crt_timezone_rules_100835e0;
    if (GetTimeZoneInformation(&info) == TIME_ZONE_ID_INVALID) return;
    auto bias = static_cast<std::uint32_t>(info.Bias);
    if (info.StandardDate.wMonth) bias += static_cast<std::uint32_t>(info.StandardBias);
    crt_timezone_1007e8e0 = static_cast<std::int32_t>(bias * 60);
    crt_system_timezone_100835d8 = 1;
    crt_daylight_1007e8e4 = info.DaylightDate.wMonth && info.DaylightBias;
    crt_daylight_bias_1007e8e8 = crt_daylight_1007e8e4
        ? static_cast<std::int32_t>((static_cast<std::uint32_t>(info.DaylightBias) - info.StandardBias) * 60) : 0;

    const wchar_t* const names[]{info.StandardName, info.DaylightName};
    for (unsigned i = 0; i != 2; ++i) {
        BOOL defaulted;
        auto* const name = timezone_names_1007e96c[i];
        const auto written = WideCharToMultiByte(crt_locale_page_10083474, 0x220, names[i], -1, name, 63,
                                                nullptr, &defaulted);
        name[written && !defaulted ? 63 : 0] = '\0';
    }
}

// 10052569 recognizes three-letter names followed by hour, minute and second fields.
void apply_environment_timezone(const char* text) {
    auto* const standard = timezone_names_1007e96c[0];
    std::strncpy(standard, text, 3);
    standard[3] = '\0';
    auto* cursor = text + 3;
    const bool negative = *cursor == '-';
    if (negative) ++cursor;
    auto seconds = static_cast<std::uint32_t>(crt_decimal_100494e0(cursor)) * 3600;
    const auto isDigit = [](char digit) { return digit >= '0' && digit <= '9'; };
    while (*cursor == '+' || isDigit(*cursor)) ++cursor;
    if (*cursor == ':') {
        ++cursor;
        seconds += static_cast<std::uint32_t>(crt_decimal_100494e0(cursor)) * 60;
        while (isDigit(*cursor)) ++cursor;
        if (*cursor == ':') {
            ++cursor;
            seconds += static_cast<std::uint32_t>(crt_decimal_100494e0(cursor));
            while (isDigit(*cursor)) ++cursor;
        }
    }
    crt_timezone_1007e8e0 = static_cast<std::int32_t>(negative ? 0u - seconds : seconds);
    crt_daylight_1007e8e4 = static_cast<signed char>(*cursor);
    auto* const daylight = timezone_names_1007e96c[1];
    if (*cursor) {
        std::strncpy(daylight, cursor, 3);
        daylight[3] = '\0';
    } else {
        daylight[0] = '\0';
    }
}

void configure_timezone_100523d3() {
    crt_lock_1004cefe(12);
    daylight_end_1007fb10.year = -1;
    daylight_begin_1007fb00.year = -1;
    crt_system_timezone_100835d8 = 0;
    const auto* const text = crt_get_environment_10054fcd("TZ");
    if (!text) {
        crt_unlock_1004cf5f(12);
        apply_system_timezone();
        return;
    }
    if (!*text || (previous_timezone_1008368c && std::strcmp(text, previous_timezone_1008368c) == 0)) {
        crt_unlock_1004cf5f(12);
        return;
    }
    crt_free_1004be04(previous_timezone_1008368c);
    const auto length = std::strlen(text) + 1;
    previous_timezone_1008368c = static_cast<char*>(crt_allocate_1004bd78(length));
    if (previous_timezone_1008368c) std::memcpy(previous_timezone_1008368c, text, length);
    const bool saved = previous_timezone_1008368c != nullptr;
    crt_unlock_1004cf5f(12);
    if (saved) apply_environment_timezone(text);
}
} // namespace

namespace {
int environment_collation_100836e4;

// 10055E64 compares keys through the SierraPt collation and code page.
bool equal_environment_keys(const char* first, const char* second, int bound) {
    if (!bound) return true;
    if (!environment_collation_100836e4) {
        if (CompareStringW(0, 0, L"", 1, L"", 1)) environment_collation_100836e4 = 1;
        else if (CompareStringA(0, 0, "", 1, "", 1)) environment_collation_100836e4 = 2;
        else return false;
    }
    const auto length = [bound](const char* text) {
        int count = 0;
        while (count < bound && text[count]) ++count;
        return count;
    };
    const int firstLength = length(first), secondLength = length(second);
    const auto locale = crt_multibyte_locale_10083a44;
    if (environment_collation_100836e4 == 2)
        return CompareStringA(locale, NORM_IGNORECASE, first, firstLength, second, secondLength) == CSTR_EQUAL;
    const auto page = crt_multibyte_page_10083824 ? crt_multibyte_page_10083824 : crt_locale_page_10083474;
    if (!firstLength || !secondLength) {
        if (firstLength == secondLength) return true;
        if (firstLength + secondLength != 1) return false;
        return IsDBCSLeadByteEx(page, static_cast<BYTE>(*(firstLength ? first : second))) != FALSE;
    }
    constexpr DWORD countFlags = MB_PRECOMPOSED | MB_ERR_INVALID_CHARS;
    const int firstUnits = MultiByteToWideChar(page, countFlags, first, firstLength, nullptr, 0);
    if (!firstUnits) return false;
    auto* const wideFirst = static_cast<wchar_t*>(_alloca(firstUnits * sizeof(wchar_t)));
    if (!MultiByteToWideChar(page, MB_PRECOMPOSED, first, firstLength, wideFirst, firstUnits)) return false;
    const int secondUnits = MultiByteToWideChar(page, countFlags, second, secondLength, nullptr, 0);
    if (!secondUnits) return false;
    auto* const wideSecond = static_cast<wchar_t*>(_alloca(secondUnits * sizeof(wchar_t)));
    if (!MultiByteToWideChar(page, MB_PRECOMPOSED, second, secondLength, wideSecond, secondUnits)) return false;
    return CompareStringW(locale, NORM_IGNORECASE, wideFirst, firstUnits, wideSecond, secondUnits) == CSTR_EQUAL;
}

void publish_converted_environment_entry(char* text) {
    const auto* const equals = std::strchr(text, '=');
    if (!equals || equals == text) return;
    const bool removing = !equals[1];
    if (!crt_environment_100833b0) {
        if (removing) return;
        crt_environment_100833b0 = static_cast<char**>(crt_allocate_1004bd78(sizeof(char*)));
        if (!crt_environment_100833b0) return;
        *crt_environment_100833b0 = nullptr;
    }
    const auto size = static_cast<int>(equals - text);
    auto* entry = crt_environment_100833b0;
    for (; *entry; ++entry) {
        if (equal_environment_keys(text, *entry, size) && ((*entry)[size] == '=' || !(*entry)[size])) {
            if (!removing) {
                *entry = text;
                return;
            }
            crt_free_1004be04(*entry);
            for (; *entry; ++entry) *entry = entry[1];
            const auto bytes = (entry - crt_environment_100833b0) * sizeof(char*);
            if (auto* const smaller = crt_reallocate_1004da9f(crt_environment_100833b0, bytes))
                crt_environment_100833b0 = static_cast<char**>(smaller);
            return;
        }
    }
    if (removing) return;
    const auto count = entry - crt_environment_100833b0;
    auto* const grown = static_cast<char**>(
        crt_reallocate_1004da9f(crt_environment_100833b0, (count + 2) * sizeof(char*)));
    if (!grown) return;
    grown[count] = text;
    grown[count + 1] = nullptr;
    crt_environment_100833b0 = grown;
}

// 10055EA3 fills an absent narrow table without updating the process environment.
int convert_private_wide_environment() {
    for (auto** entry = crt_wide_environment_100833b8; *entry; ++entry) {
        const auto size = WideCharToMultiByte(CP_OEMCP, 0, *entry, -1, nullptr, 0, nullptr, nullptr);
        if (!size) return -1;
        auto* const text = static_cast<char*>(crt_allocate_1004bd78(size));
        if (!text || !WideCharToMultiByte(CP_OEMCP, 0, *entry, -1, text, size, nullptr, nullptr)) return -1;
        publish_converted_environment_entry(text);
    }
    return 0;
}
} // namespace

// 10054FCD reads only the image's private environment.
char* __cdecl crt_get_environment_10054fcd(const char* name) {
    auto** entries = crt_environment_100833b0;
    if (!crt_environment_ready_10083a48) return nullptr;
    if (!entries) {
        if (!crt_wide_environment_100833b8 || convert_private_wide_environment() != 0) return nullptr;
        entries = crt_environment_100833b0;
    }
    if (!entries || !name) return nullptr;
    const auto length = std::strlen(name);
    for (auto** entry = entries; *entry; ++entry) {
        if (std::strlen(*entry) > length && (*entry)[length] == '=' &&
            equal_environment_keys(*entry, name, static_cast<int>(length)))
            return *entry + length + 1;
    }
    return nullptr;
}

// 100523A5 publishes the one-time result under the same lock as the daylight cache.
void __cdecl crt_initialize_timezone_once_100523a5() {
    if (timezone_once_10083690) return;
    crt_lock_1004cefe(11);
    if (!timezone_once_10083690) {
        configure_timezone_100523d3();
        ++timezone_once_10083690;
    }
    crt_unlock_1004cf5f(11);
}

// 1005265A checks the image-local transition cache under lock 11.
int __cdecl crt_is_daylight_1005265a(const CrtCalendarTime* date) {
    crt_lock_1004cefe(11);
    const auto result = crt_daylight_1007e8e4 ? classify_daylight(*date) : 0;
    crt_unlock_1004cf5f(11);
    return result;
}

CrtCalendarTime* __cdecl crt_gmtime_1004b8c3(const std::int32_t* seconds) {
    auto remaining = *seconds;
    auto* const thread = crt_get_thread_data_1004d8e1();
    if (remaining < 0) return nullptr;
    if (!thread->wideTimeBuffer) {
        if (auto* const storage = crt_allocate_1004bd78(sizeof(CrtCalendarTime)))
            thread->wideTimeBuffer = ::new (storage) CrtCalendarTime;
    }
    static CrtCalendarTime fallback_10083360;
    auto* const date = thread->wideTimeBuffer ? static_cast<CrtCalendarTime*>(thread->wideTimeBuffer) : &fallback_10083360;

    constexpr int daySeconds = 86400;
    constexpr int commonSeconds = 365 * daySeconds;
    constexpr int leapSeconds = 366 * daySeconds;
    constexpr int cycleSeconds = 3 * commonSeconds + leapSeconds;
    auto year = 70 + (remaining / cycleSeconds) * 4;
    remaining %= cycleSeconds;
    for (int i = 0; i != 3; ++i) {
        const int length = i == 2 ? leapSeconds : commonSeconds;
        if (remaining < length) break;
        remaining -= length;
        ++year;
    }

    date->year = year;
    date->yearDay = remaining / daySeconds;
    const auto* const monthEnd = (year & 3) ? crt_month_end_1007fb50 : crt_leap_month_end_1007fb1c;
    int month = 0;
    while (monthEnd[month + 1] < date->yearDay) ++month;
    date->month = month;
    date->day = date->yearDay - monthEnd[month];
    date->weekday = (*seconds / daySeconds + 4) % 7;
    remaining %= daySeconds;
    date->hour = remaining / 3600;
    date->minute = (remaining / 60) % 60;
    date->second = remaining % 60;
    date->daylight = 0;
    return date;
}

CrtCalendarTime* __cdecl crt_localtime_1004cd09(const std::int32_t* seconds) {
    if (*seconds < 0) return nullptr;
    crt_initialize_timezone_once_100523a5();
    if (*seconds > 0x3f480 && *seconds < 0x7ffc0b7f) {
        auto adjusted = crt_time_subtract(*seconds, crt_timezone_1007e8e0);
        auto* date = crt_gmtime_1004b8c3(&adjusted);
        if (crt_daylight_1007e8e4 && crt_is_daylight_1005265a(date)) {
            adjusted = crt_time_subtract(adjusted, crt_daylight_bias_1007e8e8);
            date = crt_gmtime_1004b8c3(&adjusted);
            date->daylight = 1;
        }
        return date;
    }

    // Near the time32 limits, adjust the fields without shifting the timestamp.
    auto* const date = crt_gmtime_1004b8c3(seconds);
    auto adjusted = date->second;
    if (crt_is_daylight_1005265a(date)) adjusted = crt_time_subtract(adjusted, crt_daylight_bias_1007e8e8);
    adjusted = crt_time_subtract(adjusted, crt_timezone_1007e8e0);
    const auto normalize = [](std::int32_t value, int base, std::int32_t& field) {
        field = value % base;
        if (field < 0) {
            field += base;
            value = crt_time_subtract(value, base);
        }
        return value / base;
    };
    adjusted = crt_time_add(normalize(adjusted, 60, date->second), date->minute);
    adjusted = crt_time_add(normalize(adjusted, 60, date->minute), date->hour);
    const auto days = normalize(adjusted, 24, date->hour);
    if (days) {
        date->weekday = crt_time_add(date->weekday, days + (days < 0 ? 7 : 0)) % 7;
        date->day += days;
        if (days < 0 && date->day <= 0) {
            date->day += 31;
            --date->year;
            date->yearDay = 364;
            date->month = 11;
        } else {
            date->yearDay += days;
        }
    }
    return date;
}

namespace {
std::int32_t crt_make_time_1004b68e(CrtCalendarTime& date, bool local) {
    auto year = date.year;
    if (year < 69 || year > 139) return -1;
    if (date.month < 0 || date.month > 11) {
        year += date.month / 12;
        date.month %= 12;
        if (date.month < 0) {
            date.month += 12;
            --year;
        }
        if (year < 69 || year > 139) return -1;
    }

    const auto* const monthEnd = (year & 3) ? crt_month_end_1007fb50 : crt_leap_month_end_1007fb1c;
    std::int64_t value = year * 365 + ((year - 1) / 4) + monthEnd[date.month] - 0x63df;
    const auto inRange = [](std::int64_t part) { return part >= INT32_MIN && part <= INT32_MAX; };
    value += date.day;
    if (!inRange(value)) return -1;
    value *= 24;
    if (!inRange(value)) return -1;
    value += date.hour;
    if (!inRange(value)) return -1;
    value *= 60;
    if (!inRange(value)) return -1;
    value += date.minute;
    if (!inRange(value)) return -1;
    value *= 60;
    if (!inRange(value)) return -1;
    value += date.second;
    if (!inRange(value)) return -1;

    auto seconds = static_cast<std::int32_t>(value);
    if (local) {
        crt_initialize_timezone_once_100523a5();
        seconds = crt_time_add(seconds, crt_timezone_1007e8e0);
        const auto* normalized = crt_localtime_1004cd09(&seconds);
        if (!normalized) return -1;
        if (date.daylight > 0 || (date.daylight < 0 && normalized->daylight > 0)) {
            seconds = crt_time_add(seconds, crt_daylight_bias_1007e8e8);
            normalized = crt_localtime_1004cd09(&seconds);
        }
        date = *normalized;
    } else {
        const auto* const normalized = crt_gmtime_1004b8c3(&seconds);
        if (!normalized) return -1;
        date = *normalized;
    }
    return seconds;
}
} // namespace

std::int32_t __cdecl crt_mktime_1004b680(CrtCalendarTime* date) {
    return crt_make_time_1004b68e(*date, true);
}

namespace {
int crt_clock_daylight_10083348;
SYSTEMTIME crt_clock_cache_10083350;

// 10051210 converts the local fields with the private CRT's current offset.
DWORD crt_time_from_system_10051210(const SYSTEMTIME& local, int daylight) {
    const int year = local.wYear - 1900;
    if (year < 70 || year > 138) return MAXDWORD;
    constexpr int monthEnd[]{365, -1, 30, 58, 89, 119, 150, 180, 211, 242, 272, 303, 333};
    const int yearDay = monthEnd[local.wMonth] + local.wDay +
                        (year % 4 == 0 && local.wMonth > 2);
    crt_initialize_timezone_once_100523a5();
    const DWORD days = year * 365 + (year - 1) / 4 + yearDay - 25567;
    DWORD seconds = ((days * 24 + local.wHour) * 60 + local.wMinute) * 60 + local.wSecond;
    seconds += crt_timezone_1007e8e0;
    if (daylight == -1 && crt_daylight_1007e8e4) {
        CrtCalendarTime date{};
        date.hour = local.wHour;
        date.month = local.wMonth - 1;
        date.year = year;
        date.yearDay = yearDay;
        daylight = crt_is_daylight_1005265a(&date);
    }
    if (daylight == 1) seconds += crt_daylight_bias_1007e8e8;
    return seconds;
}
} // namespace

// 1004AD45 refreshes the Windows daylight state only when the UTC minute changes.
DWORD __cdecl crt_time_1004ad45(DWORD* destination) {
    SYSTEMTIME local, utc;
    GetLocalTime(&local);
    GetSystemTime(&utc);
    const auto& cached = crt_clock_cache_10083350;
    if (utc.wMinute != cached.wMinute || utc.wHour != cached.wHour || utc.wDay != cached.wDay ||
        utc.wMonth != cached.wMonth || utc.wYear != cached.wYear) {
        TIME_ZONE_INFORMATION rules;
        const DWORD status = GetTimeZoneInformation(&rules);
        const int daylight = status == TIME_ZONE_ID_INVALID ? -1 :
            status == TIME_ZONE_ID_DAYLIGHT && rules.DaylightDate.wMonth && rules.DaylightBias;
        crt_clock_cache_10083350 = utc;
        crt_clock_daylight_10083348 = daylight;
    }
    const DWORD seconds = crt_time_from_system_10051210(local, crt_clock_daylight_10083348);
    if (destination) *destination = seconds;
    return seconds;
}

BYTE __fastcall connect_http_socket_1002b190(TransportOperation*);
BYTE __fastcall send_http_request_1002b330(TransportOperation*);
void __fastcall queue_http_line_1002bfa0(TransportOperation*, void*, DWORD);
BYTE __fastcall consume_http_header_1002aba0(TransportOperation*, void*, const char*);
TransportOperation* __fastcall construct_http_get_1002a120(
    void*, void*, const CountedStartupText*, const CountedStartupText*);

namespace {
struct HttpOperation {
    TransportOperation operation;
    TrackedTransportOwner tracker;
    TransportNativeSocketHeader* socket;
    CountedStartupText host, path, output;
    std::byte unusedBc[4];
    SierraCountedString proxy;
    CountedStartupText redirectHost, redirectPath;
    DWORD resultLength, savedResultLength, savedResultOffset;
    SierraCountedString resultText;
    DWORD resultOffset;
    NativeSocketOwnedObject* resultBuffer;
    int statusCode;
    BYTE display;
    TransportCompletion* receiveProgress;
    DWORD receiveProgressInterval;
    int redirectCount;
};
static_assert(sizeof(HttpOperation) == 0x128 && offsetof(HttpOperation, tracker) == 0x44 &&
    offsetof(HttpOperation, socket) == 0x88 && offsetof(HttpOperation, host) == 0x8c &&
    offsetof(HttpOperation, path) == 0x9c && offsetof(HttpOperation, output) == 0xac &&
    offsetof(HttpOperation, proxy) == 0xc0 && offsetof(HttpOperation, redirectHost) == 0xd0 &&
    offsetof(HttpOperation, redirectPath) == 0xe0 && offsetof(HttpOperation, resultLength) == 0xf0 &&
    offsetof(HttpOperation, savedResultLength) == 0xf4 && offsetof(HttpOperation, savedResultOffset) == 0xf8 &&
    offsetof(HttpOperation, resultText) == 0xfc && offsetof(HttpOperation, resultOffset) == 0x10c &&
    offsetof(HttpOperation, resultBuffer) == 0x110 && offsetof(HttpOperation, statusCode) == 0x114 &&
    offsetof(HttpOperation, display) == 0x118 && offsetof(HttpOperation, receiveProgress) == 0x11c &&
    offsetof(HttpOperation, receiveProgressInterval) == 0x120 && offsetof(HttpOperation, redirectCount) == 0x124);

struct HttpLine {
    NativeSocketOwnedObject reference;
    char* bytes;
    DWORD length;
};
static_assert(offsetof(HttpLine, bytes) == 8 && offsetof(HttpLine, length) == 0xc);

struct ScopedHttpText {
    SierraCountedString value;
    explicit ScopedHttpText(BYTE allocator) : value{allocator, nullptr, 0, 0} {}
    ~ScopedHttpText() { reset_counted_string_10017be0(value); }
};

void release_http_reference(NativeSocketOwnedObject* object) {
    release_socket_owner(object);
}

template<class Ref>
void assign_http_reference(Ref*& slot, Ref* source) {
    if (slot == source) return;
    if constexpr (std::is_same_v<Ref, NativeSocketOwnedObject>) release_http_reference(slot);
    else release_transport_reference(slot);
    if (source) InterlockedIncrement(&source->references);
    slot = source;
}

struct HttpLineReference {
    NativeSocketOwnedObject* object = nullptr;
    ~HttpLineReference() { release_http_reference(object); }
    const HttpLine* get() const { return reinterpret_cast<const HttpLine*>(object); }
};

struct HttpLineBuilder {
    const NativeSocketOwnedDelete* methods;
    BYTE prefixBytes, includePrefix;
    DWORD capacity, length;
    char* bytes;
};
struct HttpLineOperation {
    TransportExtendedSocketOp extended;
    HttpLineBuilder input;
    NativeSocketOwnedObject* result;
};
static_assert(sizeof(HttpLineBuilder) == 0x14 && offsetof(HttpLineBuilder, bytes) == 0x10 &&
              sizeof(HttpLineOperation) == 0x74 && offsetof(HttpLineOperation, input) == 0x5c &&
              offsetof(HttpLineOperation, result) == 0x70);

DWORD remaining_http_timeout_1002fec0(const TransportOperation&);

// 10031150 and 10031220 release the detached bytes before the scalar object.
void* __fastcall delete_http_line_10031150(NativeSocketOwnedObject* base, void*, unsigned flags);
const NativeSocketOwnedDelete http_line_methods_1006a0d4[]{delete_http_line_10031150};

void* __fastcall delete_http_line_10031150(NativeSocketOwnedObject* base, void*, unsigned flags) {
    auto* const line = reinterpret_cast<HttpLine*>(base);
    base->methods = http_line_methods_1006a0d4;
    crt_free_1004be04(line->bytes);
    base->methods = reinterpret_cast<const NativeSocketOwnedDelete*>(transport_reference_methods_100687f0);
    if (flags & 1) crt_free_1004be04(line);
    return line;
}

// The CRLF reader constructs this buffer with a zero-byte size prefix.
void reset_http_line_10031e10(HttpLineBuilder& input) {
    crt_free_1004be04(input.bytes);
    input.bytes = nullptr;
    input.length = input.capacity = 0;
}

extern const NativeSocketOwnedDelete line_builder_methods_1006a104[];

void* __fastcall delete_http_line_builder_10031e80(NativeSocketOwnedObject* base, void*, unsigned flags) {
    auto* const input = reinterpret_cast<HttpLineBuilder*>(base);
    input->methods = line_builder_methods_1006a104;
    crt_free_1004be04(input->bytes);
    if (flags & 1) crt_free_1004be04(input);
    return input;
}
const NativeSocketOwnedDelete line_builder_methods_1006a104[]{delete_http_line_builder_10031e80};

// 10031EF0 grows to an exact capacity. Appends use the 10031EC0 doubling rule.
void reserve_http_bytes(HttpLineBuilder& input, DWORD capacity) {
    if (capacity <= input.capacity) return;
    auto* const bytes = static_cast<char*>(framework_allocate_1005c1eb(capacity));
    if (input.length) std::memcpy(bytes, input.bytes, input.length);
    crt_free_1004be04(input.bytes);
    input.bytes = bytes;
    input.capacity = capacity;
}

void append_http_bytes(HttpLineBuilder& input, const char* source, DWORD count) {
    if (!count) return;
    const DWORD required = input.length + count;
    if (required > input.capacity) {
        auto capacity = input.capacity < 32 ? 32u : input.capacity;
        while (capacity < required) capacity *= 2;
        reserve_http_bytes(input, capacity);
    }
    std::memcpy(input.bytes + input.length, source, count);
    input.length = required;
}

void append_http_line_byte_10031fc0(HttpLineBuilder& input, char byte) {
    append_http_bytes(input, &byte, 1);
}

// 10032160 transfers the builder allocation, rather than copying the bytes.
NativeSocketOwnedObject* detach_http_bytes(HttpLineBuilder& input, DWORD length) {
    char* const bytes = input.bytes;
    input.bytes = nullptr;
    input.length = input.capacity = 0;
    auto* const storage = framework_allocate_1005c1eb(sizeof(HttpLine));
    return storage ? &(::new (storage) HttpLine{{http_line_methods_1006a0d4, 1}, bytes, length})->reference : nullptr;
}

void finish_http_line_10032160(HttpLineOperation& line) {
    auto& input = line.input;
    input.bytes[input.length - 2] = '\0';
    const HttpLineReference created{detach_http_bytes(input, input.length - 1)};
    assign_http_reference(line.result, created.object);
}

DWORD __fastcall poll_http_line_10020480(TransportSocketOp* socketOp) {
    auto& line = *reinterpret_cast<HttpLineOperation*>(socketOp);
    auto& input = line.input;
    auto& operation = socketOp->operation;
    for (;;) {
        wait_native_socket_readable_1001dce0(line.extended.socket, nullptr,
                                              remaining_http_timeout_1002fec0(operation));
        char byte;
        const auto status = receive_native_socket_1001deb0(line.extended.socket, nullptr, &byte, 1, nullptr);
        if (status) {
            if (status != transportTimedOut || !remaining_http_timeout_1002fec0(operation)) return status;
            continue;
        }
        append_http_line_byte_10031fc0(input, byte);
        if (byte == '\n' && input.length >= 2 && input.bytes[input.length - 2] == '\r') {
            finish_http_line_10032160(line);
            return 0;
        }
    }
}

DWORD __fastcall begin_http_line_10020440(TransportSocketOp* operation) {
    auto& line = *reinterpret_cast<HttpLineOperation*>(operation);
    reset_http_line_10031e10(line.input);
    assign_http_reference(line.result, static_cast<NativeSocketOwnedObject*>(nullptr));
    return reinterpret_cast<const TransportSocketOpMethods*>(operation->operation.methods)->poll(operation);
}

// 10020A40 / 10020A90 dispatch pending async reads to the active socket thread.
void __fastcall start_socket_operation_10020a40(TransportOperation* operation) {
    auto* const extended = reinterpret_cast<TransportExtendedSocketOp*>(operation);
    auto* const socketOp = &extended->socketOp;
    if (!extended->socket) finish_transport_operation_1002fae0(operation, nullptr, 0x186b5);
    auto* methods = reinterpret_cast<const TransportSocketOpMethods*>(operation->methods);
    auto status = methods->begin(socketOp);
    if (status == transportTimedOut) {
        if (operation->runMode == 1) {
            if (auto* const core = won_api_core_10080ccc; core && core->started) {
                auto* const thread = &core->socket->thread;
                reinterpret_cast<const TransportSocketMethods*>(thread->methods)->add(thread, nullptr, socketOp);
            } else {
                kill_transport_op_1002faa0(operation, nullptr, 1);
            }
            return;
        }
        methods = reinterpret_cast<const TransportSocketOpMethods*>(operation->methods);
        status = methods->poll(socketOp);
    }
    finish_transport_operation_1002fae0(operation, nullptr, status);
}

void __fastcall complete_socket_operation_10020a90(TransportOperation* operation) {
    auto* const socketOp = reinterpret_cast<TransportSocketOp*>(operation);
    if (!socketOp->queued) return;
    if (auto* const core = won_api_core_10080ccc; core && core->started) {
        auto* const thread = &core->socket->thread;
        reinterpret_cast<const TransportSocketMethods*>(thread->methods)->remove(thread, nullptr, socketOp);
    }
}

void* __fastcall delete_http_line_operation_1001e8b0(TransportOperation* operation, void*, unsigned flags) {
    auto* const line = reinterpret_cast<HttpLineOperation*>(operation);
    release_socket_owner(line->result);
    delete_http_line_builder_10031e80(reinterpret_cast<NativeSocketOwnedObject*>(&line->input), nullptr, 0);
    release_transport_reference(line->extended.socket);
    destroy_async_transport_op_1002f8d0(operation);
    if (flags & 1) crt_free_1004be04(line);
    return line;
}

TransportOperation* __fastcall clone_http_line_operation_1001e7b0(const TransportOperation*);
struct SocketOperationMethods {
    TransportSocketOpMethods socket;
    TransportOperation* (__fastcall* clone)(const TransportOperation*);
};
static_assert(sizeof(SocketOperationMethods) == 0x18 && sizeof(TransportExtendedSocketOp) == 0x5c);
const SocketOperationMethods http_line_operation_methods_10069ed8{
    {{delete_http_line_operation_1001e8b0, start_socket_operation_10020a40, complete_socket_operation_10020a90},
     begin_http_line_10020440, poll_http_line_10020480},
    clone_http_line_operation_1001e7b0};

// 100189B0 initializes the socket-op base and retains its socket.
TransportOperation* initialize_socket_operation(TransportExtendedSocketOp& op, TransportNativeSocketHeader* socket) {
    auto* const base = construct_async_transport_op_1002f860(&op.socketOp.operation);
    op.socketOp.queued = 0;
    if (socket) InterlockedIncrement(&socket->references);
    op.socket = socket;
    for (unsigned i = 0; i < 3; ++i) {
        op.interests[i] = 0;
        op.indices[i] = -1;
    }
    return base;
}

TransportOperation* make_http_line_operation(TransportNativeSocketHeader* socket) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(HttpLineOperation));
    if (!storage) return nullptr;
    auto& line = *::new (storage) HttpLineOperation;
    auto* const base = initialize_socket_operation(line.extended, socket);
    line.input.methods = line_builder_methods_1006a104;
    line.input.prefixBytes = 0;
    line.input.includePrefix = 1;
    line.input.bytes = nullptr;
    reset_http_line_10031e10(line.input);
    line.result = nullptr;
    base->methods = &http_line_operation_methods_10069ed8.socket.operation;
    line.extended.interests[0] = 1;
    return base;
}

TransportOperation* __fastcall clone_http_line_operation_1001e7b0(const TransportOperation* operation) {
    return make_http_line_operation(reinterpret_cast<const HttpLineOperation*>(operation)->extended.socket);
}

// 1001FD30 shares the socket-thread and line-buffer layouts.
struct ReceiveBytesOperation {
    TransportExtendedSocketOp extended;
    HttpLineBuilder input;
    NativeSocketOwnedObject* result;
    DWORD target, received;
    CrtStream* stream;
    SierraCountedString destination;
    BYTE append, ownsStream;
    DWORD modificationTime;
    TransportCompletion* progress;
    DWORD progressInterval, progressBytes;
};
static_assert(sizeof(ReceiveBytesOperation) == 0xa4 &&
              offsetof(ReceiveBytesOperation, input) == 0x5c && offsetof(ReceiveBytesOperation, result) == 0x70 &&
              offsetof(ReceiveBytesOperation, target) == 0x74 && offsetof(ReceiveBytesOperation, stream) == 0x7c &&
              offsetof(ReceiveBytesOperation, destination) == 0x80 && offsetof(ReceiveBytesOperation, append) == 0x90 &&
              offsetof(ReceiveBytesOperation, modificationTime) == 0x94 &&
              offsetof(ReceiveBytesOperation, progress) == 0x98 && offsetof(ReceiveBytesOperation, progressBytes) == 0xa0);

struct ReceiveProgressOperation {
    TransportOperation operation;
    TransportOperation* receive;
};
static_assert(sizeof(ReceiveProgressOperation) == 0x48);

void* __fastcall delete_receive_progress_10020230(TransportOperation* base, void*, unsigned flags) {
    auto* const event = reinterpret_cast<ReceiveProgressOperation*>(base);
    release_transport_reference(event->receive);
    destroy_async_transport_op_1002f8d0(base);
    if (flags & 1) crt_free_1004be04(event);
    return event;
}

void __fastcall start_receive_progress_10020220(TransportOperation* base) {
    finish_transport_operation_1002fae0(base, nullptr, 0);
}

const TransportOperationMethods receive_progress_methods_10069f44{
    delete_receive_progress_10020230, start_receive_progress_10020220, ignore_transport_op_10004d10};

void post_receive_progress(ReceiveBytesOperation& receive) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(ReceiveProgressOperation));
    auto* const event = ::new (storage) ReceiveProgressOperation;
    auto* const base = construct_async_transport_op_1002f860(&event->operation);
    auto* const parent = &receive.extended.socketOp.operation;
    InterlockedIncrement(&parent->references);
    event->receive = parent;
    base->methods = &receive_progress_methods_10069f44;
    const TransportReference retained(base);
    assign_http_reference(base->completion, receive.progress);
    start_transport_op_1002fd90(base, nullptr, parent->runMode, 0);
}

// 10056A86 opens a fresh binary read/write descriptor and sets access and write time.
void apply_receive_file_time_10056a86(const char* path, DWORD seconds) {
    const int descriptor = open_shared_descriptor_100545dc(path, 0x8002, 0x40, 0);
    if (descriptor < 0) return;
    const auto timestamp = static_cast<std::int32_t>(seconds);
    bool updated = false;
    if (const auto* date = crt_localtime_1004cd09(&timestamp)) {
        const SYSTEMTIME local{static_cast<WORD>(date->year + 1900), static_cast<WORD>(date->month + 1), 0,
                               static_cast<WORD>(date->day), static_cast<WORD>(date->hour),
                               static_cast<WORD>(date->minute), static_cast<WORD>(date->second), 0};
        FILETIME wall, utc;
        updated = SystemTimeToFileTime(&local, &wall) && LocalFileTimeToFileTime(&wall, &utc) &&
                  SetFileTime(get_descriptor_handle(descriptor), nullptr, &utc, &utc);
    }
    if (!updated) *crt_errno_1004ccf7() = 22;
    crt_close_descriptor_1004e0eb(descriptor);
}

const char* receive_destination(const ReceiveBytesOperation& receive) {
    return receive.destination.bytes ? receive.destination.bytes : "";
}

DWORD close_receive_file_100202c0(ReceiveBytesOperation& receive, DWORD status) {
    if (receive.stream) {
        if (receive.ownsStream && crt_close_stream_1004967f(receive.stream)) status = 0x186a8;
        if (receive.modificationTime)
            apply_receive_file_time_10056a86(receive_destination(receive), receive.modificationTime);
        receive.stream = nullptr;
    }
    return status;
}

DWORD finish_receive_bytes_10020340(ReceiveBytesOperation& receive, DWORD status) {
    if (receive.stream) return close_receive_file_100202c0(receive, status);
    const HttpLineReference detached{detach_http_bytes(receive.input, receive.input.length)};
    assign_http_reference(receive.result, detached.object);
    return status;
}

DWORD __fastcall poll_receive_bytes_1001ffb0(TransportSocketOp* socketOp) {
    auto& receive = *reinterpret_cast<ReceiveBytesOperation*>(socketOp);
    auto& input = receive.input;
    for (;;) {
        wait_native_socket_readable_1001dce0(receive.extended.socket, nullptr,
                                             remaining_http_timeout_1002fec0(socketOp->operation));
        int count = 0;
        DWORD status;
        if (receive.target && !receive.stream) {
            status = receive_native_socket_1001deb0(receive.extended.socket, nullptr,
                input.bytes + input.length, static_cast<int>(input.capacity - input.length), &count);
            if (count > 0) input.length += count;
        } else {
            char chunk[0x400];
            status = receive_native_socket_1001deb0(receive.extended.socket, nullptr, chunk, sizeof(chunk), &count);
            if (count > 0) {
                if (!receive.stream) append_http_bytes(input, chunk, count);
                else if (crt_write_stream_1004af27(chunk, 1, count, receive.stream) != static_cast<unsigned>(count))
                    return finish_receive_bytes_10020340(receive, 0x186a8);
            }
        }
        receive.received += count;
        if (count > 0 && receive.progress) {
            receive.progressBytes += count;
            if (receive.progressBytes > receive.progressInterval) {
                post_receive_progress(receive);
                receive.progressBytes %= receive.progressInterval;
            }
        }
        if (receive.target ? receive.received == receive.target : status == nativeSocketReceiveClosed)
            return finish_receive_bytes_10020340(receive, 0);
        if (status && (status != transportTimedOut || !remaining_http_timeout_1002fec0(socketOp->operation)))
            return status;
    }
}

DWORD __fastcall begin_receive_bytes_1001ff20(TransportSocketOp* socketOp) {
    auto& receive = *reinterpret_cast<ReceiveBytesOperation*>(socketOp);
    receive.received = receive.progressBytes = 0;
    receive.ownsStream = 0;
    if (!receive.stream && receive.destination.length) {
        receive.stream = crt_open_stream_10049769(receive_destination(receive), receive.append ? "a+b" : "wb");
        if (!receive.stream) return 0x186a7;
        receive.ownsStream = 1;
    }
    if (receive.target && !receive.stream) reserve_http_bytes(receive.input, receive.target);
    return poll_receive_bytes_1001ffb0(socketOp);
}

void __fastcall complete_receive_bytes_10020420(TransportOperation* base) {
    complete_socket_operation_10020a90(base);
    close_receive_file_100202c0(*reinterpret_cast<ReceiveBytesOperation*>(base), base->status);
}

void* __fastcall delete_receive_bytes_1001fe90(TransportOperation* base, void*, unsigned flags) {
    auto* const receive = reinterpret_cast<ReceiveBytesOperation*>(base);
    release_transport_reference(receive->progress);
    reset_counted_string_10017be0(receive->destination);
    release_http_reference(receive->result);
    delete_http_line_builder_10031e80(reinterpret_cast<NativeSocketOwnedObject*>(&receive->input), nullptr, 0);
    release_transport_reference(receive->extended.socket);
    destroy_async_transport_op_1002f8d0(base);
    if (flags & 1) crt_free_1004be04(receive);
    return receive;
}

TransportOperation* __fastcall clone_receive_bytes_1001fe20(const TransportOperation*);
const SocketOperationMethods receive_bytes_methods_10069f28{
    {{delete_receive_bytes_1001fe90, start_socket_operation_10020a40, complete_receive_bytes_10020420},
     begin_receive_bytes_1001ff20, poll_receive_bytes_1001ffb0},
    clone_receive_bytes_1001fe20};

TransportOperation* __fastcall construct_receive_bytes_1001fd30(
    void* storage, void*, DWORD count, TransportNativeSocketHeader* socket) {
    auto& receive = *::new (storage) ReceiveBytesOperation;
    auto* const base = initialize_socket_operation(receive.extended, socket);
    receive.extended.interests[0] = 1;
    receive.input = {line_builder_methods_1006a104, 0, 1, 0, 0, nullptr};
    receive.result = nullptr;
    receive.target = count;
    receive.stream = nullptr;
    receive.destination = {static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(socket)), nullptr, 0, 0};
    receive.append = 0;
    receive.modificationTime = 0;
    receive.progress = nullptr;
    base->methods = &receive_bytes_methods_10069f28.socket.operation;
    return base;
}

TransportOperation* make_receive_bytes(DWORD count, TransportNativeSocketHeader* socket) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(ReceiveBytesOperation));
    return storage ? construct_receive_bytes_1001fd30(storage, nullptr, count, socket) : nullptr;
}

TransportOperation* __fastcall clone_receive_bytes_1001fe20(const TransportOperation* base) {
    const auto& receive = *reinterpret_cast<const ReceiveBytesOperation*>(base);
    return make_receive_bytes(receive.target, receive.extended.socket);
}

void __fastcall set_receive_progress_1001feb0(
    ReceiveBytesOperation* receive, void*, TransportCompletion* progress, DWORD interval) {
    assign_http_reference(receive->progress, progress);
    receive->progressInterval = interval;
}

void* __fastcall delete_stream_close_op_1001f630(TransportOperation* base, void*, unsigned flags) {
    release_transport_reference(reinterpret_cast<TransportExtendedSocketOp*>(base)->socket);
    destroy_async_transport_op_1002f8d0(base);
    if (flags & 1) crt_free_1004be04(base);
    return base;
}

DWORD __fastcall begin_stream_close_op_100189a0(TransportSocketOp* op) {
    return reinterpret_cast<const TransportSocketOpMethods*>(op->operation.methods)->poll(op);
}

DWORD __fastcall close_stream_socket_op_1001f620(TransportSocketOp* op) {
    close_native_socket_1001e120(*reinterpret_cast<TransportExtendedSocketOp*>(op)->socket);
    return 0;
}

TransportOperation* __fastcall no_socket_clone_10018a00(const TransportOperation*) { return nullptr; }

const SocketOperationMethods stream_close_operation_methods_10069f0c{
    {{delete_stream_close_op_1001f630, start_socket_operation_10020a40, complete_socket_operation_10020a90},
     begin_stream_close_op_100189a0, close_stream_socket_op_1001f620},
    no_socket_clone_10018a00};

void post_socket_completion_1002fb80(TransportOperation* op, DWORD status) {
    if (op->status != transportPending) {
        const TransportSectionLock lock(op->lock);
        if (op->completionReady) return;
        op->status = transportPending;
        op->killed = 0;
    }
    finish_transport_operation_1002fae0(op, nullptr, status);
}

void promote_stream_queue_1001f9c0(TransportStreamSocket&);
void start_stream_alternate_1001f6c0(TransportStreamSocket&);

void deliver_stream_completion(TransportCompletion* completion, TransportOperation* op) {
    if (op) InterlockedIncrement(&op->references);
    completion->methods->complete(completion, nullptr, op);
}

// 1001F3D0 retires the active read and gives its saved completion the original result.
void __cdecl complete_stream_op_1001f340(TransportOperation* op, TransportNativeSocketHeader* base) {
    struct OwnedOperation {
        TransportOperation* object;
        ~OwnedOperation() { release_transport_op(object); }
    } argument{op};
    const TransportReference socketOwner(base);
    auto& socket = stream_socket(base);
    TransportReference<TransportCompletion> saved(nullptr);
    TransportReference<TransportCompletion> onClose(nullptr);
    bool close;
    {
        const TransportSectionLock lock(base->lock);
        close = (op->status && base->kind != nativeDatagramSocket) || base->handle == INVALID_SOCKET;
        if (socket.pending[1] == op) {
            assign_stream_reference(saved.object, socket.owners[1]);
            assign_stream_reference(socket.owners[1], static_cast<TransportCompletion*>(nullptr));
            assign_stream_reference(socket.pending[1], static_cast<TransportOperation*>(nullptr));
            if (!close) promote_stream_queue_1001f9c0(socket);
        } else if (socket.pending[0] == op) {
            assign_stream_reference(saved.object, socket.owners[2]);
            auto* clone = close ? nullptr : reinterpret_cast<const SocketOperationMethods*>(op->methods)->clone(op);
            assign_stream_reference(socket.pending[0], clone);
            if (!close) start_stream_alternate_1001f6c0(socket);
        }
        if (close) assign_stream_reference(onClose.object, socket.owners[3]);
    }
    if (saved.object) deliver_stream_completion(saved.object, op);
    if (close) {
        close_native_socket_1001e120(*base);
        if (onClose.object) {
            auto* const storage = framework_allocate_1005c1eb(sizeof(TransportExtendedSocketOp));
            TransportOperation* notification = nullptr;
            if (storage) {
                auto& closeOp = *::new (storage) TransportExtendedSocketOp;
                notification = initialize_socket_operation(closeOp, base);
                notification->methods = &stream_close_operation_methods_10069f0c.socket.operation;
            }
            const TransportReference owned(notification);
            assign_stream_reference(notification->completion, onClose.object);
            post_socket_completion_1002fb80(notification, op->status);
        }
    }
}

struct StreamOperationCompletion {
    TransportCompletion base;
    void (__cdecl* action)(TransportOperation*, TransportNativeSocketHeader*);
    TransportNativeSocketHeader* socket;
};
static_assert(sizeof(StreamOperationCompletion) == 0x10);

void* __fastcall delete_stream_completion_1001b670(TransportCompletion* base, void*, unsigned flags) {
    auto* const completion = reinterpret_cast<StreamOperationCompletion*>(base);
    release_transport_reference(completion->socket);
    if (flags & 1) crt_free_1004be04(completion);
    return completion;
}

void __fastcall call_stream_completion_1001b3f0(TransportCompletion* base, void*, TransportOperation* op) {
    const auto& completion = *reinterpret_cast<const StreamOperationCompletion*>(base);
    completion.action(op, completion.socket);
}

const TransportCompletionMethods stream_completion_methods_10069e90{
    delete_stream_completion_1001b670, call_stream_completion_1001b3f0};

TransportCompletion* make_stream_completion(TransportNativeSocketHeader* socket) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(StreamOperationCompletion));
    if (!storage) return nullptr;
    if (socket) InterlockedIncrement(&socket->references);
    return &(::new (storage) StreamOperationCompletion{
        {&stream_completion_methods_10069e90, 0}, complete_stream_op_1001f340, socket})->base;
}

void start_stream_alternate_1001f6c0(TransportStreamSocket& socket) {
    const TransportSectionLock lock(socket.base.lock);
    auto*& active = socket.pending[0];
    if (!active || active->status == transportPending) return;
    auto* const completion = make_stream_completion(&socket.base);
    assign_stream_reference(active->completion, completion);
    assign_stream_reference(reinterpret_cast<TransportExtendedSocketOp*>(active)->socket, &socket.base);
    start_transport_op_1002fd90(active, nullptr, 1, INFINITE);
}

void promote_stream_queue_1001f9c0(TransportStreamSocket& socket) {
    const TransportSectionLock lock(socket.base.lock);
    auto*& active = socket.pending[1];
    if (active || !socket.queueSize) return;
    auto* const node = socket.queueHead->next;
    assign_stream_reference(active, node->operation);
    node->previous->next = node->next;
    node->next->previous = node->previous;
    release_transport_op(node->operation);
    crt_free_1004be04(node);
    --socket.queueSize;
    assign_stream_reference(socket.owners[1], active->completion);
    auto* const completion = make_stream_completion(&socket.base);
    assign_stream_reference(active->completion, completion);
    assign_stream_reference(reinterpret_cast<TransportExtendedSocketOp*>(active)->socket, &socket.base);
    start_transport_op_1002fd90(active, nullptr, 1, active->timeout);
}

// 1001F850 keeps one active read per stream. Later reads wait in FIFO order.
void queue_stream_operation_1001f850(TransportStreamSocket& socket, TransportOperation* op, DWORD timeout) {
    const TransportSectionLock lock(socket.base.lock);
    assign_stream_reference(reinterpret_cast<TransportExtendedSocketOp*>(op)->socket, &socket.base);
    if (op->status != transportPending) op->timeout = timeout;
    if (!op->completion) assign_stream_reference(op->completion, socket.owners[0]);
    {
        const TransportReference input(op);
        auto* const head = socket.queueHead;
        auto* const tail = head->previous;
        auto* const node = ::new (framework_allocate_1005c1eb(sizeof(TransportListNode))) TransportListNode;
        node->next = head;
        node->previous = tail ? tail : node;
        head->previous = node;
        node->previous->next = node;
        if (op) InterlockedIncrement(&op->references);
        node->operation = op;
        ++socket.queueSize;
    }
    promote_stream_queue_1001f9c0(socket);
}

// 1001EF60 selects the first counted colon before resolving the host.
void resolve_stream_endpoint_1001ef60(TransportNativeSocketAddress& address,
                                       const SierraCountedString& name, USHORT defaultPort) {
    const auto* const colon = name.length ? static_cast<const char*>(std::memchr(name.bytes, ':', name.length)) : nullptr;
    if (!colon) {
        construct_native_socket_address_1001e9d0(&address, nullptr, &name, defaultPort);
        return;
    }
    const auto length = static_cast<DWORD>(colon - name.bytes);
    ScopedHttpText host(name.allocator);
    assign_transport_text(host.value, name.bytes, length);
    const auto number = crt_decimal_100494e0(colon + 1);
    construct_native_socket_address_1001e9d0(&address, nullptr, &host.value, static_cast<USHORT>(number));
}

struct HttpConnectOperation {
    TransportExtendedSocketOp extended;
    TransportNativeSocketAddress address;
};
static_assert(sizeof(HttpConnectOperation) == 0x84 && offsetof(HttpConnectOperation, address) == 0x5c);

// 1001DB00 waits for write or error after dropping the socket lock.
DWORD wait_for_socket_connect_1001db00(TransportNativeSocketHeader& socket, DWORD milliseconds) {
    SOCKET handle;
    {
        const TransportSectionLock lock(socket.lock);
        handle = socket.handle;
        if (handle == INVALID_SOCKET) return nativeSocketNotOpen;
    }
    fd_set writable, failed;
    writable.fd_count = failed.fd_count = 1;
    writable.fd_array[0] = failed.fd_array[0] = handle;
    const timeval timeout{static_cast<LONG>(milliseconds / 1000),
                          static_cast<LONG>(milliseconds % 1000 * 1000)};
    const int ready = select(FD_SETSIZE, nullptr, &writable, &failed, &timeout);
    if (FD_ISSET(handle, &failed)) {
        int error = 0, size = sizeof(error);
        getsockopt(socket.handle, SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&error), &size);
        return error ? static_cast<DWORD>(error) : 0x186b4u;
    }
    return ready == 1 ? 0 : transportTimedOut;
}

void* __fastcall delete_http_connect_op_1001a290(TransportOperation* operation, void*, unsigned flags) {
    auto* const op = reinterpret_cast<HttpConnectOperation*>(operation);
    reset_counted_string_10017be0(op->address.host);
    release_transport_reference(op->extended.socket);
    destroy_async_transport_op_1002f8d0(operation);
    if (flags & 1) crt_free_1004be04(op);
    return op;
}

DWORD __fastcall begin_http_connect_1001e970(TransportSocketOp* operation) {
    auto& op = *reinterpret_cast<HttpConnectOperation*>(operation);
    return connect_native_socket_1001d9c0(op.extended.socket, nullptr, &op.address);
}

DWORD __fastcall poll_http_connect_1001e980(TransportSocketOp* operation) {
    const auto& op = *reinterpret_cast<const HttpConnectOperation*>(operation);
    auto* const socket = op.extended.socket;
    return wait_for_socket_connect_1001db00(*socket, remaining_http_timeout_1002fec0(operation->operation));
}

const SocketOperationMethods http_connect_methods_10069e54{
    {{delete_http_connect_op_1001a290, start_socket_operation_10020a40, complete_socket_operation_10020a90},
     begin_http_connect_1001e970, poll_http_connect_1001e980},
    no_socket_clone_10018a00};

TransportOperation* make_http_connect_op(TransportNativeSocketHeader* socket, const TransportNativeSocketAddress& address) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(HttpConnectOperation));
    if (!storage) return nullptr;
    auto& op = *::new (storage) HttpConnectOperation;
    auto* const base = initialize_socket_operation(op.extended, socket);
    op.address.keepHostName = address.keepHostName;
    op.address.host = {address.host.allocator, nullptr, 0, 0};
    try {
        assign_transport_text(op.address.host, address.host.bytes, address.host.length);
    } catch (...) {
        delete_http_connect_op_1001a290(base, nullptr, 1);
        throw;
    }
    op.address.address = address.address;
    op.address.valid = address.valid;
    base->methods = &http_connect_methods_10069e54.socket.operation;
    op.extended.interests[1] = op.extended.interests[2] = 1;
    return base;
}

struct HttpSendOperation {
    TransportExtendedSocketOp extended;
    DWORD cursor;
    const char* bytes;
    DWORD length;
    NativeSocketOwnedObject* owner;
};
static_assert(sizeof(HttpSendOperation) == 0x6c && offsetof(HttpSendOperation, cursor) == 0x5c &&
              offsetof(HttpSendOperation, owner) == 0x68);

void* __fastcall delete_http_send_op_100194f0(TransportOperation* operation, void*, unsigned flags) {
    auto* const op = reinterpret_cast<HttpSendOperation*>(operation);
    release_socket_owner(op->owner);
    release_transport_reference(op->extended.socket);
    destroy_async_transport_op_1002f8d0(operation);
    if (flags & 1) crt_free_1004be04(op);
    return op;
}

DWORD __fastcall poll_http_send_100208d0(TransportSocketOp* socketOp) {
    auto& op = *reinterpret_cast<HttpSendOperation*>(socketOp);
    while (op.cursor < op.length) {
        auto* const socket = op.extended.socket;
        wait_native_socket_ready(socket, remaining_http_timeout_1002fec0(socketOp->operation), true);
        int transferred = 0;
        const auto status = send_native_socket_1001dd90(op.extended.socket, nullptr,
            op.bytes + op.cursor, static_cast<int>(op.length - op.cursor), &transferred);
        if (transferred > 0) op.cursor += transferred;
        if (status != transportTimedOut || !remaining_http_timeout_1002fec0(socketOp->operation)) return status;
    }
    return 0;
}

DWORD __fastcall begin_http_send_100208b0(TransportSocketOp* socketOp) {
    reinterpret_cast<HttpSendOperation*>(socketOp)->cursor = 0;
    return reinterpret_cast<const TransportSocketOpMethods*>(socketOp->operation.methods)->poll(socketOp);
}

const SocketOperationMethods http_send_methods_10069e24{
    {{delete_http_send_op_100194f0, start_socket_operation_10020a40, complete_socket_operation_10020a90},
     begin_http_send_100208b0, poll_http_send_100208d0},
    no_socket_clone_10018a00};

TransportOperation* make_http_send_op(TransportNativeSocketHeader* socket, NativeSocketOwnedObject* bytes) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(HttpSendOperation));
    if (!storage) return nullptr;
    auto& op = *::new (storage) HttpSendOperation;
    auto* const base = initialize_socket_operation(op.extended, socket);
    const auto* const packet = reinterpret_cast<const HttpLine*>(bytes);
    op.bytes = packet ? packet->bytes : nullptr;
    op.length = packet ? packet->length : 0;
    op.cursor = 0;
    if (bytes) InterlockedIncrement(&bytes->references);
    op.owner = bytes;
    base->methods = &http_send_methods_10069e24.socket.operation;
    op.extended.interests[1] = 1;
    return base;
}

bool is_http_drive_root(const char* path, std::size_t length) {
    if (length == 3) return true;
    const auto slash = [](char byte) { return byte == '\\' || byte == '/'; };
    if (length < 5 || !slash(path[0]) || !slash(path[1])) return false;
    auto* next = path + 3;
    while (*next && !slash(*next)) ++next;
    if (!*next || !*++next) return false;
    while (*next && !slash(*next)) ++next;
    return !*next || !next[1];
}

bool read_http_file_time(const FILETIME& time, DWORD& result) {
    FILETIME local;
    SYSTEMTIME calendar;
    if (!FileTimeToLocalFileTime(&time, &local) || !FileTimeToSystemTime(&local, &calendar)) return false;
    result = crt_time_from_system_10051210(calendar, -1);
    return true;
}

// The transfer callers of 10056CAC use the low size word and write time.
bool read_transfer_resume_metadata(const char* path, DWORD& length, DWORD& modified) {
    if (!std::strpbrk(path, "?*") && !(path[0] && path[1] == ':' && !path[2])) {
        WIN32_FIND_DATAA data;
        const HANDLE search = FindFirstFileA(path, &data);
        if (search != INVALID_HANDLE_VALUE) {
            DWORD time, ignored;
            const auto present = [](const FILETIME& time) { return time.dwLowDateTime || time.dwHighDateTime; };
            const bool read = read_http_file_time(data.ftLastWriteTime, time) &&
                (!present(data.ftLastAccessTime) || read_http_file_time(data.ftLastAccessTime, ignored)) &&
                (!present(data.ftCreationTime) || read_http_file_time(data.ftCreationTime, ignored));
            if (!read) map_descriptor_error(GetLastError());
            FindClose(search);
            if (!read) return false;
            modified = time;
            length = data.nFileSizeLow;
            return true;
        }
        if (std::strpbrk(path, "./\\")) {
            char full[MAX_PATH];
            char* filePart;
            const DWORD size = GetFullPathNameA(path, MAX_PATH, full, &filePart);
            if (size && size < MAX_PATH && is_http_drive_root(full, size) && GetDriveTypeA(full) > DRIVE_NO_ROOT_DIR) {
                length = 0;
                modified = crt_time_from_system_10051210(SYSTEMTIME{1980, 1, 0, 1, 0, 0, 0, 0}, -1);
                return true;
            }
        }
    }
    set_descriptor_error(2, 2);
    return false;
}

template<std::size_t N>
void append_http_literal(HttpLineBuilder& request, const char (&bytes)[N]) {
    append_http_bytes(request, bytes, N - 1);
}

// 1002B960 formats the private GMT record with fixed decimal widths.
void append_http_if_range_date(HttpLineBuilder& request, std::int32_t seconds) {
    static constexpr char weekdays[][4]{"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    static constexpr char months[][4]{"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    const auto date = *crt_gmtime_1004b8c3(&seconds);
    char text[] = "Sun, 00 Jan 0000 00:00:00 GMT";
    const auto weekday = static_cast<unsigned>(date.weekday);
    std::memcpy(text, weekdays[weekday < 6 ? weekday : 6], 3);
    std::memcpy(text + 8, months[date.month % 12], 3);
    const auto writePair = [](char* output, unsigned number) {
        output[0] = static_cast<char>('0' + number / 10 % 10);
        output[1] = static_cast<char>('0' + number % 10);
    };
    const auto year = static_cast<USHORT>(date.year + 1900);
    writePair(text + 5, date.day);
    writePair(text + 12, year / 100);
    writePair(text + 14, year);
    writePair(text + 17, date.hour);
    writePair(text + 20, date.minute);
    writePair(text + 23, date.second);
    append_http_literal(request, text);
}

void build_http_request(HttpLineBuilder& request, HttpOperation& http) {
    append_http_literal(request, "GET ");
    if (http.proxy.length) {
        append_http_literal(request, "http://");
        append_http_bytes(request, http.host.bytes, http.host.length);
    }
    append_http_bytes(request, http.path.bytes, http.path.length);
    append_http_literal(request, " HTTP/1.1\r\nHost: ");
    append_http_bytes(request, http.host.bytes, http.host.length);
    append_http_literal(request, "\r\nConnection: close\r\n");
    if (http.output.length && read_transfer_resume_metadata(http.output.bytes ? http.output.bytes : "",
                                                        http.savedResultOffset, http.savedResultLength)) {
        append_http_literal(request, "If-Range: ");
        append_http_if_range_date(request, static_cast<std::int32_t>(http.savedResultLength));
        append_http_literal(request, "\r\nRange: bytes=");
        char digits[11];
        const auto end = std::to_chars(digits, digits + sizeof(digits), static_cast<std::int32_t>(http.savedResultOffset));
        append_http_bytes(request, digits, static_cast<DWORD>(end.ptr - digits));
        append_http_literal(request, "-\r\n");
    }
    append_http_literal(request, "\r\n");
}

void copy_http_text(SierraCountedString& dest, const SierraCountedString& src) {
    if (&dest != &src) assign_transport_text(dest, src.bytes, src.length);
}

void copy_http_slice(SierraCountedString& dest, const SierraCountedString& src, DWORD offset, DWORD count) {
    // The constructor obtains offset from a successful in-range delimiter match.
    const DWORD available = src.length - offset;
    if (count > available) count = available;
    assign_transport_text(dest, count ? src.bytes + offset : nullptr, count);
}

DWORD find_http_delimiter_10022380(const SierraCountedString& text, const char* delimiter, DWORD count) {
    if (count > text.length) return MAXDWORD;
    auto remaining = text.length - count + 1;
    const char* position = text.bytes;
    while (remaining) {
        const auto* found = static_cast<const char*>(std::memchr(position, *delimiter, remaining));
        if (!found) break;
        if (std::memcmp(found, delimiter, count) == 0) return static_cast<DWORD>(found - text.bytes);
        remaining -= static_cast<DWORD>(found - position) + 1;
        position = found + 1;
    }
    return MAXDWORD;
}

void split_http_url_1002a4b0(HttpOperation& http, const SierraCountedString& address) {
    ScopedHttpText url(address.allocator);
    copy_http_text(url.value, address);
    ScopedHttpText part(0);
    part.value.allocator = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&part.value));
    if (const auto scheme = find_http_delimiter_10022380(url.value, "://", 3); scheme != MAXDWORD) {
        copy_http_slice(part.value, url.value, scheme + 3, MAXDWORD);
        copy_http_text(url.value, part.value);
        reset_counted_string_10017be0(part.value);
    }
    const auto slash = find_http_delimiter_10022380(url.value, "/", 1);
    copy_http_slice(part.value, url.value, 0, slash);
    copy_http_text(http.host, part.value);
    reset_counted_string_10017be0(part.value);
    if (slash == MAXDWORD) {
        assign_transport_text(http.path, "/", 1);
    } else {
        copy_http_slice(part.value, url.value, slash, MAXDWORD);
        copy_http_text(http.path, part.value);
    }
}

BYTE __fastcall parse_http_redirect_1002aa00(TransportOperation* base, void*, const char* value) {
    const auto* scheme = std::strstr(value, "://");
    const auto* host = scheme ? scheme + 3 : nullptr;
    const auto* slash = host ? std::strchr(host, '/') : nullptr;
    if (!slash) {
        finish_transport_operation_1002fae0(base, nullptr, 0x186fd);
        return 0;
    }
    auto& http = *reinterpret_cast<HttpOperation*>(base);
    assign_transport_text(http.redirectHost, host, static_cast<DWORD>(slash - host));
    assign_transport_text(http.redirectPath, slash, static_cast<DWORD>(std::strlen(slash)));
    return 1;
}

const char* skip_http_spaces(const char* text) {
    while (*text == ' ') ++text;
    return text;
}

bool is_http_date_digit(char byte) {
    return byte >= '0' && byte <= '9';
}

bool read_http_date_day(const char*& text, std::int32_t& day) {
    std::uint32_t value = 0;
    while (*text != ' ' && *text != '-') {
        if (!*text) return false;
        value = value * 10 + static_cast<signed char>(*text++) - '0';
    }
    day = static_cast<std::int32_t>(value);
    return true;
}

bool read_http_date_year(const char*& text, std::int32_t& year) {
    std::uint32_t value = 0;
    while (*text && *text != ' ')
        value = value * 10 + static_cast<signed char>(*text++) - '0';
    year = static_cast<std::int32_t>(value);
    return *text == ' ' || value != 0;
}

int read_http_date_pair(const char*& text) {
    if (!is_http_date_digit(text[0]) || !is_http_date_digit(text[1])) return -1;
    const int value = (text[0] - '0') * 10 + text[1] - '0';
    text += 2;
    return value;
}

std::uint32_t __cdecl parse_http_date_1002ad60(const char* text) {
    const auto* weekdayEnd = std::strchr(skip_http_spaces(text), ' ');
    if (!weekdayEnd) return 0;
    text = skip_http_spaces(weekdayEnd);

    auto skipDateSeparators = [&text] {
        while (*text == ' ' || *text == '-') ++text;
    };
    CrtCalendarTime date{};
    const bool dayFirst = is_http_date_digit(*text);
    if (dayFirst) {
        if (!read_http_date_day(text, date.day)) return 0;
        skipDateSeparators();
    }

    // The native table accepts title case or all caps, not arbitrary mixed case.
    static constexpr char months[][2][4]{
        {"Jan", "JAN"}, {"Feb", "FEB"}, {"Mar", "MAR"}, {"Apr", "APR"},
        {"May", "MAY"}, {"Jun", "JUN"}, {"Jul", "JUL"}, {"Aug", "AUG"},
        {"Sep", "SEP"}, {"Oct", "OCT"}, {"Nov", "NOV"}, {"Dec", "DEC"},
    };
    for (; date.month < 12; ++date.month) {
        if (std::strncmp(text, months[date.month][0], 3) == 0 ||
            std::strncmp(text, months[date.month][1], 3) == 0) break;
    }
    if (date.month == 12) return 0;
    text += 3;
    skipDateSeparators();
    if (!dayFirst) {
        if (!read_http_date_day(text, date.day)) return 0;
        skipDateSeparators();
    }

    const bool yearFirst = !(*text && text[1] && text[2] == ':');
    if (yearFirst && !read_http_date_year(text, date.year)) return 0;
    text = skip_http_spaces(text);
    date.hour = read_http_date_pair(text);
    if (date.hour < 0 || *text++ != ':') return 0;
    date.minute = read_http_date_pair(text);
    if (date.minute < 0 || *text++ != ':') return 0;
    date.second = read_http_date_pair(text);
    if (date.second < 0) return 0;
    text = skip_http_spaces(text);
    if (!yearFirst && !read_http_date_year(text, date.year)) return 0;
    if (date.year >= 100) date.year -= 1900;

    const auto localSeconds = crt_mktime_1004b680(&date);
    return static_cast<std::uint32_t>(localSeconds) - static_cast<std::uint32_t>(crt_timezone_1007e8e0);
}

void __fastcall destroy_http_op_1002a2f0(TransportOperation* base) {
    auto& http = *reinterpret_cast<HttpOperation*>(base);
    release_transport_reference(http.receiveProgress);
    release_http_reference(http.resultBuffer);
    reset_counted_string_10017be0(http.resultText);
    reset_counted_string_10017be0(http.redirectPath);
    reset_counted_string_10017be0(http.redirectHost);
    reset_counted_string_10017be0(http.proxy);
    reset_counted_string_10017be0(http.output);
    reset_counted_string_10017be0(http.path);
    reset_counted_string_10017be0(http.host);
    release_transport_reference(http.socket);
    // 1002CB80 releases the same records, reverse tree, and forward tree.
    destroy_tracked_transport_op_10018dd0(base);
}

void* __fastcall delete_http_op_1002a2d0(TransportOperation* base, void*, unsigned flags) {
    destroy_http_op_1002a2f0(base);
    if (flags & 1) crt_free_1004be04(base);
    return base;
}

void __fastcall complete_http_op_1002cb30(TransportOperation* base) {
    clear_tracked_transport_op_10030a20(base);
    auto& http = *reinterpret_cast<HttpOperation*>(base);
    if (http.socket) {
        close_native_socket_1001e120(*http.socket);
        assign_http_reference(http.socket, static_cast<TransportNativeSocketHeader*>(nullptr));
    }
}

bool check_http_result_1002a960(TransportOperation* base, DWORD status) {
    if (!status) return true;
    finish_transport_operation_1002fae0(base, nullptr, status);
    return false;
}

bool parse_http_status_1002a980(HttpOperation& http, const char* line) {
    char version[0x34];
    if (crt_scan_text_1004b31f(line, "%s%d", version, &http.statusCode) != 2) {
        finish_transport_operation_1002fae0(&http.operation, nullptr, 0x186fb);
        return false;
    }
    if (http.statusCode >= 200 && http.statusCode <= 302) return true;
    finish_transport_operation_1002fae0(&http.operation, nullptr, 0x186fc);
    return false;
}

DWORD remaining_http_timeout_1002fec0(const TransportOperation& base) {
    if (base.runMode == 1) return 0;
    const DWORD elapsed = GetTickCount() - base.startTick;
    return base.timeout <= elapsed ? 0 : base.timeout - elapsed;
}

void copy_http_child_result_1002c570(HttpOperation& http, const HttpOperation& child) {
    http.resultLength = child.resultLength;
    copy_http_text(http.resultText, child.resultText);
    http.resultOffset = child.resultOffset;
    assign_http_reference(http.resultBuffer, child.resultBuffer);
    http.statusCode = child.statusCode;
    http.display = child.display;
    http.redirectCount = child.redirectCount;
    finish_transport_operation_1002fae0(&http.operation, nullptr, child.operation.status);
}

void follow_http_redirect_1002c6e0(HttpOperation& http) {
    auto* const base = &http.operation;
    clear_tracked_transport_op_10030a20(base);
    if (auto* const socket = http.socket) {
        // 1001E1A0 closes the socket and resets its derived state before release.
        if (socket->closeCallback) socket->closeCallback(socket);
        {
            const TransportSectionLock lock(socket->lock);
            socket->methods->closing(socket);
            socket->methods->reset(socket);
            close_native_socket_handle_1001e060(*socket);
        }
        assign_http_reference(http.socket, static_cast<TransportNativeSocketHeader*>(nullptr));
    }
    if (http.redirectCount > 5) {
        finish_transport_operation_1002fae0(base, nullptr, 0x186fe);
        return;
    }
    auto* const storage = framework_allocate_1005c1eb(sizeof(HttpOperation));
    TransportOperation* redirect = nullptr;
    if (storage) {
        try {
            redirect = construct_http_get_1002a120(storage, nullptr, &http.redirectHost, &http.redirectPath);
        } catch (...) {
            crt_free_1004be04(storage);
            throw;
        }
    }
    const TransportReference retained(redirect);
    auto& child = *reinterpret_cast<HttpOperation*>(redirect);
    copy_http_text(child.output, http.output);
    child.redirectCount = http.redirectCount + 1;
    if (http.receiveProgress) {
        assign_http_reference(child.receiveProgress, http.receiveProgress);
        child.receiveProgressInterval = http.receiveProgressInterval;
    }
    if (base->runMode == 1) {
        track_transport_child_10030890(base, nullptr, redirect, 5);
        start_transport_op_1002fd90(redirect, nullptr, 1, INFINITE);
    } else {
        start_transport_op_1002fd90(redirect, nullptr, 2, remaining_http_timeout_1002fec0(*base));
        copy_http_child_result_1002c570(http, child);
    }
}

void __fastcall receive_http_body_1002c060(TransportOperation*);

void finish_http_headers_1002c870(HttpOperation& http) {
    if (http.statusCode == 301 || http.statusCode == 302) follow_http_redirect_1002c6e0(http);
    else receive_http_body_1002c060(&http.operation);
}

NativeSocketOwnedObject* retain_http_child_buffer_1001e870(const TransportOperation* child) {
    NativeSocketOwnedObject* result;
    std::memcpy(&result, reinterpret_cast<const std::byte*>(child) + 0x70, sizeof(result));
    if (result) InterlockedIncrement(&result->references);
    return result;
}

void __fastcall receive_http_body_1002c060(TransportOperation* base) {
    auto& http = *reinterpret_cast<HttpOperation*>(base);
    const TransportReference child(make_receive_bytes(http.resultOffset, http.socket));
    auto* const receive = reinterpret_cast<ReceiveBytesOperation*>(child.object);
    if (http.receiveProgress)
        set_receive_progress_1001feb0(receive, nullptr, http.receiveProgress, http.receiveProgressInterval);

    if (http.output.length) {
        const bool append = http.statusCode == 206;
        if (!append && http.savedResultOffset == http.resultOffset) {
            const DWORD difference = http.savedResultLength - http.resultLength;
            const DWORD magnitude = static_cast<std::int32_t>(difference) < 0 ? 0u - difference : difference;
            if (static_cast<std::int32_t>(magnitude) <= 1) {
                finish_transport_operation_1002fae0(base, nullptr, 0);
                http.display = 0;
                return;
            }
        }
        copy_http_text(receive->destination, http.output);
        receive->append = append;
        receive->modificationTime = http.resultLength;
    }
    if (base->runMode == 1) {
        track_transport_child_10030890(base, nullptr, child.object, 4);
        start_transport_op_1002fd90(child.object, nullptr, 1, INFINITE);
        return;
    }
    if (!start_transport_op_1002fd90(child.object, nullptr, 2, remaining_http_timeout_1002fec0(*base)) &&
        !http.output.length) {
        const HttpLineReference received{retain_http_child_buffer_1001e870(child.object)};
        assign_http_reference(http.resultBuffer, received.object);
    }
    finish_transport_operation_1002fae0(base, nullptr, child.object->status);
}

BYTE __fastcall complete_http_child_1002c2b0(
    TransportOperation* base, void*, TransportOperation* child, DWORD index) {
    auto& http = *reinterpret_cast<HttpOperation*>(base);
    if (child->killed) {
        kill_transport_op_1002faa0(base, nullptr, 1);
        return 1;
    }
    if (!check_http_result_1002a960(base, child->status)) return 1;
    switch (index) {
    case 1:
        send_http_request_1002b330(base);
        break;
    case 2:
    case 3: {
        const HttpLineReference received{retain_http_child_buffer_1001e870(child)};
        const auto* line = received.get();
        if (index == 2) {
            if (parse_http_status_1002a980(http, line ? line->bytes : nullptr))
                queue_http_line_1002bfa0(base, nullptr, 3);
        } else if (line && line->length == 1) {
            finish_http_headers_1002c870(http);
        } else if (consume_http_header_1002aba0(base, nullptr, line ? line->bytes : nullptr)) {
            queue_http_line_1002bfa0(base, nullptr, 3);
        }
        break;
    }
    case 4:
        if (!http.output.length) {
            const HttpLineReference received{retain_http_child_buffer_1001e870(child)};
            assign_http_reference(http.resultBuffer, received.object);
        }
        finish_transport_operation_1002fae0(base, nullptr, child->status);
        break;
    case 5:
        copy_http_child_result_1002c570(http, *reinterpret_cast<HttpOperation*>(child));
        break;
    default:
        return 0;
    }
    return 1;
}

void __fastcall start_http_op_1002c890(TransportOperation* base) {
    auto& http = *reinterpret_cast<HttpOperation*>(base);
    const auto& proxy = http_proxy_address_10080c80();
    if (proxy.length) copy_http_text(http.proxy, proxy);
    http.resultLength = 0;
    if (http.resultText.length) {
        if (static_cast<BYTE>(http.resultText.bytes[-1]))
            grow_counted_string_10017af0(http.resultText, http.resultText.length);
        http.resultText.length = 0;
        http.resultText.bytes[0] = '\0';
    }
    http.resultOffset = 0;
    assign_http_reference(http.resultBuffer, static_cast<NativeSocketOwnedObject*>(nullptr));
    http.statusCode = 0;
    http.savedResultLength = 0;
    http.redirectCount = 0;
    http.display = 1;
    auto* const storage = framework_allocate_1005c1eb(0x98);
    TransportNativeSocketHeader* socket = nullptr;
    if (storage) {
        try {
            socket = construct_http_socket_1001e220(storage, nullptr, 0);
        } catch (...) {
            crt_free_1004be04(storage);
            throw;
        }
    }
    assign_http_reference(http.socket, socket);
    reset_counted_string_10017be0(http.redirectHost);
    reset_counted_string_10017be0(http.redirectPath);
    if (!connect_http_socket_1002b190(base) || !send_http_request_1002b330(base)) return;

    HttpLineReference received;
    auto read = [&] {
        return check_http_result_1002a960(base, receive_http_line_1001e670(
            http.socket, nullptr, &received.object, remaining_http_timeout_1002fec0(*base)));
    };
    if (!read() || !parse_http_status_1002a980(http, received.get() ? received.get()->bytes : nullptr)) return;
    while (read()) {
        const auto* line = received.get();
        if (line && line->length == 1) {
            finish_http_headers_1002c870(http);
            return;
        }
        if (!consume_http_header_1002aba0(base, nullptr, line ? line->bytes : nullptr)) return;
    }
}

const TrackedTransportMethods http_transport_methods_1006a078{
    {delete_http_op_1002a2d0, start_http_op_1002c890, complete_http_op_1002cb30}, complete_http_child_1002c2b0};

HttpOperation& construct_http_operation(void* storage, BYTE marker, BYTE hostMarker, BYTE pathMarker) {
    auto& http = *::new (storage) HttpOperation;
    auto* const base = construct_async_transport_op_1002f860(&http.operation);
    try {
        construct_tracked_transport_owner_10024be0(&http.tracker);
    } catch (...) {
        destroy_async_transport_op_1002f8d0(base);
        throw;
    }
    install_tracked_transport_methods_1006a028(base);
    http.socket = nullptr;
    http.host = {};
    http.host.allocator = hostMarker;
    http.path = {};
    http.path.allocator = pathMarker;
    http.output = {};
    http.output.allocator = marker;
    http.proxy = http.resultText = {marker, nullptr, 0, 0};
    http.redirectHost = http.redirectPath = {};
    http.redirectHost.allocator = http.redirectPath.allocator = marker;
    http.resultBuffer = nullptr;
    http.receiveProgress = nullptr;
    http.redirectCount = 0;
    return http;
}
} // namespace

// 1001E670 replaces the caller's result only after a successful blocking run.
DWORD __fastcall receive_http_line_1001e670(
    TransportNativeSocketHeader* socket, void*, NativeSocketOwnedObject** result, DWORD timeout) {
    const TransportReference operation(make_http_line_operation(socket));
    if (!start_transport_op_1002fd90(operation.object, nullptr, 2, timeout)) {
        const auto& line = *reinterpret_cast<const HttpLineOperation*>(operation.object);
        if (line.result) InterlockedIncrement(&line.result->references);
        const HttpLineReference retained{line.result};
        assign_http_reference(*result, retained.object);
    }
    return operation.object->status;
}

// 1002B190 resolves the proxy when set, then uses the common connect op.
BYTE __fastcall connect_http_socket_1002b190(TransportOperation* base) {
    const auto& http = *reinterpret_cast<const HttpOperation*>(base);
    struct Endpoint {
        TransportNativeSocketAddress value;
        ~Endpoint() { reset_counted_string_10017be0(value.host); }
    } endpoint{};
    resolve_stream_endpoint_1001ef60(endpoint.value, http.proxy.length ? http.proxy : http.host, 80);
    if (base->runMode == 1) {
        auto* const op = make_http_connect_op(nullptr, endpoint.value);
        auto* const socket = http.socket;
        track_transport_child_10030890(base, nullptr, op, 1);
        queue_stream_operation_1001f850(stream_socket(socket), op, INFINITE);
        return 0;
    }
    const auto timeout = remaining_http_timeout_1002fec0(*base);
    const TransportReference op(make_http_connect_op(http.socket, endpoint.value));
    start_transport_op_1002fd90(op.object, nullptr, 2, timeout);
    return check_http_result_1002a960(base, op.object->status);
}

// 1002B330 sends the counted header, then queues the status line in async mode.
BYTE __fastcall send_http_request_1002b330(TransportOperation* base) {
    auto& http = *reinterpret_cast<HttpOperation*>(base);
    struct Request {
        HttpLineBuilder bytes{};
        ~Request() { reset_http_line_10031e10(bytes); }
    } request;
    build_http_request(request.bytes, http);
    if (base->runMode == 1) {
        {
            const HttpLineReference packet{detach_http_bytes(request.bytes, request.bytes.length)};
            auto* const op = make_http_send_op(nullptr, packet.object);
            auto* const socket = http.socket;
            track_transport_child_10030890(base, nullptr, op, 0);
            queue_stream_operation_1001f850(stream_socket(socket), op, INFINITE);
        }
        queue_http_line_1002bfa0(base, nullptr, 2);
        return 0;
    }
    const HttpLineReference packet{detach_http_bytes(request.bytes, request.bytes.length)};
    auto* const socket = http.socket;
    const auto timeout = remaining_http_timeout_1002fec0(*base);
    const TransportReference op(make_http_send_op(socket, packet.object));
    start_transport_op_1002fd90(op.object, nullptr, 2, timeout);
    return 1; // Stock does not return or publish the synchronous send result here.
}

// 1002BFA0 binds the new line read to its tracked child index before submission.
void __fastcall queue_http_line_1002bfa0(TransportOperation* base, void*, DWORD index) {
    const auto& http = *reinterpret_cast<const HttpOperation*>(base);
    auto* const socket = http.socket;
    auto* const op = make_http_line_operation(nullptr);
    track_transport_child_10030890(base, nullptr, op, index);
    queue_stream_operation_1001f850(stream_socket(socket), op, INFINITE);
}

BYTE __fastcall consume_http_header_1002aba0(TransportOperation* base, void*, const char* line) {
    const auto* colon = std::strchr(line, ':');
    if (!colon) return 1;

    enum Header { length, type, modified, location };
    static constexpr const char* names[]{"Content-Length", "Content-Type", "Last-Modified", "Location"};
    unsigned index = 0;
    for (const auto* name : names) {
        const auto* byte = line;
        while (byte != colon) {
            const int expected = crt_uppercase_1004aa30(static_cast<signed char>(*name));
            if (crt_uppercase_1004aa30(static_cast<signed char>(*byte)) != expected || !*name) break;
            ++byte;
            ++name;
        }
        if (byte == colon) break;
        ++index;
    }

    const auto* value = skip_http_spaces(colon + 1);
    auto& http = *reinterpret_cast<HttpOperation*>(base);
    switch (index) {
    case length:
        http.resultOffset = static_cast<DWORD>(crt_decimal_100494e0(value));
        break;
    case type:
        assign_transport_text(http.resultText, value, static_cast<DWORD>(std::strlen(value)));
        break;
    case modified:
        http.resultLength = parse_http_date_1002ad60(colon + 1);
        break;
    case location:
        return parse_http_redirect_1002aa00(base, nullptr, value);
    }
    return 1;
}

void prefix_http_proxy_filename_1002ef50(SierraCountedString& filename) {
    const auto& prefix = transport_version_path_10033870();
    ScopedHttpText combined(prefix.allocator);
    copy_http_text(combined.value, prefix);
    if (filename.length > 0xfffffffdu - combined.value.length) throw_transport_string_length_10056720();
    if (filename.length) {
        const auto length = combined.value.length + filename.length;
        if (combined.value.capacity < length) grow_counted_string_10017af0(combined.value, length);
        std::memcpy(combined.value.bytes + combined.value.length, filename.bytes, filename.length);
        combined.value.length = length;
        combined.value.bytes[length] = '\0';
    }
    ScopedHttpText result(combined.value.allocator);
    copy_http_text(result.value, combined.value);
    reset_counted_string_10017be0(combined.value);
    copy_http_text(filename, result.value);
}

TransportOperation* __fastcall construct_http_get_1002a120(
    void* storage, void*, const CountedStartupText* host, const CountedStartupText* path) {
    const auto marker = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(host));
    auto& http = construct_http_operation(storage, marker, host->allocator, path->allocator);
    auto* const base = &http.operation;
    try {
        copy_http_text(http.host, *host);
        copy_http_text(http.path, *path);
        base->methods = &http_transport_methods_1006a078.operation;
        initialize_http_proxy_10029df0();
    } catch (...) {
        destroy_http_op_1002a2f0(base);
        throw;
    }
    return base;
}

TransportOperation* __fastcall construct_http_get_1002a4b0(
    void* storage, void*, const CountedStartupText* address) {
    const auto marker = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(address));
    auto& http = construct_http_operation(storage, marker, marker, marker);
    auto* const base = &http.operation;
    base->methods = &http_transport_methods_1006a078.operation;
    try {
        initialize_http_proxy_10029df0();
        split_http_url_1002a4b0(http, *address);
    } catch (...) {
        destroy_http_op_1002a2f0(base);
        throw;
    }
    return base;
}

void __fastcall set_http_get_progress_1002a8f0(
    TransportOperation* base, void*, TransportCompletion* progress, DWORD interval) {
    auto& http = *reinterpret_cast<HttpOperation*>(base);
    assign_http_reference(http.receiveProgress, progress);
    http.receiveProgressInterval = interval;
}

namespace {

enum class FtpState : DWORD { greeting, user, password, directory, type, passive, restart, retrieve };

struct FtpGetOperation {
    TransportOperation operation;
    TrackedTransportOwner tracker;
    TransportNativeSocketHeader* control;
    TransportNativeSocketHeader* data;
    SierraCountedString host, path, output, user, password, directory, file;
    NativeSocketOwnedObject* result;
    int reply;
    TransportCompletion* progress;
    DWORD progressInterval;
    TransportNativeSocketAddress endpoint;
    BYTE binary, resume;
    DWORD offset;
    FtpState state;
};
static_assert(sizeof(FtpGetOperation) == 0x144 && offsetof(FtpGetOperation, tracker) == 0x44 &&
    offsetof(FtpGetOperation, control) == 0x88 && offsetof(FtpGetOperation, data) == 0x8c &&
    offsetof(FtpGetOperation, host) == 0x90 && offsetof(FtpGetOperation, path) == 0xa0 &&
    offsetof(FtpGetOperation, output) == 0xb0 && offsetof(FtpGetOperation, user) == 0xc0 &&
    offsetof(FtpGetOperation, password) == 0xd0 && offsetof(FtpGetOperation, directory) == 0xe0 &&
    offsetof(FtpGetOperation, file) == 0xf0 && offsetof(FtpGetOperation, result) == 0x100 &&
    offsetof(FtpGetOperation, reply) == 0x104 && offsetof(FtpGetOperation, progress) == 0x108 &&
    offsetof(FtpGetOperation, progressInterval) == 0x10c && offsetof(FtpGetOperation, endpoint) == 0x110 &&
    offsetof(FtpGetOperation, binary) == 0x138 && offsetof(FtpGetOperation, resume) == 0x139 &&
    offsetof(FtpGetOperation, offset) == 0x13c && offsetof(FtpGetOperation, state) == 0x140);

std::string_view ftp_text(const SierraCountedString& text) {
    return {text.bytes ? text.bytes : "", text.length};
}

void assign_ftp_text(SierraCountedString& text, std::string_view bytes) {
    assign_transport_text(text, bytes.data(), static_cast<DWORD>(bytes.size()));
}

void split_ftp_url_10026070(FtpGetOperation& ftp, const CountedStartupText& address, BYTE credentials) {
    auto url = ftp_text(address);
    const auto scheme = url.find("://");
    if (scheme != url.npos) url.remove_prefix(scheme + 3);
    if (credentials) {
        // 10026300 removes the first colon before it searches backward for '@'.
        const auto colon = url.find(':');
        if (colon != url.npos) {
            assign_ftp_text(ftp.user, url.substr(0, colon));
            url.remove_prefix(colon + 1);
        }
        const auto at = url.rfind('@', url.find('/'));
        if (at != url.npos) {
            assign_ftp_text(ftp.password, url.substr(0, at));
            url.remove_prefix(at + 1);
        }
    }
    const auto slash = url.find('/');
    assign_ftp_text(ftp.host, url.substr(0, slash));
    if (slash == url.npos) return;
    const auto path = url.substr(slash + 1);
    assign_ftp_text(ftp.path, path);
    const auto last = path.rfind('/');
    if (last != path.npos) assign_ftp_text(ftp.directory, path.substr(0, last));
    assign_ftp_text(ftp.file, last == path.npos ? path : path.substr(last + 1));
}

void destroy_ftp_get_10025ea0(FtpGetOperation& ftp) {
    reset_counted_string_10017be0(ftp.endpoint.host);
    release_transport_reference(ftp.progress);
    release_http_reference(ftp.result);
    for (auto* text : {&ftp.file, &ftp.directory, &ftp.password, &ftp.user, &ftp.output, &ftp.path, &ftp.host})
        reset_counted_string_10017be0(*text);
    release_transport_reference(ftp.data);
    release_transport_reference(ftp.control);
    destroy_tracked_transport_op_10018dd0(&ftp.operation);
}

void* __fastcall delete_ftp_get_10025e80(TransportOperation* base, void*, unsigned flags) {
    destroy_ftp_get_10025ea0(*reinterpret_cast<FtpGetOperation*>(base));
    if (flags & 1) crt_free_1004be04(base);
    return base;
}

void __fastcall complete_ftp_get_10027860(TransportOperation* base) {
    auto& ftp = *reinterpret_cast<FtpGetOperation*>(base);
    clear_tracked_transport_op_10030a20(base);
    for (auto** socket : {&ftp.control, &ftp.data}) {
        if (!*socket) continue;
        close_native_socket_1001e120(**socket);
        assign_http_reference(*socket, static_cast<TransportNativeSocketHeader*>(nullptr));
    }
}

void queue_ftp_child(FtpGetOperation& ftp, TransportNativeSocketHeader* socket, TransportOperation* child, DWORD index) {
    track_transport_child_10030890(&ftp.operation, nullptr, child, index);
    queue_stream_operation_1001f850(stream_socket(socket), child, INFINITE);
}

bool connect_ftp_socket(FtpGetOperation& ftp, TransportNativeSocketHeader* socket,
                        const TransportNativeSocketAddress& endpoint, DWORD index) {
    auto& base = ftp.operation;
    if (base.runMode == 1) {
        queue_ftp_child(ftp, socket, make_http_connect_op(nullptr, endpoint), index);
        return false;
    }
    const TransportReference child(make_http_connect_op(socket, endpoint));
    start_transport_op_1002fd90(child.object, nullptr, 2, remaining_http_timeout_1002fec0(base));
    return check_http_result_1002a960(&base, child.object->status);
}

void queue_ftp_line_100269f0(FtpGetOperation& ftp) {
    queue_ftp_child(ftp, ftp.control, make_http_line_operation(nullptr), 2);
}

bool send_ftp_command_10026ab0(FtpGetOperation& ftp) {
    HttpLineBuilder bytes{};
    struct Reset {
        HttpLineBuilder& bytes;
        ~Reset() { reset_http_line_10031e10(bytes); }
    } reset{bytes};
    const auto append = [&](std::string_view part) {
        append_http_bytes(bytes, part.data(), static_cast<DWORD>(part.size()));
    };
    switch (ftp.state) {
    case FtpState::user: append("USER "); append(ftp_text(ftp.user)); break;
    case FtpState::password: append("PASS "); append(ftp_text(ftp.password)); break;
    case FtpState::directory: append("CWD "); append(ftp_text(ftp.directory)); break;
    case FtpState::type: append(ftp.binary ? "TYPE I" : "TYPE A"); break;
    case FtpState::passive: append("PASV"); break;
    case FtpState::restart: {
        append("REST ");
        char number[12];
        const auto end = std::to_chars(number, number + sizeof(number), static_cast<std::int32_t>(ftp.offset));
        append({number, static_cast<std::size_t>(end.ptr - number)});
        break;
    }
    case FtpState::retrieve: append("RETR "); append(ftp_text(ftp.file)); break;
    case FtpState::greeting: break;
    }
    append("\r\n");
    const HttpLineReference packet{detach_http_bytes(bytes, bytes.length)};
    auto& base = ftp.operation;
    if (base.runMode == 1) {
        queue_ftp_child(ftp, ftp.control, make_http_send_op(nullptr, packet.object), 0);
        queue_ftp_line_100269f0(ftp);
    } else {
        const TransportReference child(make_http_send_op(ftp.control, packet.object));
        start_transport_op_1002fd90(child.object, nullptr, 2, remaining_http_timeout_1002fec0(base));
    }
    // The blocking send does not publish its status. Both branches return true.
    return true;
}

bool parse_ftp_passive_10026ef0(FtpGetOperation& ftp, const char* line) {
    const char* tuple = std::strchr(line, '(');
    int a, b, c, d, high, low;
    if (!tuple || crt_scan_text_1004b31f(tuple, "(%d,%d,%d,%d,%d,%d)", &a, &b, &c, &d, &high, &low) != 6) {
        finish_transport_operation_1002fae0(&ftp.operation, nullptr, 0x186fa);
        return false;
    }
    auto& endpoint = ftp.endpoint;
    endpoint.address = {};
    endpoint.address.sin_family = AF_INET;
    endpoint.address.sin_addr.s_addr = htonl(((((static_cast<DWORD>(a) << 8) | b) << 8) | c) << 8 | d);
    endpoint.address.sin_port = htons(static_cast<USHORT>((static_cast<unsigned>(static_cast<BYTE>(high)) << 8) | low));
    reset_counted_string_10017be0(endpoint.host);
    endpoint.valid = 1;
    return true;
}

void capture_ftp_result(FtpGetOperation& ftp, TransportOperation* child) {
    if (!ftp.output.length) {
        const HttpLineReference received{retain_http_child_buffer_1001e870(child)};
        assign_http_reference(ftp.result, received.object);
    }
}

void receive_ftp_data_10027320(FtpGetOperation& ftp) {
    auto& base = ftp.operation;
    const TransportReference child(make_receive_bytes(0, ftp.data));
    auto* const receive = reinterpret_cast<ReceiveBytesOperation*>(child.object);
    if (ftp.progress) set_receive_progress_1001feb0(receive, nullptr, ftp.progress, ftp.progressInterval);
    if (ftp.output.length) {
        copy_http_text(receive->destination, ftp.output);
        receive->append = ftp.resume;
    }
    if (base.runMode == 1) {
        track_transport_child_10030890(&base, nullptr, child.object, 4);
        start_transport_op_1002fd90(child.object, nullptr, 1, INFINITE);
    } else {
        if (!start_transport_op_1002fd90(child.object, nullptr, 2, remaining_http_timeout_1002fec0(base)))
            capture_ftp_result(ftp, child.object);
        finish_transport_operation_1002fae0(&base, nullptr, child.object->status);
    }
}

bool consume_ftp_reply_10026fb0(FtpGetOperation& ftp, TransportOperation* child) {
    auto& base = ftp.operation;
    if (!check_http_result_1002a960(&base, child->status)) return false;
    const HttpLineReference received{retain_http_child_buffer_1001e870(child)};
    const auto* line = received.get();
    if (line && line->length >= 4 && line->bytes[3] == '-') {
        if (base.runMode == 1) queue_ftp_line_100269f0(ftp);
        return true;
    }
    if (crt_scan_text_1004b31f(line ? line->bytes : nullptr, "%d", &ftp.reply) != 1) {
        finish_transport_operation_1002fae0(&base, nullptr, 0x186f8);
        return false;
    }
    if ((ftp.reply < 200 || ftp.reply >= 300) && ftp.reply != 331 &&
        ftp.reply != 125 && ftp.reply != 150 && ftp.reply != 350 && ftp.reply != 504) {
        finish_transport_operation_1002fae0(&base, nullptr, 0x186f9);
        return false;
    }
    switch (ftp.state) {
    case FtpState::greeting: ftp.state = FtpState::user; break;
    case FtpState::user:
        if (ftp.reply == 331) {
            ftp.state = FtpState::password;
            break;
        }
        [[fallthrough]];
    case FtpState::password:
        ftp.state = ftp.directory.length ? FtpState::directory : FtpState::type;
        break;
    case FtpState::directory: ftp.state = FtpState::type; break;
    case FtpState::type: ftp.state = FtpState::passive; break;
    case FtpState::passive:
        if (!parse_ftp_passive_10026ef0(ftp, line->bytes)) return false;
        ftp.state = ftp.resume ? FtpState::restart : FtpState::retrieve;
        if (!connect_ftp_socket(ftp, ftp.data, ftp.endpoint, 3)) return false;
        break;
    case FtpState::restart:
        if (ftp.reply == 504) ftp.resume = 0;
        ftp.state = FtpState::retrieve;
        break;
    case FtpState::retrieve:
        receive_ftp_data_10027320(ftp);
        return false;
    default:
        return false;
    }
    return send_ftp_command_10026ab0(ftp);
}

BYTE __fastcall complete_ftp_child_100274d0(TransportOperation* base, void*, TransportOperation* child, DWORD index) {
    auto& ftp = *reinterpret_cast<FtpGetOperation*>(base);
    if (child->killed) {
        kill_transport_op_1002faa0(base, nullptr, 1);
        return 1;
    }
    if (!check_http_result_1002a960(base, child->status)) return 1;
    switch (index) {
    case 1: queue_ftp_line_100269f0(ftp); break;
    case 2: consume_ftp_reply_10026fb0(ftp, child); break;
    case 3: send_ftp_command_10026ab0(ftp); break;
    case 4:
        capture_ftp_result(ftp, child);
        finish_transport_operation_1002fae0(base, nullptr, child->status);
        break;
    default: return 0;
    }
    return 1;
}

void __fastcall start_ftp_get_10027620(TransportOperation* base) {
    auto& ftp = *reinterpret_cast<FtpGetOperation*>(base);
    assign_http_reference(ftp.result, static_cast<NativeSocketOwnedObject*>(nullptr));
    ftp.reply = 0;
    if (ftp.resume) {
        DWORD modified;
        if (!read_transfer_resume_metadata(ftp.output.bytes ? ftp.output.bytes : "", ftp.offset, modified))
            ftp.resume = 0;
    }
    for (auto** socket : {&ftp.control, &ftp.data}) {
        auto* storage = framework_allocate_1005c1eb(sizeof(TransportStreamSocket));
        TransportNativeSocketHeader* replacement = nullptr;
        if (storage) {
            try {
                replacement = construct_http_socket_1001e220(storage, nullptr, 0);
            } catch (...) {
                crt_free_1004be04(storage);
                throw;
            }
        }
        assign_http_reference(*socket, replacement);
    }
    ftp.state = FtpState::greeting;
    {
        TransportNativeSocketAddress endpoint{};
        resolve_stream_endpoint_1001ef60(endpoint, ftp.host, 21);
        if (!connect_ftp_socket(ftp, ftp.control, endpoint, 1)) return;
    }
    for (;;) {
        const TransportReference child(make_http_line_operation(ftp.control));
        start_transport_op_1002fd90(child.object, nullptr, 2, remaining_http_timeout_1002fec0(*base));
        if (!consume_ftp_reply_10026fb0(ftp, child.object)) return;
    }
}

const TrackedTransportMethods ftp_get_methods_1006a03c{
    {delete_ftp_get_10025e80, start_ftp_get_10027620, complete_ftp_get_10027860}, complete_ftp_child_100274d0};
} // namespace

TransportOperation* __fastcall construct_ftp_get_10026070(
    void* storage, void*, const CountedStartupText* address, BYTE parseCredentials) {
    auto& ftp = *::new (storage) FtpGetOperation{};
    auto* const base = construct_async_transport_op_1002f860(&ftp.operation);
    try {
        construct_tracked_transport_owner_10024be0(&ftp.tracker);
    } catch (...) {
        destroy_async_transport_op_1002f8d0(base);
        throw;
    }
    install_tracked_transport_methods_1006a028(base);
    for (auto* text : {&ftp.host, &ftp.path, &ftp.output, &ftp.user, &ftp.password, &ftp.directory, &ftp.file})
        text->allocator = parseCredentials;
    base->methods = &ftp_get_methods_1006a03c.operation;
    ftp.binary = 1;
    try {
        assign_ftp_text(ftp.user, "anonymous");
        assign_ftp_text(ftp.password, "anonymous");
        split_ftp_url_10026070(ftp, *address, parseCredentials);
    } catch (...) {
        destroy_ftp_get_10025ea0(ftp);
        throw;
    }
    return base;
}

void __fastcall set_ftp_get_progress_10026780(
    TransportOperation* base, void*, TransportCompletion* progress, DWORD interval) {
    auto& ftp = *reinterpret_cast<FtpGetOperation*>(base);
    assign_http_reference(ftp.progress, progress);
    ftp.progressInterval = interval;
}

namespace {

struct DirectoryTrackedOperation {
    TransportOperation operation;
    TrackedTransportOwner tracker;

    DirectoryTrackedOperation() {
        construct_async_transport_op_1002f860(&operation);
        try {
            construct_tracked_transport_owner_10024be0(&tracker);
        } catch (...) {
            destroy_async_transport_op_1002f8d0(&operation);
            throw;
        }
        install_tracked_transport_methods_1006a028(&operation);
    }
    ~DirectoryTrackedOperation() { destroy_tracked_transport_op_10018dd0(&operation); }
};
static_assert(sizeof(DirectoryTrackedOperation) == 0x88 && offsetof(DirectoryTrackedOperation, tracker) == 0x44);

struct DirectoryBlobDelete {
    void operator()(NativeSocketOwnedObject* object) const { release_socket_owner(object); }
};
using DirectoryBlob = std::unique_ptr<NativeSocketOwnedObject, DirectoryBlobDelete>;

DirectoryBlob copy_directory_blob(std::string_view bytes) {
    auto* const line = ::new (framework_allocate_1005c1eb(sizeof(HttpLine)))
        HttpLine{{http_line_methods_1006a0d4, 1}, nullptr, static_cast<DWORD>(bytes.size())};
    DirectoryBlob retained(&line->reference);
    if (!bytes.empty()) {
        line->bytes = static_cast<char*>(framework_allocate_1005c1eb(line->length));
        std::memcpy(line->bytes, bytes.data(), line->length);
    }
    return retained;
}

std::string_view directory_blob_bytes(const NativeSocketOwnedObject* object) {
    const auto* const buffer = reinterpret_cast<const HttpLine*>(object);
    return buffer && buffer->length ? std::string_view(buffer->bytes, buffer->length) : std::string_view{};
}

struct DirectoryData {
    std::string key;
    DirectoryBlob value;
};
struct DirectoryRow {
    char kind;
    std::wstring name, displayName;
    DirectoryBlob address;
    std::vector<DirectoryData> data;
};

// 10031280 and 10031550..10031810 consume little-endian counted fields.
class DirectoryReader {
public:
    explicit DirectoryReader(std::string_view bytes) : bytes_(bytes) {}

    explicit operator bool() const { return valid_; }

    std::string_view take(std::size_t length) {
        if (length > bytes_.size()) {
            valid_ = false;
            bytes_ = {};
            return {};
        }
        const auto result = bytes_.substr(0, length);
        bytes_.remove_prefix(length);
        return result;
    }

    template<class T>
    T read() {
        T result{};
        const auto field = take(sizeof(T));
        if (!field.empty()) std::memcpy(&result, field.data(), sizeof(T));
        return result;
    }

    std::wstring wide() {
        const auto count = read<WORD>();
        const auto field = take(count * sizeof(wchar_t));
        std::wstring result(field.size() / sizeof(wchar_t), L'\0');
        if (!field.empty()) std::memcpy(result.data(), field.data(), field.size());
        return result;
    }

private:
    std::string_view bytes_;
    bool valid_ = true;
};

constexpr DWORD directoryNoEndpoints = 0x186d6;
constexpr DWORD directoryMultipleFailures = 0x186d5;
constexpr DWORD directoryNextFrame = 0x186da;
constexpr DWORD directoryBadReply = 0x186de;
constexpr DWORD directoryBadFrameLength = 0x186b7;

// 10033CC0. The reply flags control the fields in every record on this page.
DWORD read_directory_response_10033cc0(std::vector<DirectoryRow>& rows, std::string_view frame) {
    DirectoryReader reader(frame);
    const auto messageClass = reader.read<BYTE>();
    const auto service = reader.read<WORD>();
    const auto message = reader.read<WORD>();
    if (messageClass != 5 || service != 2 || message != 3) return directoryBadReply;
    const auto status = reader.read<std::int16_t>();
    if (status < 0) return static_cast<DWORD>(status);
    const bool finalPage = (reader.read<BYTE>() & 0x80) != 0;
    const auto flags = reader.read<DWORD>();
    const auto count = reader.read<WORD>();
    for (unsigned i = 0; i < count && reader; ++i) {
        DirectoryRow row{};
        if (flags & 0x10) row.kind = reader.read<char>();
        if (row.kind == 'S' || !(flags & 5)) {
            if (flags & 0x01000000) reader.take(reader.read<WORD>() * sizeof(wchar_t));
            if (flags & 0x02000000) row.name = reader.wide();
            if (flags & 0x04000000) {
                const auto address = reader.take(reader.read<BYTE>());
                if (reader) row.address = copy_directory_blob(address);
            }
        } else if (row.kind == 'D' || !(flags & 2)) {
            if (flags & 0x10000) reader.take(reader.read<WORD>() * sizeof(wchar_t));
            if (flags & 0x20000) row.name = reader.wide();
            if (flags & 0x40000) reader.take(1);
        }
        if (flags & 0x20) row.displayName = reader.wide();
        for (const DWORD field : {0x100ul, 0x40ul, 0x80ul, 0x2000ul})
            if (flags & field) reader.take(4);
        if (flags & 0x800) {
            const auto objects = reader.read<WORD>();
            for (unsigned j = 0; j < objects && reader; ++j) {
                DirectoryData data;
                if (flags & 0x200) data.key = reader.take(reader.read<BYTE>());
                if (flags & 0x400) {
                    const auto bytes = reader.take(reader.read<WORD>());
                    if (reader) data.value = copy_directory_blob(bytes);
                }
                row.data.push_back(std::move(data));
            }
        }
        if (flags & 0x1000) {
            const auto lists = reader.read<WORD>();
            for (unsigned j = 0; j < lists && reader; ++j) {
                reader.take(1);
                reader.take(10 * reader.read<WORD>());
            }
        }
        if (reader) rows.push_back(std::move(row));
    }
    if (!reader) return directoryBadReply;
    return finalPage ? 0 : directoryNextFrame;
}

// 10028820 / 100318D0 use the ANSI code page and then the first wide NUL.
void append_directory_path_segment(std::wstring& path, std::string_view segment) {
    path.push_back(L'/');
    if (segment.empty()) return;
    const auto start = path.size();
    path.resize(start + segment.size() + 1, L'\0');
    MultiByteToWideChar(CP_ACP, 0, segment.data(), static_cast<int>(segment.size()),
                        path.data() + start, static_cast<int>(segment.size()));
    path.resize(start + std::char_traits<wchar_t>::length(path.data() + start));
}

// 10034A90 / 10034550. The four-byte frame length includes the length word itself.
DirectoryBlob build_directory_request_10034a90(const SierraCountedString& product,
                                                 const SierraCountedString& extra, DWORD flags) {
    std::wstring path;
    path.reserve(product.length + extra.length + 9);
    append_directory_path_segment(path, {product.bytes ? product.bytes : "", product.length});
    path += L"/Version";
    if (extra.length) append_directory_path_segment(path, {extra.bytes, extra.length});

    if ((flags & 2) && (flags & 5)) flags |= 0x10;
    const auto pathBytes = static_cast<DWORD>(path.size() * sizeof(wchar_t));
    const DWORD length = 19 + pathBytes;
    auto* const line = ::new (framework_allocate_1005c1eb(sizeof(HttpLine)))
        HttpLine{{http_line_methods_1006a0d4, 1}, nullptr, length};
    DirectoryBlob retained(&line->reference);
    line->bytes = static_cast<char*>(framework_allocate_1005c1eb(length));
    char* output = line->bytes;
    const auto write = [&output](auto value) {
        std::memcpy(output, &value, sizeof(value));
        output += sizeof(value);
    };
    write(length);
    write(BYTE{5});
    write(WORD{2});
    write(WORD{103});
    write(flags);
    write(WORD{0}); // No entity limit.
    write(static_cast<WORD>(path.size()));
    std::memcpy(output, path.data(), pathBytes);
    output += pathBytes;
    write(WORD{0}); // All data object types.
    return retained;
}

struct DirectoryFrameOperation {
    TransportExtendedSocketOp extended;
    HttpLineBuilder input{};
    DWORD length, received;
    bool readingPrefix;
};

// The framed receive at 100205D0..100208A7 reads a four-byte length, then the body.
DWORD __fastcall poll_directory_frame_10020880(TransportSocketOp* operation) {
    auto& frame = *reinterpret_cast<DirectoryFrameOperation*>(operation);
    auto* const socket = frame.extended.socket;
    for (;;) {
        auto* const bytes = frame.readingPrefix ? reinterpret_cast<char*>(&frame.length) : frame.input.bytes;
        const DWORD count = frame.readingPrefix ? sizeof(frame.length) : frame.length;
        wait_native_socket_readable_1001dce0(socket, nullptr, remaining_http_timeout_1002fec0(operation->operation));
        int received = 0;
        const auto status = receive_native_socket_1001deb0(
            socket, nullptr, bytes + frame.received, static_cast<int>(count - frame.received), &received);
        frame.received += received;
        if (frame.received == count) {
            if (!frame.readingPrefix) {
                frame.input.length = count;
                return 0;
            }
            if (frame.length <= sizeof(DWORD) || frame.length >= 0x3e800) return directoryBadFrameLength;
            frame.length -= sizeof(DWORD);
            reserve_http_bytes(frame.input, frame.length);
            frame.readingPrefix = false;
            frame.received = 0;
        } else if (status != transportTimedOut || !remaining_http_timeout_1002fec0(operation->operation)) {
            return status;
        }
    }
}

DWORD __fastcall begin_directory_frame_100205d0(TransportSocketOp* operation) {
    auto& frame = *reinterpret_cast<DirectoryFrameOperation*>(operation);
    frame.readingPrefix = true;
    frame.received = 0;
    return poll_directory_frame_10020880(operation);
}

void* __fastcall delete_directory_frame_10019270(TransportOperation* operation, void*, unsigned flags) {
    auto* const frame = reinterpret_cast<DirectoryFrameOperation*>(operation);
    reset_http_line_10031e10(frame->input);
    release_transport_reference(frame->extended.socket);
    destroy_async_transport_op_1002f8d0(operation);
    if (flags & 1) crt_free_1004be04(frame);
    return frame;
}

TransportOperation* make_directory_frame(TransportNativeSocketHeader* socket);
TransportOperation* __fastcall clone_directory_frame_100191f0(const TransportOperation* operation) {
    return make_directory_frame(reinterpret_cast<const DirectoryFrameOperation*>(operation)->extended.socket);
}

const SocketOperationMethods directory_frame_methods_10069dec{
    {{delete_directory_frame_10019270, start_socket_operation_10020a40, complete_socket_operation_10020a90},
     begin_directory_frame_100205d0, poll_directory_frame_10020880},
    clone_directory_frame_100191f0};

TransportOperation* make_directory_frame(TransportNativeSocketHeader* socket) {
    auto& frame = *::new (framework_allocate_1005c1eb(sizeof(DirectoryFrameOperation))) DirectoryFrameOperation;
    auto* const base = initialize_socket_operation(frame.extended, socket);
    base->methods = &directory_frame_methods_10069dec.socket.operation;
    frame.extended.interests[0] = 1;
    return base;
}

using DirectoryEndpoint = DirectoryServerContext::Endpoint;

// 10019930 shuffles the shared order once. 10019B90 moves failed endpoints to the tail.
std::vector<DirectoryEndpoint> directory_endpoints_10019930(DirectoryServerContext& context) {
    const std::lock_guard lock(context.mutex);
    auto& endpoints = context.endpoints;
    if (context.shuffleEnabled && !context.shuffled) {
        auto& seed = crt_get_thread_data_1004d8e1()->randomSeed;
        seed = static_cast<int>(crt_time_1004ad45(nullptr));
        for (std::size_t i = 1; i < endpoints.size(); ++i) {
            seed = static_cast<int>(static_cast<DWORD>(seed) * 0x343fd + 0x269ec3);
            auto value = (static_cast<DWORD>(seed) >> 16) & 0x7fff;
            for (DWORD limit = 0x7fff; limit < i + 1 && limit != MAXDWORD;) {
                limit = (limit << 15) | 0x7fff;
                value = (value << 15) | 0x7fff;
            }
            std::swap(endpoints[i], endpoints[value % (i + 1)]);
        }
        context.shuffled = true;
    }
    return endpoints;
}

enum class DirectoryStage { connect, send, receive };
struct DirectoryQuery {
    DirectoryTrackedOperation base;
    std::shared_ptr<DirectoryServerContext> context;
    DirectoryBlob request;
    std::vector<DirectoryEndpoint> endpoints;
    std::vector<DirectoryRow> rows;
    TransportNativeSocketHeader* socket = nullptr;
    std::size_t nextEndpoint = 0;
    DirectoryStage stage = DirectoryStage::connect;
    DWORD lastError = 0x186a4;
    bool uniformErrors = false;

    DirectoryQuery(const std::shared_ptr<DirectoryServerContext>& context, DirectoryBlob request)
        : context(context), request(std::move(request)) {}
    ~DirectoryQuery() { release_transport_reference(socket); }
};

void demote_directory_endpoint_10019b90(DirectoryQuery& query) {
    if (!query.nextEndpoint || !query.context) return;
    auto& context = *query.context;
    const std::lock_guard lock(context.mutex);
    auto& endpoints = context.endpoints;
    const auto match = std::find(endpoints.begin(), endpoints.end(), query.endpoints[query.nextEndpoint - 1]);
    if (match != endpoints.end()) std::rotate(match, match + 1, endpoints.end());
}

void close_directory_socket(DirectoryQuery& query) {
    if (auto* const socket = std::exchange(query.socket, nullptr)) {
        close_native_socket_1001e120(*socket);
        release_transport_reference(socket);
    }
}

void __fastcall complete_directory_query_1001af40(TransportOperation* operation) {
    auto& query = *reinterpret_cast<DirectoryQuery*>(operation);
    clear_tracked_transport_op_10030a20(operation);
    if (operation->status == transportTimedOut) demote_directory_endpoint_10019b90(query);
    close_directory_socket(query);
}

void* __fastcall delete_directory_query_100348b0(TransportOperation* operation, void*, unsigned flags) {
    auto* const query = reinterpret_cast<DirectoryQuery*>(operation);
    query->~DirectoryQuery();
    if (flags & 1) crt_free_1004be04(query);
    return query;
}

// 1001A820 starts a fresh socket and drops the previous server's partial pages.
TransportOperation* connect_directory_endpoint_1001a820(DirectoryQuery& query) {
    const auto& packed = query.endpoints[query.nextEndpoint++];
    query.rows.clear();
    TransportNativeSocketAddress address{};
    address.address.sin_family = AF_INET;
    std::memcpy(&address.address.sin_port, packed.data(), 2);
    std::memcpy(&address.address.sin_addr, packed.data() + 2, 4);
    address.valid = 1;
    auto* const storage = framework_allocate_1005c1eb(sizeof(TransportStreamSocket));
    try {
        query.socket = construct_http_socket_1001e220(storage, nullptr, nativeStreamSocket);
    } catch (...) {
        crt_free_1004be04(storage);
        throw;
    }
    InterlockedIncrement(&query.socket->references);
    return make_http_connect_op(query.socket, address);
}

void directory_attempt_failed_1001a050(DirectoryQuery& query, DWORD status) {
    auto& base = query.base.operation;
    if (query.lastError == 0x186a4) query.uniformErrors = true;
    else if (query.lastError != status) query.uniformErrors = false;
    query.lastError = status;
    if (base.runMode != 1 && !remaining_http_timeout_1002fec0(base)) {
        finish_transport_operation_1002fae0(&base, nullptr, transportTimedOut);
        return;
    }
    close_directory_socket(query);
    demote_directory_endpoint_10019b90(query);
    query.stage = DirectoryStage::connect;
}

void accept_directory_stage(DirectoryQuery& query, TransportOperation& child) {
    auto& base = query.base.operation;
    if (child.killed) {
        kill_transport_op_1002faa0(&base, nullptr, 1);
    } else if (child.status) {
        directory_attempt_failed_1001a050(query, child.status);
    } else if (query.stage == DirectoryStage::connect) {
        query.stage = DirectoryStage::send;
    } else if (query.stage == DirectoryStage::send) {
        query.stage = DirectoryStage::receive;
    } else {
        const auto& frame = reinterpret_cast<const DirectoryFrameOperation&>(child).input;
        const auto status = read_directory_response_10033cc0(query.rows, {frame.bytes, frame.length});
        if (status == directoryBadReply) directory_attempt_failed_1001a050(query, status);
        else if (status != directoryNextFrame) finish_transport_operation_1002fae0(&base, nullptr, status);
    }
}

void run_directory_query(DirectoryQuery& query) {
    auto& base = query.base.operation;
    while (base.status == transportPending) {
        TransportOperation* child = nullptr;
        switch (query.stage) {
        case DirectoryStage::connect:
            if (query.nextEndpoint == query.endpoints.size()) {
                const auto status = query.uniformErrors ? query.lastError : directoryMultipleFailures;
                finish_transport_operation_1002fae0(&base, nullptr, status);
                return;
            }
            child = connect_directory_endpoint_1001a820(query);
            break;
        case DirectoryStage::send:
            child = make_http_send_op(query.socket, query.request.get());
            break;
        case DirectoryStage::receive:
            child = make_directory_frame(query.socket);
            break;
        }
        const TransportReference retained(child);
        constexpr DWORD stageTimeout = 20000; // 10019E80.
        if (base.runMode == 1) {
            track_transport_child_10030890(&base, nullptr, child, 1);
            queue_stream_operation_1001f850(stream_socket(query.socket), child, stageTimeout);
            return;
        }
        const auto remaining = remaining_http_timeout_1002fec0(base);
        start_transport_op_1002fd90(child, nullptr, 2, remaining < stageTimeout ? remaining : stageTimeout);
        accept_directory_stage(query, *child);
    }
}

void __fastcall start_directory_query_1001ae30(TransportOperation* operation) {
    auto& query = *reinterpret_cast<DirectoryQuery*>(operation);
    query.nextEndpoint = 0;
    query.stage = DirectoryStage::connect;
    query.lastError = 0x186a4;
    query.uniformErrors = false;
    if (query.context) query.endpoints = directory_endpoints_10019930(*query.context);
    if (query.endpoints.empty()) finish_transport_operation_1002fae0(operation, nullptr, directoryNoEndpoints);
    else run_directory_query(query);
}

BYTE __fastcall complete_directory_child_1001a5b0(
    TransportOperation* operation, void*, TransportOperation* child, DWORD index) {
    if (index != 1) return 0;
    auto& query = *reinterpret_cast<DirectoryQuery*>(operation);
    accept_directory_stage(query, *child);
    run_directory_query(query);
    return 1;
}

const TrackedTransportMethods directory_query_methods_1006a148{
    {delete_directory_query_100348b0, start_directory_query_1001ae30, complete_directory_query_1001af40},
    complete_directory_child_1001a5b0};

TransportOperation* make_directory_query_10034850(const std::shared_ptr<DirectoryServerContext>& context,
    const SierraCountedString& product, const SierraCountedString& extra, DWORD flags) {
    auto request = build_directory_request_10034a90(product, extra, flags);
    auto* const storage = framework_allocate_1005c1eb(sizeof(DirectoryQuery));
    try {
        auto& query = *::new (storage) DirectoryQuery(context, std::move(request));
        query.base.operation.methods = &directory_query_methods_1006a148.operation;
        return &query.base.operation;
    } catch (...) {
        crt_free_1004be04(storage);
        throw;
    }
}

struct PatchProtocolText {
    CountedStartupText text{};

    PatchProtocolText() = default;
    PatchProtocolText(const PatchProtocolText& source) {
        text.allocator = source.text.allocator;
        assign(source.view());
    }
    PatchProtocolText& operator=(const PatchProtocolText&) = delete;
    ~PatchProtocolText() { reset_counted_string_10017be0(text); }

    std::string_view view() const { return {text.bytes ? text.bytes : "", text.length}; }
    void assign(std::string_view value) {
        assign_transport_text(text, value.data(), static_cast<DWORD>(value.size()));
    }
};

struct PatchProtocolWideText {
    CountedStartupText text{};

    explicit PatchProtocolWideText(std::wstring_view name) {
        if (name.empty()) return;
        const auto length = static_cast<DWORD>(name.size());
        const auto capacity = length | 0x1fu;
        auto* const bytes = static_cast<char*>(framework_allocate_1005c1eb(sizeof(wchar_t) * (capacity + 2)));
        bytes[1] = 0;
        std::memcpy(bytes + 2, name.data(), sizeof(wchar_t) * length);
        std::memset(bytes + 2 + sizeof(wchar_t) * length, 0, sizeof(wchar_t));
        text = {{0, bytes + 2, length, capacity}};
    }
    ~PatchProtocolWideText() { if (text.bytes) crt_free_1004be04(text.bytes - 2); }
};

struct PatchProtocolBlob {
    NativeSocketOwnedObject* object = nullptr;

    PatchProtocolBlob() = default;
    explicit PatchProtocolBlob(NativeSocketOwnedObject* source) { assign(source); }
    PatchProtocolBlob(const PatchProtocolBlob& source) : PatchProtocolBlob(source.object) {}
    PatchProtocolBlob& operator=(const PatchProtocolBlob&) = delete;
    ~PatchProtocolBlob() { release_socket_owner(object); }
    void assign(NativeSocketOwnedObject* source) { assign_http_reference(object, source); }
};

struct PatchVersionKey { PatchProtocolText key; };
struct PatchDescriptionValue { PatchProtocolText key, description; };
struct PatchAttributeValue { PatchProtocolText key; PatchProtocolBlob blob; };
static_assert(sizeof(PatchVersionKey) == 0x10 && sizeof(PatchDescriptionValue) == 0x20 &&
              sizeof(PatchAttributeValue) == 0x14 && sizeof(PatchProtocolWideText) == 0x10);

// 1002CD50, 1002CE80, 1002CFB0. The workers traverse these native tree layouts.
template<class Value>
struct PatchProtocolTree {
    using Node = TransportSentinel<sizeof(Value)>;
    static constexpr auto width = sizeof(Value);

    TransportTree tree{};

    PatchProtocolTree() {
        auto* const nil = allocate_node(nullptr, nullptr);
        nil->color = nil->nil = 1;
        tree.nil = &nil->links;
        try {
            auto* const head = allocate_node(nullptr, tree.nil);
            tree.head = &head->links;
            head->links.left = head->links.right = tree.head;
        } catch (...) {
            crt_free_1004be04(nil);
            throw;
        }
    }
    PatchProtocolTree(const PatchProtocolTree& source) : PatchProtocolTree() {
        tree.compare = source.tree.compare;
        tree.allowEqualKeys = source.tree.allowEqualKeys;
        auto* const root = clone_branch(source, source.tree.head->parent, tree.head);
        tree.head->parent = root;
        if (root != tree.nil) {
            tree.head->left = transport_tree_extreme<width, true>(root);
            tree.head->right = transport_tree_extreme<width, false>(root);
        }
        tree.size = source.tree.size;
    }
    PatchProtocolTree& operator=(const PatchProtocolTree&) = delete;
    ~PatchProtocolTree() {
        clear();
        crt_free_1004be04(tree.head);
        crt_free_1004be04(tree.nil);
    }

    void clear() {
        destroy_branch(tree.head->parent);
        tree.head->parent = tree.nil;
        tree.head->left = tree.head->right = tree.head;
        tree.size = 0;
    }

    bool contains(std::string_view key) const {
        for (auto* node = tree.head->parent; node != tree.nil;) {
            const auto order = key.compare(value(node).key.view());
            if (!order) return true;
            node = order < 0 ? node->left : node->right;
        }
        return false;
    }

    Value& insert(std::string_view key) {
        return value(insert_transport_tree_value<width>(tree,
            [&](TransportTreeNode* node) { return key.compare(value(node).key.view()); },
            [&](TransportTreeNode* parent, TransportTreeNode* nil) {
                auto* const node = allocate_node(nil, parent);
                auto* const payload = ::new (node->payload) Value{};
                try {
                    payload->key.assign(key);
                } catch (...) {
                    payload->~Value();
                    crt_free_1004be04(node);
                    throw;
                }
                return node;
            }));
    }

private:
    static Node* allocate_node(TransportTreeNode* nil, TransportTreeNode* parent) {
        auto* const node = ::new (framework_allocate_1005c1eb(sizeof(Node))) Node;
        node->links = {nil, parent, nil};
        node->color = node->nil = 0;
        return node;
    }

    static Value& value(TransportTreeNode* node) {
        return *std::launder(reinterpret_cast<Value*>(reinterpret_cast<Node*>(node)->payload));
    }

    void destroy_branch(TransportTreeNode* node) {
        while (node != tree.nil) {
            destroy_branch(node->right);
            auto* const left = node->left;
            value(node).~Value();
            crt_free_1004be04(node);
            node = left;
        }
    }

    TransportTreeNode* clone_branch(const PatchProtocolTree& source, TransportTreeNode* from,
                                    TransportTreeNode* parent) {
        if (from == source.tree.nil) return tree.nil;
        auto* const node = allocate_node(tree.nil, parent);
        node->color = transport_tree_color<width>(from);
        try {
            ::new (node->payload) Value(value(from));
        } catch (...) {
            crt_free_1004be04(node);
            throw;
        }
        try {
            node->links.left = clone_branch(source, from->left, &node->links);
            node->links.right = clone_branch(source, from->right, &node->links);
        } catch (...) {
            destroy_branch(&node->links);
            throw;
        }
        return &node->links;
    }
};
static_assert(sizeof(PatchProtocolTree<PatchVersionKey>) == 0x14 &&
              sizeof(TransportSentinel<0x10>) == 0x20 && sizeof(TransportSentinel<0x20>) == 0x30 &&
              sizeof(TransportSentinel<0x14>) == 0x24);

// One pointer at +A8 retains the same shared context through both patch operations.
struct PatchDirectoryOwner {
    std::shared_ptr<DirectoryServerContext> context;
    volatile LONG references;
};
struct PatchDirectoryReference {
    PatchDirectoryOwner* owner;

    explicit PatchDirectoryReference(DirectoryServerContext* context) {
        auto retained = context ? context->shared_from_this() : std::shared_ptr<DirectoryServerContext>{};
        owner = ::new (framework_allocate_1005c1eb(sizeof(PatchDirectoryOwner)))
            PatchDirectoryOwner{std::move(retained), 1};
    }
    PatchDirectoryReference(const PatchDirectoryReference& source) : owner(source.owner) {
        InterlockedIncrement(&owner->references);
    }
    PatchDirectoryReference& operator=(const PatchDirectoryReference&) = delete;
    ~PatchDirectoryReference() {
        if (InterlockedDecrement(&owner->references) > 0) return;
        owner->~PatchDirectoryOwner();
        crt_free_1004be04(owner);
    }
};

// 10024940 compares unsigned bytes, then length. It does not parse version numbers.
int __cdecl compare_patch_version_10024940(const SierraCountedString* lhs, const SierraCountedString* rhs) {
    const auto count = lhs->length < rhs->length ? lhs->length : rhs->length;
    const int order = count ? std::memcmp(lhs->bytes, rhs->bytes, count) : 0;
    if (order) return order < 0 ? -1 : 1;
    return lhs->length < rhs->length ? -1 : lhs->length != rhs->length;
}

struct PatchTransportState {
    DirectoryTrackedOperation base;
    PatchProtocolText product, extra;
    PatchDirectoryReference directory;
    PatchProtocolTree<PatchVersionKey> types, versions, excluded;
    PatchProtocolText latest;
    decltype(&compare_patch_version_10024940) compare = compare_patch_version_10024940;
    PatchProtocolTree<PatchDescriptionValue> descriptions, excludedDescriptions;

    PatchTransportState(DirectoryServerContext* context, const CountedStartupText& productName)
        : directory(context) {
        product.text.allocator = extra.text.allocator = static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(context));
        product.assign({productName.bytes ? productName.bytes : "", productName.length});
    }
    PatchTransportState(const PatchTransportState& version)
        : product(version.product), extra(version.extra), directory(version.directory),
          versions(version.versions), excluded(version.excluded), descriptions(version.descriptions) {}
};
static_assert(sizeof(PatchTransportState) == 0x124 && offsetof(PatchTransportState, product) == 0x88 &&
              offsetof(PatchTransportState, extra) == 0x98 && offsetof(PatchTransportState, directory) == 0xa8 &&
              offsetof(PatchTransportState, types) == 0xac && offsetof(PatchTransportState, versions) == 0xc0 &&
              offsetof(PatchTransportState, excluded) == 0xd4 && offsetof(PatchTransportState, latest) == 0xe8 &&
              offsetof(PatchTransportState, compare) == 0xf8 && offsetof(PatchTransportState, descriptions) == 0xfc &&
              offsetof(PatchTransportState, excludedDescriptions) == 0x110);

std::string directory_name_10031a30(std::wstring_view wide) {
    if (wide.empty()) return {};
    std::string result(wide.size(), '\0');
    const int count = static_cast<int>(wide.size());
    WideCharToMultiByte(CP_ACP, 0, wide.data(), count, result.data(), count, nullptr, nullptr);
    result.resize(std::char_traits<char>::length(result.c_str()));
    return result;
}

struct PatchProtocolEntry {
    PatchProtocolText source, target;
    PatchProtocolWideText name;
    DWORD checksum = 0, size = 0;
    PatchProtocolBlob payload;
    PatchProtocolTree<PatchAttributeValue> attributes;

    explicit PatchProtocolEntry(const DirectoryRow& row) : name(row.displayName), payload(row.address.get()) {
        const auto narrow = directory_name_10031a30(row.name);
        const std::string_view version = narrow;
        const auto split = version.find('~');
        if (split != version.npos) source.assign(version.substr(0, split));
        target.assign(split == version.npos ? version : version.substr(split + 1));
        for (const auto& attribute : row.data) {
            const auto value = directory_blob_bytes(attribute.value.get());
            if (attribute.key == "_cs" || attribute.key == "_ps") {
                if (value.size() == sizeof(DWORD)) {
                    // 10025B10 is an identity on the raw checksum DWORD.
                    auto& word = attribute.key == "_cs" ? checksum : size;
                    std::memcpy(&word, value.data(), sizeof(word));
                }
            } else {
                attributes.insert(attribute.key).blob.assign(attribute.value.get());
            }
        }
    }
};
static_assert(sizeof(PatchProtocolEntry) == 0x50 && offsetof(PatchProtocolEntry, name) == 0x20 &&
              offsetof(PatchProtocolEntry, checksum) == 0x30 && offsetof(PatchProtocolEntry, payload) == 0x38 &&
              offsetof(PatchProtocolEntry, attributes) == 0x3c);

struct PatchProtocolNode {
    PatchProtocolNode *next, *previous;
    alignas(PatchProtocolEntry) std::byte entry[sizeof(PatchProtocolEntry)];
};
static_assert(sizeof(PatchProtocolNode) == 0x58 && offsetof(PatchProtocolNode, entry) == 8);

struct PatchProtocolList {
    BYTE allocator;
    PatchProtocolNode* head;
    DWORD size = 0;

    explicit PatchProtocolList(BYTE marker) : allocator(marker) {
        head = ::new (framework_allocate_1005c1eb(sizeof(PatchProtocolNode))) PatchProtocolNode;
        head->next = head->previous = head;
    }
    ~PatchProtocolList() {
        clear();
        crt_free_1004be04(head);
    }

    void clear() {
        auto* node = head->next;
        while (node != head) {
            auto* const next = node->next;
            std::launder(reinterpret_cast<PatchProtocolEntry*>(node->entry))->~PatchProtocolEntry();
            crt_free_1004be04(node);
            node = next;
        }
        head->next = head->previous = head;
        size = 0;
    }

    void append(const DirectoryRow& row) {
        auto* const node = ::new (framework_allocate_1005c1eb(sizeof(PatchProtocolNode))) PatchProtocolNode;
        try {
            ::new (node->entry) PatchProtocolEntry(row);
        } catch (...) {
            crt_free_1004be04(node);
            throw;
        }
        node->next = head;
        node->previous = head->previous;
        node->previous->next = node;
        head->previous = node;
        ++size;
    }
};

// 100289A0 lowercases the description up to its first NUL, then scans for "pt".
bool excludes_patch_version_100289a0(const PatchTransportState& state, std::string_view description) {
    std::string lower(description.substr(0, description.find('\0')));
    for (char& byte : lower) byte = static_cast<char>(crt_lowercase_1004bade(static_cast<signed char>(byte)));
    std::string_view types;
    for (std::size_t start = 0; start < lower.size();) {
        const auto space = lower.find(' ', start);
        auto newline = lower.find('\n', space);
        if (newline == lower.npos) newline = lower.find('\r', space);
        if (std::string_view(lower).substr(start, space - start) == "pt") {
            const auto begin = space == lower.npos ? 0 : space + 1;
            if (newline != lower.npos) {
                const auto cr = lower.find('\r', begin);
                if (cr < newline) {
                    lower.erase(cr, 1);
                    --newline;
                }
            }
            types = std::string_view(lower).substr(begin, newline - begin);
            break;
        }
        if (newline == lower.npos) break;
        start = newline + 1;
    }
    while (!types.empty()) {
        const auto comma = types.find(',');
        const auto token = types.substr(0, comma);
        if (!token.empty() && !state.types.contains(token)) return true;
        if (comma == types.npos) break;
        types.remove_prefix(comma + 1);
    }
    return false;
}

// 10028F10 resets membership and latest, but leaves both description maps in place.
void read_patch_versions_10028f10(PatchTransportState& state, const DirectoryRow& row) {
    state.versions.clear();
    state.excluded.clear();
    state.latest.assign({});
    for (const auto& item : row.data) {
        const auto data = directory_blob_bytes(item.value.get());
        if (item.value && excludes_patch_version_100289a0(state, data)) {
            state.excluded.insert(item.key);
            state.excludedDescriptions.insert(item.key).description.assign(data);
        } else {
            if (state.latest.view().empty() || std::string_view(item.key).compare(state.latest.view()) > 0)
                state.latest.assign(item.key);
            state.versions.insert(item.key);
            auto& description = state.descriptions.insert(item.key).description;
            if (item.value) description.assign(data);
        }
    }
}

} // namespace

struct PatchVersionOperation {
    PatchTransportState state;
};

struct PatchListOperation {
    PatchTransportState state;
    PatchProtocolList entries;

    explicit PatchListOperation(const PatchVersionOperation& version)
        : state(version.state), entries(static_cast<BYTE>(reinterpret_cast<std::uintptr_t>(&version))) {
        state.product.text.allocator = entries.allocator;
    }
};
static_assert(sizeof(PatchVersionOperation) == 0x124 && sizeof(PatchListOperation) == 0x130 &&
              offsetof(PatchListOperation, entries) == 0x124 && offsetof(PatchProtocolList, head) == 4);

namespace {

void finish_patch_version_10029950(TransportOperation* operation, const DirectoryQuery& query) {
    auto status = query.base.operation.status;
    if (!status) {
        if (query.rows.empty()) status = directoryBadReply;
        else read_patch_versions_10028f10(reinterpret_cast<PatchVersionOperation*>(operation)->state, query.rows.front());
    }
    finish_transport_operation_1002fae0(operation, nullptr, status);
}

void finish_patch_list_10025690(TransportOperation* operation, const DirectoryQuery& query) {
    const auto status = query.base.operation.status;
    if (!status) {
        auto& patch = *reinterpret_cast<PatchListOperation*>(operation);
        for (const auto& row : query.rows) {
            if (row.kind == 'D') read_patch_versions_10028f10(patch.state, row);
            else patch.entries.append(row);
        }
    }
    finish_transport_operation_1002fae0(operation, nullptr, status);
}

template<auto Finish>
BYTE __fastcall complete_patch_directory_child(TransportOperation* operation, void*, TransportOperation* child, DWORD) {
    Finish(operation, *reinterpret_cast<const DirectoryQuery*>(child));
    return 1;
}

template<auto Finish>
void start_patch_directory_query(PatchTransportState& state, DWORD flags) {
    auto* const parent = &state.base.operation;
    const TransportReference child(
        make_directory_query_10034850(state.directory.owner->context, state.product.text, state.extra.text, flags));
    if (parent->runMode == 1) {
        track_transport_child_10030890(parent, nullptr, child.object, 0);
        start_transport_op_1002fd90(child.object, nullptr, 1, INFINITE);
    } else {
        start_transport_op_1002fd90(child.object, nullptr, 2, remaining_http_timeout_1002fec0(*parent));
        Finish(parent, *reinterpret_cast<const DirectoryQuery*>(child.object));
    }
}

void __fastcall start_patch_version_10029a20(TransportOperation* operation) {
    auto& state = reinterpret_cast<PatchVersionOperation*>(operation)->state;
    state.versions.clear();
    state.excluded.clear();
    state.latest.assign({});
    start_patch_directory_query<finish_patch_version_10029950>(state, 0x0e01);
}

void __fastcall start_patch_list_10025bc0(TransportOperation* operation) {
    auto& patch = *reinterpret_cast<PatchListOperation*>(operation);
    patch.entries.clear();
    start_patch_directory_query<finish_patch_list_10025690>(
        patch.state, patch.state.versions.tree.size ? 0x06000e22 : 0x06000e23);
}

template<class Operation>
void* __fastcall delete_patch_operation(TransportOperation* operation, void*, unsigned flags) {
    auto* const patch = reinterpret_cast<Operation*>(operation);
    patch->~Operation();
    if (flags & 1) crt_free_1004be04(patch);
    return patch;
}

const TrackedTransportMethods patch_version_methods_1006a064{
    {delete_patch_operation<PatchVersionOperation>, start_patch_version_10029a20, clear_tracked_transport_op_10030a20},
    complete_patch_directory_child<finish_patch_version_10029950>}; // 10029750, 10029A10
const TrackedTransportMethods patch_list_methods_1006a000{
    {delete_patch_operation<PatchListOperation>, start_patch_list_10025bc0, clear_tracked_transport_op_10030a20},
    complete_patch_directory_child<finish_patch_list_10025690>}; // 10024CF0, 10025BB0

} // namespace

PatchVersionOperation* __fastcall construct_patch_version_10029510(
    void* storage, void*, DirectoryServerContext* context, const CountedStartupText* product) {
    auto* const patch = ::new (storage) PatchVersionOperation{{context, *product}};
    patch->state.base.operation.methods = &patch_version_methods_1006a064.operation;
    return patch;
}

PatchListOperation* __fastcall construct_patch_list_10024ec0(void* storage, void*, PatchVersionOperation* version) {
    auto* const patch = ::new (storage) PatchListOperation(*version);
    patch->state.base.operation.methods = &patch_list_methods_1006a000.operation;
    return patch;
}

namespace {

// 1002EE20 uses full-string copies and the non-truncating append path of 1000BD80.
void make_transport_version_file_name_1002ee20(TransportString& result, const TransportString& path) {
    constexpr char suffix[] = "_wonapiversion.txt";
    constexpr std::uint32_t suffixLength = sizeof(suffix) - 1;
    TransportString combined{path.allocator, nullptr, 0, 0};
    assign_transport_text(combined, path.bytes, path.length);
    try {
        if (0xffffffffu - combined.length <= suffixLength) throw_transport_string_length_10056720();
        const auto length = combined.length + suffixLength;
        if (length > 0xfffffffd) throw_transport_string_length_10056720();
        if (combined.capacity < length) grow_counted_string_10017af0(combined, length);
        std::memcpy(combined.bytes + combined.length, suffix, suffixLength);
        combined.length = length;
        combined.bytes[length] = '\0';
        result.allocator = combined.allocator;
        result.bytes = nullptr;
        result.length = 0;
        result.capacity = 0;
        assign_transport_text(result, combined.bytes, combined.length);
    } catch (...) {
        reset_counted_string_10017be0(combined);
        throw;
    }
    reset_counted_string_10017be0(combined);
}

void write_transport_version_file_10033540(UpdateTransport* core) {
    if (version_file_written_10080cd0) return;
    version_file_written_10080cd0 = 1;
    TransportString fileName;
    make_transport_version_file_name_1002ee20(fileName, transport_version_path_10033870());
    const char* const path = fileName.bytes ? fileName.bytes : "";
    if (auto* const readable = crt_open_stream_10049769(path, "r")) {
        crt_close_stream_1004967f(readable);
        if (auto* const writable = crt_open_stream_10049769(path, "w")) {
            crt_print_stream_100496fc(writable, "%s\n", core->version.bytes ? core->version.bytes : "");
            crt_close_stream_1004967f(writable);
        }
    }
    reset_counted_string_10017be0(fileName);
}

int start_transport_winsock_1001d620() {
    if (!winsock_users_1008080c) {
        WSADATA data;
        if (const int error = WSAStartup(0x0101, &data)) return error;
    }
    ++winsock_users_1008080c;
    return 0;
}
void stop_transport_winsock_1001d660() {
    if (winsock_users_1008080c > 0 && --winsock_users_1008080c == 0) WSACleanup();
}

struct ExtendedSocketEntry {
    SOCKET handle;
    TransportOperation* operation;
};
static_assert(sizeof(ExtendedSocketEntry) == 8 && sizeof(SOCKET) == sizeof(u_int) &&
              offsetof(fd_set, fd_array) == sizeof(u_int));

TransportOperation* extended_socket_operation(TransportTreeNode* node) {
    TransportOperation* operation;
    const auto& payload = reinterpret_cast<TransportSentinel<8>*>(node)->payload;
    std::memcpy(&operation, payload + offsetof(ExtendedSocketEntry, operation), sizeof(operation));
    return operation;
}

void replace_extended_socket_operation(TransportTreeNode* node, TransportOperation* replacement) {
    auto* const previous = extended_socket_operation(node);
    if (previous == replacement) return;
    release_transport_op(previous);
    InterlockedIncrement(&replacement->references);
    auto& payload = reinterpret_cast<TransportSentinel<8>*>(node)->payload;
    std::memcpy(payload + offsetof(ExtendedSocketEntry, operation), &replacement, sizeof(replacement));
}

TransportTreeNode* extended_socket_bound(const TransportTree& tree, SOCKET handle, bool upper = false) {
    auto* bound = tree.head;
    for (auto* node = tree.head->parent; node != tree.nil;) {
        const auto key = transport_tree_key<8>(node);
        if (upper ? handle < key : handle <= key) {
            bound = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return bound;
}

// 10022330 grows the two parallel arrays without taking any additional operation references.
template<class T>
void reserve_extended_socket_array(ExtendedSocketArray<T>& array, int capacity) {
    if (capacity <= array.capacity) return;
    auto* const old = array.entries;
    array.entries = static_cast<T*>(framework_allocate_1005c1eb(sizeof(T) * capacity));
    if (array.count) std::memcpy(array.entries, old, sizeof(T) * array.count);
    crt_free_1004be04(old);
    array.capacity = capacity;
}

template<class T>
void append_extended_socket_array(ExtendedSocketArray<T>& array, T value) {
    if (array.count == array.capacity)
        reserve_extended_socket_array(array, array.capacity < 16 ? 32 : array.capacity * 2);
    array.entries[array.count++] = value;
}

// 10021DB0 wakes select, not the base thread event.
constexpr std::uint32_t extended_socket_wake_packet_1007af00 = 1;
char extended_socket_received_wake_100807e8;

void __fastcall signal_extended_socket_10021db0(TransportThread* thread) {
    auto& socket = *reinterpret_cast<TransportExtendedSocket*>(thread);
    send_native_socket_1001dd90(socket.wake, nullptr,
        reinterpret_cast<const char*>(&extended_socket_wake_packet_1007af00), 1, nullptr);
}

// 10021C40 leaves the current tree node in place when the pump already owns its iterator.
void __fastcall remove_extended_socket_interests_10021c40(
    TransportExtendedSocket* self, void*, TransportSocketOp* operation, int currentChannel) {
    auto& socket = *self;
    const TransportSectionLock lock(socket.socket.lock);
    const TransportReference retained(operation ? &operation->operation : nullptr);
    auto& op = *reinterpret_cast<TransportExtendedSocketOp*>(operation);
    for (int channel = 0; channel != 3; ++channel) {
        if (!op.interests[channel]) continue;
        const int index = op.indices[channel];
        if (index < 0) continue;
        auto& handles = socket.handles[channel];
        auto& owners = socket.owners[channel];
        if (channel != currentChannel) {
            auto& tree = socket.operations[channel];
            const auto handle = handles.entries[index];
            erase_transport_tree_range<8>(tree, extended_socket_bound(tree, handle),
                extended_socket_bound(tree, handle, true));
        }
        const int last = handles.count - 1;
        if (index != last) {
            const auto handle = handles.entries[index];
            handles.entries[index] = handles.entries[last];
            handles.entries[last] = handle;
            auto* const owner = owners.entries[index];
            owners.entries[index] = owners.entries[last];
            owners.entries[last] = owner;
            reinterpret_cast<TransportExtendedSocketOp*>(owners.entries[index])->indices[channel] = index;
        }
        --handles.count;
        --owners.count;
        op.indices[channel] = -1;
    }
    operation->queued = 0;
    socket.socket.thread.methods->signal(&socket.socket.thread);
}

void __fastcall remove_extended_socket_op_10021c30(TransportThread* thread, void*, TransportSocketOp* op) {
    remove_extended_socket_interests_10021c40(reinterpret_cast<TransportExtendedSocket*>(thread), nullptr, op, -1);
}

// 100219D0 replaces the existing operation when an interest already owns that socket.
void __fastcall add_extended_socket_op_100219d0(TransportThread* thread, void*, TransportSocketOp* operation) {
    auto& socket = *reinterpret_cast<TransportExtendedSocket*>(thread);
    auto& op = *reinterpret_cast<TransportExtendedSocketOp*>(operation);
    const TransportSectionLock lock(socket.socket.lock);
    const auto handle = op.socket->handle;
    for (int channel = 0; channel != 3; ++channel) {
        if (!op.interests[channel]) continue;
        auto& tree = socket.operations[channel];
        const auto previousSize = tree.size;
        TransportTreeNode* node;
        {
            const TransportReference pending(&operation->operation);
            const TransportReference entry(pending.object);
            node = insert_transport_tree_node(tree, ExtendedSocketEntry{handle, entry.object});
        }
        if (tree.size == previousSize) {
            kill_transport_op_1002faa0(extended_socket_operation(node), nullptr, 1);
            remove_extended_socket_interests_10021c40(&socket, nullptr,
                reinterpret_cast<TransportSocketOp*>(extended_socket_operation(node)), channel);
            replace_extended_socket_operation(node, &operation->operation);
        }
        node = insert_transport_tree_node(tree, ExtendedSocketEntry{handle, nullptr});
        replace_extended_socket_operation(node, &operation->operation);
        op.indices[channel] = socket.handles[channel].count;
        append_extended_socket_array(socket.handles[channel], handle);
        append_extended_socket_array(socket.owners[channel], operation);
    }
    operation->queued = 1;
    thread->methods->signal(thread);
}

void __fastcall pump_extended_socket_10021dd0(TransportThread* thread, void*, DWORD delay) {
    auto& socket = *reinterpret_cast<TransportExtendedSocket*>(thread);
    const auto set_handles = [](fd_set* set) {
        return reinterpret_cast<SOCKET*>(reinterpret_cast<char*>(set) + offsetof(fd_set, fd_array));
    };
    TransportSectionLock lock(socket.socket.lock);
    for (int channel = 0; channel != 3; ++channel) {
        const auto& handles = socket.handles[channel];
        auto& snapshot = socket.snapshots[channel];
        if (snapshot.capacity < handles.capacity) {
            crt_free_1004be04(snapshot.storage);
            snapshot.storage = static_cast<fd_set*>(
                framework_allocate_1005c1eb(sizeof(u_int) + sizeof(SOCKET) * handles.capacity));
            snapshot.selected = snapshot.storage;
            snapshot.capacity = handles.capacity;
        }
        std::memcpy(set_handles(snapshot.selected), handles.entries, sizeof(SOCKET) * handles.count);
        snapshot.selected->fd_count = handles.count;
    }
    lock.leave();
    timeval timeout{static_cast<long>(delay / 1000), static_cast<long>((delay % 1000) * 1000)};
    const int ready = select(0, socket.snapshots[0].selected, socket.snapshots[1].selected,
        socket.snapshots[2].selected, &timeout);
    if (ready == 0) return;

    lock.enter();
    for (int channel = 0; channel != 3; ++channel) {
        auto& tree = socket.operations[channel];
        if (ready > 0) {
            auto* const set = socket.snapshots[channel].selected;
            const auto* const handles = set_handles(set);
            for (u_int index = 0; index < set->fd_count; ++index) {
                const auto handle = handles[index];
                auto* const node = extended_socket_bound(tree, handle);
                if (node == tree.head || transport_tree_key<8>(node) != handle) continue;
                auto* const op = reinterpret_cast<TransportSocketOp*>(extended_socket_operation(node));
                if (poll_transport_socket_op_10020be0(op)) {
                    remove_extended_socket_interests_10021c40(&socket, nullptr, op, channel);
                    erase_transport_tree_node<8>(tree, node, next_transport_tree_node<8>(node));
                }
            }
        } else {
            // If select failed, poll every registered operation to find the bad socket.
            for (auto* node = tree.head->left; node != tree.head;) {
                auto* const op = reinterpret_cast<TransportSocketOp*>(extended_socket_operation(node));
                const bool done = poll_transport_socket_op_10020be0(op);
                if (done) remove_extended_socket_interests_10021c40(&socket, nullptr, op, channel);
                auto* const next = next_transport_tree_node<8>(node);
                if (done) erase_transport_tree_node<8>(tree, node, next);
                node = next;
            }
        }
    }
    lock.leave();
    if (ready > 0) {
        while (!receive_native_socket_1001deb0(socket.wake, nullptr,
                   &extended_socket_received_wake_100807e8, 1, nullptr)) {}
    }
}

void __fastcall clear_extended_socket_10021810(TransportThread* thread) {
    auto& socket = *reinterpret_cast<TransportExtendedSocket*>(thread);
    for (int channel = 0; channel != 3; ++channel) {
        auto& tree = socket.operations[channel];
        for (auto* node = tree.head->left; node != tree.head; node = next_transport_tree_node<8>(node)) {
            auto* const op = reinterpret_cast<TransportSocketOp*>(extended_socket_operation(node));
            if (op->queued) {
                op->queued = 0;
                kill_transport_op_1002faa0(&op->operation, nullptr, 1);
            }
        }
        erase_transport_tree_range<8>(tree, tree.head->left, tree.head);
        if (channel) {
            reserve_extended_socket_array(socket.handles[channel], 0);
            socket.handles[channel].count = 0;
            reserve_extended_socket_array(socket.owners[channel], 0);
            socket.owners[channel].count = 0;
        }
    }
    // Entry zero in the read set is the wake socket; it is never in the map.
    reserve_extended_socket_array(socket.handles[0], 1);
    socket.handles[0].count = 1;
    reserve_extended_socket_array(socket.owners[0], 1);
    socket.owners[0].count = 1;
}

// 10021650 destroys each map and then its head and nil sentinels.
void destroy_extended_socket_maps(TransportExtendedSocket& socket, int constructed) {
    while (constructed) {
        auto& tree = socket.operations[--constructed];
        try {
            erase_transport_tree_range<8>(tree, tree.head->left, tree.head);
            free_transport_tree_sentinels(tree);
        } catch (...) {
            destroy_extended_socket_maps(socket, constructed);
            throw;
        }
    }
}

void destroy_extended_socket_after_wake(TransportExtendedSocket& socket) {
    for (int channel = 2; channel >= 0; --channel)
        crt_free_1004be04(socket.owners[channel].entries); // 10022320
    for (int channel = 2; channel >= 0; --channel)
        crt_free_1004be04(socket.handles[channel].entries);
    try {
        destroy_extended_socket_maps(socket, 3);
    } catch (...) {
        destroy_socket_base_10020b90(&socket.socket);
        throw;
    }
    destroy_socket_base_10020b90(&socket.socket);
}

void destroy_extended_socket_members(TransportExtendedSocket& socket) {
    for (int channel = 2; channel >= 0; --channel)
        crt_free_1004be04(socket.snapshots[channel].storage); // 10021600
    try {
        release_transport_reference(socket.wake);
    } catch (...) {
        destroy_extended_socket_after_wake(socket);
        throw;
    }
    destroy_extended_socket_after_wake(socket);
}

TransportThread* __fastcall delete_extended_socket_10021610(TransportThread*, void*, unsigned);
const TransportSocketMethods transport_extended_socket_methods_10069fd0{
    {start_transport_thread_10020ad0, join_transport_thread_10020b10, is_transport_thread_current_10020b20,
     run_socket_base_10020bc0, delete_extended_socket_10021610, signal_extended_socket_10021db0},
    add_extended_socket_op_100219d0, remove_extended_socket_op_10021c30, pump_extended_socket_10021dd0,
    clear_extended_socket_10021810, socket_needs_thread_10020b40
};

void __fastcall destroy_extended_socket_10021720(TransportExtendedSocket* self) {
    auto& socket = *self;
    socket.socket.thread.methods = &transport_extended_socket_methods_10069fd0.thread;
    try {
        clear_extended_socket_10021810(&socket.socket.thread);
        stop_transport_winsock_1001d660();
    } catch (...) {
        destroy_extended_socket_members(socket);
        throw;
    }
    destroy_extended_socket_members(socket);
}

TransportThread* __fastcall delete_extended_socket_10021610(TransportThread* thread, void*, unsigned flags) {
    destroy_extended_socket_10021720(reinterpret_cast<TransportExtendedSocket*>(thread));
    if (flags & 1) crt_free_1004be04(thread);
    return thread;
}

void connect_extended_socket_wake(TransportNativeSocketHeader* socket) {
    struct Host {
        SierraCountedString name{};
        ~Host() { reset_counted_string_10017be0(name); }
    } host;
    constexpr char loopback_1007b00c[] = "127.0.0.1";
    assign_transport_text(host.name, loopback_1007b00c, sizeof(loopback_1007b00c) - 1);
    const auto port = transport_native_socket_port_1001d5d0(socket);
    TransportNativeSocketAddress endpoint;
    construct_native_socket_address_1001e9d0(&endpoint, nullptr, &host.name, port);
    connect_native_socket_1001d9c0(socket, nullptr, &endpoint);
}

void construct_extended_socket_wake(TransportExtendedSocket& socket) {
    auto* const storage = framework_allocate_1005c1eb(sizeof(TransportNativeSocketHeader));
    try {
        socket.wake = storage ? construct_native_socket_1001d0d0(storage, nullptr, 1) : nullptr;
    } catch (...) {
        crt_free_1004be04(storage);
        throw;
    }
    if (socket.wake) InterlockedIncrement(&socket.wake->references);
    bind_native_socket_1001d870(socket.wake, nullptr, 0, 0);
    connect_extended_socket_wake(socket.wake);
}

void initialize_transport_10033180(UpdateTransport* core) {
    constexpr char version[] = "wonapi090401";
    assign_transport_text(core->version, version, sizeof(version) - 1);
    won_api_core_10080ccc = core;
    core->started = 0;
    core->startPump = 0;
    core->startSocketAndTimer = 1;
    core->socket = nullptr;
    start_transport_winsock_1001d620();
}

void __fastcall start_transport_10033610(UpdateTransport* core) {
    if (core->started) return;
    core->started = 1;
    write_transport_version_file_10033540(core);
    if (!core->socket) core->socket = allocate_simple_socket(nullptr);
    core->socket->pumpInCaller = core->startSocketAndTimer == 0;
    if (core->startSocketAndTimer) {
        auto* const socket = &core->socket->thread;
        const auto* const methods = reinterpret_cast<const TransportSocketMethods*>(socket->methods);
        if (methods->needsThread(socket)) start_transport_thread_if_idle_10031d80(&core->socket->thread);
        start_transport_thread_if_idle_10031d80(&core->timer.thread);
    }
    if (core->startPump) start_transport_thread_if_idle_10031d80(&core->pump);
}

void __fastcall stop_transport_10033750(UpdateTransport* core) {
    if (!core->started) return;
    core->started = 0;
    request_transport_thread_stop_10031da0(&core->pump);
    request_transport_thread_stop_10031da0(&core->timer.thread);
    request_transport_thread_stop_10031da0(&core->socket->thread);
    wait_transport_thread_10031df0(&core->pump);
    wait_transport_thread_10031df0(&core->timer.thread);
    wait_transport_thread_10031df0(&core->socket->thread);
    cancel_transport_timers_10030d20(&core->timer);
    auto* const socket = &core->socket->thread;
    reinterpret_cast<const TransportSocketMethods*>(socket->methods)->clear(socket);
    drain_transport_ops_100300c0(&core->operations);
}

void destroy_transport_members(UpdateTransport* core, unsigned constructed) {
    if (constructed >= 5) destroy_transport_thread_base_10031d60(&core->pump);
    if (constructed >= 4) reset_counted_string_10017be0(core->versionPath);
    if (constructed >= 3) reset_counted_string_10017be0(core->version);
    if (constructed >= 2) {
        try {
            destroy_transport_timer_10030c40(&core->timer);
        } catch (...) {
            destroy_transport_container_1002fff0(&core->operations);
            throw;
        }
    }
    if (constructed >= 1) destroy_transport_container_1002fff0(&core->operations);
}

void destroy_transport_10033440(UpdateTransport* core) {
    core->methods = &transport_methods_1006a10c;
    try {
        stop_transport_10033750(core);
        if (core->socket) {
            auto* const socket = &core->socket->thread;
            socket->methods->destroy(socket, nullptr, 1);
        }
        stop_transport_winsock_1001d660();
        won_api_core_10080ccc = nullptr;
    } catch (...) {
        destroy_transport_members(core, 5);
        throw;
    }
    destroy_transport_members(core, 5);
}

} // namespace

// 100212B0: ECX is the 0xE0 allocation; there are no stack arguments.
TransportSocket* __fastcall construct_extended_socket_100212b0(void* storage) {
    auto* const socket = ::new (storage) TransportExtendedSocket;
    construct_socket_base_10020aa0(&socket->socket);
    int maps = 0;
    try {
        for (; maps != 3; ++maps) construct_transport_tree<8>(socket->operations[maps], 0);
    } catch (...) {
        destroy_extended_socket_maps(*socket, maps);
        destroy_socket_base_10020b90(&socket->socket);
        throw;
    }
    for (auto& array : socket->handles) array = {};
    for (auto& array : socket->owners) array = {};
    socket->wake = nullptr;
    for (auto& snapshot : socket->snapshots) snapshot = {};
    socket->socket.thread.methods = &transport_extended_socket_methods_10069fd0.thread;
    start_transport_winsock_1001d620();
    try {
        construct_extended_socket_wake(*socket);
        for (int channel = 0; channel != 3; ++channel) {
            reserve_extended_socket_array(socket->handles[channel], 64);
            reserve_extended_socket_array(socket->owners[channel], 64);
        }
        append_extended_socket_array(socket->handles[0], socket->wake->handle);
        append_extended_socket_array(socket->owners[0], static_cast<TransportSocketOp*>(nullptr));
    } catch (...) {
        destroy_extended_socket_members(*socket);
        throw;
    }
    return &socket->socket;
}

// 10033260. ECX holds the 0xd8-byte allocation; the three flags are on the stack.
UpdateTransport* __fastcall construct_update_transport_10033260(
    void* storage, void*, BYTE startPump, BYTE startSocketAndTimer, BYTE extendedSocket) {
    auto* const core = ::new (storage) UpdateTransport;
    unsigned constructed = 0;
    try {
        construct_transport_container_1002fef0(&core->operations);
        constructed = 1;
        construct_transport_timer_10030a30(&core->timer);
        constructed = 2;
        core->version.bytes = nullptr;
        core->version.allocator = startPump;
        core->version.length = 0;
        core->version.capacity = 0;
        core->versionPath.bytes = nullptr;
        core->versionPath.allocator = startPump;
        core->versionPath.length = 0;
        core->versionPath.capacity = 0;
        constructed = 4;
        construct_transport_thread_base_10031cf0(&core->pump);
        core->pump.methods = &transport_pump_methods_1006a11c;
        constructed = 5;
        core->methods = &transport_methods_1006a10c;
        initialize_transport_10033180(core);
        core->startSocketAndTimer = startSocketAndTimer;
        core->startPump = startPump;
        if (extendedSocket) {
            auto* const socketStorage = framework_allocate_1005c1eb(0xe0);
            try {
                core->socket = socketStorage ? construct_extended_socket_100212b0(socketStorage) : nullptr;
            } catch (...) {
                crt_free_1004be04(socketStorage);
                throw;
            }
        } else {
            core->socket = allocate_simple_socket(&startPump);
        }
        start_transport_10033610(core);
    } catch (...) {
        destroy_transport_members(core, constructed);
        throw;
    }
    return core;
}

// 100483A0 folds the drive, clock and counter into an eight-byte counted string.
volatile DWORD key_seed_counter_1008120c;

SierraCountedString* __cdecl collect_key_seed_100483a0(SierraCountedString* output) {
    struct Packet {
        SierraCountedString value{};
        ~Packet() { reset_counted_string_10017be0(value); }
    } packet;
    grow_counted_string_10017af0(packet.value, 8);
    std::memset(packet.value.bytes, 0, 8);
    packet.value.length = 8;
    packet.value.bytes[8] = '\0';

    const auto counter = key_seed_counter_1008120c + 1u;
    key_seed_counter_1008120c = counter;
    DWORD sectors, bytes, freeClusters, totalClusters;
    GetDiskFreeSpaceA(nullptr, &sectors, &bytes, &freeClusters, &totalClusters);
    const auto usedClusters = totalClusters - freeClusters;
    const auto disk = (usedClusters < freeClusters ? freeClusters : usedClusters) * sectors * bytes;
    const auto timing = (disk & 0xffff0000u) | (GetTickCount() >> 16);
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    const auto time = (std::uint64_t{now.dwHighDateTime} << 32) | (now.dwLowDateTime ^ timing);
    const auto seed = time + static_cast<std::int32_t>(counter);
    std::memcpy(packet.value.bytes, &seed, sizeof seed);

    *output = {};
    grow_counted_string_10017af0(*output, packet.value.length);
    std::memcpy(output->bytes, packet.value.bytes, packet.value.length);
    output->length = packet.value.length;
    output->bytes[output->length] = '\0';
    return output;
}

} // namespace sierra_pt

// 1004AC6C. The optional raw callback brackets CRT and application dispatch.
extern "C" BOOL WINAPI sierrapt_dll_entry_1004ac6c(HINSTANCE instance, DWORD reason, LPVOID reserved) {
    using namespace sierra_pt;
    if (reason == DLL_PROCESS_DETACH && !crt_attach_count_10083330) return FALSE;
    if (reason == DLL_PROCESS_ATTACH || reason == DLL_THREAD_ATTACH) {
        if (const auto raw = raw_dll_callback_10084a68; raw && !raw(instance, reason, reserved)) return FALSE;
        if (!sierrapt_crt_main_1004ab93(instance, reason, reserved)) return FALSE;
    }
    BOOL result = sierrapt_application_main_10048810(instance, reason, reserved);
    if (reason == DLL_PROCESS_ATTACH && !result) sierrapt_crt_main_1004ab93(instance, DLL_PROCESS_DETACH, reserved);
    if (reason == DLL_PROCESS_DETACH || reason == DLL_THREAD_DETACH) {
        if (!sierrapt_crt_main_1004ab93(instance, reason, reserved)) result = FALSE;
        if (result) {
            if (const auto raw = raw_dll_callback_10084a68) result = raw(instance, reason, reserved);
        }
    }
    return result;
}
