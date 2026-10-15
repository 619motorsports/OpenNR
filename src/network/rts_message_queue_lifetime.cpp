#include "runtime/rts.h"
#include "rts_message_format.h"

// rts.dll 1000CD70, 16 bytes. The native constructor leaves the embedded ring untouched.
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
