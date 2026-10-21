#include "recording_ambient.h"
#include "session_transition.h"
#include "session_protected_double.h"
#include "recording_result_state.h"
#include "record_controller_finish.h"
#include "menus/menu_voice_lifecycle.h"
#include "menus/audio_tick.h"
#include "menus/sound_resource_startup.h"
#include "menus/sound_bank_pcm.h"
#include "physics/track_coordinates.h"
#include "core/task_clock_math.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
namespace ambient_detail {
volatile std::uint32_t& word(const void* p,std::uint32_t offset=0){return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(p)+offset);}
volatile std::uint8_t& byte(const void* p,std::uint32_t offset=0){return *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(p)+offset);}
void* pointer(std::uint32_t p){return reinterpret_cast<void*>(p);}
std::int32_t count(){return static_cast<std::int32_t>(word(ambient_voice_state_00d8c308));}
void** slot(std::uint32_t i){return reinterpret_cast<void**>(reinterpret_cast<std::uintptr_t>(ambient_voice_slots_00d8ac78)+i*0x60u+0x5cu);}
std::uint16_t compare(const void* left,const void* right,bool wide) {
    std::uint16_t status;
    __asm {mov ecx,left
        fld dword ptr [ecx]
        mov ecx,right
        cmp wide,0
        jne wide_operand
        fcomp dword ptr [ecx]
        jmp status_word
    wide_operand:
        fcomp qword ptr [ecx]
    status_word:
        fnstsw ax
        mov status,ax}
    return status;
}
bool less(std::uint16_t status){return (status&0x0500u)==0x0100u;}
bool greater(std::uint16_t status){return (status&0x4100u)==0;}
void assign(void** output,void** holder,bool retain_helper) {
    const auto old=word(output);
    if(old!=word(holder)){
        if(old!=0){
            const auto remaining=word(pointer(old),4)-1u;word(pointer(old),4)=remaining;
            if(remaining==0){using Destroy=void (__thiscall*)(void*,std::uint32_t);reinterpret_cast<Destroy>(word(pointer(word(pointer(old)))))(pointer(old),1);}
        }
        const auto next=word(holder);word(output)=next;
        if(retain_helper)menus::retain_audio_voice_reference_00483be0(output);
        else if(next!=0)++word(pointer(next),4);
    }
}
void clear(void** output,void** temporary,bool retain_helper) {
    auto** returned=reinterpret_cast<void**>(clear_session_object_holder_004ed0c0(temporary));
    assign(output,returned,retain_helper);
    release_session_object_holder_004ed160(temporary);
}
void** create(void** output,void** temporary,std::uint32_t group) {
    void** result;
    // This resource is the existing sound-owner entry at native address 00D8C380.
    __asm {mov esi,output
        mov eax,dword ptr [menus::sound_resources_00d8c358+28h]
        push 0
        push 0
        push 0
        push 1
        push 6
        push 0
        push 0
        lea edx,[esi-58h]
        push group
        push edx
        push eax
        mov ecx,temporary
        call menus::create_menu_voice_holder_004ed0d0
        mov result,eax}
    return result;
}
void create_all(std::uint32_t group,bool retain_helper,void** temporary) {
    std::int32_t made=0;
    if(count()>0){
        do {
            auto** output=slot(made);auto** returned=create(output,temporary,group);
            assign(output,returned,retain_helper);
            release_session_object_holder_004ed160(temporary);
            if(word(output)==0){
                byte(ambient_voice_state_00d8c308,0x15)=0;
                for(std::int32_t i=0;i<made;++i)clear(slot(i),temporary,false);
                return;
            }
            ++made;
        }while(made<count());
    }
}
void clear_all(void** temporary,bool retain_helper) {
    std::int32_t i=0;
    if(count()>0)do{clear(slot(i),temporary,retain_helper);++i;}while(i<count());
}
}
// NR2003.exe 00593470, 94 bytes. Re-read the count after every complete reference release.
void __cdecl clear_ambient_voices_00593470(){void* temporary;ambient_detail::clear_all(&temporary,false);}
// NR2003.exe 00593650, 822 bytes. Roll back only the successfully created prefix after a failed slot.
void __cdecl prepare_ambient_voices_00593650(std::uint32_t force) {
    using namespace ambient_detail;void* temporary;
    if(static_cast<std::uint8_t>(force)==0){
        byte(ambient_voice_state_00d8c308,0x1c)=1;
        if(selected_session_kind_00567280()==static_cast<std::int32_t>(word(ambient_voice_state_00d8c308,4)))return;
        word(ambient_voice_state_00d8c308,4)=selected_session_kind_00567280();
        word(ambient_voice_state_00d8c308,0x18)=0;word(ambient_voice_state_00d8c308,8)=0;
        if(selected_session_kind_00567280()==7){
            word(ambient_voice_state_00d8c308,12)=0x3ecccccd;
            byte(ambient_voice_state_00d8c308,0x15)=1;
            create_all(1,true,&temporary);
        }else {
            byte(ambient_voice_state_00d8c308,0x15)=0;
            word(ambient_voice_state_00d8c308,12)=0;
            clear_all(&temporary,true);
        }
        return;
    }
    // The first x87 comparison precedes both native state stores.
    const auto current=compare(ambient_voice_state_00d8c308+8,menus::sound_bank_mix_threshold_006ef6d8,true);
    byte(ambient_voice_state_00d8c308,0x1c)=0;word(ambient_voice_state_00d8c308,4)=0;
    if(less(current) || byte(ambient_voice_state_00d8c308,0x15)==0){
        if(greater(compare(ambient_voice_state_00d8c308+12,menus::sound_bank_mix_threshold_006ef6d8,true))){
            word(ambient_voice_state_00d8c308,8)=word(ambient_voice_state_00d8c308,12);
            byte(ambient_voice_state_00d8c308,0x15)=1;
            create_all(2,false,&temporary);return;
        }
    }
    if(greater(compare(ambient_voice_state_00d8c308+8,menus::sound_bank_mix_threshold_006ef6d8,true)) &&
       less(compare(ambient_voice_state_00d8c308+12,menus::sound_bank_mix_threshold_006ef6d8,true))){
        byte(ambient_voice_state_00d8c308,0x15)=0;clear_all(&temporary,false);
    }
}
// NR2003.exe 00593990, 101 bytes. Each scaled gain rounds only in its outgoing binary32 word.
void __cdecl apply_ambient_gain_00593990(std::uint32_t,std::uint32_t) {
    using namespace ambient_detail;
    auto* arguments=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto fixed=static_cast<std::uint8_t>(arguments[1]);
    std::int32_t i=0;
    if(count()>0)do{
        auto** output=slot(i);
        if(fixed==0){
            __asm {fld dword ptr [ambient_voice_fade_00750988]
                mov eax,arguments
                fmul dword ptr [eax]
                push ecx
                mov ecx,output
                fstp dword ptr [esp]
                call menus::set_voice_holder_gain_004ed190}
        }else {
            __asm {mov eax,dword ptr [ambient_voice_state_00d8c308+0ch]
                mov ecx,output
                push eax
                call menus::set_voice_holder_gain_004ed190}
        }
        ++i;
    }while(i<count());
}
// NR2003.exe 00593A00, 25 bytes. No binary32 or binary64 return temporary is permitted.
__declspec(naked) void __cdecl ambient_gain_00593a00(){__asm {
    fld dword ptr [nr::physics::track_one_006e97d8]
    fsub dword ptr [ambient_voice_state_00d8c308+0ch]
    fmul dword ptr [ambient_voice_state_00d8c308+10h]
    fadd dword ptr [ambient_voice_state_00d8c308+0ch]
    ret
}}
namespace ambient_detail {
void __fastcall publish(volatile std::uint32_t* argument) {
    void* output;const std::uint32_t scale=0x437f0000u;
    __asm {push 12h
        call begin_controller_event_00501870
        push 1
        call reserve_controller_event_00501a20
        mov output,eax
        add esp,8}
    if(output){
        __asm {mov ecx,argument
            fld dword ptr [ecx]
            fmul dword ptr scale
            call core::ftol_006c5018
            mov ecx,output
            mov [ecx],al}
    }
}
bool __fastcall update(volatile std::uint32_t* argument) {
    auto tick=(word(ambient_voice_state_00d8c308,0x18)+1u)&0x80000003u;
    if(static_cast<std::int32_t>(tick)<0)tick=((tick-1u)|0xfffffffcu)+1u;
    word(ambient_voice_state_00d8c308,0x18)=tick;
    if(static_cast<std::uint8_t>(argument[0])!=0){
        __asm {push 1
            call prepare_ambient_voices_00593650
            push 1
            push 0
            call apply_ambient_gain_00593990
            add esp,0ch}
        return false;
    }
    bool fade=byte(ambient_voice_state_00d8c308,0x1d)!=0;
    if(!fade){
        auto* client=client_race_interface_00538b30();
        if((byte(client,0x2c)&4u)!=0){byte(ambient_voice_state_00d8c308,0x1d)=1;word(ambient_voice_fade_00750988)=0x3f800000;}
        else fade=byte(ambient_voice_state_00d8c308,0x1d)!=0;
    }
    if(fade){
        if(!greater(compare(ambient_voice_fade_00750988,&nr::physics::track_zero_006ea454,false)))return false;
        const std::uint32_t step=0x3ca3d70au;std::uint16_t status;
        __asm {fld dword ptr [ambient_voice_fade_00750988]
            fsub dword ptr step
            fst dword ptr [ambient_voice_fade_00750988]
            fcomp dword ptr [nr::physics::track_zero_006ea454]
            fnstsw ax
            mov status,ax}
        if(less(status)){clear_ambient_voices_00593470();argument[0]=0;return true;}
    }
    prepare_ambient_voices_00593650(0);argument[0]=0;
    if(selected_session_kind_00567280()==7){
        __asm {call ambient_gain_00593a00
            mov eax,argument
            fstp dword ptr [eax]
            mov ecx,[eax]
            push 0
            push ecx
            call apply_ambient_gain_00593990
            add esp,8}
    }
    const auto status=compare(const_cast<const std::uint32_t*>(argument),ambient_voice_state_00d8c308+8,false)&0x4400u;
    if(status!=0 && status!=0x4400u)return false;
    const auto counter=word(ambient_voice_state_00d8c308,0x18);
    const auto value=argument[0];word(ambient_voice_state_00d8c308,8)=value;
    if(counter==1)return true;
    return less(compare(const_cast<const std::uint32_t*>(argument),menus::sound_bank_mix_threshold_006ef6d8,true));
}
}
// NR2003.exe 00593A20, 47 bytes. The final tail call retains the caller's original float word.
__declspec(naked) void __cdecl publish_ambient_gain_00593a20(std::uint32_t){__asm {
    lea ecx,[esp+4]
    call ambient_detail::publish
    jmp commit_controller_event_00501a40
}}
// NR2003.exe 00593510, 310 bytes. Its public mode word becomes the shared float work word.
__declspec(naked) void __cdecl update_ambient_voices_00593510(std::uint32_t){__asm {
    lea ecx,[esp+4]
    call ambient_detail::update
    test al,al
    jz finished
    jmp publish_ambient_gain_00593a20
finished:
    ret
}}
}
namespace nr2003::menus {
// NR2003.exe 004ED190, 22 bytes. The non-null tail shares the actual original gain word.
__declspec(naked) void __fastcall set_voice_holder_gain_004ed190(void**,void*,std::uint32_t){__asm {
    mov ecx,[ecx]
    test ecx,ecx
    jz empty_holder
    mov eax,[esp+4]
    mov [esp+4],eax
    jmp set_menu_voice_gain_004f0790
empty_holder:
    ret 4
}}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
