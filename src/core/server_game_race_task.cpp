#include "task_thread.h"
#include "network/server_context_lifecycle.h"
#include "runtime/rts.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::core {
// The Server entries at 00567200 and 00567214 have the same x87 bodies.
std::uint32_t __cdecl game_control_word_005676f0();
void __cdecl reset_game_control_word_00567704(std::uint32_t, std::uint32_t);
}

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t socket_contexts_00f0c708[44][0x128d];
extern core::TaskScheduler task_scheduler_00f711c4;
extern std::uint8_t connection_log_flag_00f44f49;

// Source-backed providers in the dedicated image (except the shared x87 bodies above).
bool __cdecl foreground_running_005f7790();
bool __cdecl background_running_005f77a0();
std::int32_t __cdecl task_get_rate_005f7760();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl context_state_005c2850(const void*);
std::int32_t __cdecl context_mode_005c2830(void*);
void* __cdecl context_socket_005c2940(const void*);
bool __cdecl next_state_context_005c28c0(std::uint8_t**);
void __cdecl report_context_status_005c2c00(void*, std::int32_t, const char*);
void __cdecl destroy_serial_socket_005ca9d0(void*);
void __cdecl destroy_tapi_connection_005c85d0(void*);
std::uint8_t __cdecl discovery_enabled_005cc2c0();
void __cdecl close_discovery_sockets_005cc410();
std::uint32_t __cdecl set_discovery_payload_005ccd50(const void*, std::uint32_t);
void __cdecl initialize_session_configuration_0056e190(std::uint8_t*);
void __cdecl update_game_session_0057a6d0();
void __cdecl update_game_background_0055c340();
void* __fastcall reset_model_aux_0059f5a0(void*);
std::int32_t __cdecl race_phase_00544970();
struct StartupModel;
StartupModel* __cdecl model_interface_005385c0();

// External reconstruction bindings, not absolute-address calls into the stock executable.
// 005CEC30 needs the dedicated loopback transport and its 00752EA0 dispatch table.
std::int32_t __cdecl prepare_race_channel_005cec30(void* packed_socket_slot);
void __cdecl receive_race_context_00546370(std::uint8_t*);
void __cdecl update_race_views_004fa8e0();
void __cdecl begin_race_view_00624290();
void __cdecl race_phase_one_00545270();
void __cdecl race_phase_two_00545d10();
void __cdecl race_phase_three_00546230();
void __cdecl advertise_race_00546e70();
void __cdecl service_race_statistics_00547260();
void __cdecl close_race_models_004f97e0();
void __cdecl close_race_004f5530(); // Tail thunk to 004346F0.
void __cdecl close_tcp_race_socket_005c4ec0(void*);

// Linker aliases share the exact arena cells with the startup and telemetry providers.
extern volatile std::int32_t race_clock_mode_00beada0;
extern std::uint8_t race_configuration_00beada8[];
volatile std::int32_t race_results_pending_0074b8d4 = 1;
volatile std::int32_t race_service_percent_00750b2c = 50;

namespace {

static_assert(sizeof(void*) == 4);
static_assert(offsetof(core::TaskScheduler, server) == 0x44); // 00F71208

constexpr std::uint32_t context_record_stride = 0x3ec;
constexpr std::size_t option_words = 0x26;
using ContextCallback = void (__cdecl*)(std::uint8_t*);
using SocketTimeout = float (__cdecl*)(void*);

// The image's context and race banks have native unaligned 16- and 32-bit cells.
#pragma pack(push, 1)
template<class T> struct Packed { T value; };
#pragma pack(pop)

std::uint8_t* cell(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000u);
}

template<class T>
volatile T& at(void* address) {
    return reinterpret_cast<volatile Packed<T>*>(address)->value;
}

template<class T>
volatile T& image(std::uint32_t address) {
    return at<T>(cell(address));
}

std::uint32_t record_offset(const std::uint8_t* context) {
    return static_cast<std::uint32_t>(context_index_005c2920(context)) * context_record_stride;
}

void clear_words(std::uint32_t address, std::size_t count) {
    for (std::size_t i = 0; i != count; ++i, address += 4) image<std::uint32_t>(address) = 0;
}

std::uint8_t*& acquired_context_slot() {
    return reinterpret_cast<Packed<std::uint8_t*>*>(cell(0x00bee3dc))->value;
}

std::uint8_t* acquired_context() {
    return image<std::uint8_t*>(0x00bee3dc);
}

void server_sleep_005f7ab0() {
    // 005F8D40 is the dedicated build of the same TaskThread sleep body.
    task_scheduler_00f711c4.server.sleep_005f9230();
}

// 005C2870 uses the claimed byte; 005C28C0 uses the independent +1 status word.
bool next_claimed_context_005c2870(std::uint8_t** cursor) {
    const auto last = reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[43]);
    auto next = *cursor ? reinterpret_cast<std::uintptr_t>(*cursor) + sizeof socket_contexts_00f0c708[0]
                        : reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[1]);
    for (; next <= last; next += sizeof socket_contexts_00f0c708[0]) {
        *cursor = reinterpret_cast<std::uint8_t*>(next);
        if (at<std::uint8_t>(*cursor) != 0) return true;
    }
    *cursor = nullptr;
    return false;
}

// Both visitors start with a fresh cursor and fetch the next live row after the callback.
void visit_claimed_contexts_00544930(ContextCallback callback) {
    std::uint8_t* cursor = nullptr;
    while (next_claimed_context_005c2870(&cursor)) callback(cursor);
}

void visit_state_contexts_005448f0(ContextCallback callback) {
    std::uint8_t* cursor = nullptr;
    while (next_state_context_005c28c0(&cursor)) callback(cursor);
}

void set_race_phase_00544980(std::int32_t phase) {
    image<std::int32_t>(0x00beada4) = 0;
    race_clock_mode_00beada0 = phase;
}

void clear_race_context_record_004fa270(std::uint8_t* context) {
    clear_words(0x00be0088 + record_offset(context), context_record_stride / 4);
}

void copy_race_context_options_00544860(std::uint8_t* context, const std::uint32_t* options) {
    auto* const destination = cell(0x00be0247 + record_offset(context));
    const auto words = static_cast<unsigned>(option_words);
    // The caller sets only options[0]. Copy the opaque native stack tail without
    // evaluating indeterminate C++ words or inventing values for the other fields.
    __asm {
        mov esi, options
        mov edi, destination
        mov ecx, words
        rep movsd
    }
}

void initialize_race_result_004f88a0() {
    image<std::uint8_t>(0x00beae69) = 0;
    image<std::uint32_t>(0x00beaea9) = 0;
    for (std::uint32_t i = 0; i != 4; ++i) {
        image<std::uint8_t>(0x00beaead + i) = 0xff;
        image<std::uint8_t>(0x00beaeb1 + i) = 0xff;
    }
    image<std::uint8_t>(0x00beaeb5) = 0;
}

void clear_race_discovery_00546e60() {
    set_discovery_payload_005ccd50(nullptr, 0);
}

void initialize_race_models_004f54a0() {
    for (std::uint32_t i = 0; i != 48; ++i) {
        const auto record = 0x00acbaa0u + i * 0x2214;
        image<std::uint8_t>(record + 0x59a) = 0;
        image<std::uint8_t>(record + 0x1182) = 0;
        image<std::uint32_t>(record + 0x5b2) = i;
        image<std::uint32_t>(record + 0x138f) = 0;
    }
    auto& rate = image<float>(0x00b31e8c);
    rate = static_cast<float>(task_get_rate_005f7760());
    image<float>(0x00b31e88) = static_cast<float>(1.0 / static_cast<double>(rate));
    for (std::uint32_t i = 0; i != 48; ++i) {
        const auto slot = 0x00b31e90u + i * 0x32c;
        reset_model_aux_0059f5a0(cell(slot));
        image<std::uint32_t>(slot + 0x270) = i;
        image<std::uint32_t>(slot + 0x328) = 5000;
    }
}

void initialize_race_service_005a7cc0() {
    clear_words(0x00e0af60, 0x94);
    const auto percent = race_service_percent_00750b2c;
    if (percent < 50) race_service_percent_00750b2c = 50;
    else if (percent > 99) race_service_percent_00750b2c = 99;
    image<float>(0x00e0b248) = static_cast<float>(static_cast<double>(race_service_percent_00750b2c) * 0.01f);
}

bool race_view_mode_0061ef30() {
    return image<std::uint32_t>(0x00f9bde4) == 2;
}

std::uint8_t race_view_ready_0061d460() {
    return image<std::uint8_t>(0x00f9bdc2);
}

void end_race_view_006243f0() {
    image<std::uint32_t>(0x00f778c8) = 0;
    image<std::uint32_t>(0x00f778cc) = 0;
    image<std::uint8_t>(0x00f9bdf6) = 0;
    image<std::uint32_t>(0x00f778d0) = 0;
    image<std::uint32_t>(0x00f9bdf8) = 0;
    image<std::uint32_t>(0x00f778d4) = 0;
    image<std::uint8_t>(0x00f9bdfc) = 0;
    image<std::uint8_t>(0x00f9bdf5) = 0;
    image<std::uint8_t>(0x00f9bdfd) = 1;
    image<std::uint8_t>(0x00f9bdfe) = 0;
    const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
    image<std::uint32_t>(0x00f98aec) = interrupt_count_005f77e0() + rate * 8u;
}

void __cdecl release_race_context_005c24e0(std::uint8_t* context) {
    at<std::uint8_t>(context) = 0;
    at<std::uint32_t>(context + 9) = 0;
}

void __cdecl close_race_context_005c2530(std::uint8_t* context) {
    at<std::uint8_t>(context + 0x24) = 1;
    if (static_cast<volatile std::uint8_t&>(connection_log_flag_00f44f49) != 0) {
        report_context_status_005c2c00(context, 0x403, nullptr);
    }
}

void __cdecl close_race_context_transport_00546d60(std::uint8_t* context) {
    auto* const socket = static_cast<std::uint8_t*>(context_socket_005c2940(context));
    // 005C3110 differs from the client-side 005C3060 in the TCP case.
    switch (at<std::uint32_t>(socket)) {
    case 1: at<std::uint8_t>(at<std::uint8_t*>(socket + 8) + 0x631) = 0; break;
    case 2: close_tcp_race_socket_005c4ec0(socket); break;
    case 3: destroy_serial_socket_005ca9d0(socket); break;
    case 4: destroy_tapi_connection_005c85d0(socket); break;
    }
}

bool race_accepts_new_context_005095c0() {
    switch (race_phase_00544970()) {
    case 0:
    case 1: return true;
    case 2:
        if (image<std::int32_t>(0x00beada4) < 1) return true;
        if (image<std::int32_t>(0x00beada4) < 2) {
            auto* const model = reinterpret_cast<std::uint8_t*>(model_interface_005385c0());
            return at<std::uint8_t>(model + 0x127c) == 0; // 00539360, ECX receiver.
        }
        break;
    }
    return false;
}

bool race_accepts_pending_context_00509610() {
    switch (race_phase_00544970()) {
    case 0:
    case 1: return true;
    case 2:
        if (image<std::int32_t>(0x00beada4) < 1) return true;
        return image<std::int32_t>(0x00beada4) < 2;
    default: return false;
    }
}

void __cdecl update_claimed_race_context_00546d80(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(context_index_005c2920(context));
    const auto offset = index * context_record_stride;
    auto* const socket = image<std::uint8_t*>(0x00be02df + offset);
    if (context_state_005c2850(context) == 0 &&
        (race_accepts_new_context_005095c0() || race_accepts_pending_context_00509610())) {
        // 005C2FF0 and 005C2FE0 tail-dispatch through the table at socket+4.
        // The receiver is a stack argument; the float results return in ST0.
        const auto close_timeout = at<SocketTimeout>(at<std::uint8_t*>(socket + 4) + 4)(socket);
        const auto connect_timeout = at<SocketTimeout>(at<std::uint8_t*>(socket + 4))(socket);
        attach_alternative_context_005c24f0(context, connect_timeout, close_timeout, socket);
        image<std::uint32_t>(0x00be0213 + record_offset(context)) = 0;
        image<std::uint32_t>(0x00be02e7 + offset) = 0xffffffffu;
        image<std::uint8_t>(0x00be02eb + offset) = context_mode_005c2830(context) == 1;
        if (race_view_mode_0061ef30() && image<std::uint8_t>(0x00be02eb + offset) == 0) {
            // 00625A10 publishes the new sequence number in the selected view row.
            const auto serial = image<std::uint32_t>(0x00f98adc) + 1u;
            image<std::uint32_t>(0x00f98adc) = serial;
            image<std::uint32_t>(0x00f77bf4 + index * 0x31c) = serial;
        }
    } else if (context_state_005c2850(context) == 1 &&
               !race_accepts_new_context_005095c0() && !race_accepts_pending_context_00509610()) {
        close_race_context_005c2530(context);
        image<std::uint32_t>(0x00be0213 + record_offset(context)) = 1;
    }
}

const char race_stack_begin_0074b964[] = "SV";
const char race_stack_end_0074b968[] = "SV";

} // namespace

// server.exe 00546A90..00546D2F, __cdecl TaskFunction (no arguments, no result).
void __cdecl task_callback_00546a90() {
    ::testStackUsageBegin(race_stack_begin_0074b964, 0x3c00ul);
    core::reset_game_control_word_00567704(1, 3);
    set_race_phase_00544980(0);
    image<std::uint32_t>(0x00beaeb6) = 0;
    server_sleep_005f7ab0();

    while (foreground_running_005f7790()) {
        if (!background_running_005f77a0()) break;
        if (!acquire_alternative_context_005c2450(&acquired_context_slot())) continue;

        clear_race_context_record_004fa270(acquired_context());
        const auto channel = cell(0x00be02df + record_offset(acquired_context()));
        if (prepare_race_channel_005cec30(channel) != 0) {
            std::uint32_t options[option_words];
            options[0] = 1;
            copy_race_context_options_00544860(acquired_context(), options);
            initialize_race_result_004f88a0();
            if (discovery_enabled_005cc2c0()) clear_race_discovery_00546e60();
            image<std::uint32_t>(0x00bee3e0) = 0; // 00546D50
            initialize_session_configuration_0056e190(race_configuration_00beada8);
            race_results_pending_0074b8d4 = 1; // 00546D40
            initialize_race_models_004f54a0();
            clear_words(0x00bee35a, 0x1b);
            bool view_started = false;
            initialize_race_service_005a7cc0();
            auto& session_ended = image<std::uint8_t>(0x00bee3d4);
            session_ended = 0;

            do {
                if (!foreground_running_005f7790()) break;
                if (core::game_control_word_005676f0() != 0x77f) core::reset_game_control_word_00567704(1, 3);
                visit_claimed_contexts_00544930(update_claimed_race_context_00546d80);
                visit_state_contexts_005448f0(receive_race_context_00546370);
                update_race_views_004fa8e0();
                const auto state = context_state_005c2850(acquired_context());
                if (state == 2) {
                    update_game_session_0057a6d0();
                    if (!view_started && race_view_mode_0061ef30()) {
                        begin_race_view_00624290();
                        view_started = true;
                    }
                    update_game_background_0055c340();
                    switch (race_phase_00544970()) {
                    case 0: set_race_phase_00544980(1); break;
                    case 1: race_phase_one_00545270(); break;
                    case 2: race_phase_two_00545d10(); break;
                    case 3: race_phase_three_00546230(); break;
                    }
                    if ((discovery_enabled_005cc2c0() || race_view_ready_0061d460()) && race_phase_00544970() != 0) {
                        advertise_race_00546e70();
                    }
                } else if (state > 2 && state <= 4) {
                    session_ended = 1;
                }
                service_race_statistics_00547260();
                server_sleep_005f7ab0();
            } while (session_ended == 0);

            if (race_phase_00544970() >= 2 && race_phase_00544970() <= 3) close_race_models_004f97e0();
            if (discovery_enabled_005cc2c0()) {
                clear_race_discovery_00546e60();
                close_discovery_sockets_005cc410();
            }
            set_race_phase_00544980(0);
            visit_state_contexts_005448f0(close_race_context_005c2530);
            std::uint8_t* cursor;
            do {
                server_sleep_005f7ab0();
                cursor = nullptr;
            } while (next_state_context_005c28c0(&cursor));
            if (view_started && race_view_mode_0061ef30()) end_race_view_006243f0();
            close_race_004f5530();
            visit_claimed_contexts_00544930(close_race_context_transport_00546d60);
        }
        visit_claimed_contexts_00544930(release_race_context_005c24e0);
    }
    ::testStackUsageEnd(race_stack_end_0074b968, 0x3c00ul);
}

} // namespace nr2003::server
