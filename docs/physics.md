# Physics

`src/physics` contains partial game physics and RTS support code. Compiling these functions does not produce a complete game or RTS DLL. See [component status](components.md).

## Checked material functions

`track_material.cpp` groups the material mapper, initializer `00579CD0..00579D5D`, and force solver `00579F10..0057A119`.

The initializer uses the extended-x87 compiler path. Its native and actual-object comparison covers 1,152 cases per stream. The current object transfer retains all non-debug code, data, and external bindings.

The force solver uses its own strict80 path and returns the actual extended value. Its comparison covers 21,204 cases in each native, Debug, and Release stream, including the two genuine native helper bodies.

The force proof retains original argument-home reads and writes, selected aliases, public bytes, caller control word, pending x87 values, and masked exception flags. Scalar bits remain literal. Only genuine integer pointer publications use private-vector address roles; numeric coincidence does not create a pointer role.

These functions require the declared Clang i386 extended-precision profile. An ordinary MSVC `long double` declaration does not establish that profile.

Server `00579A20` and its lookups at `00579990` and `005799B0` match the original bytes after the check resolves their object references.
The check also matches the instructions around the calls at `00575A25` and `00576586`. It does not cover the complete collision solvers or runtime behavior.

## Track frame

C++ replaces `005F5960..005F59EB` and the integer conversion at `006C5018..006C503E`. Native and compiled-object comparisons pass 720 cases per stream.

The frame keeps the real 14-word coordinate call, the overwritten receiver home, late input reads, and ordered output stores. The conversion uses ST0, returns EAX/EDX, and restores caller rounding. Its recompiled interface treats ECX as scratch.

Evidence is `.local/physics/track-frame-readable-v1/accepted-current.json`. These checks cover declared coordinate-provider effects, not its full algorithm, C1, unmasked traps, or arbitrary private-stack aliases.

Main `005150FA` and Server `00514C0A` share the C++ coordinate solver. Each keeps its own track state. Surface curves and noise also use C++ at Main `00513EAA` and Server `005139BA`.

Both builds match 8,064 coordinate cases and 5,184 direct surface cases per program. The checks cover aliased outputs, straight and curved segments, all x87 rounding and precision settings, and up to four live caller values. They compare stored bits and masked exceptions, not caller-saved condition flags or unmasked traps.

Main `00516E5A` and Server `0051696A` return a distance scale for a curved track segment and zero for other segments. The Release bodies match the stock bytes outside the fields that refer to data. See `.local/startup-integration-check/release-paired-render-routes-surface-result-queue-coff.json`.

Main `00573D20` and Server `00573830` now use C++. Each Release object reads its own day mode byte once and returns a full 32-bit zero or one, with one for night. Both checked stock callers test AL. The pit worker and render route callers remain unbound. See `.local/startup-integration-check/release-paired-night-query-pointer-recorder-coff.json`.

The category loader at `00529B90` uses C++ for both temporary profiles. Both builds read five generated sections through rebuilt RTS and keep defaults for missing files and keys.

The AI coefficient loader at `0050EE70` uses C++ for all 144 records. Both builds load generated general, category, and track sections through rebuilt RTS. An absent key keeps its default; a track override replaces the general value only for the selected category.

Main `00587010` and Server `00586B20` assign the track bump map. The source keeps the renderer check, tree choice, and directory restoration. It keeps the old map if loading or mip conversion fails. The fixed and walled section archives install the callback around the appearance transfer and clear it even if the transfer fails. See `.local/paired-track-bump-proof/`.

## Track descriptor startup

Startup rows 3461–3463 register `TSODescriptor`, `TSOReferenceDescriptor`, and `TrackDetailDescriptor` in both builds. The Main entries are `005E4CC0`, `005E4D30`, and `005E4DA0`. The Server entries are `005E47D0`, `005E4840`, and `005E48B0`.

The Release object files keep three separate six-method tables in read-only storage for each build. Each startup row refers to the correct member of the compiled library. The object checks cover registration writes, stack arguments that the original code reuses, and how the copy and archive methods return results.

The checks do not cover every register value at the `TSOReferenceDescriptor` child clone call. They do not cover track loading in the game. See `.local/startup-integration-check/release-paired-track-descriptor-startup-coff.json`.

Startup row 3458 registers `X_SectionDescriptor` at Main `005E4B60` and Server `005E4670`. The factory allocates 75 bytes. The Release object files keep separate read-only tables for `X_SectionDescriptor` and its `NodeDescriptor` base. Each table has nine methods.

The object check covers both registration records, the call arguments, and the version 3 archive path. Older files store four numbers as 64-bit floats. The archive reads them through one shared temporary value and narrows them with x87 instructions. The check does not cover track loading. See `.local/startup-integration-check/release-paired-x-section-startup-coff.json`.

Startup row 3456 registers `TrackDescriptor` at Main `005E4A80` and Server `005E4590`. The factory allocates 81 bytes. The Release object check matched each row to its library member and checked the order of the six read-only methods.

The check also covers the stack slots used by the allocation and copy methods, and selected parts of the version 8 archive method. The archive uses one shared slot for persistent objects. It writes each result back only on success. See `.local/startup-integration-check/release-paired-track-descriptor-crt3456-coff.json`. This does not check track loading.

Startup row 3457 registers `SegmentDescriptor` at Main `005E4AF0` and Server `005E4600`. The factory allocates 106 bytes. Both library members contain the six read-only methods. The archive reads three child arrays, checks the angles, then reads two row arrays.

The Release object check matches the order of 42 instructions in the x87 chord check, with addresses and stack locations checked separately. Each build calls its own `acos` routine. See `.local/startup-integration-check/release-paired-track-descriptor-crt3457-coff.json`. This check does not cover track loading.

Startup rows 3459 and 3460 register `F_SectionDescriptor` and `W_SectionDescriptor`. The Main entries are `005E4BE0` and `005E4C50`; the Server entries are `005E46F0` and `005E4760`. Their factories allocate 295 and 97 bytes. Each has a separate nine-method table in read-only storage.

The Release object check covers the registration records, child-copy calls, six lane calls per archive, and four scale channels. The Main appearance archive at `005E2DF0` uses C++ and reads the callback from its existing storage. The object check also confirms that both publishers use their own build's callback storage. See `.local/startup-integration-check/release-paired-section-crt3459-3460-coff.json`. This does not check track loading.

Startup row 3454 registers `AppNodeDescriptor` at Main `005D8B40` and Server `005D8650`. Both factories allocate 76 bytes. Each build uses its own six-method table and register record. Server now has its own `ChildNodeDescriptor` and `GroupingNodeDescriptor` bases.

Server startup row 3446 registers `AppearanceDescriptor` at `005D82C0`. The factory allocates 157 bytes. Its version 2 archive at `005E2900` uses the callback at Server `00F6D450`, separate from Main `00F6E3E0`.

The Release object check covers all three startup bindings, method order, and the distinct stack locations for archive versions, allocation, and copy results. The check covers calls through graph tables, but not which graph receives a call in the game. See `.local/startup-integration-check/release-appearance-app-node-coff.json`.

| Startup row | Descriptor | Main entry | Server entry | Archive version |
|---|---|---|---|---:|
| 3426 | Group | Existing | `005D7970` | 1 |
| 3447 | Shape | Existing | `005D8330` | 1 |
| 3448 | Point Light | `005D8890` | `005D83A0` | 3 |
| 3449 | Infinite Light | `005D8900` | `005D8410` | 2 |
| 3450 | Portal | `005D8970` | `005D8480` | 1 |

The Release object check binds eight startup entries and checks their six-method tables. The light archives keep separate local version words. When they read old colors, six x87 products go straight to 32-bit floats without a 64-bit store in between. Point Light rereads the archive mode after the scalar path.

Server Shape passes the register result of the opening description call to its first child. The object check follows that result through the real Win32 unlock call. It does not identify the objects supplied by the game or cover track loading. See `.local/startup-integration-check/release-group-shape-light-portal-coff.json`.

| Startup row | Descriptor | Main entry | Server entry | Archive version |
|---|---|---|---|---:|
| 3427 | LodSwitch | Existing | `005D79E0` | 2 |
| 3428 | StateSwitch | Existing | `005D7A50` | 2 |
| 3451 | Progressive Modification | `005D89E0` | `005D84F0` | 1 |
| 3452 | Progressive Mesh | `005D8A50` | `005D8560` | 1 |

The Release object check covers the six new startup entries, method tables, archive version stack slots, and child callback order. StateSwitch saves the archive scope byte in the original argument slot and does not restore it after a failed child transfer.

In both builds, the Progressive Mesh description passes the live EDX register to the first child that uses it. In Main, the two unlock paths call the Win32 `LeaveCriticalSection` import. Eleven Main Release object bodies match stock through their return instructions after accounting for linker addresses. This covers the unlock paths, buffer flush, description setup, and the Mesh and Clone description calls.

The static check does not prove the EDX value that the formatter and file writer pass into a recursive unlock. See `.local/startup-integration-check/release-main-description-register-bridge-coff.json`.

| Startup row | Descriptor | Main entry | Server entry | Archive version |
|---|---|---|---|---:|
| 3429 | Animated Transform | Existing | `005D7AC0` | 1 |
| 3430 | Transform | Existing | `005D7B30` | 1 |
| 3431 | Billboard | Existing | `005D7BA0` | 1 |

The Server Release objects keep the original startup order and method tables with seven, seven, and six entries. The checks cover the archive version stack slots and the order of copy and release calls.

Animated Transform's seventh method copies the name and key data and retains the original child. The graph copy instead calls the child's clone method. Static checks do not identify which game objects call the seventh method. See `.local/startup-integration-check/release-server-transform-animated-billboard-coff.json`.

### Server vertex descriptors

| Startup row | Descriptor | Server entry |
|---|---|---|
| 3432 | Self Lighting | `005D7C20` |
| 3433 | Texture Coords | `005D7C90` |
| 3434 | Plain Vertex List | `005D7D10` |
| 3435 | Region Morph Vertex List | `005D7D90` |
| 3436 | Morph Vertex List | `005D7E10` |
| 3437 | LOD Morph Vertex List | `005D7E90` |
| 3438 | State Morph Vertex List | `005D7F10` |
| 3439 | Spanning Vertex List | `005D7F90` |

The Release object check covers the eight startup entries, their method tables, and nine separate base, secondary, and visitor tables. Vertex List owns the shared index allocator at `005DDCF0`. Morph and Spanning use the distinct channel allocator at `005D9B20`.

The checks cover the lighting formatter registers, the incoming archive version slots, and the three x87 coordinate stores in the checked vertex accessors. Spanning's last row copy keeps the source column in ECX. See `.local/startup-integration-check/release-server-vertex-descriptors-coff.json`. These checks do not cover track loading in the game.

### Triangle, BiCubic, and Geometry descriptors

| Startup row | Descriptor | Main entry | Server entry |
|---|---|---|---|
| 3440 | Triangle Strip | Unchanged | `005D8000` |
| 3441 | Triangle Fan | Unchanged | `005D8070` |
| 3442 | Triangle List | Unchanged | `005D80E0` |
| 3443 | BiCubic Patch | `005D8650` | `005D8160` |
| 3444 | Geometry | `005D86C0` (unchanged) | `005D81D0` |

The three Server triangle types share the primitive base at table `006F7824` and the index allocator at `005DDCF0`. Their archives keep separate version words for the object, primitive, and triangle layers. They reject a triangle index count greater than `0x4098` as a signed value.

BiCubic uses the primitive base in both builds. Its copy moves the 112 bytes at offset `0x10` without floating-point arithmetic. Server Geometry instead uses RendererObject and has six methods at table `006F78B0`. It reads the second child after releasing the first and clears both child slots after both release calls.

The Release object checks cover the registration records, method order, archive argument slots, and calls to child methods. See `.local/startup-integration-check/release-triangles-bicubic-geometry-coff.json` and `.local/paired-triangles-bicubic-geometry-native.json`. These checks do not cover track loading in the game.

## Collision records

C++ sets the collision normal at `00575780` and the model reciprocals at `005F5FA0`. Both builds match 6,144 paired cases, including unaligned records, signed zero, NaNs, and all x87 rounding and precision settings.

The checks cover stored bytes and masked x87 status flags. The normal's dispatch table still needs source; the check does not call its methods.

The Main and Server model banks share helpers only where the paired stock bodies match and do not refer to image-specific data. The Release check confirms five call interfaces and one external game-code reference. Main's contact pass and Server's collision tables remain separate. Evidence is `.local/startup-integration-check/bank-named-release-coff.json`.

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
The Server force check is `.local/startup-integration-check/server-collision-material-coff-release.json`.

Native addresses and detailed function evidence remain in source comments and `.local/function-evidence-reference/physics.md`. The [runtime page](runtime.md) records checked RTS profile and import boundaries.

The finite proofs do not qualify unmasked exceptions, arbitrary physical frames, all callers, complete vehicle behavior, image placement, or full-game linkage. Original code and assets remain local and unexecuted.
