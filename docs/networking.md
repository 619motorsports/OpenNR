# Networking and recording

`src/network` contains partial transport and recording code. It does not establish a complete network session or replacement Main EXE. See [component status](components.md).

Main session starts at `005C28D0` and `005C29E0` use C++. Both builds check argument bits and call order. The primary start resets task timing and reports the event. The alternate start reads the live log flag after initializing the session.
The shared Main body at `005C2A50` also uses C++. Both builds check three timed intervals, all four clock gates, and both queues through rebuilt RTS.

The Main session packet field table at `006F56B8` is read-only. Its 231 Release bytes match all 11 stock records. See `.local/startup-integration-check/release-session-packet-fields-object.json`.

Main uses source for the `RefCount`, `ByteBuffer`, and `OffsetByteBuffer` method tables. Each table keeps its runtime type record one word before its deleting method. The Release object refers to the existing `type_info` table and all three deleting methods. See `.local/startup-integration-check/release-protocol-stream-views-coff.json`.

The empty string views at `006FC5F8` and `006FC614` remain unresolved. Both read a byte before the view, and counted reads can reach nearby method tables. Separate zero buffers would change those reads. See `.local/main-protocol-empty-views-native.json`.

Main key setup at `0069EE00` reads the Blowfish seed from one read-only table in source. Its 18 round keys and four 256-word boxes match the 4,168 stock bytes at `006FD050`. The Release object check found only two changed references in key setup. It does not check exception delivery or a network session. See `.local/startup-integration-check/release-main-blowfish-seed-coff.json`.

Main prepares the worker text buffer in C++ at `0062E490`. The Release object keeps the buffer field and prefix access order. It uses the existing length error, grow, and free routines. The caller still tests the low return byte. See `.local/startup-integration-check/release-main-worker-text-capacity-coff.json`.

The Server phase-four publisher calls the recorder track update at `0053F850`. Its Release object preserves the compare and apply order, the x87 threshold checks, and the report terminator. The Main recorder path is unchanged. See `.local/startup-integration-check/release-server-live-recorder-track-apply-coff.json`.

Discovery setup at `005CCA20` uses C++. Both builds check port overrides and interval defaults, including signed zero and NaN. The check leaves the socket address and Windows last-error value unchanged.

Main and Server start discovery with their own IPX address and profile storage. Both builds check that the reset leaves adjacent bytes alone and that the profiles read the live values.

Server discovery payload setup at `00547350` uses C++; it passes a null pointer and zero length to the payload setter.

Server discovery at `005CC140`, `005CC650`, and `005CC9E0` passes Win32 checks for startup, local UDP bind, ping timing, and queue cleanup. The protected context pool, socket attachment, and close reports also pass isolated checks. The application does not yet call the recovered Winsock startup. Evidence is `.local/server-build/network-ticks-native.txt`.

The serial query at Main `005CBC60` and Server `005CB770` uses C++. A Win32 check rejects a non-serial handle without changing its output. Disabled Server startup at `005CA310` clears exactly four connection flags.

CRT slot 3400 starts at Main `005CA770` and Server `005CA280`. It initializes four records in the same zero-filled storage that serial startup uses. In each record it fills two 256-word ranges with `0xFFFFFFFF` and clears five fields. The Release object check confirms the range, order, and width of the stores. It does not test a serial device. See `.local/startup-integration-check/release-paired-serial-record-startup-coff.json`.

CRT slot 3394 starts the four modem records at Main `005C8640` and Server `005C8150`. Both use their own existing record bank. The Release object check confirms the ordered field stores and two 256-word fills per record. Server device enumeration still clears only the in-use byte in each row. See `.local/startup-integration-check/release-locale-tapi-track-profile-startup-coff.json`.

Server modem startup at `005C82E0` and query at `005C8E50` use the existing Windows TAPI loader. A local check covers an invalid device, an empty device list, and disabled shutdown. No physical modem was tested, and the multiplayer screen does not yet call these Server providers.

Server TCP shutdown at `005C4EC0` keeps listeners open until the last active socket closes. A Win32 check covers the final slot in the 42-slot pool and checks that both loopback listener handles close.

Server loopback at `005CEC30` uses its own 21-entry socket table. A Win32 check connects the two in-memory endpoints and transfers a seven-byte packet. The statistics loop at `00547260` sends record `0x87` through the real transfer queue. The check covers the send threshold, record bytes, and skipping a send while one is still queued.

Server `005C2950` and `005C29D0` keep space for transfer replies. A Win32 check confirms that a group of four records either goes into the rebuilt RTS ring in full or stays out. It also checks the send guard and the unused type 1 record.

The connection ratio at Main `005C3320` and Server `005C2E30` uses C++. Both builds match the old rebuilt assembly in 3,840 cases. The check covers the full x87 result, exception flags, and socket calls.

The client transfer paths at Main `005B5CB0` and Server `005B57C0` select where to receive each packet. A Server check covers the message destinations and size limits. The connection check at `0055A7F0` covers retry after a full queue, the two sent packets, and timeout reports. It supplies the lookup response directly; it does not run the view worker or the complete client.

Main chat formatting at `005B5FC0` uses C++. Both builds check the size limit, the low byte of the message type, and trimming spaces without trimming tabs.

The result snapshot table at `006F7690` uses C++ member pointers. The class name at `00752FF4` stays writable.
Both Win32 compiler modes keep all three targets in order. The snapshot constructor binds to the same read-only table.
The base table at `006ECC20` and both 23-entry tables at `006ECBC0` and `006F77B8` also use C++.
Both Win32 compiler modes keep every target in order. Nine empty callbacks keep their original stack cleanup.

## Main record controller

The initializer at `00415050` installs the read-only table at `006ECE00`. The Release object matches all 18 stock callback slots in order.
The phase update at `00540890` sends phase messages before it checks the model packet. The track update at `00540A80` marks the context when validation fails.
The comparison at `0053FD70` skips equal and unordered values in direct float comparisons. The limit check at `00540220` rounds the difference to a 32-bit float.
The failure path at `00540D8E` returns the address `00BE0E68` from Main's shared storage. The Release entry probe resolves that binding.

Evidence is `.local/core/background-record-controller-006ece00-evidence.txt` and `.local/core/record-validation-buffer-coff.txt`. These checks do not establish runtime behavior.

Both dispatchers now call the slot and model receivers. Main uses `005405D0` and `00540630`. Server uses `005400E0` and `00540140`. The Release object check covers signed lane counts, the 26-word model copy, and the packed words read after the model notice. See `.local/startup-integration-check/release-record-controller-finish-coff.json`.

The Server position setter at `00540BB0` shares the Main setter logic at `005410A0` and uses the same compiled bank trim function. The Release archive check follows the Server dispatch call and confirms the ordered position reads, status byte writes, final position store, and trim with priority 3. The trim writes the free byte count before the record count. See `.local/startup-integration-check/release-paired-night-query-pointer-recorder-coff.json`.

## Recording callback source

All 42 mandatory recording callbacks now have C++ bodies in both recovered archives. The archive check does not establish playback behavior or a linked Main EXE.

CRT slots 2057 and 2058 install the incident and lap replay observer tables. Main stores the tables at `00B6FB38` and `00B6FAD0`. Server stores them at `00B6EBA8` and `00B6EB40`. Both images bind their own tables.

All six callback instruction streams match after masking address operands. The terminal lap entries, Main `00508F20` and Server `00508A30`, are both a single `RET`. Both images have the same record scan, attach, and detach instruction forms. Their recording cells and external calls differ by address; the comparison does not prove those providers equivalent. See `.local/paired-crt-2057-2058-observer-bodies-native.json`.

Main and Server share the record scan, attach, detach, and lap predicate. Each image supplies its own ring and state. Main uses its own clock at `00500860` and three speed controls at `005029A0`, `00502A50`, and `00502AD0`. See `.local/paired-replay-speed-controls-native.json`.

Main source covers all six calls to lap setup `00505390` and both calls to incident setup `00504F80`. See `.local/paired-replay-lap-control-callers-native.json` and `.local/paired-crt-2057-2058-observer-setup-refs-native.json`.

Main incident search uses its own model and damage packet providers. `005AD330` primes the damage history, and `005AD350` clears it. See `.local/main-replay-incident-providers-native.json` for the three predicates, their state, and the exact constants.

The Main recording tick at `00503A80` calls the key controls at `00503C00`, advances replay effects at `00507C90`, and services the active observer at `00504EF0`. The key controls call the frame, lap, incident, and boundary seek entries. The boundary seeks use the Main position setter at `00501F70`. See `.local/main-replay-tick-native.json`, `.local/main-replay-effects-and-frame-controls-native.json`, and `.local/main-recording-position-native.json`.

Main and Server read the driving view through `00411520` and `00445710`. Main calls it during position setup, and Server calls it during camera setup. In each image, startup slot 714 and setter `00445720` use the same word. The player loader at Main `00444BB0` and the race-view callback at `00474AF0` still need source.

The Release object audit found the Server camera call after a live state read and before the comparison. See `.local/startup-integration-check/paired-personal-player-startup-native.json` and `release-paired-personal-player-coff.json` in the same folder.

The effect service uses C++ for its event loop and reference handling. The x87 instructions still read the step word, compare durations, and round elapsed time at the store. The frame controls still end with jumps to the playback step.

The Win32 Release effect object reads the arguments from the original stack slots, keeps the duration in x87 through the comparison, and passes the live holder value to the release call. See `.local/startup-integration-check/release-phase-four-coff-provider-audit.json`.

The Main transition at `0055C4B0` enters phase 5 for packets with bit `0x40` set. It saves the background clock, restores the game request, zeros the replay rate through `00569270`, and stops focused input effects. See `.local/main-phase-four-accept-transition-native.json`.

The Release object check found 32-bit x86 definitions for the replay tick, key controls, observer table initializers, position setter, frame controls, and phase-five transition. The five related missing symbols are absent from the new Main linker errors. Main still does not link. See `.local/startup-integration-check/release-replay-coff-provider-audit.json`.

Main `00507880` jumps to the existing seek cleanup. The next three startup entries clear the effect, event, and marker rows in the same arena. The effect list writes 255 links for 256 rows. The Release objects keep the original call order, clear spans, and count store order. See `.local/startup-integration-check/release-session-startup-closure-coff.json`.

The Main reset and shutdown paths call `00505700`, `00507AE0`, `005084F0`, and `00508750` in order. The Release objects pass the effect slot and seek row on the stack at their release calls. Startup still jumps to the seek cleanup. The checks cover these transfers, not the bodies selected through the replay objects' method tables. See `.local/startup-integration-check/release-replay-contact-closure-coff.json`.

Stage selection calls the recording routine at Main `00501580` and Server `00501090`. It scans the recording history before it trims effects and events. The Main caller and both existing playback calls use the same scanner at `00504D60`. See `.local/startup-integration-check/paired-stage-recording-native.json`.

The event 5 writers at Main `005841D0` and Server `00583CE0` encode primary particles in the existing scratch buffer. The Release objects pass both pointers at all six packer calls in each writer. Each writer calls event begin and append, then jumps to commit. See `.local/startup-integration-check/release-stage-recording-particles-coff.json`. This check does not run the live tick.

Server replay callbacks `005ABB90` and `005ABAB0` pass the auxiliary record in ECX and preserve the stack arguments for `0059FCF0` and `0059FB40`. The Release object check confirms that the receivers read the rate from the stack after updating the tick delta. Evidence is `.local/startup-integration-check/replay-auxiliary-call-homes-release.json`. The replay bank startup at `005A9B10` still needs its protected record constructor and cleanup.

The four state callbacks at `00508870`, `00508A10`, `00508AE0`, and `00508B40` cover 596 native bytes. Each configuration passes 16,320 finite native/current/scalar comparisons, including explicitly classified memory prefixes.

The selection callbacks at `00508930` and `005089A0` cover 213 native bytes. Each configuration passes 7,062 finite comparisons and rejects 44 altered operand controls. These checks cover all 256 selection bytes, signalling NaNs, signed zeros, call mutations, argument-home aliases, and bounded memory prefixes.

Kind 24 treats only `FF` as a null model. Other bytes become signed indices. Its transition state read follows the genuine getter call. Both callbacks retain their native insertion packets and signalling comparisons.

The insertion, finder, release, lookup, and setter algorithms remain separate provider obligations. Finite call summaries do not qualify those algorithms anew.

Kind 14 at `005B5760` and its real ring helpers at `005B5150` and `005B50F0` cover 323 native bytes. Each configuration passes 8,562 finite comparisons. The checks enter both helper algorithms and cover signed ticks, ring wrap, overlapping copies, live argument homes, and bounded memory prefixes.

Kind 3 at `005ABFA0`, the packed-model decoder `005A2FD0`, flag decoder `005A2F30`, and tick getter `005A19A0` pass 490 finite comparisons per stream. They retain shared state, live argument reads, overlapping outputs, signed tick differences, and callback mutations.

The descriptor function at `005BEAF0` is also C++. Its compiled x87 tangent pipeline passes a separate instruction-level comparison without a scalar64 spill or a replacement math call.

Evidence is `.local/network/recording-kind3-readable-v1/accepted-current.json`. Descriptor return and callback effects remain declared boundaries in the finite comparisons. The descriptor body has its own structural evidence; malformed packet lengths, private-stack aliases, x87 condition bits, and unmasked traps are not qualified.

Kind 125 at `005ACFE0` clears the debug window when requested, prints the payload, and advances the row. Both compiled objects preserve the load order, calls through two RTS data slots, and signed row wrap. Evidence stays in `.local/network/recording-callbacks-native-v1`. The final Main EXE and RTS DLL still need to link these slots.

Kind 6 at `00557750` sends the sound resource and optional position to the voice pool at `00557480`. Both builds keep the ten call arguments and use the same Main storage for the free list at `00BF8D68`. The pool startup is recovered at `00557380`; its Main initializer table slot `0071D6F8` is not linked yet.

The kind 16 reset at `00524E40` visits each live model row and 48 fixed pairs. Its provider at `00523DE0` copies a frame and blends the position and heading. Both builds bind the same row storage at `00BCF868` and the source-owned selectors at `0074BA58`. The static checks do not cover x87 status bits or unmasked exceptions.

The last two events are the packed frame update at `00524EC0` and the full model update at `005AC080`. Their compiled objects bind the recovered row, track, and model providers. The frame update uses a native stack cache whose initial value is not covered by this check.
The archive check and native address map stay in `.local/network/recording-callbacks-native-v1`.

Server's replay decoders at `005A00A0` and `0059FEA0` keep the receiver in ECX and remove eight bytes of stack arguments. The Release check also covers the frame decoder at `005A2880`. Evidence is `.local/startup-integration-check/bank-named-release-coff.json`.

Server's extended car receiver at `005A1250` now has its own mode-2 packet builder at `005A2040`. The Release object check covers the packed fields, stack cleanup, and links to the Server's three builder entries. It also covers the calls and tail jumps in the separate race-start reset at `0050ECA0`. The live receive and race-start paths still do not call these leaves. Evidence is `.local/startup-integration-check/hud-race-receive-reset-coff.json`.

## Worker references

The C++ member views at `00664AF0` and `0066BED0` replace 225 native assembly bytes. Each configuration passes 234 finite comparisons, covering all 84 native and 65 reachable emitted instructions. Both actual archive indexes bind the real providers; obsolete fastcall symbols are absent.

The checks cover reference-count wrap and signed deletion, late argument reads, callback mutations, output aliases, store order, and callee-saved registers. The views declare no owner layout. Evidence is `.local/network/worker-reference-readable-v1/{Debug,Release}-proof-01.json`. Win32 lock/atomic implementations, virtual deletion, scheduling, and exception delivery remain separate boundaries.

The Main narrow copy at `00630D50` keeps the original destination and copies forward in four-byte groups, then in bytes.
The worker caller at `0066A5E0` then calls `0062E470`. This function stores the length, reloads the buffer pointer, writes one zero byte after the text, and returns the length. The Release object keeps that order and the four-byte stack pop. See `.local/startup-integration-check/release-worker-text-length-coff.json`. This check does not run the worker.
Main cleanup at `0062D5B0` decrements the byte before the text buffer or frees that prefix when the byte is zero. It then clears three 32-bit fields in order. `0062C420` finishes the first text record before it reads the second. The Release object check covers these operations and the existing cleanup guard calls. It does not check Windows exception delivery. See `.local/startup-integration-check/release-background-state-worker-cleanup-final-coff.json`.
The Main status lookup at `00696800` returns 319 fixed results from one writable range. For other signed values, it formats text in the shared buffer at `00F9D1A0`.
The Release object check matches all 319 pointers, both format choices, and the existing worker caller. See `.local/main-protocol-status-map-native.json` and `.local/startup-integration-check/release-worker-status-coff.json`.
The static search found four direct references to the fallback buffer. All are in the status lookup. The formatter writes the text and its final zero byte. This search does not rule out other users that compute the address.

## Shared state and evidence

Configuration, reset, transition, and history points bind the existing Main zero owner. They add no allocation or inferred object extent. Two separate writable history ticks at `007522B0` and `007522BC` add eight initialized bytes, each starting at `FFFFFFFF`.

Main uses one 48-record client model bank for lookup, reset, and timed chat. Both builds check all four active-flag combinations per record and the exact reset range at `00574000`. The timed chat path at `005BB420` checks eight messages through the Main formatter and rebuilt RTS ring. No live socket is opened.

State evidence is `.local/network/recording-callback-effect-state-v1`, epoch `02`. Selection evidence is `.local/network/recording-callback-effect-transition-v1`, epoch `06`. History evidence is `.local/network/recording-history-bank-readable-v1`, epoch `05`; it also checks unchanged lifecycle functions, data owners, registration, and both actual archive indexes.

Native addresses and detailed function evidence remain in source comments and `.local/function-evidence-reference/networking.md`.

The recording checks do not qualify arbitrary private frames, unmasked exceptions, complete recording lifetime, thread scheduling, live sockets, or full-game compatibility. The separate network checks use local peers. No original game code runs.
