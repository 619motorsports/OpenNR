#include "paintkit_play50_range.h"

#include <algorithm>
#include <cstring>
#include <limits>

namespace nr2003::paintkit::play50 {
namespace {

std::uint32_t range_capacity(std::uint32_t size, std::uint32_t capacity) noexcept {
    if (capacity != 0 && capacity < size) return capacity;
    return size == (std::numeric_limits<std::uint32_t>::max)() ? 0 : size + 1;
}

} // namespace

// 10005BC0 and 10005E00.
ArchiveRange::ArchiveRange(const std::byte* input, std::uint32_t size, std::uint32_t capacity)
    : input_(input), size_(size), capacity_(range_capacity(size, capacity)),
      storage_(capacity_ ? new std::byte[capacity_] : nullptr) {}

std::uint32_t ArchiveRange::resident() const noexcept { // 10005EA0
    return loaded_ - head_;
}

std::uint32_t ArchiveRange::writable() const noexcept {
    return capacity_ ? capacity_ - resident() - 1 : 0;
}

const std::byte* ArchiveRange::at(std::uint32_t position) const noexcept { // 10005EE0
    return capacity_ ? storage_.get() + position % capacity_ : nullptr;
}

const std::byte* ArchiveRange::copy(std::byte* out, const std::byte* from,
                                    std::uint32_t count) const { // 10005F00
    if (!count || count > resident()) return from;
    const auto tail = static_cast<std::uint32_t>(storage_.get() + capacity_ - from);
    const auto first = (std::min)(tail, count);
    std::memcpy(out, from, first);
    if (first == count) return from + count;

    const auto rest = count - first;
    std::memcpy(out + first, storage_.get(), rest);
    // Stock returns the incoming pointer plus the wrapped part.
    return reinterpret_cast<const std::byte*>(reinterpret_cast<std::uintptr_t>(from) + rest);
}

std::uint32_t ArchiveRange::advance(std::uint32_t count) { // 10005F90
    count = (std::min)({count, writable(), remaining()});
    if (!count) return 0;
    const auto start = loaded_ % capacity_;
    const auto tail = (std::min)(capacity_ - start, count);
    std::memcpy(storage_.get() + start, input_ + loaded_, tail);
    if (tail != count)
        std::memcpy(storage_.get(), input_ + loaded_ + tail, count - tail);
    loaded_ += count;
    return count;
}

void ArchiveRange::discardBefore(std::uint32_t position) noexcept {
    if (position >= head_ && position <= loaded_) head_ = position;
}

} // namespace nr2003::paintkit::play50
