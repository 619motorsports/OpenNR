#include "../platform/msvc_alias.h"
#include "runtime/rts.h"
#include "rts_message_format.h"
#include <cstdarg>

// === src/network/rts_message_queue.cpp ===
void __thiscall messageQueue::init(int capacity, unsigned char* storage) {
    NR_ASSERT_LAYOUT_32((offsetof(messageQueue, capacity_) == 0), "");
    NR_ASSERT_LAYOUT_32((offsetof(messageQueue, storage_) == 4), "");
    NR_ASSERT_LAYOUT_32((offsetof(messageQueue, ring_) == 8), "");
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

// === src/network/rts_message_queue_lifetime.cpp ===
__thiscall messageQueue::messageQueue() {
    capacity_ = 0;
    storage_ = nullptr;
}

// rts.dll 1000CD80, 26 bytes. The native constructor captures storage before capacity.
__thiscall messageQueue::messageQueue(int capacity, unsigned char* storage) {
    auto* bytes = *reinterpret_cast<unsigned char* volatile*>(&storage);
    const auto count = *reinterpret_cast<volatile int*>(&capacity);
    init(count, bytes);
}

// rts.dll 1000CDA0, 32 bytes.
bool __thiscall messageQueue::isEmpty() {
    if (storage_ == nullptr) return true;
    return ::ringbufUsed(&ring_) == 0;
}

// rts.dll 1000CDE0, 27 bytes. Null text and zero size retain the actual read-and-drain path.
void __thiscall messageQueue::clear() {
    unsigned long type;
    while (read(&type, nullptr, 0)) {}
}

// rts.dll 1000CE60, 53 bytes. The type argument reload follows the native formatter call.
bool __thiscall messageQueue::write(unsigned long type, unsigned long value) {
    const auto number = *reinterpret_cast<volatile unsigned long*>(&value);
    char text[24];
    nr2003::network::rts_format_buffer_100166e0(text,
        nr2003::network::rts_message_number_format_1002b610, number);
    const auto identifier = *reinterpret_cast<volatile unsigned long*>(&type);
    return write(identifier, text);
}

// === src/network/rts_message_format.cpp ===
namespace nr2003::network {


// rts.dll 100166E0, 82 bytes. Only four native stream fields receive initial values.
std::int32_t __cdecl rts_format_buffer_100166e0(char* output, const char* format, ...) {
    nr::physics::RtsFile stream;
    auto* target = *reinterpret_cast<char* volatile*>(&output);
    stream.base = target;
    stream.cursor = target;
    stream.flags = 0x42;
    const auto* pattern = *reinterpret_cast<const char* volatile*>(&format);
    stream.count = 0x7fffffff;
    va_list arguments;
    va_start(arguments, format);
    const auto result = rts_format_stream_10018459(&stream, pattern, arguments);
    va_end(arguments);
    const auto remaining = static_cast<std::uint32_t>(stream.count) - 1u;
    stream.count = static_cast<std::int32_t>(remaining);
    if (static_cast<std::int32_t>(remaining) >= 0) {
        auto* cursor = stream.cursor;
        *reinterpret_cast<volatile std::uint8_t*>(cursor) &= 0;
    } else {
        rts_flush_character_10018341(0, &stream);
    }
    return result;
}

}
