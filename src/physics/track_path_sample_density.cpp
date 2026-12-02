#include "track_path_sample_density.h"
#include "track_path_geometry_dependencies.h"

namespace nr::physics {

// Main 00525FC0, 5 bytes. CRT entry retains the worker frame.
void __cdecl initialize_track_path_sample_density_00525fc0() {
    initialize_track_path_sample_density_00525fd0();
}

// Main 00525FD0, 19 bytes.
void __cdecl initialize_track_path_sample_density_00525fd0() {
    const float divisor = *reinterpret_cast<const volatile float*>(track_path_constant_006f4a98);
    *reinterpret_cast<volatile float*>(track_path_field_00bd7914) =
        static_cast<float>(static_cast<double>(track_one_006e97d8) / static_cast<double>(divisor));
}

}
