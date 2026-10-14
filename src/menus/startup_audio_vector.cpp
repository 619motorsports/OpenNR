#include "startup_audio.h"

namespace nr2003::menus {

void __stdcall construct_sound_sample_array_00401fc0(
    void* storage, std::uint32_t stride, std::uint32_t count, void* constructor) {
    if (static_cast<std::int32_t>(count - 1U) < 0) return;

    using Construct = void (__thiscall*)(void*);
    const auto construct = reinterpret_cast<Construct>(constructor);
    auto record = reinterpret_cast<std::uintptr_t>(storage);
    do {
        construct(reinterpret_cast<void*>(record));
        record += stride;
    } while (--count != 0);
}

}
