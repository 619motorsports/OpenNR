#include "audio_list_lifetime.h"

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
