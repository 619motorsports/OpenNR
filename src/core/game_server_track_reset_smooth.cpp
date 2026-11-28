#include "game_server_track_reset.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using namespace nr2003::core;

Word read_channels(Byte* channels, volatile Word* homes) {
    auto* first = reinterpret_cast<volatile Word*>(homes[0]);
    *first = server_packet_field<Word>(channels, 0x494);
    const auto second_value = server_packet_field<Word>(channels, 0x498);
    auto* second = reinterpret_cast<volatile Word*>(homes[1]);
    *second = second_value;
    return second_value;
}

void blend_channel(Byte* model, unsigned output, unsigned gain, long double input) {
    const auto& current = server_packet_field<float>(model, output);
    input = binding_subtract_float(input, current);
    input = binding_multiply_float(input, server_packet_field<float>(model, gain));
    binding_store_float(model + output, binding_add_float(input, current));
}

template<class ReadChannels>
void smooth_channels(Byte* model, ReadChannels read) {
    blend_channel(model, 0x19b6, 0x19b2, binding_load_float(server_packet_field<float>(model, 0x18b2)));
    blend_channel(model, 0x19ce, 0x19ca, binding_load_float(server_packet_field<float>(model, 0x1876)));
    blend_channel(model, 0x19da, 0x19d6, binding_load_float(server_packet_field<float>(model, 0x188e)));

    constexpr float minimum_speed = 0x1.0624dep-10f;
    constexpr float half = 0.5f;
    constexpr float channel_scale = 0x1.db1b64p-21f;
    auto input = 0.0L;
    if (binding_compare_float(binding_load_float(server_packet_field<float>(model, 0x560)),
                              minimum_speed) == X87Order::greater) {
        float channels[2];
        read(model + 0xc, channels + 1, channels);
        input = binding_multiply_float(binding_load_float(channels[0]), half);
        input = binding_multiply_float(binding_add_float(input, channels[1]), channel_scale);
    }
    blend_channel(model, 0x19c2, 0x19be, input);
}
}

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
// Server 0051B8F0 reloads the second output pointer after writing the first.
__declspec(noinline) std::uint32_t __fastcall read_track_reset_channels_0051b8f0(
    void* channel, void*, void* first, void* second) {
    __asm__ volatile("" : : "m"(first), "m"(second));
    auto* homes = static_cast<Byte*>(__builtin_frame_address(0)) + 8;
    return read_channels(static_cast<Byte*>(channel), reinterpret_cast<volatile Word*>(homes));
}

// Server 0052D6C0.
void __fastcall smooth_track_reset_0052d6c0(void* model) {
    smooth_channels(static_cast<Byte*>(model), [](Byte* channel, void* spin, void* steer) {
        read_track_reset_channels_0051b8f0(channel, nullptr, spin, steer);
    });
}
}
#else
namespace nr2003::core {
// Main 0051BDE0 uses the actual two caller argument words.
__declspec(noinline) std::uint32_t __thiscall TrackResetChannels::read_0051bde0(void* first, void* second) {
    __asm__ volatile("" : : "m"(first), "m"(second));
    auto* homes = static_cast<Byte*>(__builtin_frame_address(0)) + 8;
    return read_channels(reinterpret_cast<Byte*>(this), reinterpret_cast<volatile Word*>(homes));
}

// Main 0052DBB0.
void __thiscall TrackInitialModel::smooth_0052dbb0() {
    smooth_channels(reinterpret_cast<Byte*>(this), [](Byte* channel, void* spin, void* steer) {
        reinterpret_cast<TrackResetChannels*>(channel)->read_0051bde0(spin, steer);
    });
}
}
#endif
