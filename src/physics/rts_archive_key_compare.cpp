#include "rts_archive_key_tree.h"

namespace nr::physics {
namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset = 0) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
void* add(void* pointer, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(pointer) + offset);
}
std::uint32_t result_byte(void* pointer, bool value) {
    return (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer)) & 0xffffff00u) | static_cast<std::uint32_t>(value);
}
struct IncomingKeys {
    void* volatile& first;
    void* volatile& second;
    ~IncomingKeys() { static_cast<void>(first); static_cast<void>(second); }
};
}

// rts.dll 1000AB80, 96 bytes. Retain the pointer-derived upper result bytes and both terminator stores.
std::uint32_t __cdecl rts_archive_key_equal_1000ab80(void* volatile first, void* volatile second) {
    IncomingKeys incoming{first, second};
    auto* left = *reinterpret_cast<void* volatile*>(&first);
    auto* right = *reinterpret_cast<void* volatile*>(&second);
    auto remaining = field<std::uint32_t>(left);
    const auto right_size = field<std::uint32_t>(right);
    if (remaining != right_size) return result_byte(left, false);
    auto* buffer = field<void*>(left, 4);
    void* left_text = nullptr;
    if (buffer != nullptr) {
        field<std::uint8_t>(buffer, remaining + 8u) = 0;
        left_text = add(buffer, 8);
    }
    buffer = field<void*>(right, 4);
    void* right_text = nullptr;
    if (buffer != nullptr) {
        field<std::uint8_t>(buffer, right_size + 8u) = 0;
        right_text = add(buffer, 8);
    }
    while (remaining != 0) {
        const auto left_byte = field<std::uint8_t>(left_text);
        const auto right_byte = field<std::uint8_t>(right_text);
        if (left_byte != right_byte) break;
        left_text = add(left_text, 1);
        right_text = add(right_text, 1);
        --remaining;
    }
    const auto left_byte = field<std::uint8_t>(left_text);
    const auto right_byte = field<std::uint8_t>(right_text);
    return result_byte(right_text, left_byte == right_byte);
}

// rts.dll 1000ADF0, 174 bytes. Character and length ordering are signed, but the predicate occupies only AL on pointer paths.
std::uint32_t __cdecl rts_archive_key_less_1000adf0(void* volatile first, void* volatile second) {
    IncomingKeys incoming{first, second};
    auto* left = *reinterpret_cast<void* volatile*>(&first);
    auto* left_buffer = field<void*>(left, 4);
    if (left_buffer != nullptr) {
        const auto left_size = field<std::uint32_t>(left);
        auto* left_text = add(left_buffer, 8);
        field<std::uint8_t>(left_buffer, left_size + 8u) = 0;
        if (left_text != nullptr) {
            auto* right = *reinterpret_cast<void* volatile*>(&second);
            auto* right_buffer = field<void*>(right, 4);
            if (right_buffer == nullptr) return result_byte(left_text, false);
            const auto right_size = field<std::uint32_t>(right);
            auto* right_text = add(right_buffer, 8);
            field<std::uint8_t>(right_buffer, right_size + 8u) = 0;
            if (right_text == nullptr) return result_byte(left_text, false);
            auto remaining = static_cast<std::int32_t>(left_size) < static_cast<std::int32_t>(right_size) ? left_size : right_size;
            field<std::uint8_t>(left_buffer, left_size + 8u) = 0;
            field<std::uint8_t>(right_buffer, right_size + 8u) = 0;
            while (remaining != 0) {
                const auto left_byte = field<std::uint8_t>(left_text);
                const auto right_byte = field<std::uint8_t>(right_text);
                if (left_byte != right_byte) break;
                left_text = add(left_text, 1);
                right_text = add(right_text, 1);
                --remaining;
            }
            const auto left_byte = field<std::int8_t>(left_text);
            const auto right_byte = field<std::int8_t>(right_text);
            if (left_byte == right_byte) return static_cast<std::uint32_t>(static_cast<std::int32_t>(left_size) < static_cast<std::int32_t>(right_size));
            return result_byte(left_text, left_byte < right_byte);
        }
    }
    auto* right = *reinterpret_cast<void* volatile*>(&second);
    auto* buffer = field<void*>(right, 4);
    if (buffer == nullptr) return 0;
    const auto size = field<std::uint32_t>(right);
    auto* text = add(buffer, 8);
    field<std::uint8_t>(text, size) = 0;
    return result_byte(text, text != nullptr);
}

}
