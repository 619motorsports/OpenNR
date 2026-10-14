#include "tapi_pool.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_tapi_pool() {
    std::uint8_t saved_records[sizeof(tapi_record_storage_00f54908)];
    SocketObject saved_objects[4];
    std::memcpy(saved_records, tapi_record_storage_00f54908, sizeof(saved_records));
    std::memcpy(saved_objects, tapi_object_storage_00f57568, sizeof(saved_objects));
    SocketObject expected_objects[4];
    std::memcpy(expected_objects, saved_objects, sizeof(expected_objects));
    for (unsigned index = 0; index != 4; ++index)
        tapi_record_storage_00f54908[index][8] = 1;
    std::uint8_t occupied_records[sizeof(tapi_record_storage_00f54908)];
    std::memcpy(occupied_records, tapi_record_storage_00f54908, sizeof(occupied_records));
    assert(acquire_tapi_object_005ca1a0() == nullptr);
    assert(std::memcmp(tapi_record_storage_00f54908, occupied_records, sizeof(occupied_records)) == 0);
    assert(std::memcmp(tapi_object_storage_00f57568, expected_objects, sizeof(expected_objects)) == 0);
    for (unsigned index = 0; index != 4; ++index) {
        tapi_record_storage_00f54908[index][8] = 0;
        std::memcpy(occupied_records, tapi_record_storage_00f54908, sizeof(occupied_records));
        expected_objects[index].data = reinterpret_cast<SocketData*>(tapi_record_storage_00f54908[index]);
        auto* socket = acquire_tapi_object_005ca1a0();
        assert(socket == &tapi_object_storage_00f57568[index]);
        assert(tapi_data(socket) == tapi_record_storage_00f54908[index]);
        assert(acquire_tapi_object_005ca1a0() == socket);
        assert(std::memcmp(tapi_record_storage_00f54908, occupied_records, sizeof(occupied_records)) == 0);
        assert(std::memcmp(tapi_object_storage_00f57568, expected_objects, sizeof(expected_objects)) == 0);
        tapi_record_storage_00f54908[index][8] = 1;
    }
    assert(acquire_tapi_object_005ca1a0() == nullptr);
    std::memcpy(tapi_record_storage_00f54908, saved_records, sizeof(saved_records));
    std::memcpy(tapi_object_storage_00f57568, saved_objects, sizeof(saved_objects));
}

}
