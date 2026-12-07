#include "../platform/ptr32.h"
#include "wave_input.h"
#include <intrin.h>

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {
using menus::WaveBlock;
using menus::WaveBuffer;
#else
namespace nr2003::menus {
#endif

static __forceinline WaveBuffer* copy_wave_buffer(WaveBuffer* target, const WaveBuffer* source) {
    auto* block = static_cast<const volatile WaveBuffer*>(source)->block;
    static_cast<volatile WaveBuffer*>(target)->block = block;
    if (block) {
        _InterlockedIncrement(reinterpret_cast<volatile long*>(&block->references));
    }
    return target;
}

// The normal and compressed copies publish the block before retaining it.
#if defined(NR2003_SERVER_AUDIO)
__declspec(noinline) WaveBuffer* __fastcall copy_wave_buffer_004edc30(WaveBuffer* target, void*, const WaveBuffer* source) {
    return copy_wave_buffer(target, source);
}

__declspec(noinline) WaveBuffer* __fastcall copy_wave_buffer_004edca0(WaveBuffer* target, void*, const WaveBuffer* source) {
    return copy_wave_buffer(target, source);
}
#else
__declspec(noinline) WaveBuffer* __fastcall copy_wave_buffer_004ee120(WaveBuffer* target, void*, const WaveBuffer* source) {
    return copy_wave_buffer(target, source);
}

__declspec(noinline) WaveBuffer* __fastcall copy_wave_buffer_004ee190(WaveBuffer* target, void*, const WaveBuffer* source) {
    return copy_wave_buffer(target, source);
}
#endif

// Publish the block before retaining it.
#if defined(NR2003_SERVER_AUDIO)
__declspec(noinline) WaveBuffer* __fastcall initialize_wave_buffer_004edcc0(WaveBuffer* target, void*, WaveBlock* block) {
#else
__declspec(noinline) WaveBuffer* __fastcall initialize_wave_buffer_004ee1b0(WaveBuffer* target, void*, WaveBlock* block) {
#endif
    static_cast<volatile WaveBuffer*>(target)->block = block;
    if (block) {
        _InterlockedIncrement(reinterpret_cast<volatile long*>(&block->references));
    }
    return target;
}

// Read the same source byte for each destination, even if they overlap.
#if defined(NR2003_SERVER_AUDIO)
__declspec(noinline) WaveBlock* __fastcall initialize_wave_block_004edce0(WaveBlock* block, void*,
#else
__declspec(noinline) WaveBlock* __fastcall initialize_wave_block_004ee1d0(WaveBlock* block, void*,
#endif
    std::int32_t size, const std::uint8_t* source) {
    volatile auto* header = block;
    header->references = 0;
    header->size = size;
    if (size > 0) {
        const auto begin = nr::platform::ptr_to_u32(block) + 8u;
        auto cursor = begin;
        do {
            if (cursor != 0)
                *reinterpret_cast<volatile std::uint8_t*>(cursor) = *static_cast<const volatile std::uint8_t*>(source);
            ++cursor;
        } while (static_cast<std::int32_t>(cursor - begin) < size);
    }
    return block;
}

}
