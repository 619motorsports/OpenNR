#include "model_initialize.h"
#include "network/socket_service.h"

namespace nr::physics {

using nr2003::network::task_rate_005f7c50;

alignas(4) unsigned char model_aux_records_00b32e20[48][0x32C] = {};
float model_task_step_00b32e18 = 0.0f;
float model_task_rate_00b32e1c = 0.0f;
namespace {

#pragma pack(push, 1)
struct PackedWord { std::uint32_t value; };
#pragma pack(pop)

void store_model_word(unsigned char* address, std::uint32_t value) {
    reinterpret_cast<volatile PackedWord*>(address)->value = value;
}

} // namespace

// Main 005F5F80, 15 bytes. Retain the complete receiver word in EAX.
__declspec(noinline) std::uint32_t __cdecl set_model_aux_value_005f5f80(void* object) {
    const auto address=reinterpret_cast<std::uint32_t>(object);
    *reinterpret_cast<volatile std::uint32_t*>(address+0x1a0u)=1;
    return address;
}

// Main 0059FA90, 56 bytes. All six stores precede the actual setter call.
__declspec(noinline) std::uint32_t __fastcall initialize_model_aux_0059fa90(void* record) {
    const auto address=reinterpret_cast<std::uint32_t>(record);
    *reinterpret_cast<volatile std::uint32_t*>(address+0x278u)=0x3f800000u;
    *reinterpret_cast<volatile std::uint32_t*>(address+0xc8u)=0;
    *reinterpret_cast<volatile std::uint32_t*>(address+0x320u)=0;
    *reinterpret_cast<volatile std::uint32_t*>(address+0x31cu)=0;
    *reinterpret_cast<volatile std::uint32_t*>(address+0x324u)=0;
    *reinterpret_cast<volatile std::uint32_t*>(address+0x268u)=0;
    return set_model_aux_value_005f5f80(reinterpret_cast<void*>(address+0xccu));
}

// 004F5990..004F5A14 writes the two 48-record arrays in separate passes.
void __cdecl initialize_model_records_004f5990() {
    for (std::uint32_t i = 0; i < 48; ++i) {
        auto* record = model_records_00acca30[i];
        static_cast<volatile unsigned char*>(record)[0x59a] = 0;
        static_cast<volatile unsigned char*>(record)[0x1182] = 0;
        store_model_word(record + 0x5b2, i);
        store_model_word(record + 0x138f, 0);
    }

    auto& rate = static_cast<volatile float&>(model_task_rate_00b32e1c);
    auto& step = static_cast<volatile float&>(model_task_step_00b32e18);
    rate = static_cast<float>(static_cast<long double>(task_rate_005f7c50()));
    step = static_cast<float>(1.0L / static_cast<long double>(rate));

    for (std::uint32_t i = 0; i < 48; ++i) {
        auto* record = model_aux_records_00b32e20[i];
        initialize_model_aux_0059fa90(record);
        store_model_word(record + 0x270, i);
        store_model_word(record + 0x328, 5000);
    }
}

}
