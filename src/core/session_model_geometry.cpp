#include "session_model_geometry.h"
#include "embedded_car_interface.h"
#include "game_server_track_initialize.h"
#include "model_frame_lookups.h"
#include "protected_integer_lifecycle_internal.h"
#include "physics/track_coordinates.h"
#include "menus/audio_root.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include <intrin.h>
#pragma intrinsic(_AddressOfReturnAddress)
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

// 16 normal rows, four writable wheel rows, and the four selected wheel radii.
std::uint32_t session_contact_rows_00724b30[104] = {
    0x3feb851f, 0x00000000, 0xbce2eb1c, 0x3e85a1cb, 0x3e99999a,
    0x3fc5e354, 0x3f266666, 0xba51b720, 0x3e9d2f1b, 0x3e4ccccd,
    0x3fc5e354, 0xbf266666, 0xba51b720, 0x3e9d2f1b, 0x3e4ccccd,
    0x3f3c6a7f, 0x3f147ae1, 0x3d9a0275, 0x3ec41893, 0x00000000,
    0x3f3c6a7f, 0xbf147ae1, 0x3d9a0275, 0x3ec41893, 0x00000000,
    0xbe7ae148, 0x3ee24dd3, 0x3e7765fe, 0x3f056042, 0x00000000,
    0xbe7ae148, 0xbee24dd3, 0x3e7765fe, 0x3f056042, 0x00000000,
    0xbf8d4fdf, 0x3f2fdf3b, 0xbd31c433, 0x3e8d4fdf, 0x00000000,
    0xbf8d4fdf, 0xbf2fdf3b, 0xbd31c433, 0x3e8d4fdf, 0x00000000,
    0xbe51eb85, 0x3ecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbe51eb85, 0xbecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbf972b02, 0x3ecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbf972b02, 0xbecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbff18937, 0x00000000, 0x3e3c6a7f, 0x3ecc49ba, 0x00000000,
    0xc026d917, 0x3ee3d70a, 0x3e1cac08, 0x3eac8b44, 0x3f000000,
    0xc026d917, 0xbee3d70a, 0x3e1cac08, 0x3eac8b44, 0x3f000000,
    0x3fbac083, 0x3f008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0x3fbac083, 0xbf008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0xbfbac083, 0x3f008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0xbfbac083, 0xbf008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0x3f066666, 0x3f066666, 0x3f066666, 0x3f066666,
};

// Server 0056E870 reads one slot using the live track direction.
std::uint32_t __thiscall TrackInitialGeometry::bank_0056e870(std::uint32_t index) {
    using core::integer_lifecycle_detail::word;
    const auto direction = word<std::int32_t>(server_zero_state_00760000, 0x00bdce50 - 0x00760000);
    if (direction < 0) {
        if (index <= 3u) index ^= 1u;
    } else if (direction == 0 && (index == 0 || index == 2)) {
        ++index;
    }
    // word adds the receiver and offset as unsigned 32-bit integers.
    return word(this, 0x4cu + index * 4u);
}

// Server 0056E870 followed by the directory lookup.
void* session_model_bank_record(void* geometry, std::uint32_t wheel) {
    using core::integer_lifecycle_detail::word;
    const auto direction = word<std::int32_t>(server_zero_state_00760000, 0x00bdce50 - 0x00760000);
    if (direction < 0 && wheel < 4) wheel ^= 1;
    else if (direction == 0 && (wheel == 0 || wheel == 2)) ++wheel;
    return track_initial_banks_00733368.records[word(geometry, 0x4c + wheel * 4u)];
}

// Server 00578990 publishes each attachment before enabling it.
void __fastcall attach_selected_session_model_00578990(
    void* bank, void*, std::uint32_t index, void* selected, const void* parts) {
    using core::integer_lifecycle_detail::word;
    word(bank, 0x9938) = index;
    word<void*>(bank, 0x993c) = selected;
    word<std::uint8_t>(selected, 0x5a) = 1;
    for (std::uint32_t i = 0; i != 5; ++i) {
        void* const part = word<void*>(const_cast<void*>(parts), i * 4u);
        word<void*>(bank, 0x9940 + i * 4u) = part;
        word<std::uint8_t>(part, 0x5a) = 1;
    }
}

// Server 005F5AB0 starts the first divide before writing the four inputs.
// Later divisors are reloaded from their original homes.
__declspec(noinline) void* __cdecl initialize_model_reciprocals_005f5ab0(
    void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    void* object;
    __asm {
        mov esi, homes
        fld dword ptr session_one_006e87d8
        fdiv dword ptr [esi+4]
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        mov [eax+178h], ecx
        mov ecx, [esi+0ch]
        mov [eax+17ch], edx
        mov edx, [esi+10h]
        mov dword ptr [eax+1a0h], 1
        mov [eax+180h], ecx
        mov [eax+184h], edx
        fstp dword ptr [eax+188h]
        fld dword ptr session_one_006e87d8
        fdiv dword ptr [esi+8]
        fstp dword ptr [eax+18ch]
        fld dword ptr session_one_006e87d8
        fdiv dword ptr [esi+0ch]
        fstp dword ptr [eax+190h]
        fld dword ptr session_one_006e87d8
        fdiv dword ptr [esi+10h]
        fstp dword ptr [eax+194h]
        mov object, eax
    }
    return object;
}
}
#endif

#define MODEL_HALF SESSION_MODEL_PROFILE(track_half_006ea44c, session_half_006e944c)
#define MODEL_ONE SESSION_MODEL_PROFILE(track_one_006e97d8, session_one_006e87d8)
#define GEOMETRY_DIVIDEND SESSION_MODEL_PROFILE(session_geometry_dividend_006ee5e8, session_geometry_dividend_006ed5e8)
#define FRAME_CHANNEL SESSION_MODEL_PROFILE(model_frame_channel_00579e80, model_frame_channel_00579990)

namespace SESSION_MODEL_NAMESPACE {
using U=std::uint32_t;
using core::integer_lifecycle_detail::word;
#if !defined(NR2003_SERVER_FOREGROUND)
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using menus::audio_percent_scale_006ea4a4;
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
void* session_model_bank_record(void* geometry, U wheel) {
    auto* const banks = reinterpret_cast<TrackInitialGeometry*>(geometry);
    return track_initial_banks_00734368.records[banks->bank_0056ed60(wheel)];
}
#endif

// Main and Server 00433B40. Each row reads its bank twice.
__declspec(noinline) void __cdecl write_session_model_geometry_rows_00433b40(void*,U,U) {
    volatile U* homes;
    __asm {lea eax,[ebp+8]
        mov homes,eax}
    const U context=homes[1],kind=homes[2];
    auto* base=reinterpret_cast<std::uint8_t*>(homes[0]);
    auto* geometry=word<void*>(SESSION_MODEL_PROFILE(car_configuration_map_00725ab8, car_configuration_map_00724ab8),(kind+context*6u)*4u);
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
                fmul dword ptr MODEL_HALF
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
                fld dword ptr MODEL_ONE
                fsub dword ptr [ecx+48h]
                fmul dword ptr [ecx+38h]
                fchs
                fstp dword ptr [edx+140h]
                fld dword ptr [ecx+40h]
                fmul dword ptr MODEL_HALF
                fst dword ptr [edx+144h]
            }
            if(index==3) {
                __asm {mov edx,output
                    fchs
                    fstp dword ptr [edx+144h]}
            }else{__asm fstp st(0)}
        }
        const void* scale=index<2
            ? static_cast<const void*>(&SESSION_MODEL_PROFILE(session_geometry_scale_006ee5e4, session_geometry_scale_006ed5e4))
            : static_cast<const void*>(&SESSION_MODEL_PROFILE(audio_percent_scale_006ea4a4, session_percent_006e94a4));
        // Consume the unrounded x87 return before writing the native float scratch word.
        __asm {
            push 1
            push 12h
            call FRAME_CHANNEL
            fdivr dword ptr GEOMETRY_DIVIDEND
            add esp,8
            mov eax,scale
            fsubr dword ptr [eax]
            mov eax,context_home
            fstp dword ptr [eax]
        }
        const void* first=session_model_bank_record(geometry,index);
        __asm {
            mov eax,context_home
            fld dword ptr [eax]
            mov ecx,geometry
            fadd dword ptr [ecx+5ch]
            mov edx,first
            fsub dword ptr [edx+8]
            fchs
            mov ecx,output
            fstp dword ptr [ecx+148h]
        }
        const void* second=session_model_bank_record(geometry,index);
        __asm {
            mov edx,second
            fld dword ptr [edx+8]
            mov ecx,output
            fstp dword ptr [ecx+14ch]
        }
    }
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Keep these definitions after the inline asm so MSVC uses memory operands.
const std::uint32_t session_one_006e87d8 = 0x3f800000;
const std::uint32_t session_four_006e8804 = 0x40800000;
const std::uint32_t session_half_006e944c = 0x3f000000;
const std::uint32_t session_zero_006e9454 = 0;
const std::uint32_t session_percent_006e94a4 = 0x3c23d70a;
const std::uint32_t session_five_006e9514 = 0x40a00000;
const std::uint32_t session_mass_bias_006ed508 = 0x42b40000;
const std::uint32_t session_height_divisor_006ed4e4 = 0x421d7ae1;
const std::uint32_t session_contact_margin_006ed5dc = 0x3e28f5c3;
const std::uint32_t session_response_baseline_006ed5e0 = 0x41900000;
const std::uint32_t session_geometry_scale_006ed5e4 = 0xbc23d70a;
const std::uint32_t session_geometry_dividend_006ed5e8 = 0x457a5000;
const double session_plane_norm_006ed600 = 41.0;
const std::int32_t session_contact_parts_006ed520[16] =
    {4, 0, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 2, 3};
}
#else
namespace nr2003::core {
// Keep these definitions after the inline asm so MSVC uses memory operands.
const std::uint32_t session_geometry_scale_006ee5e4 = 0xbc23d70a;
const std::uint32_t session_geometry_dividend_006ee5e8 = 0x457a5000;
const std::uint32_t session_mass_bias_006ee508 = 0x42b40000;
const std::uint32_t session_height_divisor_006ee4e4 = 0x421d7ae1;
const std::uint32_t session_contact_margin_006ee5dc = 0x3e28f5c3;
const double session_plane_norm_006ee600 = 41.0;
const std::int32_t session_contact_parts_006ee520[16] =
    {4, 0, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 2, 3};

// Sixteen normal rows, four writable wheel rows, and four selected wheel radii.
std::uint32_t session_contact_rows_00725b30[104] = {
    0x3feb851f, 0x00000000, 0xbce2eb1c, 0x3e85a1cb, 0x3e99999a,
    0x3fc5e354, 0x3f266666, 0xba51b720, 0x3e9d2f1b, 0x3e4ccccd,
    0x3fc5e354, 0xbf266666, 0xba51b720, 0x3e9d2f1b, 0x3e4ccccd,
    0x3f3c6a7f, 0x3f147ae1, 0x3d9a0275, 0x3ec41893, 0x00000000,
    0x3f3c6a7f, 0xbf147ae1, 0x3d9a0275, 0x3ec41893, 0x00000000,
    0xbe7ae148, 0x3ee24dd3, 0x3e7765fe, 0x3f056042, 0x00000000,
    0xbe7ae148, 0xbee24dd3, 0x3e7765fe, 0x3f056042, 0x00000000,
    0xbf8d4fdf, 0x3f2fdf3b, 0xbd31c433, 0x3e8d4fdf, 0x00000000,
    0xbf8d4fdf, 0xbf2fdf3b, 0xbd31c433, 0x3e8d4fdf, 0x00000000,
    0xbe51eb85, 0x3ecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbe51eb85, 0xbecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbf972b02, 0x3ecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbf972b02, 0xbecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbff18937, 0x00000000, 0x3e3c6a7f, 0x3ecc49ba, 0x00000000,
    0xc026d917, 0x3ee3d70a, 0x3e1cac08, 0x3eac8b44, 0x3f000000,
    0xc026d917, 0xbee3d70a, 0x3e1cac08, 0x3eac8b44, 0x3f000000,
    0x3fbac083, 0x3f008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0x3fbac083, 0xbf008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0xbfbac083, 0x3f008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0xbfbac083, 0xbf008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0x3f066666, 0x3f066666, 0x3f066666, 0x3f066666,
};
}
#endif
