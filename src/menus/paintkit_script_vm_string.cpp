#include "paintkit_script_vm.h"

#include <cstdlib>
#include <cstring>

namespace nr2003::paintkit::script {
namespace {

using Byte = VmContext::Byte;
using Word = VmContext::Word;

Word loadWord(const Byte* cell) noexcept {
    Word word;
    std::memcpy(&word, cell, sizeof(word));
    return word;
}

void storeWord(Byte* cell, Word word) noexcept {
    std::memcpy(cell, &word, sizeof(word));
}

StringHandle* handleCell(Byte* cell) noexcept {
    return reinterpret_cast<StringHandle*>(cell);
}

Count offsetBy(Count offset, Word delta) noexcept {
    return static_cast<Count>(static_cast<Word>(offset) + delta);
}

} // namespace

void VmContext::runString(Byte opcode, Word operandCount) {
    switch (opcode) {
    case 0x03:
    case 0x04: {
        if (opcode == 0x03 && scratch[1] == 1) {
            return;
        }
        // Keep the address, not the value: resolving either operand can write the same scratch word.
        const auto* source = handleCell(operand(1));
        auto* destination = handleCell(operand(0));
        if (opcode == 0x03) {
            strings().assign(destination, source);
        } else {
            strings().append(destination, source);
        }
        return;
    }
    case 0x18:
    case 0x19: {
        const Word right = loadWord(operand(1));
        const Word left = loadWord(operand(0));
        const Count equal = strings().equal(left, right);
        storeWord(operand(0), opcode == 0x18 ? static_cast<Word>(equal) : Word(equal == 0));
        return;
    }
    case 0x21: {
        strings().detachForWrite(handleCell(operand(0)));
        const Word handle = loadWord(operand(0));
        const Word index = loadWord(operand(1));
        storeWord(operand(0), (handle << 16) | (index & 0xffffu));
        return;
    }
    case 0x40: {
        stackOffset() = offsetBy(stackOffset(), 0u - sizeof(Word));
        auto* slot = memoryBase() + stackOffset();
        storeWord(slot, loadWord(operand(0)));
        strings().retainOrMaterialize(loadWord(memoryBase() + stackOffset()));
        return;
    }
    case 0x41: {
        strings().release(handleCell(memoryBase() + stackOffset()));
        if (static_cast<Count>(operandCount) > 0) {
            const auto* slot = memoryBase() + stackOffset();
            auto* destination = operand(0);
            storeWord(destination, loadWord(slot));
        }
        stackOffset() = offsetBy(stackOffset(), sizeof(Word));
        return;
    }
    case 0x60: {
        if (static_cast<Count>(operandCount) < 2) {
            if (loadWord(operand(0)) == 0) {
                const auto handle = strings().create(nullptr);
                storeWord(operand(0), handle);
            } else {
                strings().retainOrMaterialize(loadWord(operand(0)));
            }
            return;
        }
        Word remaining = loadWord(operand(1));
        auto* cell = operand(0);
        for (; remaining != 0; --remaining, cell += sizeof(Word)) {
            const auto handle = loadWord(cell);
            if (handle == 0) {
                storeWord(cell, strings().create(nullptr));
            } else {
                strings().retainOrMaterialize(handle);
            }
        }
        return;
    }
    case 0x61: {
        if (static_cast<Count>(operandCount) < 2) {
            strings().release(handleCell(operand(0)));
            return;
        }
        Word remaining = loadWord(operand(1));
        auto* cell = operand(0);
        for (; remaining != 0; --remaining, cell += sizeof(Word)) {
            strings().release(handleCell(cell));
        }
        return;
    }
    case 0x63: {
        constexpr Word headBytes = 12;
        constexpr Word payloadBytesPerChunk = 60;
        constexpr Word recordBytes = 5;
        const Word length = loadWord(operand(1));
        auto* buffer = static_cast<Byte*>(std::malloc(length + 3u));
        auto* output = buffer;
        pc = offsetBy(pc, headBytes);
        Word remaining = static_cast<Word>(
            static_cast<Count>(length + payloadBytesPerChunk - 1u) /
            static_cast<Count>(payloadBytesPerChunk));
        for (; remaining != 0; --remaining) {
            if (pc < 0 || pc >= codeBytes || code[pc] != 0x62) {
                // Native rejection skips both conversion and free. Keep progress through prior chunks.
                pc = offsetBy(pc, 0u - headBytes);
                return;
            }
            const auto* chunk = code + pc;
            const Word words = chunk[1] & 0x0fu;
            for (Word i = 0; i < words; ++i) {
                std::memcpy(output, chunk + 3 + i * recordBytes, sizeof(Word));
                output += sizeof(Word);
            }
            pc = offsetBy(pc, 2 + recordBytes * words);
        }
        strings().replaceFromUtf8(handleCell(operand(0)), buffer, static_cast<Count>(length));
        std::free(buffer);
        // The outer interpreter adds the literal head width after this handler returns.
        pc = offsetBy(pc, 0u - headBytes);
        return;
    }
    }
}

} // namespace nr2003::paintkit::script
