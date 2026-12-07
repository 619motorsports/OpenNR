#include "../platform/msvc_alias.h"
#include "paintkit_filetool_directory.h"

#include <cfenv>
#include <cstdlib>

#include <cstdint>
#include <cstring>
#include <memory>
#include <new>
#include <utility>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error FileTool requires the 32-bit Windows Microsoft C++ ABI.
#endif

namespace paintkit_filetool {

// 10004370..10004599. The directory query leaves its search open.
FileSearch::~FileSearch() { close(); }

void FileSearch::close() noexcept {
    if (handle_) FindClose(handle_);
    handle_ = nullptr;
}

Int FileSearch::first(const char* path, FindOutput& output) noexcept {
    close();
    handle_ = FindFirstFileA(path, &entry_);
    if (handle_ == INVALID_HANDLE_VALUE) {
        handle_ = nullptr;
        return 0;
    }
    return copyEntry(output);
}

Int FileSearch::next(FindOutput& output) noexcept {
    if (!FindNextFileA(handle_, &entry_)) {
        close();
        return 0;
    }
    return copyEntry(output);
}

bool FileSearch::isDirectory(const char* path) noexcept {
    char name[1024];
    FindOutput output{name, 1000, 0};
    return first(path, output) != 0 && output.kind == 2;
}

Int FileSearch::copyEntry(FindOutput& output) const noexcept {
    const auto length = static_cast<Int>(std::strlen(entry_.cFileName));
    if (length < output.capacity - 1) {
        std::memcpy(output.name, entry_.cFileName, length + 1);
    } else {
        output.name = nullptr;
    }
    output.kind = (entry_.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 2 : 1;
    return length;
}

namespace {

struct Host;
struct Subscriber;

struct Message {
    Word size;
    Word id;
    Word argumentCount;
};

struct HostVtable {
    Word unused[4];
    Int (__thiscall* dispatch)(Host*, const Message*);
    Int (__thiscall* subscribe)(Host*, Subscriber*, Word, Word);
    Int (__thiscall* unsubscribe)(Host*, Subscriber*, Word, Word);
};

struct Host {
    const HostVtable* vtable;
};

template<typename... Args>
Int send(Host* host, Word id, Args... args) noexcept {
    const struct {
        Message header;
        std::uintptr_t words[sizeof...(Args)];
    } packet{{sizeof(packet), id, sizeof...(Args)}, {args...}};
    return host->vtable->dispatch(host, &packet.header);
}

template<typename T>
std::uintptr_t address(T* pointer) noexcept {
    return reinterpret_cast<std::uintptr_t>(pointer);
}

bool isDotEntry(const char* name) noexcept {
    return name[0] == '.' && (name[1] == '\0' || (name[1] == '.' && name[2] == '\0'));
}

class FileAdapter {
public:

    static bool isReadable(const char* path) noexcept { // 100045B0
        const HANDLE handle = openReadable(path);
        if (handle == INVALID_HANDLE_VALUE) return false;
        CloseHandle(handle);
        return true;
    }

    static BOOL deleteFile(const char* path) noexcept { // 100045F0
        return path ? DeleteFileA(path) : FALSE;
    }

    static Int diskSpace(const char* path, float* output) noexcept { // 10004670
        const auto length = std::strlen(path);
        if (!length) return -1;
        std::unique_ptr<char[]> scratch(new (std::nothrow) char[length + 10]);
        if (!scratch) return -1;
        std::memcpy(scratch.get(), path, length + 1);
        if (scratch[length - 1] != '\\') {
            scratch[length] = '\\';
            scratch[length + 1] = '\0';
        }
        GetModuleHandleA("kernel32.dll");
        if (std::strcspn(scratch.get(), ":") != 1) return -1;
        const char root[] = {scratch[0], ':', '\\', '\0'};
        DWORD sectors, bytes, freeClusters, totalClusters;
        if (!GetDiskFreeSpaceA(root, &sectors, &bytes, &freeClusters, &totalClusters)) return -1;
        scratch.reset();

        // 100047A6..100047D4. The float store must not round the integer input.
        NR_ASSERT_LAYOUT_32((sizeof(long double) >= 10), "");
        const long double available = static_cast<long double>(freeClusters) * bytes * sectors;
        if (output) *output = static_cast<float>(available);
        if (available >= 0x1p63L) {
            std::feraiseexcept(FE_INVALID);
            return 0;
        }
        return static_cast<Int>(static_cast<std::int64_t>(available));
    }

    static DWORD size(const char* path) noexcept { // 10004610
        if (!path) return 0;
        const HANDLE handle = openReadable(path);
        if (handle == INVALID_HANDLE_VALUE) return INVALID_FILE_SIZE;
        const DWORD bytes = GetFileSize(handle, nullptr);
        CloseHandle(handle);
        return bytes;
    }

    static bool reserve(const char* path, Word length) noexcept { // 100047E0
        if (!path) return false;
        const auto file = reinterpret_cast<HFILE>(openWritable(path));
        if (file < 1) return false;
        if (length) {
            const std::unique_ptr<char[]> zeros(new (std::nothrow) char[length]());
            if (zeros) _lwrite(file, zeros.get(), length);
        }
        _lclose(file);
        return true;
    }

    Word write(const char* path, Word offset, const char* data, Word length) noexcept { // 10004870
        error_ = 0;
        if (!path || !data) {
            error_ = 10;
            return 0;
        }
        const HANDLE handle = openWritable(path);
        const auto file = reinterpret_cast<HFILE>(handle);
        if (file < 1) {
            saveError();
            return 0;
        }
        const DWORD size = GetFileSize(handle, nullptr);
        if (size < offset) {
            const Word gap = offset - size;
            std::unique_ptr<char[]> zeros(new (std::nothrow) char[gap]());
            if (zeros) {
                _llseek(file, 0, FILE_END);
                _lwrite(file, zeros.get(), gap);
                zeros.reset();
                saveError();
            }
        }
        _llseek(file, static_cast<LONG>(offset), FILE_BEGIN);
        Word written = _lwrite(file, data, length);
        if (invalidCount(written, length)) {
            saveError();
            written = 0;
        }
        _lclose(file);
        return written;
    }

    Word read(const char* path, LONG offset, void* data, Word length) noexcept { // 10004980
        error_ = 0;
        if (!path || !data) {
            error_ = 10;
            return 0;
        }
        const auto file = reinterpret_cast<HFILE>(openReadable(path));
        if (file < 1) {
            saveError();
            return 0;
        }
        _llseek(file, offset, FILE_BEGIN);
        const Word count = _lread(file, data, length);
        _lclose(file);
        return invalidCount(count, length) ? 0 : count;
    }

    static BOOL createDirectory(const char* path) noexcept { // 10004A10 after joining base and name
        return CreateDirectoryA(path, nullptr);
    }

    static BOOL removeDirectory(const char* path) noexcept { // 10004AB0 after joining base and name
        removeTree(path);
        return RemoveDirectoryA(path);
    }

    Int takeError() noexcept { return std::exchange(error_, 0); } // 10001FF0

private:
    static HANDLE openReadable(const char* path) noexcept {
        return CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    }

    static HANDLE openWritable(const char* path) noexcept {
        return CreateFileA(path, GENERIC_WRITE, FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    }

    static bool invalidCount(Word result, Word requested) noexcept {
        return static_cast<Int>(result) < 0 || static_cast<Int>(result) > static_cast<Int>(requested);
    }

    static void removeTree(const char* path) noexcept { // 10004B50
        char child[2048];
        char* const suffix = child + std::strlen(path);
        std::strcpy(child, path);
        std::strcpy(suffix, "\\*.*");
        WIN32_FIND_DATAA entry;
        const HANDLE search = FindFirstFileA(child, &entry);
        if (search == INVALID_HANDLE_VALUE) return;
        do {
            if (isDotEntry(entry.cFileName)) continue;
            std::strcpy(suffix + 1, entry.cFileName);
            if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                removeTree(child);
                RemoveDirectoryA(child);
            } else {
                DeleteFileA(child);
            }
        } while (FindNextFileA(search, &entry));
        FindClose(search);
        RemoveDirectoryA(path);
    }

    void saveError() noexcept { // 10004F90
        switch (GetLastError()) {
        case 0: error_ = 0; break;
        case 2: error_ = 2; break;
        case 3: case 15: case 51: error_ = 3; break;
        case 30: error_ = 4; break;
        case 29: error_ = 5; break;
        case 5: case 32: case 33: case 54: error_ = 6; break;
        case 80: case 183: error_ = 7; break;
        case 82: error_ = 8; break;
        case 39: case 112: error_ = 9; break;
        case 16: case 87: case 123: case 161: case 206: error_ = 10; break;
        case 21: case 22: case 23: case 25: case 26: case 27: case 31: case 34: error_ = 11; break;
        case 19: error_ = 12; break;
        case 4: case 8: case 14: case 36: error_ = 13; break;
        case 145: error_ = 14; break;
        default: error_ = 1; break;
        }
    }

    Int error_ = 0;
};

// 10001DD0. The host owns the current and base paths, and adds the ending slash.
Int changeDirectory(Host* host, FileSearch& search, const char* name) noexcept {
    constexpr Word capacity = 0x1000;
    char path[capacity]{};
    send(host, 0x8932, address(path), capacity);
    if (std::strcmp(name, "..") == 0) {
        char base[capacity]{};
        send(host, 0x8936, address(base), capacity);
        const auto length = std::strlen(path);
        if (length <= std::strlen(base)) return 0;
        unsigned separators = 0;
        for (auto i = length; i != 0;) {
            const char unit = path[--i];
            if ((unit == '\\' || unit == '/') && ++separators == 2) {
                path[i] = '\0';
                break;
            }
        }
    } else {
        std::strcat(path, name);
        if (!search.isDirectory(path)) return 0;
    }
    return send(host, 0x8934, address(path));
}

using WideUnit = std::uint16_t;
constexpr Word pathCapacity = 0x1000;

struct FreeBuffer {
    void operator()(void* allocation) const noexcept { std::free(allocation); }
};

template<class T> using Buffer = std::unique_ptr<T[], FreeBuffer>;

template<class T>
Buffer<T> allocate(Word bytes) noexcept {
    return Buffer<T>{static_cast<T*>(std::malloc(bytes != 0 ? bytes : 1))};
}

Word wideLength(const WideUnit* input) noexcept {
    const auto* end = input;
    while (*end != 0) ++end;
    return static_cast<Word>(end - input);
}

// 10004030. Encode UTF-16, then escape the resulting UTF-8.
Buffer<char> escapeWide(Host* host, const WideUnit* input) noexcept {
    if (!host || !input) return {};
    const auto units = wideLength(input);
    const auto capacity = 10 * units + 1;
    auto output = allocate<char>(capacity);
    auto encoded = allocate<char>(capacity);
    if (!output || !encoded) return {};
    std::memset(output.get(), 0, capacity);
    std::memset(encoded.get(), 0, capacity);
    const auto bytes = send(host, 0x9d6e, address(input), units, address(encoded.get()));
    send(host, 0x9d70, address(encoded.get()), static_cast<Word>(bytes), address(output.get()));
    return output;
}

// 10004180. Decode the escapes before converting to UTF-16.
Buffer<WideUnit> unescapeWide(Host* host, const char* input) noexcept {
    if (!host || !input) return {};
    const auto bytes = static_cast<Word>(std::strlen(input));
    auto decoded = allocate<char>(2 * bytes + 1);
    auto output = allocate<WideUnit>(4 * bytes + 2);
    if (!decoded || !output) return {};
    std::memset(decoded.get(), 0, 2 * bytes + 1);
    std::memset(output.get(), 0, 4 * bytes + 1);
    const auto count = send(host, 0x9d71, address(input), bytes, address(decoded.get()));
    send(host, 0x9d6f, address(decoded.get()), static_cast<Word>(count), address(output.get()));
    return output;
}

// 10003E70 and 10004300. Host string data has no required terminator.
Buffer<WideUnit> copyHostString(Host* host, Word handle) noexcept {
    const auto count = send(host, 0x9ca7, handle);
    const auto* input = reinterpret_cast<const WideUnit*>(send(host, 0x9ca5, handle));
    if (!input) return {};
    auto output = allocate<WideUnit>(2 * static_cast<Word>(count) + 2);
    if (output) {
        const auto units = count > 0 ? static_cast<Word>(count) : 0;
        if (units != 0) std::memcpy(output.get(), input, units * sizeof(WideUnit));
        output[units] = 0;
    }
    return output;
}

void setHostString(Host* host, Word* cell, const WideUnit* input) noexcept {
    const auto units = wideLength(input);
    if (send(host, 0x9ca6, address(cell), units) != static_cast<Int>(units)) return;
    auto* output = reinterpret_cast<WideUnit*>(send(host, 0x9ca5, *cell));
    if (units != 0) std::memcpy(output, input, units * sizeof(WideUnit));
}

void currentPath(Host* host, char (&path)[pathCapacity]) noexcept {
    send(host, 0x8932, address(path), pathCapacity);
}

// 100019A0. Try the first unclaimed decimal suffix.
bool chooseNumberedName(Host* host, FileSearch& search, const char* base,
                        const WideUnit* pattern, WideUnit* output) noexcept {
    const auto units = wideLength(pattern);
    auto candidate = allocate<WideUnit>((units + 1) * sizeof(WideUnit));
    if (!candidate) return false;
    std::memcpy(candidate.get(), pattern, (units + 1) * sizeof(WideUnit));
    Word holes[100];
    unsigned holeCount = 0;
    Word limit = 1;
    for (Word i = 0; i < units; ++i) {
        if (pattern[i] == '?') {
            if (holeCount == sizeof(holes) / sizeof(holes[0])) return false;
            holes[holeCount++] = i;
            limit *= 10;
        }
    }
    for (Int index = 0; index < static_cast<Int>(limit); ++index) {
        auto value = static_cast<Word>(index);
        for (unsigned i = holeCount; i != 0;) {
            candidate[holes[--i]] = static_cast<WideUnit>('0' + value % 10);
            value /= 10;
        }
        auto escaped = escapeWide(host, candidate.get());
        if (!escaped) return false;
        char path[pathCapacity];
        std::strcpy(path, base);
        std::strcat(path, escaped.get());
        escaped.reset();
        if (!FileAdapter::isReadable(path) && !search.isDirectory(path)) {
            std::memcpy(output, candidate.get(), (units + 1) * sizeof(WideUnit));
            return true;
        }
    }
    return holeCount == 0;
}

struct Subscriber {
    virtual ~Subscriber() = default;
    virtual const char* __thiscall name() noexcept { return "FileTool"; }
    virtual Int __thiscall receive(Message* message, Word* result) noexcept;
    virtual bool __thiscall initialize(Host* host) noexcept {
        if (!host) return false;
        host_ = host;
        host_->vtable->subscribe(host_, this, 0x91be, 0x91db);
        return true;
    }
    virtual void __thiscall uninitialize() noexcept {
        host_->vtable->unsubscribe(host_, this, 0x91be, 0x91db);
    }

private:
    Host* host_ = nullptr;
    DirectoryList list_;
    FileSearch search_;
    FileAdapter io_;
    char listBase_[pathCapacity]{};

    void listToHost(const char* name, Word handleAddress, Word* result) noexcept;
    void refreshList(Word pattern) noexcept;
    Word fileCommand(Word code, const Word* args) noexcept;
};

void Subscriber::listToHost(const char* name, Word handleAddress, Word* result) noexcept {
    if (!name) return;
    *result = 1;
    auto converted = unescapeWide(host_, name);
    if (converted) setHostString(host_, reinterpret_cast<Word*>(handleAddress), converted.get());
}

void Subscriber::refreshList(Word pattern) noexcept {
    currentPath(host_, listBase_);
    const auto bytes = send(host_, 0x9d74, pattern, 0u);
    if (bytes == 0) {
        list_.clear();
        return;
    }
    auto masks = allocate<char>(static_cast<Word>(bytes) + 1);
    if (!masks) return;
    send(host_, 0x9d74, pattern, address(masks.get()));
    masks[bytes] = 0;
    list_.build(search_, listBase_, masks.get());
}

Word Subscriber::fileCommand(Word code, const Word* args) noexcept {
    const bool raw = code >= 0x91cb && code <= 0x91cd;
    Buffer<WideUnit> copy;
    const WideUnit* name;
    if (raw) name = reinterpret_cast<const WideUnit*>(args[0]);
    else {
        copy = copyHostString(host_, args[0]);
        name = copy.get();
    }
    auto escaped = escapeWide(host_, name);
    copy.reset();
    if (!escaped) return 0;
    if (code == 0x91d0) return static_cast<Word>(changeDirectory(host_, search_, escaped.get()));
    char path[pathCapacity]{};
    currentPath(host_, path);
    std::strcat(path, escaped.get());
    switch (code) {
    case 0x91c1: return FileAdapter::size(path);
    case 0x91c2: return FileAdapter::isReadable(path);
    case 0x91c4: return FileAdapter::deleteFile(path);
    case 0x91c8: case 0x91cb: return FileAdapter::reserve(path, args[1]);
    case 0x91c9: case 0x91cc:
        return io_.write(path, args[1], reinterpret_cast<const char*>(args[2]), args[3]);
    case 0x91ca: case 0x91cd:
        return io_.read(path, static_cast<LONG>(args[1]), reinterpret_cast<void*>(args[2]), args[3]);
    case 0x91ce: return FileAdapter::createDirectory(path);
    case 0x91cf: return FileAdapter::removeDirectory(path);
    }
    return 0;
}

// 10002550. The handled flag is independent of the caller's result word.
Int __thiscall Subscriber::receive(Message* message, Word* result) noexcept {
    const auto* args = reinterpret_cast<const Word*>(message + 1);
    switch (message->id) {
    case 0x91be: refreshList(args[0]); break;
    case 0x91bf: *result = list_.hasNext(); break;
    case 0x91c0:
        *result = 0;
        listToHost(list_.next(), args[0], result);
        break;
    case 0x91c3: {
        auto name = copyHostString(host_, args[0]);
        char base[pathCapacity]{};
        WideUnit output[4096];
        output[0] = 0;
        currentPath(host_, base);
        const WideUnit empty = 0;
        const bool found = chooseNumberedName(host_, search_, base, name ? name.get() : &empty, output);
        *result = found;
        if (found) setHostString(host_, reinterpret_cast<Word*>(args[1]), output);
        break;
    }
    case 0x91c5:
        *result = address(escapeWide(host_, reinterpret_cast<const WideUnit*>(args[0])).release());
        break;
    case 0x91c6: {
        const auto name = copyHostString(host_, args[0]);
        *result = address(escapeWide(host_, name.get()).release());
        break;
    }
    case 0x91c7:
        *result = address(unescapeWide(host_, reinterpret_cast<const char*>(args[0])).release());
        break;
    case 0x91d1: case 0x91d2: case 0x91d3:
        break;
    case 0x91d4: {
        char path[pathCapacity]{};
        currentPath(host_, path);
        *result = static_cast<Word>(FileAdapter::diskSpace(path, reinterpret_cast<float*>(args[0])));
        break;
    }
    case 0x91d5: *result = static_cast<Word>(io_.takeError()); break;
    case 0x91d6: *result = list_.hasPrevious(); break;
    case 0x91d7:
        *result = 0;
        listToHost(list_.previous(), args[0], result);
        break;
    case 0x91d8: *result = static_cast<Word>(list_.size()); break;
    case 0x91d9:
        *result = 0;
        listToHost(list_.item(static_cast<Int>(args[0])), args[1], result);
        break;
    case 0x91da:
        list_.sort(args[0]);
        *result = 1;
        break;
    case 0x91db: *result = static_cast<Word>(list_.remove(static_cast<Int>(args[0]))); break;
    default:
        if (message->id < 0x91be || message->id > 0x91db) return 0;
        *result = fileCommand(message->id, args);
        break;
    }
    return 1;
}

Subscriber* singleton;

} // namespace
} // namespace paintkit_filetool

using namespace paintkit_filetool;

// 10003F60. The current CRT supplies the Windows entry wrapper.
extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH && !singleton) {
        singleton = new (std::nothrow) Subscriber;
    } else if (reason == DLL_PROCESS_DETACH) {
        delete singleton;
        singleton = nullptr;
    }
    return TRUE;
}

// 10003F10, ordinal 3.
extern "C" bool __stdcall InitSubscriber(Host* host) {
    return singleton && singleton->initialize(host);
}

// 10003F30, ordinal 1.
extern "C" void __cdecl DeInitSubscriber() {
    if (singleton) singleton->uninitialize();
}

// 10003F40, ordinal 2.
extern "C" const char* __cdecl GetName() {
    return singleton ? singleton->name() : "Filetool load failed";
}
