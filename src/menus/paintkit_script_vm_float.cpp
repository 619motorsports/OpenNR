#include "paintkit_script_vm.h"
#include "core/x87_trig.h"

#include <cerrno>
#include <cfenv>
#include <cmath>
#include <cstring>

namespace nr2003::paintkit::script {
namespace {
using Byte = VmContext::Byte;
using Word = VmContext::Word;

template<class T>
T load(const Byte* address) noexcept {
    T value;
    std::memcpy(&value, address, sizeof(value));
    return value;
}

template<class T>
void store(Byte* address, T value) noexcept {
    std::memcpy(address, &value, sizeof(value));
}

Count moveStack(Count offset, int step) noexcept {
    return static_cast<Count>(static_cast<Word>(offset) + static_cast<Word>(step));
}

bool lessOrUnordered(float left, float right) noexcept {
    return !(left >= right);
}

// 1000990C. The invalid 64-bit result has a zero low word.
Word truncateFloat(float value) {
    if (!(value >= -0x1p63f && value < 0x1p63f)) {
        std::feraiseexcept(FE_INVALID);
        return 0;
    }
    return static_cast<Word>(static_cast<std::int64_t>(value));
}

// 1000978D and 1000985D. Both inverse functions form the same triangle.
long double inverseAngle(long double value, bool cosine) {
    if (!(value >= -1.0L && value <= 1.0L)) {
        errno = EDOM;
        return -__builtin_nanl("");
    }
    const auto side = __builtin_sqrtl((value + 1.0L) * (1.0L - value));
    return cosine ? core::binding_atan(side, value) : core::binding_atan(value, side);
}
} // namespace

// 10004470. Keep raw copies separate from arithmetic on the same four bytes.
void VmContext::runFloat(Byte opcode, Word count) {
    const auto input = [this](Word i) { return load<float>(operand(i)); };
    switch (opcode) {
    case 0x01:
    case 0x02: {
        auto* cell = operand(0);
        const auto value = load<float>(cell);
        store(cell, value + (opcode == 0x01 ? 1.0f : -1.0f));
        break;
    }
    case 0x03: {
        auto* source = operand(1);
        auto* destination = operand(0);
        store(destination, load<Word>(source));
        break;
    }
    case 0x04: case 0x05: case 0x06: case 0x07: {
        auto* destination = operand(0);
        const auto* source = operand(1);
        const auto left = load<float>(destination);
        const auto right = load<float>(source);
        if (opcode == 0x04) store(destination, left + right);
        else if (opcode == 0x05) store(destination, left - right);
        else if (opcode == 0x06) store(destination, right * left);
        else store(destination, left / right);
        break;
    }
    case 0x08:
        store(operand(0), 0u);
        break;
    case 0x09: {
        auto* source = operand(0);
        if (lessOrUnordered(load<float>(source), 0.0f)) {
            const auto result = -input(0);
            store(operand(0), result);
        } else {
            source = operand(0);
            auto* destination = operand(0);
            store(destination, load<Word>(source));
        }
        break;
    }
    case 0x0a: {
        float sign;
        if (lessOrUnordered(input(0), 0.0f)) sign = -1.0f;
        else sign = input(0) == 0.0f ? 0.0f : 1.0f;
        store(operand(0), sign);
        break;
    }
    case 0x0b: {
        const auto value = -input(0);
        store(operand(0), value);
        break;
    }
    case 0x10: {
        if (lessOrUnordered(input(0), 0.0f)) {
            store(operand(0), -1.0f);
        } else {
            const auto value = static_cast<float>(__builtin_sqrtl(input(0)));
            store(operand(0), value);
        }
        break;
    }
    case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: {
        auto* leftAddress = operand(0);
        const auto* rightAddress = operand(1);
        const auto left = load<float>(leftAddress);
        const auto right = load<float>(rightAddress);
        bool condition;
        switch (opcode) {
        case 0x14: condition = left > right; break;
        case 0x15: condition = left >= right; break;
        case 0x16: condition = lessOrUnordered(left, right); break;
        case 0x17: condition = !(left > right); break;
        case 0x18: condition = left == right || std::isunordered(left, right); break;
        default: condition = left != right && !std::isunordered(left, right); break;
        }
        store(operand(0), static_cast<Word>(condition));
        break;
    }
    case 0x28: case 0x29: {
        const auto first = input(0);
        const auto second = input(1);
        const bool useFirst = opcode == 0x28 ? second > first : lessOrUnordered(second, first);
        const auto result = input(useFirst ? 0 : 1);
        store(operand(0), result);
        break;
    }
    case 0x30: case 0x32: case 0x33: {
        const auto value = truncateFloat(input(0));
        auto* destination = operand(0);
        if (opcode == 0x30) store(destination, value);
        else if (opcode == 0x32) store(destination, static_cast<Byte>(value));
        else store(destination, static_cast<std::uint16_t>(value));
        break;
    }
    case 0x40: {
        stackOffset() = moveStack(stackOffset(), -4);
        auto* destination = memoryBase() + stackOffset();
        store(destination, load<Word>(operand(0)));
        break;
    }
    case 0x41:
        if (count != 0) {
            const auto* source = memoryBase() + stackOffset();
            auto* destination = operand(0);
            store(destination, load<Word>(source));
        }
        stackOffset() = moveStack(stackOffset(), 4);
        break;
    }
}

// 1000262F..10002712. Store each result at the original single precision.
void VmContext::runTrigonometry(Byte opcode) {
    const auto value = static_cast<long double>(load<float>(operand(0)));
    float result;
    switch (opcode) {
    case 0x75: result = static_cast<float>(core::binding_sin(value)); break;
    case 0x76: result = static_cast<float>(core::binding_cos(value)); break;
    case 0x77: result = static_cast<float>(std::tan(static_cast<double>(value))); break;
    case 0x78: result = static_cast<float>(inverseAngle(value, false)); break;
    case 0x79: result = static_cast<float>(inverseAngle(value, true)); break;
    default: result = static_cast<float>(core::binding_atan(value, 1.0L)); break;
    }
    store(operand(0), result);
}
} // namespace nr2003::paintkit::script
