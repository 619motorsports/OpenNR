#pragma once

#include <cstddef>
#include <cstdint>
#include <mutex>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace nr::platform {

// -----------------------------------------------------------------------------
// Thread-safe 32-bit compressed-pointer / handle table for LP64 targets.
//
// On ILP32 (sizeof(void*) == 4):
//   ptr_to_u32 / u32_to_ptr are zero-cost reinterpret_casts.
//
// On LP64 (sizeof(void*) == 8):
//   - nullptr <-> 0
//   - Small integer sentinels (< 0x10000) round-trip verbatim without table
//     insertion (preserves MAKEINTRESOURCEA, special Win32 handles, etc.)
//   - Real 64-bit pointers map to stable 32-bit tokens in [0x00010000, 0x7FFFFFFF]
//     via a sharded mutex-protected table so raw-offset byte buffers in
//     nr2003_recovered can store 4-byte pointer tokens safely on x86_64 & arm64.
// -----------------------------------------------------------------------------

namespace detail {

inline constexpr std::uint32_t kPtr32SentinelLimit = 0x00010000u;
inline constexpr std::uint32_t kPtr32TokenBase     = 0x00010000u;
inline constexpr std::uint32_t kPtr32TokenMax      = 0x7FFFFFFFu;
inline constexpr std::size_t   kPtr32NumShards     = 16u;

class Ptr32Table {
public:
    static Ptr32Table& instance() {
        static Ptr32Table table;
        return table;
    }

    std::uint32_t encode(const void* ptr) {
        const auto addr = reinterpret_cast<std::uintptr_t>(ptr);
        if (addr < kPtr32SentinelLimit) {
            return static_cast<std::uint32_t>(addr);
        }

        const std::size_t shard_idx = shard_for(addr);
        Shard& shard = shards_[shard_idx];
        std::lock_guard<std::mutex> lock(shard.mutex);

        const auto it = shard.addr_to_slot.find(addr);
        if (it != shard.addr_to_slot.end()) {
            return make_token(shard_idx, it->second);
        }

        std::uint32_t slot = 0;
        if (!shard.free_slots.empty()) {
            slot = shard.free_slots.back();
            shard.free_slots.pop_back();
            shard.slots[slot] = const_cast<void*>(ptr);
        } else {
            slot = static_cast<std::uint32_t>(shard.slots.size());
            const std::uint64_t token64 =
                static_cast<std::uint64_t>(kPtr32TokenBase) +
                static_cast<std::uint64_t>(slot) * kPtr32NumShards +
                static_cast<std::uint64_t>(shard_idx);
            if (token64 > kPtr32TokenMax) {
                return 0u;
            }
            shard.slots.push_back(const_cast<void*>(ptr));
        }

        shard.addr_to_slot.emplace(addr, slot);
        return make_token(shard_idx, slot);
    }

    void* decode(std::uint32_t token) const {
        if (token < kPtr32SentinelLimit) {
            return reinterpret_cast<void*>(static_cast<std::uintptr_t>(token));
        }
        if (token > kPtr32TokenMax) {
            return nullptr;
        }

        const std::uint32_t rel = token - kPtr32TokenBase;
        const std::size_t shard_idx = static_cast<std::size_t>(rel % kPtr32NumShards);
        const std::uint32_t slot = rel / static_cast<std::uint32_t>(kPtr32NumShards);

        const Shard& shard = shards_[shard_idx];
        std::lock_guard<std::mutex> lock(shard.mutex);
        if (slot >= shard.slots.size()) {
            return nullptr;
        }
        return shard.slots[slot];
    }

    void release(const void* ptr) {
        const auto addr = reinterpret_cast<std::uintptr_t>(ptr);
        if (addr < kPtr32SentinelLimit) {
            return;
        }
        const std::size_t shard_idx = shard_for(addr);
        Shard& shard = shards_[shard_idx];
        std::lock_guard<std::mutex> lock(shard.mutex);

        const auto it = shard.addr_to_slot.find(addr);
        if (it == shard.addr_to_slot.end()) {
            return;
        }
        const std::uint32_t slot = it->second;
        shard.addr_to_slot.erase(it);
        if (slot < shard.slots.size()) {
            shard.slots[slot] = nullptr;
            shard.free_slots.push_back(slot);
        }
    }

private:
    struct Shard {
        mutable std::mutex mutex;
        std::unordered_map<std::uintptr_t, std::uint32_t> addr_to_slot;
        std::vector<void*> slots;
        std::vector<std::uint32_t> free_slots;
    };

    static std::size_t shard_for(std::uintptr_t addr) noexcept {
        // Mix bits above typical 16-byte heap alignment.
        std::size_t h = static_cast<std::size_t>(addr >> 4);
        h ^= (h >> 16);
        return h & (kPtr32NumShards - 1u);
    }

    static std::uint32_t make_token(std::size_t shard_idx, std::uint32_t slot) noexcept {
        return kPtr32TokenBase +
               slot * static_cast<std::uint32_t>(kPtr32NumShards) +
               static_cast<std::uint32_t>(shard_idx);
    }

    Shard shards_[kPtr32NumShards];
};

} // namespace detail

template <typename T, std::enable_if_t<std::is_pointer_v<T>, int> = 0>
inline std::uint32_t ptr_to_u32(T ptr) {
    if constexpr (sizeof(void*) == 4) {
        return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(ptr));
    } else {
        return detail::Ptr32Table::instance().encode(
            reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(ptr)));
    }
}

inline std::uint32_t ptr_to_u32(std::nullptr_t) noexcept {
    return 0u;
}

template <typename T = void>
inline T* u32_to_ptr(std::uint32_t token) {
    if constexpr (sizeof(void*) == 4) {
        return reinterpret_cast<T*>(static_cast<std::uintptr_t>(token));
    } else {
        return reinterpret_cast<T*>(detail::Ptr32Table::instance().decode(token));
    }
}

template <typename Fn>
inline Fn u32_to_fn(std::uint32_t token) {
    if constexpr (sizeof(void*) == 4) {
        return reinterpret_cast<Fn>(static_cast<std::uintptr_t>(token));
    } else {
        return reinterpret_cast<Fn>(detail::Ptr32Table::instance().decode(token));
    }
}

inline void ptr32_release(const void* ptr) {
    if constexpr (sizeof(void*) != 4) {
        detail::Ptr32Table::instance().release(ptr);
    }
}

} // namespace nr::platform
