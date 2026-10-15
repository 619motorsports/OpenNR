#include "audio_root.h"
#include "audio_buffer_layout.h"

#include <cstdio>
#include <cstring>

namespace nr2003::menus {

bool check_audio_root_voice() {
    bool okay = true;
    auto expect = [&](bool condition, const char* message) {
        if (!condition) {
            std::fputs(message, stderr);
            okay = false;
        }
    };
    alignas(16) std::uint32_t saved_x87[27];
    __asm { fnsave saved_x87 }
    float saved_channels[64];
    std::memcpy(saved_channels, audio_channel_gain_00a57330, sizeof(saved_channels));
    audio_channel_gain_00a57330[5] = 0.5f;
    struct GuardedVoice { std::uint32_t before; std::uint8_t bytes[0x160]; std::uint32_t after; } guarded;
    std::memset(&guarded, 0xa5, sizeof(guarded));
    guarded.before = 0x13579bdf;
    guarded.after = 0x2468ace0;
    auto word = [&](std::uint32_t offset, std::uint32_t value) { std::memcpy(guarded.bytes + offset, &value, 4); };
    auto read = [&](std::uint32_t offset) { std::uint32_t value; std::memcpy(&value, guarded.bytes + offset, 4); return value; };
    AudioRoot root{};
    root.gain = 0.25f;
    void* input = guarded.bytes;
    word(0x24, 5);
    word(0x20, 0x3f400000);
    std::uint8_t original[sizeof(guarded.bytes)];
    const std::uint16_t controls[] = {0x007f, 0x027f, 0x037f};
    const std::uint8_t flags[] = {0, 1};
    for (const auto control : controls) {
        __asm { fldcw control }
        for (const auto flag : flags) {
            guarded.bytes[0x153] = flag;
            std::memcpy(original, guarded.bytes, sizeof(original));
            dispatch_audio_root_voice_004f3470(&root, nullptr, &input);
            expect(read(0x3c) == (flag ? 0x3e800000 : 0x3f800000), "Audio root voice gain differs.\n");
            expect(read(0x2c) == (flag ? 0x3dc00000 : 0x3ec00000), "Audio root voice volume differs.\n");
            expect(read(0x40) == 0x3f800000 && read(0x44) == 0, "Audio root voice rate or pan differs.\n");
            for (std::uint32_t index = 0; index < sizeof(original); ++index) {
                if ((index >= 0x2c && index < 0x30) || (index >= 0x3c && index < 0x48)) continue;
                expect(guarded.bytes[index] == original[index], "Audio root voice changed another byte.\n");
            }
        }
    }
    float listener[31]{};
    listener[22] = listener[26] = listener[30] = 1;
    root.listener = listener;
    float pose[6]{};
    struct { std::uint32_t unused[3]; float distance; } source{{0, 0, 0}, 20};
    word(8, static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&source)));
    word(0x14, static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pose)));
    word(0x14e, 0);
    guarded.bytes[0x152] = 0;
    guarded.bytes[0x153] = 1;
    for (const auto control : controls) {
        __asm { fldcw control }
        for (std::uint32_t item = 0; item < 6; ++item) {
            for (std::uint32_t index = 22; index < 31; ++index) listener[index] = 0;
            listener[22] = listener[26] = listener[30] = 1;
            if (item == 5) {
                listener[22] = listener[26] = 0;
                listener[23] = 1;
                listener[25] = -1;
            }
            root.offset = item == 3 || item == 4 ? 1.0f : 0.0f;
            pose[0] = item == 0 || item == 4 ? 0.0f : (item == 2 ? -10.0f : 10.0f);
            pose[1] = pose[2] = pose[4] = pose[5] = 0;
            if (item == 4) pose[2] = 10;
            pose[3] = item == 2 ? 174.0f : 0.0f;
            source.distance = item == 2 ? 5.0f : 20.0f;
            std::memcpy(original, guarded.bytes, sizeof(original));
            dispatch_audio_root_voice_004f3470(&root, nullptr, &input);
            expect(read(0x3c) == (item == 4 ? 0x3aa3d70a : 0x3e800000), "Audio root spatial gain differs.\n");
            const std::uint32_t volume = item == 2 ? 0x3cc00000 : (item == 4 ? 0x39f5c28f : 0x3dc00000);
            expect(read(0x2c) == volume, "Audio root spatial volume differs.\n");
            expect(read(0x40) == (item == 2 ? 0x40000000 : 0x3f800000), "Audio root spatial rate differs.\n");
            const auto pan = read(0x44);
            const bool expected_pan = item == 5 ? (pan & 0x80000000) && (pan & 0x7fffffff) && (pan & 0x7f800000) != 0x7f800000 : pan == 0;
            expect(expected_pan, "Audio root spatial transformed-Y pan differs.\n");
            for (std::uint32_t index = 0; index < sizeof(original); ++index) {
                if ((index >= 0x2c && index < 0x30) || (index >= 0x3c && index < 0x48)) continue;
                expect(guarded.bytes[index] == original[index], "Audio root spatial changed another byte.\n");
            }
        }
    }
    void* empty = nullptr;
    dispatch_audio_root_voice_004f3470(nullptr, nullptr, &empty);
    expect(empty == nullptr, "Audio root null dispatch changed its input.\n");
    root.group = 1;
    word(0x48, 2);
    std::memcpy(original, guarded.bytes, sizeof(original));
    dispatch_audio_root_voice_004f3470(&root, nullptr, &input);
    expect(read(0x2c) == 0 && read(0x3c) == 0, "Audio root group rejection did not clear both gains.\n");
    for (std::uint32_t index = 0; index < sizeof(original); ++index) {
        if ((index >= 0x2c && index < 0x30) || (index >= 0x3c && index < 0x40)) continue;
        expect(guarded.bytes[index] == original[index], "Audio root group rejection changed another byte.\n");
    }
    expect(guarded.before == 0x13579bdf && guarded.after == 0x2468ace0, "Audio root voice guard differs.\n");
    std::memcpy(audio_channel_gain_00a57330, saved_channels, sizeof(saved_channels));
    __asm { frstor saved_x87 }
    return okay;
}

}
