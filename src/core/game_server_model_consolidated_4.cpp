#include "game_server_model_context.h"
#include "network/session_transfer_match.h"
#include "network/session_transfer_submit.h"
#include "network/socket_service.h"
#include "physics/model_wear.h"
#include <intrin.h>
#include "game_server_model_damage_adjust.h"
#include "../physics/track_coordinates.h"

// === src/core/game_server_model_context.cpp ===
namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
void mark(void* bits,void* model) {
    const auto index=field<std::uint32_t>(model,0x5b2);
    field<std::uint32_t>(bits,(index>>5)*4u)|=1u<<(index&31);
}
bool next(volatile std::uint32_t* cursor) {
    return nr::physics::next_model_record_004f5f40(reinterpret_cast<void**>(const_cast<std::uint32_t*>(cursor)));
}
bool unsent(void* bits,void* model) {
    if (field<std::uint8_t>(model,0x1182)==0) return false;
    const auto index=field<std::uint32_t>(model,0x5b2);
    return (field<std::uint32_t>(bits,(index>>5)*4u)&(1u<<(index&31)))==0;
}

}

// Main 004FA490..004FA625, 406 bytes. The public context word becomes the live model cursor.
__declspec(noinline) void __cdecl update_server_model_context_004fa490(std::uint8_t*) {
    auto* cursor=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* context=static_cast<std::uint8_t*>(pointer(*cursor));
    const auto index=static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    auto* record=pointer(reinterpret_cast<std::uint32_t>(game_server_records_00be11a7)+index*0x3ecu);
    auto* bits=static_cast<std::uint8_t*>(record)+12;
    if (static_cast<std::uint8_t>(query_model_context_bit_004fdb70(bits,nullptr,48))==0) {
        *cursor=0;
        bool found=false;
        while (next(cursor)) {
            auto* model=pointer(*cursor);
            if (unsent(bits,model)) {
                if (send_server_model_snapshot_004fa630(context,model)) mark(bits,pointer(*cursor));
                found=true;
                break;
            }
        }
        if (!found) {field<std::uint32_t>(bits)=UINT32_MAX;field<std::uint32_t>(bits,4)=UINT32_MAX;}
    }
    if ((field<std::uint32_t>(record,16)&0x10000) && !(field<std::uint32_t>(record,24)&0x10000)) {
        bits=static_cast<std::uint8_t*>(record)+20;
        *cursor=0;
        while (next(cursor)) {
            auto* model=pointer(*cursor);
            if (unsent(bits,model)) {
                if (send_server_model_status_004fa710(context,model)) mark(bits,pointer(*cursor));
                return;
            }
        }
        field<std::uint32_t>(bits)=UINT32_MAX;
        field<std::uint32_t>(bits,4)=UINT32_MAX;
    }
}

// Main 004FA630..004FA70B. Capture context before matching and the model home afterward.
#pragma runtime_checks("", off)
__declspec(noinline) std::uint32_t __cdecl send_server_model_snapshot_004fa630(std::uint8_t*, void*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* const context = reinterpret_cast<std::uint8_t*>(homes[0]);
    if (static_cast<std::uint8_t>(network::matching_context_transfer_005c37f0(context, 0x82, nullptr))) return 0;
    const Word model = homes[1];
    volatile Word local[44];
    auto* const packet = const_cast<Word*>(local);
    __movsd(reinterpret_cast<unsigned long*>(packet), reinterpret_cast<const unsigned long*>(model + 0x1186u), 43);
    auto* const bytes = reinterpret_cast<volatile std::uint8_t*>(packet);
    *reinterpret_cast<volatile std::uint16_t*>(reinterpret_cast<Word>(packet) + 172u) =
        *reinterpret_cast<const volatile std::uint16_t*>(model + 0x1232u);
    bytes[174] = *reinterpret_cast<const volatile std::uint8_t*>(model + 0x1234u);
    if (network::context_mode_005c2d20(context) != 1) {
        auto* owner = *reinterpret_cast<std::uint8_t* const volatile*>(model + 0x138fu);
        if (owner != context && network::valid_context_005c2cf0(owner)) {
            owner = *reinterpret_cast<std::uint8_t* const volatile*>(model + 0x138fu);
            if (network::context_mode_005c2d20(owner) != 1) {
                const auto* const hide = static_cast<const volatile std::uint8_t*>(
                    main_zero_state_00761000 + (0x00b6e940 - 0x00761000));
                const auto hideBosses = hide[0];
                const auto hideAdmins = hide[1];
                if (hideBosses || hideAdmins) {
                    const auto flag = static_cast<std::uint8_t>(bytes[174] & 0xfeu);
                    bytes[174] = flag;
                    if (hideAdmins) bytes[174] = static_cast<std::uint8_t>(flag & 0xfdu);
                }
            }
        }
    }
    return network::submit_context_transfer_005c38b0(context, 0x82, 175, packet);
}

// Main 004FA710..004FA75E. Read both model words before publishing the private packet.
__declspec(noinline) std::uint32_t __cdecl send_server_model_status_004fa710(std::uint8_t*, void*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* const context = reinterpret_cast<std::uint8_t*>(homes[0]);
    if (static_cast<std::uint8_t>(network::matching_context_transfer_005c37f0(context, 0x43, nullptr))) return 0;
    const Word model = homes[1];
    const Word index = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
    const Word status = *reinterpret_cast<const volatile Word*>(model + 0x1393u);
    volatile Word packet[2];
    packet[0] = index;
    packet[1] = status;
    return network::submit_context_transfer_005c38b0(context, 0x43, 8, const_cast<Word*>(packet));
}

// Main 004FDB70..004FDB8F. Replace only the low byte of the shifted-index result.
__declspec(noinline) std::uint32_t __fastcall query_model_context_bit_004fdb70(const void* bits, void*, std::uint32_t) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word index = homes[0];
    const Word shifted = index >> 5u;
    const Word value = *reinterpret_cast<const volatile Word*>(reinterpret_cast<Word>(bits) + shifted * 4u);
    return (shifted & 0xffffff00u) | ((value & (1u << (index & 31u))) != 0);
}
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)

// === src/core/game_server_model_damage_fields.cpp ===
namespace nr2003::core {
// NR2003.exe 00547F50, 14 bytes.
std::uint32_t __cdecl damage_override_00547f50(const void* input) {
    return (*reinterpret_cast<const volatile std::uint32_t*>(static_cast<const std::uint8_t*>(input) + 12) >> 25) & 1u;
}

// NR2003.exe 00548310, 19 bytes.
std::uint32_t __cdecl damage_complete_00548310(const void* input) {
    return (*reinterpret_cast<const volatile std::uint32_t*>(static_cast<const std::uint8_t*>(input) + 12) & 0x3Fu) == 0x3Fu;
}

// NR2003.exe 00548790, 45 bytes.
float __cdecl damage_component_00548790(void* input) {
    auto* bytes = static_cast<std::uint8_t*>(input);
    if ((server_packet_field<std::uint8_t>(bytes, 15) & 1u) != 0) {
        const std::int32_t value = server_packet_field<std::uint16_t>(bytes, 2) >> 14;
        return static_cast<float>(value) * session_packet_third_006f49d0;
    }
    return nr::physics::track_zero_006ea454;
}

// NR2003.exe 005489B0, 22 bytes. SETNZ changes only AL.
std::uint32_t __cdecl damage_mask_005489b0(const void* input, std::uint32_t index) {
    const auto mask = 1u << (index & 31u);
    const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(static_cast<const std::uint8_t*>(input) + 14);
    return (mask & 0xFFFFFF00u) | ((byte & static_cast<std::uint8_t>(mask)) != 0);
}

// NR2003.exe 00548B90, 25 bytes.
std::uint32_t __cdecl damage_pair_00548b90(const void* input, std::uint32_t index) {
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(static_cast<const std::uint8_t*>(input) + 2);
    return ((value & 0xFFFu) >> ((index * 2u) & 31u)) & 3u;
}

// NR2003.exe 00548BF0, 27 bytes.
std::uint32_t __cdecl damage_pair_00548bf0(const void* input, std::uint32_t index) {
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(input);
    return (((value >> 6) & 0xFFu) >> ((index * 2u) & 31u)) & 3u;
}

// NR2003.exe 00548CE0, 30 bytes. SETNZ retains the upper bytes of the shift result.
std::uint32_t __cdecl damage_pair_flag_00548ce0(const void* input, std::uint32_t index) {
    const auto value = *reinterpret_cast<const volatile std::uint32_t*>(static_cast<const std::uint8_t*>(input) + 12);
    const auto mask = 1u << (index & 31u);
    return (mask & 0xFFFFFF00u) | (((value >> 29) & mask & 3u) != 0);
}
}
