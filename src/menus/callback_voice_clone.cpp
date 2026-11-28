#include "sound_dispatch_voice.h"
#include "wave_voice_fields.h"

namespace nr2003::menus {

void* __fastcall clone_callback_voice_source_004f3180(WaveVoice* voice, void*, void* source) {
    return copy_callback_source_field(voice, source);
}

WaveVoice* __fastcall clone_callback_voice_004f30e0(WaveVoice* original) {
    auto* source = static_cast<volatile WaveVoice*>(original);
    auto* copy = allocate_callback_voice_004f31f0(0x2e);
    if (copy) {
        copy_callback_fields(copy, original, wave_voice_table_006f3938, const_cast<void**>(callback_voice_table_006f3c0c));
    }
    // The native allocation-failure path also calls this method with a null receiver.
    clone_callback_voice_source_004f3180(copy, nullptr, reinterpret_cast<void*>(source->unknown_1c));
    return copy;
}

}
