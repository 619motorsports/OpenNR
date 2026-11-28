#include "wave_compressed_lifetime.h"
#include "wave_voice_pool.h"

namespace nr2003::menus {


void __cdecl initialize_compressed_pool_004f0b10() {
    initialize_wave_pool_links<sizeof(CompressedWaveState)>(compressed_wave_storage_00ac6af8);
}

void __cdecl bind_compressed_pool_004f0b90() {
    compressed_wave_pool_00acc8ac = &compressed_wave_storage_00ac6af8.pool;
}

}
