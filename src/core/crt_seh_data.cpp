#include "crt_seh.h"

namespace nr2003::core {

// Main 0075CF10: native signature and three writable notification fields.
std::uint32_t crt_seh_notification_0075cf10[4]{0x19930520u, 0, 0, 0};

}
