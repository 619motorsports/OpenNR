#pragma once
#include <cstdint>

namespace nr::physics {
extern std::uint32_t default_model_word_00b70db0;
}

namespace nr2003::network {
extern std::uint32_t recording_end_address_00b70db8;
std::uint32_t __cdecl previous_record_00501ee0(std::uint32_t address);
}
