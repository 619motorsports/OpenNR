#include "model_initialize.h"
#include "network/socket_service.h"

#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>

namespace nr::physics {

void check_model_initialize() {
    std::array<unsigned char, sizeof(model_records_00acca30)> previous_records;
    std::array<unsigned char, sizeof(model_aux_records_00b32e20)> previous_aux;
    std::memcpy(previous_records.data(), model_records_00acca30, previous_records.size());
    std::memcpy(previous_aux.data(), model_aux_records_00b32e20, previous_aux.size());
    const auto previous_override = nr2003::network::task_rate_override_00755a18;
    const auto previous_rate = nr2003::network::task_rate_value_007559b4;
    const float previous_step = model_task_step_00b32e18;
    const float previous_model_rate = model_task_rate_00b32e1c;
    nr2003::network::task_rate_override_00755a18 = 0;
    nr2003::network::task_rate_value_007559b4 = 60;
    std::memset(model_records_00acca30, 0xA5, sizeof(model_records_00acca30));
    std::memset(model_aux_records_00b32e20, 0xA5, sizeof(model_aux_records_00b32e20));
    initialize_model_records_004f5990();
    assert(model_task_rate_00b32e1c == 60.0f && model_task_step_00b32e18 == 1.0f / 60.0f);
    for (unsigned record = 0; record < 48; ++record) {
        for (unsigned offset = 0; offset < 0x2214; ++offset) {
            unsigned char expected = 0xA5;
            if (offset == 0x59A || offset == 0x1182 || (offset >= 0x138F && offset < 0x1393)) expected = 0;
            if (offset >= 0x5B2 && offset < 0x5B6) expected = offset == 0x5B2 ? static_cast<unsigned char>(record) : 0;
            assert(model_records_00acca30[record][offset] == expected);
        }
        for (unsigned offset = 0; offset < 0x32C; ++offset) {
            unsigned char expected = 0xA5;
            if ((offset >= 0xC8 && offset < 0xCC) || (offset >= 0x268 && offset < 0x26C) ||
                (offset >= 0x31C && offset < 0x328)) expected = 0;
            if (offset >= 0x26C && offset < 0x270) expected = offset == 0x26C ? 1 : 0;
            if (offset >= 0x270 && offset < 0x274) expected = offset == 0x270 ? static_cast<unsigned char>(record) : 0;
            if (offset >= 0x278 && offset < 0x27C) expected = offset == 0x27A ? 0x80 : (offset == 0x27B ? 0x3F : 0);
            if (offset >= 0x328) expected = offset == 0x328 ? 0x88 : (offset == 0x329 ? 0x13 : 0);
            assert(model_aux_records_00b32e20[record][offset] == expected);
        }
    }
    nr2003::network::task_rate_override_00755a18 = 1;
    initialize_model_records_004f5990();
    assert(model_task_rate_00b32e1c == 36.0f && model_task_step_00b32e18 == 1.0f / 36.0f);
    nr2003::network::task_rate_override_00755a18 = previous_override;
    nr2003::network::task_rate_value_007559b4 = previous_rate;
    model_task_step_00b32e18 = previous_step;
    model_task_rate_00b32e1c = previous_model_rate;
    std::memcpy(model_records_00acca30, previous_records.data(), previous_records.size());
    std::memcpy(model_aux_records_00b32e20, previous_aux.data(), previous_aux.size());
}

}
