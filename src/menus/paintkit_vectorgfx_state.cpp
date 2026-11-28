#include "paintkit_vectorgfx_state.h"

#include <cstring>

namespace nr2003::paintkit::vectorgfx {
namespace {

void replace_colors(std::vector<Word>& colors, Word count, const Word* source) {
    if (!source) return;
    colors.resize(count + 1u);
    for (auto index = static_cast<std::int32_t>(count - 1u); index >= 0; --index)
        colors[static_cast<Word>(index) + 1] = source[index];
}

float real(Word bits) {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

} // namespace

bool receiveVectorStyle(VectorStyleState& state, const play50::Packet& packet, Word& result) {
    if (packet.size < sizeof packet) return false;
    const auto* words = reinterpret_cast<const Word*>(&packet + 1);
    const auto count = (packet.size - sizeof packet) / sizeof(Word);
    switch (packet.id) {
        case 0x9dd2: return true; // 0x10001C52
        case 0x9dd3: // 0x10001C6E
            if (count >= 1) state.primary_colors[0] = words[0];
            return true;
        case 0x9dd4: // 0x10001C78
            if (count >= 1) state.secondary_colors[0] = words[0];
            return true;
        case 0x9dd5: // 0x10001C85
            if (count < 3) return true;
            result = state.primary_option;
            if (static_cast<std::int32_t>(words[2]) > 0) state.primary_option = words[2];
            replace_colors(state.primary_colors, words[0], reinterpret_cast<const Word*>(words[1]));
            return true;
        case 0x9dd6: // 0x10001D3E
            if (count >= 2)
                replace_colors(state.secondary_colors, words[0], reinterpret_cast<const Word*>(words[1]));
            return true;
        case 0x9dd9: // 0x10001F8F
            if (count >= 2) {
                state.offset_x = real(words[0]);
                state.offset_y = real(words[1]);
            }
            return true;
        case 0x9de2: // 0x10001D2E
            result = state.primary_option;
            return true;
        default: return false;
    }
}

} // namespace nr2003::paintkit::vectorgfx
