#include "../platform/msvc_alias.h"
#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

namespace nr::graphics {
using Int = std::int32_t;
using Word = std::uint32_t;
using Byte = std::uint8_t;

extern "C" {
void* __cdecl rendserv_crt_allocate_1002a7cf(Word);
void* __cdecl rendserv_crt_callocate_1002c914(Word, Word);
void __cdecl rendserv_crt_free_100307e5(void*);
void __cdecl rendserv_crt_lock_1002c5d7(Int);
void __cdecl rendserv_crt_unlock_1002c638(Int);
void __cdecl rendserv_crt_fatal_10029ee0(Int);
Int* __cdecl rendserv_crt_errno_10032ffb();
Word* __cdecl rendserv_crt_doserrno_10033004();
}

extern volatile Int rendserv_crt_application_type_10042e44;
extern volatile Byte rendserv_callable_exit_10042e24;

struct CrtStream {
    char* position;
    Int available;
    char* buffer;
    Word flags;
    Int descriptor;
    char singleByte[4];
    Int bufferBytes;
    char* temporaryName;
};
NR_ASSERT_LAYOUT_32((sizeof(CrtStream) == 0x20 && offsetof(CrtStream, descriptor) == 0x10), "");

namespace {
constexpr Word openStream = 0x83;
constexpr Word writing = 0x2;
constexpr Word ownBuffer = 0x8;
constexpr Word stringStream = 0x40;
constexpr Word updateStream = 0x80;
constexpr Word buffered = 0x108;
constexpr Word commitAfterWrite = 0x4000;
constexpr Byte openDescriptor = 0x01;
constexpr Byte pipeDescriptor = 0x08;
constexpr Byte appendDescriptor = 0x20;
constexpr Byte deviceDescriptor = 0x40;
constexpr Byte textDescriptor = 0x80;
constexpr Int descriptorChunk = 32;
constexpr Int firstDynamicStream = 20;
constexpr DWORD standardIds[]{STD_INPUT_HANDLE, STD_OUTPUT_HANDLE, STD_ERROR_HANDLE};

struct Descriptor {
    HANDLE handle;
    Byte flags;
    char pipeByte;
    std::atomic<Word> initialized;
    CRITICAL_SECTION lock;
};
NR_ASSERT_LAYOUT_32((sizeof(Descriptor) == 0x24 && offsetof(Descriptor, lock) == 0x0c), "");

Descriptor* descriptors_10057800[64];
Int descriptorCount_10057900;
char standardInputBuffer_10057920[4096];
CrtStream standardStreams_1003ea70[firstDynamicStream]{
    {standardInputBuffer_10057920, 0, standardInputBuffer_10057920, 0x101, 0, {}, 4096, nullptr},
    {nullptr, 0, nullptr, writing, 1, {}, 0, nullptr},
    {nullptr, 0, nullptr, writing, 2, {}, 0, nullptr},
};

Descriptor& descriptorAt(Int number) { return descriptors_10057800[number >> 5][number & 31]; }

bool open(Int number) {
    return number >= 0 && number < descriptorCount_10057900 && (descriptorAt(number).flags & openDescriptor);
}

Int badDescriptor() {
    *rendserv_crt_errno_10032ffb() = 9;
    *rendserv_crt_doserrno_10033004() = 0;
    return -1;
}

Descriptor* allocateDescriptors(Int chunk) {
    auto* first = static_cast<Descriptor*>(rendserv_crt_allocate_1002a7cf(descriptorChunk * sizeof(Descriptor)));
    if (!first) return nullptr;
    descriptors_10057800[chunk] = first;
    descriptorCount_10057900 = (chunk + 1) * descriptorChunk;
    for (Int i = 0; i < descriptorChunk; ++i) {
        auto& item = *::new (first + i) Descriptor;
        item.handle = INVALID_HANDLE_VALUE;
        item.flags = 0;
        item.pipeByte = '\n';
        item.initialized.store(0, std::memory_order_relaxed);
    }
    return first;
}

class Lock {
public:
    explicit Lock(Int index) : index_(index) { rendserv_crt_lock_1002c5d7(index); }
    ~Lock() { rendserv_crt_unlock_1002c638(index_); }
private:
    Int index_;
};

class DescriptorLock {
public:
    explicit DescriptorLock(Descriptor& item) : item_(item) { // 0x1003330C
        if (!item.initialized.load(std::memory_order_acquire)) {
            const Lock table(17);
            if (!item.initialized.load(std::memory_order_relaxed)) {
                InitializeCriticalSection(&item.lock);
                item.initialized.store(1, std::memory_order_release);
            }
        }
        EnterCriticalSection(&item.lock);
    }
    ~DescriptorLock() { LeaveCriticalSection(&item_.lock); }
private:
    Descriptor& item_;
};

} // namespace

CrtStream** rendserv_crt_stream_table_1005790c;
Int rendserv_crt_stream_count_10058920;

extern "C" void __cdecl rendserv_crt_map_error_10032f88(Word code) {
    struct Error { Word win32; Int crt; };
    constexpr Error errors[]{ // 0x10041768
        {1,22}, {2,2}, {3,2}, {4,24}, {5,13}, {6,9}, {7,12}, {8,12}, {9,12}, {10,7},
        {11,8}, {12,22}, {13,22}, {15,2}, {16,13}, {17,18}, {18,2}, {33,13}, {53,2}, {65,13},
        {67,2}, {80,17}, {82,13}, {83,13}, {87,22}, {89,11}, {108,13}, {109,32}, {112,28}, {114,9},
        {6,22}, {128,10}, {129,10}, {130,9}, {131,22}, {132,13}, {145,41}, {158,13}, {161,2}, {164,11},
        {167,13}, {183,17}, {206,2}, {215,11}, {1816,12},
    };
    *rendserv_crt_doserrno_10033004() = code;
    for (const auto entry : errors) {
        if (entry.win32 == code) {
            *rendserv_crt_errno_10032ffb() = entry.crt;
            return;
        }
    }
    *rendserv_crt_errno_10032ffb() = code >= 0x13 && code <= 0x24 ? 13 : code >= 0xbc && code <= 0xca ? 8 : 22;
}

extern "C" void __cdecl rendserv_crt_lowio_init_1002c704() {
    if (!allocateDescriptors(0)) rendserv_crt_fatal_10029ee0(27);
    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    if (startup.lpReserved2 && startup.cbReserved2 >= sizeof(Int)) {
        Int declared;
        std::memcpy(&declared, startup.lpReserved2, sizeof declared);
        const auto available = startup.cbReserved2 - sizeof declared;
        if (declared > 0 && static_cast<Word>(declared) <= available / (1 + sizeof(HANDLE))) {
            const auto* flags = startup.lpReserved2 + sizeof declared;
            const auto* handles = flags + declared;
            Int count = (std::min)(declared, static_cast<Int>(2048));
            while (descriptorCount_10057900 < count) {
                if (!allocateDescriptors(descriptorCount_10057900 / descriptorChunk)) {
                    count = descriptorCount_10057900;
                    break;
                }
            }
            for (Int i = 0; i < count; ++i) {
                HANDLE handle;
                std::memcpy(&handle, handles + i * sizeof handle, sizeof handle);
                if (handle == INVALID_HANDLE_VALUE || !(flags[i] & openDescriptor)) continue;
                if (!(flags[i] & pipeDescriptor) && !GetFileType(handle)) continue;
                auto& item = descriptorAt(i);
                item.handle = handle;
                item.flags = flags[i];
            }
        }
    }
    for (Int i = 0; i < 3; ++i) {
        auto& item = descriptorAt(i);
        if (item.handle != INVALID_HANDLE_VALUE) {
            item.flags |= textDescriptor;
        } else {
            item.flags = openDescriptor | textDescriptor;
            const auto handle = GetStdHandle(standardIds[i]);
            const DWORD type = handle != INVALID_HANDLE_VALUE ? GetFileType(handle) : 0;
            if (type) item.handle = handle;
            if (!type || (type & 0xff) == FILE_TYPE_CHAR) item.flags |= deviceDescriptor;
            if ((type & 0xff) == FILE_TYPE_PIPE) item.flags |= pipeDescriptor;
        }
    }
    SetHandleCount(static_cast<UINT>(descriptorCount_10057900));
}

extern "C" void __cdecl rendserv_crt_lowio_drop_1002c8c0() {
    for (auto& chunk : descriptors_10057800) {
        if (!chunk) continue;
        for (Int i = 0; i < descriptorChunk; ++i) {
            auto& item = chunk[i];
            if (item.initialized.load(std::memory_order_relaxed)) DeleteCriticalSection(&item.lock);
        }
        rendserv_crt_free_100307e5(chunk);
        chunk = nullptr;
    }
}

extern "C" void __cdecl rendserv_crt_stream_init_1002988a() {
    auto& count = rendserv_crt_stream_count_10058920;
    count = count ? (std::max)(firstDynamicStream, count) : 512;
    auto*& streams = rendserv_crt_stream_table_1005790c;
    streams = static_cast<CrtStream**>(rendserv_crt_callocate_1002c914(count, sizeof(CrtStream*)));
    if (!streams) {
        count = firstDynamicStream;
        streams = static_cast<CrtStream**>(rendserv_crt_callocate_1002c914(count, sizeof(CrtStream*)));
        if (!streams) rendserv_crt_fatal_10029ee0(26);
    }
    for (Int i = 0; i < firstDynamicStream; ++i) streams[i] = standardStreams_1003ea70 + i;
    for (Int i = 0; i < 3; ++i) {
        const auto handle = descriptorAt(i).handle;
        if (!handle || handle == INVALID_HANDLE_VALUE) streams[i]->descriptor = -1;
    }
}

namespace {

HANDLE getHandle(Int number) { // 0x100332CA
    if (open(number)) return descriptorAt(number).handle;
    badDescriptor();
    return INVALID_HANDLE_VALUE;
}

void seekToEnd(Descriptor& file) { // 0x10031197
    if (file.handle == INVALID_HANDLE_VALUE) {
        *rendserv_crt_errno_10032ffb() = 9;
        return;
    }
    const DWORD result = SetFilePointer(file.handle, 0, nullptr, FILE_END);
    if (result == INVALID_SET_FILE_POINTER) {
        if (const auto code = GetLastError()) {
            rendserv_crt_map_error_10032f88(code);
            return;
        }
    }
    file.flags &= static_cast<Byte>(~0x02);
}

Int commitDescriptor(Int number) { // 0x10031622
    if (!open(number)) {
        *rendserv_crt_errno_10032ffb() = 9;
        return -1;
    }
    auto& file = descriptorAt(number);
    const DescriptorLock lock(file);
    if (file.flags & openDescriptor) {
        if (FlushFileBuffers(file.handle)) return 0;
        const auto code = GetLastError();
        if (!code) return 0;
        *rendserv_crt_doserrno_10033004() = code;
    }
    *rendserv_crt_errno_10032ffb() = 9;
    return -1;
}

Int closeDescriptor(Int number) { // 0x1003338D
    if (!open(number)) return badDescriptor();
    auto& file = descriptorAt(number);
    const DescriptorLock lock(file);
    DWORD error = 0;
    bool close = getHandle(number) != INVALID_HANDLE_VALUE;
    if (close && (number == 1 || number == 2)) {
        const auto stderrHandle = getHandle(2);
        close = getHandle(1) != stderrHandle;
    }
    if (close) {
        if (!CloseHandle(getHandle(number))) error = GetLastError();
    }
    if ((file.flags & openDescriptor) && file.handle != INVALID_HANDLE_VALUE) {
        if (rendserv_crt_application_type_10042e44 == 1 && number < 3) SetStdHandle(standardIds[number], nullptr);
        file.handle = INVALID_HANDLE_VALUE;
    } else {
        badDescriptor();
    }
    file.flags = 0;
    if (!error) return 0;
    rendserv_crt_map_error_10032f88(error);
    return -1;
}

} // namespace

extern "C" Int __cdecl rendserv_crt_write_1003120a(Int number, const char* source, Word size) {
    if (!open(number)) return badDescriptor();
    auto& file = descriptorAt(number);
    const DescriptorLock lock(file);
    if (!size) return 0;
    if (file.flags & appendDescriptor) seekToEnd(file);
    DWORD total = 0, extra = 0, code = 0, written;
    if (file.flags & textDescriptor) {
        char buffer[0x401];
        const char* const end = source + size;
        const char* next = source;
        while (next != end) {
            char* output = buffer;
            while (next != end && output - buffer < 0x400) {
                const char value = *next++;
                if (value == '\n') {
                    *output++ = '\r';
                    ++extra;
                }
                *output++ = value;
            }
            const auto bytes = static_cast<DWORD>(output - buffer);
            if (!WriteFile(file.handle, buffer, bytes, &written, nullptr)) {
                code = GetLastError();
                break;
            }
            total += written;
            if (written < bytes) break;
        }
    } else if (WriteFile(file.handle, source, size, &written, nullptr)) {
        total = written;
    } else {
        code = GetLastError();
    }
    if (total) return static_cast<Int>(total - extra);
    if (code) {
        if (code == ERROR_ACCESS_DENIED) {
            *rendserv_crt_errno_10032ffb() = 9;
            *rendserv_crt_doserrno_10033004() = code;
        } else {
            rendserv_crt_map_error_10032f88(code);
        }
    } else {
        if ((file.flags & deviceDescriptor) && *source == 0x1a) return 0;
        *rendserv_crt_errno_10032ffb() = 28;
        *rendserv_crt_doserrno_10033004() = 0;
    }
    return -1;
}

namespace {

Int drainBuffer(CrtStream& stream) { // 0x1002CB00
    Int result = 0;
    if ((stream.flags & 3) == writing && (stream.flags & buffered)) {
        const auto length = static_cast<Int>(reinterpret_cast<std::uintptr_t>(stream.position) -
                                             reinterpret_cast<std::uintptr_t>(stream.buffer));
        if (length > 0) {
            if (rendserv_crt_write_1003120a(stream.descriptor, stream.buffer, static_cast<Word>(length)) == length) {
                if (stream.flags & updateStream) stream.flags &= ~writing;
            } else {
                stream.flags |= 0x20;
                result = -1;
            }
        }
    }
    stream.available = 0;
    stream.position = stream.buffer;
    return result;
}

void flushAll() { // 0x1002CB65, flush-all mode
    const Lock table(2);
    for (Int i = 0; i < rendserv_crt_stream_count_10058920; ++i) {
        auto* stream = rendserv_crt_stream_table_1005790c[i];
        if (!stream || !(stream->flags & openStream)) continue;
        const bool fixed = i < firstDynamicStream;
        auto* lock = reinterpret_cast<CRITICAL_SECTION*>(stream + 1);
        if (fixed) rendserv_crt_lock_1002c5d7(28 + i);
        else EnterCriticalSection(lock);
        stream = rendserv_crt_stream_table_1005790c[i];
        if ((stream->flags & openStream) && !drainBuffer(*stream) && (stream->flags & commitAfterWrite))
            commitDescriptor(stream->descriptor);
        if (fixed) rendserv_crt_unlock_1002c638(28 + i);
        else LeaveCriticalSection(lock);
    }
}

void closeStream(CrtStream& stream, Int index) { // 0x100315A5
    if (!(stream.flags & stringStream)) {
        const bool fixed = index < firstDynamicStream;
        auto* lock = reinterpret_cast<CRITICAL_SECTION*>(&stream + 1);
        if (fixed) rendserv_crt_lock_1002c5d7(28 + index);
        else EnterCriticalSection(lock);
        if (stream.flags & openStream) {
            drainBuffer(stream);
            if (stream.flags & ownBuffer) {
                rendserv_crt_free_100307e5(stream.buffer);
                stream.flags &= ~0x408u;
                stream.position = stream.buffer = nullptr;
                stream.available = 0;
            }
            if (closeDescriptor(stream.descriptor) == 0 && stream.temporaryName) {
                rendserv_crt_free_100307e5(stream.temporaryName);
                stream.temporaryName = nullptr;
            }
        }
        stream.flags = 0;
        if (fixed) rendserv_crt_unlock_1002c638(28 + index);
        else LeaveCriticalSection(lock);
    } else {
        stream.flags = 0;
    }
}

void closeAllButStandard() { // 0x1002CA51
    const Lock table(2);
    for (Int i = 3; i < rendserv_crt_stream_count_10058920; ++i) {
        auto* stream = rendserv_crt_stream_table_1005790c[i];
        if (!stream) continue;
        if (stream->flags & openStream) closeStream(*stream, i);
        if (i >= firstDynamicStream) {
            DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(stream + 1));
            rendserv_crt_free_100307e5(stream);
            rendserv_crt_stream_table_1005790c[i] = nullptr;
        }
    }
}

} // namespace

extern "C" void __cdecl rendserv_crt_flush_streams_10029932() {
    flushAll();
    if (rendserv_callable_exit_10042e24) closeAllButStandard();
}

} // namespace nr::graphics
