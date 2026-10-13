#include "crt_termination.h"

namespace nr2003::core {

HANDLE crt_exit_handle_00760b24 = reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(0xFFFFFFFE));
HANDLE crt_exit_handle_00760b28 = reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(0xFFFFFFFE));
LPTOP_LEVEL_EXCEPTION_FILTER crt_previous_exception_filter_00f9f4e4{};

void __cdecl crt_handle_cleanup_006dad79() {
    auto handle = crt_exit_handle_00760b28;
    if (handle != reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(0xFFFFFFFF)) &&
        handle != reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(0xFFFFFFFE))) CloseHandle(handle);
    handle = crt_exit_handle_00760b24;
    if (handle != reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(0xFFFFFFFF)) &&
        handle != reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(0xFFFFFFFE))) CloseHandle(handle);
}

void __cdecl crt_restore_exception_filter_006d3b67() {
    SetUnhandledExceptionFilter(crt_previous_exception_filter_00f9f4e4);
}

}
