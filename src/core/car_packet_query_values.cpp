#include "car_packet_queries.h"

namespace nr2003::core {
// Main 00555120,29 bytes. The native function captures the mode once.
std::uint32_t __cdecl car_packet_flag_00555120() {
    const auto mode=*reinterpret_cast<volatile std::uint32_t*>(car_query_flag_mode_00bf6ea0);
    return mode==5 || mode==6 || mode==7;
}
// Main 00555060,six bytes.
std::uint32_t __cdecl car_packet_mode_00555060() {
    return *reinterpret_cast<volatile std::uint32_t*>(car_query_mode_0074c97c);
}
// Main 005A2250,40 bytes. The third pending word has priority.
std::uint32_t __cdecl car_packet_convert_005a2250(std::uint32_t first,std::uint32_t second,std::uint32_t third) {
    if (third) return 1;
    if (!first) return 0;
    return 2u+(second!=0);
}
}
