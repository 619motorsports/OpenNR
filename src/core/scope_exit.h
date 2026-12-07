#pragma once

#include <utility>

namespace nr {

template <class Fn>
struct ScopeExit {
    Fn fn;
    ~ScopeExit() { fn(); }
};

template <class Fn>
inline ScopeExit<Fn> make_scope_exit(Fn&& fn) {
    return ScopeExit<Fn>{std::forward<Fn>(fn)};
}

} // namespace nr
