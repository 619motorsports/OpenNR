#include "track_model_resource_queries.h"
#include "track_model_resources.h"

namespace nr::physics {
#pragma pack(push, 1)
struct ModelResourceSlot { void* volatile value; };
#pragma pack(pop)
static_assert(sizeof(ModelResourceSlot) == 4 && alignof(ModelResourceSlot) == 1);

void* __cdecl acquire_track_model_resource_00525960(
    std::uint32_t resource, std::uint32_t index, std::uint32_t first_bank) {
    const auto group = reinterpret_cast<std::uintptr_t>(track_model_groups_00761080) + index * 0x370u;
    auto* root = reinterpret_cast<ModelResourceSlot*>(group + (first_bank ? 0x40u : 0x116u))->value;
    auto* cache = reinterpret_cast<ModelResourceSlot*>(group + (first_bank ? 0x44u : 0x11au) + resource * 4u);
    if (root == nullptr) {
        cache->value = nullptr;
    } else if (cache->value == nullptr) {
        auto* table = *static_cast<void** volatile*>(root);
        const auto target = reinterpret_cast<void* volatile*>(table)[2];
        reinterpret_cast<std::int32_t (__thiscall*)(void*, void* volatile*)>(target)(root, &cache->value);
    }
    return cache->value;
}

void* __cdecl track_model_time_or_action_005259e0(
    std::uint32_t index, std::int32_t action, std::uint32_t first_bank) {
    const auto group = reinterpret_cast<std::uintptr_t>(track_model_groups_00761080) + index * 0x370u;
    const auto offset = action < 0 ? (first_bank ? 0x104u : 0x1dau) :
        (first_bank ? 0x10cu : 0x1e2u) + static_cast<std::uint32_t>(action) * 4u;
    return reinterpret_cast<ModelResourceSlot*>(group + offset)->value;
}

void* __cdecl track_model_paint_00525a40(std::uint32_t index, std::uint32_t first_bank) {
    const auto group = reinterpret_cast<std::uintptr_t>(track_model_groups_00761080) + index * 0x370u;
    return reinterpret_cast<ModelResourceSlot*>(group + (first_bank ? 0x108u : 0x1deu))->value;
}

void* __cdecl shared_track_model_resource_00525a70() {
    return track_model_shared_00bd786c;
}
}
