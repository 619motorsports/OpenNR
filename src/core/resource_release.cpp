#include "car_resources.h"

namespace nr2003 {
namespace core {

bool __cdecl release_resource_005d3e60(ReferenceResource* resource) {
    auto& references = *reinterpret_cast<volatile std::int32_t*>(&resource->references);
    const auto remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(references) - 1u);
    references = remaining;
    if (remaining < 1) {
        using Destroy = void (__thiscall*)(ReferenceResource*, std::uint32_t);
        reinterpret_cast<Destroy>(resource->table[0])(resource, 1);
        return true;
    }
    return false;
}

bool __cdecl release_resource_005d3e90(ReferenceResource* resource) {
    auto& references = *reinterpret_cast<volatile std::int32_t*>(&resource->references);
    const auto remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(references) - 1u);
    references = remaining;
    if (remaining < 1) {
        using Destroy = void (__thiscall*)(ReferenceResource*, std::uint32_t);
        reinterpret_cast<Destroy>(resource->table[0])(resource, 1);
        return true;
    }
    return false;
}

}
}
