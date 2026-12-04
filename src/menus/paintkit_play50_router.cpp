#include "paintkit_play50_router.h"

#include <cstring>
#include <iterator>

namespace nr2003::paintkit::play50 {
namespace {
using Receive = int (__thiscall*)(void*, Packet*, std::uint32_t*);

void deliver(void* receiver, Packet* packet, std::uint32_t& result) {
    const unsigned char* table;
    std::memcpy(&table, receiver, sizeof(table));
    Receive callback;
    std::memcpy(&callback, table + 8, sizeof(callback));
    callback(receiver, packet, &result);
}
} // namespace

// 10006700. Register the first ID even if the last word is zero.
int Router::subscribe(void* receiver, std::uint32_t first, std::uint32_t last) {
    for (auto id = first;; ++id) {
        registrations_.emplace(id, Delivery{receiver, true});
        if (id >= last) return 1;
    }
}

Router::Registrations::iterator Router::disable(Registrations::iterator entry) {
    if (depth_ == 0) return registrations_.erase(entry);
    entry->second.enabled = false;
    pendingRemoval_ = true;
    return std::next(entry);
}

// 10006810. The plugin loader removes all entries for an unloaded receiver.
void Router::forget(void* receiver) {
    for (auto it = registrations_.begin(); it != registrations_.end();) {
        if (it->second.receiver == receiver) it = disable(it);
        else ++it;
    }
}

// 100068E0. During a send, keep nodes in place until the outer send exits.
int Router::unsubscribe(void* receiver, std::uint32_t first, std::uint32_t last) {
    if (last == 0) last = first;
    const auto end = registrations_.upper_bound(last);
    for (auto it = registrations_.lower_bound(first); it != end;) {
        if (it->second.receiver == receiver) it = disable(it);
        else ++it;
    }
    return 1;
}

// 100069E0. Callbacks share one result word. Their return values are ignored.
std::uint32_t Router::send(Packet* packet) {
    ++depth_;
    auto first = registrations_.lower_bound(packet->id);
    // The stock branch leaves the increment in place when there is no successor.
    if (first == registrations_.end()) return 0;

    const auto end = registrations_.upper_bound(packet->id);
    // A missing ID can still call the first subscriber for a larger ID.
    const auto last = first == end ? first : std::prev(end);
    std::uint32_t result = 0;
    for (auto it = first;; ++it) {
        if (it->second.enabled) deliver(it->second.receiver, packet, result);
        if (it == last) break;
    }

    if (--depth_ == 0 && pendingRemoval_) {
        for (auto it = registrations_.begin(); it != registrations_.end();) {
            if (it->second.enabled) ++it;
            else it = registrations_.erase(it);
        }
        pendingRemoval_ = false;
    }
    return result;
}
} // namespace nr2003::paintkit::play50
