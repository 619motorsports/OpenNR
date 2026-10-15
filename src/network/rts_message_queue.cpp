#include "runtime/rts.h"

// rts.dll 1000CDC0, 32 bytes. The eight-byte prefix precedes the canonical ring.
void __thiscall messageQueue::init(int capacity, unsigned char* storage) {
    static_assert(offsetof(messageQueue, capacity_) == 0);
    static_assert(offsetof(messageQueue, storage_) == 4);
    static_assert(offsetof(messageQueue, ring_) == 8);
    const auto count = *reinterpret_cast<volatile int*>(&capacity);
    auto* bytes = *reinterpret_cast<unsigned char* volatile*>(&storage);
    capacity_ = count;
    storage_ = bytes;
    ::ringbufInit(&ring_, count, 1, bytes);
}

// rts.dll 1000CE00, 90 bytes. The native scan includes the terminator in the ring write.
bool __thiscall messageQueue::write(unsigned long type, const char* text) {
    if (storage_ == nullptr) return false;
    const auto* source = *reinterpret_cast<const char* volatile*>(&text);
    const auto* cursor = source;
    std::uint32_t remaining = 0xFFFFFFFFu;
    while (remaining != 0) {
        --remaining;
        if (*reinterpret_cast<const volatile char*>(cursor++) == 0) break;
    }
    const auto length = ~remaining;
    const auto available = ::ringbufAvail(&ring_);
    if (static_cast<std::int32_t>(length + 4u) > available) return false;
    ::ringbufWrite(&ring_, 4, &type);
    ::ringbufWrite(&ring_, static_cast<std::int32_t>(length), source);
    return true;
}

// rts.dll 1000CEA0, 161 bytes. The native payload loop tests available space, not used bytes.
bool __thiscall messageQueue::read(unsigned long* type, char* text, int size) {
    auto* queue = &ring_;
    const auto used = static_cast<std::uint32_t>(::ringbufUsed(queue));
    if (used <= 4) return false;
    auto* identifier = *reinterpret_cast<unsigned long* volatile*>(&type);
    ::ringbufRead(identifier, 4, queue);
    auto remaining = *reinterpret_cast<volatile int*>(&size);
    auto* destination = *reinterpret_cast<char* volatile*>(&text);
    volatile char character = 0x61;
    char current = 0x61;
    if (remaining > 0) {
        do {
            if (::ringbufAvail(queue) <= 0) {
                current = character;
                break;
            }
            ::ringbufRead(const_cast<char*>(&character), 1, queue);
            current = character;
            *reinterpret_cast<volatile char*>(destination) = current;
            if (current == 0) return true;
            --remaining;
            ++destination;
        } while (remaining > 0);
        if (current == 0) return true;
    }
    if (destination != nullptr) *reinterpret_cast<volatile char*>(destination - 1) = 0;
    do {
        ::ringbufRead(const_cast<char*>(&character), 1, queue);
    } while (character != 0);
    return true;
}
