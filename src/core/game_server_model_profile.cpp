#include "game_server_model_activation.h"
#include "task_thread.h"
#include "series_flag.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 00411A50..00411B25. Capture both pointers before zeroing output that can alias their homes.
__declspec(noinline) void __cdecl build_server_model_profile_00411a50(
    void* volatile output_input, void* volatile profile_input) {
    using Word = std::uint32_t;
    const Word output = reinterpret_cast<Word>(output_input);
    const Word source = reinterpret_cast<Word>(profile_input);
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
