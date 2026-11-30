#include "physics/crew_texture_load.h"
#include "physics/track_model_resource_queries.h"

#include <cstddef>
#include <cstdint>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
#endif

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto first_bank_offset = 0x00d7bbd8 - 0x00760000;
constexpr auto second_bank_offset = 0x00d7bd18 - 0x00760000;
constexpr auto query_paint = &nr2003::server::track_model_paint_00525550;
constexpr auto query_action =
    &nr2003::server::track_model_time_or_action_005254f0;
constexpr auto lookup_crew_texture =
    &nr2003::server::lookup_crew_texture_00574350;
#else
constexpr auto first_bank_offset = 0x00d7cb68 - 0x00761000;
constexpr auto second_bank_offset = 0x00d7cca8 - 0x00761000;
constexpr auto query_paint = &nr::physics::track_model_paint_00525a40;
constexpr auto query_action = &nr::physics::track_model_time_or_action_005259e0;
constexpr auto lookup_crew_texture =
    &nr2003::core::lookup_crew_texture_00574840;
#endif

struct Receiver;
using ReceiverWord = void(__fastcall *)(const volatile Receiver *, void *,
                                        std::uint32_t);
using ReceiverFlag = std::uint8_t(__fastcall *)(const volatile Receiver *,
                                                void *, std::uint32_t);

struct ReceiverTable {
  void(__fastcall *increment)(Receiver *);
  std::uint8_t(__fastcall *decrement)(Receiver *);
  ReceiverWord apply;
  ReceiverFlag dispatch;
  ReceiverFlag ignore;
};
static_assert(sizeof(ReceiverTable) == 0x14 &&
              offsetof(ReceiverTable, apply) == 0x08);

struct Receiver {
  const ReceiverTable *table;
  std::uint32_t references;
  std::uint32_t first_bank;
  std::uint32_t texture_index;
  std::uint32_t model_index;
  std::uint32_t negative_action_word;
  std::uint32_t action_mask;
};
static_assert(sizeof(Receiver) == 0x1c && offsetof(Receiver, table) == 0x00);
static_assert(offsetof(Receiver, references) == 0x04);
static_assert(offsetof(Receiver, first_bank) == 0x08);
static_assert(offsetof(Receiver, texture_index) == 0x0c);
static_assert(offsetof(Receiver, model_index) == 0x10);
static_assert(offsetof(Receiver, negative_action_word) == 0x14);
static_assert(offsetof(Receiver, action_mask) == 0x18);

// Main 005892D0 / Server 00588DE0: INC leaves EAX intact.
__declspec(naked) void __fastcall increment(Receiver *) {
  __asm {
        inc dword ptr [ecx + 4]
        ret
  }
}

// Main 005892E0 / Server 00588DF0: the counter wraps, then SETLE replaces AL
// only.
__declspec(naked) std::uint8_t __fastcall decrement(Receiver *) {
  __asm {
        mov eax, dword ptr [ecx + 4]
        dec eax
        test eax, eax
        mov dword ptr [ecx + 4], eax
        setle al
        ret
  }
}

template <class Method> Method first_virtual(void *object) {
  auto *table = *static_cast<const volatile Method *volatile *>(object);
  return *table;
}

// Main 00587B10 / Server 00587620. The unused EDX parameter keeps the
// receiver in ECX and makes the callee pop one stack dword, as in __thiscall.
void __fastcall apply(const volatile Receiver *receiver, void *,
                      std::uint32_t) {
  using PaintMethod = void(__thiscall *)(void *, void *);
  using ActionMethod = void(__thiscall *)(void *, std::uint32_t);

  const auto paint_bank = receiver->first_bank;
  const auto paint_index = receiver->model_index;
  auto *paint = query_paint(paint_index, paint_bank);
  auto *texture = lookup_crew_texture(receiver->texture_index);
  if (paint && texture) {
    first_virtual<PaintMethod>(paint)(paint, texture);
  }

  const auto negative_bank = receiver->first_bank;
  const auto negative_index = receiver->model_index;
  if (auto *action = query_action(negative_index, -1, negative_bank)) {
    const auto word = receiver->negative_action_word;
    first_virtual<ActionMethod>(action)(action, word);
  }
  for (std::int32_t i = 0; i < 2; ++i) {
    const auto action_bank = receiver->first_bank;
    const auto action_index = receiver->model_index;
    if (auto *action = query_action(action_index, i, action_bank)) {
      const auto word = (receiver->action_mask & (1u << i)) ? 0x3f800000u : 0u;
      first_virtual<ActionMethod>(action)(action, word);
    }
  }
}

// Main 00587BB0 / Server 005876C0: the receiver's current table controls
// dispatch. Preserve the callee's upper EAX bytes and clear only AL.
__declspec(naked) std::uint8_t __fastcall dispatch(const volatile Receiver *,
                                                   void *, std::uint32_t) {
  __asm {
        mov edx, dword ptr [esp + 4]
        mov eax, dword ptr [ecx]
        push edx
        call dword ptr [eax + 8]
        xor al, al
        ret 4
  }
}

// Main 005892C0 / Server 00588DD0.
__declspec(naked) std::uint8_t __fastcall ignore(const volatile Receiver *,
                                                 void *, std::uint32_t) {
  __asm {
        xor al, al
        ret 4
  }
}

// Main 006F6980 / Server 006F5980. The zero dword at +0x14 and separate
// constant at +0x18 are not callable slots.
constexpr ReceiverTable receiver_table{increment, decrement, apply, dispatch,
                                       ignore};

void initialize_bank(std::uint8_t *bank, unsigned count) {
  for (unsigned i = 0; i < count; ++i, bank += sizeof(Receiver)) {
    reinterpret_cast<volatile Receiver *>(bank)->table = &receiver_table;
  }
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl cpp_initializer_00587540() {
  initialize_bank(server_zero_state_00760000 + first_bank_offset, 11);
}
void __cdecl cpp_initializer_00587570() {
  initialize_bank(server_zero_state_00760000 + second_bank_offset, 96);
}
#else
void __cdecl cpp_initializer_00587a30() {
  initialize_bank(main_zero_state_00761000 + first_bank_offset, 11);
}
void __cdecl cpp_initializer_00587a60() {
  initialize_bank(main_zero_state_00761000 + second_bank_offset, 96);
}
#endif
} // namespace nr2003::core or nr2003::server
