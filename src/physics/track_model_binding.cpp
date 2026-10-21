#include "track_model_binding.h"
#include "track_model_resources.h"

namespace nr::physics {
#pragma pack(push, 1)
struct ModelBindingWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(ModelBindingWord) == 4 && alignof(ModelBindingWord) == 1);

void __fastcall initialize_track_model_binding_0051fdc0(
    std::uint8_t* model, void*, std::uint8_t* parent, std::uint32_t index) {
    const auto mode = static_cast<std::int32_t>(reinterpret_cast<ModelBindingWord*>(model + 0xc6)->value);
    reinterpret_cast<ModelBindingWord*>(model + 0x1d)->value = index;
    reinterpret_cast<ModelBindingWord*>(model + 0xbe)->value = reinterpret_cast<std::uintptr_t>(parent);
    reinterpret_cast<ModelBindingWord*>(model + 0x5e)->value = reinterpret_cast<std::uintptr_t>(model);
    reinterpret_cast<ModelBindingWord*>(model + 0x2d)->value = 0;
    reinterpret_cast<ModelBindingWord*>(model + 0x21)->value = 0;
    if (mode < 2) reinterpret_cast<ModelBindingWord*>(model + 0xc6)->value = 0;
    const auto initial = reinterpret_cast<ModelBindingWord*>(model + 0x19)->value;
    reinterpret_cast<ModelBindingWord*>(model + 0x15)->value = initial;
    reinterpret_cast<ModelBindingWord*>(model + 0xc2)->value = 0;
    const auto first_bank = *reinterpret_cast<volatile std::uint8_t*>(parent + 0xfe) != 0;
    const auto group_address = reinterpret_cast<std::uintptr_t>(track_model_groups_00761080) + index * 0x370u;
    auto* group = reinterpret_cast<std::uint8_t*>(group_address);
    if (reinterpret_cast<ModelBindingWord*>(group + (first_bank ? 0x40 : 0x116))->value != 0) {
        reinterpret_cast<ModelBindingWord*>(model + 0xc2)->value = group_address;
    }
}
}
