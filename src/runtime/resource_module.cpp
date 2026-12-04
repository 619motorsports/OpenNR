#include <cstdint>
#include <windows.h>
#include <intrin.h>

// PapyRes.dll import 10005004: the original zero-argument GetVersion entry.
extern "C" DWORD (WINAPI* volatile papyres_get_version_import)();
#pragma comment(linker, "/alternatename:_papyres_get_version_import=__imp__GetVersion@0")

// PapyRes.dll imports 1000507C and 10005040 are captured before reading lock cells.
extern "C" void (WINAPI* volatile papyres_initialize_lock_import)(LPCRITICAL_SECTION);
extern "C" void (WINAPI* volatile papyres_delete_lock_import)(LPCRITICAL_SECTION);
#pragma comment(linker, "/alternatename:_papyres_initialize_lock_import=__imp__InitializeCriticalSection@4")
#pragma comment(linker, "/alternatename:_papyres_delete_lock_import=__imp__DeleteCriticalSection@4")
extern "C" HANDLE (WINAPI* volatile papyres_heap_create_import)(DWORD, SIZE_T, SIZE_T);
extern "C" BOOL (WINAPI* volatile papyres_heap_destroy_import)(HANDLE);
extern "C" BOOL (WINAPI* volatile papyres_heap_free_import)(HANDLE, DWORD, LPVOID);
extern "C" BOOL (WINAPI* volatile papyres_virtual_free_import)(LPVOID, SIZE_T, DWORD);
#pragma comment(linker, "/alternatename:_papyres_heap_create_import=__imp__HeapCreate@12")
#pragma comment(linker, "/alternatename:_papyres_heap_destroy_import=__imp__HeapDestroy@4")
#pragma comment(linker, "/alternatename:_papyres_heap_free_import=__imp__HeapFree@12")
#pragma comment(linker, "/alternatename:_papyres_virtual_free_import=__imp__VirtualFree@12")

static_assert(sizeof(void*) == 4);
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::runtime::resource {
// Undefined image view. This does not allocate a replacement CRT state block.
extern std::uint8_t image_data_10006000[];

std::uint32_t __cdecl initialize_heap_10001c20(std::uint32_t);
void __cdecl destroy_heap_10001c7d();
std::uint32_t __cdecl initialize_threads_100012d7();
void __cdecl destroy_threads_1000132b();
char* __cdecl copy_environment_10001979();
void __cdecl initialize_streams_10001463();
void __cdecl initialize_arguments_1000172c();
void __cdecl initialize_environment_10001673();
void __cdecl release_io_tables_1000161f();
void __cdecl release_thread_data_100013c3(void*);
void __cdecl acquire_lock_10001f46(std::int32_t);
void __cdecl release_lock_10001fa7(std::int32_t);
void __cdecl initialize_locks_10001eb1();
void __cdecl release_locks_10001eda();
void* __cdecl allocate_zeroed_10001fbc(std::uint32_t, std::uint32_t);
void __cdecl release_memory_100020f9(void*);
void __cdecl initialize_thread_defaults_10001349(void*);
std::int32_t __cdecl select_heap_mode_10001ad8();
std::uint32_t __cdecl initialize_regions_10002f9f(std::uint32_t);
std::uint32_t __cdecl create_page_region_100037f0();
void __cdecl report_runtime_error_10001d5e(std::uint32_t);
void __cdecl report_runtime_banner_10001d25();
void __cdecl amsg_exit_10001186(std::int32_t);
void* __cdecl get_thread_data_1000135c();

namespace {
std::uintptr_t address(std::uint32_t native) {
    return reinterpret_cast<std::uintptr_t>(image_data_10006000) + native - 0x10006000u;
}
volatile std::uint32_t& word(std::uint32_t native) {
    return *reinterpret_cast<volatile std::uint32_t*>(address(native));
}
volatile std::uint8_t& byte(std::uint32_t native) {
    return *reinterpret_cast<volatile std::uint8_t*>(address(native));
}
using Initializer = void (__cdecl*)();
using RawEntry = std::uint32_t (WINAPI*)(HINSTANCE, DWORD, LPVOID);
volatile std::uint32_t& data_word(std::uintptr_t at) {
    return *reinterpret_cast<volatile std::uint32_t*>(at);
}
void release_thread_slot(std::uintptr_t data, std::uint32_t offset) {
    const auto buffer = data_word(data + offset);
    if (buffer != 0) release_memory_100020f9(reinterpret_cast<void*>(buffer));
}
}

// PapyRes.dll 100012BD..100012D6, 26 bytes. The end home stays live across callbacks.
__declspec(noinline) void __cdecl invoke_initializers_100012bd(std::uint32_t, std::uint32_t) {
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto cursor = homes[0];
    while (cursor < homes[1]) {
        const auto callback = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
        if (callback != 0) reinterpret_cast<Initializer>(callback)();
        cursor += 4u;
    }
}

// PapyRes.dll 100011B9..100011E5, 45 bytes.
__declspec(noinline) void __cdecl initialize_callbacks_100011b9() {
    const auto callback = word(0x10009114);
    if (callback != 0) reinterpret_cast<Initializer>(callback)();
    invoke_initializers_100012bd(address(0x10006008), address(0x10006010));
    invoke_initializers_100012bd(address(0x10006000), address(0x10006004));
}

// PapyRes.dll 100012AB..100012B3 and 100012B4..100012BC, nine bytes each.
__declspec(noinline) void __cdecl lock_termination_100012ab() { acquire_lock_10001f46(13); }
__declspec(noinline) void __cdecl unlock_termination_100012b4() { release_lock_10001fa7(13); }

// PapyRes.dll 10001206, 163 bytes. Callbacks may replace the table's lower bound.
__declspec(noinline) void __cdecl terminate_runtime_10001206(std::uint32_t, std::uint32_t, std::uint32_t) {
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    lock_termination_100012ab();
    if (word(0x10008a8c) == 1) {
        const auto code = homes[0];
        const auto process = ::GetCurrentProcess();
        ::TerminateProcess(process, code);
    }
    const auto quick = homes[1];
    const auto returning = homes[2];
    word(0x10008a88) = 1;
    byte(0x10008a84) = static_cast<std::uint8_t>(returning);
    if (quick == 0) {
        const auto begin = word(0x10009110);
        if (begin != 0) {
            auto cursor = word(0x1000910c) - 4u;
            if (cursor >= begin) {
                do {
                    const auto callback = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
                    if (callback != 0) reinterpret_cast<Initializer>(callback)();
                    cursor -= 4u;
                } while (cursor >= word(0x10009110));
            }
        }
        invoke_initializers_100012bd(address(0x10006014), address(0x10006018));
    }
    invoke_initializers_100012bd(address(0x1000601c), address(0x10006020));
    if (returning == 0) {
        word(0x10008a8c) = 1;
        ::ExitProcess(homes[0]);
    }
    unlock_termination_100012b4();
}

// PapyRes.dll 100011E6..100011F6, 17 bytes; 100011F7..10001205, 15 bytes.
__declspec(noinline) void __cdecl quick_exit_100011e6(std::uint32_t code) {
    terminate_runtime_10001206(code, 1, 0);
}
__declspec(noinline) void __cdecl cleanup_returning_100011f7() {
    terminate_runtime_10001206(0, 0, 1);
}

// PapyRes.dll 10001000..10001007, eight bytes. The actual user entry accepts all three loader words.
extern "C" __declspec(noinline) std::uint32_t WINAPI papyres_user_entry_10001000(HINSTANCE, DWORD, LPVOID) {
    return 1;
}

// PapyRes.dll 10001010..100010E8, 217 bytes. Partial initialization has its own cleanup path.
extern "C" __declspec(noinline) std::uint32_t WINAPI papyres_crt_lifecycle_10001010(HINSTANCE, DWORD, LPVOID) {
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto reason = homes[1];
    if (reason == DLL_PROCESS_ATTACH) {
        word(0x10008a50) = papyres_get_version_import();
        if (initialize_heap_10001c20(1) == 0) return 0;
        const auto major = word(0x10008a50) & 0xffu;
        const auto minor = byte(0x10008a51);
        word(0x10008a50) >>= 16;
        word(0x10008a58) = major;
        word(0x10008a5c) = minor;
        word(0x10008a54) = (major << 8) + minor;
        if (initialize_threads_100012d7() == 0) {
            destroy_heap_10001c7d();
            return 0;
        }
        word(0x10009118) = reinterpret_cast<std::uint32_t>(::GetCommandLineA());
        word(0x10008a3c) = reinterpret_cast<std::uint32_t>(copy_environment_10001979());
        initialize_streams_10001463();
        initialize_arguments_1000172c();
        initialize_environment_10001673();
        initialize_callbacks_100011b9();
        word(0x10008a38) += 1u;
    } else if (reason == DLL_PROCESS_DETACH) {
        if (static_cast<std::int32_t>(word(0x10008a38)) <= 0) return 0;
        word(0x10008a38) -= 1u;
        if (word(0x10008a88) == 0) cleanup_returning_100011f7();
        release_io_tables_1000161f();
        destroy_threads_1000132b();
        destroy_heap_10001c7d();
    } else if (reason == DLL_THREAD_DETACH) {
        release_thread_data_100013c3(nullptr);
    }
    return 1;
}

// PapyRes.dll 100010E9..10001185, 157 bytes. Keep the actual result writes to the reason home.
extern "C" __declspec(noinline) std::uint32_t WINAPI DllMain(HINSTANCE, DWORD, LPVOID) {
    auto* homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto instance = reinterpret_cast<HINSTANCE>(homes[0]);
    const auto reason = homes[1];
    const auto reserved = reinterpret_cast<LPVOID>(homes[2]);
    if (reason == DLL_PROCESS_DETACH) {
        if (word(0x10008a38) == 0) return 0;
    } else if (reason == DLL_PROCESS_ATTACH || reason == DLL_THREAD_ATTACH) {
        const auto callback = word(0x1000911c);
        if (callback != 0 && reinterpret_cast<RawEntry>(callback)(instance, reason, reserved) == 0) return 0;
        if (papyres_crt_lifecycle_10001010(instance, reason, reserved) == 0) return 0;
    }
    const auto result = papyres_user_entry_10001000(instance, reason, reserved);
    homes[1] = result;
    if (reason == DLL_PROCESS_ATTACH) {
        if (result != 0) return homes[1];
        papyres_crt_lifecycle_10001010(instance, 0, reserved);
    }
    if (reason != DLL_PROCESS_DETACH && reason != DLL_THREAD_DETACH) return homes[1];
    if (papyres_crt_lifecycle_10001010(instance, reason, reserved) == 0) homes[1] &= 0u;
    if (homes[1] != 0) {
        const auto callback = word(0x1000911c);
        if (callback != 0) homes[1] = reinterpret_cast<RawEntry>(callback)(instance, reason, reserved);
    }
    return homes[1];
}

// PapyRes.dll 10001349, 19 bytes. This is an allocation view, not a class definition.
__declspec(noinline) void __cdecl initialize_thread_defaults_10001349(void* data) {
    const auto base = reinterpret_cast<std::uintptr_t>(data);
    data_word(base + 0x50) = address(0x100061b0);
    data_word(base + 0x14) = 1;
}

// PapyRes.dll 100012D7, 84 bytes. Failed TLS publication does not free the allocation here.
__declspec(noinline) std::uint32_t __cdecl initialize_threads_100012d7() {
    initialize_locks_10001eb1();
    const auto index = ::TlsAlloc();
    word(0x10006034) = index;
    if (index == TLS_OUT_OF_INDEXES) return 0;
    auto* data = allocate_zeroed_10001fbc(1, 0x74);
    if (data == nullptr || ::TlsSetValue(word(0x10006034), data) == 0) return 0;
    initialize_thread_defaults_10001349(data);
    const auto id = ::GetCurrentThreadId();
    const auto base = reinterpret_cast<std::uintptr_t>(data);
    data_word(base + 4) |= 0xffffffffu;
    data_word(base) = id;
    return 1;
}

// PapyRes.dll 1000132B, 30 bytes.
__declspec(noinline) void __cdecl destroy_threads_1000132b() {
    release_locks_10001eda();
    const auto index = word(0x10006034);
    if (index != TLS_OUT_OF_INDEXES) {
        ::TlsFree(index);
        word(0x10006034) |= 0xffffffffu;
    }
}

// PapyRes.dll 100013C3, 160 bytes. Free callbacks can change later slots and the TLS index.
__declspec(noinline) void __cdecl release_thread_data_100013c3(void* data) {
    const auto index = word(0x10006034);
    if (index == TLS_OUT_OF_INDEXES) return;
    if (data == nullptr) data = ::TlsGetValue(index);
    if (data != nullptr) {
        const auto base = reinterpret_cast<std::uintptr_t>(data);
        release_thread_slot(base, 0x24);
        release_thread_slot(base, 0x28);
        release_thread_slot(base, 0x30);
        release_thread_slot(base, 0x38);
        release_thread_slot(base, 0x40);
        release_thread_slot(base, 0x44);
        const auto buffer = data_word(base + 0x50);
        if (buffer != address(0x100061b0)) release_memory_100020f9(reinterpret_cast<void*>(buffer));
        release_memory_100020f9(data);
    }
    ::TlsSetValue(word(0x10006034), nullptr);
}

// PapyRes.dll 10001EB1, 41 bytes. The original import target stays captured across calls.
__declspec(noinline) void __cdecl initialize_locks_10001eb1() {
    const auto initialize = papyres_initialize_lock_import;
    initialize(reinterpret_cast<LPCRITICAL_SECTION>(word(0x10006134)));
    initialize(reinterpret_cast<LPCRITICAL_SECTION>(word(0x10006124)));
    initialize(reinterpret_cast<LPCRITICAL_SECTION>(word(0x10006114)));
    initialize(reinterpret_cast<LPCRITICAL_SECTION>(word(0x100060f4)));
}

// PapyRes.dll 10001EDA, 108 bytes. Reload the table cell after DeleteCriticalSection.
__declspec(noinline) void __cdecl release_locks_10001eda() {
    const auto destroy = papyres_delete_lock_import;
    for (std::uint32_t slot = 0x100060f0; slot < 0x100061b0; slot += 4) {
        const auto lock = word(slot);
        if (lock != 0 && slot != 0x10006134 && slot != 0x10006124 &&
            slot != 0x10006114 && slot != 0x100060f4) {
            destroy(reinterpret_cast<LPCRITICAL_SECTION>(lock));
            release_memory_100020f9(reinterpret_cast<void*>(word(slot)));
        }
    }
    destroy(reinterpret_cast<LPCRITICAL_SECTION>(word(0x10006114)));
    destroy(reinterpret_cast<LPCRITICAL_SECTION>(word(0x10006124)));
    destroy(reinterpret_cast<LPCRITICAL_SECTION>(word(0x10006134)));
    destroy(reinterpret_cast<LPCRITICAL_SECTION>(word(0x100060f4)));
}
// PapyRes.dll 10001C20, 93 bytes. Failed region setup leaves the published heap handle unchanged.
__declspec(noinline) std::uint32_t __cdecl initialize_heap_10001c20(std::uint32_t threaded) {
    const auto heap = papyres_heap_create_import(threaded == 0, 0x1000, 0);
    word(0x10008fe8) = reinterpret_cast<std::uint32_t>(heap);
    if (heap == nullptr) return 0;
    const auto mode = select_heap_mode_10001ad8();
    word(0x10008fec) = static_cast<std::uint32_t>(mode);
    if (mode == 3) {
        if (initialize_regions_10002f9f(0x3f8) != 0) return 1;
    } else if (mode == 2) {
        if (create_page_region_100037f0() != 0) return 1;
    } else {
        return 1;
    }
    const auto published = reinterpret_cast<HANDLE>(word(0x10008fe8));
    papyres_heap_destroy_import(published);
    return 0;
}

// PapyRes.dll 10001C7D, 168 bytes. Counts, links, and handles stay live across release calls.
__declspec(noinline) void __cdecl destroy_heap_10001c7d() {
    const auto mode = word(0x10008fec);
    if (mode == 3) {
        const auto count = static_cast<std::int32_t>(word(0x10008da8));
        const auto free = papyres_heap_free_import;
        if (count > 0) {
            auto cursor = static_cast<std::uint32_t>(word(0x10008dac) + 12u);
            const auto release = papyres_virtual_free_import;
            std::uint32_t index = 0;
            do {
                const auto committed = reinterpret_cast<void*>(data_word(cursor));
                release(committed, 0x100000, MEM_DECOMMIT);
                const auto reserved = reinterpret_cast<void*>(data_word(cursor));
                release(reserved, 0, MEM_RELEASE);
                const auto metadata = reinterpret_cast<void*>(data_word(cursor + 4u));
                const auto heap = reinterpret_cast<HANDLE>(word(0x10008fe8));
                free(heap, 0, metadata);
                cursor += 20u;
                ++index;
            } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(word(0x10008da8)));
        }
        const auto table = reinterpret_cast<void*>(word(0x10008dac));
        const auto heap = reinterpret_cast<HANDLE>(word(0x10008fe8));
        free(heap, 0, table);
    } else if (mode == 2) {
        const auto sentinel = static_cast<std::uint32_t>(address(0x10006340));
        auto cursor = sentinel;
        do {
            const auto reserved = reinterpret_cast<void*>(data_word(cursor + 16u));
            if (reserved != nullptr) papyres_virtual_free_import(reserved, 0, MEM_RELEASE);
            cursor = data_word(cursor);
        } while (cursor != sentinel);
    }
    const auto heap = reinterpret_cast<HANDLE>(word(0x10008fe8));
    papyres_heap_destroy_import(heap);
}
// PapyRes.dll 10001D25, 57 bytes. The optional callback is read after the first report.
__declspec(noinline) void __cdecl report_runtime_banner_10001d25() {
    const auto mode = word(0x10008a44);
    if (mode == 1 || (mode == 0 && word(0x10008a48) == 1)) {
        report_runtime_error_10001d5e(0xfc);
        const auto callback = word(0x10008b98);
        if (callback != 0) reinterpret_cast<Initializer>(callback)();
        report_runtime_error_10001d5e(0xff);
    }
}

// PapyRes.dll 10001186..100011B8. The installed exit callback can return.
__declspec(noinline) void __cdecl amsg_exit_10001186(std::int32_t) {
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto mode = word(0x10008a44);
    if (mode == 1 || (mode == 0 && word(0x10008a48) == 1)) report_runtime_banner_10001d25();
    report_runtime_error_10001d5e(homes[0]);
    const auto exit = word(0x10006030);
    reinterpret_cast<void (__cdecl*)(std::uint32_t)>(exit)(0xff);
}

// PapyRes.dll 1000135C, 103 bytes. Restore the entry last-error value on returning paths.
__declspec(noinline) void* __cdecl get_thread_data_1000135c() {
    const auto error = ::GetLastError();
    const auto index = word(0x10006034);
    auto* data = ::TlsGetValue(index);
    if (data == nullptr) {
        data = allocate_zeroed_10001fbc(1, 0x74);
        if (data != nullptr && ::TlsSetValue(word(0x10006034), data) != 0) {
            initialize_thread_defaults_10001349(data);
            const auto id = ::GetCurrentThreadId();
            const auto base = reinterpret_cast<std::uintptr_t>(data);
            data_word(base + 4) |= 0xffffffffu;
            data_word(base) = id;
        } else {
            amsg_exit_10001186(0x10);
        }
    }
    ::SetLastError(error);
    return data;
}
}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
