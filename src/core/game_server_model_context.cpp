#include "game_server_model_context.h"
#include "network/session_transfer_match.h"
#include "network/session_transfer_submit.h"
#include "network/socket_service.h"
#include "physics/model_wear.h"
#include <intrin.h>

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
