#include "session_transition.h"
#include "internet_client_fields.h"

namespace nr2003::network {

// NR2003.exe 00568C60..00568D04. The actual input word holds both temporary references.
__declspec(noinline) std::uint32_t __stdcall reset_session_snapshot_00568c60(void*) {
    struct Capture { void* record; void** holder; void* old; void* next; std::uint32_t raw; } volatile saved;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov saved.record, eax
        lea eax, [ebp + 8]
        mov saved.holder, eax
    }
    if (client_field<void*>(saved.record, 4) != nullptr) {
        saved.raw = clear_session_audio_holder_006c4980(saved.holder);
        saved.old = client_field<void*>(saved.record, 4);
        if (saved.old != client_field<void*>(saved.holder, 0)) {
            if (saved.old != nullptr) {
                const auto count = client_field<std::uint32_t>(saved.old, 4) - 1u;
                client_field<std::uint32_t>(saved.old, 4) = count;
                if (count == 0) {
                    using Destroy = std::uint32_t (__thiscall*)(void*, std::uint32_t);
                    auto* method = (*static_cast<void***>(saved.old))[0];
                    reinterpret_cast<Destroy>(method)(saved.old, 1);
                }
            }
            saved.next = client_field<void*>(saved.holder, 0);
            saved.raw = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(saved.next));
            client_field<void*>(saved.record, 4) = saved.next;
            if (saved.next != nullptr) ++client_field<std::uint32_t>(saved.next, 4);
        }
        __asm {
            mov eax, saved.raw
            mov ecx, saved.holder
            call release_session_audio_holder_006c4a00
            mov saved.raw, eax
        }
    }
    client_field<std::uint32_t>(saved.record, 0) = 0;
    client_field<std::uint32_t>(saved.record, 8) = 0;
    client_field<std::uint8_t>(saved.record, 0x15E) = 0;
    saved.raw = clear_session_object_holder_004ed0c0(saved.holder);
    saved.old = client_field<void*>(saved.record, 0x18E);
    if (saved.old != client_field<void*>(saved.holder, 0)) {
        if (saved.old != nullptr) {
            const auto count = client_field<std::uint32_t>(saved.old, 4) - 1u;
            client_field<std::uint32_t>(saved.old, 4) = count;
            if (count == 0) {
                using Destroy = std::uint32_t (__thiscall*)(void*, std::uint32_t);
                auto* method = (*static_cast<void***>(saved.old))[0];
                reinterpret_cast<Destroy>(method)(saved.old, 1);
            }
        }
        saved.next = client_field<void*>(saved.holder, 0);
        saved.raw = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(saved.next));
        client_field<void*>(saved.record, 0x18E) = saved.next;
        if (saved.next != nullptr) ++client_field<std::uint32_t>(saved.next, 4);
    }
    __asm {
        mov eax, saved.raw
        mov ecx, saved.holder
        call release_session_object_holder_004ed160
        mov saved.raw, eax
    }
    client_field<std::uint32_t>(saved.record, 0x186) = 0;
    client_field<std::uint32_t>(saved.record, 0x18A) = 0;
    return saved.raw;
}

}
