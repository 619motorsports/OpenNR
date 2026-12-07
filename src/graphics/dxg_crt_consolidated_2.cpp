#include "../platform/msvc_alias.h"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "../physics/rts_native_float_binary.h"
#include <array>
#include <cfloat>

// === src/graphics/dxg_crt_descriptors.cpp ===
namespace nr::graphics {

void __cdecl fail_dxg_crt_10086cca(std::int32_t);
void* __cdecl dxg_crt_allocate_10088075(std::uint32_t);
void __cdecl dxg_crt_free_10087447(void*);
void* __cdecl dxg_crt_get_thread_data_1008c7ef();
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
extern volatile std::int32_t dxg_crt_application_type_100c7d68;

struct DxgCrtDescriptor {
    HANDLE volatile handle;
    volatile std::uint8_t flags;
    std::uint8_t lookahead;
    std::uint16_t padding;
    volatile std::int32_t lock_initialized;
    CRITICAL_SECTION lock;
};
NR_ASSERT_LAYOUT_32((sizeof(DxgCrtDescriptor) == 0x24 && offsetof(DxgCrtDescriptor, lock) == 0x0c), "");

DxgCrtDescriptor* volatile dxg_crt_descriptor_blocks_100e17c0[64];
volatile std::uint32_t dxg_crt_descriptor_count_100e18c0;

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
constexpr unsigned block_size = 32;
constexpr unsigned max_descriptors = 64 * block_size;
constexpr Byte open = 1, eof = 2, pipe = 8, append = 0x20, device = 0x40, text = 0x80;
constexpr int lock_table = 17;
constexpr DWORD standard_handle[]{STD_INPUT_HANDLE, STD_OUTPUT_HANDLE, STD_ERROR_HANDLE};

DxgCrtDescriptor& descriptor(Word fd) {
    return dxg_crt_descriptor_blocks_100e17c0[fd / block_size][fd % block_size];
}

bool is_open(Word fd) {
    return fd < dxg_crt_descriptor_count_100e18c0 && (descriptor(fd).flags & open);
}

void initialize_block(unsigned index) {
    auto* entry = dxg_crt_descriptor_blocks_100e17c0[index];
    for (; entry < dxg_crt_descriptor_blocks_100e17c0[index] + block_size; ++entry) {
        entry->flags = 0;
        entry->handle = INVALID_HANDLE_VALUE;
        entry->lock_initialized = 0;
        entry->lookahead = 10;
    }
}

template<class Value>
Value unaligned_value(const void* source) {
    Value result;
    std::memcpy(&result, source, sizeof(result));
    return result;
}

int& runtime_error_10091e58() {
    return *reinterpret_cast<int*>(static_cast<Byte*>(dxg_crt_get_thread_data_1008c7ef()) + 8);
}

Word& os_error_10091e61() {
    return *reinterpret_cast<Word*>(static_cast<Byte*>(dxg_crt_get_thread_data_1008c7ef()) + 12);
}

void set_errors(int runtime_error, Word os_error) {
    runtime_error_10091e58() = runtime_error;
    os_error_10091e61() = os_error;
}

// 10091DE5 and 100B4C80. The first match wins, including the repeated code 6.
void map_error(Word code) {
    struct Error { Word win32; int runtime; };
    constexpr static Error errors[]{
        {1,22}, {2,2}, {3,2}, {4,24}, {5,13}, {6,9}, {7,12}, {8,12}, {9,12},
        {10,7}, {11,8}, {12,22}, {13,22}, {15,2}, {16,13}, {17,18}, {18,2},
        {33,13}, {53,2}, {65,13}, {67,2}, {80,17}, {82,13}, {83,13}, {87,22},
        {89,11}, {108,13}, {109,32}, {112,28}, {114,9}, {6,22}, {128,10},
        {129,10}, {130,9}, {131,22}, {132,13}, {145,41}, {158,13}, {161,2},
        {164,11}, {167,13}, {183,17}, {206,2}, {215,11}, {1816,12},
    };
    os_error_10091e61() = code;
    for (const auto& entry : errors) {
        if (entry.win32 == code) {
            runtime_error_10091e58() = entry.runtime;
            return;
        }
    }
    runtime_error_10091e58() = code >= 19 && code <= 36 ? 13 : code >= 188 && code <= 202 ? 8 : 22;
}

// 10093774 and 100937D3. Reload the record when acquiring or leaving its lock.
void lock_descriptor(Word fd) {
    auto& entry = descriptor(fd);
    if (!entry.lock_initialized) {
        dxg_crt_lock_1008b1f1(lock_table);
        if (!entry.lock_initialized) {
            InitializeCriticalSection(&entry.lock);
            entry.lock_initialized = entry.lock_initialized + 1;
        }
        dxg_crt_unlock_1008b252(lock_table);
    }
    EnterCriticalSection(&descriptor(fd).lock);
}

void unlock_descriptor(Word fd) {
    LeaveCriticalSection(&descriptor(fd).lock);
}

// 10093732.
HANDLE get_handle(Word fd) {
    if (is_open(fd)) return descriptor(fd).handle;
    set_errors(9, 0);
    return INVALID_HANDLE_VALUE;
}

// 100936B3 clears the CRT handle even when SetStdHandle fails.
void forget_handle(Word fd) {
    if (!is_open(fd) || descriptor(fd).handle == INVALID_HANDLE_VALUE) {
        set_errors(9, 0);
        return;
    }
    if (dxg_crt_application_type_100c7d68 == 1 && fd < 3) SetStdHandle(standard_handle[fd], nullptr);
    descriptor(fd).handle = INVALID_HANDLE_VALUE;
}

// 100919D7. A successful seek clears the CRT's Ctrl-Z end marker.
std::int32_t seek_locked(Word fd, std::int32_t offset, DWORD origin) {
    const auto handle = get_handle(fd);
    if (handle == INVALID_HANDLE_VALUE) {
        runtime_error_10091e58() = 9;
        return -1;
    }
    const auto position = SetFilePointer(handle, offset, nullptr, origin);
    if (position == INVALID_SET_FILE_POINTER) {
        if (const auto error = GetLastError()) {
            map_error(error);
            return -1;
        }
    }
    descriptor(fd).flags &= static_cast<Byte>(~eof);
    return static_cast<std::int32_t>(position);
}

// 100934DA. Translate CRLF in place, retaining a lookahead byte only for pipes and devices.
std::int32_t read_locked(Word fd, Byte* output, Word length) {
    if (!length || (descriptor(fd).flags & eof)) return 0;
    Word have = 0;
    if (auto& entry = descriptor(fd); (entry.flags & (pipe | device)) && entry.lookahead != '\n') {
        output[have++] = entry.lookahead;
        entry.lookahead = '\n';
        --length;
    }

    DWORD read;
    if (!ReadFile(descriptor(fd).handle, output + have, length, &read, nullptr)) {
        const auto error = GetLastError();
        if (error == ERROR_BROKEN_PIPE) return 0;
        if (error == ERROR_ACCESS_DENIED) set_errors(9, error);
        else map_error(error);
        return -1;
    }
    have += read;
    auto& entry = descriptor(fd);
    const Byte flags = entry.flags;
    if (!(flags & text)) return static_cast<std::int32_t>(have);
    constexpr Byte newline_at_start = 4;
    entry.flags = static_cast<Byte>((flags & ~newline_at_start) |
        ((read && *output == '\n') ? newline_at_start : 0));

    auto* write = output;
    const auto* end = output + have;
    for (const auto* input = output; input < end;) {
        const auto ch = *input++;
        if (ch == 0x1a) {
            if (!(descriptor(fd).flags & device)) descriptor(fd).flags |= eof;
            break;
        }
        if (ch != '\r') {
            *write++ = ch;
        } else if (input != end) {
            if (*input == '\n') {
                ++input;
                *write++ = '\n';
            } else {
                *write++ = '\r';
            }
        } else {
            Byte next;
            if ((!ReadFile(descriptor(fd).handle, &next, 1, &read, nullptr) && GetLastError()) || !read) {
                *write++ = '\r';
            } else if (descriptor(fd).flags & (pipe | device)) {
                *write++ = next == '\n' ? '\n' : '\r';
                if (next != '\n') descriptor(fd).lookahead = next;
            } else if (write == output && next == '\n') {
                *write++ = '\n';
            } else {
                seek_locked(fd, -1, FILE_CURRENT);
                if (next != '\n') *write++ = '\r';
            }
        }
    }
    return static_cast<std::int32_t>(write - output);
}

// 10091AAF. The native byte count subtracts all CR bytes staged, even on a short write.
std::int32_t write_locked(Word fd, const Byte* source, Word length) {
    if (!length) return 0;
    if (descriptor(fd).flags & append) seek_locked(fd, 0, FILE_END);

    DWORD total = 0, error = 0;
    Word inserted = 0;
    if (descriptor(fd).flags & text) {
        Byte expanded[0x401];
        Word consumed = 0;
        do {
            unsigned used = 0;
            do {
                const auto value = source[consumed++];
                if (value == '\n') {
                    ++inserted;
                    expanded[used++] = '\r';
                }
                expanded[used++] = value;
            } while (used < 0x400 && consumed < length);
            DWORD written;
            if (!WriteFile(descriptor(fd).handle, expanded, used, &written, nullptr)) {
                error = GetLastError();
                break;
            }
            total += written;
            if (static_cast<std::int32_t>(written) < static_cast<std::int32_t>(used)) break;
        } while (consumed < length);
    } else {
        DWORD written;
        if (WriteFile(descriptor(fd).handle, source, length, &written, nullptr)) total = written;
        else error = GetLastError();
    }
    if (total) return static_cast<std::int32_t>(total - inserted);
    if (error == ERROR_ACCESS_DENIED) set_errors(9, error);
    else if (error) map_error(error);
    else if ((descriptor(fd).flags & device) && source[0] == 0x1a) return 0;
    else set_errors(28, 0);
    return -1;
}
} // namespace

// 1008B31E. Read the inherited flags and handles before the three standard streams.
void __cdecl dxg_crt_initialize_descriptors_1008b31e() {
    constexpr auto bytes = block_size * sizeof(DxgCrtDescriptor);
    auto* first = static_cast<DxgCrtDescriptor*>(dxg_crt_allocate_10088075(bytes));
    if (!first) fail_dxg_crt_10086cca(27);
    dxg_crt_descriptor_blocks_100e17c0[0] = first;
    dxg_crt_descriptor_count_100e18c0 = block_size;
    initialize_block(0);

    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    if (startup.cbReserved2 && startup.lpReserved2) {
        auto inherited = unaligned_value<std::int32_t>(startup.lpReserved2);
        const auto* flags = startup.lpReserved2 + sizeof(inherited);
        const auto* handles = flags + inherited;
        if (inherited > static_cast<std::int32_t>(max_descriptors)) inherited = max_descriptors;
        for (unsigned index = 1; static_cast<std::int32_t>(dxg_crt_descriptor_count_100e18c0) < inherited; ++index) {
            auto* next = static_cast<DxgCrtDescriptor*>(dxg_crt_allocate_10088075(bytes));
            if (!next) {
                inherited = dxg_crt_descriptor_count_100e18c0;
                break;
            }
            dxg_crt_descriptor_count_100e18c0 += block_size;
            dxg_crt_descriptor_blocks_100e17c0[index] = next;
            initialize_block(index);
        }
        for (std::int32_t fd = 0; fd < inherited; ++fd) {
            const auto* handle_field = handles + fd * sizeof(HANDLE);
            const auto handle = unaligned_value<HANDLE>(handle_field);
            if (handle == INVALID_HANDLE_VALUE || !(flags[fd] & open)) continue;
            if (!(flags[fd] & pipe) && !GetFileType(handle)) continue;
            auto& entry = descriptor(fd);
            entry.handle = unaligned_value<HANDLE>(handle_field);
            entry.flags = flags[fd];
        }
    }
    for (unsigned fd = 0; fd != 3; ++fd) {
        auto& entry = descriptor(fd);
        if (entry.handle != INVALID_HANDLE_VALUE) {
            entry.flags |= text;
            continue;
        }
        entry.flags = open | text;
        auto handle = GetStdHandle(standard_handle[fd]);
        const auto type = handle == INVALID_HANDLE_VALUE ? 0 : GetFileType(handle);
        if (type) entry.handle = handle;
        if (!type || (type & 0xff) == FILE_TYPE_CHAR) entry.flags |= device;
        else if ((type & 0xff) == FILE_TYPE_PIPE) entry.flags |= pipe;
    }
    SetHandleCount(dxg_crt_descriptor_count_100e18c0);
}

// 1008B4DA releases the record storage and locks, not the file handles.
void __cdecl dxg_crt_release_descriptors_1008b4da() {
    for (auto& block : dxg_crt_descriptor_blocks_100e17c0) {
        if (auto* entry = block) {
            for (; entry < block + block_size; ++entry) {
                if (entry->lock_initialized) DeleteCriticalSection(&entry->lock);
            }
            dxg_crt_free_10087447(block);
            block = nullptr;
        }
    }
}

// 10093475.
std::int32_t __cdecl dxg_crt_read_descriptor_10093475(std::int32_t fd, void* output, Word length) {
    if (!is_open(fd)) {
        set_errors(9, 0);
        return -1;
    }
    lock_descriptor(fd);
    const auto result = read_locked(fd, static_cast<Byte*>(output), length);
    unlock_descriptor(fd);
    return result;
}

// 10091972.
std::int32_t __cdecl dxg_crt_seek_descriptor_10091972(std::int32_t fd, std::int32_t offset, int origin) {
    if (!is_open(fd)) {
        set_errors(9, 0);
        return -1;
    }
    lock_descriptor(fd);
    const auto result = seek_locked(fd, offset, origin);
    unlock_descriptor(fd);
    return result;
}

// 10091C7E. This returns the native flag value even when the open bit is clear.
std::int32_t __cdecl dxg_crt_descriptor_is_device_10091c7e(std::int32_t fd) {
    return static_cast<Word>(fd) < dxg_crt_descriptor_count_100e18c0 ? descriptor(fd).flags & device : 0;
}

bool dxg_crt_descriptor_is_append(std::int32_t fd) {
    return static_cast<Word>(fd) < dxg_crt_descriptor_count_100e18c0 && (descriptor(fd).flags & append);
}

// 10091A4A.
std::int32_t __cdecl dxg_crt_write_descriptor_10091a4a(std::int32_t fd, const void* source, Word length) {
    if (!is_open(fd)) {
        set_errors(9, 0);
        return -1;
    }
    lock_descriptor(fd);
    const auto result = write_locked(fd, static_cast<const Byte*>(source), length);
    unlock_descriptor(fd);
    return result;
}

// 10091EE7. Failed commit reports EBADF regardless of the Windows error.
std::int32_t __cdecl dxg_crt_commit_descriptor_10091ee7(std::int32_t fd) {
    if (!is_open(fd)) {
        runtime_error_10091e58() = 9;
        return -1;
    }
    lock_descriptor(fd);
    int result = 0;
    if (!(descriptor(fd).flags & open)) {
        runtime_error_10091e58() = 9;
        result = -1;
    } else if (!FlushFileBuffers(get_handle(fd))) {
        if (const auto error = GetLastError()) {
            os_error_10091e61() = error;
            runtime_error_10091e58() = 9;
            result = -1;
        }
    }
    unlock_descriptor(fd);
    return result;
}

// 100937F5 and 10093852. Standard output and error may share one Win32 handle.
std::int32_t __cdecl dxg_crt_close_descriptor_100937f5(std::int32_t fd) {
    if (!is_open(fd)) {
        set_errors(9, 0);
        return -1;
    }
    lock_descriptor(fd);
    DWORD error = 0;
    if (get_handle(fd) != INVALID_HANDLE_VALUE) {
        bool shared = false;
        if (fd == 1 || fd == 2) {
            const auto stderr_handle = get_handle(2);
            shared = get_handle(1) == stderr_handle;
        }
        if (!shared && !CloseHandle(get_handle(fd))) error = GetLastError();
    }
    forget_handle(fd);
    descriptor(fd).flags = 0;
    if (error) map_error(error);
    unlock_descriptor(fd);
    return error ? -1 : 0;
}

} // namespace nr::graphics

// === src/graphics/dxg_crt_float_startup.cpp ===
namespace nr::graphics {

void __cdecl fail_dxg_crt_10086cca(std::int32_t);
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
BOOL __cdecl dxg_crt_string_type_10091829(DWORD, const char*, int, WORD*, UINT, LCID, int);
int __cdecl dxg_crt_map_string_10090778(LCID, DWORD, const char*, int, char*, int, UINT, int);
extern volatile LCID dxg_crt_ctype_locale_100c7f14;
std::int32_t __cdecl dxg_crt_probe_fdiv_100882fe();

volatile std::int32_t dxg_crt_fdiv_bug_100c7d0c;
volatile LONG dxg_crt_locale_gate_100e18c4;
volatile LONG dxg_crt_locale_users_100e18c8;
volatile std::int32_t dxg_crt_character_width_100b207c = 1;
volatile char dxg_crt_decimal_point_100b2080 = '.';

namespace {
using nr::physics::RtsExtended12;
using nr::physics::RtsFloatDescriptor;
using nr::physics::RtsStrflt;
using nr::physics::RtsWord96;
using nr::physics::rts_float_add;
using nr::physics::rts_float_offset;
using FloatHook = void (__cdecl*)();

// 100B1E78 includes the EOF entry before the pointer's byte-zero entry.
constexpr auto make_c_classes() {
    std::array<std::uint16_t, 257> classes{};
    for (int c = 0; c <= 127; ++c) {
        auto& flags = classes[c + 1];
        if (c < 32 || c == 127) flags |= C1_CNTRL;
        if (c == ' ' || (c >= '\t' && c <= '\r')) flags |= C1_SPACE;
        if (c == ' ') flags |= C1_BLANK;
        if (c >= '0' && c <= '9') flags |= C1_DIGIT | C1_XDIGIT;
        if (c >= 'A' && c <= 'Z') flags |= C1_UPPER;
        if (c >= 'a' && c <= 'z') flags |= C1_LOWER;
        if ((c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) flags |= C1_XDIGIT;
        if (c > ' ' && c < 127 && flags == 0) flags = C1_PUNCT;
    }
    return classes;
}
constexpr auto c_classes = make_c_classes();
constexpr RtsFloatDescriptor double_format{{1024, -1023, 53, 11, 64, 1023}}; // 100B4C50
constexpr RtsFloatDescriptor single_format{{128, -127, 24, 8, 32, 127}};      // 100B4C68
const double float_zero = 0.0;     // 1009FD10
}

const volatile std::uint16_t* volatile dxg_crt_character_classes_100b1e70 = c_classes.data() + 1;

namespace {
std::uintptr_t character_class_address(std::int32_t character) {
    const auto table = reinterpret_cast<std::uintptr_t>(dxg_crt_character_classes_100b1e70);
    return table + static_cast<std::uint32_t>(character) * 2;
}

std::uint16_t character_class(std::int32_t character) {
    return *reinterpret_cast<const volatile std::uint16_t*>(character_class_address(character));
}

} // namespace

// 10089E4B. Classify one byte, EOF, or a packed two-byte value.
std::int32_t __cdecl dxg_crt_classify_character_10089e4b(std::int32_t character, std::int32_t mask) {
    if (static_cast<std::uint32_t>(character) + 1 <= 256)
        return character_class(character) & mask;
    const auto high = static_cast<std::uint8_t>(static_cast<std::uint32_t>(character) >> 8);
    const auto low = static_cast<char>(character);
    const bool lead = (character_class(high) & 0x8000) != 0;
    const char input[]{lead ? static_cast<char>(high) : low, lead ? low : '\0', '\0'};
    WORD type;
    return dxg_crt_string_type_10091829(CT_CTYPE1, input, lead ? 2 : 1, &type, 0, 0, 1)
        ? type & mask : 0;
}

namespace {

bool has_character_class(std::int32_t character, WORD mask) {
    if (dxg_crt_character_width_100b207c > 1)
        return dxg_crt_classify_character_10089e4b(character, mask) != 0;
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(character_class_address(character));
    return (flags & mask) != 0;
}

std::int32_t lower_ascii(std::int32_t character) {
    return character >= 'A' && character <= 'Z' ? character + ('a' - 'A') : character;
}

// 10087D1F. Source uses high-byte-first DBCS, mapped result uses low-byte-first.
std::int32_t lower_unlocked(std::int32_t character) {
    if (dxg_crt_ctype_locale_100c7f14 == 0) return lower_ascii(character);
    if (character < 256 && !has_character_class(character, C1_UPPER)) return character;
    const auto high = static_cast<std::uint8_t>(static_cast<std::uint32_t>(character) >> 8);
    const auto low = static_cast<char>(character);
    const bool lead = (character_class(high) & 0x8000) != 0;
    const char input[]{lead ? static_cast<char>(high) : low, lead ? low : '\0', '\0'};
    unsigned char mapped[3];
    const auto count = dxg_crt_map_string_10090778(dxg_crt_ctype_locale_100c7f14, LCMAP_LOWERCASE,
        input, lead ? 2 : 1, reinterpret_cast<char*>(mapped), 3, 0, 0);
    if (count == 0) return character;
    if (count == 1) return mapped[0];
    return mapped[0] | (mapped[1] << 8);
}

} // namespace

// 10087CB0. A locale writer makes the reader use CRT lock 0x13 instead.
std::int32_t __cdecl dxg_crt_lower_10087cb0(std::int32_t character) {
    if (dxg_crt_ctype_locale_100c7f14 == 0) return lower_ascii(character);
    InterlockedIncrement(&dxg_crt_locale_users_100e18c8);
    const bool locked = dxg_crt_locale_gate_100e18c4 != 0;
    if (locked) {
        InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
        dxg_crt_lock_1008b1f1(0x13);
    }
    const auto lowered = lower_unlocked(character);
    if (locked) dxg_crt_unlock_1008b252(0x13);
    else InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
    return lowered;
}

namespace {

// 10088766. Shift the terminator as well as the current digit sequence.
void insert_space(char* text, std::int32_t count) {
    if (count != 0) std::memmove(rts_float_offset(text, count), text, std::strlen(text) + 1);
}

// 100884C4.
void write_exponential(char* text, std::int32_t precision, std::int32_t capitals,
                       const RtsStrflt& value, bool general) {
    const bool negative = value.sign == '-';
    auto* cursor = text + negative;
    if (general) insert_space(cursor, precision > 0);
    if (negative) *text = '-';
    if (precision > 0) {
        *cursor = cursor[1];
        *++cursor = dxg_crt_decimal_point_100b2080;
    }
    auto* tail = rts_float_offset(cursor, rts_float_add(precision, !general));
    std::memcpy(tail, "e+000", 6); // 1009FE20
    if (capitals != 0) *tail = 'E';
    if (*value.digits == '0') return;
    auto exponent = value.decimal_point - 1;
    if (exponent < 0) {
        tail[1] = '-';
        exponent = -exponent;
    }
    tail[2] += static_cast<char>(exponent / 100);
    tail[3] += static_cast<char>(exponent / 10 % 10);
    tail[4] += static_cast<char>(exponent % 10);
}

// 100885DB.
void write_fixed(char* text, std::int32_t precision, const RtsStrflt& value, bool general) {
    const auto point = value.decimal_point;
    auto* cursor = text + (value.sign == '-');
    if (general && point - 1 == precision) {
        auto* end = rts_float_offset(cursor, point - 1);
        end[0] = '0';
        end[1] = '\0';
    }
    if (value.sign == '-') *text = '-';
    if (point <= 0) {
        insert_space(cursor, 1);
        *cursor++ = '0';
    } else {
        cursor += point;
    }
    if (precision <= 0) return;
    insert_space(cursor, 1);
    *cursor++ = dxg_crt_decimal_point_100b2080;
    if (point < 0) {
        if (general || precision >= -point) precision = -point;
        insert_space(cursor, precision);
        std::memset(cursor, '0', static_cast<std::uint32_t>(precision));
    }
}

// 10091F7A, specialized to the four zero flags of 10090F98 and 10090FC5.
// Neither caller observes the parser status or the end pointer.
void scan_float(const char* text, RtsWord96& result) {
    auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
    auto character = *cursor++;
    while (character == ' ' || character == '\t' || character == '\n' || character == '\r')
        character = *cursor++;
    const auto nonzero_digit = [](std::uint8_t c) { return c >= '1' && c <= '9'; };
    const auto is_digit = [](std::uint8_t c) { return has_character_class(c, C1_DIGIT); };
    const auto is_point = [](std::uint8_t c) { return c == static_cast<std::uint8_t>(dxg_crt_decimal_point_100b2080); };
    std::uint32_t sign = 0;
    if (!nonzero_digit(character) && !is_point(character) && (character == '-' || character == '+')) {
        if (character == '-') sign = 0x80000000u;
        character = *cursor++;
    }

    std::int8_t digits[25];
    std::uint32_t count = 0;
    std::int32_t scale = 0;
    std::int32_t power = 0;
    bool integer = nonzero_digit(character);
    bool fraction = false;
    bool valid = false;
    if (!integer) {
        if (is_point(character)) {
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
    if (valid && (character == 'e' || character == 'E' || character == 'd' || character == 'D')) {
        character = *cursor++;
        const bool negative = character == '-';
        if (negative || character == '+') character = *cursor++;
        while (character == '0') character = *cursor++;
        if (nonzero_digit(character)) {
            while (is_digit(character)) {
                power = static_cast<std::int32_t>(static_cast<std::uint32_t>(power) * 10
                    + static_cast<std::int8_t>(character) - '0');
                if (power > 5200) {
                    power = 5201;
                    break;
                }
                character = *cursor++;
            }
            while (is_digit(character)) character = *cursor++;
        }
        if (negative) power = static_cast<std::int32_t>(0u - power);
    }
    if (count > 24) {
        if (digits[23] >= 5) ++digits[23]; // Native rounds from digit 24, not discarded digit 25.
        --count;
        scale = rts_float_add(scale, 1);
    }
    while (count != 0 && digits[count - 1] == 0) {
        --count;
        scale = rts_float_add(scale, 1);
    }
    power = rts_float_add(power, scale);
    if (count == 0 || power < -5200) result = {{0, 0, 0}};
    else if (power > 5200) result = {{0, 0, 0x7fff8000}};
    else {
        nr::physics::rts_digits12_1002217c(digits, count, &result);
        nr::physics::rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&result), power, 0);
    }
    result.words[2] |= sign;
}

// 100914B5. The six cells start on a common fatal path, not on nulls.
void __cdecl float_not_loaded() { fail_dxg_crt_10086cca(2); }
}

// 10088715. All branches return the supplied buffer; capitals is a separate argument.
char* __cdecl dxg_crt_format_float_10088715(const double* input, char* text, std::int32_t format,
                                            std::int32_t precision, std::int32_t capitals) {
    char digits[24];
    RtsStrflt value;
    const double home = *input;
    nr::physics::rts_fltout_1001f287(home, &value, digits);
    auto* rounded = text + (value.sign == '-');
    if (format == 'e' || format == 'E') {
        nr::physics::rts_fptostr_1001f210(rounded + (precision > 0), rts_float_add(precision, 1), &value);
        write_exponential(text, precision, capitals, value, false);
    } else if (format == 'f') {
        nr::physics::rts_fptostr_1001f210(rounded, rts_float_add(value.decimal_point, precision), &value);
        write_fixed(text, precision, value, false);
    } else {
        const auto before = value.decimal_point - 1;
        nr::physics::rts_fptostr_1001f210(rounded, precision, &value);
        const auto after = value.decimal_point - 1;
        if (after < -4 || after >= precision) {
            write_exponential(text, precision, capitals, value, true);
        } else {
            if (before < after) rounded[std::strlen(rounded) - 1] = '\0';
            write_fixed(text, precision, value, true);
        }
    }
    return text;
}

// 100883BF. The exponent, if present, moves with the terminator.
char* __cdecl dxg_crt_crop_zeros_100883bf(char* text) {
    const auto decimal = dxg_crt_decimal_point_100b2080;
    while (*text != '\0' && *text != decimal) ++text;
    if (*text++ == '\0') return text;
    auto* tail = text;
    while (*tail != '\0' && *tail != 'e' && *tail != 'E') ++tail;
    auto* end = tail;
    while (end[-1] == '0') --end;
    if (end[-1] == decimal) --end;
    while ((*end = *tail++) != '\0') ++end;
    return end;
}

// 10088425. Binary64 writes low then high; binary32 writes only the low word.
void* __cdecl dxg_crt_assign_float_10088425(std::int32_t is_double, void* destination, const char* text) {
    RtsWord96 value;
    scan_float(text, value);
    std::uint32_t packed[2];
    nr::physics::rts_ld12cvt_1001ef76(reinterpret_cast<const RtsExtended12*>(&value), packed,
                                      is_double ? &double_format : &single_format);
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    output[0] = packed[0];
    if (is_double) output[1] = packed[1];
    return destination;
}

// 10088365. Read the byte after each shifted byte, including the terminator.
void __cdecl dxg_crt_force_decimal_10088365(char* text) {
    auto* cursor = static_cast<volatile char*>(text);
    if (dxg_crt_lower_10087cb0(static_cast<std::int8_t>(*cursor)) != 'e') {
        do { ++cursor; } while (has_character_class(static_cast<std::int8_t>(*cursor), C1_DIGIT));
    }
    const auto decimal = dxg_crt_decimal_point_100b2080;
    char previous = *cursor;
    *cursor++ = decimal;
    char written;
    do {
        const char next = *cursor;
        *cursor = previous;
        previous = next;
        written = *cursor++;
    } while (written != '\0');
}

// 1008840D. Ordered comparison: x87 C0 rejects negatives and unordered values.
std::int32_t __cdecl dxg_crt_float_nonnegative_1008840d(const double* value) {
    return *value >= 0.0;
}

FloatHook volatile dxg_crt_float_format_100b1db4 = float_not_loaded;
FloatHook volatile dxg_crt_float_crop_100b1db8 = float_not_loaded;
FloatHook volatile dxg_crt_float_assign_100b1dbc = float_not_loaded;
FloatHook volatile dxg_crt_float_decimal_100b1dc0 = float_not_loaded;
FloatHook volatile dxg_crt_float_sign_100b1dc4 = float_not_loaded;
FloatHook volatile dxg_crt_float_format_100b1dc8 = float_not_loaded;

void __cdecl dxg_crt_install_float_hooks_10085be4() {
    dxg_crt_float_crop_100b1db8 = reinterpret_cast<FloatHook>(dxg_crt_crop_zeros_100883bf);
    dxg_crt_float_format_100b1db4 = reinterpret_cast<FloatHook>(dxg_crt_format_float_10088715);
    dxg_crt_float_assign_100b1dbc = reinterpret_cast<FloatHook>(dxg_crt_assign_float_10088425);
    dxg_crt_float_decimal_100b1dc0 = reinterpret_cast<FloatHook>(dxg_crt_force_decimal_10088365);
    dxg_crt_float_sign_100b1dc4 = reinterpret_cast<FloatHook>(dxg_crt_float_nonnegative_1008840d);
    dxg_crt_float_format_100b1dc8 = reinterpret_cast<FloatHook>(dxg_crt_format_float_10088715);
}

// 100861DD. Only EOF and unsigned-byte indexes belong to the single-byte table.
std::int32_t __cdecl dxg_crt_isalnum_100861dd(std::int32_t character) {
    constexpr auto mask = C1_ALPHA | C1_DIGIT | C1_UPPER | C1_LOWER;
    if (dxg_crt_character_width_100b207c > 1)
        return dxg_crt_classify_character_10089e4b(character, mask);
    return character >= -1 && character < 256 ? dxg_crt_character_classes_100b1e70[character] & mask : 0;
}

// 10087BE0 / 10087D1F. Fold only bytes that differ.
std::int32_t __cdecl dxg_crt_compare_case_10087be0(const char* first, const char* second) {
    const auto ascii_lower = [](std::uint8_t byte) {
        return static_cast<std::uint8_t>(byte >= 'A' && byte <= 'Z' ? byte + ('a' - 'A') : byte);
    };
    const auto locale_lower = [&](std::uint8_t byte) {
        if (!dxg_crt_ctype_locale_100c7f14) return ascii_lower(byte);
        const auto upper = dxg_crt_character_width_100b207c > 1 ?
            dxg_crt_classify_character_10089e4b(byte, C1_UPPER) :
            dxg_crt_character_classes_100b1e70[byte] & C1_UPPER;
        if (!upper) return byte;
        const char input = static_cast<char>(byte);
        char output[3];
        const auto count = dxg_crt_map_string_10090778(dxg_crt_ctype_locale_100c7f14,
            LCMAP_LOWERCASE, &input, 1, output, sizeof(output), 0, 1);
        return count > 0 ? static_cast<std::uint8_t>(output[count == 1 ? 0 : 1]) : byte;
    };
    const auto compare = [&](bool use_locale) {
        for (;;) {
            auto left = static_cast<std::uint8_t>(*first++);
            auto right = static_cast<std::uint8_t>(*second++);
            if (left != right) {
                left = use_locale ? locale_lower(left) : ascii_lower(left);
                right = use_locale ? locale_lower(right) : ascii_lower(right);
                if (left != right) return left < right ? -1 : 1;
            }
            if (!right) return 0;
        }
    };
    if (!dxg_crt_ctype_locale_100c7f14) return compare(false);
    InterlockedIncrement(&dxg_crt_locale_users_100e18c8);
    const bool locked = dxg_crt_locale_gate_100e18c4 > 0;
    if (locked) {
        InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
        dxg_crt_lock_1008b1f1(0x13);
    }
    const auto result = compare(true);
    if (locked) dxg_crt_unlock_1008b252(0x13);
    else InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
    return result;
}

std::int32_t __cdecl dxg_crt_detect_fdiv_1008833c() {
    if (const auto module = GetModuleHandleA("KERNEL32")) {
        using QueryFeature = BOOL (WINAPI*)(DWORD);
        const auto query = reinterpret_cast<QueryFeature>(GetProcAddress(module, "IsProcessorFeaturePresent"));
        if (query) return query(0);
    }
    return dxg_crt_probe_fdiv_100882fe();
}

// 100882EC -> 10087F44. The fixed control mask preserves exception masks,
// rounding and infinity control, and replaces just the precision with 53 bits.
void __cdecl dxg_crt_initialize_precision_100882ec() {
    _control87(_PC_53, _MCW_PC);
}

void __cdecl dxg_crt_initialize_float_10085bcc() {
    dxg_crt_install_float_hooks_10085be4();
    dxg_crt_fdiv_bug_100c7d0c = dxg_crt_detect_fdiv_1008833c();
    dxg_crt_initialize_precision_100882ec();
    _clearfp();
}

} // namespace nr::graphics
