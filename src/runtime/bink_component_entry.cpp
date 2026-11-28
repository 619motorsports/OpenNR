#include <windows.h>
#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64);

namespace bink {

HINSTANCE module_3004f3e8;
using DllHook = BOOL (WINAPI*)(HINSTANCE, DWORD, void*);
DllHook raw_dll_hook_3004f75c;
extern std::int32_t crt_attach_count_3004f1f0;
BOOL crt_fdiv_erratum_3004f1ec;
BOOL WINAPI crt_dll_lifecycle_3002c26d(HINSTANCE, DWORD, void*);

namespace {

void trim_module_name(char* path) {
    auto directory_end = std::strlen(path);
    while (directory_end && path[directory_end] != '\\' && path[directory_end] != ':') --directory_end;
    path[directory_end] = '\0';
}

unsigned lower_ascii(unsigned byte) {
    return byte >= 'A' && byte <= 'Z' ? byte + ('a' - 'A') : byte;
}

// 3002B980 in the native startup locale.
bool same_directory(const char* first, const char* second) {
    while (lower_ascii(static_cast<unsigned char>(*first)) == lower_ascii(static_cast<unsigned char>(*second))) {
        if (!*first) return true;
        ++first;
        ++second;
    }
    return false;
}

// 3002D5DC. Hardware fallback for systems without the feature-query export.
BOOL probe_fdiv_3002d5dc() {
    const volatile double numerator = 4195835.0;
    const volatile double denominator = 3145727.0;
    const auto quotient = static_cast<long double>(numerator) / denominator;
    const auto product = quotient * denominator;
    const auto error = static_cast<double>(static_cast<long double>(numerator) - product);
    return error > 1.0;
}

} // namespace

// 300010D0. Windows and System directory matches reject process attach.
BOOL WINAPI bink_dll_main_300010d0(HINSTANCE module, DWORD reason, void*) {
    if (reason != DLL_PROCESS_ATTACH) return TRUE;
    module_3004f3e8 = module;
    char path[128];
    char system[128];
    GetModuleFileNameA(module, path, 127);
    trim_module_name(path);
    GetWindowsDirectoryA(system, 127);
    if (!same_directory(path, system)) {
        GetSystemDirectoryA(system, 127);
        if (!same_directory(path, system)) return TRUE;
    }
    MessageBoxA(nullptr,
        "The BinkW32.DLL file is incorrectly installed in the Windows or Windows system directory.",
        "Bink Error", MB_ICONERROR);
    return FALSE;
}

// 3002C325. The CRT owns the attach count and its cleanup.
extern "C" BOOL WINAPI bink_dll_entry_3002c325(HINSTANCE module, DWORD reason, void* reserved) {
    if (reason == DLL_PROCESS_DETACH && !crt_attach_count_3004f1f0) return FALSE;
    if (reason == DLL_PROCESS_ATTACH || reason == DLL_THREAD_ATTACH) {
        if (const auto hook = raw_dll_hook_3004f75c) {
            if (!hook(module, reason, reserved)) return FALSE;
        }
        if (!crt_dll_lifecycle_3002c26d(module, reason, reserved)) return FALSE;
    }

    auto result = bink_dll_main_300010d0(module, reason, reserved);
    if (reason == DLL_PROCESS_ATTACH && !result)
        crt_dll_lifecycle_3002c26d(module, DLL_PROCESS_DETACH, reserved);
    if (reason == DLL_PROCESS_DETACH || reason == DLL_THREAD_DETACH) {
        if (!crt_dll_lifecycle_3002c26d(module, reason, reserved)) result = FALSE;
        if (result && raw_dll_hook_3004f75c) result = raw_dll_hook_3004f75c(module, reason, reserved);
    }
    return result;
}

// 3002D61A. Keep the old hardware test when Windows cannot supply the answer.
BOOL __cdecl detect_fdiv_3002d61a() {
    using Feature = BOOL (WINAPI*)(DWORD);
    if (const auto kernel = GetModuleHandleA("KERNEL32")) {
        if (const auto feature = reinterpret_cast<Feature>(GetProcAddress(kernel, "IsProcessorFeaturePresent")))
            return feature(PF_FLOATING_POINT_PRECISION_ERRATA);
    }
    return probe_fdiv_3002d5dc();
}

// 3002D5CA. Set 53-bit x87 precision without changing rounding or masks.
void __cdecl select_bink_precision_3002d5ca() {
    std::uint16_t control;
    __asm__ volatile("fstcw %0" : "=m"(control));
    control = static_cast<std::uint16_t>((control & ~0x0300u) | 0x0200u);
    __asm__ volatile("fldcw %0" : : "m"(control) : "memory");
}

// 3002BFC4. Clear pending exceptions after applying Bink's x87 mode.
void __cdecl initialize_crt_floating_point_3002bfc4() {
    crt_fdiv_erratum_3004f1ec = detect_fdiv_3002d61a();
    select_bink_precision_3002d5ca();
    __asm__ volatile("fnclex");
}

} // namespace bink
