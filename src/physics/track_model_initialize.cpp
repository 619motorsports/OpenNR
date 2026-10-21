#include "track_model_resources.h"
#include "track_startup.h"
#include "pit_lane_query.h"
#include "core/game_main.h"
#include "core/profile_series.h"

namespace nr::physics {
namespace {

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
                     const char* time_key, const char* paint_key) {
    auto& root = slot(group + root_offset);
    auto& time = slot(group + value_offset);
    if (query(root.value, 9, time_key, time) == 1) assign(time.value, nullptr);
    else time.value = nullptr;

    unsigned found = 0;
    for (unsigned candidate = 0; candidate < 3; ++candidate) {
        auto* object = root.value;
        const auto* name = track_model_action_names_0074bab8[candidate];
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
    auto* shared = track_model_shared_00bd786c;
    auto* object = paint.value;
    if (shared == nullptr) {
        if (capture(object, &track_model_shared_00bd786c) != 1)
            track_model_shared_00bd786c = nullptr;
    } else {
        void* temporary;
        if (capture(object, &temporary) == 1) {
            release(temporary);
            auto* current = paint.value;
            auto* value = track_model_shared_00bd786c;
            assign(current, value);
        }
    }
}

}

// NR2003.exe 00536160..00536162.
std::int32_t __thiscall PitLaneMap::count_00536160() {
    return *reinterpret_cast<volatile std::int32_t*>(&value_00);
}

// NR2003.exe 00525510..00525866. Resource lookup success is exactly one.
std::uint32_t __cdecl initialize_track_models_00525510() {
    bool first = false, second = false;
    auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(pit_lane_map_00bdbd98.count_00536160()) - 1u);
    while (index >= 0) {
        auto* segment = pit_lane_map_00bdbd98.segment_00536260(index);
        if (*reinterpret_cast<volatile std::uint8_t*>(segment->unknown_08) == 0) first = true;
        else second = true;
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) - 1u);
    }
    release_track_models_00525870();
    if (static_cast<std::uint8_t>(nr2003::core::mode_0056e2b0()) != 0) return 1;
    using namespace nr2003::core;
    if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) == 0) return 1;
    if (file_change_directory_005cfd14(track_model_directory_0074baec) == 0) return 1;

    auto* group = track_model_groups_00761080;
    for (index = 0; index < track_model_group_count_0040ecf0(); ++index, group += 0x370) {
        const auto* name = track_model_group_names_0071f8d0[index];
        initialize_track_model_group_00525bd0(group, name);
    }
    group = track_model_groups_00761080;
    for (index = 0; index < track_model_group_count_0040ecf0(); ++index, group += 0x370) {
        for (unsigned entry = 0; entry < 48; ++entry) {
            slot(group + 0x11A + entry * 4).value = nullptr;
            slot(group + 0x44 + entry * 4).value = nullptr;
        }
        if (first && *reinterpret_cast<volatile std::uint8_t*>(group) != 0 &&
            load_track_model_resource_005d3eb0(reinterpret_cast<const char*>(group), &slot(group + 0x40).value, 0, 0) == 1)
            initialize_bank(group, 0x40, 0x104, track_model_time_key_0074baf4, track_model_paint_key_0074bb00);
        if (second && *reinterpret_cast<volatile std::uint8_t*>(group + 0x20) != 0 &&
            load_track_model_resource_005d3eb0(reinterpret_cast<const char*>(group + 0x20), &slot(group + 0x116).value, 0, 0) == 1)
            initialize_bank(group, 0x116, 0x1DA, track_model_time_key_0074bb0c, track_model_paint_key_0074bb18);
    }
    return 1;
}

}
