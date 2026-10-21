#include "session_topics.h"

namespace nr2003::core {
// Main 00898914..00898917 starts as one zero-filled mask word.
volatile std::uint32_t session_topic_mask_00898914{};
char session_topic_key_0073295c[11] = "topic_mask";
char session_topic_section_00732968[5] = "SPCC";
char session_topic_filename_00732970[9] = "core.ini";
}
