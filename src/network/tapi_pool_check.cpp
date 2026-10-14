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
        assert(tapi_send_buffer_005c9c40(socket) == tapi_record_storage_00f54908[index] + 0x8F2);
        assert(tapi_receive_buffer_005c9c50(socket) == tapi_send_buffer_005c9c40(socket));
        assert(std::memcmp(tapi_record_storage_00f54908, occupied_records, sizeof(occupied_records)) == 0);
        assert(std::memcmp(tapi_object_storage_00f57568, expected_objects, sizeof(expected_objects)) == 0);
        tapi_record_storage_00f54908[index][8] = 1;
    }
    assert(acquire_tapi_object_005ca1a0() == nullptr);
    tapi_record_storage_00f54908[0][8] = 0;
    auto* socket = acquire_tapi_object_005ca1a0();
    assert(socket == &tapi_object_storage_00f57568[0]);
    auto* data = tapi_data(socket);
    std::uint8_t expected_record[0xB02];
    assert(tapi_parameter_005c9aa0() == 60.0f);
    assert(tapi_parameter_005c9ab0() == 10.0f);
    const std::uint32_t states[] = {0, 1, 2, 0xFFFFFFFF};
    const std::uint32_t phases[] = {0, 1, 0xFFFFFFFF};
    const std::uint8_t directions[] = {0, 1, 0xFF};
    for (const auto direction : directions)
        for (const auto state : states)
            for (const auto phase : phases) {
                data[0xA6] = direction;
                write_tapi_field(data, 0, state);
                write_tapi_field(data, 4, phase);
                std::memcpy(expected_record, data, sizeof(expected_record));
                assert(tapi_progress_005c9ac0(socket) == (direction == 0 || state != 1 || phase != 0));
                assert(std::memcmp(data, expected_record, sizeof(expected_record)) == 0);
                assert(std::memcmp(tapi_object_storage_00f57568, expected_objects, sizeof(expected_objects)) == 0);
            }
    data[0xAC] = 0;
    data[0xAB] = 0;
    std::memcpy(expected_record, data, sizeof(expected_record));
    expected_record[0xAB] = 1;
    assert(tapi_ready_005c8d90(socket));
    assert(std::memcmp(data, expected_record, sizeof(expected_record)) == 0);
    data[0xAC] = 1;
    write_tapi_field(data, 0xAD, std::uint32_t{0x103});
    for (std::uint8_t completion = 0; completion != 2; ++completion) {
        data[0xAB] = completion;
        std::memcpy(expected_record, data, sizeof(expected_record));
        assert(tapi_ready_005c8d90(socket) == (completion != 0));
        assert(std::memcmp(data, expected_record, sizeof(expected_record)) == 0);
    }
    assert(std::memcmp(tapi_object_storage_00f57568, expected_objects, sizeof(expected_objects)) == 0);
    std::uint8_t peer[16];
    std::uint8_t exported[18];
    const std::uint16_t capacities[] = {0, 64, 65, 512, 513, 0x8000, 0xFFFF};
    const std::uint16_t limits[] = {0, 512, 0xFFFF};
    const std::uint8_t minimums[] = {0, 2, 15};
    const std::uint8_t intervals[] = {0, 1, 2, 3, 15};
    for (const auto minimum : minimums)
        for (const auto interval : intervals)
            for (const auto capacity : capacities)
                for (const auto limit : limits) {
                    write_tapi_field(data, 0xAF2, std::uint16_t{0xA29B});
                    write_tapi_field(data, 0xAF4, static_cast<std::uint16_t>(0xD023 | (minimum << 8)));
                    write_tapi_field(data, 0xAF6, std::uint16_t{64});
                    write_tapi_field(data, 0xAF8, std::uint16_t{0xFEDC});
                    write_tapi_field(data, 0xAFA, std::uint16_t{0xABCD});
                    write_tapi_field(data, 0xAFC, std::uint16_t{0x4321});
                    write_tapi_field(data, 0xAFE, limit);
                    write_tapi_field(data, 0xB00, std::uint16_t{0x9876});
                    std::memset(peer, 0x5A, sizeof(peer));
                    write_tapi_field(peer, 2, static_cast<std::uint16_t>(0x5A05 | (interval << 4)));
                    write_tapi_field(peer, 0xA, capacity);
                    std::memcpy(expected_record, data, sizeof(expected_record));
                    if (interval != 2 && interval >= minimum)
                        write_tapi_field(expected_record, 0xAF2, static_cast<std::uint16_t>(0xA09B | (interval << 8)));
                    if (capacity != 64 && capacity <= limit)
                        write_tapi_field(expected_record, 0xAF6, capacity);
                    read_tapi_header_005c9bb0(socket, peer);
                    assert(std::memcmp(data, expected_record, sizeof(expected_record)) == 0);
                    assert(tapi_send_capacity_005c9b00(socket) == read_tapi_field<std::uint16_t>(expected_record, 0xAF6));
                    assert(tapi_receive_size_005c9b20(socket) == 0xFEDC);
                    assert(tapi_send_interval_005c9b40(socket) == (expected_record[0xAF3] & 0xF));
                    assert(tapi_receive_interval_005c9b60(socket) == 0xA);
                    std::memset(exported, 0xA5, sizeof(exported));
                    write_tapi_header_005c9b80(socket, exported + 1);
                    assert(exported[0] == 0xA5 && exported[17] == 0xA5);
                    assert(std::memcmp(exported + 1, expected_record + 0xAF2, 16) == 0);
                    assert(std::memcmp(data, expected_record, sizeof(expected_record)) == 0);
                }
    auto* all_records = reinterpret_cast<std::uint8_t*>(tapi_record_storage_00f54908);
    write_tapi_field(data, 0xAF2, std::uint32_t{0});
    write_tapi_field(data, 0xAF6, std::uint32_t{0x12345678});
    write_tapi_field(data, 0xAFA, std::uint32_t{0x90ABCDEF});
    write_tapi_field(data, 0xAFE, std::uint32_t{0x24681357});
    std::memcpy(occupied_records, all_records, sizeof(occupied_records));
    for (unsigned offset = 4; offset <= 16; offset += 4)
        write_tapi_field(occupied_records, 0xAF2 + offset, std::uint32_t{0});
    // The full real pool bounds this overlapping destination, including the next record's first word.
    write_tapi_header_005c9b80(socket, all_records + 0xAF6);
    assert(std::memcmp(all_records, occupied_records, sizeof(occupied_records)) == 0);
    assert(std::memcmp(tapi_object_storage_00f57568, expected_objects, sizeof(expected_objects)) == 0);
    std::memcpy(tapi_record_storage_00f54908, saved_records, sizeof(saved_records));
    std::memcpy(tapi_object_storage_00f57568, saved_objects, sizeof(saved_objects));
}

}
