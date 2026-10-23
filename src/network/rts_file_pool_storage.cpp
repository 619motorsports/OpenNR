#include "rts_runtime_file_lifecycle.h"
namespace nr2003::network {
// rts.dll 1003BD80..1003BDE3. Twenty packed five-byte records; next BYTE is separate.
alignas(4) std::uint8_t rts_file_pool_1003bd80[100]{};
}
