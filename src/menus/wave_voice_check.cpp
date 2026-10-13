#include "wave_voice.h"

#include <cassert>
#include <cmath>
#include <cstring>
#include <limits>

namespace nr2003::menus {

void check_wave_voice() {
    WaveVoice voice;
    std::memset(&voice, 0xA5, sizeof(voice));
    const float inputs[] = {-1.0f, 0.0f, 0.25f, 1.0f, 2.0f};
    const float scales[] = {0.0f, 0.0f, 0.25f, 1.0f, 1.0f};
    const float roots[] = {0.0f, 0.0f, 5.0f, 10.0f, 10.0f};
    for (unsigned i = 0; i < 5; ++i) {
        set_voice_scale_004ecfc0(&voice, nullptr, inputs[i]);
        assert(voice.scale == scales[i]);
        assert(voice.root_scale == roots[i]);
    }
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(&voice);
    for (unsigned i = 0; i < sizeof(voice); ++i)
        if (i < 8 || i >= 0x10) assert(bytes[i] == 0xA5);
    set_voice_scale_004ecfc0(&voice, nullptr, -0.0f);
    assert(std::signbit(voice.scale) && std::signbit(voice.root_scale));
    set_voice_scale_004ecfc0(&voice, nullptr, std::numeric_limits<float>::infinity());
    assert(voice.scale == 1.0f && voice.root_scale == 10.0f);
    set_voice_scale_004ecfc0(&voice, nullptr, -std::numeric_limits<float>::infinity());
    assert(voice.scale == 0.0f && voice.root_scale == 0.0f);
    set_voice_scale_004ecfc0(&voice, nullptr, std::numeric_limits<float>::quiet_NaN());
    assert(std::isnan(voice.scale) && std::isnan(voice.root_scale));

    struct Link { Link* next; };
    Link end{}, second{&end}, first{&second};
    WaveVoicePool pool{&first, &end};
    auto* saved = wave_voice_pool_00a57430;
    wave_voice_pool_00a57430 = &pool;
    assert(allocate_wave_voice_004f2190(0x2E) == reinterpret_cast<WaveVoice*>(&first));
    assert(pool.first == &second && pool.last == &end);
    assert(allocate_wave_voice_004f2190(0) == reinterpret_cast<WaveVoice*>(&second));
    assert(pool.first == &end && pool.last == &end);
    assert(allocate_wave_voice_004f2190(0x2E) == nullptr);
    assert(pool.first == &end && pool.last == &end);
    wave_voice_pool_00a57430 = saved;
}

}
