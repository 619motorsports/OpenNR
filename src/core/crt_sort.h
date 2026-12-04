#pragma once

#include <cstddef>

namespace nr2003::core {
using CrtSortCompare = int (__cdecl*)(const void*, const void*);

void __cdecl crt_qsort_006c5fad(void*, std::size_t, std::size_t, CrtSortCompare);
}

namespace nr2003::server {
void __cdecl crt_qsort_006c5abd(void*, std::size_t, std::size_t, core::CrtSortCompare);
}
