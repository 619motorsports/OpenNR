#include "audio_backend_dispatch.h"

namespace nr2003::menus {

HRESULT __stdcall direct_sound_fallback_0061b830(const GUID* device, IDirectSound** output, IUnknown* outer) {
    return ::DirectSoundCreate(device, output, outer);
}

}
