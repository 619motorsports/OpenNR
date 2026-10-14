#include "crt_heap_resize.h"
#include "crt_heap_startup.h"
#include "crt_integer_parse.h"
#include "crt_termination.h"
#include "crt_descriptor_startup.h"
#include "crt_environment.h"
#include "crt_multibyte.h"
#include "network/context_protected_values.h"
#include "network/socket_pool.h"
#include "network/socket_address.h"
#include "network/crt_thread.h"
#include "physics/track_initialization.h"

#include <cassert>
#include <cstring>
#include <algorithm>
#include <vector>

namespace nr2003::core {

void check_crt_heap_resize() {
    const auto saved_error = GetLastError();
    const auto saved_heap = crt_heap_handle_00faeb68;
    const auto saved_mode = crt_heap_mode_00faeb6c;
    const auto saved_threshold = crt_small_heap_threshold_00faeb64;
    const auto saved_old_threshold = crt_old_small_heap_threshold_0075fb3c;
    const auto saved_capacity = crt_small_capacity_00faeb48;
    const auto saved_group = crt_small_deferred_group_00faeb4c;
    const auto saved_cursor = crt_small_cursor_00faeb50;
    const auto saved_deferred = crt_small_deferred_00faeb58;
    const auto saved_count = crt_small_count_00faeb5c;
    const auto saved_headers = crt_small_headers_00faeb60;
    const auto saved_old_header = crt_old_small_header_0075db18;
    const auto saved_old_cursor = crt_old_small_cursor_0075fb38;
    const auto saved_old_empty = crt_old_small_empty_pages_00f9f4d0;
    const auto saved_tls = crt_tls_index_0075d74c;
    unsigned char saved_locks[sizeof(crt_static_locks_00f9f340)];
    std::memcpy(saved_locks, crt_static_locks_00f9f340, sizeof(saved_locks));
    const auto size_address = reinterpret_cast<std::uintptr_t>(crt_heap_size_006cc3be);
    const auto resize_address = reinterpret_cast<std::uintptr_t>(crt_reallocate_006cc08f);
    assert(reinterpret_cast<std::uintptr_t>(crt_size_scopes_006ffdf8[0].handler) == size_address + 0x67);
    assert(reinterpret_cast<std::uintptr_t>(crt_size_scopes_006ffdf8[1].handler) == size_address + 0xe2);
    assert(reinterpret_cast<std::uintptr_t>(crt_resize_scopes_006ffde0[0].handler) == resize_address + 0x183);
    assert(reinterpret_cast<std::uintptr_t>(crt_resize_scopes_006ffde0[1].handler) == resize_address + 0x2d3);
    OSVERSIONINFOA version{};
    version.dwOSVersionInfoSize = sizeof(version);
    assert(GetVersionExA(&version) && version.dwPlatformId == 2 && version.dwMajorVersion >= 5);
    assert(crt_initialize_heap_006d0f25(1) == 1 && crt_heap_mode_00faeb6c == 1);
    assert(initialize_thread_tls_006cfa74() == 1);
    auto* thread = get_thread_data_006cfaf9();
    assert(thread && thread->thread_id == GetCurrentThreadId());
    nr2003::network::check_socket_address_dependencies();
    nr::physics::check_track_x87_runtime();
    check_crt_environment_capture();
    check_crt_multibyte();
    nr2003::network::check_context_protected_values();
    nr2003::network::check_socket_pool();
    check_crt_descriptor_native_io();
    const auto saved_exit_functions = exit_functions_00fafcb0;
    const auto saved_exit_next = exit_next_00fafcac;
    initialize_exit_array_006c4f52();
    assert(exit_functions_00fafcb0 && exit_next_00fafcac == exit_functions_00fafcb0);
    assert(*exit_functions_00fafcb0 == nullptr);
    const auto initial_exit_capacity = crt_heap_size_006cc3be(exit_functions_00fafcb0);
    const ExitFunction exit_entries[] = {crt_stream_cleanup_006c7c78, crt_handle_cleanup_006dad79};
    for (unsigned i = 0; i < 130; ++i) {
        assert(register_exit_006c4f40(exit_entries[i % 2]) == 0);
        assert(exit_next_00fafcac == exit_functions_00fafcb0 + i + 1);
        for (unsigned j = 0; j <= i; ++j) assert(exit_functions_00fafcb0[j] == exit_entries[j % 2]);
    }
    assert(register_exit_006c4f40(nullptr) == -1);
    assert(exit_next_00fafcac == exit_functions_00fafcb0 + 131 && exit_functions_00fafcb0[130] == nullptr);
    assert(crt_heap_size_006cc3be(exit_functions_00fafcb0) > initial_exit_capacity);
    crt_free_006c6751(exit_functions_00fafcb0);
    exit_functions_00fafcb0 = saved_exit_functions;
    exit_next_00fafcac = saved_exit_next;
    struct ParseCase { const char* text; std::int32_t base; bool unsigned_result; std::uint32_t value; unsigned end; bool overflow; };
    const ParseCase cases[] = {
        {" \t-42xyz", 10, false, 0xffffffd6, 5, false},
        {"0x7fffffff!", 0, false, 0x7fffffff, 10, false},
        {"2147483648?", 10, false, 0x7fffffff, 10, true},
        {"-2147483649", 10, false, 0x80000000, 11, true},
        {"-2147483648", 10, false, 0x80000000, 11, false},
        {"4294967295", 10, true, 0xffffffff, 10, false},
        {"4294967296z", 10, true, 0xffffffff, 10, true},
        {"-1", 10, true, 0xffffffff, 2, false},
        {"0x", 0, false, 0, 0, false},
        {"", 10, false, 0, 0, false},
        {" +", 10, false, 0, 0, false},
        {"077z", 0, false, 63, 3, false},
        {"010", 10, false, 10, 3, false},
        {"z", 36, false, 35, 1, false},
        {"1", 1, false, 0, 0, false},
        {"123", -1, false, 0, 0, false},
        {"123", 37, false, 0, 0, false},
        {"0b11", 0, false, 0, 1, false},
        {"abC!", 16, false, 0xabc, 3, false}
    };
    for (const auto& input : cases) {
        char* end = nullptr;
        thread->errno_value = 123;
        const auto value = input.unsigned_result ? crt_strtoul_006c7247(input.text, &end, input.base) :
            static_cast<std::uint32_t>(crt_strtol_006c702b(input.text, &end, input.base));
        assert(value == input.value && end == input.text + input.end);
        assert(thread->errno_value == (input.overflow ? 34 : 123));
    }
    const int modes[] = {1, 3, 2};
    std::uint32_t frame_before = 0;
    std::uint32_t frame_after = 0;
    __asm {
        mov eax, dword ptr fs:[0]
        mov frame_before, eax
    }
    for (const auto mode : modes) {
        if (mode == 3) {
            assert(crt_set_small_heap_threshold_006d1206(0x3f8) == 1);
            assert(crt_heap_mode_00faeb6c == 3);
        } else if (mode == 2) {
            assert(create_old_small_region_006d2222() == &crt_old_small_header_0075db18);
            crt_heap_mode_00faeb6c = 2;
        }
        auto* memory = static_cast<std::uint8_t*>(crt_reallocate_006cc08f(nullptr, 96));
        assert(memory && crt_heap_size_006cc3be(memory) >= 96);
        std::memset(memory, 0x3b, 96);
        memory = static_cast<std::uint8_t*>(crt_reallocate_006cc08f(memory, 64));
        assert(memory && crt_heap_size_006cc3be(memory) >= 64);
        for (unsigned i = 0; i < 64; ++i) assert(memory[i] == 0x3b);
        memory = static_cast<std::uint8_t*>(crt_reallocate_006cc08f(memory, 96));
        assert(memory && crt_heap_size_006cc3be(memory) >= 96);
        for (unsigned i = 0; i < 64; ++i) assert(memory[i] == 0x3b);
        memory = static_cast<std::uint8_t*>(crt_reallocate_006cc08f(memory, 2048));
        assert(memory && crt_heap_size_006cc3be(memory) >= 2048);
        for (unsigned i = 0; i < 64; ++i) assert(memory[i] == 0x3b);
        assert(crt_new_handler_mode_00f9f4d4 == 0);
        assert(crt_reallocate_006cc08f(memory, 0xffffffff) == nullptr);
        assert(crt_heap_size_006cc3be(memory) >= 2048 && memory[0] == 0x3b);
        assert(crt_reallocate_006cc08f(memory, 0) == nullptr);
    }
    __asm {
        mov eax, dword ptr fs:[0]
        mov frame_after, eax
    }
    assert(frame_after == frame_before);
    release_old_small_region_006d2366(&crt_old_small_header_0075db18);
    for (unsigned i = 0; i < crt_small_count_00faeb5c; ++i) {
        assert(VirtualFree(crt_small_headers_00faeb60[i].reservation, 0, MEM_RELEASE));
        assert(HeapFree(crt_heap_handle_00faeb68, 0, crt_small_headers_00faeb60[i].region));
    }
    assert(HeapFree(crt_heap_handle_00faeb68, 0, crt_small_headers_00faeb60));
    crt_heap_mode_00faeb6c = 1;
    free_thread_data_006cfb60(thread);
    assert(TlsFree(crt_tls_index_0075d74c));
    const unsigned lock_indices[] = {1, 17, 9, 13};
    for (const auto index : lock_indices) {
        assert(crt_lock_table_0075d7b0[index]->RecursionCount == 0);
        DeleteCriticalSection(crt_lock_table_0075d7b0[index]);
    }
    std::memcpy(crt_static_locks_00f9f340, saved_locks, sizeof(saved_locks));
    const auto heap_is_listed = [](HANDLE heap) {
        const auto count = GetProcessHeaps(0, nullptr);
        assert(count != 0);
        std::vector<HANDLE> heaps(count);
        assert(GetProcessHeaps(count, heaps.data()) == count);
        return std::find(heaps.begin(), heaps.end(), heap) != heaps.end();
    };
    auto owned_heap = crt_heap_handle_00faeb68;
    assert(heap_is_listed(owned_heap));
    crt_destroy_heap_006d0f82();
    assert(!heap_is_listed(owned_heap));
    for (const auto mode : {3, 2}) {
        assert(crt_initialize_heap_006d0f25(1) == 1 && crt_heap_mode_00faeb6c == 1);
        owned_heap = crt_heap_handle_00faeb68;
        assert(heap_is_listed(owned_heap));
        void* reservations[2];
        if (mode == 3) {
            assert(crt_set_small_heap_threshold_006d1206(0x3f8) == 1);
            assert(crt_small_heap_allocate_006d1655(96));
            assert(create_small_region_006d195e());
            assert(crt_small_count_00faeb5c == 2);
            reservations[0] = crt_small_headers_00faeb60[0].reservation;
            reservations[1] = crt_small_headers_00faeb60[1].reservation;
        } else {
            auto* first = create_old_small_region_006d2222();
            auto* second = create_old_small_region_006d2222();
            assert(first == &crt_old_small_header_0075db18 && second && second != first);
            crt_heap_mode_00faeb6c = 2;
            assert(crt_old_small_heap_allocate_006d251a(6));
            reservations[0] = first->reservation;
            reservations[1] = second->reservation;
        }
        for (const auto reservation : reservations) {
            MEMORY_BASIC_INFORMATION info{};
            assert(VirtualQuery(reservation, &info, sizeof(info)) == sizeof(info));
            assert(info.AllocationBase == reservation && info.State != MEM_FREE);
        }
        crt_destroy_heap_006d0f82();
        assert(!heap_is_listed(owned_heap));
        for (const auto reservation : reservations) {
            MEMORY_BASIC_INFORMATION info{};
            assert(VirtualQuery(reservation, &info, sizeof(info)) == sizeof(info));
            assert(info.State == MEM_FREE);
        }
        assert(crt_heap_handle_00faeb68 == owned_heap && crt_heap_mode_00faeb6c == mode);
    }
    crt_tls_index_0075d74c = saved_tls;
    crt_heap_handle_00faeb68 = saved_heap;
    crt_heap_mode_00faeb6c = saved_mode;
    crt_small_heap_threshold_00faeb64 = saved_threshold;
    crt_old_small_heap_threshold_0075fb3c = saved_old_threshold;
    crt_small_capacity_00faeb48 = saved_capacity;
    crt_small_deferred_group_00faeb4c = saved_group;
    crt_small_cursor_00faeb50 = saved_cursor;
    crt_small_deferred_00faeb58 = saved_deferred;
    crt_small_count_00faeb5c = saved_count;
    crt_small_headers_00faeb60 = saved_headers;
    crt_old_small_header_0075db18 = saved_old_header;
    crt_old_small_cursor_0075fb38 = saved_old_cursor;
    crt_old_small_empty_pages_00f9f4d0 = saved_old_empty;
    SetLastError(saved_error);
}

}
