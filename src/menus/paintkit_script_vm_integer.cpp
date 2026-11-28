#include "paintkit_script_vm.h"

#include <windows.h>

#include <cmath>
#include <cstring>
#include <limits>
#include <type_traits>

namespace nr2003::paintkit::script {
namespace {

using Byte = VmContext::Byte;
using Word = VmContext::Word;

template <typename T>
T load(const Byte* address) noexcept {
    T value;
    std::memcpy(&value, address, sizeof(value));
    return value;
}

template <typename T>
void store(Byte* address, T value) noexcept {
    std::memcpy(address, &value, sizeof(value));
}

template <typename T>
using Bits = std::make_unsigned_t<T>;

// The native ADD, SUB, IMUL and NEG keep only the low payload bits.
template <typename T>
void storeBits(Byte* address, Word value) noexcept {
    store(address, static_cast<Bits<T>>(value));
}

template <typename T>
void divide(Byte* destination, const Byte* source, bool remainder) {
    // Both narrow cases extend to 32 bits before IDIV. Only the dword case
    // reads its divisor from memory at the faulting instruction.
    Count dividend;
    Count divisor;
    if constexpr (sizeof(T) == sizeof(Count)) {
        dividend = load<Count>(destination);
        divisor = load<Count>(source);
    } else {
        divisor = load<T>(source);
        dividend = load<T>(destination);
    }
    for (;;) {
        if (divisor == 0) {
            RaiseException(EXCEPTION_INT_DIVIDE_BY_ZERO, 0, 0, nullptr);
        } else if (divisor == -1 && dividend == (std::numeric_limits<Count>::min)()) {
            RaiseException(EXCEPTION_INT_OVERFLOW, 0, 0, nullptr);
        } else {
            storeBits<T>(destination, static_cast<Word>(remainder ? dividend % divisor : dividend / divisor));
            return;
        }
        // A continued fault retries the division without resolving operands.
        if constexpr (sizeof(T) == sizeof(Count)) {
            divisor = load<Count>(source);
        }
    }
}

template <typename T>
void runTyped(VmContext& vm, Byte opcode, Word operandCount) {
    switch (opcode) {
    case 0x01: // Increment.
    case 0x02: { // Decrement.
        auto* destination = vm.operand(0);
        const Word value = load<Bits<T>>(destination);
        storeBits<T>(destination, opcode == 0x01 ? value + 1 : value - 1);
        return;
    }
    case 0x03: { // Assignment. Resolving the destination can change the source.
        const auto* source = vm.operand(1);
        auto* destination = vm.operand(0);
        store(destination, load<Bits<T>>(source));
        return;
    }
    case 0x04: // Add.
    case 0x05: // Subtract.
    case 0x06: // Multiply.
    case 0x23: // Bitwise AND.
    case 0x24: { // Bitwise OR.
        auto* destination = vm.operand(0);
        const auto* source = vm.operand(1);
        const Word right = load<Bits<T>>(source);
        const Word left = load<Bits<T>>(destination);
        Word result;
        switch (opcode) {
        case 0x04: result = left + right; break;
        case 0x05: result = left - right; break;
        case 0x06: result = left * right; break;
        case 0x23: result = left & right; break;
        default: result = left | right; break;
        }
        storeBits<T>(destination, result);
        return;
    }
    case 0x07: // Divide.
    case 0x08: { // Remainder.
        auto* destination = vm.operand(0);
        const auto* source = vm.operand(1);
        divide<T>(destination, source, opcode == 0x08);
        return;
    }
    case 0x09: { // Absolute value.
        if constexpr (std::is_signed_v<T>) {
            if (load<T>(vm.operand(0)) < 0) {
                const Word value = load<Bits<T>>(vm.operand(0));
                storeBits<T>(vm.operand(0), 0u - value);
                return;
            }
        } else {
            vm.operand(0);
        }
        const auto* source = vm.operand(0);
        auto* destination = vm.operand(0);
        store(destination, load<Bits<T>>(source));
        return;
    }
    case 0x0a: { // Sign, stored as a dword even for narrow inputs.
        if constexpr (std::is_signed_v<T>) {
            if (load<T>(vm.operand(0)) < 0) {
                store(vm.operand(0), Count{-1});
                return;
            }
        } else {
            vm.operand(0);
        }
        const Count result = load<T>(vm.operand(0)) != 0;
        store(vm.operand(0), result);
        return;
    }
    case 0x0b: // Negate.
    case 0x22: { // Bitwise NOT.
        const Word value = load<Bits<T>>(vm.operand(0));
        storeBits<T>(vm.operand(0), opcode == 0x0b ? 0u - value : ~value);
        return;
    }
    case 0x10: { // FSQRT followed by the stock CRT's truncating _ftol.
        if constexpr (std::is_signed_v<T>) {
            if (load<T>(vm.operand(0)) < 0) {
                storeBits<T>(vm.operand(0), ~Word{0});
                return;
            }
        } else {
            vm.operand(0);
        }
        const auto value = load<T>(vm.operand(0));
        const auto result = static_cast<Count>(std::sqrt(static_cast<double>(value)));
        storeBits<T>(vm.operand(0), static_cast<Word>(result));
        return;
    }
    case 0x14: // Greater than.
    case 0x15: // Greater than or equal.
    case 0x16: // Less than.
    case 0x17: // Less than or equal.
    case 0x18: // Equal.
    case 0x19: { // Not equal.
        const auto* rightCell = vm.operand(1);
        const auto left = load<T>(vm.operand(0));
        const auto right = load<T>(rightCell);
        Word result;
        switch (opcode) {
        case 0x14: result = left > right; break;
        case 0x15: result = left >= right; break;
        case 0x16: result = left < right; break;
        case 0x17: result = left <= right; break;
        case 0x18: result = left == right; break;
        default: result = left != right; break;
        }
        store(vm.operand(0), result);
        return;
    }
    case 0x21: // Form a writable string-element reference.
        if constexpr (std::is_same_v<T, Count>) {
            auto* handle = reinterpret_cast<StringHandle*>(vm.operand(0));
            vm.strings().detachForWrite(handle);
            const Word high = load<Word>(vm.operand(0)) << 16;
            const Word low = load<Word>(vm.operand(1)) & 0xffffu;
            store(vm.operand(2), high | low);
        }
        return;
    case 0x25: // Bitwise XOR.
    case 0x26: // Shift left.
    case 0x27: { // Shift right.
        const auto* rightCell = vm.operand(1);
        // Byte and word SHL read the count before resolving operand zero.
        Word right = 0;
        if constexpr (sizeof(T) < sizeof(Word)) {
            if (opcode == 0x26) {
                right = load<Bits<T>>(rightCell);
            }
        }
        const auto left = load<T>(vm.operand(0));
        if (sizeof(T) == sizeof(Word) || opcode != 0x26) {
            right = load<Bits<T>>(rightCell);
        }
        const Word bits = static_cast<Word>(left);
        const Word shift = right & 31u;
        Word result;
        if (opcode == 0x25) {
            result = bits ^ right;
        } else if (opcode == 0x26) {
            result = bits << shift;
        } else if ((bits & 0x80000000u) != 0) {
            // Signed payloads were sign-extended to a dword above.
            result = ~(~bits >> shift);
        } else {
            result = bits >> shift;
        }
        storeBits<T>(vm.operand(0), result);
        return;
    }
    case 0x28: // Minimum.
    case 0x29: { // Maximum.
        const auto* rightCell = vm.operand(1);
        const auto left = load<T>(vm.operand(0));
        const auto right = load<T>(rightCell);
        const bool chooseLeft = opcode == 0x28 ? left < right : left > right;
        const auto result = load<Bits<T>>(vm.operand(chooseLeft ? 0 : 1));
        store(vm.operand(0), result);
        return;
    }
    case 0x30: // Extend to dword.
        if constexpr (sizeof(T) < sizeof(Word)) {
            const Count value = load<T>(vm.operand(0));
            store(vm.operand(0), value);
        }
        return;
    case 0x31: { // Convert to single precision.
        const float result = static_cast<float>(load<T>(vm.operand(0)));
        store(vm.operand(0), result);
        return;
    }
    case 0x32: // Keep only the low byte.
        if constexpr (!std::is_same_v<T, Byte>) {
            const auto* source = vm.operand(0);
            auto* destination = vm.operand(0);
            store(destination, load<Byte>(source));
        }
        return;
    case 0x33: // Convert to word.
        if constexpr (std::is_same_v<T, Byte>) {
            const auto value = static_cast<std::uint16_t>(load<Byte>(vm.operand(0)));
            store(vm.operand(0), value);
        } else if constexpr (sizeof(T) == sizeof(Word)) {
            const auto* source = vm.operand(0);
            auto* destination = vm.operand(0);
            store(destination, load<std::uint16_t>(source));
        }
        return;
    case 0x40: { // Push to a four-byte slot, touching only the payload bytes.
        vm.stackOffset() = static_cast<Count>(static_cast<Word>(vm.stackOffset()) - 4u);
        auto* destination = vm.memoryBase() + vm.stackOffset();
        store(destination, load<Bits<T>>(vm.operand(0)));
        return;
    }
    case 0x41: // Pop. A nonpositive signed operand count discards the slot.
        if (operandCount != 0 && (operandCount & 0x80000000u) == 0) {
            const auto* source = vm.memoryBase() + vm.stackOffset();
            auto* destination = vm.operand(0);
            store(destination, load<Bits<T>>(source));
        }
        vm.stackOffset() = static_cast<Count>(static_cast<Word>(vm.stackOffset()) + 4u);
        return;
    default: // Native typed-table skip. The caller advances PC.
        return;
    }
}

} // namespace

void VmContext::runInteger(Byte type, Byte opcode, Word operandCount) {
    switch (type) {
    case 1: runTyped<Byte>(*this, opcode, operandCount); return;
    case 2: runTyped<Count>(*this, opcode, operandCount); return;
    case 5: runTyped<std::int16_t>(*this, opcode, operandCount); return;
    default: return;
    }
}

} // namespace nr2003::paintkit::script
