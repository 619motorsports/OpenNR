#include "audio_backend_dispatch.h"

namespace nr2003::menus {

ListenerSnapshot listener_snapshot_00f9ddbc{};
std::int32_t listener_mode_00748430 = 2;
float audio_volume_00748504 = 1.0f;
float audio_volume_applied_00748508 = 1.0f;
std::uint32_t audio_min_rate_0075ca34 = 100;
std::uint32_t audio_max_rate_0075ca38 = 100000;
const GUID direct_sound_class_006fc530 = {0xD8F1EEE0, 0xF634, 0x11CF,
    {0x87, 0x00, 0x00, 0xA0, 0x24, 0x5D, 0x91, 0x8B}};
const GUID direct_sound_iid_006fb220 = {0x279AFA83, 0x4981, 0x11CE,
    {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}};
const GUID vendor_audio_iid_006fc550 = {0xFB80D1E0, 0x98D3, 0x11D1,
    {0x90, 0xFB, 0x00, 0x60, 0x08, 0xA1, 0xF4, 0x41}};
const std::uint64_t audio_volume_threshold_006f3c68 = 0x3DDB7CDFD9D7BDBBULL;
const std::uint64_t audio_volume_scale_006ee688 = 0x408F400000000000ULL;

}
