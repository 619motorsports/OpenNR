#include "game_server_session_step.h"
#include "session_model_lifetime.h"
#include "session_model_geometry.h"
#include "embedded_car_interface.h"
#include "game_server_track_initialize.h"
#include "game_server_track_response.h"
#include "protected_integer_lifecycle_internal.h"
#include "physics/session_collision_helpers.h"
#include "physics/track_coordinates.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma optimize("", off)

#define MODEL_HALF SESSION_MODEL_PROFILE(track_half_006ea44c, session_half_006e944c)
#define MODEL_ZERO SESSION_MODEL_PROFILE(track_zero_006ea454, session_zero_006e9454)
#define MASS_BIAS SESSION_MODEL_PROFILE(session_mass_bias_006ee508, session_mass_bias_006ed508)
#define HEIGHT_DIVISOR SESSION_MODEL_PROFILE(session_height_divisor_006ee4e4, session_height_divisor_006ed4e4)
#define CONTACT_MARGIN SESSION_MODEL_PROFILE(session_contact_margin_006ee5dc, session_contact_margin_006ed5dc)
#define RESPONSE_BASELINE SESSION_MODEL_PROFILE(track_response_baseline_006ee5e0, session_response_baseline_006ed5e0)
#define MAKE_BOUNDS SESSION_MODEL_PROFILE(initialize_collision_bounds_00577520, initialize_collision_bounds_00577030)
#define MAKE_NORMAL SESSION_MODEL_PROFILE(initialize_collision_normal_00575780, initialize_collision_normal_00575290)
#define MAKE_VARIANT SESSION_MODEL_PROFILE(initialize_collision_variant_a_00575810, initialize_collision_variant_a_00575320)
#define MAKE_LINK SESSION_MODEL_PROFILE(initialize_collision_link_00577b80, initialize_collision_link_00577690)
#define TAKE_LINK SESSION_MODEL_PROFILE(take_collision_link_00577c80, take_collision_link_00577790)

namespace SESSION_MODEL_NAMESPACE {
using U=std::uint32_t;
using core::integer_lifecycle_detail::word;
using core::expand_session_model_bounds_004339c0;
using core::initialize_session_model_bounds_00433ae0;
#if !defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::physics;
using nr::physics::track_half_006ea44c;
using nr::physics::track_zero_006ea454;

// Borrowed native views; no enclosing storage extent is claimed.
extern std::uint8_t session_selected_normals_008842a0[];
extern std::uint8_t session_selected_variants_008833e8[];
extern std::uint8_t session_selected_inner_bounds_00893868[];
extern std::uint8_t session_selected_outer_bounds_00894570[];
#endif

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* model_objects = server_zero_state_00760000 + (0x00882570 - 0x00760000);
constexpr auto* model_states = server_zero_state_00760000 + (0x0088f438 - 0x00760000);
constexpr auto* selected_normals = server_zero_state_00760000 + (0x00883310 - 0x00760000);
constexpr auto* selected_variants = server_zero_state_00760000 + (0x00882458 - 0x00760000);
constexpr auto* selected_inner = server_zero_state_00760000 + (0x008928d8 - 0x00760000);
constexpr auto* selected_outer = server_zero_state_00760000 + (0x008935e0 - 0x00760000);
constexpr auto* selected_parts = server_zero_state_00760000 + (0x008937ec - 0x00760000);
constexpr auto* selected_model = server_zero_state_00760000 + (0x00893800 - 0x00760000);
constexpr auto* model_bank = server_zero_state_00760000 + (0x00c73e90 - 0x00760000);
#endif

U height(void* geometry,U index) {
    void* record=session_model_bank_record(geometry,index);U result;
    __asm {mov eax,record
        mov ecx,geometry
        fld dword ptr [eax]
        fsub dword ptr [ecx+5ch]
        fstp result}
    return result;
}
U weight(void* geometry,U index) {
    void* record=session_model_bank_record(geometry,index);U result;
    __asm {mov eax,record
        fld dword ptr [eax+10h]
        fstp result}
    return result;
}
}

// Main and Server 00432D90. The profiles differ in their storage and providers.
__declspec(noinline) U __cdecl copy_selected_session_model_00432d90(U,U,U,void*) {
    auto* homes=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U initial_kind=homes[2];
    if(!prepare_session_model_type_00433610(initial_kind))return 0;
    const U model=homes[0];
    auto* previous=word<void*>(SESSION_MODEL_PROFILE(server_model_objects_00883500, model_objects),model*4u);
    if(previous) {
        const U count=word<U>(previous,0x3c)-1u;word(previous,0x3c)=count;
        if(static_cast<std::int32_t>(count)<=0) {
            using Delete=void(__fastcall*)(void*,void*,U);
            word<Delete>(word<void*>(previous))(previous,nullptr,1);
        }
        word(SESSION_MODEL_PROFILE(server_model_objects_00883500, model_objects),model*4u)=0;
        word(SESSION_MODEL_PROFILE(server_model_states_008903c8, model_states),model*4u)=0;
    }
    release_selected_session_model_00432d30();
    auto* geometry=word<std::uint8_t*>(SESSION_MODEL_PROFILE(car_configuration_map_00725ab8, car_configuration_map_00724ab8),(initial_kind+homes[1]*6u)*4u);
    auto* const rows=reinterpret_cast<std::uint8_t*>(SESSION_MODEL_PROFILE(session_contact_rows_00725b30, session_contact_rows_00724b30));
    auto* const parts_slots=SESSION_MODEL_PROFILE(selected_collision_parts_0089477c, selected_parts);
    auto* const selected_slot=SESSION_MODEL_PROFILE(selected_collision_model_00894790, selected_model);
    U front_long,front_half,rear_long,rear_half,height0,height1,height2,height3,weight0,weight1,weight2;
    U front_half_squared,mass,inertia_x,inertia_y,inertia_z;
    void* auxiliary;
    __asm {
        mov esi,geometry
        fld dword ptr [esi+48h]
        fmul dword ptr [esi+38h]
        fstp front_long
        fld dword ptr [esi+3ch]
        fmul dword ptr MODEL_HALF
        fstp front_half
    }
    height0=height(geometry,0);height1=height(geometry,1);
    __asm {
        mov esi,geometry
        fld dword ptr [esi+38h]
        fsub front_long
        fstp rear_long
        fld dword ptr [esi+40h]
        fmul dword ptr MODEL_HALF
        fstp rear_half
    }
    height2=height(geometry,2);height3=height(geometry,3);
    weight0=weight(geometry,0);weight2=weight(geometry,2);weight1=weight(geometry,1);
    void* last_bank=session_model_bank_record(geometry,3);
    // Main 00432EF9..00433013. Preserve extended values and every native 32-bit spill.
    __asm {
        mov esi,geometry
        mov edx,last_bank
        fld dword ptr [edx + 010h]
        fld rear_half
        fmul rear_half
        fld rear_long
        fmul rear_long
        fld front_half
        fmul front_half
        fstp front_half_squared
        fld front_long
        fmul front_long
        fld dword ptr [esi + 024h]
        fmul dword ptr MODEL_HALF
        fadd dword ptr [esi + 08h]
        fadd dword ptr MASS_BIAS
        fstp mass
        fld height3
        fmul height3
        fstp height3
        fld height2
        fmul height2
        fstp height2
        fld height1
        fmul height1
        fstp height1
        fld height0
        fmul height0
        fstp height0
        fld st(1)
        fadd st, st(3)
        fld st(4)
        fadd weight2
        fmulp st(1), st
        fld st(1)
        fadd front_half_squared
        fld weight1
        fadd weight0
        fmulp st(1), st
        faddp st(1), st
        fld mass
        fmul dword ptr [esi + 018h]
        faddp st(1), st
        fstp inertia_z
        fld height0
        fadd st, st(1)
        fmul weight0
        fxch st(1)
        fadd height1
        fmul weight1
        faddp st(1), st
        fld st(1)
        fadd height2
        fmul weight2
        faddp st(1), st
        fxch st(1)
        fadd height3
        fmul st, st(3)
        faddp st(1), st
        fld mass
        fmul dword ptr [esi + 014h]
        faddp st(1), st
        fstp inertia_y
        fld front_half_squared
        fadd height0
        fmul weight0
        fld front_half_squared
        fadd height1
        mov eax,homes
        mov eax,[eax+0ch]
        mov auxiliary,eax
        fmul weight1
        faddp st(1), st
        fld st(1)
        fadd height2
        fmul weight2
        faddp st(1), st
        fxch st(1)
        fadd height3
        fmul st, st(2)
        faddp st(1), st
        fld mass
        fmul dword ptr [esi + 010h]
        faddp st(1), st
        fstp inertia_x
        fstp st(0)
    }
    SESSION_MODEL_PROFILE(initialize_model_reciprocals_005f5fa0, initialize_model_reciprocals_005f5ab0)(auxiliary,mass,inertia_x,inertia_y,inertia_z);
    U parts[9]={};U lower_x,upper_x,lower_y,upper_y,lower_z,upper_z,z_offset;
    __asm {
        mov esi,geometry
        fld dword ptr RESPONSE_BASELINE
        fdiv dword ptr HEIGHT_DIVISOR
        fsub dword ptr [esi+5ch]
        fstp z_offset
    }
    initialize_session_model_bounds_00433ae0(&lower_x,&upper_x,&lower_y,&upper_y,&lower_z,&upper_z,rows,16);
    __asm {fld upper_z
        fadd z_offset
        fstp upper_z
        fld lower_z
        fadd z_offset
        fstp lower_z}
    void* inner=MAKE_BOUNDS(SESSION_MODEL_PROFILE(session_selected_inner_bounds_00893868, selected_inner),nullptr,upper_x,lower_x,upper_y,lower_y,upper_z,lower_z,reinterpret_cast<U>(auxiliary));
    U tail=word<U>(inner,12);
    for(U index=0;index<16;++index) {
        auto* row=rows+index*20u;U z,status;
        __asm {mov eax,row
            fld z_offset
            fadd dword ptr [eax+8]
            fstp z}
        void* normal=MAKE_NORMAL(SESSION_MODEL_PROFILE(session_selected_normals_008842a0, selected_normals)+index*0x41u,nullptr,word<U>(row),word<U>(row,4),z,word<U>(row,12),word<U>(row,16),reinterpret_cast<U>(auxiliary),0x11);
        __asm {mov eax,row
            fld dword ptr [eax+10h]
            fcomp dword ptr MODEL_ZERO}
        word(normal,8)=tail;tail=reinterpret_cast<U>(normal);
        __asm {fnstsw ax
            movzx eax,ax
            mov status,eax}
        if(!(status&0x4100u)) {
            const auto selected=SESSION_MODEL_PROFILE(session_contact_parts_006ee520, session_contact_parts_006ed520)[index];
            if(selected!=-1)parts[4+selected]=reinterpret_cast<U>(normal);
        }
    }
    word(inner,12)=tail;
    write_session_model_geometry_rows_00433b40(rows,homes[1],homes[2]);
    U special[4][5];
#if defined(NR2003_SERVER_FOREGROUND)
    for(U index=0;index<4;++index) {
        special[index][0]=word<U>(rows,0x140+index*20u);
        U y;
        if(index<2) {__asm {mov esi,geometry
            fld dword ptr [esi+3ch]
            fmul dword ptr MODEL_HALF
            fsub dword ptr CONTACT_MARGIN}}
        else {__asm {mov esi,geometry
            fld dword ptr [esi+40h]
            fmul dword ptr MODEL_HALF
            fsub dword ptr CONTACT_MARGIN}}
        if(index&1u){__asm fchs}
        __asm fstp y
        special[index][1]=y;special[index][2]=height(geometry,index);
        special[index][3]=word<U>(rows,0x190+index*4u);special[index][4]=0;
    }
#else
    // Main 00433186..004332D3. Keep each live row read on its native side of the bank lookup.
    __asm {
        mov eax, dword ptr session_contact_rows_00725b30[140h]
        mov dword ptr special[00h], eax
        mov esi,geometry
        fld dword ptr [esi+3ch]
        fmul dword ptr MODEL_HALF
        fsub dword ptr CONTACT_MARGIN
        fstp dword ptr special[04h]
        mov dword ptr special[10h], 0
    }
    const void* bank=session_model_bank_record(geometry,0);
    __asm {
        mov eax, dword ptr session_contact_rows_00725b30[190h]
        mov edx, dword ptr session_contact_rows_00725b30[154h]
        mov dword ptr special[0ch], eax
        mov dword ptr special[14h], edx
        mov eax,bank
        mov esi,geometry
        fld dword ptr [eax]
        fsub dword ptr [esi+5ch]
        fstp dword ptr special[08h]
        fld dword ptr [esi+3ch]
        fmul dword ptr MODEL_HALF
        fsub dword ptr CONTACT_MARGIN
        fchs
        fstp dword ptr special[18h]
        mov dword ptr special[24h], 0
    }
    bank=session_model_bank_record(geometry,1);
    __asm {
        mov eax, dword ptr session_contact_rows_00725b30[194h]
        mov edx, dword ptr session_contact_rows_00725b30[168h]
        mov dword ptr special[20h], eax
        mov dword ptr special[28h], edx
        mov eax,bank
        mov esi,geometry
        fld dword ptr [eax]
        fsub dword ptr [esi+5ch]
        fstp dword ptr special[1ch]
        fld dword ptr [esi+40h]
        fmul dword ptr MODEL_HALF
        fsub dword ptr CONTACT_MARGIN
        fstp dword ptr special[2ch]
        mov dword ptr special[38h], 0
    }
    bank=session_model_bank_record(geometry,2);
    __asm {
        mov eax, dword ptr session_contact_rows_00725b30[198h]
        mov edx, dword ptr session_contact_rows_00725b30[17ch]
        mov dword ptr special[34h], eax
        mov dword ptr special[3ch], edx
        mov eax,bank
        mov esi,geometry
        fld dword ptr [eax]
        fsub dword ptr [esi+5ch]
        fstp dword ptr special[30h]
        fld dword ptr [esi+40h]
        fmul dword ptr MODEL_HALF
        fsub dword ptr CONTACT_MARGIN
        fchs
        fstp dword ptr special[40h]
        mov dword ptr special[4ch], 0
    }
    bank=session_model_bank_record(geometry,3);
    __asm {
        mov eax,bank
        mov esi,geometry
        fld dword ptr [eax]
        fsub dword ptr [esi+5ch]
        fstp dword ptr special[44h]
        mov eax, dword ptr session_contact_rows_00725b30[19ch]
        mov dword ptr special[48h], eax
    }
#endif
    expand_session_model_bounds_004339c0(&lower_x,&upper_x,&lower_y,&upper_y,&lower_z,&upper_z,special,4);
    void* outer=MAKE_BOUNDS(SESSION_MODEL_PROFILE(session_selected_outer_bounds_00894570, selected_outer),nullptr,upper_x,lower_x,upper_y,lower_y,upper_z,lower_z,reinterpret_cast<U>(auxiliary));
    word(inner,8)=word<U>(outer,12);word(outer,12)=reinterpret_cast<U>(inner);
    for(U index=0;index<4;++index) {
        // The native code reloads this public auxiliary word for each variant.
        const auto* row=special[index];
        void* variant=MAKE_VARIANT(SESSION_MODEL_PROFILE(session_selected_variants_008833e8, selected_variants)+index*0x45u,nullptr,row[0],row[1],row[2],row[3],homes[3],0x13,index);
        parts[index]=reinterpret_cast<U>(variant);word(variant,8)=word<U>(outer,12);word(outer,12)=reinterpret_cast<U>(variant);
    }
    void* selected=TAKE_LINK(0x5b);
    if(selected)selected=MAKE_LINK(selected,nullptr,outer,nullptr,nullptr,0);
    word(selected_slot)=reinterpret_cast<U>(selected);
    if(!selected)return 0;
    for(U index=0;index<9;++index)word(selected,0x18+index*4u)=parts[index];
    word(selected,0x3c)=word<U>(selected,0x3c)+1u;
    const U order[]={4,0,1,2,3};U acquired=0;
    for(;acquired<5;++acquired) {
        const U index=order[acquired];void* node=TAKE_LINK(0x5b);
        if(node)node=MAKE_LINK(node,nullptr,index==4?inner:reinterpret_cast<void*>(parts[index]),nullptr,index==4?nullptr:special[index],0);
        word(parts_slots,index*4u)=reinterpret_cast<U>(node);
        if(!node)break;
        word(node,0x3c)=word<U>(node,0x3c)+1u;
    }
    if(acquired==5) {
        SESSION_MODEL_PROFILE(attach_selected_session_model_00578e80, attach_selected_session_model_00578990)(
            SESSION_MODEL_PROFILE(server_model_bank_00c74e20, model_bank),nullptr,homes[0],word<void*>(selected_slot),parts_slots);
        return 1;
    }
    while(acquired) {
        const U index=order[--acquired];void* node=word<void*>(parts_slots,index*4u);
        const U count=word<U>(node,0x3c)-1u;word(node,0x3c)=count;
        if(static_cast<std::int32_t>(count)<=0) {
            using Delete=void(__fastcall*)(void*,void*,U);
            word<Delete>(word<void*>(node))(node,nullptr,1);
        }
        word(parts_slots,index*4u)=0;
    }
    selected=word<void*>(selected_slot);
    const U count=word<U>(selected,0x3c)-1u;word(selected,0x3c)=count;
    if(static_cast<std::int32_t>(count)<=0) {
        using Delete=void(__fastcall*)(void*,void*,U);
        word<Delete>(word<void*>(selected))(selected,nullptr,1);
    }
    word(selected_slot)=0;return 0;
}
}
#pragma optimize("", on)
