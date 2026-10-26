#include "rts_profile.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

namespace nr::physics {
// RTS 10010960: the original public profile word becomes the saved head anchor.
std::uint8_t __cdecl rts_defer_profile_10010960(nr2003::core::SeriesProfileValue*) {
    using persistent_detail::Word;
    auto* const homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto profile = homes[0];
    if (profile == 0)
        return 0;
    const auto section = reinterpret_cast<const Word*>(profile + 8u)->value;
    const auto name = reinterpret_cast<const Word*>(profile + 12u)->value;
    if (rts_valid_profile_name_100108b0(reinterpret_cast<const char*>(section)) == 0)
        return 0;
    if (rts_valid_profile_name_100108b0(reinterpret_cast<const char*>(name)) == 0)
        return 0;
    auto anchor = reinterpret_cast<std::uintptr_t>(rts_profile_deferred_head_10010340());
    auto node = reinterpret_cast<const Word*>(anchor)->value;
    homes[0] = anchor;
    std::uint32_t previous = 0;
    if (node != 0) {
        do {
            const auto node_id = reinterpret_cast<const Word*>(node + 4u)->value;
            const auto profile_id = reinterpret_cast<const Word*>(profile + 4u)->value;
            const auto difference = node_id - profile_id;
            bool before = (difference & 0x80000000u) != 0;
            if (!before) {
                if (difference != 0)
                    break;
                const auto current_section = reinterpret_cast<const Word*>(node + 8u)->value;
                auto order = rts_compare_profile_names_100180e0(
                    reinterpret_cast<const char*>(current_section), reinterpret_cast<const char*>(section));
                before = order < 0;
                if (!before) {
                    if (order > 0)
                        break;
                    const auto current_name = reinterpret_cast<const Word*>(profile + 12u)->value;
                    const auto node_name = reinterpret_cast<const Word*>(node + 12u)->value;
                    order = rts_compare_profile_names_100180e0(
                        reinterpret_cast<const char*>(node_name), reinterpret_cast<const char*>(current_name));
                    before = order < 0;
                    if (order > 0)
                        break;
                }
            }
            if (before)
                previous = node;
            node = reinterpret_cast<const Word*>(node + 30u)->value;
        } while (node != 0);
        if (previous == 0)
            anchor = homes[0];
    }
    if (previous == 0) {
        const auto next = reinterpret_cast<const Word*>(anchor)->value;
        reinterpret_cast<Word*>(profile + 30u)->value = next;
        reinterpret_cast<Word*>(anchor)->value = profile;
    } else {
        const auto next = reinterpret_cast<const Word*>(previous + 30u)->value;
        reinterpret_cast<Word*>(previous + 30u)->value = profile;
        reinterpret_cast<Word*>(profile + 30u)->value = next;
    }
    return 1;
}
}
