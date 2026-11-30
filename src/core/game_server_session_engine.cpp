#include "game_server_session_engine.h"
#include "game_main.h"
#include "game_server_session_advance.h"
#include "game_server_track_step.h"
#include "random.h"
#include "network/context_protocol.h"
#include "physics/track_fields.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {

// Main 006F6F90, direct binary32 direction phase operand. The unbound
// indexed native view at 006F6F64 also reaches these bytes at index 11.
alignas(4) const std::uint8_t session_advance_phase_scale_006f6f90[4] = {
    0xf1, 0xf0, 0x70, 0x3d,
};

namespace {
template<class T=std::uint32_t> volatile T& field(void* p,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p)+offset);
}
void xor_float(void* receiver,void* output,const void* left,const void* right) {
    network::xor_bytes_00425e80(receiver,nullptr,output,left,right,4);
}
void write_locked(void* record,std::uint32_t* decoded,const std::uint32_t* value) {
    xor_float(record,decoded,field<void*>(record,4),&network::protected_mask_00f72118);
    auto* actual=field<void*>(record);
    const auto decoded_word=*static_cast<volatile std::uint32_t*>(decoded);
    const auto original=field<std::uint32_t>(actual);
    if (decoded_word!=original) {
        std::uint32_t stamp;
        do {
            stamp=static_cast<std::uint32_t>(rdtsc_005cfcfc());
            network::protected_fault_00f7212c=stamp;
        } while (stamp==0);
    }
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc())&0x3fu)==0)
        network::refill_key_004f68c0(record,nullptr,field<void*>(record,8),4);
    xor_float(record,field<void*>(record),value,field<void*>(record,8));
    xor_float(record,field<void*>(record,4),&network::protected_mask_00f72118,field<void*>(record));
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc())&0x3ffu)==0)
        field<void*>(record,8)=network::relocate_protected_0051c5d0(record,nullptr,field<void*>(record,8));
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc())&0x1ffu)==0)
        field<void*>(record)=network::relocate_protected_0051c5d0(record,nullptr,field<void*>(record));
    if ((static_cast<std::uint32_t>(rdtsc_005cfcfc())&0x7ffu)==0)
        field<void*>(record,4)=network::relocate_protected_0051c5d0(record,nullptr,field<void*>(record,4));
}
void __fastcall begin_session_body(void* receiver,std::uint8_t* frame) {
    void* const volatile object=receiver;
    auto* first=reinterpret_cast<volatile std::uint32_t*>(frame+0x1c);
    auto* second=reinterpret_cast<volatile std::uint32_t*>(frame+0x20);
    auto* third=reinterpret_cast<volatile std::uint32_t*>(frame+0x24);
    auto* temporary=reinterpret_cast<std::uint32_t*>(frame+0x10);
    const volatile auto initial=*first;
    *reinterpret_cast<volatile std::uint8_t*>(first)=static_cast<std::uint8_t>(initial&1u);
    auto* record=reinterpret_cast<std::uint8_t*>(object)+0x128;
    auto* lock_address=record+0xc;
    network::lock_protected_005f5890(lock_address);
    session_xor_bytes_005a5820(record,nullptr,temporary,field<void*>(record),field<void*>(record,8),4);
    network::unlock_protected_005f58a0(lock_address);
    if (*static_cast<volatile std::uint32_t*>(temporary)==1) return;
    const auto sequence=*second;
    auto slot=field<std::uint32_t>(object,0x2b8);
    auto seed=(initial&~1u)+sequence;
    const void* volatile track;
    std::uint32_t mean,scale;
    __asm {
        push slot
        push seed
        call seed_random_005f5650
    }
    track=reinterpret_cast<void*>(*third);
    slot=field<std::uint32_t>(object,0x2b8);
    scale=field<std::uint32_t>(const_cast<void*>(track),4);
    mean=field<std::uint32_t>(const_cast<void*>(track));
    record=reinterpret_cast<std::uint8_t*>(object)+0x158;
    lock_address=record+0xc;
    __asm {
        push slot
        push scale
        push mean
        call session_normal_value_005a4670
        mov eax,third
        fstp dword ptr [eax]
        push lock_address
        call network::lock_protected_005f5890
        add esp,18h
    }
    write_locked(record,const_cast<std::uint32_t*>(second),const_cast<const std::uint32_t*>(third));
    __asm {
        push lock_address
        call network::unlock_protected_005f58a0
        push lock_address
        call network::lock_protected_005f5890
        add esp,8
    }
    xor_float(record,const_cast<std::uint32_t*>(second),field<void*>(record),field<void*>(record,8));
    __asm {
        push lock_address
        call network::unlock_protected_005f58a0
    }
    slot=field<std::uint32_t>(object,0x2b8);
    scale=field<std::uint32_t>(const_cast<void*>(track),4);
    record=reinterpret_cast<std::uint8_t*>(object)+0x184;
    lock_address=record+0xc;
    __asm {
        mov eax,second
        fld dword ptr [eax]
        push slot
        push scale
        mov eax,temporary
        fstp qword ptr [eax]
        push 0
        call session_normal_value_005a4670
        fabs
        mov eax,temporary
        fsubr qword ptr [eax]
        mov eax,third
        fstp dword ptr [eax]
        push lock_address
        call network::lock_protected_005f5890
        add esp,14h
    }
    write_locked(record,const_cast<std::uint32_t*>(second),const_cast<const std::uint32_t*>(third));
    __asm {
        push lock_address
        call network::unlock_protected_005f58a0
    }
    slot=field<std::uint32_t>(object,0x2b8);
    scale=field<std::uint32_t>(const_cast<void*>(track),0x10);
    mean=field<std::uint32_t>(const_cast<void*>(track),0xc);
    record=reinterpret_cast<std::uint8_t*>(object)+0x28c;
    lock_address=record+0xc;
    __asm {
        push slot
        push scale
        push mean
        call session_normal_value_005a4670
        fabs
        mov eax,third
        fstp dword ptr [eax]
        push lock_address
        call network::lock_protected_005f5890
        add esp,14h
    }
    write_locked(record,const_cast<std::uint32_t*>(second),const_cast<const std::uint32_t*>(third));
    record=reinterpret_cast<std::uint8_t*>(object)+0x260;
    auto* previous_lock=reinterpret_cast<std::uint8_t*>(object)+0x298;
    lock_address=record+0xc;
    __asm {
        push previous_lock
        call network::unlock_protected_005f58a0
        push lock_address
        call network::lock_protected_005f5890
        add esp,8
    }
    xor_float(record,const_cast<std::uint32_t*>(second),field<void*>(record),field<void*>(record,8));
    __asm {
        push lock_address
        call network::unlock_protected_005f58a0
        fld dword ptr [session_engine_track_value_00bdbcf8]
        mov eax,second
        fsub dword ptr [eax]
        add esp,4
        mov eax,third
        push eax
        fstp dword ptr [eax]
        mov ecx,object
        add ecx,1b0h
        call network::store_protected_float_0051c3f0
    }
    slot=field<std::uint32_t>(object,0x2b8);
    __asm {
        fstp st(0)
        push slot
        call random_uniform_005f56b0
        fmul qword ptr [session_engine_scale_006ee728]
        add esp,4
        mov eax,second
        push eax
        fstp dword ptr [eax]
        mov ecx,object
        add ecx,1dch
        call network::store_protected_float_0051c3f0
    }
    slot=field<std::uint32_t>(object,0x2b8);
    __asm {
        fstp st(0)
        push slot
        call random_uniform_005f56b0
        fmul qword ptr [session_engine_scale_006ef808]
        add esp,4
        mov eax,second
        push eax
        fstp dword ptr [eax]
        mov ecx,object
        add ecx,208h
        call network::store_protected_float_0051c3f0
    }
    slot=field<std::uint32_t>(object,0x2b8);
    using nr::physics::track_field_three_006ea62c;
    __asm {
        fstp st(0)
        push slot
        call random_uniform_005f56b0
        mov eax,track
        fld dword ptr [eax+0ch]
        fmul dword ptr [controller_step_constant_006ef640]
        add esp,4
        fadd dword ptr [track_field_three_006ea62c]
        mov eax,second
        push eax
        fmul st(0),st(1)
        fstp dword ptr [eax]
        fstp st(0)
        mov ecx,object
        add ecx,234h
        call network::store_protected_float_0051c3f0
    }
    std::uint16_t status;
    slot=field<std::uint32_t>(object,0x2b8);
    __asm {
        fstp st(0)
        push slot
        call random_uniform_005f56b0
        mov eax,track
        fld dword ptr [eax+18h]
        fcompp
        add esp,4
        fnstsw status
    }
    auto* integer=reinterpret_cast<SessionEngineInteger*>(reinterpret_cast<std::uint8_t*>(object)+0xb0);
    *second=(((status>>8)^(status>>10))&1u)?2u:0u;
    integer->store_005a5620(const_cast<const std::uint32_t*>(second));
    if (*reinterpret_cast<volatile std::uint8_t*>(first)) {
        slot=field<std::uint32_t>(object,0x2b8);
        __asm {
            push slot
            call random_uniform_005f56b0
            fcomp qword ptr [session_engine_probability_006f6f88]
            add esp,4
            fnstsw status
        }
        if (((status>>8)^(status>>10))&1u) {
            slot=field<std::uint32_t>(object,0x2b8);
            __asm {
                push slot
                call random_uniform_005f56b0
                mov eax,track
                fld dword ptr [eax+18h]
                fcompp
                add esp,4
                fnstsw status
            }
            *first=(((status>>8)^(status>>10))&1u)?2u:0u;
            integer->store_005a5620(const_cast<const std::uint32_t*>(first));
        }
    }
    lock_address=reinterpret_cast<std::uint8_t*>(integer)+0xc;
    network::lock_protected_005f5890(lock_address);
    session_xor_bytes_005a5820(integer,nullptr,const_cast<std::uint32_t*>(first),field<void*>(integer),field<void*>(integer,8),4);
    network::unlock_protected_005f58a0(lock_address);
    const auto index=*first;
    const auto* value=reinterpret_cast<const float*>(reinterpret_cast<std::uintptr_t>(session_engine_values_006f6f64)+index*4u);
    __asm {
        push value
        mov ecx,object
        add ecx,0dch
        call network::store_protected_float_0051c3f0
        fstp st(0)
    }
}
}

// Main 005A4100, 1390 bytes. Keep the original argument words and eight-byte scratch.
__declspec(naked) void __thiscall ServerSessionEngine::begin_session_005a4100(std::uint32_t,std::uint32_t,void*) {
    __asm {
        sub esp,8
        push ebx
        push ebp
        push esi
        push edi
        mov edx,esp
        call begin_session_body
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,8
        ret 0ch
    }
}
}
