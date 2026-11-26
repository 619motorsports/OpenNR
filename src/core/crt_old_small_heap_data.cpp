#include "crt_error_text.h"
#include "crt_old_small_heap.h"

#pragma section(".data$00", read, write)
#pragma section(".data$01", read, write)
#pragma section(".data$02", read, write)
namespace nr2003::core {

extern "C" __declspec(allocate(".data$00")) CrtErrorRecord crt_error_table_0075da88[18] = {
    {2, crt_error_text_00700280},
    {8, crt_error_text_00700254},
    {9, crt_error_text_00700228},
    {10, crt_error_text_00700204},
    {16, crt_error_text_007001d8},
    {17, crt_error_text_007001a8},
    {18, crt_error_text_00700184},
    {19, crt_error_text_00700158},
    {24, crt_error_text_00700120},
    {25, crt_error_text_007000f8},
    {26, crt_error_text_007000c0},
    {27, crt_error_text_00700088},
    {28, crt_error_text_00700060},
    {120, crt_error_text_00700050},
    {121, crt_error_text_00700040},
    {122, crt_error_text_00700030},
    {252, crt_error_text_00758d60},
    {255, crt_error_text_00700020},
};
static_assert(sizeof(crt_error_table_0075da88) == 0x90);

__declspec(allocate(".data$01")) CrtOldSmallHeader crt_old_small_header_0075db18{
    &crt_old_small_header_0075db18,
    &crt_old_small_header_0075db18,
    crt_old_small_header_0075db18.pages,
    crt_old_small_header_0075db18.pages,
    reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(0xFFFFFFFFu)),
    reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(0xFFFFFFFFu)),
    {{0xF0, 0xF1}},
};

__declspec(allocate(".data$02")) CrtOldSmallHeader* crt_old_small_cursor_0075fb38 =
    &crt_old_small_header_0075db18;
std::uint32_t crt_old_small_empty_pages_00f9f4d0{};

}
