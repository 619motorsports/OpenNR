#include "audio_buffer_layout.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_audio_buffer_leaf() {
    alignas(16) std::uint32_t saved_x87[27];
    __asm { fnsave saved_x87 }
    const auto saved_min = audio_min_rate_0075ca34;
    const auto saved_max = audio_max_rate_0075ca38;
    set_audio_rate_limits_006c3b10(100, 100000);
    struct GuardedBuffer { std::uint32_t before; AudioBuffer buffer; std::uint32_t after; } guarded;
    std::memset(&guarded, 0xa5, sizeof(guarded));
    guarded.before = 0x13579bdf;
    guarded.after = 0x2468ace0;
    auto& buffer = guarded.buffer;
    const auto original = buffer;
    assert(audio_buffer_voice_slot_004f42f0(&buffer) == reinterpret_cast<std::uint8_t*>(&buffer) + 4);
    mark_audio_buffer_004f4300(&buffer);
    const auto* raw = reinterpret_cast<const std::uint8_t*>(&buffer);
    for (std::uint32_t index = 0; index < sizeof(buffer); ++index) assert(raw[index] == (index == 0x1c ? 1 : 0xa5));
    assert(guarded.before == 0x13579bdf && guarded.after == 0x2468ace0);
    buffer = original;
    assert(audio_buffer_ready_004f4310(&buffer) == 1);
    assert(accept_audio_buffer_gain_004f4320(&buffer, nullptr, -123.0f) == 1);
    restore_audio_buffer_base_006c4940(&buffer);
    assert(std::memcmp(&buffer, &original, sizeof(buffer)) == 0);

    struct ScalarCase { std::uint32_t bits; std::uint32_t rate; std::int32_t pan; };
    const ScalarCase cases[] = {
        {0x00000000,100,0}, {0x80000000,100,0}, {0x3f800000,0,10000},
        {0x3f000000,11025,5000}, {0x3e800000,5512,2500}, {0x40000000,44100,10000},
        {0x40a00000,100000,10000}, {0xbf800000,100000,-10000},
        {0xc0000000,100000,-10000}, {0x7f800000,100,0}, {0x7fa12345,100,0}};
    const std::uint16_t controls[] = {0x007f,0x027f,0x037f};
    for (const auto control : controls) {
        __asm { fldcw control }
        for (const auto& item : cases) {
            float input;
            std::memcpy(&input, &item.bits, 4);
            assert(convert_audio_rate_006c3b30(input) == item.rate);
            assert(convert_audio_pan_006c3bb0(input) == item.pan);
        }
        struct RelativeCase { std::uint32_t input; std::uint32_t result; };
        const RelativeCase relative[] = {{0x3f800000,0x3f800000},{0x3f000000,0x3f000000},
            {0x40000000,0x40000000},{0x00000000,0x3b949b93},{0xbf800000,0x40911fed}};
        for (const auto& item : relative) {
            std::memcpy(&buffer.rate, &item.input, 4);
            const float result = static_cast<float>(audio_buffer_relative_rate_004f4330(&buffer));
            std::uint32_t bits;
            std::memcpy(&bits, &result, 4);
            assert(bits == item.result);
            const auto base = audio_buffer_base_rate_006c4950(&buffer);
            std::memcpy(&bits, &base, 4);
            assert(bits == item.input);
        }
    }
    assert(guarded.before == 0x13579bdf && guarded.after == 0x2468ace0);
    set_audio_rate_limits_006c3b10(saved_min, saved_max);
    __asm { frstor saved_x87 }
}

}
