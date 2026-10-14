#include "track_surface_population.h"

namespace nr::physics {

float surface_amplitudes_00bad900[4]{};
float surface_lengths_00ba71c4[4]{};
float surface_next_sample_00ba72ec{};
std::int32_t surface_sample_index_00bb3f5c{};
const std::uint32_t surface_milli_006ea67c = 0x3A83126FU;
const std::uint32_t surface_eighth_006f4614 = 0x3E000000U;
const std::uint32_t surface_epsilon_006f4618 = 0x2EDBE6FFU;
const std::uint32_t surface_limit_006f45dc = 0x3D4CCCCDU;
const std::uint32_t surface_three_quarters_006ed6c8 = 0x3F400000U;
const std::uint32_t surface_quarter_006ea50c = 0x3E800000U;
const std::uint32_t surface_default_record_006f45e0[12] = {
    0, 0, 0, 0, 0x3E4CCCCDU, 0x40000000U, 0x40A00000U, 0x40E00000U,
    0x3ECCCCCDU, 0x41200000U, 0x41C80000U, 0x425C0000U
};

}
