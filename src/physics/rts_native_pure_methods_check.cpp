#include "rts_profile_native_error.h"

namespace nr::physics {

bool check_rts_native_pure_methods() {
    struct GuardedValue {
        std::uint8_t before[8];
        nr2003::core::SeriesProfileValue value;
        std::uint8_t after[8];
    } guarded;
    for (int file = 0; file != 2; ++file) {
        for (int command = 0; command != 2; ++command) {
            auto* bytes = reinterpret_cast<std::uint8_t*>(&guarded);
            for (std::uint32_t i = 0; i < sizeof(guarded); ++i) bytes[i] = 0xa5;
            guarded.value.set_found_in_file_rts_10002ea0(file != 0);
            guarded.value.set_found_on_command_line_rts_10002eb0(command != 0);
            for (std::uint32_t i = 0; i < sizeof(guarded); ++i) {
                const auto expected = i == 8 + 0x1c ? file : i == 8 + 0x1d ? command : 0xa5;
                if (bytes[i] != expected) return false;
            }
        }
    }
    alignas(4) char source[128];
    alignas(4) char destination[192];
    for (std::uint32_t length = 0; length <= 64; ++length) {
        for (std::uint32_t source_alignment = 0; source_alignment != 4; ++source_alignment) {
            for (auto& byte : source) byte = 0x5a;
            char* input = source + 8 + source_alignment;
            for (std::uint32_t i = 0; i < length; ++i) input[i] = static_cast<char>(1 + (i * 19) % 126);
            input[length] = 0;
            if (rts_strlen(input) != length) return false;
            for (std::uint32_t destination_alignment = 0; destination_alignment != 4; ++destination_alignment) {
                char* output = destination + 8 + destination_alignment;
                for (auto& byte : destination) byte = 0x5a;
                if (rts_strcpy(output, input) != output) return false;
                for (std::uint32_t i = 0; i < sizeof(destination); ++i) {
                    const auto offset = i - 8 - destination_alignment;
                    const auto expected = offset <= length ? input[offset] : 0x5a;
                    if (destination[i] != expected) return false;
                }
                for (std::uint32_t prefix = 0; prefix <= 8; ++prefix) {
                    for (auto& byte : destination) byte = 0x5a;
                    for (std::uint32_t i = 0; i < prefix; ++i) output[i] = 'p';
                    output[prefix] = 0;
                    if (rts_strcat(output, input) != output) return false;
                    for (std::uint32_t i = 0; i < sizeof(destination); ++i) {
                        const auto offset = i - 8 - destination_alignment;
                        const auto expected = offset < prefix ? 'p'
                            : offset <= prefix + length ? input[offset - prefix] : 0x5a;
                        if (destination[i] != expected) return false;
                    }
                }
                for (std::uint32_t count = 0; count <= 70; ++count) {
                    for (auto& byte : destination) byte = 0x5a;
                    if (rts_strncpy(output, input, count) != output) return false;
                    for (std::uint32_t i = 0; i < sizeof(destination); ++i) {
                        const auto offset = i - 8 - destination_alignment;
                        const auto expected = offset < count ? (offset < length ? input[offset] : 0) : 0x5a;
                        if (destination[i] != expected) return false;
                    }
                }
            }
        }
    }
    return true;
}

}

#ifdef RTS_PURE_METHODS_CHECK_MAIN
int main() { return nr::physics::check_rts_native_pure_methods() ? 0 : 1; }
#endif
