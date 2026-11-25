#include "session_model_type_tree.h"
#include "crt_startup.h"

namespace nr2003::core {
// Main 00547D40, 69 bytes. The fixed buffer contains 192 cells, each 24 bytes.
SessionModelTypeNode* __cdecl initialize_session_model_type_pool_00547d40() {
    return model_type_pool::initialize(session_model_type_pool_storage_00bef728);
}

// Main 00547D30, ten bytes; 00547D90, twelve bytes; 00547DA0, one byte.
std::int32_t __cdecl start_session_model_type_pool_00547d30() {
    initialize_session_model_type_pool_00547d40();
    return register_session_model_type_pool_exit_00547d90();
}
std::int32_t __cdecl register_session_model_type_pool_exit_00547d90() {
    return register_exit_006c4f40(finish_session_model_type_pool_00547da0);
}
__declspec(noinline) void __cdecl finish_session_model_type_pool_00547da0() {
}

// Main 00547DB0 / 00547DC0 bind the pool without initializing it again.
void __cdecl start_session_model_type_pool_binding_00547db0() {
    bind_session_model_type_pool_00547dc0();
}
void __cdecl bind_session_model_type_pool_00547dc0() {
    *reinterpret_cast<std::uint8_t* volatile*>(session_model_type_pool_00bf39d4) =
        session_model_type_pool_storage_00bef728;
}
}
