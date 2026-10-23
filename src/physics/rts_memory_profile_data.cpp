#include "rts_memory_profiles.h"

namespace nr::physics {
// RTS 1003EFE0: packed 46-byte unsigned profile.
RtsUnsignedProfile rts_pool_size_profile_1003efe0{};
// RTS 1002B4A8: complete native string.
char rts_pool_size_description_1002b4a8[18] = "default pool size";
// RTS 1002B4BC: complete native string.
char rts_pool_size_key_1002b4bc[9] = "PoolSize";
// RTS 1002B4C8: complete native string.
char rts_pool_size_section_1002b4c8[7] = "Memory";
// RTS 1003EF80: packed 46-byte unsigned profile.
RtsUnsignedProfile rts_empty_pools_profile_1003ef80{};
// RTS 1002B4D0: complete native string.
char rts_empty_pools_description_1002b4d0[30] = "max # of pools to leave empty";
// RTS 1002B4F0: complete native string.
char rts_empty_pools_key_1002b4f0[14] = "NumEmptyPools";
// RTS 1002B500: complete native string.
char rts_empty_pools_section_1002b500[7] = "Memory";
// RTS 1003EFB0: packed 46-byte unsigned profile.
RtsUnsignedProfile rts_block_size_profile_1003efb0{};
// RTS 1002B508: complete native string.
char rts_block_size_description_1002b508[43] = "max size before allocating separate block.";
// RTS 1002B534: complete native string.
char rts_block_size_key_1002b534[13] = "MaxBlockSize";
// RTS 1002B544: complete native string.
char rts_block_size_section_1002b544[7] = "Memory";
// RTS 1003DF00: packed 46-byte unsigned profile.
RtsUnsignedProfile rts_reserved_memory_profile_1003df00{};
// RTS 1002B584: complete native string.
char rts_reserved_memory_description_1002b584[51] = "amount of physical memory to leave for the system.";
// RTS 1002B5B8: complete native string.
char rts_reserved_memory_key_1002b5b8[18] = "minPhsyMemWontUse";
// RTS 1002B5CC: complete native string.
char rts_reserved_memory_section_1002b5cc[7] = "Memory";
// RTS 1002B60C: preserve the native signed-long format.
char rts_unsigned_format_1002b60c[4] = "%ld";
}
