#include "../platform/msvc_alias.h"
#include "worker_reference_lifetime.h"

#if defined(_WIN32) && (!defined(__clang__) || !defined(__i386__))
#error Worker lifetime providers require Clang i686 Windows.
#endif

#ifdef _WIN32
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
__declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
__declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
}
#endif

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(long) == 4), "");

namespace nr2003::network {

void* WorkerChannelManagerView::acquire_worker_channel_00664af0(void*) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto* const lock = reinterpret_cast<void*>(base + 8u);
#ifdef _WIN32
    EnterCriticalSection(lock);
    const auto channel = *reinterpret_cast<const volatile std::uint32_t*>(base + 0x5cu);
    if (channel != 0)
        InterlockedIncrement(reinterpret_cast<volatile long*>(channel + 4u));
#else
    EnterCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(lock));
    const auto channel = *reinterpret_cast<const volatile std::uint32_t*>(base + 0x5cu);
    if (channel != 0)
        InterlockedIncrement(reinterpret_cast<volatile LONG*>(static_cast<std::uintptr_t>(channel) + 4u));
#endif
    const auto* const homes = static_cast<const volatile std::uint32_t*>(__builtin_frame_address(0)) + 2;
    const auto output = homes[0];
    *reinterpret_cast<volatile std::uint32_t*>(output) = channel;
#ifdef _WIN32
    LeaveCriticalSection(lock);
#else
    LeaveCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(lock));
#endif
    return reinterpret_cast<void*>(output);
}

void WorkerConnectionView::replace_worker_connection_0066bed0(void*, std::uint32_t) {
    const auto* const homes = static_cast<const volatile std::uint32_t*>(__builtin_frame_address(0)) + 2;
    const auto next = homes[0];
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto current = *reinterpret_cast<const volatile std::uint32_t*>(base);
    if (current != next) {
#ifdef _WIN32
        if (current != 0 && InterlockedDecrement(reinterpret_cast<volatile long*>(current + 4u)) <= 0) {
#else
        if (current != 0 && InterlockedDecrement(reinterpret_cast<volatile LONG*>(static_cast<std::uintptr_t>(current) + 4u)) <= 0) {
#endif
            const auto table = *reinterpret_cast<const volatile std::uint32_t*>(current);
            using Delete = void (__attribute__((thiscall)) *)(void*, std::uint32_t);
            const auto dispose = reinterpret_cast<Delete>(
                *reinterpret_cast<const volatile std::uint32_t*>(table));
            dispose(reinterpret_cast<void*>(current), 1u);
        }
        if (next != 0)
#ifdef _WIN32
            InterlockedIncrement(reinterpret_cast<volatile long*>(next + 4u));
#else
            InterlockedIncrement(reinterpret_cast<volatile LONG*>(static_cast<std::uintptr_t>(next) + 4u));
#endif
        const auto flag = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
        *reinterpret_cast<volatile std::uint32_t*>(base) = next;
        *reinterpret_cast<volatile std::uint8_t*>(base + 0x2170u) = flag;
        *reinterpret_cast<volatile std::uint32_t*>(base + 0x2180u) = 1;
    } else {
        const auto flag = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
        *reinterpret_cast<volatile std::uint32_t*>(base + 0x2180u) = 1;
        *reinterpret_cast<volatile std::uint8_t*>(base + 0x2170u) = flag;
    }
}

}
