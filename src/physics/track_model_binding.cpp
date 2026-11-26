#include "track_model_binding.h"
#include "track_model_resources.h"

namespace nr::physics {
void __fastcall initialize_track_model_binding_0051fdc0(
    std::uint8_t* model, void*, std::uint8_t* parent, std::uint32_t index) {
    track_model_detail::initialize_binding(model, parent, index, track_model_groups_00761080);
}
}
