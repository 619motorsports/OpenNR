#include "audio_buffer_layout.h"
#include "../network/socket_service.h"

namespace nr2003::menus {

// Main 006C3CA0 and Server 006C37B0 differ only in the spatial IID address.
void __fastcall open_native_audio_buffer_006c3ca0(void* storage, void*, std::uint8_t start, std::uint8_t spatial) {
    detail::open_native_audio_buffer<network::task_rate_005f7c50>(static_cast<AudioBuffer*>(storage), start, spatial);
}

}
