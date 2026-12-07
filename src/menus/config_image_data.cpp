#include "../platform/msvc_alias.h"
#include <cstddef>

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr2003::menus::config {
using Initializer = void(__cdecl*)();
#define CONFIG_ENTRY(Function) void __cdecl Function();
#define CONFIG_DESCRIPTOR(Name, Entry, ...) CONFIG_ENTRY(register_##Name##_##Entry)
#define CONFIG_EMPTY CONFIG_DESCRIPTOR
#include "config_descriptors.inc"
#undef CONFIG_EMPTY
#undef CONFIG_DESCRIPTOR
#undef CONFIG_ENTRY
void __cdecl initialize_onexit_vector_00424a97();
void __cdecl initialize_stream_table_004255a9();
void __cdecl initialize_multibyte_0042ba2f();
void __cdecl register_pointer_snapshot_00423b30();
void __cdecl register_startup_float_00419ad0();
void __cdecl register_shared_exit_first_00416a10();
void __cdecl initialize_config_exit_tree_00417890();
void __cdecl register_shared_exit_second_00418de0();
void __cdecl register_loader_exit_0041c600();

#pragma bss_seg(push, config_zeroes, ".bss$CF")
// config.exe .data zero tail: 00437000..00448597.
alignas(4096) unsigned char config_zero_state_00437000[0x11598];
#pragma bss_seg(pop, config_zeroes)

// File-backed zero windows. The descriptor nodes between them have separate owners.
#pragma section(".data$CS", read, write)
__declspec(allocate(".data$CS")) alignas(4) unsigned char config_runtime_zero_00436618[0x674]{};
#pragma section(".data$CU", read, write)
__declspec(allocate(".data$CU")) alignas(4) unsigned char config_indices_zero_00436d98[0x268]{};

#pragma data_seg(push, config_trilist_name, ".data$CT")
char trilist_descriptor_name_004327e8[] = "TriListDescriptor";
#pragma data_seg(pop, config_trilist_name)

#pragma data_seg(push, config_geometry_name, ".data$CG")
char geometry_descriptor_name_00432814[] = "GeometryDescriptor";
#pragma data_seg(pop, config_geometry_name)

#pragma data_seg(push, config_cpp_initializers, ".data$CI")
// Config 00432000..004320B7. The stream starts with a null slot.
Initializer volatile crt_cpp_initializers_00432000[46] = {
    nullptr,
#define CONFIG_ENTRY(Function) &Function,
#define CONFIG_DESCRIPTOR(Name, Entry, ...) CONFIG_ENTRY(register_##Name##_##Entry)
#define CONFIG_EMPTY CONFIG_DESCRIPTOR
#include "config_descriptors.inc"
#undef CONFIG_EMPTY
#undef CONFIG_DESCRIPTOR
#undef CONFIG_ENTRY
    &register_shared_exit_first_00416a10,
    &initialize_config_exit_tree_00417890,
    &register_shared_exit_second_00418de0,
    &register_startup_float_00419ad0,
    &register_loader_exit_0041c600,
    &register_pointer_snapshot_00423b30,
};
#pragma data_seg(pop, config_cpp_initializers)

#pragma data_seg(push, config_c_initializers, ".data$CK")
// config.exe 004320BC..004320CB: four words consumed by 00425553.
Initializer volatile crt_c_initializers_004320bc[4] = {
    nullptr,
    &initialize_onexit_vector_00424a97,
    &initialize_stream_table_004255a9,
    &initialize_multibyte_0042ba2f,
};
#pragma data_seg(pop, config_c_initializers)

// Storage fields describe relocations, not a recovered FILE class.
struct ConfigInlineStreamStorage {
    unsigned char* pointer_00;
    unsigned int word_04;
    unsigned char* pointer_08;
    unsigned int words_0c[0x274 / 4];
};
NR_ASSERT_LAYOUT_32((sizeof(unsigned int) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(ConfigInlineStreamStorage, pointer_08) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(ConfigInlineStreamStorage, words_0c) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(ConfigInlineStreamStorage) == 0x280), "");

#pragma data_seg(push, config_inline_streams, ".data$CL")
// 00433370..004335EF. Both pointers initially address 00447580.
ConfigInlineStreamStorage volatile config_inline_stream_storage_00433370 = {
    config_zero_state_00437000 + 0x10580,
    0,
    config_zero_state_00437000 + 0x10580,
    {
        0x101, 0, 0, 0x1000, 0,
        0, 0, 0, 2, 1, 0, 0, 0,
        0, 0, 0, 2, 2, 0, 0, 0,
    },
};
#pragma data_seg(pop, config_inline_streams)

#pragma section(".rdata$CO", read)
// Native float32 bits 3F800000 at 0042F850. No intervening bytes are owned here.
__declspec(allocate(".rdata$CO")) extern const float startup_float_numerator_0042f850 = 1.0f;
#pragma section(".rdata$CP", read)
// Native float32 bits 400CCCCD at 0042F858, represented exactly by this binary literal.
__declspec(allocate(".rdata$CP")) extern const float startup_float_divisor_0042f858 = 0x1.19999ap+1f;
}
