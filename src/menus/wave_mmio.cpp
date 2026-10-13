#include "wave_input.h"

namespace nr2003::menus {

bool __cdecl open_wave_memory_004ede40(const WaveBuffer* buffer, HMMIO* output) {
    MMIOINFO info{};
    info.pchBuffer = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(buffer->block) + 8);
    info.cchBuffer = buffer->block ? buffer->block->size : 0;
    info.fccIOProc = 0x204D454D;
    *output = ::mmioOpenA(nullptr, &info, 0);
    return *output != nullptr;
}
void __cdecl close_wave_memory_004ee100(HMMIO* handle) {
    if (*handle) { ::mmioClose(*handle, 0); *handle = nullptr; }
}

}
