#include "rts_ring.h"
#include <cstring>
#include <intrin.h>

namespace {

std::int32_t add_word(std::int32_t first, std::int32_t second) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(first) + static_cast<std::uint32_t>(second));
}

std::int32_t subtract_word(std::int32_t first, std::int32_t second) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(first) - static_cast<std::uint32_t>(second));
}

std::int32_t multiply_word(std::int32_t first, std::int32_t second) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(first) * static_cast<std::uint32_t>(second));
}

std::uintptr_t address_word(const void* pointer) {
    return reinterpret_cast<std::uintptr_t>(pointer);
}

void* offset_pointer(const void* pointer, std::int32_t offset) {
    return reinterpret_cast<void*>(address_word(pointer) + static_cast<std::intptr_t>(offset));
}

}

namespace nr2003::network {

std::int32_t __cdecl ring_used_indices_10012df0(std::int32_t head, std::int32_t tail, std::int32_t capacity) {
    const auto difference = subtract_word(head, tail);
    return head >= tail ? difference : add_word(difference, capacity);
}

std::int32_t __cdecl ring_available_indices_10012e30(std::int32_t head, std::int32_t tail, std::int32_t capacity) {
    const auto difference = subtract_word(tail, head);
    return head >= tail ? subtract_word(add_word(difference, capacity), 1) : subtract_word(difference, 1);
}

// rts.dll 10012E50..10012EDA. The original count home is part of the copy state.
__declspec(noinline) void __cdecl ring_copy_memory_10012e50(void* dst_arg, void* dst_base_arg, std::int32_t dst_bytes_arg,
    const void* src_arg, const void* src_base_arg, std::int32_t src_bytes_arg, std::int32_t remaining_arg) {
#ifdef _WIN32
    (void)dst_arg; (void)dst_base_arg; (void)dst_bytes_arg;
    (void)src_arg; (void)src_base_arg; (void)src_bytes_arg; (void)remaining_arg;
    using Word = std::uint32_t;
    auto* const homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = homes[6];
    if (static_cast<std::int32_t>(remaining) <= 0) return;
    Word source_bytes = homes[5];
    Word source_base = homes[4];
    Word destination_bytes = homes[2];
    Word destination_base = homes[1];
    Word source = homes[3];
    Word destination = homes[0];
    do {
        const Word destination_left = destination_base - destination + destination_bytes;
        const Word source_left = source_base - source + source_bytes;
        Word amount = static_cast<std::int32_t>(destination_left) < static_cast<std::int32_t>(source_left)
            ? destination_left : source_left;
        if (static_cast<std::int32_t>(amount) > static_cast<std::int32_t>(remaining)) amount = remaining;
        Word input = source;
        Word output = destination;
        for (Word words = amount >> 2; words != 0; --words) {
            const Word value = *reinterpret_cast<const volatile Word*>(input);
            *reinterpret_cast<volatile Word*>(output) = value;
            input += 4u;
            output += 4u;
        }
        for (Word bytes = amount & 3u; bytes != 0; --bytes) {
            const auto value = *reinterpret_cast<const volatile std::uint8_t*>(input);
            *reinterpret_cast<volatile std::uint8_t*>(output) = value;
            ++input;
            ++output;
        }
        remaining = homes[6] - amount;
        homes[6] = remaining;
        if (remaining == 0) return;
        destination_bytes = homes[2];
        destination += amount;
        source += amount;
        destination_base = homes[1];
        if (destination == destination_base + destination_bytes) destination = destination_base;
        source_base = homes[4];
        source_bytes = homes[5];
        if (source == source_base + source_bytes) source = source_base;
        remaining = homes[6];
    } while (static_cast<std::int32_t>(remaining) > 0);
#else
    std::int32_t remaining = remaining_arg;
    if (remaining <= 0) return;
    auto* dst = static_cast<std::uint8_t*>(dst_arg);
    auto* dst_base = static_cast<std::uint8_t*>(dst_base_arg);
    const auto* src = static_cast<const std::uint8_t*>(src_arg);
    const auto* src_base = static_cast<const std::uint8_t*>(src_base_arg);
    while (remaining > 0) {
        const std::int32_t dst_left = static_cast<std::int32_t>((dst_base + dst_bytes_arg) - dst);
        const std::int32_t src_left = static_cast<std::int32_t>((src_base + src_bytes_arg) - src);
        std::int32_t amount = dst_left < src_left ? dst_left : src_left;
        if (amount > remaining) amount = remaining;
        if (amount <= 0) break;
        std::memcpy(dst, src, static_cast<std::size_t>(amount));
        remaining -= amount;
        if (remaining == 0) return;
        dst += amount;
        src += amount;
        if (dst == dst_base + dst_bytes_arg) dst = dst_base;
        if (src == src_base + src_bytes_arg) src = src_base;
    }
#endif
}

}

using nr2003::network::RtsRingDescriptor;

// rts.dll 10012BF0.
extern "C" void __cdecl ringbufInit(void* descriptor, int count, int item_size, void* storage) {
    auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    ring.capacity = count;
    ring.head = 0;
    ring.tail = 0;
    ring.item_size = item_size;
    ring.storage = storage;
}

// rts.dll 10012DD0.
extern "C" int __cdecl ringbufUsed(void* descriptor) {
    const auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    const auto capacity = ring.capacity;
    const auto tail = ring.tail;
    const auto head = ring.head;
    return nr2003::network::ring_used_indices_10012df0(head, tail, capacity);
}

// rts.dll 10012E10.
extern "C" int __cdecl ringbufAvail(void* descriptor) {
    const auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    const auto capacity = ring.capacity;
    const auto tail = ring.tail;
    const auto head = ring.head;
    return nr2003::network::ring_available_indices_10012e30(head, tail, capacity);
}

// rts.dll 10012C20..10012C74. Read the input home before storage and head.
extern "C" __declspec(noinline) void __cdecl ringbufWrite(void* descriptor_arg, int count_arg, const void* input_arg) {
#ifdef _WIN32
    (void)descriptor_arg; (void)count_arg; (void)input_arg;
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word count = homes[1];
    if (static_cast<std::int32_t>(count) <= 0) return;
    const Word descriptor = homes[0];
    auto* const ring = reinterpret_cast<volatile RtsRingDescriptor*>(descriptor);
    static_cast<void>(ring->tail);
    const Word item_size = static_cast<Word>(ring->item_size);
    const Word capacity = static_cast<Word>(ring->capacity);
    const Word bytes = item_size * count;
    const Word input = homes[2];
    const Word storage = reinterpret_cast<Word>(ring->storage);
    const Word head = static_cast<Word>(ring->head);
    nr2003::network::ring_copy_memory_10012e50(
        reinterpret_cast<void*>(storage + head * item_size), reinterpret_cast<void*>(storage),
        static_cast<std::int32_t>(capacity * item_size), reinterpret_cast<void*>(input),
        reinterpret_cast<void*>(input), static_cast<std::int32_t>(bytes), static_cast<std::int32_t>(bytes));
    Word next = static_cast<Word>(ring->head) + count;
    if (static_cast<std::int32_t>(capacity) > 0)
        while (static_cast<std::int32_t>(next) >= static_cast<std::int32_t>(capacity)) next -= capacity;
    ring->head = static_cast<std::int32_t>(next);
#else
    if (count_arg <= 0) return;
    auto* const ring = static_cast<volatile RtsRingDescriptor*>(descriptor_arg);
    const std::int32_t item_size = ring->item_size;
    const std::int32_t capacity = ring->capacity;
    const std::int32_t bytes = item_size * count_arg;
    auto* storage = static_cast<std::uint8_t*>(ring->storage);
    const std::int32_t head = ring->head;
    nr2003::network::ring_copy_memory_10012e50(
        storage + static_cast<std::ptrdiff_t>(head) * item_size, storage,
        capacity * item_size, input_arg, input_arg, bytes, bytes);
    std::int32_t next = ring->head + count_arg;
    if (capacity > 0) while (next >= capacity) next -= capacity;
    ring->head = next;
#endif
}

// rts.dll 10012C80..10012CD8. The output home stays after all descriptor captures.
extern "C" __declspec(noinline) void __cdecl ringbufRead(void* output_arg, int count_arg, void* descriptor_arg) {
#ifdef _WIN32
    (void)output_arg; (void)count_arg; (void)descriptor_arg;
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word count = homes[1];
    if (static_cast<std::int32_t>(count) <= 0) return;
    const Word descriptor = homes[2];
    auto* const ring = reinterpret_cast<volatile RtsRingDescriptor*>(descriptor);
    static_cast<void>(ring->head);
    const Word item_size = static_cast<Word>(ring->item_size);
    const Word capacity = static_cast<Word>(ring->capacity);
    const Word bytes = item_size * count;
    const Word tail = static_cast<Word>(ring->tail);
    const Word storage = reinterpret_cast<Word>(ring->storage);
    const Word output = homes[0];
    nr2003::network::ring_copy_memory_10012e50(reinterpret_cast<void*>(output),
        reinterpret_cast<void*>(output), static_cast<std::int32_t>(bytes),
        reinterpret_cast<void*>(storage + tail * item_size), reinterpret_cast<void*>(storage),
        static_cast<std::int32_t>(capacity * item_size), static_cast<std::int32_t>(bytes));
    Word next = static_cast<Word>(ring->tail) + count;
    if (static_cast<std::int32_t>(capacity) > 0)
        while (static_cast<std::int32_t>(next) >= static_cast<std::int32_t>(capacity)) next -= capacity;
    ring->tail = static_cast<std::int32_t>(next);
#else
    if (count_arg <= 0) return;
    auto* const ring = static_cast<volatile RtsRingDescriptor*>(descriptor_arg);
    const std::int32_t item_size = ring->item_size;
    const std::int32_t capacity = ring->capacity;
    const std::int32_t bytes = item_size * count_arg;
    auto* storage = static_cast<std::uint8_t*>(ring->storage);
    const std::int32_t tail = ring->tail;
    nr2003::network::ring_copy_memory_10012e50(
        output_arg, output_arg, bytes,
        storage + static_cast<std::ptrdiff_t>(tail) * item_size, storage,
        capacity * item_size, bytes);
    std::int32_t next = ring->tail + count_arg;
    if (capacity > 0) while (next >= capacity) next -= capacity;
    ring->tail = next;
#endif
}

// rts.dll 10012D30.
extern "C" void* __cdecl ringbufTail(void* descriptor) {
    auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    if (ringbufUsed(descriptor) <= 0) return nullptr;
    const auto tail = ring.tail;
    const auto storage = ring.storage;
    const auto item_size = ring.item_size;
    return offset_pointer(storage, multiply_word(tail, item_size));
}

// rts.dll 10012CE0.
extern "C" void* __cdecl ringbufHead(void* descriptor) {
    auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    if (ringbufAvail(descriptor) <= 0) return nullptr;
    const auto head = ring.head;
    const auto item_size = ring.item_size;
    const auto storage = ring.storage;
    return offset_pointer(storage, multiply_word(head, item_size));
}

// rts.dll 10012D60.
extern "C" void __cdecl ringbufAdvanceTail(void* descriptor, int count) {
    auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    auto tail = add_word(ring.tail, count);
    const auto capacity = ring.capacity;
    if (capacity > 0)
        while (tail >= capacity) tail = subtract_word(tail, capacity);
    ring.tail = tail;
}

// rts.dll 10012D10, 30 bytes. Read the head before the capacity and retain signed repeated subtraction.
extern "C" void __cdecl ringbufAdvanceHead(void* descriptor, int count) {
    auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    auto head = add_word(ring.head, count);
    const auto capacity = ring.capacity;
    if (capacity > 0)
        while (head >= capacity) head = subtract_word(head, capacity);
    ring.head = head;
}

// rts.dll 10012D80, 78 bytes. One subtraction and a second tail read are intentional.
extern "C" void* __cdecl ringbufPeekNFromTail(void* descriptor, int index) {
    const auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    const auto used = ringbufUsed(descriptor);
    const auto requested = *reinterpret_cast<volatile int*>(&index);
    if (used <= requested) return nullptr;
    const auto tail = ring.tail;
    const auto capacity = ring.capacity;
    auto adjusted = requested;
    if (add_word(tail, requested) >= capacity) adjusted = subtract_word(requested, capacity);
    const auto current_tail = ring.tail;
    const auto item_size = ring.item_size;
    const auto storage = ring.storage;
    return offset_pointer(storage, multiply_word(add_word(adjusted, current_tail), item_size));
}
