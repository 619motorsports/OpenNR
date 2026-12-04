#include "tapi_phase_service.h"
#include "tapi_loader.h"

namespace nr2003::network {

std::int32_t __stdcall tapi_answer_call_006bf4e0(std::uint32_t call,
    const char* user_data, std::uint32_t bytes) {
    if (tapi_answer_api_00f9da24 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_answer_name_006fe884, &tapi_answer_api_00f9da24);
        if (error != 0) {
            tapi_answer_api_00f9da24 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_answer_api_00f9da24 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using AnswerCall = LONG (WINAPI*)(HCALL, LPCSTR, DWORD);
    const auto answer = reinterpret_cast<AnswerCall>(tapi_answer_api_00f9da24);
    return answer(static_cast<HCALL>(call), user_data, bytes);
}

}
