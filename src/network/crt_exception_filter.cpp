#include "crt_thread.h"

namespace nr2003::core {

std::int32_t __cdecl crt_exception_filter_006d0598(
    DWORD code, EXCEPTION_POINTERS* pointers) {
    auto* data = get_thread_data_006cfaf9();
    auto* entry = find_exception_action_006d06d6(code, data->actions);
    if (entry == nullptr) return UnhandledExceptionFilter(pointers);
    const std::uint32_t action = entry->action;
    if (action == 0) return UnhandledExceptionFilter(pointers);
    if (action == 5) {
        entry->action = 0;
        return 1;
    }
    if (action != 1) {
        auto* saved_pointers = data->exception_pointers;
        data->exception_pointers = pointers;
        const auto signal_number = entry->signal_number;
        if (signal_number == 8) {
            auto index = crt_fp_action_first_0075da50;
            const auto limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) +
                static_cast<std::uint32_t>(crt_fp_action_count_0075da54));
            if (index < limit) {
                do {
                    const auto address = reinterpret_cast<std::uintptr_t>(data->actions) +
                        static_cast<std::uint32_t>(index) * 12U + 8U;
                    *reinterpret_cast<std::uint32_t*>(address) = 0;
                    index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1U);
                } while (index < static_cast<std::int32_t>(
                    static_cast<std::uint32_t>(crt_fp_action_first_0075da50) +
                    static_cast<std::uint32_t>(crt_fp_action_count_0075da54)));
            }
            const auto exception = entry->exception_code;
            const auto saved_fp_code = data->floating_point_code;
            switch (exception) {
            case 0xC000008EUL: data->floating_point_code = 0x83; break;
            case 0xC0000090UL: data->floating_point_code = 0x81; break;
            case 0xC0000091UL: data->floating_point_code = 0x84; break;
            case 0xC0000093UL: data->floating_point_code = 0x85; break;
            case 0xC000008DUL: data->floating_point_code = 0x82; break;
            case 0xC000008FUL: data->floating_point_code = 0x86; break;
            case 0xC0000092UL: data->floating_point_code = 0x8A; break;
            }
            reinterpret_cast<void (__cdecl*)(std::int32_t, std::int32_t)>(action)(
                8, data->floating_point_code);
            data->floating_point_code = saved_fp_code;
        } else {
            entry->action = 0;
            reinterpret_cast<void (__cdecl*)(std::int32_t)>(action)(signal_number);
        }
        data->exception_pointers = saved_pointers;
    }
    return -1;
}

}
