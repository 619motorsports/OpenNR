#include "audio_root.h"

namespace nr2003::menus {

void* const audio_root_table_006f3c40[1] = {
    reinterpret_cast<void*>(destroy_audio_root_004f3810)
};
AudioRootPoolStorage audio_root_storage_00acc8b8{};
AudioRootPool* audio_root_pool_00acc8b0 = nullptr;
AudioRoot* audio_root_current_00a6bfe8 = nullptr;
std::int32_t audio_channel_count_00a6c1f8 = 0;
std::uint8_t audio_started_00a6c240 = 0;
AudioBackend* audio_backend_00a6c244 = nullptr;
std::int32_t audio_mode_00a6c24c = 0;
std::int32_t audio_requested_mode_00a6c250 = 0;

}
