#include "audio_backend_two.h"

namespace nr2003::menus {

BackendTwoPoolStorage backend_two_storage_00acc98c{};
IDirectSound* backend_two_sound_00acc9a8 = nullptr;
IDirectSoundBuffer* backend_two_primary_00acc9ac = nullptr;
IDirectSound3DListener* backend_two_listener_00acc9b0 = nullptr;
AudioBackend* backend_two_current_00acc9b4 = nullptr;
std::uint32_t backend_two_references_00acc9b8 = 0;

}
