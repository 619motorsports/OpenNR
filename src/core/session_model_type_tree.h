#pragma once
#include "../platform/msvc_alias.h"
#include <cstdint>

namespace nr2003::core {
struct SessionModelTypeNode {
    SessionModelTypeNode* volatile first;
    SessionModelTypeNode* volatile second;
    volatile std::uint32_t mode,index,threshold,result;
    void __thiscall configure_004347b0(SessionModelTypeNode*,SessionModelTypeNode*,std::uint32_t,std::uint32_t,std::uint32_t);
    SessionModelTypeNode* __thiscall destroy_004347e0(std::uint32_t);
    std::uint32_t __thiscall evaluate_00547e20(const float*);
};
NR_ASSERT_LAYOUT_32((sizeof(SessionModelTypeNode)==24), "");

namespace model_type_pool {

inline SessionModelTypeNode* initialize(std::uint8_t* storage) {
    auto* metadata = reinterpret_cast<volatile std::uintptr_t*>(storage);
    auto cursor = reinterpret_cast<std::uintptr_t>(storage) + 16;
    std::uintptr_t stride = sizeof(SessionModelTypeNode);
    metadata[1] = cursor;
    metadata[2] = 0x1200;
    metadata[3] = stride;
    const auto end = cursor + 0x1200;
    do {
        *reinterpret_cast<volatile std::uintptr_t*>(cursor) = cursor + stride;
        stride = metadata[3];
        cursor += stride;
    } while (cursor < end);
    *reinterpret_cast<volatile std::uintptr_t*>(cursor - stride) = 0;
    const auto first = metadata[1];
    metadata[0] = first;
    return reinterpret_cast<SessionModelTypeNode*>(first);
}

} // namespace model_type_pool

void __cdecl clear_server_model_types_00434730();
void __cdecl release_session_model_type_nodes_00433970(SessionModelTypeNode**,std::int32_t);
SessionModelTypeNode* __cdecl take_session_model_type_node_00547e60(std::uint32_t);
void __cdecl return_session_model_type_node_00547e80(SessionModelTypeNode*,std::uint32_t);
std::int32_t __cdecl start_session_model_type_pool_00547d30();
SessionModelTypeNode* __cdecl initialize_session_model_type_pool_00547d40();
std::int32_t __cdecl register_session_model_type_pool_exit_00547d90();
void __cdecl finish_session_model_type_pool_00547da0();
void __cdecl start_session_model_type_pool_binding_00547db0();
void __cdecl bind_session_model_type_pool_00547dc0();
// Views into the original loader-zero image.
extern std::uint8_t session_model_type_pool_00bf39d4[];
extern std::uint8_t session_model_type_pool_storage_00bef728[];
}
