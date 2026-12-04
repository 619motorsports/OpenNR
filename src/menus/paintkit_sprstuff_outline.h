#pragma once

#include "paintkit_sprstuff_pixels.h"

#include <array>
#include <memory>

namespace nr2003::paintkit::sprstuff {

class OutlineCache {
public:
    Word build(Host* host, Word source, Word unused, Word threshold);
    Word paint(Host* host, Word destination, Int slot, Word pattern,
               Int x, Int y, Word phase, Word unused) const;
    Word free(Int slot) noexcept;
    Word reset() noexcept;

private:
    struct Path {
        std::unique_ptr<Byte[]> data;
        std::size_t size = 0;
    };
    std::array<Path, 100> slots_{};
};

} // namespace nr2003::paintkit::sprstuff
