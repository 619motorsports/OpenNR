#include "audio_backend_two.h"

namespace nr2003::menus {

void* const backend_two_table_006f3c70[5] = {
    reinterpret_cast<void*>(release_backend_two_004f3d20),
    reinterpret_cast<void*>(create_backend_two_buffer_004f3db0),
    reinterpret_cast<void*>(update_backend_two_listener_004f3e10),
    reinterpret_cast<void*>(commit_backend_two_listener_004f3f90),
    reinterpret_cast<void*>(destroy_backend_two_004f4250)
};
void* const audio_backend_base_table_006ff9b4[5] = {
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(destroy_audio_backend_base_006c3990)
};
const GUID listener_iid_006fb200 = {0x279AFA84, 0x4981, 0x11CE,
    {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}};

}
