#include "bink_crt_heap.h"
#include "crt_arguments.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <windows.h>

#undef GetEnvironmentStrings
extern "C" __declspec(dllimport) LPCH WINAPI GetEnvironmentStrings();

namespace bink {

void __cdecl initialize_crt_floating_point_3002bfc4();

std::int32_t crt_attach_count_3004f1f0;

namespace {

struct FileSlot {
    HANDLE handle;
    std::uint8_t flags;
    char pending;
};
static_assert(sizeof(FileSlot) == 8);
static_assert(sizeof(STARTUPINFOA) == 0x44);

FileSlot* io_banks[64];
int io_capacity;

DWORD os_build;
DWORD os_version;
DWORD os_major;
DWORD os_minor;

char* environment_block;
char** environment;
char** arguments;
unsigned argc;
char* command_line;
char executable_path[MAX_PATH];

enum class EnvironmentApi { undecided, wide, narrow };
EnvironmentApi environment_api;
bool multibyte_initialized;
bool lead_bytes[256];
bool environment_ready;
bool cleanup_started;
bool exit_started;
bool returning_from_exit;

// 30031351 / 30030F8D. This startup only consumes the lead-byte flag.
void initialize_multibyte() {
    if (multibyte_initialized) return;
    multibyte_initialized = true;
    const auto page = GetACP();
    const auto mark = [](unsigned first, unsigned last) {
        for (unsigned byte = first; byte <= last; ++byte) lead_bytes[byte] = true;
    };
    switch (page) {
    case 932: mark(0x81, 0x9f); mark(0xe0, 0xfc); break;
    case 936:
    case 949:
    case 950: mark(0x81, 0xfe); break;
    case 1361: mark(0x81, 0xd3); mark(0xd8, 0xde); mark(0xe0, 0xf9); break;
    default: {
        CPINFO info;
        if (GetCPInfo(page, &info) && info.MaxCharSize > 1) {
            for (const auto* pair = info.LeadByte; pair[0] && pair[1]; pair += 2) mark(pair[0], pair[1]);
        }
        break;
    }
    }
}

bool is_lead_byte(char byte) { return lead_bytes[static_cast<unsigned char>(byte)]; }

// 3002E90E. The two exit tables and the on-exit list are empty in this image.
void complete_crt_exit(unsigned status, bool returning) {
    if (exit_started) TerminateProcess(GetCurrentProcess(), status);
    cleanup_started = true;
    returning_from_exit = returning;
    if (!returning) {
        exit_started = true;
        ExitProcess(status);
    }
}

// 3002F000 / 300316A5. Both native mode selectors start at zero and have no writers.
[[noreturn]] void fatal_startup(unsigned code) {
    const char* message;
    switch (code) {
    case 8: message = "R6008\r\n- not enough space for arguments\r\n"; break;
    case 9: message = "R6009\r\n- not enough space for environment\r\n"; break;
    default: message = "R6027\r\n- not enough space for lowio initialization\r\n"; break;
    }

    char path[MAX_PATH];
    constexpr char unknown[] = "<program name unknown>";
    if (!GetModuleFileNameA(nullptr, path, MAX_PATH)) std::memcpy(path, unknown, sizeof(unknown));
    char* shortened = path;
    const auto length = std::strlen(path);
    if (length >= 60) {
        shortened += length - 59;
        std::memcpy(shortened, "...", 3);
    }
    char text[160] = "Runtime Error!\n\nProgram: ";
    auto* output = text + sizeof("Runtime Error!\n\nProgram: ") - 1;
    const auto path_bytes = length < 60 ? length : 59;
    std::memcpy(output, shortened, path_bytes);
    output += path_bytes;
    *output++ = '\n';
    *output++ = '\n';
    std::memcpy(output, message, std::strlen(message) + 1);
    if (const auto user = LoadLibraryA("USER32.DLL")) {
        const auto box = reinterpret_cast<decltype(&MessageBoxA)>(GetProcAddress(user, "MessageBoxA"));
        if (box) {
            const auto active = reinterpret_cast<decltype(&GetActiveWindow)>(GetProcAddress(user, "GetActiveWindow"));
            const auto popup = reinterpret_cast<decltype(&GetLastActivePopup)>(GetProcAddress(user, "GetLastActivePopup"));
            auto window = active ? active() : nullptr;
            if (window && popup) window = popup(window);
            box(window, text, "Microsoft Visual C++ Runtime Library", 0x12010);
        }
    }
    complete_crt_exit(255, false);
    __assume(false);
}

template <class Char>
std::size_t block_length(const Char* block) {
    auto* end = block;
    while (*end) {
        do { ++end; } while (*end);
        ++end;
    }
    return end - block + 1;
}

// 3002EE95. The DLL owns its copy, not the block returned by Windows.
char* copy_environment() {
    wchar_t* wide = nullptr;
    char* narrow = nullptr;
    if (environment_api == EnvironmentApi::undecided) {
        wide = GetEnvironmentStringsW();
        if (wide) environment_api = EnvironmentApi::wide;
        else {
            narrow = GetEnvironmentStrings();
            if (!narrow) return nullptr;
            environment_api = EnvironmentApi::narrow;
        }
    }
    char* copy = nullptr;
    if (environment_api == EnvironmentApi::wide) {
        if (!wide) wide = GetEnvironmentStringsW();
        if (!wide) return nullptr;
        const auto count = static_cast<int>(block_length(wide));
        const int bytes = WideCharToMultiByte(CP_ACP, 0, wide, count, nullptr, 0, nullptr, nullptr);
        if (bytes) {
            copy = static_cast<char*>(allocate_crt(bytes));
            if (copy && !WideCharToMultiByte(CP_ACP, 0, wide, count, copy, bytes, nullptr, nullptr)) {
                free_crt(copy);
                copy = nullptr;
            }
        }
        FreeEnvironmentStringsW(wide);
    } else {
        if (!narrow) narrow = GetEnvironmentStrings();
        if (!narrow) return nullptr;
        const auto bytes = block_length(narrow);
        copy = static_cast<char*>(allocate_crt(bytes));
        if (copy) std::memcpy(copy, narrow, bytes);
        FreeEnvironmentStringsA(narrow);
    }
    return copy;
}

FileSlot* allocate_io_bank() {
    auto* slots = static_cast<FileSlot*>(allocate_crt(32 * sizeof(FileSlot)));
    if (slots) {
        for (unsigned i = 0; i < 32; ++i) {
            slots[i].handle = INVALID_HANDLE_VALUE;
            slots[i].flags = 0;
            slots[i].pending = '\n';
        }
    }
    return slots;
}

// 3002E9C1. Windows packs flag bytes before the possibly unaligned handles.
void initialize_io() {
    io_banks[0] = allocate_io_bank();
    if (!io_banks[0]) fatal_startup(27);
    io_capacity = 32;
    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    if (startup.cbReserved2 && startup.lpReserved2) {
        int count;
        std::memcpy(&count, startup.lpReserved2, sizeof(count));
        const auto* flags = startup.lpReserved2 + sizeof(count);
        const auto* handles = flags + count;
        if (count > 2048) count = 2048;
        while (io_capacity < count) {
            auto* next = allocate_io_bank();
            if (!next) {
                count = io_capacity;
                break;
            }
            io_banks[io_capacity / 32] = next;
            io_capacity += 32;
        }
        for (int i = 0; i < count; ++i) {
            HANDLE handle;
            std::memcpy(&handle, handles + sizeof(HANDLE) * i, sizeof(handle));
            if (handle != INVALID_HANDLE_VALUE && (flags[i] & 1) &&
                ((flags[i] & 8) || GetFileType(handle))) {
                auto& slot = io_banks[i / 32][i % 32];
                slot.handle = handle;
                slot.flags = flags[i];
            }
        }
    }
    for (DWORD i = 0; i != 3; ++i) {
        auto& slot = io_banks[0][i];
        if (slot.handle != INVALID_HANDLE_VALUE) {
            slot.flags |= 0x80;
            continue;
        }
        slot.flags = 0x81;
        const auto handle = GetStdHandle(STD_INPUT_HANDLE - i);
        const DWORD type = handle == INVALID_HANDLE_VALUE ? 0 : GetFileType(handle);
        if (!type) slot.flags |= 0x40;
        else {
            slot.handle = handle;
            if ((type & 0xff) == FILE_TYPE_CHAR) slot.flags |= 0x40;
            if ((type & 0xff) == FILE_TYPE_PIPE) slot.flags |= 8;
        }
    }
    SetHandleCount(io_capacity);
}

// 3002EB6C. Inherited Windows handles are borrowed.
void release_io() {
    for (auto& bank : io_banks) {
        if (bank) free_crt(bank);
        bank = nullptr;
    }
}

// 3002EC48. One allocation owns the argv table and all its text.
void initialize_arguments() {
    initialize_multibyte();
    GetModuleFileNameA(nullptr, executable_path, MAX_PATH);
    const char* input = *command_line ? command_line : executable_path;
    std::uint32_t slots, bytes;
    legacy_crt::parse_arguments(input, nullptr, nullptr, slots, bytes, is_lead_byte);
    const auto table_bytes = sizeof(char*) * slots;
    auto** argv = static_cast<char**>(allocate_crt(table_bytes + bytes));
    if (!argv) fatal_startup(8);
    legacy_crt::parse_arguments(input, argv, reinterpret_cast<char*>(argv) + table_bytes,
                                slots, bytes, is_lead_byte);
    arguments = argv;
    argc = slots - 1;
}

// 3002EB8F. Do not expose the hidden drive working directories in environ.
void initialize_environment() {
    initialize_multibyte();
    std::size_t count = 0;
    for (auto* entry = environment_block; *entry; entry += std::strlen(entry) + 1) {
        if (*entry != '=') ++count;
    }
    environment = static_cast<char**>(allocate_crt((count + 1) * sizeof(char*)));
    if (!environment) fatal_startup(9);
    auto** output = environment;
    for (auto* entry = environment_block; *entry;) {
        const auto length = std::strlen(entry) + 1;
        if (*entry != '=') {
            auto* copy = static_cast<char*>(allocate_crt(length));
            if (!copy) fatal_startup(9);
            std::memcpy(copy, entry, length);
            *output++ = copy;
        }
        entry += length;
    }
    free_crt(environment_block);
    environment_block = nullptr;
    *output = nullptr;
    environment_ready = true;
}

} // namespace

// 3002C26D. Thread notifications do not allocate or release process state.
BOOL WINAPI crt_dll_lifecycle_3002c26d(HINSTANCE, DWORD reason, void*) {
    if (reason == DLL_PROCESS_ATTACH) {
        os_build = GetVersion();
        if (!init_crt_heap_3002c585(0)) return FALSE;
        os_major = os_build & 0xff;
        os_minor = (os_build >> 8) & 0xff;
        os_build >>= 16;
        os_version = (os_major << 8) + os_minor;
        command_line = GetCommandLineA();
        environment_block = copy_environment();
        initialize_io();
        initialize_arguments();
        initialize_environment();
        initialize_crt_floating_point_3002bfc4();
        initialize_multibyte();
        ++crt_attach_count_3004f1f0;
    } else if (reason == DLL_PROCESS_DETACH) {
        if (crt_attach_count_3004f1f0 <= 0) return FALSE;
        --crt_attach_count_3004f1f0;
        if (!cleanup_started) complete_crt_exit(0, true);
        release_io();
        destroy_crt_heap_3002c5e2();
    }
    return TRUE;
}

} // namespace bink
