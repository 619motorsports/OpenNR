#include "main_model_draw_dependencies.h"
#include "main_model_render_update.h"
#include "main_model_render_attenuation.h"
#include "main_model_render_preparation.h"
#include "core/game_server_session_step.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_model_prepare.h"
#include "core/game_server_phase_service.h"
#include "core/game_server_track_updates.h"
#include "core/platform_input.h"
#include "core/task_clock_math.h"
#include "core/random.h"
#include "menus/audio_root_registry.h"
#include "menus/environment_volume.h"
#include "menus/menu_voice_lifecycle.h"
#include "menus/sound_bank_pcm.h"
#include "menus/sound_resource_startup.h"
#include "network/recording_ambient.h"
#include "network/recording_playback.h"
#include "network/session_transition.h"
#include "physics/track_coordinates.h"
#include "physics/track_links.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::graphics {
extern std::uint8_t model_draw_voice_gain_0074e90c[];
extern std::uint8_t model_draw_trigger_0074e910[];
extern std::uint8_t model_draw_replacement_scale_0074e914[];
extern std::uint8_t model_draw_remote_trigger_0074e918[];
extern std::uint8_t model_draw_start_minimum_0074e91c[];
extern std::uint8_t model_draw_start_maximum_0074e920[];
extern std::uint8_t model_draw_attenuation_enabled_0074e924[];
extern std::uint8_t model_draw_kind_modes_0074ca88[];
extern std::uint8_t model_draw_kind_spatial_0074cb2c[];
extern std::uint8_t model_draw_listener_vector_0074cb58[];
extern const std::uint8_t model_draw_pitch_scale_006f5e30[];
extern const std::uint8_t model_draw_trigger_scale_006f5e34[];
}
namespace nr2003::network {
namespace draw_detail {
using U=std::uint32_t;
using namespace nr2003::graphics;
using namespace nr2003::menus;
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_link_constant_006ea508;
using nr2003::core::input_span_threshold_006e9824;
using nr2003::core::server_phase_margin_006f3fe8;
using nr2003::core::track_lower_limit_006e981c;
using nr2003::core::model_sample_lower_006f3e24;
static volatile U& word(U p) {return *reinterpret_cast<volatile U*>(p);}
static volatile std::uint8_t& byte(U p) {return *reinterpret_cast<volatile std::uint8_t*>(p);}
template<class T> static U address(T* p) {return reinterpret_cast<U>(p);}
static bool greater(std::uint16_t s) {return (s&0x4100u)==0;}
static bool less(std::uint16_t s) {return (s&0x0500u)==0x0100u;}
static bool equal(std::uint16_t s) {return (s&0x4400u)==0x4000u||(s&0x4400u)==0x0400u;}
static std::uint16_t compare(U left,U right,bool wide=false) {
    std::uint16_t status;
    if(wide) __asm {mov eax,left
        mov edx,right
        fld dword ptr [eax]
        fcomp qword ptr [edx]
        fnstsw ax
        mov status,ax}
    else __asm {mov eax,left
        mov edx,right
        fld dword ptr [eax]
        fcomp dword ptr [edx]
        fnstsw ax
        mov status,ax}
    return status;
}
static void float_copy(U destination,U source) {
    __asm {mov eax,source
        mov edx,destination
        fld dword ptr [eax]
        fstp dword ptr [edx]}
}
static U resource(U holder) {const U value=word(holder);return value?word(value+8):0;}
static void release_inline(U object) {
    if(object) {
        const U count=word(object+4)-1;word(object+4)=count;
        if(!count) __asm {mov ecx,object
            mov eax,[ecx]
            push 1
            call dword ptr [eax]}
    }
}
static void replace(U destination,U holder,bool reference_service) {
    const U old=word(destination);
    if(old!=word(holder)) {
        if(reference_service) {if(old) release_audio_reference_004c0e30(reinterpret_cast<void*>(old));}
        else release_inline(old);
        const U next=word(holder);word(destination)=next;
        if(next) ++word(next+4);
    }
}
static void clear(U destination,U scratch,bool reference_service=false) {
    const U holder=clear_session_object_holder_004ed0c0(reinterpret_cast<void**>(scratch));
    replace(destination,holder,reference_service);
    release_session_object_holder_004ed160(reinterpret_cast<void**>(scratch));
}
static U create(U scratch,U key,U position,U attribute,U kind,U gain,U mode,U a,U callback=0,U context=0,U final=0) {
    return reinterpret_cast<U>(create_menu_voice_holder_004ed0d0(reinterpret_cast<void**>(scratch),nullptr,
        key,position,attribute,kind,gain,mode,a,callback,context,final));
}
static void spatial(U voice,U first,U second,U flags=0) {
    set_model_voice_spatial_004f0920(reinterpret_cast<void*>(voice),nullptr,reinterpret_cast<void*>(first),reinterpret_cast<void*>(second),flags);
}
static void gain(U holder,U value) {set_voice_holder_gain_004ed190(reinterpret_cast<void**>(holder),nullptr,value);}
static void pitch(U holder,U value) {set_model_voice_holder_pitch_004ed1d0(reinterpret_cast<void**>(holder),nullptr,value);}
static bool query(U model,U q) {
    const U flags=word(q+15),index=word(model+0x572),count=model+0x11B6,output=q+0x3C;
    word(q-20)=flags;word(q-24)=4;word(q-28)=count;word(q-32)=output;word(q-36)=index;
    word(count)=0;
    const U result=query_model_sound_banks_in_frame(reinterpret_cast<volatile U*>(q-36),reinterpret_cast<volatile U*>(q-48));
    return static_cast<std::uint8_t>(result)!=0;
}
static void populate_banks(U model,U q) {
    U slot=model+0x11A6,index=0;
    if(static_cast<std::int32_t>(word(model+0x11B6))>0) do {
        const U attribute=word(model+0x1182),position=word(model+0x5AE),key=word(q+0x3C+index*4);
        const U holder=create(q+8,key,position,attribute,0,0,1,1);
        replace(slot,holder,true);
        release_session_object_holder_004ed160(reinterpret_cast<void**>(q+8));
        word(q+0x28+index*4)=resource(slot);
        const U limit=word(model+0x11B6);++index;slot+=4;
        if(static_cast<std::int32_t>(index)>=static_cast<std::int32_t>(limit)) break;
    } while(true);
}
static void collect_banks(U model,U q,U count) {
    U slot=model+0x11A6,index=0;
    while(static_cast<std::int32_t>(index)<static_cast<std::int32_t>(count)) {
        word(q+0x28+index*4)=resource(slot);++index;slot+=4;
    }
}
static void banks(U model,U q) {
    if(!word(model+0x11A6)) {
        if(query(model,q)&&static_cast<std::int32_t>(word(model+0x11B6))>0) {
            populate_banks(model,q);
            const U count=word(model+0x11B6),list=q+0x28;
            __asm {push -1
                push count
                push list
                call select_model_sound_banks_004eaa60}
            const std::uint8_t current=byte(q+15);
            __asm add esp,12
            byte(model+0x11BA)=current;
        }
        return;
    }
    const std::uint8_t previous=byte(model+0x11BA),current=byte(q+15);
    if(previous==current) collect_banks(model,q,word(model+0x11B6));
    else {
        const U count=word(model+0x11B6),list=q+0x28,saved=q+0x8C;
        collect_banks(model,q,count);
        U limit;
        __asm {push count
            push list
            push saved
            call snapshot_model_bank_group_004f03f0
            mov eax,model
            mov eax,[eax+11B6h]
            mov limit,eax
            add esp,12}
        word(q+8)=0;
        if(static_cast<std::int32_t>(limit)>0) {
            U slot=model+0x11A6;
            do {
                clear(slot,q+4,true);
                const U index=word(q+8)+1,fresh_limit=word(model+0x11B6);
                slot+=4;word(q+8)=index;
                if(static_cast<std::int32_t>(index)>=static_cast<std::int32_t>(fresh_limit)) break;
            } while(true);
        }
        if(query(model,q)&&static_cast<std::int32_t>(word(model+0x11B6))>0) {
            populate_banks(model,q);
            const U next_count=word(model+0x11B6);
            __asm {push -1
                push next_count
                push list
                call select_model_sound_banks_004eaa60
                mov eax,model
                push dword ptr [eax+11B6h]
                push list
                push saved
                call restore_model_bank_group_004f0410
                add esp,24}
        } else word(model+0x11B6)=0;
    }
    byte(model+0x11BA)=byte(q+15);
}
static void bank_properties(U model,U q) {
    word(q+4)=byte(q+13)?0x44480000u:0xC0000000u;
    if(byte(address(model_draw_attenuation_enabled_0074e924))) {
        const U position=word(model+0x5AE);
        __asm {push offset model_track_attenuation_callback_00564ad0
            push position
            call sample_model_track_attenuation_0051658a
            add esp,8}
    } else __asm fld dword ptr [track_zero_006ea454]
    __asm fsubr dword ptr [track_one_006e97d8]
    const U initial_count=word(model+0x11B6);
    __asm {fld st(0)
        fld st(0)
        fmul st(0),st(1)
        fmul st(0),st(2)
        fsubr dword ptr [track_one_006e97d8]
        mov eax,q
        fstp dword ptr [eax+1Ch]
        fstp st(0)
        fstp st(0)}
    U index=0,slot=model+0x11A6;
    if(static_cast<std::int32_t>(initial_count)<=0) return;
    do {
        U bank=word(q+0x28+index*4);
        if(bank) {
            byte(bank+0x7C2)=byte(q+3)&&byte(q+15);
            const U selected=word(model+0x14FC)&7,maximum=word(q+4),mode=word(q+0x14);
            U scalar,second;
            __asm {push maximum
                mov eax,model
                mov ecx,[eax+1510h]
                mov second,ecx
                mov edx,selected
                push mode
                fld dword ptr [eax+edx*4+454h]
                fmul dword ptr [eax+474h]
                push mode
                mov ecx,[eax+1508h]
                fstp dword ptr [esp]
                push second
                push ecx
                mov eax,q
                mov edx,index
                mov ecx,[eax+edx*4+28h]
                call update_model_sound_bank_004eac30}
            U voice=word(slot);
            if(voice) word(voice+0x24)=byte(q+13)?1:2;
            const U next_second=word(model+0x1510),next_first=word(model+0x1508),next_bank=word(q+0x28+index*4);
            word(q-20)=next_second;word(q-24)=next_first;word(q-28)=next_bank;
            const U mixer_homes=q-28,mixer_packet=q-56;
            __asm {push mixer_packet
                push mixer_homes
                call mix_model_sound_curves_in_frame
                add esp,8
                mov edx,model
                mov edx,[edx+596h]
                mov eax,q
                fstp dword ptr [eax+8]
                mov scalar,edx}
            if(!scalar) __asm {mov eax,q
                fld dword ptr [eax+8]
                fmul dword ptr [track_link_constant_006ea508]
                fstp dword ptr [eax+8]}
            if(byte(q+15)) {
                voice=word(slot);
                if(voice) float_copy(voice+0x34,address(model_draw_voice_gain_0074e90c));
                const std::uint8_t camera=byte(q+3);
                voice=word(slot);
                bool applied=false;
                if(camera) {if(voice) {spatial(voice,0,0,1);applied=true;}}
                else if(byte(q+14)) {if(voice) {spatial(voice,address(model_draw_listener_vector_0074cb58),0);applied=true;}}
                else if(voice) {spatial(voice,0,0);applied=true;}
                if(applied) {
                    voice=word(slot);
                    if(voice) set_model_voice_blend_004f0aa0(reinterpret_cast<void*>(voice),nullptr,word(q+0x1C));
                }
            } else {
                voice=word(slot);
                if(voice) {spatial(voice,0,0);voice=word(slot);if(voice) word(voice+0x34)=0;}
            }
            bank=word(q+0x28+index*4);
            __asm {mov ecx,bank
                mov edx,[ecx]
                call dword ptr [edx+2Ch]
                push ecx
                mov ecx,slot
                fstp dword ptr [esp]
                call set_model_voice_holder_pitch_004ed1d0}
            gain(slot,word(q+8));
        }
        const U limit=word(model+0x11B6);++index;slot+=4;
        if(static_cast<std::int32_t>(index)>=static_cast<std::int32_t>(limit)) break;
    } while(true);
}

// Remaining draw phases use the same native packet; no phase allocates replacement public storage.
static void transient_voices(U model,U q);
static bool spatial_voices(U model,U q);
static void triggered_voice(U model,U q);
static void effect_voices(U model,U q,volatile U* homes);

static void transient_voices(U model,U q) {
    U slot=model+0x11BB;
    word(q+8)=4;
    do {
        const std::uint16_t threshold=compare(slot+0x10,address(&server_phase_margin_006f3fe8));
        byte(q+0x13)=0;
        const U voice=word(slot);
        if(greater(threshold)) {
            bool needs_voice=voice==0;
            if(voice) {
                const U candidate=word(slot+0x50),previous=word(slot+0x40);
                needs_voice=candidate!=previous;
            }
            if(needs_voice) {
                const U sample=address(model_sample_resource_00556e20(word(slot+0x50)));
                if(sample) {
                    const U attribute=word(model+0x1182),old=word(slot),position=word(model+0x5AE);
                    const bool was_empty=old==0;
                    const U holder=create(q+0x1C,sample,position,attribute,0,0,4,1);
                    replace(slot,holder,false);
                    release_session_object_holder_004ed160(reinterpret_cast<void**>(q+0x1C));
                    const U fresh=word(slot);
                    byte(q+0x13)=1;
                    const U bank=fresh?word(fresh+8):0,list=q+0x20;
                    __asm {push 0
                        push 1
                        push list
                        mov eax,list
                        mov edx,bank
                        mov [eax],edx
                        call select_model_sound_banks_004eaa60
                        add esp,12}
                    if(was_empty) word(slot+0x60)=0;
                }
            }
            const U intensity=word(slot+0x10);
            word(slot+0x70)=0x3E800000u;word(slot+0x80)=intensity;
            word(slot+0x40)=word(slot+0x50);
        } else {
            if(voice) {
                const U old=word(slot+0x80);
                word(slot+0x70)=0xBE800000u;word(slot+0x10)=old;
            }
            if(less(compare(slot+0x60,address(sound_bank_mix_threshold_006ef6d8),true))) {
                clear(slot,q+0x18);
                word(slot+0x40)=word(slot+0x50);
            }
        }
        const U bank=resource(slot);word(q+0x20)=bank;
        if(bank) {
            byte(bank+0x7C2)=byte(q+3);
            const U first=word(slot+0x30);
            update_model_sound_bank_004eac30(reinterpret_cast<SoundBankResource*>(word(q+0x20)),nullptr,first,
                0x3F800000u,0x3F800000u,0,0xBF800000u);
            pitch(slot,word(slot+0x20));
            __asm {mov eax,slot
                fld dword ptr [eax+60h]
                fmul dword ptr [eax+10h]
                push ecx
                mov ecx,slot
                fstp dword ptr [esp]
                call set_voice_holder_gain_004ed190}
            const std::uint8_t created=byte(q+0x13);
            word(slot+0x10)=0;
            if(created) {
                std::uint16_t status;
                __asm {push 0
                    call nr2003::core::random_uniform_005f56b0
                    mov eax,q
                    fst dword ptr [eax+4]
                    fcomp dword ptr [track_zero_006ea454]
                    add esp,4
                    fnstsw ax
                    mov status,ax}
                if(less(status)) __asm {mov eax,q
                    fld dword ptr [eax+4]
                    fchs
                    fstp dword ptr [eax+4]}
                const U current_bank=word(q+0x20),position=word(q+4);
                __asm {mov ecx,current_bank
                    push position
                    mov edx,[ecx]
                    call dword ptr [edx+18h]}
            }
        }
        __asm {mov eax,slot
            mov edx,q
            fld dword ptr [eax+70h]
            fadd dword ptr [eax+60h]
            fst dword ptr [edx+14h]
            fstp dword ptr [eax+60h]}
        if(greater(compare(q+0x14,address(&track_one_006e97d8)))) word(slot+0x60)=0x3F800000u;
        else if(less(compare(q+0x14,address(&track_zero_006ea454)))) word(slot+0x60)=0;
        const U remaining=word(q+8)-1;slot+=4;word(q+8)=remaining;
        if(!remaining) break;
    } while(true);
}
static bool spatial_voices(U model,U q) {
    U slot=model+0x11BB;
    const bool current=byte(q+15)!=0;
    if(current) {
        for(U i=0;i<4;++i,slot+=4) {
            model_render_wheel_point_00563460(reinterpret_cast<void*>(model),reinterpret_cast<void*>(q+0x3C),i);
            U voice=word(slot);
            if(voice) {
                const U position=word(model+0x5AE);
                spatial(voice,q+0x3C,position);
                voice=word(slot);
                if(voice) float_copy(voice+0x34,address(model_draw_voice_gain_0074e90c));
            }
        }
    } else {
        for(U remaining=4;remaining;--remaining,slot+=4) {
            U voice=word(slot);
            if(voice) {spatial(voice,0,0);voice=word(slot);if(voice) word(voice+0x34)=0;}
        }
    }
    return current;
}
static void triggered_voice(U model,U q) {
    if(!greater(compare(model+0x15B0,address(model_draw_trigger_0074e910)))) return;
    std::uint16_t status;
    __asm {mov eax,model
        mov edx,q
        fld dword ptr [eax+15B0h]
        fmul dword ptr [model_draw_trigger_scale_006f5e34]
        fst dword ptr [edx+4]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        mov status,ax}
    if(greater(status)) word(q+4)=0x3F800000u;
    else if(less(compare(q+4,address(&track_zero_006ea454)))) word(q+4)=0;
    const U slot=model+0x13AF;
    if(word(slot)) {
        __asm {mov ecx,slot
            call environment_volume_004ed1b0
            fmul dword ptr [model_draw_replacement_scale_0074e914]
            mov edx,q
            fcomp dword ptr [edx+4]
            fnstsw ax
            mov status,ax}
        if(less(status)) clear(slot,q+0x18);
        if(word(slot)) return;
    }
    __asm {fld dword ptr [model_draw_start_minimum_0074e91c]
        fcomp dword ptr [model_draw_start_maximum_0074e920]
        fnstsw ax
        mov status,ax}
    word(q+0x14)=0x3F000000u;
    if(less(status)&&less(compare(address(model_draw_trigger_0074e910),address(&track_one_006e97d8)))) {
        __asm {mov eax,q
            fld dword ptr [eax+4]
            fsub dword ptr [model_draw_trigger_0074e910]
            fld dword ptr [track_one_006e97d8]
            fsub dword ptr [model_draw_trigger_0074e910]
            fdivp st(1),st(0)
            fld dword ptr [model_draw_start_maximum_0074e920]
            fsub dword ptr [model_draw_start_minimum_0074e91c]
            fmulp st(1),st(0)
            fadd dword ptr [model_draw_start_minimum_0074e91c]
            fstp dword ptr [eax+14h]}
    }
    __asm {push 0
        call nr2003::core::random_uniform_005f56b0
        fcom dword ptr [track_zero_006ea454]
        add esp,4
        fnstsw ax
        mov status,ax}
    if(less(status)) __asm fchs
    const std::uint8_t camera=byte(q+3);
    __asm fmul dword ptr [model_sample_lower_006f3e24]
    U integer;
    __asm {call nr2003::core::ftol_006c5018
        mov integer,eax}
    U kind=(camera?0x20u:0x24u)-integer;
    if(static_cast<std::int32_t>(kind)>=static_cast<std::int32_t>(camera?0x23u:0x27u)) kind=camera?0x23u:0x27u;
    const std::uint8_t selected=byte(q+13);
    const U attribute=word(model+0x1182),position=word(model+0x5AE),mode=selected?1:2,start=word(q+0x14);
    const U key=word(address(sound_resources_00d8c358)+kind*4);
    const U holder=create(q+0x18,key,position,attribute,0,start,mode,1,address(&complete_model_voice_00564a80),model,0);
    replace(slot,holder,false);
    release_session_object_holder_004ed160(reinterpret_cast<void**>(q+0x18));
    const U source=address(model_listener_source_005568b0(kind));
    if(source) {
        const U voice=word(slot);
        if(voice) spatial(voice,source,word(model+0x5AE));
    }
}
static void effect_voices(U model,U q,volatile U* homes) {
    U slot=model+0x1186,index=0;
    word(q+4)=0;word(q+0x38)=slot;word(q+8)=model+0x124F;
    do {
        if(greater(compare(slot+0x10,address(&track_zero_006ea454)))) {
            const U kind=model_voice_kind_005632c0(reinterpret_cast<void*>(model),static_cast<std::int32_t>(index));
            if(!word(slot)) {
                const std::uint8_t mode=byte(reinterpret_cast<U>(homes)+4);
                const U current_index=word(q+4);
                U scratch;
                if(!mode&&(current_index==1||current_index==2)) {
                    const U position=word(model+0x5AE),target=word(q+8);
                    word(target+12)=word(position+12);
                    word(target+16)=word(position+16);
                    word(target+20)=word(position+20);
                    const U voice_mode=word(address(model_draw_kind_modes_0074ca88)+kind*4),amount=word(slot+0x10);
                    const U index_word=word(q+4),voice_kind=word(address(model_voice_kinds_006f5da4)+16+index_word*4),attribute=word(model+0x1182);
                    const U key=word(address(sound_resources_00d8c358)+kind*4);
                    const U holder=create(q+0x18,key,target,attribute,voice_kind,amount,voice_mode,1);
                    replace(slot,holder,false);scratch=q+0x18;
                } else {
                    const U voice_mode=word(address(model_draw_kind_modes_0074ca88)+kind*4);
                    const U voice_kind=word(address(model_voice_kinds_006f5da4)+16+current_index*4),position=word(model+0x5AE);
                    const U amount=word(slot+0x10),attribute=word(model+0x1182),key=word(address(sound_resources_00d8c358)+kind*4);
                    const U holder=create(q+0x1C,key,position,attribute,voice_kind,amount,voice_mode,1);
                    replace(slot,holder,false);scratch=q+0x1C;
                }
                release_session_object_holder_004ed160(reinterpret_cast<void**>(scratch));
            }
            const std::uint8_t current=byte(q+15);
            U voice=word(slot);
            if(current) {
                const std::uint8_t use_source=byte(address(model_draw_kind_spatial_0074cb2c)+kind);
                if(voice) {
                    if(use_source) {
                        const U position=word(model+0x5AE),source=word(address(model_listener_sources_0074cd58)+kind*4);
                        spatial(voice,source,position);
                    } else spatial(voice,0,0);
                    voice=word(slot);if(voice) float_copy(voice+0x34,address(model_draw_voice_gain_0074e90c));
                }
            } else if(voice) {spatial(voice,0,0);voice=word(slot);if(voice) word(voice+0x34)=0;}
            gain(slot,word(slot+0x10));
            index=word(q+4);word(slot+0x10)=0;
        } else if(word(slot)) clear(slot,q+0x14);
        U position=word(q+8);++index;position+=0x58;slot+=4;
        word(q+4)=index;word(q+8)=position;
    } while(static_cast<std::int32_t>(index)<4);
    __asm {mov eax,model
        fld dword ptr [eax+5AAh]
        fmul dword ptr [model_draw_pitch_scale_006f5e30]}
    const U first_slot=word(q+0x38);
    __asm {push ecx
        mov ecx,first_slot
        fadd dword ptr [track_lower_limit_006e981c]
        fstp dword ptr [esp]
        call set_model_voice_holder_pitch_004ed1d0}
    U source=0;
    if(byte(q+15)&&(byte(q+14)||byte(q+3))) source=address(model_draw_listener_vector_0074cb58);
    const U voice=word(first_slot);
    if(voice) spatial(voice,source,0);
}

static void __cdecl draw(volatile U* homes,volatile U* packet) {
    const U model=homes[0],q=reinterpret_cast<U>(packet);
    byte(q+0x14)=0;
    const U index=word(model+0x5B2);
    U mode,selected;
    __asm {push index
        call nr2003::core::server_model_selected_0055ab10
        mov selected,eax}
    byte(q+13)=static_cast<std::uint8_t>(selected);
    mode=byte(reinterpret_cast<U>(homes)+4);
    __asm add esp,4
    U transition=address(mode?recording_transition_00503470():default_session_transition_0055a610());
    byte(q+15)=word(transition+12)==model;
    transition=address(mode?recording_transition_00503470():default_session_transition_0055a610());
    const U kind=word(transition+4);
    byte(q+3)=static_cast<std::uint8_t>(model_camera_kind_thunk_0056ba90(static_cast<std::int32_t>(kind)));
    transition=address(mode?recording_transition_00503470():default_session_transition_0055a610());
    const std::int32_t camera=static_cast<std::int32_t>(word(transition+4));
    byte(q+14)=(camera>=1&&camera<=3)||camera==10||(camera>=12&&camera<=13);
    word(q+0x24)=model+0x11DB;
    for(U i=0;i<4;++i) word(q+0x6C+i*4)=word(model+0x120B+i*4);
    for(U i=0;i<4;++i) word(q+0x5C+i*4)=word(model+0x11EB+i*4);
    for(U i=0;i<3;++i) word(q+0x7C+i*4)=word(model+0x11DB+i*4);
    const U first=word(model+0x11CB),last=word(model+0x11E7);
    word(q+0x4C)=first;word(q+0x88)=last;
    for(U i=1;i<4;++i) word(q+0x4C+i*4)=word(model+0x11CB+i*4);
    if(!byte(q+15)) {
        __asm fld dword ptr [track_one_006e97d8]
        U high=0,cursor=model+0x11DF;
        word(q+8)=0;word(q+4)=0;
        for(U i=0;i<3;++i,cursor+=4) {
            if(greater(compare(cursor-16,q+4))) word(q+4)=word(cursor-16);
            if(greater(compare(cursor+16,q+8))) word(q+8)=word(cursor+16);
            std::uint16_t status;
            __asm {mov eax,cursor
                fcom dword ptr [eax]
                fnstsw ax
                mov status,ax}
            if(greater(status)) __asm {fstp st(0)
                mov eax,cursor
                fld dword ptr [eax]}
            const U candidate=word(cursor+0x30);
            if(static_cast<std::int32_t>(candidate)>static_cast<std::int32_t>(high)) high=candidate;
            word(cursor-16)=0;
        }
        const U a=word(q+4),destination=word(q+0x24);
        word(model+0x11CB)=a;
        const U b=word(q+8);
        __asm {mov eax,destination
            fstp dword ptr [eax]}
        word(model+0x11EB)=b;word(model+0x120B)=high;
    }
    if(byte(q+13)) {
        const U state=address(model_draw_state_0051c2d0());
        if(static_cast<std::uint8_t>(model_draw_feature_00548a00(word(state+12)))) byte(q+0x14)=1;
    }
    if(!byte(reinterpret_cast<U>(homes)+4)) {
        U cursor=model+0x119A;
        for(U i=1;i<4;++i,cursor+=4) if(greater(compare(cursor,address(&track_zero_006ea454)))) {record_model_draw_samples_005acd70(reinterpret_cast<void*>(model));break;}
    }
    if(equal(compare(model+0x119A,address(&track_zero_006ea454)))&&equal(compare(model+0x119E,address(&track_zero_006ea454)))) {
        std::uint16_t status;
        __asm {mov eax,model
            fld dword ptr [eax+124Bh]
            fsub dword ptr [input_span_threshold_006e9824]
            fst dword ptr [eax+124Bh]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status,ax}
        if(less(status)) word(model+0x124B)=0;
    }
    banks(model,q);bank_properties(model,q);transient_voices(model,q);
    const bool current_spatial=spatial_voices(model,q);
    if(current_spatial||!byte(address(model_draw_remote_trigger_0074e918))) triggered_voice(model,q);
    effect_voices(model,q,homes);
    if(!byte(reinterpret_cast<U>(homes)+4)) {
        U cursor=word(q+0x24);
        for(U i=0;i<16;i+=4,cursor+=4) {
            word(cursor-16)=word(q+0x4C+i);
            word(cursor)=word(q+0x7C+i);
            word(cursor+16)=word(q+0x5C+i);
            word(cursor+0x30)=word(q+0x6C+i);
        }
    }
}
}
// Main 00563BD0, 3748 bytes. The gate precedes all model-home reads and the exposed packet remains S-168.
__declspec(naked) void __cdecl draw_model_render_frame_00563bd0(void*,std::uint32_t) {
    __asm {sub esp,168
        call nr2003::graphics::model_draw_suppressed_00502480
        test al,al
        jnz done
        mov eax,esp
        lea edx,[esp+172]
        sub esp,64
        push eax
        push edx
        call draw_detail::draw
        add esp,8
        add esp,64
    done: add esp,168
        ret}
}
}
#pragma optimize("", on)
