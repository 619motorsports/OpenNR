#include "main_model_render_quad_queue.h"
#include "core/x87_integer.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint8_t model_render_quad_enabled_00751320 = 1;
void __cdecl submit_model_render_quad_005b5310(void*, std::uint32_t, void*, std::uint32_t);
#define BUILD_EDGE build_model_render_edge_0054cf40
#define WRITE_EDGE write_model_render_edge_0054cf10
#define UPDATE_EDGE update_model_render_edge_0054d090
#define SUBMIT_QUAD submit_model_render_quad_005b5310
#define QUAD_ENABLED model_render_quad_enabled_00751320
#else
#include "core/game_server_phase_service.h"
#include "physics/track_coordinates.h"
namespace nr2003::network {
std::uint8_t preparation_state_007522b8[1] = {1};
#define BUILD_EDGE build_model_render_edge_0054d430
#define WRITE_EDGE write_model_render_edge_0054d400
#define UPDATE_EDGE update_model_render_edge_0054d580
#define SUBMIT_QUAD submit_model_render_quad_005b5800
#define QUAD_ENABLED preparation_state_007522b8
#endif

namespace {
using Word = std::uint32_t;
using Address = std::uintptr_t;
typedef Word UnalignedWord __attribute__((aligned(1), may_alias));
struct __attribute__((packed, may_alias)) PackedFloat { float value; };

__attribute__((always_inline)) inline volatile UnalignedWord& word(Address address) {
    return *reinterpret_cast<volatile UnalignedWord*>(address);
}

__attribute__((always_inline)) inline long double real(Address address) {
    return reinterpret_cast<const volatile PackedFloat*>(address)->value;
}

// Keep signaling NaNs in the memory operand until the arithmetic instruction.
__attribute__((always_inline)) inline long double multiply(long double left, Address right) {
    __asm__ volatile("fmuls %1" : "+t"(left) : "m"(reinterpret_cast<const volatile PackedFloat*>(right)->value));
    return left;
}

__attribute__((always_inline)) inline long double add(long double left, Address right) {
    __asm__ volatile("fadds %1" : "+t"(left) : "m"(reinterpret_cast<const volatile PackedFloat*>(right)->value));
    return left;
}

__attribute__((always_inline)) inline long double subtract(long double left, Address right) {
    __asm__ volatile("fsubs %1" : "+t"(left) : "m"(reinterpret_cast<const volatile PackedFloat*>(right)->value));
    return left;
}

__attribute__((always_inline)) inline long double difference_of_products(
    Address first, Address first_scale, Address second, Address second_scale) {
    const auto left = multiply(real(first), first_scale);
    return left - multiply(real(second), second_scale);
}

// Narrow directly from ST0, with the caller's x87 control word.
__attribute__((always_inline)) inline void store_real(Address address, long double value) {
    __asm__ volatile("fstps (%0)" : : "r"(address), "t"(value) : "st", "memory");
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server .rdata 006F2FE8, 006E87D8, 006E944C and 006ED4D0.
constexpr float margin = __builtin_bit_cast(float, Word{0x38d1b717});
constexpr float one = 1.0f;
constexpr float half = 0.5f;
constexpr float color_scale = 255.0f;
#else
const auto& margin = core::server_phase_margin_006f3fe8;
const auto& one = nr::physics::track_one_006e97d8;
const auto& half = nr::physics::track_half_006ea44c;
const auto& color_scale = preparation_literal_006ee4d0;
#endif

__attribute__((always_inline)) inline bool reject_length(long double length) {
    std::uint16_t status;
    __asm__ volatile("fcoms %2; fnstsw %%ax"
        : "=a"(status) : "t"(length), "m"(margin) : "cc");
    return (status & 0x4100u) != 0;
}

__attribute__((always_inline)) inline long double square_root(long double value) {
    __asm__ volatile("fsqrt" : "+t"(value));
    return value;
}

__attribute__((always_inline)) inline long double constant(const void* p) {
    return reinterpret_cast<const PackedFloat*>(p)->value;
}

// Main 0054D430..0054D570 / Server 0054CF40..0054D080.
// The native argument homes become scratch after their last input use.
__declspec(noinline) std::uint64_t __cdecl build_edge_packet(
    Address incoming, Address packet, Word incoming_ebx) {
    const auto direction = word(incoming + 0x10);
    const auto dz = real(direction + 8);
    const auto dy = real(direction + 4);
    const auto dx = real(direction);
    const auto length = square_root((dx * dx + dy * dy) + dz * dz);
    if (reject_length(length)) return 0;

    const auto inverse_length = constant(&one) / length;
    const auto frame = word(incoming);
    word(packet - 4) = incoming_ebx;
    store_real(incoming + 0x10, inverse_length);

    // Side vector = frame basis cross direction, rounded before scaling.
    store_real(packet + 12, difference_of_products(frame + 0x24, direction + 4, frame + 0x28, direction));
    store_real(packet + 4, difference_of_products(frame + 0x28, direction + 8, frame + 0x2c, direction + 4));
    store_real(packet + 8, difference_of_products(frame + 0x2c, direction, frame + 0x24, direction + 8));
    const auto forward = multiply(real(frame + 0x58), direction);
    const auto forward_and_vertical = forward + multiply(real(frame + 0x70), direction + 8);
    const auto projection = forward_and_vertical + multiply(real(frame + 0x64), direction + 4);
    store_real(incoming, multiply(projection, incoming + 0x10));
    word(packet) = word(incoming) & 0x7fffffffu;

    const auto width = multiply(multiply(real(packet) + constant(&one), incoming + 4), incoming + 0x10);
    word(incoming + 0x10) = packet + 4;
    const auto scale = width * constant(&half);
    store_real(packet + 4, real(packet + 4) * scale);
    store_real(packet + 8, real(packet + 8) * scale);
    store_real(packet + 12, real(packet + 12) * scale);

    const auto output = word(incoming + 8);
    const auto center = word(incoming + 0xc);
    const auto side = word(incoming + 0x10);
    const auto px = add(real(center), side);
    const auto py = add(real(center + 4), side + 4);
    const auto pz = add(real(center + 8), side + 8);
    store_real(output, px);
    store_real(output + 4, py);
    store_real(output + 8, pz);

    // Reload the pointer homes and saved EBX: the preceding writes can alias them.
    const auto late_center = word(incoming + 0xc);
    const auto late_output = word(incoming + 8);
    const auto saved_ebx = word(packet - 4);
    store_real(late_output + 12, subtract(real(late_center), packet + 4));
    store_real(late_output + 16, subtract(real(late_center + 4), packet + 8));
    store_real(late_output + 20, subtract(real(late_center + 8), packet + 12));
    return (std::uint64_t{1} << 32) | saved_ebx;
}

// These first two reads precede the first write; strength is re-read near the end.
__declspec(noinline) void __cdecl finish_edge_update(
    Address incoming, Address node, Address next, Address previous) {
    const auto x = word(next);
    const auto y = word(next + 4);
    word(node) = x;
    const auto z = word(next + 8);
    word(node + 4) = y;
    word(node + 8) = z;
    word(node + 12) = word(next + 12);
    const auto strength = word(incoming + 0x18);
    word(node + 16) = word(next + 16);
    word(node + 20) = word(next + 20);
    word(previous) = strength;
}

__declspec(noinline) void __cdecl submit_quad_packet(Address incoming, std::uint8_t* storage) {
    auto* packet = static_cast<volatile std::uint8_t*>(storage);
    const auto values = word(incoming + 8);
    const auto first = static_cast<std::uint8_t>(core::binding_truncate_integer(real(values) * constant(&color_scale)));
    auto* homes = reinterpret_cast<volatile std::uint8_t*>(incoming);
    homes[9] = static_cast<std::uint8_t>(core::binding_truncate_integer(real(values + 4) * constant(&color_scale)));
    const auto node = word(incoming);
    const auto packed = reinterpret_cast<Address>(storage);
    packet[12] = first;
    packet[25] = first;
    word(packed) = word(node);
    word(packed + 4) = word(node + 4);
    word(packed + 8) = word(node + 8);
    word(packed + 13) = word(node + 12);
    word(packed + 17) = word(node + 16);
    word(packed + 21) = word(node + 20);
    word(packed + 26) = word(node + 36);
    word(packed + 30) = word(node + 40);
    const auto fourth_x = word(node + 24);
    const auto third_z = word(node + 44);
    word(packed + 39) = fourth_x;
    word(packed + 34) = third_z;
    word(packed + 43) = word(node + 28);
    const auto fourth_z = word(node + 32);
    const auto second = homes[9];
    packet[38] = second;
    packet[51] = second;
    const auto flags = homes[12];
    word(packed + 47) = fourth_z;
    packet[52] = flags;
#if defined(NR2003_SERVER_FOREGROUND)
    // Server 005B4DA0 owns the stage/ring append; it is not Main's 005B5290.
    reinterpret_cast<ModelRenderQuadQueue*>(server_zero_state_00760000 + 0x7245f0)->append_005b4da0(storage);
#else
    reinterpret_cast<ModelRenderQuadQueue*>(preparation_state_00e85580)->append_005b5290(storage);
#endif
}
}

// The 16-byte packet is at entry ESP-16; restore native EDX on both paths.
// The math consumes all of its own x87 values and returns no ST0 result.
__declspec(naked) void __cdecl BUILD_EDGE(void*, Word, void*, void*, void*) {
    __asm {
        sub esp, 20h
        mov [esp], edx
        lea eax, [esp + 24h]
        lea ecx, [esp + 10h]
        push ebx
        push ecx
        push eax
        call build_edge_packet
        add esp, 0Ch
        test edx, edx
        jz no_saved_ebx
        mov ebx, eax
    no_saved_ebx:
        mov edx, [esp]
        add esp, 20h
        ret
    }
}

// Main 0054D400..0054D42B / Server 0054CF10..0054CF3B.
// Keep the five child words pending through both late reads and the x87 copy.
__declspec(naked) void __cdecl WRITE_EDGE(void*, Word, void*, void*, void*, void*, Word) {
    __asm {
        lea ecx, [esp + 4]
        push dword ptr [ecx + 14h]
        push dword ptr [ecx + 10h]
        mov edx, [ecx + 8]
        push edx
        push dword ptr [ecx + 4]
        push dword ptr [ecx]
        call BUILD_EDGE
        fld dword ptr [esp + 30h]
        mov edx, [esp + 24h]
        add esp, 14h
        fstp dword ptr [edx]
        ret
    }
}

// Main 0054D580..0054D604 / Server 0054D090..0054D114.
// Keep the pair at entry ESP-8 and pass the preserved child EDX's +3Ch word.
__declspec(naked) void __cdecl UPDATE_EDGE(void*, Word, void*, void*, void*, void*, Word, Word) {
    __asm {
        sub esp, 8
        mov eax, [esp + 20h]
        mov ecx, [esp + 1Ch]
        mov edx, [esp + 10h]
        push ebx
        push esi
        mov esi, [esp + 1Ch]
        push edi
        lea edi, [esi + 18h]
        push eax
        push ecx
        push edi
        push edx
        mov edx, [esp + 28h]
        push edx
        call BUILD_EDGE
        mov ebx, [esp + 38h]
        mov ecx, [esp + 44h]
        mov edx, [edx + 3Ch]
        mov [esp + 24h], ecx
        mov eax, [ebx]
        lea ecx, [esp + 20h]
        mov [ecx], eax
        push dword ptr [esp + 48h]
        push ecx
        push edx
        push esi
        call SUBMIT_QUAD

        // Call the copy helper below the retired submit frame, not over its bytes.
        lea eax, [esp + 3Ch]
        sub esp, 48h
        push ebx
        push edi
        push esi
        push eax
        call finish_edge_update
        add esp, 7Ch
        pop edi
        pop esi
        pop ebx
        add esp, 8
        ret
    }
}

// Main 005B5800..005B58C6 / Server 005B5310..005B53D6.
// Point the writer at the native 56-byte frame; its last three bytes are untouched.
__declspec(naked) void __cdecl SUBMIT_QUAD(void*, Word, void*, Word) {
    __asm {
        mov al, byte ptr [QUAD_ENABLED]
        sub esp, 38h
        test al, al
        jz submit_done
        push ebx
        push esi
        lea eax, [esp + 44h]
        lea ecx, [esp + 8]
        push ecx
        push eax
        call submit_quad_packet
        add esp, 8
        pop esi
        pop ebx
    submit_done:
        add esp, 38h
        ret
    }
}
}

#undef QUAD_ENABLED
#undef SUBMIT_QUAD
#undef UPDATE_EDGE
#undef WRITE_EDGE
#undef BUILD_EDGE
