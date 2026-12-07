#include "../platform/msvc_alias.h"
#include "track_model_resource_queries.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "track_model_resources.h"
#endif

namespace {
#pragma pack(push, 1)
struct ModelResourceSlot { void* volatile value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ModelResourceSlot) == 4 && alignof(ModelResourceSlot) == 1), "");
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
constexpr auto* model_groups = server_zero_state_00760000 + (0x007600f0u - 0x00760000u);
}

void* __cdecl track_model_time_or_action_005254f0(
    std::uint32_t index, std::int32_t action, std::uint32_t first_bank) {
    const auto group = reinterpret_cast<std::uintptr_t>(model_groups) + index * 0x370u;
    const auto offset = action < 0 ? (first_bank ? 0x104u : 0x1dau) :
        (first_bank ? 0x10cu : 0x1e2u) + static_cast<std::uint32_t>(action) * 4u;
    return reinterpret_cast<ModelResourceSlot*>(group + offset)->value;
}

void* __cdecl track_model_paint_00525550(std::uint32_t index, std::uint32_t first_bank) {
    const auto group = reinterpret_cast<std::uintptr_t>(model_groups) + index * 0x370u;
    return reinterpret_cast<ModelResourceSlot*>(group + (first_bank ? 0x108u : 0x1deu))->value;
}

void* __cdecl shared_track_model_resource_00525580() {
    return reinterpret_cast<ModelResourceSlot*>(
        server_zero_state_00760000 + (0x00bd68dcu - 0x00760000u))->value;
}
}
#else
namespace nr::physics {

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
#endif
