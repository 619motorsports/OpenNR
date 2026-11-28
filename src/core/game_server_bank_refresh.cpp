#include "game_server_model_updates.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#define REFRESH_BANK refresh_005777c0
#else
namespace nr2003::core {
#define REFRESH_BANK refresh_00577cb0
#endif

namespace {
using core::binding_load_float;
using core::binding_store_float;
using core::server_packet_field;
using Bytes = std::uint8_t;

long double component_delta(Bytes* model, std::uint32_t offset) {
    auto* component = server_packet_field<Bytes*>(model, offset);
    auto delta = binding_load_float(server_packet_field<float>(component, 0x24));
    __asm__ volatile("fsubs %1" : "+t"(delta) : "m"(server_packet_field<float>(component, 0x14)));
    return delta;
}

long double minimum(long double first, const float& second) {
    unsigned short status;
    __asm__ volatile("fcoms %2; fnstsw %%ax" : "=a"(status), "+t"(first) : "m"(second));
    return (status & 0x4100u) == 0 ? binding_load_float(second) : first;
}

long double scale_node(long double value, Bytes* node) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(server_packet_field<float>(node, 8)));
    return value;
}

void accumulate(Bytes* node, long double addition) {
    __asm__ volatile("fadds %1" : "+t"(addition) : "m"(server_packet_field<float>(node, 0x14)));
    binding_store_float(node + 0x14, addition);
}

Bytes* next_node(Bytes* node) { return server_packet_field<Bytes*>(node, 0x18); }
}

// Main 00577CB0 / Server 005777C0: the first delta stays extended for both comparisons.
void __thiscall ServerBankModel::REFRESH_BANK() {
    auto* const model = reinterpret_cast<Bytes*>(this);
    auto* const owner = server_packet_field<Bytes*>(model, 8);
    if (!owner) return;

    auto first = component_delta(model, 0x38);
    float rounded[4];
    for (std::uint32_t i = 0; i != 4; ++i)
        binding_store_float(rounded + i, component_delta(model, 0x28 + i * 4));
    first = minimum(minimum(first, rounded[0]), rounded[1]);
    const auto second = minimum(binding_load_float(rounded[2]), rounded[3]);

    auto* node = server_packet_field<Bytes*>(owner, 0x10);
    if (!node) return;
    accumulate(node, scale_node(first, node));
    node = next_node(node);
    accumulate(node, scale_node(second, node));
    for (unsigned step = 0; step < 7; ++step) node = next_node(node);
    accumulate(node, binding_load_float(server_packet_field<float>(node, 8)) * first);
    node = next_node(node);
    accumulate(node, binding_load_float(server_packet_field<float>(node, 8)) * first);
}
}
