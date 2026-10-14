#include "tapi_static_startup.h"

namespace nr2003::network {

void __cdecl initialize_tapi_records_005c8650() {
    for (unsigned record = 0; record != 4; ++record) {
        auto* data = tapi_record_storage_00f54908[record];
        *reinterpret_cast<volatile std::uint32_t*>(data + 0x4C5) = 0;
        for (unsigned word = 0; word != 0x100; ++word)
            *reinterpret_cast<volatile std::uint32_t*>(data + 0xC5 + word * 4) = UINT32_MAX;
        *reinterpret_cast<volatile std::uint32_t*>(data + 0x8DD) = 0;
        *reinterpret_cast<volatile std::uint8_t*>(data + 0x8E9) = 0;
        for (unsigned word = 0; word != 0x100; ++word)
            *reinterpret_cast<volatile std::uint32_t*>(data + 0x4DD + word * 4) = UINT32_MAX;
        *reinterpret_cast<volatile std::uint32_t*>(data + 0x8EE) = 0;
        *reinterpret_cast<volatile std::uint32_t*>(data + 0x8EA) = 0;
    }
}

void __cdecl start_tapi_records_005c8640() { initialize_tapi_records_005c8650(); }

}
