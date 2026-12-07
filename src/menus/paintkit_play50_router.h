#pragma once
#include "../platform/msvc_alias.h"

#include <cstdint>
#include <map>

namespace nr2003::paintkit::play50 {

struct Packet {
    std::uint32_t size;
    std::uint32_t id;
    std::uint32_t argumentCount;
};

class Router {
public:
    int subscribe(void* receiver, std::uint32_t first, std::uint32_t last);
    int unsubscribe(void* receiver, std::uint32_t first, std::uint32_t last);
    void forget(void* receiver);
    std::uint32_t send(Packet* packet);

private:
    struct Delivery {
        void* receiver;
        bool enabled;
    };
    using Registrations = std::multimap<std::uint32_t, Delivery>;
    Registrations registrations_;
    std::uint32_t depth_ = 0;
    bool pendingRemoval_ = false;

    Registrations::iterator disable(Registrations::iterator entry);
};

NR_ASSERT_LAYOUT_32((sizeof(Packet) == 12), "");

} // namespace nr2003::paintkit::play50
