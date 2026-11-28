# Physics

`src/physics` contains partial game physics and RTS support code. Compiling these functions does not produce a complete game or RTS DLL. See [component status](components.md).

## Checked material functions

`track_material.cpp` groups the material mapper, initializer `00579CD0..00579D5D`, and force solver `00579F10..0057A119`.

The initializer uses the extended-x87 compiler path. Its native and actual-object comparison covers 1,152 cases per stream. The current object transfer retains all non-debug code, data, and external bindings.

The force solver uses its own strict80 path and returns the actual extended value. Its comparison covers 21,204 cases in each native, Debug, and Release stream, including the two genuine native helper bodies.

The force proof retains original argument-home reads and writes, selected aliases, public bytes, caller control word, pending x87 values, and masked exception flags. Scalar bits remain literal. Only genuine integer pointer publications use private-vector address roles; numeric coincidence does not create a pointer role.

These functions require the declared Clang i386 extended-precision profile. An ordinary MSVC `long double` declaration does not establish that profile.

## Track frame

C++ replaces `005F5960..005F59EB` and the integer conversion at `006C5018..006C503E`. Native and compiled-object comparisons pass 720 cases per stream.

The frame keeps the real 14-word coordinate call, the overwritten receiver home, late input reads, and ordered output stores. The conversion uses ST0, returns EAX/EDX, and restores caller rounding. Its recompiled interface treats ECX as scratch.

Evidence is `.local/physics/track-frame-readable-v1/accepted-current.json`. These checks cover declared coordinate-provider effects, not its full algorithm, C1, unmasked traps, or arbitrary private-stack aliases.

Main `005150FA` and Server `00514C0A` share the C++ coordinate solver. Each keeps its own track state. Surface curves and noise also use C++ at Main `00513EAA` and Server `005139BA`.

Both builds match 8,064 coordinate cases and 5,184 direct surface cases per program. The checks cover aliased outputs, straight and curved segments, all x87 rounding and precision settings, and up to four live caller values. They compare stored bits and masked exceptions, not caller-saved condition flags or unmasked traps.

The category loader at `00529B90` uses C++ for both temporary profiles. Both builds read five generated sections through rebuilt RTS and keep defaults for missing files and keys.

The AI coefficient loader at `0050EE70` uses C++ for all 144 records. Both builds load generated general, category, and track sections through rebuilt RTS. An absent key keeps its default; a track override replaces the general value only for the selected category.

## Collision records

C++ sets the collision normal at `00575780` and the model reciprocals at `005F5FA0`. Both builds match 6,144 paired cases, including unaligned records, signed zero, NaNs, and all x87 rounding and precision settings.

The checks cover stored bytes and masked x87 status flags. The normal's dispatch table still needs source; the check does not call its methods.

Model startup at `004F5990` initializes 48 records and 48 auxiliary records in C++. An isolated x86 check confirms which bytes change and checks the rounded step at 60 and 36 ticks per second.

Pit-lane dispatch at `00536210` and `00536280` keeps the selected entry index and returns the backend value without rounding. Isolated Debug and Release x86 checks cover both lanes, negative indices, the special entry, and an extended-precision distance. The built code uses an indirect tail jump in both configurations.

Main and Server own separate 144-row coefficient tables at `0074AA70` and `00749AD8`. The compiled rows and 288 string references match each original file.

Server's wear update at `0052EF40` reads the race clock and coefficient table. One isolated x86 check covers the mode multiplier, wheel limits, and lap history. A separate check covers the damage update at `0052E9B0`, including the damage totals, limits, and surface drag.

Main `0052F0A0` and Server `0052EBB0` share the C++ drag calculation and use separate coefficient tables. The Main check matches 7,680 cases against the previous instruction translation. It checks the stored bytes and masked x87 flags at all four rounding modes and three precision settings.

Main `0051F8D0` and Server `0051F3E0` calculate wheel grip in C++. Both match the previous rebuilt assembly in 384 cases, including the full x87 result, stored grip, and exception flags. A separate check reads each image's live damage row and reaches all three damage levels.

Main and Server `0040BDE0` use C++ to write a protected double. A Win32 check covers both pools, cell moves, and detection of a changed check word. Main `00551E10` also uses C++ and writes the clamped feedback and control word.

## Directory wrapper source

C++ replaces the assembly wrappers at `10006900` and `100060D0`. Each configuration passes 8,084 finite interface comparisons, covering all 57 native and 73 emitted instructions. The six-word packet remains contiguous; its measured distance from the public argument home is 28 bytes in both streams.

These checks do not qualify whole functions or arbitrary custom dispatchers. Direct routes still read and rewrite argument homes with the same values, unlike the native tails. Those accesses remain recorded, not hidden. Evidence is `.local/physics/rts-directory-frames-readable-v1/actual-parent-03/result.json`; it explicitly grants no full source qualification.

## Evidence and limits

Initializer evidence is `.local/physics/track-material-initialize-readable-v1`, including `current-object-transfer-v1.json`. Force evidence is `.local/physics/model-material-force-readable-v1/parent-static-04/result.json`.

Native addresses and detailed function evidence remain in source comments and `.local/function-evidence-reference/physics.md`. The [runtime page](runtime.md) records checked RTS profile and import boundaries.

The finite proofs do not qualify unmasked exceptions, arbitrary physical frames, all callers, complete vehicle behavior, image placement, or full-game linkage. Original code and assets remain local and unexecuted.
