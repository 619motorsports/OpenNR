#include "context_protocol_internal.h"
#include "runtime/rts.h"

namespace nr2003::network {

// Both DWORDs occupy the original image's virtual-only zero data.
std::uint32_t protected_mask_00f72118{};
std::uint32_t protected_fault_00f7212c{};

void __cdecl context_second_state2_005cdbe0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket->dispatch->state(socket) != 2 || context_receive_fault_005c40a0(context)) {
        copy_close_timeout(context);
        set_context_state_005c3480(context, 4);
        return;
    }
    if (context[0x24] != 0) {
        context_store(context, 0x26, 4u);
        copy_close_timeout(context);
        set_context_state_005c3480(context, 3);
        return;
    }
    flush_context_copy_005c3e60(context);
    context_add(context, 0x4E, 1);
    auto* protected_record = context + 0x5A;
    auto* lock = context + 0x66;
    lock_protected_005f5890(lock);
    auto bits = *context_load<std::uint32_t*>(context, 0x5A) ^ *context_load<std::uint32_t*>(context, 0x62);
    float value;
    std::memcpy(&value, &bits, 4);
    unlock_protected_005f58a0(lock);
    if (value == 0.0f) {
        if (context[0x23] != 0) {
            float replacement = 0.01f; // Original bits: 3C23D70A.
            lock_protected_005f5890(lock);
            bits = *context_load<std::uint32_t*>(context, 0x5E) ^ protected_mask_00f72118;
            // The original comparison is a DWORD comparison, not a float comparison.
            if (bits != *context_load<std::uint32_t*>(context, 0x5A)) {
                do { protected_fault_00f7212c = static_cast<std::uint32_t>(::rdtsc()); }
                while (protected_fault_00f7212c == 0);
            }
            if ((::rdtsc() & 0x3F) == 0)
                refill_key_004f68c0(protected_record, nullptr, context_load<void*>(context, 0x62), 4);
            xor_bytes_00425e80(protected_record, nullptr, context_load<void*>(context, 0x5A),
                &replacement, context_load<void*>(context, 0x62), 4);
            xor_bytes_00425e80(protected_record, nullptr, context_load<void*>(context, 0x5E),
                &protected_mask_00f72118, context_load<void*>(context, 0x5A), 4);
            if ((::rdtsc() & 0x3FF) == 0) {
                auto* moved = relocate_protected_0051c5d0(protected_record, nullptr, context_load<void*>(context, 0x62));
                context_store(context, 0x62, moved);
            }
            if ((::rdtsc() & 0x1FF) == 0) {
                auto* moved = relocate_protected_0051c5d0(protected_record, nullptr, context_load<void*>(context, 0x5A));
                context_store(context, 0x5A, moved);
            }
            if ((::rdtsc() & 0x7FF) == 0) {
                auto* moved = relocate_protected_0051c5d0(protected_record, nullptr, context_load<void*>(context, 0x5E));
                context_store(context, 0x5E, moved);
            }
            unlock_protected_005f58a0(lock);
        }
    } else {
        float jitter;
        const float jitter_scale = 0.001f; // Original bits at 006EA67C: 3A83126F.
        // Preserve the original x87 multiply before the float store.
        __asm {
            push 0
            call random_uniform_005f56b0
            add esp, 4
            fmul jitter_scale
            fstp jitter
        }
        lock_protected_005f5890(lock);
        xor_bytes_00425e80(protected_record, nullptr, &value, context_load<void*>(context, 0x5A),
            context_load<void*>(context, 0x62), 4);
        unlock_protected_005f58a0(lock);
        float replacement;
        __asm {
            fld value
            fadd jitter
            fstp replacement
        }
        store_protected_float_0051c3f0(protected_record, nullptr, &replacement);
    }
    std::uint32_t length;
    socket = context_socket(context);
    while (socket->dispatch->receive(socket, &length)) {
        lock_protected_005f5890(lock);
        bits = *context_load<std::uint32_t*>(context, 0x5A) ^ *context_load<std::uint32_t*>(context, 0x62);
        std::memcpy(&value, &bits, 4);
        unlock_protected_005f58a0(lock);
        bool accept = value == 0.0f;
        if (!accept) {
            lock_protected_005f5890(lock);
            bits = *context_load<std::uint32_t*>(context, 0x5A) ^ *context_load<std::uint32_t*>(context, 0x62);
            float threshold;
            std::memcpy(&threshold, &bits, 4);
            unlock_protected_005f58a0(lock);
            // An unordered x87 comparison rejects the packet.
            __asm {
                push 0
                call random_uniform_005f56b0
                fld threshold
                fcompp
                add esp, 4
                fnstsw ax
                test ah, 5
                setnp accept
            }
        }
        if (accept) {
            const auto divisor = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 10) / 2;
            context_add(context, 0x3E, 1);
            __asm {
                mov ecx, context
                fild divisor
                fdivr dword ptr [ecx + 4Ah]
                fsubr dword ptr [ecx + 4Ah]
                fiadd dword ptr [ecx + 4Eh]
                mov dword ptr [ecx + 4Eh], 0
                fstp dword ptr [ecx + 4Ah]
            }
            if (decode_context_packet_005ce720(context)) process_context_packet_005cea70(context);
        }
        socket = context_socket(context);
    }
}

}
