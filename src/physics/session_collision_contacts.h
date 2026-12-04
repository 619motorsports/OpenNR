#pragma once

#include <cstdint>

namespace nr2003::physics {

// Main contact leaves. The reaction's modified flag returns in AL.
int __cdecl locate_model_contact_region_0054a710(std::uint32_t, const void*);
std::uint32_t __cdecl contact_region_material_00547dd0(std::uint32_t);
void __cdecl queue_model_contact_0054a760(void*, float, std::uint32_t, std::uint32_t,
                                         const void*, const void*, const void*, const void*,
                                         std::uint32_t, float, void*, const void*);
void __cdecl dispatch_model_contact_0054a8d0(void*, std::uint32_t, bool);
bool __cdecl apply_contact_reaction_0054aa20(std::uint32_t, void*, void*, int);

// Server equivalents.
int __cdecl locate_model_contact_region_0054a220(std::uint32_t, const void*);
std::uint32_t __cdecl contact_region_material_005478e0(std::uint32_t);
void __cdecl queue_model_contact_0054a270(void*, float, std::uint32_t, std::uint32_t,
                                         const void*, const void*, const void*, const void*,
                                         std::uint32_t, float, void*, const void*);
void __cdecl dispatch_model_contact_0054a3e0(void*, std::uint32_t, bool);
bool __cdecl apply_contact_reaction_0054a530(std::uint32_t, void*, void*, int);

} // namespace nr2003::physics
