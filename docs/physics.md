# Physics

`src/physics` contains C++ source for track descriptors, track materials, collision solvers, vehicle dynamics, and RTS directory wrappers.
Main and Server link their respective physics routines into `NR2003.exe` and `server.exe`.
See [component status](components.md) for component-level build boundaries.

## Track materials and force solver

`track_material.cpp` implements the material mapper, material initializer (`0x00579CD0..0x00579D5D`), and force solver (`0x00579F10..0x0057A119`).
These routines compile with the Clang 32-bit x86 extended-precision profile to keep 80-bit x87 intermediate math.
Ordinary MSVC `long double` uses 64-bit precision and does not match the stock x87 profile.
Server supplies its corresponding lookup and force paths at `0x00579990`, `0x005799B0`, and `0x00579A20`.

## Track frame and surface geometry

C++ replaces the track frame entry (`0x005F5960..0x005F59EB`) and x87 integer conversion (`0x006C5018..0x006C503E`).
Main (`0x005150FA`) and Server (`0x00514C0A`) share the coordinate solver while keeping separate track state.
Surface curves and noise use C++ at Main `0x00513EAA` and Server `0x005139BA`.
Curved-segment distance scaling uses Main `0x00516E5A` and Server `0x0051696A`, and day or night queries use Main `0x00573D20` and Server `0x00573830`.

Category coefficients load at `0x00529B90`, and all 144 AI coefficient records load at `0x0050EE70` through rebuilt `rts.dll`.
Track bump-map assignment uses Main `0x00587010` and Server `0x00586B20`.

## Track and scene descriptors

Both Main and Server register track, section, lighting, switch, vertex, and primitive descriptors during CRT startup:

| Startup rows | Descriptor family | Main entries | Server entries |
| --- | --- | --- | --- |
| 3426 to 3431 | Group, LodSwitch, StateSwitch, Transform, AnimatedTransform, Billboard | Recovered | `0x005D7970` to `0x005D7BA0` |
| 3432 to 3439 | SelfLighting, TextureCoords, and six VertexList variants | Recovered | `0x005D7C20` to `0x005D7F90` |
| 3440 to 3444 | TriangleStrip, TriangleFan, TriangleList, BiCubicPatch, Geometry | `0x005D8650`, `0x005D86C0` | `0x005D8000` to `0x005D81D0` |
| 3446 to 3454 | Appearance, Shape, PointLight, InfiniteLight, Portal, ProgressiveMesh, AppNode | `0x005D8890` to `0x005D8B40` | `0x005D82C0` to `0x005D8650` |
| 3456 to 3463 | Track, Segment, X_Section, F_Section, W_Section, TSO, TSOReference, TrackDetail | `0x005E4A80` to `0x005E4DA0` | `0x005E4590` to `0x005E48B0` |

Server triangle descriptors share the primitive base table at `0x006F7824` and index allocator `0x005DDCF0`.
They reject signed triangle index counts greater than `0x4098`.

## Collision, wear, grip, and pit dispatch

C++ implements the core vehicle and collision routines linked into Main and Server:

- Collision normal setup (`0x00575780`) and model reciprocals (`0x005F5FA0`).
- Model bank startup (`0x004F5990`) for 48 primary records and 48 auxiliary records at 60 and 36 ticks per second.
- Pit-lane dispatch (`0x00536210`, `0x00536280`) returning unrounded extended-precision distances.
- Separate 144-row coefficient tables at Main `0x0074AA70` and Server `0x00749AD8`.
- Server tire wear (`0x0052EF40`) and damage updates (`0x0052E9B0`).
- Shared drag calculation at Main `0x0052F0A0` and Server `0x0052EBB0`, and wheel grip at Main `0x0051F8D0` and Server `0x0051F3E0`.
- Protected double writes (`0x0040BDE0`) and clamped feedback control writes (`0x00551E10`).

## RTS directory wrappers

C++ implements the RTS directory wrappers at `0x10006900` and `0x100060D0`.
Both wrappers preserve the six-word packet layout and argument spacing required by callers.

## Known limits

Static instruction comparisons and isolated math tests do not prove full-race vehicle physics or live track loading.
Unmasked floating-point exceptions and full multiplayer collision behavior remain untested.
Original game executables never run during recovery.
