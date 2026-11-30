#include "model_drafting.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/game_server_track_wrap.h"
#include "core/session_model_geometry.h"
#define DRAFTING_NAMESPACE nr2003::server
#define DRAFTING_UPDATE update_model_drafting_005af890
#define DRAFTING_COEFFICIENT model_drafting_coefficient_005afd40
#define DRAFTING_FORWARD_WRAP track_pair_forward_wrap_005168ba
#define DRAFTING_ONE session_one_006e87d8
#define DRAFTING_LOWER session_half_006e944c
#define DRAFTING_DECAY_FLOOR session_percent_006e94a4
#define DRAFTING_MINIMUM_SPEED session_five_006e9514
#else
#include "core/game_server_track_reactions.h"
#include "track_coordinates.h"
#define DRAFTING_NAMESPACE nr::physics
#define DRAFTING_UPDATE update_model_drafting_005afd80
#define DRAFTING_COEFFICIENT model_drafting_coefficient_005b0230
#define DRAFTING_FORWARD_WRAP nr2003::core::track_pair_forward_wrap_00516daa
#define DRAFTING_ONE track_one_006e97d8
#define DRAFTING_LOWER lower
#define DRAFTING_DECAY_FLOOR decay_floor
#define DRAFTING_MINIMUM_SPEED minimum_speed
#endif

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace DRAFTING_NAMESPACE {
namespace drafting_detail {
volatile std::uint32_t& word(const void* p,std::uint32_t offset=0){return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(p)+offset);}
void* pointer(std::uint32_t p){return reinterpret_cast<void*>(p);}
#if !defined(NR2003_SERVER_FOREGROUND)
constexpr std::uint32_t decay_floor=0x3c23d70a,minimum_speed=0x40a00000,lower=0x3f000000;
#endif
constexpr std::uint32_t front_limit=0x43840000,back_limit=0x42840000,speed_scale=0x42960000;
constexpr std::uint32_t lateral_limit=0x40e00000,minimum_radius=0x3dcccccd,front_shape=0x39d1b717,back_shape=0x3a83126f;
constexpr std::uint32_t decay_scale=0x3da0ea0f,decay_base=0x3ee66666,blend=0x3e99999a,upper=0x3f8ccccd;
bool less(std::uint16_t s){return (s&0x500u)==0x100u;}
bool greater(std::uint16_t s){return (s&0x4100u)==0;}
std::uint16_t compare(const void* left,const void* right){std::uint16_t status;
    __asm {mov eax,left
        fld dword ptr [eax]
        mov edx,right
        fcomp dword ptr [edx]
        fnstsw ax
        mov status,ax}
    return status;
}
bool begin_distance(std::uint32_t first,std::uint32_t second,const void* limit){std::uint16_t status;
    __asm {push second
        push first
        call DRAFTING_FORWARD_WRAP
        fld st(0)
        mov edx,limit
        fcomp dword ptr [edx]
        add esp,8
        fnstsw ax
        mov status,ax}
    if(less(status))return true;
    __asm fstp st(0)
    return false;
}
bool scale_distance(void* state,void* parameters,std::uint32_t* distance,const void* limit){std::uint16_t status;
    __asm {mov ecx,state
        mov edi,parameters
        fld dword ptr [ecx+14h]
        fld dword ptr [ecx+10h]
        fld dword ptr [ecx+0ch]
        fld st(0)
        fmul st(0),st(1)
        fld st(2)
        fmul st(0),st(3)
        faddp st(1),st(0)
        fld st(3)
        fmul st(0),st(4)
        faddp st(1),st(0)
        fsqrt
        fstp st(3)
        fstp st(0)
        fstp st(0)
        fmul dword ptr [edi+0d4h]
        fcom dword ptr [DRAFTING_MINIMUM_SPEED]
        fnstsw ax
        test ah,5
        jp keep_speed
        fstp st(0)
        fld dword ptr [DRAFTING_MINIMUM_SPEED]
    keep_speed:
        fld dword ptr [speed_scale]
        fdiv st(0),st(1)
        fmulp st(2),st(0)
        fxch st(1)
        mov eax,distance
        fst dword ptr [eax]
        fstp st(1)
        mov edx,limit
        fcomp dword ptr [edx]
        fnstsw ax
        mov status,ax}
    return !greater(status);
}
std::uint32_t lateral_distance(std::uint32_t current,void* state){std::uint32_t result;
    __asm {fld dword ptr current
        mov ecx,state
        fsub dword ptr [ecx+40h]
        fstp dword ptr result}
    return result&0x7fffffffu;
}
void influence(void* output,void* parameters,std::uint32_t distance,std::uint32_t lateral,std::uint32_t* product,std::uint32_t* decay,bool reverse){
    if(reverse){__asm {fld dword ptr distance
        push lateral
        push ecx
        fchs
        fstp dword ptr [esp]
        call DRAFTING_COEFFICIENT
        add esp,8}}
    else {__asm {push lateral
        push distance
        call DRAFTING_COEFFICIENT
        add esp,8}}
    const auto* shape=reverse?&back_shape:&front_shape;
    __asm {mov edi,parameters
        fmul dword ptr [edi+0d0h]
        mov edx,decay
        fmul dword ptr [edx]
        fld dword ptr [DRAFTING_ONE]
        fadd st(0),st(1)
        mov edx,product
        fmul dword ptr [edx]
        fstp dword ptr [edx]
        fld dword ptr distance
        fmul dword ptr distance
        fld dword ptr lateral
        fmul dword ptr lateral
        fadd st(0),st(1)
        fsqrt
        fcom dword ptr [minimum_radius]
        fnstsw ax
        and eax,4100h
        jnz discard_influence
        fxch st(2)
        fmul dword ptr distance
        fxch st(1)
        mov edx,shape
        fmul dword ptr [edx]
        fadd dword ptr [DRAFTING_ONE]
        fmul st(0),st(2)
        fdivp st(1),st(0)
        fadd dword ptr [DRAFTING_ONE]
        mov edx,output
        fmul dword ptr [edx]
        fstp dword ptr [edx]
        jmp finish_influence
    discard_influence:
        fstp st(0)
        fstp st(0)
    finish_influence:
        fstp st(0)
        fld dword ptr lateral
        fmul dword ptr [decay_scale]
        fadd dword ptr [decay_base]
        mov edx,decay
        fmul dword ptr [edx]
        fstp dword ptr [edx]}
}
void combine(void* output,const std::uint32_t* front,const std::uint32_t* back){
    __asm {mov ecx,front
        mov edx,back
        fld dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        test ah,5
        jp back_minimum
        fld dword ptr [ecx]
        jmp minimum_selected
    back_minimum:
        fld dword ptr [edx]
    minimum_selected:
        fld dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        and eax,4100h
        jnz back_maximum
        fld dword ptr [ecx]
        jmp maximum_selected
    back_maximum:
        fld dword ptr [edx]
    maximum_selected:
        fld dword ptr [DRAFTING_ONE]
        fsub st(0),st(1)
        fmul dword ptr [blend]
        fsubr dword ptr [DRAFTING_ONE]
        fmulp st(2),st(0)
        fstp st(0)
        fcom dword ptr [DRAFTING_LOWER]
        mov edx,output
        fst dword ptr [edx]
        fnstsw ax
        test ah,5
        jp check_upper
        fstp st(0)
        fld dword ptr [DRAFTING_LOWER]
        jmp store_result
    check_upper:
        fcom dword ptr [upper]
        fnstsw ax
        and eax,4100h
        jnz store_result
        fstp st(0)
        fld dword ptr [upper]
    store_result:
        fstp dword ptr [edx]}
}
void clamp(void* output){
    __asm {mov edx,output
        fld dword ptr [edx]
        fcomp dword ptr [DRAFTING_LOWER]
        fnstsw ax
        test ah,5
        jp upper_bound
        fld dword ptr [DRAFTING_LOWER]
        jmp store_value
    upper_bound:
        fld dword ptr [edx]
        fcomp dword ptr [upper]
        fnstsw ax
        and eax,4100h
        jnz original_value
        fld dword ptr [upper]
        jmp store_value
    original_value:
        fld dword ptr [edx]
    store_value:
        fstp dword ptr [edx]}
}
}
// Main 005AFD80 / Server 005AF890, 1,198 bytes. Walk both circular links with native binary32 stores.
void __cdecl DRAFTING_UPDATE(void* model) {
    using namespace drafting_detail;
    const auto previous=word(model,4);if(previous==0)return;
    auto* state=pointer(word(model,0x5ae));const auto position=word(state,0x3c),lateral=word(state,0x40);
    std::uint32_t front=0x3f800000,back=0x3f800000;
    for(std::uint32_t direction=0;direction<2;++direction){
        std::uint32_t decay=0x3f800000;const auto link=direction==0?previous:word(model,8);
        auto current=link==0?0u:link-4u;const auto* limit=direction==0?&front_limit:&back_limit;
        while(current!=reinterpret_cast<std::uintptr_t>(model)){
            if(!greater(compare(&decay,&DRAFTING_DECAY_FLOOR)))break;
            auto* neighbor=pointer(current);auto* initial_state=pointer(word(neighbor,0x5ae));const auto neighbor_position=word(initial_state,0x3c);
            const auto first=direction==0?position:neighbor_position,second=direction==0?neighbor_position:position;
            if(!begin_distance(first,second,limit))break;
            auto* fresh_state=pointer(word(neighbor,0x5ae));auto* parameters=pointer(word(neighbor,0x58a));std::uint32_t distance;
            if(!scale_distance(fresh_state,parameters,&distance,limit))break;
            const auto separation=lateral_distance(lateral,fresh_state);
            if(less(compare(&separation,&lateral_limit)))
                influence(pointer(reinterpret_cast<std::uintptr_t>(model)+(direction==0?0x5a2u:0x5a6u)),parameters,distance,separation,direction==0?&front:&back,&decay,direction!=0);
            const auto next=word(neighbor,direction==0?4u:8u);current=next==0?0u:next-4u;
        }
    }
    combine(pointer(reinterpret_cast<std::uintptr_t>(model)+0x59eu),&front,&back);
    clamp(pointer(reinterpret_cast<std::uintptr_t>(model)+0x5a2u));clamp(pointer(reinterpret_cast<std::uintptr_t>(model)+0x5a6u));
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
