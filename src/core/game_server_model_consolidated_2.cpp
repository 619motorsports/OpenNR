#include "../platform/ptr32.h"
#include "game_server_model_activation.h"
#include "task_thread.h"
#include "series_flag.h"
#include <intrin.h>
#include "game_server_model_prepare.h"
#include "random.h"
#include "../network/discovery_configuration.h"
#include "physics/coefficient_table.h"

// === src/core/game_server_model_profile.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 00411A50..00411B25. Capture both pointers before zeroing output that can alias their homes.
__declspec(noinline) void __cdecl build_server_model_profile_00411a50(
    void* volatile output_input, void* volatile profile_input) {
    using Word = std::uint32_t;
    const Word output = nr::platform::ptr_to_u32(output_input);
    const Word source = nr::platform::ptr_to_u32(profile_input);
    __stosd(reinterpret_cast<unsigned long*>(output), 0, 57);
    *reinterpret_cast<volatile std::uint16_t*>(output + 228u) = 0;
    __movsd(reinterpret_cast<unsigned long*>(output), reinterpret_cast<const unsigned long*>(source), 9);
    copy_n_006c4b00(reinterpret_cast<char*>(output + 0x24u), reinterpret_cast<const char*>(source + 0x24u), 67);
    const Word word68 = *reinterpret_cast<const volatile Word*>(source + 0x68u);
    const Word word6c = *reinterpret_cast<const volatile Word*>(source + 0x6cu);
    *reinterpret_cast<volatile Word*>(output + 0x68u) = word68;
    *reinterpret_cast<volatile Word*>(output + 0x6cu) = word6c;
    copy_n_006c4b00(reinterpret_cast<char*>(output + 0x70u), reinterpret_cast<const char*>(source + 0x70u), 31);
    const auto* series = series_directory_0056c0c0(-1);
    copy_n_006c4b00(reinterpret_cast<char*>(output + 0x90u), series, 31);
    const Word word9c = *reinterpret_cast<const volatile Word*>(source + 0x9cu);
    const Word word90 = *reinterpret_cast<const volatile Word*>(source + 0x90u);
    const Word word94 = *reinterpret_cast<const volatile Word*>(source + 0x94u);
    *reinterpret_cast<volatile Word*>(output + 0xb0u) = word9c;
    const Word word98 = *reinterpret_cast<const volatile Word*>(source + 0x98u);
    *reinterpret_cast<volatile Word*>(output + 0xb4u) = word90;
    const auto shorta2 = *reinterpret_cast<const volatile std::uint16_t*>(source + 0xa2u);
    *reinterpret_cast<volatile Word*>(output + 0xb8u) = word94;
    const auto shorta0 = *reinterpret_cast<const volatile std::uint16_t*>(source + 0xa0u);
    *reinterpret_cast<volatile Word*>(output + 0xbcu) = word98;
    const auto byteac = *reinterpret_cast<const volatile std::uint8_t*>(source + 0xacu);
    *reinterpret_cast<volatile std::uint16_t*>(output + 0xc0u) = shorta2;
    const auto bytead = *reinterpret_cast<const volatile std::uint8_t*>(source + 0xadu);
    *reinterpret_cast<volatile std::uint16_t*>(output + 0xc2u) = shorta0;
    *reinterpret_cast<volatile std::uint8_t*>(output + 0xe4u) = byteac;
    *reinterpret_cast<volatile std::uint8_t*>(output + 0xe5u) = bytead;
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/core/game_server_model_prepare_sample.cpp ===
namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using network::discovery_minimum_interval_006e9804;
using nr::physics::coefficient_records_0074aa70;

// Main 004F6E43, 005646DE and 005B13D6 read this FLOAT from .rdata.
const std::uint32_t model_sample_lower_006f3e24 = 0xc0800000u;

namespace {

// Main 004F6E23 reads the live [magic] disable_random_modifiers value at 0074B7B8.
enum : unsigned {
    disable_random_modifiers = 0x0074b7a8 - 0x0074aa70 + offsetof(nr::physics::CoefficientRecord, value),
};

} // namespace

// NR2003.exe 004F6E10, 113 bytes.
float __thiscall ModelPreparationWeights::sample_004f6e10(std::uint32_t index, std::uint32_t store_flag) {
    auto* const entry = reinterpret_cast<std::uint8_t*>(this) + (index * 3u + 0x0cu) * 4u;
    auto call_normal = []() {
        return reinterpret_cast<double (__cdecl*)(std::uint32_t)>(random_normal_005f56e0)(0);
    };
    double sample = call_normal();
    const float disable_val = *reinterpret_cast<const volatile float*>(
        reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + disable_random_modifiers);
    if (disable_val > track_zero_006ea454) {
        sample = track_zero_006ea454;
    }
    const float lower_bound = *reinterpret_cast<const float*>(&model_sample_lower_006f3e24);
    while (!(sample >= static_cast<double>(lower_bound) && sample <= static_cast<double>(discovery_minimum_interval_006e9804))) {
        sample = call_normal();
    }
    const float result = static_cast<float>(sample * server_packet_field<float>(entry, 4) + server_packet_field<float>(entry, 0));
    if ((store_flag & 0xffu) != 0) {
        server_packet_field<float>(entry, 8) = result;
    }
    return result;
}
}
