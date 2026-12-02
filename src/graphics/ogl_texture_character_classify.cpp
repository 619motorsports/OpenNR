#include "ogl_texture_upload.h"
#include "ogl_texture_interface.h"
#include "ogl_texture_runtime.h"

namespace nr::graphics {

// rend_ogl.dll 1005D34B..1005D3BF, 117 bytes. The slow result occupies the public input word's upper half.
#pragma optimize("g",off)
__declspec(noinline) std::uint32_t __cdecl classify_ogl_character_1005d34b(
    int volatile character_home, std::uint32_t volatile mask_home) {
    using U = std::uint32_t;
    const U character = static_cast<U>(character_home);
    const auto table = *static_cast<const unsigned short* volatile*>(&ogl_character_types_100729a0);
    U classified;
    if (character + 1u <= 0x100u) {
        classified = *reinterpret_cast<const volatile std::uint16_t*>(reinterpret_cast<U>(table) + character * 2u);
    } else {
        const auto high = static_cast<std::uint8_t>(character >> 8);
        const auto lead = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<U>(table) + U(high) * 2u + 1u);
        char input_storage[4];
        auto* input = input_storage;
        int count;
        if ((lead & 0x80u) != 0) {
            input[2] = 0;
            input[0] = static_cast<char>(high);
            input[1] = static_cast<char>(character);
            count = 2;
        } else {
            input[1] = 0;
            input[0] = static_cast<char>(character);
            count = 1;
        }
        auto* result = reinterpret_cast<volatile std::uint16_t*>(
            reinterpret_cast<std::uintptr_t>(&character_home) + 2u);
        const auto status = classify_ogl_text_100624f9(1, input, count,
            const_cast<std::uint16_t*>(result), 0, 0, 1);
        if (status == 0) return 0;
        classified = *result;
    }
    return classified & mask_home;
}
#pragma optimize("",on)

}
#pragma optimize("", on)
