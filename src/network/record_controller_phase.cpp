#include "record_controller_phase.h"
#include "record_bank_trim_callers.h"

namespace {
#pragma pack(push, 1)
struct ControllerPhaseWord { volatile std::uint32_t value; };
#pragma pack(pop)
static_assert(sizeof(ControllerPhaseWord) == 4 && alignof(ControllerPhaseWord) == 1);
}

#if !defined(NR2003_SERVER_FOREGROUND)
#include "record_controller.h"
#include "record_controller_finish.h"
#include "session_activation.h"
#include "communication.h"
#include "context_protocol.h"
#include "record_bank_queries.h"
#include "record_bank_validation.h"
#include "recording_playback_results.h"
#include "recording_events.h"
#include "session_transfer_match.h"
#include "session_transfer_submit.h"
#include "core/background_configuration_file.h"
#include "core/game_background.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_track_updates.h"
#include "physics/pit_lane_query.h"
#include "physics/track_material_profile.h"
#include "physics/track_startup.h"
#include <cstring>
#include <intrin.h>

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
std::int32_t __cdecl background_session_row_0055a6b0();
std::int32_t __cdecl background_track_key_0055a6f0();
extern std::uint8_t primary_session_mode_00c08198;
extern std::uint8_t primary_session_pending_00c08199;

// Main 00540630. The last four words are read again after the model notice.
__declspec(noinline) void __fastcall receive_record_controller_model_00540630(
    std::uint8_t* outer, void*, const void*) {
    const auto track = static_cast<std::uint32_t>(background_track_key_0055a6f0());
    auto* payload = static_cast<const std::uint8_t* const volatile*>(
        _AddressOfReturnAddress())[1];
    if (network::recording_word(payload) != track) return;
    const auto session = network::selected_recorded_session_00567260();
    const auto index = static_cast<std::int32_t>(network::recording_word(payload + 4) << 4) >> 4;
    if (static_cast<std::uint32_t>(index) != session) return;
    const auto row = static_cast<std::uint32_t>(background_session_row_0055a6b0()); // 00567270
    if (network::recording_word(payload + 4) >> 28 != row) return;

    payload += 8;
    std::uint32_t expanded[26];
    reinterpret_cast<ServerSessionPacket*>(expanded)->copy_0054b3e0(payload);
    auto* const model = server_model_interface_00562f70(network::recording_word(expanded) & 0x7fu);
    auto* const packet = server_model_packet_00592db0(model);
    __movsd(reinterpret_cast<unsigned long*>(packet),
            reinterpret_cast<const unsigned long*>(expanded), 26);
    network::publish_record_controller_model_00592dc0(model, 1);

    for (std::uint32_t offset = 0; offset != 12; offset += 4)
        network::recording_word(outer + 0x440 + offset) = network::recording_word(payload + offset);
    const auto last = network::recording_word(payload + 12);
    static_cast<volatile std::uint8_t*>(outer)[0x43f] = 0;
    network::recording_word(outer + 0x44c) = last;
}
}

namespace nr2003::network {

namespace {
using Byte = std::uint8_t;
using Half = std::uint16_t;
using Word = std::uint32_t;
using core::background_detail::background_field;

Byte* main_cell(Word address) {
    return core::main_zero_state_00761000 + (address - 0x00761000);
}

// Main 00540220 rounds the difference to binary32 before testing the limit.
__declspec(noinline) bool reaches_limit(float previous, float incoming, float limit) {
    const volatile float difference = incoming - previous;
    float magnitude = difference;
    Word bits;
    std::memcpy(&bits, &magnitude, sizeof bits);
    bits &= 0x7fffffffu;
    std::memcpy(&magnitude, &bits, sizeof magnitude);
    return magnitude >= limit;
}
}

// Main 0053FD70. Some changes update the track but do not report a mismatch.
__declspec(noinline) Word __fastcall compare_record_controller_track_0053fd70(
    Byte*, void*, Word* messages, Byte* previous, Byte* incoming, Byte apply) {
    using namespace nr::physics;
    const auto* const first = messages;
    const auto changed_words = [&](unsigned offset, unsigned count) {
        for (unsigned i = 0; i != count; ++i, offset += 4) {
            if (background_field<Word>(previous, offset) != background_field<Word>(incoming, offset)) return true;
        }
        return false;
    };
    const auto changed_float = [&](unsigned offset) {
        const auto before = background_field<float>(previous, offset);
        const auto after = background_field<float>(incoming, offset);
        // The stock comparison skips both equal and unordered values.
        return before < after || after < before;
    };
    const auto limit_at = [&](unsigned offset, float limit) {
        return reaches_limit(background_field<float>(previous, offset), background_field<float>(incoming, offset), limit);
    };
    const auto copy_to = [&](unsigned offset, Word address) {
        background_field<Word>(main_cell(address), 0) = background_field<Word>(incoming, offset);
    };

    if (background_field<Half>(previous, 0xd4) != background_field<Half>(incoming, 0xd4)) *messages++ = 0x83e;
    for (unsigned i = 0; i != 3; ++i) {
        if (changed_words(4 * i, 1)) *messages++ = 0x83f + i;
    }
    if (changed_float(0xc)) {
        if (apply) copy_to(0xc, 0x00bdc4d0);
        *messages++ = 0x848;
    }
    if (changed_float(0x10)) {
        if (apply) copy_to(0x10, 0x00bdbcf8);
        if (limit_at(0x10, 0x1.9bc646p-10f)) *messages++ = 0x84e;
    }
    if (changed_float(0x14) && apply) copy_to(0x14, 0x00bdbd04);
    if (changed_words(0x18, 24)) {
        if (apply) write_track_material_record_00510040(incoming + 0x18);
        constexpr float limit = 0x1.0624dep-11f;
        bool mismatch = false;
        for (unsigned offset = 0x18; offset != 0x68 && !mismatch; offset += 4) mismatch = limit_at(offset, limit);
        for (unsigned offset = 0x68; offset != 0x78; offset += 4) mismatch |= limit_at(offset, limit);
        if (mismatch) *messages++ = 0x849;
    }
    if (changed_words(0x78, 7) && apply) {
        for (unsigned i = 0; i != 7; ++i) copy_to(0x78 + i * 4, 0x00bddd24 + i * 4);
    }

    bool lane_mismatch = false;
    auto& lanes = pit_lane_map_00bdbd98;
    unsigned base = 0x94;
    for (std::int32_t index = 0; index < lanes.count_00536160(); ++index, base += 0x1c) {
        const auto segment = [&] { return reinterpret_cast<Byte*>(lanes.segment_00536260(index)); };
        if (changed_float(base)) {
            lane_mismatch |= reaches_limit(background_field<float>(segment(), 0x2b),
                background_field<float>(incoming, base), 0.1f);
            if (apply) background_field<Word>(segment(), 0x2b) = background_field<Word>(incoming, base);
        }
        for (unsigned i = 0; i != 2; ++i) {
            const auto value = background_field<Word>(incoming, base + 4 + 4 * i);
            if (background_field<Word>(previous, base + 4 + 4 * i) == value) continue;
            lane_mismatch = true;
            if (apply) background_field<Byte>(segment(), 8 + i) = value != 0;
        }
        for (unsigned i = 0; i != 4; ++i) {
            const auto offset = base + 0xc + 4 * i;
            if (!changed_float(offset) || !apply) continue;
            background_field<Word>(segment(), 0xb + 4 * i) = background_field<Word>(incoming, offset);
            if (i < 2) {
                const auto start = background_field<float>(segment(), 0xb);
                const auto end = background_field<float>(segment(), 0xf);
                background_field<Byte>(segment(), 0xa) = start > end;
            }
        }
    }
    if (lane_mismatch) *messages++ = 0x84a;
    const auto qualifying_only = background_field<Half>(incoming, 0xd8);
    if (background_field<Half>(previous, 0xd8) != qualifying_only) {
        if (apply) *static_cast<volatile Byte*>(main_cell(0x00be0c34)) = qualifying_only != 0;
        *messages++ = 0x84c;
    }
    *messages = 0;
    return messages == first;
}

std::int32_t __cdecl record_controller_stage_0055a730() {
    return *static_cast<volatile std::int32_t*>(&record_controller_stage_00c067e0);
}

// Main 0053FD40. Apply the packet, then store the current track key.
void __fastcall apply_record_controller_track_0053fd40(Byte* outer, void*, Byte* packet) {
    compare_record_controller_track_0053fd70(outer, nullptr, reinterpret_cast<Word*>(outer + 0x971),
        main_cell(0x00be0d18), packet, 1);
    auto* const configuration = core::background_configuration_0055a680();
    background_field<Word>(outer, 0x96d) = background_field<Word>(configuration, 0x40);
}

// Main 00540890. Submit phase changes before checking the selected model packet.
void __fastcall update_record_controller_phase_00540890(std::uint8_t* outer, void*) {
    using core::background_detail::background_field;
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    auto* const clock = core::main_zero_state_00761000 + (0x00c067e4 - 0x00761000);
    const auto next = background_field<double>(clock, 0) + background_field<double>(outer, 0x14);
    const auto phase = background_field<Word>(outer, 0x438);
    background_field<double>(outer, 0x1c) = next;
    if (phase && !background_field<Byte>(outer, 0x43c) && !background_field<Byte>(outer, 0x43d)) {
        if (phase == 4) {
            if (submit_context_transfer_005c38b0(core::game_background_context_00c08194, 0xcf, 1, outer + 0x450)) {
                using Reset = void (__thiscall*)(Byte*);
                auto* const table = background_field<Byte*>(outer, 0);
                background_field<Reset>(table, 0x44)(outer);
                return;
            }
        } else if (phase <= 3) {
            if (submit_context_transfer_005c38b0(
                    core::game_background_context_00c08194, static_cast<Byte>(0xcb + phase), 0, nullptr)) {
                background_field<Byte>(outer, 0x43c) = 1;
                return;
            }
        }
    }

    const auto selected = static_cast<Word>(core::selected_server_model_0055ab00());
    auto* const model = core::server_model_interface_00562f70(selected);
    auto* const packet = core::server_model_packet_00592db0(model);
    if (context_mode_005c2d20(core::game_background_context_00c08194) == 1 ||
        background_field<Byte>(outer, 0x43f)) return;
    auto* const view = static_cast<Byte*>(core::background_model_interface_00538b40());
    using ViewKind = Byte (__thiscall*)(Byte*);
    auto* const table = background_field<Byte*>(view, 0);
    if (background_field<ViewKind>(table, 0x34)(view)) return;

    unsigned word = 0;
    for (; word != 4; ++word) {
        if (background_field<Word>(outer, 0x440 + 4 * word) != background_field<Word>(packet, 4 * word)) break;
    }
    if (word == 4 || static_cast<Byte>(
            matching_context_transfer_005c37f0(core::game_background_context_00c08194, 0xd1, nullptr))) return;

    Word payload[6];
    payload[0] = static_cast<Word>(core::background_track_key_0055a6f0());
    const auto session = selected_recorded_session_00567260();
    const auto row = static_cast<Word>(core::background_session_row_0055a6b0());
    payload[1] = (session & 0x0fffffffu) | (row << 28);
    for (word = 0; word != 4; ++word) payload[2 + word] = background_field<Word>(packet, 4 * word);
    if (submit_context_transfer_005c38b0(core::game_background_context_00c08194, 0xd1, sizeof payload, payload)) {
        for (word = 0; word != 4; ++word)
            background_field<Word>(outer, 0x440 + 4 * word) = background_field<Word>(packet, 4 * word);
    }
}

// Main 00540A80. Mark the current context when its record or track fails validation.
void __fastcall update_record_controller_track_00540a80(Byte* outer, void*) {
    background_field<double>(outer, 0xc) =
        background_field<double>(main_cell(0x00c067e4), 0) + background_field<double>(outer, 4);
    const auto request_close = [] {
        background_field<Byte>(core::game_background_context_00c08194, 0x23) = 1; // Main 005C3460.
    };
    const auto mode = context_mode_005c2d20(core::game_background_context_00c08194);
    if (mode != 1 || background_field<Byte>(reinterpret_cast<Byte*>(core::background_first_object_00538b00()), 0x10327)) {
        const Byte* volatile failure = nullptr;
        const auto valid = validate_record_bank_00540d20(reinterpret_cast<RecordBankView*>(outer + 0x9f1),
            nullptr, 0x2000, &failure);
        if (!valid || static_cast<volatile Word&>(protected_fault_00f7212c) != 0) request_close(); // Main 005F5850.
    }
    if (!static_cast<volatile Byte&>(core::primary_session_mode_00c08198) ||
        !static_cast<volatile Byte&>(core::primary_session_pending_00c08199)) return;
    constexpr unsigned packet_size = 0xda;
    auto* const weekend = main_cell(0x00c070f8);
    const auto packet = reinterpret_cast<Word>(weekend);
    if (!query_outer_record_bank_00540bb0(outer, nullptr, packet, packet_size)) return;
    Byte track[packet_size];
    reinterpret_cast<nr::physics::ForegroundTrackBackground*>(outer)->publish_track_0053faa0(track);
    Word messages[10];
    if (!query_outer_record_bank_00540ba0(outer, nullptr, packet, packet_size) ||
        !compare_record_controller_track_0053fd70(outer, nullptr, messages, track, weekend, 0)) request_close();
}

void __fastcall request_record_controller_phase_two_00541200(std::uint8_t* outer, void*) {
    if (core::game_background_phase_0055a5a0() < 4) return;
    if (core::game_background_phase_0055a5a0() > 5) return;
    if (core::game_background_request_0055a5c0() != 3) return;
    if (record_controller_stage_0055a730() >= 5) return;
    if (reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) != 0) return;
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value = 2;
}

void __fastcall request_record_controller_phase_three_00541260(std::uint8_t* outer, void*) {
    if (core::game_background_phase_0055a5a0() < 4) return;
    if (core::game_background_phase_0055a5a0() > 5) return;
    if (core::game_background_request_0055a5c0() != 3) return;
    if (record_controller_stage_0055a730() >= 5) return;
    if (reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) != 0) return;
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value = 3;
}

void __fastcall request_record_controller_phase_four_005412c0(std::uint8_t* outer, void*, std::uint8_t option) {
    if (core::game_background_phase_0055a5a0() < 4) return;
    if (core::game_background_phase_0055a5a0() > 5) return;
    if (core::game_background_request_0055a5c0() != 3) return;
    if (record_controller_stage_0055a730() >= 5) return;
    if (reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) != 0) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) != 0) return;
    const auto captured_option = *static_cast<volatile std::uint8_t*>(&option);
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value = 4;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x450) = captured_option;
}

// Main 005410A0; Server 00540BB0 has the same position and trim sequence.
void __fastcall accept_record_controller_position_005410a0(
#else
#include "core/server_material_state.h"
#include <intrin.h>

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t track_range_directory_00bdae08[];
const std::uint8_t* __cdecl background_configuration_0055a190();

namespace {
using Byte = std::uint8_t;
using Half = std::uint16_t;
using Word = std::uint32_t;
using Address = std::uintptr_t;

#pragma pack(push, 1)
template<class T> struct TrackField { volatile T value; };
#pragma pack(pop)

template<class T = Word>
volatile T& track_field(Address base, Word offset = 0) {
    return reinterpret_cast<TrackField<T>*>(base + offset)->value;
}

Address track_cell(Word address) {
    return reinterpret_cast<Address>(server_zero_state_00760000 + (address - 0x00760000));
}

Address track_range(Address directory, std::int32_t index) {
    return directory + 0xc + static_cast<Word>(index) * 0x394u; // 00535D70
}

// No integer or C++ float load precedes the native pair of x87 memory reads.
__forceinline Half track_float_status(Address left, Address right) {
    Half status;
    __asm {
        mov ecx, left
        mov edx, right
        fld dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        mov status, ax
    }
    return status;
}

bool changed_track_float(Address previous, Address incoming) {
    // TEST AH,44h / JNP skips equal, but not unordered (both bits set).
    const auto side = track_float_status(previous, incoming) & 0x4400u;
    return side == 0 || side == 0x4400u;
}

// 0053FD30. Round incoming - previous into the second home, then reload
// the sign-cleared word from the first. C0 rejects both less and unordered.
__declspec(noinline) Word __cdecl reaches_track_limit_0053fd30(Word, Word, Word) {
    auto* const homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Half status;
    __asm {
        mov ecx, homes
        fld dword ptr [ecx + 4]
        fsub dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        mov eax, dword ptr [ecx + 4]
        and eax, 7fffffffh
        mov dword ptr [ecx], eax
        fld dword ptr [ecx]
        fcomp dword ptr [ecx + 8]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x0100u) == 0;
}

bool changed_track_words(Address previous, Address incoming, Word bytes) {
    for (Word offset = 0; offset != bytes; offset += 4) {
        const auto before = track_field(previous, offset);
        if (before != track_field(incoming, offset)) return true;
    }
    return false;
}

// 0053F880. Display messages are emitted in place, before any later packet
// reads. Applying the packet and reporting a mismatch are independent.
__declspec(noinline) Word __fastcall compare_record_controller_track_0053f880(
    void*, void*, void* display_messages, const void* previous_packet,
    const void* incoming_packet, Word) {
    const auto* const apply = static_cast<const volatile Byte*>(_AddressOfReturnAddress()) + 0x10;
    const auto previous = reinterpret_cast<Address>(previous_packet);
    const auto incoming = reinterpret_cast<Address>(incoming_packet);
    const auto messages = reinterpret_cast<Address>(display_messages);
    Word message_bytes = 0;
    const auto report = [&](Word id) {
        track_field(messages, message_bytes) = id;
        message_bytes += 4;
    };

    const auto checksum = track_field<Half>(previous, 0xd4);
    if (checksum != track_field<Half>(incoming, 0xd4)) report(0x83e);
    for (Word offset = 0; offset != 0xc; offset += 4) {
        const auto before = track_field(previous, offset);
        if (before != track_field(incoming, offset)) report(0x83f + offset / 4);
    }
    if (changed_track_float(previous + 0xc, incoming + 0xc)) {
        if (*apply) track_field(track_cell(0x00bdb540)) = track_field(incoming, 0xc);
        report(0x848);
    }
    if (changed_track_float(previous + 0x10, incoming + 0x10)) {
        if (*apply) track_field(track_cell(0x00bdad68)) = track_field(incoming, 0x10);
        const auto after = track_field(incoming, 0x10);
        const auto before = track_field(previous, 0x10);
        if (reaches_track_limit_0053fd30(before, after, 0x3acde323u)) report(0x84e);
    }
    if (changed_track_float(previous + 0x14, incoming + 0x14) && *apply)
        track_field(track_cell(0x00bdad74)) = track_field(incoming, 0x14);

    if (changed_track_words(previous + 0x18, incoming + 0x18, 0x60)) {
        if (*apply) write_track_material_record_0050fb50(reinterpret_cast<const void*>(incoming + 0x18));
        constexpr Word limit = 0x3a03126fu;
        bool mismatch = false;
        for (Word offset = 0x18; offset != 0x68 && !mismatch; offset += 4) {
            const auto after = track_field(incoming, offset);
            const auto before = track_field(previous, offset);
            mismatch = reaches_track_limit_0053fd30(before, after, limit) != 0;
        }
        // Unlike the first twenty, all four trailing thresholds are tested.
        const auto last_scalar_exceeds = [&](Word offset) {
            const auto before = track_field(previous, offset);
            const auto after = track_field(incoming, offset);
            return reaches_track_limit_0053fd30(before, after, limit) != 0;
        };
        mismatch |= last_scalar_exceeds(0x68);
        mismatch |= last_scalar_exceeds(0x6c);
        const auto after_70 = track_field(incoming, 0x70);
        const auto before_70 = track_field(previous, 0x70);
        mismatch |= reaches_track_limit_0053fd30(before_70, after_70, limit) != 0;
        mismatch |= last_scalar_exceeds(0x74);
        if (mismatch) report(0x849);
    }
    if (changed_track_words(previous + 0x78, incoming + 0x78, 0x1c) && *apply) {
        // Native forward DWORD copy: later source words can alias earlier stores.
        __movsd(reinterpret_cast<unsigned long*>(track_cell(0x00bdcd94)),
                 reinterpret_cast<const unsigned long*>(incoming + 0x78), 7);
    }

    const auto directory = reinterpret_cast<Address>(track_range_directory_00bdae08);
    bool lane_mismatch = false;
    Word lane_offset = 0x94;
    for (std::int32_t index = 0; index < track_field<std::int32_t>(directory); // 00535C70
         ++index, lane_offset += 0x1c) {
        if (changed_track_float(previous + lane_offset, incoming + lane_offset)) {
            const auto after = track_field(incoming, lane_offset);
            const auto live = track_field(track_range(directory, index), 0x2b);
            if (reaches_track_limit_0053fd30(live, after, 0x3dcccccdu)) lane_mismatch = true;
            if (*apply)
                track_field(track_range(directory, index), 0x2b) = track_field(incoming, lane_offset);
        }
        for (Word flag = 0; flag != 2; ++flag) {
            const auto offset = lane_offset + 4 + 4 * flag;
            const auto after = track_field(incoming, offset);
            if (track_field(previous, offset) == after) continue;
            lane_mismatch = true;
            if (*apply) track_field<Byte>(track_range(directory, index), 8 + flag) = after != 0;
        }
        for (Word field = 0; field != 0x10; field += 4) {
            const auto offset = lane_offset + 0xc + field;
            if (!changed_track_float(previous + offset, incoming + offset) || !*apply) continue;
            track_field(track_range(directory, index), 0xb + field) = track_field(incoming, offset);
            if (field < 8) {
                const auto range = track_range(directory, index);
                // Re-read live endpoints after this store, including the one just written.
                const auto side = track_float_status(range + 0xb, range + 0xf);
                track_field<Byte>(range, 0xa) = (side & 0x4100u) == 0;
            }
        }
    }
    if (lane_mismatch) report(0x84a);
    const auto qualifying = track_field<Half>(incoming, 0xd8);
    if (track_field<Half>(previous, 0xd8) != qualifying) {
        if (*apply) track_field<Byte>(track_cell(0x00bdfca4)) = qualifying != 0;
        report(0x84c);
    }
    track_field(messages, message_bytes) = 0;
    return message_bytes == 0;
}
} // namespace

// 0053F850, called by the Server phase-four publisher at 0055B6ED.
__declspec(noinline) void __fastcall apply_record_controller_track_0053f850(
    void* outer, void*, const void* packet) {
    const auto recorder = reinterpret_cast<Address>(outer);
    compare_record_controller_track_0053f880(outer, nullptr,
        reinterpret_cast<void*>(recorder + 0x971),
        reinterpret_cast<const void*>(track_cell(0x00bdfd88)), packet, 1);
    const auto configuration = reinterpret_cast<Address>(background_configuration_0055a190());
    track_field(recorder, 0x96d) = track_field(configuration, 0x40);
}

void __fastcall accept_record_controller_position_00540bb0(
#endif
    std::uint8_t* outer, void*, const std::uint32_t* position) {
    if (reinterpret_cast<ControllerPhaseWord*>(outer + 0x438)->value == 0) return;
    const auto* input = reinterpret_cast<const ControllerPhaseWord*>(position);
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x42c)->value = input[0].value;
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x430)->value = input[1].value;
    const auto third = input[2].value;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x43c) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(outer + 0x43d) = 1;
    reinterpret_cast<ControllerPhaseWord*>(outer + 0x434)->value = third;
    // The native tail replaces its payload home with one by-value priority word.
    network::trim_record_bank_00540e30(
        reinterpret_cast<network::RecordBankView*>(outer + 0x9f1), nullptr, 3);
}
}
