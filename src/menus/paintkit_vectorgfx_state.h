#pragma once

#include "paintkit_play50_router.h"

#include <vector>

namespace nr2003::paintkit::vectorgfx {

using Word = std::uint32_t;

struct VectorStyleState {
    std::vector<Word> primary_colors{0};
    std::vector<Word> secondary_colors{0};
    Word primary_option = 0;
    float offset_x = 0;
    float offset_y = 0;
};

bool receiveVectorStyle(VectorStyleState& state, const play50::Packet& packet, Word& result);

} // namespace nr2003::paintkit::vectorgfx
