#include "game_server_session_step.h"
#include "physical_model_bank_visit.h"
#include "physical_model_contact_pass.h"
#include "embedded_car_interface.h"
#include "task_scheduler.h"
#include "network/context_protocol.h"
#include "menus/audio_tick.h"
#include <intrin.h>

namespace nr2003::core {
static std::uintptr_t model_from_link(std::uintptr_t link) { return link ? link - 4u : 0; }

static void sort_session_models() {
    if (*reinterpret_cast<volatile std::int32_t*>(server_active_model_count_00acca28) <= 1) return;
    const auto first = *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24);
    auto winner = first;
    auto* data = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(first), 0x5AE);
    const auto initial_link = server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(first), 4);
    __asm {
        mov eax, data
        fld dword ptr [eax + 3Ch]
    }
    auto current = model_from_link(initial_link);
    do {
        auto* candidate = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(current), 0x5AE);
        std::uint16_t status;
        __asm {
            mov eax, candidate
            fcom dword ptr [eax + 3Ch]
            fnstsw status
        }
        if ((status & 0x4100) == 0) {
            __asm {
                fstp st(0)
                mov eax, candidate
                fld dword ptr [eax + 3Ch]
            }
            winner = current;
        }
        current = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(current), 4));
    } while (current != first);
    *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24) = winner;
    current = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(winner), 4));
    __asm fstp st(0)
    current = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(current), 4));
    if (current == winner) return;
    do {
        auto* model = reinterpret_cast<std::uint8_t*>(current);
        const auto next_outer = model_from_link(server_packet_field<std::uintptr_t>(model, 4));
        for (;;) {
            const auto backward = server_packet_field<std::uintptr_t>(model, 8);
            const auto previous = model_from_link(backward);
            auto* before = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(previous), 0x5AE);
            auto* value = server_packet_field<std::uint8_t*>(model, 0x5AE);
            std::uint16_t status;
            __asm {
                mov eax, before
                fld dword ptr [eax + 3Ch]
                mov eax, value
                fcomp dword ptr [eax + 3Ch]
                fnstsw status
            }
            if ((status & 0x4100) != 0) break;
            const auto next = model_from_link(server_packet_field<std::uintptr_t>(model, 4));
            const auto previous_previous = model_from_link(server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(previous), 8));
            const auto previous_link = previous + 4u;
            const auto model_link = current + 4u;
            server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(next), 8) = previous_link;
            server_packet_field<std::uintptr_t>(model, 4) = previous_link;
            server_packet_field<std::uintptr_t>(model, 8) = previous_previous ? previous_previous + 4u : 0;
            *reinterpret_cast<volatile std::uintptr_t*>(previous_link) = next + 4u;
            server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(previous), 8) = model_link;
            server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(previous_previous), 4) = model_link;
        }
        current = next_outer;
    } while (current != *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24));
}


static bool session_interface_due(void* object, std::uint32_t offset, const double& time) {
    const auto address = reinterpret_cast<std::uintptr_t>(object) + offset;
    std::uint16_t status;
    __asm {
        mov eax, address
        fld qword ptr [eax]
        mov eax, time
        fcomp qword ptr [eax]
        fnstsw status
    }
    return (status & 0x0500) == 0x0100;
}
static void step_interface_callback(void* object, std::uint32_t slot) {
    auto* table = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(object), 0);
    using Callback = void (__fastcall*)(void*);
    server_packet_field<Callback>(table, slot)(object);
}

// This lower-address tail belongs to 00545E80, not another counted native function.
static void finish_session_step() {
    using nr::physics::model_time_00509a20;
    double time;
    __asm {
        call model_time_00509a20
        fstp time
    }
    if (session_interface_due(server_session_interface_00538ac0(), 0x0C, time))
        step_interface_callback(server_session_interface_00538ac0(), 0x20);
    if (session_interface_due(server_named_interface_00538af0(0), 0x0C, time))
        for (std::uint32_t index = 0; index < 26; ++index) step_interface_callback(server_named_interface_00538af0(index), 0x20);
    if (session_interface_due(server_simulation_interface_00538ad0(), 0x0C, time))
        step_interface_callback(server_simulation_interface_00538ad0(), 0x20);
    if (session_interface_due(nr::physics::race_interface_00538ae0(), 0x0C, time))
        step_interface_callback(nr::physics::race_interface_00538ae0(), 0x20);
    if (session_interface_due(nr::physics::model_interface_00538ab0(), 0x0C, time))
        step_interface_callback(nr::physics::model_interface_00538ab0(), 0x20);
    if (session_interface_due(server_named_interface_00538af0(0), 0x1C, time))
        for (std::uint32_t index = 0; index < 26; ++index) step_interface_callback(server_named_interface_00538af0(index), 0x24);
    if (session_interface_due(server_simulation_interface_00538ad0(), 0x1C, time))
        step_interface_callback(server_simulation_interface_00538ad0(), 0x24);
    if (session_interface_due(nr::physics::race_interface_00538ae0(), 0x1C, time))
        step_interface_callback(nr::physics::race_interface_00538ae0(), 0x24);
    if (session_interface_due(server_session_interface_00538ac0(), 0x1C, time))
        step_interface_callback(server_session_interface_00538ac0(), 0x24);
    if (session_interface_due(nr::physics::model_interface_00538ab0(), 0x1C, time))
        step_interface_callback(nr::physics::model_interface_00538ab0(), 0x24);
}

// NR2003.exe 00545E80: 749 entry bytes plus the 365-byte tail at 00538EC0.
void __cdecl step_server_session_00545e80() {
    increment_server_ticks_00509a50();
    server_simulation_interface_00538ad0();
    using nr::physics::model_time_00509a20;
    double time;
    __asm {
        call model_time_00509a20
        fstp time
    }
    const auto session = game_server_session_index_00509990();
    reinterpret_cast<ServerStepEngine*>(server_session_engine_00e0ba38)->advance_005a4cc0(session, time, server_session_track_00be0d90);
    if (*reinterpret_cast<volatile std::uint8_t*>(server_step_selected_00b8fac5)) {
        const auto first = static_cast<std::uint32_t>(selected_server_model_0055ab00());
        static_cast<ServerStepInterface*>(server_session_interface_00538ac0())->mark_model_0053b550(first);
        const auto second = static_cast<std::uint32_t>(selected_server_model_0055ab00());
        static_cast<ServerStepInterface*>(server_session_interface_00538ac0())->set_model_flag_0053b560(second, 1);
    }
    update_session_track_0050f010();
    const auto tick = server_simulation_tick_00546840();
    for (std::uint32_t index = 0; index < 48; ++index) {
        const auto step = *reinterpret_cast<volatile std::uint32_t*>(&nr::physics::model_task_step_00b32e18);
        auto* auxiliary = reinterpret_cast<ServerStepAuxiliary*>(nr::physics::model_aux_records_00b32e20[index]);
        auxiliary->advance_005a0b60(tick, step);
    }
    prepare_session_models_004facc0();
    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        reinterpret_cast<ServerStepModel*>(model + 12)->prepare_0051bfe0();
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        reinterpret_cast<ServerStepModel*>(model)->advance_005a1910();
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
        auto* auxiliary = reinterpret_cast<ServerStepAuxiliary*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20) + index * 0x32Cu);
        std::uint8_t* state;
        const auto present = auxiliary->query_state_005a13f0(&state);
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (present != 0) {
            server_packet_field<std::uint8_t*>(model, 0x5AE) = state;
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            if (server_packet_field<std::uint32_t>(model, 4) == 0) link_session_model_004f5fa0(model);
        } else {
            if (server_packet_field<std::uint32_t>(model, 4) != 0) {
                unlink_session_model_004f60c0(model);
                model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            }
            server_packet_field<std::uint32_t>(model, 0x5AE) = 0;
        }
    }
    sort_session_models();
    visit_session_models_005b2190(nr::physics::get_model_record_004f5970, nr::physics::next_enabled_model_004f5f70);
    update_session_model_packets_005490f0();
    cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        auto* table = server_packet_field<std::uint8_t*>(model, 0);
        const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
        using Callback = void (__fastcall*)(void*);
        server_packet_field<Callback>(table, 0x10)(model);
        const auto selected = server_model_selected_0055ab10(index);
        auto* object = selected ? server_packet_field<void*>(server_model_bank_00c74e20, 0x993C)
            : server_packet_field<void*>(server_model_objects_00883500, index * 4u);
        auto* damage = nr::physics::get_model_damage_00567610(index);
        write_session_model_packet_0054b0d0(damage, object, selected ? 0 : 1);
    }
    finish_session_step();
}
}

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 00555140, six bytes.
__declspec(noinline) std::uint32_t __cdecl session_contact_iteration_limit_00555140() {
    return *reinterpret_cast<volatile std::uint32_t*>(session_contact_iteration_limit_00bf6e9c);
}

// Main 005B23F0 and 005B2410, 19 bytes each. Forward the native FLOAT bits.
__declspec(noinline) void* __cdecl advance_contact_model_005b23f0(void* record) {
    return advance_car_samples_005f60c0(record,0x3b638e39u);
}
__declspec(noinline) void* __cdecl apply_contact_model_005b2410(void* record) {
    return apply_car_samples_005f6320(record,0x3b638e39u);
}

// Main 005B2190, 275 bytes. The counter is read after each limit call.
#pragma optimize("gt", on)
__declspec(noinline) std::uint32_t __cdecl visit_session_models_005b2190(
    unsigned char* (__cdecl*)(int),bool (__cdecl*)(void**)) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const auto next=reinterpret_cast<PhysicalBankNext>(home[1]);
    const auto lookup=reinterpret_cast<PhysicalBankLookup>(home[0]);
    auto& iteration=*reinterpret_cast<volatile U*>(session_contact_iteration_00e8441c);
    auto& phase=*reinterpret_cast<volatile std::uint8_t*>(session_contact_phase_00e843fc);
    begin_physical_contact_pass_005789c0(server_model_bank_00c74e20,nullptr,lookup,next);
    prepare_physical_contacts_00578a60(server_model_bank_00c74e20,nullptr);
    visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,prepare_contact_model_005b22b0);
    prepare_session_contacts_00551e80();
    iteration=0;
    U limit=session_contact_iteration_limit_00555140();
    U current=iteration;
    while(static_cast<std::int32_t>(current)<static_cast<std::int32_t>(limit)) {
        phase=1;
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,advance_contact_model_005b23f0);
        solve_session_contacts_005539c0();
        solve_physical_contact_links_00578da0(server_model_bank_00c74e20,nullptr);
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,update_contact_model_005b2430);
        refresh_session_contacts_005544d0();
        phase=0;
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,apply_contact_model_005b2410);
        apply_session_contacts_005544e0();
        apply_physical_contact_links_00578de0(server_model_bank_00c74e20,nullptr);
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,update_contact_model_005b2430);
        refresh_session_contacts_005544d0();
        visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,restore_car_samples_005f6020);
        restore_session_contacts_00554510();
        update_contact_session_models_005548d0(lookup,next);
        const U incremented=iteration+1u;
        iteration=incremented;
        limit=session_contact_iteration_limit_00555140();
        current=iteration;
    }
    visit_other_model_payloads_00578e20(server_model_bank_00c74e20,nullptr,finish_contact_model_005b25a0);
    return finish_session_contacts_00554520();
}

namespace {
#pragma float_control(except, off, push)
#pragma float_control(precise, on)
#pragma optimize("gt", on)
__declspec(noinline) void scale_contact_model(std::uint8_t* model,std::uint8_t* payload) {
    const double input=*reinterpret_cast<const volatile float*>(payload+0x178);
    // This exact binary64 spill retains the native multiplication order.
    const volatile double factor=input*(*reinterpret_cast<const volatile float*>(contact_prepare_scale_006f73b8));
    const double first=factor;
    *reinterpret_cast<volatile float*>(model+0x1922)=static_cast<float>(first*(*reinterpret_cast<const volatile float*>(model+0x1916)));
    const double second=factor;
    *reinterpret_cast<volatile float*>(model+0x1926)=static_cast<float>(second*(*reinterpret_cast<const volatile float*>(model+0x191a)));
    const double third=factor;
    *reinterpret_cast<volatile float*>(model+0x192a)=static_cast<float>(third*(*reinterpret_cast<const volatile float*>(model+0x191e)));
}
__declspec(noinline) void calculate_contact_response(std::uint8_t* model,std::uint8_t* data,const volatile std::uint32_t* decoded) {
    const double input=*reinterpret_cast<const volatile double*>(decoded);
    const double first=input+(*reinterpret_cast<const volatile float*>(data+8));
    const double second=first+(*reinterpret_cast<const volatile float*>(contact_prepare_bias_006f73a4));
    const double third=second*(*reinterpret_cast<const volatile float*>(model+0x18b2));
    const double fourth=third*(*reinterpret_cast<const volatile float*>(data+0x18));
    *reinterpret_cast<volatile float*>(model+0x1936)=static_cast<float>(fourth*(*reinterpret_cast<const volatile float*>(contact_prepare_scale_006f73b8)));
}
#pragma float_control(pop)
}
#pragma optimize("", off)

// Main 005B22B0, 312 bytes. Read the payload home only after the server query.
__declspec(noinline) void* __cdecl prepare_contact_model_005b22b0(void*) {
    using U=std::uint32_t;
    using Query=U(__cdecl*)();
    const U server=reinterpret_cast<Query>(reinterpret_cast<std::uintptr_t>(&in_server_005f8890))();
    if(!(server&0xffu))return reinterpret_cast<void*>(server);
    auto* payload=*(reinterpret_cast<std::uint8_t* volatile*>(_AddressOfReturnAddress())+1);
    const U index=server_packet_field<U>(payload,0x1a4);
    if(static_cast<std::int32_t>(index)<0)return reinterpret_cast<void*>(index);
    auto* model=nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(index));
    if(!server_packet_field<std::uint8_t>(model,0x59b))return model;
    const U current_index=server_packet_field<U>(payload,0x1a4);
    model=nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(current_index));
    const U flags=server_packet_field<U>(model,0x139f)|0x10000000u;
    server_packet_field<U>(model,0x139f)=flags;
    scale_contact_model(model,payload);
    server_packet_field<U>(model,0x1932)=0;
    server_packet_field<U>(model,0x192e)=0;
    network::lock_protected_005f5890(model+0x524);
    const U right=server_packet_field<U>(model,0x520);
    const U left=server_packet_field<U>(model,0x518);
    volatile U decoded[2];
    for(U offset=0;offset<2;++offset) {
        const U first=*reinterpret_cast<const volatile U*>(left+offset*4u);
        const U second=*reinterpret_cast<const volatile U*>(right+offset*4u);
        decoded[offset]=first^second;
    }
    network::unlock_protected_005f58a0(model+0x524);
    auto* data=server_packet_field<std::uint8_t*>(model,0x58a);
    const U basis=server_packet_field<U>(model,0x5ae)+0x58u;
    calculate_contact_response(model,data,decoded);
    auto* output=reinterpret_cast<float*>(model+0x192e);
    const U result=menus::transform_audio_voice_vector_005f6d20(output,reinterpret_cast<float*>(basis),output);
    server_packet_field<U>(model,0x1946)=0;
    return reinterpret_cast<void*>(result);
}

static const std::uint32_t contact_gravity_006f494c = 0x411ccccdu;
static const std::uint32_t contact_norm_threshold_006f73bc = 0x40c0147bu;

// Main 005B2430, 354 bytes. The visitor ignores the callback's raw EAX result.
__declspec(noinline) void* __cdecl update_contact_model_005b2430(void* record) {
    auto* payload = static_cast<std::uint8_t*>(record);
    std::int32_t index;
    std::uint32_t norm_bits;
    __asm {
        mov edx, payload
        fld dword ptr [edx + 164h]
        fld dword ptr [edx + 160h]
        mov eax, dword ptr [edx + 1a4h]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fmul dword ptr [edx + 188h]
        fmul dword ptr [edx + 188h]
        fstp norm_bits
        fstp st(0)
        fstp st(0)
        fld dword ptr [edx + 178h]
        fmul dword ptr [contact_gravity_006f494c]
        fsubr dword ptr [edx + 168h]
        fstp dword ptr [edx + 168h]
        mov index, eax
    }
    if (index < 0) return reinterpret_cast<void*>(static_cast<std::uint32_t>(index));

    auto* update_flag = reinterpret_cast<volatile std::uint32_t*>(payload + 0x19c);
    std::uint16_t status;
    if (in_server_005f8890()) {
        const auto* model_index = reinterpret_cast<const volatile std::int32_t*>(payload + 0x1a4);
        const auto* candidate = nr::physics::get_model_record_004f5970(*model_index);
        if (*reinterpret_cast<const volatile std::uint8_t*>(candidate + 0x59b)) {
            auto* model = nr::physics::get_model_record_004f5970(*model_index);
            // Read each full triple before writing it: model and payload can overlap.
            __asm {
                mov eax, payload
                mov edx, model
                fld dword ptr [edx + 1922h]
                fadd dword ptr [eax + 160h]
                fld dword ptr [edx + 1926h]
                fadd dword ptr [eax + 164h]
                fld dword ptr [edx + 192ah]
                fadd dword ptr [eax + 168h]
                fxch st(2)
                fstp dword ptr [eax + 160h]
                fstp dword ptr [eax + 164h]
                fstp dword ptr [eax + 168h]

                fld dword ptr [edx + 192eh]
                fadd dword ptr [eax + 16ch]
                fld dword ptr [edx + 1932h]
                fadd dword ptr [eax + 170h]
                fld dword ptr [edx + 1936h]
                fadd dword ptr [eax + 174h]
                fxch st(2)
                fstp dword ptr [eax + 16ch]
                fstp dword ptr [eax + 170h]
                fstp dword ptr [eax + 174h]

                fld norm_bits
                fcomp dword ptr [edx + 1946h]
                fnstsw status
            }
            auto result = status & 0x4100u;
            if (result == 0) {
                result = norm_bits;
                *reinterpret_cast<volatile std::uint32_t*>(model + 0x1946) = result;
            }
            *update_flag = 1;
            return reinterpret_cast<void*>(result);
        }
    }

    __asm {
        fld norm_bits
        fcomp dword ptr [contact_norm_threshold_006f73bc]
        fnstsw status
    }
    const auto result = status & 0x4100u;
    if (result == 0) *update_flag = 1;
    return reinterpret_cast<void*>(result);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
