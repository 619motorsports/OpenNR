#include "crt_descriptor_startup.h"
#include "crt_c_initializers.h"
#include "crt_scan.h"
#include "crt_stream_write.h"
#include "crt_stream_open.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_descriptor_native_io() {
    const auto saved_error = GetLastError();
    const auto saved_count = crt_descriptor_count_00faec80;
    CrtDescriptor* saved_blocks[64];
    std::memcpy(saved_blocks, crt_descriptor_blocks_00faeb80, sizeof(saved_blocks));
    for (auto* block : saved_blocks) assert(block == nullptr);
    auto* thread = get_thread_data_006cfaf9();
    assert(thread != nullptr && crt_heap_mode_00faeb6c == 1);
    const auto saved_errno = thread->errno_value;
    const auto saved_dos_errno = thread->dos_errno;
    const auto saved_application_type = crt_application_type_0075cc24;
    auto* saved_lock = crt_lock_table_0075d7b0[18];
    auto* saved_stream_lock = crt_lock_table_0075d7b0[31];
    const DWORD standard_ids[] = {STD_INPUT_HANDLE, STD_OUTPUT_HANDLE, STD_ERROR_HANDLE};
    HANDLE saved_standard[3];
    for (unsigned i = 0; i < 3; ++i) saved_standard[i] = GetStdHandle(standard_ids[i]);

    initialize_crt_descriptors_006d0ba0();
    const auto saved_stream_table = crt_stream_table_00faec94;
    const auto saved_stream_count = crt_stream_count_00fafca0;
    assert(saved_stream_table == nullptr && saved_stream_count == 0);
    std::int32_t saved_standard_descriptors[3];
    for (unsigned i = 0; i < 3; ++i) saved_standard_descriptors[i] = crt_static_streams_0075cc90[i].descriptor;
    crt_initialize_stream_table_006c7bd0();
    assert(crt_stream_count_00fafca0 == 512 && crt_stream_table_00faec94 != nullptr);
    for (unsigned i = 0; i < 512; ++i) {
        assert(crt_stream_table_00faec94[i] == (i < 20 ? &crt_static_streams_0075cc90[i] : nullptr));
    }
    for (unsigned i = 0; i < 3; ++i) {
        const auto handle = crt_descriptor_blocks_00faeb80[0][i].handle;
        assert(crt_static_streams_0075cc90[i].descriptor ==
            (handle == INVALID_HANDLE_VALUE || handle == nullptr ? -1 : saved_standard_descriptors[i]));
        crt_static_streams_0075cc90[i].descriptor = saved_standard_descriptors[i];
    }
    assert(crt_descriptor_count_00faec80 >= 32 && crt_descriptor_count_00faec80 <= 2048);
    wchar_t directory[MAX_PATH];
    wchar_t path[MAX_PATH];
    const auto directory_length = GetTempPathW(MAX_PATH, directory);
    assert(directory_length != 0 && directory_length < MAX_PATH);
    assert(GetTempFileNameW(directory, L"nrd", 0, path) != 0);
    const auto file = CreateFileW(path, GENERIC_READ | GENERIC_WRITE | DELETE, 0, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr);
    assert(file != INVALID_HANDLE_VALUE && GetFileType(file) == FILE_TYPE_DISK);
    const auto descriptor = adopt_crt_descriptor_handle_006d7c81(file, 0);
    assert(descriptor >= 3 && static_cast<std::uint32_t>(descriptor) < crt_descriptor_count_00faec80);
    assert(crt_descriptor_handle_006d7c3f(descriptor) == file);
    auto& record = crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31];
    assert(record.flags == 1 && record.lock_initialized == 1 && record.lock.RecursionCount == 0);
    const std::uint8_t payload[] = {0, 0x1A, '\n', '\r', 0xFF};
    assert(crt_write_descriptor_006d3dac(descriptor, payload, 0) == 0);
    assert(crt_write_descriptor_006d3dac(descriptor, payload, sizeof(payload)) == sizeof(payload));
    assert(crt_commit_descriptor_006d7641(descriptor) == 0);
    crt_lock_descriptor_006d7d28(descriptor);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) == 0);
    crt_unlock_descriptor_006d7d87(descriptor);
    std::uint8_t received[sizeof(payload)]{};
    assert(crt_read_descriptor_006d44bc(descriptor, received, sizeof(received)) == sizeof(payload));
    assert(std::memcmp(received, payload, sizeof(payload)) == 0);
    assert(crt_read_descriptor_006d44bc(descriptor, received, 0) == 0);
    assert(crt_read_descriptor_006d44bc(descriptor, received, 1) == 0);
    assert(record.lock.RecursionCount == 0);

    char translated_input[2050];
    std::memset(translated_input, 'x', sizeof(translated_input));
    translated_input[1023] = translated_input[1024] = '\n';
    record.flags = 0x81;
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) == 0);
    assert(crt_write_descriptor_006d3dac(descriptor, translated_input, sizeof(translated_input)) == sizeof(translated_input));
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) == 0);
    char translated_output[2052];
    DWORD translated_count;
    assert(ReadFile(file, translated_output, sizeof(translated_output), &translated_count, nullptr));
    assert(translated_count == sizeof(translated_output));
    for (unsigned i = 0; i < sizeof(translated_output); ++i) {
        const char expected = i == 1023 || i == 1025 ? '\r' : i == 1024 || i == 1026 ? '\n' : 'x';
        assert(translated_output[i] == expected);
    }
    record.flags = 0xa1;
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) == 0);
    assert(crt_write_descriptor_006d3dac(descriptor, "z\n", 2) == 2);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 2052, FILE_BEGIN) == 2052);
    char tail[4] = {0x55, 0x55, 0x55, 0x55};
    assert(ReadFile(file, tail, 3, &translated_count, nullptr) && translated_count == 3);
    assert(tail[0] == 'z' && tail[1] == '\r' && tail[2] == '\n' && tail[3] == 0x55);
    assert(record.lock.RecursionCount == 0);
    HANDLE readonly_handle;
    assert(DuplicateHandle(GetCurrentProcess(), file, GetCurrentProcess(), &readonly_handle, GENERIC_READ, FALSE, 0));
    const auto readonly_descriptor = adopt_crt_descriptor_handle_006d7c81(readonly_handle, 0);
    assert(readonly_descriptor >= 3);
    assert(crt_write_descriptor_006d3dac(readonly_descriptor, "!", 1) == -1);
    assert(thread->errno_value == 9 && thread->dos_errno == ERROR_ACCESS_DENIED);
    record.flags = 1;
    std::uint8_t flush_buffer[] = {'f', '\n', 0x55};
    CrtStream output{};
    output.buffer = flush_buffer;
    output.current = flush_buffer + 2;
    output.remaining = 19;
    output.flags = 0x4182;
    output.descriptor = descriptor;
    assert(crt_flush_stream_006d2f1c(&output) == 0);
    assert(output.flags == 0x4180 && output.remaining == 0 && output.current == flush_buffer);
    assert(output.buffer == flush_buffer && output.descriptor == descriptor && flush_buffer[2] == 0x55);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 2055, FILE_BEGIN) == 2055);
    assert(ReadFile(file, tail, 2, &translated_count, nullptr) && translated_count == 2);
    assert(tail[0] == 'f' && tail[1] == '\n');
    output.flags = 0x101;
    output.current = flush_buffer + 2;
    output.remaining = 7;
    assert(crt_flush_buffer_006d2f4a(&output) == 0);
    assert(output.flags == 0x101 && output.remaining == 0 && output.current == flush_buffer);
    output.flags = 0x4182;
    output.descriptor = readonly_descriptor;
    output.current = flush_buffer + 2;
    output.remaining = 11;
    assert(crt_flush_stream_006d2f1c(&output) == -1);
    assert(output.flags == 0x41a2 && output.remaining == 0 && output.current == flush_buffer);
    assert(thread->errno_value == 9 && thread->dos_errno == ERROR_ACCESS_DENIED);
    output.flags = 0x4000;
    output.descriptor = -1;
    thread->dos_errno = 123;
    assert(crt_flush_stream_006d2f1c(&output) == -1);
    assert(thread->errno_value == 9 && thread->dos_errno == 123);
    output.flags = 0x102;
    output.descriptor = readonly_descriptor;
    const std::uint32_t readonly_capacity = 4;
    std::memcpy(output.unknown_14 + 4, &readonly_capacity, sizeof(readonly_capacity));
    assert(crt_write_stream_locked_006c8b8f("FAIL", 2, 2, &output) == 0);
    assert(output.flags == 0x122 && output.current == flush_buffer && output.remaining == 0);
    assert(thread->errno_value == 9 && thread->dos_errno == ERROR_ACCESS_DENIED);
    assert(crt_close_descriptor_006d42d5(readonly_descriptor) == 0);
    assert(crt_write_descriptor_006d3dac(-1, nullptr, 0) == -1);
    assert(thread->errno_value == 9 && thread->dos_errno == 0);
    record.flags = 1;

    auto& buffered_output = crt_static_streams_0075cc90[3];
    std::uint8_t saved_output[sizeof(buffered_output)];
    std::memcpy(saved_output, &buffered_output, sizeof(buffered_output));
    std::uint8_t write_buffer[8];
    buffered_output.current = buffered_output.buffer = write_buffer;
    buffered_output.remaining = sizeof(write_buffer);
    buffered_output.flags = 0x102;
    buffered_output.descriptor = descriptor;
    const std::uint32_t write_capacity = sizeof(write_buffer);
    std::memcpy(buffered_output.unknown_14 + 4, &write_capacity, sizeof(write_capacity));
    assert(crt_write_stream_locked_006c8b8f(nullptr, 0x80000000, 2, nullptr) == 0);
    assert(crt_write_stream_006c8b60(nullptr, 0, 9, &buffered_output) == 0);
    assert(buffered_output.current == write_buffer && buffered_output.remaining == 8);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) == 0);
    assert(crt_write_stream_006c8b60("ABCDEF", 3, 2, &buffered_output) == 2);
    assert(std::memcmp(write_buffer, "ABCDEF", 6) == 0 && buffered_output.remaining == 2);
    assert(crt_write_stream_006c8b60("GH", 1, 2, &buffered_output) == 2);
    const std::uint8_t next_bytes[] = {0x80, 'Q', 'R', 'S'};
    assert(crt_write_stream_006c8b60(next_bytes, 2, 2, &buffered_output) == 2);
    assert(buffered_output.remaining == 4 && buffered_output.current == write_buffer + 4);
    assert(std::memcmp(write_buffer, next_bytes, sizeof(next_bytes)) == 0);
    assert(crt_flush_stream_006d2f1c(&buffered_output) == 0);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) == 0);
    std::uint8_t stream_bytes[12];
    assert(ReadFile(file, stream_bytes, sizeof(stream_bytes), &translated_count, nullptr));
    assert(translated_count == sizeof(stream_bytes) && std::memcmp(stream_bytes, "ABCDEFGH", 8) == 0);
    assert(std::memcmp(stream_bytes + 8, next_bytes, sizeof(next_bytes)) == 0);
    buffered_output.remaining = 8;
    assert(crt_write_stream_006c8b60("IJ", 2, 0x80000001, &buffered_output) == 0x80000001);
    assert(buffered_output.remaining == 6 && write_buffer[0] == 'I' && write_buffer[1] == 'J');
    buffered_output.current = write_buffer;
    buffered_output.remaining = 0;
    const std::uint32_t zero_capacity = 0;
    std::memcpy(buffered_output.unknown_14 + 4, &zero_capacity, sizeof(zero_capacity));
    assert(crt_write_stream_006c8b60("UVWXYZ", 3, 2, &buffered_output) == 2);
    assert(buffered_output.current == write_buffer && buffered_output.remaining == 0 && buffered_output.flags == 0x102);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 12, FILE_BEGIN) == 12);
    assert(ReadFile(file, stream_bytes, 6, &translated_count, nullptr) && translated_count == 6);
    assert(std::memcmp(stream_bytes, "UVWXYZ", 6) == 0);
    assert(crt_lock_table_0075d7b0[31]->RecursionCount == 0);
    std::memcpy(&buffered_output, saved_output, sizeof(buffered_output));

    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) == 0);
    const char text_payload[] = {'4', '2', '\r', '\n', 'c', 'a', 't', 0x1a, 'x'};
    assert(crt_write_descriptor_006d3dac(descriptor, text_payload, sizeof(text_payload)) == sizeof(text_payload));
    assert(SetEndOfFile(file));
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) == 0);
    record.flags = 0x81;
    std::uint8_t scan_buffer[3];
    CrtStream input{};
    input.current = input.buffer = scan_buffer;
    input.flags = 0x101;
    input.descriptor = descriptor;
    const std::uint32_t scan_capacity = sizeof(scan_buffer);
    std::memcpy(input.unknown_14 + 4, &scan_capacity, sizeof(scan_capacity));
    const auto saved_ctype = ctype_table_0075d250;
    ctype_table_0075d250 = default_ctype_0075d258 + 1;
    std::int32_t value = -1, consumed = -1;
    char word[5] = {0x55, 0x55, 0x55, 0x55, 0x55};
    void* arguments[] = {&value, word, &consumed};
    assert(crt_scan_stream_006cb04b(&input, "%d %3s%n", arguments) == 2);
    assert(value == 42 && std::strcmp(word, "cat") == 0 && word[4] == 0x55 && consumed == 6);
    assert(crt_scan_get_006cbaa7(&input) == UINT32_MAX);
    assert((input.flags & 0x10) != 0 && input.remaining == 0 && (record.flags & 2) != 0);
    assert(record.lock.RecursionCount == 0);
    ctype_table_0075d250 = saved_ctype;
    assert(crt_close_descriptor_006d42d5(descriptor) == 0);
    assert(record.handle == INVALID_HANDLE_VALUE && record.flags == 0 && record.lock.RecursionCount == 0);
    assert(GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND);
    HANDLE pipe_input, pipe_output;
    assert(CreatePipe(&pipe_input, &pipe_output, nullptr, 0));
    const char pipe_payload[] = {'A', '\r', 'B', '\r', '\n', 'C'};
    DWORD sent;
    assert(WriteFile(pipe_output, pipe_payload, sizeof(pipe_payload), &sent, nullptr) && sent == sizeof(pipe_payload));
    assert(CloseHandle(pipe_output));
    const auto pipe_descriptor = adopt_crt_descriptor_handle_006d7c81(pipe_input, 0x4008);
    assert(pipe_descriptor >= 3);
    auto& pipe_record = crt_descriptor_blocks_00faeb80[pipe_descriptor >> 5][pipe_descriptor & 31];
    assert(pipe_record.flags == 0xa9);
    assert(crt_read_descriptor_006d44bc(pipe_descriptor, received, 2) == 2);
    assert(received[0] == 'A' && received[1] == '\r' && pipe_record.unknown_05[0] == 'B');
    assert(crt_read_descriptor_006d44bc(pipe_descriptor, received, 2) == 2);
    assert(received[0] == 'B' && received[1] == '\n' && pipe_record.unknown_05[0] == '\n');
    assert(crt_read_descriptor_006d44bc(pipe_descriptor, received, 2) == 1 && received[0] == 'C');
    assert(crt_read_descriptor_006d44bc(pipe_descriptor, received, 2) == 0);
    assert(pipe_record.lock.RecursionCount == 0 && crt_close_descriptor_006d42d5(pipe_descriptor) == 0);
    assert(adopt_crt_descriptor_handle_006d7c81(INVALID_HANDLE_VALUE, 0) == -1);
    assert(thread->errno_value == 9 && thread->dos_errno == ERROR_INVALID_HANDLE);
    check_crt_stream_native_open();
    crt_free_006c6751(crt_stream_table_00faec94);
    crt_stream_table_00faec94 = saved_stream_table;
    crt_stream_count_00fafca0 = saved_stream_count;
    delete_crt_descriptors_006d0d5c();
    for (auto* block : crt_descriptor_blocks_00faeb80) assert(block == nullptr);
    assert(crt_descriptor_count_00faec80 >= 32);
    if (crt_lock_table_0075d7b0[18] != saved_lock) {
        assert(crt_lock_table_0075d7b0[18]->RecursionCount == 0);
        DeleteCriticalSection(crt_lock_table_0075d7b0[18]);
        crt_free_006c6751(crt_lock_table_0075d7b0[18]);
        crt_lock_table_0075d7b0[18] = saved_lock;
    }
    if (crt_lock_table_0075d7b0[31] != saved_stream_lock) {
        assert(crt_lock_table_0075d7b0[31]->RecursionCount == 0);
        DeleteCriticalSection(crt_lock_table_0075d7b0[31]);
        crt_free_006c6751(crt_lock_table_0075d7b0[31]);
        crt_lock_table_0075d7b0[31] = saved_stream_lock;
    }
    for (unsigned i = 0; i < 3; ++i) {
        if (GetStdHandle(standard_ids[i]) != saved_standard[i]) assert(SetStdHandle(standard_ids[i], saved_standard[i]));
    }
    std::memcpy(crt_descriptor_blocks_00faeb80, saved_blocks, sizeof(saved_blocks));
    crt_descriptor_count_00faec80 = saved_count;
    thread->errno_value = saved_errno;
    thread->dos_errno = saved_dos_errno;
    crt_application_type_0075cc24 = saved_application_type;
    SetLastError(saved_error);
}

}
