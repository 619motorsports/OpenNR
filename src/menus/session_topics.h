#pragma once

#include <cstdint>

namespace nr2003::core {
extern volatile std::uint32_t session_topic_mask_00898914;
extern char session_topic_key_0073295c[11];
extern char session_topic_section_00732968[5];
extern char session_topic_filename_00732970[9];
extern char session_topic_description_0089e3fa[];

void __cdecl prepare_session_topics_004514d0();
}
