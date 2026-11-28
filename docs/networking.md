# Networking and recording

`src/network` contains partial transport and recording code. It does not establish a complete network session or replacement Main EXE. See [component status](components.md).

Main session starts at `005C28D0` and `005C29E0` use C++. Both builds check argument bits and call order. The primary start resets task timing and reports the event. The alternate start reads the live log flag after initializing the session.
The shared Main body at `005C2A50` also uses C++. Both builds check three timed intervals, all four clock gates, and both queues through rebuilt RTS.

Discovery setup at `005CCA20` uses C++. Both builds check port overrides and interval defaults, including signed zero and NaN. The check leaves the socket address and Windows last-error value unchanged.

Main and Server start discovery with their own IPX address and profile storage. Both builds check that the reset leaves adjacent bytes alone and that the profiles read the live values.

Server discovery payload setup at `00547350` uses C++; it passes a null pointer and zero length to the payload setter.

Server discovery at `005CC140`, `005CC650`, and `005CC9E0` passes Win32 checks for startup, local UDP bind, ping timing, and queue cleanup. The protected context pool, socket attachment, and close reports also pass isolated checks. The application does not yet call the recovered Winsock startup. Evidence is `.local/server-build/network-ticks-native.txt`.

The serial query at Main `005CBC60` and Server `005CB770` uses C++. A Win32 check rejects a non-serial handle without changing its output. Disabled Server startup at `005CA310` clears exactly four connection flags.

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

## Recording callback source

All 42 mandatory recording callbacks now have C++ bodies in both recovered archives. The archive check does not establish playback behavior or a linked Main EXE.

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

## Worker references

The C++ member views at `00664AF0` and `0066BED0` replace 225 native assembly bytes. Each configuration passes 234 finite comparisons, covering all 84 native and 65 reachable emitted instructions. Both actual archive indexes bind the real providers; obsolete fastcall symbols are absent.

The checks cover reference-count wrap and signed deletion, late argument reads, callback mutations, output aliases, store order, and callee-saved registers. The views declare no owner layout. Evidence is `.local/network/worker-reference-readable-v1/{Debug,Release}-proof-01.json`. Win32 lock/atomic implementations, virtual deletion, scheduling, and exception delivery remain separate boundaries.

## Shared state and evidence

Configuration, reset, transition, and history points bind the existing Main zero owner. They add no allocation or inferred object extent. Two separate writable history ticks at `007522B0` and `007522BC` add eight initialized bytes, each starting at `FFFFFFFF`.

Main uses one 48-record client model bank for lookup, reset, and timed chat. Both builds check all four active-flag combinations per record and the exact reset range at `00574000`. The timed chat path at `005BB420` checks eight messages through the Main formatter and rebuilt RTS ring. No live socket is opened.

State evidence is `.local/network/recording-callback-effect-state-v1`, epoch `02`. Selection evidence is `.local/network/recording-callback-effect-transition-v1`, epoch `06`. History evidence is `.local/network/recording-history-bank-readable-v1`, epoch `05`; it also checks unchanged lifecycle functions, data owners, registration, and both actual archive indexes.

Native addresses and detailed function evidence remain in source comments and `.local/function-evidence-reference/networking.md`.

The recording checks do not qualify arbitrary private frames, unmasked exceptions, complete recording lifetime, thread scheduling, live sockets, or full-game compatibility. The separate network checks use local peers. No original game code runs.
