#include "session_model_lifecycle.h"
#include "game_session_lifecycle.h"
#include "game_server_track_reset_startup.h"

namespace nr2003 {
namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto release_record = server::release_session_model_record_005848f0;
constexpr auto begin_service = server::begin_session_model_service_005862b0;
constexpr auto end_service = server::end_session_model_service_005862c0;
#else
constexpr auto release_record = core::release_session_model_record_00584de0;
constexpr auto begin_service = core::begin_session_model_service_005867a0;
constexpr auto end_service = core::end_session_model_service_005867b0;
#endif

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

void reset_record_pool(volatile std::uint32_t* record_marks, volatile std::uint8_t* used,
                       volatile std::int32_t& first_free, std::uint8_t* records) {
    clear_marks(record_marks);
    auto* marks = reinterpret_cast<volatile std::uint8_t*>(record_marks);
    for (std::int32_t i = 0; i != 32; ++i) {
        if (marks[i] == 0) {
            if (used[i] != 0) {
                auto* record = reinterpret_cast<core::SessionModelRecord*>(records + i * 0x20a);
                release_record(record);
            }
            used[i] = 0;
            if (first_free > i) first_free = i;
        }
    }
}

bool begin_model_service() {
    if (begin_service() == 1) return true;
    end_service();
    return false;
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
template<class T = std::uint8_t>
T* model_storage(std::uint32_t address) {
    return reinterpret_cast<T*>(server_zero_state_00760000 + (address - 0x00760000));
}

void reset_model_pools() {
    stage_provider_00584fb0();
    reset_record_pool(model_storage<std::uint32_t>(0x00d7a7e0), model_storage(0x00d7a7c0),
                      *model_storage<std::int32_t>(0x00d7a800), model_storage(0x00d76680));
}
}

// Server 00584DB0..00584EC8.
std::uint32_t __cdecl begin_session_models_00584db0() {
    *model_storage<volatile std::uint32_t>(0x00d7bb9c) = 0;
    reset_model_pools();
    if (!begin_model_service()) return 0;
    initialize_track_reset_descriptor_005be550(model_storage(0x00d763d8), 1024.0F, 25.0F, 9, 0);
    initialize_track_reset_descriptor_005be550(model_storage(0x00d76658), 128.0F, 300.0F, 17, 1);
    return 1;
}

// Server 00584ED0..00584FA2.
void __cdecl end_session_models_00584ed0() {
    reset_model_pools();
    end_service();
    *model_storage<volatile std::uint32_t>(0x00d7bb9c) = 0;
}

// Server 00584FB0..00585016.
void __cdecl stage_provider_00584fb0() {
    reset_pool(model_storage<std::uint32_t>(0x00d76618), model_storage(0x00d765f8),
               *model_storage<std::int32_t>(0x00d76638));
    reset_pool(model_storage<std::uint32_t>(0x00d7bb70), model_storage(0x00d7bb50),
               *model_storage<std::int32_t>(0x00d7bb90));
}
}
#else
namespace core {
namespace {
void reset_model_pools() {
    stage_provider_005854a0();
    reset_record_pool(session_model_record_marks_00d7b770, session_model_record_used_00d7b750,
                      session_model_record_free_00d7b790, session_model_records_00d77610);
}
}

// Main 005852A0..005853B8.
std::uint32_t __cdecl begin_session_models_005852a0() {
    session_model_count_00d7cb2c = 0;
    reset_model_pools();
    if (!begin_model_service()) return 0;
    initialize_track_reset_descriptor_005bea40(session_model_primary_descriptor_00d77368, 1024.0F, 25.0F, 9, 0);
    initialize_track_reset_descriptor_005bea40(session_model_secondary_descriptor_00d775e8, 128.0F, 300.0F, 17, 1);
    return 1;
}

// Main 005853C0..00585492.
void __cdecl end_session_models_005853c0() {
    reset_model_pools();
    end_service();
    session_model_count_00d7cb2c = 0;
}

// Main 005854A0..00585506.
void __cdecl stage_provider_005854a0() {
    reset_pool(session_model_primary_marks_00d775a8, session_model_primary_used_00d77588,
               session_model_primary_free_00d775c8);
    reset_pool(session_model_secondary_marks_00d7cb00, session_model_secondary_used_00d7cae0,
               session_model_secondary_free_00d7cb20);
}
}
#endif
}
