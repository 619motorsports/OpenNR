#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>

namespace nr2003::paintkit::play50 {

// The archive view outlives its range. One ring byte is always free.
class ArchiveRange {
public:
    ArchiveRange(const std::byte* input, std::uint32_t bytes, std::uint32_t capacity);

    std::uint32_t loaded() const noexcept { return loaded_; }
    std::uint32_t remaining() const noexcept { return size_ - loaded_; }
    std::uint32_t resident() const noexcept;
    std::uint32_t writable() const noexcept;
    std::uint32_t capacity() const noexcept { return capacity_; }

    const std::byte* at(std::uint32_t position) const noexcept;
    const std::byte* copy(std::byte* out, const std::byte* from, std::uint32_t count) const;
    std::uint32_t advance(std::uint32_t count);
    void discardBefore(std::uint32_t position) noexcept;

private:
    const std::byte* input_;
    std::uint32_t size_, capacity_;
    std::uint32_t loaded_ = 0;
    std::uint32_t head_ = 0;
    std::unique_ptr<std::byte[]> storage_;
};

} // namespace nr2003::paintkit::play50
