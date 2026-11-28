#include <cstdint>
#include <windows.h>
#include <intrin.h>
#include <malloc.h>

extern "C" void (WINAPI* volatile papyres_get_startup_info_import)(LPSTARTUPINFOA);
extern "C" DWORD (WINAPI* volatile papyres_get_file_type_import)(HANDLE);
extern "C" HANDLE (WINAPI* volatile papyres_get_std_handle_import)(DWORD);
extern "C" UINT (WINAPI* volatile papyres_set_handle_count_import)(UINT);
extern "C" void (WINAPI* volatile papyres_delete_lock_import)(LPCRITICAL_SECTION);
extern "C" DWORD (WINAPI* volatile papyres_get_module_filename_import)(HMODULE, LPSTR, DWORD);
extern "C" LPWCH (WINAPI* volatile papyres_get_environment_w_import)();
extern "C" LPCH (WINAPI* volatile papyres_get_environment_a_import)();
extern "C" BOOL (WINAPI* volatile papyres_free_environment_w_import)(LPWCH);
extern "C" BOOL (WINAPI* volatile papyres_free_environment_a_import)(LPCH);
extern "C" int (WINAPI* volatile papyres_wide_to_multibyte_import)(UINT, DWORD, LPCWCH, int, LPSTR, int, LPCCH, LPBOOL);
extern "C" BOOL (WINAPI* volatile papyres_get_cp_info_import)(UINT, LPCPINFO);
extern "C" UINT (WINAPI* volatile papyres_get_acp_import)();
extern "C" UINT (WINAPI* volatile papyres_get_oem_cp_import)();
#pragma comment(linker, "/alternatename:_papyres_get_startup_info_import=__imp__GetStartupInfoA@4")
#pragma comment(linker, "/alternatename:_papyres_get_file_type_import=__imp__GetFileType@4")
#pragma comment(linker, "/alternatename:_papyres_get_std_handle_import=__imp__GetStdHandle@4")
#pragma comment(linker, "/alternatename:_papyres_set_handle_count_import=__imp__SetHandleCount@4")
#pragma comment(linker, "/alternatename:_papyres_delete_lock_import=__imp__DeleteCriticalSection@4")
#pragma comment(linker, "/alternatename:_papyres_get_module_filename_import=__imp__GetModuleFileNameA@12")
#pragma comment(linker, "/alternatename:_papyres_get_environment_w_import=__imp__GetEnvironmentStringsW@0")
#pragma comment(linker, "/alternatename:_papyres_get_environment_a_import=__imp__GetEnvironmentStrings@0")
#pragma comment(linker, "/alternatename:_papyres_free_environment_w_import=__imp__FreeEnvironmentStringsW@4")
#pragma comment(linker, "/alternatename:_papyres_free_environment_a_import=__imp__FreeEnvironmentStringsA@4")
#pragma comment(linker, "/alternatename:_papyres_wide_to_multibyte_import=__imp__WideCharToMultiByte@32")
#pragma comment(linker, "/alternatename:_papyres_get_cp_info_import=__imp__GetCPInfo@8")
#pragma comment(linker, "/alternatename:_papyres_get_acp_import=__imp__GetACP@0")
#pragma comment(linker, "/alternatename:_papyres_get_oem_cp_import=__imp__GetOEMCP@0")

static_assert(sizeof(void*) == 4);
static_assert(sizeof(CPINFO) == 20);
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::runtime::resource {
extern std::uint8_t image_data_10006000[];
void* __cdecl allocate_memory_100021e2(std::uint32_t);
void __cdecl release_memory_100020f9(void*);
void __cdecl amsg_exit_10001186(std::int32_t);
// Genuine remaining native providers, not host CRT substitutions.
std::uint32_t __cdecl set_multibyte_code_page_1000248b(std::int32_t);
void* __cdecl move_memory_10002880(void*, const void*, std::uint32_t);
void __cdecl acquire_lock_10001f46(std::int32_t);
void __cdecl release_lock_10001fa7(std::int32_t);
BOOL __cdecl classify_locale_string_10004437(std::uint32_t, const char*, std::int32_t, WORD*, UINT, LCID, std::int32_t);
std::int32_t __cdecl map_locale_string_100041e8(LCID, std::uint32_t, const char*, std::int32_t, void*, std::int32_t, UINT, std::int32_t);

namespace {
std::uintptr_t address(std::uint32_t native) {
    return reinterpret_cast<std::uintptr_t>(image_data_10006000) + native - 0x10006000u;
}
volatile std::uint32_t& word(std::uintptr_t at) {
    return *reinterpret_cast<volatile std::uint32_t*>(at);
}
volatile std::uint16_t& half(std::uintptr_t at) {
    return *reinterpret_cast<volatile std::uint16_t*>(at);
}
volatile std::uint8_t& byte(std::uintptr_t at) {
    return *reinterpret_cast<volatile std::uint8_t*>(at);
}
volatile std::uint32_t& cell(std::uint32_t native) { return word(address(native)); }
void initialize_io_block(std::uintptr_t block, std::uintptr_t owner) {
    auto end = block + 0x480u;
    while (block < end) {
        byte(block + 4) &= 0;
        word(block) |= 0xffffffffu;
        word(block + 8) &= 0;
        byte(block + 5) = 10;
        block += 0x24u;
        end = word(owner) + 0x480u;
    }
}
}

// 10002863..1000287E. The code-page provider result is deliberately ignored.
__declspec(noinline) void __cdecl initialize_multibyte_10002863() {
    if (cell(0x10009108) == 0) {
        set_multibyte_code_page_1000248b(-3);
        cell(0x10009108) = 1;
    }
}

// 10002410..1000248A. Aligned DWORD reads include bytes after the first NUL.
__declspec(noinline) std::uint32_t __cdecl string_length_10002410(const char* text) {
    const auto start = reinterpret_cast<std::uintptr_t>(text);
    auto cursor = start;
    while ((cursor & 3u) != 0) {
        const auto value = byte(cursor++);
        if (value == 0) return cursor - start - 1u;
    }
    for (;;) {
        auto value = word(cursor);
        cursor += 4u;
        if (((~value ^ (value + 0x7efefeffu)) & 0x81010100u) == 0) continue;
        value = word(cursor - 4u);
        if ((value & 0xffu) == 0) return cursor - start - 4u;
        if ((value & 0xff00u) == 0) return cursor - start - 3u;
        if ((value & 0xff0000u) == 0) return cursor - start - 2u;
        if ((value & 0xff000000u) == 0) return cursor - start - 1u;
    }
}

// 10002320..10002326 jumps into the shared copy tail at 10002391..1000240F.
__declspec(noinline) char* __cdecl copy_string_10002320(char* destination, const char* source) {
    auto from = reinterpret_cast<std::uintptr_t>(source);
    auto to = reinterpret_cast<std::uintptr_t>(destination);
    while ((from & 3u) != 0) {
        const auto value = byte(from++);
        if (value == 0) { byte(to) = 0; return destination; }
        byte(to++) = value;
    }
    for (;;) {
        const auto probe = word(from);
        const auto mask = (~probe ^ (probe + 0x7efefeffu)) & 0x81010100u;
        const auto value = word(from);
        from += 4u;
        if (mask != 0) {
            if ((value & 0xffu) == 0) { byte(to) = static_cast<std::uint8_t>(value); return destination; }
            if ((value & 0xff00u) == 0) {
                *reinterpret_cast<volatile std::uint16_t*>(to) = static_cast<std::uint16_t>(value);
                return destination;
            }
            if ((value & 0xff0000u) == 0) {
                *reinterpret_cast<volatile std::uint16_t*>(to) = static_cast<std::uint16_t>(value);
                byte(to + 2) = 0;
                return destination;
            }
            if ((value & 0xff000000u) == 0) { word(to) = value; return destination; }
        }
        word(to) = value;
        to += 4u;
    }
}

// 10001463..1000161E. Reserved startup handles use the original, unclamped offset.
__declspec(noinline) void __cdecl initialize_streams_10001463() {
    const auto block = reinterpret_cast<std::uintptr_t>(allocate_memory_100021e2(0x480));
    if (block == 0) amsg_exit_10001186(27);
    cell(0x10009000) = block;
    cell(0x10009100) = 32;
    initialize_io_block(block, address(0x10009000));
    STARTUPINFOA startup;
    papyres_get_startup_info_import(&startup);
    if (startup.cbReserved2 != 0 && startup.lpReserved2 != nullptr) {
        const auto reserved = reinterpret_cast<std::uintptr_t>(startup.lpReserved2);
        auto count = word(reserved);
        auto flags = reserved + 4u;
        auto handles = flags + count;
        if (static_cast<std::int32_t>(count) >= 2048) count = 2048;
        if (static_cast<std::int32_t>(cell(0x10009100)) < static_cast<std::int32_t>(count)) {
            auto owner = address(0x10009004);
            do {
                const auto next = reinterpret_cast<std::uintptr_t>(allocate_memory_100021e2(0x480));
                if (next == 0) { count = cell(0x10009100); break; }
                cell(0x10009100) += 32u;
                word(owner) = next;
                initialize_io_block(next, owner);
                owner += 4u;
            } while (static_cast<std::int32_t>(cell(0x10009100)) < static_cast<std::int32_t>(count));
        }
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(count); ++i, ++flags, handles += 4u) {
            const auto handle = word(handles);
            if (handle == 0xffffffffu || (byte(flags) & 1u) == 0) continue;
            if ((byte(flags) & 8u) == 0 && papyres_get_file_type_import(reinterpret_cast<HANDLE>(handle)) == 0) continue;
            const auto entry = cell(0x10009000u + static_cast<std::uint32_t>(i >> 5) * 4u) + (static_cast<std::uint32_t>(i) & 31u) * 36u;
            word(entry) = word(handles);
            byte(entry + 4) = byte(flags);
        }
    }
    for (std::uint32_t i = 0; i < 3; ++i) {
        const auto entry = cell(0x10009000) + i * 36u;
        if (word(entry) != 0xffffffffu) { byte(entry + 4) |= 0x80; continue; }
        byte(entry + 4) = 0x81;
        const auto selector = i == 0 ? STD_INPUT_HANDLE : (i == 1 ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE);
        const auto handle = papyres_get_std_handle_import(selector);
        if (handle != INVALID_HANDLE_VALUE) {
            const auto type = papyres_get_file_type_import(handle);
            if (type != 0) {
                word(entry) = reinterpret_cast<std::uintptr_t>(handle);
                if ((type & 0xffu) != FILE_TYPE_CHAR) {
                    if ((type & 0xffu) == FILE_TYPE_PIPE) byte(entry + 4) |= 8;
                    continue;
                }
            }
        }
        byte(entry + 4) |= 0x40;
    }
    papyres_set_handle_count_import(cell(0x10009100));
}

// 1000161F..10001672. Reload owner and loop bound after each lock provider.
__declspec(noinline) void __cdecl release_io_tables_1000161f() {
    for (auto owner = address(0x10009000); owner < address(0x10009100); owner += 4u) {
        auto cursor = word(owner);
        if (cursor == 0) continue;
        auto end = cursor + 0x480u;
        auto lock = cursor + 12u;
        while (cursor < end) {
            if (word(lock - 4u) != 0) papyres_delete_lock_import(reinterpret_cast<LPCRITICAL_SECTION>(lock));
            cursor += 36u;
            lock += 36u;
            end = word(owner) + 0x480u;
        }
        release_memory_100020f9(reinterpret_cast<void*>(word(owner)));
        word(owner) &= 0;
    }
}


// The real parser lives in the text unit so the compiler keeps its output effects.
void __cdecl parse_arguments_100017c5(std::uint8_t*, std::uint32_t*, std::uint8_t*, std::uint32_t*, std::uint32_t*);

// 1000172C..100017C4. Module-name errors and the two-pass size mismatch are retained.
__declspec(noinline) void __cdecl initialize_arguments_1000172c() {
    if (cell(0x10009108) == 0) initialize_multibyte_10002863();
    auto* module = reinterpret_cast<char*>(address(0x10008a90));
    papyres_get_module_filename_import(nullptr, module, 260);
    cell(0x10008a7c) = reinterpret_cast<std::uintptr_t>(module);
    auto input = address(0x10008a90);
    const auto command = cell(0x10009118);
    if (byte(command) != 0) input = command;
    std::uint32_t count = 0, bytes = 0;
    parse_arguments_100017c5(reinterpret_cast<std::uint8_t*>(input), nullptr, nullptr, &count, &bytes);
    const auto allocation = reinterpret_cast<std::uintptr_t>(allocate_memory_100021e2(bytes + count * 4u));
    if (allocation == 0) amsg_exit_10001186(8);
    parse_arguments_100017c5(reinterpret_cast<std::uint8_t*>(input), reinterpret_cast<std::uint32_t*>(allocation),
                            reinterpret_cast<std::uint8_t*>(allocation + count * 4u), &count, &bytes);
    cell(0x10008a64) = allocation;
    cell(0x10008a60) = count - 1u;
}

// 10001673..1000172B. Hidden '=X:' entries are skipped. Partial failure is not cleaned up.
__declspec(noinline) void __cdecl initialize_environment_10001673() {
    if (cell(0x10009108) == 0) initialize_multibyte_10002863();
    auto input = cell(0x10008a3c);
    std::uint32_t count = 0;
    while (byte(input) != 0) {
        if (byte(input) != '=') ++count;
        input += string_length_10002410(reinterpret_cast<const char*>(input)) + 1u;
    }
    auto output = reinterpret_cast<std::uintptr_t>(allocate_memory_100021e2(count * 4u + 4u));
    cell(0x10008a6c) = output;
    if (output == 0) amsg_exit_10001186(9);
    input = cell(0x10008a3c);
    while (byte(input) != 0) {
        const auto size = string_length_10002410(reinterpret_cast<const char*>(input)) + 1u;
        if (byte(input) != '=') {
            const auto copy = reinterpret_cast<std::uintptr_t>(allocate_memory_100021e2(size));
            word(output) = copy;
            if (copy == 0) amsg_exit_10001186(9);
            copy_string_10002320(reinterpret_cast<char*>(word(output)), reinterpret_cast<const char*>(input));
            output += 4u;
        }
        input += size;
    }
    release_memory_100020f9(reinterpret_cast<void*>(cell(0x10008a3c)));
    cell(0x10008a3c) = 0;
    word(output) = 0;
    cell(0x10009104) = 1;
}

// 10001979..10001AAA. W acquisition and both conversions capture separate IAT epochs.
__declspec(noinline) char* __cdecl copy_environment_10001979() {
    const auto mode = cell(0x10008b94);
    const auto get_wide = papyres_get_environment_w_import;
    LPWCH wide = nullptr;
    LPCH narrow = nullptr;
    if (mode == 0) {
        wide = get_wide();
        if (wide != nullptr) cell(0x10008b94) = 1;
        else {
            narrow = papyres_get_environment_a_import();
            if (narrow == nullptr) return nullptr;
            cell(0x10008b94) = 2;
        }
    }
    if ((mode == 0 && wide != nullptr) || mode == 1) {
        if (wide == nullptr) { wide = get_wide(); if (wide == nullptr) return nullptr; }
        auto end = wide;
        while (*end != L'\0') { do { ++end; } while (*end != L'\0'); ++end; }
        const auto units = static_cast<int>(end - wide) + 1;
        const auto convert = papyres_wide_to_multibyte_import;
        const auto size = convert(0, 0, wide, units, nullptr, 0, nullptr, nullptr);
        char* result = nullptr;
        if (size != 0) {
            result = static_cast<char*>(allocate_memory_100021e2(static_cast<std::uint32_t>(size)));
            if (result != nullptr && convert(0, 0, wide, units, result, size, nullptr, nullptr) == 0) {
                release_memory_100020f9(result);
                result = nullptr;
            }
        }
        papyres_free_environment_w_import(wide);
        return result;
    }
    if (mode != 0 && mode != 2) return nullptr;
    if (narrow == nullptr) { narrow = papyres_get_environment_a_import(); if (narrow == nullptr) return nullptr; }
    auto end = narrow;
    while (*end != '\0') { do { ++end; } while (*end != '\0'); ++end; }
    const auto size = static_cast<std::uint32_t>(end - narrow) + 1u;
    auto* result = static_cast<char*>(allocate_memory_100021e2(size));
    if (result != nullptr) move_memory_10002880(result, narrow, size);
    papyres_free_environment_a_import(narrow);
    return result;
}

namespace {
void clear_multibyte_flags() {
    for (std::uint32_t offset = 0; offset != 256; offset += 4u) word(address(0x10008ee0) + offset) = 0;
    byte(address(0x10008fe0)) = 0;
}
}

// 10002638..10002681. The selector marker is cleared before each special case.
__declspec(noinline) std::uint32_t __cdecl resolve_code_page_10002638(std::int32_t selector) {
    cell(0x10008c00) &= 0;
    if (selector == -2) {
        cell(0x10008c00) = 1;
        return papyres_get_oem_cp_import();
    }
    if (selector == -3) {
        cell(0x10008c00) = 1;
        return papyres_get_acp_import();
    }
    if (selector == -4) {
        const auto code_page = cell(0x10008c34);
        cell(0x10008c00) = 1;
        return code_page;
    }
    return static_cast<std::uint32_t>(selector);
}

// 10002682..100026B4.
__declspec(noinline) std::uint32_t __cdecl locale_for_code_page_10002682(std::uint32_t code_page) {
    if (code_page == 932) return 0x411;
    if (code_page == 936) return 0x804;
    if (code_page == 949) return 0x412;
    if (code_page == 950) return 0x404;
    return 0;
}

// 100026B5..100026DD. The separate character-mapping array is not cleared here.
__declspec(noinline) void __cdecl reset_multibyte_100026b5() {
    clear_multibyte_flags();
    cell(0x10008db4) = 0;
    cell(0x10008dcc) = 0;
    cell(0x10008fe4) = 0;
    cell(0x10008dc0) = 0;
    cell(0x10008dc4) = 0;
    cell(0x10008dc8) = 0;
}

// 100026DE..10002862. Ignored provider failures retain the actual incoming
// classification/map bytes. Only CPINFO and the fully written input may move.
__declspec(noinline) void __cdecl refresh_multibyte_tables_100026de() {
    const auto entry = reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress());
    void* volatile reservation = _alloca(0x700);
    const auto anchor = reinterpret_cast<std::uintptr_t>(reservation);
    const auto native_frame = anchor + (entry - anchor) - 0x518u;
    const auto input = anchor;
    const auto lower = native_frame + 0x300u;
    const auto upper = native_frame + 0x200u;
    const auto classifications = native_frame;
    CPINFO information;

    if (papyres_get_cp_info_import(cell(0x10008db4), &information) == 1) {
        for (std::uint32_t value = 0; value < 256; ++value) byte(input + value) = static_cast<std::uint8_t>(value);
        byte(input) = ' ';
        // The native input endpoint aliases the low byte of MaxCharSize;
        // bounded_string_length_1000440c reads it after consuming 256 bytes.
        byte(input + 256u) = static_cast<std::uint8_t>(information.MaxCharSize);
        const auto information_bytes = reinterpret_cast<std::uintptr_t>(&information);
        auto first = static_cast<std::uint32_t>(byte(information_bytes + 6u));
        auto range = information_bytes + 7u;
        while (first != 0) {
            const auto last = static_cast<std::uint32_t>(byte(range));
            if (first <= last) {
                const auto count = last - first + 1u;
                auto destination = input + first;
                for (auto words = count >> 2; words != 0; --words, destination += 4u) word(destination) = 0x20202020u;
                for (auto bytes = count & 3u; bytes != 0; --bytes) byte(destination++) = ' ';
            }
            range += 2u;
            first = byte(range - 1u);
        }
        const auto classify_locale = cell(0x10008fe4);
        const auto classify_code_page = cell(0x10008db4);
        classify_locale_string_10004437(1, reinterpret_cast<const char*>(input), 256,
            reinterpret_cast<WORD*>(classifications), classify_code_page, classify_locale, 0);
        const auto lower_code_page = cell(0x10008db4);
        const auto lower_locale = cell(0x10008fe4);
        map_locale_string_100041e8(lower_locale, 0x100, reinterpret_cast<const char*>(input), 256,
            reinterpret_cast<void*>(lower), 256, lower_code_page, 0);
        const auto upper_code_page = cell(0x10008db4);
        const auto upper_locale = cell(0x10008fe4);
        map_locale_string_100041e8(upper_locale, 0x200, reinterpret_cast<const char*>(input), 256,
            reinterpret_cast<void*>(upper), 256, upper_code_page, 0);
        for (std::uint32_t value = 0; value < 256; ++value) {
            const auto type = half(classifications + value * 2u);
            if ((type & 1u) != 0) {
                byte(address(0x10008ee1) + value) |= 0x10;
                byte(address(0x10008de0) + value) = byte(lower + value);
            } else if ((type & 2u) != 0) {
                byte(address(0x10008ee1) + value) |= 0x20;
                byte(address(0x10008de0) + value) = byte(upper + value);
            } else {
                byte(address(0x10008de0) + value) &= 0;
            }
        }
    } else {
        for (std::uint32_t value = 0; value < 256; ++value) {
            if (value >= 'A' && value <= 'Z') {
                byte(address(0x10008ee1) + value) |= 0x10;
                byte(address(0x10008de0) + value) = static_cast<std::uint8_t>(value + 0x20u);
            } else if (value >= 'a' && value <= 'z') {
                byte(address(0x10008ee1) + value) |= 0x20;
                byte(address(0x10008de0) + value) = static_cast<std::uint8_t>(value - 0x20u);
            } else {
                byte(address(0x10008de0) + value) &= 0;
            }
        }
    }
}

// 1000248B..10002637. Resolve after locking, then retain the native selector home.
__declspec(noinline) std::uint32_t __cdecl set_multibyte_code_page_1000248b(volatile std::int32_t selector) {
    acquire_lock_10001f46(25);
    const auto code_page = resolve_code_page_10002638(selector);
    const bool unchanged = code_page == cell(0x10008db4);
    selector = static_cast<std::int32_t>(code_page);
    std::uint32_t result = 0;
    if (!unchanged) {
        auto row = address(0x10006248);
        bool known = false;
        if (code_page != 0) {
            do {
                if (word(row) == code_page) { known = true; break; }
                row += 48u;
            } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(address(0x10006338)));
        }
        if (known) {
            clear_multibyte_flags();
            for (std::uint32_t category = 0; category != 4; ++category) {
                auto range = row + 16u + category * 8u;
                while (byte(range) != 0) {
                    const auto last = byte(range + 1u);
                    if (last == 0) break;
                    auto value = static_cast<std::uint32_t>(byte(range));
                    if (value <= last) {
                        const auto mask = byte(address(0x10006240) + category);
                        do {
                            byte(address(0x10008ee1) + value) |= mask;
                            ++value;
                        } while (value <= last);
                    }
                    range += 2u;
                }
            }
            const auto published_code_page = static_cast<std::uint32_t>(selector);
            cell(0x10008dcc) = 1;
            cell(0x10008db4) = published_code_page;
            const auto locale = locale_for_code_page_10002682(published_code_page);
            cell(0x10008dc0) = word(row + 4u);
            cell(0x10008dc4) = word(row + 8u);
            cell(0x10008fe4) = locale;
            cell(0x10008dc8) = word(row + 12u);
            refresh_multibyte_tables_100026de();
        } else if (code_page == 0) {
            reset_multibyte_100026b5();
            refresh_multibyte_tables_100026de();
        } else {
            CPINFO info;
            if (papyres_get_cp_info_import(code_page, &info) == 1) {
                cell(0x10008fe4) &= 0;
                clear_multibyte_flags();
                cell(0x10008db4) = code_page;
                if (info.MaxCharSize > 1) {
                    if (info.LeadByte[0] != 0) {
                        const auto* range = info.LeadByte + 1;
                        do {
                            const auto last = *range;
                            if (last == 0) break;
                            for (std::uint32_t value = range[-1]; value <= last; ++value) {
                                byte(address(0x10008ee1) + value) |= 4;
                            }
                            range += 2;
                        } while (range[-1] != 0);
                    }
                    for (std::uint32_t value = 1; value < 255; ++value) byte(address(0x10008ee1) + value) |= 8;
                    cell(0x10008fe4) = locale_for_code_page_10002682(code_page);
                    cell(0x10008dcc) = 1;
                } else {
                    cell(0x10008dcc) &= 0;
                }
                cell(0x10008dc0) = 0;
                cell(0x10008dc4) = 0;
                cell(0x10008dc8) = 0;
                refresh_multibyte_tables_100026de();
            } else if (cell(0x10008c00) != 0) {
                reset_multibyte_100026b5();
                refresh_multibyte_tables_100026de();
            } else {
                result = 0xffffffffu;
            }
        }
    }
    release_lock_10001fa7(25);
    return result;
}
}
