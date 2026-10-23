#include "main_model_draw_dependencies.h"
#include "main_model_render_preparation.h"
#include "network/record_controller_finish.h"
#include "core/task_clock_math.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::graphics {
// Main 005ACD70, 82 bytes. Keep the event word pending through the reserve call.
void __cdecl record_model_draw_samples_005acd70(void* volatile model) {
    std::uint8_t* output;
    __asm {push 8
        call nr2003::network::begin_controller_event_00501870
        push 4
        call nr2003::network::reserve_controller_event_00501a20
        mov output,eax
        add esp,8}
    if(output) {
        const std::uint32_t source=reinterpret_cast<std::uint32_t>(model);
        *reinterpret_cast<volatile std::uint8_t*>(output)=*reinterpret_cast<volatile std::uint8_t*>(source+0x5B2);
        std::uint32_t cursor=source+0x119A;
        for(std::uint32_t i=1;i<4;++i,cursor+=4) {
            std::uint32_t value;
            __asm {mov eax,cursor
                fld dword ptr [eax]
                fmul dword ptr [nr2003::network::preparation_literal_006ee4d0]
                call nr2003::core::ftol_006c5018
                mov value,eax}
            *reinterpret_cast<volatile std::uint8_t*>(output+i)=static_cast<std::uint8_t>(value);
        }
    }
    nr2003::network::commit_controller_event_00501a40();
}
}
#pragma optimize("", on)
