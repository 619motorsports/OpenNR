#include "../platform/msvc_alias.h"
#include "paintkit_script_strings.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <new>

namespace nr2003::paintkit::script {
namespace {

bool isHandle(StringHandle handle) noexcept {
    return handle != 0 && handle < static_cast<StringHandle>(StringPool::slotCount);
}

Count addCounts(Count left, Count right) noexcept {
    return static_cast<Count>(static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::uint32_t unitBytes(Count units) noexcept {
    return static_cast<std::uint32_t>(units) * 2u;
}

Count closedRangeLength(Count first, Count last) noexcept {
    return static_cast<Count>(static_cast<std::uint32_t>(last) -
                              static_cast<std::uint32_t>(first) + 1u);
}

// 10008FD0 -> 10009AF7. Keep the null return and the nonzero minimum request.
void* allocateBytes(std::uint32_t bytes) noexcept {
    if (bytes > 0xffffffe0u) {
        return nullptr;
    }
    return std::malloc(bytes != 0 ? bytes : 1u);
}

WideUnit* allocateUnits(Count units) noexcept {
    return static_cast<WideUnit*>(allocateBytes(unitBytes(units)));
}

void copyUnits(WideUnit* destination, const WideUnit* source, Count units) noexcept {
    if (const auto bytes = unitBytes(units); bytes != 0) {
        std::memcpy(destination, source, bytes);
    }
}

void growKeepingContents(StringEntry& entry, Count capacity) noexcept {
    if (entry.capacity < capacity) {
        WideUnit* const oldData = entry.data;
        entry.data = allocateUnits(capacity);
        entry.capacity = capacity;
        if (entry.length > 0) {
            copyUnits(entry.data, oldData, entry.length);
        }
        std::free(oldData);
    }
}

// 1000165E..10001668. Insertion into the same record can copy into its own
// source. Read each pair of units before storing it, in forward order.
void copyIntoGap(WideUnit* data, const WideUnit* source, Count position, Count units) noexcept {
    auto* gap = data + position;
    if (gap == source) {
        return;
    }
    if (data != source || position >= units) {
        copyUnits(gap, source, units);
        return;
    }
    for (; units >= 2; units -= 2, source += 2, gap += 2) {
        const WideUnit first = source[0];
        const WideUnit second = source[1];
        gap[0] = first;
        gap[1] = second;
    }
    if (units != 0) {
        *gap = *source;
    }
}

struct ConvertPacket {
    Message header;
    const std::uint8_t* source;
    Count bytes;
    WideUnit* destination;
};

NR_ASSERT_LAYOUT_32((sizeof(ConvertPacket) == 0x18 && offsetof(ConvertPacket, source) == 0x0c &&
              offsetof(ConvertPacket, bytes) == 0x10 && offsetof(ConvertPacket, destination) == 0x14), "");

} // namespace

// 10001000. An exact-handle retain can already have occupied the cursor slot.
StringHandle StringPool::create(const WideUnit* source) noexcept {
    const Count slot = nextSlot;
    if (slot >= slotCount || retainOrMaterialize(static_cast<StringHandle>(slot)) == 0) {
        return 0;
    }

    auto& entry = *slots[slot];
    Count units = 0;
    if (source) {
        while (source[units] != 0) {
            ++units;
        }
        entry.length = units;
        // A previously occupied cursor's old buffer is not freed on this path.
        entry.data = allocateUnits(units);
        entry.capacity = units;
        copyUnits(entry.data, source, units);
    } else {
        entry.length = 0;
    }

    do {
        ++nextSlot;
    } while (nextSlot < slotCount && slots[nextSlot]);
    return static_cast<StringHandle>(slot);
}

// 100010C0. Do not move the cursor when a caller supplies an exact handle.
StringHandle StringPool::retainOrMaterialize(StringHandle handle) noexcept {
    if (!isHandle(handle)) {
        return 0;
    }
    if (!slots[handle]) {
        auto* storage = allocateBytes(sizeof(StringEntry));
        if (!storage) {
            return 0;
        }
        slots[handle] = ::new (storage) StringEntry{};
    }
    retainExisting(handle);
    return handle;
}

// 10001130. Only retainOrMaterialize calls this unchecked lookup.
void StringPool::retainExisting(StringHandle handle) noexcept {
    if (auto* entry = slots[handle]) {
        entry->references = addCounts(entry->references, 1);
    }
}

// 10001150. A release of a shared record leaves the caller's word intact.
void StringPool::release(StringHandle* handle) noexcept {
    const StringHandle slot = *handle;
    if (!isHandle(slot)) {
        return;
    }
    auto* entry = slots[slot];
    if (!entry) {
        return;
    }
    entry->references = addCounts(entry->references, -1);
    if (entry->references > 0) {
        return;
    }

    std::free(entry->data);
    std::free(entry);
    slots[slot] = nullptr;
    if (static_cast<Count>(slot) < nextSlot) {
        nextSlot = static_cast<Count>(slot);
    }
    *handle = 0;
}

// 100011C0. Assignment copies contents, not the source handle.
Count StringPool::assign(StringHandle* destination, const StringHandle* source) noexcept {
    return copyRange(destination, source, 0, addCounts(length(*source), -1));
}

// 100011F0. Resolve both records before detaching the destination.
void StringPool::append(StringHandle* destination, const StringHandle* source) noexcept {
    if (!destination || !source) {
        return;
    }
    const auto* oldDestination = find(*destination);
    const auto* input = find(*source);
    if (!oldDestination || !input) {
        return;
    }
    const Count newLength = addCounts(oldDestination->length, input->length);
    if (newLength == 0) {
        return;
    }

    auto& entry = *detachForWrite(destination);
    if (entry.capacity < newLength) {
        auto* const replacement = allocateUnits(newLength);
        entry.capacity = newLength;
        copyUnits(replacement, entry.data, entry.length);
        std::free(entry.data);
        entry.data = replacement;
    }
    if (entry.length < newLength && input->length != 0) {
        copyUnits(entry.data + entry.length, input->data, input->length);
    }
    entry.length = newLength;
}

// 100012D0. A null buffer is different from an allocated empty buffer.
Count StringPool::equal(StringHandle left, StringHandle right) const noexcept {
    const auto* lhs = find(left);
    const auto* rhs = find(right);
    if (!lhs || !rhs) {
        return 0;
    }
    if (!lhs->data || !rhs->data) {
        return lhs->data == rhs->data;
    }
    return lhs->length == rhs->length &&
           std::memcmp(lhs->data, rhs->data, unitBytes(lhs->length)) == 0;
}

// 10001340, 10001360, 10001380. Only an out-of-range handle uses slot zero.
WideUnit* StringPool::data(StringHandle handle) const noexcept {
    const auto* entry = find(handle);
    return entry ? entry->data : nullptr;
}

Count StringPool::length(StringHandle handle) const noexcept {
    const auto* entry = find(handle);
    return entry ? entry->length : 0;
}

StringEntry* StringPool::find(StringHandle handle) const noexcept {
    return slots[isHandle(handle) ? handle : 0];
}

// 100013A0. Detach a shared record before mutation, even for an unchanged resize.
StringEntry* StringPool::detachForWrite(StringHandle* handle) noexcept {
    auto* entry = find(*handle);
    if (!entry || entry->references <= 1) {
        return entry;
    }

    const auto newHandle = create(nullptr);
    if (const Count units = entry->length; units > 0) {
        auto& copy = *slots[newHandle];
        copy.length = units;
        copy.data = allocateUnits(units);
        copy.capacity = units;
        copyUnits(copy.data, entry->data, units);
    }
    release(handle);
    *handle = newHandle;
    return slots[newHandle];
}

// 10001440. A shared destination gets a blank record, not a clone.
Count StringPool::copyRange(StringHandle* destination, const StringHandle* source,
                            Count first, Count last) noexcept {
    if (!destination || !source) {
        return 0;
    }
    auto* entry = find(*destination);
    const auto* input = find(*source);
    if (!entry || !input || entry->references == 0) {
        return 0;
    }
    if (entry->references > 1) {
        release(destination);
        *destination = create(nullptr);
        entry = slots[*destination];
    }

    // The source can be this same record. Read its length after clearing ours.
    entry->length = 0;
    if (input->length <= 0) {
        return 0;
    }
    first = std::max(first, Count{0});
    last = std::min(last, input->length - 1);
    const Count units = closedRangeLength(first, last);
    if (units <= 0) {
        return 0;
    }
    if (entry->capacity < units) {
        std::free(entry->data);
        entry->data = allocateUnits(units);
        entry->capacity = units;
    }
    entry->length = units;
    copyUnits(entry->data, input->data + first, units);
    return entry->length;
}

// 10001540. Return the inserted length, not the new destination length.
Count StringPool::insert(StringHandle* destination, const StringHandle* source,
                         Count position) noexcept {
    if (!destination || !source) {
        return 0;
    }
    const auto* oldDestination = find(*destination);
    const auto* input = find(*source);
    if (!oldDestination || !input || oldDestination->references == 0) {
        return 0;
    }

    auto& entry = *detachForWrite(destination);
    const Count units = input->length;
    position = position < 0 ? 0 : std::min(position, entry.length);
    const Count newLength = addCounts(entry.length, units);
    growKeepingContents(entry, newLength);
    if (units > 0) {
        if (const Count tail = entry.length - position; tail != 0) {
            std::memmove(entry.data + position + units, entry.data + position, unitBytes(tail));
        }
        copyIntoGap(entry.data, input->data, position, units);
    }
    entry.length = newLength;
    return units;
}

// 10001690. Return a nonpositive interval length as-is for a nonempty record.
Count StringPool::erase(StringHandle* handle, Count first, Count last) noexcept {
    if (length(*handle) == 0) {
        return 0;
    }
    auto& entry = *detachForWrite(handle);
    first = std::max(first, Count{0});
    last = std::min(last, addCounts(entry.length, -1));
    const Count removed = closedRangeLength(first, last);
    if (removed > 0) {
        const Count tailStart = last + 1;
        if (const Count tail = entry.length - tailStart; tail != 0) {
            std::memmove(entry.data + first, entry.data + tailStart, unitBytes(tail));
        }
        entry.length -= removed;
    }
    return removed;
}

// 10001700. A null cell pointer returns zero. A nonnull cell must resolve to a
// record; the stock code does not create one here or check the lookup result.
Count StringPool::resize(StringHandle* handle, Count newLength) noexcept {
    if (!handle) {
        return 0;
    }
    auto& entry = *detachForWrite(handle);
    const Count oldLength = entry.length;
    if (oldLength == newLength) {
        return newLength;
    }
    if (entry.references == 0) {
        return 0;
    }
    if (newLength <= 0) {
        entry.length = 0;
        return 0;
    }

    growKeepingContents(entry, newLength);
    if (oldLength < newLength) {
        std::memset(entry.data + oldLength, 0, unitBytes(newLength - oldLength));
    }
    entry.length = newLength;
    return newLength;
}

// 100017E0. Play50 returns the Convert subscriber's result in EAX.
Count StringPool::replaceFromUtf8(StringHandle* handle, const std::uint8_t* source,
                                  Count bytes) noexcept {
    constexpr Message convert{sizeof(ConvertPacket), 0x9d6f, 3};
    ConvertPacket measure{convert, source, bytes, nullptr};
    const Count units = host->vtable->send(host, &measure.header);
    if (units == 0 || resize(handle, units) != units) {
        return 0;
    }

    ConvertPacket write{convert, source, bytes, data(*handle)};
    return host->vtable->send(host, &write.header);
}

} // namespace nr2003::paintkit::script
