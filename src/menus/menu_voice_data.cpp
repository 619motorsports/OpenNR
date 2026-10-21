#include "menu_voice_lifecycle.h"
#include "audio_tick.h"

namespace nr2003::network {
// Main loader-zero range: 20-byte header followed by 1,024 slots of 347 bytes.
unsigned char session_reference_pool_header_00a6fee0[355348] = {};
unsigned char session_reference_pool_slot_00ac6af4[4] = {};
}
namespace nr2003::menus {
extern const std::uint8_t audio_voice_duration_sentinel_006f3a2c[4] = {0, 0, 0x80, 0xbf};
void* const menu_voice_table_006f3a30[1] = {reinterpret_cast<void*>(delete_menu_voice_004f0ab0)};
void* const menu_voice_base_table_006f3a34[1] = {reinterpret_cast<void*>(delete_menu_voice_base_004f0ae0)};
}
