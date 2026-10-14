#include "socket_factory.h"

#include <cassert>
#include <cstring>
#include <limits>

namespace nr2003::network {

void check_socket_dispatch_leaves() {
    SocketData saved_data[42];
    SocketObject saved_objects[42];
    std::memcpy(saved_data, socket_data_storage_00f48eb8, sizeof(saved_data));
    std::memcpy(saved_objects, socket_object_storage_00f540c8, sizeof(saved_objects));
    const auto saved_count = socket_count_00f48b58;
    for (const auto& data : socket_data_storage_00f48eb8) assert(data.unknown_00f4 == 0);
    alignas(4) std::uint8_t saved_fpu[108];
    __asm {
        lea eax, saved_fpu
        fnsave [eax]
    }
    assert(socket_parameter_005c53f0() == 5.0f && socket_parameter_005c5400() == 5.0f);
    const auto store_word = [](std::uint8_t* bytes, std::size_t offset, std::uint16_t value) {
        std::memcpy(bytes + offset, &value, sizeof(value));
    };
    const int cooldowns[] = {(std::numeric_limits<int>::min)(), -1, 0, 1, (std::numeric_limits<int>::max)()};
    const unsigned intervals[] = {3, 4, 5, 9, 15};
    const std::uint16_t sizes[] = {0, 0x100, 0x304, 0x305, 0xFFFF};
    for (unsigned index = 0; index < 42; ++index) {
        auto* object = acquire_socket_object_005c6ca0();
        auto& data = socket_data_storage_00f48eb8[index];
        assert(object == &socket_object_storage_00f540c8[index] && object->data == &data);
        const auto saved_dispatch = object->dispatch;
        data.unknown_00f4 = 1;
        for (int state = 0; state <= 4; ++state) {
            set_socket_state_005c6b70(object, state);
            assert(socket_state_005c5450(object) == state && data.phase == 0);
        }
        auto* header = reinterpret_cast<std::uint8_t*>(&data) + 0xA4;
        std::uint8_t original[16];
        for (unsigned byte = 0; byte < 16; ++byte) original[byte] = static_cast<std::uint8_t>(0x20 + index + byte);
        store_word(original, 0, 0xC35A);
        store_word(original, 2, 0xA517);
        store_word(original, 4, 0x100);
        store_word(original, 6, 0x8765);
        store_word(original, 12, 0x304);
        std::memcpy(header, original, sizeof(original));
        assert(socket_send_capacity_005c5460(object) == 0x100);
        assert(socket_receive_size_005c5480(object) == 0x8765);
        assert(socket_send_interval_005c54a0(object) == 3 && socket_receive_interval_005c54c0(object) == 12);
        std::uint8_t exported[16];
        write_socket_header_005c54e0(object, exported);
        assert(std::memcmp(exported, original, sizeof(original)) == 0);
        assert(std::memcmp(header, original, sizeof(original)) == 0);
        for (const auto interval : intervals) {
            for (const auto size : sizes) {
                std::memcpy(header, original, sizeof(original));
                std::uint8_t incoming[16]{};
                store_word(incoming, 2, static_cast<std::uint16_t>(interval << 4));
                store_word(incoming, 10, size);
                read_socket_header_005c5510(object, incoming);
                std::uint8_t expected[16];
                std::memcpy(expected, original, sizeof(expected));
                if (interval >= 5) store_word(expected, 0, static_cast<std::uint16_t>(0xC05A | interval << 8));
                if (size <= 0x304) store_word(expected, 4, size);
                assert(std::memcmp(header, expected, sizeof(expected)) == 0);
                assert(socket_send_capacity_005c5460(object) == static_cast<std::uint32_t>(size <= 0x304 ? size : 0x100));
                assert(socket_send_interval_005c54a0(object) == static_cast<int>(interval >= 5 ? interval : 3));
            }
        }
        assert(socket_send_buffer_005c55a0(object) == data.packet);
        assert(socket_receive_buffer_005c55b0(object) == data.packet);
        for (const auto cooldown : cooldowns) {
            data.icmp_cooldown = cooldown;
            assert(socket_ready_005c5750(object) == (cooldown <= 0));
            assert(data.icmp_cooldown == cooldown);
        }
        assert(object->dispatch == saved_dispatch);
    }
    assert(socket_count_00f48b58 == saved_count);
    std::memcpy(socket_data_storage_00f48eb8, saved_data, sizeof(saved_data));
    std::memcpy(socket_object_storage_00f540c8, saved_objects, sizeof(saved_objects));
    __asm {
        lea eax, saved_fpu
        frstor [eax]
    }
}

}
