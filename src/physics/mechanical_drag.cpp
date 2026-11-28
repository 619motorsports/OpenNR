#include "mechanical_drag.h"

namespace nr::physics {
const float surface_drag[20] = {
    0.0025f, 0.0025f, 0.0025f, 0.0025f, 0.0025f, 0.04f, 0.02f, 0.3f, 0.3f, 0.01f,
    0.01f, 0.1f, 0.06f, 0.03f, 0.04f, 0.04f, 0.01f, 0.01f, 0.02f, 0.02f
};
const float surface_speed_drag[20] = {
    7e-7f, 7e-7f, 7e-7f, 1e-6f, 7e-7f, 4e-6f, 2e-6f, 1.5e-5f, 1.5e-5f, 3e-5f,
    1e-6f, 1e-5f, 6e-6f, 3e-6f, 4e-6f, 4e-6f, 1e-6f, 1e-6f, 2e-6f, 2e-6f
};

}
