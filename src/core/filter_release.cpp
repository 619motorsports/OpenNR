#include "filter_startup.h"

namespace nr2003::core {

// NR2003.exe 00469990..004699A1.
void __cdecl release_filter_00469990(void* pointer) {
    if (pointer) memory_free_005cfccc(pointer);
}

}
