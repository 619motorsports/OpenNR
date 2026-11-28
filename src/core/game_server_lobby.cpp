#include "game_server_lobby.h"
#include "../network/communication.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_wear.h"
#include "../physics/pit_lane_query.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
std::uint8_t* context(std::uint32_t value) {return reinterpret_cast<std::uint8_t*>(value);}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
void* record(std::uint32_t index) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*1004u);
}
std::uint8_t** iterator(volatile std::uint32_t* cursor) {
    return reinterpret_cast<std::uint8_t**>(const_cast<std::uint32_t*>(cursor));
}
void reset_model_bits(void* row,std::uint32_t identity) {
    const auto bit=1u<<(identity&31u),offset=(identity>>5)*4u;
    field(row,12+offset)&=~bit;
    field(row,16)&=0xfffeffffu;
    const auto pending=field(row,20+offset);
    if (!(pending&bit)) field(row,20+offset)=pending|bit;
}
std::uint32_t __cdecl close_body(volatile std::uint32_t* cursor) {
    if (game_server_phase_00544e60()!=2 || game_server_phase_count_00544e90()>=1) {
        advance_server_session_00509890();
        clear_server_phase_pending_00509970();
        release_server_interfaces_00538c70();
        clear_selected_server_model_0050f1b0();
    }
    release_active_server_models_004f9930();
    // The phase word stays pending through sequence selection and the context visitor.
    __asm {
        push 1
        call set_game_server_phase_00544e70
        call next_server_sequence_00544bc0
        push offset reset_server_context_phase_00544c50
        mov dword ptr [game_server_session_00bebd38+40h],eax
        call visit_server_state_contexts_00544de0
        add esp,8
    }
    if (field(game_server_session_00bebd38,0xad)) {
        const auto identity=field(game_server_session_00bebd38,0x112);
        auto* model=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_records_00acca30)+identity*0x2214u);
        auto* sender=context(field(model,0x138f));
        std::uint32_t index;
        using network::context_index_005c2e10;
        __asm {
            push model
            call clear_server_model_004f5ef0
            push sender
            push offset server_local_model_configuration_00bef23b
            call install_server_model_004f5e70
            push identity
            push sender
            call mark_server_model_removed_004f7fe0
            push sender
            call context_index_005c2e10
            mov index,eax
            add esp,18h
        }
        reset_model_bits(record(index),identity);
        field(game_server_session_00bebd38,0xad)=0;
    }
    if (!(server_configuration_limits_enabled_0056e130()&0xffu)) return 0;
    *cursor=0;
    while (network::next_state_context_005c2db0(iterator(cursor))) {
        const auto index=network::context_index_005c2e10(context(*cursor));
        auto* row=record(index);
        if (network::context_mode_005c2d20(context(*cursor))==1) continue;
        auto* model=pointer(field(row));
        if (model && !(field<std::uint8_t>(model,0x1234)&2))
            disconnect_game_server_model_00544d80(context(*cursor));
    }
    return 1;
}
void release_interface(void* object) {
    auto* table=pointer(field(object));
    using Release=void (__fastcall*)(void*);
    reinterpret_cast<Release>(field(table,4))(object);
}
}

// Main 004018B0..004018C3, twenty bytes.
void __cdecl clear_selected_server_model_004018b0() {
    auto* current=reinterpret_cast<void* volatile*>(&nr::physics::selected_model_00760b38);
    if (*current) *current=nullptr;
}

// Main 0050F1B0..0050F1B4 forwards to 004018B0.
__declspec(noinline) void __cdecl clear_selected_server_model_0050f1b0() {
    clear_selected_server_model_004018b0();
}

// Main 00509970..00509977, eight bytes.
void __cdecl clear_server_phase_pending_00509970() {
    *reinterpret_cast<volatile std::uint8_t*>(server_phase_pending_00b8f1f0)=0;
}

// Main 00538C70..00538CB9, 74 bytes. Reload each interface after the preceding release callback.
void __cdecl release_server_interfaces_00538c70() {
    for (std::uint32_t index=0;index<26;++index) release_interface(server_named_interface_00538af0(index));
    release_interface(server_simulation_interface_00538ad0());
    release_interface(nr::physics::race_interface_00538ae0());
    release_interface(server_session_interface_00538ac0());
    release_interface(nr::physics::model_interface_00538ab0());
}

// Main 004F9930..004F9983, 84 bytes. Reload the published iterator after model release.
#pragma runtime_checks("", off)
__declspec(noinline) void __cdecl release_active_server_models_004f9930() {
    using Word = std::uint32_t;
    volatile Word cursor = 0;
    auto** published = reinterpret_cast<void**>(const_cast<Word*>(&cursor));
    while (nr::physics::next_enabled_model_004f5f70(published)) {
        const Word model = cursor;
        if (*reinterpret_cast<const volatile std::uint8_t*>(model + 0x59bu) != 0) {
            release_server_model_004f8c80(model, 0);
            const Word released = cursor;
            *reinterpret_cast<volatile Word*>(released + 0x21e8u) = 0;
        }
    }
}

// Main 004F7FE0..004F80E9, 266 bytes. Capture identity only after the first iterator callback.
__declspec(noinline) void __cdecl mark_server_model_removed_004f7fe0(std::uint8_t*, std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    volatile Word cursor = 0;
    auto** published = reinterpret_cast<std::uint8_t**>(const_cast<Word*>(&cursor));
    if (!network::next_state_context_005c2db0(published)) return;
    const Word identity = homes[1];
    do {
        const Word current = cursor;
        const Word sender = homes[0];
        if (sender != current && network::context_state_005c2d40(reinterpret_cast<std::uint8_t*>(current)) == 2) {
            const Word index = static_cast<Word>(network::context_index_005c2e10(reinterpret_cast<std::uint8_t*>(cursor)));
            const Word row = reinterpret_cast<Word>(game_server_records_00be11a7) + index * 1004u;
            const Word bit = 1u << (identity & 31u);
            const Word offset = (identity >> 5) * 4u;
            auto* known = reinterpret_cast<volatile Word*>(row + 12u + offset);
            *known = *known & ~bit;
            auto* flags = reinterpret_cast<volatile Word*>(row + 16u);
            *flags = *flags & 0xfffeffffu;
            auto* pending = reinterpret_cast<volatile Word*>(row + 20u + offset);
            const Word previous = *pending;
            if ((previous & bit) == 0) *pending = previous | bit;

            const Word first_index = static_cast<Word>(network::context_index_005c2e10(reinterpret_cast<std::uint8_t*>(cursor)));
            const Word second_context = cursor;
            const Word first_time = reinterpret_cast<Word>(game_server_records_00be11a7) + first_index * 1004u + identity * 4u - 0x186u;
            *reinterpret_cast<volatile Word*>(first_time) = 0xffffffffu;
            const Word second_index = static_cast<Word>(network::context_index_005c2e10(reinterpret_cast<std::uint8_t*>(second_context)));
            const Word second_time = reinterpret_cast<Word>(game_server_records_00be11a7) + second_index * 1004u + identity * 4u - 0xc6u;
            *reinterpret_cast<volatile Word*>(second_time) = 0xffffffffu;
        }
    } while (network::next_state_context_005c2db0(published));
}
#pragma runtime_checks("", restore)

// Main 004F9CD0..004F9E6D, 414 bytes. Refresh limits through the native final tail boundary.
__declspec(naked) void __cdecl close_game_server_models_004f9cd0() {
    __asm {push ecx
        push esi
        lea eax,[esp+4]
        push eax
        call close_body
        add esp,4
        test eax,eax
        pop esi
        lea esp,[esp+4]
        jz done
        jmp refresh_server_selection_limits_004f8dc0
    done:
        ret}
}

// Main 004FA2C0..004FA344, 133 bytes. The captured sender survives both context-index queries.
__declspec(noinline) void __cdecl receive_server_ready_004fa2c0(std::uint8_t* input) {
    auto* sender=input;
    auto index=network::context_index_005c2e10(sender);
    auto* model=pointer(field(record(index)));
    if (!(field<std::uint8_t>(model,0x1234)&1) || game_server_phase_00544e60()<=1) return;
    index=network::context_index_005c2e10(sender);
    model=pointer(field(record(index)));
    if (!(field<std::uint8_t>(model,0x1234)&2)
        && (server_configuration_limits_enabled_0056e130()&0xffu)
        && (server_ready_blocked_0056e290()&0xffu)) {
        report_server_model_004f9e70(sender,2,0x88f,nullptr);
        return;
    }
    close_game_server_models_004f9cd0();
}
}
