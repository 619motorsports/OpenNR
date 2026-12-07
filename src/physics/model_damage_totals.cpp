#include "../platform/ptr32.h"
#include "model_damage_totals.h"

#include <cstdint>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered function requires MSVC x86 inline assembly.
#endif

namespace nr::physics {


#pragma runtime_checks("", off)

// Main 004F5970, 27 bytes. Address arithmetic wraps at 32 bits.
__declspec(noinline) unsigned char* __cdecl get_model_record_004f5970(int index) {
    const auto base=nr::platform::ptr_to_u32(model_records_00acca30);
    return reinterpret_cast<unsigned char*>(base+static_cast<std::uint32_t>(index)*0x2214u);
}

// Main 00567610, 19 bytes. Keep the actual record lookup call.
__declspec(noinline) unsigned char* __cdecl get_model_damage_00567610(int index) {
    const auto record=nr::platform::ptr_to_u32(get_model_record_004f5970(index));
    return reinterpret_cast<unsigned char*>(record+0x1327u);
}

#pragma runtime_checks("", restore)


}
