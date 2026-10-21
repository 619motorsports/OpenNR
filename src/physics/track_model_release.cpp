#include "track_model_resources.h"
#include "track_startup.h"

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

void release_reference(void* object) {
    if (object == nullptr) return;
    using Release = void (__thiscall*)(void*);
    auto* table = *static_cast<void***>(object);
    reinterpret_cast<Release>(table[1])(object);
}

void release_bank(std::uint8_t* bank) {
    for (unsigned index = 0; index < 48; ++index) {
        auto& entry = slot(bank + index * 4);
        release_reference(entry.value);
        entry.value = nullptr;
    }
}

}

// NR2003.exe 0040ECF0..0040ECF5.
std::int32_t __cdecl track_model_group_count_0040ecf0() {
    return 11;
}

// NR2003.exe 00525870..00525954. Clear each slot after its release callback.
void __cdecl release_track_models_00525870() {
    std::int32_t index = 0;
    auto* group = track_model_groups_00761080;
    while (index < track_model_group_count_0040ecf0()) {
        release_bank(group + 0x44);
        release_reference(slot(group + 0x40).value);
        slot(group + 0x40).value = nullptr;
        for (unsigned offset = 0x104; offset <= 0x110; offset += 4)
            slot(group + offset).value = nullptr;
        release_bank(group + 0x11A);
        release_reference(slot(group + 0x116).value);
        slot(group + 0x116).value = nullptr;
        for (unsigned offset = 0x1DA; offset <= 0x1E6; offset += 4)
            slot(group + offset).value = nullptr;
        ++index;
        group += 0x370;
    }
    release_reference(track_model_shared_00bd786c);
    track_model_shared_00bd786c = nullptr;
}

}
