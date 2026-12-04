#include "paintkit_script_vm.h"

#include <cstdlib>
#include <cstring>
#include <new>

namespace nr2003::paintkit::script {
namespace {
using Byte = VmContext::Byte;
using Word = VmContext::Word;
constexpr Word valueBase = 5;
constexpr Word rebasedSlot = 10;
constexpr Word registerBase = 11;

Word readWord(const Byte* address) noexcept {
    Word value;
    std::memcpy(&value, address, sizeof(value));
    return value;
}

void writeWord(Byte* address, Word value) noexcept {
    std::memcpy(address, &value, sizeof(value));
}

Count addOffset(Count offset, Word delta) noexcept {
    return static_cast<Count>(static_cast<Word>(offset) + delta);
}
} // namespace

// 100029D0. Negative offsets refer to the current frame.
VmContext::Byte* VmContext::address(Count index) noexcept {
    if (index < 0) return memoryBase() + addOffset(frameOffset(), static_cast<Word>(index));
    if (index <= 0x60) return reinterpret_cast<Byte*>(scratch + registerBase + index);
    return memoryBase() + index;
}

// 10002A10. All mode-four operands reuse the same word.
VmContext::Byte* VmContext::operand(Word index) noexcept {
    auto& value = scratch[valueBase + index];
    switch (scratch[index]) {
    case 1:
        return reinterpret_cast<Byte*>(&value);
    case 2:
        return address(static_cast<Count>(value));
    case 3:
        return address(static_cast<Count>(readWord(address(static_cast<Count>(value)))));
    case 4:
        scratch[rebasedSlot] = (static_cast<Count>(value) < 0)
            ? value + static_cast<Word>(frameOffset()) : value;
        return reinterpret_cast<Byte*>(&scratch[rebasedSlot]);
    case 5: {
        const Word cell = readWord(address(static_cast<Count>(value)));
        const auto handle = static_cast<Word>(static_cast<Count>(cell) >> 16);
        const auto unit = static_cast<Count>(cell & 0xffffu);
        const auto* entry = strings().find(handle);
        return entry && unit < entry->length
            ? reinterpret_cast<Byte*>(entry->data + unit) : memoryBase();
    }
    default:
        return memoryBase();
    }
}

// 10001A10. Operations can change PC before the normal advance.
VmContext::Word __thiscall VmContext::run() {
    while (pc >= 0 && pc < codeBytes) {
        const auto* instruction = code + pc;
        const auto opcode = instruction[0];
        const auto type = static_cast<Byte>(instruction[1] >> 4);
        const Word count = instruction[1] & 0xfu;
        const auto* item = instruction + 2;
        for (Word index = 0; index < count; ++index, item += 5) {
            scratch[index] = item[0];
            auto& value = scratch[valueBase + index];
            if (item[0] != 1 || type == 1 || type == 2 || type == 3 || type == 8) {
                value = readWord(item + 1);
            } else if (type == 5) {
                std::memcpy(&value, item + 1, sizeof(std::uint16_t));
            }
        }

        const auto word = [this](Word i) { return readWord(operand(i)); };
        const auto put = [this](Word i, Word value) { writeWord(operand(i), value); };
        const auto cell = [this](Word i) { return reinterpret_cast<StringHandle*>(operand(i)); };
        switch (opcode) {
        case 0x00:
            break;
        case 0x0c:
            put(0, word(0) != 0 && word(1) != 0);
            break;
        case 0x0d:
            put(0, word(0) != 0 || word(1) != 0);
            break;
        case 0x0e: {
            const bool right = word(1) != 0;
            put(0, (word(0) != 0) != right);
            break;
        }
        case 0x0f:
            put(0, word(0) == 0);
            break;
        case 0x11: {
            auto lower = word(0);
            const auto upper = word(1);
            if (static_cast<Count>(upper) > static_cast<Count>(lower)) {
                const auto value = std::rand();
                const auto extent = static_cast<Count>(upper - lower + 1);
                lower += static_cast<Word>(value % extent);
            }
            put(0, lower);
            break;
        }
        case 0x12: {
            const auto* argc = count > 2 ? operand(1) : nullptr;
            const auto id = word(0);
            executeNested(id, argc ? static_cast<Count>(readWord(argc)) : -1);
            if (count > 1) {
                auto* destination = operand(count - 1);
                writeWord(destination, readWord(memoryBase() + addOffset(stackOffset(), static_cast<Word>(-4))));
            }
            break;
        }
        case 0x13: {
            const auto bytes = sizeof(Message) + sizeof(Word) * word(1);
            auto* packet = ::new (std::malloc(bytes)) Message;
            packet->id = word(0);
            packet->argumentCount = word(1);
            packet->size = sizeof(Message) + sizeof(Word) * packet->argumentCount;
            auto* arguments = reinterpret_cast<Byte*>(packet + 1);
            for (Word i = 0; i < packet->argumentCount; ++i) {
                const auto value = readWord(memoryBase() + addOffset(stackOffset(), sizeof(Word) * i));
                writeWord(arguments + sizeof(Word) * (packet->argumentCount - 1 - i), value);
            }
            const auto result = sendMessage(*packet);
            std::free(packet);
            if (count > 2) put(count - 1, result);
            break;
        }
        case 0x20: {
            const auto result = count != 0 ? word(0) : 0;
            pc = addOffset(pc, 2 + 5 * count);
            return result;
        }
        case 0x42: {
            const auto words = word(0);
            stackOffset() = addOffset(stackOffset(), sizeof(Word) * words);
            break;
        }
        case 0x43: {
            stackOffset() = addOffset(stackOffset(), static_cast<Word>(-4));
            const auto offset = word(0);
            const auto* result = offset == 0 ? nullptr : (offset <= 0x60
                ? memoryBase() + offset : address(static_cast<Count>(offset)));
            writeWord(memoryBase() + stackOffset(), reinterpret_cast<std::uintptr_t>(result));
            break;
        }
        case 0x50:
        case 0x51:
        case 0x52:
            if (opcode == 0x50 || (scratch[registerBase] == 0) == (opcode == 0x51)) {
                const auto delta = word(0);
                pc = addOffset(pc, delta);
            }
            break;
        case 0x70: {
            const auto length = strings().length(word(0));
            if (count > 1) put(1, length);
            break;
        }
        case 0x71: {
            const auto last = static_cast<Count>(word(3));
            const auto first = static_cast<Count>(word(2));
            const auto* source = cell(0);
            auto* destination = cell(1);
            const auto length = strings().copyRange(destination, source, first, last);
            if (count > 4) put(4, length);
            break;
        }
        case 0x72: {
            const auto position = static_cast<Count>(word(2));
            const auto* source = cell(0);
            auto* destination = cell(1);
            const auto length = strings().insert(destination, source, position);
            if (count > 3) put(3, length);
            break;
        }
        case 0x73: {
            const auto last = static_cast<Count>(word(2));
            const auto first = static_cast<Count>(word(1));
            const auto length = strings().erase(cell(0), first, last);
            if (count > 3) put(3, length);
            break;
        }
        case 0x74: {
            const auto requested = static_cast<Count>(word(1));
            const auto length = strings().resize(cell(0), requested);
            if (count > 2) put(2, length);
            break;
        }
        case 0x75: case 0x76: case 0x77: case 0x78: case 0x79: case 0x7a:
            runTrigonometry(opcode);
            break;
        default:
            switch (type) {
            case 1: case 2: case 5: runInteger(type, opcode, count); break;
            case 3: runFloat(opcode, count); break;
            case 8: runString(opcode, count); break;
            }
            break;
        }
        pc = addOffset(pc, 2 + 5 * count);
    }
    return 0;
}
} // namespace nr2003::paintkit::script
