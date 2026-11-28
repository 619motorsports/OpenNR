#include "crt_arguments.h"

namespace nr2003::core {

// Main 006D0821..006D08B9. Keep both parser outputs live across allocation.
__declspec(noinline) void __cdecl crt_initialize_arguments_006d0821() {
    if (*static_cast<const volatile std::int32_t*>(&crt_multibyte_initialized_00fafca8) == 0) {
        crt_initialize_multibyte_006d63b9();
    }
    GetModuleFileNameA(nullptr, crt_program_buffer_00f9f3c4, 0x104);
    auto* command = *static_cast<char* const volatile*>(&crt_command_line_00fafcb4);
    *static_cast<char* volatile*>(&crt_program_name_00f9f22c) = crt_program_buffer_00f9f3c4;
    if (*reinterpret_cast<const volatile unsigned char*>(command) == 0) command = crt_program_buffer_00f9f3c4;

    std::int32_t count, bytes;
    crt_parse_arguments_006d08ba(command, nullptr, nullptr, &count, &bytes);
    const auto measured_bytes = static_cast<std::uint32_t>(*static_cast<const volatile std::int32_t*>(&bytes));
    const auto measured_count = static_cast<std::uint32_t>(*static_cast<const volatile std::int32_t*>(&count));
    auto* const arguments = static_cast<char**>(crt_allocate_006c683a(measured_bytes + measured_count * 4u));
    if (arguments == nullptr) crt_message_exit_006c6708(8);

    const auto current_count = static_cast<std::uint32_t>(*static_cast<const volatile std::int32_t*>(&count));
    auto* const text = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(arguments) + current_count * 4u);
    crt_parse_arguments_006d08ba(command, arguments, text, &count, &bytes);
    const auto final_count = static_cast<std::uint32_t>(*static_cast<const volatile std::int32_t*>(&count));
    *static_cast<char** volatile*>(&crt_argument_vector_00f9f214) = arguments;
    *reinterpret_cast<volatile std::uint32_t*>(&crt_argument_count_00f9f210) = final_count - 1u;
}

}

