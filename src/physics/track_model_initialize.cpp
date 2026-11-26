#include "track_model_resources.h"
#include "track_startup.h"
#include "pit_lane_query.h"
#include "core/game_main.h"
#include "core/profile_series.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts_startup.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const char* volatile track_model_group_names_0071e8d0[];
extern const char* volatile track_model_action_names_0074ab20[];
extern char track_model_directory_0074ab54[];
extern char track_model_time_key_0074ab5c[];
extern char track_model_paint_key_0074ab68[];
extern char track_model_time_key_0074ab74[];
extern char track_model_paint_key_0074ab80[];
std::uint32_t __cdecl mode_0056ddc0();
void __cdecl release_track_models_00525380();
}

namespace nr::physics {
std::uint32_t __cdecl initialize_track_model_group_005256e0(std::uint8_t*, const char*);
}
#endif

namespace {
using namespace nr::physics;

#if defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::server;
constexpr auto* pit_map = server_zero_state_00760000 + (0x00bdae08 - 0x00760000);
constexpr auto* model_groups = server_zero_state_00760000 + 0xf0;
void* volatile& shared_texture() {
    return *reinterpret_cast<void* volatile*>(server_zero_state_00760000 + (0x00bd68dc - 0x00760000));
}
constexpr auto* group_names = track_model_group_names_0071e8d0;
constexpr auto* action_names = track_model_action_names_0074ab20;
constexpr auto* model_directory = track_model_directory_0074ab54;
constexpr auto* first_time_key = track_model_time_key_0074ab5c;
constexpr auto* first_paint_key = track_model_paint_key_0074ab68;
constexpr auto* second_time_key = track_model_time_key_0074ab74;
constexpr auto* second_paint_key = track_model_paint_key_0074ab80;
constexpr auto initialize_group = nr::physics::initialize_track_model_group_005256e0;
constexpr auto load_resource = load_track_model_resource_005d39c0;
constexpr auto release_models = release_track_models_00525380;
constexpr auto mode = mode_0056ddc0;
auto change_directory(const char* path) { return ::fileChDir(path); }
auto home_directory() { return ::fileGetHomeDir(); }
#else
constexpr auto* model_groups = track_model_groups_00761080;
void* volatile& shared_texture() { return track_model_shared_00bd786c; }
constexpr auto* group_names = track_model_group_names_0071f8d0;
constexpr auto* action_names = track_model_action_names_0074bab8;
constexpr auto* model_directory = track_model_directory_0074baec;
constexpr auto* first_time_key = track_model_time_key_0074baf4;
constexpr auto* first_paint_key = track_model_paint_key_0074bb00;
constexpr auto* second_time_key = track_model_time_key_0074bb0c;
constexpr auto* second_paint_key = track_model_paint_key_0074bb18;
constexpr auto initialize_group = initialize_track_model_group_00525bd0;
constexpr auto load_resource = load_track_model_resource_005d3eb0;
constexpr auto release_models = release_track_models_00525870;
constexpr auto mode = nr2003::core::mode_0056e2b0;
constexpr auto change_directory = nr2003::core::file_change_directory_005cfd14;
constexpr auto home_directory = nr2003::core::file_home_directory_005cfd1a;
#endif

#pragma pack(push, 1)
struct ReferenceSlot {
    void* volatile value;
};
#pragma pack(pop)
static_assert(sizeof(ReferenceSlot) == 4);

ReferenceSlot& slot(std::uint8_t* address) {
    return *reinterpret_cast<ReferenceSlot*>(address);
}

std::int32_t query(void* object, unsigned entry, const char* name, ReferenceSlot& output) {
    using Query = std::int32_t (__thiscall*)(void*, const char*, void* volatile*);
    auto* table = *static_cast<void***>(object);
    return reinterpret_cast<Query>(table[entry])(object, name, &output.value);
}

void assign(void* object, void* value) {
    using Assign = void (__thiscall*)(void*, void*);
    auto* table = *static_cast<void***>(object);
    reinterpret_cast<Assign>(table[0])(object, value);
}

std::int32_t capture(void* object, void* volatile* output) {
    using Capture = std::int32_t (__thiscall*)(void*, void* volatile*);
    auto* table = *static_cast<void***>(object);
    return reinterpret_cast<Capture>(table[1])(object, output);
}

void release(void* object) {
    using Release = void (__thiscall*)(void*);
    auto* table = *static_cast<void***>(object);
    reinterpret_cast<Release>(table[1])(object);
}

void initialize_bank(std::uint8_t* group, unsigned root_offset, unsigned value_offset,
                     const char* time_key, const char* paint_key, void* volatile& temporary) {
    auto& root = slot(group + root_offset);
    auto& time = slot(group + value_offset);
    if (query(root.value, 9, time_key, time) == 1) assign(time.value, nullptr);
    else time.value = nullptr;

    unsigned found = 0;
    for (unsigned candidate = 0; candidate < 3; ++candidate) {
        auto* object = root.value;
        const auto* name = action_names[candidate];
        auto& action = slot(group + value_offset + 8 + found * 4);
        if (query(object, 9, name, action) == 1) {
            assign(action.value, nullptr);
            *reinterpret_cast<volatile std::uint8_t*>(group + value_offset + 16 + found) =
                static_cast<std::uint8_t>(candidate);
            if (++found == 2) break;
        }
    }
    while (found < 2) {
        slot(group + value_offset + 8 + found * 4).value = nullptr;
        *reinterpret_cast<volatile std::uint8_t*>(group + value_offset + 16 + found) = 0xFF;
        ++found;
    }

    auto& paint = slot(group + value_offset + 4);
    if (query(root.value, 10, paint_key, paint) != 1) {
        paint.value = nullptr;
        return;
    }
    auto* shared = shared_texture();
    auto* object = paint.value;
    if (shared == nullptr) {
        if (capture(object, &shared_texture()) != 1)
            shared_texture() = nullptr;
    } else {
        if (capture(object, &temporary) == 1) {
            release(temporary);
            auto* current = paint.value;
            auto* value = shared_texture();
            assign(current, value);
        }
    }
}

}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// server.exe 00525020..00525376.
std::uint32_t __cdecl initialize_track_models_00525020() {
#else
namespace nr::physics {

// NR2003.exe 00536160..00536162.
std::int32_t __thiscall PitLaneMap::count_00536160() {
    return *reinterpret_cast<volatile std::int32_t*>(&value_00);
}

// NR2003.exe 00525510..00525866.
std::uint32_t __cdecl initialize_track_models_00525510() {
#endif
    bool first = false, second = false;
#if defined(NR2003_SERVER_FOREGROUND)
    const auto count = *reinterpret_cast<const volatile std::int32_t*>(pit_map);
#else
    const auto count = pit_lane_map_00bdbd98.count_00536160();
#endif
    auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1u);
    while (index >= 0) {
#if defined(NR2003_SERVER_FOREGROUND)
        const auto* segment = reinterpret_cast<PitLaneSegment*>(
            pit_map + offsetof(PitLaneMap, segments) + static_cast<std::uint32_t>(index) * sizeof(PitLaneSegment));
#else
        const auto* segment = pit_lane_map_00bdbd98.segment_00536260(index);
#endif
        if (*reinterpret_cast<const volatile std::uint8_t*>(segment->unknown_08) == 0) first = true;
        else second = true;
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) - 1u);
    }
    release_models();
    if (static_cast<std::uint8_t>(mode()) != 0) return 1;
    if (change_directory(home_directory()) == 0) return 1;
    if (change_directory(model_directory) == 0) return 1;

    auto* group = model_groups;
    for (index = 0; index < nr::physics::track_model_group_count_0040ecf0(); ++index, group += 0x370) {
        const auto* name = group_names[index];
        initialize_group(group, name);
    }
    group = model_groups;
    // Each bank reuses its own capture slot across groups.
    void* volatile temporary[2];
    for (index = 0; index < nr::physics::track_model_group_count_0040ecf0(); ++index, group += 0x370) {
        for (unsigned entry = 0; entry < 48; ++entry) {
            slot(group + 0x11A + entry * 4).value = nullptr;
            slot(group + 0x44 + entry * 4).value = nullptr;
        }
        if (first && *reinterpret_cast<volatile std::uint8_t*>(group) != 0 &&
            load_resource(reinterpret_cast<const char*>(group), &slot(group + 0x40).value, 0, 0) == 1)
            initialize_bank(group, 0x40, 0x104, first_time_key, first_paint_key, temporary[0]);
        if (second && *reinterpret_cast<volatile std::uint8_t*>(group + 0x20) != 0 &&
            load_resource(reinterpret_cast<const char*>(group + 0x20), &slot(group + 0x116).value, 0, 0) == 1)
            initialize_bank(group, 0x116, 0x1DA, second_time_key, second_paint_key, temporary[1]);
    }
    return 1;
}

}
