#include "sound_dispatch_voice.h"

namespace nr2003::menus {

void* __fastcall clone_callback_voice_source_004f3180(WaveVoice* voice, void*, void* source) {
    void* copy = nullptr;
    if (source) {
        auto** table = *reinterpret_cast<void** volatile*>(source);
        using Clone = void* (__fastcall*)(void*);
        copy = reinterpret_cast<Clone>(table[0])(source);
    }
    static_cast<volatile WaveVoice*>(voice)->unknown_1c = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(copy));
    return copy;
}

WaveVoice* __fastcall clone_callback_voice_004f30e0(WaveVoice* original) {
    auto* source = static_cast<volatile WaveVoice*>(original);
    auto* copy = allocate_callback_voice_004f31f0(0x2e);
    if (copy) {
        auto* fields = static_cast<volatile WaveVoice*>(copy);
        const auto argument = source->argument_04;
        const auto scale = reinterpret_cast<volatile std::uint32_t*>(original)[2];
        fields->argument_04 = argument;
        const auto root_scale = reinterpret_cast<volatile std::uint32_t*>(original)[3];
        reinterpret_cast<volatile std::uint32_t*>(copy)[3] = root_scale;
        auto* block = source->input.block;
        reinterpret_cast<volatile std::uint32_t*>(copy)[2] = scale;
        fields->table = wave_voice_table_006f3938;
        fields->input.block = block;
        if (block) ++*reinterpret_cast<volatile std::uint32_t*>(block);
        auto* data = source->data;
        auto* cursor = source->cursor;
        fields->data = data;
        const auto context = source->unknown_1c;
        fields->cursor = cursor;
        const auto state = source->unknown_20;
        fields->unknown_1c = context;
        const auto output = source->unknown_24;
        fields->unknown_20 = state;
        const auto flag = source->unknown_28;
        fields->unknown_24 = output;
        const auto word_29 = source->unknown_29;
        fields->unknown_28 = flag;
        const auto word_2b = source->unknown_2b;
        fields->unknown_29 = word_29;
        const auto argument_byte = source->argument_2d;
        fields->unknown_2b = word_2b;
        fields->argument_2d = argument_byte;
        fields->table = const_cast<void**>(callback_voice_table_006f3c0c);
    }
    // The native allocation-failure path also calls this method with a null receiver.
    clone_callback_voice_source_004f3180(copy, nullptr, reinterpret_cast<void*>(source->unknown_1c));
    return copy;
}

}
