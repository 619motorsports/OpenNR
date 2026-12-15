#include "protected_integer_lifecycle_internal.h"
#include "physics/session_collision_helpers.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
void __fastcall destroy_physical_model_bank_tree_005795c0(void*, void*, void*);

namespace {
using core::integer_lifecycle_detail::word;
using Word = std::uint32_t;

constexpr Word bank_offset = 0x00c73e90u - 0x00760000u;
}

// 005780A0: the bank publishes 006F511C, one dword past the 006F5118
// scalar-delete entry used by geometry links. Both views share the same table.
void* __fastcall construct_physical_model_bank_005780a0(void* object) {
    word(object, 4) = 0;
    word(object, 0x9c8) = 0;
    for (Word index = 0; index < 2; ++index) word(object, 0x138c + index * 0x2c44) = 0;
    auto* const sentinel = static_cast<std::uint8_t*>(object) + 0x9860;
    word(object, 0x6c18) = 0;
    word(object, 0x985c) = 0;
    word(sentinel) = 0;
    word(sentinel, 4) = 0;
    word(sentinel, 8) = 0;
    word(sentinel, 12) = 0;
#ifndef _WIN32
    word(object, 0x9864) = nr::platform::ptr_to_u32(sentinel);
    word(object, 0x9930) = 0;
    word(object, 0x9934) = 0;
    word<std::uint8_t>(object, 0x995c) = 0;
    word(object) = nr::platform::ptr_to_u32(physics::server_collision_link_table_006f5118 + 1);
#else
    word<void*>(object, 0x9864) = sentinel;
    word(object, 0x9930) = 0;
    word(object, 0x9934) = 0;
    word<std::uint8_t>(object, 0x995c) = 0;
    word<const void* const*>(object) = physics::server_collision_link_table_006f5118 + 1;
#endif
    for (Word index = 0; index < 48; ++index) word(object, 0x9870 + index * 4) = 0;
    return object;
}

// 00579290: clear the publications before tree destruction. At 005792CD,
// ECX is 00C7D6EC (bank + 985C), and the captured root is the stack argument.
void __cdecl destroy_physical_model_bank_00579290() {
    auto* const object = server_zero_state_00760000 + bank_offset;
    word(object, 0x9940) = 0;
    word(object, 0x9944) = 0;
#ifndef _WIN32
    word(object) = nr::platform::ptr_to_u32(physics::server_collision_link_table_006f5118 + 1);
#else
    word<const void* const*>(object) = physics::server_collision_link_table_006f5118 + 1;
#endif
    word(object, 0x9948) = 0;
    word(object, 0x993c) = 0;
    word(object, 0x994c) = 0;
    word(object, 0x9950) = 0;
#ifndef _WIN32
    auto* const root = nr::platform::u32_to_ptr<void>(word<Word>(object, 0x9868));
#else
    auto* const root = word<void*>(object, 0x9868);
#endif
    if (root) destroy_physical_model_bank_tree_005795c0(object + 0x985c, nullptr, root);
    word(object, 0x9868) = 0;
    word(object, 0x985c) = 0;
}

// 00579270 tail-enters the constructor with the Server bank as its receiver.
void* __cdecl construct_physical_model_bank_storage_00579270() {
    return construct_physical_model_bank_005780a0(server_zero_state_00760000 + bank_offset);
}

std::int32_t __cdecl register_physical_model_bank_exit_00579280() {
    return register_exit_006c4a50(destroy_physical_model_bank_00579290);
}

// CRT row 2754: 00579260 calls 00579270, then tail-enters 00579280.
void __cdecl cpp_initializer_00579260() {
    construct_physical_model_bank_storage_00579270();
    register_physical_model_bank_exit_00579280();
}
} // namespace nr2003::server

#pragma optimize("", on)
#pragma runtime_checks("", restore)
