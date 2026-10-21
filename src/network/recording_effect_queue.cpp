#include "recording_effect_queue.h"
#include "session_transition.h"
#include "menus/menu_voice_lifecycle.h"
#include "physics/pit_lane_query.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
namespace effect_detail {
volatile std::uint32_t& word(const void* p,std::uint32_t offset=0){return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(p)+offset);}
void* pointer(std::uint32_t p){return reinterpret_cast<void*>(p);}
void assign(void* node,void** holder) {
    auto old=word(node);
    if(old!=word(holder)){
        if(old!=0){
            const auto remaining=word(pointer(old),4)-1u;word(pointer(old),4)=remaining;
            if(remaining==0){
                using Destroy=void (__thiscall*)(void*,std::uint32_t);
                const auto target=word(pointer(word(pointer(old))));
                reinterpret_cast<Destroy>(target)(pointer(old),1);
            }
        }
        const auto next=word(holder);word(node)=next;
        if(next!=0)++word(pointer(next),4);
    }
}
void** create(void* node,void** holder) {
    void** result;
    // Seven words remain pending across the predicate and the two indexed queue reads.
    __asm {mov esi,node
        mov eax,dword ptr [scene_effect_read_00e7d0c4]
        push 1
        push 0
        push 0
        lea ecx,[eax+eax*2]
        push 1
        push 6
        push 03f800000h
        mov edx,dword ptr [scene_effect_queue_00e7b4e8+ecx*4]
        push 0
        mov [esi+5ch],edx
        mov eax,dword ptr [scene_effect_read_00e7d0c4]
        lea eax,[eax+eax*2]
        mov ecx,dword ptr [scene_effect_queue_00e7b4e8+eax*4+4]
        mov [esi+60h],ecx
        call nr::physics::check_default_model_00502460
        neg al
        sbb eax,eax
        lea edx,[esi+4]
        neg eax
        inc eax
        push eax
        mov eax,dword ptr [scene_effect_read_00e7d0c4]
        push edx
        lea eax,[eax+eax*2]
        mov ecx,dword ptr [scene_effect_queue_00e7b4e8+eax*4+8]
        push ecx
        mov ecx,holder
        call menus::create_menu_voice_holder_004ed0d0
        mov result,eax}
    return result;
}
}
// NR2003.exe 005AE6D0, 238 bytes. A failed pool allocation leaves the queue index unchanged.
void __cdecl spawn_scene_effect_005ae6d0() {
    using namespace effect_detail;
    if(word(scene_effect_write_00e7d0c0)==word(scene_effect_read_00e7d0c4))return;
    auto* node=allocate_scene_effect_005ae3d0(0x68);
    if(!node)return;
    clear_session_object_holder_004ed0c0(static_cast<void**>(node));
    void* holder;
    auto** returned=create(node,&holder);
    assign(node,returned);
    release_session_object_holder_004ed160(&holder);
    word(node,0x64)=word(scene_effect_active_00e7d0bc);
    const auto index=word(scene_effect_read_00e7d0c4);
    word(scene_effect_active_00e7d0bc)=reinterpret_cast<std::uintptr_t>(node);
    if(index==31)word(scene_effect_read_00e7d0c4)=0;
    else ++word(scene_effect_read_00e7d0c4);
}
// NR2003.exe 005AE660, 104 bytes. The exhausted-pool retry retains the native loop behavior.
void __cdecl update_scene_effects_005ae660() {
    using namespace effect_detail;
    while(word(scene_effect_write_00e7d0c0)!=word(scene_effect_read_00e7d0c4)){
        spawn_scene_effect_005ae6d0();
    }
    auto current=word(scene_effect_active_00e7d0bc);
    while(current!=0){
        auto* node=pointer(current);
        __asm {mov esi,node
            mov ecx,[esi+5ch]
            lea eax,[esi+4]
            push eax
            mov edx,[ecx]
            call dword ptr [edx+14h]
            mov ecx,[esi+60h]
            test ecx,ecx
            jz clear_position
            mov edx,[ecx]
            lea eax,[esi+10h]
            push eax
            call dword ptr [edx]
            jmp rotate_state
        clear_position:
            mov dword ptr [esi+18h],0
            mov dword ptr [esi+14h],0
            mov dword ptr [esi+10h],0
        rotate_state:
            mov ecx,esi
            call menus::rotate_voice_state_004ed230
            mov eax,[esi+64h]
            mov current,eax
        }
    }
}
// NR2003.exe 005AE5D0, 132 bytes. Capture the next node before any release callback.
void __cdecl flush_scene_effects_005ae5d0() {
    using namespace effect_detail;
    auto current=word(scene_effect_active_00e7d0bc);
    while(current!=0){
        auto* node=pointer(current);const auto next=word(node,0x64);
        void* holder;
        auto** empty=reinterpret_cast<void**>(clear_session_object_holder_004ed0c0(&holder));
        assign(node,empty);
        release_session_object_holder_004ed160(&holder);
        release_session_object_holder_004ed160(static_cast<void**>(node));
        recycle_scene_effect_005ae3f0(node,0x68);current=next;
    }
    word(scene_effect_active_00e7d0bc)=0;
    word(scene_effect_write_00e7d0c0)=0;
    word(scene_effect_read_00e7d0c4)=0;
}
}
namespace nr2003::menus {
// NR2003.exe 004ED230, 26 bytes. The two byte stores remain ordered when the fields alias.
void __fastcall rotate_voice_state_004ed230(void** holder) {
    const auto voice=*static_cast<void* volatile*>(holder);
    if(voice){
        auto* state=static_cast<volatile std::uint8_t*>(voice)+0x155;
        const auto old=state[0];state[0]=0;state[1]=old;
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
