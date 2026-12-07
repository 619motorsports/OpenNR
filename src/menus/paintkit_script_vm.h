#pragma once
#include "../platform/msvc_alias.h"

#include "paintkit_script_strings.h"

namespace nr2003::paintkit::script {

class ScriptEngine;
struct BackingMemory;

struct VmContext {
    using Byte = std::uint8_t;
    using Word = std::uint32_t;

    const Byte* code;
    Count codeBytes;
    Count pc;
    ScriptEngine* engine;
    BackingMemory* memory;
    Count localsAndArgsBytes;
    Count expectedArgBytes;

    // Modes, values, and registers share one caller frame.
    Word scratch[36];

    Word __thiscall run();
    Count frameOffset() const noexcept;
    void executeNested(Word id, Count argc);
    Word sendMessage(Message& message);
    Byte* operand(Word index) noexcept;
    Byte* address(Count index) noexcept;
    Byte* memoryBase() const noexcept;
    Count& stackOffset() noexcept;
    StringPool& strings() noexcept;
    void runTrigonometry(Byte opcode);

    void runInteger(Byte type, Byte opcode, Word operandCount);
    void runFloat(Byte opcode, Word operandCount);
    void runString(Byte opcode, Word operandCount);
};

NR_ASSERT_LAYOUT_32((offsetof(VmContext, scratch) == 0x1c && sizeof(VmContext) == 0xac), "");

} // namespace nr2003::paintkit::script
