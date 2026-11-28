#include "ogl_configuration_construct.h"

namespace nr::graphics {

// Loader-zero configuration state; the timer starts at 10079F40.
alignas(4) std::uint8_t ogl_configuration_10079ed0[0x6c];
// 1016D960, 1016D964 and 1016D968 are loader-zero mask words.
alignas(4) std::uint8_t ogl_configuration_masks_1016d960[12]{};

// rend_ogl.dll 10066158..1006615B. Following zero alignment and doubles are separate.
const std::uint32_t ogl_configuration_table_10066158[1] = {
    reinterpret_cast<std::uint32_t>(&delete_ogl_configuration_1001cf40)
};

}
