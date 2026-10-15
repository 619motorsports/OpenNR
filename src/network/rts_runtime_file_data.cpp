#include "rts_runtime_file_lifecycle.h"

namespace nr2003::network {

volatile std::uint8_t rts_file_started_1003bde4{};
void* volatile rts_file_log_handle_1003bdec{};
char rts_file_closing_message_1002b28c[17] = "CLOSING_LOG_FILE";

}
