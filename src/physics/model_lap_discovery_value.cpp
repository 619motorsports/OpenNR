#include "model_lap_discovery_value.h"

namespace nr::physics {
// Main 005443E0, 15 bytes. The output can alias the receiver.
std::uint32_t __fastcall read_model_lap_value_005443e0(void* object,void*,void* output) {
    auto* words=static_cast<volatile std::uint32_t*>(object);
    *static_cast<volatile std::uint32_t*>(output)=words[9];
    return words[8];
}
}
