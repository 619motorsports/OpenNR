#include <cstdint>
#include <windows.h>
#include <intrin.h>

extern "C" {
extern LPVOID (WINAPI* volatile papyres_heap_alloc_import)(HANDLE, DWORD, SIZE_T);
extern BOOL (WINAPI* volatile papyres_heap_free_import)(HANDLE, DWORD, LPVOID);
extern void (WINAPI* volatile papyres_initialize_lock_import)(LPCRITICAL_SECTION);
extern void (WINAPI* volatile papyres_enter_lock_import)(LPCRITICAL_SECTION);
extern void (WINAPI* volatile papyres_leave_lock_import)(LPCRITICAL_SECTION);
// Use the real deprecated API's ABI without taking its SDK-deprecated address.
extern BOOL (WINAPI* volatile papyres_get_version_ex_import)(LPOSVERSIONINFOA);
extern DWORD (WINAPI* volatile papyres_get_environment_variable_import)(LPCSTR, LPSTR, DWORD);
extern DWORD (WINAPI* volatile papyres_get_module_filename_import)(HMODULE, LPSTR, DWORD);
extern HMODULE (WINAPI* volatile papyres_get_module_handle_import)(LPCSTR);
}
#pragma comment(linker, "/alternatename:_papyres_heap_alloc_import=__imp__HeapAlloc@12")
#pragma comment(linker, "/alternatename:_papyres_heap_free_import=__imp__HeapFree@12")
#pragma comment(linker, "/alternatename:_papyres_initialize_lock_import=__imp__InitializeCriticalSection@4")
#pragma comment(linker, "/alternatename:_papyres_enter_lock_import=__imp__EnterCriticalSection@4")
#pragma comment(linker, "/alternatename:_papyres_leave_lock_import=__imp__LeaveCriticalSection@4")
#pragma comment(linker, "/alternatename:_papyres_get_version_ex_import=__imp__GetVersionExA@4")
#pragma comment(linker, "/alternatename:_papyres_get_environment_variable_import=__imp__GetEnvironmentVariableA@12")
#pragma comment(linker, "/alternatename:_papyres_get_module_filename_import=__imp__GetModuleFileNameA@12")
#pragma comment(linker, "/alternatename:_papyres_get_module_handle_import=__imp__GetModuleHandleA@4")

static_assert(sizeof(void*) == 4);
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::runtime::resource {
extern std::uint8_t image_data_10006000[];
void* __cdecl allocate_memory_100021e2(std::uint32_t);
void* __cdecl nh_allocate_100021f4(std::uint32_t, std::int32_t);
void* __cdecl dispatch_allocation_10002220(std::uint32_t);
void __cdecl release_memory_100020f9(void*);
void __cdecl acquire_lock_10001f46(std::int32_t);
void __cdecl release_lock_10001fa7(std::int32_t);
std::int32_t __cdecl call_new_handler_10003f9e(std::uint32_t);
void __cdecl amsg_exit_10001186(std::int32_t);
std::uint32_t __cdecl allocate_region_block_1000333b(std::uint32_t);
std::uint32_t __cdecl allocate_page_block_10003ae8(std::uint32_t);
std::uint32_t __cdecl find_region_10002fe7(std::uint32_t);
void __cdecl release_region_block_10003012(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl find_page_block_10003a4c(std::uint32_t, std::uint32_t*, std::uint32_t*);
void __cdecl release_page_block_10003aa3(std::uint32_t, std::uint32_t, std::uint8_t*);
void* __cdecl fill_bytes_10003fc0(void*, std::int32_t, std::uint32_t);
// Actual CRT dependencies. The native call sites pass stack arguments, not ECX.
std::int32_t __cdecl compare_strings_10002f30(const char*, const char*, std::uint32_t);
char* __cdecl find_substring_10002eb0(const char*, const char*);
char* __cdecl find_character_10002df0(const char*, std::int32_t);
std::int32_t __cdecl parse_integer_10002bb5(const char*, char**, std::int32_t);

namespace {
using U = std::uint32_t;
using I = std::int32_t;
U image(U native) { return reinterpret_cast<U>(image_data_10006000) + native - 0x10006000u; }
volatile U& word(U at) { return *reinterpret_cast<volatile U*>(at); }
volatile U& global(U native) { return word(image(native)); }
void* pointer(U at) { return reinterpret_cast<void*>(at); }
HANDLE heap() { return reinterpret_cast<HANDLE>(global(0x10008fe8)); }
U rounded(U bytes) { return ((bytes == 0 ? 1u : bytes) + 15u) & ~15u; }
void uppercase(char* cursor) {
    while (*cursor != 0) {
        if (*cursor >= 'a' && *cursor <= 'z') *cursor = static_cast<char>(*cursor - 32);
        ++cursor;
    }
}
}

// 10001AAB..10001AD7. This reads the executable's linker version, not CPUID.
__declspec(noinline) void __cdecl executable_linker_version_10001aab(U* output) {
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(output);
    *reinterpret_cast<volatile U*>(output) &= 0u;
    const U module = reinterpret_cast<U>(papyres_get_module_handle_import(nullptr));
    if (*reinterpret_cast<volatile std::uint16_t*>(module) != 0x5a4d) return;
    const U nt_offset = word(module + 0x3c);
    if (nt_offset != 0) {
        bytes[0] = *reinterpret_cast<volatile std::uint8_t*>(module + nt_offset + 0x1a);
        bytes[1] = *reinterpret_cast<volatile std::uint8_t*>(module + nt_offset + 0x1b);
    }
}

// 10001AD8..10001C1F. Preserve OS precedence, exact prefix length and process-name matching.
__declspec(noinline) I __cdecl select_heap_mode_10001ad8() {
    OSVERSIONINFOA version;
    version.dwOSVersionInfoSize = 0x94;
    if (papyres_get_version_ex_import(&version) != 0 && version.dwPlatformId == 2 && version.dwMajorVersion >= 5) return 1;
    char selection[0x1090];
    char executable[0x104];
    if (papyres_get_environment_variable_import("__MSVCRT_HEAP_SELECT", selection, 0x1090) != 0) {
        uppercase(selection);
        char* selected;
        if (compare_strings_10002f30("__GLOBAL_HEAP_SELECTED", selection, 0x16) == 0) {
            selected = selection;
        } else {
            papyres_get_module_filename_import(nullptr, executable, 0x104);
            uppercase(executable);
            selected = find_substring_10002eb0(selection, executable);
        }
        if (selected != nullptr) {
            selected = find_character_10002df0(selected, ',');
            if (selected != nullptr) {
                ++selected;
                auto* cursor = selected;
                while (*cursor != 0) {
                    if (*cursor == ';') *cursor = 0;
                    else ++cursor;
                }
                const I mode = parse_integer_10002bb5(selected, nullptr, 10);
                if (mode == 2 || mode == 3 || mode == 1) return mode;
            }
        }
    }
    U linker_version = 0;
    executable_linker_version_10001aab(&linker_version);
    return (linker_version & 0xffu) < 6 ? 2 : 3;
}

// 10001F46..10001FA6. A returning fatal provider still reaches initialization with null.
__declspec(noinline) void __cdecl acquire_lock_10001f46(I index) {
    auto& cell = word(image(0x100060f0) + static_cast<U>(index) * 4u);
    if (cell == 0) {
        auto* allocated = static_cast<LPCRITICAL_SECTION>(allocate_memory_100021e2(0x18));
        if (allocated == nullptr) amsg_exit_10001186(0x11);
        acquire_lock_10001f46(0x11);
        if (cell == 0) {
            papyres_initialize_lock_import(allocated);
            cell = reinterpret_cast<U>(allocated);
        } else {
            release_memory_100020f9(allocated);
        }
        release_lock_10001fa7(0x11);
    }
    papyres_enter_lock_import(reinterpret_cast<LPCRITICAL_SECTION>(cell));
}

// 10001FA7..10001FBB.
__declspec(noinline) void __cdecl release_lock_10001fa7(I index) {
    papyres_leave_lock_import(reinterpret_cast<LPCRITICAL_SECTION>(word(image(0x100060f0) + static_cast<U>(index) * 4u)));
}

// 10001FBC..100020F8, including the two genuine lock-9 termination scopes.
__declspec(noinline) void* __cdecl allocate_zeroed_10001fbc(U, U) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U product = homes[0] * homes[1];
    homes[1] = product;
    U bytes = product;
    if (bytes <= 0xffffffe0u) {
        bytes = rounded(bytes);
        homes[1] = bytes;
    }
    for (;;) {
        U result = 0;
        if (bytes <= 0xffffffe0u) {
            const U mode = global(0x10008fec);
            if (mode == 3 && product <= global(0x10008db0)) {
                acquire_lock_10001f46(9);
                __try { result = allocate_region_block_1000333b(product); }
                __finally { release_lock_10001fa7(9); }
                if (result != 0) fill_bytes_10003fc0(pointer(result), 0, product);
            } else if (mode == 2 && bytes <= global(0x10008364)) {
                acquire_lock_10001f46(9);
                __try { result = allocate_page_block_10003ae8(bytes >> 4); }
                __finally { release_lock_10001fa7(9); }
                if (result != 0) fill_bytes_10003fc0(pointer(result), 0, bytes);
            }
            if (result == 0) result = reinterpret_cast<U>(papyres_heap_alloc_import(heap(), 8, bytes));
        }
        if (result != 0) return pointer(result);
        if (global(0x10008c18) == 0 || call_new_handler_10003f9e(bytes) == 0) return nullptr;
    }
}

// 100020F9..100021E1. Only the region lookup/release pairs are protected.
__declspec(noinline) void __cdecl release_memory_100020f9(void*) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U user = homes[0];
    if (user == 0) return;
    const U mode = global(0x10008fec);
    if (mode == 3) {
        U region = 0;
        acquire_lock_10001f46(9);
        __try {
            region = find_region_10002fe7(user);
            if (region != 0) release_region_block_10003012(region, user);
        } __finally { release_lock_10001fa7(9); }
        if (region != 0) return;
        papyres_heap_free_import(heap(), 0, pointer(homes[0]));
    } else if (mode == 2) {
        U region, page;
        U marker = 0;
        acquire_lock_10001f46(9);
        __try {
            marker = find_page_block_10003a4c(user, &region, &page);
            if (marker != 0) release_page_block_10003aa3(region, page, reinterpret_cast<std::uint8_t*>(marker));
        } __finally { release_lock_10001fa7(9); }
        if (marker != 0) return;
        papyres_heap_free_import(heap(), 0, pointer(homes[0]));
    } else {
        papyres_heap_free_import(heap(), 0, pointer(user));
    }
}

// 100021E2..100021F3. Capture new-mode before reading the caller's size home.
__declspec(noinline) void* __cdecl allocate_memory_100021e2(U) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const I new_mode = static_cast<I>(global(0x10008c18));
    return nh_allocate_100021f4(homes[0], new_mode);
}

// 100021F4..1000221F. Size and retry flag remain actual mutable argument homes.
__declspec(noinline) void* __cdecl nh_allocate_100021f4(U, I) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    if (homes[0] > 0xffffffe0u) return nullptr;
    for (;;) {
        auto* result = dispatch_allocation_10002220(homes[0]);
        if (result != nullptr) return result;
        if (homes[1] == 0 || call_new_handler_10003f9e(homes[0]) == 0) return nullptr;
    }
}

// 10002220..1000231B. Native EAX is a pointer despite the decompiler's void type.
__declspec(noinline) void* __cdecl dispatch_allocation_10002220(U) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U mode = global(0x10008fec);
    if (mode == 3) {
        const U requested = homes[0];
        if (requested <= global(0x10008db0)) {
            U result = 0;
            acquire_lock_10001f46(9);
            __try { result = allocate_region_block_1000333b(requested); }
            __finally { release_lock_10001fa7(9); }
            if (result != 0) return pointer(result);
        }
    } else if (mode == 2) {
        const U bytes = rounded(homes[0]);
        homes[0] = bytes;
        if (bytes <= global(0x10008364)) {
            U result = 0;
            acquire_lock_10001f46(9);
            __try { result = allocate_page_block_10003ae8(bytes >> 4); }
            __finally { release_lock_10001fa7(9); }
            if (result != 0) return pointer(result);
        }
        return papyres_heap_alloc_import(heap(), 0, bytes);
    }
    return papyres_heap_alloc_import(heap(), 0, rounded(homes[0]));
}

// 10003F9E..10003FB8. Capture the handler once, and normalize any nonzero result.
__declspec(noinline) I __cdecl call_new_handler_10003f9e(U bytes) {
    const U handler = global(0x10008c14);
    using NewHandler = I (__cdecl*)(U);
    return handler != 0 && reinterpret_cast<NewHandler>(handler)(bytes) != 0 ? 1 : 0;
}
}
