#include "session_transfer_external.h"
#include "session_transfer_submit.h"
#include "session_transfer_match.h"
#include "socket_startup.h"

namespace nr2003::network {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// NR2003.exe 005C3760..005C37EE, 143 bytes.
__declspec(noinline) std::uint32_t __cdecl submit_external_transfer_005c3760(
    std::uint8_t* volatile input_context, std::uint32_t flags, std::uint32_t bytes,
    const void* input_buffer, std::uint32_t argument) {
    struct Captures { std::uint8_t* context; std::uint8_t* record; } volatile captured;
    captured.context = input_context;
    input_context = captured.context + 0xB6;
    captured.record = static_cast<std::uint8_t*>(::ringbufHead(input_context));
    if (captured.record == nullptr)
        return 0;
    const auto captured_bytes = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    const auto captured_buffer = *reinterpret_cast<const void* volatile*>(&input_buffer);
    const auto captured_argument = *reinterpret_cast<volatile std::uint32_t*>(&argument);
    field<std::uint32_t>(captured.record, 0) = captured_bytes;
    field<std::uint32_t>(captured.record, 4) = 0;
    field<std::uint32_t>(captured.record, 8) = 0;
    field<std::uint32_t>(captured.record, 12) = 0;
    field<std::uint32_t>(captured.record, 16) = 0;
    field<const void*>(captured.record, 20) = captured_buffer;
    field<std::uint32_t>(captured.record, 24) = captured_argument;
    const auto now = interrupt_count_005f7cd0();
    field<std::uint32_t>(captured.record, 28) = static_cast<std::uint32_t>(now);
    const auto current_flags = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    field<std::uint8_t>(captured.record, 0x20) = 0;
    field<std::uint8_t>(captured.record, 0x21) = current_flags;
    const auto tag = next_context_transfer_tag_005c4140(captured.context);
    field<std::uint8_t>(captured.record, 0x22) = static_cast<std::uint8_t>(tag);
    const auto pending = field<std::int32_t>(captured.context, 0x2A);
    field<std::uint8_t>(captured.record, 0x23) = 0;
    if (pending <= 0)
        field<std::int32_t>(captured.context, 0x2A) = 1;
    ::ringbufAdvanceHead(input_context, 1);
    return 1;
}

// NR2003.exe 005C3870..005C38A3, 52 bytes. Only AL is a result.
__declspec(noinline) std::uint8_t __cdecl external_transfer_available_005c3870(
    std::uint8_t* input_context, std::uint32_t identifier) {
    struct Capture { std::uint8_t* context; std::uint32_t matched; } volatile captured;
    captured.context = input_context;
    if (::ringbufHead(captured.context + 0xB6) == nullptr)
        return 0;
    // The native caller passes the complete identifier word to this BYTE consumer.
    __asm {
        mov eax, identifier
        mov ecx, captured.context
        push 0
        push eax
        push ecx
        call matching_context_transfer_005c37f0
        add esp, 12
        mov captured.matched, eax
    }
    return static_cast<std::uint8_t>(captured.matched) == 0 ? 1 : 0;
}

}
