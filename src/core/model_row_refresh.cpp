#include "game_main.h"
#include "game_server_session_transition.h"
#include "game_server_session_configure.h"
#include "graphics/main_model_render_preparation.h"
#include "graphics/main_model_render_selection.h"
#include "model_frame_lookups.h"
#include "model_row_condition.h"
#include "network/context_protected_values.h"
#include "network/context_protocol.h"
#include "network/socket_service.h"
#include "physics/track_material_profile.h"
#include "server_material_state.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "recorded_model_activation.h"
#endif

#pragma runtime_checks("", off)
// Inline assembly refers to C++ locals while native calls have pushed arguments.
#pragma optimize("y", off)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern const std::uint32_t surface_weight_006f54b8[];
std::int32_t __cdecl task_get_rate_005f7760();
void __cdecl track_material_auxiliary_0050fbf0(std::uint32_t); // ST0
void __cdecl write_model_render_edge_0054cf10(
    void*, std::uint32_t, void*, void*, void*, void*, std::uint32_t);
void __cdecl update_model_render_edge_0054d090(
    void*, std::uint32_t, void*, void*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl emit_model_render_sparks_00583530(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl emit_model_render_dust_005830a0(void*, void*, std::uint32_t, std::uint32_t);
#define ROW_REFRESH_ENTRY refresh_0054d120
#define ROW_REFRESH_STORE store_protected_float_0051bf00
#define ROW_REFRESH_SESSION load_session_float_0054f660
#define ROW_REFRESH_SCALE model_frame_scale_00579a00
#define ROW_REFRESH_OFFSET model_frame_offset_005799f0
#define ROW_REFRESH_CHANNEL model_frame_channel_00579990
#define ROW_REFRESH_THRESHOLD model_row_threshold_0074b9bc
#define ROW_REFRESH_AUX track_material_auxiliary_0050fbf0
#define ROW_REFRESH_HEAT track_tire_heat_value_0050fba0
#define ROW_REFRESH_WEIGHT surface_weight_006f54b8
#define ROW_REFRESH_GRIP track_material_grip_0050fbd0
#define ROW_REFRESH_FORCE update_force_0054ed70
#define ROW_REFRESH_WEAR update_damage_0054e500
#else
namespace nr2003::network {
using core::ModelRowCondition;
using core::load_session_float_0054fb50;
using core::model_frame_scale_00579ef0;
using core::model_frame_offset_00579ee0;
using core::model_frame_channel_00579e80;
using core::model_row_heat_00510090;
using core::model_row_view_0074c954;
using nr::physics::track_material_auxiliary_005100e0;
using nr::physics::track_material_grip_005100c0;
#define ROW_REFRESH_ENTRY refresh_0054d610
#define ROW_REFRESH_STORE store_protected_float_0051c3f0
#define ROW_REFRESH_SESSION load_session_float_0054fb50
#define ROW_REFRESH_SCALE model_frame_scale_00579ef0
#define ROW_REFRESH_OFFSET model_frame_offset_00579ee0
#define ROW_REFRESH_CHANNEL model_frame_channel_00579e80
#define ROW_REFRESH_THRESHOLD model_row_view_0074c954
#define ROW_REFRESH_AUX track_material_auxiliary_005100e0
#define ROW_REFRESH_HEAT model_row_heat_00510090
#define ROW_REFRESH_WEIGHT model_frame_view_006f64b8
#define ROW_REFRESH_GRIP track_material_grip_005100c0
#define ROW_REFRESH_FORCE update_force_0054f260
#define ROW_REFRESH_WEAR update_damage_0054e9f0
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
namespace {
#endif
// Share the native Float32 words with Server's recorded bank configuration.
const std::uint32_t threshold_bias_006ed350 = 0x43889333;
const std::uint32_t response_base_006f48e4 = 0x3f9ae148;
const std::uint32_t wear_interval_006e8824 = 0x3e4ccccd;
#if !defined(NR2003_SERVER_FOREGROUND)
} // namespace
#endif

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using network::xor_bytes_00425e80;

#pragma pack(push, 1)
template<class T> struct Unaligned { T value; };
struct ProtectedFloat {
    Word* volatile data;
    Word* volatile check;
    Word* volatile key;
};
#pragma pack(pop)
static_assert(sizeof(ProtectedFloat) == 0x0c);

template<class T = Word>
volatile T& field(const void* base, Word offset = 0) {
    return reinterpret_cast<volatile Unaligned<T>*>(
        reinterpret_cast<std::uintptr_t>(base) + offset)->value;
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr Byte* cell(Word address) {
    return server_zero_state_00760000 + (address - 0x760000u);
}
Byte* ambient_value() { return cell(0xe0a8a0); }
Byte* wind_value() { return cell(0xbf2a70); }
Byte* wear_load() { return cell(0xc0771c); }
auto* value_mask() { return protected_values::mask(); }
auto& value_fault() { return *protected_values::fault(); }
constexpr auto enter_lock = lock_protected_005f53a0;
constexpr auto leave_lock = unlock_protected_005f53b0;
constexpr auto read_timestamp = rdtsc_005cf80c;
constexpr auto refill = refill_key_004f63d0;
constexpr auto relocate = relocate_protected_0051c0e0;
constexpr auto selected_model = selected_model_index_0055a610;
constexpr auto model_at = model_render_record_00562a80;
constexpr auto task_rate = task_get_rate_005f7760;
constexpr auto emit_sparks = emit_model_render_sparks_00583530;
constexpr auto emit_dust = emit_model_render_dust_005830a0;
constexpr auto create_edge = write_model_render_edge_0054cf10;
constexpr auto update_edge = update_model_render_edge_0054d090;
#else
Byte* ambient_value() { return core::model_row_view_00e0b830; }
Byte* wind_value() { return model_frame_view_00bf3a00; }
Byte* wear_load() { return core::model_row_view_00c086ac; }
auto* value_mask() { return &protected_mask_00f72118; }
volatile auto& value_fault() { return protected_fault_00f7212c; }
constexpr auto enter_lock = lock_protected_005f5890;
constexpr auto leave_lock = unlock_protected_005f58a0;
constexpr auto read_timestamp = core::rdtsc_005cfcfc;
constexpr auto refill = refill_key_004f68c0;
constexpr auto relocate = relocate_protected_0051c5d0;
constexpr auto selected_model = core::selected_server_model_0055ab00;
constexpr auto model_at = core::server_model_interface_00562f70;
constexpr auto task_rate = task_rate_005f7c50;
constexpr auto emit_sparks = emit_model_render_sparks_00583a20;
constexpr auto emit_dust = emit_model_render_dust_00583590;
constexpr auto create_edge = write_model_render_edge_0054d400;
constexpr auto update_edge = update_model_render_edge_0054d580;
#endif

ProtectedFloat* record(Byte* row, Word offset) {
    return reinterpret_cast<ProtectedFloat*>(row + offset);
}

Byte* record_lock(ProtectedFloat* value) {
    return reinterpret_cast<Byte*>(value) + sizeof(ProtectedFloat);
}

Word read_packet(ProtectedFloat* value) {
    Word result;
    auto* lock = record_lock(value);
    enter_lock(lock);
    const auto* key = value->key;
    const auto* data = value->data;
    xor_bytes_00425e80(value, nullptr, &result, data, key, sizeof(result));
    leave_lock(lock);
    return result;
}

// The row uses these direct reads as well as the XOR-packet path above.
enum class ReadOrder { key_pointer_first, data_pointer_first, key_word_first };

template<ReadOrder order = ReadOrder::key_pointer_first>
Word read_word(ProtectedFloat* value) {
    auto* lock = record_lock(value);
    enter_lock(lock);
    const auto* first = order == ReadOrder::data_pointer_first ? value->data : value->key;
    const auto* second = order == ReadOrder::data_pointer_first ? value->key : value->data;
    Word bits;
    if constexpr (order == ReadOrder::key_pointer_first) {
        const Word data_bits = field(second);
        bits = data_bits ^ field(first);
    } else {
        const Word first_bits = field(first);
        bits = first_bits ^ field(second);
    }
    leave_lock(lock);
    return bits;
}

void store_float(ProtectedFloat* value, const float* input) {
    // The row discards the protected store's x87 return without rounding.
    __asm {
        push input
        mov ecx, value
        call ROW_REFRESH_STORE
        fstp st(0)
    }
}

Word timestamp() { return static_cast<Word>(read_timestamp()); }

// DBC0..DC93, DD34..DDFE and E3E5..E4BE. The clear path rekeys with
// one timestamp instead of the byte refill and writes the data word directly.
enum class WriteKind { first_limit, second_limit, clear_clock };

template<WriteKind kind>
void overwrite(ProtectedFloat* value, const volatile Word& input) {
    auto* lock = record_lock(value);
    enter_lock(lock);
    const auto* check = value->check;
    const volatile Word& live_mask = *value_mask();
    Word mask;
    Word check_bits;
    if constexpr (kind == WriteKind::first_limit) {
        check_bits = field(check);
        mask = live_mask;
    } else {
        mask = live_mask;
        check_bits = field(check);
    }
    const Word expected = check_bits ^ mask;
    if (expected != field(value->data)) {
        Word stamp;
        do {
            stamp = timestamp();
            value_fault() = stamp;
        } while (stamp == 0);
    }
    if ((timestamp() & 0x3f) == 0) {
        auto* key = value->key;
        if constexpr (kind == WriteKind::clear_clock) field(key) = timestamp();
        else refill(value, nullptr, key, 4);
    }
    const auto* key = value->key;
    auto* data = value->data;
    if constexpr (kind == WriteKind::clear_clock) field(data) = field(key) ^ input;
    else xor_bytes_00425e80(value, nullptr, data, const_cast<const Word*>(&input), key, 4);
    data = value->data;
    auto* new_check = value->check;
    xor_bytes_00425e80(value, nullptr, new_check, value_mask(), data, 4);

    if ((timestamp() & 0x3ff) == 0)
        value->key = static_cast<Word*>(relocate(value, nullptr, value->key));
    if ((timestamp() & 0x1ff) == 0)
        value->data = static_cast<Word*>(relocate(value, nullptr, value->data));
    if ((timestamp() & 0x7ff) == 0)
        value->check = static_cast<Word*>(relocate(value, nullptr, value->check));
    leave_lock(lock);
}

bool greater(Word left, const volatile Word& right) {
    const auto* rightAddress = &right;
    Word status;
    __asm {
        fld dword ptr [left]
        mov edx, rightAddress
        fcomp dword ptr [edx]
        fnstsw ax
        movzx eax, ax
        mov status, eax
    }
    return (status & 0x4100u) == 0;
}

bool less(Word left, Word right) {
    Word status;
    __asm {
        fld dword ptr [left]
        fcomp dword ptr [right]
        fnstsw ax
        movzx eax, ax
        mov status, eax
    }
    return (status & 0x0500u) == 0x0100u;
}

// Use the caller's x87 precision and rounding mode. The inputs here are all
// native Float32 words; these names retain the Server addresses for audit.
const Word zero = 0;
const Word one = 0x3f800000;
const Word half = 0x3f000000;
const Word speed_floor_006e94cc = 0x3dcccccd;
const Word speed_blend_006e9470 = 0x3ecccccd;
const Word thermal_average_006f4938 = 0x3eaaaa3b;
const Word speed_ceiling_006e9630 = 0x41400000;
const Word speed_base_006f4894 = 0x3e6631f9;
const Word speed_scale_006f488c = 0x3cd013a9;
const Word low_speed_divisor_006f43c0 = 0x3daaaaab;
const Word response_floor_006ec020 = 0x3f666666;
const Word response_decay_006f4934 = 0x3974aa50;
const Word slip_floor_006e962c = 0x40400000;
const Word slip_ceiling_006e9478 = 0x41200000;
const Word slip_ramp_006f4930 = 0x3e124925;
const Word spark_slip_006f2e2c = 0x40c00000;
const Word spark_floor_006f492c = 0x462be000;
const Word spark_scale_006e9480 = 0x3727c5ac;
const Word minimum_motion_squared_006f4928 = 0x3c23d70b;
const Word bias_high_006f4924 = 0x3e5f66f9;
const Word bias_low_006f491c = 0xbe5f66f9;
const Word light_weight_006e9504 = 0x3f19999a;
const Word heavy_weight_006f4920 = 0x3fb33333;
const Word bias_scale_006f4918 = 0x4092ad59;
const Word four_006e8804 = 0x40800000;
const Word temperature_limit_006f4914 = 0x428c0000;
const Word thermal_exponent_006f4910 = 0x3b83126f;
const Word cooling_scale_006f490c = 0x3f99999a;
const Word grip_exponent_006f4908 = 0xbc800000;
const Word heat_boost_floor_006e9620 = 0x41100000;
const Word heat_boost_scale_006f3a50 = 0x3de38e39;
const Word two = 0x40000000;
const Word link_scale_006ed5e0 = 0x41900000;
const Word lateral_transfer_006e948c = 0x3ca3d70a;
const Word three_halves_006e9494 = 0x3fc00000;
const Word edge_speed_bias_006f48dc = 0x41c80000;
const Word edge_floor_006f48d4 = 0x3eae147b;
const Word edge_ceiling_006f48d8 = 0x40000000;
const Word dust_rate_scale_006f48d0 = 0x43aa0000;
const Word dust_floor_006f48c8 = 0x42b40000;
const Word dust_ceiling_006f48cc = 0x43520000;
const Word effect_floor_006e94a4 = 0x3c23d70a;
const Word quarter_006e950c = 0x3e800000;
const volatile Byte edge_surface_006f5508[]{
    0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

// 0054D120..0054D36D. Each explicit store is a Float32 rounding boundary.
void publish_initial_response(Byte* row) {
    const auto* ambient = ambient_value();
    __asm {
        mov eax, ambient
        fld dword ptr [eax]
        fadd dword ptr [threshold_bias_006ed350]
        fstp dword ptr [ROW_REFRESH_THRESHOLD]
    }
    const auto count = field<std::int32_t>(row, 0x2b8);
    if (count > 0) {
        __asm {
            mov eax, row
            fild dword ptr [count]
            fdivr dword ptr [one]
            fld st(0)
            fmul dword ptr [eax + 2ach]
            fstp dword ptr [eax + 2ach]
            fld st(0)
            fmul dword ptr [eax + 2b0h]
            fstp dword ptr [eax + 2b0h]
            fmul dword ptr [eax + 2b4h]
            fstp dword ptr [eax + 2b4h]
        }
    }
    Word squareTerm;
    Word status;
    __asm {
        mov edx, row
        push dword ptr [edx + 2c0h]
        call ROW_REFRESH_SCALE
        mov edx, row
        fmul dword ptr [edx + 2cch]
        push dword ptr [edx + 2c0h]
        fmul dword ptr [edx + 2cch]
        fstp dword ptr [squareTerm]
        call ROW_REFRESH_OFFSET
        add esp, 8
        mov edx, row
        fadd dword ptr [squareTerm]
        fst dword ptr [edx + 2c4h]
        fcomp dword ptr [one]
        fnstsw ax
        movzx eax, ax
        mov status, eax
    }
    if (!(status & 0x4100)) field(row, 0x2c4) = one;
    auto* center = record(row, 0x1e4);
    auto* inner = record(row, 0x210);
    auto* outer = record(row, 0x23c);
    if (less(field(row), speed_floor_006e94cc)) {
        field(row, 0x2a0) = zero;
    } else {
        const Word centerValue = read_packet(center);
        Word outerValue;
        __asm {
            mov ecx, outer
            call ROW_REFRESH_SESSION
            fstp dword ptr [outerValue]
            mov ecx, inner
            call ROW_REFRESH_SESSION
            mov edx, row
            fadd dword ptr [outerValue]
            fadd dword ptr [centerValue]
            fmul dword ptr [thermal_average_006f4938]
            fsub dword ptr [ROW_REFRESH_THRESHOLD]
            fmul dword ptr [speed_blend_006e9470]
            fadd dword ptr [ROW_REFRESH_THRESHOLD]
            fdiv dword ptr [ROW_REFRESH_THRESHOLD]
            fmul dword ptr [edx]
            fstp dword ptr [edx + 2a0h]
        }
    }
    __asm {
        mov edx, row
        fld dword ptr [edx + 2a0h]
        fcomp dword ptr [speed_ceiling_006e9630]
        fld dword ptr [speed_base_006f4894]
        fmul dword ptr [speed_scale_006f488c]
        fnstsw ax
        fmul dword ptr [speed_scale_006f488c]
        test ax, 4100h
        jnz initial_low_speed
        fdiv dword ptr [edx + 2a0h]
        jmp store_initial_speed
    initial_low_speed:
        fmul dword ptr [low_speed_divisor_006f43c0]
    store_initial_speed:
        fstp dword ptr [edx + 2a4h]
        fld dword ptr [edx + 4]
        fdivr dword ptr [edx + 2a0h]
        fmul dword ptr [response_floor_006ec020]
        fadd dword ptr [speed_floor_006e94cc]
        fstp dword ptr [edx + 298h]
    }
    const Word centerValue = read_packet(center);
    Word divisor;
    Word innerValue;
    __asm {
        mov edx, row
        fld dword ptr [edx + 8]
        fdivr dword ptr [edx + 2a0h]
        fmul dword ptr [response_floor_006ec020]
        fadd dword ptr [speed_floor_006e94cc]
        fstp dword ptr [divisor]
        mov ecx, inner
        call ROW_REFRESH_SESSION
        fstp dword ptr [innerValue]
        mov ecx, outer
        call ROW_REFRESH_SESSION
        fadd dword ptr [innerValue]
        mov edx, row
        push dword ptr [edx + 2c0h]
        push 19
        fadd dword ptr [centerValue]
        mov eax, dword ptr [edx + 298h]
        mov status, eax
        fmul dword ptr [response_decay_006f4934]
        fsubr dword ptr [response_base_006f48e4]
        fld dword ptr [divisor]
        fmul dword ptr [edx + 34h]
        fadd st(0), st(0)
        fdivp st(1), st(0)
        fstp dword ptr [edx + 29ch]
        call ROW_REFRESH_CHANNEL
        fmul dword ptr [status]
        add esp, 8
        mov edx, row
        fstp dword ptr [edx + 2a8h]
        fld dword ptr [edx + 2c4h]
        fdiv dword ptr [edx + 298h]
        fstp dword ptr [edx + 2c4h]
    }
}

// 0054D36E..0054D512. The x87 slip sum stays unrounded through the gates.
void publish_slip_and_sparks(Byte* row) {
    Word absA;
    Word absB;
    Word kind;
    Word strength;
    Word emit;
    __asm {
        mov edx, row
        fld dword ptr [edx + 2c8h]
        fmul dword ptr [edx + 2cch]
        fstp dword ptr [edx + 2d4h]
        fld dword ptr [edx + 2dch]
        fmul dword ptr [edx + 2e8h]
        fmul dword ptr [edx + 2e4h]
        fld dword ptr [edx + 2d8h]
        fmul dword ptr [edx + 2ech]
        fmul dword ptr [edx + 2e4h]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fsqrt
        fstp dword ptr [edx + 2d0h]
        fstp st(0)
        fstp st(0)
        mov eax, dword ptr [edx + 2e8h]
        and eax, 7fffffffh
        mov absA, eax
        mov eax, dword ptr [edx + 2ech]
        and eax, 7fffffffh
        mov absB, eax
        fld dword ptr [absB]
        fadd dword ptr [absA]
        fadd dword ptr [edx + 2cch]
        fcom dword ptr [slip_floor_006e962c]
        fnstsw ax
        test ah, 5
        jp slip_above_floor
        mov dword ptr [edx + 2d0h], 0
        mov dword ptr [edx + 2d4h], 0
        jmp spark_surface
    slip_above_floor:
        fcom dword ptr [slip_ceiling_006e9478]
        fnstsw ax
        test ah, 5
        jp spark_surface
        fld dword ptr [slip_floor_006e962c]
        fsubr st(0), st(1)
        fmul dword ptr [slip_ramp_006f4930]
        fld st(0)
        fmul dword ptr [edx + 2d0h]
        fstp dword ptr [edx + 2d0h]
        fmul dword ptr [edx + 2d4h]
        fstp dword ptr [edx + 2d4h]
    spark_surface:
        mov emit, 0
        mov ecx, dword ptr [edx + 2c0h]
        mov kind, ecx
        sub ecx, 6
        cmp ecx, 2
        ja discard_spark_sum
        fcomp dword ptr [spark_slip_006f2e2c]
        fnstsw ax
        test ax, 4100h
        jnz finish_sparks
        mov ecx, kind
        fld dword ptr [ROW_REFRESH_WEIGHT + ecx * 4]
        fmul dword ptr [edx + 2d4h]
        fld dword ptr [edx + 2d0h]
        fsub dword ptr [spark_floor_006f492c]
        faddp st(1), st(0)
        fcom dword ptr [zero]
        fnstsw ax
        test ax, 4100h
        jnz discard_spark_sum
        fmul dword ptr [spark_scale_006e9480]
        fst dword ptr [strength]
        fcomp dword ptr [one]
        fnstsw ax
        test ax, 4100h
        jnz have_spark_strength
        mov strength, 3f800000h
    have_spark_strength:
        mov emit, 1
        jmp finish_sparks
    discard_spark_sum:
        fstp st(0)
    finish_sparks:
    }
    if (emit) {
        const auto* model = model_at(selected_model());
        const auto* target = field<void*>(model, 0x5ae);
        if (target) emit_sparks(row + 0x9ec, row + 0x9f8, field(target, 0x3c), strength);
    }
}

struct ThermalFrame {
    Word rate;
    Word time;
    Word weights[3];
    Word coupling;
    Word heat;
    Word heatTransfer;
    Word slipTransfer;
    Word grip;
    Word heatRatio;
    Word inverseMass;
    Word inverseCapacity;
    Word slipMagnitude;
    Word ambientFirst;
    Word ambientSecond;
    void* target;
};

// 0054D513..0054D93C. Read both material packets before choosing the target.
void prepare_thermal_frame(Byte* row, ThermalFrame& frame) {
    const auto rate = task_rate();
    Word effectScale = field(row, 0x0c);
    Word surface = field(row, 0x2c0);
    Word auxiliary;
    Word seconds;
    Word floatRate;
    Word heat;
    Word slip;
    __asm {
        fild dword ptr [rate]
        fstp dword ptr [floatRate]
        fld dword ptr [one]
        fdiv dword ptr [floatRate]
        fstp dword ptr [seconds]
        push surface
        call ROW_REFRESH_AUX
        add esp, 4
        fstp dword ptr [auxiliary]
        call ROW_REFRESH_HEAT
        fmul dword ptr [auxiliary]
        mov edx, row
        mov eax, dword ptr [edx + 2c0h]
        mov surface, eax
        mov eax, dword ptr [edx + 0ch]
        fmul dword ptr [effectScale]
        mov effectScale, eax
        fmul dword ptr [edx + 2d0h]
        fmul dword ptr [half]
        fstp dword ptr [heat]
        push surface
        call ROW_REFRESH_AUX
        add esp, 4
        fstp dword ptr [auxiliary]
        call ROW_REFRESH_HEAT
        mov edx, row
        fmul dword ptr [auxiliary]
        fmul dword ptr [effectScale]
        fmul dword ptr [edx + 2d4h]
        fstp dword ptr [slip]
    }
    frame.rate = floatRate;
    frame.time = seconds;
    const auto* model = model_at(selected_model());
    void* target = field<void*>(model, 0x5ae);
    frame.target = target;
    if (target) {
        Word status;
        __asm {
            mov eax, target
            fld dword ptr [eax + 14h]
            fld dword ptr [eax + 10h]
            fld dword ptr [eax + 0ch]
            fld st(0)
            fmul st(0), st(1)
            fld st(2)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fld st(3)
            fmul st(0), st(4)
            faddp st(1), st(0)
            fcomp dword ptr [minimum_motion_squared_006f4928]
            fstp st(0)
            fnstsw ax
            fstp st(0)
            fstp st(0)
            movzx eax, ax
            mov status, eax
        }
        if ((status & 0x500) == 0x100) heat = slip = 0;
    }
    auto* weights = frame.weights;
    const std::int32_t side = (field(row, 0x6c) & 1) ? 1 : -1;
    Word blend;
    __asm {
        mov edx, row
        fild dword ptr [side]
        fmul dword ptr [edx + 2bch]
        fst dword ptr [blend]
        fcomp dword ptr [bias_high_006f4924]
        fnstsw ax
        test ax, 4100h
        jnz test_low_bias
        fld dword ptr [light_weight_006e9504]
        fld dword ptr [heavy_weight_006f4920]
        jmp apply_height_weight
    test_low_bias:
        fld dword ptr [blend]
        fcomp dword ptr [bias_low_006f491c]
        fnstsw ax
        test ah, 5
        jp blend_weights
        fld dword ptr [heavy_weight_006f4920]
        fld dword ptr [light_weight_006e9504]
        jmp apply_height_weight
    blend_weights:
        fld dword ptr [blend]
        fmul dword ptr [bias_scale_006f4918]
        fmul dword ptr [speed_blend_006e9470]
        fstp dword ptr [blend]
        fld dword ptr [one]
        fsub dword ptr [blend]
        fld dword ptr [blend]
        fadd dword ptr [one]
    apply_height_weight:
        fld dword ptr [edx + 2a0h]
        fmul dword ptr [response_floor_006ec020]
        fld dword ptr [edx + 8]
        fsub dword ptr [four_006e8804]
        fdivp st(1), st(0)
        fadd dword ptr [speed_floor_006e94cc]
        fsqrt
        fld dword ptr [one]
        fdiv st(0), st(1)
        fst dword ptr [blend]
        mov ecx, weights
        fmul st(0), st(3)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fld dword ptr [blend]
        fmul st(0), st(1)
        fstp dword ptr [ecx + 8]
        fstp st(0)
        fstp st(0)
    }

    Word hottest = read_packet(record(row, 0x160));
    for (Word offset = 0x18c; offset <= 0x1b8; offset += 0x2c) {
        auto* value = record(row, offset);
        Word status;
        __asm {
            mov ecx, value
            call ROW_REFRESH_SESSION
            fcomp dword ptr [hottest]
            fnstsw ax
            movzx eax, ax
            mov status, eax
        }
        if (!(status & 0x4100)) {
            __asm {
                mov ecx, value
                call ROW_REFRESH_SESSION
                fstp dword ptr [hottest]
            }
        }
    }
    auto* inner = record(row, 0x210);
    auto* outer = record(row, 0x23c);
    const Word centerValue = read_packet(record(row, 0x1e4));
    const Word thermalBaseline = field(row, 0x54);
    Word innerValue;
    Word thermalDelta;
    Word coefficient;
    Word grip;
    __asm {
        mov ecx, inner
        call ROW_REFRESH_SESSION
        fstp dword ptr [innerValue]
        mov ecx, outer
        call ROW_REFRESH_SESSION
        fadd dword ptr [innerValue]
        fadd dword ptr [centerValue]
        fmul dword ptr [thermal_average_006f4938]
        fadd dword ptr [hottest]
        fmul dword ptr [half]
        fsub dword ptr [thermalBaseline]
        fst dword ptr [thermalDelta]
        fcomp dword ptr [temperature_limit_006f4914]
        fnstsw ax
        test ah, 5
        jp limit_thermal_delta
        fld dword ptr [thermalDelta]
        fld dword ptr [thermalDelta]
        fcomp dword ptr [zero]
        fnstsw ax
        test ah, 5
        jp standard_cooling
        fstp st(0)
        fld dword ptr [thermalDelta]
        lea ecx, cooling_scale_006f490c
        jmp exponentiate_thermal_delta
    limit_thermal_delta:
        fld dword ptr [temperature_limit_006f4914]
    standard_cooling:
        lea ecx, four_006e8804
    exponentiate_thermal_delta:
        fmul dword ptr [thermal_exponent_006f4910]
        fldl2e
        fmulp st(1), st(0)
        fld st(0)
        frndint
        fxch st(1)
        fsub st(0), st(1)
        f2xm1
        fld1
        faddp st(1), st(0)
        fscale
        fstp st(1)
        fsub dword ptr [one]
        fld st(0)
        fmul st(0), st(1)
        fmul dword ptr [ecx]
        fsubr dword ptr [one]
        fstp dword ptr [coefficient]
        fstp st(0)
    }
    frame.coupling = coefficient;
    frame.heat = heat;
    const Word slipMagnitude = field(row, 0x2f0) & 0x7fffffffu;
    frame.slipMagnitude = slipMagnitude;
    Word inverseMass;
    Word inverseCapacity;
    Word heatRatio;
    __asm {
        mov edx, row
        fld dword ptr [edx + 8]
        fsub dword ptr [four_006e8804]
        fsubr dword ptr [edx + 2a0h]
        fld st(0)
        fmul st(0), st(1)
        fmul dword ptr [grip_exponent_006f4908]
        fldl2e
        fmulp st(1), st(0)
        fld st(0)
        frndint
        fxch st(1)
        fsub st(0), st(1)
        f2xm1
        fld1
        faddp st(1), st(0)
        fscale
        fstp st(1)
        fstp st(1)
        fmul dword ptr [speed_floor_006e94cc]
        fadd dword ptr [response_floor_006ec020]
        fstp dword ptr [grip]
        fld dword ptr [one]
        fdiv dword ptr [edx + 10h]
        fstp dword ptr [inverseMass]
        fld dword ptr [one]
        fdiv dword ptr [edx + 14h]
        fstp dword ptr [inverseCapacity]
        fld dword ptr [inverseMass]
        fmul dword ptr [heat]
        fstp dword ptr [heatRatio]
    }
    frame.grip = grip;
    frame.inverseMass = inverseMass;
    frame.inverseCapacity = inverseCapacity;
    frame.heatRatio = heatRatio;
    Word heatTransfer = heat;
    if (less(slipMagnitude, heat_boost_floor_006e9620)) {
        __asm {
            fld dword ptr [slipMagnitude]
            fmul dword ptr [heat]
            fmul dword ptr [heat_boost_scale_006f3a50]
            fstp dword ptr [heatTransfer]
            fld dword ptr [slipMagnitude]
            fmul dword ptr [slip]
            fmul dword ptr [heat_boost_scale_006f3a50]
            fstp dword ptr [slip]
        }
    }
    frame.heatTransfer = heatTransfer;
    frame.slipTransfer = slip;

    const auto* wind = wind_value();
    const auto* link = field<void*>(row, 0x70);
    Word ambientFirst;
    Word ambientSecond;
    __asm {
        mov eax, wind
        mov edx, link
        fld dword ptr [eax]
        fadd dword ptr [two]
        fsqrt
        fmul dword ptr [seconds]
        fmul dword ptr [link_scale_006ed5e0]
        fld dword ptr [edx + 14h]
        fmul st(0), st(1)
        fstp dword ptr [ambientFirst]
        fld dword ptr [edx + 18h]
        fmul st(0), st(1)
        fstp dword ptr [ambientSecond]
        fstp st(0)
    }
    frame.ambientFirst = ambientFirst;
    frame.ambientSecond = ambientSecond;
}

// 0054D93D..0054DE0F. Each transfer and each publication rounds separately.
Word transfer_lanes(Byte* row, const ThermalFrame& frame) {
    const Word heat = frame.heatTransfer;
    const Word slip = frame.slipTransfer;
    const Word inverseMass = frame.inverseMass;
    const Word inverseCapacity = frame.inverseCapacity;
    const Word time = frame.time;
    const Word ambientFirst = frame.ambientFirst;
    const Word ambientSecond = frame.ambientSecond;
    Word peak = 0;
    for (Word lane = 0; lane != 3; ++lane) {
        auto* first = record(row, 0x160 + lane * 0x2c);
        auto* second = record(row, 0x1e4 + lane * 0x2c);
        const Word beforeFirst = read_word(first);
        const Word beforeSecond = read_word(second);
        Word transfer;
        __asm {
            mov eax, row
            fld dword ptr [beforeFirst]
            fsub dword ptr [beforeSecond]
            fmul dword ptr [eax + 50h]
            fstp dword ptr [transfer]
        }
        const Word firstPacket = read_packet(first);
        const Word weight = frame.weights[lane];
        float next;
        __asm {
            fld dword ptr [heat]
            fmul dword ptr [weight]
            fsub dword ptr [transfer]
            fmul dword ptr [inverseMass]
            fmul dword ptr [time]
            fadd dword ptr [firstPacket]
            fstp dword ptr [next]
        }
        store_float(first, &next);

        const Word secondPacket = read_packet(second);
        __asm {
            fld dword ptr [transfer]
            fadd dword ptr [slip]
            fmul dword ptr [inverseCapacity]
            fmul dword ptr [time]
            fadd dword ptr [secondPacket]
            fstp dword ptr [next]
        }
        store_float(second, &next);

        // The ambient pass samples each committed value, then decodes it
        // again under a separate lock before subtracting the rounded loss.
        const Word firstSample = read_word(first);
        Word loss;
        __asm {
            fld dword ptr [firstSample]
            fsub dword ptr [ROW_REFRESH_THRESHOLD]
            fmul dword ptr [ambientFirst]
            fmul dword ptr [inverseMass]
            fstp dword ptr [loss]
        }
        const Word firstCurrent = read_packet(first);
        __asm {
            fld dword ptr [firstCurrent]
            fsub dword ptr [loss]
            fstp dword ptr [next]
        }
        store_float(first, &next);
        const Word secondSample = read_word<ReadOrder::key_word_first>(second);
        __asm {
            fld dword ptr [secondSample]
            fsub dword ptr [ROW_REFRESH_THRESHOLD]
            fmul dword ptr [ambientSecond]
            fmul dword ptr [inverseCapacity]
            fstp dword ptr [loss]
        }
        const Word secondCurrent = read_packet(second);
        __asm {
            fld dword ptr [secondCurrent]
            fsub dword ptr [loss]
            fstp dword ptr [next]
        }
        store_float(second, &next);

        const auto& ceiling = field(row, 0x58);
        const Word secondLimit = read_word<ReadOrder::data_pointer_first>(second);
        if (greater(secondLimit, ceiling)) overwrite<WriteKind::second_limit>(second, ceiling);
        if (greater(read_word(first), peak)) peak = read_word<ReadOrder::data_pointer_first>(first);
        const Word firstLimit = read_word(first);
        if (greater(firstLimit, ceiling)) overwrite<WriteKind::first_limit>(first, ceiling);
    }
    return peak;
}

// 0054DE10..0054E009. The two passes differ in how they sample the source pair.
void transfer_lateral(Byte* row, const ThermalFrame& frame) {
    auto* middle = record(row, 0x210);
    const Word inverseCapacity = frame.inverseCapacity;
    const Word time = frame.time;
    for (Word offset = 0x1e4; offset <= 0x23c; offset += 0x58) {
        auto* peer = record(row, offset);
        const Word middleSample = offset == 0x1e4
            ? read_word<ReadOrder::key_word_first>(middle) : read_packet(middle);
        const Word peerSample = offset == 0x1e4 ? read_word(peer) : read_packet(peer);
        Word transfer;
        __asm {
            mov eax, row
            fld dword ptr [middleSample]
            fsub dword ptr [peerSample]
            fmul dword ptr [eax + 50h]
            fmul dword ptr [inverseCapacity]
            fmul dword ptr [time]
            fmul dword ptr [lateral_transfer_006e948c]
            fstp dword ptr [transfer]
        }
        const Word middleCurrent = read_packet(middle);
        float next;
        __asm {
            fld dword ptr [middleCurrent]
            fsub dword ptr [transfer]
            fstp dword ptr [next]
        }
        store_float(middle, &next);
        const Word peerCurrent = read_packet(peer);
        __asm {
            fld dword ptr [peerCurrent]
            fadd dword ptr [transfer]
            fstp dword ptr [next]
        }
        store_float(peer, &next);
    }
}

Word edge_height(Byte* row) {
    const auto* link = field<void*>(row, 0x70);
    Word height;
    __asm {
        mov eax, link
        fld dword ptr [eax + 0ch]
        fsub dword ptr [effect_floor_006e94a4]
        fstp dword ptr [height]
    }
    return height;
}

void refresh_existing_edge(Byte* row, void* target, Word strength) {
    const Word wheel = field(row, 0x6c);
    const Word slot = wheel + selected_model() * 4u;
    update_edge(
        target, edge_height(row), row + 0xa04, row + 0xa34, row + 0x9ec, row + 0x9f8, strength, slot);
}

// 0054E00A..0054E29E. The bit estimate uses the rounded magnitude,
// but its two refinements use the magnitude still in ST0.
void publish_edge_and_dust(Byte* row, const ThermalFrame& frame, Word peak) {
    auto* target = frame.target;
    if (!target) return;
    const Word heatRatio = frame.heatRatio;
    Word magnitudeBits;
    Word estimate;
    Word edge = 0;
    __asm {
        mov edx, row
        fld dword ptr [edx + 2f0h]
        fld dword ptr [edx + 2e8h]
        fld st(1)
        fmulp st(2), st(0)
        fld st(0)
        fmul st(0), st(1)
        faddp st(2), st(0)
        fstp st(0)
        fst dword ptr [magnitudeBits]
        fld dword ptr [half]
        mov ecx, 0be7ffffdh
        sub ecx, magnitudeBits
        shr ecx, 1
        mov estimate, ecx
        fmul st(0), st(1)
        fld dword ptr [estimate]
        fmul dword ptr [estimate]
        fmul st(0), st(1)
        fsubr dword ptr [three_halves_006e9494]
        fmul dword ptr [estimate]
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [three_halves_006e9494]
        fmul st(0), st(1)
        fmulp st(3), st(0)
        fxch st(2)
        fadd dword ptr [edge_speed_bias_006f48dc]
        fdivr dword ptr [heatRatio]
        fstp st(2)
        fstp st(0)
        fcom dword ptr [edge_floor_006f48d4]
        fnstsw ax
        test ax, 4100h
        jnz discard_edge_strength
        fsub dword ptr [edge_floor_006f48d4]
        fld dword ptr [edge_ceiling_006f48d8]
        fsub dword ptr [edge_floor_006f48d4]
        fdivp st(1), st(0)
        fstp dword ptr [edge]
        jmp edge_strength_ready
    discard_edge_strength:
        fstp st(0)
    edge_strength_ready:
    }
    Word dust = 0;
    const Word rate = frame.rate;
    if (greater(peak, field(row, 0x58))) {
        __asm {
            mov eax, row
            fld dword ptr [peak]
            fsub dword ptr [eax + 58h]
            fld dword ptr [rate]
            fdiv dword ptr [dust_rate_scale_006f48d0]
            fmulp st(1), st(0)
            fstp dword ptr [dust]
        }
    }
    if (greater(heatRatio, dust_floor_006f48c8)) {
        __asm {
            fld dword ptr [heatRatio]
            fsub dword ptr [dust_floor_006f48c8]
            fld dword ptr [dust_ceiling_006f48cc]
            fsub dword ptr [dust_floor_006f48c8]
            fdivp st(1), st(0)
            fadd dword ptr [dust]
            fstp dword ptr [dust]
        }
    }

    const Word surface = field(row, 0x2c0);
    auto& active = field<Byte>(row, 0xa38);
    if (!edge_surface_006f5508[surface]) active = 0;
    if (greater(edge, effect_floor_006e94a4)) {
        if (greater(edge, one)) edge = one;
        if (active) {
            refresh_existing_edge(row, target, edge);
        } else if (edge_surface_006f5508[surface]) {
            active = 1;
            create_edge(
                target, edge_height(row), row + 0xa04, row + 0xa34, row + 0x9ec, row + 0x9f8, 0);
        }
    } else if (active) {
        if (edge_surface_006f5508[surface]) refresh_existing_edge(row, target, 0);
        active = 0;
    }
    if (greater(dust, effect_floor_006e94a4)) {
        if (greater(dust, one)) dust = one;
        emit_dust(row + 0x9ec, row + 0x9f8, field(target, 0x3c), dust);
    }
}

// 0054E29F..0054E4F1. Advance condition, accumulate wear time, then publish grip.
void publish_condition_and_grip(Byte* row, const ThermalFrame& frame) {
    auto* condition = reinterpret_cast<ModelRowCondition*>(row);
    Word magnitude;
    __asm {
        mov eax, row
        fld dword ptr [eax + 268h]
        fmul dword ptr [eax + 2cch]
        fstp dword ptr [magnitude]
        and magnitude, 7fffffffh
        fld dword ptr [magnitude]
        fstp dword ptr [magnitude]
    }
    const Word time = frame.time;
    condition->ROW_REFRESH_FORCE(time, magnitude);
    auto* wearClock = record(row, 0x134);
    const Word elapsed = read_packet(wearClock);
    float next;
    __asm {
        fld dword ptr [elapsed]
        fadd dword ptr [time]
        fstp dword ptr [next]
    }
    store_float(wearClock, &next);
    if (greater(read_word<ReadOrder::key_word_first>(wearClock), wear_interval_006e8824)) {
        Word weight = frame.weights[0];
        if (less(weight, frame.weights[1])) weight = frame.weights[1];
        if (less(weight, frame.weights[2])) weight = frame.weights[2];
        const Word load = field(wear_load()) & 0x7fffffffu;
        const Word slip = frame.slipMagnitude;
        const Word heat = frame.heat;
        Word damage;
        __asm {
            fld dword ptr [load]
            fmul dword ptr [slip]
            fmul dword ptr [quarter_006e950c]
            fadd dword ptr [heat]
            fstp dword ptr [damage]
        }
        const Word damageTime = read_word(wearClock);
        __asm {
            fld dword ptr [damage]
            fmul dword ptr [weight]
            fstp dword ptr [damage]
        }
        condition->ROW_REFRESH_WEAR(damageTime, damage);
        overwrite<WriteKind::clear_clock>(wearClock, zero);
    }
    const Word surface = field(row, 0x2c0);
    const Word grip = frame.grip;
    const Word coupling = frame.coupling;
    __asm {
        push surface
        call ROW_REFRESH_GRIP
        add esp, 4
        mov eax, row
        fmul dword ptr [eax + 0cch]
        fmul dword ptr [grip]
        fmul dword ptr [coupling]
        fstp dword ptr [eax + 0d0h]
    }
}
} // namespace

// Main 0054D610 and Server 0054D120. ECX is the sole argument.
void __thiscall ModelFrameCarRow::ROW_REFRESH_ENTRY() {
    auto* row = reinterpret_cast<Byte*>(this);
    publish_initial_response(row);
    publish_slip_and_sparks(row);
    ThermalFrame frame;
    prepare_thermal_frame(row, frame);
    const Word peak = transfer_lanes(row, frame);
    transfer_lateral(row, frame);
    publish_edge_and_dust(row, frame, peak);
    publish_condition_and_grip(row, frame);
}
} // namespace nr2003::{network, server}

#undef ROW_REFRESH_ENTRY
#undef ROW_REFRESH_STORE
#undef ROW_REFRESH_SESSION
#undef ROW_REFRESH_SCALE
#undef ROW_REFRESH_OFFSET
#undef ROW_REFRESH_CHANNEL
#undef ROW_REFRESH_THRESHOLD
#undef ROW_REFRESH_AUX
#undef ROW_REFRESH_HEAT
#undef ROW_REFRESH_WEIGHT
#undef ROW_REFRESH_GRIP
#undef ROW_REFRESH_FORCE
#undef ROW_REFRESH_WEAR

#pragma optimize("", on)
#pragma runtime_checks("", restore)
