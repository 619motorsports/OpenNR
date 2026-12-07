#include "../platform/msvc_alias.h"
#include "crt_startup.h"
#include "menus/audio_object_allocate.h"

#include <cstddef>
#include <intrin.h>

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#include "runtime/rts_startup.h"
#define BIGINT_IMAGE(main, server) server
namespace nr2003::server {
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);
void __cdecl crt_lock_006cfd46(std::int32_t);
void __cdecl crt_unlock_006cfda7(std::int32_t);
void __cdecl crt_free_006c6261(void*);
#else
#include "game_server_view_selection.h"
#include "menus/audio_backend_two.h"
#define BIGINT_IMAGE(main, server) main
namespace nr2003::core {
using menus::allocate_no_track_object_00401d10;
using menus::delete_no_track_object_00401cf0;
#endif

struct BigIntegerSlots;
using BigIntegerLimb = unsigned long;
struct BigIntegerStorage {
    const BigIntegerSlots* volatile table;
    BigIntegerLimb inline_limbs[4];
    BigIntegerLimb* volatile limbs;
    volatile std::uint16_t capacity;
    volatile std::uint16_t used;
    volatile std::uint8_t negative;
};
NR_ASSERT_LAYOUT_32((sizeof(BigIntegerLimb) == 4 && sizeof(BigIntegerStorage) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(BigIntegerStorage, inline_limbs) == 4 &&
              offsetof(BigIntegerStorage, limbs) == 0x14 &&
              offsetof(BigIntegerStorage, capacity) == 0x18 &&
              offsetof(BigIntegerStorage, used) == 0x1a &&
              offsetof(BigIntegerStorage, negative) == 0x1c), "");

// These linker views refer to the edition's loader-zero owner.
extern "C" {
extern BigIntegerStorage BIGINT_IMAGE(big_integer_zero_00f9d5c0, big_integer_zero_00f9c630);
extern BigIntegerStorage BIGINT_IMAGE(big_integer_one_00f9d5a0, big_integer_one_00f9c610);
extern volatile std::uint8_t BIGINT_IMAGE(big_integer_guard_00f9d5e0, big_integer_guard_00f9c650);
}

struct BigIntegerSlots {
    void (__thiscall *slot0)(BigIntegerStorage*);
    void (__thiscall *slot1)(BigIntegerStorage*);
    BigIntegerStorage* (__thiscall *deleting_slot)(BigIntegerStorage*, std::uint32_t);
};

namespace {
struct TypeDescriptor {
    const void* volatile type_info_table;
    void* volatile cached_name;
    char encoded_name[24];
};
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
__declspec(noinline) void __cdecl delete_no_track_object_00401cf0(void* memory) {
    if (memory) ::_memFree(memory); // 00401CF0 -> 005CF7DC -> RTS.
}

using ServerTypeInfoDelete = void* (__thiscall *)(void*, std::uint32_t);
void* __thiscall delete_type_info_006c7d53(void*, std::uint32_t);
extern const ServerTypeInfoDelete type_info_table_006feaf0[]{delete_type_info_006c7d53};

__declspec(noinline) void __thiscall destroy_type_info_006c7d2a(void* receiver) {
    auto* const self = static_cast<TypeDescriptor*>(receiver);
    self->type_info_table = type_info_table_006feaf0;
    crt_lock_006cfd46(27);
    if (auto* const cached = self->cached_name) crt_free_006c6261(cached);
    crt_unlock_006cfda7(27);
}

__declspec(noinline) void* __thiscall delete_type_info_006c7d53(void* receiver, std::uint32_t) {
    destroy_type_info_006c7d2a(receiver);
    const auto* const flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0) delete_no_track_object_00401cf0(receiver);
    return receiver;
}
#endif

// The two stock void slots are distinct one-byte RET bodies.
void __thiscall BIGINT_IMAGE(big_integer_slot0_0069ba20, big_integer_slot0_0069b530)(BigIntegerStorage*) {}
void __thiscall BIGINT_IMAGE(big_integer_slot1_0069ba30, big_integer_slot1_0069b540)(BigIntegerStorage*) {}
BigIntegerStorage* __thiscall BIGINT_IMAGE(delete_big_integer_0069ba40, delete_big_integer_0069b550)(BigIntegerStorage*, std::uint32_t);

namespace {
// VC6 x86 RTTI puts the locator pointer at vptr slot -1.
struct BaseDescriptor {
    TypeDescriptor* type;
    std::uint32_t contained_bases;
    std::int32_t member_displacement;
    std::int32_t vbtable_displacement;
    std::int32_t virtual_base_displacement;
    std::uint32_t attributes;
};
struct Hierarchy {
    std::uint32_t signature, attributes, base_count;
    const BaseDescriptor* const* bases;
};
struct ObjectLocator {
    std::uint32_t signature, offset, constructor_displacement;
    TypeDescriptor* type;
    const Hierarchy* hierarchy;
};
struct BigIntegerTable {
    const ObjectLocator* locator;
    BigIntegerSlots slots;
};
NR_ASSERT_LAYOUT_32((sizeof(TypeDescriptor) == 0x20 && offsetof(TypeDescriptor, encoded_name) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(BaseDescriptor) == 0x18 && sizeof(Hierarchy) == 0x10 &&
              sizeof(ObjectLocator) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(BigIntegerTable) == 0x10 && offsetof(BigIntegerTable, slots) == 4), "");

TypeDescriptor big_integer_type{
    BIGINT_IMAGE(game_view_type_info_table_006ffaf0, type_info_table_006feaf0),
    nullptr, ".?AVBigInteger@WONAPI@@"}; // 0075B994 / 0075A9FC.
constexpr BaseDescriptor big_integer_base{&big_integer_type, 0, 0, -1, 0, 0};
constexpr const BaseDescriptor* big_integer_bases[]{&big_integer_base, nullptr};
constexpr Hierarchy big_integer_hierarchy{0, 0, 1, big_integer_bases};
constexpr ObjectLocator big_integer_locator{0, 0, 0, &big_integer_type, &big_integer_hierarchy};
} // namespace

extern const BigIntegerTable BIGINT_IMAGE(big_integer_table_006fe098, big_integer_table_006fd098){
    &big_integer_locator,
    {BIGINT_IMAGE(big_integer_slot0_0069ba20, big_integer_slot0_0069b530),
     BIGINT_IMAGE(big_integer_slot1_0069ba30, big_integer_slot1_0069b540),
     BIGINT_IMAGE(delete_big_integer_0069ba40, delete_big_integer_0069b550)}};

namespace {
constexpr auto& big_integer_table = BIGINT_IMAGE(big_integer_table_006fe098, big_integer_table_006fd098);
}

__declspec(noinline) void __thiscall BIGINT_IMAGE(reserve_big_integer_0069b960, reserve_big_integer_0069b470)(
    BigIntegerStorage* self, std::int32_t capacity, const BigIntegerLimb* source, std::uint32_t used) {
    auto* const old = self->limbs;
    const auto count = static_cast<std::uint32_t>(capacity);
    self->limbs = capacity > 4
        ? static_cast<BigIntegerLimb*>(allocate_no_track_object_00401d10(4u * count))
        : self->inline_limbs;
    auto* const fresh = self->limbs;
    if (source != fresh) __stosd(fresh, 0, count);
    self->capacity = static_cast<std::uint16_t>(capacity);
    self->used = static_cast<std::uint16_t>(used);
    if (source) {
        auto* const destination = self->limbs;
        if (source != destination) __movsd(destination, source, used);
    }
    if (old != self->inline_limbs) delete_no_track_object_00401cf0(old);
}

__declspec(noinline) void __thiscall BIGINT_IMAGE(init_big_integer_storage_0069b9e0, init_big_integer_storage_0069b4f0)(
    BigIntegerStorage* self) {
    self->limbs = nullptr;
    BIGINT_IMAGE(reserve_big_integer_0069b960, reserve_big_integer_0069b470)(self, 4, nullptr, 0);
    self->negative = 0;
}

__declspec(noinline) BigIntegerStorage* __thiscall BIGINT_IMAGE(construct_big_integer_0069de60, construct_big_integer_0069d970)(
    BigIntegerStorage* self, std::int32_t value) {
    self->table = &big_integer_table.slots;
    BIGINT_IMAGE(init_big_integer_storage_0069b9e0, init_big_integer_storage_0069b4f0)(self);
    const bool negative = value < 0;
    self->negative = negative;
    const auto bits = static_cast<BigIntegerLimb>(value);
    *static_cast<volatile BigIntegerLimb*>(self->limbs) = negative ? 0ul - bits : bits;
    self->used = 1;
    if (value == 0) self->used = 0;
    return self;
}

__declspec(noinline) void __thiscall BIGINT_IMAGE(destroy_big_integer_0069ba00, destroy_big_integer_0069b510)(
    BigIntegerStorage* self) {
    auto* const limbs = self->limbs;
    self->table = &big_integer_table.slots;
    if (limbs != self->inline_limbs) delete_no_track_object_00401cf0(limbs);
}

__declspec(noinline) BigIntegerStorage* __thiscall BIGINT_IMAGE(delete_big_integer_0069ba40, delete_big_integer_0069b550)(
    BigIntegerStorage* self, std::uint32_t) {
    BIGINT_IMAGE(destroy_big_integer_0069ba00, destroy_big_integer_0069b510)(self);
    const auto* const flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0) delete_no_track_object_00401cf0(self);
    return self;
}

namespace {
constexpr auto& zero = BIGINT_IMAGE(big_integer_zero_00f9d5c0, big_integer_zero_00f9c630);
constexpr auto& one = BIGINT_IMAGE(big_integer_one_00f9d5a0, big_integer_one_00f9c610);
constexpr auto& guard = BIGINT_IMAGE(big_integer_guard_00f9d5e0, big_integer_guard_00f9c650);

void __cdecl BIGINT_IMAGE(finish_big_integer_zero_0069dda0, finish_big_integer_zero_0069d8b0)() {
    const auto state = guard;
    if ((state & 1u) == 0) {
        guard = static_cast<std::uint8_t>(state | 1u);
        BIGINT_IMAGE(destroy_big_integer_0069ba00, destroy_big_integer_0069b510)(&zero);
    }
}

void __cdecl BIGINT_IMAGE(finish_big_integer_one_0069ddf0, finish_big_integer_one_0069d900)() {
    const auto state = guard;
    if ((state & 2u) == 0) {
        guard = static_cast<std::uint8_t>(state | 2u);
        BIGINT_IMAGE(destroy_big_integer_0069ba00, destroy_big_integer_0069b510)(&one);
    }
}
} // namespace

void __cdecl BIGINT_IMAGE(cpp_initializer_0069dd70, cpp_initializer_0069d880)() {
    BIGINT_IMAGE(construct_big_integer_0069de60, construct_big_integer_0069d970)(&zero, 0);
    BIGINT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
        BIGINT_IMAGE(finish_big_integer_zero_0069dda0, finish_big_integer_zero_0069d8b0));
}

void __cdecl BIGINT_IMAGE(cpp_initializer_0069ddc0, cpp_initializer_0069d8d0)() {
    BIGINT_IMAGE(construct_big_integer_0069de60, construct_big_integer_0069d970)(&one, 1);
    BIGINT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
        BIGINT_IMAGE(finish_big_integer_one_0069ddf0, finish_big_integer_one_0069d900));
}

} // namespace nr2003::core / nr2003::server
#undef BIGINT_IMAGE
