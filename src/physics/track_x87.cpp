#include "track_initialization.h"

namespace nr::physics {

// NR2003.exe 0x006C6EA0 / 0x006C6DF0 / 0x006C6D40.
// Callers in track_segment_build.cpp now call standard C++ std::sqrt/std::cos/std::sin
// directly; keep these legacy void-declared symbols defined for link compatibility.
void __cdecl track_x87_006c6ea0() {}
void __cdecl track_x87_006c6df0() {}
void __cdecl track_x87_006c6d40() {}

} // namespace nr::physics
