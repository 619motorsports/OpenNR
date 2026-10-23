#include "main_model_draw_dependencies.h"
#include "core/game_server_session_transition.h"
#include "menus/audio_backend_dispatch.h"
#include "menus/startup_audio.h"
#include "physics/pit_lane_query.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::graphics {
namespace {
using U=std::uint32_t;
static volatile U& word(U p) {return *reinterpret_cast<volatile U*>(p);}
}
// Main 00502480, 27 bytes. The native caller consumes the low byte of the first result.
U __cdecl model_draw_suppressed_00502480() {
    if(static_cast<std::uint8_t>(nr::physics::check_default_model_00502460())==0) return 0;
    return *reinterpret_cast<volatile std::uint8_t*>(model_draw_suppression_00b8e5b3)!=0;
}
// Main 0051C2D0, 6 bytes. This is a view; its complete storage extent is not established.
void* __cdecl model_draw_state_0051c2d0() {return model_draw_state_00bcf760;}
// Main 00548A00, 115 bytes. Invalid selectors clear AL and retain the pointer's upper bits.
U __cdecl model_draw_feature_00548a00(U volatile index) {
    const U model=nr2003::core::selected_server_model_0055ab00();
    const U object=reinterpret_cast<U>(nr2003::core::server_model_interface_00562f70(model));
    U packet;
    __asm {mov eax,object
        mov edx,[eax]
        mov ecx,eax
        call dword ptr [edx+4]
        mov packet,eax}
    const U selector=index;
    if(selector>8||selector==1) return packet&0xFFFFFF00u;
    const U shift=selector?selector-1:0;
    return (*reinterpret_cast<volatile std::uint8_t*>(packet+14)&(1u<<shift))!=0;
}
// Main 005568B0, 34 bytes. Read the selector after the listener-mode call.
void* __cdecl model_listener_source_005568b0(U volatile index) {
    const std::int32_t mode=model_listener_mode_00557260();
    const U table=reinterpret_cast<U>(mode==2?model_listener_sources_0074cff0:model_listener_sources_0074cd58);
    return reinterpret_cast<void*>(word(table+index*4));
}
// Main 00556E20, 12 bytes.
void* __cdecl model_sample_resource_00556e20(U index) {
    return reinterpret_cast<void*>(word(reinterpret_cast<U>(nr2003::menus::sound_bank_resources_00c0150c)+index*4));
}
// Main 005632C0, 22 bytes. Negative selectors use kind six.
U __cdecl model_voice_kind_005632c0(void*,std::int32_t index) {
    return index<0?6:word(reinterpret_cast<U>(model_voice_kinds_006f5da4)+static_cast<U>(index)*4);
}
// Main 0056BA70, 23 bytes.
U __cdecl model_camera_kind_0056ba70(std::int32_t value) {return value>=1&&value<=3;}
// Main 0056BA90, 5 bytes.
__declspec(naked) U __cdecl model_camera_kind_thunk_0056ba90(std::int32_t) {__asm jmp model_camera_kind_0056ba70}
// Main 00557260, 5 bytes. Use the existing listener-mode provider.
__declspec(naked) std::int32_t __cdecl model_listener_mode_00557260() {__asm jmp nr2003::menus::current_listener_mode_004efd80}
}
#pragma optimize("", on)
