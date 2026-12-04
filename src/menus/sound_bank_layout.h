#pragma once

#include <cstdint>
#include <cstddef>

namespace nr2003::menus {

#pragma pack(push, 1)
struct SoundBuffer {
    const void* const* table;
    std::uint32_t decoder_kind;
    std::uint8_t unknown_08[12];
    void* decoder;
};
struct SoundBufferPair { SoundBuffer buffers[2]; };
struct SoundSample {
    char filename[64];
    SoundBufferPair buffer_pairs[2];
    std::uint32_t value_a0;
    std::uint32_t value_a4;
    std::uint32_t value_a8;
    std::uint32_t value_ac;
    std::uint32_t value_b0;
    void* resource;
    std::uint8_t flag_b8;
    std::uint32_t index;
};
struct SoundBank {
    SoundSample samples[32];
    SoundSample* ordered_samples[32];
    std::int32_t sample_count;
    std::uint32_t values_1824[2];
    std::uint32_t values_182c[8];
    std::uint32_t values_184c[8];
    std::uint32_t values_186c[4];
    std::int32_t version;
};
#pragma pack(pop)
static_assert(sizeof(SoundBuffer) == 0x18);
static_assert(offsetof(SoundBuffer, decoder) == 0x14);
static_assert(sizeof(SoundSample) == 0xBD);
static_assert(offsetof(SoundSample, buffer_pairs) == 0x40);
static_assert(offsetof(SoundSample, value_a0) == 0xA0);
static_assert(offsetof(SoundSample, resource) == 0xB4);
static_assert(offsetof(SoundSample, flag_b8) == 0xB8);
static_assert(offsetof(SoundSample, index) == 0xB9);
static_assert(sizeof(SoundBank) == 0x1880);
static_assert(offsetof(SoundBank, ordered_samples) == 0x17A0);
static_assert(offsetof(SoundBank, sample_count) == 0x1820);
static_assert(offsetof(SoundBank, values_1824) == 0x1824);
static_assert(offsetof(SoundBank, values_182c) == 0x182C);
static_assert(offsetof(SoundBank, values_184c) == 0x184C);
static_assert(offsetof(SoundBank, values_186c) == 0x186C);
static_assert(offsetof(SoundBank, version) == 0x187C);

}
