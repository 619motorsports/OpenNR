#include "audio_startup.h"
#include "../core/task_clock.h"
#include "audio_list_lifetime.h"
#include "../core/crt_startup.h"
#include "audio_channel_lifetime.h"
#include "audio_channel_reconcile.h"

// === src/menus/audio_channel_registration.cpp ===
namespace nr2003::menus {

std::int32_t __cdecl set_audio_requested_mode_004ef760(std::int32_t value) {
    if (value < 0) value = 0;
    else if (value > 3) value = 3;
    audio_requested_mode_00a6c250 = value;
    return value;
}

std::int32_t __cdecl set_audio_channel_mode_004efd10(std::int32_t value) {
    if (value < 0) value = 0;
    else if (value > 2) value = 2;
    audio_channel_mode_00748434 = value;
    return value;
}

std::int32_t __cdecl reset_audio_channel_capacity_004efc60(std::int32_t value) {
    if (value < 0) {
        *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8) = 0;
        *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254) = 0;
        return 0;
    }
    if (value > 64) value = 64;
    *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254) = value;
    *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8) = 0;
    return value;
}

std::int32_t __cdecl register_audio_channel_004ef940(std::int32_t requested, std::uint8_t flag,
    std::int32_t bytes, std::int32_t channels) {
    auto index = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
    if (index >= 256) return -1;
    auto* first = static_cast<volatile AudioChannelRecord*>(&audio_channels_00a68880[index]);
    first->requested_voices = requested;
    if (bytes == 12 && channels == 2) {
        const auto forced = *static_cast<volatile std::int32_t*>(&audio_buffer_override_00a6c258);
        if (forced > 1) {
            bytes = static_cast<std::int32_t>(static_cast<std::uint32_t>(forced) * 6);
            channels = forced;
        } else {
            const auto version = nr2003::core::windows_version_005cfeb2();
            index = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
            if (version == 3) { channels = 3; bytes = 18; }
        }
    }
    auto* record = static_cast<volatile AudioChannelRecord*>(&audio_channels_00a68880[index]);
    *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8) =
        static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
    record->buffer_bytes = bytes;
    record->sample_channels = channels;
    record->flag = flag;
    return index;
}

std::int32_t __cdecl register_audio_special_channel_004ef9e0(std::int32_t requested, std::uint8_t flag,
    std::int32_t bytes, std::int32_t channels) {
    const auto result = register_audio_channel_004ef940(requested, flag, bytes, channels);
    audio_special_channel_0074842c = result;
    return result;
}

}

// === src/menus/audio_channel_pool_initialize.cpp ===
namespace nr2003::menus {

void __fastcall initialize_audio_channel_queue_004f00e0(AudioChannelNodeQueue* storage) {
    initialize_audio_node_queue(*storage);
}

void __cdecl initialize_audio_channel_lists_004ee4f0() {
    initialize_audio_channel_lists<core::register_exit_006c4f40, finalize_audio_channel_nodes_004f00a0,
        finalize_audio_channel_queue_004f00d0>(audio_channels_00a68880, audio_channel_node_pool_00fa2960,
        audio_channel_nodes_once_00fa2959, audio_channel_queue_pool_00fa2c80, audio_channel_queue_once_00fa2c70);
}

}

// === src/menus/audio_channel_lists_startup.cpp ===
namespace nr2003::menus {

// NR2003.exe 004F00A0 and 004F00D0 each contain only one RET byte.
void __cdecl finalize_audio_channel_nodes_004f00a0() {}
void __cdecl finalize_audio_channel_queue_004f00d0() {}

std::int32_t __cdecl register_audio_channel_lists_exit_004ee5f0() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_channel_lists_004ee600);
}

std::int32_t __cdecl start_audio_channel_lists_004ee4e0() {
    initialize_audio_channel_lists_004ee4f0();
    return register_audio_channel_lists_exit_004ee5f0();
}

}

// === src/menus/audio_channel_lists_dispose.cpp ===
namespace nr2003::menus {

AudioChannelNode* __fastcall previous_audio_channel_node_004efd90(AudioChannelNode* storage) {
    return static_cast<volatile AudioChannelNode*>(storage)->previous;
}

void __fastcall release_audio_channel_reference_004f0040(void** input) {
    auto* reference = static_cast<std::uint8_t*>(*static_cast<void* const volatile*>(input));
    if (reference) {
        auto* count = reinterpret_cast<volatile std::uint32_t*>(reference + 4);
        const auto remaining = *count - 1;
        *count = remaining;
        if (!remaining) {
            auto** table = *reinterpret_cast<void** const volatile*>(reference);
            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
            reinterpret_cast<Destroy>(table[0])(reference, nullptr, 1);
        }
    }
}

void __fastcall return_audio_channel_node_004eff70(AudioChannelNodeQueue* storage, void*, AudioChannelNode* node) {
    append_audio_queue_node(*storage, node);
}

void __cdecl dispose_audio_channel_lists_004ee600() {
    dispose_audio_channel_lists<release_audio_channel_reference_004f0040>(audio_channels_00a68880);
}

}

// === src/menus/audio_channel_reconcile_data.cpp ===
namespace nr2003::menus {

std::uint8_t audio_mark_first_buffer_0074842a = 1;
float audio_forced_read_ahead_00748438 = 3.0f;

}
