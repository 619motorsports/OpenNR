#pragma once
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
static_assert(sizeof(SessionModelTypeNode)==24);
void __cdecl release_session_model_type_nodes_00433970(SessionModelTypeNode**,std::int32_t);
SessionModelTypeNode* __cdecl take_session_model_type_node_00547e60(std::uint32_t);
void __cdecl return_session_model_type_node_00547e80(SessionModelTypeNode*,std::uint32_t);
std::int32_t __cdecl start_session_model_type_pool_00547d30();
SessionModelTypeNode* __cdecl initialize_session_model_type_pool_00547d40();
std::int32_t __cdecl register_session_model_type_pool_exit_00547d90();
void __cdecl finish_session_model_type_pool_00547da0();
void __cdecl start_session_model_type_pool_binding_00547db0();
void __cdecl bind_session_model_type_pool_00547dc0();
// These complete native storage extents remain unresolved.
extern std::uint8_t session_model_type_pool_00bf39d4[];
extern std::uint8_t session_model_type_pool_storage_00bef728[];
}
