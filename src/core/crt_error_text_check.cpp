#include "crt_error_text.h"
#include "crt_old_small_heap.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_error_text() {
    assert(reinterpret_cast<const char*>(&crt_old_small_header_0075db18) ==
        reinterpret_cast<const char*>(crt_error_table_0075da88) + sizeof(crt_error_table_0075da88));
    std::uint32_t hash = 2166136261U;
    for (const auto& record : crt_error_table_0075da88) {
        for (unsigned i = 0; i < 4; ++i) hash = (hash ^ ((record.code >> (8 * i)) & 255U)) * 16777619U;
        for (const auto* byte = reinterpret_cast<const std::uint8_t*>(record.text);; ++byte) {
            hash = (hash ^ *byte) * 16777619U;
            if (*byte == 0) break;
        }
    }
    assert(hash == 0x7d78b641U);
    for (unsigned length = 0; length <= 64; ++length) {
        for (unsigned source_offset = 0; source_offset < 4; ++source_offset) {
            alignas(4) char source[80]{};
            for (unsigned i = 0; i < length; ++i) source[source_offset + i] = static_cast<char>(1 + (i * 37) % 255);
            assert(crt_strlen_006cbb00(source + source_offset) == length);
            for (unsigned destination_offset = 0; destination_offset < 4; ++destination_offset) {
                alignas(4) char output[96];
                char expected[96];
                std::memset(output, 0x5a, sizeof(output));
                std::memcpy(expected, output, sizeof(output));
                std::memcpy(expected + destination_offset, source + source_offset, length + 1);
                assert(crt_strcpy_006d3a20(output + destination_offset, source + source_offset) == output + destination_offset);
                assert(std::memcmp(output, expected, sizeof(output)) == 0);
                std::memset(output, 0x5a, sizeof(output));
                std::memcpy(output + destination_offset, "abc", 4);
                std::memcpy(expected, output, sizeof(output));
                std::memcpy(expected + destination_offset + 3, source + source_offset, length + 1);
                assert(crt_strcat_006d3a30(output + destination_offset, source + source_offset) == output + destination_offset);
                assert(std::memcmp(output, expected, sizeof(output)) == 0);
            }
        }
    }
    const auto saved_error = GetLastError();
    const auto saved_mode = crt_error_mode_00f9f1f8;
    const auto saved_handle = GetStdHandle(STD_ERROR_HANDLE);
    HANDLE reader = nullptr;
    HANDLE writer = nullptr;
    assert(CreatePipe(&reader, &writer, nullptr, 0));
    assert(SetStdHandle(STD_ERROR_HANDLE, writer));
    crt_error_mode_00f9f1f8 = 1;
    for (const auto& record : crt_error_table_0075da88) {
        crt_error_write_006d1063(record.code);
        DWORD available = 0;
        assert(PeekNamedPipe(reader, nullptr, 0, nullptr, &available, nullptr));
        const auto length = crt_strlen_006cbb00(record.text);
        assert(available == length);
        char output[128]{};
        DWORD count = 0;
        assert(ReadFile(reader, output, length, &count, nullptr));
        assert(count == length && std::memcmp(output, record.text, length) == 0);
    }
    crt_error_write_006d1063(0);
    DWORD available = 0;
    assert(PeekNamedPipe(reader, nullptr, 0, nullptr, &available, nullptr) && available == 0);
    assert(SetStdHandle(STD_ERROR_HANDLE, saved_handle));
    assert(CloseHandle(reader) && CloseHandle(writer));
    crt_error_mode_00f9f1f8 = saved_mode;
    SetLastError(saved_error);
}

}
