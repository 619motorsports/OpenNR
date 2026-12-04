#include "wave_input.h"

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {
using menus::WaveBuffer;

bool __cdecl open_wave_memory_004ed950(const WaveBuffer* buffer, HMMIO* output) {
#else
namespace nr2003::menus {

bool __cdecl open_wave_memory_004ede40(const WaveBuffer* buffer, HMMIO* output) {
#endif
    MMIOINFO info{};
    info.pchBuffer = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(buffer->block) + 8);
    info.cchBuffer = buffer->block ? buffer->block->size : 0;
    info.fccIOProc = 0x204D454D;
    *output = ::mmioOpenA(nullptr, &info, 0);
    return *output != nullptr;
}

#if defined(NR2003_SERVER_AUDIO)
void __cdecl close_wave_memory_004edc10(HMMIO* handle) {
#else
void __cdecl close_wave_memory_004ee100(HMMIO* handle) {
#endif
    if (*handle) { ::mmioClose(*handle, 0); *handle = nullptr; }
}

}
