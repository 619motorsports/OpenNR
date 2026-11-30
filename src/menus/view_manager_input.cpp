#include "../core/task_state_exchange.h"
#include "../core/window_input_messages.h"
#include "../runtime/rts.h"
#include "view_manager_pump.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00756678 is the writable tick baseline. Stock starts it at -1.
std::int32_t view_tick_previous_00756678[1] = {-1};

// NR2003.exe 005D0FE0..005D0FE3 and 005D0FF0..005D0FF3.
__declspec(noinline) std::int32_t __fastcall
input_pointer_x_005d0fe0(void *input, void *) {
  return field<std::int32_t>(input, 4);
}
__declspec(noinline) std::int32_t __fastcall
input_pointer_y_005d0ff0(void *input, void *) {
  return field<std::int32_t>(input, 8);
}

// NR2003.exe 00619AB0..00619AE9.
__declspec(noinline) std::int32_t __fastcall
scaled_pointer_x_00619ab0(void *input, void *) {
  struct Capture {
    void *input;
    std::uint32_t origin, scale;
  };
  volatile Capture saved;
  saved.input = input;
  saved.origin = field<std::uint32_t>(get_view_manager_0060ebc0(), 0x26);
  saved.scale = field<std::uint32_t>(get_view_manager_0060ebc0(), 0x1E);
  auto integer = static_cast<std::uint32_t>(
                     input_pointer_x_005d0fe0(saved.input, nullptr)) -
                 saved.origin;
  return input::project_window_coordinate(
      integer,
      __builtin_bit_cast(float, static_cast<std::uint32_t>(saved.scale)));
}

// NR2003.exe 00619AF0..00619B1D.
__declspec(noinline) std::int32_t __fastcall
scaled_pointer_y_00619af0(void *input, void *) {
  struct Capture {
    void *input;
    std::uint32_t scale;
  };
  volatile Capture saved;
  saved.input = input;
  saved.scale = field<std::uint32_t>(get_view_manager_0060ebc0(), 0x22);
  auto integer = input_pointer_y_005d0ff0(saved.input, nullptr);
  return input::project_window_coordinate(
      static_cast<std::uint32_t>(integer),
      __builtin_bit_cast(float, static_cast<std::uint32_t>(saved.scale)));
}

// NR2003.exe 0061A6D0..0061A74E.
__declspec(noinline) void __cdecl emit_view_ticks_0061a6d0() {
  struct Capture {
    std::int32_t current, remaining;
  };
  volatile Capture saved;
  saved.current = core::background_count_005f7cb0();
  auto previous =
      *reinterpret_cast<volatile std::int32_t *>(view_tick_previous_00756678);
  if (previous >= 0 && saved.current >= previous && saved.current > previous) {
    saved.remaining = static_cast<std::uint32_t>(saved.current) -
                      static_cast<std::uint32_t>(previous);
    if (saved.remaining > 32)
      saved.remaining = 32;
    saved.remaining = static_cast<std::uint32_t>(saved.remaining) - 1u;
    while (saved.remaining >= 0) {
      std::uint32_t event[5];
      event[1] = *reinterpret_cast<volatile std::uint32_t *>(
          view_tick_sequence_00f78148);
      event[0] = 0xB0E;
      *reinterpret_cast<volatile std::uint32_t *>(view_tick_sequence_00f78148) =
          event[1] + 1u;
      event[2] = 0;
      // Native leaves the final two packet words as raw frame bytes.
      __asm {
                mov eax, dword ptr event[12]
                mov dword ptr event[12], eax
                mov eax, dword ptr event[16]
                mov dword ptr event[16], eax
      }
      if (ringbufAvail(view_tick_ring_00f77c34) <= 0) break;
      ringbufWrite(view_tick_ring_00f77c34, 1, event);
      saved.remaining = static_cast<std::uint32_t>(saved.remaining) - 1u;
    }
  }
  *reinterpret_cast<volatile std::int32_t *>(view_tick_previous_00756678) =
      saved.current;
}

// NR2003.exe 0061A750..0061A7A7. Output is read after ring callbacks.
__declspec(noinline) std::uint8_t __cdecl
poll_view_event_0061a750(std::uint32_t *output) {
  if (ringbufUsed(view_input_ring_00f77c20) > 0) {
    __asm {
            mov eax, dword ptr [ebp+8]
            mov output, eax
    }
    ringbufRead(output, 1, view_input_ring_00f77c20);
    return 1;
  }
  emit_view_ticks_0061a6d0();
  if (ringbufUsed(view_tick_ring_00f77c34) > 0) {
    __asm {
            mov eax, dword ptr [ebp+8]
            mov output, eax
    }
    ringbufRead(output, 1, view_tick_ring_00f77c34);
    return 1;
  }
  return 0;
}
} // namespace nr2003::menus
