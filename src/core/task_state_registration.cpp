#include "task_state_exchange.h"

namespace nr2003::core {
namespace {
volatile TaskStateRegistration& registration(std::uint32_t index) {
    const auto base = reinterpret_cast<std::uint32_t>(task_state_registrations_00f72358);
    return *reinterpret_cast<volatile TaskStateRegistration*>(base + index * 13u);
}
}

// NR2003.exe 005F8B10, 34 bytes. The native loop initializes all 64 packed records.
void __cdecl initialize_task_states_005f8b10() {
    for (unsigned index = 0; index < 64; ++index) {
        auto& record = task_state_registrations_00f72358[index];
        record.name = task_state_unregistered_00755cc4;
        record.read = nullptr;
        record.release = nullptr;
        record.active = 0;
    }
}

// NR2003.exe 005F8B50, 48 bytes.
void __cdecl register_task_state_005f8b50(std::uint32_t index, const char* name, TaskStateRead read, TaskStateRelease release) {
    auto& record = registration(index);
    record.name = name;
    record.read = read;
    record.release = release;
    record.active = 0;
}

// NR2003.exe 005F8B80, 41 bytes. The two native text owners remain distinct.
void __cdecl unregister_task_state_005f8b80(std::uint32_t index) {
    auto& record = registration(index);
    record.name = task_state_unregistered_00755cd4;
    record.read = nullptr;
    record.release = nullptr;
    record.active = 0;
}

}
