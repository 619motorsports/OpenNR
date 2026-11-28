#include <windows.h>

#include <cstdint>
#include <cstring>

namespace nr::graphics {
using ArgWord = std::uint32_t;

extern "C" void* __cdecl rendserv_crt_allocate_1002a7cf(ArgWord);
extern "C" void __cdecl rendserv_crt_free_100307e5(void*);
extern "C" void __cdecl rendserv_crt_fatal_10029ee0(std::int32_t);
extern "C" void __cdecl rendserv_crt_lock_1002c5d7(std::int32_t);
extern "C" void __cdecl rendserv_crt_unlock_1002c638(std::int32_t);

const char* rendserv_command_line_10057904;
char* rendserv_environment_block_10042e38;
ArgWord rendserv_argc_10042e00;
char** rendserv_argv_10042e04;
char** rendserv_environ_10042e0c;
const char* rendserv_program_path_10042e1c;
ArgWord rendserv_environment_ready_10058924;

namespace {

char program_path_10042eb0[MAX_PATH];
ArgWord localeReady_10058928;
bool leadByte_100576c1[256];
int environmentEncoding_10042fb4;

void markLeadBytes(const BYTE* ranges) {
    while (ranges[0] && ranges[1]) {
        for (unsigned value = ranges[0]; value <= ranges[1]; ++value) leadByte_100576c1[value] = true;
        ranges += 2;
    }
}

bool space(char value) { return value == ' ' || value == '\t'; }

struct ArgumentWriter {
    char** arguments;
    char* output;
    ArgWord count = 0;
    ArgWord bytes = 0;

    void start() {
        if (arguments) arguments[count] = output;
        ++count;
    }

    void write(char value) {
        if (output) *output++ = value;
        ++bytes;
    }

    void character(const char*& cursor) {
        const auto first = static_cast<unsigned char>(*cursor++);
        write(static_cast<char>(first));
        if (leadByte_100576c1[first] && *cursor) write(*cursor++);
    }
};

template<class Char>
ArgWord environmentChars(const Char* block) {
    auto* end = block;
    while (*end) {
        while (*end++) {}
    }
    return static_cast<ArgWord>(end - block) + 1;
}

} // namespace

extern "C" void __cdecl rendserv_crt_initialize_acp_10031a8d() {
    if (localeReady_10058928) return;
    rendserv_crt_lock_1002c5d7(25);
    constexpr BYTE lead932[]{0x81, 0x9f, 0xe0, 0xfc, 0, 0};
    constexpr BYTE lead936_950[]{0x81, 0xfe, 0, 0};
    constexpr BYTE lead1361[]{0x81, 0xd3, 0xd8, 0xde, 0xe0, 0xf9, 0, 0};
    const UINT page = GetACP();
    switch (page) { // 0x10041470, flag 4 ranges
        case 932: markLeadBytes(lead932); break;
        case 936: case 949: case 950: markLeadBytes(lead936_950); break;
        case 1361: markLeadBytes(lead1361); break;
        default:
            CPINFO info;
            if (page && GetCPInfo(page, &info) && info.MaxCharSize > 1) markLeadBytes(info.LeadByte);
            break;
    }
    rendserv_crt_unlock_1002c638(25);
    localeReady_10058928 = true;
}

extern "C" void __cdecl rendserv_parse_command_line_1002dee9(
    const char* cursor, char** argv, char* bytes, ArgWord* count, ArgWord* size) {
    ArgumentWriter out{argv, bytes};
    out.start();
    if (*cursor == '"') {
        ++cursor;
        while (*cursor && *cursor != '"') {
            if (bytes) out.character(cursor);
            else {
                // The count pass also visits the trail byte.
                out.bytes += leadByte_100576c1[static_cast<unsigned char>(*cursor)] ? 2 : 1;
                ++cursor;
            }
        }
        if (*cursor == '"') ++cursor;
    } else {
        while (*cursor && !space(*cursor)) out.character(cursor);
    }
    out.write('\0');

    while (*cursor) {
        while (space(*cursor)) ++cursor;
        if (!*cursor) break;
        out.start();
        bool quoted = false;
        for (;;) {
            ArgWord slashes = 0;
            while (*cursor == '\\') {
                ++slashes;
                ++cursor;
            }
            bool copy = true;
            if (*cursor == '"') {
                if (!(slashes & 1)) {
                    if (quoted && cursor[1] == '"') ++cursor;
                    else copy = false;
                    quoted = !quoted;
                }
                slashes /= 2;
            }
            while (slashes--) out.write('\\');
            if (!*cursor || (!quoted && space(*cursor))) break;
            if (copy) out.character(cursor);
            else ++cursor;
        }
        out.write('\0');
    }
    if (argv) argv[out.count] = nullptr;
    *count = out.count + 1;
    *size = out.bytes;
}

extern "C" void __cdecl rendserv_crt_make_argv_1002de50() {
    rendserv_crt_initialize_acp_10031a8d();
    GetModuleFileNameA(nullptr, program_path_10042eb0, sizeof program_path_10042eb0);
    program_path_10042eb0[MAX_PATH - 1] = '\0';
    rendserv_program_path_10042e1c = program_path_10042eb0;
    const auto* source = rendserv_command_line_10057904;
    if (!source || !*source) source = program_path_10042eb0;
    ArgWord slots, bytes;
    rendserv_parse_command_line_1002dee9(source, nullptr, nullptr, &slots, &bytes);
    auto* argv = static_cast<char**>(rendserv_crt_allocate_1002a7cf(slots * sizeof(char*) + bytes));
    if (!argv) rendserv_crt_fatal_10029ee0(8);
    rendserv_parse_command_line_1002dee9(source, argv, reinterpret_cast<char*>(argv + slots), &slots, &bytes);
    rendserv_argv_10042e04 = argv;
    rendserv_argc_10042e00 = slots - 1;
}

extern "C" char* __cdecl rendserv_crt_capture_environment_1002e09d() {
    if (environmentEncoding_10042fb4 != 2) {
        if (auto* wide = GetEnvironmentStringsW()) {
            environmentEncoding_10042fb4 = 1;
            const auto count = static_cast<int>(environmentChars(wide));
            const int size = WideCharToMultiByte(CP_ACP, 0, wide, count, nullptr, 0, nullptr, nullptr);
            auto* block = size ? static_cast<char*>(rendserv_crt_allocate_1002a7cf(size)) : nullptr;
            if (block && !WideCharToMultiByte(CP_ACP, 0, wide, count, block, size, nullptr, nullptr)) {
                rendserv_crt_free_100307e5(block);
                block = nullptr;
            }
            FreeEnvironmentStringsW(wide);
            return block;
        }
        if (environmentEncoding_10042fb4 == 1) return nullptr;
    }
    auto* narrow = GetEnvironmentStringsA();
    if (!narrow) return nullptr;
    environmentEncoding_10042fb4 = 2;
    const ArgWord bytes = environmentChars(narrow);
    auto* block = static_cast<char*>(rendserv_crt_allocate_1002a7cf(bytes));
    if (block) std::memcpy(block, narrow, bytes);
    FreeEnvironmentStringsA(narrow);
    return block;
}

extern "C" void __cdecl rendserv_crt_make_environ_1002dd97() {
    rendserv_crt_initialize_acp_10031a8d();
    if (!rendserv_environment_block_10042e38) rendserv_crt_fatal_10029ee0(9);
    ArgWord count = 0;
    for (auto* variable = rendserv_environment_block_10042e38; *variable; variable += std::strlen(variable) + 1)
        if (*variable != '=') ++count;
    auto* output = static_cast<char**>(rendserv_crt_allocate_1002a7cf((count + 1) * sizeof(char*)));
    rendserv_environ_10042e0c = output;
    if (!output) rendserv_crt_fatal_10029ee0(9);
    for (auto* variable = rendserv_environment_block_10042e38; *variable;) {
        const auto length = std::strlen(variable) + 1;
        if (*variable != '=') {
            auto* copy = static_cast<char*>(rendserv_crt_allocate_1002a7cf(length));
            *output++ = copy;
            if (!copy) rendserv_crt_fatal_10029ee0(9);
            std::memcpy(copy, variable, length);
        }
        variable += length;
    }
    rendserv_crt_free_100307e5(rendserv_environment_block_10042e38);
    rendserv_environment_block_10042e38 = nullptr;
    *output = nullptr;
    rendserv_environment_ready_10058924 = 1;
}

} // namespace nr::graphics
