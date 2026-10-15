#include "audio_root_registry.h"

namespace nr2003::menus {

AudioRoot** __fastcall initialize_audio_root_reference_004f0060(
    AudioRoot** output, void*, AudioRoot* const* input) {
    auto* root = *static_cast<AudioRoot* const volatile*>(input);
    *static_cast<AudioRoot* volatile*>(output) = root;
    if (root) {
        auto* count = &static_cast<volatile AudioRoot*>(root)->references;
        *count = *count + 1;
    }
    return output;
}

void __fastcall release_audio_reference_004c0e30(void* storage) {
    auto* root = static_cast<volatile AudioRoot*>(storage);
    const auto remaining = root->references - 1;
    root->references = remaining;
    if (!remaining) {
        auto** table = root->table;
        using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
        reinterpret_cast<Destroy>(table[0])(storage, nullptr, 1);
    }
}

AudioRoot** __fastcall create_audio_root_reference_006c4990(AudioRoot** output, void*,
    const float* listener, std::uint32_t list, std::uint32_t group, float gain, float offset) {
    *static_cast<AudioRoot* volatile*>(output) = nullptr;
    auto* root = allocate_audio_root_004f33b0(24);
    if (root) {
        root = initialize_audio_root_004f3360(root, nullptr, listener, group, gain, offset);
        if (root) {
            auto* state = static_cast<volatile AudioRoot*>(root);
            const auto count = state->references;
            *static_cast<AudioRoot* volatile*>(output) = root;
            const auto first = count + 1;
            state->references = first;
            const auto retained = first + 1;
            state->references = retained;
            const auto remaining = retained - 1;
            state->references = remaining;
            if (!remaining) {
                auto** table = state->table;
                using Destroy = AudioRoot* (__fastcall*)(AudioRoot*, void*, std::uint8_t);
                reinterpret_cast<Destroy>(table[0])(root, nullptr, 1);
            }
            register_audio_root_004eeac0(output, list);
        }
    }
    return output;
}

}
