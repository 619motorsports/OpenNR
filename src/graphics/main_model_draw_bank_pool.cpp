#include "main_model_draw_banks.h"
#include "core/crt_startup.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
namespace model_bank_pool_detail {
static volatile std::uint32_t& word(std::uintptr_t p) { return *reinterpret_cast<volatile std::uint32_t*>(p); }
}
using namespace model_bank_pool_detail;

// Main004F0130..004F0139. Register after the actual pool initializer returns.
std::int32_t __cdecl start_model_bank_parent_pool_004f0130() {
    initialize_model_bank_parent_pool_004f0140();
    return register_model_bank_parent_exit_004f0190();
}

// Main004F0140..004F018B. Header20 plus322 records of48 bytes; the final record is a sentinel.
void __cdecl initialize_model_bank_parent_pool_004f0140() {
    const auto header = reinterpret_cast<std::uintptr_t>(core::parent_record_pool_header_00a6c268);
    auto cursor = header + 20u;
    std::uint32_t stride = 48;
    word(header + 8u) = cursor;
    word(header + 12u) = 0x3C60;
    word(header + 16u) = stride;
    do {
        word(cursor) = cursor + stride;
        stride = word(header + 16u);
        cursor += stride;
    } while (cursor < header + 20u + 0x3C60u);
    const auto tail = cursor - stride;
    word(tail) = 0;
    const auto first = word(header + 8u);
    word(header) = first;
    word(header + 4u) = tail;
}

// Main004F0190..004F019B. Preserve the full registration result.
std::int32_t __cdecl register_model_bank_parent_exit_004f0190() {
    return core::register_exit_006c4f40(finalize_model_bank_parent_pool_004f01a0);
}

// Main004F01A0 is exactly RET; no destructor work exists in native code.
__declspec(naked) void __cdecl finalize_model_bank_parent_pool_004f01a0() { __asm _emit 0xC3 }

// Main004F01B0..004F01B4. Reuse the canonical publication provider.
void __cdecl publish_model_bank_parent_pool_004f01b0() {
    core::publish_parent_record_pool_004f01c0();
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
