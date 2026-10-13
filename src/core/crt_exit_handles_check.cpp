#include "crt_termination.h"

#include <cassert>

namespace nr2003::core {

void check_crt_exit_handles() {
    const auto saved_error = GetLastError();
    const auto unused = reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(0xFFFFFFFE));
    const auto invalid = INVALID_HANDLE_VALUE;
    assert(crt_exit_handle_00760b24 == unused && crt_exit_handle_00760b28 == unused);
    assert(crt_previous_exception_filter_00f9f4e4 == nullptr);
    const HANDLE sentinels[] = {unused, invalid};
    for (const auto first : sentinels) {
        for (const auto second : sentinels) {
            crt_exit_handle_00760b24 = first;
            crt_exit_handle_00760b28 = second;
            SetLastError(0x1234);
            crt_handle_cleanup_006dad79();
            assert(GetLastError() == 0x1234);
            assert(crt_exit_handle_00760b24 == first && crt_exit_handle_00760b28 == second);
        }
    }
    const auto first_event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    const auto second_event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    assert(first_event && second_event);
    crt_exit_handle_00760b24 = first_event;
    crt_exit_handle_00760b28 = second_event;
    crt_handle_cleanup_006dad79();
    DWORD flags;
    assert(!GetHandleInformation(first_event, &flags) && GetLastError() == ERROR_INVALID_HANDLE);
    assert(!GetHandleInformation(second_event, &flags) && GetLastError() == ERROR_INVALID_HANDLE);
    assert(crt_exit_handle_00760b24 == first_event && crt_exit_handle_00760b28 == second_event);
    crt_exit_handle_00760b24 = nullptr;
    crt_exit_handle_00760b28 = invalid;
    SetLastError(0x1234);
    crt_handle_cleanup_006dad79();
    assert(GetLastError() == ERROR_INVALID_HANDLE);
    crt_exit_handle_00760b24 = unused;
    crt_exit_handle_00760b28 = unused;
    SetLastError(saved_error);
}

}
