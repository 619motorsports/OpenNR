#pragma once
#include <cstdint>

namespace nr2003::core {
// The exception prolog has a private EAX/EBP frame contract.
void* __fastcall assign_native_substring_0062e040(void*, void*, const void*, std::uint32_t, std::uint32_t);
void __fastcall reset_native_string_0062e250(void*, void*, std::uint32_t);
void* __fastcall assign_native_text_00630d80(void*, void*, const char*, std::uint32_t);
void __fastcall terminate_native_string_00630f10(void*, void*, std::uint32_t);
void* __fastcall erase_native_character_span_00630e20(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall reserve_native_string_00630f30(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl native_string_limit_006335c0();
void __fastcall grow_native_string_006335d0(void*, void*, std::uint32_t);
void __fastcall detach_native_string_006336c0(void*, void*);
void* __fastcall construct_native_exception_006c8345(void*, void*);
void* __fastcall copy_native_exception_message_006c8372(void*, void*, const char**);
void __stdcall raise_native_cpp_exception_006c843b(void*, const void*);
void __cdecl throw_native_string_length_006d9d10();
void __cdecl throw_native_string_position_006d9f3c();
void* __fastcall construct_native_string_exception_006d9d6a(void*, void*, const void*);
extern std::uint8_t game_view_empty_wide_text_006fc614[];
std::uint32_t __cdecl native_wide_string_limit_00633f80();
std::uint32_t __fastcall grow_native_wide_string_00633f90(void*, void*, std::uint32_t);
std::uint8_t __fastcall reserve_native_wide_string_00631310(void*, void*, std::uint32_t, std::uint32_t);
void __fastcall detach_native_wide_string_00634090(void*, void*);
void __fastcall terminate_native_wide_string_006312f0(void*, void*, std::uint32_t);
void* __cdecl copy_native_wide_words_0062c860(void*, const void*, std::uint32_t);
void* __cdecl move_native_wide_words_0062d730(void*, const void*, std::uint32_t);
void __cdecl construct_native_character_copy_00634d20(void*, const void*);
void* __fastcall construct_native_character_substring_00640680(const void*, void*, void*,
    std::uint32_t, std::uint32_t);
void __cdecl native_cpp_exception_prolog_006dad1c();
extern "C" std::uint8_t protocol_native_view_00757aec[];
extern "C" std::uint8_t protocol_native_view_006fcb80[];
extern "C" std::uint8_t protocol_native_view_00705d60[];
extern "C" const std::uint8_t protocol_native_view_006fc5f8[];
extern "C" const char protocol_native_view_00700b08[];
extern "C" std::uint8_t protocol_native_view_00712c60[];
extern "C" std::uint8_t protocol_native_view_00700afc[];
extern "C" const char protocol_native_view_00700b3c[];
extern "C" std::uint8_t protocol_native_view_00712d88[];
extern "C" std::uint8_t protocol_native_view_00700b30[];
extern "C" const std::uint32_t protocol_native_view_00700b28;
extern "C" std::uint8_t protocol_native_view_00700b1c[];
extern "C" std::uint32_t __cdecl protocol_native_handler_006dc3c0(void*, void*, void*, void*);
extern "C" std::uint32_t __cdecl protocol_native_handler_006dee78(void*, void*, void*, void*);
extern "C" std::uint32_t __cdecl protocol_native_handler_006e8174(void*, void*, void*, void*);
extern "C" std::uint32_t __cdecl protocol_native_handler_006e8188(void*, void*, void*, void*);
extern "C" std::uint32_t __cdecl protocol_native_handler_006e81d8(void*, void*, void*, void*);
}
