#include "crt_thread.h"

namespace nr2003::core {

ThreadExceptionAction* __cdecl find_exception_action_006d06d6(
    DWORD code, ThreadExceptionAction* table) {
    const auto base = reinterpret_cast<std::uintptr_t>(table);
    const auto end = base + static_cast<std::uint32_t>(crt_action_count_0075da5c) * 12U;
    auto position = base;
    if (table->exception_code != code) {
        do {
            position += 12;
            if (position >= end) break;
        } while (reinterpret_cast<ThreadExceptionAction*>(position)->exception_code != code);
    }
    if (position >= end ||
        reinterpret_cast<ThreadExceptionAction*>(position)->exception_code != code)
        return nullptr;
    return reinterpret_cast<ThreadExceptionAction*>(position);
}

}
