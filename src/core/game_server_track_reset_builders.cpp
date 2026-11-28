#include "game_server_track_reset_providers.h"

#include "x87_integer.h"
#include "x87_trig.h"

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl quantize_track_reset_position_0051690a(float);
#else
namespace nr2003::core {
#endif
namespace {
using Word = std::uint32_t;
using nr2003::core::binding_atan;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_truncate_integer;
using nr2003::core::track_reset_field;

#if defined(NR2003_SERVER_TRACK_RESET)
constexpr auto quantize_position = quantize_track_reset_position_0051690a;
const auto* const linear_scale = server_zero_state_00760000 + (0x00e0a764 - 0x00760000);
const auto* const angular_scale = server_zero_state_00760000 + (0x00e0a72c - 0x00760000);
#else
constexpr auto quantize_position = quantize_track_reset_position_00516dfa;
const auto* const linear_scale = track_reset_scale_00e0b6f4;
const auto* const angular_scale = track_reset_scale_00e0b6bc;
#endif

void* current_frame(void* model) {
    using GetFrame = void* (__thiscall*)(void*);
    const auto* table = track_reset_field<const void*>(model, 0);
    return track_reset_field<GetFrame>(table, 0x1c)(model);
}

__forceinline Word write_position_words(void* frame, const volatile Word* incoming) {
    const auto along = __builtin_bit_cast(float, static_cast<Word>(track_reset_field<Word>(frame, 0x3c)));
    const auto first = quantize_position(along);
    track_reset_field<Word>(reinterpret_cast<void*>(incoming[0]), 0) = first;

    const auto scale = binding_load_float(track_reset_field<float>(linear_scale, 0));
    const auto scaled = binding_multiply_float(scale, track_reset_field<float>(frame, 0x40));
    const auto second = static_cast<Word>(binding_truncate_integer(scaled));
    track_reset_field<Word>(reinterpret_cast<void*>(incoming[1]), 0) = second;
    return second;
}
}

// Main 005A2BC0 / Server 005A26D0. Reload each output pointer at its write.
#if defined(NR2003_SERVER_TRACK_RESET)
__declspec(noinline) Word __cdecl build_track_reset_three_005a26d0(
#else
__declspec(noinline) Word __cdecl build_track_reset_three_005a2bc0(
#endif
    void* first_arg, volatile Word* second_arg, void* third_arg, void* model_arg) {
    __asm__ volatile("" : : "m"(first_arg), "m"(second_arg), "m"(third_arg), "m"(model_arg));
    const auto* const incoming = reinterpret_cast<volatile Word*>(
        static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8);
    auto* const frame = current_frame(reinterpret_cast<void*>(incoming[3]));
    write_position_words(frame, incoming);

    const auto y = binding_load_float(track_reset_field<float>(frame, 0x64));
    const auto x = binding_load_float(track_reset_field<float>(frame, 0x58));
    const auto scaled = binding_multiply_float(binding_atan(y, x), track_reset_field<float>(angular_scale, 0));
    const auto third = static_cast<Word>(binding_truncate_integer(scaled));
    track_reset_field<Word>(reinterpret_cast<void*>(incoming[2]), 0) = third;
    return third;
}

// Main 005A2C10 / Server 005A2720.
#if defined(NR2003_SERVER_TRACK_RESET)
__declspec(noinline) Word __cdecl build_track_reset_two_005a2720(
#else
__declspec(noinline) Word __cdecl build_track_reset_two_005a2c10(
#endif
    void* first_arg, volatile Word* second_arg, void* model_arg) {
    __asm__ volatile("" : : "m"(first_arg), "m"(second_arg), "m"(model_arg));
    const auto* const incoming = reinterpret_cast<volatile Word*>(
        static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8);
    auto* const frame = current_frame(reinterpret_cast<void*>(incoming[2]));
    return write_position_words(frame, incoming);
}
}
