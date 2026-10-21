#include "session_model_lifecycle.h"
#include "game_session_lifecycle.h"
#include "game_server_track_reset_startup.h"

namespace nr2003::core {
namespace {
void clear_marks(volatile std::uint32_t* marks) {
    for (unsigned i = 0; i != 8; ++i) marks[i] = 0;
}

void reset_pool(volatile std::uint32_t* marks, volatile std::uint8_t* used,
                volatile std::int32_t& first_free) {
    clear_marks(marks);
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(marks);
    for (std::int32_t i = 0; i != 32; ++i) {
        if (bytes[i] == 0) {
            used[i] = 0;
            if (first_free > i) first_free = i;
        }
    }
}

void reset_model_pools() {
    reset_pool(session_model_primary_marks_00d775a8, session_model_primary_used_00d77588,
               session_model_primary_free_00d775c8);
    reset_pool(session_model_secondary_marks_00d7cb00, session_model_secondary_used_00d7cae0,
               session_model_secondary_free_00d7cb20);
    clear_marks(session_model_record_marks_00d7b770);
    auto* marks = reinterpret_cast<volatile std::uint8_t*>(session_model_record_marks_00d7b770);
    for (std::int32_t i = 0; i != 32; ++i) {
        if (marks[i] == 0) {
            if (session_model_record_used_00d7b750[i] != 0) {
                auto* record = reinterpret_cast<SessionModelRecord*>(session_model_records_00d77610 + i * 0x20a);
                release_session_model_record_00584de0(record);
            }
            session_model_record_used_00d7b750[i] = 0;
            if (session_model_record_free_00d7b790 > i) session_model_record_free_00d7b790 = i;
        }
    }
}
}

// Main 005852A0..005853B8.
std::uint32_t __cdecl begin_session_models_005852a0() {
    session_model_count_00d7cb2c = 0;
    reset_model_pools();
    if (begin_session_model_service_005867a0() != 1) {
        end_session_model_service_005867b0();
        return 0;
    }
    initialize_track_reset_descriptor_005bea40(session_model_primary_descriptor_00d77368, 1024.0F, 25.0F, 9, 0);
    initialize_track_reset_descriptor_005bea40(session_model_secondary_descriptor_00d775e8, 128.0F, 300.0F, 17, 1);
    return 1;
}

// Main 005853C0..00585492.
void __cdecl end_session_models_005853c0() {
    reset_model_pools();
    end_session_model_service_005867b0();
    session_model_count_00d7cb2c = 0;
}
}
