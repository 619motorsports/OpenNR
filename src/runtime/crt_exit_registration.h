#pragma once

#include <cstdint>

namespace nr::runtime {

// Each DLL supplies its own heap, lock, and vector pointers.
template<auto Lock, auto Unlock, auto Size, auto Resize, class Callback>
__forceinline Callback append_exit(volatile Callback& callback, Callback*& beginValue, Callback*& endValue) {
    static_assert(sizeof(Callback) == 4);
    auto* volatile& begin = beginValue;
    auto* volatile& end = endValue;
    Lock();
    const auto capacity = Size(begin);
    auto* const oldBegin = begin;
    Callback volatile* position = end;
    const auto first = reinterpret_cast<std::uintptr_t>(oldBegin);
    const auto next = reinterpret_cast<std::uintptr_t>(position);
    if (capacity < next - first + sizeof(Callback)) {
        const auto requested = Size(oldBegin) + 16u;
        auto* const replacement = static_cast<Callback*>(Resize(begin, requested));
        if (!replacement) {
            Unlock();
            return nullptr;
        }
        const auto endAddress = reinterpret_cast<std::uintptr_t>(end);
        const auto beginAddress = reinterpret_cast<std::uintptr_t>(begin);
        const auto offset = static_cast<std::int32_t>(endAddress - beginAddress) >> 2;
        begin = replacement;
        auto* const newEnd = reinterpret_cast<Callback*>(
            reinterpret_cast<std::uintptr_t>(replacement) +
            static_cast<std::uint32_t>(offset) * sizeof(Callback));
        end = newEnd;
        position = newEnd;
    }
    const auto value = callback;
    *position = value;
    end = end + 1;
    Unlock();
    return value;
}

} // namespace nr::runtime
