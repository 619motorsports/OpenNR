#include "model_row_condition.h"
#include "game_main.h"
#include "game_server_session_configure.h"
#include "server_material_state.h"
#include "graphics/main_model_render_particles.h"
#include "graphics/main_model_render_selection.h"
#include "network/context_protected_values.h"
#include <intrin.h>

#pragma runtime_checks("", off)

namespace nr2003::core {
double __cdecl server_random_uniform_005f51c0(std::uint32_t index);
}

namespace nr2003::server {
namespace {
using Word = std::uint32_t;
using core::server_random_uniform_005f51c0;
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

void decode_wear(ProtectedWear* record, Word* destination) {
    auto* lock = reinterpret_cast<std::uint8_t*>(record) + sizeof(ProtectedWear);
    lock_protected_005f53a0(lock);
    const auto* key = record->key;
    const auto* data = record->data;
    xor_bytes_00425e80(record, nullptr, destination, data, key, 4);
    unlock_protected_005f53b0(lock);
}

// Both forced-failure branches publish 1.0 through the original argument homes.
void publish_failed_wear(ProtectedWear* record, volatile Word* home) {
    home[1] = one;
    auto* lock = reinterpret_cast<std::uint8_t*>(record) + sizeof(ProtectedWear);
    lock_protected_005f53a0(lock);
    const auto* check = record->check;
    xor_bytes_00425e80(record, nullptr, const_cast<Word*>(home), check, protected_values::mask(), 4);
    const auto* checked_data = record->data;
    const Word decoded = home[0];
    if (decoded != field(checked_data)) {
        Word stamp;
        do {
            stamp = static_cast<Word>(rdtsc_005cf80c());
            *protected_values::fault() = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<Word>(rdtsc_005cf80c()) & 0x3fu) == 0) {
        auto* key = record->key;
        refill_key_004f63d0(record, nullptr, key, 4);
    }
    const auto* key = record->key;
    auto* data = record->data;
    xor_bytes_00425e80(record, nullptr, data, const_cast<Word*>(home + 1), key, 4);
    data = record->data;
    auto* new_check = record->check;
    xor_bytes_00425e80(record, nullptr, new_check, protected_values::mask(), data, 4);

    if ((static_cast<Word>(rdtsc_005cf80c()) & 0x3ffu) == 0)
        record->key = static_cast<Word*>(relocate_protected_0051c0e0(record, nullptr, record->key));
    if ((static_cast<Word>(rdtsc_005cf80c()) & 0x1ffu) == 0)
        record->data = static_cast<Word*>(relocate_protected_0051c0e0(record, nullptr, record->data));
    if ((static_cast<Word>(rdtsc_005cf80c()) & 0x7ffu) == 0)
        record->check = static_cast<Word*>(relocate_protected_0051c0e0(record, nullptr, record->check));
    unlock_protected_005f53b0(lock);
}
} // namespace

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

// Server 0054E500. Keep arithmetic in x87 and publish only the native Float32 stores.
__declspec(noinline) void __thiscall ModelRowCondition::update_damage_0054e500(Word, Word) {
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* row = reinterpret_cast<std::uint8_t*>(this);
    auto* record = reinterpret_cast<ProtectedWear*>(row + 0x74);

    auto* model = model_render_record_00562a80(selected_model_index_0055a610());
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
        // 0055A190 returns the live configuration at 00C0599A.
        const Word multiplier = (field(state(0xc0599a), 0x50) & 3u) + 1u;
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
        call load_session_float_0054f660
        fstp dword ptr [peak]
        mov ecx, row
        add ecx, 18ch
        call load_session_float_0054f660
        fcomp dword ptr [peak]
        fnstsw ax
        test ax, 4100h
        jnz next_sample
        mov ecx, row
        add ecx, 18ch
        call load_session_float_0054f660
        fstp dword ptr [peak]
    next_sample:
        mov ecx, row
        add ecx, 1b8h
        call load_session_float_0054f660
        fcomp dword ptr [peak]
        fnstsw ax
        test ax, 4100h
        jnz test_peak
        mov ecx, row
        add ecx, 1b8h
        call load_session_float_0054f660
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
        call track_tire_wear_value_0050fb90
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
        call load_session_float_0054f660
        fadd dword ptr [scratch]
        fstp dword ptr [increment]
        lea eax, increment
        mov ecx, record
        push eax
        call store_protected_float_0051bf00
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
                call particle_power_x87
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
                call server_random_uniform_005f51c0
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
            call tire_wear_grip_0054ea20
            mov edx, row
            fstp dword ptr [edx + 0cch]
            add esp, 4
        }
    } else {
        const Word wheel_index = field(row, 0x6c);
        field(row) = 0;
        packet->set_surface_state_0054b480(wheel_index, 2);
        *home = one;
        __asm {
            mov ecx, record
            push time_home
            call store_protected_float_0051bf00
            mov edx, row
            mov dword ptr [edx + 0cch], 3f19999ah
            fstp st(0)
        }
    }
}
} // namespace nr2003::server

#pragma runtime_checks("", restore)
