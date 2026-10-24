#include "physical_model_startup.h"
#include "crt_startup.h"
#include "game_server_session_transition.h"
#include "protected_integer_lifecycle_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
using U=std::uint32_t;
using integer_lifecycle_detail::word;

// Main 00579750, 10 bytes; original CRT slot 0071DB08.
void __cdecl initialize_physical_model_bank_00579750() {
    construct_physical_model_bank_storage_00579760();
    register_physical_model_bank_exit_00579770();
}

// Main 00579760, 10 bytes.
void* __cdecl construct_physical_model_bank_storage_00579760() {
    return construct_physical_model_bank_00578590(server_model_bank_00c74e20);
}

// Main 00578590, 115 bytes. The 48-slot count belongs to this field only.
void* __fastcall construct_physical_model_bank_00578590(void* object) {
    word(object,4)=0;
    word(object,0x9c8)=0;
    for(U index=0;index<2;++index)word(object,0x138c+index*0x2c44)=0;
    auto* sentinel=reinterpret_cast<std::uint8_t*>(object)+0x9860;
    word(object,0x6c18)=0;
    word(object,0x985c)=0;
    word(sentinel)=0;
    word(sentinel,4)=0;
    word(sentinel,8)=0;
    word(sentinel,12)=0;
    word(object,0x9864)=reinterpret_cast<U>(sentinel);
    word(object,0x9930)=0;
    word(object,0x9934)=0;
    word<std::uint8_t>(object,0x995c)=0;
    word(object)=reinterpret_cast<U>(physical_model_bank_table_006f611c);
    for(U index=0;index<48;++index)word(object,0x9870+index*4)=0;
    return object;
}

// Main 00579770, 12 bytes.
std::int32_t __cdecl register_physical_model_bank_exit_00579770() {
    return register_exit_006c4f40(destroy_physical_model_bank_00579780);
}

// Main 00579780, 80 bytes. The genuine nonempty-tree edge remains external.
void __cdecl destroy_physical_model_bank_00579780() {
    auto* object=server_model_bank_00c74e20;
    word(object,0x9940)=0;
    word(object,0x9944)=0;
    word(object)=reinterpret_cast<U>(physical_model_bank_table_006f611c);
    word(object,0x9948)=0;
    word(object,0x993c)=0;
    word(object,0x994c)=0;
    word(object,0x9950)=0;
    auto* root=reinterpret_cast<void*>(word<U>(object,0x9868));
    if(root)destroy_physical_model_bank_tree_00579ab0(object+0x985c,nullptr,root);
    word(object,0x9868)=0;
    word(object,0x985c)=0;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
