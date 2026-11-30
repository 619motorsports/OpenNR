#include "tapi_static_startup.h"

namespace nr2003::network {

void __cdecl initialize_tapi_records_005c8650() {
    detail::initialize_tapi_record_bank(reinterpret_cast<std::uint8_t*>(&tapi_record_storage_00f54908));
}

void __cdecl start_tapi_records_005c8640() { initialize_tapi_records_005c8650(); }

}
