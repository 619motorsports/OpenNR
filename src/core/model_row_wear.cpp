#include "model_row_condition.h"
#include "game_main.h"
#include "crt_curve_math.h"
#include "game_server_session_transition.h"
#include "game_server_track_updates.h"
#include "random.h"
#include "game_server_session_configure.h"
#include "server_material_state.h"
#include "graphics/main_model_render_particles.h"
#include "graphics/main_model_render_selection.h"
#include "network/context_protected_values.h"
#include "network/context_protocol.h"
#include "network/session_protected_double.h"
#include "physics/model_wear.h"
#include "physics/tire_condition.h"
#include <intrin.h>

#pragma runtime_checks("", off)

namespace nr2003::core {
double __cdecl server_random_uniform_005f51c0(std::uint32_t index);
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
const std::uint8_t* __cdecl background_configuration_0055a190();
#define ROW_WEAR_ENTRY update_damage_0054e500
#define ROW_WEAR_SESSION load_session_float_0054f660
#define ROW_WEAR_STORE store_protected_float_0051bf00
#define ROW_WEAR_RATE track_tire_wear_value_0050fb90
#define ROW_WEAR_POWER particle_power_x87
#define ROW_WEAR_RANDOM server_random_uniform_005f51c0
#define ROW_WEAR_GRIP tire_wear_grip_0054ea20
#define ROW_WEAR_SET_LANE set_surface_state_0054b480
#else
namespace nr2003::core {
using nr::physics::tire_wear_grip;
using nr::physics::track_tire_wear_value_00510080;
#define ROW_WEAR_ENTRY update_damage_0054e9f0
#define ROW_WEAR_SESSION load_session_float_0054fb50
#define ROW_WEAR_STORE store_protected_float_0051c3f0
#define ROW_WEAR_RATE track_tire_wear_value_00510080
#define ROW_WEAR_POWER crt_x87_pow_006c5c40
#define ROW_WEAR_RANDOM random_uniform_005f56b0
#define ROW_WEAR_GRIP tire_wear_grip
#define ROW_WEAR_SET_LANE set_surface_state_0054b970
#endif
namespace {
using Word = std::uint32_t;
#if defined(NR2003_SERVER_FOREGROUND)
using core::server_random_uniform_005f51c0;
constexpr auto enter_lock = lock_protected_005f53a0;
constexpr auto leave_lock = unlock_protected_005f53b0;
constexpr auto timestamp = rdtsc_005cf80c;
constexpr auto refill_key = refill_key_004f63d0;
constexpr auto relocate = relocate_protected_0051c0e0;
constexpr auto model_lookup = model_render_record_00562a80;
constexpr auto selected_model = selected_model_index_0055a610;
constexpr auto configuration = background_configuration_0055a190;
auto* wear_mask() { return protected_values::mask(); }
auto& wear_fault() { return *protected_values::fault(); }
#else
using network::store_protected_float_0051c3f0;
constexpr auto enter_lock = network::lock_protected_005f5890;
constexpr auto leave_lock = network::unlock_protected_005f58a0;
constexpr auto timestamp = rdtsc_005cfcfc;
constexpr auto refill_key = network::refill_key_004f68c0;
constexpr auto relocate = network::relocate_protected_0051c5d0;
constexpr auto model_lookup = server_model_interface_00562f70;
constexpr auto selected_model = selected_server_model_0055ab00;
constexpr auto configuration = background_configuration_0055a680;
constexpr auto selected_session_kind = network::selected_session_kind_00567280;
auto* wear_mask() { return &network::protected_mask_00f72118; }
volatile auto& wear_fault() { return network::protected_fault_00f7212c; }
#endif
using network::xor_bytes_00425e80;

const Word one = 0x3f800000;
const Word zero = 0;
const Word threshold_blend = 0x3e3851ec;
const Word load_limit = 0x41700000;
const Word load_scale = 0x41800000;
const std::uint64_t wear_step_scale = 0x3f7eb851eb851eb8ull;
const Word failure_threshold = 0x3f28f5c3;
const std::uint64_t failure_exponent = 0x3fc9999999999998ull;
const Word failure_scale = 0x3eae147a;
const std::uint64_t probability_one = 0x3ff0000000000000ull;
constexpr Word failed_grip = 0x3f19999a;

#pragma pack(push, 1)
template<class T> struct Packed { T value; };
struct ProtectedWear {
    Word* volatile data;
    Word* volatile check;
    Word* volatile key;
};
#pragma pack(pop)
static_assert(sizeof(ProtectedWear) == 12);

template<class T = Word>
volatile T& field(const void* base, Word offset = 0) {
    return reinterpret_cast<volatile Packed<T>*>(reinterpret_cast<Word>(base) + offset)->value;
}

#if defined(NR2003_SERVER_FOREGROUND)
std::uint8_t* state(Word address) {
    return server_zero_state_00760000 + (address - 0x00760000u);
}

// 00566D90 -> 0055A210 -> 0055A1B0. Do not use the replay selection.
std::int32_t selected_session_kind() {
    const auto* selector = state(0xc05848);
    const auto base = reinterpret_cast<Word>(state(0xc05a05));
    const Word packet = field(selector) == 0xffffffffu ? 0u : base + field(selector) * 8u;
    std::int32_t kind;
    __asm {
        mov eax, packet
        movsx eax, word ptr [eax]
        mov kind, eax
    }
    return kind;
}
#endif

void decode_wear(ProtectedWear* record, Word* destination) {
    auto* lock = reinterpret_cast<std::uint8_t*>(record) + sizeof(ProtectedWear);
    enter_lock(lock);
    const auto* key = record->key;
    const auto* data = record->data;
    xor_bytes_00425e80(record, nullptr, destination, data, key, 4);
    leave_lock(lock);
}

// Both forced-failure branches publish 1.0 through the original argument homes.
void publish_failed_wear(ProtectedWear* record, volatile Word* home) {
    home[1] = one;
    auto* lock = reinterpret_cast<std::uint8_t*>(record) + sizeof(ProtectedWear);
    enter_lock(lock);
    const auto* check = record->check;
    xor_bytes_00425e80(record, nullptr, const_cast<Word*>(home), check, wear_mask(), 4);
    const auto* checked_data = record->data;
    const Word decoded = home[0];
    if (decoded != field(checked_data)) {
        Word stamp;
        do {
            stamp = static_cast<Word>(timestamp());
            wear_fault() = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<Word>(timestamp()) & 0x3fu) == 0) {
        auto* key = record->key;
        refill_key(record, nullptr, key, 4);
    }
    const auto* key = record->key;
    auto* data = record->data;
    xor_bytes_00425e80(record, nullptr, data, const_cast<Word*>(home + 1), key, 4);
    data = record->data;
    auto* new_check = record->check;
    xor_bytes_00425e80(record, nullptr, new_check, wear_mask(), data, 4);

    if ((static_cast<Word>(timestamp()) & 0x3ffu) == 0)
        record->key = static_cast<Word*>(relocate(record, nullptr, record->key));
    if ((static_cast<Word>(timestamp()) & 0x1ffu) == 0)
        record->data = static_cast<Word*>(relocate(record, nullptr, record->data));
    if ((static_cast<Word>(timestamp()) & 0x7ffu) == 0)
        record->check = static_cast<Word*>(relocate(record, nullptr, record->check));
    leave_lock(lock);
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0054B480. High input bits can set other low lanes.
void __thiscall ModelDamageState::set_surface_state_0054b480(Word index, Word value) {
    const auto shift = (index * 2u) & 31u;
    auto& flags = field<std::uint16_t>(this, 2);
    const auto kept = flags & (~(3u << shift) | 0xf000u);
    flags = static_cast<std::uint16_t>(kept | ((value << shift) & 0xfffu));
}

// Server 0054EA20. Round the power in the argument home, not the final ST0 result.
__declspec(naked) float __cdecl tire_wear_grip_0054ea20(Word) {
    __asm {
        sub esp, 8
        fld dword ptr [esp + 0ch]
        fstp qword ptr [esp]
        fld dword ptr [track_tire_wear_exponent_0074aa4c]
        fld qword ptr [esp]
        fxch st(1)
        call particle_power_x87
        fstp dword ptr [esp + 0ch]
        fld dword ptr [track_tire_wear_loss_0074aa48]
        fmul dword ptr [esp + 0ch]
        fsubr dword ptr [one]
        add esp, 8
        ret
    }
}
#endif

// Main 0054E9F0 and Server 0054E500. Keep the native Float32 stores.
__declspec(noinline) void __thiscall ModelRowCondition::ROW_WEAR_ENTRY(Word, Word) {
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* row = reinterpret_cast<std::uint8_t*>(this);
    auto* record = reinterpret_cast<ProtectedWear*>(row + 0x74);

    auto* model = model_lookup(selected_model());
    using ReadDamagePacket = ModelDamageState* (__thiscall*)(void*);
    const auto* methods = *reinterpret_cast<const ReadDamagePacket* const*>(model);
    auto* packet = methods[2](model);
    const auto lanes = field<std::uint16_t>(packet, 2) & 0xfffu;
    const auto index = field<std::uint8_t>(row, 0x6c);
    const auto lane = (lanes >> ((index * 2u) & 31u)) & 3u;
    if (lane >= 2) {
        field(row) = 0;
        publish_failed_wear(record, home);
        field(row, 0xcc) = failed_grip;
        return;
    }

    Word increment;
    // Native scratch holds the multiplier, then the threshold, wear and chance.
    struct { Word low, high; } scratch;
    Word peak;
    if (selected_session_kind() == 5) {
        __asm fld dword ptr [one]
    } else {
        const Word multiplier = (field(configuration(), 0x50) & 3u) + 1u;
        __asm {
            mov eax, multiplier
            mov dword ptr [scratch + 4], 0
            mov dword ptr [scratch], eax
            fild qword ptr [scratch]
        }
    }
    __asm {
        mov edx, row
        fmul dword ptr [edx + 40h]
        fstp dword ptr [increment]
        fld dword ptr [edx + 58h]
        fsub dword ptr [edx + 54h]
        fmul dword ptr [threshold_blend]
        fsubr dword ptr [edx + 54h]
        fstp dword ptr [scratch]

        lea ecx, [edx + 160h]
        call ROW_WEAR_SESSION
        fstp dword ptr [peak]
        mov ecx, row
        add ecx, 18ch
        call ROW_WEAR_SESSION
        fcomp dword ptr [peak]
        fnstsw ax
        test ax, 4100h
        jnz next_sample
        mov ecx, row
        add ecx, 18ch
        call ROW_WEAR_SESSION
        fstp dword ptr [peak]
    next_sample:
        mov ecx, row
        add ecx, 1b8h
        call ROW_WEAR_SESSION
        fcomp dword ptr [peak]
        fnstsw ax
        test ax, 4100h
        jnz test_peak
        mov ecx, row
        add ecx, 1b8h
        call ROW_WEAR_SESSION
        fstp dword ptr [peak]
    test_peak:
        fld dword ptr [peak]
        fcomp dword ptr [scratch]
        fnstsw ax
        test ax, 4100h
        jnz scale_increment
        mov edx, row
        fld dword ptr [peak]
        fsub dword ptr [scratch]
        fmul dword ptr [edx + 44h]
        fld st(0)
        fmul st(0), st(1)
        fmulp st(1), st(0)
        fld dword ptr [edx + 2cch]
        fcomp dword ptr [load_limit]
        fnstsw ax
        test ah, 5
        jp add_increment
        fld dword ptr [edx + 2cch]
        fadd dword ptr [one]
        fdivr dword ptr [one]
        fmul dword ptr [load_scale]
        fsub dword ptr [one]
        fmulp st(1), st(0)
    add_increment:
        fadd dword ptr [increment]
        fstp dword ptr [increment]
    scale_increment:
    }

    unsigned char positive;
    __asm {
        call ROW_WEAR_RATE
        mov edx, home
        fmul dword ptr [increment]
        fmul dword ptr [edx + 4]
        fmul qword ptr [wear_step_scale]
        fst dword ptr [edx + 4]
        fmul dword ptr [edx]
        fst dword ptr [scratch]
        fcomp dword ptr [zero]
        fnstsw ax
        test ax, 4100h
        setz positive
    }
    if (!positive) return;

    __asm {
        mov ecx, record
        call ROW_WEAR_SESSION
        fadd dword ptr [scratch]
        fstp dword ptr [increment]
        lea eax, increment
        mov ecx, record
        push eax
        call ROW_WEAR_STORE
        fstp st(0)
    }

    unsigned char above_threshold;
    decode_wear(record, &scratch.low);
    __asm {
        fld dword ptr [scratch]
        fcomp dword ptr [failure_threshold]
        fnstsw ax
        test ax, 4100h
        setz above_threshold
    }
    if (above_threshold) {
        unsigned char below_full;
        decode_wear(record, &scratch.low);
        __asm {
            fld dword ptr [scratch]
            fcomp dword ptr [one]
            fnstsw ax
            test ah, 5
            setnp below_full
        }
        if (below_full) {
            __asm {
                mov edx, home
                fld qword ptr [failure_exponent]
                fld dword ptr [failure_scale]
                fdiv dword ptr [edx + 4]
                fdiv dword ptr [edx]
                fdivr dword ptr [one]
                call ROW_WEAR_POWER
                fsubr qword ptr [probability_one]
                fstp qword ptr [scratch]
            }
            if (lane == 1) {
                __asm {
                    fld qword ptr [scratch]
                    _emit 0xdc
                    _emit 0xc0  // FADD ST(0), ST(0) with the native encoding.
                    fstp qword ptr [scratch]
                }
            }
            unsigned char failed;
            __asm {
                push 0
                call ROW_WEAR_RANDOM
                fcomp qword ptr [scratch]
                add esp, 4
                fnstsw ax
                test ah, 5
                setnp failed
            }
            if (failed) publish_failed_wear(record, home);
        }
    }

    auto* time_home = const_cast<Word*>(home);
    decode_wear(record, time_home);
    unsigned char less_bit;
    __asm {
        mov edx, time_home
        fld dword ptr [edx]
        fcomp dword ptr [one]
        fnstsw ax
        test ax, 100h
        setnz less_bit
    }
    // C0 alone is set on both less-than and unordered. Read the value again.
    if (less_bit) {
        decode_wear(record, time_home);
        const Word grip_wear = *home;
        __asm {
            push grip_wear
            call ROW_WEAR_GRIP
            mov edx, row
            fstp dword ptr [edx + 0cch]
            add esp, 4
        }
    } else {
        const Word wheel_index = field(row, 0x6c);
        field(row) = 0;
        packet->ROW_WEAR_SET_LANE(wheel_index, 2);
        *home = one;
        __asm {
            mov ecx, record
            push time_home
            call ROW_WEAR_STORE
            mov edx, row
            mov dword ptr [edx + 0cch], 3f19999ah
            fstp st(0)
        }
    }
}
} // namespace nr2003::{core, server}

#undef ROW_WEAR_ENTRY
#undef ROW_WEAR_SESSION
#undef ROW_WEAR_STORE
#undef ROW_WEAR_RATE
#undef ROW_WEAR_POWER
#undef ROW_WEAR_RANDOM
#undef ROW_WEAR_GRIP
#undef ROW_WEAR_SET_LANE

#pragma runtime_checks("", restore)
