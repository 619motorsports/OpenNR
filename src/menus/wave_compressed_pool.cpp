#include "wave_compressed.h"

namespace nr2003::menus {

CompressedWavePool* compressed_wave_pool_00acc8ac = nullptr;

// Main 004F0D80..004F0D96 reserves the final link as the empty sentinel.
__declspec(noinline) CompressedWaveState* __cdecl allocate_compressed_state_004f0d80(std::uint32_t) {
    volatile auto* pool = compressed_wave_pool_00acc8ac;
    auto* first = static_cast<CompressedWaveState*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    auto* next = *reinterpret_cast<void* const volatile*>(first);
    pool->first = next;
    return first;
}

// Main 004F0DA0..004F0DB1 publishes the tail before its previous link.
__declspec(noinline) void __cdecl free_compressed_state_004f0da0(CompressedWaveState* state, std::uint32_t) {
    volatile auto* pool = compressed_wave_pool_00acc8ac;
    auto* last = pool->last;
    pool->last = state;
    *reinterpret_cast<CompressedWaveState* volatile*>(last) = state;
}

}

