#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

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
static_assert(sizeof(DxgCrtDescriptor) == 0x24 && offsetof(DxgCrtDescriptor, lock) == 0x0c);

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
