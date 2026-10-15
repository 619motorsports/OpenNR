#include "audio_channel_lifetime.h"

namespace nr2003::menus {

AudioChannelNodePool audio_channel_node_pool_00fa2960{};
AudioChannelQueuePool audio_channel_queue_pool_00fa2c80{};
std::uint8_t audio_channel_nodes_once_00fa2959 = 0;
std::uint8_t audio_channel_queue_once_00fa2c70 = 0;

}
