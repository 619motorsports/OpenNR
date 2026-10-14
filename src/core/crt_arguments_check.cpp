#include "crt_arguments.h"

#include <cassert>
#include <cstring>
#include <initializer_list>
#include <vector>

namespace nr2003::core {

void check_crt_arguments() {
    const auto saved_error = GetLastError();
    const auto saved_line = crt_command_line_00fafcb4;
    const auto saved_name = crt_program_name_00f9f22c;
    const auto saved_vector = crt_argument_vector_00f9f214;
    const auto saved_count = crt_argument_count_00f9f210;
    char saved_buffer[260];
    std::memcpy(saved_buffer, crt_program_buffer_00f9f3c4, sizeof(saved_buffer));
    assert(crt_multibyte_initialized_00fafca8 == 1);
    for (std::uint32_t value = 0; value < 512; ++value) {
        const auto byte = value & 255;
        assert(crt_is_lead_byte_006d753e(value) == ((crt_multibyte_type_00faea40[byte + 1] & 4) != 0));
        for (const auto mask : {0u, 1u, 2u, 4u, 8u, 0xFFFFu}) {
            assert(crt_classify_byte_006d7587(value, mask, 0) == ((default_ctype_0075d258[byte + 1] & mask) != 0));
        }
    }
    const auto parse = [](const char* input, std::initializer_list<const char*> expected) {
        std::int32_t count = 0, bytes = 0;
        crt_parse_arguments_006d08ba(input, nullptr, nullptr, &count, &bytes);
        assert(count == static_cast<std::int32_t>(expected.size() + 1) && bytes > 0);
        std::vector<char*> pointers(count + 1);
        std::vector<char> buffer(bytes + 2, static_cast<char>(0xCD));
        char guard = 0;
        pointers.back() = &guard;
        std::int32_t actual_count = 0, actual_bytes = 0;
        crt_parse_arguments_006d08ba(input, pointers.data(), buffer.data() + 1, &actual_count, &actual_bytes);
        assert(count == actual_count && bytes == actual_bytes);
        assert(pointers[count - 1] == nullptr && pointers.back() == &guard);
        assert(static_cast<unsigned char>(buffer.front()) == 0xCD && static_cast<unsigned char>(buffer.back()) == 0xCD);
        unsigned index = 0;
        for (const auto value : expected) assert(std::strcmp(pointers[index++], value) == 0);
    };
    parse("", {""});
    parse("game a b", {"game", "a", "b"});
    parse("\"game path\" \"two words\" tail", {"game path", "two words", "tail"});
    parse("game \"\" \"a\"\"b\"", {"game", "", "a\"b"});
    parse(R"(game a\"b c)", {"game", "a\"b", "c"});
    parse("game \"unterminated value", {"game", "unterminated value"});
    parse("\targ", {"", "arg"});
    crt_command_line_00fafcb4 = GetCommandLineA();
    crt_initialize_arguments_006d0821();
    char native_buffer[260];
    const auto native_length = GetModuleFileNameA(nullptr, native_buffer, sizeof(native_buffer));
    assert(native_length > 0 && native_length < sizeof(native_buffer));
    assert(std::strcmp(native_buffer, crt_program_buffer_00f9f3c4) == 0);
    assert(crt_program_name_00f9f22c == crt_program_buffer_00f9f3c4);
    assert(crt_argument_count_00f9f210 >= 1 && crt_argument_vector_00f9f214[crt_argument_count_00f9f210] == nullptr);
    crt_free_006c6751(crt_argument_vector_00f9f214);
    crt_command_line_00fafcb4 = saved_line;
    crt_program_name_00f9f22c = saved_name;
    crt_argument_vector_00f9f214 = saved_vector;
    crt_argument_count_00f9f210 = saved_count;
    std::memcpy(crt_program_buffer_00f9f3c4, saved_buffer, sizeof(saved_buffer));
    SetLastError(saved_error);
}

}
