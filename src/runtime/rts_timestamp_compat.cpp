#include "rts_timestamp.h"

extern "C" {
std::uint64_t(__cdecl *_imp__rdtsc)() = &rts_timestamp_10012f00;
}
