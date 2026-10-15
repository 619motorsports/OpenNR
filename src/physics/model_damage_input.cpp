#include "model_damage_input.h"
#include "damage_condition_input.h"
#include "model_damage_totals.h"
#include "network/socket_startup.h"

#include <cstring>
#include <intrin.h>

namespace nr::physics {

alignas(4) unsigned char model_damage_snapshots_00c53500[48][0x68]{};

bool __cdecl damage_prefix_equal_00547f20(const void* first, const void* second) {
    return std::memcmp(first, second, 0x10) == 0;
}

void __cdecl receive_model_damage_005675c0(const void* input) {
    auto* bytes = static_cast<const unsigned char*>(input);
    std::uint32_t word;
    std::memcpy(&word, bytes + 4, 4);
    const auto index = static_cast<int>(word & 0x7F);
    auto* damage = get_model_damage_00567610(index);
    auto* record = get_model_record_004f5970(index);
    if (record[0x59B] != 0 && !damage_prefix_equal_00547f20(damage, input)) {
        apply_damage_conditions_0052e270(record, nullptr, reinterpret_cast<std::uintptr_t>(damage), input);
    }
}

unsigned char* __cdecl snapshot_model_damage_00567630(int index) {
    auto* record = get_model_record_004f5970(index);
    auto* output = reinterpret_cast<unsigned char*>(reinterpret_cast<std::uintptr_t>(model_damage_snapshots_00c53500)
        + static_cast<std::uint32_t>(index) * 0x68u);
    __movsd(reinterpret_cast<unsigned long*>(output), reinterpret_cast<const unsigned long*>(record + 0x1327), 26);
    return output;
}

void __cdecl restore_model_damage_00567660(int index) {
    auto* record = get_model_record_004f5970(index);
    std::memcpy(record + 0x1327, model_damage_snapshots_00c53500[index], 0x68);
    const auto interrupt = nr2003::network::interrupt_count_005f7cd0();
    std::memcpy(record + 0x1323, &interrupt, 4);
    std::memset(record + 0x131B, 0, 8);
    std::uint8_t* context;
    std::memcpy(&context, record + 0x138F, sizeof(context));
    if (nr2003::network::valid_context_005c2cf0(context)) {
        const auto context_index = static_cast<std::uint32_t>(nr2003::network::context_index_005c2e10(context));
        auto* mask = record + 0x131B + (context_index >> 5) * 4;
        std::uint32_t value;
        std::memcpy(&value, mask, 4);
        value |= std::uint32_t{1} << (context_index & 0x1F);
        std::memcpy(mask, &value, 4);
    }
}

}
