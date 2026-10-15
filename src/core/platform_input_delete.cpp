#include "platform_input.h"
#include "../menus/audio_backend_two.h"

namespace nr2003::core {

// NR2003.exe 005D3120, 32 bytes. EDX is unused by the original thiscall entry.
PlatformInputDevice* __fastcall delete_input_device_005d3120(PlatformInputDevice* device, void*, std::uint8_t flags) {
    *reinterpret_cast<void* const* volatile*>(device->storage) = input_device_table_006f85cc;
    if (flags & 1) menus::delete_no_track_object_00401cf0(device);
    return device;
}

// NR2003.exe 005D3140, 30 bytes.
PlatformInputContext* __fastcall delete_input_context_005d3140(PlatformInputContext* context, void*, std::uint8_t flags) {
    context->dispose_005d2350();
    if (flags & 1) menus::delete_no_track_object_00401cf0(context);
    return context;
}

}
