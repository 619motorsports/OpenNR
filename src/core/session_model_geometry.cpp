#include "session_model_geometry.h"
#include "embedded_car_interface.h"
#include "game_server_track_initialize.h"
#include "model_frame_lookups.h"
#include "protected_integer_lifecycle_internal.h"
#include "physics/track_coordinates.h"
#include "menus/audio_root.h"

namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using menus::audio_percent_scale_006ea4a4;

// Main 00433B40, 357 bytes. Each row reads its bank twice and rewrites the second public word.
__declspec(noinline) void __cdecl write_session_model_geometry_rows_00433b40(void*,U,U) {
    volatile U* homes;
    __asm {lea eax,[ebp+8]
        mov homes,eax}
    const U context=homes[1],kind=homes[2];
    auto* base=reinterpret_cast<std::uint8_t*>(homes[0]);
    auto* geometry=word<void*>(car_configuration_map_00725ab8,(kind+context*6u)*4u);
    auto* context_home=homes+1;
    for(U index=0;index<4;++index) {
        auto* output=base+index*20u;
        if(index<2) {
            __asm {
                mov ecx,geometry
                mov edx,output
                fld dword ptr [ecx+48h]
                fmul dword ptr [ecx+38h]
                fstp dword ptr [edx+140h]
                fld dword ptr [ecx+3ch]
                fmul dword ptr track_half_006ea44c
                fst dword ptr [edx+144h]
            }
            if(index==1) {
                __asm {mov edx,output
                    fchs
                    fstp dword ptr [edx+144h]}
            }else{__asm fstp st(0)}
        }else{
            __asm {
                mov ecx,geometry
                mov edx,output
                fld dword ptr track_one_006e97d8
                fsub dword ptr [ecx+48h]
                fmul dword ptr [ecx+38h]
                fchs
                fstp dword ptr [edx+140h]
                fld dword ptr [ecx+40h]
                fmul dword ptr track_half_006ea44c
                fst dword ptr [edx+144h]
            }
            if(index==3) {
                __asm {mov edx,output
                    fchs
                    fstp dword ptr [edx+144h]}
            }else{__asm fstp st(0)}
        }
        const void* scale=index<2?static_cast<const void*>(&session_geometry_scale_006ee5e4):static_cast<const void*>(&audio_percent_scale_006ea4a4);
        // Consume the unrounded x87 return before writing the native float scratch word.
        __asm {
            push 1
            push 12h
            call model_frame_channel_00579e80
            fdivr dword ptr session_geometry_dividend_006ee5e8
            add esp,8
            mov eax,scale
            fsubr dword ptr [eax]
            mov eax,context_home
            fstp dword ptr [eax]
        }
        auto* banks=reinterpret_cast<TrackInitialGeometry*>(geometry);
        const U first=banks->bank_0056ed60(index);
        __asm {
            mov eax,context_home
            fld dword ptr [eax]
            mov ecx,geometry
            fadd dword ptr [ecx+5ch]
            mov edx,dword ptr track_initial_banks_00734368
            mov eax,first
            mov edx,[edx+eax*4]
            fsub dword ptr [edx+8]
            fchs
            mov ecx,output
            fstp dword ptr [ecx+148h]
        }
        const U second=banks->bank_0056ed60(index);
        __asm {
            mov edx,dword ptr track_initial_banks_00734368
            mov eax,second
            mov edx,[edx+eax*4]
            fld dword ptr [edx+8]
            mov ecx,output
            fstp dword ptr [ecx+14ch]
        }
    }
}
}
