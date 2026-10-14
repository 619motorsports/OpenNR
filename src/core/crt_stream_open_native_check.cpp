#include "crt_stream_open.h"
#include "crt_stream_write.h"
#include "crt_formatted_output.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_stream_native_open() {
    const auto saved_error = GetLastError();
    auto* const thread = get_thread_data_006cfaf9();
    const auto saved_errno = thread->errno_value;
    const auto saved_dos = thread->dos_errno;
    const auto saved_flags = crt_default_stream_flags_00f9f568;
    const auto saved_mode = crt_default_file_mode_00f9f58c;
    const auto saved_mask = crt_file_creation_mask_00f9f1fc;
    const auto saved_requests = crt_stream_buffer_requests_00f9f240;
    CrtStream saved_streams[20];
    std::memcpy(saved_streams, crt_static_streams_0075cc90, sizeof(saved_streams));
    CRITICAL_SECTION* saved_locks[48];
    std::memcpy(saved_locks, crt_lock_table_0075d7b0, sizeof(saved_locks));
    assert(crt_stream_count_00fafca0 == 512);
    for (unsigned i = 20; i < 512; ++i) assert(crt_stream_table_00faec94[i] == nullptr);
    char directory[MAX_PATH], path[MAX_PATH];
    const auto directory_length = GetTempPathA(MAX_PATH, directory);
    assert(directory_length && directory_length < MAX_PATH);
    assert(GetTempFileNameA(directory, "nro", 0, path));
    crt_default_stream_flags_00f9f568 = 0;
    crt_default_file_mode_00f9f58c = 0;
    crt_file_creation_mask_00f9f1fc = 0;
    CrtStream* opened[18];
    for (unsigned i = 0; i < 18; ++i) {
        opened[i] = crt_open_stream_006c8b4d(path, "rb");
        assert(opened[i] != nullptr);
        assert(opened[i] == (i < 17 ? &crt_static_streams_0075cc90[i + 3] : crt_stream_table_00faec94[20]));
        assert(opened[i]->flags == 1 && opened[i]->descriptor >= 3);
    }
    for (auto* stream : opened) assert(crt_close_stream_006c8c99(stream) == 0);

    auto* stream = crt_open_stream_006c8b4d(path, "w+b?D");
    assert(stream && stream->flags == 0x80);
    const char text_tail[] = {'X', 'Y', 0x1a};
    assert(crt_write_stream_006c8b60(text_tail, 1, 3, stream) == 3);
    assert(crt_close_stream_006c8c99(stream) == 0);
    assert(GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES);
    stream = crt_open_stream_006c8b4d(path, "r+t");
    assert(stream);
    auto handle = crt_descriptor_handle_006d7c3f(stream->descriptor);
    assert(GetFileSize(handle, nullptr) == 2);
    char bytes[4098];
    DWORD received;
    assert(ReadFile(handle, bytes, 2, &received, nullptr) && received == 2);
    assert(bytes[0] == 'X' && bytes[1] == 'Y');
    assert(crt_close_stream_006c8c99(stream) == 0);

    crt_default_stream_flags_00f9f568 = 0x4000;
    crt_default_file_mode_00f9f58c = 0x4000;
    stream = crt_open_stream_006c8b4d(path, "w+bnTD");
    assert(stream && stream->flags == 0x80);
    const auto descriptor = stream->descriptor;
    auto& record = crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31];
    assert(record.flags == 1);
    handle = crt_descriptor_handle_006d7c3f(descriptor);
    const char binary[] = {'A', '\n', 'B'};
    assert(crt_write_stream_006c8b60(binary, 1, 3, stream) == 3);
    assert(crt_flush_stream_006d2f1c(stream) == 0);
    crt_lock_descriptor_006d7d28(descriptor);
    assert(crt_change_descriptor_length_locked_006d90b4(descriptor, 4101) == 0);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_CURRENT) == 3);
    assert(GetFileSize(handle, nullptr) == 4101);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_BEGIN) == 0);
    assert(ReadFile(handle, bytes, 3, &received, nullptr) && received == 3);
    assert(std::memcmp(bytes, binary, 3) == 0);
    assert(ReadFile(handle, bytes, sizeof(bytes), &received, nullptr) && received == sizeof(bytes));
    for (char byte : bytes) assert(byte == 0);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 1, FILE_BEGIN) == 1);
    assert(crt_change_descriptor_length_locked_006d90b4(descriptor, 2) == 0);
    assert(GetFileSize(handle, nullptr) == 2);
    assert(crt_seek_descriptor_locked_006d475f(descriptor, 0, FILE_CURRENT) == 1);
    thread->dos_errno = 123;
    assert(crt_set_descriptor_mode_locked_006d9bed(descriptor, 7) == -1);
    assert(thread->errno_value == 22 && thread->dos_errno == 123 && record.flags == 1);
    crt_unlock_descriptor_006d7d87(descriptor);
    assert(crt_close_stream_006c8c99(stream) == 0);
    assert(GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND);
    thread->errno_value = 123;
    assert(crt_open_stream_006c8b4d(path, "x") == nullptr && thread->errno_value == 123);
    assert(crt_open_descriptor_006d7752(path, 0x8000, 99, 0x1a4) == -1);
    assert(thread->errno_value == 22 && thread->dos_errno == 0);

    for (unsigned i = 20; i < 512; ++i) {
        auto* const allocated = crt_stream_table_00faec94[i];
        if (!allocated) continue;
        assert(allocated->flags == 0);
        auto* const lock = reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(allocated) + 0x20);
        assert(lock->RecursionCount == 0);
        DeleteCriticalSection(lock);
        crt_free_006c6751(allocated);
        crt_stream_table_00faec94[i] = nullptr;
    }
    for (unsigned i = 0; i < 48; ++i) {
        auto* const lock = crt_lock_table_0075d7b0[i];
        if (lock == saved_locks[i]) continue;
        assert(lock && lock->RecursionCount == 0);
        DeleteCriticalSection(lock);
        crt_free_006c6751(lock);
        crt_lock_table_0075d7b0[i] = saved_locks[i];
    }
    std::memcpy(crt_static_streams_0075cc90, saved_streams, sizeof(saved_streams));
    crt_default_stream_flags_00f9f568 = saved_flags;
    crt_default_file_mode_00f9f58c = saved_mode;
    crt_file_creation_mask_00f9f1fc = saved_mask;
    crt_stream_buffer_requests_00f9f240 = saved_requests;
    thread->errno_value = saved_errno;
    thread->dos_errno = saved_dos;
    SetLastError(saved_error);
}

}
