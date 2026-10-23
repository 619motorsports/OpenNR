#include "main_model_render_selection.h"

namespace nr2003::network {
// Main 004284F0, 25 bytes. Keep unsigned wrap and the single index read.
void* __cdecl model_render_configuration_004284f0(void* state) {
    const auto index = *reinterpret_cast<volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(state) + 8u);
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(
        model_render_configuration_bank_008726f8) + index * 0xe00u);
}
}
