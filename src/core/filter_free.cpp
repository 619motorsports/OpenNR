#include "filter_startup.h"

namespace nr2003::core {

// NR2003.exe 004697D0..004697E1.
void __cdecl free_filter_004697d0(void* pointer) {
    if (pointer) memory_free_005cfccc(pointer);
}

}
