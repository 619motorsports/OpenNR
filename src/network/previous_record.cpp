#include "previous_record.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered leaf requires MSVC x86.
#endif

#pragma runtime_checks("", off)
// Keep subtraction before the boundary read in both build modes.
#pragma optimize("", off)
namespace nr2003::network {
using nr::physics::default_model_word_00b70db0;

// Main 00B70DB8..00B70DBB: loader-zero-fill address word, not the recorded buffer.
// Static mapping and all retained writers: .local/network/recording-lifecycle-source-v1/native.json.

// Main 00501EE0, 50 bytes. Subtract before reading the wrap boundaries.
__declspec(noinline) std::uint32_t __cdecl previous_record_00501ee0(std::uint32_t address) {
    if (address==0) return 0;
    const auto distance=*reinterpret_cast<const volatile std::uint16_t*>(address+2u);
    if (distance==0) return 0;
    const auto previous=address-distance;
    const auto begin=*static_cast<const volatile std::uint32_t*>(&default_model_word_00b70db0);
    if (previous>=begin) return previous;
    const auto end=*static_cast<const volatile std::uint32_t*>(&recording_end_address_00b70db8);
    return previous+(end-begin);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
