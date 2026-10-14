#include "audio_buffer_layout.h"

namespace nr2003::menus {

void __cdecl zero_audio_words_004ed030(void* output, std::uint32_t words) {
    auto* cursor = static_cast<volatile std::uint32_t*>(output);
    const auto bytes = words * 2;
    for (std::uint32_t count = 0; count < (bytes >> 2); ++count) *cursor++ = 0;
    auto* tail = reinterpret_cast<volatile std::uint8_t*>(cursor);
    for (std::uint32_t count = 0; count < (bytes & 3); ++count) *tail++ = 0;
}

}
