#include "../platform/msvc_alias.h"
#include "paintkit_play50_dispatch.h"

#include <algorithm>
#include <cstring>
#include <new>

namespace nr2003::paintkit::play50 {
namespace {

constexpr Word getDimensions = 0x9089;
constexpr Word getData = 0x908a;
constexpr Word getTag = 0x908b;
constexpr Word findCell = 0x908c;
constexpr Word handledOnly = 0x908d;
constexpr Word dataMagic = 0x42415444; // DTAB
constexpr Word tagMagic = 0x42415454; // TTAB
constexpr Word dead = 0x44454144;
constexpr Word planeHeaderSize = 16;

Word readWord(const std::byte* bytes) {
    Word value;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}

void store(Word address, Word value) {
    if (address) *reinterpret_cast<Word*>(address) = value;
}

struct Table {
    const std::byte* bytes;
    Word size;

    bool valid() const {
        return bytes && size >= planeHeaderSize && readWord(bytes) == dataMagic;
    }
    Word width() const { return readWord(bytes + 8); }
    Word height() const { return readWord(bytes + 12); }
    std::uint64_t cells() const { return std::uint64_t{width()} * height(); }
    Word availableCells() const { return (size - planeHeaderSize) / sizeof(Word); }

    // Both planes use the DTAB dimensions, even if the TTAB header disagrees.
    const std::byte* tags() const {
        const auto count = cells();
        if (count >= availableCells()) return nullptr;
        const auto* header = bytes + planeHeaderSize + sizeof(Word) * count;
        return readWord(header) == tagMagic ? header : nullptr;
    }
    bool tag(const std::byte* header, std::uint64_t index, Word& value) const {
        if (!header) return false;
        const auto offset = static_cast<std::uint64_t>(header - bytes) + planeHeaderSize;
        if (offset > size || index >= (size - offset) / sizeof(Word)) return false;
        value = readWord(bytes + offset + sizeof(Word) * index);
        return true;
    }
};

// Interpret a packet word as the signed coordinate used by the search loops.
std::int32_t signedWord(Word word) {
    std::int32_t result;
    std::memcpy(&result, &word, sizeof(result));
    return result;
}

// 0x10005404: search in the requested order, optionally after the prior match.
bool search(const Table& table, const Word* args) {
    const Word width = table.width(), height = table.height();
    if (!width || !height || table.cells() > table.availableCells()) return false;

    const auto* tags = args[6] ? table.tags() : nullptr;
    const auto left = signedWord(args[1]);
    const auto top = signedWord(args[2]);
    const auto right = signedWord((args[3] ? std::min(width, args[1] + args[3]) : width) - 1);
    const auto bottom = signedWord((args[4] ? std::min(height, args[2] + args[4]) : height) - 1);
    const bool columnFirst = (args[9] & 2) != 0;
    std::int32_t x = 0, y = 0;
    if ((args[9] & 1) && args[7] && args[8]) {
        x = signedWord(*reinterpret_cast<const Word*>(args[7]));
        y = signedWord(*reinterpret_cast<const Word*>(args[8]));
        if (columnFirst) {
            y = signedWord(Word(y) + 1);
            if (y > bottom) {
                y = top;
                x = signedWord(Word(x) + 1);
            }
            if (x > right) return false;
        } else {
            x = signedWord(Word(x) + 1);
            if (x > right) {
                x = left;
                y = signedWord(Word(y) + 1);
            }
        }
        if (y > bottom) return false;
    }

    // Native adjusts the other coordinate when it clamps the initial column.
    if (x < left) {
        x = left;
        y = signedWord(Word(y) - 1);
    }
    if (x > right) {
        x = right;
        y = signedWord(Word(y) + 1);
    }
    y = std::min(std::max(y, top), bottom);

    // Negative coordinates cannot index bounded table bytes. Enter the same
    // scan at the first physically addressable position on each axis.
    x = std::max(x, 0);
    y = std::max(y, 0);
    const auto nextX = std::max(left, 0);
    const auto nextY = std::max(top, 0);
    const auto matches = [&](Word col, Word row) {
        const auto index = std::uint64_t{row} * width + col;
        if (readWord(table.bytes + planeHeaderSize + sizeof(Word) * index) != args[5]) return false;
        Word tag;
        return !tags || (table.tag(tags, index, tag) && tag == args[6]);
    };
    if (columnFirst) {
        for (; x <= right; ++x, y = nextY) {
            for (; y <= bottom; ++y) {
                if (matches(x, y)) {
                    store(args[7], x);
                    store(args[8], y);
                    return true;
                }
            }
        }
    } else {
        for (; y <= bottom; ++y, x = nextX) {
            for (; x <= right; ++x) {
                if (matches(x, y)) {
                    store(args[7], x);
                    store(args[8], y);
                    return true;
                }
            }
        }
    }
    return false;
}

// 0x100245b4
class DataTableSubscriber final : public Subscriber {
public:
    const char* __thiscall name() override { return "DataTable"; } // 0x1000adc0

    bool __thiscall initialize(Dispatch* parent) override { // 0x1000ad80
        parent_ = parent;
        parent_->vtable->subscribe(parent_, this, getDimensions, handledOnly);
        return true;
    }

    void __thiscall uninitialize() override { // 0x1000ada0
        parent_->vtable->unsubscribe(parent_, this, getDimensions, handledOnly);
    }

    std::int32_t __thiscall receive(Packet* packet, Word* result) override { // 0x10005260
        const Word event = packet->id;
        if (event < getDimensions || event > handledOnly) return 0;
        if (event == handledOnly) return 1; // 0x100056aa

        const auto* args = reinterpret_cast<const Word*>(packet + 1);
        const auto* bytes = parent_->vtable->borrow(parent_, args[0], dataMagic);
        if (event == getTag || event == findCell) *result = 0;
        // Native trusts earlier header and cell loads. Bound them by the
        // same archive extent used for the native TTAB signature test.
        const Table table{bytes, bytes ? parent_->vtable->resourceSize(parent_, args[0], dataMagic) : 0};
        const bool valid = table.valid();
        if (event == getDimensions) {
            store(args[1], valid ? table.width() : 0);
            store(args[2], valid ? table.height() : 0);
            *result = valid;
        } else if (valid) {
            if (event == findCell) {
                if (search(table, args)) *result = 1;
            } else if (args[1] >= table.width() || args[2] >= table.height()) {
                if (event == getData) *result = dead;
            } else {
                const auto index = std::uint64_t{args[2]} * table.width() + args[1];
                if (event == getData) {
                    if (index < table.availableCells()) {
                        *result = readWord(bytes + planeHeaderSize + sizeof(Word) * index);
                    }
                } else {
                    table.tag(table.tags(), index, *result);
                }
            }
        }
        parent_->vtable->release(parent_, args[0], dataMagic);
        return 1;
    }

private:
    Dispatch* parent_ = nullptr;
};

NR_ASSERT_LAYOUT_32((sizeof(DataTableSubscriber) == 0x08), "");

} // namespace

Subscriber* createDataTableSubscriber() {
    return new (std::nothrow) DataTableSubscriber;
}

} // namespace nr2003::paintkit::play50
