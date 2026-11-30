# Core game logic

`src/core` contains partial game logic, model services, and runtime support. The recovered static library is not a replacement Main or server EXE. See [component status](components.md).

Server window startup and shutdown use source for the resource manager (`006125D0`, `006125E0`) and image load and release (`0060E1C0`, `0060E310`). They also use source for view cleanup (`0060E760`) and registry cleanup (`00611490`). The six link errors are gone. See `.local/server-build/window-lifecycle-link-batch-closure.txt`.

Server CRT row 3494 initializes the foreground pointer at `00F741D8`. It installs the base and derived method tables and registers an exit callback that does not free the static record. Startup at `006192E0` sets up the event ring and overlay after the base startup succeeds. Startup failure after that point and normal shutdown use `00619340` to clear the enabled and polling bytes. Sampling checks each byte guard before reading its button word. See `.local/startup-integration-check/release-server-foreground-pointer-startup-guarded-coff.json`.

Server now has both window-mode selectors. Startup at `0060E130` always matches the requested format and applies the mode. The later selector at `0060E8E0` allows any format when requested, skips the setter for the current mode, and updates pointer and view geometry after success. The Release object check covers both paths, the shared renderer cache, and the Server storage bindings. Renderer setup at `005D2D00` and the dialog startup and shutdown still need source. See `.local/startup-integration-check/release-server-window-mode-selectors-coff.json`.

Main CRT row 3494 initializes the foreground pointer at `00F75168` and registers its exit callback. The Release archive has all eight base slots and ten derived slots in stock order. The exit callback restores the base table without freeing the static record; the separate deleting slots return the receiver and use bit 0 of the stack argument to decide whether to free. The sampling entry at `00619B80` calls the same update function as the derived table. See `.local/startup-integration-check/release-paired-night-query-pointer-recorder-coff.json`.

The resource manager's pointer getter is separate from that startup entry: Main `00611DB0`, Server `006118C0`. The paired constructor bodies match. The paired load and release routines also match after the checked address fields. The Server voice code still lacks verified resource constructors, dispatch entries, and allocator bindings. See `.local/paired-session-voice-resource-manager-native.json`.

Dialog startup at `00603900` and shutdown at `006039E0` remain unresolved. The six factories still need Server providers for cache, session, and control operations. The existing zero-filled storage owns all seven dialog slots. See `.local/server-build/window-dialog-startup-closure.txt`.

## Checked model-type logic

The grouped model-tree and pool source has finite native/current instruction checks. The four integer bodies cover 5,616 cases per configuration.

Predicate `00547E20` uses the strict80 compiler path. Debug and Release each pass 4,927 cases, including the separately classified memory prefixes. Its equality and unordered decisions follow the native comparisons.

Evidence is in `.local/core/session-model-type-tree-integer-readable-v1` and `.local/core/session-model-type-predicate-readable-v2`.

## Auxiliary model packets

`ShortModelAuxiliary` supplies the member algorithms at `005A0030` and `005A01E0`. It is an address-only view, not a new object owner. Both functions copy 38 words forward to receiver+4 and keep late packet and argument-home reads.

Both configurations pass 744 finite comparisons. Every native and reachable emitted instruction is covered. Cases include callback mutations, overlapping frames, signed tick bounds, NaN payloads, subnormals, overflow, caller rounding controls, and pending x87 values.

The compiler rule preserves the live index read and lowers only the two final float-to-word stores. No native instruction body is copied. Provider call effects remain explicit; these checks do not qualify the remaining recording callbacks or all callee algorithms.

Evidence is `.local/core/short-model-auxiliary-readable-v1/accepted-current.json`.

The Main phase-four receiver at `0055C420` accepts single-model and grouped packets. The single-model path reads the packet index again for the auxiliary row and again after the model updates to mark the packet seen. The grouped path at `005B0E60` updates the position across active rows and rereads the row count. The handlers use the existing model and packet storage. See `.local/main-phase-four-extended-packet-native.json`.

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
Main `005A1E40` and Server `005A1950` reject signed styles below 2. They divide the normalized rate by the absolute average of the two motion samples. The rate and Y sample round to Float32 before the final calculation. X stays in x87 until the sum, and the average rounds to Float32 before the sign bit clears. The result is one in AL only if the average exceeds `0.01` and the ratio is strictly between `0.85` and `1.17`. Equal and unordered comparisons return zero. The active setup records are Main `00C055C0` and Server `00C04630`, not the track setup records. The Win32 Release check covers the stack and x87 balance on all five paths in both images. See `.local/startup-integration-check/paired-embedded-car-packet-ratio-isolated-release-coff.json`.
Main `005A2040` builds a 64-byte embedded-car packet. It sets the packet count to `0x20` and fills the header, tick, row, rate, and motion fields. It then copies 14 model-frame words to packet offsets `0x04`–`0x38`. The native body spans `005A2040`–`005A224A` (523 bytes). The decompiler shows a `void` function, so the C++ declaration returns `void`. Evidence: `.local/core/embedded-car-packet-005a2040-evidence.json`.
Their Main addresses are `004F6290`, `004F62A0`, `004F62B0`, `004F62C0`, `004F62E0`, and `004F6300`.
Preparation at `004F6190` reloads the configuration pointer before the setup call.
Lane selection at `0052E820` keeps the two separate mode queries on the path that needs them.
Main `004F6200` and Server `004F5D10` use C++ for model updates. The snapshot factories and archive transfers use their own model pools: Main `005BEF60` and `005BF290`, Server `005BEA70` and `005BEDA0`. The full car snapshot path still needs a linked game.

Server has eight separate helpers at `00554AB0`, `00554A20`, `00554B70`, `00554B90`, `00554BB0`, `00554BD0`, `005A1D60`, and `005A1940`. They use the live Server motion, rate, and style fields. The Win32 Release object preserves the x87 operations, the stack reads for `005A1D60`, and the AL result for `005A1940`. The packet builder at `005A1B50` remains unwired. See `.local/startup-integration-check/server-embedded-car-packet-leaves-release-coff.json`.

Server `005A18F0` chooses the rule-model or render-model row based on the current thread. It reads the frame pointer at `+0x5AE` before the two packet checks. If either check returns zero in AL, it returns `2`. Otherwise it returns the result of frame mode `005A1A10`. See `.local/startup-integration-check/server-embedded-car-mode-selector-release-coff.json`.

Server `005A1B50` builds a 64-byte packet in the caller's buffer. It uses the selected model index in both thread paths. Each path uses a different clock. The builder reads the value at render row offset `0x1510`. It sets the top packet bit from revision `00C0720C` and copies 14 four-byte values from the selected frame in order.

Both native callers ignore EAX. The Server builder and both rebuilt callers share one declaration that returns `void`. The Server object target includes the builder. This adds no caller. The forced archive link found the builder, but other missing functions prevented a link. See `.local/startup-integration-check/server-packet-abi-probe.json`.

Server uses ten embedded-car entries at `006F2DC4` and a separate pair of lane callbacks at `006F2DEC`. The two constructors install the ten-entry table. The auxiliary-row initializer installs the callback pair. See `.local/paired-embedded-car-table-installers-native.json`.

Server frame mode `005A1A10` calls alignment check `005A1A50` before it reads the height fields. It returns `2` when alignment fails. The Win32 Release check covers the x87 operation order, comparisons, and branches. See `.local/startup-integration-check/server-embedded-car-frame-mode-release-coff.json`.

Server `0056E870` selects a track geometry bank with the live direction at `00BDCE50`. It swaps adjacent indices `0` through `3` for negative direction, maps `0` to `1` and `2` to `3` for zero, and leaves other indices unchanged. Server `0051A240` copies ten template words, reads the loop limit again after each setup write, and returns the setup word from slot `0x6E`. The Release object check covers unchecked indexing, memory order, and the stack space that each entry removes. Neither entry is connected to a new caller.

The original Server telemetry dispatch at `00573B30` uses the first pointer in each model row. Both original tables, `006F4DC8` and `006F60E8`, point their first slot to `00562990`. The rebuilt telemetry path remains off until the row setup and its providers are complete. See `.local/paired-telemetry-model-dispatch-native.json` and `.local/paired-model-slot-zero-native.json`.

Both Win32 compiler modes keep the ten stock targets in order. They bind both constructors to the same table without a startup initializer.
The stock table is at file offset `002F3DC4` in `NR2003.exe`. These checks do not run the game.

## Checked RTS profile access

`SeriesProfileValue` retains its packed 34-byte layout. `rts_profile_value_setters.cpp` supplies nine const getters at `10002EC0`, `10002ED0`, `10002EE0`, `10002EF0`, `10002F00`, `10002F10`, `10002F20`, `10002F30`, and `10002F40`.

Both actual builds match each four-byte native body exactly. The flag getters return raw AL without normalization. `NextValue` reads the unaligned DWORD at offset `1E`.

The two existing setters retain their code and fixups. Both actual library indexes select sole canonical providers. Evidence is `.local/core/rts-profile-scalar-getters-v1/result.json`.

## Opponent Manager startup

CRT rows 1413 and 1414 initialize the two car records at Main `008CE820` and `008CE600` and Server `008CD890` and `008CD670`. Each exit callback sets its own bit in the shared guard before it clears its car.

Row 1415 initializes the roster tree at Main `008CE80C` and Server `008CD87C`. Its exit callback uses a third bit in the same guard. Cleanup frees the left and right subtrees before the root and clears the root pointer before the count. The recursive free reads the allocator guard before it clears the right link. It reads the guard again only if it first registered the allocator callback.

The Release object checks cover these stores, calls, and exit paths. They do not cover editing or loading the roster. See `.local/startup-integration-check/release-paired-opponent-car-startup-coff.json` and `.local/startup-integration-check/release-paired-roster-chat-grid-final-coff.json`.

## CRT memory move

`crt_move_006c5390` at `006C5390` and `crt_move_006d3fa0` at `006D3FA0` use C++. They copy bytes in either direction, return the destination, and clear the direction flag before return.
`check_crt_move` compares both routines with `memmove` across four alignments, overlap offsets from -64 through 64, and lengths from 0 through 128. Native evidence is in `.local/core/crt-move-readable-v1`.

## CRT descriptor reads

A descriptor is a numbered handle for a file or device. Main `006D44BC` and Server `006D3FCC` lock a valid descriptor even for a zero-byte read.
The locked entries at Main `006D4521` and Server `006D4031` share C++ code but use separate state. They read the current descriptor slot again after a Windows read or a write to the caller's buffer.
The Release object audit covers both paths, including text conversion, pipe lookahead, and errors. See `.local/startup-integration-check/release-paired-descriptor-read-coff.json`.

## Server chat scanning

Server `005B5B40` calls its own string scanner at `006C45D9`. The rebuilt decoder matches all 346 stock bytes except for eight address fields, which point to the checked providers.
The parser at `006CAB5B` shares C++ with Main `006CB04B` but keeps separate locale data and float callbacks. A file-backed stream can refill through Server's descriptor reader. The chat string stream instead returns end-of-input without reading a descriptor. See `.local/startup-integration-check/release-server-chat-wide-service-big-integer-coff.json`.

## CRT error and small-heap data

The error table at `0075DA88`, heap header at `0075DB18`, and cursor at `0075FB38` now use C++ initializers. The stock bytes confirm 18 eight-byte records before the header and a cursor pointer back to it. Existing checks cover their values and adjacent layout.

## CRT binary math

The Main `fmod` descriptor at `0075CBC0` uses C++. In Debug and Release, the compiled data matches the stock header and all 16 target addresses.
An isolated Release link also keeps the three targets that enter after the `FXCH` instruction.

## Recorded model tables

The Main recorded model tables at `006F5DC8`, `006F5DEC`, `006F70E0`, and `006F70E8` use C++. The Win32 object matches all 29 stock function addresses in order.
The auxiliary readers use the model index at offset `0x5B2` and a row size of `0x32C` bytes. Playback uses a separate bank.
The Main link probe resolves all four tables and the ten bank data references from `0054C1C0`. The compiled data matches the stock bytes and write permissions.

CRT row 3008 starts six grid records at Main `00DA38AC` and Server `00DA291C`. Each record is `0x1054` bytes. The startup call passes the record address and three addresses within it to the same grid initializer used by row 215. The Release check covers all six calls, not grid import or playback.

Server bank setup `0054BCD0` calls power entry `006C5750` at four sites. The entry rounds the base in x87 register ST1 to a 64-bit store. It keeps the exponent in ST0 at its original precision. The inner routine reloads the base and computes the exponent times the base-two logarithm of the base. Its instruction order matches Main `006C5C62`, but its error path uses Server state.

The rebuilt Server bank calls the same x87 entry at four sites. The separate C++ entry takes arguments on the stack and does not replace it.

The Win32 Release object matches the order of the stock x87 operations and the widths of their operands. The check covers 94 operations.
The object reads the Server bank directory twice and keeps six separate protected write scopes. It discards all five protected-store results in the original order.
See `.local/startup-integration-check/paired-recorded-bank-configuration-release-coff.json`.

The rebuilt selector `005506D0` reads the geometry pointer again for each of four bank rows. The Release object calls the Server geometry getter and bank setup. The live initializer `00562990` does not call the rebuilt selector.

A forced link started at the rebuilt selector. The linker pulled the selector, bank setup, x87 power code, and their data from the local library.
The archive contains the stock step value `0074EDDC` in writable data. The link failed on other missing functions, so this check does not show where the value will sit in `server.exe`.
See `.local/startup-integration-check/recorded-bank-link-probe.json`.

Main and Server share the code for three x87 state helpers. Server `006CD272` writes the full control value to the second argument slot before it loads the control word. Server `006CD255` waits before it reads status. Server `006CD263` reads status without waiting, then clears exceptions. The Release check covers these operations and the Main callers. See `.local/startup-integration-check/paired-recorded-bank-power-state-release-coff.json`.

Both images now share the code that splits a value into a fraction and an exponent. Server `006CD194` returns the fraction in x87 register ST0 and writes the exponent through a pointer. It uses its own read-only zero at `006FEAB8`. The Release check covers both input stack slots, the in-place shifts for values below the normal range, and the final load before the exponent write.

The Release check also matches the stock bytes for Server exponent setter `006CD0AD`, precision helper `006CF9A5`, and control exit `006CFA2E`. These helpers are in the isolated Server power path. See `.local/startup-integration-check/paired-recorded-bank-power-mantissa-release-coff.json`.

The Release objects match the original exp2 and load instructions, including the alternate load entry at Server `006CFA14`.
The shared parity routine reads a separate writable half in each image. The check also covers 11 power data objects per image.
The isolated Server bank reaches these helpers through the x87 power entry. See `.local/startup-integration-check/paired-recorded-bank-power-load-release-coff.json`.

Server `006C5750` and Main `006C5C40` share the code for the x87 power entry. The Win32 Release object check matches the instruction order and call targets in both images.
The Server binary error frame jumps nine bytes into the ordinary error frame. The exception path uses the Server thread error number, the Server math-error selector, and the Windows `RaiseException` import.
The Server special-case helper keeps both writes to the exponent on the caller's stack. The check confirms that the unhandled path returns without writing the result.
See `.local/startup-integration-check/paired-recorded-bank-native-power-chain-release-coff.json`. This check does not prove that the linker includes the entry in `server.exe`.

The Server session constructor `005A33C0` sets the initial weather values at `00E0A8A0` through `00E0A8AC`. Startup calls `005A3710` on the same session object and writes the configured values. Its store at `005A3AAA` writes the adjusted level at `00E0A8A4`. The Main constructor and startup call write the matching fields at `00E0B830` through `00E0B83C`. See `.local/paired-recorded-bank-weather-owners-native.json`.

The Server data recipe gives the four-byte step at `0074EDDC` one writable owner. Its initial bytes match the Main step at `0074FD74`, but each image has its own storage. The Release object check covers the Server bytes and the address symbol. The final Server image placement remains unproved. See `.local/startup-integration-check/server-recorded-bank-step-release-coff.json`.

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

Stage selection calls the pit slot setter at Main `00524AF0` and Server `00524600`. Slot `0xFF` clears only the first 32-bit word of each of the model's two rows. A different slot updates the track frame and both rows. The Release object audit covers the argument layout, shared storage, angle rounding, and order of the reads and writes. The live tick does not yet call the rebuilt setters. See `.local/startup-integration-check/release-stage-pit-slot-coff.json`.

Stage selection clears the newspaper state at Main `0059F740` and Server `0059F250`. Each reset clears `0x251D` bytes in the existing buffer. The Server stage still lacks the interface setup at `00538C90`. See `.local/server-stage-interface-head-native.json` and `.local/server-stage-record-table-native.json`.
The compact Server result reset at `0053C970` is in the Release archive. The object check confirms the receiver register, ordered writes, and signed x87 conversion. None of the four stage tables uses the rebuilt reset yet.

The transfer dispatcher ends the standings update through Main `0059F590` or Server `0059F0A0`. The update reads 48 model rows and two results. On success it sets the valid byte before the final result word. See `.local/startup-integration-check/release-stage-newspaper-standings-abi-coff.json`.

The Server session teardown at `0043EAA0` saves `player.ini` before it resets the target bank. The bank reset releases the targets even if its own save fails. The Server session view setup, view teardown, and profile setup still need source.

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
Server startup slot 214 uses its own table at `006EBD38`. The Release object has all 12 method references. It sets four clock tables before publishing the method table in each of the 26 rows at `00797AE8`. Evidence is `.local/startup-integration-check/bank-named-release-coff.json`.

Server mode-one restore uses result imports at `0053A1D0` and `0053A210`, roster lookup at `0056C530`, and profile-car getters at `004FE6F0` and `004FE740`. The Release object check covers the forward 130-word copies, the refresh call before the flag write, the live roster reads, and both x87 returns. Evidence is `.local/startup-integration-check/server-race-restore-provider-import-release-coff.json`.

Server setup restore uses C++ at `004F71C0` and `004F7330`. The setter at `004F7530` keeps a small x86 body to read the original stack slots in order.
Win32 Release object checks cover both string copies, all 15 weight rows, and the three stack cleanup sizes. `004F71C0` and the existing reset at `004F6FC0` read the same 13-word Server table. Main does not reference that table.
The setup methods share one declaration. Calls to `004F7530` go straight to its x86 body, without a wrapper. Evidence is `.local/startup-integration-check/server-race-restore-provider-setup-release-coff.json`.

Server `005446A0` advances the pending results counter. The Release object check covers the ordered writes, the unsigned limit of 15, and the value returned in EAX. Evidence is `.local/startup-integration-check/server-results-pending-release-coff.json`.

Server `004F94C0` resets race state and, in mode one, restores the roster and imports the results. The Release object check covers the provider calls, copy widths, and reads of live transfer data. The receive dispatcher does not call this entry yet. Evidence is `.local/startup-integration-check/server-race-restore-entry-release-coff.json`.

Main `005F60C0/005F6290/005F6320` and Server `005F5BD0/005F5DA0/005F5E30` share the sample integrator. The Win32 Release object keeps the original x87 rounding points and adds no binary32 scratch spills.
The advance function returns the transform's result in EAX. The apply function clears six correction words and returns zero.

Main `005A02B0` and Server `0059FDC0` capture the crash frame. The Release object check covers the callback, late reads from the stack, forward 38-word copy, and flag return. Evidence for both sets of functions is `.local/startup-integration-check/crash-providers-release-coff.json`.
Startup slots 2207 and 2208 now have source definitions for Crashing and Crashed in both images. The Release objects install the name, ID, and 18-entry table in that order. The frame callback keeps the original x87 operations, calls the live state method, and uses the cached car index to select the capture receiver.
The restore check uses each image's own live coefficients. The Server bank update converts the caller's amount with the current x87 rounding mode. See `.local/startup-integration-check/crash-state-release-coff.json`. Both EXE link probes still fail.

Startup slot 2254 installs PitStall in Main at `00526110` and Server at `00525C20`. Each table has 27 callbacks and a null entry. Only the first callback differs from Stop.
The Release object check covers the virtual call's output slots, the reused stack slot, and the order of the x87 operations in `00527D90` and `005278A0`.

Main `005A7290` and Server `005A6DA0` decide whether to accept a transfer. The Release object check matches the original decision for every low-byte tag. The Server decision does not run in the live receive path.
Evidence for both changes is in `.local/startup-integration-check/pitstall-admission-release-coff.json`.

Server `004F9E60` receives race status. The Release object check covers both writable stack slots, the configuration copy, the late flag read, and the call to `005A3710`.
Server `00544710` copies 24 words in order. Server `0053AD80` records the time difference. Its in-car caller rounds the clock to 64 bits before it reads the receiver.
The same check compares the four weather operands in `005A3C10` with the original bytes and widths. See `.local/startup-integration-check/race-status-release-coff.json`.
Server transfer cases `CC` through `CF` use the simulation table at `006EBCB0`. The native check bounds all four receiver bodies. `CF` takes a model index and a payload pointer. It reads the first payload byte only after clearing the model flag and setting two track-rule flags. See `.local/server-transfer-simulation-vtable-native.json`. The live receive path remains unwired.
Server `0053B070` writes one lane byte and leaves it in AL. Server `0053CE60` loads the live rule pointer and jumps to `00534B70` with the same stack slot. The reset calls each active rule before it writes the lane's six fields.
Server `0053AFA0` resets a session lane. The Win32 Release check covers the signed lap-count branch, the call through session slot `+0x2C`, and the full result. It also covers the repeated phase reads, ordered timer writes, and calls in `CC` (`0053E520`), `CD` (`0053E5B0`), and `CE` (`0053E630`). The new entries are not connected to the transfer dispatcher. See `.local/startup-integration-check/main-carf-lane-release-coff.json`.
Server's rules table `006EBCF8` uses `00417900` for slot `+0x3C`. The simulation table uses the same slot number for `0041AE60`, which jumps to `CF`. The session slot `+0x30` calls `00416940` with a lane; the model's slot `+0x30` is a separate entry at `005398C0`. See `.local/server-completion-interface-slots-native.json`.
Server `0053B530` records a session lane lap. The Win32 Release object keeps the original lane stack slot, reads the time as two words, and preserves the old stack bit used when it fills gaps in the results grid. Server `00543EF0` writes the output before it reads the return value, even when they use the same address. See `.local/startup-integration-check/server-lap-lane-release-coff.json`.
Server `00416860` places a lane in the rules grid, `004168D0` checks whether active lanes are ready, and `00416EA0` moves rows from the head to the tail of the grid. The Release objects keep the late lane reads, live table calls, and x87 comparison. The dispatcher at `00416940` calls these helpers. Its Release check covers the order of the live reads, table calls, and timed updates. See `.local/startup-integration-check/server-completion-dispatch-release-coff.json`.
Server `0053E6D0` handles `CF`. The Release check covers the late lane and payload reads, the x87 clock rounded to 64 bits before the lap call, the session and rule calls, and the return paths. The same check covers the three reset wrappers at `0041AE00/0041AE20/0041AE40`, the jump at `0041AE60`, and the session thunk at `0041ADE0`. See `.local/startup-integration-check/server-completion-wrappers-release-coff.json`.
The complete session and simulation tables are not ready to publish, so these entries do not run in live transfer handling. The forced LLD probe selected both wrapper objects from the archive, then stopped at duplicate `___report_gsfailure`. See `.local/startup-integration-check/server-completion-wrappers-extraction.json`.
Main `005BC0F0` and Server `005BBC00` submit tag `0B` when the context mode is 1. The Server call at `005BBC66` passes a 28-byte local header to `005C3270`. The header stores the configuration pointer at offset `0x10`.
Both original task dispatch tables use these callbacks for command 98 in background phase 3. Main `00571530` and Server `00571040` post kind 1. Main `00571580` and Server `00571090` post kind 0. Each checks the request before reading the file name. The Release objects use each image's own request and payload slots, end the name with a zero byte, then write the kind and submit the request.
Command 98 is a local task command, not a transfer tag. The new producers are not connected to their callers. See `.local/paired-race-status-sender-native.json` and `.local/startup-integration-check/status-lane-providers-release-coff.json`.
Server `0059C2E0` and `0059C330` build the two names and send the same request to foreground reader `0059C140`. The Release check covers the request layout, the file reads in order, and the late status write. A failed final close leads to a second close attempt.
The native caller at `005BBC00` also refreshes the driver rows at `0059C990`, even if the file read fails. The rebuild does not call these selectors from `005BBC00` or supply the final refresh loop. See `.local/paired-local-background-preparation-native.json` and `.local/startup-integration-check/local-background-preparation-release-coff.json`.
The isolated Server getters at `0059C8E0` and `0059C950` write the pointer and size for the 28-byte header and the file data, respectively. Both point into existing Server state. The compiled functions keep the native order of reads and writes and the full return value.
Server `0059C6D0` reads the save header. `0056E210` checks the weekend chunk tag, version, and size before writing two flag bytes and reading the chunk. Both use the rebuilt RTS file imports. See `.local/startup-integration-check/server-local-file-getters-release-coff.json`.
Server `00574B60`, `00574BE0`, and `00574C50` read the driver list and its rows. The list writes the row count before it reloads the status. Its writable parse table is at Server `0074E688` and Main `0074F620`. Server `00594CA0` reads one result. The opponent reader at `0048D820/0048D890` reads the counted results before it checks the optional result flag.
Server `0059C4A0` and `0059C5A0` build the local directory and file names. Each uses its own literal bytes and calls the Server player profile and series category readers.
One Win32 Release object contains these twelve entries and the loops at `0059C770` and `0059C840`. The first loop reads player records and checks for one optional record. The second reads a results grid at offset `+4` in each result record. The object check covers signed limits and the order of reads from the caller's stack and state.
Server's grid reader (`00544180`) selects a direct read or a foreground request. Its body (`005440F0`) checks `TBPL` and passes the writable `LPRO` table at `0074B8C4` to RTS. The Win32 check covers the request fields, the row callback, and six RTS imports. See `.local/startup-integration-check/server-local-result-grid-release-coff.json`.
Main's `LPRO` table at `0074C85C` points to the rebuilt callback at `00544790`. Only the table reference changed in the five Main grid functions. The nine Main name views share one writable 52-byte block. The eight Main state views use the existing zero-filled storage. See `.local/startup-integration-check/local-background-preparation-release-coff.json`.
The Server driver refresh at `00573B30` now has source. It updates the driver row and calls the existing model resets when it replaces the row. A matching row follows a separate path. The Release object keeps the forward packet copy, model calls, and final byte stores in stock order. See `.local/startup-integration-check/release-server-background-driver-refresh-coff.json`.
Main `00572A10` and Server `00572520` update the foreground track scene and then write success. The Release objects read the day flag only when a scene is present. They read the row count before the table and load only the texture for the selected mode. Background phase publish and view selection both pass the rebuilt callback. The third stock caller is not covered. See `.local/startup-integration-check/release-paired-track-foreground-update-coff.json`.
Main `005402B0` and Server `0053FDC0` restore the recorder setup. Both pass the caller's status slot to the decoder. If it fails, they return 0 without encoding or inserting a record. On success they encode, read the new length, insert the packet into the recorder bank, and return 1. Local reset ignores the result. The phase publisher reads the status only on failure. See `.local/startup-integration-check/release-paired-recorder-setup-restore-coff.json`.
Server `0055BFC0` keeps the saved request across the switch to phase 5 and copies the transition word only for request 3. It then clears the active transition and stops input effects. The Release object keeps the packet bit check, the recorder flag update, and the fresh transition lookup. Both input stop paths check their own focus and mode flags, then stop the four effect banks in order. See `.local/paired-phase-four-transition-stop-native.json` and `.local/startup-integration-check/release-server-phase-four-transition-stop-coff.json`.

Main `0055B2F0` and Server `0055AE00` now handle live short model packets. Both check the model's enable byte before they read the current rate and select the decoder row. The Release objects keep the row, channel, and receiver calls in order. The channel decoders keep the original 32-bit float stores and use x87 for interpolation only when the tick difference is positive. Server replay shares the channel decoder and receiver, not the row decoder. The contents of the extra stack words copied by the stock Server row decoder remain unknown. See `.local/paired-live-short-model-packet-native.json` and `.local/startup-integration-check/release-paired-live-short-model-packet-coff.json`.
The phase-four publishers call the short packet builders at Main `005A2280` and Server `005A1D90`. Both builders share C++ code. The Release objects keep four separate model frame pointer reads, the x87 rounding steps, and the conditional second 16-bit store. The nearby track-reset builders are unchanged. See `.local/startup-integration-check/release-paired-short-builders-and-replay-request-coff.json`.

Replay requests at Main `0055A940` and Server `0055A450` keep the pending-request check, live cursor reads, and recorder call order. The Release objects store and reload the rate as Float32 before dividing, then reset 48 auxiliary rows.

Server `0055BF30` now handles live extended and grouped model packets. The extended path reads the model clock before it reads the packet tick again. In the grouped parser at `005B0970`, a zero count means one group or one row, not none. The parser marks each active row as seen after the row update, reset, and track receive calls. The Release objects keep these orders and the x87 stores. The contents of the copied stack words that the stock frame helpers leave untouched remain unknown. See `.local/startup-integration-check/release-server-live-extended-grouped-coff.json`.

The same Release check finds the C++ directory-push rollback at stock RTS `10007E60` in the rebuilt DLL. On failure it reads the live depth, subtracts one with wrap, and stores the new depth. No game or DLL was run for this check.

Main now has three read-only string exception operands at `00700B08`, `00700B28`, and `00700B3C`. It also has the writable bounds error text at `00757AEC`. The Release objects keep the same instructions and operand sites. The buffer reader measures the text through its terminator, then copies the counted bytes. Neither change recovers the exception tables or unwind code. See `.local/startup-integration-check/release-main-string-exception-literals-coff.json` and `.local/startup-integration-check/release-main-buffer-boundary-diagnostic-coff.json`.

Main's time formatter entry `006C9D14` forwards four arguments and selects the default locale. The parser uses read-only strings `a/p` at `006FFD40` and `am/pm` at `006FFD44`. It still tries `am/pm` first. The Release object keeps the rest of the parser unchanged, with two separate 32-bit flags in the existing zero-filled storage. The default locale table pointer remains unbound. See `.local/startup-integration-check/release-main-time-formatter-flags-coff.json`.

Main's character search at `006D9C4E` now uses the existing multibyte table at `00FAEA40`. The Release object reads that table only after it takes lock 25. It matches a two-byte character by its full value and rejects a lead byte followed by zero. The other functions in its object kept their instructions and references. See `.local/startup-integration-check/release-main-crt-multibyte-search-coff.json`.

The isolated recorder state entries read the phase and test for a stored position. Server uses `00540B50`, `00540B70`, and `00540C00`. Main uses `00541040`, `00541060`, and `005410F0`. The last entry returns a pointer into the recorder at offset `0x42C`. The phase-four finish routines do not call these entries in the rebuild. See `.local/startup-integration-check/recorder-state-leaves-release-coff.json`.

The stage lap recorders at Main `00541A30` and Server `00541540` remain unbound. Both paths need their readout, aggregate, and estimator. The native history selector can read outside the known tables. See `.local/startup-integration-check/stage-lap-recorder-binding-receipt.txt`.
Main `00550A50` and `00550B30` remain unbound. The shared `chassis_cell` already adds `0xF90` for Main. The reset clears the callback at `00BF63C4`, and the registry stores its chassis pointer at `00BF6E1C`.

The callback installer `0041AE70` and dispatcher `00450370` still need source in both images. The dispatcher uses slot `+8` on 15 objects. Nine methods jump to slot `+0`; six return. Startup rows 845 through 859 install the method tables. The lists start at Main `007325A8` and Server `007315A8`. See `.local/main-phase-four-dispatch-receivers-native.json`.
Startup at `00450240` can reorder the entries in both writable lists using the signed word at object offset `+0x14`. A fixed receiver order would not match this path.

The packet helpers reached by `005512F0` still need source. The path through `00551760` must use the existing chassis pointer. See `.local/main-phase-four-mode-finish-closure.json`.

The basis helpers at Main `005F5E50` and Server `005F5960` now have source, but their callers remain unbound. Both Release objects keep the original floating-point operation order, normalizer calls, and matrix stores. Only a zero normal Z selects the identity matrix. See `.local/startup-integration-check/release-track-normal-basis-coff.json`.

Seven Main track coefficients now use the existing writable table at `0074AA70`. The Release objects use the original offsets for all 16 reads. See `.local/startup-integration-check/release-track-coefficient-operands-coff.json`.

Five Main vehicle constants use typed read-only storage. The Release object matches the native bytes and read widths, including three reads of the garage floor. See `.local/startup-integration-check/release-startup-data-coff.json`.

Main uses read-only controller constants at `006EA4E8` and `006F47D8`. Release keeps the eight-byte multiply and the four-byte reverse subtract. The chase camera already uses the same `275.0f` value. See `.local/paired-controller-state-scalars-native.json`.

The Main contact builders share the writable rows at `00725B30`. The Release objects match the stock rows, four read-only constants, and 16 signed part indices. See `.local/startup-integration-check/release-replay-contact-closure-coff.json`.
Main's normal and base tables at `006F609C` and `006EE630` bind all six entries each. Server's normal table at `006F509C` binds all six entries. The Release audit matches the query and solver instructions after mapping their address operands. It also matches the 11 contact response rows. See `.local/startup-integration-check/release-paired-controls-collision-coff.json`.
Server's variant A collision table at `006F50B4` stays unbound. The six methods exist, but the solver still needs a driver to set up its four callbacks. See `.local/startup-integration-check/server-collision-variant-a-native.txt`.


The Main Release object matches the three writable auxiliary tables at `0071F0D8`, `0071F0F8`, and `0074BA60`. They hold 27 byte limits, 27 float weights, and four vectors of three floats. Five Main session motion constants retain their original bits and x87 read widths. The phase scale at `006F6F90` stays unbound because the engine table also reads it by index.

The startup log uses the original wide format at `007567F0`. The window loader uses the three original image paths at `007564E4`, `007564FC`, and `0075650C` in that order.

The Main registrar at `005BEEC0` stores the address of its writable `BGCarDescriptor` name. The Release object keeps all 16 bytes, including the final zero. The class getter at `005C06E0` uses a separate copy. See `.local/startup-integration-check/release-render-sound-stage-coff.json`.

Server `0059EA40` returns the shared out-of-car view at `00DEE050` in phases 4 and 5. Server `005243E0` binds the live model to the auxiliary control and resets that control. The Release object audit covers both functions. The spotter text reader still needs its Server publisher. See `.local/startup-integration-check/release-session-startup-closure-coff.json` and `.local/server-state-read-recovery-receipt.md`.

The current-view release callbacks at Main `0059B2C0` and Server `0059ADD0` have source. The readers at `00599A80` and `00599590` still need source. Both images supply the replay clock and session getters. They also supply the two rate rows, epoch helpers, and rate calculation. These additions do not connect the reader to the state table.

Main `005248D0` binds the live model to `00BD1130` and jumps to the reset at `00521A00`. The Release object keeps the model store at offset `0x89`, both scale arguments, and the final jump.
Main's out-of-car reader at `0059EF30` remains unbound. It still needs the frame-enable write in `005512F0` and the client list updates in `0055BFD0`. See `.local/startup-integration-check/main-out-of-car-reader-blocked-receipt.txt`.
The two live ticks at Main `0055BFD0` and Server `0055BAE0` use the same instruction sequence with separate storage. They still need the live render updates and client list insertion. See `.local/startup-integration-check/paired-live-client-tick-native.json`.

Main `00540550` and Server `00540060` copy recorded pit-lane points into the current range directory. Each pass checks both signed counts, skips a missing point, and copies three words in order. The existing live phase-four path calls this entry and the entry sets the recorder byte at `+0x48C` even if it copies nothing. See `.local/startup-integration-check/paired-recorded-pit-lane-points-release-coff.json`.
Main `00541110` and Server `00540C20` set the recorder's setup refresh byte at offset `0x43E`. The Release objects keep the single byte write. The finish paths do not call these setters. See `.local/startup-integration-check/phase-four-recorder-refresh-flag-release-coff.json`.
Main `00524930` and Server `00524440` pass the fixed session object to the auxiliary start routine. Main `005500B0` and Server `0054FBC0` copy one byte unchanged to the control pair override. The finish routines do not call these four entries in the rebuild. See `.local/startup-integration-check/phase-four-finish-leaves-release-coff.json`.
Main `00550070` and Server `0054FB80` take a suspension byte. Zero refreshes the chassis effect before the code reads the active flag. A nonzero byte resets the effect if it is active. Both entries store the input byte unchanged. The existing stop and filter clear paths pass `1`. The finish paths remain disconnected. See `.local/paired-phase-four-force-feedback-suspend-native.json` and `.local/startup-integration-check/phase-four-force-feedback-release-coff.json`.
Main `00550F10` and Server `00550A20` reset one live recorded bank. They read the weather and a setup word, then round the weather sample once into the incoming stack slot. The Release check covers the protected writes and the order of the final clears. The wrappers at Main `005512D0` and Server `00550DE0` reset lanes 0 through 3. The finish paths do not call the wrappers. See `.local/paired-phase-four-bank-reset-native.json` and `.local/startup-integration-check/phase-four-bank-reset-release-coff.json`.
Main `00550C40` and Server `00550750` prepare the setup and select the controller again. Their shared-address entry at `00424570` reads three separate background flags. If no rule overrides the setup selector, the entry keeps the full word.
The calibration adapters at Main `00558770` and Server `00558280` save and restore ECX around `00424860`. They leave EAX as the callee returned it.
Both Release objects match this call sequence. See `.local/startup-integration-check/phase-four-calibration-adapter-release-coff.json`.
Main `00551480` and Server `00550F90` clear six words in the selected packet. If the guard word is zero, they return its address without selecting the model again. On the other path, they read the model index again before the first clear.
Server `0054FEE0` reads both auxiliary position words before it writes either one. The existing garage startup calls this entry. The Release object check covers the setup, packet clears, and Server setter. The finish paths remain disconnected. See `.local/startup-integration-check/phase-four-setup-and-packet-clears-release-coff.json`.
The quaternion builder uses the same source in both images. Main `005F7200` uses its own half constant, and Server `005F6D10` uses `006E944C`. The Release check covers both multiply calls, the incoming stack slots, and the order of x87 operations.
The same check shows that Server `00519B30` takes its receiver in ECX and removes one stack word. Its setup caller changes only the link to that entry. See `.local/startup-integration-check/phase-four-quaternion-release-coff.json`.
Main `005BCDD0` and Server `005BC8E0` clear two callback slot ranges, then set the next-slot index to one.
They fill 400 indexes in order before they set the list cursor. See `.local/startup-integration-check/phase-four-callback-slot-reset-release-coff.json`.

Main `0057C930` and Server `0057C440` clear the dispatch map and walk the registered handles before they call the slot reset.
They then clear a separate ready word and reset the list head. Each image starts with two pointers to its own arena.
The writer calls the registrar before it reads the destination again and loads the value from the stack.
The Release check covers the initial pointers, the reset order, and the registrar calls. The game does not yet call this group.
See `.local/startup-integration-check/phase-four-callback-registrar-and-dispatch-release-coff.json`.

Main `0057D3B0` and Server `0057CEC0` copy one word for mode 1.
The Release objects read the source pointer, the destination pointer, and the source word in that order. They write once and return the destination address.
Each stock image contains three groups of 13 code pointers. The selector stores the mode on every call. Modes 0, 1, and 2 select the first, second, and third groups. Other modes leave both pointers unchanged.
The rebuilt code does not connect the tables. The analysis does not cover all writes or unchecked indexes.
See `.local/paired-phase-four-finish-callback-layout-native.json`, `.local/paired-phase-four-finish-selector-modes-native.json`, and `.local/startup-integration-check/phase-four-mode-one-and-server-bank-stage-release-coff.json`.

Main `0057CA60` and Server `0057C570` can retain a value, use a shared zero or one, or reserve a new slot.
The reservation uses a live counter and does not check it against the end of the pool. The range check in the retain path does not protect the reservation.
See `.local/paired-phase-four-finish-mode-zero-fallback-native.json`.

The mode 2 helper at Main `005B9AF0` and Server `005B9600` selects operation 4. It finds or adds both values in the record pool, then links the records.
The record routine converts the two pointers to slot indexes and uses those indexes without a range check. See `.local/paired-phase-four-finish-mode-two-native.json`.

The stock reset fills 400 active-slot indexes. The acquire and release routines use the live count without checking it against 400.
The reset loop does not bound those later accesses. See `.local/paired-phase-four-active-slot-provenance-native.json`.

The address scan found the six table addresses in the selector stores. It also found 299 load encodings for the two selected pointers in each image.
The scan cannot rule out writes through other pointers. See `.local/paired-phase-four-finish-callback-direct-addresses-native.json`.

The model reset loops at Main `0055E9B0` and Server `0055E4C0` copy live setup slots 8–11 and 16–19. Each loop writes four words at each destination. The setup lookup does not check the index. The four-row loop supplies these bounds. See `.local/paired-phase-four-model-reset-setup-slots-native.json`.

The model reset ends with a jump to `00410B30` in both images. This helper clears two frame filter values in order.
The Win32 Release objects write both words in the existing state storage. The full reset does not call the rebuilt helper yet.
See `.local/startup-integration-check/phase-four-model-frame-filter-reset-release-coff.json`.

Main `0055E840` and Server `0055E350` query features 0 through 8 in order. They test the low byte of each result and write a four-byte zero or one. They then write one to the ready byte.
Main `0057CA10` and Server `0057C520` reserve a fresh slot through `0057CA30` and `0057C540`, respectively. Each writer reloads the handle target before it reads the value from the caller's stack. The reserve helper appends the handle and advances the existing list pointer without a range check.
The Win32 Release objects keep these reads and writes in order. The rebuilt reset does not call these entries. See `.local/paired-phase-four-model-reset-tail-providers-native.json` and `.local/startup-integration-check/phase-four-model-reset-tail-release-coff.json`.

The setup helper at Main `0055E880` and Server `0055E390` reads four rows from two stock pointer tables. The tables start at Main `0074E27C` and `0074E72C`, and Server `0074D2E4` and `0074D794`.
The shape wrapper uses two more writable buffers. The analysis records the initial pointers, curve coefficients, and write ranges. The rebuild does not own these buffers yet. See `.local/paired-phase-four-reset-curve-output-layout-native.json` and `.local/paired-phase-four-reset-curve-inputs-native.json`.

The 20-sample entries at Main `0055E490` and Server `0055DFA0` take a buffer from the caller. They multiply the unrounded position by the slope and compare a rounded copy for the branch. They write 20 samples, then replace the first one with a product. The Release objects keep the original instruction sequence. Main uses the scale word at `006EE5E4` for the curve and for geometry at `00433B40`. See `.local/startup-integration-check/phase-four-model-reset-sample20-geometry-release-coff.json`.

The stock reset writes the sample arguments before it builds the curves. Its writer loop visits four rows at Main `0055EB64` and Server `0055E674`. The reset then calls the four-row sampler from Main `0055F541` and Server `0055F051`. This does not rule out other writers. The rebuild does not bind the argument tables or output pointers to new owners. See `.local/paired-phase-four-reset-sample-writer-loop-native.json` and `.local/paired-phase-four-reset-sample20-record-consumers-native.json`.

The interpolated curve at Main `0055E510` and Server `0055E020` writes 35 lower samples, a zero at `+0x98`, then 34 upper samples through `+0x120`. The Release objects match all 53 instructions after accounting for relocations. Each calls its track interpolator at two sites and uses the same 112-byte table. Neither has a rebuilt caller. See `.local/startup-integration-check/phase-four-model-reset-interpolated-curve-release-coff.json`.

The four stock interpolated buffers start with zero samples. The reset also writes the two multiplier tables, including Server `0074D148` and `0074D158`. The rebuild does not bind the multiplier tables or output buffers. See `.local/paired-phase-four-reset-interpolated-record-consumers-native.json` and `.local/paired-phase-four-reset-sample-argument-writers-native.json`.

The shape curve at Main `0055E8F0` and Server `0055E400` takes its buffer from the caller. The Release objects keep all 36 x87 operations in order. Each loop writes 41 samples at offsets `+0x0C` through `+0xAC`, then replaces the first and last words with their neighbors. See `.local/startup-integration-check/phase-four-model-reset-shape-curve-release-coff.json`.

The stock shape buffers have four consecutive pointers. Main loads one at `0054CD84`, and Server loads one at `0054C894`. Both use the index from model offset `+0x6C` and pass the chosen pointer to the track interpolator. The check does not bound the index or identify a rebuilt owner for the buffers. The shape curve has no rebuilt caller. See `.local/paired-phase-four-reset-shape-record-consumers-native.json` and `.local/paired-phase-four-reset-shape-pointer-window-native.json`.

Main `00550BC0` and Server `005506D0` each pass indexes 0 through 3 to the bank configuration routine. Both routines store the index at bank offset `+0x6C`. These calls bound the values they write, but the analysis does not rule out other writers. See `.local/paired-phase-four-reset-shape-selector-producer-native.json`.

Main uses the same four-byte constant at `006F5838` in the damage check at `0054915C` and the shape curve at `0055E927`. The Main Release object now defines that constant in read-only storage. Its damage check keeps the x87 load, compare, and status read in order. The curve remains unwired. See `.local/paired-phase-four-reset-shape-coefficient-uses-native.json` and `.local/startup-integration-check/main-damage-event-coefficient-release-coff.json`.

Server `004F5E30` and `004F6070` construct protected float and double records. Server `004F62E0` starts the float pool. The Release objects keep the receiver calls and the order of key reads and writes. The live car startup remains separate. See `.local/server-protected-records-bindings.json`.
Server `004F50E0` constructs 48 rule model rows. It installs the car snapshot table in each row after it initializes the row. Server `004F51C0` releases the rows in reverse order. The two float releases keep their own count and key read order. See `.local/paired-rule-model-pool-lifetime-native.json` and `.local/startup-integration-check/server-rule-model-lifetime-release-coff.json`.

Server CRT row 1952 at `0071BE80` now names the recovered `initialize_rule_model_records_004f50d0`. It constructs the rows, then `004F51B0` registers `004F51C0` for shutdown through `006C4A50`. The current Server source list includes the table's packet builder and receiver. The older object and archive checks do not prove that the current Server links or starts. See `.local/paired-rule-model-exit-registration-native.json` and `.local/startup-integration-check/server-crt1952-archive-ownership.json`.

Main CRT row 2074 at `0071D068` calls `00509200`. It writes the `None` name before the ten-entry controller table. The enter method starts and resets the car's auxiliary control, clears five car fields, and enters the existing DoneForSession state. See `.local/startup-integration-check/main-default-track-controller-release-coff.json`.

Server `00584DB0` and `00584ED0` start and stop the session models. They use the Server pools and service entries. The start path initializes both model sets; the end path stops the service before clearing the count. The Server track reset descriptor at `005BE550` uses its own x87 arccosine path at `006C6DC0`.

The four-contact pose update at Main `0052D700` and Server `0052D210` calls the track sampler at `0051669A` and `005161AA`. Release objects keep the one-argument slot wrapper, the two extended-precision angle calls, and the live pitch and roll coefficient reads. The pit waiting tables do not use the rebuilt wrapper yet.

Main `0051DB70` and `0051DC10` and Server `0051D680` and `0051D720` adjust pit motion. The Release objects keep the order of the floating-point operations and both output writes. The pit worker and its waiting-state tables do not call these rebuilt functions yet. See `.local/startup-integration-check/release-paired-control-records-streams-pit-transforms-coff.json`.

The pit crash check at Main `0051F7F0` and Server `0051F300` first checks whether it can restore the previous state. If not, it enters the crash state and reloads the car's state before calling slot `+0x0C`. Both outputs set only AL. The Release objects keep those calls and writes. The pit worker still needs source.

The Release objects match seven paired current-view transition bodies outside relocation fields. The readiness check writes only AL. The stage status function at Main `00524D20` and Server `00524830` checks its flags before loading the elapsed-time argument. The locked reader and epoch startup tables remain unbound. See `.local/startup-integration-check/release-paired-graphics-surface-transition-coff.json`.

Main `0053E310` and Server `0053DE20` scan the sentinel and 32 rank slots. They test the skip bit before comparing and read the winning word again after the comparison. The caller's receiver type is still unknown.

Main `005BA170` and Server `005B9C80` interpolate snapshot rows. They write no snapshot on an epoch miss. The presented-row getters use the receiver's virtual slot on a miss. The Release object check covers the branches, call targets, x87 operations, and the separate transform and orientation results. See `.local/startup-integration-check/release-paired-rating-rank-epoch-workers-coff.json`. These workers are not bound to the locked reader or epoch startup tables.

The separate direct row getters at Main `005BA130` and Server `005B9C40` jump to their local selector on an epoch miss. The same Release check covers the reference count methods, the always-true byte result, and renderer slots `+0x158` and `+0x188`. See `.local/startup-integration-check/release-paired-runtime-profiles-pit-epoch-leaves-coff.json`.

Main `00565B10` and Server `00565620` group the absolute value of a float by thresholds of 20 and 60. Main `00566240` and Server `00565D50` pass those groups as floats to four renderer receivers. Main `0051DC80` and Server `0051D790` write two pit motion vectors and return the second output pointer. All six Release bodies match the stock bytes outside relocation fields, excluding one trailing padding byte in each pit body. See `.local/startup-integration-check/release-paired-epoch-classifier-pit-outputs-coff.json`. This check does not connect the routes or the pit worker.

The last pit motion step is at Main `0051DD90` and Server `0051D8A0`. It updates motion and orientation and can capture a crash frame. Both Release bodies match all 815 stock bytes outside the 31 checked fields that refer to code or data. Each compiled body has one trailing padding byte. The native callers at Main `0051D9D0` and Server `0051D4E0` are not connected in the rebuild. See `.local/startup-integration-check/release-paired-view-lifetimes-steering-pit-tail-coff.json`.

The shared dispatch function at `00408FF0` forwards to the pit motion caller in both stock editions. It appears at offset `+0x0C` in 39 scanned rows per edition, not just the waiting rows. See `.local/paired-pit-waiting-motion-dispatch-native.json`.
The six waiting-state callbacks start at the same addresses in both editions, but they call edition-specific model functions. Their tables remain unbound. See `.local/paired-pit-waiting-state-callbacks-native.json`.

The stock steering publisher at Main `005B2CD0` and Server `005B27E0` can write the three axis words. It writes them when the first three flags are set at their respective tests. The native evidence does not show when the live record sets those flags. See `.local/paired-steering-axis-writer-native.json`.

Main `005660F0` and Server `00565C00` use the direct row getter and call eight renderer methods before dispatching four floats. Main `00566050` and Server `00565B60` skip any missing receiver. The Release bodies match the stock bytes outside the fields that refer to other functions and data. The mismatch route, nonzero route, and epoch startup table remain unbound. See `.local/startup-integration-check/release-paired-render-routes-surface-result-queue-coff.json`.

The gauge angle dispatcher at Main `0056EDD0` and Server `0056E8E0` reads the renderer receivers and sends the scaled angles. The scaling routines at Main `0056F040` and Server `0056EB50` clamp the input before converting it to radians. Both pairs match the stock bytes outside the checked references to code and data. The complete render routes still do not call these routines in the rebuilt source. See `.local/startup-integration-check/release-paired-gauge-view-address-coff.json`.

The setup scale functions at Main `00562F90` and Server `00562AA0` update eight rates and take reciprocals before rounding. The known stock callers run after a successful track load, and the known writers set the selector to `0` through `5`. The source does not copy reads beyond that table. See `.local/paired-setup-scale-table-neighborhood-native.json`.

The lap recorder's history reset is at Main `00541600` and Server `00541110`. Its writer is at Main `00541640` and Server `00541150`. The Win32 Release check covers the order of the writes, the seven incoming stack words, the 25-byte stride, and the untouched bytes. See `.local/startup-integration-check/stage-lap-history-release-coff.json`.
The same build checks the switch loss loops at Main `00520FB0` and Server `00520AC0`, the Server current total at `00520C50`, and both Main refresh tables. The new recorder functions remain separate from the live path. See `.local/startup-integration-check/stage-lap-auxiliary-release-coff.json`.
The refresh routines at Main `00521000` and Server `00520B10` keep the original compare, store, and status-read order. The Release objects preserve all three scale reads and match the original table bytes. Server refresh and the collision solvers use one reader at `005479D0`. See `.local/startup-integration-check/stage-lap-refresh-release-coff.json`. The Server refresh routine is not connected to the live recorder.
Main `00541820` and Server `00541330` build lap history. The Release objects reset the destination before reading the count, pass seven words to each record write, and use the original x87 rounding steps for both paths. Server floor `006C4B4F` and ceil `006C4C1E` use separate control words and error operation numbers. The builders are not connected to the live recorder. See `.local/startup-integration-check/stage-lap-builder-release-coff.json`.
Main `00542660` and Server `00542170` read protected lap data. Both lock the critical section embedded at car offset `+0x524`. They read the encoded and key pointers at `+0x518` and `+0x520`, combine two words with XOR, and unlock. They do not read the integrity pointer at `+0x51C`. See `.local/paired-stage-lap-protected-owners-native.json`.

The Server rule model rows start the lock at record offset `+0xC`, which is car offset `+0x524`. The release path deletes the lock after it releases the protected values. The separate car snapshot descriptor uses a lock at `+0x52C`.
The Server Release object calls `005F5380` and `005F5390` to start and delete its locks. The Main build keeps its separate entries. This object check does not cover either readout. See `.local/startup-integration-check/server-readout-lock-lifetime-release-coff.json`.

Main and Server pass the same recorder from the lap entry to the protected readout. The recorder writes `+0x60` and `+0x80`. The race-start reset writes `+0x90`, `+0xA0`, and `+0xA8`.
The readout searches six known table entries, then can make a separate lookup with an unchecked index from history.
Main `00542956` and Server `00542466` add eight times the 32-bit index to the table base. The address calculation wraps at 32 bits. The six entries used in the search do not limit this lookup. See `.local/paired-stage-lap-readout-selector-address-domain-native.json`.
The estimator uses the same six entries and also reads data next to them. In both stock images, index 6 at the six-entry base reads the first record of the next table. Indexes 14 and 15 read parts of the grid archive's parse entry. The static check does not show that these indexes occur in a race. See `.local/paired-stage-lap-readout-archive-alias-native.json`.
Index 16 reads an eight-byte value with a live race status counter in its last four bytes. Main updates `0074C86C` at `00544B90`. Server updates `0074B8D4` at `005446A0`. The rebuild stores these counters apart from the parse entry, so a copy of the table bytes cannot reflect those updates. See `.local/paired-stage-lap-readout-live-counter-alias-native.json`.

Other indexes overlap message format strings in both images. The rebuilt message code uses separate storage for those strings. See `.local/paired-stage-lap-readout-message-alias-native.json`.
The address calculation can also reach entries in the import address table. The Windows loader fills those entries with pointers to imported functions. The static proof does not show that a race uses these indexes. See `.local/paired-stage-lap-readout-iat-owners-native.json`.

The current build can give an existing storage location another name. It does not place all of these locations at their original distances from the table base. Neither readout has a source body. See `.local/paired-stage-lap-recorder-arena-native.json` and `.local/paired-stage-lap-readout-neighborhood-native.json`.

Both native readouts contain 239 instructions. The only calls enter and leave the embedded lock. The search has no separate entry with its own arguments. See `.local/paired-stage-lap-readout-recovery-boundary-native.json`.

Without a proven index limit, the address calculation can name any eight-byte-aligned start in the 32-bit address space. In both stock EXEs, this includes code, read-only data, writable data, and resources. A fixed image base alone does not keep those contents at their original offsets. See `.local/paired-stage-lap-readout-address-layout-contract-native.json`.

The estimator at Main `00542B70` and Server `00542680` uses the same lock pair. Both routines use packed words as table indexes. The native check records the operand bytes and sections, but does not establish the range of every index. These entries have no source bodies. See `.local/paired-stage-lap-estimator-operands.json`.
The estimator uses the current history row, not the car, to read both indexes. A negative row time skips the table reads. An unordered time does not take that exit. The first row can reach the estimator without the selector defaults, and the readout cannot use its later row write to supply the first row's index in the same call. See `.local/paired-stage-lap-selector-paths-native.json`.
One native path rebuilds just one history row and then uses the short readout. The builder starts both first-row indexes at zero. The readout can set `+0x30` to a value from 0 to 5, and the next helper can set `+0x2C` to 3. This path does not prove where the indexes come from on other paths. See `.local/paired-stage-lap-scratch-selectors-native.json`.
The sampled readout chooses only rows 0–5, even if x87 rounding makes the random fraction equal to one. Its writes stay inside the 178-byte copy and do not touch the first row's two selector words. This does not prove the values copied into scratch. See `.local/paired-stage-lap-sampled-row-bound-native.json`.
If rows 0–4 have finite, nonnegative times and a sample selects row 5, an ordered sample can activate row 5 before the copy returns.
The estimator then reads row 5's indexes. The sample does not set `+0x30`, and no next row can set it through the overlapping write.
The analysis does not show that a game call reaches these conditions. See `.local/paired-stage-lap-sampled-terminal-activation-native.json`.
When the counts match, the recorder can reuse a history without setting either index. A whole-history copy or a row shift can carry an older index forward. The history at car offset `+0x1D9F` can get its first row from a different history or from its own second row. The lane restore also supplies both index words. See `.local/paired-stage-lap-history-provenance-native.json`.
A local persistent archive can supply the descriptor that the restore copies. The reader checks the file and the record type, but it does not check either index. The analysis does not identify a specific archive that reaches this path. See `.local/paired-stage-lap-history-restore-origin-native.json`.
The Main poll at `0055CD70` calls the restore gate `0059B650` from `0055D018`. The Server poll at `0055C880` calls `0059B160` from `0055CB28`.
Neither call passes a filename. Each gate gets the same descriptor object that its image's filename setter uses. Only stage 5 reaches the archive reader on this path.
The analysis does not identify the name used on this path or bound the selectors in the archive. See `.local/paired-stage-lap-restore-requester-loop-native.json`.

The Main and Server workers switch to the home directory before they pass the stored name to RTS. The RTS export at `10001B60` is ordinal 90. It selects the read path for direction zero and the create path otherwise.
The read path can try two configured drives. On failure, it can also search a file library. It combines the current directory with the name for the file object, but passes the original name to the library lookup.
The direct create path passes the original name to the stream opener. The static checks do not identify the filename or the path used in a game. See `.local/paired-stage-lap-restore-rts-path-provider-native.json`.

After a track match, the archive reader can queue an empty `D3` transfer. A received `D3` applies snapshots that the service already holds. The receive path can queue another empty `D3` on its argument context.
Neither queue action carries the archive data. The static check does not connect the outgoing request to a receive call. See `.local/paired-stage-lap-restore-d3-control-native.json`.

Track setup at Main `00558AA0` and Server `005585B0` uses the rebuilt RTS library. The Win32 check covers the outer file version, checksum, and parameter limits. The stock reader checks the outer `STGP` version but uses the child `STGD` version as a table index without checking it first.

The replay setup codec writes the packed rows and their checksum. The preset loader selects player files, track files, or the track setup. Win32 checks cover both images.
Native evidence is in `.local/replay-setup-codec-native.txt` and `.local/replay-preset-paths-native.txt`.

Setup calibration at `004254D0`, `00425AD0`, and `00424860` uses C++ for both images. Checks cover gear ratios, rounding, bank selection, and clearance. The stock angle and track version lookups do not check the index. The rebuilt code still needs an owner for reads beyond the 1,352-byte angle and gear tables.
The native setter for setup row `0x3A` accepts values from 0 to 32,767. This does not limit the calibration reads to the 169 pairs in the table. See `.local/paired-setup-angle-image-index-native.json`.
The original lookup can reach beyond the read-only section. That section also contains import addresses the loader writes, so a copy of the section would not supply every value the lookup can read. Evidence is in `.local/setup-angle-version-native.json` and `.local/setup-angle-image-mapping.json`.

Native evidence is in `.local/track-scene-load-native.txt`, `.local/track-camera-math-native.txt`, `.local/track-path-textures-native.txt`, `.local/replay-snapshot-rebuild-evidence.txt`, and `.local/setup-calibration-native.txt`. Win32 results are in `.local/server-build`.

Startup slots 349 through 370 set up 22 calibration records in each image. The Release object check matches all 111 word writes per record in order, including the x87 operations and the load of the live scale from slot 342. Evidence is `.local/startup-integration-check/bank-named-calibration-ordered-coff.json`.
Slot 844 installs the environment timer table in both images. Spotter slots 845 through 859 still need complete method tables. The native addresses are in `.local/startup-integration-check/spotter-startup-844-859-native.txt`.

Main and Server each have 12 more Black Box HUD setup entries. The Release object check matches the image-specific receiver, parameter index, getter call, and four-byte store for each entry. Other HUD slots still need source.
Startup slot 2209 installs the 18 NonAICar methods in each image. Server slot 2265 installs 27 PacePitExit methods. The Release object check covers all 63 method slots, stack cleanup, and the order of the name, ID, and table stores. Evidence for both checks is `.local/startup-integration-check/hud-race-export-coff.json`.

Main startup slot 2206 installs the 18 DoneForSession methods. Ten are the same methods used by NonAICar. The Release object check covers both branches of the entry method and the order of the startup writes. Evidence is `.local/startup-integration-check/main-done-for-session-2206-release-coff.json`.

Main startup slot 2253 installs 27 Stop methods and a null pointer. The Release object check covers the stack cleanup sizes and the seven calls that pass results through from the selected path. The speed method stores one 32-bit float and leaves no result in ST0. Evidence is `.local/startup-integration-check/main-stop-2253-release-coff.json`.

State read slot 21 publishes the active and track setups only in phases 4 and 5. It copies and calibrates both setups before it publishes the result. Slot 24 publishes the track inspection result in phase 4 or later. Both slots register with no release callback in either image.
Main and Server startup bind four CARF metadata string records per image. The Release object check confirms the field-clear order and that each exit callback sets its guard bit before it destroys the record. The same check confirms reverse teardown for the Server wheel bank at `0054BB00`. Evidence is `.local/startup-integration-check/setup-cini-wheel-static-review.txt`.
Main teardown at `0054BFF0` also walks the four records in reverse order. The retained Release object matches the stock cell release, lock cleanup, and array cleanup order. Its instruction and relocation listing is `.local/startup-integration-check/main-recorded-bank-retained-release.txt`.

Main `004FE280` opens the car file and calls the CARF parser at `004FE330`. The Win32 Release check covers the 16-byte stack cleanup, six chunk types and the skip callback, CINI cleanup, and the late CREW appearance read. The parser uses the existing Main metadata records and the rebuilt RTS `LoadFromMemory` import. See `.local/main-profile-carf-native.json` and `.local/startup-integration-check/main-carf-lane-release-coff.json`.

Server `0056BD40` loads the series roster. Its car loader at `004FDD90` opens the file and calls the CARF parser at `004FDE40`. The Release object check finds the call from the roster worker and the original 16-byte stack cleanup in both car entry points. A separate link probe that requires the roster finds no extra unresolved symbols. The outer player profile loader is not in that probe.
The latest all-export archive has one definition for each of five Server roster and car functions. Its link logs do not show which of those members the linker used. See `.local/startup-integration-check/hud-race-roster-owners.json`.

The session profile reset at `00454D70` clears seven words and keeps slot `895` in both startup tables.
The Release objects write the same fields in the same order as the stock code.

Both startup paths call the shared profile setup at `00454DB0`. Each image uses its own profile banks, defaults, and renderer receiver. The Release object check confirms the 4,096-word text clear, 5 speed and 25 system registrations, and the 29-word copy with fresh reads of the selected row. The renderer queries jump directly to the selected methods, including the method that returns a value in x87 ST0. See `.local/startup-integration-check/paired-session-profile-native.json` and `.local/startup-integration-check/release-paired-session-profile-coff.json`.

The locked current-view readers at Main `00599A80` and Server `00599590` match after address changes. They write the lock before they publish the view pointer. They do not publish the replay row bank. Their calls and state still need source bindings. See `.local/startup-integration-check/paired-locked-current-view-reader-native.json`.

One consumer reads offset `+0x30` from the published view. A second consumer copies `0x929` DWORDs when it has a non-null view. That copy proves a read span, not the size of the whole view. See `.local/startup-integration-check/paired-live-view-result-handoff-native.json`.

The Server voice startup and shutdown wrappers at `00453190` and `004531A0` use the packed receiver at `0089D4E4`. The wrappers and their Main equivalents match after address changes. Server still needs bindings for these wrappers and their resource providers. See `.local/startup-integration-check/paired-session-voice-lifecycle-native.json`.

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
Slot `1143` sets the replay standings module to 7 at Main `00477290` and Server `00477260`, then clears two 32-bit fields. Row `1523` uses the same module word for the profile setting. The registered exit callback sets guard bit `0x02` only when clear. The standings readers and slot `1142` remain unbound. See `.local/paired-crt1143-replay-standings-startup-native.json`.
Slot `2238` starts the 51 track model profiles in both builds. Server `00525650` clears six fields in each row before it sets the table pointer. It registers the exit callback at `005256A0`, which calls the profile destructor in reverse row order. The Release object check confirms the bank, write order, and exit calls. See `.local/startup-integration-check/release-locale-tapi-track-profile-startup-coff.json`.
Slot `3218` sets up the two shared-memory rings at Main `005B0290` and Server `005AFDA0`. A Win32 check covers the method tables, reverse exit order, heap release, and the overflow pointer left intact by the original reset. Evidence is `.local/server-build/shared-ring-init-native.txt`.
Slot `3293` starts a separate pair of rings at Main `005B6C00` and Server `005B6710`. Its exit callbacks at `005B6C80` and `005B6790` reset the second ring before the first. Both startup rows share one delete table in each build. The Release object check confirms the write order and leaves both overflow pointers intact. See `.local/paired-crt3293-session-ring-startup-native.json` and `.local/startup-integration-check/release-paired-session-ring-startup-coff.json`.

The background clock reset at `0055D060` updates the car packet revision before it resets the 48 client model rows and stops recording. It shares the model clock code with `00563100`. Both builds match 72 x87 cases and check the state changes in order.

The background shutdown at `0055D430` closes the shared voice handles, drains the context, then stops the background services. Model release at `004346F0` drops 48 slots and clears the type tree. Both builds check Windows mappings, context changes, and release order.
Voice attachment at Main `005B0370` and Server `005AFE80` opens the original named events and version-3 mapping. A Win32 check covers missing resources, ring positions, event rights, and detach. Neither executable has a working entry link. Evidence is `.local/server-build/voice-transport-native.txt`.
Main task setup at `0056F380` initializes the queue and all 125 request records. Server context startup at `005C2070` clears 44 rows. Server loopback setup at `005CE9C0` clamps the four settings in place. Evidence is `.local/server-build/background-network-startup-native.txt`.
Background startup at Main `0055D0E0` and Server `0055CBF0` compiles as C++. Win32 checks cover telemetry, both 50-record replay banks, input events and rebinding, and Main car setup `0051A730`. The full startup did not run. Evidence is `.local/main-build/background-startup-native.txt`.
The task dispatchers at Main `005BAD80` and Server `005BA890` match the phase masks in their 111-row tables. The callback tables are not fully bound. Evidence is `.local/background-task-dispatch-closure.json`.

Server `005C2530` sets the close byte before it reads the logging flag. Server `005BAE00` clears the background request, stops the recording models, and resets playback only if recording is ready. The direct entry is bound. It does not bind command 107 in the table.

Main `0059C110` and Server `0059BC20` restore recording state before they clear it. Both Release objects reacquire the service and jump to its clear routine. The object check also covers the snapshot copies and the order of the motion flag reads and writes. See `.local/startup-integration-check/release-record-controller-finish-coff.json`.

Main `00630D50` copies worker packet data forward. The caller then records the text length and writes the final zero byte through `0062E470`. Main `00696800` uses the original writable string range and the shared fallback buffer. See [Worker references](networking.md#worker-references).

Main `005854A0` and Server `00584FB0` clear the primary pool before the secondary pool. They read each mark after the clear and lower the signed free cursor only when it exceeds the slot index. The Release object check matches both stage callers and the existing storage. See `.local/startup-integration-check/release-stage-pool-reset-coff.json`. This change does not connect the live particle updates.

The Server state registration assigns `0059ADD0` as the current-view release callback. It clears the lock before it releases the row references. The current-view reader at `00599590` remains unbound.

Main registers `0059DDC0` as the `lockedstBGState` reader. It returns null when the background is stopped. Otherwise it updates the original 25-byte record and publishes its address last. The Release object keeps both stage reads, both context reads on the valid path, and four separate reads of the recorder pointer. See `.local/startup-integration-check/release-background-state-worker-cleanup-final-coff.json`.

The `lockedstSpccText` reader is also bound in Server at `0059E5D0`. It clears the output first. In phases 4 and 5, it reads the voice text flag, calls the CRT wide copy, then publishes the buffer address. The Release check confirms that it uses the original Server storage and that Main `0059EAC0` did not change. See `.local/startup-integration-check/release-paired-spcc-state-text-coff.json`. The Server voice loaders and text writers remain unbound.

The particle update at Main `00583B30` and Server `00583640` records event 5 before it checks whether model updates are enabled. The live tick callers at `0055BFD0` and `0055BAE0` remain unbound.

The Main stage selector calls `005B5900` after it restarts recording. This routine resets the quad ring and clears the quad history without resetting the scene. The Release object uses the existing ring and history storage. See `.local/startup-integration-check/release-stage-quad-reset-coff.json`.

Four callback writers now read the original value slot in C++. Both Release objects keep the call, handle reload, value read, and store in that order. See `.local/startup-integration-check/release-render-protocol-context-coff.json`.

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

Main preparation at `00529C70` uses five values from the same writable table. Three Main controller views at `00760FC0`, `00760FEC`, and `00760FF4` share the early zero-filled block at `00760B30`. The row refresh and force code share the writable threshold at `0074C954`. See `.local/startup-integration-check/main-model-data-owners-release-coff.json`.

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

## Main garage state tables

The read-only tables for `InGarageSlow` and `InGarageFast` at `006E9870` and `006E98B8` each hold 18 direct callbacks. The Release objects keep both startup stores and the original slot order. The four empty action callbacks pop one stack word. The two active checks and three shared false checks clear only AL.

See `.local/startup-integration-check/release-main-garage-state-tables-coff.json`. This verifies the table routes and leaf calls, not complete garage behavior.

## Draw state and input startup

Startup row 2191 writes 12 ordered 32-bit values to the existing draw state in each build. Main uses `0051C220` and `00BCF760`. Server uses `0051BD30` and `00BCE7D0`. Each registers its own empty exit callback after the writes.

Main startup row 3424 calls `005D1B20`. It constructs the existing input device at `00F5D500` before it registers the destructor callback at `005D1B50`. Server row 3424 and the next Main input-context row are unchanged.

The Release object comparison covers those startup routes and the order of the writes and calls. See `.local/startup-integration-check/release-paired-draw-state-and-main-input-startup-coff.json`.

## Replay holder startup

Startup row 2056 uses Main `005002B0` and Server `004FFDC0`. Each routine clears 32 object holders in order, then clears four separate audio and object holders. It uses the existing storage.

Main `00500320` and Server `004FFE30` release the four separate holders first. They then release the 32 row holders. Both groups use the reverse of the clear order. The exit callbacks do not clear the holders.

The Release object comparison covers the storage addresses, helper calls, and loop bounds. Startup rows 3548 and 3552 are unchanged. See `.local/startup-integration-check/release-paired-replay-holders-direct-storage-coff.json`.

## Server scoring and menu stream startup

Server startup row 2977 runs `00599030`. It installs nine scoring methods at `006F5D8C` and initializes the category at `00D946FC`. The exit callback at `00599060` restores only the method table pointer.

The Release object comparison covers the method order, live field reads, and all 848 initial bytes of the scoring tables. Server uses its own writable tables. The Main scoring code and data did not change.

Startup row 1268 constructs the buffered audio stream for `uimain.pmf`. Main `004888A0` uses `008C5B3C`. Server `00488870` uses `008C4BAC`. Both register an exit callback after construction.

The Release object comparison covers the original constructor arguments and the two RTS imports. It does not prove playback or verify the rest of the scoring path. See `.local/startup-integration-check/release-server-category-order-and-paired-menu-stream-coff.json`.

## Session input and list command

The Main input table at `00751E9C` holds six name and callback pairs. The Release objects use offset 0 to read names and offset 4 to call handlers. The check covers the mechanical fault call's receiver and five stack arguments, and the x87 rounding before the pit stall setter.

Main uses separate four-byte scales at `006F6F80` and `006F6F90`. The Release objects read them directly as x87 operands. The indexed table at `006F6F64` is still unbound.

Server startup row 3098 registers `list_commands` at `005A5C40`, using the descriptor at `00E0ADE0`. The list at `005A5DA0` uses the existing registry. The exit callback restores the base table and detaches the named command. The Release object check covers startup, the list's call order, and both reply frames. It does not show that either game receives commands.

See `.local/startup-integration-check/release-main-input-scales-and-server-list-command-coff.json`.

## Main track rules and pit paths

Main track startup calls the rule loader at `0041C120`. It loads the inner loop, Gilligan, both enter-pit rule sets, and the cut course in that order. The Release objects show the existing profile bindings, the packed flag and coordinate writes, and the call to build the pit gate at `0041DE80`.

Main startup rows 2261, 2266, and 2267 install the Panic, Pit0, and Pit1 method tables. Both tables have 27 callbacks. The Release objects use the same path records as the existing spline builder. Pit slot 20 returns the Panic record; slot 12 sets AL without clearing the rest of EAX. The Server rule, wrap, and path objects keep their existing routines.

See `.local/startup-integration-check/release-main-track-rules-and-pit-paths-coff.json`. These checks cover startup and selected calling boundaries. They do not cover track loading or pit behavior in the game.

## Main track frame segments

The Main frame driver at `0052C640` calls the passive update at `0052D030`, the rewind at `0052D340`, and the advance at `0052D470`. The Release object check covers all three calls.

The passive update keeps the projection and mask write order. It uses the existing rules routine at `00401AB0`. That original routine differs from the passive tail at `00401A50` only in two relative call offsets that reach the same function.

The rewind reads three packed counters before it writes any of them. The Release objects keep the shared stack argument and the order of the blend calculation and controller call.

The advance keeps the lap readers' stack arguments and the extended floating-point result, then writes the sample to the ring. It reads each of four existing records under its own lock. The frame gate uses the full return value from its final call.

See `.local/startup-integration-check/release-main-track-frame-segments-coff.json`. These checks do not cover a full frame in the game.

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
