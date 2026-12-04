#include "game_background.h"
#include "game_recording_startup.h"
#include "game_server_session_configure.h"
#include "game_server_track_initialize.h"
#include "game_server_track_reset_startup.h"
#include "game_telemetry_transport.h"
#include "graphics/main_model_render_selection.h"
#include "graphics/pixels.h"
#include "network/record_bank_insertion.h"
#include "physics/rts_custom_memory.h"
#include "network/session_transition.h"
#include "profile_series.h"
#include "runtime/rts.h"
#include "series_flag.h"

#include <charconv>
#include <cstdint>
#include <cstring>

namespace nr2003::server {

struct StartupBackground;
struct StartupRecords;
struct StartupInterface76a1b0;
struct StartupInterface86aea0;
struct StartupInterface7a5a08;
struct StartupInterface86ae78;
struct StartupInterface7a5968;
struct StartupPairRecord7a5830;
struct StartupPairRecord7a5cd0;
struct StartupNamedRecord7bd4a0;

extern StartupRecords* volatile records_interface_00bdfea8;
extern StartupInterface76a1b0* volatile startup_slot_00bdfeac;
extern StartupBackground* volatile background_interface_00bdfeb0;
extern StartupInterface86aea0* volatile startup_slot_00bdfeb4;
extern StartupInterface7a5a08* volatile startup_slot_00bdfeb8;
extern StartupInterface86ae78* volatile startup_slot_00bdfebc;
extern StartupPairRecord7a5830* volatile* volatile startup_slot_00bdfec0;
extern StartupPairRecord7a5cd0* volatile* volatile startup_slot_00bdfec4;
extern StartupNamedRecord7bd4a0* volatile* volatile startup_slot_00bdfecc;
extern StartupInterface7a5968* volatile startup_slot_00bdfed0;
extern std::int32_t requested_value_00b8e1d0;
extern std::int32_t active_value_00b8e1d4;
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint32_t telemetry_masks_0074cb54[3];
extern std::uint32_t car_configuration_map_00724ab8[];
extern std::uint8_t car_template_head_00726280[];
extern "C" std::uint8_t server_recording_prime_0071e908[];

std::int32_t __cdecl task_get_rate_005f7760();
void __cdecl initialize_game_task_updates_0056ee90();
void __cdecl begin_network_contexts_005c2070();
void __cdecl configure_loopback_005ce9c0();
std::int32_t __cdecl set_game_background_index_0055a640(std::int32_t index);
void __cdecl set_game_background_phase_0055a000(std::int32_t phase);
void __cdecl initialize_game_foreground_ring_0055ccb6();
void __cdecl initialize_input_profiles_00579f80();
void __cdecl clear_input_profile_filters_0057a6a0(std::uint32_t mask);
bool __cdecl attach_primary_voice_005afe80(const char* product, const char* instance);
std::uint16_t __cdecl socket_port_005c7b00();
const std::uint8_t* __cdecl background_configuration_0055a190();
std::uint32_t __cdecl initialize_recording_004fffe0(std::uint32_t, std::uint32_t);
void __cdecl format_socket_status_00619150(char*, std::int32_t, std::int32_t, const char*);

namespace {

constexpr std::uint8_t* startup_cell(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}

template<class T>
volatile T& startup_value(std::uint32_t address) {
    return *reinterpret_cast<volatile T*>(startup_cell(address));
}

core::background_detail::TelemetryPeer& telemetry_peer() {
    return *reinterpret_cast<core::background_detail::TelemetryPeer*>(startup_cell(0x00e7c2f0));
}

#pragma pack(push, 1)
template<class T> struct PackedValue { T value; };
#pragma pack(pop)

} // namespace

// 0056E190 leaves the unused bytes between these fields intact.
void __cdecl initialize_session_configuration_0056e190(std::uint8_t* configuration) {
    if (!configuration) return;
    auto* const bytes = static_cast<volatile std::uint8_t*>(configuration);
    bytes[0] = 0;
    bytes[0x20] = 0;
    reinterpret_cast<volatile PackedValue<std::uint32_t>*>(configuration + 0x40)->value = 0;
    reinterpret_cast<volatile PackedValue<std::uint32_t>*>(configuration + 0x67)->value = 0;
    for (unsigned offset = 0x44; offset != 0x64; offset += 4)
        reinterpret_cast<volatile PackedValue<std::uint32_t>*>(configuration + offset)->value = 0;
    reinterpret_cast<volatile PackedValue<std::uint16_t>*>(configuration + 0x64)->value = 0;
    bytes[0x66] = 0;
}

// 00566940 sets the selection, row, and stage through 0055A1D0, 0055A1E0, and 0055A230.
void __cdecl reset_background_session_selection_00566940() {
    startup_value<std::int32_t>(0x00c05848) = -1;
    startup_value<std::int32_t>(0x00c0584c) = 0;
    startup_value<std::int32_t>(0x00c05850) = 0;
}

void __cdecl initialize_background_configuration_0055a160() {
    initialize_session_configuration_0056e190(startup_cell(0x00c0599a));
}

// Server 0055A200 reads the dword at +0x40 in the packed configuration.
std::int32_t __cdecl background_track_key_0055a200() {
    return reinterpret_cast<const volatile PackedValue<std::int32_t>*>(
        startup_cell(0x00c059da))->value;
}

// Server 00538630 reads the published recorder pointer.
std::uint8_t* background_recorder_00538630() {
    return reinterpret_cast<std::uint8_t*>(background_interface_00bdfeb0);
}

namespace {

const volatile float track_reset_range_006f5edc = 300.0f;

// Server 005A1840 calls the Server descriptor builder at 005BE550.
void __cdecl initialize_track_reset_descriptors_005a1840() {
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a6cc), 16.0f, 0x1.921fb6p+0f, 10, 1);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a714), 16.0f, 0x1.921fb6p+1f, 10, 1);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a6b0), 1024.0f, 25.0f, 9, 0);
    const auto range = track_reset_range_006f5edc;
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a6fc), 128.0f, range, 17, 1);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a730), 16.0f, 32000.0f, 10, 0);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a74c), 128.0f, 0x1.0c1524p-1f, 6, 1);
    initialize_track_reset_descriptor_005be550(startup_cell(0x00e0a774), 12.0f, 1.0f, 5, 0);
}

void configure_background_telemetry(const char* instance) {
    using namespace core::background_detail;
    if (!startup_value<std::uint8_t>(0x00c0721b)) return;
    auto& state = *reinterpret_cast<TelemetryState*>(startup_cell(0x00eaa2b0));
    if (!start_telemetry(state, ::productName(), instance)) return;
    std::int32_t fields[96];
    const auto count = collect_telemetry_fields(fields, telemetry_masks_0074cb54);
    publish_telemetry_fields(state, count, fields); // 005B7140.
    const std::uint8_t option = startup_value<std::uint8_t>(0x00c0721c);
    write_telemetry_command(state, 2, &option, 1); // 005B70F0.
    const std::uint8_t active = 1;
    write_telemetry_command(state, 0, &active, 1); // 005B71E0.
    // 0055CE80 clears the initial record and pending marks.
    std::memset(startup_cell(0x00c05540), 0, 0xa5);
    startup_value<std::uint8_t>(0x00c06842) = 0;
    startup_value<std::uint8_t>(0x00c065c8) = 0;
}

void insert_startup_record(const std::uint8_t* source, std::uint32_t bytes) {
    network::insert_outer_record_bank_00540690(background_recorder_00538630(), nullptr, 0, source, bytes, 1);
}

std::uint32_t default_recording_capacity_004fffb0() {
    const auto physical = ::memTotalPhysical();
    if (physical > 0x5a00000u) return ((physical - 0x5a00000u) >> 1) + 0x800000u;
    return ::memTotalPhysical() < 0x4800000u ? 0x100000u : 0x800000u;
}

std::uint32_t allocate_background_recording_004fff40() {
    const auto available = nr::physics::rts_memory_available_1000c410(15, nullptr);
    const auto requested = static_cast<volatile std::int32_t&>(requested_value_00b8e1d0);
    if (requested > 0)
        return initialize_recording_004fffe0(static_cast<std::uint32_t>(requested) << 10, 0);
    const auto configured = static_cast<volatile std::int32_t&>(active_value_00b8e1d4);
    if (configured > 0)
        return initialize_recording_004fffe0(static_cast<std::uint32_t>(configured) << 10, 0);
    const auto capacity = available > default_recording_capacity_004fffb0()
        ? available : default_recording_capacity_004fffb0();
    return initialize_recording_004fffe0(capacity, 1);
}

void initialize_background_interfaces_00538b40() {
    const auto initialize = [](void* receiver) {
        auto* const table = *reinterpret_cast<void* const* volatile*>(receiver);
        reinterpret_cast<void (__fastcall*)(void*, const void*)>(table[0])(receiver, table);
    };
    initialize(records_interface_00bdfea8);
    initialize(startup_slot_00bdfeac);
    initialize(startup_slot_00bdfeb4);
    initialize(startup_slot_00bdfeb8);
    initialize(startup_slot_00bdfebc);
    initialize(background_interface_00bdfeb0);
    initialize(startup_slot_00bdfed0);
    const auto initialize_list = [&](auto& slot, unsigned count) {
        for (unsigned index = 0; index != count; ++index) {
            auto* const object = reinterpret_cast<std::uint8_t*>(slot[index]);
            reinterpret_cast<volatile PackedValue<std::uint32_t>*>(object + 0x24)->value = index;
            initialize(slot[index]);
        }
    };
    initialize_list(startup_slot_00bdfec0, 2);
    initialize_list(startup_slot_00bdfec4, 2);
    initialize_list(startup_slot_00bdfecc, 26);
}

} // namespace

// Server 0055A340.
std::uint32_t __cdecl prepare_background_models_0055a340() {
    if (!allocate_background_recording_004fff40()) {
        char text[0x20];
        format_socket_status_00619150(text, sizeof text, 0x7d4, nullptr);
        reinterpret_cast<messageQueue*>(startup_cell(0x00c0585c))->write(2, text);
        return 0;
    }

    reinterpret_cast<ServerSessionConfiguration*>(startup_cell(0x00e0a798))
        ->apply_005a3710(background_configuration_0055a190());
    auto* const transition = static_cast<RecordingTransition*>(active_model_transition_0055a120());
    auto* model = model_render_record_00562a80(selected_model_index_0055a610());
    transition->initialize_00568530(
        reinterpret_cast<std::uintptr_t>(startup_cell(0x00c077d8)), reinterpret_cast<std::uintptr_t>(model), 1);
    model = model_render_record_00562a80(selected_model_index_0055a610());
    transition->set_00568930(0x11, 0, 0.0f, reinterpret_cast<std::uintptr_t>(model));
    initialize_background_interfaces_00538b40();
    // 0057D890 is a bare return.
    return 1;
}

void __cdecl poll_game_telemetry_005b00d0() {
    core::background_detail::receive_telemetry_commands(telemetry_peer());
}

bool __cdecl telemetry_field_enabled_005b0410(std::int32_t index) {
    return core::background_detail::telemetry_field_enabled(telemetry_peer(), index);
}

bool __cdecl publish_telemetry_record_005b0490(std::uint8_t field, std::int32_t size,
                                             const void* data, bool notify) {
    return core::background_detail::send_telemetry_record(telemetry_peer(), field, size, data, notify);
}

// Server 0055CBF8..0055CCB5. The next call binds the foreground ring.
__declspec(noinline) void __cdecl initialize_server_background_core_0055cbf0() {
    const auto rate = task_get_rate_005f7760();
    startup_value<std::int32_t>(0x00c065d0) = rate;
    startup_value<std::int32_t>(0x00c06540) = 8;
    const auto signed_rate = static_cast<long double>(startup_value<std::int32_t>(0x00c065d0));
    startup_value<std::int32_t>(0x00c07090) = static_cast<std::int32_t>(static_cast<std::uint32_t>(rate) << 3);
    // Both FILD operands are signed. Store each reciprocal once, before resetting the x87 state.
    constexpr long double one_006e87d8 = 1.0L;
    startup_value<float>(0x00c06534) = static_cast<float>(one_006e87d8 / signed_rate);
    const auto scaled_rate = static_cast<long double>(startup_value<std::int32_t>(0x00c07090));
    startup_value<float>(0x00c05f64) = static_cast<float>(one_006e87d8 / scaled_rate);

    initialize_game_task_updates_0056ee90();
    begin_network_contexts_005c2070();
    configure_loopback_005ce9c0();
    startup_value<void*>(0x00c07204) = nullptr;
    core::reset_game_control_word_00567704(1, 3); // Same body as Server 00567214.
    set_game_background_index_0055a640(-1);
    set_game_background_phase_0055a000(0);
    initialize_background_configuration_0055a160();
    reset_background_session_selection_00566940();

    // 005CF7E8 calls messageQueue::init with the queue in ECX and two stack arguments.
    reinterpret_cast<messageQueue*>(startup_cell(0x00c0585c))->init(0x200, startup_cell(0x00c06248));
    reinterpret_cast<messageQueue*>(startup_cell(0x00c05878))->init(0x200, startup_cell(0x00c055e8));
    reinterpret_cast<messageQueue*>(startup_cell(0x00c05894))->init(0x200, startup_cell(0x00c06610));
    initialize_track_reset_descriptors_005a1840();
}

// Server 0055CBF0 uses the dedicated input profiles and recording banks.
void __cdecl initialize_game_background_0055cbf0() {
    initialize_server_background_core_0055cbf0();
    initialize_game_foreground_ring_0055ccb6();
    initialize_input_profiles_00579f80();
    clear_input_profile_filters_0057a6a0(0xffffffffu);

    auto* const instance = reinterpret_cast<char*>(startup_cell(0x00c06544));
    const auto* const configured = reinterpret_cast<const char*>(startup_cell(0x00c07220));
    std::memset(instance, 0, 32);
    if (configured[0] == '@' && configured[1] == '\0') {
        std::to_chars(instance, instance + 31, socket_port_005c7b00());
    } else {
        std::strncpy(instance, configured, 31);
    }
    configure_background_telemetry(instance);
    attach_primary_voice_005afe80(::productName(), instance);

    for (unsigned index = 0; index != 26; ++index)
        insert_startup_record(track_initial_banks_00733368.records[index], 0x90);
    const auto* const configuration = static_cast<volatile std::uint32_t*>(car_configuration_map_00724ab8);
    for (unsigned kind = 1; kind != 5; ++kind)
        for (unsigned index = 0; index != 6; ++index)
            insert_startup_record(reinterpret_cast<const std::uint8_t*>(configuration[kind * 6 + index]), 0x1bc);
    const auto& templates = *reinterpret_cast<const std::uint8_t* const* volatile*>(car_template_head_00726280);
    for (unsigned index = 0; index != 16; ++index) insert_startup_record(templates[index], 0x6d);

    auto* const recorder = background_recorder_00538630();
    core::background_detail::prime_recording_banks(server_recording_prime_0071e908,
        [recorder](const std::uint8_t* source, std::uint32_t bytes) {
            network::insert_outer_record_bank_00540690(recorder, nullptr, 0, source, bytes, 0);
        });
}

// Forward declarations for server.exe 00428A20 (load_foreground_driver_objects_00428a20).
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);
const char* __cdecl series_root_0056bb30();
std::uint32_t __cdecl selected_model_index_0055a610();
std::int32_t __fastcall load_profile_car_004fdd90(core::ProfileCar*, void*, const char*,
    std::uint32_t, std::int32_t, std::int32_t);
std::uint32_t __cdecl bind_texture_image_005d34e0(void*, void**, std::uint32_t);
void __cdecl retain_graphics_object_005d3960(void*);
extern void* texture_image_table_006f75d8[1];
extern std::uint32_t startup_surface_bytes_00f6d8f4;

namespace {

template <class T>
T& server_field(std::uint32_t address) {
    return *reinterpret_cast<T*>(server_zero_state_00760000 + (address - 0x00760000u));
}

template <class T>
T& byte_field(std::uint8_t* base, std::uint32_t offset) {
    return *reinterpret_cast<T*>(base + offset);
}

// server.exe 005D4070: read MIP texture width (+0x1C) and height (+0x20).
void read_server_texture_dimensions_005d4070(const void* image, std::int32_t* out_w,
                                             std::int32_t* out_h) {
    const auto* raw = static_cast<const std::uint8_t*>(image);
    *out_w = *reinterpret_cast<const std::int32_t*>(raw + 0x1c);
    *out_h = *reinterpret_cast<const std::int32_t*>(raw + 0x20);
}

// server.exe 005D4490: read STP image width and height from surface at +0x0C.
void read_server_stp_dimensions_005d4490(const void* stp, std::int32_t* out_w,
                                         std::int32_t* out_h) {
    const auto* const surface = *reinterpret_cast<const nr::graphics::PixelSurface* const*>(
        static_cast<const std::uint8_t*>(stp) + 0x0c);
    *out_w = surface->width;
    *out_h = surface->height;
}

// Unpack a PixelSurface into tightly packed 32-bit RGBA pixels (server.exe 005D4090 / 005D44B0).
std::int32_t unpack_server_surface_rgba(const nr::graphics::PixelSurface* surface,
                                        std::uint8_t* dst) {
    if (!surface || !surface->pixels || !dst)
        return 0;
    const auto width = surface->width;
    const auto height = surface->height;
    const auto pitch = static_cast<std::int32_t>(surface->stride);
    const auto* const src_base = static_cast<const std::uint8_t*>(surface->pixels);
    const auto fmt = surface->format;

    if (fmt == 10 || fmt == 11) {
        // DXT1 (format 10, 8 bytes/block) or DXT3/5 (format 11, 16 bytes/block).
        const auto block_bytes = (fmt == 10) ? 8 : 16;
        const auto blocks_x = (width + 3) / 4;
        const auto blocks_y = (height + 3) / 4;
        for (std::int32_t by = 0; by < blocks_y; ++by) {
            for (std::int32_t bx = 0; bx < blocks_x; ++bx) {
                const auto* blk = src_base + (by * blocks_x + bx) * block_bytes;
                const auto* cblk = (fmt == 10) ? blk : (blk + 8);
                const std::uint16_t c0 = static_cast<std::uint16_t>(cblk[0] | (cblk[1] << 8));
                const std::uint16_t c1 = static_cast<std::uint16_t>(cblk[2] | (cblk[3] << 8));
                std::uint8_t pal[4][4]{};
                pal[0][0] = static_cast<std::uint8_t>(((c0 >> 11) & 0x1f) * 255 / 31);
                pal[0][1] = static_cast<std::uint8_t>(((c0 >> 5) & 0x3f) * 255 / 63);
                pal[0][2] = static_cast<std::uint8_t>((c0 & 0x1f) * 255 / 31);
                pal[0][3] = 255;
                pal[1][0] = static_cast<std::uint8_t>(((c1 >> 11) & 0x1f) * 255 / 31);
                pal[1][1] = static_cast<std::uint8_t>(((c1 >> 5) & 0x3f) * 255 / 63);
                pal[1][2] = static_cast<std::uint8_t>((c1 & 0x1f) * 255 / 31);
                pal[1][3] = 255;
                if (fmt == 11 || c0 > c1) {
                    for (int ch = 0; ch < 3; ++ch) {
                        pal[2][ch] = static_cast<std::uint8_t>((2 * pal[0][ch] + pal[1][ch]) / 3);
                        pal[3][ch] = static_cast<std::uint8_t>((pal[0][ch] + 2 * pal[1][ch]) / 3);
                    }
                    pal[2][3] = 255;
                    pal[3][3] = 255;
                } else {
                    for (int ch = 0; ch < 3; ++ch)
                        pal[2][ch] = static_cast<std::uint8_t>((pal[0][ch] + pal[1][ch]) / 2);
                    pal[2][3] = 255;
                    pal[3][0] = pal[3][1] = pal[3][2] = pal[3][3] = 0;
                }
                const std::uint32_t bits = static_cast<std::uint32_t>(cblk[4]) |
                    (static_cast<std::uint32_t>(cblk[5]) << 8) |
                    (static_cast<std::uint32_t>(cblk[6]) << 16) |
                    (static_cast<std::uint32_t>(cblk[7]) << 24);
                for (int py = 0; py < 4; ++py) {
                    const auto y = by * 4 + py;
                    if (y >= height) continue;
                    for (int px = 0; px < 4; ++px) {
                        const auto x = bx * 4 + px;
                        if (x >= width) continue;
                        const auto idx = (bits >> ((py * 4 + px) * 2)) & 3u;
                        auto* out = dst + (y * width + x) * 4;
                        out[0] = pal[idx][0];
                        out[1] = pal[idx][1];
                        out[2] = pal[idx][2];
                        if (fmt == 11) {
                            const auto a4 = (blk[py * 2 + (px / 2)] >> ((px & 1) * 4)) & 0x0f;
                            out[3] = static_cast<std::uint8_t>(a4 * 17);
                        } else {
                            out[3] = pal[idx][3];
                        }
                    }
                }
            }
        }
        return 1;
    }

    for (std::int32_t y = 0; y < height; ++y) {
        const auto* row = src_base + y * pitch;
        auto* out = dst + y * width * 4;
        for (std::int32_t x = 0; x < width; ++x, out += 4) {
            switch (fmt) {
            case 3: // 24-bit BGR
                out[0] = row[x * 3 + 2];
                out[1] = row[x * 3 + 1];
                out[2] = row[x * 3 + 0];
                out[3] = 255;
                break;
            case 4: // 32-bit BGRA
                out[0] = row[x * 4 + 2];
                out[1] = row[x * 4 + 1];
                out[2] = row[x * 4 + 0];
                out[3] = row[x * 4 + 3];
                break;
            case 5: { // 16-bit RGB565
                const auto v = *reinterpret_cast<const std::uint16_t*>(row + x * 2);
                out[0] = static_cast<std::uint8_t>(((v >> 11) & 0x1f) * 255 / 31);
                out[1] = static_cast<std::uint8_t>(((v >> 5) & 0x3f) * 255 / 63);
                out[2] = static_cast<std::uint8_t>((v & 0x1f) * 255 / 31);
                out[3] = 255;
                break;
            }
            case 6: // 24-bit RGB
                out[0] = row[x * 3 + 0];
                out[1] = row[x * 3 + 1];
                out[2] = row[x * 3 + 2];
                out[3] = 255;
                break;
            case 7: // 32-bit RGBA
                out[0] = row[x * 4 + 0];
                out[1] = row[x * 4 + 1];
                out[2] = row[x * 4 + 2];
                out[3] = row[x * 4 + 3];
                break;
            case 8: { // 16-bit ARGB1555
                const auto v = *reinterpret_cast<const std::uint16_t*>(row + x * 2);
                out[0] = static_cast<std::uint8_t>(((v >> 10) & 0x1f) * 255 / 31);
                out[1] = static_cast<std::uint8_t>(((v >> 5) & 0x1f) * 255 / 31);
                out[2] = static_cast<std::uint8_t>((v & 0x1f) * 255 / 31);
                out[3] = (v & 0x8000u) ? 255 : 0;
                break;
            }
            case 9: { // 16-bit ARGB4444
                const auto v = *reinterpret_cast<const std::uint16_t*>(row + x * 2);
                out[0] = static_cast<std::uint8_t>(((v >> 8) & 0x0f) * 17);
                out[1] = static_cast<std::uint8_t>(((v >> 4) & 0x0f) * 17);
                out[2] = static_cast<std::uint8_t>((v & 0x0f) * 17);
                out[3] = static_cast<std::uint8_t>(((v >> 12) & 0x0f) * 17);
                break;
            }
            default: // 8-bit luminance fallback
                out[0] = out[1] = out[2] = row[x];
                out[3] = 255;
                break;
            }
        }
    }
    return 1;
}

// server.exe 005D4090: read base level surface of a MIP TextureImage into 32-bit RGBA.
std::int32_t read_server_texture_pixels_005d4090(const void* image, std::uint8_t* dst) {
    const auto* const* surfaces = *reinterpret_cast<const nr::graphics::PixelSurface* const* const*>(
        static_cast<const std::uint8_t*>(image) + 0x30);
    if (!surfaces || !surfaces[0])
        return 0;
    return unpack_server_surface_rgba(surfaces[0], dst);
}

// server.exe 005D44B0: read STP image surface into 32-bit RGBA.
std::int32_t read_server_stp_pixels_005d44b0(const void* stp, std::uint8_t* dst) {
    const auto* const surface = *reinterpret_cast<const nr::graphics::PixelSurface* const*>(
        static_cast<const std::uint8_t*>(stp) + 0x0c);
    return unpack_server_surface_rgba(surface, dst);
}

// server.exe 00429080: alpha-blend one digit glyph from atlas onto destination RGBA buffer.
void blend_server_glyph_00429080(std::uint8_t* dst, std::int32_t x_step, std::int32_t y_step,
                                 const std::uint8_t* src, std::int32_t glyph_w,
                                 std::int32_t glyph_h, std::int32_t atlas_w) {
    for (std::int32_t y = 0; y < glyph_h; ++y) {
        auto* row_dst = dst + y * y_step * 4;
        const auto* row_src = src + y * atlas_w * 4;
        for (std::int32_t x = 0; x < glyph_w; ++x) {
            const auto alpha = row_src[x * 4 + 3];
            if (alpha != 0) {
                const auto inv = 255u - alpha;
                auto* p = row_dst + x * x_step * 4;
                p[0] = static_cast<std::uint8_t>((row_src[x * 4 + 0] * alpha + p[0] * inv) / 255u);
                p[1] = static_cast<std::uint8_t>((row_src[x * 4 + 1] * alpha + p[1] * inv) / 255u);
                p[2] = static_cast<std::uint8_t>((row_src[x * 4 + 2] * alpha + p[2] * inv) / 255u);
            }
        }
    }
}

// server.exe 00428E20 (598 bytes): composite car number glyphs from STP atlas onto RGBA buffer.
void compose_server_stp_glyphs_00428e20(std::uint8_t* dst, std::int32_t dst_w, std::int32_t,
                                        const void* atlas_stp, std::int32_t x, std::int32_t y,
                                        std::int32_t rotation_deg, std::int32_t encoded_number) {
    static const char* const digit_formats[4] = {"%d", "%d", "%02d", "%03d"};
    char digits[16]{};
    const std::int32_t width_code = encoded_number / 1000;
    const std::int32_t number_val = encoded_number - width_code * 1000;
    if (width_code >= 0 && width_code <= 3 && number_val >= 0 && number_val <= 999)
        format_006c4a91(digits, digit_formats[width_code], number_val);

    const char* cursor = digits;
    while (*cursor != '\0' && (*cursor < '0' || *cursor > '9'))
        ++cursor;
    std::int32_t digit_count = 0;
    while (cursor[digit_count] >= '0' && cursor[digit_count] <= '9')
        ++digit_count;

    std::int32_t atlas_w = 0, atlas_h = 0;
    read_server_stp_dimensions_005d4490(atlas_stp, &atlas_w, &atlas_h);
    const std::int32_t glyph_w = atlas_w / 10;
    void* atlas_buf = nullptr;
    if (!::_memAlloc(&atlas_buf, static_cast<std::uint32_t>(atlas_w * atlas_h * 4)) || !atlas_buf)
        return;

    auto* const atlas_pixels = static_cast<std::uint8_t*>(atlas_buf);
    if (read_server_stp_pixels_005d44b0(atlas_stp, atlas_pixels) == 1) {
        std::uint8_t* origin = dst + (y * dst_w + x) * 4;
        std::int32_t x_step = 0, y_step = 0;
        bool valid_rot = true;
        if (rotation_deg == 0) {
            x_step = 1;
            y_step = dst_w;
        } else if (rotation_deg == 90) {
            x_step = dst_w;
            y_step = -1;
            origin += (atlas_h - 1) * 4;
        } else if (rotation_deg == 180) {
            x_step = -1;
            y_step = -dst_w;
            origin += ((atlas_h - 1) * dst_w + glyph_w * 3 - 1) * 4;
        } else if (rotation_deg == 270) {
            x_step = -dst_w;
            y_step = 1;
            origin += ((glyph_w * 3 - 1) * dst_w) * 4;
        } else {
            valid_rot = false;
        }

        if (valid_rot && digit_count > 0) {
            const std::int32_t pad = ((3 - digit_count) * glyph_w) / 2;
            std::uint8_t* pen = origin + pad * x_step * 4;
            for (std::int32_t i = 0; i < digit_count; ++i) {
                const std::int32_t d = cursor[i] - '0';
                blend_server_glyph_00429080(pen, x_step, y_step,
                                            atlas_pixels + d * glyph_w * 4,
                                            glyph_w, atlas_h, atlas_w);
                pen += glyph_w * x_step * 4;
            }
        }
    }
    ::_memFree(atlas_buf);
}

// server.exe 005D4660: construct a Server TextureImage (vtable 006F75D8) from 32-bit RGBA pixels.
std::int32_t create_server_foreground_texture_005d4660(
    void** out_image, std::int32_t width, std::int32_t height,
    std::int32_t src_pitch, const std::uint8_t* src_pixels) {
    *out_image = nullptr;
    void* surface_mem = nullptr;
    if (!::_memAlloc(&surface_mem, sizeof(nr::graphics::PixelSurface)) || !surface_mem)
        return 0;
    auto* const surface = static_cast<nr::graphics::PixelSurface*>(surface_mem);
    std::memset(surface, 0, sizeof(*surface));
    const std::uint32_t pitch = static_cast<std::uint32_t>(width) * 4u;
    const std::uint32_t alloc_bytes = pitch * static_cast<std::uint32_t>(height);
    void* pixel_mem = nullptr;
    if (!::_memAlloc(&pixel_mem, alloc_bytes) || !pixel_mem) {
        ::_memFree(surface_mem);
        return 0;
    }
    surface->format = 7; // 32-bit RGBA
    surface->width = width;
    surface->height = height;
    surface->stride = pitch;
    surface->pixels = static_cast<std::uint8_t*>(pixel_mem);
    surface->allocation_size = alloc_bytes;
    startup_surface_bytes_00f6d8f4 += alloc_bytes;
    for (std::int32_t row = 0; row < height; ++row) {
        std::memcpy(static_cast<std::uint8_t*>(pixel_mem) + row * pitch,
                    src_pixels + row * src_pitch, pitch);
    }

    void* surfaces_mem = nullptr;
    void* image_mem = nullptr;
    if (!::_memAlloc(&surfaces_mem, sizeof(void*)) || !surfaces_mem ||
        !::_memAlloc(&image_mem, 0x38) || !image_mem) {
        if (surfaces_mem) ::_memFree(surfaces_mem);
        if (image_mem) ::_memFree(image_mem);
        startup_surface_bytes_00f6d8f4 -= alloc_bytes;
        ::_memFree(pixel_mem);
        ::_memFree(surface_mem);
        return 0;
    }

    *static_cast<nr::graphics::PixelSurface**>(surfaces_mem) = surface;
    auto* const raw = static_cast<std::uint8_t*>(image_mem);
    std::memset(raw, 0, 0x38);
    byte_field<void*>(raw, 0x00) = texture_image_table_006f75d8;
    byte_field<std::uint32_t>(raw, 0x04) = 1;
    byte_field<std::int32_t>(raw, 0x1c) = width;
    byte_field<std::int32_t>(raw, 0x20) = height;
    byte_field<std::uint16_t>(raw, 0x24) = 1;
    byte_field<std::uint16_t>(raw, 0x26) = 1;
    byte_field<std::uint32_t>(raw, 0x28) = 1;
    byte_field<void*>(raw, 0x30) = surfaces_mem;
    *out_image = image_mem;
    return 1;
}

// server.exe 0056BCF0: change working directory to <home>\<series_root>\<series_dir>\cars.
bool enter_series_cars_directory_0056bcf0() {
    char path[0x404];
    format_006c4a91(path, "%s\\%s\\%s\\%s", ::fileGetHomeDir(),
                    series_root_0056bb30(), series_directory_0056bbd0(-1), "cars");
    return ::fileChDir(path) != 0;
}

// server.exe 004FE910: retain and bind a loaded ProfileCar paint image.
void* bind_profile_paint_004fe910(core::ProfileCar* car) {
    void* const source = byte_field<void*>(reinterpret_cast<std::uint8_t*>(car), 0x1a1);
    if (!source)
        return nullptr;
    retain_graphics_object_005d3960(source);
    void* bound = nullptr;
    if (!bind_texture_image_005d34e0(source, &bound, 1))
        return nullptr;
    return bound;
}

// server.exe 004FE990: retain and bind a loaded ProfileCar crew image.
void* bind_profile_crew_004fe990(core::ProfileCar* car) {
    auto* const raw = reinterpret_cast<std::uint8_t*>(car);
    void* const source = byte_field<void*>(raw, 0x1a5);
    if (!source)
        return nullptr;
    retain_graphics_object_005d3960(source);
    void* bound = nullptr;
    if (!bind_texture_image_005d34e0(source, &bound, byte_field<std::uint8_t>(raw, 0x1aa)))
        return nullptr;
    return bound;
}

// server.exe 004289B0: capture primary driver view from class model bank (0087176C).
void* capture_primary_driver_view_004289b0(std::uint8_t*, std::uint8_t* class_view) {
    const auto class_index = byte_field<std::uint32_t>(class_view, 8);
    void* const owner = server_field<void*>(0x0087176cu + class_index * 0xe00u);
    void* captured = nullptr;
    using Capture = void(__thiscall*)(void*, void**);
    (*reinterpret_cast<Capture* const*>(owner))[2](owner, &captured);
    return captured;
}

// server.exe 004289E0: capture secondary driver view from class model bank (00871770).
void* capture_secondary_driver_view_004289e0(std::uint8_t*, std::uint8_t* class_view) {
    const auto class_index = byte_field<std::uint32_t>(class_view, 8);
    void* const owner = server_field<void*>(0x00871770u + class_index * 0xe00u);
    if (!owner)
        return nullptr;
    void* captured = nullptr;
    using Capture = void(__thiscall*)(void*, void**);
    (*reinterpret_cast<Capture* const*>(owner))[2](owner, &captured);
    return captured;
}

// server.exe 00428BE0: compose fallback numbered paint texture or retain class default paint.
void* bind_foreground_fallback_paint_00428be0(std::uint8_t* driver, std::uint8_t* class_view) {
    const auto class_index = byte_field<std::uint32_t>(class_view, 8);
    if (class_index == 0)
        return nullptr;

    const auto make_index = byte_field<std::uint32_t>(class_view, 4);
    const auto number = byte_field<std::int32_t>(driver, 0x9c);
    const auto slot = (static_cast<std::uint32_t>(number) & 1u) + make_index * 2u;
    void* base_tex = server_field<void*>(0x00871730u + slot * 4u);
    if (!base_tex)
        base_tex = server_field<void*>(0x00871730u + (slot ^ 1u) * 4u);
    if (!base_tex)
        base_tex = server_field<void*>(0x00871730u);

    void* const atlas_roof = server_field<void*>(0x00875d80u);
    void* const atlas_side = server_field<void*>(0x00875d84u);
    void* const atlas_front = server_field<void*>(0x00875d88u);
    void* const atlas_rear = server_field<void*>(0x00875d8cu);

    if (base_tex && atlas_roof && atlas_side && atlas_front && atlas_rear) {
        std::int32_t width = 0, height = 0;
        read_server_texture_dimensions_005d4070(base_tex, &width, &height);
        void* scratch = nullptr;
        if (::_memAlloc(&scratch, static_cast<std::uint32_t>(width * height * 4)) && scratch) {
            auto* const pixels = static_cast<std::uint8_t*>(scratch);
            if (read_server_texture_pixels_005d4090(base_tex, pixels) == 1) {
                compose_server_stp_glyphs_00428e20(pixels, width, height, atlas_roof, 0xbf, 0x112, 0xb4, number);
                compose_server_stp_glyphs_00428e20(pixels, width, height, atlas_front, 0x03, 0x0e, 0x00, number);
                compose_server_stp_glyphs_00428e20(pixels, width, height, atlas_rear, 0x1d3, 0x25, 0x00, number);
                compose_server_stp_glyphs_00428e20(pixels, width, height, atlas_side, 0xcc, 0x1aa, 0x00, number);
                compose_server_stp_glyphs_00428e20(pixels, width, height, atlas_side, 0xcc, 0x84, 0xb4, number);
                void* created = nullptr;
                if (create_server_foreground_texture_005d4660(&created, width, height, width * 4, pixels)) {
                    ::_memFree(scratch);
                    void* bound = nullptr;
                    if (bind_texture_image_005d34e0(created, &bound, 1))
                        return bound;
                } else {
                    ::_memFree(scratch);
                }
            }
        }
    }

    auto& class_paint = server_field<void*>(0x00871780u + class_index * 0xe00u);
    using Retain = void(__thiscall*)(void*);
    (*reinterpret_cast<Retain* const*>(class_paint))[0](class_paint);
    return class_paint;
}

// server.exe 00429200: compose fallback numbered crew texture or retain shared crew texture.
void* bind_foreground_fallback_crew_00429200(std::uint8_t* driver, std::uint8_t* class_view) {
    const auto class_index = byte_field<std::uint32_t>(class_view, 8);
    if (class_index == 0)
        return nullptr;

    const auto make_index = byte_field<std::uint32_t>(class_view, 4);
    const auto number = byte_field<std::int32_t>(driver, 0x9c);
    const auto slot = (static_cast<std::uint32_t>(number) & 1u) + make_index * 2u;
    void* base_tex = server_field<void*>(0x008716f8u + slot * 4u);
    if (!base_tex)
        base_tex = server_field<void*>(0x00871730u + (slot ^ 1u) * 4u);
    if (!base_tex)
        base_tex = server_field<void*>(0x00871730u);

    void* const atlas_side = server_field<void*>(0x00875d84u);
    if (base_tex && atlas_side) {
        std::int32_t width = 0, height = 0;
        read_server_texture_dimensions_005d4070(base_tex, &width, &height);
        void* scratch = nullptr;
        if (::_memAlloc(&scratch, static_cast<std::uint32_t>(width * height * 4)) && scratch) {
            auto* const pixels = static_cast<std::uint8_t*>(scratch);
            if (read_server_texture_pixels_005d4090(base_tex, pixels) == 1) {
                compose_server_stp_glyphs_00428e20(pixels, width, height, atlas_side, 0x194, 0x131, 0x00, number);
                void* created = nullptr;
                if (create_server_foreground_texture_005d4660(&created, width, height, width * 4, pixels)) {
                    ::_memFree(scratch);
                    void* bound = nullptr;
                    if (bind_texture_image_005d34e0(created, &bound, 1))
                        return bound;
                } else {
                    ::_memFree(scratch);
                }
            }
        }
    }

    // server.exe 00525580 reads [0x00BD68DC].
    void* const shared_crew = server_field<void*>(0x00bd68dcu);
    if (shared_crew) {
        using Retain = void(__thiscall*)(void*);
        (*reinterpret_cast<Retain* const*>(shared_crew))[0](shared_crew);
    }
    return shared_crew;
}

} // namespace

// server.exe 00428A20 (436 bytes): load foreground paint, crew, and driver view objects.
void __cdecl load_foreground_driver_objects_00428a20(
    std::uint8_t* out_primary_view, std::uint8_t* out_secondary_view,
    std::uint8_t* out_paint, std::uint8_t* out_crew,
    std::uint8_t* driver, std::uint8_t* class_view) {
    byte_field<void*>(out_primary_view, 0) = nullptr;
    byte_field<void*>(out_secondary_view, 0) = nullptr;
    byte_field<void*>(out_crew, 0) = nullptr;
    byte_field<void*>(out_paint, 0) = nullptr;

    const char* const filename = reinterpret_cast<const char*>(driver + 0x70);
    if (filename[0] != '\0') {
        core::ProfileCar car{};
        auto* const raw = reinterpret_cast<std::uint8_t*>(&car);
        byte_field<std::int32_t>(raw, 0xdd) = -1;
        byte_field<std::uint8_t>(raw, 0x1aa) = 1;
        car.reset_metadata_004fea10();
        if (enter_series_cars_directory_0056bcf0()) {
            const auto is_selected =
                (byte_field<std::uint32_t>(driver, 0xa8) == selected_model_index_0055a610()) ? 1 : 0;
            load_profile_car_004fdd90(&car, nullptr, filename, 0x32u, 0, is_selected);
            if (byte_field<std::uint32_t>(raw, 0xd5) == byte_field<std::uint32_t>(driver, 0x94) &&
                byte_field<std::uint32_t>(raw, 0xdd) == byte_field<std::uint32_t>(driver, 0x9c) &&
                byte_field<void*>(raw, 0x1a1) != nullptr) {
                byte_field<void*>(out_paint, 0) = bind_profile_paint_004fe910(&car);
                if (byte_field<void*>(raw, 0x1a5) != nullptr)
                    byte_field<void*>(out_crew, 0) = bind_profile_crew_004fe990(&car);
                else
                    byte_field<void*>(out_crew, 0) = nullptr;
            }
        }
        car.clear_004fdf30(0x3f);
    }

    if (byte_field<std::uint32_t>(driver, 0x94) != 0) {
        if (byte_field<void*>(out_paint, 0) == nullptr)
            byte_field<void*>(out_paint, 0) = bind_foreground_fallback_paint_00428be0(driver, class_view);
        if (byte_field<void*>(out_crew, 0) == nullptr)
            byte_field<void*>(out_crew, 0) = bind_foreground_fallback_crew_00429200(driver, class_view);
    }

    byte_field<void*>(out_primary_view, 0) = capture_primary_driver_view_004289b0(driver, class_view);
    byte_field<void*>(out_secondary_view, 0) = capture_secondary_driver_view_004289e0(driver, class_view);
}

} // namespace nr2003::server
