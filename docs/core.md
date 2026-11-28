# Core game logic

`src/core` contains partial game logic, model services, and runtime support. The recovered static library is not a replacement Main or server EXE. See [component status](components.md).

## Checked model-type logic

The grouped model-tree and pool source has finite native/current instruction checks. The four integer bodies cover 5,616 cases per configuration.

Predicate `00547E20` uses the strict80 compiler path. Debug and Release each pass 4,927 cases, including the separately classified memory prefixes. Its equality and unordered decisions follow the native comparisons.

Evidence is in `.local/core/session-model-type-tree-integer-readable-v1` and `.local/core/session-model-type-predicate-readable-v2`.

## Auxiliary model packets

`ShortModelAuxiliary` supplies the member algorithms at `005A0030` and `005A01E0`. It is an address-only view, not a new object owner. Both functions copy 38 words forward to receiver+4 and keep late packet and argument-home reads.

Both configurations pass 744 finite comparisons. Every native and reachable emitted instruction is covered. Cases include callback mutations, overlapping frames, signed tick bounds, NaN payloads, subnormals, overflow, caller rounding controls, and pending x87 values.

The compiler rule preserves the live index read and lowers only the two final float-to-word stores. No native instruction body is copied. Provider call effects remain explicit; these checks do not qualify the remaining recording callbacks or all callee algorithms.

Evidence is `.local/core/short-model-auxiliary-readable-v1/accepted-current.json`.

Main `00557CB0` and Server `005577C0` share the setup code at `004233F0`. Release checks compare all 184 rows and 52 distinct descriptors. The checks cover shared pointers, default values, and the limits of the reset. Both images bind the setup to CRT slot 3027. Evidence is `.local/main-build/vehicle-setup-native.txt`.

Main `0055C830` and `005743F0`, and Server `0055C340` and `00573F00`, write race and driver telemetry. A Server check sends records `0x80`–`0x86` through two real Win32 mapping views. It checks the payloads and that an unchanged update sends nothing. The check sets the model and summary input directly; it does not run a race. Evidence is `.local/server-build/telemetry-publication-win32.txt`.

The lap publisher at Main `0053C440` and Server `0053BF50` sends record `0x88`. The Server check covers both subscription flags, record order, lap times, and retry after the ring fills. Evidence is `.local/server-build/lap-publication-win32.txt`.

## Embedded car table

The ten pointers at `006F3DC4` use a read-only C++ table. Both car constructors publish its address.
The flag, scalar, damage, damage snapshot, position, and motion entries use C++.
Main `005A1DE0` calls `005A1E30`, which sets AL to one; the caller tests AL. The C++ definition returns `std::uint8_t` to preserve this byte result. Evidence: `.local/core/car-packet-enabled-005a1e30-evidence.json`.
Main `00551990` calls the motion selector at `00551950`. Indices 0–2 select the x, y, and z Float32 samples; other indices select the fallback. The selector returns through x87 ST0. Emitted-object and native-function evidence: `.local/core/car-packet-motion-00551950-evidence.json`.
Main `00554FA0` loads the Float32 at `00BF6360` through x87 ST0. Native callers are `005A2040`, `005A2280`, and `005AB4F0`; the reconstructed packet builder stores the value as Float32. Evidence: `.local/core/car-packet-x87-00554fa0-evidence.json`.
Main `005550A0` returns one when the absolute Float32 at `00BF6DB8` is below `0.1`. Its C++ body keeps the x87 compare to preserve the native status and exception behavior. Evidence: `.local/core/car-packet-convert-005550a0-evidence.json`.
Main `00555080` tests `abs(Float32[00BF6D88]) < 0.1`; unordered values return zero. C++ preserves the x87 compare; the Release object emits `FLD/FABS/FCOMP/FNSTSW`. Native callers: `005A2040` and `005A2280`. Evidence: `.local/core/car-packet-convert-00555080-evidence.json`.
Main `00554F10` scales the Float32 at `00BF6DC8` by `9.549296`, clamps ordered values to `[300, 32000]`, and leaves unordered values on the native pass-through path. Its naked body keeps the extended result in x87 ST0: `005A1E40` chains it into more x87 math, while `005A2040` stores Float32. Other native callers: `005536B0`, `005539C0`, `00553D70`, and `005A2280`. Release object evidence preserves the x87 branch sequence. Evidence: `.local/core/car-packet-rate-00554f10-evidence.json`.
Main `005550C0` tests `abs(Float32[00BF6D88])` against `1.0`; less-than or unordered selects `abs(Float32[00BF6DB8]) > 5.0`, otherwise it tests `atan2(abs(x-z), abs(x)) > 0.35`. C++ retains the x87 operations and status masks; only ordered-greater returns one. Native callers `005A2040` and `005A2280` pass EAX onward with the other predicate results. Evidence: `.local/core/car-packet-value-005550c0-evidence.json`.
Main `005A1DE0` selects a model lookup based on server state, then reads a four-byte value at offset `0x5AE`. It calls `005A1F00` only when the enable result and ratio result's low byte are nonzero. Otherwise it returns `2`. The C++ body preserves the native AL tests. Its native caller is `005A2040`. Evidence: `.local/core/car-packet-mode-005a1de0-evidence.json`.
Main `005A1E40` computes a packet motion ratio from two protected-double fields and the x87 rate. It returns AL as one only when the absolute average motion is greater than `0.01` and the ratio is strictly between `0.85` and `1.17`. Equal or unordered comparisons return zero. The C++ body keeps the x87 operations and status tests. The native body spans `005A1E40`–`005A1EFC` (189 bytes). Evidence: `.local/core/car-packet-ratio-005a1e40-evidence.json`.
Main `005A2040` builds a 64-byte embedded-car packet. It sets the packet count to `0x20` and fills the header, tick, row, rate, and motion fields. It then copies 14 model-frame words to packet offsets `0x04`–`0x38`. The native body spans `005A2040`–`005A224A` (523 bytes). The decompiler shows a `void` function, so the C++ declaration returns `void`. Evidence: `.local/core/embedded-car-packet-005a2040-evidence.json`.
Their Main addresses are `004F6290`, `004F62A0`, `004F62B0`, `004F62C0`, `004F62E0`, and `004F6300`.
Preparation at `004F6190` reloads the configuration pointer before the setup call.
Lane selection at `0052E820` keeps the two separate mode queries on the path that needs them.
Main `004F6200` and Server `004F5D10` use C++ for model updates. The snapshot factories and archive transfers use their own model pools: Main `005BEF60` and `005BF290`, Server `005BEA70` and `005BEDA0`. The full car snapshot path still needs a linked game.

Both Win32 compiler modes keep the ten stock targets in order. They bind both constructors to the same table without a startup initializer.
The stock table is at file offset `002F3DC4` in `NR2003.exe`. These checks do not run the game.

## Checked RTS profile access

`SeriesProfileValue` retains its packed 34-byte layout. `rts_profile_value_setters.cpp` supplies nine const getters at `10002EC0`, `10002ED0`, `10002EE0`, `10002EF0`, `10002F00`, `10002F10`, `10002F20`, `10002F30`, and `10002F40`.

Both actual builds match each four-byte native body exactly. The flag getters return raw AL without normalization. `NextValue` reads the unaligned DWORD at offset `1E`.

The two existing setters retain their code and fixups. Both actual library indexes select sole canonical providers. Evidence is `.local/core/rts-profile-scalar-getters-v1/result.json`.

## CRT memory move

`crt_move_006c5390` at `006C5390` and `crt_move_006d3fa0` at `006D3FA0` use C++. They copy bytes in either direction, return the destination, and clear the direction flag before return.
`check_crt_move` compares both routines with `memmove` across four alignments, overlap offsets from -64 through 64, and lengths from 0 through 128. Native evidence is in `.local/core/crt-move-readable-v1`.

## CRT error and small-heap data

The error table at `0075DA88`, heap header at `0075DB18`, and cursor at `0075FB38` now use C++ initializers. The stock bytes confirm 18 eight-byte records before the header and a cursor pointer back to it. Existing checks cover their values and adjacent layout.

## CRT binary math

The Main `fmod` descriptor at `0075CBC0` uses C++. In Debug and Release, the compiled data matches the stock header and all 16 target addresses.
An isolated Release link also keeps the three targets that enter after the `FXCH` instruction.

## Recorded model tables

The Main recorded model tables at `006F5DC8`, `006F5DEC`, `006F70E0`, and `006F70E8` use C++. The Win32 object matches all 29 stock function addresses in order.
The auxiliary readers use the model index at offset `0x5B2` and a row size of `0x32C` bytes. Playback uses a separate bank.
The Main link probe resolves all four tables and the ten bank data references from `0054C1C0`. The compiled data matches the stock bytes and write permissions.

## Evidence and limits

Native addresses and detailed function evidence remain in source comments and `.local/function-evidence-reference/core.md`. Current build checks are indexed by `.local/current-recovery-verification.json`.

Finite proofs do not establish all model lifetimes, scheduler behavior, exception delivery, shared storage, or complete EXE linkage.

## Main startup clock

The startup clock at `006CB016` now uses C++. It reads Windows file time and stores the low word before the high word at `00F9F278` and `00F9F27C`.
The 64-bit multiply at `006C69F0` also uses C++. Both builds pass the existing clock and 36 multiply cases. Evidence is `.local/main-build/crt-start-time-verified.json`.
The math startup at `006C4E62` installs six conversion callbacks, sets 53-bit x87 precision, and clears pending x87 errors. Both Win32 builds passed these checks.

The renderer diagnostic at `006C75A5` uses the Main stream lock and format routine. Decimal output at `006CBCC3` trims zeros without losing the exponent. The Win32 Release check uses the existing format cases and verifies the pipe output and buffer cleanup. Evidence is `.local/main-build/crt-diagnostic-native.txt`.
Decimal insertion at `006CBC69` and digit conversion at `006D7000` also use C++. Release checks cover fixed and exponent output, alternate decimal separators, and the returned digit record.
The byte flush at `006CC4AC` also uses C++. The Win32 check covers switching from read to write, buffer allocation, and the queued byte when a pipe write fails.
The variadic reads at `006CCDA3`, `006CCDB0`, and `006CCDC0` share one C++ file. A Win32 check covers unaligned input, a cursor that overlaps its input, and the two-byte read at a page boundary.
Float assignment at `006CBD29` and format selection at `006CC019` use C++. Release checks cover exponent case, uppercase format fallback, and output that overlaps the input.
Unsigned division at `006C6980` and remainder at `006C82D0` use the compiler's x86 helpers. The Win32 check covers full-width arithmetic and the integer divide-by-zero exception.
`crt_copysign_006c75e6` at `006C75E6` copies the sign bit from one double to another. It keeps the other bits unchanged. A Win32 Release test covers signs, zero, infinity, and a NaN payload.

The game entry at `0043E5A0` uses C++ for startup, task routing, and ordered cleanup. Its expiration check still uses x87 so the RTS value stays in the register. Both builds pass 12 isolated cases. The cases use recorded providers for the renderer, scheduler, and profile calls. Evidence is `.local/main-build/current-link-obligations.json`.

Main's calendar uses C++ for UTC conversion at `006CAE46`, local time at `006C56C5`, and the worker clock at `006C5825`. Both builds check leap days, the 2038 limit, separate thread storage, daylight changes, and the clock against Windows. Evidence is `.local/main-build/current-link-obligations.json`.

## Main track catalog and game states

The catalog at `005952B0` uses the rebuilt RTS directory search and accepts up to 128 tracks. The two request wrappers at `0056FBC0` and `00570C40` use separate records in the shared task queue. Both builds check directory filtering, row limits, and queued request dispatch.

The track profile reader at `00537390` uses the rebuilt RTS DLL for both registration and loading. The initializer at `00536C80` keeps its original CRT slot. Both builds read generated `track.ini` files and check missing-file defaults, text limits, unit conversion, clamps, and x87 state restoration. Evidence is `.local/main-build/current-link-obligations.json`.

Track scene startup at Main `00572350` and Server `00571E60` clears one pointer in each of 16 rows.
The Release objects keep slot `2716` in both startup tables and write only the original pointer fields.

The live scene loaders at Main `005730E0` and Server `00572BF0` attach track sections, sky, and horizon. They publish the replay receiver only after scene setup succeeds. Isolated Win32 checks cover the release order and receiver updates.

Scene row loading at Main `00573500` and Server `00573010` keeps CRT slot `2715`. Win32 checks cover both packed lists, growth, texture names, and cleanup. Scene sound registration at Main `005AE0A0` and Server `005ADBB0` restores the caller's directory. Win32 checks cover duplicate names, failed sample loads, and release order. The checks use the rebuilt RTS DLL and controlled renderer and sample inputs.

Main's mip reader at `005EA270` and Server's at `005E9D80` use C++. Win32 checks cover mip levels, renderer flags, cache hits, and fallback binding. The Server cache starts at CRT slot `3466`; checks cover tree order and cleanup.

Camera defaults at Main `00567E10` and Server `00567920` use shared C++ and typed x87 operations. Each image matches the prior source on 1,536 cases.

Path texture preparation at Main `005BC1D0` and Server `005BBCE0` keeps the allocation and call order. Win32 checks cover both raceline writers and both groove writers, including column values, filtering, and allocation failure.

The groove and raceline factories use CRT slots `3464` and `3465` in both images. Checks cover allocation, copying, and release through RTS. The Server renderer formatter at `006C70B5` passes checks for device output, redirected output, and write errors.

The path loaders at Main `0050C8D0` and Server `0050C3E0` use C++. Win32 checks cover all 13 filenames, live allocation sizes, spline order, and failure cleanup.
The file readers at Main `0050C630` and Server `0050C140` use the rebuilt RTS DLL and run the full geometry update. On a generated course, both builds match the prior Main code for modes 0, 1, 2, and 11. The checks cover both seam rows, side buffers, and lap distance.

The model setup at Main `0050CD80` and Server `0050C890` selects two banks and uses the live grip values. Checks cover all three wheel directions and the half-scale value. The distance routines at Main `0050B8E0` and Server `0050B3F0` pass checks for weighted distance, frame hints, and lap boundaries.

Both track solvers match the prior Main code on 288 Win32 cases across all four x87 rounding modes. Separate checks cover 128 force cases, 24 offset cases, and the axis routine's flat-normal branch.

The Server AI coefficient loader at `0050E980` reads the base and track files through RTS. A Win32 check covers category overrides and one-time pit profile registration.

Both images use C++ for spline setup and path status text. Win32 checks cover row limits, rounding, lap boundaries, scratch allocation, and signed time. Server floor at `006C4B4F` also passes a Win32 check for the precision exception record.

Replay snapshot builders at Main `00569B10` and Server `00569620` use the rebuilt frame and matrix code. Isolated checks cover all 21 camera kinds, the missing-link fallback, and field-of-view clamps.

Race start at Main `0055B140` and Server `0055AC50` checks the track key before it loads the session. Isolated Win32 checks cover clock updates, replay requests, and failed track loads.

Model preparation at Main `0055A830` and Server `0055A340` checks recorder capacity and sets up 37 receivers. Stage selection at Main `00566E50` and Server `00566960` resets model rows and starts the selected stage. Isolated checks cover recorder failure, receiver order, the restart gate, x87 distance, and damage scale. Full session setup still has unbound calls.

The lap rule at `00415A30` reads the current track from the model record. Mode 2 always limits lap counting. Mode 1 uses the model flag. The Win32 object code matches the field reads and return values in both stock images.

Server `0052EE40` selects mechanical faults. `0052E4A0` writes damage, commits the model snapshot, and queues the report through RTS. Win32 checks cover all seven components, the engine event gate, the model bank, and the report.

Recording stop at Main `00550A10` and Server `00550520` resets the recorder only on the background thread. Win32 checks cover both paths and the Server damage and transfer callbacks.

Both game images use `00410140` to register the roof-flap profile and `00413D90` to set up 48 grid rows. Win32 checks cover the profile fields, grid edits, progress comparisons, and exit order.

Main `0052C120` sets up the track frame and calls the active controller. The controller uses `0051A020` in Main and `00519B30` in Server. Win32 checks cover four scale cases, the response tables, protected writes, and the recorder selection.

Main `0050F1C0` writes the shared track targets and sets up the timer once. The response pointers use the rebuilt Main zero-state image.

Main `0052D910` and Server `0052D420` use the rebuilt reset coordinates, smoothing, and packet writers. Win32 checks cover the writable argument word, frame reloads, the three packet formats, and the Server clock.

Track allocation at Main `0050F780` and Server `0050F290` builds and links segment rows, writes the position scale, and allocates surface samples. Win32 checks use two synthetic segments and cover both success and cleanup after allocation failure.

Surface sampling at Main `005105C0` and Server `005100D0` fills the rows. Win32 checks cover recursive sampling, per-lane seeds, and the values stored for the next lane.

The graphics profile at Main `00573AF0` and Server `00573600` loads the shadow and light distances from `track.ini`. Win32 checks cover registration order and rereads before the renderer calls.

Track models start at Main `00525510` and Server `00525020`. Win32 checks cover all 11 profile groups, signed action ranges, and shared texture release.

Main `00598820` and Server `00598330` read `flaggers.ini` and remove recognized flaggers from the scene list. Win32 checks cover the three flagger types, shared textures, and cleanup when loading fails.

Both images use `00411EB0` to clear old sound banks and load banks for the active car classes. Win32 checks cover the reset index and a live change to the car configuration.

Main `00550490` and Server `0054FFA0` link the 16 chassis parts before they set the update rate. Win32 checks cover the part data, rounding, and force feedback calls without a physical device. The task dispatch table still needs its callback bindings.

Main `00593150` reads the ambient sound positions from `track.ini`. Win32 checks cover the two profile loads, bad counts and positions, and reverse cleanup. The Main playback check covers fade, voice release, and event order.

Both images use `0042AD40` to prepare class views, paint and crew textures, and damage images. Win32 checks cover retries, the memory threshold, and cleanup. The pace car and race car builders still need their original behavior.

Main `0053FAA0` and Server `0053F5B0` publish track metadata and checksums. Win32 checks cover both output addresses, live pit entries, and the four checksums. The post-load stage clears 32 damage event slots and three state fields.

The paired session receive handlers update the grid and record rows. Win32 checks cover phase and selection gates, a 49-row summary, and signed record selectors.

The phase delay uses a fixed receiver in each image. A Win32 check covers the wrapped distance and the 11 group resets. The scene callback runs before the pool reset links all 255 rows.

Main `00568A20` releases four temporary recording references before it reads the model arguments again. The Win32 check covers the reference order and untouched fields.

Server `005A3710` reads the packed engine profile and uses Server state. The Win32 check covers three modes, signed zero, and the fault timestamp.

The client transfer handlers at Main `005B6190` and Server `005B5CA0` map 30 message types. Win32 checks cover admission, oversized messages, lookup replies, clock rows, and lane limits. Some message handlers still need source.

Replay sync at Main `0055BE60` and Server `0055B970` checks the track key, then updates the clock and replay request. Isolated Win32 checks cover clock updates, late packet reads, and the signed timeout. Both replay request handlers reset 48 model rows when replay starts. Retargeting an active request skips that reset.

The live race update at Main `0055B450` and Server `0055AF60` uses the same state and packet rules. Isolated Win32 checks cover state dispatch, recorder requests, and the packed clock. Some calls still need source.

The replay writer in both images keeps the original callback order and record headers. Win32 checks use the rebuilt allocator and cover failed reserves and overlapping writes.

Main named results use the rebuilt table at `006ECD38`. Win32 checks cover all 26 rows, the clock and deadline math, the packed send, and the race update at `0053C770`.

Track setup at Main `00558AA0` and Server `005585B0` uses the rebuilt RTS library. The Win32 check covers the file version, checksum, and parameter limits.

The replay setup codec writes the packed rows and their checksum. The preset loader selects player files, track files, or the track setup. Win32 checks cover both images.
Native evidence is in `.local/replay-setup-codec-native.txt` and `.local/replay-preset-paths-native.txt`.

Setup calibration at `004254D0`, `00425AD0`, and `00424860` uses C++ for both images. Checks cover gear ratios, rounding, bank selection, and clearance. The angle lookup still needs the original image data beyond the first 169 entries.

Native evidence is in `.local/track-scene-load-native.txt`, `.local/track-camera-math-native.txt`, `.local/track-path-textures-native.txt`, `.local/replay-snapshot-rebuild-evidence.txt`, and `.local/setup-calibration-native.txt`. Win32 results are in `.local/server-build`.

The session profile reset at `00454D70` clears seven words and keeps slot `895` in both startup tables.
The Release objects write the same fields in the same order as the stock code.
Server vehicle slots 30 to 71 store the original name, ID, and method table address in that order.
The Release object matches all 42 records. Their Server method tables still need source.
Both Release objects keep slots `2406` and `3473`. The first sets the damage scale to one. The second reads a live word and copies it into the previous slot.
Slots `2636`, `2844`, and `2845` publish the series count and reset two model pools. Both Release objects match every write and keep the three slots in order. Evidence is `.local/main-build/crt-startup-pool-writes.txt`.
Slots `2133` through `2137` set up the master, mechanical, and driver timers. Both Release objects match their rates, labels, and callback references. Main's wear update at `0052F430` uses C++ with 80-bit x87 arithmetic. A Win32 check covers tire wear, lap history, and elapsed time below the float step.
The Main fault timer at `0052F330` writes the next period before it checks for a fault. The Main entry link resolves it and its fault-state update. Win32 checks cover all 13 fault choices and the order of the damage updates. Server's two mechanical callbacks still need source.
The damage mapper at `0052E270` uses C++. The existing Win32 check passes with the rebuilt physics and CRT, including brake rounding and fuel disable flags.
Server's clock and model selector use their own storage. A Win32 check covers all 48 model slots, the selector, and the 80-bit clock return.
The model clock at `00509A20` reads the tick count before it gets the rate. The Win32 check verifies the 80-bit return and masked divide errors.
Main `004F7690` reads one of 13 baseline weights. The Win32 check covers an unaligned model and out-of-range indexes.
Slots `86` through `90` write the five stage names before the method tables. Main and Server use the same native method addresses. The shared stage source covers position, state changes, and selected callbacks. The five tables still need complete method sets. Evidence is `.local/game-session-stage-native.txt`.
Slot `3218` sets up the two shared-memory rings at Main `005B0290` and Server `005AFDA0`. A Win32 check covers the method tables, reverse exit order, heap release, and the overflow pointer left intact by the original reset. Evidence is `.local/server-build/shared-ring-init-native.txt`.

The background clock reset at `0055D060` updates the car packet revision before it resets the 48 client model rows and stops recording. It shares the model clock code with `00563100`. Both builds match 72 x87 cases and check the state changes in order.

The background shutdown at `0055D430` closes the shared voice handles, drains the context, then stops the background services. Model release at `004346F0` drops 48 slots and clears the type tree. Both builds check Windows mappings, context changes, and release order.
Voice attachment at Main `005B0370` and Server `005AFE80` opens the original named events and version-3 mapping. A Win32 check covers missing resources, ring positions, event rights, and detach. Neither executable has a working entry link. Evidence is `.local/server-build/voice-transport-native.txt`.
Main task setup at `0056F380` initializes the queue and all 125 request records. Server context startup at `005C2070` clears 44 rows. Server loopback setup at `005CE9C0` clamps the four settings in place. Evidence is `.local/server-build/background-network-startup-native.txt`.
Background startup at Main `0055D0E0` and Server `0055CBF0` compiles as C++. Win32 checks cover telemetry, both 50-record replay banks, input events and rebinding, and Main car setup `0051A730`. The full startup did not run. Evidence is `.local/main-build/background-startup-native.txt`.
The task dispatchers at Main `005BAD80` and Server `005BA890` match the phase masks in their 111-row tables. The callback tables are not fully bound. Evidence is `.local/background-task-dispatch-closure.json`.

Server shutdown at `0055CF40` uses separate storage and the same voice cleanup as Main. Release checks cover 44 context rows, one close report through RTS, six transports, both 192-node pools, and Server model teardown at `004346F0`. Race finalization and session exit compile. An isolated check covers all 72 interface calls in order, including a callback that replaces a live list. The full paths still need providers. Evidence is `.local/server-build/background-shutdown-native.txt`.
Server record publishers at `0053A680` and `0053A8E0` send summaries and results to shared memory. An isolated Win32 check covers queue wrap, overflow, retry, and completed and live result rows. The full startup path still needs the record constructor. Evidence is `.local/server-build/background-records-native.txt`.
The session bank at Server `00578140` shares teardown code with Main `00578630` and uses separate pools. A Win32 check covers nested payload release, list repair, and a callback that changes the active group and pool.
Main and Server initialize the environment at `004150A0`. Both Win32 checks cover the timer tables, countdowns, flags, and a peer callback that changes the new flags. The full update needs the peer from CRT row 220. Evidence is `.local/startup-record-environment-native.txt`.
Server client model unlink at `00563240` shares the replay unlink code. An isolated check covers moving the head, unlinking a single row, and release of all four reference groups. Evidence is `.local/server-build/model-unlink-native.txt`.
Server recorder shutdown at `00500240` passed cleanup with the rebuilt RTS allocator. The check covers scratch and live events, borrowed owners, and reverse cleanup of parked events. The full recorder reset did not run.

Server track cleanup at `005736D0` calls the recovered section, model, render, path, car, and chassis cleanup code. Main and Server checks cover a live section replacement, 1,024 render rows, RTS track segment frees, and a car callback that changes the row count. Both chassis archive callbacks passed checks for cabinet lookup, release order, retries, and disabled archives. The full track cleanup did not run. Evidence is `.local/server-build/background-shutdown-native.txt`.
Both track folder entries pass a check with the rebuilt RTS DLL for success, a missing tracks folder, and a missing track. Each failure keeps the last directory reached.
Server settings names at `004243D0` and `00424430` use the active and default series. The check covers both modes, the 24-byte category limit, and an empty series list.
Main `00567D10` and Server `00567820` share the track camera startup. Both Win32 checks preserve the x87 clamp and pass generated version 0, 1, and 2 camera files through rebuilt RTS. A bad track camera count leaves the live defaults in place. The complete track startup did not run. Evidence is `.local/server-build/track-camera-start-native.txt`.
Both view startup entries at `0043E9B0` load the named track sections from `track.ini`. Win32 checks use rebuilt RTS and each image's own scanner. They cover repeated loads, equal start positions, invalid rows, and count limits. Evidence is `.local/server-build/track-view-start-native.txt`.
The named-section query at `00450E40` passed checks in both builds. It keeps the first match found by binary search and copies the exact bounds, including signed zero. The checks also cover wrapped ranges, NaNs, and x87 flags. Evidence is `.local/server-build/track-named-section-query-native.txt`.

Race finalization at `00567140` checks the request, ends the interfaces, and scans 48 client rows. Session exit at `0055A910` clears remote rows, drains the current context, and queues foreground cleanup. Both builds check these paths with recorded callbacks. Deeper track and recording services still block the link. Evidence is `.local/main-build/current-link-obligations.json`.

The track step at `0051AAC0` binds 38 numeric values across 50 operands. Seven values also serve other callers. Both builds match the original bytes and operand widths. This check does not run the full track step. Evidence is `.local/main-build/current-link-obligations.json`.

The track frame at `0052C640` reads 16 writable settings from the shared coefficient table at `0074AA70`. Both builds match the initial bytes and all 22 x87 operands. This does not run the full frame.

The track bank entry at `0052E0A0` uses C++ for the model link and keeps the native x87 conversion. Both builds check all four rounding modes, the invalid flag, and the first item in the x87 stack. The detach call removes the same model.

The track interpolator at `005677D1` uses C++ for the curve. Its x87 conversion still follows the caller's rounding mode. Both builds pass 480 cases across 12 x87 settings and keep EDX and the value below the result in ST0. The model selector at `00432D10` reads the live car context, including its override.

The track model at `0050CD80` uses C++ to select its banks and write 16 response values. Both builds match those values in 288 generated cases, including signed zero. The car map and template directory keep the original records and pointer order without copying the original addresses into the rebuilt EXE.

Track FPU save and restore at `0056772E` and `0056775D` keep only the x87 instructions that save, restore, and load the control word. Both builds check all four rounding modes and the restored stack.

Main wide mapping at `006D5D98` shares code with SierraUp but not its locale state. Both builds check ANSI and Unicode maps, truncated sort keys, the DBCS classification check, and the wide output error at `006D719D`.

The initializer at `0059D9D0` resets 64 rows and registers 30 game states. Both builds check all labels, release slots, and ten recovered readers. The result and lap readers use shared data, native copy widths, and row-stamp merges. The other 20 readers and two release callbacks still need source. Evidence is `.local/main-result-readers-native.txt`.

Main and Server share the task-state exchange code, but each keeps its own 64 rows, locks, and timing data. Server acquires at `005F86C0` and releases at `005F87C0`. Both builds check that a read can change its row index and that release clears the original row. This does not start a race or the Server task loop.

Main and Server build four pointer lists and publish 15 interface slots. Both builds check the model write bounds and preserve NaN values during the scalar clamps. The Server keeps 15 typed base addresses in its own zero-filled storage. Evidence is `.local/interface-publication-native.txt`.

The interface methods at `005390E0`, `00539180`, and `00539230` reset, begin, and finalize the session lists. Both builds check all 109 calls, changes made by callbacks, and the final session number.

The Main game-view code shares 78 address views in the existing zero-filled region. The built objects keep all 78 offsets, including the common deadline at `00F99A7C`. Evidence is `.local/main-game-view-cell-operands.json`. This does not qualify the game-view network paths.

Both builds check 16 initialized game-view values. These include the selection bounds, the pending name format, and the pointer to the wide chat prefix. The checks use the source getters and do not contact a server.

## Short-model unpacking

C++ replaces the unpack body at `005A2CC0..005A2D6A` and both math helpers at `00516E0A` and `005BEAF0`. The unpack comparison passes 252 cases per stream. It covers six ordered float-word stores, late output pointers, selected aliases, callback effects, and the reused packet argument home.

Both math helpers return the live extended value in ST0. Instruction-level checks cover their real compiled multiply and tangent pipelines. The old void position declaration and assembly implementations are removed.

Evidence is `.local/core/short-model-unpack-readable-v1/accepted-current.json`. Provider effects, private frames, x87 condition bits, saved FPU pointers, and unmasked exception delivery remain separate boundaries.

## Multibyte case table

The multibyte case routine at `006D6224` now uses C++. It reads the Win32 lead-byte ranges and fills the existing type and case tables. A local check covered all 256 byte values for code page 932 and an invalid code page.

## Track pose and velocity

The track pose entry at `005F5A40` passes the original argument words to the frame provider. The velocity routine at `005F59F0` copies three words and stores both rotation results with x87 arithmetic.
Both builds passed a local test for raw argument bits, the second vector, and overlapping inputs. The test does not cover x87 status bits, exceptions, or private caller stacks.
Evidence stays in `.local/network/recording-callbacks-native-v1/track-velocity-proof.json`.

The position writer at `005F58D0` passes two argument homes as outputs and converts both values through the rebuilt CRT routine at `006C5018`. A local fixture checked those homes, all eleven output pointers, and reads after an overlapping copy. The fixture used a synthetic coordinate provider.
Evidence is `.local/network/recording-callbacks-native-v1/track-position-proof.json`.

The pose routine at `0052C540` now uses C++ for the callback, rotation, and position update. It shares the three x87 operations with the vehicle code. Both builds passed a local test for the two offset pairs and the callback angle. Evidence is `.local/network/recording-callbacks-native-v1/track-pose-proof.json`.

Track reset setup at `005A1D30` calls seven descriptors in order. Both builds check the fourth range read after the first three calls. The descriptor math at `005BEA40` matches all six output words and the x87 flags and control word in 51,480 cases per build. Evidence is `.local/main-build/current-link-obligations.json`.
