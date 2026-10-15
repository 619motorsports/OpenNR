#include "rts_ring.h"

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

std::uint32_t address_word(const void* pointer) {
    return reinterpret_cast<std::uint32_t>(pointer);
}

void* offset_pointer(const void* pointer, std::int32_t offset) {
    return reinterpret_cast<void*>(address_word(pointer) + static_cast<std::uint32_t>(offset));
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

void __cdecl ring_copy_memory_10012e50(void* destination, void* destination_base, std::int32_t destination_bytes,
    const void* source, const void* source_base, std::int32_t source_bytes, std::int32_t count) {
    while (count > 0) {
        const auto destination_left = static_cast<std::int32_t>(address_word(destination_base) +
            static_cast<std::uint32_t>(destination_bytes) - address_word(destination));
        const auto source_left = static_cast<std::int32_t>(address_word(source_base) +
            static_cast<std::uint32_t>(source_bytes) - address_word(source));
        auto amount = destination_left < source_left ? destination_left : source_left;
        if (amount > count) amount = count;
        // The original copies forward DWORDs, then bytes, including overlapping spans.
        __asm {
            mov edi, destination
            mov esi, source
            mov ecx, amount
            shr ecx, 2
            rep movsd
            mov ecx, amount
            and ecx, 3
            rep movsb
        }
        count = subtract_word(count, amount);
        if (count == 0) return;
        destination = offset_pointer(destination, amount);
        source = offset_pointer(source, amount);
        if (destination == offset_pointer(destination_base, destination_bytes)) destination = destination_base;
        if (source == offset_pointer(source_base, source_bytes)) source = source_base;
    }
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

// rts.dll 10012C20.
extern "C" void __cdecl ringbufWrite(void* descriptor, int count, const void* input) {
    if (count <= 0) return;
    auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    static_cast<void>(ring.tail);
    const auto item_size = ring.item_size;
    const auto capacity = ring.capacity;
    const auto bytes = multiply_word(item_size, count);
    const auto storage = ring.storage;
    const auto position = ring.head;
    nr2003::network::ring_copy_memory_10012e50(offset_pointer(storage, multiply_word(position, item_size)),
        storage, multiply_word(capacity, item_size), input, input, bytes, bytes);
    auto head = add_word(ring.head, count);
    if (capacity > 0)
        while (head >= capacity) head = subtract_word(head, capacity);
    ring.head = head;
}

// rts.dll 10012C80; the output precedes the descriptor.
extern "C" void __cdecl ringbufRead(void* output, int count, void* descriptor) {
    if (count <= 0) return;
    auto& ring = *static_cast<volatile RtsRingDescriptor*>(descriptor);
    static_cast<void>(ring.head);
    const auto item_size = ring.item_size;
    const auto capacity = ring.capacity;
    const auto bytes = multiply_word(item_size, count);
    const auto position = ring.tail;
    const auto storage = ring.storage;
    nr2003::network::ring_copy_memory_10012e50(output, output, bytes,
        offset_pointer(storage, multiply_word(position, item_size)), storage,
        multiply_word(capacity, item_size), bytes);
    auto tail = add_word(ring.tail, count);
    if (capacity > 0)
        while (tail >= capacity) tail = subtract_word(tail, capacity);
    ring.tail = tail;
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
