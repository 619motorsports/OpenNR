#include "server_material_state.h"
#include "x87_integer.h"
#include "x87_trig.h"
#include "../physics/coefficient_table.h"
#include "physics/damage_condition_input.h"
#include "runtime/rts.h"
#include "../physics/damage_update.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

namespace nr2003::server {

struct StartupFlagFields;

// Server timer class: the sole virtual returns the current race time.
struct StartupFlagTimer {
    long double (__thiscall* const* methods)(StartupFlagTimer*);
    std::uint32_t time_words[2]; // double at unaligned offset +4
};
static_assert(sizeof(StartupFlagTimer) == 0xc);

struct StartupFlagMethods {
    void (__thiscall* reset)(StartupFlagFields*);
    void (__thiscall* notify_active_rules)(StartupFlagFields*);
    void (__thiscall* refresh)(StartupFlagFields*);
    void (__thiscall* update_word)(StartupFlagFields*, std::uint32_t*, std::uint32_t, std::uint32_t);
    double (__thiscall* sum_words)(StartupFlagFields*, const std::uint32_t*, std::int32_t, std::uint8_t*);
    double (__thiscall* sum_selected_words)(StartupFlagFields*, const std::uint32_t*, std::int32_t);
    std::uint8_t (__thiscall* test_words)(StartupFlagFields*, const std::uint32_t*, std::int32_t, std::uint8_t*);
    double (__thiscall* sum_rules)(StartupFlagFields*, std::uint32_t, std::uint8_t*);
    std::uint8_t (__thiscall* has_kind_seven)(StartupFlagFields*, std::uint32_t);
    std::uint8_t (__thiscall* has_kind_seven_word)(StartupFlagFields*, const std::uint32_t*, std::int32_t);
    void (__thiscall* apply_kinds_three_to_seven)(StartupFlagFields*, std::uint32_t, std::uint32_t);
    void (__thiscall* apply_kind_seven)(StartupFlagFields*, std::uint32_t, std::uint32_t);
    std::uint32_t (__thiscall* test_lane_override)(StartupFlagFields*, std::uint32_t);
    std::uint32_t (__thiscall* test_rule_pair)(StartupFlagFields*, std::uint32_t);
    void (__thiscall* clear_rule_pair)(StartupFlagFields*, std::uint32_t);
};
static_assert(sizeof(StartupFlagMethods) == 0x3c);
static_assert(offsetof(StartupFlagMethods, apply_kind_seven) == 0x2c);

struct StartupFlagFields {
    const StartupFlagMethods* methods;
    const void* const* volatile table;
    volatile std::uint32_t count;
    volatile std::uint32_t states[4][12]; // four 48-byte banks
    StartupFlagTimer timers[48];
    std::uint32_t lane_words[48];
    std::uint8_t override_enabled;
    std::uint8_t lane_marks[48];
    std::uint8_t refresh_flag;

    __declspec(noinline) const void* const* __thiscall bind_00534460(const void* const*);
    __declspec(noinline) std::uint32_t __thiscall clear_005344d0();
};
static_assert(sizeof(StartupFlagFields) == 0x400);
static_assert(offsetof(StartupFlagFields, table) == 4);
static_assert(offsetof(StartupFlagFields, count) == 8);
static_assert(offsetof(StartupFlagFields, states) == 0xc);
static_assert(offsetof(StartupFlagFields, timers) == 0xcc);
static_assert(offsetof(StartupFlagFields, lane_words) == 0x30c);
static_assert(offsetof(StartupFlagFields, override_enabled) == 0x3cc);
static_assert(offsetof(StartupFlagFields, lane_marks) == 0x3cd);
static_assert(offsetof(StartupFlagFields, refresh_flag) == 0x3fd);

// Each relocation names its own live Server rule object, constructed by the Server CRT.
extern std::uint8_t startup_flag_rule_0086c1f8[], startup_flag_rule_0086c038[],
    startup_flag_rule_0086b018[], startup_flag_rule_0086e500[], startup_flag_rule_0086d400[],
    startup_flag_rule_0086b1d0[], startup_flag_rule_0086f170[], startup_flag_rule_0086fc38[],
    startup_flag_rule_0086cad8[], startup_flag_rule_0086ea38[], startup_flag_rule_0086c828[],
    startup_flag_rule_0086e6f8[], startup_flag_rule_0086d200[], startup_flag_rule_0086b908[],
    startup_flag_rule_0086f900[], startup_flag_rule_0086de98[], startup_flag_rule_0086c3e0[],
    startup_flag_rule_0086db38[], startup_flag_rule_008708c8[], startup_flag_rule_0086bc40[],
    startup_flag_rule_0086d308[];

extern StartupFlagFields startup_flag_object_008703c8;
#pragma section(".data$startup_flags", read, write)
__declspec(allocate(".data$startup_flags")) extern const void* const startup_flag_table_00720b40[22]{
    startup_flag_rule_0086c1f8, startup_flag_rule_0086c038, startup_flag_rule_0086b018,
    startup_flag_rule_0086e500, startup_flag_rule_0086d400, startup_flag_rule_0086b1d0,
    startup_flag_rule_0086f170, startup_flag_rule_0086fc38, startup_flag_rule_0086cad8,
    startup_flag_rule_0086ea38, startup_flag_rule_0086c828, startup_flag_rule_0086e6f8,
    startup_flag_rule_0086d200, startup_flag_rule_0086b908, startup_flag_rule_0086f900,
    startup_flag_rule_0086de98, startup_flag_rule_0086c3e0, startup_flag_rule_0086db38,
    startup_flag_rule_008708c8, startup_flag_rule_0086bc40, startup_flag_rule_0086d308, nullptr,
};

extern StartupFlagFields* volatile model_reset_interface_00bdaa48;

extern volatile std::int32_t race_clock_mode_00beada0;
#pragma pack(push, 1)
struct RaceClockTicks { std::int32_t ticks; };
struct RaceClockIndex { std::uint32_t index; };
struct RaceClockModeEntry {
    std::int16_t mode;
    std::uint8_t fields[6];
};
#pragma pack(pop)
static_assert(sizeof(RaceClockModeEntry) == 8);
extern std::uint8_t race_clock_modes_00beae13[];
extern volatile RaceClockIndex race_clock_index_00beae59;
extern volatile RaceClockTicks race_clock_elapsed_00beae65;
std::int32_t __cdecl task_get_rate_005f7760();
extern std::uint64_t cpu_rate_00f717c8;
float __cdecl task_rate_adjust_005f7630();

// Server 005F76E0 spills the counter frequency before reading the rate.
std::int64_t __cdecl task_interval_005f76e0() {
    const auto frequency = static_cast<std::int64_t>(static_cast<const volatile std::uint64_t&>(cpu_rate_00f717c8));
    const volatile double rounded = static_cast<double>(frequency);
    const auto rate = static_cast<long double>(task_get_rate_005f7760());
    const auto adjustment = static_cast<long double>(task_rate_adjust_005f7630());
    return core::binding_truncate_integer(static_cast<long double>(rounded) / (rate * adjustment));
}

// Server 00544970 is a read, not a phase transition.
__declspec(noinline) std::int32_t __cdecl race_phase_00544970() {
    return race_clock_mode_00beada0;
}

std::int32_t __cdecl race_mode_005094c0() {
    race_phase_00544970();
    const auto index = race_clock_index_00beae59.index;
    const auto base = reinterpret_cast<std::uintptr_t>(race_clock_modes_00beae13);
    return reinterpret_cast<const volatile RaceClockModeEntry*>(base + index * sizeof(RaceClockModeEntry))->mode;
}

// Server 00509530 spills the ticks as a double but returns the quotient in ST0.
__declspec(noinline) long double __cdecl race_clock_00509530() {
    race_phase_00544970();
    const volatile double elapsed = static_cast<double>(race_clock_elapsed_00beae65.ticks);
    const auto rate = task_get_rate_005f7760();
    return static_cast<long double>(elapsed) / rate;
}

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl server_count_005f77d0();

// Server 00546350. The model clock at 00509570 reads the phase again.
std::uint32_t __cdecl server_simulation_tick_00546350() {
    if (race_phase_00544970() == 2) {
        const auto* subphase = reinterpret_cast<const volatile std::int32_t*>(
            server_zero_state_00760000 + (0x00beada4 - 0x00760000));
        if (*subphase >= 2) {
            race_phase_00544970();
            return static_cast<std::uint32_t>(race_clock_elapsed_00beae65.ticks);
        }
    }
    return static_cast<std::uint32_t>(server_count_005f77d0());
}

void* __fastcall reset_model_aux_0059f5a0(void* record);
std::uint8_t __cdecl recording_active_00500f90();
// 00501640 finalizes recording stages 3 and 2, then dispatches end handlers.
void __cdecl stop_recording_00501640();

// Server 0055CB70 resets the clock and all 48 auxiliary records.
void __cdecl reset_game_background_clock_0055cb70() {
    const auto cell = [](unsigned address) { return server_zero_state_00760000 + (address - 0x00760000); };
    auto& revision = *reinterpret_cast<volatile std::uint32_t*>(cell(0x00c0720c));
    revision = revision + 1;

    auto* const timing = reinterpret_cast<volatile float*>(cell(0x00c07810));
    timing[1] = static_cast<float>(task_get_rate_005f7760());
    timing[0] = static_cast<float>(1.0L / timing[1]);

    auto* slot = cell(0x00c07818);
    for (std::uint32_t index = 0; index != 48; ++index, slot += 0x32c) {
        reset_model_aux_0059f5a0(slot);
        *reinterpret_cast<volatile std::uint32_t*>(slot + 0x270) = index;
        *reinterpret_cast<volatile std::uint32_t*>(slot + 0x328) = 5000;
    }
    if (recording_active_00500f90()) stop_recording_00501640();
}

// The timer's virtual entry at 0041B410 tail-jumps to the race clock.
long double __thiscall read_flag_timer_0041b410(StartupFlagTimer*) {
    return race_clock_00509530();
}

struct StartupTrackRules;
extern StartupTrackRules* volatile track_rules_interface_00bdfea4;
extern volatile RaceClockTicks race_clock_phase_00beae61;
extern volatile std::uint8_t active_rule_model_00acc03a[];
void __thiscall update_startup_flag_lane_00534640(StartupFlagFields*, std::uint32_t);
struct StartupSession;
struct StartupModel;
struct TrackRangePoint {
    std::uint32_t distance_word;
    std::uint32_t offset_word;
    float angle;
};
static_assert(sizeof(TrackRangePoint) == 0xc);

struct TrackRangeFrame {
    float x, y;
    std::uint8_t fields[0x2c];
    float axis_x, axis_y;
    std::uint8_t fields_3c[0x14];
    std::int32_t kind;
    std::uint32_t coordinate_token;
};
static_assert(offsetof(TrackRangeFrame, axis_x) == 0x34);
static_assert(offsetof(TrackRangeFrame, axis_y) == 0x38);
static_assert(offsetof(TrackRangeFrame, kind) == 0x50);
static_assert(offsetof(TrackRangeFrame, coordinate_token) == 0x54);
static_assert(sizeof(TrackRangeFrame) == 0x58);
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

struct TrackRangeSegment;
struct TrackRangeSegmentMethods {
    const TrackRangePoint* (__thiscall* point)(TrackRangeSegment*, std::int32_t);
    long double (__thiscall* distance)(TrackRangeSegment*, std::int32_t);
};

struct TrackRangeSegment {
    const TrackRangeSegmentMethods* methods;
    volatile std::int32_t count;
    std::uint8_t fields[0x38c];
};
static_assert(sizeof(TrackRangeSegment) == 0x394);
static_assert(offsetof(TrackRangeSegment, count) == 4);
static_assert(offsetof(TrackRangeSegmentMethods, distance) == 4);

struct TrackRangeDirectory {
    std::int32_t segment_count;
    std::int32_t entry_count;
    volatile std::int32_t special_segment;
    TrackRangeSegment segments[2];
};
static_assert(offsetof(TrackRangeDirectory, segments) == 0xc);
static_assert(sizeof(TrackRangeDirectory) == 0x734);

void __cdecl calculate_track_range_frame_005f5470(
    TrackRangeFrame*, std::uint32_t, std::uint32_t, std::uint32_t);
extern StartupSession* volatile session_interface_00bdfe9c;
extern StartupModel* volatile model_interface_00bdfe98;
extern std::uint8_t track_range_directory_00bdae08[];
extern std::uint8_t rule_model_records_00acbaa0[];
extern void* active_model_head_00acba94;
extern volatile std::int32_t active_model_count_00acba98;
extern void* selected_model_0075fba8;
extern std::uint8_t race_configuration_00beada8[];

std::int32_t __cdecl crt_random_006c5708();
std::uint8_t __thiscall test_track_range_00536170(TrackRangeDirectory*, const void*, std::int32_t, void*);

void __thiscall refresh_startup_flags_0041c180(StartupFlagFields*);
double __thiscall sum_flag_rules_0041c390(StartupFlagFields*, std::uint32_t, std::uint8_t*);

namespace {

constexpr std::uint32_t flag_kind(std::uint32_t word) { return word & 0xf; }
constexpr std::uint32_t flag_amount(std::uint32_t word) { return (word >> 4) & 0xfff; }
constexpr std::uint32_t model_stride = 0x2214;

template<class T>
T read_field(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, sizeof value);
    return value;
}

constexpr std::int32_t special_range_index = INT32_MAX;

TrackRangeSegment* track_range_segment(TrackRangeDirectory* directory, std::int32_t segment) {
    const auto base = reinterpret_cast<std::uintptr_t>(directory->segments);
    return reinterpret_cast<TrackRangeSegment*>(base + sizeof(TrackRangeSegment) * static_cast<std::uint32_t>(segment));
}

// Server 00535C90..00535CEB; counts are read again when subtracting a segment.
__declspec(noinline) std::int32_t __thiscall select_track_range_segment_00535c90(
    TrackRangeDirectory* directory, std::int32_t index, std::int32_t* remainder) {
    if (index == special_range_index) return directory->special_segment;
    *remainder = index;
    std::int32_t segment = 0;
    auto* current = track_range_segment(directory, segment);
    if (current->count <= index) {
        do {
            *remainder = static_cast<std::int32_t>(static_cast<std::uint32_t>(*remainder) - current->count);
            current = track_range_segment(directory, ++segment);
        } while (current->count <= *remainder);
    }
    return segment;
}

// Server 00535DE0..00535E03 and 00535B20..00535B27.
const TrackRangePoint* __thiscall special_track_range_point_00535de0(
    TrackRangeDirectory* directory, std::int32_t segment) {
    if (segment < 0) segment = directory->special_segment;
    const auto address = reinterpret_cast<std::uintptr_t>(track_range_segment(directory, segment));
    return reinterpret_cast<const TrackRangePoint*>(address + 0x364u);
}

// Server 00535D20..00535D65 returns the selected distance in ST0.
__declspec(noinline) long double __thiscall track_range_distance_00535d20(
    TrackRangeDirectory* directory, std::int32_t index) {
    if (index == special_range_index) return 10.0L;
    std::int32_t remainder;
    auto* segment = track_range_segment(directory, select_track_range_segment_00535c90(directory, index, &remainder));
    return segment->methods->distance(segment, remainder);
}

std::uint16_t range_compare(long double left, float right) {
    std::uint16_t status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return status;
}

// Server 005363D0..0053646D: the status reports only the longitudinal test.
__declspec(noinline) std::uint8_t __thiscall test_track_range_rectangle_005363d0(
    TrackRangeDirectory*, const void* point, const TrackRangeFrame* origin,
    float cosine, float sine, float upper, float lower, float width, std::uint8_t* status) {
    const volatile float dx = static_cast<float>(static_cast<long double>(read_field<float>(point, 0)) - origin->x);
    const volatile float dy = static_cast<float>(static_cast<long double>(read_field<float>(point, 4)) - origin->y);
    const long double along = static_cast<long double>(dx) * cosine + static_cast<long double>(dy) * sine;
    const bool longitudinal = (range_compare(along, upper) & 0x0500u) == 0x0100u &&
                              (range_compare(along, lower) & 0x4100u) == 0;
    if (status) *static_cast<volatile std::uint8_t*>(status) = longitudinal;
    if (!longitudinal) return 0;
    const long double across = static_cast<long double>(dy) * cosine - static_cast<long double>(dx) * sine;
    return (range_compare(across, width) & 0x0500u) == 0x0100u &&
           (range_compare(across, -width) & 0x4100u) == 0;
}

const std::uint8_t* rule_model(std::uint32_t lane) {
    return rule_model_records_00acbaa0 + model_stride * lane;
}

std::int32_t model_range_index(const StartupModel* model, std::uint32_t lane) {
    return read_field<std::int32_t>(model, 0x28e76 + 4 * lane);
}

// 0053A170 uses the published model, then 00536470 checks the point before the track range.
bool model_range_is_valid(const StartupModel* model, std::uint32_t lane) {
    if (!read_field<std::uint32_t>(rule_model(lane), 4) || model_range_index(model, lane) <= -1) return false;
    const auto* point = read_field<const void*>(rule_model(lane), 0x5ae);
    const auto index = model_range_index(model, lane);
    const long double x = read_field<float>(point, 0x0c);
    const long double y = read_field<float>(point, 0x10);
    const long double z = read_field<float>(point, 0x14);
    return x * x + y * y + z * z < 6.0f &&
        test_track_range_00536170(reinterpret_cast<TrackRangeDirectory*>(track_range_directory_00bdae08),
                                  point, index, nullptr) != 0;
}

// 00534C70 and 0053A240: return a credit only after both checks pass.
bool model_range_credit(std::uint32_t lane, double& credit) {
    if (!model_range_is_valid(model_interface_00bdfe98, lane)) return false;
    auto* model = model_interface_00bdfe98;
    credit = read_field<double>(model, 0x290f6 + 8 * lane);
    return read_field<std::uint8_t>(model, 0x290c6 + lane) != 0;
}

std::int32_t track_range_count() {
    return *reinterpret_cast<const volatile std::int32_t*>(track_range_directory_00bdae08);
}

// 00536020: mode zero selects the interval; mode one selects either side.
bool range_contains(std::int32_t index, float coordinate) {
    const auto* ranges = track_range_directory_00bdae08;
    const std::size_t offset = 0x394u * index;
    const auto mode = read_field<std::uint8_t>(ranges, offset + 0x16);
    if (mode == 0) return coordinate > read_field<float>(ranges, offset + 0x17) &&
                          coordinate <= read_field<float>(ranges, offset + 0x1b);
    if (mode == 1) return coordinate > read_field<float>(ranges, offset + 0x17) ||
                          coordinate <= read_field<float>(ranges, offset + 0x1b);
    return false;
}

double timer_deadline(const StartupFlagTimer& timer) {
    return read_field<double>(&timer, 4);
}

bool timer_unset(const StartupFlagTimer& timer) {
    return read_field<std::uint64_t>(&timer, 4) == 0xbff0000000000000ull;
}

void set_timer_deadline(StartupFlagTimer& timer, double deadline) {
    std::memcpy(timer.time_words, &deadline, sizeof deadline);
}

long double timer_now(StartupFlagTimer& timer) {
    return timer.methods[0](&timer);
}

volatile std::uint8_t& lane_bank(StartupFlagFields* self, unsigned bank, std::uint32_t lane) {
    return reinterpret_cast<volatile std::uint8_t*>(self->states[bank])[lane];
}

std::uint32_t rule_word(const void* rule, std::uint32_t lane) {
    std::uint32_t word;
    std::memcpy(&word, static_cast<const std::uint8_t*>(rule) + 4 + 4 * lane, sizeof word);
    return word;
}

std::uint8_t rule_byte(const void* rule, std::size_t offset) {
    return static_cast<const std::uint8_t*>(rule)[offset];
}

template<class Result, class... Args>
Result call_rule(const void* rule, unsigned slot, Args... args) {
    const std::uint8_t* methods;
    std::memcpy(&methods, rule, sizeof methods);
    Result (__thiscall* call)(void*, Args...);
    std::memcpy(&call, methods + slot * sizeof call, sizeof call);
    return call(const_cast<void*>(rule), args...);
}

// 005349E0: advance the signed cursor and skip rules with their +0xc4 byte clear.
bool next_active_rule(const StartupFlagFields* self, std::int32_t& index) {
    while (++index < static_cast<std::int32_t>(self->count))
        if (rule_byte(self->table[index], 0xc4)) break;
    return index < static_cast<std::int32_t>(self->count);
}

// 0041C160 -> 005344E0. Notify active rules before clearing any of the five banks.
void __thiscall reset_startup_flags_0041c160(StartupFlagFields* self) {
    for (std::int32_t index = -1; next_active_rule(self, index);)
        call_rule<void>(self->table[index], 6);
    for (auto& word : self->states[0]) word = 0;
    std::memset(self->lane_marks, 0, sizeof self->lane_marks);
    for (unsigned bank = 1; bank != 4; ++bank)
        for (auto& word : self->states[bank]) word = 0;
    self->refresh_flag = 0;
}

void __thiscall notify_active_rules_00534560(StartupFlagFields* self) {
    for (std::int32_t index = -1; next_active_rule(self, index);)
        call_rule<void>(self->table[index], 7);
}

// 00534CF0 commits both stores; the second saturates only the signed positive overflow.
void set_flag_word(volatile std::uint32_t* word, std::uint32_t kind, std::uint32_t amount) {
    const auto with_kind = (*word & ~0xfu) | flag_kind(kind);
    *word = with_kind;
    *word = static_cast<std::int32_t>(amount) > 0xfff
        ? with_kind | 0xfff0u : (with_kind & 0xffff000fu) | ((amount & 0xfffu) << 4);
}

void __thiscall update_flag_word_0041c860(
    StartupFlagFields*, std::uint32_t* word, std::uint32_t kind, std::uint32_t amount) {
    const auto current = *word;
    const auto previous_kind = flag_kind(current);
    const auto previous_amount = flag_amount(current);
    if (previous_kind != kind) {
        if (previous_kind == 7) {
            set_flag_word(word, kind, previous_amount + amount + 15);
            return;
        }
        if (previous_kind == 0 || kind != 7) {
            // 00534D30 -> 00534CB0: only a lexicographically larger encoded (kind, amount) wins.
            if (flag_kind(kind) > previous_kind ||
                (flag_kind(kind) == previous_kind && (amount & 0xfff) > previous_amount))
                set_flag_word(word, kind, amount);
            return;
        }
    } else if (kind == 7) {
        set_flag_word(word, 3, 1);
        return;
    }
    auto total = previous_amount + (previous_amount ? 15u : 0u) + amount;
    if (static_cast<std::int32_t>(total) > 0xfff) total = 0xfff;
    *word = (current & 0xffff000fu) | ((total & 0xfff) << 4);
}

double __thiscall sum_flag_words_0041c200(
    StartupFlagFields*, const std::uint32_t* words, std::int32_t count, std::uint8_t* status) {
    double amount = 0;
    double surcharge = 0;
    std::int32_t priced = 0;
    bool has_one = false;
    *status = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto word = words[i];
        if (word & 0x10000) continue;
        const auto kind = flag_kind(word);
        if ((kind >= 3 && kind <= 5) || kind == 7) {
            if (kind != 3) *status = 1;
            amount += flag_amount(word);
            ++priced;
        } else if (kind == 6) {
            surcharge = 18;
        } else if (kind == 1) {
            has_one = true;
        }
    }
    if (priced == 0 || has_one) *status = 1;
    return amount + surcharge + 15.0 * (priced > 0 ? priced - 1 : 0);
}

double __thiscall sum_selected_flag_words_0041c2f0(
    StartupFlagFields*, const std::uint32_t* words, std::int32_t count) {
    double amount = 0;
    double surcharge = 0;
    std::int32_t priced = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto word = words[i];
        if (word & 0x30000) continue;
        const auto kind = flag_kind(word);
        if (kind >= 3 && kind <= 5) {
            amount += flag_amount(word);
            ++priced;
        } else if (kind == 6) {
            surcharge = 18;
        }
    }
    return amount + surcharge + 15.0 * (priced > 0 ? priced - 1 : 0);
}

std::uint8_t __thiscall test_flag_words_0041c7f0(
    StartupFlagFields*, const std::uint32_t* words, std::int32_t count, std::uint8_t* status) {
    bool matched = false;
    bool has_one = false;
    *status = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto kind = flag_kind(words[i]);
        if (kind >= 3 && kind <= 6) {
            if (kind != 3) *status = 1;
            matched = true;
        } else if (kind == 1) {
            has_one = true;
        }
    }
    if (!matched || has_one) *status = 1;
    return matched;
}

std::uint8_t __thiscall has_kind_seven_0041c5e0(StartupFlagFields* self, std::uint32_t lane) {
    const auto count = static_cast<std::int32_t>(self->count);
    if (count <= 0) return 0;
    const auto table = self->table;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto rule = table[i];
        if (rule_byte(rule, 0xc4) && !call_rule<std::uint8_t>(rule, 0, lane) &&
            flag_kind(rule_word(rule, lane)) == 7) return 1;
    }
    return 0;
}

std::uint8_t __thiscall has_kind_seven_word_0041c640(
    StartupFlagFields*, const std::uint32_t* words, std::int32_t count) {
    for (std::int32_t i = 0; i < count; ++i)
        if (!(words[i] & 0x10000) && flag_kind(words[i]) == 7) return 1;
    return 0;
}

void __thiscall apply_kinds_three_to_seven_0041c670(
    StartupFlagFields* self, std::uint32_t lane, std::uint32_t conditional) {
    self->methods->apply_kind_seven(self, lane, conditional);
    const auto count = static_cast<std::int32_t>(self->count);
    if (count <= 0) return;
    const auto table = self->table;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto rule = table[i];
        if (!rule_byte(rule, 0xc4)) continue;
        const auto kind = flag_kind(rule_word(rule, lane));
        if (kind >= 3 && kind <= 6 &&
            (!static_cast<std::uint8_t>(conditional) || !call_rule<std::uint8_t>(rule, 12, lane)))
            call_rule<void>(rule, 14, lane);
    }
}

void __thiscall apply_kind_seven_0041c6f0(
    StartupFlagFields* self, std::uint32_t lane, std::uint32_t conditional) {
    const auto count = static_cast<std::int32_t>(self->count);
    if (count <= 0) return;
    const auto table = self->table;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto rule = table[i];
        if (rule_byte(rule, 0xc4) && flag_kind(rule_word(rule, lane)) == 7 &&
            call_rule<std::uint8_t>(rule, 15, lane) &&
            (!static_cast<std::uint8_t>(conditional) || !call_rule<std::uint8_t>(rule, 12, lane)))
            call_rule<void>(rule, 14, lane);
    }
}

std::uint32_t __thiscall test_lane_override_0041c760(StartupFlagFields*, std::uint32_t lane) {
    if (model_reset_interface_00bdaa48->override_enabled) return 1;
    std::uint32_t state;
    std::memcpy(&state, startup_flag_rule_0086f170 + 0xf7 + 4 * lane, sizeof state);
    return state == 7;
}

// 0041F230 and 0041F260 are receiver-only byte operations except for the live override.
std::uint32_t __thiscall test_rule_pair_0041c790(StartupFlagFields*, std::uint32_t lane) {
    if (model_reset_interface_00bdaa48->override_enabled || startup_flag_rule_0086cad8[0x6f7 + lane])
        return 1;
    return model_reset_interface_00bdaa48->override_enabled || startup_flag_rule_0086ea38[0x6f7 + lane];
}

void __thiscall clear_rule_pair_0041c7d0(StartupFlagFields*, std::uint32_t lane) {
    startup_flag_rule_0086cad8[0x6f7 + lane] = 0;
    startup_flag_rule_0086ea38[0x6f7 + lane] = 0;
}

decltype(&read_flag_timer_0041b410) const startup_flag_timer_methods_006ebcf0[]{
    read_flag_timer_0041b410,
};

const StartupFlagMethods startup_flag_methods_006ec640{
    reset_startup_flags_0041c160, notify_active_rules_00534560, refresh_startup_flags_0041c180,
    update_flag_word_0041c860, sum_flag_words_0041c200, sum_selected_flag_words_0041c2f0,
    test_flag_words_0041c7f0, sum_flag_rules_0041c390, has_kind_seven_0041c5e0,
    has_kind_seven_word_0041c640, apply_kinds_three_to_seven_0041c670, apply_kind_seven_0041c6f0,
    test_lane_override_0041c760, test_rule_pair_0041c790, clear_rule_pair_0041c7d0,
};

} // namespace

// Server 004F5A50 writes the advanced cursor even at the 48-record end.
__declspec(noinline) bool __cdecl next_model_record_004f5a50(void** cursor) {
    auto* const slot = static_cast<void* volatile*>(cursor);
    const auto current = reinterpret_cast<std::uintptr_t>(*slot);
    if (!current) {
        *slot = rule_model_records_00acbaa0;
        return true;
    }
    const auto next = current + model_stride;
    *slot = reinterpret_cast<void*>(next);
    if (next < reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) + 48u * model_stride) return true;
    *slot = nullptr;
    return false;
}

bool __cdecl next_enabled_model_004f5a80(void** cursor) {
    auto* const slot = static_cast<void* volatile*>(cursor);
    for (;;) {
        next_model_record_004f5a50(cursor);
        const auto* record = static_cast<const volatile std::uint8_t*>(*slot);
        if (!record || record[0x59a]) break;
    }
    return *slot != nullptr;
}

// Server 0052F280 keeps the last eligible model in the sampled prefix.
void* __cdecl choose_mechanical_model_0052f280() {
    const auto count = active_model_count_00acba98;
    if (!count) return nullptr;

    auto remaining = crt_random_006c5708() % count + 1;
    auto* const head = static_cast<void* volatile&>(active_model_head_00acba94);
    auto* const selected = static_cast<void* volatile&>(selected_model_0075fba8);
    auto* model = head;
    void* result = nullptr;
    do {
        const auto* bytes = static_cast<const volatile std::uint8_t*>(model);
        if (bytes[0x59b] && model != selected) result = model;
        // The link names the next model's link slot, not its base.
        const auto link = *reinterpret_cast<const volatile std::uintptr_t*>(bytes + 4);
        model = link ? reinterpret_cast<void*>(link - 4u) : nullptr;
    } while (--remaining > 0 && (result || model == head));
    return result;
}

// Server 00535D90..00535DD7.
__declspec(noinline) const TrackRangePoint* __thiscall resolve_track_range_point_00535d90(
    TrackRangeDirectory* directory, std::int32_t index) {
    if (index == special_range_index) return special_track_range_point_00535de0(directory, directory->special_segment);
    std::int32_t remainder;
    auto* segment = track_range_segment(directory, select_track_range_segment_00535c90(directory, index, &remainder));
    return segment->methods->point(segment, remainder);
}

const TrackRangePoint* __fastcall resolve_stage_range_point_00535d90(
    TrackRangeDirectory* directory, void*, std::int32_t index) {
    return resolve_track_range_point_00535d90(directory, index);
}

// Server 00536270..005363C6.
__declspec(noinline) std::uint8_t __thiscall test_track_range_point_00536270(
    TrackRangeDirectory* directory, const void* point, const TrackRangePoint* entry,
    std::int32_t index, std::uint8_t* status) {
    if (!point || (index >= 0 && read_field<std::int32_t>(point, offsetof(TrackRangeFrame, kind)) != 4)) return 0;
    TrackRangeFrame frame;
    std::memcpy(&frame, point, sizeof frame);
    calculate_track_range_frame_005f5470(&frame, entry->distance_word, entry->offset_word, 0);
    const long double angle = core::binding_atan(frame.axis_y, frame.axis_x) + entry->angle;
    volatile float cosine, sine;
    if (index < 0) {
        sine = static_cast<float>(core::binding_sin(angle));
        cosine = static_cast<float>(core::binding_cos(angle));
        return test_track_range_rectangle_005363d0(directory, point, &frame, cosine, sine, 3.5f, -3.5f, 3.0f, status);
    }
    cosine = static_cast<float>(core::binding_cos(angle));
    sine = static_cast<float>(core::binding_sin(angle));
    const long double distance = track_range_distance_00535d20(directory, index);
    const long double limit = 3.5L - (distance - 5.0L);
    volatile float lower = static_cast<float>(limit);
    if ((range_compare(limit, -3.5f) & 0x4100u) == 0) lower = -3.5f;
    return test_track_range_rectangle_005363d0(directory, point, &frame, cosine, sine, 3.5f, lower, 20.0f, status);
}

// Server 00536170..00536194: resolve the entry before the point gate.
__declspec(noinline) std::uint8_t __thiscall test_track_range_00536170(
    TrackRangeDirectory* directory, const void* point, std::int32_t index, void* status) {
    const auto* entry = resolve_track_range_point_00535d90(directory, index);
    return test_track_range_point_00536270(directory, point, entry, index, static_cast<std::uint8_t*>(status));
}

// 005385F0, 0053D0E0 and 0053D100 read from the published Server race interface.
StartupTrackRules* __cdecl race_interface_005385f0() {
    return track_rules_interface_00bdfea4;
}

std::uint16_t* __thiscall read_race_flags_0053d0e0(const StartupTrackRules* race, std::uint16_t* output) {
    std::memcpy(output, reinterpret_cast<const std::uint8_t*>(race) + 0xc9, sizeof(*output));
    return output;
}

std::uint8_t* __thiscall read_lane_race_flags_0053d100(const StartupTrackRules* race, std::uint8_t* output,
                                                    std::uint32_t lane) {
    *output = reinterpret_cast<const std::uint8_t*>(race)[0xcb + lane];
    return output;
}

// Server 005385C0 and 00544700.
StartupModel* __cdecl model_interface_005385c0() {
    return model_interface_00bdfe98;
}

std::uint8_t* __cdecl race_configuration_00544700() {
    return race_configuration_00beada8;
}

struct StartupLapRecords;

namespace {

// The wear values at 00749FE0, 0074A238, 0074A1C0 and 0074A1D8 are +0x10 in these rows.
enum WearCoefficient : unsigned { base_wear = 53, arcade_wear = 78, left_wear = 73, right_wear = 74 };

float wear_coefficient(WearCoefficient row) {
    return static_cast<const volatile nr::physics::CoefficientRecord&>(coefficient_records_00749ad8[row]).value;
}

template<class T>
struct [[gnu::packed, gnu::may_alias]] WearField { T value; };

template<class T>
const volatile WearField<T>& wear_field(const void* object, unsigned offset) {
    return *reinterpret_cast<const volatile WearField<T>*>(static_cast<const std::uint8_t*>(object) + offset);
}

template<class T>
void write_wear_field(void* object, unsigned offset, T value) {
    reinterpret_cast<volatile WearField<T>*>(static_cast<std::uint8_t*>(object) + offset)->value = value;
}

template<class Result, unsigned Slot, class Receiver>
Result call_wear_slot(Receiver* receiver) {
    using Method = Result (__thiscall*)(Receiver*);
    const auto* table = wear_field<const std::uintptr_t*>(receiver, 0).value;
    return reinterpret_cast<Method>(table[Slot / 4])(receiver);
}

bool wear_greater(long double value, float threshold) {
    return (range_compare(value, threshold) & 0x4100u) == 0;
}

long double tire_slip(const void* car) {
    constexpr float speed_threshold = 0x1.fc3b5p-4f; // 006E961C
    if (!wear_greater(wear_field<float>(car, 0x1862).value, speed_threshold) ||
        !wear_greater(wear_field<float>(car, 0x1972).value, 0.0f)) return 0.0L;
    const long double left = wear_field<float>(car, 0x1992).value;
    const long double right = wear_field<float>(car, 0x199e).value;
    const long double speed = wear_field<float>(car, 0x1972).value;
    return (right * right + left * left) / (speed * speed);
}

void spill_wear_pair(long double wear, volatile float& front, volatile float& rear) {
    const float rounded = static_cast<float>(wear);
    rear = rounded;
    front = rounded;
}

} // namespace

struct MechanicalFaultModel;
bool __cdecl recording_playing_00501f70();
void __thiscall write_mechanical_fault_0052e4a0(
    MechanicalFaultModel*, std::int32_t component, std::int32_t severity, std::int32_t side, float amount);
std::uint8_t* __cdecl snapshot_model_damage_00567140(std::int32_t);
std::uint8_t* __cdecl get_model_damage_00567120(std::int32_t);
std::uint32_t __cdecl restore_model_damage_00567170(std::int32_t);
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);

// The export is declared double, but native callers consume its live ST0.
long double __cdecl mechanical_random_uniform(std::uint32_t)
    __asm__("?server_random_uniform_005f51c0@core@nr2003@@YANI@Z");

namespace {

bool mechanical_roll_at_most(long double roll, long double limit) {
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(roll), "u"(limit) : "st", "st(1)");
    const auto condition = status & 0x4100u;
    return condition == 0x0100u || condition == 0x4000u;
}

float mechanical_coefficient(unsigned row) {
    return static_cast<const volatile nr::physics::CoefficientRecord&>(coefficient_records_00749ad8[row]).value;
}

struct MechanicalFault {
    std::int32_t component, severity;
};
// Server table 0074ACC8..0074AD2F.
constexpr MechanicalFault mechanical_faults[]{
    {1, 2}, {2, 2}, {3, 2}, {4, 2}, {5, 2},
    {1, 4}, {2, 4}, {3, 4}, {4, 4}, {5, 4},
    {3, 8}, {6, 8}, {7, 8},
};

} // namespace

// Server 0052ECC0; 004F71A0 reads the baseline or returns zero outside 0..12.
__declspec(noinline) long double __thiscall mechanical_fault_weight_0052ecc0(
    MechanicalFaultModel* model, std::int32_t kind) {
    const auto row = static_cast<std::uint32_t>(kind) - 40u;
    const long double baseline = row < 13u ? wear_field<float>(model, 0x17a2 + 4u * row).value : 0.0L;
    const volatile float rounded_baseline = static_cast<float>(baseline);
    switch (row) {
    case 0: case 5: {
        const volatile float product = static_cast<float>(
            static_cast<long double>(wear_field<float>(model, 0x188e).value) *
            wear_field<float>(model, 0x1876).value * 2000.0L);
        const float rounded_product = product;
        const float magnitude =
            __builtin_bit_cast(float, __builtin_bit_cast(std::uint32_t, rounded_product) & 0x7fffffffu);
        return (static_cast<long double>(magnitude) + 1.0L) * rounded_baseline;
    }
    case 3: case 8:
        return (static_cast<long double>(wear_field<float>(model, 0x18fe).value) + 0.5L) * baseline;
    case 4: case 9:
        if (wear_greater(wear_field<float>(model, 0x1876).value, 0.0f)) return baseline * 0.05f;
        if (wear_greater(wear_field<float>(model, 0x1972).value, 0.0f)) {
            const long double fraction = static_cast<long double>(wear_field<float>(model, 0x1876).value) /
                wear_field<float>(model, 0x1972).value;
            return (-fraction + 1.0L) * baseline;
        }
        return 1.0L * baseline;
    default:
        return baseline;
    }
}

// Server 0052E3B0 dispatches the computed amount and side to the fault writer.
__declspec(noinline) void __thiscall apply_mechanical_fault_0052e3b0(
    MechanicalFaultModel* model, std::int32_t component, std::int32_t severity,
    std::int32_t side, std::uint8_t override_amount, float supplied_amount) {
    volatile float amount = 0.0f;
    if (severity == 2) amount = static_cast<float>(mechanical_random_uniform(0) * 0.4f + 0.1f);
    if (severity == 4) amount = static_cast<float>((mechanical_random_uniform(0) + 1.0L) * 0.5L);
    switch (component) {
    case 1: case 2:
        if (side == -1) side = crt_random_006c5708() % 4;
        break;
    case 3: case 6: case 7:
        if (severity == 8) amount = static_cast<float>(mechanical_random_uniform(0) * 0.4f + 0.1f);
        break;
    case 4: case 5:
        break;
    default:
        recording_playing_00501f70();
        break;
    }
    if (override_amount) amount = supplied_amount;
    write_mechanical_fault_0052e4a0(model, component, severity, side, amount);
}

// Server CRT slot 0870, 0052EE40..0052EF33.
void __cdecl choose_mechanical_problem_0052ee40(void* timer) {
    const float interval = mechanical_coefficient(38);
    const long double timer_roll = mechanical_random_uniform(0) * interval;
    const auto ticks = core::binding_truncate_integer(timer_roll + static_cast<long double>(interval) * 0.5L);
    write_wear_field(timer, 0, static_cast<std::uint32_t>(ticks));

    const long double chance_roll = mechanical_random_uniform(0) * 10000.0L;
    const auto frames = wear_field<std::int32_t>(server_zero_state_00760000, 0x00bd9a94 - 0x00760000).value;
    if (!mechanical_roll_at_most(chance_roll, static_cast<long double>(frames) * mechanical_coefficient(39))) return;

    const volatile float fault_roll = static_cast<float>(mechanical_random_uniform(0) * 100.0L);
    long double cumulative = 0.0L;
    for (unsigned i = 0; i < sizeof(mechanical_faults) / sizeof(mechanical_faults[0]); ++i) {
        cumulative += mechanical_coefficient(40u + i);
        if (!mechanical_roll_at_most(fault_roll, cumulative)) continue;
        auto* model = static_cast<MechanicalFaultModel*>(choose_mechanical_model_0052f280());
        if (!model) return;
        const volatile float model_roll = static_cast<float>(mechanical_random_uniform(0));
        const auto weight = mechanical_fault_weight_0052ecc0(model, 40 + static_cast<std::int32_t>(i));
        if ((range_compare(weight, model_roll) & 0x0100u) == 0) {
            const auto fault = mechanical_faults[i];
            apply_mechanical_fault_0052e3b0(model, fault.component, fault.severity, -1, 0, 0.0f);
        }
        return;
    }
}

namespace {
float accumulated_fault(const void* damage, unsigned offset, float amount) {
    const auto total = static_cast<long double>(wear_field<float>(damage, offset).value) + amount;
    return wear_greater(total, 1.0f) ? 1.0f : static_cast<float>(total);
}

std::uint32_t fault_level(float amount, long double scale = 3.0L) {
    return static_cast<std::uint32_t>(core::binding_truncate_integer(amount * scale));
}

template<unsigned Bits, unsigned Shift, unsigned Field, bool AmountFirst, class Word = std::uint16_t>
void set_packed_fault(void* damage, float amount) {
    Word original;
    if constexpr (!AmountFirst) original = wear_field<Word>(damage, Bits).value;
    const auto level = fault_level(amount);
    if constexpr (AmountFirst) {
        original = wear_field<Word>(damage, Bits).value;
        write_wear_field(damage, Field, __builtin_bit_cast(std::uint32_t, amount));
    }
    constexpr auto mask = 3u << Shift;
    write_wear_field(damage, Bits, static_cast<Word>((original & ~mask) | ((level << Shift) & mask)));
    if constexpr (!AmountFirst) write_wear_field(damage, Field, __builtin_bit_cast(std::uint32_t, amount));
}

// Server 0054B500 updates the wheel flags before the stored float.
void set_brake_fault(void* damage, unsigned wheel, float amount) {
    const unsigned shift = wheel * 2u;
    const auto original = wear_field<std::uint32_t>(damage, 4).value;
    const auto set = ((fault_level(amount) << shift) & 0xffu) << 7;
    write_wear_field(damage, 4, (original & ~(3u << (shift + 7))) | set);
    write_wear_field(damage, 0x3c + 4u * wheel, amount);
}

// Server 0054B4C0 and 0054B480.
void set_wheel_fault(void* damage, bool suspension, unsigned shift, std::uint32_t level) {
    const unsigned bank = suspension ? 0 : 2;
    const unsigned start = suspension ? 6 : 0;
    const unsigned mask = suspension ? 0xffu : 0xfffu;
    const auto original = wear_field<std::uint16_t>(damage, bank).value;
    const auto clear = ((3u << shift) & mask) << start;
    const auto set = ((level << shift) & mask) << start;
    write_wear_field(damage, bank, static_cast<std::uint16_t>((original & ~clear) | set));
}

// Server 0054B1D0. The first seven rows of 006F46B8 accept the second level.
void set_damage_channel(void* damage, unsigned channel, float value) {
    const auto mask = channel == 10 ? 3u : 7u;
    const auto shift = 3u * channel;
    const auto cleared = wear_field<std::uint32_t>(damage, 8).value & ~(mask << shift);
    write_wear_field(damage, 8, cleared);
    const bool extended = channel < 7;
    const auto level = extended ? (value == 2.0f ? mask : fault_level(value, mask - 1))
                                : (wear_greater(value, 1.0f) ? mask : fault_level(value, mask));
    const float stored = wear_greater(value, 1.0f) ? (extended ? 2.0f : 1.0f) : value < 0.0f ? 0.0f : value;
    write_wear_field(damage, 8, cleared | (level << shift));
    write_wear_field(damage, 0x10 + 4u * channel, stored);
}
}

// Server 0054B0B0 and 005496F0 publish a sharp engine failure.
void __fastcall set_engine_damage_0054b0b0(void* damage, void*, float amount) {
    const auto original = wear_field<std::uint32_t>(damage, 0x0c).value;
    const auto level = fault_level(amount, 63.0L);
    const auto previous = wear_field<float>(damage, 0x58).value;
    write_wear_field(damage, 0x0c, (original & ~0x3fu) | (level & 0x3fu));
    write_wear_field(damage, 0x58, __builtin_bit_cast(std::uint32_t, amount));
    if (wear_greater(amount, 0.99f) && wear_greater(static_cast<long double>(amount) - previous, 0.4f)) {
        const auto index = wear_field<std::uint32_t>(damage, 4).value & 0x7fu;
        constexpr auto count_offset = 0x00bf2a5c - 0x00760000;
        const auto slot = wear_field<std::uint32_t>(server_zero_state_00760000, count_offset).value;
        if (static_cast<std::int32_t>(slot) < 4) {
            write_wear_field(server_zero_state_00760000, 0x00bee780 - 0x00760000 + slot * 4u, index);
            write_wear_field(server_zero_state_00760000, count_offset, slot + 1u);
        }
    }
}

// Record writes selected by the Server 00520600 switch.
void store_auxiliary_damage_channel(void* damage, unsigned index, float value) {
    constexpr unsigned channels[]{2, 3, 4, 5, 6, 1, 0, 9, 8, 7, 10};
    if (index < 11) {
        set_damage_channel(damage, channels[index], value);
        return;
    }
    switch (index) {
    case 11: set_engine_damage_0054b0b0(damage, nullptr, value); break;
    case 12: set_packed_fault<0xc, 8, 0x60, false, std::uint32_t>(damage, value); break;
    case 13: set_packed_fault<0xc, 6, 0x5c, false, std::uint32_t>(damage, value); break;
    case 14: set_packed_fault<2, 14, 0x54, true>(damage, value); break;
    case 15: set_packed_fault<0, 14, 0x4c, true>(damage, value); break;
    case 16: set_packed_fault<2, 12, 0x50, false>(damage, value); break;
    case 17: case 18: {
        const auto flag = 1u << (index - 17 + 29);
        const auto cleared = wear_field<std::uint32_t>(damage, 0xc).value & ~flag;
        write_wear_field(damage, 0xc, cleared);
        if (wear_greater(value, 0.0f)) write_wear_field(damage, 0xc, cleared | flag);
        break;
    }
    default:
        if (index < 23) set_brake_fault(damage, index - 19, value);
        else if (index < 27) {
            const auto level = value < 0.0001f ? 0u : value <= 0.5f ? 1u : value < 1.0f ? 2u : 3u;
            set_wheel_fault(damage, true, (index - 23) * 2u, level);
        }
        break;
    }
}

namespace {

// Server 0052DBB0 and 005789D0 activate the bank row before storing the delay.
void activate_fault_bank(void* model) {
    auto* const bank = server_zero_state_00760000 + (0x00c73e90 - 0x00760000);
    const auto index = wear_field<std::uint32_t>(model, 0x5b2).value;
    auto* object = wear_field<std::uint8_t*>(bank, 0x9870u + index * 4u).value;
    if (object) {
        if (!wear_field<void*>(object, 0x54).value) {
            auto* const head = bank + 0x9930;
            if (auto* first = wear_field<std::uint8_t*>(head, 0).value)
                write_wear_field(first, 0x54, object + 0x50);
            auto* const first = wear_field<std::uint8_t*>(head, 0).value;
            write_wear_field(object, 0x54, head);
            write_wear_field(object, 0x50, first);
            write_wear_field(head, 0, object);
        }
        object = wear_field<std::uint8_t*>(bank, 0x9870u + index * 4u).value;
        write_wear_field(object, 0x5a, std::uint8_t{1});
    } else {
        (void)wear_field<std::uint32_t>(server_zero_state_00760000, 0x00c05996 - 0x00760000).value;
    }
    std::uint32_t delay;
    core::binding_store_rounded_integer(delay, 72.0L);
    write_wear_field(model, 0x1b12, delay);
}
}

// Server 0052E4A0 commits the damage copy before activating the bank and reporting.
void __thiscall write_mechanical_fault_0052e4a0(
    MechanicalFaultModel* model, std::int32_t component, std::int32_t severity, std::int32_t side, float amount) {
    char report[0x50];
    report[0] = '\0';
    const auto slot = wear_field<std::int32_t>(model, 0x5b2).value;
    auto* const damage = snapshot_model_damage_00567140(slot);
    const auto notice = [model](std::int32_t value) { write_wear_field(model, 0x1ca6, value); };
    const auto logging = [] { return wear_greater(mechanical_coefficient(142), 0.0f); };
    const auto car_number = [model] { return wear_field<std::int32_t>(model, 0x1222).value; };
    const auto log = [&](const char* pattern, float value) {
        if (logging()) format_006c4a91(report, pattern, car_number(), static_cast<double>(value));
    };
    switch (component) {
    case 1: case 2: {
        const unsigned shift = (static_cast<unsigned>(side) * 2u) & 31u;
        const unsigned bank = component == 1 ? 0 : 2;
        const unsigned start = component == 1 ? 6 : 0;
        const unsigned mask = component == 1 ? 0xffu : 0xfffu;
        const auto previous = (wear_field<std::uint16_t>(damage, bank).value >> start) & mask;
        auto level = static_cast<std::int32_t>(core::binding_truncate_integer(
            (((previous >> shift) & 3u) * static_cast<long double>(0.33f) + amount) * 3.0L));
        if (level > 3) level = 3;
        set_wheel_fault(damage, component == 1, shift, static_cast<std::uint32_t>(level));
        notice(component == 1 ? 22 : 24);
        if (logging())
            format_006c4a91(report, component == 1 ? "AIMECHFAIL %d: Suspension, wheel %d, damage %d"
                                                  : "AIMECHFAIL %d: Tire, wheel %d, damage %d",
                            car_number(), side, level);
        break;
    }
    case 3:
        if (severity == 8) {
            const auto value = accumulated_fault(damage, 0x54, amount);
            set_packed_fault<2, 14, 0x54, true>(damage, value);
            notice(14);
            log("AIMECHFAIL %d: Fuel leak, damage %.3f", value);
        } else {
            const auto value = accumulated_fault(damage, 0x5c, amount);
            set_packed_fault<0xc, 6, 0x5c, false, std::uint32_t>(damage, value);
            notice(15 + crt_random_006c5708() % 3);
            log("AIMECHFAIL %d: Fuel system, damage %.3f", value);
        }
        break;
    case 4: {
        const auto value = accumulated_fault(damage, 0x58, amount);
        set_engine_damage_0054b0b0(damage, nullptr, value);
        notice(4 + crt_random_006c5708() % 8);
        log("AIMECHFAIL %d: Engine, damage %.3f", value);
        break;
    }
    case 5:
        for (unsigned wheel = 0; wheel < 4; ++wheel) {
            set_brake_fault(damage, wheel, accumulated_fault(damage, 0x3c + 4u * wheel, amount));
        }
        notice(1);
        if (logging()) format_006c4a91(report, "AIMECHFAIL %d: Brakes", car_number());
        break;
    case 6:
        if (severity == 8) {
            const auto value = accumulated_fault(damage, 0x50, amount);
            set_packed_fault<2, 12, 0x50, false>(damage, value);
            notice(2);
            log("AIMECHFAIL %d: Coolant leak, damage %.3f", value);
        } else recording_playing_00501f70();
        break;
    case 7:
        if (severity == 8) {
            const auto value = accumulated_fault(damage, 0x4c, amount);
            set_packed_fault<0, 14, 0x4c, true>(damage, value);
            notice(18);
            log("AIMECHFAIL %d: Oil leak, damage %.3f", value);
        } else recording_playing_00501f70();
        break;
    default:
        recording_playing_00501f70();
        break;
    }

    const auto live = reinterpret_cast<std::uintptr_t>(get_model_damage_00567120(slot));
    apply_damage_conditions_0052dd80(model, nullptr, live, damage);
    restore_model_damage_00567170(slot);
    activate_fault_bank(model);
    if (logging() && report[0]) {
        auto* const queue = wear_field<::messageQueue*>(server_zero_state_00760000, 0x00beaeb6 - 0x00760000).value;
        if (queue) queue->write(1, report);
    }
}

// Server 00543ED0..00543EE9 and 005433D0..005433ED.
std::int32_t __thiscall lap_count_00543ed0(const StartupLapRecords* records, std::int32_t lane) {
    if (lane < 0) return -1;
    const auto* rows = wear_field<const std::uint8_t*>(records, 0x10).value;
    return wear_field<std::int32_t>(rows, static_cast<std::uint32_t>(lane) << 4).value;
}

std::uint32_t __thiscall lap_flag_005433d0(const StartupLapRecords* records, std::int32_t lane, std::int32_t lap) {
    const auto shift = wear_field<std::uint32_t>(records, 8).value & 31u;
    const auto* rows = wear_field<const std::uint8_t*>(records, 0xc).value;
    const auto index = (static_cast<std::uint32_t>(lane) << shift) + static_cast<std::uint32_t>(lap);
    return (wear_field<std::uint32_t>(rows, index * 4u).value >> 28) & 1u;
}

namespace {

// Native +0x30 leaves the stacked lane/lap arguments for the direct record readers.
void update_wear_lap_history(void* car) {
    const auto lane = wear_field<std::int32_t>(car, 0x5b2).value;
    auto* records = call_wear_slot<StartupLapRecords*, 0x30>(model_interface_005385c0());
    const auto lap = lap_count_00543ed0(records, lane);
    if (lap <= wear_field<std::int32_t>(car, 0x1ce2).value) return;
    write_wear_field(car, 0x1ce2, lap);
    const bool active = call_wear_slot<std::uint32_t, 0x38>(race_interface_005385f0()) == 0;
    const auto flag_lane = wear_field<std::int32_t>(car, 0x5b2).value;
    records = call_wear_slot<StartupLapRecords*, 0x30>(model_interface_005385c0());
    const bool valid = static_cast<std::uint8_t>(lap_flag_005433d0(records, flag_lane, lap)) == 0;
    if (wear_greater(wear_field<float>(car, 0x1cce).value, 0.0f) && active && valid) {
        const auto count = wear_field<std::uint32_t>(car, 0x1cde).value + 1u;
        write_wear_field(car, 0x1cde, count);
        if (wear_field<std::int32_t>(car, 0x1cde).value > 4)
            write_wear_field(car, 0x1cde, std::int32_t{4});
    }

    const long double sample_weight = 1.0L - static_cast<long double>(wear_field<std::int32_t>(car, 0x1cde).value) * 0.2f;
    const long double history_weight = 1.0L - sample_weight;
    for (unsigned offset = 0; offset != 16; offset += 4) {
        if (wear_greater(wear_field<float>(car, 0x1cbe + offset).value, 0.0f)) {
            const long double previous = wear_field<float>(car, 0x1cbe + offset).value;
            const float current = wear_field<float>(car, 0x1cae + offset).value;
            if ((range_compare(previous, current) & 0x0500u) == 0x0100u && active && valid) {
                const long double latest = wear_field<float>(car, 0x1cae + offset).value;
                const long double prior = wear_field<float>(car, 0x1cbe + offset).value;
                const long double sample = (latest - prior) * sample_weight;
                const long double history = history_weight * wear_field<float>(car, 0x1cce + offset).value;
                write_wear_field(car, 0x1cce + offset, static_cast<float>(sample + history));
            }
        }
        write_wear_field(car, 0x1cbe + offset, wear_field<std::uint32_t>(car, 0x1cae + offset).value);
    }
    const long double sample = wear_field<float>(car, 0x180a).value * sample_weight;
    const long double history = history_weight * wear_field<float>(car, 0x1ce6).value;
    write_wear_field(car, 0x1ce6, static_cast<float>(sample + history));
}

} // namespace

// Server 0052EF40..0052F271: keep x87 intermediates between the float spills.
void __cdecl update_mechanical_problems_0052ef40(void*) {
    void* cursor = nullptr;
    while (next_enabled_model_004f5a80(&cursor)) {
        auto* const car = cursor;
        if (!wear_field<std::uint8_t>(car, 0x59b).value) continue;
        const long double now = race_clock_00509530();
        volatile float elapsed = static_cast<float>(now - wear_field<float>(car, 0x1caa).value);
        write_wear_field(car, 0x1caa, static_cast<float>(now));
        const volatile float slip = static_cast<float>(tire_slip(car));

        long double rate = track_tire_wear_value_0050fb90();
        rate *= wear_field<float>(car, 0x1872).value;
        rate *= wear_coefficient(base_wear);
        rate *= slip;
        rate *= elapsed;
        elapsed = static_cast<float>(rate);
        if (race_mode_005094c0() != 5) {
            const auto setting = wear_field<std::uint32_t>(race_configuration_00544700(), 0x50).value;
            elapsed = static_cast<float>(static_cast<long double>((setting & 3u) + 1u) * elapsed);
        }

        long double wear;
        if (wear_field<std::uint32_t>(race_configuration_00544700(), 0x4c).value & 0x02000000u)
            wear = static_cast<long double>(wear_coefficient(arcade_wear)) * elapsed;
        else
            wear = elapsed;

        volatile float increments[4];
        spill_wear_pair(wear_coefficient(left_wear) * wear, increments[0], increments[2]);
        spill_wear_pair(wear * wear_coefficient(right_wear), increments[1], increments[3]);
        for (unsigned wheel = 0; wheel != 4; ++wheel) {
            const auto offset = wheel * 4;
            if (wear_field<std::uint32_t>(car, 0x1cea + offset).value > 1) continue;
            const long double total = static_cast<long double>(increments[wheel]) + wear_field<float>(car, 0x1cae + offset).value;
            write_wear_field(car, 0x1cae + offset, static_cast<float>(total));
            if (wear_greater(wear_field<float>(car, 0x1cae + offset).value, 1.0f))
                write_wear_field(car, 0x1cae + offset, 1.0f);
            write_wear_field(car, 0x1cea + offset, std::uint32_t{1});
        }
        update_wear_lap_history(car);
        reevaluate_model_damage_0052e9b0(car);
    }
}

// Server 00534640. Call the timer again when the native code rechecks the deadline.
void __thiscall update_startup_flag_lane_00534640(StartupFlagFields* self, std::uint32_t lane) {
    auto& timer = self->timers[lane];
    if (!read_field<std::uint8_t>(session_interface_00bdfe9c, 0x308 + lane)) {
        if (!timer_unset(timer)) {
            auto now = timer_now(timer);
            if (now > timer_deadline(timer)) return;
            now = timer_now(timer);
            if (static_cast<long double>(timer_deadline(timer)) - now == 0.0L) return;
        }
        set_timer_deadline(timer, -1.0);
        return;
    }

    std::uint8_t status = 0;
    double amount = self->methods->sum_rules(self, lane, &status);
    const auto* model = rule_model(lane);
    auto index = -1;
    if (read_field<const void*>(model, 0x5ae)) {
        for (index = 0; index < track_range_count(); ++index) {
            const auto* point = read_field<const void*>(model, 0x5ae);
            if (range_contains(index, read_field<float>(point, 0x3c))) break;
        }
    }
    lane_bank(self, 3, lane) = index >= track_range_count();
    if (amount > 0.0001f) {
        double credit;
        if (!model_range_credit(lane, credit)) {
            self->lane_words[lane] = UINT32_MAX;
            set_timer_deadline(timer, -1.0);
            return;
        }
        if (timer_unset(timer)) {
            std::uint8_t race_flags;
            read_lane_race_flags_0053d100(race_interface_005385f0(), &race_flags, lane);
            amount = static_cast<double>(static_cast<long double>(amount) - credit);
            lane_bank(self, 0, lane) = (race_flags & 4) == 0;
            set_timer_deadline(timer, static_cast<double>(timer_now(timer) + amount));
        }
        if (!timer_unset(timer)) {
            auto now = timer_now(timer);
            if (!(now > timer_deadline(timer))) {
                now = timer_now(timer);
                if (!(static_cast<long double>(timer_deadline(timer)) - now < 0.001f)) return;
            }
        }
        self->methods->apply_kinds_three_to_seven(self, lane, lane_bank(self, 0, lane));
        set_timer_deadline(timer, -1.0);
        return;
    }

    if (!self->methods->has_kind_seven(self, lane)) return;
    auto& triggered = lane_bank(self, 1, lane);
    if (!triggered) {
        if (index >= track_range_count() || !self->methods->test_lane_override(self, lane)) return;
        lane_bank(self, 2, lane) = 0;
        triggered = 1;
        self->methods->clear_rule_pair(self, lane);
    } else {
        if (model_range_is_valid(model_interface_00bdfe98, lane)) lane_bank(self, 2, lane) = 1;
        if (self->methods->test_rule_pair(self, lane)) {
            const auto conditional = lane_bank(self, 0, lane);
            triggered = 0;
            self->methods->apply_kind_seven(self, lane, conditional);
        } else if (index >= track_range_count()) {
            triggered = 0;
        }
    }
}

// 005345B0 calls 00509670 with -1, so that call only reads the clock mode and phase.
void __thiscall refresh_flag_lanes_005345b0(StartupFlagFields* self) {
    race_phase_00544970();
    if (race_clock_phase_00beae61.ticks != 6) {
        for (std::int32_t index = -1; next_active_rule(self, index);)
            call_rule<void>(self->table[index], 8);
    }
    for (std::uint32_t lane = 0; lane != 48; ++lane) {
        self->lane_marks[lane] = 0;
        if (active_rule_model_00acc03a[model_stride * lane]) update_startup_flag_lane_00534640(self, lane);
    }
}

// Server 0041C180 applies every kind-two rule when race bit 2 is set.
void __thiscall refresh_startup_flags_0041c180(StartupFlagFields* self) {
    refresh_flag_lanes_005345b0(self);
    std::uint16_t flags;
    read_race_flags_0053d0e0(race_interface_005385f0(), &flags);
    if (flags & 4) {
        for (const auto* row = startup_flag_table_00720b40; *row; ++row)
            for (std::uint32_t lane = 0; lane != 48; ++lane)
                if (flag_kind(rule_word(*row, lane)) == 2) call_rule<void>(*row, 14, lane);
    }
    self->refresh_flag = (flags & 4) != 0;
}

// Server 0041C390. Lane bit 2 skips the second virtual filter.
double __thiscall sum_flag_rules_0041c390(StartupFlagFields* self, std::uint32_t lane, std::uint8_t* status) {
    std::uint8_t lane_flags;
    read_lane_race_flags_0053d100(race_interface_005385f0(), &lane_flags, lane);
    const bool bypass = (lane_flags & 4) != 0;
    const auto count = static_cast<std::int32_t>(self->count);
    *status = 0;
    double amount = 0;
    double surcharge = 0;
    std::int32_t priced = 0;
    bool has_one = false;
    if (count > 0) {
        const auto* table = self->table;
        for (std::int32_t i = 0; i != count; ++i) {
            const auto* rule = table[i];
            if (!rule_byte(rule, 0xc4) || call_rule<std::uint8_t>(rule, 0, lane) ||
                (!bypass && call_rule<std::uint8_t>(rule, 12, lane))) continue;
            const auto kind = flag_kind(rule_word(rule, lane));
            if ((kind >= 3 && kind <= 5) || kind == 7) {
                if (kind != 3) *status = 1;
                amount += flag_amount(rule_word(rule, lane));
                ++priced;
            } else if (kind == 6) {
                surcharge = 18.0;
            } else if (kind == 1) {
                has_one = true;
            }
        }
    }
    if (!priced || has_one) *status = 1;
    return 15.0 * (priced > 0 ? priced - 1 : 0) + surcharge + amount;
}

// CRT row 0071A410: 0041C090 -> 0041C0A0. Do not run this at each bind.
void __cdecl initialize_startup_flags_0041c090() {
    auto& flags = startup_flag_object_008703c8;
    flags.table = nullptr;
    flags.count = 0;
    for (auto& timer : flags.timers) timer.methods = startup_flag_timer_methods_006ebcf0;
    flags.override_enabled = 0;
    flags.methods = &startup_flag_methods_006ec640;
}

std::uint8_t __thiscall read_flag_lane_0041c910(const StartupFlagFields* self, std::uint32_t lane) {
    return reinterpret_cast<const volatile std::uint8_t*>(self)[0x9c + lane];
}

const void* const* __thiscall StartupFlagFields::bind_00534460(const void* const* entries) {
    table = entries;
    if (!entries) {
        count = 0;
        return nullptr;
    }
    for (auto& block : states)
        for (auto& state : block) state = 0;
    count = 0;
    const auto bound = table;
    const auto native_entries = static_cast<const void* const volatile*>(bound);
    if (native_entries[0]) {
        std::uint32_t next;
        do {
            next = count + 1;
            count = next;
        } while (native_entries[next]);
    }
    return bound;
}

std::uint32_t __thiscall StartupFlagFields::clear_005344d0() {
    count = 0;
    table = nullptr;
    return 0;
}

void __cdecl begin_0041c0e0() {
    model_reset_interface_00bdaa48 = &startup_flag_object_008703c8;
    startup_flag_object_008703c8.bind_00534460(startup_flag_table_00720b40);
}

void __cdecl end_0041c100() {
    model_reset_interface_00bdaa48->clear_005344d0();
    model_reset_interface_00bdaa48 = nullptr;
}
}
