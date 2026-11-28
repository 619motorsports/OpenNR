#include "car_resources.h"

#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "task_thread.h"
#include "../runtime/rts_startup.h"
#endif

namespace nr2003 {
#if defined(NR2003_SERVER_FOREGROUND)
namespace server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {

bool release_resource(core::ReferenceResource* resource) {
    const auto remaining = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(resource->references) - 1u);
    resource->references = remaining;
    if (remaining > 0) return false;

    // Slot zero returns this in EAX and pops the four-byte flags argument.
    // The stock photo and texture tables point to 004E88F0 and 005D4E70.
    using DeletingDestructor = core::ReferenceResource* (__thiscall*)(core::ReferenceResource*, std::uint32_t);
    reinterpret_cast<DeletingDestructor>(resource->table[0])(resource, 1);
    return true;
}

template<std::uint32_t Address, class T>
T& zero_cell() {
    static_assert(Address >= 0x00760000 &&
                  Address - 0x00760000 + sizeof(T) <= sizeof(server_zero_state_00760000));
    return *reinterpret_cast<T*>(server_zero_state_00760000 + (Address - 0x00760000));
}

} // namespace

// Server 005D3970..005D398A and 005D39A0..005D39BA have identical code.
__declspec(noinline) bool __cdecl release_resource_005d3970(core::ReferenceResource* resource) {
    return release_resource(resource);
}

__declspec(noinline) bool __cdecl release_resource_005d39a0(core::ReferenceResource* resource) {
    return release_resource(resource);
}
} // namespace server
#endif

namespace core {
namespace {

// Main 004FE420..004FE4FD and Server 004FDF30..004FE00D differ only in callees.
template<auto ResetMetadata, auto ReleasePhoto, auto ReleaseTexture, class Free>
void clear_car_resources(ProfileCar& car, std::uint8_t mask, Free free_memory) {
    if ((mask & 1) != 0) {
        car.category = 0;
        car.available = 0;
        car.loaded_mask &= ~1u;
    }
    if ((mask & 2) != 0) {
        (car.*ResetMetadata)();
        car.loaded_mask &= ~2u;
    }
    if ((mask & 4) != 0) {
        if (car.allocation_199 != nullptr) {
            free_memory(car.allocation_199);
        }
        car.allocation_199 = nullptr;
        car.loaded_mask &= ~4u;
    }
    if ((mask & 8) != 0) {
        if (auto* resource = car.resource_19d) {
            ReleasePhoto(resource);
            car.resource_19d = nullptr;
        }
        car.loaded_mask &= ~8u;
    }
    if ((mask & 0x10) != 0) {
        if (auto* resource = car.resource_1a1) {
            ReleaseTexture(resource);
            car.resource_1a1 = nullptr;
        }
        car.loaded_mask &= ~0x10u;
    }
    if ((mask & 0x20) != 0) {
        if (auto* resource = car.resource_1a5) {
            ReleaseTexture(resource);
            car.resource_1a5 = nullptr;
        }
        car.loaded_mask &= ~0x20u;
    }
}

// Main 004FEF00..004FEFD8 and Server 004FEA10..004FEAE8 use separate metadata cells.
template<class CopyText>
void reset_car_metadata(ProfileCar& car, std::uint32_t& metadata_value, std::uint32_t& metadata_class,
                        char (&metadata_text)[8], CopyText copy_text) {
    std::memset(car.data_29, 0, sizeof(car.data_29));
    car.value_d1 = 0;
    car.class_d5 = 0;
    std::memset(car.text_d9, 0, sizeof(car.text_d9));
    car.value_dd = -1;
    metadata_value = car.value_d1;
    metadata_class = static_cast<std::uint32_t>(car.class_d5);
    std::memset(metadata_text, 0, sizeof(metadata_text));
    copy_text(metadata_text, car.text_d9, 7);
    std::memset(car.data_e1, 0, sizeof(car.data_e1));
    for (std::size_t index = 0; index < 15; ++index) {
        car.scale_11d[index] = 1.0f;
        car.data_159[index] = 0;
    }
}

} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
void __thiscall ProfileCar::clear_004fdf30(std::uint8_t mask) {
    clear_car_resources<&ProfileCar::reset_metadata_004fea10,
                        server::release_resource_005d39a0, server::release_resource_005d3970>(
        *this, mask, [](void* memory) { ::_memFree(memory); });
}

__declspec(noinline) void __thiscall ProfileCar::reset_metadata_004fea10() {
    // 006C4610 has the same bytes as Main 006C4B00.
    reset_car_metadata(*this, server::zero_cell<0x00b6da38, std::uint32_t>(),
        server::zero_cell<0x00b6e4c0, std::uint32_t>(), server::zero_cell<0x00b6da6c, char[8]>(),
        [](char* destination, const char* source, std::size_t count) {
            copy_n_006c4b00(destination, source, count);
        });
}
#else
void __thiscall ProfileCar::clear_004fe420(std::uint8_t mask) {
    clear_car_resources<&ProfileCar::reset_metadata_004fef00,
                        release_resource_005d3e90, release_resource_005d3e60>(
        *this, mask, [](void* memory) { memory_free_005cfccc(memory); });
}

void __thiscall ProfileCar::reset_metadata_004fef00() {
    reset_car_metadata(*this, metadata_value_00b6e9c8, metadata_class_00b6f450, metadata_text_00b6e9fc,
        [](char* destination, const char* source, std::size_t count) {
            std::strncpy(destination, source, count);
        });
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
#endif

}
}
