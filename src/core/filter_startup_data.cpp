#include "filter_startup.h"

namespace nr2003::core {

FilterAllocator filter_allocator_00747b0c = crt_allocate_006c683a;
FilterDeallocator filter_deallocator_00747b10 = crt_free_006c6751;
const char* filter_names_00735828[2] = {filter_text_00735808, filter_text_00735814};
const char* filter_exclusion_names_00735858[2] = {filter_text_00735830, filter_text_00735840};
void* filters_008b82ac[2]{};
void* exclusion_filters_008b82e0[2]{};
const char filter_text_00735808[10] = {102, 105, 108, 116, 101, 114, 46, 114, 120, 0};
const char filter_text_00735814[18] = {102, 105, 108, 116, 101, 114, 95, 114, 101, 108, 97, 120, 101, 100, 46, 114, 120, 0};
const char filter_text_00735830[13] = {101, 120, 95, 102, 105, 108, 116, 101, 114, 46, 114, 120, 0};
const char filter_text_00735840[21] = {101, 120, 95, 102, 105, 108, 116, 101, 114, 95, 114, 101, 108, 97, 120, 101, 100, 46, 114, 120, 0};
const char filter_text_00735894[7] = {108, 97, 121, 111, 117, 116, 0};

}
