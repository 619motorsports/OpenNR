#include "wave_compressed.h"
#include <intrin.h>

namespace nr2003::menus {

using nr2003::core::divide_signed64_006c6b50;

// Main 004F0BA0 / Server 004F06B0. The size home holds the return count during the copy.
#pragma runtime_checks("", off)
__declspec(noinline) std::uint32_t __cdecl read_compressed_callback_004f0ba0(
    void*, std::uint32_t, std::uint32_t, CompressedWaveState*) {
    using Word = std::uint32_t;
    auto* const homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word state = homes[3];
    auto* const block = *reinterpret_cast<WaveBlock* const volatile*>(state);
    std::int32_t size = 0;
    if (block) {
        auto& refs = static_cast<volatile WaveBlock*>(block)->references;
        const auto count = refs;
        size = static_cast<volatile WaveBlock*>(block)->size;
        refs = count + 1;
        const auto remaining = refs - 1;
        refs = remaining;
        if (!remaining) {
            dispose_wave_block_004f0f90(block);
            mem_free_005cfccc(block);
        }
    }
    if (size <= 0) return 0;

    const auto high = *reinterpret_cast<const volatile Word*>(state + 0x2e4);
    const auto low = *reinterpret_cast<const volatile Word*>(state + 0x2e0);
    const auto element_size = homes[1];
    const auto offset = (static_cast<std::uint64_t>(high) << 32) | low;
    const auto available = static_cast<std::int64_t>(static_cast<std::uint64_t>(size) - offset);
    const auto count = divide_signed64_006c6b50(available, element_size);
    const auto requested = homes[2];
    homes[1] = count < requested ? static_cast<Word>(count) : requested;

    if (block) ++static_cast<volatile WaveBlock*>(block)->references;
    const auto bytes = homes[1] * element_size;
    const auto source = reinterpret_cast<Word>(block) + 8u + low;
    const auto destination = homes[0];
    __movsd(reinterpret_cast<unsigned long*>(destination),
        reinterpret_cast<const unsigned long*>(source), bytes / 4);
    const auto whole = bytes & ~3u;
    __movsb(reinterpret_cast<unsigned char*>(destination + whole),
        reinterpret_cast<const unsigned char*>(source + whole), bytes & 3u);
    if (block) {
        auto& refs = static_cast<volatile WaveBlock*>(block)->references;
        const auto remaining = refs - 1;
        refs = remaining;
        if (!remaining) mem_free_005cfccc(block);
    }

    auto* const position = reinterpret_cast<volatile Word*>(homes[3] + 0x2e0);
    const auto prior_low = position[0];
    const auto prior_high = position[1];
    const auto next_low = prior_low + bytes;
    position[0] = next_low;
    position[1] = prior_high + static_cast<Word>(next_low < prior_low);
    return homes[1];
}

// Main 004F0C90..004F0D36. End-relative seeks subtract the requested offset.
__declspec(noinline) std::int32_t __cdecl seek_compressed_callback_004f0c90(
    CompressedWaveState*, std::int64_t, std::int32_t) {
    using Word = std::uint32_t;
    auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word state = homes[0];
    const Word block = *reinterpret_cast<const volatile Word*>(state);
    std::int32_t size = 0;
    if (block != 0) {
        const Word references = *reinterpret_cast<const volatile Word*>(block);
        size = *reinterpret_cast<const volatile std::int32_t*>(block + 4u);
        *reinterpret_cast<volatile Word*>(block) = references + 1u;
    }
    if (block != 0) {
        const Word remaining = *reinterpret_cast<const volatile Word*>(block) - 1u;
        *reinterpret_cast<volatile Word*>(block) = remaining;
        if (remaining == 0) mem_free_005cfccc(reinterpret_cast<void*>(block));
    }
    if (size <= 0) return -1;
    const Word origin = homes[3];
    Word low;
    Word high;
    if (origin == 0) {
        low = homes[1];
        high = homes[2];
    } else if (origin == 1) {
        const Word prior_low = *reinterpret_cast<const volatile Word*>(state + 0x2e0u);
        const Word requested_low = homes[1];
        const Word requested_high = homes[2];
        low = prior_low + requested_low;
        const Word prior_high = *reinterpret_cast<const volatile Word*>(state + 0x2e4u);
        high = prior_high + requested_high + static_cast<Word>(low < prior_low);
    } else if (origin == 2) {
        const Word requested_low = homes[1];
        const Word requested_high = homes[2];
        const Word total = static_cast<Word>(size);
        low = total - requested_low;
        high = 0u - requested_high - static_cast<Word>(total < requested_low);
    } else {
        return -1;
    }
    if (high != 0 || low > static_cast<Word>(size)) return -1;
    *reinterpret_cast<volatile Word*>(state + 0x2e0u) = low;
    *reinterpret_cast<volatile Word*>(state + 0x2e4u) = high;
    return 0;
}
#pragma runtime_checks("", restore)

}

