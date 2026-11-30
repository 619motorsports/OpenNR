#include "model_frame_lookups.h"

namespace {
// Main 006F61E8 and Server 006F51E8 have the same nine rows.
constexpr float material_table[][20]{
    {500000, 500000, 500000, 500000, 500000, 90000, 90000, 30000, 40000, 50000,
     500000, 30000, 60000, 30000, 8000, 8000, 250000, 300000, 472500, 472500},
    {472500, 472500, 472500, 472500, 472500, 90000, 110000, 25000, 30000, 15000,
     472500, 30000, 75000, 30000, 8000, 8000, 120000, 472500, 472500, 472500},
    {472500, 472500, 472500, 472500, 472500, 90000, 110000, 25000, 30000, 15000,
     472500, 30000, 75000, 30000, 8000, 8000, 120000, 472500, 472500, 472500},
    {0.42f, 0.42f, 0.42f, 0.42f, 0.4f, 1.15f, 0.95f, 1.1f, 1.1f, 1.15f,
     0.42f, 1.1f, 0.8f, 1.15f, 0.9f, 0.9f, 0.6f, 0.3f, 0.9f, 0.9f},
    {0.2f, 1.0f, 0.95f, 0.95f, 0.85f, 0.58f, 0.65f, 0.85f, 0.85f, 0.6f,
     0.8f, 1.2f, 0.58f, 0.7f, 0.6f, 0.6f, 0.6f, 0.8f, 1.0f, 1.0f},
    {0.2f, 1.0f, 0.95f, 0.95f, 0.85f, 0.58f, 0.65f, 0.85f, 0.85f, 0.6f,
     0.8f, 1.2f, 0.58f, 0.7f, 0.6f, 0.6f, 0.6f, 0.8f, 1.0f, 1.0f},
    {0.0025f, 0.0025f, 0.0025f, 0.0025f, 0.0025f, 0.04f, 0.02f, 0.3f, 0.3f, 0.01f,
     0.01f, 0.1f, 0.06f, 0.03f, 0.04f, 0.04f, 0.01f, 0.01f, 0.02f, 0.02f},
    {7e-7f, 7e-7f, 7e-7f, 1e-6f, 7e-7f, 4e-6f, 2e-6f, 1.5e-5f, 1.5e-5f, 3e-5f,
     1e-6f, 1e-5f, 6e-6f, 3e-6f, 4e-6f, 4e-6f, 1e-6f, 1e-6f, 2e-6f, 2e-6f},
    {1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 5, 3, 3, 4, 4, 3.5f, 1, 1, 1},
};

enum Row { first_channel = 0, second_channel = 3, offset = 6, scale = 7, response = 8 };
static_assert(sizeof(material_table) == 720);

float read_table(const void* table, std::uint32_t index) {
    return *reinterpret_cast<const volatile float*>(
        reinterpret_cast<std::uintptr_t>(table) + index * 4u);
}

float read_channel(const void* table, std::uint32_t channel, std::uint32_t kind) {
    return read_table(table, kind + (channel * 5u - 0x55u) * 4u);
}
}

namespace nr2003::core {
// Main 00579E80, 23 bytes. Address arithmetic wraps at 32 bits.
float __cdecl model_frame_channel_00579e80(std::uint32_t channel, std::uint32_t kind) {
    return read_channel(model_frame_channels_00d35a18, channel, kind);
}

// Main 00579EA0, 23 bytes.
float __cdecl model_frame_channel_00579ea0(std::uint32_t channel, std::uint32_t kind) {
    return read_channel(model_frame_channels_00d35928, channel, kind);
}

// Main 00579EC0, 23 bytes.
float __cdecl model_frame_channel_00579ec0(std::uint32_t channel, std::uint32_t kind) {
    return read_channel(material_table[second_channel], channel, kind);
}

// Main 00579EE0, 12 bytes.
float __cdecl model_frame_offset_00579ee0(std::uint32_t kind) {
    return read_table(material_table[offset], kind);
}

// Main 00579EF0, 12 bytes.
float __cdecl model_frame_scale_00579ef0(std::uint32_t kind) {
    return read_table(material_table[scale], kind);
}

// Main 00579E50, 12 bytes.
float __cdecl model_material_response_00579e50(std::uint32_t kind) {
    return read_table(material_table[response], kind);
}

// Main 00579E60, 23 bytes.
float __cdecl model_frame_channel_00579e60(std::uint32_t channel, std::uint32_t kind) {
    return read_channel(material_table[first_channel], channel, kind);
}
}

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

// 00579960 and 00579970 read the shared material defaults.
float __cdecl model_material_response_00579960(std::uint32_t kind) {
    return read_table(material_table[response], kind);
}

float __cdecl model_frame_channel_00579970(std::uint32_t channel, std::uint32_t kind) {
    return read_channel(material_table[first_channel], channel, kind);
}

// The x87 caller can have live operands beneath the single new ST(0).
// The DIR32 addends select the same Server lanes written by 005797E0.
__declspec(naked) float __cdecl model_frame_channel_00579990(std::uint32_t, std::uint32_t) {
    __asm {
        mov eax, [esp + 4]
        mov ecx, [esp + 8]
        lea eax, [eax + eax*4 - 55h]
        lea edx, [ecx + eax*4]
        fld dword ptr [server_zero_state_00760000 + edx*4 + 5d4a88h]
        ret
    }
}

__declspec(naked) float __cdecl model_frame_channel_005799b0(std::uint32_t, std::uint32_t) {
    __asm {
        mov eax, [esp + 4]
        mov ecx, [esp + 8]
        lea eax, [eax + eax*4 - 55h]
        lea edx, [ecx + eax*4]
        fld dword ptr [server_zero_state_00760000 + edx*4 + 5d4998h]
        ret
    }
}

// 005799D0 reads the second set of material defaults.
float __cdecl model_frame_channel_005799d0(std::uint32_t channel, std::uint32_t kind) {
    return read_channel(material_table[second_channel], channel, kind);
}

// 005799F0 and 00579A00 use the same read-only words as Main.
float __cdecl model_frame_offset_005799f0(std::uint32_t kind) {
    return read_table(material_table[offset], kind);
}

float __cdecl model_frame_scale_00579a00(std::uint32_t kind) {
    return read_table(material_table[scale], kind);
}
}
