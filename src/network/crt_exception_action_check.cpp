#include "crt_thread.h"

#include <cassert>

namespace nr2003::core {

void check_crt_exception_action_lookup() {
    assert(crt_fp_action_first_0075da50 == 3);
    assert(crt_fp_action_count_0075da54 == 7);
    assert(crt_action_count_0075da5c == 10);
    for (std::size_t i = 0; i < 10; ++i) {
        auto* entry = &crt_default_actions_0075d9d8[i];
        assert(find_exception_action_006d06d6(entry->exception_code,
            crt_default_actions_0075d9d8) == entry);
    }
    assert(find_exception_action_006d06d6(0xC0000094UL,
        crt_default_actions_0075d9d8) == nullptr);
    assert(find_exception_action_006d06d6(0,
        crt_default_actions_0075d9d8) == nullptr);
    const auto saved_count = crt_action_count_0075da5c;
    crt_action_count_0075da5c = 0;
    assert(find_exception_action_006d06d6(crt_default_actions_0075d9d8[0].exception_code,
        crt_default_actions_0075d9d8) == nullptr);
    crt_action_count_0075da5c = saved_count;
}

}
