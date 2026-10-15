#include "audio_registration_state.h"

namespace nr2003::menus {

AudioChannelList audio_registration_lists_00a6bfb8[3]{};
AudioRegistrationNodePool audio_registration_node_pool_00fa5d40{};
std::uint8_t audio_registration_nodes_once_00fa5d30 = 0;
AudioReferenceRingNode audio_registration_ring_00a6bff0[64]{};
AudioReferenceRingNode audio_completed_ring_00a6bd80[64]{};
AudioReferenceRingNode* audio_completed_head_00a6bf80 = nullptr;
AudioReferenceRingNode* audio_completed_tail_00a6bf84 = nullptr;
AudioReferenceRingNode* audio_registration_head_00a6c1f0 = nullptr;
AudioReferenceRingNode* audio_registration_tail_00a6c1f4 = nullptr;

}
