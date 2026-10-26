#include "wave_input.h"

namespace nr2003::menus {

// Main 004EE120..004EE132 captures the block before publishing the copy.
__declspec(noinline) WaveBuffer* __fastcall copy_wave_buffer_004ee120(WaveBuffer* target, void*, const WaveBuffer* source) {
    auto* block = static_cast<const volatile WaveBuffer*>(source)->block;
    static_cast<volatile WaveBuffer*>(target)->block = block;
    if (block) {
        volatile auto* owned = block;
        owned->references = owned->references + 1u;
    }
    return target;
}

// Main 004EE190..004EE1A2 retains the same reference-count operation.
__declspec(noinline) WaveBuffer* __fastcall copy_wave_buffer_004ee190(WaveBuffer* target, void*, const WaveBuffer* source) {
    auto* block = static_cast<const volatile WaveBuffer*>(source)->block;
    static_cast<volatile WaveBuffer*>(target)->block = block;
    if (block) {
        volatile auto* owned = block;
        owned->references = owned->references + 1u;
    }
    return target;
}

// Main 004EE1B0..004EE1C0 publishes the block before its reference increment.
__declspec(noinline) WaveBuffer* __fastcall initialize_wave_buffer_004ee1b0(WaveBuffer* target, void*, WaveBlock* block) {
    static_cast<volatile WaveBuffer*>(target)->block = block;
    if (block) {
        volatile auto* owned = block;
        owned->references = owned->references + 1u;
    }
    return target;
}

// Main 004EE1D0..004EE20A repeats one source byte, including overlapping reads.
__declspec(noinline) WaveBlock* __fastcall initialize_wave_block_004ee1d0(WaveBlock* block, void*,
    std::int32_t size, const std::uint8_t* source) {
    volatile auto* header = block;
    header->references = 0;
    header->size = size;
    if (size > 0) {
        const auto begin = reinterpret_cast<std::uint32_t>(block) + 8u;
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
