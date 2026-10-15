#pragma once

#include "rts_directory_change.h"

namespace nr::physics {

// Genuine unresolved native boundaries. DWORD results retain all EAX bits, including partial-AL callees.
std::uint32_t __cdecl rts_directory_raw_10005e50(std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10006330(std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005660(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005670(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005690(std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_100056b0(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005800(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005830(std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005850(std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005870(std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_100058a0(std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_100058c0(std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005a60(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005a80(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005a90(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005ad0(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005ae0(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10005b30(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10008360(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_directory_raw_10008420(std::uint32_t);
void __cdecl rts_directory_raw_10008430();

}
