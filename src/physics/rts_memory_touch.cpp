#include "rts_custom_memory.h"
#include "network/crc32.h"

namespace nr::physics {

std::uint32_t rts_memory_touch_enabled_1003df58{};
std::int32_t rts_memory_region_count_1003df5c{};
RtsMemoryRegionRecord rts_memory_regions_1003df60[512]{};
RtsMemoryTouchStats rts_memory_initial_touch_stats_1003ef64{};
RtsMemoryTouchStats rts_memory_incremental_touch_stats_1003ef70{};

// rts.dll 1000C8F0, 51 bytes.
void __cdecl rts_memory_initialize_touch_1000c8f0() {
    *reinterpret_cast<volatile std::uint32_t*>(&rts_memory_touch_enabled_1003df58) = 1;
    rts_memory_initial_touch_stats_1003ef64.pages = 0;
    rts_memory_initial_touch_stats_1003ef64.tick_low = 0;
    rts_memory_initial_touch_stats_1003ef64.tick_high = 0;
    rts_memory_incremental_touch_stats_1003ef70.pages = 0;
    rts_memory_incremental_touch_stats_1003ef70.tick_low = 0;
    rts_memory_incremental_touch_stats_1003ef70.tick_high = 0;
    rts_memory_touch_1000c940(true);
}

// rts.dll 1000C930, 11 bytes.
void __cdecl rts_memory_stop_touch_1000c930() {
    *reinterpret_cast<volatile std::uint32_t*>(&rts_memory_touch_enabled_1003df58) = 0;
}

// rts.dll 1000C940, 444 bytes. Every discarded byte read is an actual page touch.
void __cdecl rts_memory_touch_1000c940(bool initial) {
    const auto start = nr2003::network::rdtsc_10012f00();
    const auto first = *reinterpret_cast<volatile std::uint8_t*>(&initial);
    std::uint32_t begin = 0x400000;
    std::uint32_t limit = 0;
    if (first == 0) {
        const auto count = *reinterpret_cast<volatile std::int32_t*>(&rts_memory_region_count_1003df5c);
        if (count != 0) {
            const auto index = static_cast<std::uint32_t>(count) - 1u;
            const auto bytes = rts_memory_regions_1003df60[index].bytes;
            const auto address = rts_memory_regions_1003df60[index].base;
            begin = bytes + address;
        }
        limit = 0x100000;
    }
    rts_memory_query_regions_1000c830(nullptr, rts_memory_regions_1003df60,
        &rts_memory_region_count_1003df5c, limit, 512,
        reinterpret_cast<void*>(begin), reinterpret_cast<void*>(0x80000000));
    nr2003::network::rdtsc_10012f00();
    const auto count = *reinterpret_cast<volatile std::int32_t*>(&rts_memory_region_count_1003df5c);
    std::uint32_t pages = 0;
    if (count > 0) {
        const auto first_address = rts_memory_regions_1003df60[0].base;
        volatile std::uint32_t cache[16];
        for (auto& slot : cache) slot = first_address;
        std::uint32_t leading = 0;
        std::uint32_t trailing = 15;
        for (std::int32_t index = 0; index < count; ++index) {
            const auto bytes = rts_memory_regions_1003df60[index].bytes;
            pages += static_cast<std::uint32_t>(static_cast<std::int32_t>(bytes) / 4096);
            auto address = rts_memory_regions_1003df60[index].base;
            const auto end = address + bytes;
            while (address < end) {
                const auto older = cache[trailing];
                ++trailing;
                const auto old_byte = *reinterpret_cast<const volatile std::uint8_t*>(older);
                const auto newer = cache[leading];
                const auto new_byte = *reinterpret_cast<const volatile std::uint8_t*>(newer);
                (void)old_byte;
                (void)new_byte;
                if (trailing >= 16) trailing = 0;
                if (++leading >= 16) leading = 0;
                cache[leading] = address;
                address += 0x1000;
            }
        }
        for (std::uint32_t left = 16; left != 0; --left) {
            const auto older = cache[trailing];
            ++trailing;
            const auto old_byte = *reinterpret_cast<const volatile std::uint8_t*>(older);
            const auto newer = cache[leading];
            const auto new_byte = *reinterpret_cast<const volatile std::uint8_t*>(newer);
            (void)old_byte;
            (void)new_byte;
            if (trailing >= 16) trailing = 0;
            if (++leading >= 16) leading = 0;
        }
    }
    const auto stop = nr2003::network::rdtsc_10012f00();
    const auto current = *reinterpret_cast<volatile std::uint8_t*>(&initial);
    auto* stats = &rts_memory_incremental_touch_stats_1003ef70;
    if (current != 0) {
        *reinterpret_cast<volatile std::int32_t*>(&rts_memory_region_count_1003df5c) = 0;
        stats = &rts_memory_initial_touch_stats_1003ef64;
    }
    const auto previous_pages = stats->pages;
    if (static_cast<std::int32_t>(pages) > previous_pages) stats->pages = static_cast<std::int32_t>(pages);
    const auto previous_high = stats->tick_high;
    const auto elapsed = stop - start;
    const auto high = static_cast<std::uint32_t>(elapsed >> 32);
    const auto low = static_cast<std::uint32_t>(elapsed);
    if (high > previous_high || (high == previous_high && low > stats->tick_low)) {
        stats->tick_low = low;
        stats->tick_high = high;
    }
}

}
