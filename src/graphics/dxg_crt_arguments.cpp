#include <windows.h>
#include <cstdint>
#include <intrin.h>

namespace nr::graphics {
using Word = std::uint32_t;

void* __cdecl dxg_crt_allocate_10088075(Word);
void __cdecl dxg_crt_free_10087447(void*);
void __cdecl fail_dxg_crt_10086cca(std::int32_t);
std::int32_t __cdecl dxg_crt_set_multibyte_page_1009244b(std::int32_t);

const char* volatile dxg_crt_command_line_100e18cc;
char* volatile dxg_crt_environment_block_100c7d5c;
volatile Word dxg_crt_argc_100c7d24;
char** volatile dxg_crt_argv_100c7d28;
char** volatile dxg_crt_environ_100c7d30;
const char* volatile dxg_crt_program_path_100c7d40;
volatile Word dxg_crt_environment_ready_100e28e4;
volatile Word dxg_crt_multibyte_ready_100e28e8;
volatile std::uint8_t dxg_crt_multibyte_flags_100e1680[257];
volatile Word dxg_crt_environment_encoding_100c7ee4;

namespace {
char program_path_100c7de0[MAX_PATH];

bool space(char ch) { return ch == ' ' || ch == '\t'; }

bool lead_byte(char ch) {
    return (dxg_crt_multibyte_flags_100e1680[static_cast<unsigned char>(ch) + 1] & 4u) != 0;
}

struct ArgumentWriter {
    char** slots;
    char* output;
    Word count = 0;
    Word bytes = 0;

    void start_argument() {
        if (slots) slots[count] = output;
        ++count;
    }

    void write(char ch) {
        if (output) *output++ = ch;
        ++bytes;
    }

    void character(const char*& cursor) {
        const char first = *cursor++;
        write(first);
        if (lead_byte(first)) write(*cursor++);
    }
};

template<class Char>
Word environment_size(const Char* block) {
    auto* current = block;
    while (*current) {
        while (*current++) {}
    }
    return static_cast<Word>(current - block) + 1;
}

// The copy pass reads through the current terminator after allocation.
void copy_environment_entry(char* output, const volatile char* source) {
    char ch;
    do {
        ch = *source++;
        *output++ = ch;
    } while (ch);
}

Word entry_size(const char* field) {
    auto* end = field;
    while (*end++) {}
    return static_cast<Word>(end - field);
}
}

// 10092823. The native code page selector takes the system ACP request (-3).
void __cdecl dxg_crt_initialize_multibyte_10092823() {
    if (dxg_crt_multibyte_ready_100e28e8) return;
    dxg_crt_set_multibyte_page_1009244b(-3);
    dxg_crt_multibyte_ready_100e28e8 = 1;
}

// 1008CA48. The count pass for quoted argv[0] also visits the trail byte.
void __cdecl dxg_crt_parse_arguments_1008ca48(const char* cursor, char** argv, char* storage,
                                            Word* count, Word* size) {
    ArgumentWriter out{argv, storage};
    out.start_argument();
    if (*cursor == '"') {
        ++cursor;
        while (*cursor && *cursor != '"') {
            if (storage) out.character(cursor);
            else out.bytes += lead_byte(*cursor++) ? 2 : 1;
        }
        if (*cursor == '"') ++cursor;
    } else {
        while (*cursor && !space(*cursor)) out.character(cursor);
    }
    out.write('\0');

    while (*cursor) {
        while (space(*cursor)) ++cursor;
        if (!*cursor) break;
        out.start_argument();
        bool quoted = false;
        for (;;) {
            Word slashes = 0;
            while (*cursor == '\\') { ++cursor; ++slashes; }
            bool copy = true;
            if (*cursor == '"') {
                if (!(slashes & 1u)) {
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

// 1008C9AF. The pointer table and strings share one allocation.
void __cdecl dxg_crt_make_argv_1008c9af() {
    if (!dxg_crt_multibyte_ready_100e28e8) dxg_crt_initialize_multibyte_10092823();
    GetModuleFileNameA(nullptr, program_path_100c7de0, sizeof(program_path_100c7de0));
    auto* command = dxg_crt_command_line_100e18cc;
    dxg_crt_program_path_100c7d40 = program_path_100c7de0;
    if (!*command) command = program_path_100c7de0;
    Word slots, bytes;
    dxg_crt_parse_arguments_1008ca48(command, nullptr, nullptr, &slots, &bytes);
    auto* argv = static_cast<char**>(dxg_crt_allocate_10088075(slots * 4u + bytes));
    if (!argv) fail_dxg_crt_10086cca(8);
    dxg_crt_parse_arguments_1008ca48(command, argv, reinterpret_cast<char*>(argv + slots), &slots, &bytes);
    dxg_crt_argv_100c7d28 = argv;
    dxg_crt_argc_100c7d24 = slots - 1;
}

// 1008CBFC. After a successful probe, later calls keep using the same Windows API.
char* __cdecl dxg_crt_capture_environment_1008cbfc() {
    const auto encoding = dxg_crt_environment_encoding_100c7ee4;
    if (encoding == 0 || encoding == 1) {
        if (auto* wide = GetEnvironmentStringsW()) {
            if (!encoding) dxg_crt_environment_encoding_100c7ee4 = 1;
            const auto count = static_cast<int>(environment_size(wide));
            const auto size = WideCharToMultiByte(CP_ACP, 0, wide, count, nullptr, 0, nullptr, nullptr);
            auto* block = size ? static_cast<char*>(dxg_crt_allocate_10088075(size)) : nullptr;
            if (block && !WideCharToMultiByte(CP_ACP, 0, wide, count, block, size, nullptr, nullptr)) {
                dxg_crt_free_10087447(block);
                block = nullptr;
            }
            FreeEnvironmentStringsW(wide);
            return block;
        }
        if (encoding == 1) return nullptr;
    } else if (encoding != 2) return nullptr;

    auto* narrow = GetEnvironmentStringsA();
    if (!narrow) return nullptr;
    if (!encoding) dxg_crt_environment_encoding_100c7ee4 = 2;
    const auto size = environment_size(narrow);
    auto* block = static_cast<char*>(dxg_crt_allocate_10088075(size));
    if (block) __movsb(reinterpret_cast<unsigned char*>(block), reinterpret_cast<const unsigned char*>(narrow), size);
    FreeEnvironmentStringsA(narrow);
    return block;
}

// 1008C8F6. Drive metadata beginning with '=' is not part of environ.
void __cdecl dxg_crt_make_environ_1008c8f6() {
    if (!dxg_crt_multibyte_ready_100e28e8) dxg_crt_initialize_multibyte_10092823();
    Word count = 0;
    for (auto* field = dxg_crt_environment_block_100c7d5c; *field; field += entry_size(field))
        if (*field != '=') ++count;
    auto* output = static_cast<char**>(dxg_crt_allocate_10088075((count + 1) * 4u));
    dxg_crt_environ_100c7d30 = output;
    if (!output) fail_dxg_crt_10086cca(9);
    auto* field = dxg_crt_environment_block_100c7d5c;
    while (*field) {
        const auto length = entry_size(field);
        if (*field != '=') {
            *output = static_cast<char*>(dxg_crt_allocate_10088075(length));
            if (!*output) fail_dxg_crt_10086cca(9);
            copy_environment_entry(*output++, field);
        }
        field += length;
    }
    dxg_crt_free_10087447(dxg_crt_environment_block_100c7d5c);
    dxg_crt_environment_block_100c7d5c = nullptr;
    *output = nullptr;
    dxg_crt_environment_ready_100e28e4 = 1;
}
}
