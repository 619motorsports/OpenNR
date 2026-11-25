#include "recording_effect_queue.h"
#include "session_transition.h"
#include "menus/menu_voice_lifecycle.h"
#include "physics/pit_lane_query.h"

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
    auto* const row = scene_effect_queue_00e7b4e8 + word(scene_effect_read_00e7d0c4) * 12u;
    word(node, 0x5c) = word(row);
    auto* const velocityRow = scene_effect_queue_00e7b4e8 + word(scene_effect_read_00e7d0c4) * 12u;
    word(node, 0x60) = word(velocityRow, 4);
    const auto localOnly = !static_cast<std::uint8_t>(nr::physics::check_default_model_00502460());
    const auto source = word(scene_effect_queue_00e7b4e8 + word(scene_effect_read_00e7d0c4) * 12u, 8);
    return menus::create_menu_voice_holder_004ed0d0(holder, nullptr, source,
        reinterpret_cast<std::uintptr_t>(node) + 4u, localOnly, 0, 0x3f800000, 6, 1, 0, 0, 1);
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
    for (;;) {
        const auto tail = word(scene_effect_write_00e7d0c0);
        if (tail == word(scene_effect_read_00e7d0c4)) break;
        spawn_scene_effect_005ae6d0();
    }
    effect_queue_detail::refresh_active_effects(word(scene_effect_active_00e7d0bc));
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
    network::effect_queue_detail::rotate_voice(reinterpret_cast<std::uintptr_t>(holder));
}
}
