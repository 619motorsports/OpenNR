#pragma once
#include <cstdint>

namespace nr2003::core {
using PhysicalModelVisitor=void* (__cdecl*)(void*);
std::uint32_t __fastcall visit_other_model_payloads_00578e20(void*,void*,PhysicalModelVisitor);
}
