#include "audio_backend_two.h"
#include "wave_factory.h"

namespace nr2003::menus {

void __cdecl delete_no_track_object_00401cf0(void* object) {
    if (object) mem_free_005cfccc(object);
}

}
