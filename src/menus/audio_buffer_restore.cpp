#include "audio_buffer_layout.h"

namespace nr2003::menus {

void __fastcall restore_native_audio_buffer_006c4200(void* storage) {
    detail::restore_native_audio_buffer<open_native_audio_buffer_006c3ca0>(static_cast<AudioBuffer*>(storage));
}

}
