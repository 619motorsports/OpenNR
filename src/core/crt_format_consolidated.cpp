#include "crt_formatted_output.h"
#include <cstdarg>
#include "crt_float_producer.h"
#include "crt_math_startup.h"
#include "crt_narrow_format_engine.h"
#include <cstring>

// === src/core/crt_format_wide.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 006C5990..006C59FE. Keep the untouched stream fields and both byte terminators.
std::int32_t __cdecl format_wide_006c5990(std::uint16_t* output, const std::uint16_t* format, ...) {
    CrtStream stream;
    auto& current = static_cast<volatile CrtStream&>(stream);
    current.buffer = reinterpret_cast<std::uint8_t*>(output);
    current.current = reinterpret_cast<std::uint8_t*>(output);
    current.flags = 0x42;
    va_list arguments;
    va_start(arguments, format);
    current.remaining = INT32_MAX;
    const auto result = crt_format_wide_stream_006cf045(&stream, format, arguments);
    va_end(arguments);
    auto remaining = static_cast<std::int32_t>(std::uint32_t(current.remaining) - 1u);
    current.remaining = remaining;
    if (remaining < 0) crt_flush_character_006cc4ac(0, &stream);
    else {
        *reinterpret_cast<volatile std::uint8_t*>(current.current) &= 0;
        current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(current.current) + 1u);
    }
    remaining = static_cast<std::int32_t>(std::uint32_t(current.remaining) - 1u);
    current.remaining = remaining;
    if (remaining < 0) crt_flush_character_006cc4ac(0, &stream);
    else *reinterpret_cast<volatile std::uint8_t*>(current.current) &= 0;
    return result;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/crt_format_extended.cpp ===
namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_format_extended_006d8bf4(std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::int32_t, void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x1c
        MOV EAX,dword ptr [EBP + 0x10]
        PUSH EBX
        MOV EBX,dword ptr [EBP + 0x1c]
        PUSH ESI
        MOV ECX,EAX
        MOV ESI,0x7fff
        AND ECX,0x8000
        AND EAX,ESI
        TEST CX,CX
        PUSH EDI
        MOV byte ptr [EBP + -0x1c],0xcc
        MOV byte ptr [EBP + -0x1b],0xcc
        MOV byte ptr [EBP + -0x1a],0xcc
        MOV byte ptr [EBP + -0x19],0xcc
        MOV byte ptr [EBP + -0x18],0xcc
        MOV byte ptr [EBP + -0x17],0xcc
        MOV byte ptr [EBP + -0x16],0xcc
        MOV byte ptr [EBP + -0x15],0xcc
        MOV byte ptr [EBP + -0x14],0xcc
        MOV byte ptr [EBP + -0x13],0xcc
        MOV byte ptr [EBP + -0x12],0xfb
        MOV byte ptr [EBP + -0x11],0x3f
        MOV dword ptr [EBP + -0x4],0x1
        MOV EDX,EAX
        JZ producer_006d8c56
        MOV byte ptr [EBX + 0x2],0x2d
        JMP producer_006d8c5a
    producer_006d8c56:
        MOV byte ptr [EBX + 0x2],0x20
    producer_006d8c5a:
        MOV EDI,dword ptr [EBP + 0xc]
        TEST DX,DX
        JNZ producer_006d8c80
        TEST EDI,EDI
        JNZ producer_006d8c80
        CMP dword ptr [EBP + 0x8],EDI
        JNZ producer_006d8c80
    producer_006d8c6b:
        AND word ptr [EBX],0x0
        MOV byte ptr [EBX + 0x2],0x20
        MOV byte ptr [EBX + 0x3],0x1
        MOV byte ptr [EBX + 0x4],0x30
        JMP producer_006d8e7e
    producer_006d8c80:
        CMP DX,SI
        JNZ producer_006d8cff
        MOV EAX,0x80000000
        MOV word ptr [EBX],0x1
        CMP EDI,EAX
        JNZ producer_006d8c99
        CMP dword ptr [EBP + 0x8],0x0
        JZ producer_006d8ca8
    producer_006d8c99:
        TEST EDI,0x40000000
        JNZ producer_006d8ca8
        PUSH offset crt_signaling_nan_text_00700ab8
        JMP producer_006d8cee
    producer_006d8ca8:
        TEST CX,CX
        JZ producer_006d8cc2
        CMP EDI,0xc0000000
        JNZ producer_006d8cc2
        CMP dword ptr [EBP + 0x8],0x0
        JNZ producer_006d8ce9
        PUSH offset crt_indefinite_text_00700ab0
        JMP producer_006d8cd1
    producer_006d8cc2:
        CMP EDI,EAX
        JNZ producer_006d8ce9
        CMP dword ptr [EBP + 0x8],0x0
        JNZ producer_006d8ce9
        PUSH offset crt_infinity_text_00700aa8
    producer_006d8cd1:
        LEA EAX,[EBX + 0x4]
        PUSH EAX
        CALL crt_strcpy_006d3a20
        POP ECX
        MOV byte ptr [EBX + 0x3],0x5
        POP ECX
    producer_006d8ce0:
        AND dword ptr [EBP + -0x4],0x0
        JMP producer_006d8e57
    producer_006d8ce9:
        PUSH offset crt_quiet_nan_text_00700aa0
    producer_006d8cee:
        LEA EAX,[EBX + 0x4]
        PUSH EAX
        CALL crt_strcpy_006d3a20
        POP ECX
        MOV byte ptr [EBX + 0x3],0x6
        POP ECX
        JMP producer_006d8ce0
    producer_006d8cff:
        MOVZX EAX,DX
        MOV ECX,EDI
        MOV ESI,EAX
        SHR ECX,0x18
        IMUL EAX,EAX,0x4d10
        SHR ESI,0x8
        AND word ptr [EBP + -0x10],0x0
        PUSH 0x1
        LEA ECX,[ESI + ECX*2]
        MOV word ptr [EBP + -0x6],DX
        IMUL ECX,ECX,0x4d
        MOV dword ptr [EBP + -0xa],EDI
        LEA ESI,[ECX + EAX + 0xecbced0c]
        MOV EAX,dword ptr [EBP + 0x8]
        SAR ESI,0x10
        MOV dword ptr [EBP + -0xe],EAX
        MOVSX EAX,SI
        NEG EAX
        PUSH EAX
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_scale_extended_006d962a
        ADD ESP,0xc
        CMP word ptr [EBP + -0x6],0x3fff
        JC producer_006d8d60
        LEA EAX,[EBP + -0x1c]
        INC ESI
        PUSH EAX
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_multiply_extended_006d940a
        POP ECX
        POP ECX
    producer_006d8d60:
        TEST byte ptr [EBP + 0x18],0x1
        MOV word ptr [EBX],SI
        JZ producer_006d8d7a
        MOV EDI,dword ptr [EBP + 0x14]
        MOVSX EAX,SI
        ADD EDI,EAX
        TEST EDI,EDI
        JG producer_006d8d7d
        JMP producer_006d8c6b
    producer_006d8d7a:
        MOV EDI,dword ptr [EBP + 0x14]
    producer_006d8d7d:
        CMP EDI,0x15
        JLE producer_006d8d85
        PUSH 0x15
        POP EDI
    producer_006d8d85:
        MOVZX ESI,word ptr [EBP + -0x6]
        SUB ESI,0x3ffe
        AND word ptr [EBP + -0x6],0x0
        MOV dword ptr [EBP + 0x1c],0x8
    producer_006d8d9b:
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_shift_extended_left_006d85c5
        DEC dword ptr [EBP + 0x1c]
        POP ECX
        JNZ producer_006d8d9b
        TEST ESI,ESI
        JGE producer_006d8dc5
        NEG ESI
        AND ESI,0xff
        JLE producer_006d8dc5
    producer_006d8db8:
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_shift_extended_right_006d85f3
        DEC ESI
        POP ECX
        JNZ producer_006d8db8
    producer_006d8dc5:
        LEA ECX,[EDI + 0x1]
        LEA EAX,[EBX + 0x4]
        TEST ECX,ECX
        MOV dword ptr [EBP + 0x1c],EAX
        JLE producer_006d8e22
        MOV dword ptr [EBP + 0x14],ECX
    producer_006d8dd5:
        LEA ESI,[EBP + -0x10]
        LEA EDI,[EBP + 0x8]
        MOVSD
        MOVSD
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        MOVSD
        CALL crt_shift_extended_left_006d85c5
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_shift_extended_left_006d85c5
        LEA EAX,[EBP + 0x8]
        PUSH EAX
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_add_extended_words_006d8567
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_shift_extended_left_006d85c5
        MOV AL,byte ptr [EBP + -0x5]
        MOV ECX,dword ptr [EBP + 0x1c]
        AND byte ptr [EBP + -0x5],0x0
        ADD ESP,0x14
        ADD AL,0x30
        INC dword ptr [EBP + 0x1c]
        DEC dword ptr [EBP + 0x14]
        MOV byte ptr [ECX],AL
        JNZ producer_006d8dd5
        MOV EAX,dword ptr [EBP + 0x1c]
    producer_006d8e22:
        MOV CL,byte ptr [EAX + -0x1]
        DEC EAX
        DEC EAX
        CMP CL,0x35
        LEA ECX,[EBX + 0x4]
        JL producer_006d8e5f
    producer_006d8e2f:
        CMP EAX,ECX
        JC producer_006d8e42
        CMP byte ptr [EAX],0x39
        JNZ producer_006d8e3e
        MOV byte ptr [EAX],0x30
        DEC EAX
        JMP producer_006d8e2f
    producer_006d8e3e:
        CMP EAX,ECX
        JNC producer_006d8e46
    producer_006d8e42:
        INC EAX
        INC word ptr [EBX]
    producer_006d8e46:
        INC byte ptr [EAX]
    producer_006d8e48:
        SUB AL,BL
        SUB AL,0x3
        MOV byte ptr [EBX + 0x3],AL
        MOVSX EAX,AL
        AND byte ptr [EAX + EBX + 0x4],0x0
    producer_006d8e57:
        MOV EAX,dword ptr [EBP + -0x4]
    producer_006d8e5a:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    producer_006d8e5f:
        CMP EAX,ECX
        JC producer_006d8e6f
        CMP byte ptr [EAX],0x30
        JNZ producer_006d8e6b
        DEC EAX
        JMP producer_006d8e5f
    producer_006d8e6b:
        CMP EAX,ECX
        JNC producer_006d8e48
    producer_006d8e6f:
        AND word ptr [EBX],0x0
        MOV byte ptr [EBX + 0x2],0x20
        MOV byte ptr [EBX + 0x3],0x1
        MOV byte ptr [ECX],0x30
    producer_006d8e7e:
        AND byte ptr [EBX + 0x5],0x0
        PUSH 0x1
        POP EAX
        JMP producer_006d8e5a
    }
}

}

// === src/core/crt_format.cpp ===
namespace nr2003::core {

// Main 006C4F81. The string stream uses the same writer as file streams.
std::int32_t __cdecl format_006c4f81(char* output, const char* format, ...) {
    CrtStream stream;
    auto& fields = static_cast<volatile CrtStream&>(stream);
    fields.buffer = reinterpret_cast<std::uint8_t*>(output);
    fields.current = reinterpret_cast<std::uint8_t*>(output);
    fields.flags = 0x42;
    va_list arguments;
    va_start(arguments, format);
    fields.remaining = INT32_MAX;
    const auto written = crt_format_stream_006cc5c4(&stream, format, arguments);
    va_end(arguments);
    const auto remaining = static_cast<std::int32_t>(std::uint32_t(fields.remaining) - 1u);
    fields.remaining = remaining;
    if (remaining < 0) crt_flush_character_006cc4ac(0, &stream);
    else *reinterpret_cast<volatile std::uint8_t*>(fields.current) = 0;
    return written;
}

}

// === src/core/crt_format_stream.cpp ===
namespace nr2003::core {

// Main 006CC5C4. Keep the Main stream and locale owners.
std::int32_t __cdecl crt_format_stream_006cc5c4(CrtStream* stream, const char* format, const void* arguments) {
    static constexpr NarrowFormatLocale locale{
        &ctype_table_0075d250, &crt_null_string_0075d480, &crt_null_wide_0075d484,
        crt_wide_character_006d7144, crt_float_entries_0075d468,
    };
    struct Output {
        CrtStream* stream;
        void put(int byte, std::int32_t& count) { crt_output_character_006ccd05(byte, stream, &count); }
        void repeat(int byte, std::int32_t length, std::int32_t& count) {
            crt_output_repeated_006ccd3a(byte, length, stream, &count);
        }
        void span(const char* text, std::int32_t length, std::int32_t& count) {
            crt_output_span_006ccd6b(text, length, stream, &count);
        }
    } output{stream};
    return narrow_format::print(output, format, arguments, locale);
}

}

// === src/core/crt_format_arguments.cpp ===
namespace nr2003::core {

namespace {
template <class T, unsigned SlotSize>
T read_argument(const void** cursor) {
    auto& slot = *static_cast<const void* volatile*>(cursor);
    slot = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(slot) + SlotSize);
    const auto address = reinterpret_cast<std::uintptr_t>(slot) - SlotSize;
    T value;
    std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof value);
    return value;
}
}

// 006CCDA3, 006CCDB0, and 006CCDC0 advance the cursor before reading.
std::uint32_t __cdecl crt_format_argument32_006ccda3(const void** cursor) {
    return read_argument<std::uint32_t, 4>(cursor);
}

std::uint64_t __cdecl crt_format_argument64_006ccdb0(const void** cursor) {
    return read_argument<std::uint64_t, 8>(cursor);
}

std::uint16_t __cdecl crt_format_argument16_006ccdc0(const void** cursor) {
    return read_argument<std::uint16_t, 4>(cursor);
}

}
