#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "physics/track_fields.h"
#include "sound_curves.h"
#include "view_manager_pump.h"
#include "view_registry_finalizers.h"
#include <cstring>

namespace nr2003::menus {

namespace {
using Word = std::uint32_t;
using SignedWord = std::int32_t;
using Byte = std::uint8_t;
using nr::physics::track_edge_constant_006ea668;
using nr::physics::track_field_three_006ea62c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using pump_detail::field;

__forceinline SignedWord signed_word(Word value) {
  return static_cast<SignedWord>(value);
}

__forceinline Word signed_remainder(Word numerator, Word denominator) {
  return static_cast<Word>(signed_word(numerator) % signed_word(denominator));
}

__forceinline float bits_to_float(Word bits) {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

__forceinline Word float_to_bits(float value) {
  Word bits = 0;
  std::memcpy(&bits, &value, sizeof(bits));
  return bits;
}

// Main [00615A10, 00615AB8): remap an index through the configured region.
Word __fastcall remap_tile_index_00615a10(void *region, void *, Word index) {
  const Word repeats = field<Word>(region, 8);
  if (!repeats)
    return index;
  const Word mode = field<Word>(region, 0xC);
  if (!mode)
    return index;
  const Word first = field<Word>(region, 0);
  if (signed_word(index) < signed_word(first))
    return index;

  const Word last = field<Word>(region, 4);
  if (mode == 1) {
    const Word period = last - first + 1u;
    const Word end = first + repeats * period;
    if (signed_word(index) >= signed_word(end))
      return last - end + index + 1u;
    return first + signed_remainder(index - first, period);
  }

  const Word period = 2u * (last - first);
  const Word end = first + repeats * period;
  if (signed_word(index) >= signed_word(end))
    return first - end + index;
  const Word offset = signed_remainder(index - first, period);
  if (signed_word(offset) < signed_word(period) / 2 + 1)
    return first + offset;
  return first - offset + period;
}

// Main [00615AC0, 00615B05): compute the region's extension, or zero to disable it.
Word __fastcall tile_region_extension_00615ac0(void *region, void *, Word count) {
  const Word mode = field<Word>(region, 0xC);
  if (!mode)
    return 0;
  const Word repeats = field<Word>(region, 8);
  if (signed_word(repeats) < 1)
    return 0;
  const Word first = field<Word>(region, 0);
  const Word last = field<Word>(region, 4);
  if (signed_word(first) > signed_word(last))
    return 0;
  const auto bound = signed_word(count - 1u);
  if (signed_word(first) > bound || signed_word(last) > bound)
    return 0;
  const Word span = last - first;
  return mode == 1 ? span + 1u : 2u * span * repeats;
}

// Main [00615ED0, 00615EFE): restore the tile subobject's start state.
Word __fastcall reset_tile_state_00615ed0(void *tile, void *) {
  field<Word>(tile, 0x20) = field<Word>(tile, 0x18);
  field<Word>(tile, 0x29) = field<Word>(tile, 0x41);
  const Word y = field<Word>(tile, 0x45);
  field<Word>(tile, 4) = 0;
  field<Word>(tile, 8) = 0;
  field<Word>(tile, 0xC) = 0;
  field<Byte>(tile, 0x24) = 0;
  field<Word>(tile, 0x2D) = y;
  field<Byte>(tile, 0x61) = 0;
  if (void *timing = field<void *>(tile, 0x62))
    field<Byte>(timing, 0x29) = 0;
  return 0;
}

Word __fastcall advance_tile_state_00616500(void *, void *, Word);

// Main [00615F00, 00615FAB): measure one tile cycle while temporarily using one-way mode.
float __fastcall measure_tile_rate_00615f00(void *tile, void *, Word frame_count) {
  if (signed_word(frame_count) <= 0 || field<Word>(tile, 0x10) == 0)
    return exponential_curve_negative_one_006ea4a8;

  Word steps = 1;
  field<Byte>(tile, 0x61) = 1;
  reset_tile_state_00615ed0(tile, nullptr);
  const Word saved_mode = field<Word>(tile, 0x10);
  if (saved_mode == 2)
    field<Word>(tile, 0x10) = 1;
  else if (saved_mode == 4)
    field<Word>(tile, 0x10) = 3;

  const Word saved_limit = field<Word>(tile, 0x25);
  field<Word>(tile, 0x25) = 0x3f800000u;
  advance_tile_state_00616500(tile, nullptr, 1);
  while (signed_word(field<Word>(tile, 4)) < 1) {
    advance_tile_state_00616500(tile, nullptr, 1);
    ++steps;
  }

  field<Word>(tile, 0x10) = saved_mode;
  field<Word>(tile, 0x25) = saved_limit;
  reset_tile_state_00615ed0(tile, nullptr);
  return static_cast<float>(static_cast<double>(signed_word(steps)) /
                            static_cast<double>(signed_word(frame_count)));
}

// Main [00615FB0, 006160A4): compute the timed frame index for a tile.
Word __fastcall timed_tile_index_00615fb0(void *tile, void *, Word delta) {
  void *timing = field<void *>(tile, 0x62);
  if (field<Byte>(tile, 0x24) == 0 ||
      static_cast<double>(field<float>(timing, 0x0C)) < registry_timing_minimum_006f0688[0]) {
    field<Byte>(timing, 0x29) = 0;
    field<Word>(timing, 0) = 0;
    if (signed_word(field<Word>(tile, 4)) <= 0)
      return 0;
    const Word mode = field<Word>(tile, 0x10);
    if (mode == 2 || mode == 4)
      return 0;
    return field<Word>(timing, 8) - 1u;
  }

  if (field<Byte>(timing, 0x29) != 0) {
    field<Byte>(timing, 0x29) = 0;
    field<Word>(timing, 0) = 0;
  }
  const Word elapsed = field<Word>(timing, 0) + delta;
  field<Word>(timing, 0) = elapsed;
  Word index = static_cast<Word>(static_cast<std::int64_t>(
      static_cast<double>(static_cast<std::uint64_t>(elapsed)) /
      static_cast<double>(field<float>(timing, 0x0C))));

  const Word mode = field<Word>(tile, 0x10);
  const Word count = field<Word>(timing, 8);
  if (mode == 2 || mode == 4) {
    const Word doubled = count + count;
    if (index > doubled - 1u) {
      index = 0;
    } else if (index > count - 1u) {
      index = doubled - index - 1u;
    }
  } else {
    if (index > count - 1u)
      index = count - 1u;
  }

  const Word doubled = count + count;
  if (index > doubled - 1u)
    return index % count;
  if (index > count - 1u)
    return doubled - index;
  return index;
}

// Main [00615C10, 00615D7E): advance the sprite animation frame.
Byte __fastcall advance_sprite_frame_00615c10(void *anim, void *, Word delta,
                                              void *tile) {
  const Word mode = field<Word>(anim, 0x18);
  if (!mode || !delta)
    return 0;

  if (mode == 3) {
    const Word idx = timed_tile_index_00615fb0(tile, nullptr, delta);
    const Word mapped =
        remap_tile_index_00615a10(static_cast<char *>(anim) + 0x2A, nullptr, idx);
    if (field<Word>(anim, 4) == mapped)
      return 0;
    field<Word>(anim, 4) = mapped;
    return 1;
  }

  Word frame = field<Word>(anim, 4);
  Word prev_time = field<Word>(anim, 0);
  const Word next_time = prev_time + delta;
  field<Word>(anim, 0) = next_time;
  if (field<Byte>(anim, 0x28) == 0 && next_time > field<Word>(anim, 0x24)) {
    field<Word>(anim, 0) = 0;
    prev_time = 0;
    field<Byte>(anim, 0x28) = 1;
  }

  if (field<Byte>(anim, 0x28) != 0) {
    const SignedWord max_cycles = signed_word(field<Word>(anim, 0x10));
    if (max_cycles < 1 || signed_word(field<Word>(anim, 0x14)) < max_cycles) {
      const Word total_frames = field<Word>(anim, 8);
      const float frame_time = field<float>(anim, 0x0C);
      const Word cycle_len = static_cast<Word>(static_cast<std::int64_t>(
          static_cast<double>(static_cast<std::uint64_t>(total_frames)) *
          static_cast<double>(frame_time)));
      const Word wrapped = field<Word>(anim, 0) % cycle_len;
      field<Word>(anim, 0) = wrapped;
      frame = static_cast<Word>(static_cast<std::int64_t>(
          static_cast<double>(static_cast<std::uint64_t>(wrapped)) /
          static_cast<double>(frame_time)));
      if (prev_time > wrapped) {
        field<Word>(anim, 0x14) = field<Word>(anim, 0x14) + 1u;
        if (field<Word>(anim, 0x10) != 1) {
          const Word pause = field<Word>(anim, 0x20);
          if (pause > 0) {
            field<Byte>(anim, 0x28) = 0;
            frame = 0;
            field<Word>(anim, 0x24) = pause;
          }
        }
      }
      if (field<Word>(anim, 0x18) == 2) {
        const Word half = (field<Word>(anim, 8) + 1u) >> 1;
        if (prev_time > wrapped) {
          if (field<Byte>(anim, 0x28) != 0) {
            frame = 1;
            field<Word>(anim, 0) = static_cast<Word>(static_cast<std::int64_t>(
                static_cast<double>(field<float>(anim, 0x0C))));
          }
        } else if (frame >= half) {
          frame = (half - 1u - frame) + half - 1u;
        }
      }
      const SignedWord limit = signed_word(field<Word>(anim, 0x10));
      if (limit > 0 && signed_word(field<Word>(anim, 0x14)) >= limit) {
        const Word cur_mode = field<Word>(anim, 0x18);
        if (cur_mode == 2) {
          frame = 0;
        } else if (cur_mode == 1) {
          frame = field<Word>(anim, 8) - 1u;
        }
      }
    }
  }

  const Word mapped =
      remap_tile_index_00615a10(static_cast<char *>(anim) + 0x2A, nullptr, frame);
  if (field<Word>(anim, 4) == mapped)
    return 0;
  field<Word>(anim, 4) = mapped;
  return 1;
}

// Main [006160B0, 00616111): linear interpolation.
void __fastcall interpolate_tile_linear_006160b0(void *tile, void *, Word t_bits) {
  const double t = static_cast<double>(bits_to_float(t_bits));
  const SignedWord x0 = field<SignedWord>(tile, 0x41);
  const SignedWord x1 = field<SignedWord>(tile, 0x49);
  field<SignedWord>(tile, 0x29) = static_cast<SignedWord>(
      static_cast<std::int64_t>(static_cast<double>(x1 - x0) * t +
                                static_cast<double>(x0) +
                                track_edge_constant_006ea668[0]));
  const SignedWord y0 = field<SignedWord>(tile, 0x45);
  const SignedWord y1 = field<SignedWord>(tile, 0x4D);
  field<SignedWord>(tile, 0x2D) = static_cast<SignedWord>(
      static_cast<std::int64_t>(static_cast<double>(y1 - y0) * t +
                                static_cast<double>(y0) +
                                track_edge_constant_006ea668[0]));
}

// Main [00616120, 006161B9): cubic Bezier interpolation.
void __fastcall interpolate_tile_cubic_00616120(void *tile, void *, Word t_bits) {
  const double t = static_cast<double>(bits_to_float(t_bits));
  const double t2 = t * t;
  const double t3 = t * t2;
  const double u = static_cast<double>(track_one_006e97d8) - t;
  const double u2 = u * u;
  const double u3 = u * u2;
  const double three = static_cast<double>(bits_to_float(track_field_three_006ea62c));

  const double px =
      three * (static_cast<double>(field<SignedWord>(tile, 0x59)) * u * t2 +
               static_cast<double>(field<SignedWord>(tile, 0x51)) * u2 * t) +
      static_cast<double>(field<SignedWord>(tile, 0x41)) * u3 +
      static_cast<double>(field<SignedWord>(tile, 0x49)) * t3 +
      track_edge_constant_006ea668[0];
  field<SignedWord>(tile, 0x29) =
      static_cast<SignedWord>(static_cast<std::int64_t>(px));

  const double py =
      three * (static_cast<double>(field<SignedWord>(tile, 0x5D)) * u * t2 +
               static_cast<double>(field<SignedWord>(tile, 0x55)) * u2 * t) +
      static_cast<double>(field<SignedWord>(tile, 0x45)) * u3 +
      static_cast<double>(field<SignedWord>(tile, 0x4D)) * t3 +
      track_edge_constant_006ea668[0];
  field<SignedWord>(tile, 0x2D) =
      static_cast<SignedWord>(static_cast<std::int64_t>(py));
}

// Main [006161C0, 00616322): forward stepping spills progress to binary32 per tick.
void __fastcall step_tile_forward_006161c0(void *tile, void *, Word ticks) {
  if (field<float>(tile, 0x0C) < field<float>(tile, 0x35)) {
    for (Word i = 0; i < ticks && field<float>(tile, 0x0C) < field<float>(tile, 0x35); ++i) {
      const double cur = static_cast<double>(field<float>(tile, 0x0C));
      const double step =
          (static_cast<double>(field<float>(tile, 0x14)) -
           static_cast<double>(field<float>(tile, 0x31))) *
              (cur / static_cast<double>(field<float>(tile, 0x35))) +
          static_cast<double>(field<float>(tile, 0x31));
      field<float>(tile, 0x0C) = static_cast<float>(cur + step);
    }
  } else if (field<float>(tile, 0x0C) > field<float>(tile, 0x3D)) {
    for (Word i = 0; i < ticks && field<float>(tile, 0x0C) < track_one_006e97d8; ++i) {
      const double cur = static_cast<double>(field<float>(tile, 0x0C));
      const double ratio =
          (static_cast<double>(track_one_006e97d8) - cur) /
          (static_cast<double>(track_one_006e97d8) -
           static_cast<double>(field<float>(tile, 0x3D)));
      const double step =
          ratio * (static_cast<double>(field<float>(tile, 0x14)) -
                   static_cast<double>(field<float>(tile, 0x39))) +
          static_cast<double>(field<float>(tile, 0x39));
      field<float>(tile, 0x0C) = static_cast<float>(cur + step);
    }
  } else {
    const double cur = static_cast<double>(field<float>(tile, 0x0C));
    field<float>(tile, 0x0C) = static_cast<float>(
        cur + static_cast<double>(static_cast<std::uint64_t>(ticks)) *
                  static_cast<double>(field<float>(tile, 0x14)));
  }

  const float limit_f = field<float>(tile, 0x25);
  if (field<float>(tile, 0x0C) < limit_f)
    return;

  const Word cycle_limit = field<Word>(tile, 0);
  if (cycle_limit == 1) {
    field<float>(tile, 0x0C) = limit_f;
  } else {
    double cur = static_cast<double>(field<float>(tile, 0x0C));
    const double lim = static_cast<double>(limit_f);
    if (cur >= lim) {
      while (cur >= lim)
        cur -= lim;
      field<float>(tile, 0x0C) = static_cast<float>(cur);
    }
  }

  field<Word>(tile, 4) = field<Word>(tile, 4) + 1u;
  if (cycle_limit != 1) {
    const Word pause = field<Word>(tile, 0x1C);
    if (pause > 0) {
      field<Byte>(tile, 0x24) = 0;
      field<float>(tile, 0x0C) = field<float>(tile, 0x25);
      field<Word>(tile, 0x29) = field<Word>(tile, 0x41);
      field<Word>(tile, 8) = 0;
      field<Word>(tile, 0x2D) = field<Word>(tile, 0x45);
      field<Word>(tile, 0x20) = pause;
      return;
    }
  }
  if (void *timing = field<void *>(tile, 0x62))
    field<Byte>(timing, 0x29) = 1;
}

// Main [00616330, 006164F4): reflected stepping holds the working value in
// extended precision across ticks.
void __fastcall step_tile_reflected_00616330(void *tile, void *, Word ticks) {
  if (!ticks)
    return;

  const SignedWord cycle_limit = signed_word(field<Word>(tile, 0));
  while (ticks != 0) {
    if (cycle_limit >= 1 && signed_word(field<Word>(tile, 4)) >= cycle_limit)
      break;

    double work;
    double dir;
    if (field<float>(tile, 0x0C) < track_one_006e97d8) {
      work = static_cast<double>(field<float>(tile, 0x0C));
      dir = 1.0;
    } else {
      work = static_cast<double>(field<float>(tile, 0x25)) -
             static_cast<double>(field<float>(tile, 0x0C));
      dir = -1.0;
    }

    if (work < static_cast<double>(field<float>(tile, 0x35))) {
      while (ticks != 0 &&
             work >= static_cast<double>(track_zero_006ea454) &&
             work < static_cast<double>(field<float>(tile, 0x35))) {
        const double step =
            (static_cast<double>(field<float>(tile, 0x14)) -
             static_cast<double>(field<float>(tile, 0x31))) *
                (work / static_cast<double>(field<float>(tile, 0x35))) +
            static_cast<double>(field<float>(tile, 0x31));
        work += step * dir;
        --ticks;
      }
    } else if (static_cast<double>(field<float>(tile, 0x3D)) >
                   exponential_curve_span_limit_006efdf0 &&
               work > static_cast<double>(field<float>(tile, 0x3D))) {
      while (ticks != 0 &&
             work <= static_cast<double>(track_one_006e97d8) &&
             work > static_cast<double>(field<float>(tile, 0x3D))) {
        const double ratio =
            (static_cast<double>(track_one_006e97d8) - work) /
            (static_cast<double>(track_one_006e97d8) -
             static_cast<double>(field<float>(tile, 0x3D)));
        const double step =
            ratio * (static_cast<double>(field<float>(tile, 0x14)) -
                     static_cast<double>(field<float>(tile, 0x39))) +
            static_cast<double>(field<float>(tile, 0x39));
        work += step * dir;
        --ticks;
      }
    } else {
      work += dir * static_cast<double>(field<float>(tile, 0x14));
      --ticks;
    }

    if (field<float>(tile, 0x0C) < track_one_006e97d8)
      field<float>(tile, 0x0C) = static_cast<float>(work);
    else
      field<float>(tile, 0x0C) = static_cast<float>(
          static_cast<double>(field<float>(tile, 0x25)) - work);

    const float limit_f = field<float>(tile, 0x25);
    if (field<float>(tile, 0x0C) >= limit_f) {
      if (cycle_limit == 1) {
        field<float>(tile, 0x0C) = limit_f;
      } else {
        double cur = static_cast<double>(field<float>(tile, 0x0C));
        const double lim = static_cast<double>(limit_f);
        if (cur >= lim) {
          while (cur >= lim)
            cur -= lim;
          field<float>(tile, 0x0C) = static_cast<float>(cur);
        }
      }

      field<Word>(tile, 4) = field<Word>(tile, 4) + 1u;
      if (cycle_limit != 1 && field<Word>(tile, 0x1C) > 0) {
        const Word pause = field<Word>(tile, 0x1C);
        field<Byte>(tile, 0x24) = 0;
        field<float>(tile, 0x0C) = field<float>(tile, 0x25);
        field<Word>(tile, 0x29) = field<Word>(tile, 0x41);
        field<Word>(tile, 8) = 0;
        field<Word>(tile, 0x2D) = field<Word>(tile, 0x45);
        field<Word>(tile, 0x20) = pause;
      } else if (void *timing = field<void *>(tile, 0x62)) {
        field<Byte>(timing, 0x29) = 1;
      }
    }
  }
}

__forceinline Word reflected_tile_parameter(void *tile) {
  const float progress = field<float>(tile, 0x0C);
  if (progress < track_one_006e97d8)
    return float_to_bits(progress);
  return float_to_bits(field<float>(tile, 0x25) - progress);
}

// Main [00616500, 0061673A), selectors at [0061673C, 0061674C).
Word __fastcall advance_tile_state_00616500(void *tile, void *, Word ticks) {
  if (!ticks)
    return 0;
  const Word mode = field<Word>(tile, 0x10);
  if (!mode)
    return 0;
  const auto limit = signed_word(field<Word>(tile, 0));
  if (limit >= 1 && signed_word(field<Word>(tile, 4)) >= limit)
    return 0;
  if (ticks > 100)
    ticks = 100;

  const Word previous_x = field<Word>(tile, 0x29);
  const Word previous_y = field<Word>(tile, 0x2D);
  const bool forward = mode == 1 || mode == 3;
  for (Word i = 0; i < ticks; ++i) {
    const auto current_limit = signed_word(field<Word>(tile, 0));
    if (current_limit >= 1 &&
        signed_word(field<Word>(tile, 4)) >= current_limit)
      break;
    const Word elapsed = field<Word>(tile, 8) + 1u;
    const Byte active = field<Byte>(tile, 0x24);
    field<Word>(tile, 8) = elapsed;
    if (active) {
      if (forward)
        step_tile_forward_006161c0(tile, nullptr, 1);
      else
        step_tile_reflected_00616330(tile, nullptr, 1);
    } else {
      void *timing = field<void *>(tile, 0x62);
      if (timing)
        field<Byte>(timing, 0x29) = 0;
      if (elapsed > field<Word>(tile, 0x20)) {
        field<Word>(tile, 8) = 0;
        field<Byte>(tile, 0x24) = 1;
        field<Word>(tile, 0xC) = 0;
        if (timing)
          field<Byte>(timing, 0x29) = 1;
      }
    }
  }

  if (field<Byte>(tile, 0x24)) {
    const auto current_limit = signed_word(field<Word>(tile, 0));
    if (current_limit >= 1 &&
        signed_word(field<Word>(tile, 4)) >= current_limit) {
      const Word final_mode = field<Word>(tile, 0x10);
      if (final_mode == 2 || final_mode == 4) {
        const Word x = field<Word>(tile, 0x41);
        const Word y = field<Word>(tile, 0x45);
        field<Word>(tile, 0x29) = x;
        field<Word>(tile, 0x2D) = y;
        field<Word>(tile, 0xC) = 0;
      } else if (final_mode == 1 || final_mode == 3) {
        const Word x = field<Word>(tile, 0x49);
        const Word y = field<Word>(tile, 0x4D);
        field<Word>(tile, 0x29) = x;
        field<Word>(tile, 0x2D) = y;
        field<Word>(tile, 0xC) = 0x3f800000u;
      }
    } else if (!field<Byte>(tile, 0x61)) {
      switch (field<Word>(tile, 0x10) - 1u) {
      case 0: // 0061667C
        interpolate_tile_linear_006160b0(tile, nullptr, field<Word>(tile, 0xC));
        break;
      case 1: // 00616689
        interpolate_tile_linear_006160b0(tile, nullptr,
                                         reflected_tile_parameter(tile));
        break;
      case 2: // 006166B9
        interpolate_tile_cubic_00616120(tile, nullptr, field<Word>(tile, 0xC));
        break;
      case 3: // 006166C6
        interpolate_tile_cubic_00616120(tile, nullptr,
                                        reflected_tile_parameter(tile));
        break;
      }
    }
  } else if (void *timing = field<void *>(tile, 0x62)) {
    field<Byte>(timing, 0x29) = 0;
  }
  return field<Word>(tile, 0x29) != previous_x ||
         field<Word>(tile, 0x2D) != previous_y;
}
} // namespace

// Main [00615B10, 00615BD7).
void __fastcall bitmap_sprite_set_tile_region_00615b10(
    void *sprite, void *, Word mode, Word frame_time, Word max_cycles,
    Word start_delay, Word repeat_delay, Word r0, Word r1, Word r2, Word r3) {
  if (void *bitmap = field<void *>(sprite, 0x47)) {
    auto *table = field<const volatile std::uintptr_t *>(bitmap, 0);
    field<Word>(sprite, 0x58) =
        reinterpret_cast<Word(__thiscall *)(void *)>(table[0x14 / 4])(bitmap);
  }
  auto *region = static_cast<char *>(sprite) + 0x7A;
  field<Word>(region, 0) = r0;
  field<Word>(region, 4) = r1;
  field<Word>(region, 8) = r2;
  field<Word>(region, 0xC) = r3;

  const Word extension =
      tile_region_extension_00615ac0(region, nullptr, field<Word>(sprite, 0x58));
  const Word total = field<Word>(sprite, 0x58) + extension;
  field<Word>(sprite, 0x58) = total;
  if (!extension) {
    field<Word>(sprite, 0x86) = 0;
    field<Word>(sprite, 0x82) = 0;
  }

  field<Word>(sprite, 0x54) = 0;
  if (mode == 3) {
    field<Word>(sprite, 0x68) = 3;
    field<float>(sprite, 0x5C) =
        measure_tile_rate_00615f00(static_cast<char *>(sprite) + 0x8A, nullptr, total);
    field<Byte>(sprite, 0x79) = 0;
    field<void *>(sprite, 0xEC) = static_cast<char *>(sprite) + 0x50;
    return;
  }

  field<Word>(sprite, 0x60) = max_cycles;
  field<Word>(sprite, 0x70) = repeat_delay;
  field<float>(sprite, 0x5C) = static_cast<float>(signed_word(frame_time));
  field<Word>(sprite, 0x64) = 0;
  field<Word>(sprite, 0x50) = 0;
  field<Word>(sprite, 0x68) = mode;
  field<Word>(sprite, 0x6C) = start_delay;
  field<Word>(sprite, 0x74) = start_delay;
  field<Byte>(sprite, 0x78) = 0;
  if (mode == 2)
    field<Word>(sprite, 0x58) = total + total - 1u;
}

// Main [00615BE0, 00615C04).
Word __fastcall bitmap_sprite_reset_00615be0(void *sprite, void *) {
  if (field<Word>(sprite, 0x68) == 3) {
    field<Byte>(sprite, 0x79) = 0;
  } else {
    const Word delay = field<Word>(sprite, 0x6C);
    field<Word>(sprite, 0x64) = 0;
    field<Word>(sprite, 0x50) = 0;
    field<Word>(sprite, 0x74) = delay;
    field<Byte>(sprite, 0x78) = 0;
  }
  field<Word>(sprite, 0x54) = 0;
  return 0;
}

// Main [00615D80, 00615D97).
void __fastcall bitmap_sprite_apply_tiling_00615d80(void *sprite, void *,
                                                    Word delta) {
  advance_sprite_frame_00615c10(static_cast<char *>(sprite) + 0x50, nullptr,
                                delta, static_cast<char *>(sprite) + 0x8A);
}

// Main [00615DA0, 00615EBC).
Word __fastcall bitmap_sprite_update_transform_00615da0(
    void *sprite, void *, Word mode, Word a2, Word a3, Word a4, Word a5,
    Word a6, Word limit, Word start_delay, Word delay, Word start_x,
    Word start_y, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17) {
  field<Word>(sprite, 0x9E) = a2;
  field<Word>(sprite, 0xBB) = a3;
  field<Word>(sprite, 0xD3) = a12;
  field<Word>(sprite, 0xBF) = a4;
  field<Word>(sprite, 0xD7) = a13;
  field<Word>(sprite, 0xC3) = a5;
  field<Word>(sprite, 0xDB) = a14;
  field<Word>(sprite, 0xC7) = a6;
  field<Word>(sprite, 0xDF) = a15;
  field<Word>(sprite, 0xA6) = delay;
  field<Word>(sprite, 0xA2) = start_delay;
  field<Word>(sprite, 0xAA) = start_delay;
  field<Word>(sprite, 0x8A) = limit;
  field<Word>(sprite, 0xE3) = a16;
  field<Word>(sprite, 0xCF) = start_y;
  field<Word>(sprite, 0xB7) = start_y;
  field<Word>(sprite, 0xCB) = start_x;
  field<Word>(sprite, 0xB3) = start_x;
  field<Word>(sprite, 0xE7) = a17;
  field<Word>(sprite, 0xEC) = 0;
  field<Word>(sprite, 0x8E) = 0;
  field<Word>(sprite, 0x92) = 0;
  field<Word>(sprite, 0x96) = 0;
  field<Word>(sprite, 0x9A) = mode;
  field<Byte>(sprite, 0xAE) = 0;
  if (mode == 1 || mode == 3)
    field<Word>(sprite, 0xAF) = 0x3f800000u;
  else if (mode == 2 || mode == 4)
    field<Word>(sprite, 0xAF) = 0x40000000u;
  field<Byte>(sprite, 0xEB) = 0;
  return 0;
}

// Main [00615EC0, 00615ECB).
Word __fastcall bitmap_sprite_release_tiles_00615ec0(void *sprite, void *) {
  return reset_tile_state_00615ed0(static_cast<char *>(sprite) + 0x8A, nullptr);
}

// Main [00616750, 006167B3): move the sprite to the new tile position
// without changing the size, including DWORD wrap at either edge.
Byte __fastcall bitmap_sprite_set_tiling_00616750(void *sprite, void *,
                                                  Word ticks) {
  if (!static_cast<Byte>(advance_tile_state_00616500(
          static_cast<char *>(sprite) + 0x8A, nullptr, ticks)))
    return 0;
  const Word old_x = field<Word>(sprite, 8);
  const Word x = field<Word>(sprite, 0xB3);
  if (old_x == x) {
    const Word old_y = field<Word>(sprite, 0xC);
    const Word y = field<Word>(sprite, 0xB7);
    if (old_y == y)
      return 0;
  }
  const Word old_right = field<Word>(sprite, 0x10);
  const Word old_y = field<Word>(sprite, 0xC);
  const Word old_bottom = field<Word>(sprite, 0x14);
  const Word y = field<Word>(sprite, 0xB7);
  field<Word>(sprite, 8) = x;
  field<Word>(sprite, 0xC) = y;
  field<Word>(sprite, 0x10) = x + (old_right - old_x);
  field<Word>(sprite, 0x14) = y + (old_bottom - old_y);
  return 1;
}
} // namespace nr2003::menus
