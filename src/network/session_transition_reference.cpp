#include "session_transition.h"

namespace nr2003::network {

// NR2003.exe 006C4980..006C4988, nine bytes.
std::uint32_t __fastcall clear_session_audio_holder_006c4980(void** cell) {
    *static_cast<void* volatile*>(cell) = nullptr;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cell));
}

// NR2003.exe 004ED0C0..004ED0C8, nine bytes.
std::uint32_t __fastcall clear_session_object_holder_004ed0c0(void** cell) {
    *static_cast<void* volatile*>(cell) = nullptr;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(cell));
}

// NR2003.exe 006C4A00..006C4A15. The null path retains incoming EAX.
__declspec(naked) std::uint32_t __fastcall release_session_audio_holder_006c4a00(void**) {
    __asm {
        mov ecx, dword ptr [ecx]
        test ecx, ecx
        jz done
        mov eax, dword ptr [ecx + 4]
        dec eax
        mov dword ptr [ecx + 4], eax
        jnz done
        mov eax, dword ptr [ecx]
        push 1
        call dword ptr [eax]
    done:
        ret
    }
}

// NR2003.exe 004ED160..004ED175. The null path retains incoming EAX.
__declspec(naked) std::uint32_t __fastcall release_session_object_holder_004ed160(void**) {
    __asm {
        mov ecx, dword ptr [ecx]
        test ecx, ecx
        jz done
        mov eax, dword ptr [ecx + 4]
        dec eax
        mov dword ptr [ecx + 4], eax
        jnz done
        mov eax, dword ptr [ecx]
        push 1
        call dword ptr [eax]
    done:
        ret
    }
}

}
