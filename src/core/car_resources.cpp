#include "car_resources.h"

#include <algorithm>
#include <cstring>

namespace nr2003 {
namespace core {

std::uint32_t metadata_value_00b6e9c8{};
std::uint32_t metadata_class_00b6f450{};
char metadata_text_00b6e9fc[8]{};

void __thiscall ProfileCar::clear_004fe420(std::uint8_t mask) {
    if ((mask & 1) != 0) {
        category = 0;
        available = 0;
        loaded_mask &= ~1u;
    }
    if ((mask & 2) != 0) {
        reset_metadata_004fef00();
        loaded_mask &= ~2u;
    }
    if ((mask & 4) != 0) {
        if (allocation_199 != nullptr) {
            memory_free_005cfccc(allocation_199);
        }
        allocation_199 = nullptr;
        loaded_mask &= ~4u;
    }
    if ((mask & 8) != 0) {
        if (resource_19d != nullptr) {
            release_resource_005d3e90(resource_19d);
            resource_19d = nullptr;
        }
        loaded_mask &= ~8u;
    }
    if ((mask & 0x10) != 0) {
        if (resource_1a1 != nullptr) {
            release_resource_005d3e60(resource_1a1);
            resource_1a1 = nullptr;
        }
        loaded_mask &= ~0x10u;
    }
    if ((mask & 0x20) != 0) {
        if (resource_1a5 != nullptr) {
            release_resource_005d3e60(resource_1a5);
            resource_1a5 = nullptr;
        }
        loaded_mask &= ~0x20u;
    }
}

void __thiscall ProfileCar::reset_metadata_004fef00() {
    std::memset(data_29, 0, sizeof(data_29));
    value_d1 = 0;
    class_d5 = 0;
    std::memset(text_d9, 0, sizeof(text_d9));
    value_dd = -1;
    metadata_value_00b6e9c8 = value_d1;
    metadata_class_00b6f450 = static_cast<std::uint32_t>(class_d5);
    std::memset(metadata_text_00b6e9fc, 0, sizeof(metadata_text_00b6e9fc));
    std::strncpy(metadata_text_00b6e9fc, text_d9, 7);
    std::memset(data_e1, 0, sizeof(data_e1));
    for (std::size_t index = 0; index < 15; ++index) {
        scale_11d[index] = 1.0f;
        data_159[index] = 0;
    }
}

std::int32_t __thiscall ProfileCar::load_004fe280(const char* name, std::uint32_t mask,
                                               std::int32_t argument_3, std::int32_t argument_4) {
    if (((mask & 0x3F) | loaded_mask) == loaded_mask) {
        return 1;
    }
    PapyFile* file;
    if (std::strlen(name) < 0x20 && file_open_read_005cfd0e(&file, name) != 0) {
        if (parse_004fe330(file, ~loaded_mask & mask, argument_3, argument_4) != 0) {
            if (name != filename) {
                char* destination = filename;
                char byte;
                do {
                    byte = *name++;
                    *destination++ = byte;
                } while (byte != '\0');
            }
            file_close_005cfd08(file);
            return 1;
        }
        file_close_005cfd08(file);
    }
    return 0;
}

}
}
