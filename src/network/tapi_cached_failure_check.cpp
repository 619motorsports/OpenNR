#include "tapi_phase_service.h"

#include <cassert>

namespace nr2003::network {

void check_tapi_cached_failures() {
    const auto saved_parameters = tapi_call_parameters_api_00f9dc48;
    const auto saved_device = tapi_device_id_api_00f9db44;
    const auto saved_deallocate = tapi_deallocate_call_api_00f9da5c;
    const auto saved_close = tapi_close_line_api_00f9da34;
    const auto saved_status = tapi_call_status_api_00f9db04;
    const auto saved_drop = tapi_drop_api_00f9da74;
    const auto saved_answer = tapi_answer_api_00f9da24;
    const auto saved_error = GetLastError();
    constexpr auto failure = static_cast<std::int32_t>(0x80000049u);
    tapi_call_parameters_api_00f9dc48 = UINTPTR_MAX;
    tapi_device_id_api_00f9db44 = UINTPTR_MAX;
    tapi_deallocate_call_api_00f9da5c = UINTPTR_MAX;
    tapi_close_line_api_00f9da34 = UINTPTR_MAX;
    tapi_call_status_api_00f9db04 = UINTPTR_MAX;
    tapi_drop_api_00f9da74 = UINTPTR_MAX;
    tapi_answer_api_00f9da24 = UINTPTR_MAX;
    assert(tapi_set_call_parameters_006c1c67(0, 0, 0, 0, nullptr) == failure);
    assert(tapi_get_device_id_006c09ba(0, 0, 0, 0, nullptr, nullptr) == failure);
    assert(tapi_deallocate_call_006bf8dc(0) == failure);
    assert(tapi_close_line_006bf5fc(0) == failure);
    assert(tapi_get_call_status_006c0539(0, nullptr) == failure);
    assert(tapi_drop_call_006bfa89(0, nullptr, 0) == failure);
    assert(tapi_answer_call_006bf4e0(0, nullptr, 0) == failure);
    assert(tapi_call_parameters_api_00f9dc48 == UINTPTR_MAX);
    assert(tapi_device_id_api_00f9db44 == UINTPTR_MAX);
    assert(tapi_deallocate_call_api_00f9da5c == UINTPTR_MAX);
    assert(tapi_close_line_api_00f9da34 == UINTPTR_MAX);
    assert(tapi_call_status_api_00f9db04 == UINTPTR_MAX);
    assert(tapi_drop_api_00f9da74 == UINTPTR_MAX);
    assert(tapi_answer_api_00f9da24 == UINTPTR_MAX);
    assert(GetLastError() == saved_error);
    tapi_call_parameters_api_00f9dc48 = saved_parameters;
    tapi_device_id_api_00f9db44 = saved_device;
    tapi_deallocate_call_api_00f9da5c = saved_deallocate;
    tapi_close_line_api_00f9da34 = saved_close;
    tapi_call_status_api_00f9db04 = saved_status;
    tapi_drop_api_00f9da74 = saved_drop;
    tapi_answer_api_00f9da24 = saved_answer;
    SetLastError(saved_error);
}

}
