#include "audio_backend_two.h"
#include "wave_factory.h"

namespace nr2003::menus {
// Main 00401CF0..00401D01 retains the original free argument/return packet.
#pragma optimize("gt", on)
__declspec(noinline) void __cdecl delete_no_track_object_00401cf0(void* volatile argument) {
    void* const object = argument;
    if (object != nullptr) mem_free_005cfccc(object);
}
#pragma optimize("", on)
}
