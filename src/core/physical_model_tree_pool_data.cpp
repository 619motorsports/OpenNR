#include "physical_model_tree_cleanup.h"

namespace nr2003::core {
// Native loader-zero ranges; qualified bounds are recorded in the private packet.
volatile std::uint8_t physical_model_tree_guard_00fa9d1a{};
alignas(32) std::uint8_t physical_model_tree_cells_00fa9d60[0x4800]{};
PhysicalModelTreePool physical_model_tree_pool_00fae560{};
}
