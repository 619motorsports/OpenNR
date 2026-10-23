#include "rts_archive_manager.h"

namespace nr::physics {

// RTS 1003CA10..1003CED7: header DWORD and twenty packed 61-byte records.
alignas(4) std::uint8_t rts_archive_manager_1003ca10[1224]{};
static_assert(sizeof(rts_archive_manager_1003ca10) == 4 + 20 * 61);

}
