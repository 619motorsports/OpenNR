#include "../platform/ptr32.h"
#include "main_model_draw_dependencies.h"
#include "core/crt_startup.h"

namespace {
using Word = std::uint32_t;
using ListenerVector = std::array<float, 3>;
using ListenerBank = std::array<ListenerVector, 41>;

constexpr ListenerBank listener_positions(ListenerVector backfire) {
    ListenerBank positions{};
    positions[6] = {1.0f, 0.0f, 0.0f};
    positions[8] = {0.2f, 0.0f, -0.5f};
    for (unsigned kind = 32; kind < 40; ++kind) positions[kind] = backfire;
    return positions;
}

constexpr std::array<void*, 41> listener_routes(ListenerBank& positions) {
    std::array<void*, 41> routes{};
    routes[6] = positions[6].data();
    routes[8] = positions[8].data();
    for (unsigned kind = 32; kind < 40; ++kind) routes[kind] = positions[kind].data();
    return routes;
}

constexpr std::array<Word, 41> draw_kind_modes() {
    std::array<Word, 41> modes{};
    for (unsigned kind = 0; kind < modes.size(); ++kind)
        modes[kind] = kind < 6 ? 5 : (kind >= 32 && kind < 40 ? 1 : 6);
    return modes;
}

// CRT row 2191: Main 0051C230 / Server 0051BD40 write these DWORDs in order.
void initialize_model_draw_state(void* state) {
    auto* const bytes = static_cast<std::uint8_t*>(state);
    const auto store = [bytes](unsigned offset, Word value) {
        *reinterpret_cast<volatile Word*>(bytes + offset) = value;
    };
    store(0x00, 0);
    store(0x04, 0);
    store(0x08, 0xbf800000u);
    store(0x0c, 1);
    store(0x10, 0);
    store(0x14, 0);
    store(0x18, 0);
    store(0x1c, 0);
    store(0x20, 0);
    store(0x24, 0);
    store(0x28, 0);
    store(0x2c, 0);
}

}

#if defined(NR2003_SERVER_FOREGROUND)
#include "main_model_render_selection.h"
#include "menus/audio_channel_reconcile.h"

#include <cstring>

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern void* sound_bank_resources_00c0057c[5];
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);

namespace {
auto* cell(Word address) { return server_zero_state_00760000 + (address - 0x760000u); }

#pragma pack(push, 1)
template<class T>
struct Unaligned { T value; };
#pragma pack(pop)

template<class T = Word>
T field(const void* address) {
    return static_cast<const volatile Unaligned<T>*>(address)->value;
}

ListenerBank listener_positions_0074bbd0 = listener_positions({-1.0f, 0.45f, -0.8f});
ListenerBank listener_positions_0074be68 = listener_positions({-1.5f, 1.45f, -0.8f});
auto model_listener_sources_0074c058 = listener_routes(listener_positions_0074be68);

// 00556D70 jumps to the live mode read at 004EF890.
__declspec(noinline) int model_listener_mode_00556d70() {
    return static_cast<const volatile std::int32_t&>(listener_mode_00747498);
}

void __cdecl finish_model_draw_state_0051bdd0() {}
}

std::array<void*, 41> model_listener_sources_0074bdc0 = listener_routes(listener_positions_0074bbd0);
std::array<Word, 41> model_draw_kind_modes_0074baf0 = draw_kind_modes();
std::uint8_t model_draw_kind_spatial_0074bb94[41]{0, 0, 0, 0, 0, 0, 1};
float model_draw_listener_vector_0074bbc0[3]{1.0f, 0.0f, 0.0f};
const float model_draw_pitch_scale_006f4e30 = 0x1.fdb974p-8f;
const float model_draw_trigger_scale_006f4e34 = 0x1.069068p-2f;

Word __cdecl selected_model_index_0055a610() { return field(cell(0xc05996)); }

Word __cdecl is_selected_model_0055a620(Word index) {
    return field(cell(0xc05996)) == index;
}

// 00562A80 uses a 0x15B8-byte stride with 32-bit address wrap.
void* __cdecl model_render_record_00562a80(Word index) {
    return reinterpret_cast<void*>(nr::platform::ptr_to_u32(cell(0xc110a0)) + index * 0x15b8u);
}

void* __cdecl active_model_transition_0055a120() { return cell(0xc05a47); }
void* __cdecl replay_model_transition_00502f80() { return cell(0xb8d62d); }

Word __cdecl recording_model_ready_00500310() {
    return field<std::uint8_t>(cell(0xb8e1cc)) != 0 && field(cell(0xb6fe20)) != 0;
}

Word __cdecl recording_model_active_00501f70() {
    return recording_model_ready_00500310() && field(cell(0xb8d60a)) != 0;
}

Word __cdecl model_draw_suppressed_00501f90() {
    return recording_model_active_00501f70() && field<std::uint8_t>(cell(0xb8d623)) != 0;
}

Word __cdecl model_camera_kind_0056b580(std::int32_t kind) { return kind >= 1 && kind <= 3; }
Word __cdecl model_camera_kind_thunk_0056b5a0(std::int32_t kind) { return model_camera_kind_0056b580(kind); }

void* __cdecl model_draw_state_0051bde0() { return cell(0xbce7d0); }

void __cdecl cpp_initializer_0051bd30() {
    initialize_model_draw_state(model_draw_state_0051bde0());
    register_exit_006c4a50(finish_model_draw_state_0051bdd0);
}

// 00548510 reads the selector after the model's packet callback.
Word __cdecl model_draw_feature_00548510(Word volatile selector) {
    auto* const model = model_render_record_00562a80(selected_model_index_0055a610());
    using ReadPacket = Word (__thiscall*)(void*);
    const ReadPacket* methods;
    std::memcpy(&methods, model, sizeof methods);
    const Word packet = methods[1](model);
    const Word index = selector;
    if (index == 1 || index > 8) return packet & 0xffffff00u;
    const Word bit = index ? index - 1 : 0;
    return (field<std::uint8_t>(reinterpret_cast<void*>(packet + 14)) & (1u << bit)) != 0;
}

void* __cdecl model_sample_resource_00556930(Word index) {
    return field<void*>(sound_bank_resources_00c0057c + index);
}

// 005563C0 reads the selector after choosing the live listener mode.
void* __cdecl model_listener_source_005563c0(Word volatile index) {
    const auto& routes = model_listener_mode_00556d70() == 2
        ? model_listener_sources_0074c058 : model_listener_sources_0074bdc0;
    return field<void*>(&routes[index]);
}

// 00562DD0 uses kind six for a negative selector.
Word __cdecl model_voice_kind_00562dd0(void*, std::int32_t index) {
    constexpr Word kinds_006f4da4[]{6, 5, 4, 7, 1, 0, 0, 0};
    return index < 0 ? 6 : kinds_006f4da4[index];
}
}

#else

#include "core/game_server_session_transition.h"
#include "menus/audio_backend_dispatch.h"
#include "menus/startup_audio.h"
#include "network/recording_lifecycle.h"
#include "physics/pit_lane_query.h"

#include <cstring>

namespace nr2003::graphics {
namespace {
using U=std::uint32_t;
static volatile U& word(U p) {return *reinterpret_cast<volatile U*>(p);}
}

// Main 0074CB68 and 0074CE00 hold distinct listener banks.
namespace {
ListenerBank listener_positions_0074cb68 = listener_positions({-1.0f, 0.45f, -0.8f});
ListenerBank listener_positions_0074ce00 = listener_positions({-1.5f, 1.45f, -0.8f});
auto model_listener_sources_0074cff0 = listener_routes(listener_positions_0074ce00);
constexpr Word model_voice_kinds_006f5da4[]{6, 5, 4, 7, 1, 0, 0, 0};
}

std::array<void*, 41> model_listener_sources_0074cd58 = listener_routes(listener_positions_0074cb68);
std::array<Word, 41> model_draw_kind_modes_0074ca88 = draw_kind_modes();
std::uint8_t model_draw_kind_spatial_0074cb2c[41]{0, 0, 0, 0, 0, 0, 1};
float model_draw_listener_vector_0074cb58[3]{1.0f, 0.0f, 0.0f};

// Main 00502480, 27 bytes. The native caller consumes the low byte of the first result.
U __cdecl model_draw_suppressed_00502480() {
    if(static_cast<std::uint8_t>(nr::physics::check_default_model_00502460())==0) return 0;
    return *reinterpret_cast<const volatile std::uint8_t*>(network::recording_pending_00b8e5b3) != 0;
}
// Main 0051C2D0, 6 bytes. This is a view; its complete storage extent is not established.
void* __cdecl model_draw_state_0051c2d0() {return model_draw_state_00bcf760;}
// Main 00548A00, 115 bytes. Invalid selectors clear AL and retain the pointer's upper bits.
U __cdecl model_draw_feature_00548a00(U volatile index) {
    const U model=nr2003::core::selected_server_model_0055ab00();
    auto* object = nr2003::core::server_model_interface_00562f70(model);
    using ReadPacket = U (__thiscall*)(void*);
    const ReadPacket* methods;
    std::memcpy(&methods, object, sizeof methods);
    const U packet = methods[1](object);
    const U selector=index;
    if(selector>8||selector==1) return packet&0xFFFFFF00u;
    const U shift=selector?selector-1:0;
    return (*reinterpret_cast<volatile std::uint8_t*>(packet+14)&(1u<<shift))!=0;
}
// Main 005568B0, 34 bytes. Read the selector after the listener-mode call.
void* __cdecl model_listener_source_005568b0(U volatile index) {
    const std::int32_t mode=model_listener_mode_00557260();
    const auto& routes = mode == 2 ? model_listener_sources_0074cff0 : model_listener_sources_0074cd58;
    const U table = nr::platform::ptr_to_u32(routes.data());
    return reinterpret_cast<void*>(word(table+index*4));
}
// Main 00556E20, 12 bytes.
void* __cdecl model_sample_resource_00556e20(U index) {
    return reinterpret_cast<void*>(word(nr::platform::ptr_to_u32(nr2003::menus::sound_bank_resources_00c0150c)+index*4));
}
// Main 005632C0, 22 bytes. Negative selectors use kind six.
U __cdecl model_voice_kind_005632c0(void*,std::int32_t index) {
    return index<0?6:word(nr::platform::ptr_to_u32(model_voice_kinds_006f5da4)+static_cast<U>(index)*4);
}
// Main 0056BA70, 23 bytes.
U __cdecl model_camera_kind_0056ba70(std::int32_t value) {return value>=1&&value<=3;}
// Main 0056BA90, 5 bytes.
U __cdecl model_camera_kind_thunk_0056ba90(std::int32_t kind) { return model_camera_kind_0056ba70(kind); }
// Main 00557260, 5 bytes. Use the existing listener-mode provider.
std::int32_t __cdecl model_listener_mode_00557260() { return nr2003::menus::current_listener_mode_004efd80(); }
}

namespace nr2003::core {
namespace {
void __cdecl finish_model_draw_state_0051c2c0() {}
}

void __cdecl cpp_initializer_0051c220() {
    initialize_model_draw_state(graphics::model_draw_state_0051c2d0());
    register_exit_006c4f40(finish_model_draw_state_0051c2c0);
}
}
#endif
