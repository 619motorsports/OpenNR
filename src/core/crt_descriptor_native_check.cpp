#include "crt_descriptor_startup.h"
#include "crt_c_initializers.h"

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
    crt_free_006c6751(crt_stream_table_00faec94);
    crt_stream_table_00faec94 = saved_stream_table;
    crt_stream_count_00fafca0 = saved_stream_count;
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
    DWORD received_count = 0;
    assert(ReadFile(file, received, sizeof(received), &received_count, nullptr));
    assert(received_count == sizeof(payload) && std::memcmp(received, payload, sizeof(payload)) == 0);
    assert(crt_close_descriptor_006d42d5(descriptor) == 0);
    assert(record.handle == INVALID_HANDLE_VALUE && record.flags == 0 && record.lock.RecursionCount == 0);
    assert(GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND);
    delete_crt_descriptors_006d0d5c();
    for (auto* block : crt_descriptor_blocks_00faeb80) assert(block == nullptr);
    assert(crt_descriptor_count_00faec80 >= 32);
    if (crt_lock_table_0075d7b0[18] != saved_lock) {
        assert(crt_lock_table_0075d7b0[18]->RecursionCount == 0);
        DeleteCriticalSection(crt_lock_table_0075d7b0[18]);
        crt_free_006c6751(crt_lock_table_0075d7b0[18]);
        crt_lock_table_0075d7b0[18] = saved_lock;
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
