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

namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;
using namespace nr2003::physics;
using nr::physics::track_half_006ea44c;
using nr::physics::track_zero_006ea454;

// Borrowed native views; no enclosing storage extent is claimed.
extern const U session_mass_bias_006ee508;
extern const U session_height_divisor_006ee4e4;
extern const U session_contact_margin_006ee5dc;
extern const std::int32_t session_contact_parts_006ee520[];
extern std::uint8_t session_contact_rows_00725b30[];
extern std::uint8_t session_selected_normals_008842a0[];
extern std::uint8_t session_selected_variants_008833e8[];
extern std::uint8_t session_selected_inner_bounds_00893868[];
extern std::uint8_t session_selected_outer_bounds_00894570[];

namespace {
void* bank(void* geometry,U index) {
    const U selected=reinterpret_cast<TrackInitialGeometry*>(geometry)->bank_0056ed60(index);
    return word<void*>(word<void*>(track_initial_banks_00734368),selected*4u);
}
U height(void* geometry,U index) {
    void* record=bank(geometry,index);U result;
    __asm {mov eax,record
        mov ecx,geometry
        fld dword ptr [eax]
        fsub dword ptr [ecx+5ch]
        fstp result}
    return result;
}
U weight(void* geometry,U index) {
    void* record=bank(geometry,index);U result;
    __asm {mov eax,record
        fld dword ptr [eax+10h]
        fstp result}
    return result;
}
}

// Main 00432D90, 2164 bytes. Private candidate; complete runtime review remains pending.
__declspec(noinline) U __cdecl copy_selected_session_model_00432d90(U,U,U,void*) {
    auto* homes=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U initial_kind=homes[2];
    if(!prepare_session_model_type_00433610(initial_kind))return 0;
    const U model=homes[0];
    auto* previous=word<void*>(server_model_objects_00883500,model*4u);
    if(previous) {
        const U count=word<U>(previous,0x3c)-1u;word(previous,0x3c)=count;
        if(static_cast<std::int32_t>(count)<=0) {
            using Delete=void(__fastcall*)(void*,void*,U);
            word<Delete>(word<void*>(previous))(previous,nullptr,1);
        }
        word(server_model_objects_00883500,model*4u)=0;
        word(server_model_states_008903c8,model*4u)=0;
    }
    release_selected_session_model_00432d30();
    auto* geometry=word<std::uint8_t*>(car_configuration_map_00725ab8,(initial_kind+homes[1]*6u)*4u);
    U front_long,front_half,rear_long,rear_half,height0,height1,height2,height3,weight0,weight1,weight2;
    U front_half_squared,mass,inertia_x,inertia_y,inertia_z;
    void* auxiliary;
    __asm {
        mov esi,geometry
        fld dword ptr [esi+48h]
        fmul dword ptr [esi+38h]
        fstp front_long
        fld dword ptr [esi+3ch]
        fmul dword ptr track_half_006ea44c
        fstp front_half
    }
    height0=height(geometry,0);height1=height(geometry,1);
    __asm {
        mov esi,geometry
        fld dword ptr [esi+38h]
        fsub front_long
        fstp rear_long
        fld dword ptr [esi+40h]
        fmul dword ptr track_half_006ea44c
        fstp rear_half
    }
    height2=height(geometry,2);height3=height(geometry,3);
    weight0=weight(geometry,0);weight2=weight(geometry,2);weight1=weight(geometry,1);
    void* last_bank=bank(geometry,3);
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
        fmul dword ptr track_half_006ea44c
        fadd dword ptr [esi + 08h]
        fadd dword ptr session_mass_bias_006ee508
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
    initialize_model_reciprocals_005f5fa0(auxiliary,mass,inertia_x,inertia_y,inertia_z);
    U parts[9]={};U lower_x,upper_x,lower_y,upper_y,lower_z,upper_z,z_offset;
    __asm {
        mov esi,geometry
        fld dword ptr track_response_baseline_006ee5e0
        fdiv dword ptr session_height_divisor_006ee4e4
        fsub dword ptr [esi+5ch]
        fstp z_offset
    }
    initialize_session_model_bounds_00433ae0(&lower_x,&upper_x,&lower_y,&upper_y,&lower_z,&upper_z,session_contact_rows_00725b30,16);
    __asm {fld upper_z
        fadd z_offset
        fstp upper_z
        fld lower_z
        fadd z_offset
        fstp lower_z}
    void* inner=initialize_collision_bounds_00577520(session_selected_inner_bounds_00893868,nullptr,upper_x,lower_x,upper_y,lower_y,upper_z,lower_z,reinterpret_cast<U>(auxiliary));
    U tail=word<U>(inner,12);
    for(U index=0;index<16;++index) {
        auto* row=session_contact_rows_00725b30+index*20u;U z,status;
        __asm {mov eax,row
            fld z_offset
            fadd dword ptr [eax+8]
            fstp z}
        void* normal=initialize_collision_normal_00575780(session_selected_normals_008842a0+index*0x41u,nullptr,word<U>(row),word<U>(row,4),z,word<U>(row,12),word<U>(row,16),reinterpret_cast<U>(auxiliary),0x11);
        __asm {mov eax,row
            fld dword ptr [eax+10h]
            fcomp dword ptr track_zero_006ea454}
        word(normal,8)=tail;tail=reinterpret_cast<U>(normal);
        __asm {fnstsw ax
            movzx eax,ax
            mov status,eax}
        if(!(status&0x4100u)) {
            const auto selected=session_contact_parts_006ee520[index];
            if(selected!=-1)parts[4+selected]=reinterpret_cast<U>(normal);
        }
    }
    word(inner,12)=tail;
    write_session_model_geometry_rows_00433b40(session_contact_rows_00725b30,homes[1],homes[2]);
    U special[4][5];
    for(U index=0;index<4;++index) {
        special[index][0]=word<U>(session_contact_rows_00725b30,0x140+index*20u);
        U y;
        if(index<2) {__asm {mov esi,geometry
            fld dword ptr [esi+3ch]
            fmul dword ptr track_half_006ea44c
            fsub dword ptr session_contact_margin_006ee5dc}}
        else {__asm {mov esi,geometry
            fld dword ptr [esi+40h]
            fmul dword ptr track_half_006ea44c
            fsub dword ptr session_contact_margin_006ee5dc}}
        if(index&1u){__asm fchs}
        __asm fstp y
        special[index][1]=y;special[index][2]=height(geometry,index);
        special[index][3]=word<U>(session_contact_rows_00725b30,0x190+index*4u);special[index][4]=0;
    }
    expand_session_model_bounds_004339c0(&lower_x,&upper_x,&lower_y,&upper_y,&lower_z,&upper_z,special,4);
    void* outer=initialize_collision_bounds_00577520(session_selected_outer_bounds_00894570,nullptr,upper_x,lower_x,upper_y,lower_y,upper_z,lower_z,reinterpret_cast<U>(auxiliary));
    word(inner,8)=word<U>(outer,12);word(outer,12)=reinterpret_cast<U>(inner);
    for(U index=0;index<4;++index) {
        // The native code reloads this public auxiliary word for each variant.
        const auto* row=special[index];
        void* variant=initialize_collision_variant_a_00575810(session_selected_variants_008833e8+index*0x45u,nullptr,row[0],row[1],row[2],row[3],homes[3],0x13,index);
        parts[index]=reinterpret_cast<U>(variant);word(variant,8)=word<U>(outer,12);word(outer,12)=reinterpret_cast<U>(variant);
    }
    void* selected=take_collision_link_00577c80(0x5b);
    if(selected)selected=initialize_collision_link_00577b80(selected,nullptr,outer,nullptr,nullptr,0);
    word(selected_collision_model_00894790)=reinterpret_cast<U>(selected);
    if(!selected)return 0;
    for(U index=0;index<9;++index)word(selected,0x18+index*4u)=parts[index];
    word(selected,0x3c)=word<U>(selected,0x3c)+1u;
    const U order[]={4,0,1,2,3};U acquired=0;
    for(;acquired<5;++acquired) {
        const U index=order[acquired];void* node=take_collision_link_00577c80(0x5b);
        if(node)node=initialize_collision_link_00577b80(node,nullptr,index==4?inner:reinterpret_cast<void*>(parts[index]),nullptr,index==4?nullptr:special[index],0);
        word(selected_collision_parts_0089477c,index*4u)=reinterpret_cast<U>(node);
        if(!node)break;
        word(node,0x3c)=word<U>(node,0x3c)+1u;
    }
    if(acquired==5) {
        attach_selected_session_model_00578e80(server_model_bank_00c74e20,nullptr,homes[0],word<void*>(selected_collision_model_00894790),selected_collision_parts_0089477c);
        return 1;
    }
    while(acquired) {
        const U index=order[--acquired];void* node=word<void*>(selected_collision_parts_0089477c,index*4u);
        const U count=word<U>(node,0x3c)-1u;word(node,0x3c)=count;
        if(static_cast<std::int32_t>(count)<=0) {
            using Delete=void(__fastcall*)(void*,void*,U);
            word<Delete>(word<void*>(node))(node,nullptr,1);
        }
        word(selected_collision_parts_0089477c,index*4u)=0;
    }
    selected=word<void*>(selected_collision_model_00894790);
    const U count=word<U>(selected,0x3c)-1u;word(selected,0x3c)=count;
    if(static_cast<std::int32_t>(count)<=0) {
        using Delete=void(__fastcall*)(void*,void*,U);
        word<Delete>(word<void*>(selected))(selected,nullptr,1);
    }
    word(selected_collision_model_00894790)=0;return 0;
}
}
#pragma optimize("", on)
