#include "session_model_lifecycle.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define MODEL_SERVICE_IMAGE(main, server) server
namespace nr2003::server {
#else
#define MODEL_SERVICE_IMAGE(main, server) main
namespace nr2003::core {
#endif
// Main 00584DE0 / Server 005848F0 release the resource through slot one.
void __cdecl MODEL_SERVICE_IMAGE(release_session_model_record_00584de0,
                                 release_session_model_record_005848f0)(core::SessionModelRecord* record) {
    void* const resource = record->resource;
    if (resource != nullptr) {
        auto* table = *reinterpret_cast<void** volatile*>(resource);
        auto target = reinterpret_cast<void* volatile*>(table)[1];
        reinterpret_cast<void (__thiscall*)(void*)>(target)(resource);
        record->resource = nullptr;
    }
}

// Main 005867A0 / Server 005862B0 return one.
std::uint32_t __cdecl MODEL_SERVICE_IMAGE(begin_session_model_service_005867a0,
                                          begin_session_model_service_005862b0)() {
    return 1;
}

// Main 005867B0 / Server 005862C0 contain only RET.
void __cdecl MODEL_SERVICE_IMAGE(end_session_model_service_005867b0,
                                 end_session_model_service_005862c0)() {}
}

#undef MODEL_SERVICE_IMAGE
