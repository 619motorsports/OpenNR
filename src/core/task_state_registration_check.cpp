#include "task_state_exchange.h"
#include <cstdio>
#include <cstring>

namespace nr2003::core {

bool check_task_state_registration() {
    auto* records = const_cast<TaskStateRegistration*>(task_state_registrations_00f72358);
    std::uint8_t saved[sizeof(task_state_registrations_00f72358)], expected[sizeof(saved)]{};
    std::memcpy(saved, records, sizeof(saved));
    std::memset(records, 0xa5, sizeof(saved));
    for (unsigned index = 0; index < 64; ++index) {
        const char* name = task_state_unregistered_00755cc4;
        std::memcpy(expected + index * 13, &name, 4);
    }
    initialize_task_states_005f8b10();
    bool passed = std::memcmp(records, expected, sizeof(saved)) == 0;
    for (unsigned index = 0; index < 64; ++index) {
        auto* record = reinterpret_cast<std::uint8_t*>(records) + index * 13;
        std::memset(record, 0xa5, 13);
        const char* name = index & 1 ? game_foreground_begin_text_0074fe54 : game_foreground_end_text_0074fe58;
        register_task_state_005f8b50(index, name, nullptr, nullptr);
        std::memcpy(expected + index * 13, &name, 4);
        passed = (std::memcmp(records, expected, sizeof(saved)) == 0) && passed;
        std::memset(record, 0xa5, 13);
        unregister_task_state_005f8b80(index);
        name = task_state_unregistered_00755cd4;
        std::memcpy(expected + index * 13, &name, 4);
        passed = (std::memcmp(records, expected, sizeof(saved)) == 0) && passed;
    }
    std::memset(records, 0xa5, sizeof(saved));
    std::memset(expected, 0xa5, sizeof(expected));
    for (unsigned index = 0; index < 30; ++index) {
        const char* name = task_state_unregistered_00755cd4;
        std::memset(expected + index * 13, 0, 13);
        std::memcpy(expected + index * 13, &name, 4);
    }
    destroy_game_states_0059dc30();
    passed = (std::memcmp(records, expected, sizeof(saved)) == 0) && passed;
    std::memcpy(records, saved, sizeof(saved));
    if (!passed) std::fprintf(stderr, "Task state registration changed an unexpected record byte.\n");
    return passed;
}

}
