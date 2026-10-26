# Recovery status

The complete game remains unrecovered.
The final target is [drop-in replacements for all original game components](../README.md#final-compatibility-target).
The current recovered library does not meet that target.
The latest reviewed source snapshots contain 6383 address-associated source bodies.
These snapshots do not qualify the concurrent live source tree.
This inventory is not a count of qualified replacements. Some current bodies still fail native fidelity checks.
Several bodies still require unresolved function and state dependencies before they can link into an executable.
It does not produce the game executable.
All original assets and decompiler output remain local.
No files from this work went to GitHub.

## Source inventory

| Area | Address-associated bodies | Source coverage | Evidence |
| --- | --- | --- | --- |
| Graphics | 1134 | Extended-precision material coefficients, bitmap pixel formats and color copy, effect and material polygon rendering, multitexture setup and teardown, material queue flush and display-list completion, native window callback and initialization providers, resource-reader startup callbacks, resource-creation dispatcher, profile format-address helper, display-restoration and window-reset callbacks, whitespace classifier, byte getter and setter, profile export leaves and setters, configuration callback, archive mip-flag query and setter, factory-list population, resource partition rebuilding and transforms, hierarchy, reader cache, formatter engine and output, effects textures, resource construction, views, pbuffer lifecycle, bitmap-font drawing, screenshots, surfaces, and renderer providers | [Graphics](graphics.md) |
| Physics | 1138 | Reallocation and protected cleanup, heap-size query, allocation wrappers, heap-mode selection, CRT free and lock lifecycle, locale mapping and string counts, wide and narrow locale API wrappers, collision construction, pool lifetime and deletion, native complete PIFF chunk reader, model profile metadata owners, model binding and group/text/key storage, 64-byte name-profile methods and vtable, profile-array lifetime, CPU-flag, current-allocation, and physical-memory exports, shared loading-head address, native scalar writes, compressed writes, PIFF chunks, compression, compressed reads, archive lifecycle, file reads, decompression, streams, models, and damage | [Physics](physics.md) |
| Menus | 1571 | Row-list tick and popup transitions, file-list input dispatch, row-text append, file-list clear controls and range refresh, file-list and row-list disposal and deletion, row-list and file-list initialization, native column selection query, lap-time class, events, reports, CRT time and locale dependencies, window dialogs, constructors, control lookups, manager cleanup, recursive tree cleanup, session system-profile preparation, renderer queries for session profile setup, diagnostic file cleanup, audio volume getter, diagnostic configuration address, worker stop-event and join methods, child invalidation relay, control identifier, group construction, multiline selection, focus, events, interaction, geometry, drawing and disposal, layout controls, profile activation, input, audio, and views | [Menus](menus.md) |
| Core logic | 1635 | Activity history, aggregate and relative queries, switch initialization, stop, and accumulator reset, switch sample and activity providers, auxiliary packet and status, value controls, command dispatch and switch activation, parameter readers, auxiliary setters and group output, auxiliary mode lifecycle, descriptor registrations and startup tails, CRT initializer dispatch, session collision-model builders and geometry helpers, recorded-bank activation and lifecycle, server-model array construction and cleanup, native session configuration preparation, transfer and application, dialog character classifiers, model-session and renderer-resource startup/cleanup, player-directory formatting and session profile saving, background shutdown tail and release, game-main value leaves, raw game-server byte queries, native BGCar registration and wrapper, background wake queries and writes, index writes, interface, phase, and request queries, window and keyboard input lifecycle, interface startup and shutdown, short-model reset targets, decode and prediction, coordinate conversion, packet builders, frame updates, and game entry | [Core logic](core.md), [Application](application.md) |
| Networking | 905 | Worker protocol reply and cleanup, packet-consuming construction, packet copy construction, worker tree construction, payload handling and channel pump, ring transfers, socket receive phases and full-word CRC results, native configuration restoration and result-grid archive, recording event allocation and lifecycle, controller phase and position acceptance, record-controller preparation and reset, session-reference pool publisher, record-bank callers, version queries and recording backlink, static queue initialization and lifetime wrappers, three queue addresses, scene free-cell initialization, default-transition address, selected session mode, protected-double initialization and relocation, session transitions, client callbacks, server attachment, activation, adapter discovery, transports, transfers, sockets, and protocols | [Networking](networking.md), [Shared profiles](graphics.md#shared-renderer-startup-profile-providers) |

Recovery work covers these five areas.
Earlier shared MSVC Win32 Debug and optimized Release library builds passed.
Those historical builds do not verify the current source tree or produce the game executable.
The last accepted Debug `recovery_check.exe` execution passed. The `pixels_check.exe` result remains from an earlier checkpoint.
The current batch uses static and compilation checks. No original game component ran.

## Latest recovery

The activity, coefficient, reply, and reallocation batch covers 2,665 native bytes across five subsystems.
Four new core bodies account for 295 bytes.
Five assembly conversions account for 2,370 bytes.
Two original core storage owners add 112 bytes. One obsolete 24-byte physics cleanup table was removed.

Core adds activity history, aggregate, relative, and total queries.
The queries retain extended arithmetic, mutable thresholds, live reference reads, and the actual total-backend calling convention.
The 970-byte total backend remains unrecovered.
Graphics converts the complete material coefficient provider through a shared 80-bit floating-point source unit.
Its new compiler rule follows the existing extended-precision pattern.

Menus converts row-list tick and popup transitions and corrects their return declarations.
The proof includes recursive callers and the affected input dispatcher.
Physics converts the complete reallocator with both protected cleanup paths and late global reads.
Networking converts the complete worker reply with all six cleanup states and the original output argument slot.
Its packet initialization ledger separates 4,267 initialized bytes from nine unwritten padding bytes.

Five independent reviews pass for their recorded input versions within their stated limits.
Native private outputs and padding remain unseeded.
Entered prefixes receive no completion credit.
Excluded private-address fixtures and cold instructions receive no execution credit.
One networking fixture returns only in the logical model and receives no credit for native return equivalence.
Full floating-point state, physical private frames, hidden register observers, deeper backends, and complete exception dispatch remain unproven.

Concurrent recovery changed source files during final sealing.
The exact reviewed production and document inputs remain preserved in one private archive.
This checkpoint qualifies those snapshots. It does not qualify the concurrent live source tree.
Newer work remains outside this checkpoint.

The selected packets change seven existing production units and three existing headers. One shared graphics production unit was added.
The previous 101 CMake property blocks remain byte-identical. One generated external-object property block was added.
46 private compiler attempts produced 46 successful object snapshots for their recorded source versions.
All 21 observed PDB versions were hash-recorded before removal at 21 paths.

No original or rebuilt target ran.
Full EXE/DLL integration and complete game replacement remain unfinished.

Evidence: `.local/core/activity-coefficients-reply-batch-v1/batch-evidence.json`.

## Previous accepted recovery

The lifecycle, input, pixel, and packet batch covers 2,542 native bytes across five subsystems.
Four new core and networking bodies account for 785 bytes.
Eleven assembly conversions account for 1,757 bytes.
One obsolete 24-byte native cleanup table was removed. No storage owner was added.

Core adds switch initialization, switch stop, and the complete accumulator reset entry.
The original argument slots retain their alias and read order.
Physics converts the heap-size provider with both protected heap paths and their cleanup handlers.
The reallocator's cleanup table remains unchanged.

Menus converts the complete file-list input dispatcher with live event reads and full status results.
Its default callback providers retain the meaningful table and coordinate packets.
Graphics converts all nine bitmap pixel bodies, including the complete format dispatcher.
Independent review found and corrected the color-copy helper's pointer return contract.
Networking adds the complete packet-consuming constructor with its four cleanup states and live final argument slot.

Five independent reviews pass within their recorded limits.
Excluded private-address fixtures receive no return or coverage credit.
Native output buffers remain unseeded where the native code does not initialize them.
Hidden register observers, physical private frames, deeper backends, and complete exception dispatch remain unproven.

Six existing production units and three existing headers changed.
All 101 CMake property blocks remain byte-identical.
54 private compiler attempts produced 54 successful snapshots.
The evidence retains 46 current objects and eight historical objects.
All 26 observed PDB versions were hash-recorded before removal at 22 paths.
Historical objects retain the heap cleanup revision and the corrected graphics return and packet-copy schedule.

No original or rebuilt target ran.
Full EXE/DLL integration and complete game replacement remain unfinished.

Evidence: `.local/core/lifecycle-input-pixel-batch-v1/batch-evidence.json`.

The switch, effect, copy, and allocation batch covers 2,805 native bytes across five subsystems.
Four new core and networking bodies account for 1,098 bytes.
Five assembly conversions account for 1,707 bytes.
No storage owner was added or removed.

Core adds the complete switch sample, indexed predicate, and aggregate query providers.
Its original index slot stays live across the descriptor callback.
Native extended addition and ordered comparisons preserve the indexed predicate.
The proof also composes both earlier activation entries with the complete providers, without extra recovery credit.

Graphics converts the complete effect-polygon routine with its live argument slots and import-pointer reads.
Its private four-float color packet preserves the raw alpha bits.
Menus converts row-text append and its file-list wrapper, including buffer growth, child creation, and partial failures.
Networking adds the complete packet copy constructor with its original argument-slot reuse and one-state cleanup.
Physics converts both allocation wrappers with their late retry arguments and one-time size guard.

Five independent reviews pass within their recorded limits.
No default seed hides uninitialized native outputs.
The contact updater and known allocator register boundaries remain pending their required context proofs.
Physical private pointers, unmasked floating-point faults, hidden register observers, and deeper backend behavior remain unproven.

Seven existing production units and one existing header changed.
All 101 CMake property blocks remain byte-identical.
52 private compiler attempts produced 52 successful snapshots.
The evidence retains 50 current objects and two historical networking objects from the corrected argument-slot handling.
All 25 observed PDB versions were hash-recorded before removal at 24 paths.

No original or rebuilt target ran.
Full EXE/DLL integration and complete game replacement remain unfinished.

Evidence: `.local/core/switch-effect-copy-batch-v1/batch-evidence.json`.

The packet, status, and construction batch covers 1,703 native bytes across five subsystems.
Six new core and networking bodies account for 910 bytes.
Five assembly conversions account for 793 bytes.
No storage owner was added or removed.

Core adds packet serialization and the complete auxiliary status predicate.
The packet writer preserves overlapping output and argument slots.
The status predicate preserves the native unordered comparison and BYTE return contract.
Its 64-bit floating-point input follows the original lock, read, and unlock order.

Physics converts the complete heap-mode selector.
Menus converts two clear controls and their range refresh function.
Graphics converts the complete material polygon routine with live argument, count, and import-pointer reads.
Networking adds four complete tree constructors with their genuine pointer inputs and allocation sizes.
One private shared implementation receives no recovered-function credit.

Five independent reviews pass within their recorded limits.
The renderer's trailing alignment byte receives no recovery credit.
Its coefficient helper has 368 executable bytes and receives no new recovery credit.
Networking retains the unchanged greeting caller's eight undefined private bytes as an explicit limit.
The evidence also retains later register observers, unknown callbacks, floating-point contexts, and undefined API failure buffers.

Six existing production units and one existing header changed.
All 101 CMake property blocks remain byte-identical.
52 private compiler attempts produced 52 successful snapshots.
The evidence retains 50 current objects and two historical objects from the corrected networking source.
All 17 observed PDB versions were hash-recorded before removal at 16 paths.

No original or rebuilt target was executed.
Full EXE/DLL integration and complete game replacement remain unfinished.

Evidence: `.local/core/packet-status-construction-batch-v1/batch-evidence.json`.

## Earlier accepted recovery

The value-control and dispatch batch covers 2,299 native bytes across five subsystems.
Six new core bodies account for 692 bytes.
Five assembly conversions account for 1,607 bytes.
No storage owner was added.
One obsolete 24-byte exception scope table was removed.

Core preserves the original activation argument slot through 27 sample callbacks and one activity callback.
The six bodies cover integer clamps, ordered floating-point clamping, activation, and seven-command dispatch.
One private shared implementation and one ordered-comparison primitive receive no recovered-function credit.

Physics converts the complete CRT free routine and retires its old scope table.
Menus converts file-list disposal and its deleting wrapper.
Graphics converts complete multitexture setup.
Networking converts the full worker payload handler with one unwind state and no catches.

Five independent reviews pass within their recorded limits.
Core matches 1,650 returns and 163 selected partial paths per instruction stream and scalar model.
Its proof includes original-slot mutations, signaling-NaN transport, and selected invalid status.
Complete floating-point contexts and physical call frames remain outside that proof.
Physics retains an explicit limit for legacy debugger notification writes.

Seven existing production units and three existing headers changed.
All 101 CMake property blocks remain byte-identical.
104 private compiler attempts produced 102 successful snapshots.
The evidence retains 66 current and 36 historical C++ objects.
All 43 observed PDB versions were hash-recorded before removal at 26 paths.

No original or rebuilt target was executed.
Full EXE/DLL integration and complete game replacement remain unfinished.

Evidence: `.local/core/value-controls-dispatch-batch-v1/batch-evidence.json`.

## Earlier accepted recovery

The parameter and lifetime batch covers 1,947 native bytes across five subsystems.
Six new parameter readers account for 258 bytes.
Eight assembly conversions account for 1,689 bytes.
No new storage owner was added.

The parameter reader now has a genuine `float` return type.
Its C++ body preserves the original argument-slot stores and extended arithmetic.
One native `FISTP` instruction preserves conversion under the current x87 rounding mode.
The old private void-symbol return view was removed.

Physics converts four connected lock lifecycle functions.
Menus converts row-list disposal and its deleting wrapper.
Graphics converts the full multitexture teardown function.
Networking converts the complete worker-channel pump with its two unwind states and no catch handlers.

These changes use nine existing production units and two existing headers.
All 101 CMake property blocks remain byte-identical.
88 private compiler attempts produced 86 successful snapshots.
The evidence retains 74 current C++ objects, ten historical C++ objects, and two current assembly support objects.
All 33 observed PDB versions were hash-recorded before removal at 28 paths.

Five independent reviews pass within their recorded limits.
The parameter, lock, graphics, menu, and worker proofs preserve their selected public-memory and callback order.
The evidence records partial paths, arithmetic exclusions, cleanup projections, and unresolved register or backend observers.
No original or rebuilt target was executed.
Full EXE/DLL integration and complete game replacement remain unfinished.

Evidence: `.local/core/parameter-lifetime-batch-v1/batch-evidence.json`.

## Earlier accepted recovery

The auxiliary output batch covers 3,185 native bytes across five subsystems.
Thirteen new core functions account for 1,374 bytes.
Two assembly conversions account for 907 bytes.
Five existing C++ functions receive fidelity corrections covering 904 bytes.
Two writable menu names add 44 bytes.

These changes use seven existing production source units and two existing headers.
All 101 CMake property blocks remain byte-identical.
106 private compiler attempts produced 104 successful snapshots.
The evidence retains 86 current snapshots and 18 historical snapshots.
No original or rebuilt target was executed.

The core setters preserve original argument-slot reads and writes, including rounded angle bounds and blend factors.
Exact fractions model native 64-bit arithmetic precision and separate 32-bit stores.
The graphics queue preserves late callback, capability, texture, and list reads.
The menu initializer preserves division order, original argument reads, and writable name storage.
Locale mapping and ring transfers preserve fresh input reads and native overlap behavior.

Each subsystem has an independent static review.
The evidence records native addresses, source hashes, compiler commands, objects, and rejected attempts.
All 35 observed PDB versions were hash-recorded before removal at 33 paths.
No new source unit, header file, runtime extraction, or storage table was added.

These proofs have explicit arithmetic, private-frame, exception, callback, and backend limits.
Finite angle loops can stop making progress and remain unbounded.
Opaque child calls receive no body-recovery credit from their callers.
The source inventory is not a qualified replacement count.
The complete game and executable integration remain unfinished.

Evidence: `.local/core/auxiliary-output-batch-v1/batch-evidence.json`.

## Earlier accepted recovery

The auxiliary lifecycle batch covers 5,286 native bytes across five subsystems.
Seven new functions account for 2,089 bytes.
Four assembly conversions account for 2,975 bytes.
One existing CRC reader receives a 222-byte correction.
Two separate locale cache words add eight bytes.

These changes use existing production source units and headers.
All 101 CMake property blocks remain byte-identical.
94 private C++ compiler attempts produced 92 successful snapshots.
The evidence retains 82 current snapshots and 10 superseded snapshots.
No original or rebuilt target was executed.

The core lifecycle preserves its native field order and three distinct floating-point conditions, including NaN behavior.
The menu initializer preserves the original argument slot used for its final allocation output.
The graphics functions preserve their late argument reads and display-list completion order.
The locale wrappers preserve fresh API import reads and separate cache words.
The receive routine preserves the CRC result's upper bits and the original unbounded scan behavior.

The CRC proof requires unchanged initial table contents.
The native table is writable, while its existing C++ owner is constant.
Table mutation and ownership equivalence remain outside this checkpoint.
One historical physics PDB version lacks its original hash.
Its source, object, command, and diagnostics remain available, without an invented hash.

Network cleanup verifies 17 successful compiler PDB versions.
The failed network compile has no separate PDB-version record.

The source inventory is a count of address-associated bodies, not qualified game replacements.
The 42 existing core method tables remain undefined.
No complete game or component replacement is claimed.
There was no project configuration, library build, archive, link, upload, or commit.

Evidence: `.local/core/auxiliary-lifecycle-batch-v1/batch-evidence.json`.

## Earlier accepted recovery

This checkpoint adds five functions and converts six assembly bodies to readable C++.
The scope covers 1887 native bytes: 1179 new bytes and 708 converted bytes.
One eight-byte locale scratch owner is supplied. The source inventory contains 6333 address-associated bodies.
These counts do not establish complete component replacements.

Core supplies all three garage fast callbacks and the complete 700-byte model refresh function.
The refresh retains protected-value checks, timing branches, key relocation, history resets, and damage operations.
Five instruction streams and a separate field ledger complete 628 modeled returns each.
Each enters two bounded clock-loop prefixes and one low-address prefix. Two private collisions are excluded.
The floating-point proof uses exact symbolic rounded expressions, including zero and subnormal inputs.

The core proof requires normal x87 completion, an empty stack, masked exceptions, and finite input operands.
Specific register differences and four known return continuations have concrete native and compiled helper evidence.
Private payload addresses, saved floating-point contexts, raw hidden observers, and exceptional backend behavior remain unqualified.
All ninety earlier functions preserve their reachable bytes and relocations. One gains thirteen unreachable alignment bytes.

Physics supplies the complete 312-byte locale-info dependency and its exact eight-byte numeric scratch buffer.
Each stream completes 1613 returns and separately records ten escaping API boundaries and one invalid private-free frontier.
The proof retains original argument-home updates, word-copy behavior, allocation paths, and the numeric byte recurrence.
The missing 581-byte caller remains unresolved. Its cold error path consumes uninitialized private pointer words that cannot be replaced with zeros.

Menus converts the complete 288-byte row resize function.
Its genuine void declaration replaces the earlier unsigned-return view. All four known caller continuations have concrete return-register gates.
Each stream completes 1045 returns and separately checks thirteen loop, ninety-six low-address, and thirty-two private-collision prefixes.
Unknown callback, deeper frame, and returned-flag behavior remain unqualified.

Networking converts both worker availability functions, covering 284 native bytes.
Each provider completes 932 returns and forty separate exception-action projections in each stream.
The proof retains cached normal-release imports, fresh unwind imports, and exact guard arming.
These projections do not establish physical exception dispatch or complete backend behavior.

Graphics converts three complete material teardown functions, covering 136 native bytes.
The auxiliary destructor retains its true tail transfer. Both deleting wrappers retain their late original flag-byte read and full pointer return.
The three routines complete 1990 modeled returns and enter 341 bounded prefixes per stream.
Raw private observers, optional free-call residue, and physical fault behavior remain unqualified.

Seventy final private compiler invocations succeeded: sixty-eight C++ objects and two assembler objects.
Four earlier setup attempts failed and remain in the record. No rejected object receives current compiler credit.
Independent reviews cover all five subsystem packets. Eight core helper compilations support the separate register review.

No new production source unit or header was added. Three existing headers changed.

All 101 source-property blocks remain byte identical.
Only the existing vehicle-state x87 command gains a source include path and header dependency tracking.
No project configuration, build, archive, link, target execution, upload, or commit occurred.
The game, complete method-table owners, remaining callbacks, and final EXE/DLL integration remain unfinished.
Evidence: `.local/core/garage-refresh-batch-v1/batch-evidence.json`.

## Earlier accepted recovery

This checkpoint supplies four new core functions, converts four assembly bodies, and corrects one existing C++ function.
The scope contains 1327 native bytes: 236 new bytes, 762 converted bytes, and 329 corrected bytes.
The source inventory contains 6328 address-associated bodies, including 1589 core bodies.
These inventory counts do not establish complete component replacements.

Core supplies all three garage slow callbacks and the auxiliary stop method.
The first callback retains extended x87 arithmetic through integer conversion.
Five instruction streams and a separate scalar description pass 5878 modeled returns and 864 entered low-address prefixes each.
The floating-point region uses a separate opcode-backed symbolic proof. Its counts do not describe floating-point instruction execution.

Concrete native and compiled helper paths close the register dependency for canonical initialized model tables.
The adopted normal boundary requires an empty x87 stack and masked exceptions.
Pending unmasked exceptions, saved processor contexts, and arbitrary table mutation remain unqualified.

Physics corrects the complete 329-byte string-type backend.
Each stream completes 2228 returns, including twelve caught exceptions, and separately checks twenty-nine escaping API exception boundaries.
The native filter, handler, allocation helpers, and original public argument homes remain part of the evidence.
Only concrete stack-probe accesses receive the stated normal stack-commit qualification. Wider fault and physical exception-dispatch identity remain unqualified.

Menus converts the complete 209-byte row-list clear function.
Each stream completes 384 returns and checks bounded loop, low-address, and private-collision prefixes separately.
The corrected record states that low-address prefixes include the entered mathematical access.
The negative registry-count path retains an explicit inherited-register frontier.

Networking converts both tick coordinators, covering 292 native bytes.
The proof retains original argument captures, live pending counts, full packet calls, and the fresh send interface.
Each stream completes 528 first-tick cases and 464 second-tick cases. Bounded pending-count and polling loops receive prefix credit separately.

Graphics converts the complete 261-byte material destructor. Each stream completes 511 returns and sixteen entered call-bound prefixes.
Both subsystems retain their stated backend, private-storage, and register limits.

All eighty-two new private compiler invocations succeeded.
Seventy-six current snapshots and six rejected snapshots remain. Reused objects and copied runtime members receive no new compiler credit.
Independent reviews cover all five subsystem packets. The separate register review includes six current-policy helper compilations.

One new core source unit and one existing header change support the callback group.
All earlier one hundred source-property blocks remain unchanged. One generated-object metadata block brings the total to 101.

No original or recovered target ran. No project configuration, build, archive, link, upload, or commit occurred.
The full game, complete initialization owners, method tables, and remaining providers remain unfinished.
Evidence: `.local/core/garage-state-batch-v1/batch-evidence.json`.

## Earlier accepted recovery

This checkpoint supplies two new core functions, converts three existing assembly bodies, and corrects one existing C++ function.
The scope contains 1524 native bytes: 181 new bytes, 1226 converted bytes, and 117 corrected bytes.
The source inventory now contains 6324 address-associated bodies, including 1585 core bodies.
No complete game component receives replacement credit.

Core supplies the complete 166-byte auxiliary-control method and fifteen-byte clear provider.
The method captures the enabled byte once and reloads the model pointer and index after the first setter.
It reuses both genuine banks and returns the second setter's full pointer word. The clear provider matches every native byte in both configurations.
Five composed instruction streams and a separate scalar description complete 280 cases and enter forty low-address prefixes each.

All earlier startup functions and storage owners retain their maps. The separate garage callback group remains unfinished.

The complete method ends at `00521F85`, including its return operand.
This corrects an earlier 164-byte planning window that stopped two bytes early. That window received no recovery credit.
The receiver view supplies no complete class or method table. Forty-two earlier method tables remain genuine unresolved dependencies.

Physics corrects the complete 117-byte classifier.
The wide branch reads one byte for the lead flag and exposes the original input home at offset two as the output location.
A second output word can change the following mask. The function reads that full mask again after the call.
Each stream completes 2520 ordinary cases and 376 synthetic interference cases, with eight constructed control overlaps excluded.

The four-byte private input buffer starts with zeros. All bytes consumed by the normal one-byte or two-byte interface receive their native values before the call.
The original hidden scratch value and unused private bytes remain unqualified. No classifier or backend reachability claim follows from synthetic interference.

Menus converts the complete 242-byte row hit test.
The proof retains the original Y-then-X capture, live field reads, full query packet, wrapped row arithmetic, and signed division.
Each stream completes 876 cases and enters 116 division-fault prefixes and forty-two low-address prefixes.
Division faults receive no return or unwind credit. Known callers replace the meaningful flags before branching.

Networking converts the complete 404-byte sender.
It retains the void result, full public argument packets, forward copies, captured mode, and late interval reload.
Each stream completes 1050 cases and enters two bounded copy or scan prefixes.
The scan-exhaustion edge remains present. An invariant covers that edge after `FFFFFFFF` nonzero bytes, without a claimed completed fixture.

Graphics converts the complete 580-byte material-cache insertion.
The code preserves both key-word reads before their stores, cursor publication through the original argument home, and the later parent reload.
Each of five actual instruction graphs completes 4321 static fixtures. All decoded operations are reached.
The proof uses genuine helper-call congruence. It supplies no independent full-tree scalar oracle or raw-key rank reachability proof.

The graphics fixture observer excludes 64 KB near the stack, beyond the measured native and current frames.
That additional excluded interval has no model equivalence proof. Physical frames, hidden backend observers, and wider address aliases remain unqualified.
All other packets also retain their stated interface, register, fault, and private-storage limits.

All ninety-two new private compiler invocations succeeded.
Eighty-eight current snapshots and four rejected graphics snapshots remain. Two earlier classifier objects are reused as historical evidence without new compiler credit.
Four independent reviews retain the source, object, native, and compiler-policy evidence.
No new source unit, storage owner, or header was added. One existing core header changed, while all one hundred source-property blocks remain unchanged.

No original or recovered target ran. No project configuration, build, archive, link, upload, or commit occurred.
Evidence: `.local/core/vehicle-auxiliary-batch-v1/batch-evidence.json`.

## Earlier accepted recovery

This checkpoint converts six existing assembly bodies to readable C++, covering 1226 native bytes.
It also corrects the complete 111-byte physics wrapper. The combined scope contains 1337 native bytes.

No function, storage owner, source unit, or header was added. The project settings remain unchanged.
The source inventory remains 6322 address-associated bodies. No component qualifies as a complete replacement.

Physics converts the 203-byte locale helper and repairs its 111-byte wrapper.
The helper retains full signed inputs, packed output words, original argument bytes, and ordered mapping calls.
The wrapper retains the late input read, result publication before cleanup, final argument reload, and captured import target.
Each helper stream completes 5760 ordinary cases and 672 synthetic interference cases.
Each wrapper stream completes 1080 ordinary cases and 225 synthetic interference cases. These records do not establish backend reachability or concurrency.

The separate classifier at `10019E2B` remains unfinished on its wide branch.
Its current word read differs from the native byte read. Its output word also occupies a different location.
The native direct path covers EOF and byte values. Its existing word read matches that path.
The new helper and wrapper proofs use standalone ordinary interfaces, without complete classifier or nested-frame equivalence.

Menus converts the complete 205-byte encoded selection pair.
The proof retains the original argument capture, late count and buffer reads, child gates, full return word, and defined final flags.
Each entry completes 1273 cases and enters 314 low-address prefixes per instruction stream.
The wrapper uses a captured argument value. Private packet identity and arbitrary replacement callbacks remain unqualified.

Networking converts the 639-byte handshake stage and 27-byte port token.
The stage exposes its actual argument home to the socket option call and retains ordered address copies and cleanup.
The token retains the original upper sixteen bits before the full-word addition. The port getter receives no full-word recovery credit.
Each stage stream completes 639 cases and enters two copy prefixes. Each token stream completes 2664 cases.

Graphics converts the complete 152-byte material-pass coordinator.
It retains fifteen ordered state writes, the late argument byte, the late object gate, and the full effect result.
Each stream completes 11164 cases and enters 13028 child-exception projections.
Those projections receive no return or unwind credit. Known caller definitions and ordinary API boundaries retain explicit register limits.

Core analysis traces the garage controller initializer and its `Stop` callback.
Two C++ candidates preserve copied values but change outgoing registers. Both candidates remain withdrawn, with the source and header restored.
Extended x87 compiler probes also leave native wait and register details unresolved. No core function receives new recovery credit.

All eighty-two private compiler invocations succeeded.
Sixty-eight current recovery snapshots and six historical snapshots cover the four subsystems.
Core analysis adds four rejected candidates, two native witnesses, and two compiler probes. Those eight objects add no recovery credit.
Four independent reviews retain the current source, object, native, and compiler-policy evidence.

The project settings and all one hundred source-property blocks remain unchanged.
No original or recovered target ran. No project configuration, build, link, upload, or commit occurred.
Evidence: `.local/core/garage-dependencies-batch-v1/batch-evidence.json`.

## Earlier accepted recovery

### Vehicle-state publications, packed character comparison, observer removal, handshake polling, and material allocation

Eighty-four new startup functions cover 1512 native bytes. Six existing assembly conversions cover another 1071 bytes.
The batch covers 2583 native bytes and adds eighty-four storage owners containing 1128 bytes.
The accepted inventory now contains 6322 address-associated source bodies. This inventory does not count qualified executable or DLL replacements.

Core supplies forty-two startup tails and forty-two complete publication bodies at `0071B078..0071B11C`.
Each body writes the name, identifier, and method-table pointer in native order. All 1512 instruction bytes match both compiled configurations after named address binding.
Forty-two descriptor word views contain 504 bytes. Forty-two writable name arrays contain 624 bytes.

The owners retain exact initial bytes and permissions, with distinct intervals. The twelve-byte views do not claim complete class layouts or larger borrowed storage.

The actual unit has exactly forty-two undefined method-table symbols. Those tables remain genuine dependencies, with no definition, stub, zero-filled substitute, or provider credit.
The recorded native prefix now contains seventy-one nonzero targets. The full 3564-slot initializer owner and game-component link remain unfinished.
The project adds one code unit, one header, and one source-list line. All one hundred earlier source-property blocks remain unchanged.

Physics converts the complete 208-byte locale-aware profile comparator at `100180E0` in `RTS.dll`.
Both character words retain their packed helper results. Initial upper bytes are zero, while later results preserve only the proven upper sixteen-bit invariant.
The proof retains the full signed result, reader increments and decrements, lock paths, byte-read order, and result capture before cleanup.
Each instruction stream completes 4,732 cases and enters two 180-event long-string prefixes. All decoded nodes are reached, with lock prefixes paired into atomic operations.

Thirty-one native caller sites and forty current continuations retain full-word result gates.
The genuine lowercasing, lock, and unlock bodies retain 203, 97, and 21 native bytes. Three existing writable owners remain unchanged.
Separate folding and ordering algebra rows add no execution-fixture credit. Synthetic locale responses do not prove backend reachability.

Broad unchanged supports use their recorded warning policy. Selected provider and baseline objects pass unsuppressed stricter warning checks.

Menus converts both complete observer-removal methods at `006066F0` and `00606770`, covering 238 native bytes.
The source unit now contains four C++ methods. Both earlier observer-add functions retain their complete code and relocation maps.
Each removal completes 619 cases and enters 105 bounded 96-event copy prefixes per stream.
The proof retains captured counts, live buffers, wrapped addresses, forward copies, the full return word, and defined final flags.

The native zero-count test leaves the auxiliary carry flag undefined. Loop prefixes receive no completion or termination credit.
Four call contexts in the complete native 1489-byte caller remain recorded, without an invented current caller implementation.

Networking converts the complete 286-byte handshake poller at `005C6F30`.
It retains signed list gates, two clock epochs, cached sockets, callback effects, and fresh index/count reads before wrapped increment and publication.
The ioctl output word and receive packet occupy separate logical storage. The CRC input uses the receive packet start.
The initial provider confused those roles. Two rejected objects and their source remain preserved after the correction.

Each of five instruction streams completes 1,972 cases, with every selected instruction reached.
The complete 91-byte and 1917-byte callers, signed gate, and fresh import tails retain their recorded instructions and bindings.
All three caller sites test the returned low byte. Private pointer roles, bounded receive writes, normal runtime checks, and volatile-output limits remain explicit.

Graphics converts the complete 120-byte and 219-byte material-list allocation functions at `100296E0` and `10029760` in `rend_ogl.dll`.
The allocator output starts with the receiver word, matching the original saved stack cell.
Record writes, capability capture, late auxiliary counts, existing method-table pointers, and full zero-or-one results retain their native order.
The source uses the genuine OpenGL return types, including the final void API call.
The two proofs complete 3,304 and 3,316 cases per graph. They enter 224 and 212 low-address prefixes, with no physical-fault or return credit.

Eleven caller walks and fifteen indirect OpenGL targets retain concrete register definitions and ordinary stack-parameter boundaries.
Calls do not erase live registers. Native output-cell reloads and current volatile register values retain their stated observation limits.
Three sibling functions, sixteen complete caller functions, and three existing read-only tables retain their recorded bindings.

Seventy-four private compiler invocations passed, producing seventy-two current objects and two rejected historical objects.
Five independent reviews passed. Thirty-four owned PDB files were removed after hash recording.
One superseded poller PDB version was overwritten before its hash was captured. That version remains explicitly unretained, without an invented hash.
Full debug-metadata reproduction remains unqualified.

All original assets and private evidence remain local. No original or recovered code ran.
No configuration, project build, link, upload, or commit occurred. The source inventory remains separate from executable or DLL qualification.
The method tables, remaining callbacks, state behaviors, raw image layout, physical contexts, broader observers, and future compiler output remain unfinished or unqualified.

Evidence: `.local/core/vehicle-state-publication-batch-v1/batch-evidence.json`.

### Second startup arithmetic, observer registration, profile removal, socket negotiation, and material lookup

Twenty-eight new startup bodies cover 392 native bytes. Six existing assembly conversions cover another 1000 bytes.
The batch covers 1392 native bytes and adds twenty-seven data owners containing 108 bytes.
The accepted inventory now contains 6238 address-associated source bodies. This inventory does not count qualified executable or DLL replacements.

Core supplies the complete fourteen-callback arithmetic group at `0071B040..0071B074`.
All 392 new instruction bytes match Debug and Release after named address binding.
Thirty earlier functions retain 408 native bytes and complete relocation maps. Thirty-nine earlier data owners remain unchanged.
Eleven new read-only floats and sixteen new writable floats retain their initial bits and permissions.

Both direct header consumers compile against the new declarations. The source adds no helper or automatic CRT registration.

The recorded initial table prefix now contains twenty-nine nonzero targets.
The following vehicle-state family contains forty-two publication entries in a planning census. These entries receive no recovery credit.
Their function tables, providers, and the complete 3564-slot initializer table remain unfinished.
A raw word matching `00402E00` crosses double data at `0074C7E5`. The audit retains it as a raw candidate.

Menus converts both complete observer-add methods at `00606530` and `00606610`, covering 420 native bytes.
Each method completes 2,844 cases and enters three 96-event copy prefixes per stream.
The proof retains signed capacity growth, copy and free order, late observer-home capture, the full return word, and six comparison flags.
Two removal siblings remain unchanged. Eight call contexts in the complete native 3878-byte caller retain concrete register definitions and comparisons.
The original import thunks and current RTS bridges retain an explicit ordinary API boundary.

Private output words have a logical zero seed, without an invented physical address or private escape contract.

Physics converts the complete profile-unregistration function at `10010A20` in `RTS.dll`.
The function covers 303 bytes, followed by one padding byte. Each stream completes 2,240 cases and enters two 180-event cyclic prefixes.
All selected instructions are reached. The source retains live tree reads, both guard tests, link clears, and ordered node and payload frees.

The genuine interface qualifies the low result byte. Three void parent routes retain explicit register and flag limits.
One header comment changes after compilation. Its exact old witness and unchanged declaration tokens remain recorded, without a new compilation claim.

A separate native trace resolves the locale comparator's initial character words.
Their initial upper bytes are zero. Later helper results retain genuine packed character values, so only the upper sixteen bits remain provably zero.
This trace supports the next full-word C++ recovery. It adds no current conversion credit.

Networking converts the complete socket-header write and read pair at `005C54E0` and `005C5510`, covering 184 native bytes.
Each provider completes 4,261 cases per stream, without prefixes. Every selected instruction is reached, including all final read-comparison flags.
The proof retains sequential overlapping copies, genuine DWORD reads, conditional byte and word gates, and late parameter-home reads.
The complete twenty-word dispatch table remains exact. Concrete consumers and the real version-string return definition retain their recorded boundaries.

Two initial provider objects narrowed native DWORD reads. Those objects remain rejected historical witnesses.

Graphics converts the complete material-cache lookup at `1002E460`, covering 93 native bytes.
The proof retains original key and output homes, child reads after comparison callbacks, and the full returned pointer.
The comparison helper and both complete native callers retain their recorded instructions and bindings.
The evaluated graphs complete 3,720 cases and enter 482 finite 160-event prefixes each.
Finite prefixes receive no termination or completion credit. Concrete caller register definitions and ordinary external API limits remain explicit.

Sixty private compiler invocations passed, producing fifty-eight current objects and two rejected historical objects.
Twenty-seven owned PDB versions were removed after hash recording, across twenty-six paths.

Five independent reviews passed. CMake remains unchanged, and no source unit or header was added.
One existing startup header adds declarations, and one physics header changes a comment.
All original assets and private evidence remain local. No original or recovered code ran.
No configuration, project build, link, upload, or commit occurred.

The source inventory remains separate from executable or DLL qualification.
The original table, state providers, physical frame identities, fault contexts, broader observers, and future compiler output remain unqualified.
Evidence: `.local/core/startup-second-math-batch-v1/batch-evidence.json`.

### Startup geometry, matrix capture, row selection, deferred profiles, and address formatting

Fourteen new startup bodies cover 216 native bytes. Four existing assembly conversions cover another 579 bytes.
The batch covers 795 native bytes and adds fifteen data owners containing sixty bytes.
The accepted inventory now contains 6210 address-associated source bodies. This inventory does not count qualified executable or DLL replacements.

Core completes the first fifteen nonzero startup slots at `0071B004..0071B03C`.
The seven new pairs supply reciprocals, angle conversions, a square, linked geometry calculations, and the selected-model reset.
All 216 new code bytes match Debug and Release after named address binding, including `FSQRT` and the intermediate float store and reload.
Sixteen earlier functions retain 192 native bytes and complete relocation maps. Twenty-four earlier data owners remain unchanged.

Seven new read-only words and eight new writable words retain their initial bits and permissions.
The complete 3564-slot initializer table remains absent.

Graphics converts the complete 162-byte perspective-matrix capture function at `10004750` in `rend_ogl.dll`.
Both current configurations contain 358 bytes. The native baseline and three floating-point helper bodies retain exact instructions and named bindings.
The transport comparison covers 1,200 cases per configuration. It checks cached import sampling, matrix views, late output capture, and the full returned pointer.

The floating-point proof uses identical genuine helper instructions.
The ordinary pointer contract excludes incidental volatile-register and flag results, private observers, faults, and runtime failure paths.

Menus converts the complete 69-byte row-selection function at `00605A30`.
The comparison covers 24,330 completed cases per stream, with every selected instruction reached and no prefixes.
It retains signed gates, wrapped range arithmetic, public read and write order, the callback carrier, the full return word, and defined flags.
Four sibling functions and three complete native callers retain their instructions and bindings.
One rejected fixture overlapped the return word. Its diagnosis remains recorded, and no source or compiled object changed.

Physics converts the complete 191-byte deferred-profile insertion function at `10010960` in `RTS.dll`.
Each stream completes 8,444 cases and enters two cyclic prefixes with a 160-event limit.
The proof retains wrapped identifier differences, callback read epochs, the public anchor home, and distinct insertion store orders.
The genuine head getter and complete comparison and registration callers remain exact.

The native interface qualifies the low result byte. Recorded upper-register differences remain outside that contract.
Setup and audit failures remain preserved, without source or object changes.

Networking converts the complete 157-byte address formatter at `005C8410`.
Its comparison completes 762 cases per stream and reaches every selected root instruction.
Genuine IPX, hexadecimal-byte, and digit helpers form the composed graphs. Fixed lengths and nibble bounds exclude their unused failure branches.

The proof retains source reads, late output-home capture, private string contents, formatter arguments, and normal stack checks.
The sole complete caller and formatted-output front end remain exact. Ordinary void-return and hidden volatile-output limits remain explicit.
Both native format strings remain writable, as do their current data owners.
The proof assumes their recorded format bytes remain unchanged and excludes output buffers that overlap the format storage.

Seventy-six private compiler invocations passed, with sixty-four current objects and twelve rejected historical objects.
The two historical startup objects reversed multiplication operands. Their original commands, source, objects, and listings remain recorded.

Ten initial graphics objects omitted required frame-pointer settings. The corrected snapshots and affected comparisons use the actual source properties.
Five independent reviews passed. CMake remains unchanged, and no source unit or header was added.
One existing startup header adds declarations, and both direct consumers compile against it.

All original assets and private evidence remain local. No original or recovered code ran.
No configuration, project build, link, upload, or commit occurred.

The source inventory remains separate from executable or DLL qualification.
Future linked addresses, raw image layout, saved x87 pointers, broader callbacks, fault contexts, and future compiler output remain unqualified.
Evidence: `.local/core/startup-geometry-batch-v1/batch-evidence.json`.

### Startup ratios, convex bounds, row ranges, profile names, and address decoding

Sixteen new native bodies cover 192 bytes. Ten existing assembly conversions cover another 450 bytes.
The batch covers 642 native bytes and adds fifteen data owners containing sixty bytes.
The accepted inventory now contains 6196 address-associated source bodies. This inventory does not count qualified executable or DLL replacements.

Core supplies eight startup tails and their eight ratio initializers. Their original CRT slots occupy `0071B004..0071B020`.
Two existing track-reset initializers and their tails also use C++, covering 48 native bytes.
All 240 selected code bytes match both actual configurations and the native witnesses after named address binding.
The comparison retains the actual x87 operations. No precomputed division result or numerical simulator replaces those instructions.

Seven new read-only words retain their exact initial bytes. Eight new writable words start at zero.
Five existing read-only inputs remain exact, and nine existing storage owners remain unchanged.
Current writable zeros use uninitialized COFF storage. The original words are file-backed, so raw image layout receives no identity claim.
The existing descriptor initializer retains all 176 native bytes.

Four initial core objects added integer copies, double temporaries, and local constant substitutions.
They remain rejected historical witnesses. Separate data definitions and deliberate local compiler controls produce the required current instructions.
The new header has two compiled direct consumers. No automatic CRT registration or partial initializer table was added.

Graphics converts the complete 40-byte convex-bounds method and 20-byte Main factory wrapper.
The bounds method retains four ordered float loads and four complete double stores.
Its balanced frame preserves the original public homes, index capture, registers, and defined flags.
The proof uses the same x87 primitives across all float encodings and stated control-word modes.

The graphics floating-point boundary requires masked exceptions, no pending unmasked exception, and one free x87 slot.
Saved physical floating-point pointers, fault contexts, and private-storage aliases remain outside the claim.
The wrapper completes 1152 cases per stream. Its conservative fixture window does not represent an exact private-frame extent.
Ten earlier producer and helper maps retain their code and relocations under the new source policy.

Menus converts the 23-byte row-position setter and 42-byte row-range query.
The setter captures the table before row publication, then reads its method cell afterward. Requested register input and the complete callback result remain strict.
The query retains wrapping subtraction, signed clamping, late output capture, two DWORD stores, and the complete returned pointer.

Each method completes 185 cases per stream, with every selected instruction entered and defined flags preserved.
Two initial objects used a flag-changing clamp lowering. They remain historical and receive no current fidelity credit.

Physics converts the complete 163-byte profile-name validator.
It preserves the first-byte capture, native string-scan count, original argument-home length store, signed classifier inputs, and later live length reads.
Its genuine return contract uses AL. The 2879 completed cases with different upper return-register values remain explicitly recorded.

Each validator stream completes 6534 cases and enters 186 prefixes. Native and Release instructions are fully entered.
Debug enters 139 of 141 instructions. Two cold return instructions have a separate symbolic scan-invariant proof and no entered-case credit.
No scan of two gigabytes or more receives completion credit. Classifier backends, physical faults, and broader hidden observers remain unqualified.

Networking converts the complete 114-byte socket-address decoder.
It retains its null and family gates, genuine byte-order imports, late output-home capture, and ordered WORD and DWORD stores.
Each stream completes 5239 cases, with every reachable selected and thunk instruction entered.
The complete 1917-byte caller and 157-byte formatter retain native code and relocation identities.
Concrete caller definitions bound the void return residues. No call alone receives register-overwrite credit.

The byte-order API contract uses the meaningful unsigned-short argument and AX result with four-byte stack cleanup.
Original padding, backend internals, and altered thunk topology retain their stated limits.
All public memory comparisons retain their mapped-storage and private-control disjointness conditions.

The project adds one core code unit and one source-property line affecting two core units and the graphics convex-region unit.
Other subsystem source-policy projections remain unchanged. Their project-hash updates required metadata refreshes, without recompilation.
The compiled and current root project witnesses also have identical root source-policy projections.
One new production header was added. Existing production headers remain unchanged.

Five primary packets and five independent reviews bind this batch.
All 72 private compiler attempts passed, producing 64 current C++ objects and eight historical objects.
No probes, MASM compilations, or new runtime extractions occurred. Thirty-one owned compiler database paths were removed with hash records.
One overwritten initial graphics database version lacks its own retained hash. Complete historical debug metadata remains unqualified.

The full 3564-slot C++ initializer owner and the remaining callbacks remain unfinished.
Current compiled source coverage does not produce complete game executable or DLL replacements.
No project build, configuration, link, original or recovered code execution, upload, or commit occurred.


### Descriptor handles, region factories, row scrolling, hash insertion, and socket construction

Twelve existing assembly functions now use readable C++, covering 1156 native bytes.
No native body, implementation helper, or data owner was added. The accepted source inventory remains 6180 address-associated bodies.
That inventory does not count qualified executable or DLL replacements.

Core converts four complete descriptor handle and lock providers, covering 322 native bytes.
Lookup and clear retain the unsigned bound, signed block index, wrapped addresses, and complete pointer or integer result.
Clear rereads the block after `SetStdHandle`. Lock initializes the captured record, then rereads the block before critical-section entry.
Error-pointer calls retain their ordered read and write effects.

Each stream completes 1728 lookup cases, 1728 clear cases, 2016 lock cases, and 672 unlock cases.
Every selected instruction is entered. The exact selected private and control union extends 64 bytes below entry through the complete return word.

Descriptor 2048 aliases the block slot with the count owner. That native alias remains in the matrix.
Six unchanged consumers retain all 878 native bytes. Void lock results, helper internal frames, and hidden register observers retain their limits.

Graphics converts the complete 106-byte convex-region factory and three integer state methods covering 55 bytes.
The factory retains the genuine five-word allocator packet, overwritten size home, constructor, late output-home read, and complete zero-or-one result.
The setters retain ordered public reads and stores, complete register results, and defined flags.
The original float bounds and deletion providers remain native.

The factory has 179 completed cases and 45 entered output prefixes per stream.
The setters have 2048, 2048, and 1536 completed cases per stream. Every selected instruction is entered.
Another 512 constructed inputs overlap private storage and receive no completion or prefix credit.
Ordered prefixes establish no completed fault or return behavior. Genuine allocator boundaries retain their private-frame and backend limits.

The graphics numerical proof compares five decoded streams. It has no separate scalar oracle.
Manual source review and exact setter instruction checks provide separate evidence.

Menus converts the complete 66-byte row-list scrolling provider.
It captures the original first row, preserves wrapping sums and signed bounds, and rereads the row after its store.
The returned upper bytes and low result byte retain their distinct sources. Defined return flags remain strict.

Each stream completes 6916 cases with all instructions entered. Two invalid private or control layouts remain excluded and recorded.
Five existing siblings retain their complete native code and relocation maps.

Physics converts both complete archive hash insertion providers, covering 165 native bytes.
Allocator outputs use the original argument homes. Captured keys survive allocation, and the other home is read after the bucket head.
The bucket publication precedes all three node DWORD stores. The complete result remains zero or one.

Each hash provider completes 4608 cases per stream, with all instructions entered and no prefix credit.
Two 21-byte publishers and the 741-byte transfer caller retain complete native bytes and relocations.
The allocator remains a genuine ordinary dependency. This conversion establishes no new allocator backend, pool owner, or component linkage.

Networking converts the complete 442-byte socket construction factory.
A signed negative address count fails. Zero continues to genuine pool acquisition.
The provider retains ordered configuration bits, 37 forward DWORD copies, the real setter, and twelve zero DWORD stores.
Its output publication retains its original position among those stores.

Each stream completes 1036 cases and enters three large-event prefixes. Every reachable selected instruction is entered.
The original selector uses a jump table. Its current source uses a branch chain, so only the concrete factory route receives continuation credit.

The actual downstream caller retains its complete result test through the recorded current lowering.
The packet helper remains an ordinary interface boundary. No complete backend, selector, or transport replacement follows from this evidence.

Five primary packets and five independent reviews bind this batch.
All 68 private compiler attempts passed and produced 68 final C++ objects. No historical, probe, or assembly objects receive compiler credit.
Owned compiler databases were removed with hash records. Earlier model failures and coverage refinements remain retained without production-source corrections.

CMake and production headers remain unchanged. Some snapshots omit Debug metadata.
No complete SDK reproduction or future configured component emission is claimed.
No project build, link, original or recovered code execution, upload, or commit occurred.
Complete startup ownership, unresolved dependencies, and final executable and DLL replacements remain unfinished.

A planning search covers address-suffix identifiers in production C++, header, and assembly sources.
It finds mentions for 111 of the 3563 distinct nonzero C++ startup targets. The other 3452 have no matching identifier mention.
Mentions are not recovered bodies or qualified link targets. The complete 3564-slot initializer owner remains missing, and no partial table was created.


### CRT buffers, renderer state, row clipping, persistent pools, and adapter lookup

Ten existing assembly functions now use readable C++, covering 563 native bytes.
No native body, implementation helper, or data owner was added. The accepted source inventory remains 6180 address-associated bodies.
That inventory does not count qualified executable or DLL replacements.

Core converts the complete 49-byte classifier, 41-byte terminal query, and 68-byte stream-buffer allocator.
The classifier preserves byte reads, both mask-home reads, and the table gates. Its complete result remains zero or one.
The terminal query preserves its unsigned bound, signed block index, wrapped addresses, and zero-or-64 result.
The allocator captures the stream home after allocation and retains every public store and read order.

Each native, baseline, and current stream completes 2112 classifier cases, 772 terminal cases, and 704 allocator cases.
All selected instructions are entered. Twelve constructed private-input fixtures receive no completion or prefix credit.
Five existing owners retain 1035 native bytes. The unchanged lead-byte and character-output callers retain seventeen and 280 native bytes.

The allocator has a void return contract. Its incidental return register and genuine allocator internals remain unqualified.

Graphics converts three renderer-state providers covering 65 native bytes.
The draw-settings forwarder and two texture setters retain their original argument capture, receiver, and backend calls.
The setters preserve the duplicated register argument and complete return values.
Their native backend entries establish the recorded incoming-register boundaries. Callback and physical-frame limits remain explicit.
This work touches no bitmap decoder or previous bitmap proof.

Each stream completes 1152 cases per renderer provider. All selected instructions are entered.
Its conservative private-memory exclusion does not establish the full valid public alias domain.

Menus converts the complete 94-byte row-list clipping provider.
The flag byte precedes four ordered DWORD reads and stores. The captured end and later pointer-home reads remain distinct.
The complete return value and final defined comparison flags remain strict.

Each stream completes 218 cases and enters two high-count prefixes and three private-collision event prefixes.
Those prefixes receive no completed return, final-state, or fault credit. The complete 616-byte animation caller remains native-exact.

Physics converts the complete 41-byte name-pool and 41-byte identifier-pool accessors.
Both publish the guard bit before registering the genuine exit callback. Both retain their complete constant-pointer return.
The existing registrar and insertion callers retain their recorded complete native bodies.
Borrowed pool anchors remain unresolved external storage views. This conversion adds no pool owner or link closure.

Each pool provider completes 6400 cases per stream. Another 180 two-call compositions retain the guard and callback order.
The normal Debug stack-check path remains the stated runtime contract.
Current pool providers retain their configured `/Gy-` setting. Private assembly baselines omit it and serve only as native byte witnesses.

Networking converts the complete 164-byte socket adapter lookup.
The IPv4 and IPX paths preserve signed counts, ordered comparisons, original argument-home publication, and late output capture.
The result contract uses the low Boolean byte. The output store remains a complete DWORD.

Each stream completes 2048 cases and enters two large-count prefixes. Every reachable selected instruction is entered.
The complete 1917-byte receive caller remains native-exact. The other current caller retains its earlier complete code and relocation map.

Five primary packets and five independent reviews bind this batch.
All 68 private compiler attempts passed, producing 68 final C++ objects. No failed, historical, probe, or assembly objects receive compiler credit.
Owned compiler databases were removed with hash records. Proof-authoring failures and excluded fixtures remain retained separately from production results.

CMake and all production headers remain unchanged.
Some snapshots omit debug metadata. No complete SDK reproduction or future configured component emission is claimed.
No project build, link, original or recovered code execution, upload, or commit occurred.

Complete startup ownership, unresolved dependencies, and final component linkage remain unfinished.
These static and compilation checks do not qualify complete executable or DLL replacements.


### Descriptor registration, bitmap decoding, column styles, and socket decisions

Four new native bodies and six existing assembly conversions cover 1165 native bytes.
The new bodies cover 90 bytes. The conversions cover 1075 bytes.
Four new data owners add 68 bytes. No implementation helper was added.

The accepted source inventory now contains 6180 address-associated bodies. This inventory does not count qualified replacements.

Core adds the two descriptor registration initializers and their startup tails, covering 90 bytes.
Their two twelve-byte nodes use loader zero-fill storage. Two writable names add 44 bytes.
The existing 45-byte CRT initializer dispatcher now uses C++.
All 135 selected native bytes match both compiled configurations after named relocation binding.
Existing owner, object, lifetime, caller, and shared-head witnesses retain their recorded code and relocation maps.

The termination walker has 529 completed cases and one wrapping prefix per stream.
Its exact private frame remains separate from public tables below the caller stack.
The complete C++ initializer table remains missing, with 3564 slots and 3563 distinct nonzero callbacks.
The shared loading-head target also lacks a consumer link. These gaps prevent a complete startup replacement claim.

Graphics converts the complete 689-byte uncompressed 24-bit bitmap decoder.
Saved checks cover 1879 completed cases and 142 entered prefixes per stream.
The numerical comparison excludes a conservative 64-kilobyte stack window. That window does not represent the actual private frame.
A separate manual argument covers public destinations outside actual private storage, subject to mapped memory and ordinary output-only API contracts.

Review rejected the saved checker's claim of 96 independent incoming register bits.
Its 32-bit color proof remains valid with zero incoming registers. Independent manual width and liveness checks establish the remaining register independence.

An automatic security check stopped the graphics worker after it produced source, objects, and reports.
Root packaged those saved artifacts with independent manual review. No blocked operation, compiler, or model was retried.
No full configured debug-metadata or linked-component claim follows from these objects.

Menus converts the complete 130-byte column-style packet function.
Guarded byte accesses preserve public destinations and map only the logical private record into its local storage.
Checks cover signed index wrap, late argument reads, both helper pointer differences, and the complete return word.
Each stream completes 3240 cases and enters four prefixes. The private and control envelope spans 216 bytes below entry through the return word.
Invalid writes remain frontiers, without completion or fault credit.

Physics converts the complete 33-byte persistent release helper under its exported Boolean return contract.
The low result byte remains strict. Native upper return-register values receive no identity claim.
Each stream completes 2028 cases. The real track caller retains its complete 255-byte body and full return-register overwrite.

The import audit covers 27 components and 321 sites: 91 configuration, 115 Main, and 115 server sites.
The earlier report's 118 Main sites were a counting error. Its sealed evidence remains unchanged.
Typed callbacks, forwarded returns, and external consumers retain their stated boundaries.

Networking converts the complete 95-byte address decision and 83-byte queue insertion functions.
The queue preserves signed negative counts, wrapped destinations, and the first source read before count publication.
Each stream completes 1080 address cases and 288 queue cases, with two entered large-length prefixes.
Three complete caller bodies retain their native code and relocation maps.

A supplemental review corrects five negative-count compositions in the earlier socket lifetime proof.
The real list helper tests signed count greater than zero. Its negative-domain result follows from the complete fourteen-byte body.
Of the earlier 320 cases, 315 remain unchanged and five use the corrected composition. Ten additional boundary fixtures receive separate credit.

Production code and earlier opaque-helper comparisons required no correction. The old packet remains immutable.

Five primary packets and five independent reviews bind this batch.
There were 73 private compiler attempts: 72 succeeded and one failed before object creation.
The retained outputs contain 70 final C++ objects and two historical C++ objects. Retained support objects receive no new compiler credit.

No probes, assembly compiles, or new runtime extractions were needed. All owned private compiler databases were removed with recorded hashes.
CMake remained unchanged. No project build, link, original or recovered code execution, upload, or commit occurred.
The whole-game objective remains incomplete.


### Descriptor lifetime, bitmap palettes, byte text, and persistent factories

Thirteen existing assembly providers now use readable C++, covering 954 native bytes.
No native function, implementation helper, or data owner was added. The accepted inventory remains 6176 address-associated bodies.
That inventory does not count qualified component replacements.

Core converts six descriptor factory, archive, and delete methods covering 340 native bytes.
Factories read their allocation outputs only after nonzero status, then increment the constructed object's DWORD reference count with unsigned wrap.
Weekend failure publishes null before release. Session failure releases before service acquisition and null publication.
Both delete methods capture the original flag byte before replacing the table and preserve the full returned object pointer.
The existing source unit now contains no assembly.

Native instructions, current instructions, and a separate scalar schedule match 2206 completed cases per configuration.
Every selected instruction is entered. Logical allocator-output observations, public aliases, full EAX results, nonvolatile registers, and argument cleanup remain strict.
The allocator contract writes its output before a successful-path read. Observers of its previous uninitialized private value remain unqualified.
Private restore pops and physical output-cell addresses receive no identity claim.

The two descriptor tables retain their exact three native words and relocation targets.
Earlier factory and release snapshots, plus the unchanged archive dispatcher, match complete 94-byte, 33-byte, and 741-byte native bodies.
These existing consumer witnesses receive no new recovery credit.
Two historical dispatcher objects omit the configured `/Gy-` setting. They receive no configured-policy or current-production emission claim.
The earlier consumer sources remain bound separately from current production.

The source audit found missing descriptor factory registrations and their startup tails.
Static evidence places their initializer pointers at `0071E46C` and `0071E470`.
Their twelve-byte nodes occupy PE loader zero-fill storage at `00EE1070` and `00EE1044`.
The new registration packet supplies those bodies, nodes, names, and initializer slot evidence. The complete initializer table remains missing.
The current six-function conversion does not qualify a complete descriptor-loading replacement.

Graphics converts the complete 154-byte color reader and 66-byte palette reader.
Color captures count and output before its alpha write, then captures the file home later.
Palette retains its count gate, output and width capture, and fresh file-home read on each iteration.
The color declaration now returns the complete zero-or-one DWORD required by genuine callers.
All four functions in the existing bitmap-header unit now use C++.

Graphics checks cover 2268 completed cases per configuration, including 1512 ordinary cases and 756 synthetic cases.
Four color prefixes and twelve palette prefixes remain entered prefixes.
The earlier 671-byte provider pair retains its complete code and relocation maps.
Both caller units retain their instruction bytes, with only the documented color return-target binding change.
Concrete continuation checks retain partial DX values through the seven-way switch and final WORD store, without transitive failure-return claims.

Menus converts the complete 88-byte and 96-byte byte-text adapters in their existing source unit.
Both retain the WORD-only initial zero, captured input, and genuine byte-widening loop.
Later row, column, and style homes retain their distinct read order. The logical private output buffer remains 4096 bytes.
Checks compose the genuine converter and cell wrappers across 776 completed cases and two entered unterminated-input prefixes per stream.
Full results and argument cleanup remain intact.

The menu caller audit records 65 raw call sites. Forty-nine lie in eighteen complete catalog spans.
Sixteen sites remain bounded contexts in catalog gaps, without invented function ownership or complete caller proofs.
Private buffer addresses, invalid overflow, opaque updater behavior, and complete transitive register contracts remain unqualified.

Physics converts the complete 94-byte persistent factory dispatcher.
It obtains the loading head before reading the original public name home, and skips that name read when the head is empty.
Ordered BYTE comparisons retain paired reads, zero termination, wrapped addresses, and linked-list traversal.
The selected zero-argument factory retains its complete pointer result.
The release helper now uses C++ under its Boolean contract. The new audit corrects the earlier count to 115 Main sites.

Physics checks cover 5600 completed cases and one entered cyclic prefix in each of five instruction streams.
The genuine loading-head helper and 741-byte archive caller remain exact native-byte witnesses.
Current providers use the configured `/Gy-` policy. Earlier provider objects and their commands remain historical, with explicit graph remapping.
Factory incoming volatile registers and flags remain an ordinary calling-convention boundary, without hidden-observer identity claims.

Networking converts the complete 69-byte socket acquisition and 47-byte release methods.
Acquisition scans all 42 activity bytes and publishes the selected data pointer in native order.
Release captures its object and data, clears the activity byte, then retains the original active, list, and close gates.
A local optimization setting prevents a compiler tail call from writing the public argument home.
Checks cover 129 acquisition cases and 320 release cases in each of five instruction streams.

All native network instructions and reachable current instructions are entered. One unreachable Debug jump has an explicit predecessor proof.
The factory and genuine active/list helpers retain native instruction identity.
Two earlier Internet-client witnesses used an extra frame-pointer setting. Their corrected compiler snapshots now follow the existing source policy.

Known visitor paths define full EAX before use. Unobserved failure registers and dynamic callback observers remain unqualified.

The batch records 84 private compiler invocations: 82 passed and two corrected authoring attempts failed before object emission.
There are 72 final objects and ten historical objects from these invocations. Two older graphics support objects remain outside those counts.
All five subsystem packets have independent static reviews. Exact inputs, bytes, models, objects, and limits remain local.
No project build, link, original or recovered execution, upload, or commit occurred.

Synthetic interface changes establish no actual backend, callback, asynchronous, or concurrency reachability.
The whole game remains incomplete. Private frame identity, physical faults, runtime failure paths, and complete component replacements remain unqualified.
Evidence: `.local/core/background-descriptor-batch-v1/batch-evidence.json`.

### Archive updates, bitmap headers, selection, heap allocation, and socket lists

Ten existing assembly providers now use readable C++. Three existing C++ providers also gain corrected native behavior.
These changes cover 2092 native bytes, including 224 bytes in the corrected C++ providers.
The accepted inventory remains 6176 address-associated bodies. It does not count qualified complete replacements.
No native function, source helper, or data owner was added.

Core converts the 491-byte archive updater, its 29-byte phase wrapper, and two one-byte tree exit callbacks.
The updater captures its write flag before initialization, then reads the filename after the two genuine tree initializers.
A packed archive preserves its adjacent object word. Six ordered header stores precede 4096 DWORD zero stores.
Open and transfer continuation require the complete DWORD value one. The read loop reuses and clears the same adjacent word.

Done, close, late track reads, submission context reads, and tree cleanup retain their native order.

Native instructions, current instructions, and a separate scalar schedule match 1319 completed cases and fifteen entered prefixes per configuration.
A separate decoded loop traversal checks all eleven loop instructions and all 4096 ordered stores.
The root comparison uses that proven range summary, without a fault claim inside the loop.
The empty callbacks preserve registers, flags, and zero-argument cleanup. Distinct object symbols establish no final image address claim.
Both existing source units now contain no assembly.

One scheduler dependency also gains a forced DWORD read before its volatile running-byte read.
Only its two compiler objects were refreshed. Other function maps remain unchanged.
This limited repair receives no whole-function or native-byte credit.

Concrete caller checks preserve defined boolean result lanes. Calls alone receive no register-overwrite credit.
The stack probe, cookie helper, ordinary API arguments, and private frame behavior retain their stated limits.

Graphics converts complete bitmap header providers of 109 and 562 native bytes.
The first captures output before file. The second captures file before output and retains signed WORD scratch behavior.
Ten zero stores, captured format checks, later size checks, and fresh import reads retain their native order.
Both declarations now return the complete zero-or-one DWORD. The genuine bitmap caller observes the complete result.

Checks cover 5566 completed cases per configuration, including 1020 ordinary cases and 4546 synthetic cases.
Five header prefixes and seventeen information prefixes remain entered prefixes.

Menus converts the 190-byte column selection setter and corrects the existing nineteen-byte tree minimum helper.
The setter preserves complete DWORD residues on unchanged paths and the complete notifier result on changed paths.
Its genuine hook receives the original receiver and complete EAX value. The setter retains twelve-byte argument cleanup.

The minimum helper performs one volatile left-link read per step, preserving terminal registers and defined flags.
Checks cover 4649 completed cases and two entered cyclic prefixes per instruction stream.
Four retained helper objects support these checks and receive no new compiler-invocation credit.

Physics converts the complete 252-byte heap allocation dispatcher with genuine compiler exception cleanup.
Its two cleanup regions activate after locking and disarm before unlocking. Exceptions propagate through their original cleanup order.
Mode two captures the aligned fallback. Other modes retain later argument-home reads.

An abnormal-only volatile read preserves the original cleanup handler's public argument observation.
Checks cover 12672 completed cases in each of five instruction streams, including normal and exception routes.

The obsolete two-entry, 24-byte allocation scope owner and its declaration were removed after reference checks.
Compiler scope tables and cleanup fragments replace their internal role, with no new native function or owner credit.
Private result initialization satisfies compiler assignment checks. Every normal allocation path still assigns the genuine allocator result.
The original assignment warning and four earlier successful objects remain in the private history.
Physical exception delivery, private frame identity, and complete allocator replacement remain unqualified.

Networking converts the 178-byte socket begin provider and 55-byte progress provider.
It also corrects the existing 131-byte open-list and 74-byte close-list providers.
Begin retains captured detail pointers, ordered state writes, and its late report gates. Progress returns the complete zero-or-one DWORD.
The factory retains its binary predicate view and original slot. No adapter or layout change was added.

Both list providers preserve fresh import reads, wrapped unsigned addresses, and count reads after callbacks.

Open captures its original public argument home once. Close retains its positive-count argument read and returns the final captured count before clearing it.
The close-list declaration now exposes that complete return value. Its genuine release caller retains the forwarded result.
Earlier compiler snapshots remain bound to exact historical header witnesses where the changed declaration was unused.
Those records make no retroactive current-header compilation claim.

The revised begin model excludes 744 historical synthetic fixtures that overlapped live private frames outside its declared storage contract.
Those fixtures receive no completion credit. Valid begin checks cover 3720 completed cases per stream, while progress covers 2016.
Begin and open compose across 2880 completed cases per stream. Standalone open covers 4800 completed cases and one entered high-count prefix.

Close-list checks cover 280 completed cases and one entered high-count prefix per stream.
Concrete caller checks follow the forwarded result to its next genuine full-register overwrite.
Synthetic helper effects establish no real backend, callback, asynchronous, or concurrency reachability.

The batch records 101 private compiler invocations: 100 passed and one retained assignment-warning attempt failed.
They produced eighty final objects and twenty historical objects. No private probe object or runtime extraction was added.

Each subsystem has an independent static review. Exact addresses, compiler inputs, models, object hashes, and review limits remain local.
No original or recovered code ran. No project build, link, upload, or commit occurred.

The whole game remains incomplete. Private addresses, physical faults, hidden register observers, and complete component replacements remain unqualified.
Evidence: `.local/core/background-archive-batch-v1/batch-evidence.json`.

### Snapshot writing, image-cache erase, cell clearing, and socket closing

Eight existing assembly providers now use readable C++. Three existing C++ providers also gain corrected native behavior.
These changes cover 1232 native bytes, including 55 bytes in the corrected C++ providers.
No function, private implementation helper, or data owner was added. The accepted source inventory remains 6176 address-associated bodies, without complete replacement credit.

Core converts the complete 214-byte snapshot writer and thirteen-byte opponent wrapper.
The writer captures its archive after track creation, then reuses the original public argument slot for persistent-object outputs.
Failed track and session transfers reread the receiver field before release. Failed car transfers release the held car pointer.
All 48 slots retain short-circuited flag reads, indexed copying, output publication, and early exits.
Checks pass 2210 completed cases and sixteen entered prefixes per configuration, using native instructions and a separate scalar schedule.

The wrapper emits its exact thirteen native bytes and relocation target in both configurations.
Its original public argument slots, complete registers, flags, tail transport, and reader result remain intact.
The existing configuration unit now contains no assembly. Twenty-one emitted sibling bodies and existing data remain unchanged.
The writer retains two unchanged assembly siblings and only the documented same-import call normalization.

Concrete closer paths overwrite the writer's unused EAX residue. Genuine transfer entry paths replace incoming EDX before value use.
The release path can forward incidental EDX into a dynamic destructor. Only its ordinary receiver and deletion-flag interface is qualified.
Named stack-only file and memory APIs retain their explicit backend limits.

Graphics converts the complete 179-byte image-cache erase function and corrects the existing nineteen-byte minimum helper.
Erase retains successor capture before removal, count publication, node clearing, two registration guard epochs, and the late output argument read after free.
Checks pass 922 completed cases and four opaque-entry prefixes per configuration.
The corrected helper reads each link once and preserves complete registers and defined final flags for every finite mapped chain.
Both emitted helper graphs now execute within the comparison. The earlier value-only projection is historical evidence.

Four graphics object snapshots remain archived. Two retain duplicate reads, and two retain an incorrect ECX result.
The accepted helper preserves the terminal pointer in EAX and zero in ECX. Its seventeen-byte layout receives no native byte-identity claim.
Three other shared helper bodies remain unchanged.

Menus converts the complete 142-byte column selection clearer.
It retains ordered tree traversal, selection-byte writes, the original count/output packet, invalidation gates, and callback arguments.
Checks pass 2007 completed cases per configuration against native instructions and a separate scalar schedule.
Both original and current caller routes establish unused return residue before the declaration changes to void.
Only two helper snapshots were refreshed after the graphics sibling correction. Ten other objects and their original model inputs remain unchanged.

Physics converts the complete 177-byte region creator and 251-byte group commit helper.
The routines retain late public argument reads, captured pointers, publication order, read-modify-write accesses, 63 list heads, and full pointer or group results.
Checks pass 3850 completed traces across five instruction streams, plus twenty entered prefixes.
The zero-bitmap shift loop and wrapped page loop retain their native nontermination domains. No fixed page count or new guard replaces them.
The streams share an interpreter, without an independent scalar oracle.

Six physics object snapshots remain archived because they inherited an extra frame-pointer flag.
Their six replacements use the existing source policy and retain identical function code and relocations.
The original model graphs map explicitly to those replacements, without a model rerun.
Four native assembly baselines remain byte evidence, without a current provider-policy claim.

Networking converts the complete 112-byte socket close and 89-byte forced close routines.
It also corrects the existing 21-byte state setter to capture the data pointer once before its ordered stores.
The setter returns that complete captured pointer. Its declaration now matches the native pointer result.
The close paths retain their different pointer capture timing and late state reads.

Each close body and configuration passes 2430 interface-effect cases and 192 cases that execute the genuine setter graph.
The setter separately passes 2445 cases per configuration. Every native and emitted instruction in these bodies is entered.

The setter preserves complete EAX and ECX results, EDX, nonvolatile registers, and defined arithmetic flags.
Its local compiler directives restore the surrounding policy immediately after the leaf.
The close review follows the actual five-word task registration. Every concrete tick route reaches a genuine full EAX overwrite before scheduler return.
A mistaken later-slot mapping remains recorded as audit history. Deeper service and exported sleep-tail checks remain auxiliary evidence.

The same audit found a fifteen-byte context getter that checked only one byte of the original DWORD state.
Its correction retains the complete state read and null-or-context pointer result, including states above 255.
Both configurations emit its exact native bytes after owner bindings, preserving complete registers and defined flags for every DWORD state.
The existing test now expects the full-state result. That single assertion change receives no current test compilation or execution claim.

Ten networking snapshots retain earlier provider and header bindings, rejected setter shapes, and the getter's extra legacy pointer loads.
Three warning failures remain recorded before object creation. Successful compilation alone gives no native fidelity credit.

The two declaration changes retain complete consumer and foreign-header audits.
Historical headers remain exact witnesses. Unused declarations receive no retroactive current-header compilation claim.
Only actual affected consumers and helpers were selectively refreshed.

All five independent reviews passed. There were 124 private compiler attempts, with 118 successes and six failures before object creation.
The checkpoint retains 92 final C++ objects, 22 archived objects, and four private probe objects.
Two core probes receive no exact register credit. The successful formal-slot probes match the final wrapper exactly.
The CMake policy remains unchanged.

Only private object compilation and static interpretation ran. No project build, link, original execution, recovered execution, upload, or commit occurred.
Entered prefixes receive no completion, physical fault, or unwind claim.
Each packet retains its mapped-storage, private-frame, ordinary API, runtime-success, opaque-backend, and concrete-caller limits.
Complete EXE/DLL replacements and the whole-game objective remain unfinished.

### Filename builders, cache initialization, cell updates, and small-heap allocation

Ten existing assembly providers now use readable C++, covering 1944 native bytes.
No native function or data owner was added. The accepted source inventory remains 6176 address-associated bodies, without complete replacement credit.

Core converts both complete 250-byte background filename builders.
They preserve signed capacity checks after DWORD wrapping, ordered BYTE/WORD/DWORD accesses, late argument reads, and separate writable literal anchors.
Overlapping buffers, argument slots, and mutable literals retain the native access schedule.
Four decoded private C++ helpers receive no native function credit.

Each root and configuration passes 377 ordinary cases, eight synthetic interference cases, and 44 entered prefixes.
A static counter invariant covers the native scan limit. No completed four-billion-read fixture is claimed.
Synthetic query-boundary writes establish no actual backend, callback, or concurrency reachability.
Eight native and four current caller routes establish unused return residue through concrete full register definitions.

Graphics converts the complete 33-byte cache initializer, 41-byte allocator, and one-byte empty cleanup.
Initialization preserves native bytes, general registers, and defined flags after address resolution.
The cleanup's RET-zero encoding preserves its zero-argument behavior. The allocator returns the complete borrowed anchor pointer.
Checks pass 4096 allocator cases and 4916 composed completed cases per configuration, plus 131 exception-entry prefixes.
One guarded Debug helper branch retains its unchanged standalone proof, without new composed coverage credit.

Menus converts the complete 213-byte cell replacement and 161-byte updater.
Both allocation outputs use the original row argument slot, including allocation failure.
UTF-16 text capture follows old-buffer releases. Style capture follows copying.
Late argument reads, slot aliases, callback words, and byte lanes retain their native order.
Checks pass 1670 replacement cases and 924 updater cases per configuration.

The replacement declaration now returns void. Its sole original caller and current callers replace EAX before use.
The header audit records foreign include closures and the single declaration change.
Ten initial object snapshots remain archived because their commands omitted existing configuration flags.
Ten final objects use those flags, with runtime checks disabled locally only for the two converted providers.

Physics converts the complete 777-byte small-heap allocator.
It preserves the live public work slot, high-byte snapshot, signed bin calculations, masked shifts, callback epochs, ordered byte counters, and full pointer result.
Checks pass 2523 fixtures across five instruction streams, totaling 12615 completed traces. Every native and emitted provider instruction is entered.
The streams share an interpreter, without an independent scalar oracle.

Three actual callers consume complete pointers. Their remaining masked exception and runtime operands remain unqualified.

Networking converts the complete 189-byte background reset and 29-byte recorded-model lookup.
The reset preserves all 37 callbacks, including receiver values in EAX and ECX, captured table in EDX, and stack index.
Checks pass 1024 completed cases and 592 callback-entry prefixes per configuration.
The lookup preserves EAX, ECX, EDX, one original argument-slot read, and no public writes for every DWORD input.
All 37 original lookup callers separately overwrite arithmetic flags before observation, including partial-register and return-continuation paths.

Four getter probe objects remain rejected because they wrote the public argument slot.
The final getter uses consumed private arithmetic and matches the accepted probe's emitted bytes and relocations.
Two current core caller snapshots match the current core packet. Original caller contexts receive no reconstructed-provider credit.

The networking review corrected return-path wording. Its existing instruction ledger already stopped at the genuine EAX overwrite.

All five independent reviews passed. There were 84 successful private C++ compiler invocations and no failed compiler invocations.
The checkpoint retains 66 final objects, ten archived menu policy objects, and eight networking probe objects.
The eight probes include four rejected getter objects. Successful compilation alone gives no native fidelity credit.
The shared CMake policy remains unchanged.

Only private object compilation and static interpretation ran. No project build, link, original execution, recovered execution, upload, or commit occurred.
Entered prefixes receive no completion, fault, or unwind claim.
Each packet retains its mapped-storage, private-frame, ordinary API, runtime-success, opaque-backend, and concrete-caller limits.
Complete EXE/DLL replacements and the whole-game objective remain unfinished.

### Driver refresh, cache shutdown, row append, and small-heap release

Six existing assembly providers now use readable C++, covering 2075 native bytes.
No function or data owner was added. The accepted source inventory remains 6176 address-associated bodies, without complete replacement credit.

Core converts the complete 692-byte background driver refresh function.
It preserves the public phase slot, initial client index, ordered descriptor checks, forward 175-byte copy, virtual targets, late index reads, and final flags.
Each configuration passes 2033 ordinary cases, 144 synthetic interference cases, and 38 entered prefixes against native instructions and a separate scalar schedule.
Synthetic writes at pure query boundaries claim no actual backend or callback reachability.
Four native and two compiled caller routes establish unused EAX residue, including two exact byte-only setter boundaries.

Graphics converts the complete 140-byte outer cache disposer, connecting the existing recursive disposer and node allocator to the registered exit callback.
The routine preserves sentinel capture, child disposal and clearing, live guard reads, registration order, free, and final root/count zero stores.
Checks pass 4916 composed completed cases and 131 exception-entry prefixes per configuration.
The guarded composition omits one Debug null-input helper branch. Its unchanged standalone proof covers that branch.
Native schedule comparison retains only the documented same-import free-call normalization and commuted TEST operands.

Menus converts the complete 296-byte row append function.
It preserves tree traversal, allocation-status gates, count and capacity captures, late buffer reads, callback inputs, and final state publication.
Checks pass 3291 completed cases and 73 entered 200-event prefixes per configuration.
A volatile state pair preserves the required two input words. Two earlier objects with an incorrect Release state packet remain archived.

The current private state and output can share storage because the genuine state helper consumes both inputs before publishing output.
Its failure path skips those inputs, and it never reads the initial output value.
The original scalar return remains entry stack address minus twelve. This establishes no valid current object at that address.
The sole wrapper discards that word before the notifier's genuine full EAX definition.

Physics converts the complete 809-byte small-heap release helper.
It preserves public work slots, byte counters, list and bitmap writes, cached VirtualFree target, fresh globals, and late compaction updates.
Checks pass 2697 fixtures across five instruction streams, totaling 13485 completed traces. Every native and emitted provider instruction is entered.
The streams share an interpreter, without an independent scalar oracle.

Three concrete caller paths establish unused EAX residue through genuine unlock or allocation definitions. Other masked exception and runtime operands remain unqualified.

Networking converts the complete 123-byte packet reset and 15-byte reference setter.
The reset preserves the initial flag byte, captured model, late identity reads, zero-store order, selected query, captured render pointer, and writer arguments.
The setter preserves its complete pointer return, including an output store that overwrites its original argument slot.
Checks pass 1088 reset cases and eighteen setter cases per configuration against native instructions and a separate scalar schedule.
Seven native and four compiled reset-consumer routes retain concrete return-use gates.

All five independent reviews passed. The checkpoint retains 54 final C++ objects from 59 compiler attempts.
One namespace error failed before producing an object. Four superseded objects retain the menu state correction and refreshed networking support history.
Only the two changed support objects were recompiled after the networking helper conversion. Core provider graphs and original model inputs remain separately bound.

Only private object compilation and static interpretation ran. No project build, link, original execution, recovered execution, upload, or commit occurred.
Entered prefixes receive no completion, fault, or unwind claim.
Each packet retains its mapped-storage, private-frame, ordinary API, runtime-success, and concrete-caller limits.
Complete EXE/DLL replacements and the whole-game objective remain unfinished.

### Background readers, cache disposal, row-state growth, and model resets

Eight existing assembly providers now use readable C++, covering 1658 native bytes.
No function or data owner was added. The accepted source inventory remains 6176 address-associated bodies, without complete replacement credit.

Core converts the complete 126-byte weekend reader, 77-byte result reader, and 91-byte opponent reader.
The weekend reader preserves peek's tag write into the actual file argument slot and retains the earlier captured file value.
Its strict peek status, ordered tag/version/length checks, late destination, and two byte writes remain intact.
The result reader rereads its public limit each iteration. The opponent reader reads its optional flag byte after all counted records.
Checks pass 1499 completed cases and 23 entered prefixes per configuration, plus 312 cases and eight prefixes for the unchanged tail wrapper.

Graphics converts the complete 139-byte recursive texture-cache disposer.
It captures the node once, preserves child capture and clearing order, rereads the guard between registrations, and reloads the count after free.
Checks pass 1760 completed cases and 73 exception-entry prefixes per configuration.

Independent review corrected a check that hid caller bytes above the argument slot. Another 240 alias cases then passed without production changes.
The original proof remains archived. Native baseline and caller schedules retain only the documented same-import call normalization and commuted TEST operands.

Menus converts the complete 221-byte row-state append provider.
It retains the full allocation-status gate, capacity publication before copying, ordered DWORD and byte accesses, and late source and output argument reads.
The output pointer retains all bits on success and allocation failure.
Checks pass 4978 completed cases and two entered 200-event copy prefixes per configuration.
Four initial objects remain archived because their private frame-pointer flag differed from the existing unit policy.

Physics converts the complete 758-byte small-block resize provider.
It preserves public argument slots used as work storage, byte counters, bitmap updates, linked-list writes, signed comparisons, and masked shift counts.
Checks pass 774 fixtures across five native, baseline, and emitted streams, totaling 3870 completed traces.

Every native and emitted provider instruction is entered. These streams share an interpreter, without an independent scalar oracle.
The genuine caller's resize call and full EAX test are resolved. Other masked exception and runtime operands remain unqualified.

Networking converts the complete 164-byte client reset and 82-byte recorded-model reset providers.
Both retain their captured index, active byte, ordered zero and raw floating-point bit stores, and genuine helper calls.
Checks pass 864 completed cases per provider and configuration. Concrete caller routes replace the unused return word before reading it.
The helpers remain named opaque dependencies and receive no new recovery credit.

Independent reviews cover all five areas. The checkpoint retains 42 final C++ objects from 50 compiler attempts.
Two attempts failed before producing objects. Six superseded objects preserve the graphics argument-slot correction and menu compiler-policy history.
Only private object compilation and static interpretation ran. No project build, link, original execution, recovered execution, upload, or commit occurred.

Entered prefixes receive no completion, fault, or unwind claim.
Mapped storage, private-frame exclusions, opaque API boundaries, runtime success, and concrete caller limits remain explicit in each packet.
Complete EXE/DLL replacements and the whole-game objective remain unfinished.

### Background files, resource nodes, row removal, client unlinking, and heap allocation

Eight existing assembly providers now use readable C++. One existing C++ initializer also gains corrected native behavior.
These changes cover 1647 native bytes across nine providers. No native function or data owner was added.
The accepted source inventory remains 6176 address-associated bodies, without complete replacement credit.

Core converts two 75-byte file request wrappers and the complete 408-byte file action.
The wrappers retain the two name buffers, status word, context pointer, and their relative positions within a private 136-byte packet.
The action retains late public argument reads, file-cell reloads, ordered state publication, and the second close after a failed final close.

The opponent reader observes only the low flag byte. Complete native wrapper and reader evidence bounds the unchanged upper bits.
Checks cover 680 completed cases and 43 entered API prefixes per configuration. Twelve concrete return routes bind the action's unused EAX result.

Graphics corrects the existing 16-byte node initializer and converts the 43-byte node allocator.
The initializer now preserves native store order, full pointer return, all general registers, and defined arithmetic flags.
The allocator preserves its public size argument, distinct private output word, unconditional output read, and complete pointer result.

Its emitted code preserves post-API EDX and returns with native stack cleanup. Pre-API EDX and physical private frames remain outside this qualification.
The independent review compares 576 allocator cases with fresh listings from all 26 final graphics objects.
The genuine allocation API remains an opaque dependency with its named stack arguments.

Menus converts the complete 136-byte cell remover and 205-byte row remover.
Checks cover 1904 completed cases and ten entered loop prefixes per configuration. Each prefix stops after 200 events.
The routines retain late argument reads, full cursor and invalidator results, cached counts, and the final byte of each shifted record.

The ten menu objects used the exact earlier shared header. A separate closure check proves the later initializer return declaration has no consumer there.
No menu recompilation against the later header is claimed.

Networking converts the complete 169-byte client-model unlinker within the existing model-list unit.
It passes the actual public argument home into the unchanged cleanup helper and retains counter, neighbor, and link publication order.
Checks cover 5880 completed cases per configuration and five concrete return routes.
Four initial objects remain archived because their private compiler flags differed from the destination unit's existing policy.
The final objects use that existing policy.

Physics converts the complete 520-byte old-small-heap allocator.
Checks cover 229 fixtures across five native, baseline, and emitted instruction streams. These streams share an interpreter, without an independent scalar oracle.
The allocator retains size-home reloads, region limits, callback mutation effects, and full pointer words.

Its unusual fill call still passes a zero count. The change does not invent page clearing.
Caller checks resolve the allocator call and pointer continuation. Other masked exception and runtime operands remain unqualified.

Independent reviews cover all five areas. The final checkpoint retains compiler failures, rejected objects, historical input maps, and current source bindings separately.
Only private object compilation and static instruction interpretation ran. No project build, link, original execution, recovered execution, upload, or commit occurred.
Opaque dependencies, private frame identity, runtime failures, faults, concurrency, and complete component replacements remain unresolved.

### Driver parsing, cache insertion, row removal, and heap resizing

Seven existing providers now use readable C++, covering 1534 native bytes.
One typed eight-byte parse table gains source storage. An existing five-byte allocation label also gains its native writable protection.
No native function was added. The accepted source inventory remains 6176 address-associated bodies, without complete replacement credit.

Core converts the complete 121-byte driver-list reader, 103-byte action, and 200-byte record parser.
The list captures packet inputs before dispatch and passes its actual second home for status publication.
It captures its count-output home after dispatch, publishes the count, and rereads its return slot.
The action preserves the tag overwrite of its actual second home and the captured packet pointer across that overwrite.
The parser preserves header outputs through public homes, signed gates, 43 DWORD writes, a WORD write, a BYTE write, and the final count reread.

The original parser supplies one entry. Its complete writable eight-byte table contains the native tag and the genuine converted callback.
Both objects retain the callback relocation, initial values, alignment, and storage protection without larger-allocation or final-placement credit.
Core checks pass 1282 completed cases and eight entered API prefixes per configuration, with every provider instruction entered.
Fifteen private-stack-overlap fixtures are explicitly excluded. Twelve concrete action-return routes bind EAX deadness.

Graphics converts the complete 577-byte texture-cache insertion provider.
It retains late public homes, AL-only comparison results, ordered parent and child reloads, recoloring, rotations, wrapped count publication, and full output-cell returns.
The shared declaration now returns the complete pointer word. Both genuine loader consumers still discard that result.
The complete loader unit changes only the intended return-symbol references, while its code and other relocation targets remain unchanged.

Graphics checks compare 4671 ordinary fixtures and two synthetic interference graphs per configuration.
Every native and emitted instruction is entered. The synthetic writes supply no physical callback, backend, or concurrency reachability claim.
The existing node initializer remains an opaque final-zero-state dependency with a known internal store-order and return-declaration mismatch.
It receives no new recovery or ordered-helper credit. Its native result is immediately overwritten by insertion.

The existing five-byte Node allocation label keeps its type, symbol, and initial bytes.
Its source section now has the original writable protection. Seventy native immediate references and fourteen source mentions remain bound.
The two earlier allocator objects and source remain archived before this protection correction.
No neighboring label extent or additional owner credit is claimed.

Menus converts the complete 199-byte control-row remover.
It preserves the null-child slot-pointer result, captured request, late selection and table reads, retained child, explicit setter EDX, and complete notifier result.
Checks pass 4332 completed cases and two entered 32-event loop prefixes per configuration.
Every native and emitted provider instruction is entered. The visible-count getter is composed where Release inlines it.
Ten siblings and the native clear, row-removal, and LapTime caller anchors remain unchanged.

Fourteen original call sites retain bounded return and status evidence.
Ten have catalog anchors. Four receive only bounded context credit, without missing-source recovery claims.
The unchanged clear-selection provider retains its unresolved entry-EAX frontier.

Physics converts the complete 169-byte old small-block resize helper.
It retains pointer and BYTE captures, signed metadata indexing, repeated DWORD and BYTE size-home reads, partial writes, scans, and full zero-or-one returns.
An initial translation missed the native DWORD read at `1001E475` before clearing the cached cursor.
The corrected source and both final objects retain that read. Both rejected earlier objects, their source, and the counterexample remain archived.

Physics checks complete 5880 fixtures separately in native, both assembly baselines, and both current configurations, plus an independent scalar schedule.
Every native and current provider instruction is entered.
The genuine 815-byte caller matches outside enumerated relocation fields. The helper call and following full-EAX test are fully bound.
Other SEH and CRT operands remain masked, without complete caller operand-identity credit.

Networking converts the complete 165-byte context enqueue provider, including its final native return.
It retains the signed initial gate, late context and packet homes, WORD metadata reads, ring-call epochs, live count rereads, and canonical void interface.
Checks pass 10290 completed cases and two entered 96-event prefixes per configuration, with every provider instruction entered.
Thirteen native EAX routes include three concrete void parents. Four actual caller units retain their six Debug and eight Release bindings.
Packet-type, availability, ring, and runtime effects remain explicit dependency contracts without transitive backend or image-topology credit.

The batch retains sixty final private C++ objects.
There are 69 compiler invocations: 68 successes and one retained caller warning failure.
Only private caller snapshots suppress that existing C4733 warning. No production workaround was added.
Eight earlier objects retain ownership, protection, span-comment, and missing-read lineage. No probe or new runtime extraction enters this batch.

Five independent reviews pass within each packet's stated qualification limits. Source, include closures, final objects, and historical remaps remain bound.
No project build, link, original or recovered function execution, upload, or commit occurred. Complete EXE and DLL replacements remain unfinished.

### Background transfer, cache search, selection, and byte filling

Ten existing providers now use readable C++, covering 813 native bytes.
No native function or storage owner was added. The accepted source inventory remains 6176 address-associated bodies, without complete replacement credit.

Core converts the complete 162-byte background transfer preparer and 46-byte driver refresh.
The two shared declarations now return complete DWORDs, matching native EAX on early and submitted returns.
The transfer retains its original input capture, unconditional refresh, exact preparation and mode gates, and original input home's size publication.
Payload capture precedes late size and context reads. The refresh retains live count reloads, signed comparisons, and wrapped index and record arithmetic.

Core checks pass 946 completed cases and seven entered prefixes per configuration, composing both complete publishers.
Every native and emitted graph instruction is entered. Sixteen siblings and the complete publisher unit retain code and relocation identity.
The unchanged 75-byte file preparer, 75-byte replay preparer, and 692-byte driver callback remain native-exact dependency anchors.
The observed transfer entry word at `00752684` gains no enclosing-table or transitive-dispatch credit.

Graphics converts four complete cache providers: end, find, key construction, and key copy, totaling 212 native bytes.
They preserve comparison direction, pointer-equality branches, late output homes, post-copy payload reads, full pointer returns, and native cleanup.
Three complete caller units and the partial-EAX comparator remain unchanged.
The archive remains native because its private flag DWORD has unresolved upper bytes.

Graphics checks pass 1644 completed returns, 24 invalid prefixes, and 357 opaque-exception prefixes per configuration.
Every native and emitted provider instruction is entered. Copy projections test caller ordering without backend overlap, fault, or exception-handling claims.

Menus converts the complete 195-byte column selection marker.
It retains mode arithmetic, captured payloads, saturated traversal, empty-vector callbacks, explicit EDX packets, and the column-home read after the row callback.
Checks pass 2043 completed cases per configuration with every native and emitted instruction entered.
Ten siblings, the genuine 199-byte and 190-byte callers, and the default callback unit retain their established code and relocation targets.
The clear-selection sibling remains native because its both-skipped path forwards entry EAX.

Physics converts the complete 88-byte RTS byte fill.
It retains count-before-destination reads, the optional fill BYTE, alignment BYTE stores, aligned DWORD stores, tails, and the late original destination-home return.
Checks pass 699 completed cases and two entered high-count prefixes per configuration. All provider instructions are entered.
A separate byte-footprint oracle checks completed writes, including all BYTE values and actual 4K and 64K clear sizes.

Nine native caller contexts retain bounded return and status-flag evidence under the clear-direction-flag ABI condition.
The complete old allocator remains native-exact. The region initializer retains its accepted current body.
The existing Main fill clone matches native and freshly compiled code, without new Main recovery credit.
High-count prefixes stop after 48 public events without completion claims or a production guard.

Networking converts the complete 89-byte recorded-grid wrapper and 21-byte action.
Foreground dispatch passes the original home address. Background dispatch captures its value into the bounded callback packet.
The action preserves home and payload read order, and the wrapper returns the complete published output word.
Checks pass 672 completed cases per configuration with every wrapper and action instruction entered.

Three siblings, the complete 77-byte caller, and current task dependencies retain their code and relocation targets.
The normal request projection binds logical packet roles and output publication, without scheduler-global, thread-topology, or physical-frame credit.
The existing 129-byte reader and 158-byte chunk body receive no new recovery credit.

The batch retains 58 final private objects: 56 C++ objects and two MASM objects.
All 58 compiler invocations succeeded on their first attempt. There are no superseded objects, probes, or new runtime extractions.

Five independent reviews pass within each packet's qualification limits. Current source, local include closures, and final object hashes remain bound.
No project build, link, original or recovered function execution, upload, or commit occurred. Complete EXE and DLL replacements remain unfinished.

### Background publication, descriptor loading, styles, and heap slots

Seven existing providers now use readable C++, covering 1661 native bytes.
The source also gains one bounded 28-byte header object. No native function was added.
The accepted source inventory remains 6176 address-associated bodies, not a count of qualified component replacements.

Core converts the complete 111-byte local and 57-byte remote background publishers.
They retain ordered input reads and header stores, late output-home captures, pointer publication, and wrapped size arithmetic.
The local packet now has one typed seven-DWORD source owner with the native initial zero state and writable storage.
Its published size and complete field stores establish 28 bytes, without larger containing-allocation or final-placement credit.

Checks pass 4362 completed cases per configuration, including 270 composed calls through the real 162-byte transfer caller.
Five API-entry prefixes compare public effects without completion claims. Every native and emitted graph instruction is entered.
Six concrete caller ledgers overwrite EAX, ECX, and EDX after the two void publishers.
Eight sibling bodies and the complete compiled caller unit remain unchanged.

Graphics converts the complete 704-byte texture-descriptor loader.
It retains the slot104 query's inherited EDX and AL result, the second flag home's BYTE-only update, and later complete flag words.
Allocation and cache iteration share the same logical four-byte output cell. The copied name and cache-key record retain their bounded private roles.
Cache-root capture, post-destruction payload reads, and late file, name, and image reads retain native order.
The existing archive, eight-slot table, and cache helpers remain bounded dependency evidence without new recovery credit.

The native final BYTE test occurs while fileClose's argument remains pending, so it reads the first original flag home.
After cleanup, the full finish argument reads the second home. The initial C++ used the second home for both.
The corrected source and both current objects retain those distinct reads. Two earlier provider objects remain archived with the counterexample.

That counterexample exposes a missing finish call even though both paths return one.
The preliminary review that missed this detail is explicitly historical and withdrawn for this defect.

Graphics checks pass 1263 completed returns per configuration, plus 189 invalid-access or target prefixes and sixteen exception prefixes.
All native and emitted root instructions are entered. Prefixes do not prove completed results, physical faults, or unwind behavior.
The original four-byte query is a borrowed backend anchor, without a missing getter implementation or new owner claim.
Runtime evidence covers only retained normal-success paths, with no new extraction.

Menus converts two complete 184-byte vector style setters, covering 368 native bytes.
Both preserve the actual second argument home's cursor-source delta publication and four strict reloads during BYTE comparisons.
The captured first source DWORD, late second source DWORD, overlapping writes, late index-home read, gates, and full callback results remain ordered.
Checks pass 2650 completed cases per provider and configuration. The genuine 130-byte caller and default callback remain unchanged.
Two initial actual objects remain archived before the public-home correction.

Physics converts the complete 292-byte old-heap slot allocator.
It retains original end-home publication, requested-home updates, BYTE cursor semantics, ordered allocation marks, and the complete encoded pointer result.
Checks pass 131 completed cases and compare three entered prefixes of 96 public events per configuration.
Two long wrapped walks and one zero-run prefix receive no termination or completed-return claim. No production guard was added.
The genuine 520-byte allocator caller remains native-exact.

A separate comparison proof excludes six native cold fallback instructions, 28 Debug instructions, and four Release instructions.
The same wrapped candidate word cannot be both below and at-or-above an unchanged end through a read-only scan.
The proof applies to the complete DWORD domain under normal private-frame disjointness and no asynchronous writes.
Both fallback branches remain in the source and objects. Every other native and current instruction is entered.
Interrupted exploratory model runs remain recorded without completion credit.

Networking converts the complete 129-byte recorded-grid body under its canonical void return and eight-byte cleanup.
It preserves late actual input and output homes, both reads through the captured file cell, and three bounded private peek outputs.
Checks pass 3024 completed cases per configuration, with every native and emitted root instruction entered.
Thirteen concrete EAX routes cover known direct, synchronous, and queued consumers through real overwrites.
An additional original caller receives only a bounded packet and continuation inspection, without missing-source recovery credit.
The observed native table still has no compiled storage owner.

The batch retains 52 final private objects: fifty C++ objects and two MASM objects.
There are 57 compiler invocations, with 56 successes and one initial missing-include failure before object production.
Four earlier provider objects remain archived after the graphics flag-home and menus public-home corrections.
No probe object, new runtime extraction, project build, link, original or recovered function execution, upload, or commit enters the batch.
Five independent reviews pass within their stated qualification limits. Local include closures and all final source and object hashes remain bound.

Ordinary API summaries and private logical roles do not prove backend reachability, physical frames, mapping, faults, or unwind behavior.
Incidental state, concurrency, dynamic consumers, import topology where different, final image placement, and complete EXE/DLL replacements remain unqualified.
Evidence remains in `.local/core/background-publish-batch-v1/batch-evidence.json` and the linked subsystem documentation.

### Background record reads, texture paths, hover updates, and old regions

Nine existing providers now use readable C++, covering 1038 native bytes.
One existing caller also receives a corrected named import. No native function or storage owner was added.
The accepted source inventory remains 6176 address-associated bodies, not a count of qualified component replacements.

Core converts three background header and player-record readers for 188 native bytes.
The leaves capture file before destination and return full zero or one.
The player loop retains its captured header and signed limit, late file and count reads, and fresh optional-record base.
Checks pass 2601 completed cases and compare four entered prefixes per configuration against an independent scalar model.
All native and emitted root instructions are entered. Fourteen siblings remain unchanged.

The native file-action caller uses `fileOpenRead`, while its prior source incorrectly uses the different `libfileOpenRead` import.
The corrected caller uses the original named API through a local import declaration.
Its complete instruction schedule matches after import and branch binding. Its emitted size changes from 408 to 409 bytes.
The existing RTS import library exposes both required named symbols, without a new link or replacement-DLL claim.

Graphics converts three connected texture bind and path providers for 237 native bytes.
The binder preserves both callback packets and returns complete zero or one after cleanup.
The path loader retains the original second public home as file-open output and reloads it after file loading for close.
The wrapper retains late output reads and the complete bind result. Its private image cell remains a logical opaque-output role.
The binder declaration changes from bool to DWORD to match its full native return.

Graphics checks pass 2991 completed returns per configuration, with 432 invalid-access or target prefixes and eight opaque exception prefixes.
All native and emitted instructions are entered. Thirty-five native continuation windows reach their next ordinary call or return without explicit inherited-state use.
The existing file loader and reference helpers remain unchanged. The real track-section consumer retains its provider aliases.
The checks retain canonical callback-table and ordinary nested-call limits, without new renderer or helper recovery credit.

Menus converts the complete 131-byte hover-update method.
It captures each coordinate's child separately, allowing the row callback to replace the child before column testing.
Late field and table reads, stores, explicit callback EDX, and full index-or-callback returns retain native order.
Checks pass 6480 cases per configuration, including the genuine eight-byte callback tail.
Five sibling bodies, the getter unit, native table cell, and table publications remain bounded unchanged evidence.

Physics converts the complete 324-byte old-region initializer.
It retains failure cleanup, sentinel and list updates, 1024 metadata pairs, the genuine zero fill, and live page-bound reads.
The emitted-object audit catches an optimized-build change that reads VirtualAlloc's import cell twice.
A private volatile capture restores the native single read and cached call target, including callback changes to that import cell.
Checks pass 105 completed cases per configuration, with full pointer returns and every native and emitted instruction entered.
The earlier two provider objects remain archived.

Networking converts the complete 158-byte recorded-grid chunk reader.
All four original public homes remain backend output cells. Cached file and row width coexist with fresh payload, descriptor, and post-read remaining-length reads.
Signed bounds, minimum selection, wrapped destination arithmetic, and full zero-or-one return with sixteen-byte cleanup retain native order.

Checks pass 13920 completed cases per configuration against an independent scalar model.
The genuine wrapper and selected parser dependencies remain bounded unchanged evidence.
The seek dependency retains an equal 29-instruction graph, with 101 emitted bytes against 114 native bytes, without byte-identity credit.

The batch retains 54 final private objects: 52 C++ objects and two MASM objects.
All 58 compiler invocations succeed. Four earlier provider objects remain archived after the core import and physics cached-pointer corrections.
No probe object, new runtime extraction, project build, link, original or recovered function execution, upload, or commit enters the batch.
Conservative local include closures remain bound to each packet.

Original imports and current direct source providers retain different topology where documented.
Ordinary API summaries and synthetic aliases do not prove backend reachability, private-frame identity, physical mappings, faults, or unwind behavior.
The native grid table has no compiled source owner, so its observed callback cell adds no owner or placement credit.
Incidental state, concurrency, transitive consumers, complete component boundaries, and full EXE/DLL replacements remain unqualified.

Five independent reviews pass within their recorded qualification limits.

Evidence remains in `.local/core/background-records-batch-v1/batch-evidence.json` and the linked subsystem documentation.

### Filter lifecycle, texture files, hover clearing, and archive publication

Seven existing providers now use readable C++, covering 1108 native bytes.
No native function or storage owner was added. The accepted source inventory remains 6176 bodies.
This inventory remains an address-associated source count, not a count of qualified component replacements.

Core converts startup, shutdown, and the allocation callback for 217 native bytes.
Startup retains function-pointer publication, captured main names, conditional exclusion-name reads, and ordered output clearing.
Both lifecycle methods sample the second release pointer after the first release.
The allocator uses its actual public size home as the output cell and returns the complete status-masked pointer.
Checks pass 5976 completed cases and compare three API-entry prefixes per configuration against an independent scalar model.
All root and composed helper instructions are entered.

Six original and current Main continuation checks qualify EAX deadness after the two void lifecycle calls.
They do not establish whole Main identity or raw lifecycle EAX equivalence.

Graphics converts the complete 456-byte texture-file loader.
It retains inline image initialization, file-position suffix formatting, forward copies, late homes, and reference-count cleanup.
Late cleanup supplies the loaded table in EDX. Early incidental registers remain qualified only through the known deleting target and named nested contracts.
Arbitrary replacement vtables remain unqualified.

Checks pass 542 completed returns per configuration, plus 300 first-invalid-access prefixes and eight opaque exception prefixes.
All native and current instructions are entered. An existing four-byte format owner now retains native writable protection.

Menus converts the complete 75-byte hover-clear method.
It retains the enabled gate, both hover stores, late parent-table lookup, and the complete callback return.
The callback receives the captured control table in EDX and forwards it through the genuine parent tail.
Checks pass 1728 cases per configuration. Five siblings, the getter, two callback tails, and bounded table cells remain unchanged.

Physics converts the complete 194-byte old-page collector under its existing void declaration.
It retains live count-home updates, prefetched next pointers, global counters, late VirtualFree import reads, and head updates.
Checks pass 61 completed cases and compare three entered inactive-node prefixes per configuration.
The native inactive-node path does not advance. The conversion retains that loop without an added guard or termination claim.
The accepted free caller and region-release bodies remain unchanged, without new helper credit.

Networking converts the complete 166-byte snapshot archive transfer.
Five archive-byte transfers short-circuit on full DWORD zero, then publish either the released null value or the retained snapshot.
The publication value remains captured before service acquisition and passes through one setter formal read.
Checks pass 900 completed cases and compare 612 null-service store prefixes per configuration.
The actual acquisition, initialization, setter, import jumps, and Debug stack-guard success path remain bounded evidence.
Private allocation-cell residence, seed values, and backend dispatch remain unqualified.

The batch retains 70 final private objects: 66 C++ objects and four MASM objects.
There were 73 compiler invocations: 72 succeeded and one failed because a collector cursor name was shadowed.
The corrected collector compiles. Two earlier graphics provider objects remain archived after the format-protection correction.
No probe object or new runtime extraction enters the batch. Conservative local include hashes remain bound to each packet.

The native baselines, selected callers, bounded owners, and ordinary API boundaries remain explicit in local evidence.
Original Main imports and current source-provider tails retain different topology where documented.
Opaque summaries and synthetic mutations do not prove backend reachability, private frame identity, physical faults, or unwind behavior.
Incidental state, concurrency, transitive consumers, final image placement, and complete EXE/DLL replacements remain unqualified.
No project build, link, game-code execution, upload, or commit occurred.

Five independent reviews pass within their recorded qualification limits.

Evidence remains in `.local/core/filter-lifecycle-batch-v1/batch-evidence.json` and the linked subsystem documentation.

### Filter files, texture loading, and row visibility

Five existing providers now use readable C++, covering 674 native bytes.
No native function or storage owner was added. The accepted source inventory remains 6176 bodies.
This inventory remains an address-associated source count, not a count of qualified component replacements.

Core converts the complete 254-byte filter loader used by startup.
Its actual first and second argument homes remain the file-open and allocation output cells.
Captured inputs, live file reads, duplicate zero stores, signed size and count handling, payload XOR, and pointer fixing retain their native order.
Checks pass 3,783 completed cases per configuration and compare 24 additional prefixes of 40 public events.
Those prefixes make no completion claim. The genuine pointer fixer and eight current bridge graphs receive no new recovery credit.

Original import names and RTS exports agree with the current bridge target identities.
Current direct source-provider tails still differ from the original Main import topology.
The size and exact-read import jumps retain canonical native bytes. Backend state, real alias reachability, and final component boundaries remain unqualified.

Graphics converts the complete 213-byte texture-image loader.
It retains initial captures, late flag BYTE reads, signed position storage, and the full fallback carrier with only AL replaced.
The renderer callback receives its actual ECX, hidden EDX, three stack words, and twelve-byte cleanup through a typed fastcall view.
Checks pass 2,423 completed returns and thirteen opaque exception prefixes per configuration.
All native and current instructions are entered. Three actual callers retain their native or accepted canonical bindings.

Menus converts the complete 92-byte row-visibility method.
It captures the requested row before the first-row read and keeps that value across the count callback.
The branches retain their distinct table-read and row-store order, with complete captured-row or callback EAX results.
Checks pass 5,880 ordered cases per configuration. Four siblings and the genuine 190-byte control-selection caller remain unchanged.

Physics converts the complete 69-byte old-heap free method under its existing void ABI.
Checks pass 9,072 ordered cases per configuration. Byte and DWORD updates, page indexing, empty-page counting, and optional collection retain their native order.
Three concrete caller routes reach an unlock entry that overwrites EAX before use.
Raw EAX identity remains unqualified. The complete collector and caller bodies retain their native bindings without new recovery credit.

Networking converts the complete 46-byte context-flag clear method.
It captures the original index once, performs eleven ordered BYTE stores, and returns the complete wrapped final address with callee stack cleanup.
Checks pass 288 cases per configuration, including overlaps with each input-home byte.
One return declaration and three MASM symbol references change together.
Both complete read-only 23-slot tables, sixteen siblings, and two native forwarding tails retain their canonical bindings.

Fifty final private C++ objects and two existing-table MASM objects compile across Debug and Release.
Of 56 compiler invocations, 54 succeed and two initial failures remain recorded.
The failures comprise a corrected graphics type error and a SEH warning in an unchanged physics caller.
That warning is suppressed only for unchanged physics caller units.
Two earlier physics objects remain archived outside the final count. No separate probe or runtime extraction enters this batch.

Five independent reviews pass, including native spans, current objects, actual homes, raw returns, callback packets, tables, and real caller continuations.
The physics return qualification remains void-only. Backend behavior, private frames, faults, unwind paths, concurrency, computed callers, and final component links retain explicit limits.
Unneeded compiler databases were removed. Required evidence remains local, and CMake remains unchanged.

The complete game remains unrecovered. Project builds, links, game-code execution, uploads, and commits remain outside this batch.
Evidence is recorded in `.local/core/filter-load-batch-v1/batch-evidence.json`.

### Control decoding, texture names, and result grids

Seven existing providers now use readable C++, covering 804 native bytes.
No native function or storage owner was added. The accepted source inventory remains 6176 bodies.
This inventory remains an address-associated source count, not a count of qualified component replacements.

Core converts the 146-byte control-word decoder and 22-byte mask wrapper.
The wrapper retains the actual mask-home read before the value-home read and returns the complete controller result.
The decoder passes 71,680 cases per configuration, including all 65,536 low-word inputs and 6,144 high-word probes.
Composed checks pass 3,630 controller cases, 3,630 wrapper cases, and 30 initializer cases per configuration.
All five native and current graphs are reached. Existing controller, initializer, and encoder bodies receive no new conversion credit.

The x87 model compares normal instruction operands only.
WAIT assumes normal completion, FNSTCW supplies a synthetic word, and FLDCW compares its exact operand.
Hardware reserved-bit changes, pending exceptions, traps, and later FPU behavior remain unqualified.
The retained Debug stack-check success prefix supplies no future runtime-selection or failure-path proof.

Graphics converts the complete 418-byte texture-name preparation provider.
It retains late file and path reads, ordered frees, one reused allocator output cell, and the full unsigned pointer difference.
Unconditional copy attempts remain part of the native failure path, without added guards or physical-fault qualification.
The existing two-byte directory fallback now matches native writable storage, without new owner or final placement credit.
The accepted 267-byte header body and canonical relocation targets remain unchanged.

Graphics checks pass 953 completed returns, 138 first-null-write prefixes, and six opaque exception prefixes per configuration.
All 165 native, 324 Debug, and 208 Release preparation instructions are reached.
Coverage includes entered prefix paths, without physical fault or unwind equivalence.
Retained runtime success prefixes remain conditional. The search helper receives no new compilation or recovery credit.

Menus converts the complete 84-byte first-row setter.
It retains visible-count captures, the late requested-row home, signed clamping, and the complete result with only AL replaced.
Checks pass 2,520 ordered cases per configuration. Ten sibling methods remain unchanged.
The real child callback overwrites incoming EAX. Dynamic callbacks retain ordinary ABI limits.

Physics converts the complete 86-byte old-region release provider.
Checks pass 2,880 cases per configuration, including link aliases, callback mutation, and live global reads.
The sentinel path returns the full VirtualFree result or captured previous link, according to its fresh current-region comparison.
Other paths return full HeapFree EAX after the ordered unlink.
One declaration now exposes this DWORD return. The genuine 194-byte collector retains its native call binding.

Networking converts the 30-byte indexed grid and 18-byte current-grid query.
They retain the late public index home and the captured table's second callback cell after the first query.
Checks pass 720 cases per body and configuration, including table and home mutation probes.
Both complete 23-slot tables retain their native words and read-only protection after relocation binding.
Fifteen siblings remain unchanged. No table owner or complete dynamic-caller closure is added.

Forty-four final private C++ objects and two existing-table MASM objects compile across Debug and Release.
All 46 compiler invocations succeed. No superseded object, private candidate, or new runtime extraction enters this batch.
Two existing return declarations change, with genuine callers rebuilt and canonically bound.

Unneeded compiler databases were removed. Required evidence remains local.
CMake and its excluded default build policy remain unchanged.

Independent reviews pass all five groups, including native spans, current objects, real callers, tables, public homes, and runtime success boundaries.
The checks retain explicit ABI, storage, private-frame, incidental-state, fault, unwind, concurrency, computed-caller, and final-link limits.

The complete game remains unrecovered. Project builds, links, game-code execution, uploads, and commits remain outside this batch.
Evidence is recorded in `.local/core/x87-control-batch-v1/batch-evidence.json`.

### Control flags, image paths, and heap teardown

Five existing providers now use readable C++, covering 612 native bytes.
No native function or storage owner was added. The accepted source inventory remains 6176 bodies.
This inventory remains an address-associated source count, not a count of qualified component replacements.

Core converts the complete 137-byte x87 control encoder through integer operations.
Checks pass 8,192 cases per configuration across all 2,048 relevant flag combinations and four ignored-bit patterns.
All native and current instructions are reached. The genuine 53-byte caller retains its native bytes and bindings.
Finite coverage does not establish symbolic equivalence for every 32-bit input.

Graphics converts the complete 267-byte image-header path provider.
It retains actual public argument homes, ordered prefix reads, genuine allocation and search calls, and DWORD-then-BYTE suffix copying.
The existing two-byte path fallback now matches native writable storage, without new owner or final placement credit.
The retained Release compiler-shadow candidate demonstrates the early-read defect that the final source corrects.

Checks pass 1,044 completed returns and three opaque-call prefixes per configuration.
One Debug fallback store remains unreachable within valid private-buffer bounds. Runtime success conditions remain bounded by retained prefix evidence.

Menus converts the complete 22-byte signed row projection.
Checks retain the original public Y-home read, origin read, wrapping numerator, late divisor, full quotient, and callee stack cleanup.
Each configuration covers 894 returns and 130 emitted divide-error projections.
These error projections do not qualify C++ behavior or physical exception context.
The late header metadata refresh records its conservative include graph without retroactive preprocessing claims.

Physics converts the complete 168-byte heap teardown provider.
Checks pass 2,880 ordered cases per configuration and reach every native and current instruction.
Cached mode-three imports, fresh mode-two imports, live counts and links, and the full HeapDestroy return retain their native order.
One declaration now exposes that DWORD return. The genuine CRT caller retains its bounded relevant call evidence.

Networking converts the complete 18-byte receive-used provider.
Checks pass 1,080 cases per configuration through the original and current read-only ring backend graphs.
The original argument-home read and ring-pointer publication each occur once. Descriptor reads remain ordered, including aliases with that home.
Only validated logical formal-argument value transport is normalized.
Physical argument residence and read-count identity remain unqualified.

The historical archive now stays outside the default build, alongside existing excluded checks and boundary objects.
The README no longer prescribes archive builds or check execution.
A generated Ninja graph confirms an empty default target with all historical targets retained.
Forced toolchain metadata limits this graph check. Two configuration attempts retain one host identification object and host linker argument probes.
No complete replacement EXE or DLL target follows from this policy correction.

Forty-two final private C++ objects compile across Debug and Release.
All 48 private compiler invocations succeed, including four superseded objects and two private candidates.
These extra six objects receive no final-provider or recovery credit. The CMake identification object stays outside these counts.
No runtime member was newly extracted. Unneeded compiler databases were removed, while required evidence remains local.

Independent reviews pass all five conversion groups and the default build policy.
They cover native spans, current objects, real callers, descriptor reads, storage protection, and retained runtime success prefixes.
Normal ABI, valid storage, private frames, incidental state, faults, unwind paths, concurrency, dynamic callers, and final component links retain explicit limits.

The complete game remains unrecovered. Project builds, project links, game-code execution, uploads, and commits remain outside this batch.
Evidence is recorded in `.local/core/component-build-default-v1/batch-evidence.json`.

### Extended conversion, surface validation, and heap startup

Eleven existing providers now use readable C++, covering 1,232 native bytes.
No native function or storage owner was added. The accepted source inventory remains 6176 bodies.
This inventory remains an address-associated source count, not a count of fully qualified replacements.

Core converts the extended-format converter and three bridges with 590 native bytes.
They retain live sign homes, ordered raw input reads, genuine mantissa calls, late format fields, output ordering, and complete EAX results.
One declaration now exposes the unpacker's full destination return instead of void.
Checks pass 21,042 whole calls per configuration, including logical private buffers and an independent integer oracle for ten-byte unpacking.
All new provider instructions are reached. Existing helper cold paths retain separate earlier proofs without new recovery credit.

The two existing 24-byte format tables now match native writable storage instead of read-only const storage.
Their values remain unchanged, and both declarations and definitions are mutable.
Native flags `C0000040` and current COFF flags `C0300040` preserve the observed protection.
All bridge references retain their canonical native targets. No final image placement is qualified.

Graphics converts the complete 327-byte surface-validation group.
The dispatcher and both callbacks retain their actual file homes as chunk-identifier outputs while preserving captured file pointers.
Header and data callbacks keep their distinct late gate order, captured context, and full raw seek return.
Checks pass 4,518 completed returns and six opaque-call prefixes per configuration.
The genuine parser stays opaque, with both callbacks checked as separate complete entries.
The existing writable 24-byte callback table and both actual callers retain their bindings.

Menus converts the complete 65-byte scroll notifier.
It forwards range high before low, reloads the later table, and preserves the complete selection-notifier EAX.
Checks pass 96 cases per configuration and reach every native and current instruction.
Both concrete callback cells retain their actual providers. Ten sibling methods remain unchanged.

Physics converts two complete heap startup methods with 165 native bytes.
They retain API-result publication before gates, late threshold reads, global read/AND/write zeroing, and the fresh destruction handle.
Checks pass 720 main-heap cases and 96 small-heap cases per configuration.
The genuine selector and old-region allocator remain native exact after canonical relocation.
The CRT startup consumer's relevant call is bound without qualifying its unrelated relocations.
A private missing-caller object receives no production-source credit.

Networking converts the complete 85-byte send-availability gate.
It retains captured context, the late signed pending gate, five genuine call packets, wrapping occupied-count arithmetic, and the full difference.
Checks cover 4,536 completed returns and 324 opaque-call prefixes per configuration.
The enqueue sibling remains native exact, and all four external caller units retain their canonical bindings.
Ring-backend, Debug-hook, wide-return probe, and later caller limits remain explicit.

Ninety-six final private C++ objects compile across Debug and Release. All 96 compiler invocations succeed.
No probe, superseded object, or new runtime extraction enters this batch.
Existing compiler-runtime members and helper objects receive no new compilation or native recovery credit.
Unused private compiler databases were removed. Required evidence remains local.

Independent reviews cover all five groups, including native spans, current objects, genuine callers, helpers, imports, tables, or descriptor storage.
Header changes cover one return and two mutable data declarations. Build policies remain unchanged.
The checks retain their stated normal ABI, format, valid-storage, private-frame, runtime, backend, incidental-state, fault, concurrency, and dynamic-caller limits.
No shared build, link, original execution, recovered-function execution, upload, or commit enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/extended-conversion-readable-v1/batch-evidence.json`.

### Mantissa control, image input, and key initialization

Twelve existing providers now use readable C++, covering 1,778 native bytes.
No native function or storage owner was added. The accepted source inventory remains 6176 bodies.
This inventory remains an address-associated source count, not a count of fully qualified replacements.

Core converts five mantissa control providers with 534 native bytes.
They preserve signed division, masked shifts, genuine carry propagation, live argument homes, ordered transfers, and complete native EAX results.
Two declarations now expose those full returns instead of void.
Checks pass 52,963 completed cases per configuration and reach all 252 native provider instructions.
The genuine word-add helper is composed without new recovery credit.

Nine comparisons stop at fixed public-event limits. Seven stop before an indirect access enters private stack storage.
Their explicit ledger claims no completed return, physical mapping, or fault context.
The native audit records twelve direct calls across five regions and no entry words.
Eleven later ordinary-call boundaries retain their input-contract limits.

Graphics converts complete image read and surface skip providers with 308 native bytes.
Read preserves path-before-file capture, late flags, the slot-F8 register packet, exact success gating, and ordered failure cleanup.
Skip retains the captured file, logical private header, version gates, signed count, and limit reload after each skip.
Checks pass 2,176 completed cases and six opaque-call prefixes per configuration.
Both complete genuine caller schedules retain native instructions and canonical bindings.
Compiler-runtime success paths, private buffer widths, and the emitted target ISA retain explicit limits.

Menus converts three complete row-count, control-wrapper, and scroll-range providers with 128 native bytes.
They preserve genuine tree queries, full counts, null-child zero, visible-row capture, ordered output stores, and the complete output-pointer return.
Checks pass twenty count, ten wrapper, and 108 range cases per configuration.
All 123 observed direct caller prefixes show no inherited ECX read before their stated boundary.
Later transitive consumers remain unclosed. Eight sibling methods remain unchanged.

Physics converts the complete 45-byte heap image-version query.
It retains output read/AND/write zeroing, the genuine module-handle import, DOS WORD and PE-offset DWORD reads, and ordered version BYTE writes.
Its full return keeps the native upper bits and final low-byte replacement.
Checks pass 360 ordered scalar-oracle cases per configuration.
The genuine 328-byte selector remains native exact after relocation.
A private 179-byte missing-caller object supports static binding checks and receives no production-source credit.

Networking converts the complete 763-byte key initializer.
It retains forward seed copies, fresh input and length homes for signed division, genuine block expansion, late string paths, and raw EAX.
Six rejected lengths and two whole 521-block-call expansions pass per configuration.
Twenty-three separate continuation fixtures test late paths without claiming physical reachability or asynchronous equivalence.
The accepted cipher block and complete worker unit remain unchanged.
The raw-free view and genuine error boundary retain their compiler and backend limits.

Seventy-four final private C++ objects pass their checks across Debug and Release.
Seventy-nine compiler attempts include 78 successes and one recorded graphics type-error failure.
Four superseded objects remain separate evidence and receive no current qualification credit.
Only changed units were refreshed after corrections.
Retained compiler-runtime objects receive no new compilation or native recovery credit.

Independent reviews cover all five groups, including current and archived objects, native spans, genuine callers, helpers, imports, or table references.
Header changes cover two core returns and one physics return. Build policies remain unchanged.
Unused private compiler databases and a superseded draft were removed. Required evidence remains local.

The checks retain normal ABI, valid-storage, private-frame, compiler-runtime, backend, incidental-state, fault, concurrency, and dynamic-caller limits.
No shared build, link, original execution, recovered-function execution, upload, or commit enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/mantissa-control-readable-v1/batch-evidence.json`.

### Mantissa helpers, image cleanup, and cipher rounds

Twelve existing providers now use readable C++, covering 877 native bytes.
No native function or storage owner was added. The accepted source inventory remains 6176 bodies.
This inventory remains an address-associated source count, not a count of fully qualified replacements.

Core converts six floating-point integer helpers with 190 native bytes.
They retain forward word overlap, zero short-circuiting, full carry, ordered 96-bit shifts, and complete native EAX results.
Four declarations now expose those full returns instead of void.
All six genuine floating-point caller bodies match native bytes after relocation.
Static comparisons pass 28,704 cases per configuration and reach all 91 native and 203 current instructions.

The native audit records 24 direct calls across six regions and no absolute pointer words.
Three conservative flag reports resolve through their actual DEC, POP, and JNE sequences.
Twenty-eight later ordinary-call boundaries retain explicit input-contract limits.

Graphics converts image disposal and deletion with 290 native bytes.
It preserves both logical name buffers, cache-key publication, the actual returned-cell read, late frees, and the slot-four callback packet.
The genuine surface-clear call retains its complete raw EAX through the pinned compiler cookie check and return sequence.
Checks pass 2,464 completed cases and twelve opaque-call prefixes per configuration.
The descriptor caller unit and existing read-only four-byte table remain unchanged.
Existing tree-removal and copy backends receive no new recovery credit.

Menus converts the complete 44-byte control selection query.
It retains the genuine mode getter, full zero or late output-pointer return, and row store before the second output-home reload.
Checks pass 192 cases per configuration. Four sibling methods and the existing native table reference retain their bindings.
No missing table owner or dynamic caller was invented.

Physics converts two complete CRT heap lookups with 130 native bytes.
They preserve live pointer-home reads, unsigned entry bounds, strict region bounds, alignment gates, and late output-pointer captures.
Checks pass sixty small-heap cases and 180 old-heap cases per configuration.
All three genuine free, size, and reallocate callers retain native instruction schedules and all seven full-EAX uses.
Existing heap storage remains with its current owners.

Networking converts the complete 223-byte cipher block.
Its sixteen rounds retain live public scratch homes, asymmetric BYTE and table reads, wrapping arithmetic, both output captures, and full EAX.
Checks pass 512 cases per configuration and reach every functional native and emitted instruction.
The complete 763-byte key initializer, its five block calls, and the worker unit remain unchanged.
No key table or helper backend receives new recovery credit.

Seventy-four final private C++ objects pass their checks across Debug and Release.
Seventy-seven compiler attempts include 76 successes and one failed unchanged physics caller.
A private caller-only warning suppression resolves that failure without changing production policy.
Two successful graphics probes are recorded separately and removed after integration.
Two extracted compiler-runtime objects and two retained copy-helper objects add no compilation or native recovery credit.

Independent reviews cover all five groups and their native spans, current objects, genuine callers, imports, or table references.
Header changes cover only four core return declarations. Build policies remain unchanged.
Unused private compiler databases and superseded probes were removed. Required evidence remains local.

The checks retain normal ABI, valid-storage, private-frame, compiler-runtime, backend, incidental-state, fault, concurrency, and dynamic-caller limits.
No shared build, link, original execution, recovered-function execution, upload, or commit enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/mantissa-integer-readable-v1/batch-evidence.json`.

### CRT leaves, descriptor lifetime, and column selection

This batch adds one genuine missing provider and converts sixteen existing assembly providers to C++.
Their complete native spans cover 664 bytes. No storage owner was added.
The accepted source inventory increases by one to 6176 bodies, with the new query recorded under menus.
This remains an address-associated source count, not a count of fully qualified replacements.

Core converts memory fill, bounded comparison, and reverse character search with 183 native bytes.
They preserve raw BYTE and DWORD access order, original home captures, repeated reads, alignment, full results, and the clear direction-flag contract.
Static checks pass 1,469 fill, 777 comparison, and 93 reverse-search completed cases per configuration, plus five bounded prefixes.
All 94 native and every current instruction are reached. The immediate native caller audit covers 61 sites in 52 anchored regions.

Graphics converts the filename setter, descriptor disposal, and deleting wrapper with 214 native bytes.
It preserves the exposed filename home, signed decrement branch, callback register packet, late flag BYTE, and genuine cleanup calls.
The disposal path retains the final tail transfer to the real base and its complete raw EAX.
Checks pass 5,334 completed cases and 24 exception prefixes per configuration.
The existing four-byte image table receives native read-only protection without changing its symbol, type, or target.

Menus adds the complete missing 109-byte column selection query at `00608580` in an existing source unit.
It preserves the column result's upper 24 bits, low-byte status, real row division, and two output-pointer captures before either store.
Checks pass 1,920 cases per configuration, including aliases and callback changes.
The sole original caller's complete 262-byte private object supports static binding checks and receives no production-source credit.
Independent review supports the new-body credit and inventory increase.

Physics converts six complete reset and restore methods with 54 native bytes across three existing value units.
They retain raw BYTE or DWORD transfers and return the complete captured destination pointer.
Six declarations and the existing table symbols change to preserve that full result.
All six Release bodies match native bytes. Other value methods and the real restore-defaults consumer remain unchanged.
Known exports and table slots are recorded without invented dynamic caller closure.

Networking converts four complete stream lifetime methods with 104 native bytes.
They preserve constructor home-read order, detachment, the genuine free helper's raw EAX, and the late deleting flag.
Checks pass 2,464 cases per method and configuration, including aliases, callback changes, and exception prefixes.
Existing stream providers, the finalizer, and the actual worker remain unchanged.
Private constructor alignment and the compiler-specific raw-return view remain explicit limits.

Fifty-eight final private C++ object snapshots and six MASM snapshots pass their checks.
Independent reviews cover all five groups and their relevant native spans, current objects, callers, exports, imports, or table bindings.
Header changes cover the new query and six transfer declarations. Build policies remain unchanged.
Unneeded private compiler databases were removed. Required evidence remains local.

Checks retain their stated ABI, valid-storage, backend, private-frame, incidental-state, fault, concurrency, and dynamic-caller limits.
No shared build, link, original execution, recovered-function execution, upload, or commit enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/crt-leaves-readable-v1/batch-evidence.json`.

### Bounded copy, column traversal, and stream finalization

Ten existing providers now use C++, covering 1,111 native bytes.
No native provider or storage owner was added. The source inventory remains unchanged.

Core converts the complete 254-byte bounded string copy.
It retains count-first capture, two ordered DWORD reads, original masking, forward overlap, padding widths, and the late destination-home return.
Static comparisons pass 4,193 completed cases and sixteen large-count prefix projections per configuration.
All 109 native instructions are reached. Four Release instructions are range-unreachable because the byte tail has fewer than four bytes.

The native audit decodes 682 direct sites across 360 regions, with explicit immediate register and status checks.
Private frames, synthetic page mapping, large-prefix completion, and full transitive caller closure remain unqualified.

Graphics converts the texture graph, factory, and initializer with 157 native bytes.
The graph retains inherited query EDX, late registration-table EDX, and full cached, created, or null pointer returns.
Checks pass 673 completed cases and 83 exception prefixes per configuration.
The accepted texture-copy code remains unchanged.
The existing descriptor table also receives native read-only protection while retaining its eight words, type, and symbol.
The base copy stays native because one caller retains its incoming EAX bits.

Menus converts column traversal and its two iterator providers with 263 native bytes.
It preserves returned-cell reads, captured sentinel, packed payload modes, signed bounds, wrapping arithmetic, and the late x home.
Composed checks pass 2,101 hit cases and twelve cases per iterator per configuration.
Physics converts two typed profile constructors with 134 native bytes.
They preserve six captured homes, genuine base construction, late destination capture, table publication, raw initial values, and full receiver returns.
Checks pass 360 cases per constructor and configuration, with existing exports and tables recorded without invented dynamic callers.

Networking converts the complete 303-byte stream finalizer.
It retains prefix widths, ordered public-home reuse, constructor packets, genuine atomic import, ownership transfer, and full output-pointer return.
Its unwind-only guard reads the late allocation home and preserves allocation-versus-constructor cleanup state.
The guard uses no catch handler or new noexcept promise.
Static checks pass 6,096 cases per configuration, including callback changes, aliases, and exception prefixes.
Existing stream, result, and worker code remains unchanged.

Fifty-eight final private C++ object snapshots and four MASM snapshots pass their checks.
Independent reviews cover all five conversion groups and their relevant native spans, current objects, callers, imports, or table bindings.
Headers and build policies remain unchanged. Required evidence remains local.
Unneeded private compiler databases and redundant diagnostic windows were removed.

The checks retain their stated ABI, valid-storage, backend, private-frame, register, fault, concurrency, and dynamic-caller limits.
No shared build, link, original execution, recovered-function execution, upload, or commit enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/bounded-copy-readable-v1/batch-evidence.json`.

### Background service, texture copy, and result lifetime

Fourteen existing providers now use C++, covering 983 native bytes.
No function or storage owner was added. The source inventory remains unchanged.

Core converts initialization, lazy acquisition, snapshot storage, and car publication with 227 native bytes.
Initialization preserves its ordered BYTE and DWORD stores and leaves both trailing snapshot words untouched.
Acquisition retains full allocation status, the genuine initializer, and final global publication.
The car publisher retains unsigned search, the original key home, its observed EDX packet, and full returned-cell use.
Static checks cover 12 initializer, 102 acquisition, seven snapshot, and 520 publisher cases per configuration.
The allocator's initial private output word and the unresolved global owner remain explicit limits.

Graphics converts the complete 310-byte texture descriptor copy.
It preserves the two exposed argument homes, raw result BYTE, inherited base-copy EDX, filename EDX, and genuine cleanup calls.
The canonical return declaration changes from bool to an unsigned BYTE to retain callback-written noncanonical results.
Static checks pass 872 cases per configuration and reach every native and current instruction.
Retained caller and base schedules account for direct-thunk calls lowered to calls through the same import slot.
That comparison gives no raw byte-identity credit across the different encodings.

Menus converts two complete vertical metrics providers with 190 native bytes.
Their integer calculations retain signed WORD maxima, raw DWORD defaults, duplicate character reads, and the full character argument carrier.
Checks pass 288 cases per body and configuration.
Physics converts three Boolean formatters with 131 native bytes.
They preserve capacity gates, raw BYTE values, field and output-home order, native formatting, and full pointer returns.
Checks pass 480 cases per formatter and configuration, with existing exports, table slots, and serializer bindings.

Networking converts four result lifetime methods with 125 native bytes. The existing result unit now uses C++ throughout.

The base destructor retains the genuine free helper's full raw EAX through a local typed view of its existing symbol.
Deleting wrappers read the original flag BYTE after destruction and return the complete receiver.
Static checks pass 3,072 cases per method and configuration, including callback changes and exception prefixes.
The typed return view requires the recorded x86 compiler behavior and another check before compiler upgrades.
Earlier constructors, unwind cleanup, and stream caller code remain unchanged.

Forty-eight final private C++ object snapshots and two MASM snapshots pass their checks.
Independent reviews cover all five conversion groups and their relevant callers, exports, or table bindings.
Only the texture-copy return declaration changes. Build policies remain unchanged.
Seventeen unneeded private compiler databases were removed. Required evidence and the unconverted window setter's hidden-register finding remain local.

Checks retain normal ABI, valid-storage, allocator, formatter, private-frame, incidental-register, fault, concurrency, and computed-caller limits.
No shared build, link, original execution, recovered-function execution, upload, or commit enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/background-service-readable-v1/batch-evidence.json`.

### Texture binding, background-car insertion, and result construction

Six existing providers now use C++, covering 1,421 native bytes.
No function or storage owner was added. The source inventory remains unchanged.

Core converts the complete 534-byte background-car tree insertion.
It retains the genuine allocator packet, late public homes, unsigned search, ordered rotations, count update, and complete output-pointer return.
Its complete 97-byte publishing caller remains identical to native bytes after relocation.
Static comparison passes 4,453 cases per configuration and reaches every native and current instruction.
Two explicit topology probes test relink alternatives without a concurrency claim.

Graphics converts the complete 583-byte texture-binding frontend.
Lookup and allocation use the original image home, while both insertion calls use the original flags home as their output cell.
The early image capture, raw flag widths, callback order, process gates, and failure cleanup remain intact.
Static checks cover 3,530 completed-return cases per configuration and one null-payload prefix ending before the invalid table read.
That prefix gives no successful-return or physical fault-context credit.

Menus converts the 55-byte resource hit test, preserving visibility gating, ordered coordinate reads, inclusive signed bounds, and full DWORD results.
Physics converts the 59-byte Boolean profile initializer, retaining original home capture order and the late destination pointer before raw BYTE publication.
Their static checks pass 1,200 and 162 cases per configuration.
Existing callers, exports, and table bindings receive checks without new owner credit or invented dynamic caller closure.

Networking converts two complete result constructors with 190 native bytes.
They preserve raw mode bytes, field publication, forward copying, argument capture, full receiver returns, and the owned wrapper's observed EDX packet.
The allocating path retains the native table-only cleanup during exception unwinding.
Static checks cover 3,850 base cases and 256 owned cases per configuration, with separate checks for cleanup metadata and actions.
Exception registration layouts and runtime internals remain unqualified.

Fifty-two final private C++ object snapshots and two MASM snapshots pass their checks.
Independent reviews cover all five conversion groups and their relevant native spans, current objects, callers, or table bindings.
Headers and build policies remain unchanged.
Unused private compiler databases, preparation scripts, and a superseded mismatch record were removed.
Required evidence remains local.

Checks retain their normal ABI, valid-storage, backend, and recorded compiler limits.
Private frames, pending packets, incidental state, faults, concurrency, and complete computed caller closure remain unqualified.
No shared build, link, original execution, recovered-function execution, upload, or commit enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/background-car-insert-readable-v1/batch-evidence.json`.

### Uniform samples, cache insertion, and invalidation

Eight existing assembly providers now use C++, covering 794 native bytes.
No function or storage owner was added. The source inventory remains unchanged.

Core converts the 35-byte uniform sampler and 22-byte scaled normal wrapper.
The uniform sampler preserves the integer mask, argument-home write, signed reload, and extended precision multiplication.
The scaled wrapper retains the genuine normal sampler and reads scale and mean after that call.
Actual composed normal calls require four free x87 stack slots. The isolated arithmetic check does not widen that limit.

Graphics converts the complete 568-byte cache insertion, including allocation failure, comparisons, rotations, recoloring, count, and output publication.
The complete 583-byte binding caller still matches native bytes and retains both insertion calls.
Menus converts three invalidation providers with 47 native bytes.
Their full pointer returns also required a declaration correction and a direct return in the existing overlay caller.
That caller correction receives no additional complete-body credit.

Physics converts the 69-byte Boolean profile setter, retaining scanner output in the original input home and late destination capture.
Networking converts the 53-byte string writer, preserving field reloads after length publication and the complete append result.

Seventy-six new private C++ object snapshots and two MASM snapshots pass their checks.
Four retained core objects, four retained networking objects, and one retained graphics runtime object provide supporting evidence.
Independent reviews check source, native spans, current objects, real callers, and table bindings within their stated limits.
Static traces cover 4,673 graphics cases, 96 cases per menu body, 1,440 physics cases, and 2,208 networking cases per configuration.
Core uses symbolic integer and floating-point operations without a numerical substitute.
Eleven unneeded private compiler databases and two integrated probe files were removed.

Only the uniform unit receives a new compiler rule. The existing session math unit also contains the scaled normal wrapper.
Private frames, incidental state, faults, concurrency, and complete dynamic or backend closure remain unqualified.
No shared build, link, original execution, recovered-function execution, or upload enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/session-normal-readable-v1/batch-evidence.json`.

### Random state, texture lookup, and profile initialization

Core converts the 32-byte seed function and 57-byte integer random generator to C++.
Two source-specific Clang rules keep EDX intact for the native normal sampler and avoid introducing conditional moves.
Their unsigned state transitions match every seed word and index class. The genuine uniform and normal helpers retain their native bytes.
The caller audit covers 203 decoded sites in 70 anchored regions, with explicit limits for incidental registers and dynamic callers.

Graphics converts the complete 267-byte texture lookup, retaining the public name home as the search-output cell.
It keeps output publication, late callback-slot and flag reads, repeated texture reloads, signed count gates, and full refresh results.
Menus converts the complete 35-byte registry attachment, preserving the two getter calls, captured resource, and Boolean result.
Physics converts two complete profile initializers with 118 bytes, preserving captured base arguments and the late destination-home read.
Networking converts three scalar writers and their width dispatcher with 104 bytes, retaining actual source homes and full DWORD returns.

These ten existing assembly providers cover 613 native bytes. No function or storage owner was added.
The last accepted source inventory remains unchanged.
Private Debug and Release objects and independent reviews cover every conversion group and its actual callers, exports, or table bindings.
Only the two random-state units receive new compiler rules. The earlier extended-precision rule and other source policies remain unchanged.

Graphics checks 1,832 static cases per configuration. Menus checks 108 attachment cases per configuration.
Each physics initializer checks 162 cases per configuration. Each scalar writer checks 240 cases, and the dispatcher checks 2,768 per configuration.
The dispatcher retains a full DWORD selector read before using its low byte and preserves the native word-branch EDX packet.
The random-state proof uses symbolic seed words and the exact recurrence modulo `2^32`, without a numerical substitute.

Fourteen unneeded private compiler database files were removed.
Obsolete local probes and diagnostics were also removed. Required evidence remains local.

Checks retain their normal calling-convention, valid-storage, backend, and compiler limits.
Private frames, argument residence, incidental registers, faults, concurrency, and complete computed caller closure remain unqualified.
No shared project build, link, original execution, recovered-function execution, or upload enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/random-state-readable-v1/batch-evidence.json`.

### Session response, registry insertion, and stream append

Core converts the complete 54-byte session response to C++ with an 80-bit ST0 result.
The existing Clang object now supplies response and polynomial functions. Its normal MSVC source-list entry is removed.
An opaque call retains the polynomial argument that a direct-call compiler probe omitted.
The actual code keeps all 18 arithmetic operations with the genuine polynomial callee and the required 32-bit rounding store.

Graphics converts the key initializer, disposer, and deleting destructor, covering 84 native bytes.
The destructor retains a local optimization guard for its late public flag read.
Menus converts the complete 249-byte registry insertion function, retaining signed ordering, callback reads, and late count reloads.
Physics converts two integer profile setters with 108 bytes, retaining native formats, captured destinations, scan-result gates, and late BYTE flags.
Networking converts the complete 59-byte append function, retaining captured counts, forward overlapping copies, and the final length reload.

These eight existing assembly providers cover 554 native bytes. No function or storage owner was added.
The last accepted source inventory remains unchanged.
Private Debug and Release objects cover every conversion group. Core reuses eight pinned earlier provider and caller objects.
Independent reviews pass for each conversion group and its actual callers or table bindings.

Core compares raw arithmetic graphs across entry depths zero through six, requiring two free x87 slots.
Graphics checks 256 static cases per provider and configuration. Menus checks 1,923 insertion cases per configuration.
Each physics setter checks 1,050 cases per configuration. Networking checks 1,446 append cases per configuration.
The results retain their stated normal calling conventions, valid-storage conditions, backend summaries, and floating-point limits.

Nine unneeded private compiler database files and two integrated core probe files were removed. Required evidence remains local.
Private frames, argument residence, FPU metadata and status, incidental registers, faults, concurrency, and complete computed caller closure remain unqualified.
No shared project build, link, original execution, recovered-function execution, or upload enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/session-response-readable-v1/batch-evidence.json`.

### Extended polynomial, stream growth, and resource helpers

Core converts the complete 29-byte session polynomial and retains its 80-bit accumulator in ST0.
An isolated installed-Clang rule produces its object. The existing response provider remains unchanged under MSVC.
The actual object retains the native nine arithmetic operations, raw operand order, and one-slot x87 requirement.
Native caller continuations discard or overwrite the changed incidental EAX residue before use.

Graphics converts the complete 88-byte memory fill and 43-byte bounded text-length providers.
Menus converts the complete 39-byte resource binder, retaining insertion results and the callback's late function-cell read.
Physics converts two parsed-value formatters with 82 bytes, retaining current-value reads, captured output pointers, and native formats.
Networking converts the complete 91-byte stream-growth provider, retaining forward DWORD/BYTE copies and late public reads around allocation and deletion.

These seven existing assembly providers cover 372 native bytes. No function or storage owner was added.
The last accepted inventory count remains unchanged. Private Debug and Release objects and independent reviews cover every conversion group.
The compiler rule adds an installed Clang requirement for one polynomial object. All existing source policies remain unchanged.

Graphics checks 1,183 fill cases and 960 text-length cases per configuration.
Menus checks 96 binder cases per configuration. Each parsed formatter checks 525 cases per configuration.
Networking checks 719 growth cases per configuration, including aliases, late public argument changes, and wrapped sizes.
Core compares arithmetic operand graphs across all eight valid x87 entry depths without a host numerical approximation.

Checks retain their stated calling-convention, valid-storage, backend, and floating-point limits.
Private frames, FPU metadata, fault context, incidental registers, flags, concurrency, and complete computed caller closure remain unqualified.
No shared project build, link, original execution, recovered-function execution, or upload enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/x87-source-probe-v1/batch-evidence.json`.

### Protected getters, registry binding, and default formatting

Core converts the 38-byte integer getter and 46-byte float getter, retaining their public read and lock order.
The float getter now declares its native ST0 result. Seventeen assembly symbol references use that declaration directly.

Graphics converts the complete 208-byte locale-aware name comparator, including its raw DWORD state and signed writer-count gate.
Menus converts the complete 115-byte registry identity binder, retaining callback reloads and the late count read after appending.
Physics converts two saved-default formatters with 82 bytes, retaining native `%d` and `%ld` formats.
Networking converts three reader wrappers with 31 bytes, including pointer upper bits in byte and word results.

These nine existing assembly providers cover 520 native bytes. No function or storage owner was added.
All production work uses existing source units. The last accepted inventory count remains unchanged.
Private Debug/Release compilation and independent reviews cover every conversion group, actual callers, and existing table or import bindings.
The getter's assembly caller code stays unchanged after direct symbol substitution, with debug metadata excluded.

Core checks 864 integer and 3,456 float getter traces per configuration, plus four private result-word epoch cases.
The float getter emits one late `FLD32` and preserves earlier x87 entries when one stack slot is available.
Release moves the integer XOR after unlocking, using the same two pre-unlock words.
Two native scratch pushes are overwritten before their values can be read on the successful path.

The comparator passes 1,120 static cases per configuration. Registry binding passes 578 cases per configuration, including a count-cell overwrite.
Each default formatter passes 525 cases per configuration. Reader proof covers every pointer and payload bit in all six emitted variants.
One getter unit receives the required IA32 and precise floating-point policy. All earlier source policies remain unchanged.

Five unneeded core compiler PDB files were removed. Required objects and evidence remain local.
Normal calling conventions, valid storage, backend summaries, and the stated x87 limits still bound these results.
Private frames, argument residence, FPU metadata, fault context, flags, concurrency, and complete dynamic caller closure remain unqualified.
No shared project build, link, original execution, recovered-function execution, or upload enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/protected-value-getters-readable-v1/batch-evidence.json`.

### Session construction, storage, and value formatting

Core converts the complete session-engine constructor and its two initializer wrappers, covering 771 native bytes.
The constructor retains its actual public argument word, record initialization order, six setters, and complete receiver return.
Graphics converts the complete 203-byte lowercase provider. Menus converts the 39-byte primary-registry cleanup provider.
Physics converts two value formatters with 86 bytes, retaining the native signed `%ld` format for the unsigned profile.
Networking converts the complete 476-byte protected-float setter.

These eight existing assembly providers cover 1,575 native bytes. No function or storage owner was added.
All production work uses existing source units. The last accepted inventory count remains unchanged.

Core also corrects one shared clock test at three native sites in the session-begin function.
Networking corrects two more captured-clock tests. These narrow fixes receive no complete-function recovery credit.

Private Debug/Release compilation covers current providers, baselines, callers, import boundaries, and existing virtual tables.
Independent reviews cover every conversion group and the narrow clock fixes.
Core compares 64 complete constructor traces per configuration. Networking compares 3,072 setter traces per configuration.

The constructor emits three direct x87 result discards. The setter emits one late `FLD32` after unlocking.
The setter's existing unit now uses IA32 and precise floating-point options. Other source policies remain unchanged.

The third constructor discard moves before one public argument store. Exact FPU-event timing remains unqualified.
Checks retain their normal calling-convention, empty x87, masked-exception, valid-storage, and opaque-backend limits.
Private frames, FPU metadata, arbitrary callback behavior, faults, flags, concurrency, and full runtime compatibility remain unqualified.

Five unneeded core compiler PDB files were removed. Required objects and evidence remain local.
No shared project build, link, original execution, recovered-function execution, or upload enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/session-engine-initialize-readable-v1/batch-evidence.json`.

### Integer storage, character classification, and profile comparisons

Core converts the complete 453-byte protected-integer setter and corrects its fault loop's extra global reads.
Networking converts the complete 88-byte XOR provider and declares its full pointer result.
Both assembly units now reference the corrected symbol directly.
Graphics converts the 117-byte character classifier and nine-byte error-pointer wrapper.
Menus converts the complete 115-byte child-registry removal provider, including its native missing-child path.
Physics converts three integer or byte comparisons with 54 bytes total.

These eight existing spans cover 836 native bytes. No function or storage owner was added.
The last accepted inventory count remains unchanged. All production work uses existing source units.
Private Debug/Release compilation covers actual providers, baselines, callers, import bindings, and existing virtual tables.

Independent reviews cover each conversion group. Source, native spans, current objects, and dependency bindings remain pinned in local evidence.

Core checks 1,024 ordered static cases per configuration and a regression for the prior fault-loop reads.
Networking checks complete overlap cases and bounded large-count prefixes, with a separate argument for the complete return value.
Menus retains the native search-miss behavior. Its abstract memory boundaries do not prove OS fault behavior.
Physics retains raw byte equality and complete DWORD results, without floating-point arithmetic.

Five unneeded core compiler PDB files were removed. Required objects and evidence remain local.

Checks assume normal calling conventions and the stated backend contracts.
Complete game replacements, private stack identity, exact clock timing, arbitrary callback behavior, faults, flags, and concurrency remain unqualified.
No shared project build, link, original execution, recovered-function execution, or upload enters this batch.
The complete game remains unrecovered.

Evidence is recorded in `.local/core/protected-integer-store-readable-v1/batch-evidence.json`.

### Session cleanup, locale conversion, and registry disposal

Core converts both session-engine cleanup callbacks and four startup or exit-registration wrappers, covering 1,112 native bytes.
The callbacks keep their ordered cell releases, lock deletes, late field reads, and final base cleanup.
The four startup and registration wrappers preserve the complete CRT result.
Graphics converts both locale-uppercase providers, covering 315 bytes, including their public argument writes and eight-word mapper call.
Menus converts the 172-byte registry disposal provider. Physics converts the complete 72-byte RTS profile initializer.

These ten existing spans cover 1,671 native bytes. No function or storage owner was added.
All production changes use existing source units. The last accepted inventory count remains unchanged.
Thirty-four private C++ compilations and two private table assemblies pass across Debug and Release.
Independent reviews cover each conversion group. Current objects, original spans, source files, and dependency bindings remain pinned in local evidence.
Menus checks 336 static cases per configuration. Physics checks 150 callback and overlap cases per configuration.

The menus audit verifies default and known installed memory predicates under normal no-argument WinAPI contracts.
Saved or external register-dependent predicates and indirect writers remain outside that claim.
Complete startup-table owners, engine storage extents, backend behavior, private stack residence, faults, concurrency, and runtime compatibility remain unqualified.
No shared project build, link, original execution, recovered-function execution, or upload enters this batch.
The complete game remains unrecovered.

Four unneeded core compiler PDB files were removed. Required objects and evidence remain local.

Evidence is recorded in `.local/core/session-engine-lifetime-readable-v1/batch-evidence.json`.

### Integer-pool contracts, parsing, and relocation

Core converts integer-pool allocation and release to C++ atomics and corrects the existing initializer's result, covering 548 native bytes.
Release now reloads its overwritten public pointer word and returns the captured atomic address.
Graphics converts the integer-parser core and entry with 540 bytes. Menus converts the 117-byte registry-geometry refresh provider.
Physics converts the 77-byte RTS profile constructor. Networking converts the complete 634-byte protected-cell relocation provider.

The changed spans cover 1,916 native bytes across eight existing functions.
Seven assembly providers now use C++. The existing C++ pool initializer also returns its native result.
The release provider's corrected return is included in its conversion. No function or storage owner was added.
All production work uses existing source units.

Private Debug/Release provider, baseline, actual-caller, and dependency compilation passes across all five areas.
Core checks all five actual caller units and preserves the key-refill body and equivalent helper bindings.
Independent reviews cover the pool contracts, parser, geometry refresh, RTS constructor, and relocation.
The RTS review binds the complete registration provider and genuine Main import alias.
The relocation review checks 63 full-pointer consumers within catalog-anchored native regions.

Seven unbound core compiler PDB files were removed. Required private objects and evidence remain local.
No shared project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Untranslated providers, complete storage extents, geometry dependencies, and complete game replacements remain unfinished.
Private frames, argument-slot residence, fault context, incidental machine state, backend behavior, concurrency, and runtime compatibility remain unqualified.

Evidence is recorded in `.local/core/integer-pool-readable-v1/batch-evidence.json`.

### Protected records, registry creation, and formatters

Core converts both protected-record initializers, covering 1,128 native bytes, and replaces their shared assembly atomics with compiler intrinsics.
The initializers retain their own allocation epochs, captured clock target, raw check writes, lock-entry words, and receiver returns.
Graphics converts the 128-byte substring provider. Menus converts the 230-byte child-registry creator and preserves its public height-word reuse.
Physics converts three formatting methods with 140 bytes. Networking converts the 226-byte protected-storage startup provider.

Eight existing bodies now use C++, covering 1,852 native bytes. This batch adds no function or storage owner.
All production work uses existing source units. Shared helpers receive no native-function credit.

Forty-eight core compilations cover both baselines, all 20 shared-header consumers, and additional actual callers.
Other consumers receive compilation evidence without new native fidelity credit. Twenty-four unbound compiler PDB files were removed.

Private Debug/Release compilation and bounded static checks pass across all five areas.
Independent reviews cover both core initializers and atomic variants, the registry creator, the formatting methods, and storage startup.
The formatter proof retains exact FLOAT32 promotion and its native double argument packet under the documented masked-x87 boundary.
Networking retains its void declaration after inspecting all eight original direct callers and their next EAX definition.

No shared project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Untranslated providers, complete storage extents, geometry dependencies, and complete game replacements remain unfinished.
Private frames, argument-slot residence, fault context, FPU metadata and status, incidental machine state, backend behavior, concurrency, and runtime compatibility remain unqualified.
That checkpoint's evidence is recorded in `.local/core/protected-record-initialize-readable-v1/batch-evidence.json`.

### Clock requests, heap selection, and protected-context cleanup

Core converts clock restart and both phase requests in the existing clock unit, covering 122 native bytes.
The phase requests now retain their complete native three and two return words.
Graphics converts heap selection and its bounded prefix comparator with 384 bytes.
Menus converts the 185-byte child-registry initializer, preserving argument-read epochs and all eight coordinate snapshots.
Physics converts the 59-byte coefficient-profile initializer. Networking converts the complete 683-byte protected-context cleanup.

Eight existing bodies now use C++, covering 1,433 native bytes. This batch adds no function or storage owner.
The networking helper preserves the cleanup's own scan, retry, insertion, and release order across all three cell returns.
It receives no native-function credit.
All production changes use existing source units. Unbound core compiler files and duplicate caller listings were removed.

Private Debug/Release provider, baseline, actual-caller, and relevant setter compilation passes.
Core compares 1,872 bounded native and emitted traces, including both native setter contracts.
Its five earlier typed functions retain their bytes and bindings.
Independent reviews cover the clock requests, menu initializer, networking cleanup, and physics conversion proof.

The physics proof covers every FLOAT32 value through exact binary64 promotion, including signed zeros, subnormals, and NaN quieting and payloads.
It assumes an empty x87 stack, masked exceptions, no pending unmasked exception, and valid precision and rounding modes.
The unit now has explicit IA32 and strict-FP source options.
That policy changes emitted code for three existing Release methods. Separate comparisons record those changes without additional recovery credit.

No shared project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Untranslated providers, complete storage extents, geometry dependencies, and complete game replacements remain unfinished.
Private frames, fault context, FPU metadata and status, incidental machine state, backend behavior, concurrency, and runtime compatibility remain unqualified.
That checkpoint's evidence is recorded in `.local/core/session-clock-requests-readable-v1/batch-evidence.json`.

### Session requests and connected startup conversions

Core converts the idle-context query and clock-resume request to readable C++ in the existing request unit.
Their complete native bodies cover 204 bytes and preserve cursor reloads, call order, wrapped arithmetic, and all 48 auxiliary updates.
The idle query retains its complete zero-or-one result independently of the iterator result.

Graphics converts the heap initializer and linker-version reader with 138 native bytes.
Menus converts four forwarding and notification methods with 46 bytes. Its dispatch unit now contains no assembly.
Physics converts the 54-byte coefficient-profile parser, including raw flag handling, late argument reads, and the complete return word.

Networking converts the 314-byte protected-context initializer, including its own atomic allocator scan and the observed lock-call argument packet.
Ten existing bodies now use C++, covering 756 native bytes. This batch adds no function or storage owner.

Private Debug/Release provider and actual-caller compilation passes. Menus also checks Debug runtime instrumentation.
Core compares 2,388 bounded native and emitted traces, including cursor mutation and tick/index boundaries.
Physics checks 2,304 raw-return combinations and the actual profile table and virtual caller.
Independent reviews cover the core request functions and protected-context producer.

No shared project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Untranslated providers, complete storage extents, geometry dependencies, and complete game replacements remain unfinished.
Private frames, fault context, incidental machine state, backend behavior, concurrency, and runtime compatibility remain unqualified.
That checkpoint's evidence is recorded in `.local/core/session-context-requests-readable-v1/batch-evidence.json`.

### Contact-model preparation and connected lifecycle conversions

Core adds the complete 312-byte contact-model preparation callback at `005B22B0` as readable C++.
It preserves early return words, late payload capture, repeated model reads, protected decoding, force writes, and the actual shared transform.
The ordered FP proof permits one lossless binary64 factor spill. The response retains its seven-operation native sequence.
Independent source, native, and emitted-code review found no defect under the stated x87 assumptions.

Graphics converts two lock lifecycle functions with 149 native bytes.
Physics converts three flagger cleanup providers with 483 bytes.
Menus converts move and enable/disable dispatch with 95 bytes, and corrects two existing five-byte forwarding returns.
Networking converts the 168-byte protected-pool initializer and its complete return declaration.
This batch covers 1,217 native code bytes: one new body, nine assembly conversions, and two forwarding-return corrections.

Actual private Debug/Release compilation and bounded static checks pass across all five areas.
The session-step unit's fourteen earlier typed functions retain their emitted bytes and bindings.
Physics checks 2,624 ordered cleanup traces and real caller return use.
Menus checks overlapping-coordinate reads, flag snapshots, canonical table bindings, and full returns through Debug runtime checks.
All eight networking caller units compile after the declaration correction. Its existing shadow warning is suppressed only in that private caller check.

No shared project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Untranslated providers, complete storage extents, geometry dependencies, and complete game replacements remain unfinished.
Private frames, fault context, FPU status and metadata, exception unwinding, backend behavior, concurrency, and runtime compatibility remain unqualified.
That checkpoint's evidence is recorded in `.local/core/contact-model-prepare-readable-v1/batch-evidence.json`.

### Session contact driver and connected provider conversions

Core adds four source bodies covering 319 native bytes and 74 instructions in the existing session-step unit.
They supply the session contact driver, its limit getter, and two callback adapters.
The driver retains its live state checks, signed comparisons, phase writes, and final tail jump in both configurations.
The adapters forward raw FLOAT words without extra floating-point instructions.

Actual and baseline Debug/Release compilation passes. Ten earlier typed functions retain their emitted behavior and bindings.
Static native and emitted traces match across 512 cases. Independent instruction and COFF review found no defect.
Untranslated stages, callbacks, math kernels, and state owners remain explicit dependencies.

Graphics converts three heap-retry providers with 89 native bytes.
Physics converts the complete track-path file loader with 511 bytes, including argument replacement and partial cleanup paths.
Menus converts the 272-byte view-object initializer, including its live public-word reuse and late callback gates.
Networking converts the 224-byte protected-cell return provider, preserving signed retries, atomic operations, and its complete return address.
This batch covers 1,415 native code bytes: four new bodies and six existing-body conversions, without new storage.

Private compilation and bounded static checks pass across all five areas.
All nine production networking caller units compile in both configurations after the return declaration correction.
The menus initializer also passes an independent source and native review with current object-listing checks.

No shared project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Untranslated providers, complete storage extents, geometry dependencies, and complete game replacements remain unfinished.
Private frames, fault context, exception unwinding, backend behavior, concurrency, and runtime compatibility remain unqualified.
That checkpoint's evidence is recorded in `.local/core/session-contact-driver-readable-v1/batch-evidence.json`.

### Bank dispatch storage and connected provider conversions

The bank startup unit now owns the observed 36-byte dispatch window at `006F611C..006F613F`.
Eight direct function relocations bind to the canonical providers. The following raw zero retains no assigned semantic role.
The constructor and destructor publish this source-owned address without dynamic initialization or added CRT registration.

All nine affected and provider units compile in both configurations. Independent review checks all 18 objects and both actual publication instructions.
The complete semantic table boundary remains unresolved.

Graphics converts the 118-byte locale-lock pair while retaining allocation, recursive locking, and native Windows calls.
Physics converts the 354-byte scratch initializer with ordered buffer writes, callback reloads, and allocation-result handling.
Networking converts the 156-byte protected-cell allocator with its actual atomic-result test and complete pointer return.
Menus converts disposal and its deleting wrapper with 115 native bytes.
These six existing-body conversions cover 743 native code bytes. The dispatch definition adds 36 native data bytes and no function body.

Private Debug/Release compilation and bounded static checks pass across all five areas.
Physics retains the native memory order and proves its sole direct caller overwrites incidental return bits.
The menus direct-call and tail-call audit finds no consumed disposal return bits. Computed and external callers remain unproved.
Networking checks all 52 native call sites and compiles four actual caller units alongside the provider.

The next geometry investigation records the native FLOAT angle round and single combined trig instruction.
Three private C++ patterns emit separate trig instructions. They receive no recovery credit and do not enter production source.
That bounded result does not exclude other C++ patterns.

No shared project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Complete table boundaries, pool owners, geometry dependencies, and complete game replacements remain unfinished.
Private frames, fault context, exception unwinding, backend behavior, concurrency, and runtime compatibility remain unqualified.
That checkpoint's source and private-object evidence is recorded in `.local/core/bank-dispatch-storage-v1/batch-evidence.json`.

### Contact preparation and connected cleanup providers

Core preparation at `00578A60` adds 826 native bytes and 258 instructions as readable C++.
It retains five category scans, endpoint activation, recursive argument values, and a queue cursor shared by two expansion rounds.
Independent source, native, and emitted-code review found no defect.
All 21 earlier address-associated providers retain identical emitted bytes and symbolic relocations in both private configurations.

Graphics converts the 126-byte exit-list append provider and both nine-byte lock wrappers.
Physics converts three connected track-path cleanup providers with 454 native bytes.
Networking converts the 50-byte previous-record lookup while retaining conditional reads and unsigned wrap.
Menus converts the 167-byte base view initializer, including seven public reads and 24 ordered receiver stores.
This batch covers 1,641 native bytes: one new core body and eight existing-body conversions, without a new storage owner.

Private Debug/Release compilation and bounded static checks pass across all five areas.
The core check compares native address arithmetic and preserves full return words.
The menus check compares memory addresses, widths, and read stages. It does not prove all arithmetic values.

The physics check compares ordered cleanup events with opaque callback summaries. It does not execute an allocator or callback.
All eleven native direct call sites discard or overwrite the three cleanup providers' incidental return bits before use.
The graphics and networking checks retain their native return and conditional-read contracts.

No shared project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Complete table boundaries, pool owners, geometry dependencies, and complete game replacements remain unfinished.
Private frames, fault context, exception unwinding, backend behavior, and runtime compatibility remain unqualified.
That checkpoint's source and private-object evidence is recorded in `.local/core/contact-preparation-readable-v1/batch-evidence.json`.

### Contact traversal, expansion, and connected conversions

Two core providers add 890 native bytes and 277 instructions as readable C++.
Traversal at `00578140` preserves recursive argument values, activation gates, callback reloads, and complete return words.
Expansion at `00578F80` retains live count and end reads, link orientation, queue publication, and ordered floating-point calculations.
Private Debug/Release compilation and independent source, native, and emitted-code review pass.

Graphics converts two cache allocator providers with 59 native bytes.
Physics converts two auxiliary model initializers with 71 bytes and checks all eight direct caller units in both configurations.
Networking converts the 34-byte protocol stream reset. Its constructor remains assembly because the attempted conversion changed call alignment.
Menus converts the 60-byte view resource initializer while retaining both pointer reads after base construction.
This batch covers 1,114 native bytes: two new bodies and six existing-body conversions, without a new storage owner.

All five areas pass private compilation and bounded static checks.
No shared project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Preparation at `00578A60`, complete tables, pool owners, and complete game replacements remain unfinished.
Private frames, fault context, exception unwinding, callbacks, and runtime compatibility remain unqualified.
That checkpoint's evidence is recorded in `.local/core/contact-traversal-expansion-readable-v1/batch-evidence.json`.

### Contact-bank dependencies and connected provider conversions

Eleven additional contact-bank providers add 456 native bytes and 168 instructions as readable C++.
They cover payload validation, contact query, iterator construction, active-model linking, and queue publication.
The predicate preserves the native return bits outside AL. The query retains its two distinct model-read routes.
Head and count reads retain their native order when storage overlaps.

Both private configurations and independent source and emitted-code review pass. Eight earlier providers retain identical emitted bodies.

Graphics converts node allocation and initialization with 59 native bytes. Existing insertion and copy bodies remain unchanged.
Physics converts two model-record lookup methods with 46 bytes and proves their address calculations for every DWORD index.
Networking converts reader construction and reset with 56 bytes, preserving argument captures, write widths, and complete return words.
Menus converts the sixty-byte resource initializer and retains its public-pointer reloads after base construction.
Together, these changes cover 677 native bytes in existing source units without a new storage owner.

Private Debug/Release compilation and static checks pass across all five areas.
Networking suppresses only existing address-label and manual exception-handler warnings during its stricter private compilation.
No project archive, executable, or DLL build enters this batch. No original or recovered function runs.
The bank preparation method, further traversal dependencies, complete tables, pool owners, and complete game replacements remain unfinished.
Private frames, fault context, exception unwinding, callbacks, and runtime compatibility remain unqualified.

That checkpoint's source and private-object hashes are recorded in `.local/core/contact-bank-dependencies-readable-v1/batch-evidence.json`.

### Shared vector transforms and connected lifecycle conversions

Main `005F6D20` and `005F6DC0` now use readable C++ for 281 native bytes and 109 instructions.
The in-place voice kernel retains the native Y, Z, X calculation and final X, Y, Z stores without intermediate spills.
All three arithmetic paths retain their original ordered operand roles and memory epochs in both compiled configurations.
Canonical declarations retain the complete EAX returns, including the listener's raw first-word result on exact input aliasing.
The core frame caller now consumes the canonical return directly.

Fourteen provider and caller source units pass 28 private compilations.
Independent source and emitted-code review confirms alias selection, arithmetic, copy order, and return behavior.
The unchanged assertion fixture suppresses its existing unused-variable warning during the stricter compilation.
The shared arithmetic helper receives no recovered-function credit.

Graphics converts two texture-record copies with 89 native bytes and retains the setter's emitted body unchanged.
Physics converts the 199-byte track-startup operation, including all failure unwinds and late public-word reads.
Networking converts snapshot class-name and delete methods with 38 bytes and retains their actual table bindings.
Menus converts the remaining seventeen-byte child invalidation method. Its existing source unit now contains no assembly bodies.
The batch converts eight existing bodies with 624 native bytes and adds no storage owner or source unit.

Private Debug/Release compilation and static checks pass.
No project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Private frames, fault context, floating-point metadata, callback execution, startup, and full game compatibility remain unqualified.

Current source and private-object hashes match `.local/menus/shared-vector-readable-v1/batch-evidence.json`.
Redundant pre-integration vector probes are removed. Final native and compiled evidence remains local.

### Matrix composition and connected frame conversions

Main `005F6C90` now has its complete readable C++ matrix-composition body with 143 native bytes and 56 instructions.
It retains the original pointer captures, equality-only scratch selection, nine sequential results, forward copy, and complete return word.
A shared scalar helper retains the native multiply and addition operand order without intermediate spills.
Both production configurations pass exact ordered graph checks for all nine results.
Independent review confirms pointer captures, alias paths, raw copy order, and complete EAX return.
The seven earlier bank providers retain identical emitted bodies.

Seven existing assembly bodies now use readable C++ in their existing source units.
Graphics converts the 84-byte texture-key setter, including allocation through its original public argument word.
Physics converts the 61-byte track-allocation wrapper and retains its captured request and failure cleanup.
Menus converts four child-resource providers with 99 native bytes and preserves coordinate captures across callbacks.
Networking converts the 670-byte snapshot capture with its mixed-width forward copies and actual getter/copy calls.
Together, these changes cover 1,057 native bytes without a new storage owner or source unit.

Private Debug/Release compilation and static checks pass.
The snapshot capture also passes its frame-pointer-omission and native call-alignment checks.
No project archive, executable, or DLL build enters this batch. No original or recovered function runs.
The earlier rejected matrix expressions remain historical evidence and receive no recovery credit.
Private frames, floating-point metadata, callbacks, complete storage ownership, startup, and full game compatibility remain unqualified.

Current source and private-object hashes match `.local/core/contact-matrix-readable-v1/batch-evidence.json`.
The redundant pre-integration matrix prototype folder is removed. Final native and compiled evidence remains local.

### Contact frame and solve recovery

Main `00577FA0` and `00578050` add two complete readable C++ bodies with 358 native bytes.
They retain model reloads, relative transforms, forward DWORD copies, both solve routes, frame publication, and the full return words.
Private Debug/Release compilation, ordered x87 checks, and independent static review pass.
The five previously recovered bank providers retain identical emitted bodies in both configurations.

At that checkpoint, the matrix composition provider at `005F6C90` remained a genuine undefined dependency.
Four private probes fail its ordered arithmetic check. None receives recovery credit.
The later staged implementation supplies the actual matrix body and passes all nine ordered graphs.

Nine existing assembly bodies now use readable C++ in their existing source units.
Graphics converts three cache-key helpers with 77 native bytes.
Its comparator now retains the complete EAX result, and both actual callers still use the low byte.
Physics converts three RTS default-set lifetime providers with 73 bytes.
Networking converts the 242-byte snapshot constructor and retains all 250 stores and both real call epochs.
Menus converts movement and resizing with 206 bytes, including captured coordinates and post-callback bounds reads.

The batch covers 956 native bytes without a new storage owner or source unit.
Private Debug/Release compilation and emitted-code checks pass across all five areas.
No project archive, executable, or DLL build enters this batch. No original or recovered function runs.
Arithmetic checks retain the native operand order and store timing under their recorded admission.
Private frames, callback execution, complete storage ownership, startup, and full game compatibility remain unqualified.
Current source and private-object hashes match `.local/core/contact-frame-solve-readable-v1/batch-evidence.json`.

### Recursive contact update and connected assembly conversions

Main `005778A0` and `00578110` add two complete readable C++ bodies with 408 native bytes.
They retain child allocation, recursive sibling reloads, rejected-child cleanup, leaf transformation, frame publication, and complete return words.
The existing sixteen-byte recycler at `00577AD0` now returns its actual pool descriptor.
Both private builds retain the previous solve and apply loop bodies without emitted changes.

The leaf addition helper retains the native ten-instruction x87 sequence, ordered operands, six reads, and three stores.
It adds no floating-point spill or narrowing store. Its admission requires an empty x87 stack and masked exceptions.
Independent review covers the complete source paths and both compiled configurations.
Frame layouts, floating-point metadata, callback execution, and complete startup remain unqualified.

Eight existing assembly bodies now use readable C++ in their existing source files.
Graphics converts the 93-byte texture-cache search. Physics converts three track-release bodies with 241 bytes.
Menus converts order, hide, and show methods with 77 bytes.
Networking converts the 65-byte recorded-grid initializer and retains its late argument-home reads and signed size calculation.
These changes and the core work cover 900 native bytes without a new storage owner.

Private Debug/Release compilation and static emitted-code checks pass.
One networking caller suppresses its existing shadowed-variable warning during the stricter private compilation.
No project archive, executable, or DLL build enters this batch. No original or recovered function runs.
At that checkpoint, the geometry gatherer, contact frame and solve providers, complete bank tables, and pool owners remained open.
The later frame work supplies both providers. The later composition work supplies their matrix dependency.
Complete executable and DLL replacements remain unfinished.
Current source and private-object hashes match `.local/core/contact-payload-update-readable-v1/batch-evidence.json`.

### Contact solve passes and readable provider conversions

Main `00578DA0` and `00578DE0` add two complete contact-link passes with 98 native bytes.
Both retain the captured wrapped range, fresh link reads after frame callbacks, and full native return values.
The independent physics review covers source and emitted Debug/Release control flow.
The frame, solve, and apply callees remain genuine undefined dependencies.

Ten existing bodies now use readable C++ instead of assembly.
Four gamma accessors contain 38 native bytes. Two material-array initializers contain 86 bytes.
Three menu-disposal providers contain 109 bytes.
The model-interface copy at `005C1AA0` contributes another 281 bytes.

Its chunk loops reload their public counter after each chunk and retain unsigned wrap.
The array stores retain their sparse packed fields. Menu disposal retains registry reloads and late delete-flag reads.

All changes use existing source units and add no storage owner.
Private Debug/Release compilation and static emitted-code checks pass.
The model copy and its recovered caller also compile with frame-pointer omission.
No project archive, executable, or DLL build enters this batch. No original or recovered function runs.
The evidence does not qualify private-frame aliases, fault timing, device behavior, or complete game compatibility.

The geometry gatherer at `005155BA` remains untranslated.
Fresh evidence identifies its 3,636-byte body, 925 instructions, 342 floating-point instructions, and 21 status captures.
Its single `FSINCOS` and extended polynomial paths require a dedicated arithmetic analysis.
No simplified geometry model or recovery credit enters this batch.
The area documents record addresses, evidence, and remaining dependencies.
The current source and private-object hashes match `.local/core/physical-contact-solve-passes-v1/batch-evidence.json`.

### Virtual collector, view tables, viewport, and named copy

Main `005792D0` now uses readable C++ for its complete 1,028-byte body and 316 instructions.
It retains both linked scans, the visited map, callback boundaries, output-pointer reads, and fallback count reads.
Its distance call reuses the actual provider at `00516D3A` and retains the extended x87 result without a narrowing store.
The position helper retains the ordered arithmetic, including NaN operand order.
Its static proof requires an empty x87 stack and masked floating-point exceptions.

Unmasked exceptions, floating-point metadata, and runtime behavior remain unqualified.

Menus adds nine actual native bodies with 62 bytes and two complete read-only tables with 256 bytes.
All 64 table slots bind their actual providers.
Graphics adds the 107-byte viewport method at `10012C80` with its native cache, call, and return paths.
Networking converts the 209-byte named copy at `005C19C0` to readable C++.
Its static schedule retains 166 ordered copies, 563 copied bytes, mixed access widths, and sparse gaps.
All changes use existing source units.

Private compilation, independent collector review, both shared builds, and both normal archive checks pass.
Each archive defines each of the twelve checked changed functions once.
The table checks cover read-only storage and all 64 canonical bindings.
Both normal builds pass the arithmetic checks. Eight small Release menu bodies match their native bytes exactly.
No original or recovered function runs. Earlier runtime results do not qualify these changes.

The geometry gatherer at `005155BA`, both radius views, complete bank tables, and pool owners remain open.
The recovered library does not provide complete executable or DLL replacements.
Evidence: `.local/core/physical-virtual-collector-readable-v1/normal-Debug-Release.json` and the linked area documents.

### Main contact lists and query destruction

Main contact-list construction at `00578700` and cache cleanup at `0051887A` now use readable C++.
Their complete spans contain 871 native bytes and 285 instructions.
The list builder retains callback snapshots, pair ordering, buffer transfer, packed clears, and its full cursor return.
Both arithmetic helpers use C++ expressions with narrowly scoped MSVC x87 settings.
Their emitted arithmetic retains extended intermediates, one FLOAT snapshot, and the native ordered-greater predicate.
The contact-pass source contains no inline assembly or naked body.

Physics adds eighteen actual query cleanup, deleting-callback, and pool-return bodies with 542 native bytes.
Menus adds nine-image disposal and its deleting wrapper with 314 native bytes.
Graphics adds four connected rate and capability-limit providers with 86 native bytes.
Networking converts the 738-byte race-copy body to readable loops with the original access widths and sparse gaps.
Its static schedule retains 6,044 ordered copies.
All changes use existing source units and add no global storage owner.

Independent static control-flow reviews pass within their recorded boundaries.
Private compilation, both shared builds, and both normal arithmetic/symbol checks pass.
Each archive defines each of the 27 checked changed providers once.
The emitted C++ arithmetic gate passes in both configurations. Existing exception-handler warnings remain in older files.
At that checkpoint, the geometric provider, virtual collector, complete tables, and pool owners remained open.
The later collector work supplies `005792D0`. The other dependencies remain open.
No original or recovered function runs. No prior runtime result transfers to these new C++ bodies.
The area documents retain binary addresses and local evidence.

### Contact query, disposal, and simulation copy

The complete contact query at `00517E9A` now uses readable C++.
Five cache-tree helpers and nine actual record-pool/base providers support its lookup and construction paths.
The query and tree helpers contain 2,661 native bytes and 761 instructions.
The pool and base providers contain another 186 bytes and 80 instructions.
Independent static review corrected a late owner reload and one vector/scalar read order.
The corrected source passes private Debug/Release compilation with warnings as errors.
Both corrected shared library builds pass. Each archive defines each of the 21 checked changed providers once.
The archive scan retains eighteen genuine unresolved geometry, table, pool, and main-list dependencies without placeholder definitions.
The checker executables remain at the previous build checkpoint. No runtime check result transfers to these new bodies.

Menus adds both actual disposal providers above its linked-resource clear method.
Graphics completes the six capability queries used by the session-profile class selector.
Networking replaces the 526-byte simulation-copy assembly body with readable C++ loops.
Its static schedule retains 2,247 ordered copies, the two sparse arrays, and the original gaps.
These changes use existing source units and add no global data owner.

At that checkpoint, the geometric provider, record tables, pool-pointer owners, main list builder, and virtual collector remained unresolved.
No original or recovered code runs in this batch. Complete contact, renderer, and application startup behavior remain unproved.
The area documents record binary addresses, local evidence, and the static review limits.

### Selected contacts and readable dependency paths

Eight new contact providers add selected-contact construction, candidate collection, pair lookup, and payload/link allocation and construction.
Their native spans contain 1,048 bytes and 393 instructions.
The existing contact-pass wrapper now compiles in the shared archive.
At that checkpoint, the query, main contact-list builder, bank table, and pool ownership remained unresolved.
The virtual collector at `005792D0` has a fresh read-only Ghidra export with a 1,028-byte body.
That export receives no C++ recovery credit.

Menus adds the actual getter and caller around its value setter.
Graphics adds three capability getters and converts the existing draw-settings getter to C++.
Physics converts material publication to ordered C++ stores and its original twenty-word copy loop.
Networking converts the session copy to nine ordered C++ stores and preserves the receiver return.
These changes use existing source units and add no data owner.

Fresh native-byte checks and private Debug/Release compilation pass.
The graphics Release getters also pass complete native-byte and named-relocation comparisons.
Both current shared library builds pass. Each archive defines each of the seventeen checked entries once.
That checkpoint supplied no placeholder for the missing query or main contact-list builder.
The query's corrected Ghidra stack analysis now resolves its receiver and ten public argument words.
Existing exception-handler warnings remain in older source. The checker executables are not rebuilt for this batch.
No native or recovered function runs in this batch.
The area documents record exact addresses and remaining limits.

### Readable leaves and depth-atlas link checks

Two existing assembly bodies now use readable C++: core `004F8D90` and physics `005443E0`.
They preserve partial initialization and alias-sensitive access order without new storage owners.
Menus adds the ten-byte setter at `006138C0`.
Networking adds the 21-byte sequential copy at `005C1F00`.
The two new bodies remain outside the accepted inventory above.
Their enclosing native callers remain unrecovered.
Fresh native-byte checks pass. The core, physics, and networking private compilations pass in both configurations.
Both shared library builds pass. Each archive defines each of the four changed functions exactly once.
Both checker links pass without execution. Existing exception-handler warnings remain in older source.
The Release checker also emits existing uninitialized-variable warnings in `crt_descriptor_native_check.cpp`.

The pending 97-entry depth-atlas adoption passes sealed Debug and Release link checks.
Release requires `/OPT:NOREF` in the separate link fixture to retain unused helper definitions.
These checks grant no behavior or new recovery credit.
The four pending behavior matrices and full renderer remain unqualified.
The area documents record exact addresses, private evidence, and remaining limits.
This batch does not run original components or upload assets.

### Physical tree production and foreground restoration

Nine complete functions add 1,171 native bytes, 394 instructions, and 48 fixed address fields.
Seven core functions construct, access, populate, compare, and erase physical tree nodes.
One core function resets the foreground view. One menu function restores its overlay.
Two separate byte states start at one. No larger object size or new pool ownership receives credit.

Both normal builds and the rebuilt Debug checker pass.
The normal archives retain all 2,454 previous members and add three qualified translation units.
Private node checks pass 120 native/rebuilt pairs across both configurations.
All retained 76,317-byte projections match, including the native cold cleanup cycle.
Private menu checks pass 768 comparisons across both configurations.
Independent private and normal transfer reviews pass.

Evidence: `.local/core/physical-tree-and-view-shared-v1`.
Cold menu allocation, pending-one exceptions, continuous floating-point boundaries, and full startup remain unqualified.
The complete game remains unrecovered.

### Physical bank visitor and tree-pool ranges

One complete core function now visits model payloads that differ from the current selected payload.
Its native span contains 62 bytes and 28 instructions, with no fixed address fields.
The function captures the callback and wrapped end address once. Each iteration reads the current item and selected payload again.
An empty range returns the captured count. Otherwise, the final iteration returns its payload or callback result.
The earlier void candidate never ran and receives no duplicate credit.

Seventeen visitor pairs pass per configuration, including full return words, callback mutations, wrapped counts, and the actual car-restore callback.
Separate aligned-storage fixtures pass 120 pairs per configuration: 24 natural empty lifecycles and 96 admitted finite tree cases.
The retained storage projections include 672 floating-point phase states and 216 continuous boundary checks across both configurations.

Three loader-zero ranges total 18,449 bytes: the byte guard, 18,432-byte cell array, and sixteen bytes of descriptor state.
The cell array retains the original 32-byte alignment and ends exactly at the descriptor.
Compiled padding receives no ownership credit. Other guard bytes remain outside this batch.
The evidence does not establish the size of an original C++ class or its unused trailing padding.

Both shared builds and the import-gated rebuilt Debug checker pass.
The two new members match their qualified private loadable bytes and bindings.
All 2,452 previous archive members retain identical loadable semantics.
The checkpoint is `.local/core/physical-bank-visitor-and-pool-shared-v1/checkpoint.json`.
No focused runtime matrix ran again for the normal archives.

The full bank caller, native node-production workflow, physical admission, pending exception depth one, and full CRT shutdown remain unqualified.

### Physical model lifecycle

Twelve complete core functions now compile through three readable C++ units in both shared configurations.
Their native spans contain 1,412 bytes, 438 instructions, and 104 address or call fields.
The batch covers physical model construction, bank construction, exit registration, destruction, and tree-pool cleanup.
That lifecycle batch adds no storage owner, table definition, or import cell. Its checkpoint excludes the pool data source.

Both configurations pass 120 private differential pairs: 24 natural empty lifecycles and 96 finite tree cases.
The comparisons cover all 48 records, 144 critical sections, protected cells, callback order, and floating-point state.
The continuous cases preserve the actual floating-point state between phases.
The corrected destructor preserves the native order of the second pool-return read.
The earlier source and failed fixture versions remain historical and receive no extra credit.

Both shared builds and the import-gated rebuilt Debug checker pass.
All twelve functions match the qualified private loadable bytes and bindings.
All 2,449 previous archive members retain identical loadable semantics.
The checkpoint is `.local/core/physical-model-lifecycle-shared-v1/checkpoint.json`.

That lifecycle-only checkpoint keeps the pool storage borrowed. Its private alignment does not qualify ownership or all consumers.
Pending exception depth one, physical admission, native tree production, and full CRT shutdown remain unqualified.
No focused runtime matrix ran again for the normal archives.

### Session collision-model builders and helpers

Seven complete core functions now compile through five readable C++ units in both shared configurations.
Their native spans contain 5,454 bytes, 1,578 instructions, and 211 address or call fields.
The batch includes selected and generic model construction, bounds, geometry rows, selected-model release, and bank attachment.
It adds no storage owner or import cell.

The bounds fixtures pass 6,337 expansion pairs and 6,337 initializer pairs per configuration.
The geometry fixture passes 38,016 pairs per configuration.
The builder fixtures retain separate selected, existing-model, type-tree failure, and generic output-alias comparisons.
The initializer captures all eight inputs before output stores can overwrite public argument words.
The earlier source with the argument-alias defect remains historical and excluded.

All five shared objects match the qualified private loadable bytes and bindings.
All 2,444 previous archive members retain identical loadable semantics.
Both shared builds and the import-gated rebuilt Debug checker pass.
No focused runtime matrix ran again for the normal archives.

The checkpoint is `.local/core/session-model-core-shared-v1/checkpoint.json`.
These initialized operations do not establish physical model admission or full game startup.
The separate cold loopback matrix still leaves both builders unentered.
Loaded racing configuration, other initialized banks, unsafe aliases, and unmasked exceptions remain unqualified.

### Collision construction and lifetime

Twenty-one complete physics functions now compile through five readable C++ units in both shared configurations.
Their native spans contain 1,056 bytes, 344 instructions, and 40 address or call fields.
The batch covers collision records, the 624-node link pool, primitive deletion, and link cleanup.
It adds no storage owner or import cell.

The constructor packet passes 39,828 pairs per configuration.
The primitive deletion packet passes 1,152 pairs per configuration.
The link-lifetime packet passes 53,724 pairs per configuration.
These are separate focused comparisons, with declared allocator and floating-point limits.
The two readable variant constructors replace their earlier literal frames within the fourteen-function constructor packet.
They receive no duplicate function credit.

All five shared objects match the loadable bytes and bindings of the qualified private objects.
All 2,439 previous archive members retain identical loadable semantics.
Both shared builds and the import-gated rebuilt Debug checker pass.
No repeated focused runtime result is claimed for the shared archives.

The evidence record is `.local/physics/session-collision-shared-v1/checkpoint.json`.
Full model admission, custom allocator modes, allocation failure, contention, and full game startup remain unqualified.
That collision batch excludes the separate physical lifecycle and renderer packets.

### Recorded-bank activation and cold lifecycle

Seven complete core functions now compile through three readable C++ units in both shared configurations.
Their native spans contain 3,600 bytes, 1,084 instructions, and 263 address or call fields.
They construct four banks, activate recorded models, configure selected banks, and run registered bank cleanup.
They add no storage owner or import cell.

The cold fixture passes 192 native/current pairs per configuration.
Half retain continuous floating-point state across five lifecycle phases.
The comparison includes active records, retired models and banks, decoded protected values, and 380 real lock lifetimes.
Independent reviews pass the retained states, native references, named operands, selected providers, and linked source code.

All three shared objects match the loadable bytes and bindings of their qualified private counterparts.
All 2,436 previous archive members retain identical loadable semantics.
Both shared builds and the import-gated rebuilt Debug checker pass.
This transfer adds no repeated cold-runtime claim for the shared archives.

The shared evidence record is `.local/core/recorded-bank-activation-shared-v1/checkpoint.json`.
Physical model admission, positive holders, allocation failure, contention, and complete game startup remain unqualified.
The linked physical builders remain unentered in this loopback fixture.
At that checkpoint, nine physical startup candidates remain private. The later lifecycle batch below supersedes that status.

### Server-model array construction and cleanup

Four complete core bodies now compile through one readable C++ unit in both shared configurations.
Their native spans contain 979 bytes, 298 instructions, and 87 address or call fields.
They construct and destroy 48 server models with 144 real Win32 lock lifetimes.
No storage owner or import cell is added.

Both private configurations pass 48 complete native/current pairs through 111 production object origins.
Independent review passes the native references, stack paths, provider bytes, address bindings, and complete linked source sections.
The shared object matches every loadable byte and binding in that private qualification.
All 2,435 prior archive members retain the same loadable semantics in each configuration.
Debug records and discarded compiler checksums differ; no repeated runtime result is claimed for the new archives.
Both shared builds and the import-gated rebuilt checker pass.

At that checkpoint, the cold fixture still needed two model builders and their direct helpers.
The later private builder and cold-lifecycle packets close that link.
Physical builder consumer coverage and graphics integration remain separate.
The accepted evidence record is `.local/core/server-model-array-shared-v1/checkpoint.json`.

### Evidence repair after a fixture path error

A new server fixture used the frozen private Root11 output paths and overwrote 40 artifacts.
Twenty-five artifacts now match their original hashes: twenty from retained copies and five from exact metadata reconstruction.
Fifteen original artifacts remain unavailable. The incident copies remain separate, and the old seals retain their original hashes.
The private manifest now has 1,183 exact files and fifteen explicit losses. It no longer passes as a complete freeze.

A fresh static review passes all 1,849 normal inputs, both current archives, and the linked native references.
It also passes all 462 native instructions, 138 fields, and the retained 48 paired operations per configuration.
This review runs no fixture or original component. That checkpoint retains a source inventory of 6,114.
The replacement evidence record is `.local/core/recorded-model-evidence-recovery-v1/checkpoint.json`.
The four new server bodies remain private candidates with no recovery credit.

### Recorded-model arrays and protected-pool lifetime

This batch integrates eleven complete core bodies through two frozen C++ source units.
Their original spans contain 1,498 bytes, 462 instructions, and 138 address or call fields.
The source inventory reaches 6,114 bodies. No storage owner or import cell is added.
The separate activation and recorded-bank drafts remain excluded, as do the graphics drafts.

Both common builds and the import-gated Debug checker pass.
Each normal configuration passes 48 paired construction and cleanup operations through 114 actual canonical object origins.
The checks cover twelve x87 controls, zero or seven pending values, public argument mutation, and lock argument self-alias.
Actual CRT services, real CPU timestamp readings, 144 Win32 lock lifetimes, and complete pool membership remain in the graph.
Native reference, current linked-code, named-field, raw-index, logical-extent, and whole-model storage checks pass.
Independent private and normal reviews pass.

All prior archive payloads remain unchanged apart from listed COFF timestamp metadata.
The transport component remains at 1,060 unresolved names.
Forcing both new objects exposes 1,078 names; neither diagnostic produces an executable.
Positive holders, full recorded-model activation, allocation failure, concurrency, and exception-context identity remain unqualified.
The fixture excludes x87 instruction/data pointers, selectors, and last-opcode metadata while retaining control, status, tags, and raw register values.
Evidence is in `.local/core/recorded-model-array-shared-v1` and `.local/physics/recorded-model-array-normal-v1`.

### Lap-time class and server configuration transfer

This batch adds 138 complete bodies through seventeen source units.
They contain 19,757 native bytes and 7,003 instructions, with no new storage owners or import cells.
The integrated source inventory reaches 6,103 bodies.
The lap-time portion contributes 94 bodies; the connected session transfer portion contributes 44.
Unintegrated model and renderer drafts receive no credit.

Both common builds and the import-gated Debug checker pass.
Normal menus checks pass 1,153 groups per configuration with 341 actual production object origins.
The session transfer checks pass 160 differential pairs and 49,504 assertions per configuration.
Independent private and normal reviews pass for both portions.
All previous runtime archive payloads remain unchanged; separate records identify COFF timestamp metadata changes.

The getter at `004E2500` reads `receiver+4`.
The rejected candidate and its coupled `+0xC` expectation remain immutable historical evidence.
Four complete native controls now derive their fields from fresh PE instructions.
The normal source, archive, named-operand, logical-extent, linked-body, and declared-ABI checks pass.

The actual 169-object transport component changes from 1,038 to 1,060 unresolved names.
One handler resolves, while 23 genuine borrowed data views become visible.
It remains unlinked.
Full cold model construction, remote receiving, and source-built component replacement remain unqualified.
Evidence and historical document mappings are in `.local/core/lap-time-session-shared-v1`.

### Track sections and initialized track paths

This batch adds forty core bodies and two physics initializer bodies.
They contain 5,272 native bytes and 1,723 instructions, with no new storage owners or import glue.
The source inventory reaches 5,965 bodies.
The existing five-byte RTS file-opening tail is corrected without new-body credit.
Both common builds and the rebuilt checker pass.

Normal core checks cover 2,978 direct groups, 23,760 callback update pairs, and fourteen failure pairs per configuration.
Twenty-four paired reload sequences preserve complete x87 state and pass independent geometry rounding checks.
Actual scene removal receives each model pointer before resource release.
Normal physics checks pass 96 initializer pairs and 24 whole track-path pairs per configuration.
All these operations retain their actual native internal providers and declared external fixture inputs.
Independent private and normal reviews pass.

At that checkpoint, the actual transport component had 1,038 unresolved symbols and remained unlinked.
Cold game startup, exception unwinding, original renderer behavior, and complete component replacement remain unproved.
Evidence is in `.local/core/track-section-normal-v1`.


### File-name forwarding and constructor arguments

This batch adds the complete nine-byte RTS function at `10006A70` and its four-byte readonly import binding.
The source inventory reaches 5,923 bodies. The original public file argument survives the virtual tail.
The batch also corrects the existing 62-byte native constructor at `10007350`, with no new-body credit.
A noinline qualifier preserves its original argument words when the string source points into them.
Its Release output shrinks from 140 to 72 bytes. Its Debug body and seven surrounding generated functions remain unchanged.
Both common builds and the rebuilt checker pass. Each configuration passes 4,144 complete differential groups through seven actual origins.
Eight current argument-alias prefix cases pass and receive zero complete-operation credit.
The independent normal review checks the native frames, import, four tables, providers, and constructor correction.
The transport component still has 1,038 unresolved symbols. The new binding changes no name in that component.
Full filesystem startup, complete texture loading, exception unwinding, and the forty-body track-section draft remain unqualified.


### Shared server-record storage

This batch adds one core storage owner at `00BE1018`, with 44,176 loader-zero bytes and two interior aliases.
It adds no function body, instruction, or import glue. The source inventory remains 5,922 bodies.
Both common builds and the rebuilt checker pass. Each configuration passes 270 complete assertion groups through four actual providers.
The component with 169 objects now has 1,038 unresolved symbols. Exactly two record aliases disappear, with no added unresolved symbol.
The independent normal review passes. Prior qualified code and data remain unchanged, apart from explicit object timestamp fields.
Full transport startup, session storage, exception unwinding, and application invocation remain unqualified.


### Renderer queue, lap-time menu and world composition

This batch adds 31 complete bodies with 19,642 native bytes and 5,365 instructions.
Exact frames cover 19,317 bytes. Five ordinary C++ entries cover 325 native bytes.
No new owner, import glue, or existing-body correction receives credit.

The inventory reaches 5,922 address-associated source bodies.
Graphics adds fifteen connected queue, material, expansion, polygon, and environment functions.
Menus adds sixteen complete lap-time menu, formatting, and localization functions.
Three existing world functions receive qualification without new body credit.
Their 1,919 native bytes include 1,890 exact bytes and a 29-byte equivalent dispatcher.
Sixteen internal selector bytes remain uncredited controls.

Both common libraries and the gated rebuilt Debug checker pass.
Each configuration passes 26,866 complete fixture groups.
These include 26,112 differential comparisons and 754 menu expected-result groups.
Graphics contributes 5,760 comparisons through 53 actual origins.
World checks add 15,552 direct comparisons and 4,800 connected geometry comparisons.
All three normal independent reviews pass.

Prior core and protocol-key qualification carries through unchanged archive payloads.
Regenerated assembly objects differ only in their four-byte COFF timestamp fields.
Their code, data, relocation records, symbols, and directives remain identical.
The prior packet and its historical fixture receipts remain unchanged.

Renderer consumer 1004D440, hardware rendering, full menu dispatch, and cold world startup remain open.
The forty-function section initializer remains private and unqualified in this checkpoint.
The pending transport storage and two bindings remain separate private work.
The common transport component still has 1,040 unresolved symbols.
No original executable or DLL runs.
Evidence is in `.local/core/renderer-lap-time-world-v1`.

## Previous checkpoint

### Track startup, geometry, lighting, menu commands and protocol keys

This batch adds 46 complete bodies covering 18,009 native bytes and 5,158 instructions.
Exact bodies cover 17,970 bytes. One readable reset covers 39 native bytes.
No existing body receives correction credit. No new data owner or import glue is added.

The inventory reaches 5,891 address-associated source bodies. This inventory does not count qualified replacements.
Both shared libraries build, and the gated rebuilt Debug checker passes.
All five independent reviews and current archive checks pass.

Each configuration passes 10,049 complete fixture groups, including 9,570 differential comparisons.
Menus contributes 287 expected-result groups. Networking adds 192 pairs of expected-result stream assertions.
Fault prefixes receive no complete-operation credit.
Auxiliary formatter smoke groups remain outside these totals.

Core adds complete path startup, cleanup, scratch, status and spline lifetime functions.
Physics adds nineteen connected path geometry, interpolation, model and solver functions.
Graphics adds twelve scene lighting and math functions.
Menus adds four lap-time column commands through the actual cell, style and memory providers.
Networking adds the protocol key schedule and block kernel, plus two connected string functions in core.

The transport component with 169 objects remains unlinked at 1,040 unresolved symbols.
The full world, renderer consumer, filesystem startup and exception unwind remain unqualified.
MSVC warns that native exception frames lack safe-handler registration.
No original executable runs. Original assets and local analysis remain local.

## Previous checkpoint

### Track paths, material passes, styles, temporary memory, and protocol streams

This batch adds 39 complete bodies covering 6,875 native bytes and 2,102 instructions.
Exact bodies cover 6,550 bytes. Four readable bodies cover 325 native bytes.
No existing body receives correction credit. No new data owner is added.
Three verified Main import edges use separate tail glue without function credit.
Sixteen native alignment bytes receive no function or owner credit.

The inventory reaches 5,845 address-associated source bodies. This inventory does not count qualified drop-in replacements.
Both shared libraries build, and the gated reconstructed Debug checker passes.
All five independent reviews and current archive checks pass.

Each configuration passes 36,726 complete fixture groups, including 34,627 differential comparisons.
Menus contributes 1,907 expected-result groups. Networking adds 192 pairs of expected-result stream assertions.
Each stream pair contains one current call and one reference call.
Two null-child fault prefixes per configuration receive no complete-operation credit.

Core adds the path-file reader, row helpers, conditional delete, and floor operation.
Physics adds the two temporary-memory exports used by that reader.
Graphics adds nine material-pass bodies through the actual selector, factory, cache, and lifetime graph.
Menus adds three style methods that preserve indexed records and public source overlaps.
Networking adds twenty serializer and result-lifetime bodies through the actual worker and decoder.

The transport component with 169 objects remains unlinked at 1,040 unresolved symbols.
The larger track-path startup caller, renderer consumer, cold pools, full filesystem startup, and exception unwind remain unqualified.
MSVC still warns that the new native exception frames lack safe-handler registration.
No original executable runs, and no original assets or local analysis files are uploaded.

## Previous checkpoint

### Pit-lane initialization, shared-open retry, transport worker, and hover

This batch adds thirteen complete bodies covering 1,526 native bytes and 523 instructions.
Six existing bodies receive corrections across 1,176 native bytes and 392 instructions without new function credit.
Two bounded writable strings add 22 payload bytes; no new import glue receives credit.

The inventory reaches 5,806 address-associated source bodies.
This inventory does not count fully qualified replacement functions.
Both shared Win32 Debug and Release libraries build, and the gated reconstructed Debug checker passes.
All four independent reviews pass after correcting the worker verification metadata.

Core corrects the cold pit-lane initializer and retains its complete 255-byte frame.
Both immutable old builds fail the public formatter argument check; native controls and corrected builds pass.
Actual formatting, profile registration, loading, reload, numeric scanning, memory operations, and reverse destruction compose.
The unchanged readable destructor receives no new-body or correction credit.
All 15 parameter records match the original fields, and successful ordinary loads produce 1.5 in all 30 outputs.

Physics corrects shared-open retry, buffer allocation, and three archive cleanup frames.
Immutable prefixes preserve wrong child, allocation-output, free, and release homes.
The unchanged constructor and cached-open providers execute in the complete graph without extra correction credit.
Lower retry routing and file services remain controlled; cold pools and full filesystem startup remain unproved.

Networking adds the complete worker and seven connected channel-status and expiry bodies.
Actual acquire, replace, decoder, reader, allocation, and reference providers compose with real Windows synchronization.
Native application invocation, the clock, lower protocol backends, exception handlers, and unwind remain unproved.
The component with 169 objects remains unlinked with 1,040 unresolved symbols.

Menus adds five complete hover, coordinate-hit, and iterator-begin bodies.
Checks preserve captured children, fresh callback reads, signed bounds, public output aliases, and final notification tails.
Two signed-division fault checks per configuration stop at the fault and receive zero complete-operation credit.
No new menu storage owner receives credit.

The renderer agent stopped on a service rejection before its production review and freeze finished.
Its three new source files remain in local analysis storage and receive no shared integration or recovery credit.
The graphics inventory stays at 1,098.

Focused checks pass 20,300 complete fixture groups per configuration.
Cold startup, full filesystem loading, rendered output, and drop-in compatibility remain unproved.
No original executable runs; original assets and analysis remain local.

### Previous batch: Shader cache, uncached file opening, AI loading, protocol decoding, and selection

This batch adds thirteen complete bodies covering 3,255 native bytes and 1,080 instructions.
Nine existing bodies receive corrections across 1,545 native bytes and 539 instructions without new function credit.
Five bounded writable strings add 48 payload bytes; no new import glue receives credit.

The inventory reaches 5,793 address-associated source bodies.
This inventory does not count fully qualified replacement functions.
Both shared Win32 Debug and Release libraries build, and the gated reconstructed Debug checker passes.
All five independent reviews pass after the concrete string-copy finding receives its correction.

Graphics adds four complete shader-cache insertion, key-copy, allocator, and comparator bodies.
Actual frontend, node allocation, bounded copy, comparison, and RTS transport providers compose through the stated lower controls.
The retained old Debug and Release string providers both fail the pending-argument alias case.
The readable correction protects the original source and count words while preserving the live destination return.
Function-only optimization suppression prevents compiler reuse of those words; Release copy cost remains unmeasured.

Physics corrects seven existing uncached file-open, mode, destruction, and deleting frames.
Preserved baselines prove shifted directory buffers, mode buffers, free arguments, and close arguments in both configurations.
Actual constructors, stream reads, refill, locking, copy, registry, and allocation providers compose through controlled lowest file services.
Thirty-seven generated neighbors remain unchanged, and unchanged constructor and pool references receive no extra correction credit.
Enclosing open retry, cold pools, and complete filesystem startup remain unproved.

The existing AI loader preserves its complete 405-byte frame and original tail jump.
The retained 660-byte export crosses into the next function and does not define its native bound.
All 144 coefficient records match the original scalar and string fields.
Actual profile, parser, numeric, tree, memory, category, and initialized pit-lane providers compose through the stated boundaries.
Cold pit-lane construction and registration allocation failure remain unproved.

Networking adds the complete decoder and its three immediate protocol handlers.
Their 713 native instructions include every catch and reload root in the static proof.
Four first-chance exception probes per configuration exit before unwind and receive zero complete-operation credit.
The worker, lower protocol backends, exception dispatch, catch execution, and unwind remain unproved.
The shared 169-object component stays unlinked with 1,040 unresolved symbols; this decoder graph awaits its missing worker caller.

Menus adds five complete selection, visibility, output-query, enabled-child, and notification-hook bodies.
The hook retains its genuine one-byte return behavior without an invented backend.
Cases preserve signed wrapping, captured inputs, late flags, output-word aliases, and the original notification order.
No new menu storage owner receives credit.

Focused checks pass 70,250 complete comparison groups per configuration, plus the separately reported canonical string checks.
Cold startup, full filesystem loading, rendered output, and drop-in compatibility remain unproved.
No original executable runs; original assets and analysis remain local.

### Previous batch: Material lifetime, archive open, category loading, protocol reads, and byte text

This batch adds 31 complete bodies covering 2,825 native bytes and 1,028 instructions.
Five existing bodies receive corrections across 664 native bytes and 222 instructions without new function credit.
Two bounded data owners add 24 bytes; no new import glue receives credit.

The inventory reaches 5,780 address-associated source bodies.
This inventory does not count fully qualified replacement functions.
Both shared Win32 Debug and Release libraries build, and the gated reconstructed Debug checker passes.
All five independent reviews pass after the concrete menu widening finding receives its correction.

Graphics adds six material lifetime and registration bodies through actual factory, cache, reader, and deletion providers.
Five exact frames cover 418 bytes; readable registration covers forty native bytes.
The three-cell auxiliary table owns twelve bytes without extending into the next table.
Foreign resource releases, lower shader builders, GL execution, and full renderer consumption remain unproved.

Two existing archive open frames retain their public and directory-buffer argument homes.
The actual cached open, registration, parser, tree, memory, release, and close graph composes within the checked boundaries.
Sixteen generated neighbors remain unchanged.
Uncached loading, enumeration, cold pools, and the manager cross-owner layout remain unproved.

The existing category loader retains its two profile frames and nested allocation argument homes.
Actual profile loading, default restoration, initialized parsing, and numeric scanning compose through controlled file and memory boundaries.
The writable filename owns twelve bytes.
Registration allocation failure and complete cold startup remain unproved.

Networking adds 23 reader, string, allocation, and exception support bodies.
The existing delete method now preserves its original first-free argument home in Debug.
Six first-chance exception probes per configuration exit before unwind and receive zero complete-operation credit.
The worker, decoder, catch execution, handler dispatch, and unwind remain unproved.

Menus adds two byte-text entry points and corrects the existing 38-byte widening provider.
The retained old Debug alias case fails before correction; the exact native control and corrected provider pass.
Two unchanged-source Release consumers now call that provider after compiler inlining changes.
The focused BFF regression passes without extra recovered-body credit.

Focused checks pass 68,464 complete comparison groups per configuration, plus the separately reported BFF regression.
The shared transport component remains unlinked with 1,040 unresolved symbols and adds no new gap.
Full filesystem loading, rendered output, and drop-in compatibility remain unproved.
No original executable runs; original assets and analysis remain local.

### Previous batch: Material factory, archive registration, profile loading, channel references, and row append

This batch adds fifteen complete bodies covering 5,015 native bytes and 1,754 instructions.
Six existing bodies receive corrections across 1,322 native bytes and 488 instructions without new function credit.
Those corrections include one six-byte native import edge that resolves to a five-byte direct jump.
Two bounded writable string owners add 42 payload bytes; no new import glue receives credit.

The inventory reaches 5,749 address-associated source bodies.
This inventory does not count fully qualified replacement functions.
Both shared Win32 Debug and optimized Release libraries build, and the gated reconstructed Debug checker passes.
All five independent reviews pass after the concrete file-buffer finding receives its correction.

Graphics adds ten complete material factory, cache, constructor, and selector bodies.
Eight frames preserve 4,091 native bytes; two readable bodies cover 152 native bytes.
Actual cache, comparator, reader, material, error, and release providers compose through their stated boundaries.
Lower shader, pass-builder, lifetime, and twenty-one-byte tail-entry frontiers remain uncredited.

Archive registration, release, and direct close retain their original public and scratch argument homes.
Actual parser, tree, text, memory, close, and deleting providers compose through the checked paths.
Eight generated neighbors remain unchanged, and two fallback strings receive their exact first-NUL bounds.
The full-table eviction read still crosses the owned manager boundary; fixture backing does not prove production co-location.

Profile loading retains both original RTS frames and the canonical Main import tail.
Independent baselines prove the wrong open output slot and shifted file-buffer allocator homes before their corrections.
Old Release import-tail and archive first-free probes remain honest passing controls.
The actual default restore, initialized parser, file-buffer, and numeric scanner graph now compose with original memory argument homes.

Networking adds two complete channel-reference methods through actual critical-section and atomic APIs.
Virtual deleting callbacks retain their explicit controlled boundary.
The 591-byte worker and its exception-handling graph remain unrecovered.
Its decoder needs 391 executable bytes across four ranges, including the nine-byte catch-return block.

Menus adds three complete row-append methods through actual tree, memory, selection, and observer providers.
Cases retain partial publication on failure, per-column continuation, overlap, argument changes, and the stated null-output faults.
No new menu storage owner receives credit.
The focused reconstructed checks pass 109,289 groups per configuration through exact current archive origins.

The shared 169-object transport component remains unlinked with 1,040 unresolved symbols.
The two fallback string owners resolve two former gaps and add none.
Cold startup, full filesystem loading, rendered output, and drop-in compatibility remain unproved.
No original executable runs; original assets and analysis remain local.

### Previous batch: float-profile frames, upper material builders, slow archive paths, discovery storage, and outer row removal

This batch adds seventeen complete bodies covering 1,716 native bytes and 587 instructions.
Eight existing bodies receive 1,263 instruction bytes and 462 instructions of corrections, with no new function credit.
Ten bounded owners add 489 payload bytes. No new import glue receives credit.
The inventory reaches 5,734 address-associated source bodies.

Five existing float-profile methods now preserve their original registration, scanner, and formatter callback frames.
All ten old Debug and Release probes fail the retained frame regression.
The actual initialized profile and numeric scanner and formatter graphs compose through 185 providers.
One separately bounded writable format owns three bytes.
The earlier constructor byte-clear claim is wrong; the sealed source already clears both bytes.
No constructor code correction or recovery credit is claimed.

Graphics adds two complete upper material builders through the actual lower build, error, release, and deletion graph.
The builders retain their public byte reads, pending color packets, late receiver fields, and x87 order.
OpenGL leaves and the lowest memory dispatcher remain controlled.
The large material factory and renderer consumer remain unrecovered.

The archive seek, position, and operation dispatcher now retain 1,010 instruction bytes across all 368 instruction nodes.
The complete emitted layout also retains 132 internal switch bytes and eighteen alignment bytes without recovery credit.
All eight old stack and return probes fail the retained regression.
Actual parser, slow dispatch, and direct providers compose for the stated seek and position cases.
Other operation cases retain complete static evidence and their stated runtime limits.
Cold pool extents and complete filesystem startup remain unproved.

Discovery adds four core bodies and nine exact writable owners containing 486 bytes.
The graph composes actual publication, task timing, interrupt, and atomic providers without entered controls.
It retains lock ownership, public output aliases, acknowledgement cleanup, snapshot adjacency, and deadline wrap behavior.
One physical padding byte receives no owner credit.
The directory predecessor read and unbound session-base alias retain explicit integration limits.

The menu adds eleven complete outer row-removal and selection functions.
Nine native frames preserve public iterator, range, selection, and notification packets.
Two readable getters preserve ordered volatile reads.
Actual tree, free, row removal, range, selection, and propagation providers compose.
Invalidation and the lowest memory dispatcher remain controlled. No menu storage owner receives credit.

Both shared Win32 Debug and optimized Release libraries build. The gated rebuilt Debug checker passes.
Focused reconstructed checks pass 50,572 groups per configuration through exact current archive origins.
All five independent reviews pass within their stated scopes.
The actual 169-object transport component remains unlinked with 1,042 unresolved symbols.
It resolves nine former gaps and exposes no new gaps.
Full initialization, rendered output, and drop-in compatibility remain unproved.
No original executable runs. Original assets and analysis remain local.

### Previous batch: profile lifetimes, material builders, archive parsing, discovery advertisements, and row removal

This batch adds 24 complete bodies covering 3,956 native bytes and 1,274 instructions.
Four existing bodies receive 1,406 bytes and 420 instructions of corrections, with no new function credit.
Nine bounded owners add 211 payload bytes. No new import glue receives credit.
The inventory reaches 5,717 address-associated source bodies.

The core profile lifetime adds eight bodies and two bounded 46-byte objects.
Actual registration exposed a Debug loader output at stack minus 80 bytes instead of native minus 52 bytes.
The corrected loader retains its complete 202-byte native frame.
The old Release prefix passes and remains an explicit passing control.
Actual profile, tree, memory, and exit-vector providers compose within the stated boundaries.
File parsing and lowest callbacks remain controlled. Native startup slots remain unowned.
The later provider check disproves the constructor byte-clear claim. The source already clears both bytes.

Graphics adds six complete material-build bodies with original field widths, callback packets, and x87 order.
Actual creation, error, release, deletion, and free providers compose.
OpenGL leaves and the lowest memory dispatcher remain controlled.
Upper builders and unsized state remain unrecovered.

The archive parser and two typed readers now retain all 1,204 original bytes.
Both old configurations fail the retained parser and typed-reader stack regressions.
Positive and variable record formats compose actual tree, text, memory, and direct input providers.
Cold initialization, slow dispatch, the full registrar, and complete filesystem startup remain unqualified.

Discovery adds six core bodies and one physics getter, with seven writable strings containing 119 bytes.
The native switch contains 24 uncredited internal control bytes.
Actual formatting, version, context, and atomic providers compose.
The second model callback retains its pending output word for the getter's original argument cleanup.
The menu adds three complete row-removal functions through actual tree and free providers.
Invalidation and the lowest memory dispatcher remain controlled. No menu storage owner receives credit.

Both shared Win32 Debug and optimized Release libraries build. The gated rebuilt Debug checker passes.
Focused reconstructed checks pass 82,020 groups per configuration through exact current archive origins.
All five independent reviews pass within their stated scopes.
The actual 169-object transport component remains unlinked with 1,051 unresolved symbols.
It resolves two discovery functions and exposes six genuine data views.
Full initialization, rendered output, and drop-in compatibility remain unproved.
No original executable runs. Original assets and analysis remain local.

### Previous batch: track graphics, material resources, archive opening, chat parsing, and column cells

This batch adds eighteen complete bodies covering 2,850 native bytes and 960 instructions.
Two existing archive bodies receive 1,062 bytes and 340 instructions of corrections, with no new function credit.
Nine bounded owners add 125 payload bytes. No new import glue receives credit.
The inventory reaches 5,693 address-associated source bodies.

The track graphics loader uses readable C++ and retains fresh distance reads after callbacks.
Its two renderer setters retain their native frames.
Five writable configuration strings add 61 bytes.
The profile objects, distances, and description bytes remain unowned views.
Its complete RTS loading graph remains unqualified.

Graphics supplies the complete material creation, virtual application, reference release, and deletion path within the stated boundaries.
The seven native bodies retain original color packets, x87 order, late flags, and allocation output homes.
Three complete read-only tables add sixty bytes.
OpenGL leaves and the lower memory dispatcher remain controlled.
The upstream builder and large renderer consumer remain unrecovered.

The archive correction retains the complete 300-byte scratch area and original unaligned key and query words.
It composes the actual cached-open and registered fast paths through 21 providers.
Both old open bodies fail the retained allocation-home regression.
The old Debug cleanup fails its free-home regression. The old Release cleanup remains an explicit passing control.
Uncached opening, full registration, parsing, and optional reports retain static evidence only.

The server chat parser and interceptor compose actual formatter, tokenizer, copy, comparison, and iterator providers.
They preserve public scratch, aliased outputs, pending format words, and raw EAX behavior.
One four-byte command literal receives ownership credit.
Two initializer views remain unowned, and the larger worker remains unrecovered.

The menu cell-update path supplies six complete functions.
Four native frames retain public row and column output homes, partial allocation publication, and late style reads.
Two pure lookups use readable C++ with ordered volatile reads.
Actual text and allocation providers compose. Free and invalidation remain controls.
No menu storage owner receives credit.

Both shared Win32 Debug and optimized Release libraries build. The gated rebuilt Debug checker passes.
Focused reconstructed checks pass 33,856 groups per configuration through exact current archive origins.
All five independent reviews pass within their stated scopes.
The actual 169-object transport component remains unlinked with 1,047 unresolved symbols.
It resolves two chat functions and exposes two genuine initializer views.
Full initialization, rendered output, and drop-in compatibility remain unproved.
No original executable runs. Original assets and analysis remain local.

### Previous batch: material force, lighting, archive lookup, server views, and scroll-group interfaces

This batch adds twenty complete bodies with 2,463 native bytes and 728 instructions.
Three existing archive bodies receive 620 bytes and 236 instructions of corrections, with no new function credit.
Three bounded owners add 160 bytes. No import glue receives credit.
The inventory reaches 5,675 address-associated bodies.

The complete material-force frame composes with the actual initializer, both owned tables, and existing reader providers.
Two missing readers use readable C++ and preserve raw float loads and extended returns.
One directly addressed read-only force cap adds four bytes.
Five indexed views remain unowned. Full collision startup remains unqualified.

Graphics supplies five connected material, lighting, and fog bodies.
The checks retain published color packets, captured import pointers, late fields, and the unused public word.
OpenGL leaves remain controlled. The large manager consumer remains unrecovered.

The server-view selector retains both 44-entry arrays, expiry, cooldown, model-mask broadcasts, and real arithmetic providers.
The wait getter preserves signed EAX and the negative-value store.
Its two mutable state views remain unowned.

The scroll-group interface supplies nine missing methods and two complete read-only tables.
Two existing selection providers and the prior link owner remain canonical, with no duplicate credit.
The archive lookup correction preserves original scratch, allocation, assignment, and release packets.
Twenty-two neighboring generated functions remain unchanged.

Both shared Win32 Debug and optimized Release libraries build. The gated rebuilt Debug checker passes.
Focused reconstructed checks pass 1,813,101 groups per configuration through exact current archive origins.
Five independent reviews and final evidence checks pass within their stated scopes.
The menu audit now identifies the exact shared Debug CRT stack-check sequence after the readable output store.
No production code or fixture result changes for this audit correction.

The actual 169-object transport component still does not link.
Its unresolved count changes from 1,044 to 1,047.
It resolves the selector and exposes four genuine unowned state views, including two material-reader views.
These views retain their native identities and receive no guessed storage.

Full initialization, rendered output, and drop-in game compatibility remain unproved.
No original executable runs.
All original assets and analysis remain local.
### Previous batch: material tables, frustum stack, allocation frame, status sender, and file-list interfaces

This batch adds 15 complete bodies with 1,671 native bytes and 520 instructions.
One existing archive frame receives a 186-byte correction with 74 instructions and no new function credit.
Ten bounded owners add 916 bytes. No import glue receives credit.
The inventory reaches 5,655 address-associated bodies.

The material initializer writes two 60-float tables and reads two 20-float input tables.
It composes with the two existing material lookups and actual coordinate constants.
Other material storage and full track startup remain unqualified.

Graphics closes four connected stack operations through actual matrix, vector, plane, and normalization providers.
The pop function preserves its raw pointer and offset return bits in readable code.
The manager producers publish temporary stack objects. They do not prove persistent heap storage.

The server status sender and ratio getter retain their complete native stack and x87 frames.
Their iterator homes, public scratch word, signed timing, packed status, and fresh timestamp reads pass.
The backend worker and real transport submission remain unrecovered.

The file-list interface work supplies its remaining native methods and bounded interface data.
The archive allocation correction restores original argument and allocator homes.
Twenty-one neighboring generated functions remain unchanged.
The cleanup branch retains byte and frame qualification, with separate actual free-provider checks.

Both shared Win32 Debug and optimized Release libraries build. The gated rebuilt Debug checker passes.
Focused reconstructed checks pass 150,383 groups per configuration through exact current archive origins.
Five independent reviews and the final evidence checks pass within their stated scopes.

The actual 169-object transport component still does not link.
Its unresolved count falls from 1,047 to 1,044, with no new unresolved symbol.
Full initialization, rendered output, and drop-in game compatibility remain unproved.
No original executable runs. All original assets and analysis remain local.
### Previous batch: numeric storage, frustum planes, archive frames, receive readiness, and file-list animation

This batch adds ten complete bodies with 2,496 native bytes and 810 disassembly rows.
Two existing archive frames receive 303 bytes and 122 instructions of corrections, with no new function credit.
Thirty-four bounded owners add 182 bytes. Four alignment bytes receive no payload credit.
No import glue is added. The inventory reaches 5,640 address-associated bodies.

Core supplies 29 directly addressed read-only numeric scalars for the model row.
Their complete physical address occurrences are exact scalar operands. Indexed and mutable storage views remain unresolved.
The large model-row frames retain their previous code and bindings with static qualification only.
The networking role supplies complete model-data receive and readiness functions, credited once to core.
Their published output, pending arguments, public cutoff word, timeout order, and literal payload retain native behavior.

Graphics closes the six-function frustum-plane chain through actual canonical matrix, vector, and normalization providers.
The new native frames retain public scratch words, self-alias paths, and extended x87 operations.
Menus closes file-list animation and child clipping through actual movement, conversion, and group-dispatch providers.
Four read-only easing scalars add sixteen bytes. Observer and invalidation calls remain explicit fixture controls.

Physics restores the original archive constructor and clear-reference frames.
Actual allocation, free operations, and Windows memory calls participate in focused checks.
Twenty other generated functions remain unchanged. Cold pools and complete archive startup remain unqualified.

Both shared Win32 Debug and optimized Release libraries build.
The gated rebuilt Debug checker passes.
Focused reconstructed checks pass 13,756 groups per configuration against exact current archive origins.
The menu audit needed a corrected selected-object path and bounded compiler-private label matching.

Its canonical owner scan now uses archive members, so old mutable build paths and orphan objects do not define the evidence.
The affected static checks pass.
Production source and fixture results remain unchanged by these audit corrections.

The actual 169-object transport component still does not link.
Thirty-one symbols resolve with no additions, reducing its unresolved count from 1,078 to 1,047 in both configurations.
The remaining model storage, complete initialization, rendering output, and full-game compatibility remain unproved.
No original executable runs. All original assets and analysis remain local.
### Previous batch: model row, perspective regions, initialized allocation, transport views, and row drawing

This batch adds fifteen complete bodies with 9,242 native bytes and 2,804 disassembly rows.
One existing allocator frame receives a 29-byte, eleven-instruction correction and no new function credit.
No data owner or import glue is added. The inventory reaches 5,630 address-associated bodies.

Core adds the full model-row refresh, damage and force providers, and two readable helpers.
Three large frames preserve 6,743 native bytes and all 360 named fields with static qualification.
The readable helpers retain raw state bits, public argument aliases, extended floating results, and owned heat storage.
The networking role adds five readable transport-view functions, credited once to core.
They preserve ordered public-word accesses, overlapping forward copies, and actual consumed return interfaces.

Graphics adds matrix capture, clipping reset, and viewport intersection with actual matrix and frustum providers.
Menus adds row drawing and its actual viewport getter, composed with ten existing direct providers.
Their native frames retain published scratch words, callback ordering, and x87 operations.
Controlled renderer and OpenGL leaves do not prove rendered output.

The allocator correction restores the original public output and result homes.
Both old objects fail the targeted regression check. Both corrected objects pass with actual initialized registration and memory providers.
The full manager startup and teardown remain unqualified.

Both shared Win32 Debug and optimized Release libraries build. The gated rebuilt Debug checker passes.
Focused reconstructed checks pass 4,219,760 groups per configuration against exact current archive origins.
All five independent static reviews pass within their stated scopes.

The actual 169-object transport component still does not link.
Its unresolved count changes from 1,044 to 1,078 in both configurations.
Four old providers resolve. The newly entered row graph exposes 33 unowned row views and five existing lookup views.
The 38 added storage dependencies remain explicit; no guessed data owner hides them.

The large model frames still need composed execution checks.
State initialization, rendering output, complete startup, and drop-in compatibility remain unproved.
No original executable runs.

### Previous batch: model lookups, perspective apply, capacity defaults, binary dispatch, and row visibility

This batch adds 36 complete bodies with 3,674 native bytes and 1,151 disassembly rows.
Nineteen bounded owners add 295 bytes. Two import cells add eight glue bytes and receive no native owner credit.
No existing function receives a correction or new credit.
The inventory reaches 5,615 bodies. This count does not prove complete game compatibility.

Core adds five readable model-frame lookups and eleven shared binary floating dispatcher bodies.
The lookups retain wrapped indices, volatile float reads, and extended x87 results.
The dispatcher supplies its complete remainder path, classification matrix, postdispatcher, and Pentium fallback.
Its fourteen owners include the complete descriptor, bounded maps, and numeric constants.
The networking role recovered this shared CRT path; the inventory credits it once to core.

Graphics adds the complete perspective apply and optional clip methods with their matrix providers.
Five frames preserve 1,674 native bytes. One readable forward copy covers 103 native bytes.
Its complete camera path string owns 65 bytes; following padding and a separate duplicate receive no credit.
OpenGL calls remain explicit fixture controls. These checks do not establish rendered-image equivalence.

Physics adds a concrete capacity default through its actual base registration, default dispatch, and deletion providers.
Its readable callback preserves signed division and the two branches' different pointer-capture order.
Four owners add 28 bytes. Constructor and destructor IAT cells remain separate implementation glue.
Existing manager Begin and registry providers receive no duplicate credit.
Menus adds the actual row hide and show methods with fresh callback reads and the original selected-child tail frame.

Both shared Win32 Debug and Release libraries build. The gated rebuilt Debug checker passes.
Focused reconstructed checks pass 2,432,325 groups per configuration against current archive objects.
Independent static reviews pass within each packet's stated scope.
The CRT normal audit driver initially used the wrong reference-object folder.
Its corrected path and affected static checks pass; production source remains unchanged.

The actual 169-object transport component still does not link.
Only 006C522A resolves, with no added unresolved symbols. The count changes from 1,045 to 1,044 in both configurations.

That earlier checkpoint retained all 5,074 bytes of row refresh 0054D610 without a source body.
The new batch supplies the body with static qualification.
Its force and damage providers, full manager startup, drawing, rendering output, and complete game startup remain unqualified.
No original executable runs. No assets or local evidence are uploaded.

Evidence: `.local/core/model-frame-row-refresh-v1/checkpoint.json` and the four area packets in its batch record.

### Previous batch: Controller dependencies, projection state, typed constructors, row population, and model-frame selection

This batch adds 27 complete bodies with 3,453 native bytes and 1,051 disassembly rows.
The row count includes separately printed instruction prefixes.
Forty-eight internal switch bytes receive separate control-flow evidence and no owner credit.
The batch adds no data owners, import cells, or existing-body corrections.
The source inventory reaches 5,579 bodies. This count does not prove complete game compatibility.

Core supplies the controller step's four missing callees and their actual queue and pool-allocation dependencies.
Three complete native frames retain 832 bytes, public words, fresh reads, and x87 order with static qualification.
Three readable bodies cover 203 native bytes and preserve low-byte flags, signed queue tests, wrapped addresses, and atomic pool behavior.
Graphics adds six OGL projection methods and seven Main model-frame selection providers.
The selector retains both native code ranges, two internal switch tables, public-word overwrites, and raw return effects.
The existing shared coefficient tail and query providers receive no new body credit.

Physics adds the exported Boolean and unsigned constructors through their actual base and deferred-registration providers.
Menus adds wide-row population, native vector-end writers, the iterator return, and the real file-list append and refresh path.
Its failed growth retains native partial state and faults; no replacement cleanup or exception behavior is added.
The networking role recovered the seven Main graphics providers; the inventory credits them once to graphics.

Both shared Win32 Debug and Release libraries build. The gated Debug recovery checker passes.
Focused reconstructed checks pass 121,221 groups per configuration against current archive objects.
Independent static reviews pass within each packet's stated scope.
The three core native frames remain statically qualified; no composed controller runtime is claimed.

The actual 169-object transport component still does not link.
Six prior function symbols resolve. The expanded graph exposes one further missing function and 38 data views.
Its unresolved count changes from 1,012 to 1,045 in both configurations.
The actual row-refresh function at 0054D610 and the CRT dispatcher path remain incomplete.

Undefined storage views, complete controller behavior, full game startup, and arbitrary fault-state identity remain unqualified.
No original executable runs. No assets or local evidence are uploaded.

Evidence: `.local/core/track-controller-dependencies-v1/checkpoint.json` and the four area packets in its batch record.

### Previous batch: complete controller step, perspective views, Boolean profiles, row events, and profile collections

This batch adds 37 complete bodies with 7,407 native bytes and 2,198 instructions.
Seven independently bounded owners add 4,161 bytes. It adds no production import cells.
The source inventory reaches 5,552 bodies. This count does not prove complete game compatibility.

Core adds the complete controller step at 0051AAC0 and timing helper at 0051C0B0.
Their 5,128 bytes match both emitted configurations, including all 218 named bindings.
The native aligned scratch frame, pending callback words, x87 operations, and fresh protected reads remain intact.
These two bodies have static qualification only. Four called functions and forty constant views remain undefined.
Graphics adds the complete perspective factory, frustum, orientation, rectangle, matrix initializer, and Main caller.
Physics adds Boolean statistics startup and nine complete Boolean profile methods.
Its six owners include a forty-byte packed profile and a bounded thirteen-pointer table.
Menus adds the actual row hit-test and hover-scroll methods through the existing dispatcher.
Networking adds the profile collection and its actual pool, insertion, lookup, startup, and teardown methods.
Its pool owns sixteen 250-byte nodes and sixteen control bytes, with an independent upper boundary.

Both shared Win32 Debug and Release libraries build.
The four area fixtures pass 15,503 groups per configuration against current archive objects.
Core's new bodies have complete static byte, binding, branch, and frame-anchor checks.
Independent static reviews pass within each packet's stated scope.
The rebuilt Debug recovery checker passes on retry in 0.9 seconds.
A private diagnostic completes all 176 checks without assertions.
The initial thirty-second timeout remains unexplained; no production change was needed.

The actual 169-object transport component still does not link.
Five prior symbols resolve, including the controller step and three startup entries.
The larger reachable graph exposes seven missing functions and 176 data views.
Its unresolved count changes from 834 to 1,012 in both configurations.
This frontier includes existing providers reached through the new controller body.
The complete controller path, full game startup, and arbitrary fault-state identity remain unqualified.
No original executable runs. No assets or local evidence are uploaded.

Evidence: `.local/core/track-controller-step-v1/checkpoint.json` and the four area packets in its batch record.

### Previous batch: controller state, window minimization, memory profiles, menu construction, and ProgramProfile lifetime

This batch adds 36 complete bodies with 2,171 native bytes and 653 instructions.
Eighteen independently bounded owners add 464 bytes. It adds no production import cells.
Two existing functions receive frame corrections across 270 native bytes and 93 instructions.
The source inventory reaches 5,515 bodies. This count does not prove complete game compatibility.

Core adds five controller state, numeric and lap callback functions.
The readable countdown retains fresh reads after services and actual random and integer-conversion providers.
Four functions retain 659 native bytes because their pending callback words and x87 values remain visible.
The existing selected-controller getter receives no new-function credit.
Graphics adds the complete window-minimize entry and composes both Main callers and existing drawable getters.
Only ShowWindow is controlled. No real window changes occur.
Physics adds four complete unsigned memory-profile lifecycles and nine genuine virtual methods.
Four packed profiles, twelve complete strings, the native format and a thirteen-slot table have independent owner bounds.
Menus adds the actual kind-sixteen file-list constructor, including its public cursor, style packet and real row-list child.
Networking adds ProgramProfile startup and exit providers, then corrects its existing destructor and runtime release frames.
Its fixture composes actual nonempty teardown, CRT exit handling, memory operation and Windows GlobalFree.

Both shared Win32 Debug and Release libraries build. The gated Debug recovery checker passes.
Focused reconstructed checks pass 158,342 groups per configuration against current archive object payloads.
These checks include explicit controlled boundaries; their full implementations receive no recovery credit.
Independent reviews and complete native byte, binding, owner and frame checks pass within their stated scopes.

The actual 169-object transport component still does not link. Its unresolved count changes from 836 to 834.
Six prior symbols resolve. Four unowned controller constants become visible.
The full controller step, real interface callbacks, full game startup and arbitrary fault-state identity remain unqualified.
ProgramProfile storage and several interface and constant views remain unowned.
No original executable runs. No assets or local evidence are uploaded.

Evidence: `.local/core/track-controller-state-v1/checkpoint.json` and the four area packets listed in its batch record.

### Previous batch: controller queries, texture sizing, region startup, menu construction, and archive destruction

This batch adds 17 bodies with 1,922 native bytes and 577 instructions.
One independently typed byte guard adds one data owner. It adds no production import cells.
Five existing bodies receive frame corrections across 693 native bytes and 243 instructions.
An existing memory-operation table retains forty internal control-flow bytes and receives no new owner credit.
The source inventory reaches 5,479 bodies. This count does not prove complete game compatibility.

Core adds five controller and rule providers. Three use readable C++ with ordered public effects.
Two numeric entries retain all 407 native bytes, including x87 rounding and original public argument words.
Graphics adds four texture-sizing providers. Readable algorithms retain unsigned clamps, fresh field reads and full return values.
Physics adds five custom-region startup providers and one proven byte guard. It reuses the existing 256-record array.
Menus adds three complete row-list construction and disposal providers.
Networking corrects five existing functions in the actual manager, recursive tree, free, operation and direct-free chain.
Its reconstructed fixture executes real Windows GlobalAlloc and GlobalFree with nonempty trees and zero-reference buffers.

Both shared Win32 Debug and Release libraries build. The gated Debug recovery checker passes.
Focused checks pass 109,048 groups per configuration with exact current archive payload checks.
Independent reviews and complete native byte, binding, owner and frame checks pass within their stated scopes.
The first physics audit selector mixed functions with overlapping object offsets. Its corrected selector uses the exact function.
No production change was needed for that audit correction.

The actual 169-object transport component still does not link. Its unresolved count changes from 837 to 836.
Four prior providers resolve. Three unowned data views become visible: the rules object, query scale and existing renderer scalar.
No owner extent is invented to make the link succeed.
Full controller stepping, complete game startup, arbitrary fault-state identity, other memory-operation runtime cases,
and complete renderer/rules ownership remain unqualified. Explicit fixture service controls remain documented.
No original game executable runs. No assets or local evidence are uploaded.

Evidence: `.local/core/track-controller-query-v1/checkpoint.json` and the four area packets listed in its batch record.

### Previous batch: track-frame completion, convex regions, profile startup, archive management, and menu input

This batch adds 35 bodies with 2,123 native bytes and 730 instructions.
Twelve complete owners add 1,512 bytes. It adds no production import cells.
Two existing bodies receive corrections across 106 native bytes and 36 instructions.
The source inventory reaches 5,462 bodies. This count does not prove complete game compatibility.

Core adds four track-frame providers with 185 bytes and 58 instructions.
Both configurations pass 1,300 native-reference comparisons with eight actual object origins.
Activation and spacing retain 103 exact bytes, including the original public and pending argument words.
The final drafting-list pass and bank detachment use readable C++ with complete call and state-effect proofs.
Their private frames, flags and incidental registers remain unqualified.

The phase query and drafting callback remain controlled. Full race startup and drafting math remain unqualified.

Graphics adds eight convex-region providers with 346 bytes and 100 instructions.
The actual Main factory call reaches the renderer factory and both complete class interfaces.
Seven spans retain 279 exact bytes. The readable constructor retains native store order in allocated storage.

Four owners cover two complete tables and two strings, totaling 115 bytes.
Both configurations pass 4,634 groups with fifteen actual origins and twelve floating-point controls.
Actual allocation, reference counting, table callbacks and memory dispatch compose.

The existing 29-byte allocator now publishes its native size word and child argument packet.
Saved old objects fail the packet check. Corrected objects retain all native bytes and pass.
A uniqueness check now distinguishes equal virtual addresses in different original DLLs.
No original renderer runs and no display changes occur.

Physics adds thirteen integer-profile and startup providers with 407 bytes and 143 instructions.
The complete derived table has thirteen slots. Two additional slots extend the initial eleven-slot proposal.
Seven owners cover 173 bytes, including the 52-byte table and independently sized 46-byte object.
Fresh Main allocation and matching exported type evidence establish that object size.
The existing 77-byte base constructor now preserves its original public and pending words.

Both configurations pass 471 actual startup groups with 38 origins and 1,012 controlled boundary comparisons.
All fourteen complete native and emitted control-flow graphs pass their stack checks.
Actual profile registration, deferred storage and exit cleanup compose within the stated startup cases.
Scan and format callbacks remain controlled. These cases do not qualify the actual formatting engines or complete profile-manager startup.

Networking adds four archive-manager startup bodies with 42 bytes and ten instructions, attributed to physics.
Its independently bounded packed manager owns 1,224 bytes for a header and twenty records.
Both configurations pass 47 groups with twelve actual origins and the real initializer-table slot.
The constructor, reset, shared-reference cleanup and CRT registration compose.
Zero-count frees and nonempty recursive trees remain unqualified.
Existing destructor `100098E0` still has a Debug free-packet gap: S-40 instead of native S-16.

The shared 169-object transport link loses eight unresolved definitions across core, profile and archive-manager work.
Both configurations now have 837 unresolved symbols, down from 845, with no new unresolved symbols.
The archive-manager-only private check closes two of those definitions.
The component still fails to link. Full-game recovery remains active.

Menus adds six connected input, scrolling and observer providers with 1,143 bytes and 419 instructions.
Both configurations pass 411 groups with 49 runtime origins and one allocator origin for static review.
The complete input dispatcher covers mouse, tick and key paths, including its final return.
Native callback frames, fresh packet flags, captured popup rows and raw partial-register returns pass.
Borrowed table words receive no owner credit.

The shared Debug and optimized Release libraries pass. The gated Debug recovery checker passes.
All five areas pass current archive-member checks and independent static reviews.
The checkpoint is `.local/core/track-frame-followup-v1/checkpoint.json`.
No original game executable runs. No commit, pull request or upload occurs.

### Previous checkpoint: Thread cleanup, renderer errors, persistent startup, file reads, and menu disposal

This batch adds 24 bodies with 2,705 native bytes and 1,010 instructions.
Five complete scalar owners add 26 bytes. It adds no production import cells.
Eight existing bodies receive corrections across 1,095 native bytes and 364 instructions.
The source inventory reaches 5,427 bodies. This count does not prove complete game compatibility.

Core adds thread cleanup at `006CFAC8`, with 30 native bytes and eight instructions.
Both configurations pass 233 groups with 25 actual object origins.
These checks use real Windows heap, TLS, threads, and software exception delivery.
Another 96 comparisons check cleanup ordering and full return values against the native reference.
The readable C++ implementation has different private frames and flags. Those details remain unqualified.
Full CRT startup, other heap modes, and hardware exception faults remain outside these checks.

Graphics adds eleven error providers with 1,861 native bytes and 713 instructions.
Three owners cover 24 bytes. The maximum constant and startup mode remain unowned views.
Both configurations pass 76,680 groups with twenty actual origins and twelve floating-point controls.
Actual renderer error providers now compose with the existing power and gamma functions.
Each mode has 18,816 power cases and 1,536 gamma cases without a controlled math dispatcher.
Register TEST commutations and one shorter AND encoding have explicit equivalence checks.
Exception publication and display services remain controlled. Lazy TLS startup remains unqualified.

Physics adds five persistent-service startup bodies with 72 native bytes and 25 instructions.
Three existing CRT bodies receive corrections across 277 bytes and 75 instructions.
Two independently bounded guard bytes receive owner credit.
Both configurations pass 440 groups with twenty actual origins.
The actual first initializer slot composes with registration and reverse cleanup.
The other initializer slots and lower startup services remain controlled.

Networking corrects five lower file-read bodies with 818 native bytes and 289 instructions.
Both configurations pass 325 groups with 29 actual origins.
Native local frames, callback-visible public words, and captured descriptor state now match.
ReadFile and SetFilePointer remain controlled imports. No real file or network connection opens.
The shared physics initializer removes one transport reference in both configurations.
The transport component still has 845 unresolved symbols, with no new unresolved symbols.

Menus adds seven file-list lifecycle bodies with 742 native bytes and 264 instructions.
Both configurations pass 325 groups with 48 runtime origins and one allocator origin for static review.
Complete byte, binding, frame, sizing, callback, and late-publication checks pass.
Borrowed tables receive no owner credit.

The shared Debug and optimized Release libraries pass. The gated Debug recovery checker passes.
Focused checks use exact current archive members. Independent static reviews pass.
The checkpoint is `.local/core/crt-thread-lifecycle-v1/checkpoint.json`.
No original game component runs. No commit, pull request, or upload occurs.
The full-game goal remains active.

### Previous checkpoint: CRT composition, renderer power, exit frames, file refills, and menu observers

This batch adds eighteen bodies with 2,194 native bytes and 773 instructions.
Fourteen complete scalar owners add 112 bytes. It adds no production import cells.
The inventory reaches 5,403 bodies. This inventory does not count complete, qualified replacements.
Fifteen existing bodies receive corrections across 1,349 native bytes and 451 instructions.
Eleven other existing CRT bodies receive composition checks, without new function credit.

Core composes the actual Main CRT error providers across 1,861 native bytes and 713 instructions.
All complete bytes and named bindings match. Six existing data payloads cover 48 checked bytes, without new owner credit.
Both configurations pass 328 descriptor groups with 26 actual origins and 2,160 packet groups with 45 actual origins.
The fixtures cover 24 precision, rounding, and fast-mode combinations.
Seventy-two cases check actual exception-record publication through a controlled Windows import.
Sixteen cases check both handler-selector branches, thread error numbers, and preserved Windows error state.
The fixtures use actual seeded TLS providers. First-use allocation, fatal paths, and real exception delivery remain outside these checks.
Earlier documentation incorrectly called the existing Main dispatcher unresolved. Those earlier fixtures only omitted it.

Graphics adds fourteen renderer power bodies with 1,536 native bytes and 553 instructions.
Twelve spans retain 1,046 exact bytes after checked bindings.
The 467-byte kernel has two proved register TEST commutations. The 23-byte binary entry has a proved near-jump expansion.
Fourteen scalar owners cover 112 bytes. Independent typed references, neighboring payloads, permissions, and ownership checks establish their bounds.
Both configurations pass 61,392 groups across twelve floating-point controls and thirteen actual origins.
Fast mode zero has 14,412 power cases and 1,440 gamma cases without controlled-dispatch entry.
Fast mode one has 28,224 power cases and 2,304 gamma cases without controlled-dispatch entry.
Other cases use the explicit renderer error-dispatch boundary and do not qualify final error-handled numeric output.
The fast-mode word remains an unowned view. Loader zero-fill does not prove the complete startup mode.
All display API cells remain controlled. The checks do not change the host display.

Physics corrects ten existing exit-registration, exit-iteration, and pool-getter bodies with 499 native bytes and 162 instructions.
The complete 165-byte exit body includes its returning termination tail.
Thirteen neighboring functions retain complete payloads and bindings. Eight selected actual-origin slices retain complete payloads and bindings.
Both configurations pass 1,653 groups across 87 actual origins, including 166 exit cases and 1,487 earlier node cases.
Actual heap, locking, registration, reverse iteration, and late public-word reads compose.
OS heap services, critical sections, returning termination, and fatal callbacks remain controlled boundaries.
Small-heap modes, SEH faults, pool extents, full startup, and complete teardown remain unqualified.

Networking corrects five existing refill and stream-read bodies with 850 native bytes and 289 instructions.
Both configurations pass 256 groups with fourteen actual origins.
The actual scalar, buffered, raw, fread, copy, and locking providers compose.
Two preserved baseline regressions fail as expected. Corrected public refill words and fread state pass.
The lower CRT read remains controlled. The service dispatcher's private-frame equivalence remains unqualified.
The actual transport component still has 846 unresolved symbols. No symbols close or appear in this batch.

Menus adds four observer registration and removal bodies with 658 native bytes and 220 instructions.
Both configurations pass 279 groups with 38 runtime origins and one additional canonical allocator origin for static review.
Complete byte, binding, frame, partial-register, allocation, copying, and late-publication checks pass.
Borrowed table views and complete interface bounds remain explicit limits.

The shared Debug and optimized Release libraries pass. The Debug recovery checker passes its import and execution checks.
Normal fixtures use exact current archive members. Independent static reviews check the bounded proofs.
The checkpoint is `.local/core/x87-dispatch-composition-v1/checkpoint.json`.
No original game component runs. No commit, pull request, or upload occurs.
The full-game goal remains active.

### Previous checkpoint: descriptor frames, allocator callers, file reads, gamma controls, and menu selection

This batch adds nineteen complete bodies with 986 native bytes and 295 instructions.
Five complete readonly scalar owners cover 24 bytes. Four true import cells add sixteen glue bytes without native body or owner credit.
The source inventory reaches 5,385 bodies. It remains separate from complete, qualified replacements.
Nine existing functions receive corrections across 2,740 native bytes and 936 instructions, with no new-body credit.

Core corrects descriptor startup, descriptor construction, and the quantizer: three existing bodies with 339 native bytes and 108 instructions.
All complete bytes match after checked bindings. Five neighboring functions retain all previous bytes and relocations.
Startup retains seven twenty-byte packets and its eighty-byte then sixty-byte cleanup.
The constructor retains its fifth-word overwrite and late span read, including output at its original first argument.
The quantizer retains the nested FTOL result at original entry addresses S-24 through S-17 before reading both bounds.
The saved baseline fails this overlap regression in both configurations. The corrected body passes.
Two readonly range owners at `006F6EDC` and `006F6EE0` add eight bytes.
Both normal configurations pass 130 descriptor groups with fifteen actual origins and 1,080 packet groups with 34 actual origins.
The packet fixture now uses the actual startup values and seven existing descriptor owners.
Those earlier fixtures omit the existing CRT exception dispatcher. The later composition packet checks its actual masked-error providers.

Physics corrects four more node-allocation callers with 2,270 native bytes and 791 instructions.
All seven identified RTS direct callers now retain their native node packets.
Both configurations pass 1,487 groups using 73 actual origins.
All four complete bodies, eight unchanged neighbors, seven selected ranges, and full control-flow ledgers pass.
The actual node allocator, pool getters, key copying, and comparison providers compose.
Pool and guard extents, exit registration, complete initialization, and deeper provider limits remain explicit.

The networking work adds four Physics scalar-read and filename bodies with ninety native bytes and 39 instructions.
It also corrects two existing read-dispatch bodies with 131 native bytes and 37 instructions.
Four proven Main import cells bind these real RTS entries and cover sixteen glue bytes.
Both configurations pass 174 groups with nine actual origins.
The actual buffered reader, preparation, file operation, raw name provider, and BFF header caller compose.
Read callbacks and dispatch services remain controlled. Refills and unrelated operations remain unentered.
The current transport link check drops from 850 to 846 unresolved names in both configurations.
Exactly four imports close and no new names appear. The component still does not link.

Graphics adds ten gamma-control bodies with 477 native bytes and 107 instructions.
Three readonly scalar owners cover sixteen bytes. Existing storage supplies the other constants and state views.
The builder retains its complete native local frame, 1,536-byte ramp, pending power packet, and nested FTOL result words.
Phase helpers return before each native child call uses those original addresses.
Both configurations pass 22,208 groups with seven actual origins and twelve masked floating-point control settings.
All ten native reference spans, 131 exact new bytes, actual 39-byte FTOL provider, scalar payloads, and independent frame review pass.
The actual 25-byte power wrapper reaches genuine unresolved kernel `10059662`.
The fixture controls that kernel and all three device API cells. It does not change the host display.
These checks qualify instruction order, arguments, and publication. Native numeric gamma behavior remains unqualified.

Menus adds five file-list selection bodies with 419 native bytes and 149 instructions, without new owners.
Both configurations pass 218 groups using 35 actual origins.
Complete byte, binding, and frame checks retain packed rows, partial EAX, fresh storage, public-word mutation, and observer epochs.
The eight-byte range output and pending parent event word remain at their native addresses.

The shared Debug and optimized Release libraries pass. The current Debug recovery checker passes its import gate and execution check.
Normal fixtures and independent reviews consume the exact current archive members.
The checkpoint is `.local/core/track-descriptor-frames-v1/checkpoint.json`.
Original game components never run. No commit, pull request, or upload occurs.
The full-game goal remains active.

### Previous checkpoint: car packet queries, texture budgets, persistent nodes, file pools, and scroll notifications

This batch adds thirty complete bodies with 1,170 native bytes and 366 instructions.
Thirteen complete scalar and registry owners cover 172 bytes. No import glue is added.
The source inventory reaches 5,366 bodies. This remains separate from qualified complete replacements.
Nine existing physics bodies receive corrections across 1,509 native bytes and 551 instructions, with no new-body credit.

Core adds twelve car-packet queries with 597 native bytes and 192 instructions.
Nine exact ABI bodies retain 522 bytes. Three integer helpers use readable C++.
Eight readonly scalar owners cover forty bytes. Writable query inputs remain borrowed views.
Both configurations pass 1,155 query groups with fourteen actual origins and twelve x87 control settings.
The existing 523-byte packet builder now composes all twelve actual queries and the actual quantizer, model, packet, and clock providers.
Another 1,080 groups per configuration use 23 actual origins, with no substitute function aliases.
These check all packet bytes, pending query arguments, the original public-word overwrite, and output at that same address.

Graphics adds seven texture-budget bodies with 286 native bytes and 73 instructions.
Four scalar owners cover 32 bytes: 24 readonly bytes and eight writable bytes. Alignment receives no owner credit.
Both configurations pass 7,872 groups with four actual origins and twelve masked x87 control settings.
The actual conversion provider, native status decisions, public double words, raw ST0, and live underlying x87 values compose.
An independent source, native-byte, argument, and owner review passes.
Three budget words remain unsized views. Complete renderer integration remains unproved.

Physics corrects allocation, class insertion, hash insertion, publication, copying, and factory frames.
The connected transfer chain now retains the allocator output and all original public and pending words above its helper frames.
Both configurations pass 1,374 groups with 63 actual origins.
Complete corrected bodies and fifteen unchanged neighbors pass native byte and binding checks.
The frame ledger covers all 551 instructions, joins, returns, and both entry residues.
Other caller, pool, exit-registration, and service-initialization limits remain explicit.

Networking adds six file-pool startup and lifetime bodies with 55 native bytes and seventeen instructions.
The complete twenty-record registry at `1003BD80` owns 100 bytes and excludes the next independent byte at `1003BDE4`.
Both configurations pass 54 groups using seven actual origins, including the actual exit-registration and lock providers.
The canonical original CRT table has one binding to the recovered initializer. Complete CRT startup invocation remains unproved.

The current transport link check has 850 unresolved names in each configuration, down from 854.
Thirteen names close: the pool owner and initializer, nine packet queries, and two scalar constants.
Nine genuine storage views become visible through the connected query graph. They remain unresolved.
The component still does not link into a working transport executable.

Menus adds five scroll-notification bodies with 232 native bytes and 84 instructions, without new owners.
Both configurations pass 185 groups using 31 actual origins.
The complete bodies retain partial EAX, native tails, captured counts, fresh child cells, and the pending focus word.
The candidate interface table remains an unsized view.

The shared Debug and optimized Release libraries pass. The current Debug recovery checker also passes its import gate and execution check.
Focused normal fixtures consume those exact archive members. Original components never run.
An unintended Debug build used the preceding source list before integration; its separate local receipt gives it no final-build qualification.
The final integrated builds and their receipts are distinct.
The evidence checkpoint is `.local/core/car-packet-queries-v1/checkpoint.json`.
The full-game goal remains active. No commit, pull request, upload, or original game execution occurs.

### Previous checkpoint: embedded car interface, adapter lifetime, persistent frames, tokens, and scroll values

This batch adds 26 complete address-associated bodies with 1,942 native bytes and 626 instructions.
Three complete readonly table owners add 68 bytes. One import cell adds four bytes of glue.
The inventory reaches 5,336 bodies. It remains distinct from complete, qualified replacements.
Three existing bodies receive corrections across 938 native bytes and 340 instructions, with no new-body credit.

Core adds eighteen bodies for the embedded car interface, setup, copies, auxiliary views, and packed status output.
They cover 1,343 native bytes and 418 instructions. The complete ten-slot table at `006F3DC4` adds forty owner bytes.
Twelve bodies match all 1,171 native bytes after checked bindings. Six helpers use readable C++.
Both configurations pass 790 groups using fourteen actual object origins.
Independent review caught and corrected a draft helper that reread an overwritten public argument.
Nine unresolved query providers prevent runtime qualification of the 523-byte packet path.

Physics corrects existing persistent release `10001AD0` and transfer `10002000`, with 774 native bytes and 262 instructions.
The release retains its native nested deletion flag. The transfer retains its native 96-byte scratch and public caller words.
Both configurations pass 1,323 groups using 63 actual objects. The complete corrected bodies match native bytes after checked bindings.
Deeper allocator output at `100027C0`, class/hash/factory frames, and service initialization remain separate obligations.

Graphics adds five adapter factory, capability, label, and lifetime bodies with 188 native bytes and 62 instructions.
Two readonly table owners add 28 bytes. Both configurations pass 101 groups using fifteen actual objects.
The actual allocator and free paths retain their native published words. Independent frame and owner review passes.

The networking packet adds one Physics token entry with 101 native bytes and 49 instructions.
Its true import cell adds four bytes of glue. The existing 164-byte tokenizer also receives a correction.
Both configurations pass 39 groups using six actual origins, including the canonical thread-data provider.
The tokenizer captures delimiters before that call and preserves its native public-word overwrite.

The transport component still fails to link, with 854 unresolved names in both configurations.
The token import and embedded table close. The larger car graph exposes nine queries and six data views.
These dependencies remain unresolved. The isolated token packet's earlier private frontier was 840 names.

Menus adds two scroll-value bodies with 310 native bytes and 97 instructions, without new owners.
Both configurations pass 163 groups using 29 actual objects.
The attachment builder retains its pending child word, late public reads, captured values, and partial EAX result.

The shared Debug and Release libraries build successfully. The current Debug recovery checker passes.
No original game executable or DLL ran. The complete game remains unrecovered, and the full reconstruction goal stays active.

### Previous checkpoint

### Car snapshots, SpanningVertexList, noise drawing, directory enumeration, and scroll groups

This batch adds 34 complete address-associated bodies with 6,972 native bytes and 2,391 instructions.
Thirteen complete owners add 206 bytes. Three import cells add twelve bytes of glue.
The source inventory reaches 5,310 bodies. This count does not prove complete replacements.
Two existing bodies receive corrections across 49 native bytes and sixteen instructions, with no new-body credit.

Core adds nine bodies for SVCarDescriptor, protected-double construction, and service tree insertion.
They cover 1,912 native bytes and 675 instructions. Two owners add 28 bytes.
Both configurations pass 159 connected groups using thirty actual object origins.
Five ABI bodies match all 615 native bytes after checked bindings.
The embedded table at `006F3DC4` remains an unsized borrowed view.

Physics adds seventeen SpanningVertexList bodies with 3,850 native bytes and 1,357 instructions.
Eight complete owners add 158 bytes. Both configurations pass 1,282 connected groups using 53 actual objects.
The two existing helper files gain internal exports. Their old native bodies and bindings remain unchanged.
Eleven focused groups also check memory-free routes.
The deeper scratch graph under RTS `10002000` remains an integration limit.
Existing RTS release `10001AD0` also moves its nested delete-flag word in the current C++ provider.
The Spanning bodies preserve their native release packet; this deeper provider still needs a separate correction.

Graphics adds two noise-overlay bodies with 511 native bytes and 161 instructions.
Two scalar owners add twelve bytes. Both configurations pass 1,128 groups across twelve floating-point controls.

The directory packet adds two Physics bodies with 206 native bytes and 57 instructions.
Its finder owner adds eight bytes; two import cells add eight bytes of glue.
Both configurations pass 31 groups with eight actual object origins.
The current transport component still fails to link with 841 unresolved symbols in each configuration.
Five former gaps close, including the car factory and timestamp import. One genuine borrowed table view becomes visible.

The complete RTS timestamp at `10012F00` adds one Physics body with 27 bytes and ten instructions.
The existing Main tail at `005CFCFC` now uses its real import binding and receives no new-body credit.
The double constructor now preserves the timestamp result words that overlap earlier argument words.

Menus adds three scroll-group bodies with 466 native bytes and 131 instructions, without new owners.
Both configurations pass 124 connected groups. The existing 43-byte resource allocator now preserves its native public output home.
That correction passes 288 focused groups per configuration and the manager and registry regressions.

The shared Debug and Release libraries build successfully. The current Debug recovery checker passes.
All checks run reconstructed code through controlled boundaries. No original game executable or DLL ran.
The complete game remains unrecovered, and the full reconstruction goal stays active.

### Previous checkpoint

### Snapshot descriptors, StateMorph, PIFF reading, texture filters, and repeat-button values

This batch adds 41 complete address-associated bodies with 3,925 native bytes and 1,412 instructions.
Eight complete owners add 178 bytes. Five RTS import cells add twenty bytes of glue.
The inventory reaches 5,276 bodies. It remains distinct from qualified replacements.

Core adds nineteen bodies with 1,392 native bytes and 534 instructions.
They cover WeekendInfoDescriptor and SessionInfoDescriptor construction, archive transfer, publication, class names, and deletion.
They also cover car-record copying, configuration comparisons, and protected-double pool return.
Two complete tables and two writable class names add 68 owner bytes.
The existing model-record owner and session-index view remain shared.

The factories and archives retain their original output and pending object words.
The comparisons retain partial EAX results, narrow loads, signed counts, and x87 unordered behavior.
The pool return retains atomic bucket claims, signed division, fresh reads, and its public pointer overwrite.
Both configurations pass 27 snapshot groups and 112 comparison and pool groups.
The SVCarDescriptor factory and its larger construction, archive, deletion, and tree graph remain outside this batch.

Graphics adds five bodies with 501 native bytes and 148 instructions, without new owners.
Main configuration access reaches the actual OGL configuration and texture-filter providers.
The filter traversal samples both GL function pointers once, preserves x87 widths and status tests, and reloads live flags and tree links.
Both configurations pass 3,233 groups with twelve floating-point controls and five actual origins.
GL calls remain controlled fixture boundaries.

Physics adds ten StateMorph bodies with 518 native bytes and 197 instructions.
Four complete owners add 110 bytes for its table, two names, and registration record.
Copy retains the original allocator output and pending words. Clone, archive, deletion, and registration retain their native call order.
Both configurations pass 1,006 groups with 43 actual objects.
The existing deeper Morph archive transfer-home limit remains unqualified.

Six additional physics bodies recover PIFF reading with 751 native bytes and 288 instructions.
They preserve recursive parsing, callback packets, public count and output words, raw results, and seek dispatch.
Both configurations pass 105 groups with nine actual origins.
Five real import cells connect existing Main thunks to these RTS providers.

Menus adds the complete 763-byte, 245-instruction alternate repeat-button constructor, without new owners.
Its fourteen public words retain bitmap outputs, cached resources, and late coordinate reads.
The complete body matches after 36 checked address bindings.
Both configurations pass 400 groups with 36 actual objects, including 71 new groups.

Both shared MSVC Win32 Debug and optimized Release library builds pass.
The Debug recovery checker passes. Current archive members, native spans, table targets, and independent reviews pass their focused checks.
The actual transport component closes nine symbols and still fails with 845 unresolved symbols in each configuration.
Five closures come from PIFF imports; four come from the connected snapshot providers.
No successful transport or game executable link is claimed.

Private return addresses, incidental registers, exceptional fault states, and complete runtime behavior remain unproved.
The full game remains incomplete. No original game component runs, and no original assets or private extracts leave the workspace.


### Background-state archives, numeric groups, LodMorph, PDevice, and renderer I/O

This batch adds 37 complete address-associated bodies with 2,876 native bytes and 1,017 disassembly records.
Five complete data owners add 254 bytes. Five RTS import cells add twenty bytes of glue.
The inventory reaches 5,235 bodies. It remains distinct from qualified replacements.

Core adds nine complete background-state update and archive bodies with 1,482 native bytes and 507 records, without new owners.
Six readable bodies cover 748 native bytes. Three frame-sensitive bodies match 734 native bytes after checked code and data bindings.

The archive keeps its original large frame, temporary object word, and two tree prefixes.
The writer retains its original public argument word through persistent-object transfers.
Cleanup retains callback reloads, signed count tests, pool registration order, and the two different final count rules.
Both configurations pass 75 focused groups with actual stack-probe and traversal providers.

The snapshot factories, copy, and comparison providers remain genuine unresolved dependencies.
Lower archive, context, release, pool, and transport services remain controlled fixture boundaries.
These controls supply no recovered implementation or complete background-service qualification.

Graphics corrects fourteen existing bodies with 1,532 native bytes and 463 records, without new-body or owner credit.
Main change-directory, close, and open tails retain the incoming packets.
Eight RTS dispatch entries retain their original output, result, pending argument, and five-word operation addresses.
The complete 700-byte open routine uses a readable body with its original outer frame and explicit child words.
Output publication retains its effect on pending name and drive arguments.
The first append preserves DWORD copying, allocator-word publication, then the final byte copying.

Both configurations pass 205 base groups and 205 groups with the actual allocator, operation, defaults, and data providers.
The composed fixture uses ten actual origins. Lower filesystem services and unknown scalar callback frames remain explicitly unqualified.

Physics adds ten complete LodMorph bodies with 518 native bytes and 197 records.
Four complete owners add 106 bytes for the table, two terminated names, and registration record.
Copy retains its original context/output word and the allocator's published operation and pending words.
Archive calls retain the new provider's original argument and version words.
Both configurations pass 936 groups with forty actual objects, including all 866 preceding RegionMorph groups.
The existing deeper Morph archive transfer-home limit remains unqualified.

Menus adds nine complete numeric repeat-group bodies with 486 native bytes and 163 records.
One full readonly table adds 148 bytes and binds all thirty-seven targets to actual providers.
Seven ABI bodies match 274 native bytes. Two readable bodies cover the other 212 bytes.

The constructor retains its public signed group ID. Label refresh retains the original eighty-byte buffer and pending format arguments.
Both configurations pass 97 groups with twenty-five runtime objects. The static audit includes the existing factory as a twenty-sixth object.

The empty geometry entry is the genuine native RET 16 body and supplies no drawing behavior.

Networking adds nine complete PDevice and connected Windows-handle bodies with 390 native bytes and 150 records, without owners.
Five real RTS import cells bind existing Main device thunks to the new providers.
Seven ABI bodies match 348 native bytes. Two readable bodies cover forty-two bytes.
Both configurations pass 42 groups with actual handle and allocator providers. Device and file APIs remain controlled.

The actual transport component link closes five PDevice imports and the background-state update entry.
It exposes eleven genuine background dependencies and still fails with 854 unresolved symbols in each configuration.
The separate immutable PDevice-only baseline retains its 844-symbol frontier. No successful component link is claimed.

Both shared MSVC Win32 Debug and optimized Release library builds pass.
Current archive members, native spans, table targets, and independent reviews pass the focused checks.
Private return addresses, incidental registers, exceptional fault states, and complete runtime behavior remain unproved.
The full game remains incomplete. No original game component runs, and no original assets or private extracts leave the workspace.


### Session construction, draw banks, selection groups, Morph loading, and transport storage

This batch adds forty-four complete address-associated bodies with 9,721 native bytes and 3,465 instructions.
Ten complete data owners add 29,910 bytes. The batch adds no import glue.
The inventory reaches 5,077 bodies. It remains distinct from qualified replacements.

Core adds six bodies with 2,656 native bytes and 848 instructions, without new owners.
They supply complete engine construction, two startup entries, profile application, a float record constructor, and the protected float getter.
The constructor initializes sixteen protected records and shares the original public word across its final setters.
Configuration retains actual public conversions, twelve-byte scratch, pending locks, the captured random slot, and floating operation widths and order.
The heading capture precedes clearing its possible scratch alias.
The getter matches all forty-six native bytes except its two proven call relocations.
Both startup entries match thirteen native bytes except proven relocations.
The float constructor matches the qualified integer constructor under explicit pool, mask, guard, size, and initializer bindings.
Its complete native and emitted comparisons are separate proofs.
Configuration checks pass 29,832 base groups with twenty-three actual objects and 55,464 probe groups with twenty-two actual objects per configuration.
Constructor checks pass 4,656 base groups with twenty-seven actual objects and 5,712 probe groups with twenty-six actual objects per configuration.
Both retain twelve floating-point control settings and actual pool, protected-value, random, conversion, and response providers.
Native CRT invocation, coefficient owners, and complete engine storage extents remain unresolved.

Graphics adds fifteen Main bodies with 1,145 native bytes and 377 instructions.
They supply draw-bank selection and property updates, parent construction and lifetime, and complete pool startup and allocation.
Three complete owners add 15,484 bytes for the parent table, pool slot, and pool storage.
Both four-byte alignment gaps remain excluded.
Both configurations pass 486,002 groups per mode across twelve floating-point control settings.
The composition uses fourteen actual origin objects. The controlled probe uses twelve.
Actual bucket, transition, time, exit-registration, publication, and return providers compose.
The two reused pool providers match all twenty-nine native bytes after proven relocations.
The selector's Boolean result uses the low return byte. Its four native callers discard the upper return bits.
The full draw method and native CRT invocation remain unresolved.

Menus adds fifteen bodies with 1,103 native bytes and 333 instructions.
They supply the complete kind-seventeen selection group and its connected child, focus, and selection helpers.
One complete readonly table adds 128 bytes and binds all thirty-two slots to actual providers.
Both configurations pass eighty-two groups with twenty-four actual objects.
Twelve complete bodies match 563 native bytes except proven relocations.
Checks cover aliased constructor input, actual event words, captured children, and the untouched middle word in the twenty-byte focus packet.
External child creation, resources, manager access, and callbacks remain controlled fixture boundaries.

Physics adds eight Morph descriptor bodies with 4,817 native bytes and 1,907 instructions.
Three complete owners add sixty-four bytes for two terminated names and the registration node.
The complete serializer and destructor handle thirty-one columns across eight groups with current pointers and counts.
The factory retains its actual allocation output four bytes below the entry stack pointer and tests the full allocator result.
Both configurations pass 442 groups with twenty-three actual objects.
Checks cover public version and deletion words, signed vertex limits, failed transfers, and row cleanup before column cleanup.
Five virtual providers and the diagnostic formatter remain unresolved. The Morph table remains a genuine unsized view.

Networking adds three complete owners for zeroed storage with 14,234 bytes and no new bodies.
They bind all four serial records and both complete loopback records to existing providers.
The next serial float and both loopback alignment bytes remain outside these owners.
Both configurations pass forty-seven groups with eighteen actual objects.
Actual startup, acquisition, dispatch, transfer, iteration, and release paths compose.
Serial hardware services remain controlled boundaries. The serial name cache and dynamic TAPI capacity remain unowned.

Debug and Release builds, focused fixtures, and current archive-member checks pass.
The rebuilt Debug checker passes its original-component import gate and runs successfully.
Private helper frames, incidental registers, arbitrary private-frame aliases, concurrent timing, and exceptional fault stacks remain unproved.
The full game and application integration remain incomplete.
No original component ran. All original assets and private evidence remain local.

### Session advancement, quad queues, texture coordinates, and service destruction

This batch adds thirty-nine complete address-associated bodies with 4,531 native bytes and 1,445 instructions.
Nine complete data owners add 34,089 bytes. The batch adds no import glue.
The inventory reaches 5,033 bodies. It remains distinct from qualified replacements.

Core adds twelve bodies with 2,703 native bytes and 812 instructions.
Five supply the complete session advance method, direction and level updates, response calculation, and polynomial provider.
The existing session-step caller now binds its actual advance method.
Three outer entries retain native 68-byte, sixteen-byte, and twelve-byte exposed packets and actual public argument addresses.
The sources retain captured time words, fresh protected values, pending lock and random words, and original XOR output homes.
The two small kernels match all 83 native bytes except proven relocations.
The actual normalizer and conversion providers also pass complete native-byte checks.
Both configurations pass 216 base groups with seventeen actual objects and 6,612 probe groups with sixteen actual objects.
The checks retain twelve floating-point control settings and actual random, XOR, conversion, and normalization providers.
The base also retains actual lock providers and Windows critical-section services.
The scalar and polynomial constant views remain without complete production owners.

Seven connected core bodies supply background-service destruction, both recursive tree releases, lazy pool getters, and native registered callbacks.
Two complete guard owners add two bytes. Their sixteen native byte references and actual zero-data layout support those spans.
Both configurations compose eighty-four actual objects with the earlier acquire, snapshot, transfer, and release graph.
The checks cover public node rewrites, fresh child and root reads, post-free counters, guarded registration, and allocation failure.
Native CRT invocation, pool extents, and the service pointer slot remain unresolved.

Graphics adds sixteen Main bodies with 1,333 native bytes and 435 instructions.
They supply complete quad staging, encoding, decoding, queue initialization, insertion, removal, iteration, and flush providers.
Two complete zero-data owners add 33,999 bytes for staging and queue storage.
Fourteen and three adjacent padding bytes receive no credit. The tick view remains unowned.
The encoder retains its native sixty-byte packet, partial output on failure, and full return value.
The decoder retains its twelve-byte packet and actual public count and color words.
Both configurations pass 1,152 groups with six actual origin objects across twelve floating-point control settings.
Checks cover fixed native packed fields, signed limits, native scratch aliases, queue wrap, and forward overlap.
The actual producer, queue, codec, and three recording services compose with explicit lower service boundaries.
The full draw provider and native CRT invocation remain unresolved.

Physics adds eleven texture-coordinate descriptor bodies with 495 native bytes and 198 instructions.
Five complete owners add 88 bytes for two tables, two terminated names, and the registration node.
The copy and archive paths compose the actual channel and renderer-base providers.
Both configurations pass eighty-five groups with twenty-one actual archive members.
Checks cover captured copy context, current public version and delete flags, full returns, and fresh counts after aliased writes.
Core recovery now supplies the diagnostic formatter. See [core evidence](core.md).

Debug and Release builds, focused fixtures, and current archive-member checks pass.
The rebuilt Debug checker passes its original-component import gate and runs successfully.
Private helper frames, incidental registers, arbitrary private-frame aliases, concurrent timing, and exceptional fault stacks remain unproved.
The full game and application integration remain incomplete.
No original component ran. All original assets and private evidence remain local.

### Protected integer lifetime, model preparation, composite sprites, and snapshot storage

This batch adds thirty-seven complete address-associated bodies with 7,868 native bytes and 2,379 instructions.
Five complete data owners add 184,344 bytes. The batch adds no import glue.
The inventory reaches 4,994 bodies. It remains distinct from qualified replacements.

Core adds eleven bodies with 2,951 native bytes and 979 instructions.
Six supply protected integer construction, destruction, reading, lazy initialization, relocation, and parent cleanup.
The getter retains two pending lock words and captures its result before unlock.
Relocation retains its actual public argument through atomic bucket operations.
Checks cover fresh fields, constructor publication, and side effects before allocation faults.
Both configurations pass fourteen groups with thirteen actual objects and seventeen probe groups with eleven actual objects.
The base checks compose the actual Windows lock providers.
Five connected startup and manager methods complete the remaining core additions.
Two complete zero-data startup owners add 184,204 bytes. Four adjacent padding bytes receive no credit.

Graphics adds ten Main bodies with 4,271 native bytes and 1,171 instructions, without new owners.
They supply complete model preparation, coefficient writes, point and direction helpers, particle adapters, and four lower effect providers.
The source retains exposed outer frames, pending child arguments, public argument rewrites, and the effect provider's EDX contract.
Both configurations pass 756 composition groups across twelve floating-point control settings.
The fixture links twenty-seven complete provider objects and five selected provider objects.
It covers the actual particle, matrix, material, random, power, and conversion providers.
Several state and material tables remain native views without owner credit.

Menus adds eleven bodies with 430 native bytes and 155 instructions.
They supply composite sprite disposal, drawing, position, visibility, readiness, and forwarding methods.
One complete readonly table adds 104 bytes and binds all twenty-six native slots to actual providers.
Both configurations pass ninety groups with twenty-three actual objects.
The checks include pending position arguments, fresh table reads, deletion flags, and earlier base and layer methods.
The original surface backend remains unresolved.

Networking adds five bodies with 216 native bytes and 74 instructions.
They supply snapshot serialization, the two actual RTS import tails, the class name, and scalar deletion.
Two owners add thirty-six bytes for the persistent table and writable class string.
The connected fixture composes seventy-nine actual objects and one fixture storage object in both configurations.
Actual RTS transfer and release providers cover every failed transfer and persistent deletion.
The checks retain the public archive pointer, pending object word, full status return, and allocation output home.
Snapshot files contain raw pointer words. Compatibility between original and rebuilt images remains unproved.
Native CRT invocation and several interface-table views remain unresolved.

Debug and Release builds, focused fixtures, and current archive-member checks pass.
The rebuilt Debug checker passes its original-component import gate and runs successfully.
Private helper frames, incidental registers, arbitrary private-frame aliases, concurrent timing, and exceptional fault stacks remain unproved.
The full game and application integration remain incomplete.
No original component ran. All original assets and private evidence remain local.

### Protected integers, particle emission, SelfLighting, and result construction

This batch adds forty complete address-associated bodies with 7,008 native bytes and 2,329 instructions.
Eighteen complete data owners add 1,898 bytes. The batch adds no import glue.
The inventory reaches 4,957 bodies. It remains distinct from qualified drop-in replacements.

Core adds seven bodies with 1,128 native bytes and 410 instructions.
Five supply the protected integer setter, key refill, and complete pool initialization, allocation, and free providers.
The setter retains its original scratch, lock packets, and late public input reads.
Four complete zero-data owners add 1,553 bytes for the pool, backing storage, mask, and ready flag.
Four native initializer packets, an inline initializer, and existing neighboring owners bound those spans.
Both configurations pass 34 focused groups with the actual owners linked.
Engine composition passes 26 base groups and 32 probe groups with twenty-one and sixteen actual objects.
The checks retain twelve floating-point control settings and remove the prior controlled integer setter.
The two remaining core bodies supply native default-result startup.

Graphics adds six Main bodies with 1,868 native bytes and 568 instructions, without new owners.
They supply particle emission, its option gate, spawning, allocation, nearest-neighbor insertion, and recycling merge.
The chain composes the actual random generators, power pipeline, integer conversion, rate, and configuration providers.
Checks cover floating-point order and widths, captured and fresh arguments, overlap, strict comparisons, and neighbor insertion.
The emitter retains its exposed 64-byte packet. Spawn retains the original four-byte output cursor.
Pending random words survive through the native child calls and combined cleanup.
Both configurations pass 372 composition groups, 816 emitter probe groups, and 144 spawn probe groups.
The probes cover twelve floating-point control settings.
The particle manager and several constants remain native views without owner credit.

Physics adds twelve SelfLighting descriptor bodies with 1,203 native bytes and 473 instructions.
Thirteen complete owners add 257 bytes, including the six-slot table, registration record, names, boolean strings, and diagnostic formats.
The sources retain ordered raw copies, current public context, captured return values, and diagnostic field-read order.
Archive checks retain thirteen fail-fast field transfers and the actual public version word.
Both configurations pass 66 new groups and 165 earlier descriptor groups with 41 actual objects.
Core recovery now supplies the diagnostic formatter. See [core evidence](core.md).

Networking adds nine bodies with 2,795 native bytes and 872 instructions.
They supply the complete concrete result constructor, snapshot, five copy providers, grid initializer, and base return.
Six menu methods add fourteen bytes and six instructions without owners.
One complete readonly base table adds 88 bytes and binds all 22 slots to twelve canonical providers.
The shared result fixture composes 68 actual objects and retains the earlier result suites.
Its snapshot allocation covers native accesses through offset `0x484DB` within `0x50000` fixture bytes.
That allocation does not claim a production storage owner.
All seventeen connected entries match their complete native bytes except individually proven relocations.
Default-table assignment and concrete construction now have actual source providers.
Native CRT invocation, startup model storage, and eight unrelated interface-table views remain unresolved.

Shared Debug and Release builds, focused fixtures, native audits, and current archive-member checks pass.
The rebuilt Debug checker passes its original-component import gate and runs successfully.
Private helper frames, incidental registers, arbitrary private-frame aliases, and exceptional fault stacks remain unproved.
The full game and application integration remain incomplete.
No original component ran. All original assets and private evidence remain local.

### Session engine, model transforms, radio groups, and result tables

This batch adds forty-seven complete address-associated bodies with 4,319 native bytes and 1,419 instructions.
Seven complete data owners add 577 bytes. The batch adds no import glue.
The inventory reaches 4,917 bodies. It remains distinct from qualified drop-in replacements.

Core adds four bodies with 1,518 native bytes and 519 instructions, without new owners.
The full engine initializer at `005A4100` contains 1,390 bytes.
Its normal helper and XOR provider add 22 and 88 bytes. The result clock getter adds eighteen bytes.
The engine retains original public arguments, scratch positions, pending call words, protected writes, and fresh reads after callbacks.
Checks compose actual random, protected-float, and pool providers across twelve floating-point control settings.
Both configurations pass 26 base groups and 32 probe groups.
The emitted audit covers 34 engine floating-point operations and the complete 22-byte helper.
The integer setter and complete storage owners for several data views remain unresolved.

Graphics adds five Main bodies with 909 native bytes and 281 instructions, without new owners.
They cover model transforms, adjustment, direction, strength, and an event adapter.
Checks compose the actual upstream providers, matrices, vector position, angle wrapping, and integer conversion.
Both configurations pass 372 groups across twelve floating-point control settings with 21 actual objects.
The native 84-byte scratch packet, public argument changes, and floating-point order and widths remain covered.
The larger render providers and original event target remain unresolved.

Menus adds nineteen bodies with 1,153 native bytes and 396 instructions.
Eighteen radio-group and bounds bodies account for 1,150 bytes and 395 instructions.
The remaining body is a three-byte result-interface return.
Five complete radio-group owners add 393 bytes, including three tables with 94 targets.
Checks cover construction, child selection, event dispatch, disposal, bounds, and nine exact native leaves.
Both configurations pass 49 groups with eighteen actual runtime objects. A nineteenth object provides static factory-caller evidence.

Networking adds nineteen bodies with 739 native bytes and 223 instructions.
They include the full 554-byte result update and the remaining result-table methods.
Two complete readonly tables add 184 bytes, with 23 slots each and 46 address relocations.
All slots bind canonical source providers. Their startup constructors remain unresolved.
The shared result fixture composes 62 actual objects and retains the corrected `0x30000`-byte session allocation.
Checks cover matching, external transfer, rings, pending packets, public argument changes, and earlier result suites.
The native packet storage remains an unowned view.

Shared Debug and Release builds, focused fixtures, native audits, and current archive-member checks pass.
The rebuilt Debug checker passes its original-component import gate and runs successfully.
Private helper frames, incidental registers, arbitrary private-frame aliases, and exceptional fault stacks remain unproved.
The full game and application integration remain incomplete.
No original component ran. All original assets and private evidence remain local.

### Model render updates, Billboard descriptors, and result initialization

This batch adds thirty complete address-associated bodies with 3,608 native bytes and 1,136 instructions.
Six complete data owners add 139 bytes. The batch adds no import glue.
The inventory reaches 4,870 bodies. It remains distinct from qualified drop-in replacements.

Graphics adds seven Main bodies with 1,416 native bytes and 354 instructions, without new owners.
They include the complete 1,008-byte render update at `005637E0` and six connected state helpers.
The actual recording caller now has a source provider for that entry.
Checks retain captured receivers, late public mode reads, callback changes, floating-point comparisons, extended intermediate values, and store widths.
Both configurations pass 528 groups across twelve floating-point control settings.
Lower render, configuration, and binary-math providers remain unresolved.

Physics adds twelve Billboard descriptor bodies with 847 native bytes and 350 instructions.
Six complete owners add 139 bytes, including the six-slot table, names, registration record, and diagnostic formats.
Checks compose 37 actual objects and pass 165 groups, including 114 earlier Transform and AnimatedTransform groups.
The original diagnostic provider remains unresolved.
The result packet also adds one physics pit-map getter with four native bytes and two instructions.

Networking adds five result-reset and initialization bodies with 808 native bytes and 268 instructions.
Core adds two rank-allocation and profile-capacity bodies with 220 native bytes and 64 instructions.
The existing rank-map initializer is reused without new body credit.
Menus adds three default result-interface methods with 313 native bytes and 98 instructions.
Their shared fixture composes 54 actual objects and retains return-adjacent cursors, staged callback packets, captured identity, and late public mode reads.
The prior fixture allocation was too small for its highest result fields.
Its corrected `0x30000`-byte allocation covers native accesses through offset `0x29455`.
Both configurations pass the earlier entry and finalizer checks again with that storage.
The complete native result tables and startup binding remain unresolved.

Existing session selector `00509630` receives a separate fidelity correction without new body credit.
It now retains the original public argument, native 124-byte outer frame, packet and cursor positions, and pending call words.
Its focused fixtures compose nine actual objects and pass twelve floating-point control settings in both configurations.
Independent native-code review and emitted-code checks cover the captured and fresh argument reads.

Shared Debug and Release builds, focused fixtures, native audits, and archive-member checks pass.
The rebuilt Debug checker passes its original-component import gate and runs successfully.
Private helper frames, incidental registers, arbitrary private-frame aliases, and exceptional fault stacks remain unproved.
The full game and application integration remain incomplete.
No original component ran. All original assets and private evidence remain local.

### Session control, bitmap observers, light registration, and pit geometry

This batch adds forty-eight complete address-associated bodies with 3,904 native bytes and 1,319 instructions.
Six complete data owners add 289 bytes. The batch adds no import glue.
The inventory reaches 4,840 bodies. It remains distinct from qualified drop-in replacements.

Core adds eighteen bodies with 1,415 native bytes and 466 instructions, without new owners.
Seventeen cover server request handlers, signed session ranges, generation limits, context iteration, phase changes, and model clocks.
The remaining body gates session results through the actual rank provider.
Checks retain captured values, fresh public argument reads, pending call words, wrapped counters, and all 48 auxiliary shifts.
Three complete clock and phase bodies match 148 native bytes except address relocations.

Graphics adds four OGL light-registration bodies with ninety native bytes and sixteen instructions.
Four complete records and names add 69 bytes.
Actual registry lookup, allocation, insertion, descriptor factories, and cache references remain composed.
Both native startup cells provide entry evidence. The enclosing initializer table remains unowned.

Menus adds seventeen bitmap-observer and event bodies with 1,477 native bytes and 510 instructions.
Two complete callback tables add 220 bytes and bind 55 canonical targets.
Both configurations pass 73 focused groups with eighteen actual fixture objects.
A nineteenth object proves the actual factory caller binding through static analysis.
Existing allocation-event provider `0060F540` now returns its native node pointer or null. This correction receives no new body credit.
Checks cover allocation failures and public argument changes during callbacks.
The original empty file-loader and draw backends remain explicit limits.

Physics adds seven pit-geometry and map-dispatch bodies with 788 native bytes and 274 instructions.
Networking adds two result-entry bodies with 134 native bytes and 53 instructions.
Their shared packet composes 49 actual objects and twelve floating-point control settings.
Checks retain the original public map word, 88-byte geometry frame, partial return values, and floating-point store widths.
The complete native result tables and startup binding remain unresolved.

Shared Debug and Release builds, focused fixtures, native audits, and archive-member checks pass.
The rebuilt Debug checker passes its original-component import gate and runs successfully.
Original private helper frames, arbitrary aliases into those frames, incidental registers, and exceptional fault stacks remain unproved.
Full renderer provider `005637E0` and application integration remain incomplete.
No original component ran. All original assets and private evidence remain local.

### Decision trees, light descriptors, animated transforms, and results

This batch adds fifty-three complete address-associated bodies with 5,344 native bytes and 1,829 instructions.
Eleven exact data owners add 375 bytes. The batch adds no import glue.
The inventory reaches 4,792 source bodies. It remains distinct from qualified drop-in replacements.

Core adds nineteen bodies with 1,530 native bytes and 502 instructions.
Thirteen cover the complete model-type decision tree, recursive release, evaluator, pool operations, and startup providers.
The remaining six cover result retirement, session flags, race totals, profile eligibility, limits, and track classification.
The tree checks cover every allocation-failure position, all eleven outcomes, twelve floating-point control settings, and all 192 pool cells.
Actual pool writes overwrite public cleanup arguments in two focused checks. Captured values now survive those writes in both configurations.
Nine ABI bodies match 175 complete native bytes except address relocations.

Graphics adds seventeen OGL bodies with 1,421 native bytes and 497 instructions.
Six complete tables and names add 187 bytes.
They cover PointLight construction, methods and deletion, plus the full InfiniteLight and PointLight descriptor factories.
Checks retain public argument aliases, twelve floating-point control settings, unordered comparisons, exact pending status, signed capacity growth, and fresh callback values.
The full PointLight renderer factory includes its complete three-byte RET4 instruction.
The existing normalizer is reused without duplicate body credit.

Physics adds thirteen AnimatedTransformDescriptor bodies with 961 native bytes and 398 instructions.
Its seven-slot table, two complete names, and registration record add four owners with 96 bytes.
The fixture composes thirty-three actual objects and passes 114 groups, including 52 prior Transform regression groups.
Checks cover the actual public context and visitor words, allocation changes, forward overlap, child references, raw failure results, and archive imports.

Networking adds two bodies with 1,314 native bytes and 399 instructions.
They complete the results finalizer and packed race flags.
The finalizer reserves 996 local bytes and keeps an 852-byte packet ending at the original return address.
Unwritten packet bytes remain intact. Warning, rank, processing, and submission arguments retain their native lifetimes.
Its fixture composes forty actual objects and checks twelve floating-point control settings, all 48 result rows, and callback changes.
A separate check uses the actual queue and ring providers.

Menus adds two bodies with 118 native bytes and 33 instructions, plus one complete 92-byte message owner.
They cover result submission and the report queue write.
The busy path shares the original public argument word with its tail call. The queue wrapper retains its full return bits.

The model-type pool storage and light registry extents remain genuinely unresolved.
Private helper frames, incidental register values, fault stacks, and arbitrary exceptional aliases remain unproved.
These checks do not establish complete executable closure or drop-in equivalence.
No original game executable or library ran.

### Model activation, InfiniteLight, tiled buttons, and playback

This batch adds thirty-three complete address-associated bodies with 4,473 native bytes and 1,463 instructions.
Seven exact data owners add 298 bytes. The batch adds no import glue.
The inventory reaches 4,739 source bodies. It remains distinct from qualified drop-in replacements.

Core adds three bodies with 645 native bytes and 197 instructions.
The existing installer now reaches native profile construction and model activation.
Checks cover overlapping profile output, actual public argument words, signed serial limits, callback changes, and repeated phase queries.
A separate fixture composes existing packet construction, all twenty-one field values, the model-state setter, and the interrupt accessor.
Its packet buffer remains directly below the actual public return address.
Session-model copying and final track preparation remain controlled lower boundaries in these focused checks.

Graphics adds nine InfiniteLight bodies with 343 native bytes and 119 instructions.
Five complete tables and names add 58 bytes.
The factory, vector copies, direction normalization, retain, release, and deleting paths use actual compiled providers.
The existing 101-byte Main normalizer matches the OGL body after two address operands. Reuse adds no body credit.
Checks include twelve floating-point control combinations, public output aliases, early publication, overlapping vectors, and changing deletion flags.

Menus adds nineteen bodies with 2,732 native bytes and 917 instructions.
The complete control and sprite tables add 240 bytes.
Normal fixtures compose twenty-seven actual objects and pass 104 groups, including 53 prior regression groups.
Checks cover resource ownership, construction, text changes, state selection, drawing, deletion, and the scaled blit.
Four tiny native backend services retain their original empty or zero-result bodies.
The allocation service still returns zero without writing its output. These bodies do not provide a working surface backend.

Networking adds two bodies with 753 native bytes and 230 instructions.
The complete playback caller now reaches its native model-time helper.
Normal fixtures compose thirty-nine actual objects and check twelve floating-point control combinations.
Checks cover the original public cursor word, circular reordering, equal and unordered comparisons, callback changes, and outgoing double stores.
The full render provider at `005637E0` remains genuinely unresolved.

Private helper frames, incidental register values, fault stacks, and arbitrary exceptional aliases remain unproved.
These checks do not establish complete executable closure or drop-in equivalence.
No original game executable or library ran.

### Lobby return, display transitions, transform descriptors, and drafting

This batch adds thirty-seven complete address-associated bodies with 4,796 native bytes and 1,552 instructions.
Nine exact data owners add 425 bytes. The batch adds no import glue.
The inventory reaches 4,706 source bodies. It remains distinct from qualified drop-in replacements.

Core adds fifteen bodies with 1,362 native bytes and 417 instructions.
The ready-message handler now reaches lobby cleanup, local-player reassignment, context updates, interface release, and selection limits.
Native argument lifetimes, actual iterator slots, overlapping copies, and partial return values remain intact.
Private and normal fixtures compose fourteen actual objects and a separate thirteen-object callback probe.
The original profile builder and model activation remain genuine external providers. Fifteen other dispatcher branches remain unresolved.

Graphics adds six OGL bodies with 1,088 native bytes and 339 instructions, with no new owners.
They cover display transitions, reset requests, complete mode selection, and three gamma providers.
Fixtures retain the public mode byte, captured mode pointer, late dimensions, callback changes, fallback aliases, and native retry result.
Normal checks compose seven actual objects. The audit checks twelve canonical provider members separately.

Physics adds thirteen TransformDescriptor bodies with 945 native bytes and 385 instructions.
Its complete seven-slot table, four strings, and registration record add six owners with 137 bytes.
Normal fixtures compose twenty-nine actual objects and pass 52 groups.
The existing GroupingNode copy now retains its raw failure result and native successful return bits.
That complete 41-byte correction adds no body credit.

Affected prior StateSwitch, Group, and Group/LOD registration fixtures also pass in normal Debug and Release.
Core recovery now supplies formatter `006C75A5`. See [core evidence](core.md).

Drafting adds three physics bodies with 1,401 native bytes and 411 instructions.
A 268-byte interpolation table, eight-byte band array, and twelve-byte scratch area add three owners with 288 bytes.
Its fixture composes eight actual objects without function substitutes.
Checks cover twelve x87 control combinations, native integer conversion, saved registers, public argument aliases, circular walks, and final selection.
The complete caller at `005637E0` remains unrecovered.

Shared MSVC Win32 Debug and optimized Release library builds pass.
All four packets pass focused normal fixtures, native audits, and exact current archive-member checks.
The rebuilt Debug recovery checker passes its import gate and exits with zero.

Complete component links, live rendering and transport, private helper frames, exceptional fault stacks, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Configuration requests, display adapters, bitmap buttons, and ambient voices

This batch adds forty complete address-associated bodies with 4,970 native bytes.
Five exact data owners add 195 bytes. The batch adds no import glue.
The source inventory reaches 4,669 bodies. It still does not count qualified drop-in replacements.

Core adds ten bodies with 837 native bytes and 289 instructions.
They cover configuration requests, configuration copies, model replies, slot and duration limits, mode flags, track kind, and sequence selection.
The duration loop retains its extended x87 sum and both actual public argument slots.
The copy retains forward word order, overlapping input, and a response value read after the copy.
The reply retains all four formatter arguments through submission.

Focused private and normal Debug/Release fixtures pass, including all twelve x87 precision and rounding combinations.
Sixteen other dispatcher branch providers remain unresolved.

Graphics adds six OGL bodies with 333 native bytes and 108 instructions.
They complete adapter creation, lifetime, indexed modes, capability queries, and labels through the actual factory table entry.
Four complete table and label owners add 55 bytes.
Fixtures use eleven actual normal objects and unchanged function ranges from five additional canonical objects.
The audit checks each original full archive member separately.

Menus adds fourteen bitmap-button and embedded sprite bodies with 2,356 native bytes.
The complete 35-slot button table adds one owner with 140 bytes.
The fixture composes nineteen actual objects and passes 53 focused groups.
Public argument changes, captured rectangles, layered text, state returns, drawing bounds, and resource lifetime retain native behavior.
The embedded sprite table remains a genuine external view.

Networking adds three effect-pool startup bodies with 23 native bytes.
Seven ambient voice bodies add 1,421 bytes to menus, with no duplicate networking credit.
The native startup wrapper and exit registration now use the actual registrar and cleanup callback.
The ambient graph retains extended x87 returns, native float stores, shared public argument slots, and pending event arguments.
Fixtures compose nineteen actual objects and a separate eighteen-object packet probe.
No new owner or complete CRT initializer table follows.

Shared MSVC Win32 Debug and optimized Release library builds pass.
All four packets pass focused normal fixtures and exact current archive-member checks.
The rebuilt Debug recovery checker passes its import gate and exits with zero.

Complete component links, live rendering and transport, incidental registers, fault stacks, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Command listing, display modes, state-switch models, and queued effects

Thirty more address-associated bodies enter the source inventory, with 3,140 native bytes.
Twenty-one exact data owners add 6,870 payload bytes. This batch adds no production import glue.

Core adds seven complete command startup, callback, enumeration, reply, and cleanup providers, with 496 native bytes.
The descriptor, two complete one-slot tables, name, and separator add five owners with 41 bytes.
Fixtures retain the current-tree query, duplicate keys, native empty-line flush, callback changes, and pending copy arguments.
Actual command acceptance, registry, tree, and bounded-copy providers compose with the new path.
The native startup cell supplies bounded evidence. Complete startup-table integration and the reply-context owner remain unresolved.

Graphics adds the complete display-mode enumerator and sorted insertion provider, with 831 native bytes.
Two three-slot tables, four aspect constants, and the OpenGL name add seven exact owners with 47 bytes.
Fixtures compose actual mode leaves, memory bridges, bounded copy, and the RTS allocation entry.
They cover all twelve x87 control modes, callback changes, duplicate sorting, the 128-mode limit, and native failure cleanup.
The upstream factory remains unrecovered. No factory or lifetime-table owner receives credit.

Physics adds thirteen complete state-switch descriptor providers, with 1,203 native bytes.
The complete six-slot table, registration node, two distinct class names, and three field names add seven owners with 106 bytes.
Private and normal fixtures pass 65 groups across twenty-five actual objects.
They retain public argument changes, partial returns, archive versions, child allocation, and the native failure scope effect.
The full clone includes its final return and has 80 native bytes.
Complete component and import qualification remains unproved.

Networking adds seven complete effect-queue, spawn, flush, pool, and startup-entry providers, with 584 native bytes.
The shared voice-state rotation adds one menus body with 26 bytes. It receives no duplicate networking credit.
The complete 64-slot pool and separate published pointer add two exact owners with 6,676 bytes.
Fixtures compose thirteen actual objects. A second five-object probe covers staged packets, raw AL, and an actual public callback-word alias.
The first native CRT wrapper and exit registration remain unresolved. Queue and index storage remain genuine views.

Shared MSVC Win32 Debug and optimized Release library builds pass.
All four changed areas pass focused normal fixtures, emitted-code audits, and exact current archive-member checks.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Complete component links, live rendering and transport, private helper frames, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

Evidence remains in `.local/core/server-command-list-v1`, `.local/graphics/renderer-display-modes-v1`,
`.local/physics/track-model-state-switch-v1`, and `.local/network/recording-effect-queue-semantic-v1`.

### Command registry, window restoration, menu tables, and session results

Thirty-one more address-associated bodies enter the source inventory, with 4,720 native bytes.
Nine exact data owners add 4,040 payload bytes. This batch adds no production import glue.
One existing payload provider receives a public-argument alias correction, without new body credit.

Core adds twelve complete command registry, tree, pool, and registration-list providers, with 1,614 native bytes.
Four owners add 3,627 bytes: the packed registry state, two guard bytes, and the complete 128-node pool.
These providers resolve both missing registry functions used by the existing command path.
Fixtures cover rotations, duplicate keys, pool exhaustion, callback changes to actual public words, and registration lifetimes.
A separate fixture composes the actual CRT exit registrar, append method, and registered cleanup callbacks.
The last-command buffer and seventeen transfer branch providers remain unresolved.

Graphics adds two complete window-reset and display-restoration providers, with 531 native bytes and no owner.
They resolve two genuine dependencies of existing renderer callbacks.
Fixtures retain sampled API targets, live window and dimension reads, partial rectangle writes, and modular geometry.
An output-free client-rectangle failure forwards the current reconstructed scratch bytes.
Their identity with unknown native stack bytes remains unproved. The display-state view also remains unowned.

Menus adds ten shared providers, with 153 native bytes.
Three complete 33-slot button tables, one lazy guard, and one bounds buffer add five owners with 413 bytes.
The new fixture composes twenty-five actual objects and covers 145 groups through the actual tables.
It also exposes and fixes a public-output alias error in the existing payload-clear provider.
The prior eighteen-object fixture still passes 121 groups after that correction.
All 99 table relocations require genuine canonical providers. The borrowed selection view remains unowned.

Networking adds seven complete session-result refresh, merge, fill, lookup, and insertion providers, with 2,422 native bytes and no owner.
Its fixture composes thirty actual objects, including the model-weight sampler, random-number chain, integer conversion, and existing result builders.
The source retains pending callback arguments, partial flag writes, result limits, weighted selection, and native floating-point widths.
Unresolved model-selection storage and existing provider limits remain explicit.

The shared MSVC Win32 Debug and optimized Release library builds pass.
All four changed areas pass focused normal fixtures, emitted-code audits, and exact current archive-member checks.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Complete component links, live rendering and transport, private helper frames, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

Evidence remains in `.local/core/server-command-registry-v1`, `.local/graphics/renderer-window-display-v1`,
`.local/menus/button-shared-tables`, and `.local/network/recording-session-result-semantic-v1`.

### Chat commands, texture warmup, factory registration, and playback results

Twenty more address-associated bodies enter the source inventory, with 1,832 native bytes.
Ten exact data owners add 108 payload bytes. This batch adds no production import glue.

Core adds five complete chat decode, error reply, command acceptance, lookup, and comparator bodies, with 871 native bytes.
Five mutable format owners add 44 bytes, including the four canonical timestamp formats used by existing client chat.
Fixtures retain actual public argument changes, scratch offsets, pending stack arguments, callback order, and partial EAX results.
The actual lookup and comparator compose through controlled service boundaries.
The registry getter, rebuild, last-command buffer owner, and seventeen transfer branch providers remain unresolved.

Graphics adds three renderer bodies and one Main caller, with 459 native bytes and one float owner of four bytes.
The source retains eight public configuration words, late mode and window reads, and the real virtual tail call.
Texture warmup retains native cache traversal, successor capture, GL callback order, and the extended x87 comparison.
The fixture covers actual public argument aliases. Configuration, cache, names, and complete table owners remain genuine gaps.

Physics adds five complete Main registration and head-import bodies, with 96 native bytes.
Two registry nodes and two distinct writable names add four exact owners with 60 bytes.
The fixture composes eighteen actual objects, including the shared RTS head, import cell, instantiator, factories, and lifetimes.
It covers both startup orders, allocation failure, mutable names, and repeated registration with self-links.
Complete startup-table integration remains unproved.

Networking adds six complete playback-result, grid-copy, selection, and cutoff bodies, with 406 native bytes and no owner.
The fixture composes nineteen actual objects, including the canonical recorded-state aggregate.
It covers live grid limits, row-offset aliases, captured selection, result-header order, and binary64 cutoff storage.
The grid and results owners remain unresolved.

The shared MSVC Win32 Debug and optimized Release library builds pass.
All four changed areas pass focused normal fixtures, emitted-code audits, and exact current archive-member checks.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Complete component links, live rendering and transport, private helper frames, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

Evidence remains in `.local/core/server-chat-decode-v1`, `.local/graphics/renderer-configuration-warmup-v1`,
`.local/physics/track-model-descriptor-registration-v1`, and `.local/network/recording-playback-result-semantic-v1`.

### Full adaptive benchmark, transfer dispatch, button events, and recording-result dispatch

Twenty-one more address-associated bodies enter the source inventory, with 7,518 native bytes.
Nine exact data owners add 82 payload bytes. No production import glue is added.

Graphics adds the full 4,127-byte adaptive benchmark. All its direct function providers now have source.
Seven float constants and two distinct strings add nine owners with 82 bytes.
The ledger covers all 215 native blocks and 1,151 instructions.
The source retains cache-array neighbors, public mode capture, mixed signed and unsigned searches, native cleanup order, and extended x87 slope decisions.
The composed fixture uses the actual recovered draw loop. Separate checks cover all twelve x87 precision and rounding settings.
The string guard and configuration remain genuine views. Full renderer compatibility and exact performance calibration remain unproved.

Core adds the full transfer dispatcher and two branch providers, with 1,443 native bytes and no data owner.
The actual scratch area retains both text buffers and its adjacency to the return address and public arguments.
Fixtures cover every identifier byte, full outgoing identifier words, chat routing, live public values, and the two-argument CF virtual event.
The time provider reads actual public time words after the clock call and retains the extended subtraction.
Actual transfer submit and RTS ring providers compose in a second fixture.
Twenty genuine branch handlers and two data views remain unresolved.

Menus adds eleven complete button input, audio, pointer, activation, and payload providers, with 1,392 native bytes and no owner.
The normal fixture passes 121 groups with eighteen actual implementation objects.
It retains public output-word aliases, parent and observer changes, captured flags, partial EAX results, and pending lowercase argument words.
Existing virtual and audio service boundaries remain explicit. Enclosing tables receive no owner credit.

Networking adds six complete recording-result dispatcher, state, classification, and client-interface providers, with 556 native bytes and no owner.
The normal fixture composes sixteen existing and new implementation objects.
It checks captured outputs, exact public-word changes, late packed fields, classification packets, state refresh, and 16-bit counter wrap.
A separate audit checks seven canonical providers in six actual archive members per configuration, without duplicate credit.
The client startup slot and two larger result callers remain genuine gaps.

Shared MSVC Win32 Debug and optimized Release library builds pass.
All four areas pass focused normal fixtures, emitted-code audits, provider checks, and exact current archive-member checks.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Complete component links, live rendering and transport, private helper frames, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

Evidence remains in `.local/core/server-transfer-dispatch-v1`, `.local/graphics/renderer-adaptive-benchmark-v1`,
`.local/menus/button-audio-events`, and `.local/network/recording-result-dispatch-semantic-v1`.

### Model release, texture benchmark drawing, LOD descriptors, and race results

Twenty-five more address-associated bodies enter the source inventory, with 3,057 native bytes.
Eight exact data owners add 192 payload bytes. No production import glue is added.

Core adds four complete model-release and cleanup bodies, with 491 native bytes and no data owner.
The existing server disconnect method can now resolve its shared release provider.
Assembly callers check the actual public context cursor, captured model and identity, and index-slot aliases.
A second fixture composes the actual context iterator, state and index queries, phase queries, and model and race interface getters.
Unlink and other interface callbacks remain explicit fixture boundaries.

Graphics adds three complete benchmark helpers and texture-drawing bodies, with 650 native bytes.
Four distinct mutable strings add four owners with 111 bytes.
The source retains full return words, live public arguments, BYTE-only warmup writes, import captures, GL packets, and inline timestamp reads.
The full adaptive benchmark remains a genuine 4,127-byte source gap. Exact measured durations depend on hardware and reconstructed code.

Physics adds ten complete LodSwitchDescriptor methods, with 784 native bytes.
Its six-entry table and three strings add four owners with 81 bytes.
The composed fixture passes 39 groups with actual grouping, serializer, and release providers.
It checks public allocator counts, raw copy results, live arrays, overlapping sample words, format packets, and late deletion flags.
Registry startup remains unresolved.

Networking adds eight complete race-result and grid-query bodies, with 1,132 native bytes and no new owner.
The fixture composes fourteen actual objects, including the existing reset, writer, clock, cache, and model providers.
It checks all 48 rows, cached and cutoff branches, lap gaps, packed counts, and exact public argument changes.
Twelve x87 control settings check leader-average store boundaries against an independent instruction reference.
The larger race-result callers remain genuine source gaps.

Shared MSVC Win32 Debug and optimized Release library builds pass.
All four areas pass focused normal fixtures, native ledgers, provider checks, and exact current archive-member checks.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Complete component links, live rendering and transport, private helper frames, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

Evidence remains in `.local/core/server-model-release-v1`, `.local/graphics/renderer-benchmark-draw-v1`,
`.local/physics/track-model-lod-descriptor-v1`, and `.local/network/recording-race-result-semantic-v1`.

### Server model transfer, renderer LOD, menu voices, and recording results

Twenty-five more address-associated bodies enter the source inventory, with 2,345 native bytes.
Ten exact data owners add 355,392 payload bytes. No production import glue is added.

Core adds four complete server model-context bodies, with 737 native bytes and no data owner.
The actual phase and status handlers can now resolve their shared updater.
Fixtures retain the live public iterator cursor, two-stage completion gates, exact packet sizes, forward copies, and full submit results.
The record pool and two flag bytes remain genuine views.

Graphics adds three complete LOD control, query, and display-analysis startup bodies, with 179 native bytes.
Three mutable floats and two readonly doubles add five owners with 28 bytes.
Fixtures check actual timing composition, public argument changes, and raw x87 return values under both denormal control modes.
The full renderer benchmark remains unresolved.

Menus adds fourteen complete voice creation, lifecycle, pool, bridge, and startup bodies, with 737 native bytes.
Five owners add 355,364 bytes, including the exact pool header, 1,024 slots, separate head word, tables, and duration sentinel.
Fixtures check all pool links and 1,023 usable allocations with actual network publication and release providers.
Audio services remain explicit fixture boundaries.

Networking adds four complete recording-result and cached-grid bodies, with 692 native bytes and no new owner.
The result builder composes actual grid, cache, reset, clock, and model providers.
The existing model lap-count method receives no duplicate body credit.
Fixtures cover 48 rows, cached and cutoff branches, ranking modes, packed output aliases, and final row mirroring.
An assembly caller also verifies callback changes to the actual public result, grid, mode, minimum, and cutoff words.
The separate race-result builder remains unresolved.

Shared MSVC Win32 Debug and optimized Release library builds pass.
Focused normal fixtures and native byte ledgers pass. Current archive-member and provider checks cover the new bodies.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Complete component links, live rendering and transport, private helper frames, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

Evidence remains in `.local/core/server-model-context-v1`, `.local/graphics/renderer-lod-control-v1`,
`.local/menus/menu-voice-lifecycle`, and `.local/network/recording-result-rank-semantic-v1`.

### Frame presentation, GroupDescriptor, control state, and Main stream arguments

Twenty-two more address-associated bodies enter the source inventory, with 2,061 native bytes.
Twelve exact data owners add 92 payload bytes. No production import glue is added.
Three existing Main stream bodies also receive contract refinements, covering 617 native bytes. They receive no new body credit.

Graphics adds five complete presentation, timing, constructor, and startup bodies, with 1,049 native bytes.
Two format strings and eight float scalars add ten owners with 52 bytes.
The source retains selective field initialization, modular cycle arithmetic, extended x87 values, and unordered comparisons.
The actual presentation mask uses a BYTE read from its public word after buffer exchange.
Timing storage remains unsized. The actual timing-query method remains unresolved.

Physics adds ten complete GroupDescriptor methods, with 558 native bytes.
They supply the factory, allocation, copy, description, visitor, clone, and lifecycle methods.
The six-entry readonly table and writable class name add two owners with 40 bytes.
Fixtures compose actual grouping-base methods, serializers, and the RTS release provider.
Memory imports, factory registration, LOD, and existing graphics fidelity limits remain open.

Menus adds seven complete child-configuration, state, and focus methods, with 454 native bytes and no new owner.
The source retains raw return values, four x87 scalar transfers, and actual seventeen-word and nine-word callback packets.
The normal fixture composes the actual focus chain, child-state setter, and prior label-state provider.
Enclosing tables remain views.

The Main shared stream adapter now retains its actual pending open arguments through unlock.
The Debug and Release adapters match all 49 native bytes after three real call relocations.
The saved Debug source fails that packet case. The saved Release source passes it.
The parser and selector also use explicit public words, volatile slot reads, and six DWORD writes in native order.
The core and networking body counts do not change.

Shared MSVC Win32 Debug and optimized Release library builds pass.
Focused normal fixtures, import gates, native ledgers, owner checks, provider checks, and exact archive-member checks pass.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Complete component links, private frames, fault-stack identity, real IO qualification, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

Evidence remains in `.local/core/main-stream-open-fidelity-v1`, `.local/graphics/renderer-present-timing-v1`,
`.local/menus/control-state-configuration`, and `.local/physics/track-model-group-descriptor-semantic-v1`.

### Auxiliary advancement, benchmark progress, control cleanup, and Main descriptor correction

Seventeen more address-associated bodies enter the source inventory, with 4,316 native bytes.
Nine exact data owners add 260 payload bytes. No production import glue is added.
Two existing Main bodies also receive fidelity corrections, covering 1,012 native bytes. They receive no new body credit.

Core adds the complete auxiliary advancement method, with 2,180 native bytes.
Four shared motion and quaternion helpers add 430 native bytes to physics.
This supplies an existing core session-step dependency. The networking playback caller remains incomplete.
Fixtures retain explicit existing callback boundaries. The normal audit checks their actual provider definitions and archive members.
The floating-point audit covers every native advancement block and the emitted operation, width, and x87 stack sequences.

Graphics adds benchmark progress drawing, GL state setup, and matrix restoration, with 1,080 native bytes.
Eight exact text owners and one spinner counter add 260 bytes.
The actual text callback receives its pending color word and zero neighbor. Presentation and unsized state remain genuine dependencies.
The prior texture caller rebuilds and passes its focused checks after the progress declaration changes.

Menus adds nine complete lifecycle bodies, with 626 native bytes and no new owner.
They cover event-tree cleanup, resource disposal, and list, label, and bitmap-button deletion.
Focused fixtures compose actual prior child destruction and retain pending resource words and late public flag reads.
Enclosing tables remain unowned.

The Main descriptor opener now uses the actual public filename and sharing bytes and the exposed security scratch offsets.
Main resize now uses the public descriptor and mode word and the buffer-adjacent saved position.
Both old failures reproduce in saved source fixtures. The corrected sources pass those cases in Debug and optimized Release.
No new body or owner enters the inventory for these corrections.

Shared MSVC Win32 Debug and optimized Release library builds pass.
Focused normal fixtures, import gates, native ledgers, owner checks, provider checks, floating-point checks, and exact archive-member checks pass.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Complete component links, private frames, fault-stack identity, real IO qualification, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

Evidence remains in `.local/core/main-descriptor-fidelity-v1`, `.local/graphics/renderer-benchmark-progress-v1`,
`.local/menus/control-lifetime`, and `.local/network/model-auxiliary-advance-semantic-v1`.

### Descriptor opening, benchmark textures, control lists, and grouping nodes

Fifteen more address-associated bodies enter the source inventory, with 2,883 native bytes.
Eleven exact data owners add 235 payload bytes. No production import glue is added.

Five RTS descriptor bodies add 1,524 native bytes to physics.
They supply the lower stream opener, locked descriptor allocation, handle publication, resize, and text-mode changes.
The actual prior stream parser reaches the new opener in a focused fixture.
Default-mode, permission-mask, and commit-mode storage still need qualified owners.

Graphics adds texture creation and budget adjustment, with 893 native bytes.
Nine exact owners add 188 bytes. The progress-drawing dependency remains unresolved.
Menus adds three list methods, with 342 native bytes and no new owner.
Physics also adds five grouping-node methods, with 124 native bytes.
Its six-entry readonly table and writable class name add two owners with 47 bytes.
The existing graphics providers keep their prior fidelity limits.
The core and networking counts do not change.

Shared MSVC Win32 Debug and optimized Release library builds pass.
Focused normal fixtures, import gates, native ledgers, owner checks, provider checks, and exact archive-member checks pass in both configurations.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
An optimized resize fixture exposed a copied public descriptor argument. The source now reads its actual argument slot.

Evidence remains in `.local/core/descriptor-open-v1`, `.local/graphics/renderer-benchmark-texture-v1`,
`.local/menus/control-list-methods`, and `.local/physics/track-model-grouping-node-semantic-v1`.
Complete component links, private frames, fault-stack identity, real IO, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Native stream opening, display profiles, layered text, and recording storage

Fifteen more address-associated bodies enter the source inventory, with 2,600 native bytes.
Twenty-nine exact data owners add 306,477 payload bytes. No production import glue is added.

Three complete RTS stream-opening bodies add 617 native bytes to physics.
They supply locked slot selection, mode parsing, and the opener used by existing concrete-file and report callers.
The lower descriptor opener now has the source described above. Commit-mode storage remains unresolved.

Graphics adds the complete display-analysis profile reader and writer, with 880 native bytes.
Twenty-seven exact text owners add 453 bytes.
Menus adds seven complete layered-text methods, with 736 native bytes.
Its complete thirty-entry readonly table adds 120 bytes and binds every entry to an actual provider.
The enclosing label table remains unowned.

Networking adds three list-activation and state providers, with 367 native bytes.
One exact 305,904-byte owner preserves nine public storage views and their overlapping addresses.
Native loop counts, strides, reset bounds, and the next independent grid establish its extent.
That owner represents the original loader-zero image. Constructors and post-constructor state remain unrecovered.
Insertion retains the native terminal-node comparison rule; no generally sorted-list behavior is claimed.
The core body count does not change.

Shared Debug and optimized Release library builds pass.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Focused normal fixtures, native ledgers, exact data checks, provider checks, and current archive-member checks pass in both configurations.
The affected prior menu fixtures and audits also pass with the actual layered-text owner.
Complete component links, private compiler frames, fault-stack identity, real IO, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Concrete file tables, renderer construction, menu state, and model archives

Twenty-one more address-associated bodies enter the source inventory, with 2,084 native bytes.
Five exact readonly owners add 212 bytes.
Two import cells add eight glue bytes, with no native owner credit.

Nine complete raw-buffer file bodies add 975 native bytes to physics.
Four thirteen-entry tables add 208 readonly bytes and bind all 52 entries to 33 actual providers.
The reads keep their different result rules, public request writes, refill order, and DWORD/BYTE copy accesses.
One essential alias check samples consumed state between those copy widths.
Existing concrete construction checks and native lifecycle traces also pass against the current objects.

Graphics adds six renderer configuration construction and lifetime bodies, with 212 native bytes.
One exact deleting-method table adds four bytes. The configuration storage remains an unsized view.
Menus adds the complete 35-byte state setter used by the label-state chain.
Its exact native code preserves the public argument word, equality flags, and tail transfer.
Physics also adds five archive open, pointer-storage, and model serializer bodies, with 862 native bytes.
Their two import cells bind actual Main thunks to actual RTS providers.
Core and networking body counts remain unchanged.

Shared Debug and optimized Release library builds pass.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Focused fixtures use actual current objects with explicit provider boundaries.
Normal fixtures, exact owner checks, provider checks, and current archive-member checks pass in both configurations.
Complete component links, private compiler frames, fault-stack identity, real IO, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Stream owners, renderer fallback, menu state, and recording grid

Thirty-one more address-associated bodies enter the source inventory, with 2,726 native bytes.
Nine exact data owners add 40,480 payload bytes. No import glue receives new credit.

Four RTS streaming startup bodies add 92 bytes to the menu inventory.
Three readonly tables bind all 31 entries to actual providers.
The exact pool owner includes its sixteen-byte header and sixteen slots, with 40,336 initially zero bytes.
Its separate pointer cell adds four bytes. Native operands establish the full pool boundary.
Two existing fatal-path bodies now retain late callback reads, actual public argument writes, and a returning exit callback.
Those corrections receive no additional body credit.

Graphics adds two renderer fallback bodies, with 204 native bytes, and four exact float owners, with sixteen bytes.
The actual renderer table slot binds the entry to the existing profile reader and writer.
Menus adds five label-state and layered-size bodies, with 702 native bytes and no new owners.
Networking adds twenty recording-grid query, reset, and cache bodies, with 1,728 native bytes and no new owners.
The existing recording clear method now resolves both actual grid dependencies.
Physics and core body counts remain unchanged.

Shared Debug and optimized Release library builds pass.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Focused checks use the actual library objects and explicit boundary fixtures.
They check table bindings, pool reuse, voice ring reads, fatal public arguments, renderer thresholds, menu aliases, and grid floating-point behavior.
Complete component links, real IO, private compiler-frame identity, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Full voice read, renderer profiles, menu construction, and archive lifecycle

Eighteen more address-associated bodies enter the source inventory, with 5,102 native bytes.
Forty-four exact data owners add 728 payload bytes.
Core adds the complete 1,149-byte 5512 Hz read method and its readonly 52-byte table.
The source retains scalar and MMX interpolation, their distinct rounding, actual public argument writes, and exposed local addresses.
All three source-voice tables now bind their thirteen entries to actual source methods.
The existing MMX bridge now binds directly to the recovered RTS CPU capability provider, with no extra body or owner credit.

Graphics adds the complete OGL startup profile reader, writer, and two numeric providers, with 1,497 native bytes.
Forty-one physical strings add 674 bytes.
Profile and directory edges bind directly to existing canonical RTS providers.
Checks retain the sampled OpenGL function slot and actual numeric conversion pipeline.
Capabilities, default-string storage, locale state, upstream initialization, and complete renderer linkage remain open.

Menus adds the complete kind-one constructor, builder, and layered-text chain, with 1,289 native bytes.
No table or storage owner is invented.
Checks retain unguarded allocation faults, actual public count aliases, pending argument packets, and fresh callback results.
The setter and two genuine virtual providers remain unresolved.

Physics adds nine complete archive lifecycle and object-release bodies, with 1,167 native bytes.
Two adjacent native guard bytes add two payload bytes. Pool extents remain unresolved.
Four import cells add sixteen glue bytes and receive no native owner credit.
The existing leftmost provider moves unchanged into its own unit, with no new body credit.
Its callers retain the same canonical symbol.
A compiler setting preserves the native distinct addresses of two existing exit callbacks.
The initial build caught an existing archive source/header name collision.
The original files were restored exactly, the new pair was renamed, and the corrected shared builds pass.

Normal Debug and optimized Release library builds pass.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Focused normal-object fixtures, complete native ledgers, exact owner checks, provider bindings, and current archive-member checks pass.
Complete component links, real IO, private compiler-frame identity, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Voice skip, dialog commands, profile writes, and loading state

Twenty-six more address-associated bodies enter the source inventory, with 1,520 native bytes.
Six exact data owners add 93 payload bytes.
Core adds eleven 5512 Hz voice lifetime, query, and skip bodies, with 460 native bytes.
Skip exposes the actual public count word and preserves the callback-visible saved receiver beside its output local.
Its complete read method at `004F28A0` and table at `006F3BA4` remain unresolved. Neither receives credit.

Menus adds six dialog commands and the actual three-byte button-label callback, with 282 native bytes.
Two physical button labels add seven bytes.
Checks cover fresh dialog receivers, captured active-dialog restoration, and public message changes after the label callback.
The prior setter at `0060B1D0` remains unresolved.

Two shared RTS profile setters add 646 native bytes to the networking inventory.
Three physical format strings add fourteen bytes.
Two existing getters now preserve reads from actual public argument homes after callbacks.
The compiler's private argument copies are rejected. Those corrections receive no new body credit.
The OGL startup reader and writer remain open.

Physics adds six complete loading-registration, getter, and abort-stack bodies, with 132 native bytes.
The exact 72-byte shared owner contains the loading head, sixteen callbacks, and the signed count.
Keeping these fields together preserves native head/count aliasing.
One four-byte import cell binds the existing Main and OGL loading-head wrappers to the actual source getter.
The cell is reconstruction glue and receives no native owner credit.
The actual wrapper objects are checked separately from the library archive.

Normal Debug and optimized Release library builds pass.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Focused normal-object checks cover this batch and the corrected profile getters.
Native ledgers, owner extents, import bindings, and exact current archive-member checks pass.
Complete component links, real IO, private-frame identity, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Voice interfaces, shared profile reads, and persistent transfer

Forty-eight more address-associated bodies enter the source inventory, with 4,229 native bytes.
Five exact data owners add 116 payload bytes.
Core adds twenty-five complete playback and lifetime bodies, with 908 native bytes.
Two complete readonly 22050 Hz voice tables add 104 bytes and bind all twenty-six entries to actual providers.
Their read methods preserve the public output word and native counter layout in readable C++.
Checks reject the compiler's earlier public-argument reuse and verify callback changes through the actual returned packet.
The 5512 Hz interface and its MMX path remain open.

Menus adds the complete 146-byte button-state handler at `0060B8F0`.
The setter at `0060B1D0` remains unresolved after its private emitted-tail check failed.
Eight shared RTS profile read and lifetime bodies add 849 native bytes to the networking inventory.
Their real one-slot table and two format strings add twelve bytes.
Their source files reside with the graphics work, but these eight bodies receive no graphics inventory credit.
Profile writers and the OGL startup reader and writer remain open.

Physics adds fourteen complete persistent-transfer, factory, lookup, insertion, pair, and allocator-access bodies, with 2,326 native bytes.
One four-byte import cell binds the existing persistent-object Archive method to the actual source provider.
This cell is reconstruction glue and receives no native data-owner credit.
The transfer retains its actual writable public argument home and callback-visible scratch fields.
A Release-only private-copy defect and a known-class scratch-output defect are corrected before the final build.
Pool and guard storage remain genuine unresolved views. This does not establish a rebuilt RTS DLL.

Final normal Debug and optimized Release library builds pass.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Focused normal-object checks, complete native ledgers, readonly-owner checks, import bindings, and current archive-member checks pass.
Unchanged fixture inputs retain their passing results after the final physics-only rebuild.
Complete component links, real IO, private-frame and scratch-register identity, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Session voice, playback reset, and source bindings

Thirty-three more address-associated bodies enter the source inventory, with 3,075 native bytes.
Twenty-two actual menu data owners add 709 payload bytes.
Core adds the session voice decoder, format selector, three pool allocators, three constructors, and temporary-buffer initializer.
These nine bodies contain 1,121 native bytes and retain native retry, callback, output-width, and cleanup behavior.
Three voice interface tables remain genuine unresolved views.

Menus adds nine dialog callbacks and action providers, with 454 native bytes.
Six complete event-binding tables and sixteen physical name strings add the exact 709-byte owner set.
The setter at `0060B1D0` remains a real unresolved boundary.
Networking adds twelve playback-reset and clock providers, with 1,219 native bytes.
Physics adds complete archive byte, pointer, and string transfer providers, with 281 native bytes.
Three import-pointer cells bind existing Archive calls to those actual source bodies.
Those twelve bytes are reconstruction glue and receive no native data-owner credit.
Persistent-object transfer remains unresolved.

Four native memory import edges now bind to actual recovered RTS allocation and free providers.
Five existing source aliases cover the Main and OGL bridges. This binding correction adds no body or owner credit.
The bridges retain their native tail-call packets without an extra adapter.

Final normal Debug and optimized Release library builds pass.
The rebuilt Debug recovery checker passes its import gate and exits successfully.
Focused normal-object fixtures, native instruction audits, import gates, and archive-member checks cover this batch.
Real IO, complete interface providers, private stack-byte identity, final component links, and full-game compatibility remain unproved.
No original executable or DLL runs. Original assets and private evidence remain local.

### Wide-format engine and concrete data owners

Twenty-two more address-associated bodies enter the source inventory, with 3,732 native bytes.
Thirty-six actual data owners add 459 payload bytes.
Core adds ten complete wide-format engine, argument, output, conversion, and flush bodies, with 2,842 native bytes.
The startup formatter now calls the actual engine and wide-output providers.
Its composed Debug and Release check produces the expected startup path and both terminator bytes.
Separate checks cover public argument changes, literal argument words, signed lengths, conversion failures, and output failure counts.

Networking adds eight playback, dispatch, and clock bodies, with 767 native bytes.
Physics adds four archive lookup bodies and wrappers, with 123 native bytes.
Their focused checks retain callback changes, public argument homes, collision traversal, and native x87 rounding points.
Graphics adds two exact base tables, with twenty payload bytes and no function credit.
Menus adds thirty-four exact cache descriptors, pointer words, and strings, with 439 payload bytes and no function credit.
All fifty-eight prior dialog bodies retain their machine code and relocations apart from the six descriptor symbol type spellings.

The final normal Debug and Release libraries build successfully.
Focused reconstructed-code checks pass with import gates and actual archive members.
No original executable or DLL runs.
The larger playback phases, archive transfer import and entry bindings, and six dialog binding-table extents remain open.
Private stack-byte and fault-register identity remain unproved. Complete component links and full-game compatibility remain unverified.

### Main startup and concrete interface providers

Fifty-five more address-associated bodies now enter the source inventory, with 2,084 native bytes.
Fifteen actual data owners add 369 payload bytes.
Core adds four startup-text, name-address, modem-query, and wide-format wrapper bodies, with 277 native bytes.
The scaleUI DWORD and disable-modem byte add five bytes of actual profile storage.
Their widths, initial values, and distinct following storage match the native evidence.

Graphics adds six OGL factory and lifetime bodies, with 235 native bytes.
Two interface tables and the serial counter add 24 bytes.
Menus adds thirty-eight complete dialog virtual, lifetime, listener, and show providers, with 1,075 native bytes.
Ten actual interface tables add 340 bytes and connect their eighty-five native function-pointer words to source providers.

Networking adds three complete recording wrap and navigation bodies, with 290 native bytes.
Wrap retains the native copy length sample and publishes the new event only after restoring the stage.
Physics adds two archive hash insertion methods and two publication wrappers, with 207 native bytes.
They retain the allocator's actual argument-output homes, fresh adjacent argument samples, and ordered overlapping stores.

Normal Debug and optimized Release library builds pass with both final ABI corrections.
The rebuilt Debug checker passes its import gate and exits successfully.
Focused normal-object fixtures and archive checks pass for all five areas.
Checks retain the dialog byte-return contract and reject the archive wrapper's former overwrite of a public argument slot.
Unchanged fixture inputs retain their preceding passing results after current archive-member checks.

The main and session-driver objects now have source providers for all direct address-associated dependencies.
Their transitive dependencies remain incomplete.
The next batch above supplies the wide-format engine, dialog cache owners, two renderer base tables, playback advancement, and archive lookup providers.
The archive transfer import and entry bindings remain open.
No original executable or DLL runs. Final component links and full-game compatibility remain unverified.

### Window service providers and event allocation

Thirty-seven more address-associated bodies now enter the source inventory, with 4,286 native bytes.
Menus adds twenty complete dialog lifecycle, constructor, lookup, session-registration, listener-growth, and character-filter bodies, with 2,610 native bytes.
Five complete manager and recursive tree cleanup bodies add another 614 native bytes.
These supply the three production window-service bodies that the preceding checkpoint left unresolved.

Core adds the file dialog's two actual CRT classifiers, with 86 native bytes.
They reuse existing locale state and retain native masks, load sizes, signed width gates, and full provider returns.
Graphics adds three actual OGL providers behind the earlier window dispatchers, with 54 native bytes.
They retain native byte and word stores and reuse the existing accounting-state view.

Networking adds seven complete event-allocation and helper bodies, with 922 native bytes.
These supply the real begin, reserve, commit, and allocation stages used by recording.
The allocator retains its callback-driven retirement loop and fresh state reads.
Physics adds thirty-three writable metadata owners, with 368 payload bytes and no function credit.
They supply native names, profile keys, pointer tables, and suffix fields already used by model initialization.

Normal Debug and optimized Release library builds pass.
The rebuilt Debug checker passes its import gate and exits successfully.
Focused normal-object fixtures and archive checks pass for all five areas.
The network fixture also calls the existing queue wrapper through the new allocation providers.
Physics checks match all thirty-three metadata payloads and seventeen pointer relocations in both configurations.

Dialog tables, descriptors, strings, and global slots still use borrowed native views.
Renderer accounting and table bindings and several event-retirement providers remain unresolved.
Final component links and full-game compatibility remain open. No original executable or DLL runs.

### Session window startup and its native providers

Thirty-four more address-associated bodies now enter the source inventory, with 2,183 native bytes.
This batch adds no native storage owner.
Core adds five complete window lifecycle, mode-selection, and image bodies, with 879 native bytes.
Startup retains staged cleanup, exact success gates, callback arguments, and low-byte option tests.
Mode and image paths retain the native reads after callbacks.

Graphics adds four renderer dispatchers and the named STP loader, with 158 native bytes across five bodies.
The loader retains the decoder's status and reads the current file word before closing it.
Menus adds twelve window service and input bodies, with 516 native bytes.
These include the actual one-byte event-ring cleanup return and complete resource-manager predicate.

Networking adds eight controller completion, phase, and model-notice bodies, with 368 native bytes.
Physics adds four model resource queries, with 262 native bytes.
Resource queries retain signed action selection, unaligned bank storage, ignored provider status, and fresh cache reads.

Normal Debug and optimized Release library builds pass.
The rebuilt Debug checker passes its import gate and exits successfully.
Focused normal-object fixtures, native checks, and archive checks pass for all five areas.
These checks use explicit external providers and state. No original executable or DLL runs.

Dialog services at `00603DF0` and `00603ED0` and manager cleanup at `00612AD0` remain unresolved production declarations.
Event allocation providers, remaining state owners, final component links, and full-game compatibility remain open.
The body inventory does not establish complete replacements.

### Complete session stages and native startup dependencies

Nineteen more address-associated bodies now enter the source inventory, with 2,496 native bytes.
Core adds seven complete model-session and renderer-resource lifecycle bodies, with 647 native bytes.
These supply the session driver's remaining model and resource stages.
Model cleanup retains callback-visible marks, signed free indices, resource clears, and descriptor argument order.
Resource startup retains the native failure path that repeatedly releases the failed slot.

Menus adds the complete session profile loader at `00454DB0` and its genuine physical-memory import wrapper.
These two bodies contain 1,299 native bytes. The loader retains five speed profiles, twenty-five system profiles, and five parsed system rows.
Its x87 operations retain native precision and rounding boundaries. Native state and profile tables remain external views.

Networking adds five controller phase, position, and stage providers, with 347 native bytes.
Fresh signed phase reads, ordered overlapping position copies, and the actual record-bank trim remain visible.

Physics adds the complete model-binding initializer at `0051FDC0`, with 136 native bytes.
Four proven zero-filled state owners add 14,484 bytes for groups, profile text, action keys, and the shared pointer.
Graphics adds three complete renderer startup bodies and the Main renderer-resource dispatcher, with 67 native bytes.
A proven loader-zero guard adds one byte. Repeated startup still registers its exit callback when the guard is already set.

Both normal Debug and optimized Release library builds pass. The rebuilt Debug checker passes its import gate and runs successfully.
Core's normal-object fixtures and archive checks pass. They use actual service bodies, the real renderer dispatcher, and explicit external-state/provider fixtures.

Normal-object checks and gated fixtures also pass for menus, graphics, networking, and physics.
No original executable or DLL runs. Session window startup, remaining owners, final component links, and full-game compatibility remain open.

### Player save and profile bindings

Twenty-eight more address-associated bodies now enter the source inventory.
These bodies contain 1,677 native bytes. They use readable C++ and existing production providers.
Core adds five complete player-save, directory-formatting, trimming, and classification bodies, with 729 native bytes.
The save path retains directory order, every nonzero success status, and profile identifier 20.
Formatting retains full input scans, truncation, signed character checks, and fresh output lengths after callbacks.

Normal Debug and Release fixtures pass with the actual copy and move providers. External state remains unresolved.

Menus adds seven renderer queries used by session profile setup, with 98 native bytes.
Normal fixtures check receiver, slot, byte results, integer tail calls, flags, and unrounded 80-bit x87 returns.
The complete profile loader at `00454DB0` remains unresolved.
Networking adds seven record-controller preparation and reset bodies, with 518 native bytes.
Checks cover virtual callbacks, current context reads, ordered stores, and twenty record insertions.

Physics adds nine 64-byte name-profile methods, with 332 native bytes.
Its actual 13-entry vtable adds 52 readonly bytes and connects the existing 51-entry profile array to real methods.
Normal-object fixtures and relocation checks pass. Profile-array lifecycle and x87 checks also pass.
Graphics binds its four-slot C startup range to three existing callbacks. This adds 16 writable bytes and no function count.
The normal graphics audit checks the original table words, relocations, and unique current archive providers.

Both normal Debug and Release library builds pass. The rebuilt Debug checker passes its import gate and runs successfully.
No original executable or DLL runs. Final component links, complete state ownership, and full-game compatibility remain open.

### Session cleanup and native startup storage

Sixteen more address-associated bodies now enter the source inventory.
Core adds race cleanup, its node/allocator providers, profile-file cleanup, and both resource cleanup stages.
These seven bodies contain 639 native bytes. Payloads remain captured across release callbacks.
The secondary tree's cached root follows the native reload points, and counters receive fresh reads after frees.
File cleanup clears the file word on every path without writing a nonzero close status into it.

Menus adds the complete topic-mask profile loader at `004514D0`, with 101 native bytes.
Its four data owners contain 29 logical bytes. The description remains a borrowed native view.
Networking adds four bank startup/lifetime entries, with 56 native bytes.
They retain the actual outer-object view, initialization order, exit callback, and full registration result.

Physics adds four profile-array lifecycle entries, with 98 native bytes.
Forward construction, reverse destruction, and native zero-filled storage support the exact 51-entry array owner.
It spans 8,466 bytes, with an `A6h` stride. Its vtable and other profile storage remain external dependencies.
The normal group objects still retain the checked x87 multiplication without an intermediate rounding store.

Graphics adds three bounded resource-reader state providers: a 20-byte cache, one-byte guard, and four-byte registry head.
Native references and initialization support these 25 payload bytes. They add no function count or enclosing owner.
Both normal archives contain unique current providers for this state.

Both normal Debug and Release library builds pass. Focused reconstructed-code checks pass in both configurations.
Core and menu fixtures also pass against the actual normal objects. Object checks cover the network and physics lifecycle providers.
Real component initialization, remaining state/vtable owners, final PE links, and full-game compatibility remain open.
Original files and private evidence remain local. No original component ran. No files were uploaded.

### Voice loading, defaults, and record insertion

Fourteen more address-associated bodies now enter the source inventory.
Core adds both voice bank loaders, name/state queries, refresh, text publication, and the actual forward wide-character copy.
These seven bodies contain 852 native bytes. The source uses the real resource manager and preserves the wave-decoder dependency.
It retains the native secondary-to-primary refresh and primary cleanup after secondary resource failure.
Native stack-slot evidence separates the opened file from the three decoder metadata outputs.

Menus adds three RTS defaults-list providers, with 111 native bytes.
The source retains ordered head publication, removed links, and fresh links after reset callbacks.
The native defaults head now has one four-byte owner, supported by its zero-filled storage and complete image reference check.
Main retains its actual SetDefaults import.
Networking adds complete bank insertion and its outer-object wrapper, with 341 native bytes.
It reuses the recovered writer and overlapping move providers, retaining priority order, capacity checks, and fresh final counters.

Physics adds complete track-model group initialization and its text reset, with 593 native bytes across two bodies.
The source retains all 51 profile bindings, suffix writes, partial pair parsing, and native output-count updates.
Both normal objects retain x87 integer multiplication and a single final float store for each result.
This avoids rounding the integer to float before multiplication. The profile storage and strings remain genuine external views.

Graphics now supplies the parser's two bounded writable scan-set arrays, with six and two payload bytes.
Native reference checks support these exact views. They add no function count or guessed enclosing owner.
Scanner checks now use those production arrays and confirm that writes affect parsing.
Private composed checks also use the actual floating assignment, parsing, scaling, packing, and numeric data providers.
The checks retain the native packer's subnormal carry/restore behavior. They do not add function counts or replace the conversion algorithm.

Both normal Debug and Release library builds pass.
Focused fixtures pass in both configurations. Core and menu fixtures also pass against their actual normal objects.
The existing voice lifecycle checks pass after the record view gains its native fields.
The wave decoder, remaining state owners, complete component links, and full-game compatibility remain open.
Original files and private evidence remain local. No original component ran. No files were uploaded.

### Full input parser, profile serializer, and persistent reader

Twenty-five more address-associated bodies now enter the source inventory.
Graphics adds the complete renderer input parser and string wrapper, with 2,649 native bytes.
Native comparison establishes its relationship to the existing Main parser, including all provider and data-address differences.
The source retains renderer-owned state and reuses two identical arithmetic providers.
It adds no substitute host parser.

Menus adds the RTS profile serializer, actual Save wrapper, and formatted-file output bridge.
These three bodies contain 953 native bytes. Main retains its original RTS import boundary.
Networking adds record encoding and overlapping destination relocation, with 162 native bytes across two methods.

Physics adds seven bodies, with 804 native bytes.
These include the persistent loader, renderer converter, complete archive reader, two recursive tree removers, and two genuine return-only exit callbacks.
The original reader contains a success path that the saved decompiler output incorrectly removes.
The recovered source retains that path, native status checks, output publication, and ordered cleanup.
Two original zero-fill guard bytes now have exact storage owners.

Core adds eleven session voice bodies, with 416 native bytes.
The wrappers retain the actual object-call contract. The release paths preserve all 413 primary and 132 secondary records.
Caller evidence identifies the callback address setter. The source adds no substitute voice loaders or storage owners.

Both normal Debug and Release library builds pass.
Focused reconstructed-code fixtures pass in both configurations. Core and menu fixtures also pass against both normal objects.
The rebuilt Debug recovery check passes after its original-module import exclusion.
Original code and assets remain local. No original component ran. No files were uploaded.
Complete component links, native runtime behavior, and full-game compatibility remain unverified.

### Session lifecycle and remaining provider paths

Fifteen more address-associated bodies now compile as readable C++.
Core adds session startup, initialization, teardown, and the genuine profile-default import thunk.
Graphics adds six character and multibyte input helpers.
Physics adds track-model initialization, its resource-load wrapper, and the pit-lane count getter.
Menus adds the complete dirty-bank profile-save path. Networking adds round-robin record-bank validation.

The profile-default thunk retains its original RTS import boundary.
The RTS startup table now binds to an existing product initializer through a linker alias.
That binding adds no function body or storage. The native initializer caller ignores the return register.

Both normal Debug and Release library builds pass. The rebuilt Debug recovery check passes after its import check.
Focused fixtures pass in both configurations. Session and menu fixtures also pass against the normal build objects.
Static checks cover the native bodies, profile import, and both configurations of the RTS initializer binding.
The track resource-load wrapper has static and compilation checks only.

No original game code ran. Original assets and private evidence remain local. No files were uploaded.
The full parser, resource providers, state owners, and complete component links remain open.

### Provider reuse and resource lifetimes

Thirteen more address-associated bodies now compile as readable C++.
Graphics adds descriptor read, unlocked read, and stream refill, including text translation, lookahead, and error handling.
Physics adds track-model release and its genuine constant group-count provider.
Menus adds bank reset, resource release, row release, class count, and class validation.
Networking adds both record queries and the actual nonce/CRC validator.
The query interfaces now use the native Boolean byte result, rather than unsupported DWORD return bits.

Core [shared provider bindings](core.md#shared-provider-bindings) connect three existing providers without new forwarding bodies or storage.
Thirty compared code sections retain their bytes. Nine relocations now name the existing definitions across both configurations.
Both normal Debug and Release library builds pass. The rebuilt Debug checks pass after the original-DLL import exclusion.
Focused reconstructed-code checks cover renderer reads, callback-sensitive cleanup, and nonce/CRC validation.
The actual menu helper objects retain the required ECX/EDX behavior found in native callers.

No original game code ran. Original assets and private evidence remain local. No upload or component replacement follows.
The remaining parser engine, dirty-bank save path, resource implementations, state owners, and complete application links remain open.

### Behavior at actual call boundaries

Six more readable bodies now enter the normal source inventory.
Core [registry shutdown](core.md#game-state-registry-shutdown) removes states 28 through zero, then 29, through the existing provider.
Physics supplies the [track directory chain](physics.md#track-directory-chain-boundary), plus its exact seven-byte writable string.
Menus supplies [two player-target reset entries](menus.md#player-profile-target-reset). Both normal object pairs match their native bytes after relocation.
Graphics supplies [stream character return](graphics.md#parser-input-recovery-and-descriptor-reader-frontier), with the original stream layout and allocation dependency.
Networking supplies [record-bank trimming](networking.md#record-bank-trim-behavior-recovery), including signed priorities and ordered wrapping updates.

These bodies preserve their reviewed call contracts and memory behavior. Four use different generated instruction layouts.
The evidence records actual callers and providers instead of treating each byte difference as a behavior difference.
This scope does not establish arbitrary fault-register identity, indirect caller completeness, or component replacement compatibility.

Both normal Debug and Release library builds pass.
The rebuilt Debug registry check passes after an import check excludes original game DLLs.
Focused graphics and networking assertion checks pass in Debug and Release.
The graphics allocation-failure check uses a private fixture. The actual allocator failure route has static review only.
The physics chain and writable string pass complete private and normal-object checks.
No original game code runs, and no original assets or private evidence leave the workspace.

### Three small native dependencies

The build now includes three readable C++ bodies, with nineteen native instruction bytes in total.
The [session model counter](core.md#session-model-counter) supplies Main `005A1910..005A1916`.
The [race configuration getter](physics.md#race-configuration-getter) supplies Main `00544BF0..00544BF5`.
The [session-ready getter](menus.md#session-ready-byte-getter) supplies Main `0043F840..0043F845`.
Both normal Debug and Release objects match these native bodies after their genuine external address relocations.
The counter has no relocation. The getters each retain one storage binding without a new storage owner.
Both normal library builds pass. No behavioral test or original game component ran.

Graphics now has a checked 2,734-byte parser dependency capture across five bodies.
Networking confirms the existing RTS string-search alias in both current archives.
These findings add no source body or replacement component.
The larger foreground-window proposal remains private because its emitted native boundary still differs.

A raw archive audit records 1,351 external names without same-name archive definitions at the start of this batch.
This count includes platform imports and linker aliases. It is not a count of missing game implementations.
Its saved symbols and names remain in `.local/core/current-library-frontier`.
The full game, state owners, component links, and runtime compatibility remain incomplete.

### Final cache selector

The [final cache selector](networking.md#native-final-cache-selector) adds 186 checked bytes and 84 instructions.
It retains two selection scans, staggered public reads and saves, late count reads, and partial-AL returns.
The [two selector children](networking.md#native-final-cache-selector) now add 56 checked bytes and eighteen instructions.
Independent review checks their actual saved words, ordered stores, RET-four route, and rewritten-home external tail jump.
The [paired downstream capture](networking.md#native-parent-record-allocation-and-append) adds another 56 bytes and 21 instructions.
It closes the selected tail's ordinary one-word cleanup and retains signed-count aliases and the fresh count read.

The [allocator and constructor capture](networking.md#native-parent-record-allocator-and-constructor) adds 69 bytes and 22 instructions.
Constructor RET-four closes the wrapper's ordinary nonzero cleanup and preserves its full EAX receiver result.
Pool binding, actual return-word aliases, table targets, and source equivalence remain unresolved.

The [parent-table capture](networking.md#native-parent-table-target-and-direct-providers) adds 84 checked bytes and thirty instructions.
Root checks all 583 input and output records, three zero terminals, empty stderr, original bytes, graphs, and 28 controls.
Independent actual review agrees with those checks. Complete source and lifetime ownership remain unqualified.

The first [parent-pool publisher pair](menus.md#first-parent-pool-publisher-source-proposal) now emits the exact eleven-byte leaf in both configurations.
Both genuine relocations name the correct undefined parent anchors, without new storage.

Independent first-result review agrees with the private code and relocation evidence.
The first [complete-object inspection](menus.md#private-parent-publisher-object-qualification) now passes 173 current identities and 57 rejection controls per configuration.
It retains complete raw objects without metadata normalization. Independent actual inspection review agrees with the complete result.
The source inventory and normal library remain unchanged.

The accepted normal library and 3,944-body inventory remain unchanged.
No original or recovered game code runs. No complete drop-in replacement qualifies.

The [DirectX record-output creator](graphics.md#native-directx-record-output-creator) adds another 124 checked bytes and 52 instructions.
Its six-word packet retains late public reads, unresolved cleanup, actual provider-left stores, and partial-AL results.
The output provider and later teardown target remain unbound.
The [private Renderer project copy](graphics.md#private-renderer-project-copy) now passes complete payload, membership, and original-identity checks.
The first selected-export wrapper stops during preflight without a qualified export.
Its [scope error](graphics.md#selected-export-preflight-scope-error) includes unrelated renderer evidence trees before the exact project-member gate.
Root stops only the identified faulty worker and preserves its partial output. The original session reports exit one.
Separate post-stop checks match both project trees against the unchanged copy receipt.
No selected listing, completed internal preservation receipt, or native qualification follows.

The separate [preliminary DirectX listing](graphics.md#preliminary-directx-byte-listing) now matches all 838 original bytes across 279 raw decoder rows.
Its zero exit, empty stderr, exact input identities, and complete raw coverage do not establish a native instruction partition.
The cancelled Ghidra attempt remains unqualified. No source or inventory credit follows.

The separate [DirectX manual review](graphics.md#preliminary-directx-byte-listing) now accepts all 279 native instructions and bounded local machine contracts.
It retains every call packet, actual stack offset, partial-register effect, REP operation, alias, and fault boundary.
An explicit stack-base clarification changes no encoding, packet table, or frozen preliminary receipt.
Dynamic providers, source equivalence, and complete renderer replacement remain unresolved.

The [direct DirectX provider](graphics.md#native-directx-direct-provider) adds 233 checked bytes and 92 instructions with independent actual review.
Its conditional slot-68 packet retains four words from preceding calls rather than inventing local cleanup.
The [factory origin frontier](graphics.md#directx-factory-origin-frontier) identifies the original import, thunk, field2E publication, and conditional field62 getter targets.
Root checks all 167 selected original bytes and 24 named requirements. Independent static review agrees with the bounded frontier.
No source, normal-library, inventory, or component qualification follows.

The [factory publisher and thunk capture](graphics.md#native-directx-factory-publication) adds 48 checked bytes and seventeen instructions.
Root checks 85 unchanged inputs, ten outputs, two zero terminals, empty stderr, native/manual partitions, and 29 controls.
The store retains actual provider-left ESI, and both outer exits consume four public bytes. Independent actual review agrees with the bounded result.
The source inventory and accepted normal library remain unchanged.

The [first foreground-service pair](core.md#first-foreground-service-source-proposal-rejected) compiles but fails the unchanged native gate.
Its bodies omit native saves and zero-extend the tail arguments instead of preserving their upper register bits.
The source and objects remain private evidence, without a retry or inventory credit.

The [genuine foreground tail provider](core.md#native-foreground-tail-provider) now adds 360 checked bytes and 104 instructions.
Its callback rereads, saved/public-home overwrites, ordered x87 effects, and two external tails remain explicit native requirements.
The shared tail target `005F78F0` now has [seventy checked bytes and twenty instructions](core.md#native-foreground-signal-provider).
Its zero route pushes the signal argument before incrementing ECX, and both returns retain actual provider state through POP ECX.
Current normal objects fail that native contract despite unique, byte-identical archive bindings.
Debug adds a frame. Release changes the zero-route count register and increment epoch.
The source-built replacement remains unqualified, without a source edit or inventory increase.

The [task-signal acquire and release capture](core.md#native-task-signal-acquire-and-release) adds thirty checked bytes and fifteen native instructions.
Both current release bodies exactly match the native eleven bytes and bind uniquely to their actual archive members.
Acquire still fails the complete register and flag requirements despite matching the ordinary Boolean result.
The remaining provider `005F7F10`, complete incoming references, metadata, and final interfaces remain open.
No complete component or drop-in replacement qualifies.

The [background-advance capture](core.md#native-background-advance-provider) adds twenty checked bytes and six instructions at `005F7F10`.
It retains the AL-only predicate, full provider EAX, actual return storage, and separate external tail.
The original PE export table binds its first target to `bgIsRunning` at `005F7C90`.
Release retains the local instruction shape through genuine relocations. Debug has concrete register, flag, and stack differences.
The two downstream source qualifications and final bindings remain open, without a source edit or inventory increase.

The [running query and thread advance](core.md#native-running-query-and-thread-advance) now add 132 checked bytes and 52 instructions.
They retain partial-AL results, signed wrapped division, five imported-call packets, pending argument aliases, and actual return storage.
Their local native contracts do not close imported-provider effects, storage ownership, source equivalence, or final bindings.
The source inventory and complete-component qualification remain unchanged.

The [current query and thread objects](core.md#current-running-query-and-thread-objects) now have concrete failure evidence.
Release query retains incorrect upper EAX bytes despite its matching size and ordinary Boolean result.
Both thread builds change native provider packets. Release also caches an import target and introduces stack-array reads.
Exact archive bindings and fifteen unchanged normal records establish provenance, not replacement fidelity.

The [first shared-parent append pair](menus.md#first-shared-parent-append-source-proposal-rejected) compiles but fails the native register and fault-state gate.
Both 31-byte bodies rotate the count and public-word registers, despite matching ordinary counts, stores, flags, and cleanup.
The first source and objects remain private evidence, without a variant, retry, or inventory credit.

### Native count and renderer teardown captures

The [unique-key count provider](networking.md#native-unique-key-count-provider) adds 103 checked bytes and 42 instructions.
Both parent call sites consume its full EAX count despite the decompiler's void spelling.
Fresh public-home reads, separate key reads, saved-word aliases, and output-extent requirements remain explicit.

The first DirectX teardown capture adds 204 checked bytes and 68 instructions at `10053660`.
Its four indirect calls and four REP clears retain actual provider state, DF, memory aliases, and fault epochs.
The first count-source pair compiles, but both 113-byte bodies fail native save, register, and flag requirements.
No source variant or compiler retry follows. The rejected source remains private evidence.

The accepted normal library and 3,944-body source inventory remain unchanged.
No original or recovered game code runs. No complete drop-in replacement qualifies.

### Cache provider and first request-source result

The [cache-pointer provider](networking.md#native-cache-pointer-provider) adds 198 checked native bytes and eighty instructions.
It retains two pending count packets, public-home reuse, separate loop cleanup epochs, and the actual post-provider EBP result.
The original unrun packet retains its control defect. A separate corrected fixture reaches the intended reachability assertion.

The [first foreground-request pair](core.md#first-foreground-request-source-proposal-rejected) compiles, but both bodies fail the unchanged native gate.
Direct memory comparisons omit native EAX samples. The synchronous target read also moves before both argument pushes and changes EDX.
No source variant or compiler retry follows.

The [DirectX publication trace](graphics.md#native-global-publication-and-lifetime-target) checks another eighty bytes without a decoder.
It selects actual teardown dependency `10053660`, not another matrix trial.
The accepted normal library and 3,944-body source inventory remain unchanged.
No original or recovered game code runs. No complete drop-in replacement qualifies.

### Deferred cache publication and matrix rejection

The [resource callback capture](networking.md#deferred-resource-callback-and-cache-publication) adds 329 checked native bytes and 100 instructions.
It identifies both cleanup depths and the actual cache-count store after provider `004EAB20`.
Dispatcher completion, that provider, table ownership, and constructor receiver provenance remain unresolved.

The [dispatcher capture](core.md#complete-foreground-dispatcher-capture) adds 206 checked bytes and 61 instructions.
It exposes the request's fresh published-slot read and the service's full-word packets after partial-byte updates.
The current source does not establish those native requirements. No callback type or source body changes.

The [first DirectX matrix pair](graphics.md#first-directx-matrix-proposal-rejected) compiles but fails register, flag, and fault-state requirements.
Equal final matrix values do not repair those differences. The first result remains unchanged without a source variant or compiler retry.
The accepted normal library and 3,944-body inventory remain unchanged.
No original or recovered game code runs. No complete drop-in replacement qualifies.

### Constructor dependencies and first key-query result

The [DirectX constructor child](graphics.md#native-directx-constructor-child) adds 148 checked native bytes and 54 instructions.
Its strided clear leaves each fourth DWORD untouched. The matrix helper retains sixteen ordered stores and explicit register effects.
The [network resource-pointer helper](networking.md#resource-pointers-to-the-constructor-receiver) adds 155 checked bytes and 51 instructions.
It reuses 108 producer bytes, exposes the mutable fifth public byte, and retains the actual REP count without a four-entry bound.

Both captures pass independent review. Allocator effects, deferred publication, and receiver-table provenance remain open.

The [first read-only key-query pair](core.md#first-read-only-key-query-proposal-rejected) compiles but fails the unchanged native gate.
Both bodies add two public-home writes and a reload. No compiler retry or source variant follows.
The accepted normal library and 3,944-body source inventory remain unchanged. No game code runs, and no complete component qualifies.

### Normal callback publication adopted

The [normal callback adoption](physics.md#normal-callback-publication-adopted) changes only four compiler pragma lines around the existing unit.
Both library builds pass, and all eight complete bound function windows retain the native instructions.
Each archive changes only callback member 1011. The other 1,717 non-MASM payloads remain exact.
Root and independent review accept the normal proof and the supported final preservation copy of 4,009 files.

All 13,702 normal-proof identities match through preservation closure, before the later physics and progress documentation updates.
Historical pins and the failed first preparation remain unchanged.
The source inventory remains 3,944. No complete component qualifies, and no original or recovered game code runs.

### Renderer helper capture and callback preparation boundary

The [DirectX helper capture](graphics.md#native-directx-publication-helpers) adds 98 checked bytes and closes one local register-preservation gap.
The remaining helper reaches three virtual providers with actual x87 and stack packets.
The [foreground contract](networking.md#registration-foreground-predicate) checks another 32 bytes and identifies the original `GetCurrentThreadId` import.
Neither native contract adds a source implementation or a complete component.

The [first callback adoption preparation](physics.md#first-callback-adoption-preparation-stopped) stops at an inherited CMake exclusion before any source change.
The failed packet remains preserved. A separate preparation must retain CMake as unchanged evidence.
The accepted normal unit and source inventory remain unchanged. No original or recovered game code runs.

### Callback publication match and separate key trial

The [private callback-publisher trial](physics.md#private-callback-publishers-match-native-instructions) matches all four native instruction sequences in both configurations.
Root checks complete objects, eight function windows, exact export names, and genuine slot relocations.
The accepted normal unit remains unchanged. Adoption still needs fresh source context and both normal archive checks.

The [separate DWORD key trial](core.md#separate-dword-snapshot-trial-rejected) removes the first snapshot spill but fails flags, registers, and saved-word ordering.
Both rejected experiments remain private and unchanged after their result records.
The [renderer publication trace](graphics.md#conditional-directx-pool-publication-target) identifies conditional target `10028140` and two exact helper boundaries.
The [network registration providers](networking.md#registration-node-providers) add 52 checked native bytes and actual RET-twelve packets.
The independent review records one incorrect context hash without changing pinned evidence.

The source inventory remains 3,944. No complete component qualifies, and no original or recovered game code runs.
All 13,687 non-documentation records in the accepted normal proof still match. Only the same six documentation identities differ.

### Region-producer trial and renderer release boundary

The [first region-producer compiler pair](physics.md#first-region-producer-compiler-trial) succeeds, but its changed entry and Debug helper calls fail native qualification.
The targeted clear now emits REP STOSD, but stack, helper, store-order, and return-state differences remain disqualifying.
The decoder's explicit ten-byte gap receives a separate retained-row check, without changing the original result.
The canonical producer remains unchanged.
The [DirectX release-provider capture](graphics.md#native-directx-reference-release-provider) checks 37 bytes, signed count handling, and partial-AL returns.
The [shared RTS free contract](menus.md#shared-rts-free-export-and-dispatch-words) checks both fragments and the physical dispatcher packet.

The [factory registration contract](networking.md#factory-registration-provider) checks 206 bytes without another decoder run.
The [key-snapshot diagnosis](core.md#first-key-consumer-compiler-trial-rejected) identifies a separate address-free mechanism without another source or compiler trial.
The source inventory remains 3,944. No complete component qualifies, and no original or recovered game code runs.

### Key-consumer rejection and DirectX teardown

The [first key-consumer compiler pair](core.md#first-key-consumer-compiler-trial-rejected) succeeds, but both emitted bodies fail the native contract.
An added snapshot spill allows an aliased output to change the final key value. No normal source adoption follows.
The [DirectX teardown capture](graphics.md#native-directx-teardown-and-free-import-bridge) checks 85 bytes and the separate six-byte RTS import bridge.
The three release calls retain fresh intervening global reads before the final clears.

The [mode-consumer contract](menus.md#new-region-mode-word-and-direct-consumers) checks 449 bytes without discarding the caller's full mode word.
The [region-producer proposal](physics.md#region-producer-direction-dependent-clear) identifies a concrete descending-clear difference in the current source.
The [clamp readiness decision](networking.md#clamp-source-readiness-decision) retains the missing raw argument-home and x87 evidence.
The source inventory remains 3,944. No complete component qualifies, and no original or recovered game code runs.

### Shared input capture and alternate renderer frontier

The [shared input-boundary capture](core.md#native-shared-input-boundary-provider) checks 262 bytes, 76 instructions, and both retained caller contexts.
It records direction-dependent copies, pending arguments, fresh axis counts, x87 stores, and late publication.
The [alternate renderer frontier](graphics.md#alternate-renderer-component-frontier) selects the DirectX bind-and-lifetime route, not another OpenGL leaf.
Its five catalog windows total 1,210 bytes. Instruction contracts and replacement DLL targets remain missing.
The [first DirectX phase](graphics.md#first-directx-capture-and-preserved-endpoint-failure) preserves four decoder outputs, then fails an incorrect return-only endpoint check.
The [pure retained-output audit](graphics.md#retained-directx-audit-and-first-unbind-capture) checks 1,166 bytes without another decoder run.
The separate first unbind/tail capture adds 96 checked bytes. It preserves the earlier failed phase unchanged.
The [sample/key capture](core.md#native-axis-sample-and-key-providers) checks another 78 bytes and closes the parent's local sample-provider ESI dependency.

The [physics tail contracts](physics.md#release-tail-saved-word-composition) check 467 bytes and retain actual save/store/POP relations.
The [release-child closure](physics.md#native-release-child-closure) checks the complete 889-byte local subtree, without an automatic saved-word exclusion.
The [release caller assessment](networking.md#pool-release-caller-and-next-provider) keeps the failed register boundary explicit and selects the next constructor provider.
The [first constructor-clamp capture](networking.md#native-constructor-clamp-and-holder-tail) checks 88 bytes and the actual RET-four and holder-tail boundaries.
The independent size-class review also agrees with the preserved first rejection.
The [native free-block search](menus.md#native-free-block-search-and-concrete-output-word) establishes one concrete output-word separation before the split route.
The source inventory remains 3,944. No complete component qualifies, and no original or recovered game code runs.

### Pool-release and size-class trials

The [first pool-release trial](networking.md#first-pool-release-compiler-trial-rejected) compiles in both configurations but fails the native register boundary.
Its nineteen-byte body retains the ordered memory effects but changes intermediate fault states and final register values.
No normal source adoption follows.

The [first size-class trial](menus.md#first-size-class-compiler-trial) also compiles, but changes ECX and zero-route flags.
Its complete physical-object inspection retains both actual objects and all 323 current records. Neither first trial enters the normal build.
The [shift contracts](graphics.md#multiplier-shift-provider-stack-order) close the multiplier's two remaining immediate native helpers.
The [physics release contract](physics.md#release-counter-and-actual-saved-esi) identifies GlobalFree and retains the counter-to-saved-word obligation.
The [next core frontier](core.md#next-shared-input-provider-frontier) selects the real shared-parent provider rather than an invented pending-state callee.
The source inventory remains 3,944. No complete component qualifies, and no original or recovered game code runs.

### Size-context trial and native provider composition

The [separate axis-count trial](core.md#separate-axis-count-size-context-trial-rejected) changes one pragma byte after a distinct review.
Both compiler runs succeed but retain the rejected twenty-byte body. No canonical source changes or inventory credit follow.

The [multiplier contract](graphics.md#extended-multiplier-public-words) checks 544 bytes and all three genuine helper calls.
The [split-provider contract](menus.md#native-split-provider-saved-words) checks 364 bytes and closes both size-class calls.
The [opcode-zero composition](physics.md#opcode-zero-provider-composition) identifies the actual one-byte RET provider.
The [left-pool capture](networking.md#pool-left-gap-and-initial-image-state) checks 102 bytes without assigning the four-byte gap to an owner.
The source inventory remains 3,944. No complete component qualifies, and no original or recovered game code runs.

### Axis-count first source rejected

The [axis-count provider](core.md#native-axis-count-provider-and-first-source-rejection) now has eighteen checked bytes and its first fixed readable-source trial.
Both compiler runs succeed, but CMOV-based emission changes the native registers, count-read fault state, and final flag source.
The complete private objects remain rejected. The source inventory remains 3,944.

The [decimal-scale contract](graphics.md#decimal-scale-public-exponent) checks 124 bytes and both writable table initializers.
The [block-helper contracts](menus.md#native-block-helper-continuations) check 191 bytes and close the actual size-class EDX-preservation boundary.
The [operation assessment](physics.md#readable-operation-source-requirements) records all ten cases and the missing provider-left ESI requirements.
The [pool left-boundary assessment](networking.md#pool-left-gap-and-initial-image-state) establishes specified initial zero state, without assigning a gap owner.
No complete component qualifies. No original or recovered game code runs, and all original assets remain local.

### Input-key publication proposal rejected

The [first input-key publication trial](core.md#first-input-key-publication-proposal-rejected) compiles in both configurations but fails the native boundary checks.
Debug adds a reached helper call and changes saved-word order. Release omits a zero-route save and leaves EDX unchanged.
Both complete objects remain private evidence, with no source variant or retry.
The source inventory remains 3,944. No complete drop-in replacement qualifies.

### Native composition requirements extended

The [extended-digit contract](graphics.md#extended-digit-public-packet) checks 659 bytes and exposes public counters, pending arguments, and direction-dependent stack writes.
The [adjacent pool capture](networking.md#adjacent-pool-writer-boundary) checks 102 bytes and constrains the next header boundary without a storage-owner claim.
Its erroneous unused tail label remains preserved and explicitly excluded from qualification.
The [allocation composition](physics.md#native-allocation-status-and-pointer-outputs) separates pointer output from the later status publication.
The [current operation review](physics.md#current-allocation-operation-transport-mismatch) measures extra transport frames and a concrete Release flag difference.
The [menu source requirement](menus.md#heap-public-word-source-requirement) retains public-word reuse and the partially written mode DWORD.
These findings add no source credit and require no original or recovered runtime execution.

### Native pool publisher adopted

The [pool publisher](networking.md#normal-pool-publisher-adopted) passes both fixed normal builds, strict complete-object checks, and independent preservation review.
All 1,717 old non-MASM payloads remain exact. Only eleven named MASM timestamp fields retain their existing allowance.
The accepted post-build copy contains 4,009 exact source/copy pairs and retains the complete change ledger.
The source inventory becomes 3,944, without a storage-owner or drop-in claim.

The immutable documentation window is complete. Later documentation changes do not refresh historical proof identities.
No original or recovered game code runs. All assets and private evidence remain local.

### Native provider requirements strengthened

The [input-key publication capture](core.md#native-input-key-publication-provider) adds 39 native bytes with conditional argument reads and a DF-dependent copy.
The [double-extension contract](graphics.md#double-extension-public-packet) checks 182 bytes and a caller-visible public-word mutation.
The [node allocation wrapper](physics.md#current-node-allocation-wrapper-mismatch) has measured current-object stack, scratch, and flag differences.
The [menu heap coordinator](menus.md#current-heap-coordinator-mismatch) also passes a private output cell where native code passes a public argument word.

These findings retain actual native obligations rather than inferred C++ calling conventions.
They add no recovered-body credit beyond the separately adopted publisher and qualify no complete component.
No original or recovered game code runs, and no assets leave the workspace.

### Private publisher qualification and provider evidence

The [publisher inspection](networking.md#private-publisher-object-qualification) passes for both complete objects, with independent review and no source credit.
At that checkpoint, all 4,007 build pairs match the accepted root46 backup across 8,014 separate file identities.
The separate normal adoption and preservation now close the next publisher step.

The [tree insertion capture](physics.md#native-tree-insertion-caller) adds 568 checked bytes and the actual adapter-result use.
The [fixed float contract](graphics.md#fixed-float-provider-and-public-word-mutations) checks 463 retained native bytes and records further public-word mutations.
These results change the requirements for source fidelity without changing the 3,943-body inventory.
No original or recovered game code runs. No complete drop-in component qualifies.

### Clearing rejection and comparison-adapter evidence

The [first readable record clear](core.md#first-record-clearing-proposal-rejected) retains the publisher jump but moves arithmetic before the first store.
Both compiler outputs remain rejected because their register, flag, and fault states differ from native.
The [physics adapter capture](physics.md#native-tree-comparison-adapter) adds 39 checked bytes with pointer-identity and partial-register return paths.

The [menu allocator binding](menus.md#genuine-registry-allocator-binding) identifies the actual RTS provider without inventing a preservation guarantee.
The [graphics callback contract](graphics.md#native-float-callback-packet-and-binding) separates direct double capture, the initial trap target, and conditional formatter publication.
The exact private pool publisher remains eligible for normal leaf-library qualification without a complete pool owner.
Its [complete private object inspection](networking.md#private-publisher-object-qualification) now passes with 152 unchanged file identities and 57 mutation controls per configuration.
The separate normal adoption above now supplies that implementation credit.
No original or recovered game code runs. Assets and private evidence remain local, and no drop-in component qualifies yet.

### Pool initializer rejection and provider contracts

The [first full pool initializer](networking.md#first-full-pool-initializer-proposal-rejected) compiles to native length but changes registers and final flags.
Both configurations remain rejected, without a source variant or retry.
The [pool exit route](networking.md#pool-exit-registration-boundary) proves a registration attempt whose callback performs no pool cleanup.

New native contracts cover 607 bytes across [pool registration](networking.md#pool-exit-registration-boundary), [registry allocation](menus.md#native-registry-allocation-and-publication), and [input-record providers](core.md#native-record-mutations-and-publication).
The [formatter caller review](graphics.md#actual-formatter-caller-packets) adds concrete float, string, character, integer, and literal packets.
These results strengthen the replacement requirements without changing the source inventory or qualifying any drop-in component.
No original or recovered game code runs. All original assets and private evidence remain local.

### Exact private pool publisher and current provider gaps

The [pool startup capture](networking.md#pool-startup-and-first-exact-publisher-source) supplies 102 checked native bytes.
Its first readable slot publisher matches all eleven native bytes in both compiler configurations, with genuine address relocations and no storage owner.
This private result does not change the implementation inventory or prove startup integration.

The [additional matcher caller](core.md#additional-native-matcher-caller) supplies 131 checked bytes and its actual reusable output-word lifetime.
The [physics comparator](physics.md#current-comparator-object-mismatch) and [menu registry getter](menus.md#registry-getter-provider-gap) have measured current-object fidelity gaps.
The [graphics state witness](graphics.md#writable-classification-state) shows conditional lead-byte activation through an original output write.
No original or recovered game code runs. No assets or private evidence leave the workspace.
All original components remain in scope, and no drop-in replacement qualifies yet.

### Current renderer mismatch and input matching evidence

The [current formatter comparison](graphics.md#current-formatter-continuation-mismatch) finds measured stack-cleanup and physical-binding differences in accepted baseline objects.
This finding does not claim an ordinary-output runtime failure or extend earlier bounded checks.
The [first pool allocator pair](networking.md#first-pool-allocator-proposal-rejected) compiles but fails native register, stack, and fault requirements in both configurations.

The [input matcher](core.md#native-input-record-matching-helper) adds 194 checked native bytes and 82 instructions, with three actual caller packets.
The [lookup assessment](physics.md#lookup-source-and-comparator-limits) identifies concrete REP, direction, segment, and fault obligations in its existing comparator.
The [current menu resize bodies](menus.md#current-resize-bytes-and-remaining-callbacks) match all 97 native bytes in both configurations, without closing their callback chain.
No implementation inventory or drop-in component qualification changes.

### Native modifier, archive lookup, and reference-factory contracts

The [modifier helper](core.md#native-input-modifier-helper) adds 46 checked bytes and twelve instructions.
Its [first source pair](core.md#first-input-modifier-source-check-rejected) compiles but changes the native stack, registers, and fault behavior. Both outputs remain rejected.
The [RTS lookup](physics.md#archive-class-name-lookup-boundary) adds 112 bytes and 53 instructions, including its actual returned-address behavior.

The [reference-factory chain](networking.md#factory-and-lifetime-native-capture) adds 489 bytes and 177 instructions across six providers.
Its first preparer failure exposed an incorrect 33-byte delete length. The separate correction retains all 35 bytes and the original failure.
The renderer ledger also selects a concrete post-output continuation for physical-object comparison.
The menu auto-size review checks 175 existing native bytes and identifies actual resize and movement targets.
No implementation inventory or drop-in component qualification changes.

### Input capture-mode body and provider provenance

The [core input tail capture](core.md#capture-mode-input-tail) checks 1,594 bytes and 420 instructions, including the actual final tail transfer.
The [network producer review](networking.md#conditional-session-reference-provenance) traces one conditional factory-to-vtable path for all thirteen cleanup cells.
The [renderer provider review](graphics.md#profile-formatter-provider-boundary) retains mutable public argument words and unresolved frame aliases.
The [menu provider review](menus.md#diagnostic-text-provider-boundaries) identifies actual invalidation and auto-size callback targets without assuming fixed tables.
The [RTS selection](physics.md#archive-class-name-lookup-boundary) identifies a lookup whose full returned address matters despite a void decompile.
These steps add native evidence and concrete provider boundaries. They do not add qualified implementations or drop-in components.

### Renderer string proposal rejected and session lifetime captured

The [first renderer string compiler pair](graphics.md#first-renderer-valuestringrep-proposal-rejected) succeeds, but both bodies change native stack, sampling, cleanup, and fault behavior.
Both complete objects remain local. No retry or source adoption follows.
The [session lifetime capture](networking.md#shared-session-reference-lifetime-frontier) checks 899 bytes and 316 instructions across cleanup and four callers.
It establishes public-word reuse and genuine tail transfers, not complete ownership or provider compatibility.
No implementation inventory or component qualification changes.

### First archive hash insertion proposals rejected

The [first fixed compiler pair](physics.md#first-archive-hash-insertion-proposals-rejected) succeeds but introduces native frame, register, and store-epoch differences.
Debug also adds runtime-check calls. Both complete objects and all first results remain local and unchanged.
Root and independent review agree. No source adoption, normal build, retry, inventory increase, or component qualification follows.

### Archive insertion and renderer export frontiers

The [paired RTS insertion capture](physics.md#archive-hash-insertion-evidence) checks 165 bytes and 67 instructions, with all inputs unchanged.
Its native contract retains different allocator-output homes, late argument reads, and bucket publication before entry initialization.
The [renderer export review](graphics.md#renderer-profile-string-export-frontier) checks three complete wrappers and retains their required late destination reloads.
The paired insertion and renderer proposals now have the separate rejections above. Both remain private and unadopted.
No implementation inventory or component qualification changes.

### Persistent-object archive listing retained after preservation failure

The [RTS archive-body query](physics.md#persistent-object-archive-body-evidence) supplies all 741 bytes and 246 stored instruction rows for `10002000`.
A separate original-PE comparison matches the bytes and direct control-flow displacements.
The query's preservation packet fails because four project-index files change timestamps and file identities, without byte changes.
All fourteen preservation copies remain unchanged. The failed result stays intact without a retry or restoration.
No source inventory or component status changes.

### Native renderer format-address helper adopted

The [format-address helper](graphics.md#normal-format-address-helper-adopted) passes the fixed normal Debug/Release pair and complete object checks.
Both six-byte bodies retain their genuine address relocation and native register, flag, stack, and fault requirements.
All 1,716 old non-MASM archive members remain byte-exact. The eleven named MASM members retain only their timestamp allowance.
Root and independent review accept the normal evidence and final 4,007-file copy set.
The source inventory becomes 3,943. Data ownership, export wrappers, final DLL linkage, and drop-in compatibility remain unproved.

### Separate source-only baseline selected

The [unchanged-source build baseline](networking.md#separate-source-only-baseline-selected) passes the fixed Debug/Release pair and complete archive checks.
Root and independent review agree with all 1,727 members per archive and the fresh 4,005-file backup.
The pending game-main rebuild is resolved without source backdating or a hook retry.
The recorded count remains 3,942. No final component or drop-in status changes.

### First normal scene-hook trial stopped

The [scene-hook trial](networking.md#first-normal-scene-hook-trial-stopped) builds successfully but fails the strict old-archive payload check.
Both new hook objects match the native body and binding. The rebuilt old caller changes metadata beyond its allowed baseline.
The [accepted state is now restored](networking.md#accepted-state-restored-after-the-scene-hook-trial), with all trial files preserved locally.
All 4,005 selected build files match accepted bytes and metadata. Four trial files remain recoverable.
The separately qualified source-only baseline now resolves the pending game-main rebuild without source backdating.
The qualified count remains 3,942. No compiler retry or weaker gate follows.

### Native failed-load callback setter

The [RTS setter contract](physics.md#native-failed-load-callback-setter) covers all 101 bytes and 28 instructions, including the uninitialized result-slot read.
The reviewed correction fixes a reader-hash transcription error without changing native checks or the failed first packet.
All 57 original audit identities and six separate driver identities match. Independent static inspection agrees.
No source-body count or component status changes.

The [first setter proposal is rejected](physics.md#first-failed-load-setter-proposal-rejected): both objects emit 128 bytes instead of the native 101.
The complete rejection observer retains stack, register, operation-order, and flag evidence with 340 unchanged identities.
Independent static inspection agrees. No source adoption or compiler retry follows.

### Profile equality proposal rejected

The [renderer profile equality check](graphics.md#profile-valueequalsdefault-native-contract-and-first-rejection) retains a complete native contract and both failed compiler outputs.
The emitted stack, register, fault, and byte-comparison requirements differ from the native DWORD comparison.
All 67 input identities match. Independent inspection agrees with the full objects and finite flag comparison.
No source-body count or component status changes.

### Native scene-receiver publication and clear

The [publication and clear contracts](networking.md#native-scene-receiver-publication-and-clear) retain all 81 native bytes and 24 instructions.
The audit preserves interleaved public-word reads, ordered stores, and the fallback provider's unresolved effects.
All 58 input identities match. Ninety-eight changed-input controls fail, and independent inspection agrees.
No recovered-body count or component status changes.

### First normal modem trial stopped

The [modem adoption trial](core.md#first-normal-modem-trial-stopped) builds in both configurations but fails the strict caller check.
Its code bytes stay unchanged, but symbol indices and data payloads differ beyond the approved rename.
The [accepted state is now restored](core.md#accepted-state-restored-after-the-modem-trial), with all trial evidence preserved locally.
Both archives exactly match the accepted 1,727-member payload sets. All 4,005 selected build files match accepted bytes and metadata.
The four trial files remain recoverable. The canonical worktree is clean before this documentation update.
No recovery count changes, compiler retry, weaker check, or new source-build claim follows.

### First private scene-hook match

The [scene-hook proposal](networking.md#first-private-scene-hook-match) emits the complete native instruction body in both private configurations.
Its genuine receiver binding, tail jump, and full object files pass independent static review.
The separate qualification passes with 66 unchanged input identities and 38 changed-input controls per configuration.
Normal adoption remains pending. The 3,942-body count stays unchanged.

### Private DWORD modem-predicate match

The [DWORD source view](core.md#private-dword-modem-predicate-match) matches the complete fourteen-byte native body and binding in both private configurations.
It preserves the original register, flag, fault, and return requirements without assembly or changed compiler options.
The old bool proposal stays rejected. Its current caller reference remains unresolved until a separate binding change qualifies.
No normal adoption or function-count change follows from this private match.

### Modem proposal and scene recycle checks

The [first modem proposal](core.md#first-private-modem-predicate-check) compiles but fails full EAX and ECX requirements.
Its AL result, defined TEST flags, initial read-fault state, and return stack boundary match.
The [first transferBytes proposal](physics.md#first-private-archive-transferbytes-check) retains 55 bytes but changes stack, register, alias, fault, and return-flag requirements.
The [scene recycle helper](networking.md#native-scene-recycle-contract) now has a checked native contract for its captured pointers and separate ordered stores.
These results leave the normal archives and the 3,942-body count unchanged.

### Reached provider contracts and reset rejection

The [gamma query](graphics.md#native-gamma-query-contract) now has a checked native contract, including its read across saved-frame bytes.
The [Archive transfer bridge](physics.md#native-archive-transferbytes-bridge) retains different read-route and write-route file-sample epochs.
The [modem predicate](core.md#native-modem-enabled-predicate) retains partial CL, full EAX, and flags from its byte sample.
The [first reset-entry proposal](graphics.md#private-reset-entry-rejection) fails its complete native-body and provider-register checks.
Matching ordinary stack packets and defined comparison flags remain explicit.
None adds a recovered body. Both normal archives remain at the 3,942-body checkpoint.

### Diagnostic file cleanup normal adoption

The [diagnostic file cleanup](menus.md#diagnostic-file-cleanup-normal-adoption) matches its complete native body and both bindings in normal Debug and Release builds.
Both archives add one unique cleanup provider and retain all 1,715 old non-MASM payloads unchanged.
No compiler flag changes. The table remains an undefined address-only dependency, without a new owner.
The menu total becomes 977 bodies. The project total becomes 3,942.
Final-link resolution and complete drop-in components remain unqualified.

### Private cleanup match and provider checks

The [diagnostic file cleanup](menus.md#private-diagnostic-file-cleanup-match) matches its complete native body and bindings in both private configurations.
At that private checkpoint, normal-library adoption remained unqualified and the source-body count remained 3,941.
The [audio allocation proposal](physics.md#private-audio-allocation-provider-check) fails its register, stack, alias, and fault checks despite matching ordinary return flags.
The [renderer reset entry](graphics.md#native-renderer-reset-entry) now has a complete bounded native contract, without a source implementation or recovery credit.

### Display-mode and audio-holder evidence

The [display-mode proposal](graphics.md#private-display-mode-helper-check) fails its complete native-body check after the first fixed compiler pair.
The [audio-holder bridge](physics.md#native-audio-holder-construction-bridge) now has a complete native contract, including ten-word forwarding and separate reference stores.
Neither result adds a source body. Both normal archives remain unchanged at the 3,941-body checkpoint.

### Private provider checks

The [Archive table-release proposal](core.md#private-archive-table-release-check) compiles but changes next-read and clear-fault stack states.
The [validating bank-query proposal](networking.md#private-validating-bank-query-check) compiles but changes count-read and provider-entry states.
Both complete-object checks reject the proposals. Their genuine dependencies and matching behavior remain explicit.
Neither proposal enters the normal library. Its archives remain byte-identical to the 3,941-body checkpoint.

### Native volume getter

The [volume getter](physics.md#volume-getter-normal-adoption) now matches its complete native body and binding in both normal builds.
Its IA32 option applies to this source only. Both archives retain all 1,714 old non-MASM payloads unchanged.
The actual compiler marker remains explicit, with concrete installed CRT providers and no new project owner.
The menu total becomes 976. The project total becomes 3,941, while physics remains at 705.
Final-link resolution and complete drop-in components remain unqualified.

The [private diagnostic cleanup](menus.md#private-diagnostic-scratch-cleanup-check) compiles but fails its instruction-body and earlier store-fault checks.
Its matching provider packet and final EAX result remain explicit. No rejected implementation enters the library.

### Further native provider contracts

The [mode-selection helper](graphics.md#native-display-mode-selection-helper) retains fresh packet reads, fallback writes, and direction-dependent REP effects.
The [diagnostic scratch cleanup](menus.md#native-diagnostic-scratch-cleanup) reaches the genuine delete provider before three ordered late stores.
Both complete native audits pass. Neither contract adds a recovered implementation or function credit.

### Private record-validator rejection

The [first record-validator proposal](networking.md#private-record-validator-check) compiles but differs in cursor timing, CRC argument timing, register assignments, and return flags.
Both emitted bodies contain 138 bytes instead of the native 112 bytes.
The proposal remains private. No normal build or function credit follows.

The [getter marker read](physics.md#getter-compiler-marker-provider) identifies actual installed CRT providers and 79 existing undefined references per normal archive.
The marker is an explicit compiler dependency, not an invented owner. That read alone proves neither getter adoption nor final-link resolution.

The [native table-release contract](core.md#native-archive-table-release) identifies the genuine free dependency and late direction-dependent clear.
Its first readable source proposal remains private and uncompiled.

### Record-bank query callers

The [two query callers](networking.md#query-callers-normal-adoption) match their complete native bodies and target bindings in both normal builds.
Both archives add two unique callers and retain all 1,712 old non-MASM payloads unchanged.
The networking total becomes 628 bodies. The project total becomes 3,940.
Both query implementations remain undefined. No complete replacement component follows.

### Reached provider contracts

The [native bank queries](networking.md#native-bank-queries-and-record-check) require two public stack words and partial-AL results, unlike their retained C declarations.
The [volume caller](physics.md#native-volume-getter-caller-boundary) consumes ST0 directly through multiplication and comparison, without a narrowing store.
The [display target](graphics.md#display-restoration-target-contract) retains unchecked rectangle reads and distinct fresh dimension samples.
These contracts add no implementation or function count.

The [diagnostic exit proposal](menus.md#private-diagnostic-exit-check) compiles privately but fails its register-residue and complete-body checks.
Its matching access order and defined flags remain explicit. No rejected implementation enters the normal library.

The [ordinary-read getter](physics.md#private-ordinary-read-getter-check) matches the native instruction body and binding in both private builds.
That private check adds no function credit. The later normal adoption retains the explicit compiler dependency.
The [Archive prefix](core.md#background-service-archive-prefix) passes its layout assertions but establishes no complete object size or callable implementation.

### Priority-four record-bank caller

The [priority-four caller](networking.md#priority-four-caller-normal-adoption) now matches its complete native body and actual trim binding in both normal builds.
Both archives add one unique caller and retain all 1,711 old non-MASM payloads unchanged.
The networking total becomes 626 bodies. The project total becomes 3,938.
The trim implementation, final component mapping, and drop-in compatibility remain unqualified.

The [getter IA32 check](physics.md#getter-ia32-context-and-return-type-limit) removes SSE instructions but still emits scratch stores absent from the native body.
The C++ return declaration remains unproved. The later caller read and wider-return rejection retain that limit.

### Display-restoration callback

The [display callback](graphics.md#display-restoration-callback) now matches its complete native body and genuine bindings in both normal builds.
Both archives add one unique callback and retain all 1,710 old non-MASM payloads unchanged.
The graphics total becomes 755 bodies. The project total becomes 3,937.
The actual target implementation, final component mapping, and drop-in compatibility remain unqualified.

The [native core callbacks](core.md#native-container-exit-callbacks) compile as RET immediate zero instead of native one-byte RET.
The [volume getter](physics.md#environment-volume-getter-contract-and-private-check) compiles through an added SSE and stack-scratch path instead of direct FLD.
Those private proposals fail the strict native-body checks and remain excluded.
The [next bank callers](networking.md#further-record-bank-caller-contracts) now have native contracts. Both tail targets remain unimplemented.
The [private priority-four candidate](networking.md#private-priority-four-caller-check) matches its complete native body and later passes normal adoption.

### Diagnostic exit dependency

The [diagnostic exit callback](menus.md#diagnostic-configuration-exit-contract) now has a complete selected native contract.
Its actual delete target matches an existing canonical provider. Ordered byte updates and late configuration clears remain explicit obligations.
This evidence adds no implementation or function count. Complete lifetime and drop-in compatibility remain unqualified.

### Record-bank callers

The [bank callers](networking.md#record-bank-caller-adoption) now match both complete native bodies and bindings in both normal builds.
Both archives add two unique providers and retain all 1,708 old non-MASM payloads unchanged.
The networking total becomes 625 bodies. The project total becomes 3,936.
The bank implementation, state ownership, final component mapping, and drop-in compatibility remain unqualified.

The [configuration initializer](menus.md#diagnostic-configuration-initializer-contract) and [volume constructor](physics.md#environment-volume-constructor-contract) now have byte-bound native contracts without recovered implementations.
The [node-release](core.md#private-background-node-release-check) and [gamma-restoration](graphics.md#private-gamma-restoration-compile-check) proposals compile privately but fail their complete native-body checks.

### Diagnostic configuration getter

The [configuration getter](menus.md#diagnostic-configuration-getter-normal-adoption) now matches its complete native body and address binding in both normal builds.
Both archives add one unique getter without a configuration owner. All 1,707 old non-MASM payloads remain unchanged.
The menu total becomes 975 bodies. The project total becomes 3,934.
Configuration lifetime, complete diagnostics, final component mapping, and drop-in compatibility remain unqualified.

The [bank suffix proposal](networking.md#private-suffix-removal-compile-check) compiles privately but fails its complete native-body check.
The [actual volume provider](physics.md#actual-environment-volume-provider) now has a byte-bound x87 contract without a recovered implementation.

### Background shutdown tail

The [shutdown tail](core.md#background-shutdown-tail) now matches all five native bytes and its actual target binding in both normal builds.
Both archives add one unique provider and retain all 1,706 old non-MASM payloads unchanged.
The core total becomes 877 bodies. The project total becomes 3,933.
Complete shutdown behavior, final component mapping, and drop-in compatibility remain unqualified.

The [reset-message route](graphics.md#actual-reset-message-callback-route) now identifies the actual LPARAM callback and its return boundary.
The [menu getter](menus.md#diagnostic-configuration-getter-normal-adoption) also passes its later normal integration check.
The [volume consumers](physics.md#environment-volume-consumers) and [bank suffix removal](networking.md#record-bank-suffix-removal-contract) have native contracts without recovered implementations.

### Packed record-bank view

The [record-bank header](networking.md#packed-record-bank-layout-views) now describes the native descriptor and bank layouts without a storage owner or function implementation.
New native evidence confirms a second embedded bank and the `980Ch` copy count.
One Win32 syntax-only check passes all sixteen layout assertions. No normal archive changes or runtime checks follow.
The project total remains 3,932. Complete bank behavior, storage lifetime, and component replacement remain unqualified.

### Lifecycle evidence and rejected private candidates

The [background lifecycle review](core.md#background-lifecycle-dependencies) records both missing native bodies, with 441 bytes and 144 instructions.
The [record writer](networking.md#private-record-writer-compile-check) and [environment exit callback](physics.md#private-track-environment-exit-compile-check) compile privately but fail their unchanged native checks.
Neither candidate enters the shared source or recovery count. The project total remains 3,932.
Both normal archives remain unchanged. No original component or recovered runtime runs.

### Background release

The [background release body](core.md#background-release-normal-adoption) now matches all 39 native bytes and four bindings in both normal builds.
Both archives add one unique provider and retain all 1,705 old non-MASM payloads unchanged.
The core total becomes 876 bodies, including ten application bodies. The project total becomes 3,932.
The missing content-release implementation, singleton ownership, final component mapping, and drop-in compatibility remain unqualified.

### Renderer window-reset callback

The [window-reset callback](graphics.md#renderer-window-reset-callback) now matches its complete native tail transfer and both bindings in both normal builds.
It reuses the existing singleton owner without a duplicate definition.
Both archives add one callback provider and retain all 1,704 old non-MASM payloads unchanged.
The graphics total becomes 754 bodies. The project total becomes 3,931.
The larger reset methods, state lifetime, final component mapping, and drop-in compatibility remain unqualified.

### Worker stop-event boundary

The [worker stop-event method](menus.md#worker-stop-event-boundary) now matches its complete native body and real Windows import in both normal builds.
Both archives add one unique provider and retain all 1,703 existing non-MASM payloads unchanged.
The menu total becomes 974 bodies. The project total becomes 3,930.
Complete owner and event lifetime, final component mapping, and drop-in compatibility remain unqualified.

### Worker join boundary

The [worker join method](menus.md#worker-join-boundary) now matches its complete native body and real Windows import in both normal builds.
Each archive adds one unique provider and retains all existing non-MASM payloads unchanged.
The menu total becomes 973 bodies. The project total becomes 3,929, including the earlier two game-main value leaves.
Complete worker ownership, final component mapping, and drop-in compatibility remain unqualified.

### Recording initialization route

The [record-bank initializer review](networking.md#record-bank-initializer-native-route-and-rejected-candidates) now establishes the complete native body and its conditional CRT wrapper route.
Two readable candidates fail the native register and fault-stage checks. Neither enters the shared source or recovery count.
The project total stays 3,926. Storage ownership, startup composition, and component replacement remain unqualified.

### Renderer loading-head boundary

The opt-in `nr2003_ogl_loading_head_boundary` target now supplies the renderer import jump at `10057D14` in readable C++.
Both normal object builds and the [static isolation check](graphics.md#renderer-loading-head-object-target) pass.
The combined archives and 62 protected Main output files remain unchanged.
The project total stays 3,926. This isolated target does not supply the constructor, shared-state owner, or replacement renderer DLL.
Later [link-only probes](graphics.md#link-only-renderer-import-selection) select the exact named RTS import and account for both generated jumps.
The probes do not load or run. Final renderer composition and shared-state ownership remain unqualified.

### RTS version queries

The networking source now supplies exact readable bodies for `productMiniVersion` and `productMicroVersion`.
Both normal builds and complete object/archive checks pass. The [networking evidence](networking.md#mini-and-micro-version-exports) records their names, ordinals, and shared owner.
The project total becomes 3,926. Final export publication, array lifetime, and drop-in compatibility remain unqualified.

### RTS capability exports

The physics source now supplies the original `mmxOk`, `sseOk`, and `sse2Ok` bodies in readable C++.
Both normal builds and the complete object/archive check pass. The [physics evidence](physics.md#cpu-capability-exports) records their native addresses and ordinals.
The functions reuse existing byte owners without a new CPU query or state definition.
The project total becomes 3,924. Final export publication, initialization, and component compatibility remain unqualified.

### Game-server byte queries

The core source now supplies three exact six-byte queries at `0061D940`, `0061D950`, and `00625DB0` in readable C++.
The ready-query declaration now returns a raw byte instead of `bool`. Its existing caller retains its prior instruction bytes.
Both normal builds pass. The [core evidence](core.md#game-server-byte-queries) records all header consumers and the separate metadata checks.
The project total becomes 3,921. State ownership, complete gameplay providers, and drop-in compatibility remain unqualified.

### Game-view pending query

The core source now supplies the exact six-byte getter at `00624770..00624775` in readable C++.
Both normal builds and the corrected complete object/archive check pass. The [core evidence](core.md#game-view-pending-byte-getter) retains the failed checker report.
The getter reuses an existing unresolved byte declaration without new storage.
The project total becomes 3,918. Complete gameplay behavior and component replacement remain unqualified.

### Current-allocation export

The physics source now supplies the original RTS `memCurrentAllocated` body at `1000AF60..1000AF65` in readable C++.
Both normal builds and complete object/archive checks pass. The [physics evidence](physics.md#current-allocation-export) records export ordinal 241 and the existing counter owner.
The project total becomes 3,917. Replacement DLL publication and complete component compatibility remain unqualified.

### Recording-selector and renderer dependency checks

The [private recording selector](networking.md#private-recording-selector-check) compiles but changes native registers and fault-stage state.
It remains private and unqualified, without a syntax sweep or assembly fallback.
The [renderer composition review](graphics.md#parsestring-composition-check) identifies an unproved copy-provider contract after the classifier bridge recovery.
Neither check adds a shared body. The project total stays 3,916, and complete component replacement remains unqualified.

### Recording backlink

The networking source now supplies the exact fifty-byte leaf at `00501EE0..00501F11`.
Both normal builds and complete object/archive checks pass. The [networking evidence](networking.md#recording-backlink-leaf) retains the rejected readable candidate.
The body reuses the existing base owner and leaves the end-address storage unresolved.
The project total becomes 3,916. Complete recording behavior and component replacement remain unqualified.

### Native classifier bridge

The renderer now supplies the exact forty-byte classifier bridge at `10059EDB..10059F02`.
It uses the existing native ABI mechanism to retain the registers and flags that the private C++ candidate changed.
Both normal builds and the complete object/archive checks pass. The [graphics evidence](graphics.md#native-whitespace-classifier-bridge) retains the failed candidate and separate qualification.
The project total becomes 3,915. Renderer `ParseString` and complete component replacement remain unqualified.

### Classifier and gameplay dependency checks

The [private renderer classifier](graphics.md#private-whitespace-classifier-check) compiles but fails native register, cleanup, and flag requirements.
It remains private without recovery credit.
The [menu dependency review](menus.md#missing-gameplay-advance-provider) identifies a consumed gameplay provider and its actual tail-jump boundary.
Neither check adds a shared source body. The project total stays 3,914, and complete component replacement remains unqualified.

### Physical-memory export

The runtime source now supplies the original `memTotalPhysical` body at `1000C510..1000C515`.
Both normal builds retain its exact load-and-return instructions through the existing scalar owner.
The [physics evidence](physics.md#physical-memory-export) records original export ordinal 245 and Main's named-import slot.
The project total becomes 3,914. Replacement DLL publication and complete component compatibility remain unqualified.

### Renderer byte setter

The renderer source now supplies the raw-byte setter at `10015890..1001589C`.
Both normal builds emit its exact thirteen native instruction bytes and retain one archive provider.
The [graphics evidence](graphics.md#renderer-byte-setter) records the native reference and static preservation checks.
The project total becomes 3,913. Complete renderer tables and drop-in compatibility remain unqualified.

### Renderer shutdown fidelity

Four scoped compiler controls restore the native five-byte shutdown frame in Release.
Both Release callers also regain the shutdown call and native allocation-read order.
The [graphics evidence](graphics.md#renderer-shutdown-frame) records the retained initial rejection and bounded correction.
Both normal builds pass. The project total stays 3,912, and complete component lifetime remains unqualified.
The [private allocator check](physics.md#private-allocator-plain-slot-check) improves callback call forms without qualifying its remaining packet state.

### Private constructor and allocator checks

The [menu constructor candidate](menus.md#private-layout-constructor-check) fails native register and memory-read timing checks.
The [physics split-tail candidate](physics.md#private-allocator-split-tail-check) preserves the original dispatcher status slot without an extra call frame.
Other instruction and state differences still reject complete allocator qualification.
Both candidates remain private. Shared source bodies and the 3,912 total remain unchanged.

### Renderer byte getter

The renderer source now supplies the table-referenced raw-byte getter at `10015790..10015796`.
Both normal builds emit its exact seven native instruction bytes and retain one archive provider.
The [graphics evidence](graphics.md#renderer-byte-getter) records complete object, archive, and preservation checks.
The project total becomes 3,912. Complete renderer tables and drop-in replacement compatibility remain unqualified.

### Renderer window-cell owner

The renderer module now supplies the native four-byte window cell at `10079E8C`.
Both normal library builds pass. Complete executable sections remain unchanged, and each archive has one zero-initialized cell owner.
The [graphics evidence](graphics.md#renderer-window-cell-owner) records data, symbol, metadata, timestamp, and preservation checks.
The configuration method and complete renderer replacement remain unqualified. The total stays 3,911.

### BGCar dependency evidence

The [core frontier](core.md#bgcar-factory-and-double-pool-frontier) now includes complete native evidence for both missing double-pool helpers.
The first readable factory candidate compiles but fails native comparison and stays private.
A [built RTS allocator audit](physics.md#later-built-provider-audit) also identifies concrete stack and register gaps beyond the repaired Main import.
No source adoption or count change follows. The total stays 3,911.

### Main allocator import boundary

The existing Main allocator boundary at `005CFCE4` now matches its original six-byte import jump in Debug and Release.
Both normal builds pass. The other 44 code streams in the source unit remain exact.
The [runtime evidence](runtime.md#main-allocator-import-boundary-repair) records complete object and archive checks, reader corrections, and metadata limits.
This repair adds no recovered-body credit and does not qualify final component behavior.
The total remains 3,911. No original component or recovered runtime runs.

### Main loading-head boundary target

The opt-in `nr2003_main_loading_head_boundary` target now builds the readable Main import boundary at `005CFCEA`.
Debug and Release pass with zero warnings and errors. Both complete six-byte jumps match after native slot binding.
The exact decorated import-slot alias, full object coverage, metadata shape, and generated target isolation pass static checks.
Both recovered archives remain byte-identical, and their provider selection does not change.
The [runtime evidence](runtime.md#main-only-loading-head-object-target) records the original import relation and remaining component requirements.
Private no-entry link probes also select the correct named RTS getter and account for both jumps and their relocation fields.
Both links and four static LLVM reads return zero. The probes do not establish Main startup or final loader selection.
This import boundary adds no recovered-body credit. The total remains 3,911.
No original component or recovered runtime runs.

### BGCar registration library adoption

The initializer at `005BEEC0` and jump wrapper at `005BEEB0` now enter both normal library builds.
Debug and Release pass with zero warnings and errors. All 45 native instruction bytes match after address binding.
Each archive has two unique new function providers in one added member.
Each retains 1,690 exact old member payloads and eleven assembler members with only COFF timestamp changes.
The [core evidence](core.md#normal-library-adoption) records object coverage, the log-reader correction, preservation scope, and unresolved dependencies.
The total becomes 3,911 bodies, including 869 core bodies. No storage owner or replacement component follows.
No original component or recovered runtime runs.

### BGCar registration startup evidence

Static inspection connects Main's entry path, initializer runner, and walker to the original BGCar registration cell.
The [core evidence](core.md#bgcar-loading-registration-startup-route) records the exact spans, getter import, and conditional traversal limits.
An isolated C++ candidate also matches the complete 40-byte initializer and five-byte jump wrapper in Debug and Release after native binding.
Complete object inspection passes. Normal-build adoption, source ownership, dependency providers, and final image placement remain open.
No table owner, class definition, recovered body, or replacement component follows from this evidence.
The total remains 3,909 bodies. The existing Debug and Release recovered archives remain byte-identical.

### Main timestamp boundary source selection

The opt-in `nr2003_main_timestamp_boundary` object target now builds one ordinary C++ import boundary in Debug and Release.
Both complete emitted bodies match Main `005CFCFC..005CFD01` after binding the original timestamp import slot.
The narrow header removes unrelated linker aliases without changing the archive's existing intrinsic source or focused-check dependencies.
Generated target and one-member archive checks pass. Both existing recovered archives remain byte-identical.

The total remains 3,909 bodies. This import boundary adds no recovered-body credit or replacement executable.
Later private link-only probes select the intended named RTS import and account for both linked jumps.
The [runtime evidence](runtime.md#link-only-timestamp-import-probe) records the complete static link scope and remaining component requirements.

The object report SHA-256 is `04513ee428682b6181a1d75af8162b92752c047729fcd6eb9e8d608d697f55ec`.
Before this note, independent inspection matched all 71 object-check inputs. Four static LLVM reads returned zero.
Final Main source-set composition, symbol selection, import mapping, metadata semantics, and the complete RTS provider remain unqualified.
No original component or recovered runtime runs.

### Shared loading-head getter and renderer profile setters

Three complete bodies now enter both normal Win32 library builds.
RTS getter `10001AC0..10001AC5` returns the shared state address without a memory read or storage definition.
Renderer setters `10015560..10015569` and `10015570..10015579` preserve the raw BYTE argument, AL result, and native stack cleanup.
Both builds pass. All 26 new native instruction bytes match after binding the getter's single address relocation.

The ten existing renderer leaf bodies remain exact. Each selected symbol has one physical archive provider.
Each archive retains 1,688 byte-identical other member payloads. Eleven named assembler objects differ only in COFF timestamp bytes.
The qualification SHA-256 is `64057d9803c1682df2fb6662e88a255280af035651c1b83dd7c375c4b2b23945`.
Independent inspection matches all 22 qualification inputs before and after the check.

The final bounded capture preserves 3,748 build files. Independent inspection matches all 7,496 source/copy byte identities.
This capture does not establish complete external-write coverage or transient behavior between observations.
The total becomes 3,909 bodies: 750 graphics, 700 physics, 972 menus, 867 core logic, and 620 networking.
Shared storage ownership, original export publication, metadata semantics, final mapping, and complete component replacement remain unqualified.
No original component or recovered runtime runs.

### Renderer profile export leaves

Ten complete four-byte renderer bodies now enter the normal library builds.
They cover twelve original export records because two pairs share native addresses.
Both builds pass with zero warnings and errors. All forty native instruction bytes match.
Each archive adds one member with ten unique providers, no code relocations, undefined providers, or writable state.
Each archive retains 1,688 byte-identical old member payloads. Eleven existing assembler members differ only in their COFF timestamps.
The code/data report SHA-256 is `f87745707596ee84e87debb2ba279b7494dce272755b5b306fb6fbd0e3974c21`.
The configure preflight typo and Debug timestamp-gate failure remain retained, with separate corrections and reviews.
The final capture preserves 3,746 build files. Independent inspection matches all 7,492 current source/copy byte identities.
The total becomes 3,906 bodies, including 748 graphics bodies.
Original export publication, metadata semantics, final mapping, and renderer replacement remain unqualified.
No original component or recovered runtime runs.

### Layout child invalidation relay

The relay at `00609E70..00609E77` reads the current child pointer and tail-jumps through its actual table slot `08h`.
Both normal builds match all eight native bytes, with no helper, frame, code relocation, extra access, or assembly.
The target receives the captured table in EAX, the current receiver in ECX, and unchanged incoming EDX and flags.
Both builds pass with zero warnings and errors. Each archive contains one relay provider.
All 135 prior bodies across sixteen changed members remain exact, with 1,683 other payloads byte-identical per archive.
The code/data report SHA-256 is `2a66144105468dbca5253da8b55359360a61720830de63d9c442ecd1b2a21cae`.
Independent inspection matches 97 qualification inputs and all 7,048 final source/copy byte identities.
One in-memory opcode change receives rejection without a file mutation or broad test claim.
The total becomes 3,896 bodies, including 972 menu bodies.
The complete group chain, table ownership, metadata semantics, final mapping, and component compatibility remain unqualified.
No original component or recovered runtime runs.

### Layout control identifier

The getter at `00609EA0..00609EA6` now reads the actual DWORD at receiver offset `199h`.
Both normal builds match all seven native bytes, with no code relocation, helper call, frame, or extra memory access.
The getter preserves ECX, EDX, arithmetic flags, and native return cleanup.
Both builds pass with zero warnings and errors. Each archive contains one getter provider.
All 134 prior function/helper bodies across sixteen changed members remain exact.
Each archive also retains 1,683 byte-identical other member payloads.
The code/data report SHA-256 is `049e8cba8671f549b9b44bad7743ecbf1ddfa5c8abbe852ac4650c57af0409d7`.
Independent inspection matches 97 qualification inputs and all 7,048 final source/copy byte identities.
The total becomes 3,895 bodies, including 971 menu bodies.
No assembly, storage, import, export, source unit, or CMake entry enters this change.
The related state setter, complete constructor chain, metadata semantics, final mapping, and component compatibility remain unqualified.
No original component or recovered runtime runs.

### Static queue lifetime wrappers

Three bodies now cover the CRT entry, exit registration, and holder-release callback at `00559DB0`, `00559E10`, and `00559E20`.
Both normal builds match all 62 native bytes and twelve relocation fields under the recorded address map.
Each archive contains one provider for each new body, seventeen unchanged previous bodies, and 1,696 unchanged other member payloads.
Both builds pass with zero warnings and errors.
The shared code/data report SHA-256 is `9d8046ada4e8f6882d27155066dabd76c9ed032648eb2916126284fb2f54a404`.
Independent inspection matches 47 qualification inputs and 7,048 final source/copy byte identities.
The total becomes 3,894 bodies, including 620 networking bodies. No assembly, storage, import, export, or CMake entry enters this change.
The original CRT slot and callback pointer establish selected entry paths, not successful registration or complete startup and shutdown.
Metadata, provider composition, ownership, final mapping, and drop-in compatibility remain unproved. No game or recovered runtime runs.

### Third static queue getter

The existing client-text unit now contains the complete six-byte getter at `0055C820..0055C825`.
Both normal configurations match every native byte after one queue-symbol relocation receives its recorded native address.
Both library builds pass with zero warnings and errors. Each archive contains one getter definition.
All sixteen previous bodies in the three changed members remain exact. All 1,696 other member payloads remain byte-identical per archive.
The code/data report SHA-256 is `1f3a81ac415c17fd760d938e79c2e0e56ab564a257e72cf6788b747b01bef0d9`.
Independent inspection matches 38 qualification inputs and 7,048 final source/copy byte identities.
The total becomes 3,891 bodies, including 617 networking bodies.
No storage, assembly, import, export, source unit, or CMake entry enters this change.
Metadata, queue ownership, final mapping, and drop-in compatibility remain unproved. No game or recovered runtime runs.

### One canonical queue reference

The background callback now uses the existing client queue declaration for native address `00C067EC`.
The duplicate core declaration is gone. This change adds no storage owner or recovered body.
Both normal library builds pass with zero warnings and errors.
Each archive retains 1,560 byte-identical member payloads. All 139 changed members pass code/data checks across 713 function byte sequences.
Only one code relocation per configuration changes, from the duplicate name to the existing queue symbol.

The code/data report SHA-256 is `e44b281bed1d00f7aa83ee56dcdafa43901db196f6b6b7412cfbdf286df12e1c`.
Independent inspection matches all 581 qualification inputs and 7,048 final source/copy identities.
The stopped reader result remains retained. A bounded reader represents the reviewed uninitialized section as an absent payload, without synthetic bytes.
Metadata semantics, archive indexes, storage ownership, final mapping, and drop-in compatibility remain unproved. The recovered-body total stays 3,890.

### Shared renderer configuration callback

Both normal library builds retain the complete five-byte callback at native `1001486F..10014873`.
The empty C++ body matches `558BEC5DC3`. The original function is empty, not a replacement stub.
The existing one-byte exit callback remains exact. Each archive contains one new callback provider and 1,698 unchanged other member payloads.
Both builds pass with zero warnings and errors. Independent inspection matches all 7,048 final source/copy identities and 28 qualification inputs.
The total becomes 3,890 bodies, including 738 graphics bodies. No new assembly, storage, import, source unit, or CMake entry enters this change.

The shared qualification SHA-256 is `785afe096d24020d85f5f8a84b04545b66d124064013299e2f2df15b316d24fe`.
The larger configuration method remains private and fails its register, flag, call-state, and epilogue gates.
Final callback mapping, metadata semantics, provider composition, and whole-component compatibility remain unproved. No game or recovered runtime runs.

### Private descriptor-open update order

Both isolated objects for native `1001FC3B` emit identical 825-byte code sections and 22 code relocations.
The attribute update precedes one unlocked BYTE memory OR. The false edge skips both updates.
Independent inspection accepts only this local property at native `1001FD8C` and `1001FD92`.
Fourteen packet identities and all 813 current preservation records match.
The changed frame, private memory accesses, providers, and complete function behavior remain unproved. No recovery count changes.

A subsequent one-qualifier probe compiles but reintroduces a public flags BYTE read at object offset `+1B2`.
Both 818-byte code sections match. Native `1001FDA9` uses the earlier register capture instead of another public read.
This probe fails the captured-value requirement and remains private. The earlier local update-order result keeps its separate scope.

A subsequent compiler-barrier probe emits identical code and retains that unwanted public read.
Independent inspection matches all 855 preservation identities and every instruction/code-relocation row against the failed parent.
The report SHA-256 is `b6fe47b8435e74c4b3744cf02ccb9df134cc5455451af8cdf56546c192355b16`.
The initial wrapper failure remains separate and unchanged. No function or adoption credit follows.

The next volatile-parameter probe also retains the same unwanted read. Independent inspection matches 867 preservation identities and twelve output pins.
A subsequent one-line bit-mapping probe removes that read in both isolated objects and retains the local BYTE RMW order.
Both complete code sections contain 796 identical bytes and 22 code relocations. All 896 preservation identities and twelve output pins match.
Allocator-entry flags, Access32 store/read timing, private spills, and frame behavior still differ. The candidate remains private and uncounted.
The new report SHA-256 is `29dd261ff970c21edc01d780cb8d098c98816c939efe6dd3425d33163450f0a4`.

A subsequent private probe restores the targeted Access32 store/read categories and order in both 781-byte objects.
The base store precedes sharing, and successful allocation precedes the Access32-then-filename reads. Failure skips both late reads.
Native PUSH stages, full frames, file-flags spills, allocator-entry flags, and providers remain unqualified. No recovery count changes.
Independent inspection matches 924 preservation identities, twelve output pins, and all 290 instruction/relocation rows across configurations.
The report SHA-256 is `be7286ffa4b6b2e5a48d84d099223f9e1ac2713f745f2934e4dafd792dc2a317`.

### Private queue lifetime paths

Three private C++ candidates reproduce 62 selected native bytes across the CRT entry, exit registration, and holder-release callback.
Both isolated configurations match all twelve relocation fields. Seventeen compile inputs and ten qualification inputs remain unchanged.
The report SHA-256 is `c2dfa9debd61f0d5e400ced42e50852503ff5ca00c9eec1957d71f423d453df3`.
Shared-build qualification, complete function ownership, provider composition, and full startup/exit behavior remain open. The candidates remain private and uncounted.

### Renderer boundary census

The read-only Ghidra inspector completes 600 byte addresses, 150 DWORDs, seven incoming references, and 149 outgoing references.
Its native launcher exits zero, but the wrapper fails on five timestamp-only identity changes.
Independent inspection retains equal membership, sizes, and hashes across fourteen project files, 216 tool files, and twelve inputs.
The failed gate remains failed. Separate pointer items do not prove the complete renderer table extent.

The private slot `038` probe now compiles the actual eight-word method at `100147F4` and its callback.
Both configurations retain the required full-DWORD mode read, but neither complete method qualifies.
The callback matches its five native bytes only in Debug. Stack, register, call-state, ownership, and component gaps remain open.

### Native byte proof controls

The private menu byte module passes 44 invented controls: thirteen positive cases and 31 required rejections.
Independent inspection matches all 119 current input identities and reconstructs the three new files from their exact diff.
The controls retain arbitrary entry flags, explicit read compatibility, the State.edi alias counterexample, and independent undefined AF choices.
The report SHA-256 is `0b69888a4f5d5ab88b2a72393d14b6d42f7aea8f7e701141478fc4e68ab10e97`.

The subsequent actual static binding run retains eighteen conditional entry images, 28 paths, and four clone-byte paths.
Independent inspection matches all 806 inputs, six outputs, and 114 physical producer-row occurrences in the actual COFF sections.
Its report SHA-256 is `46d77ea65f177a308ed49dfb4e38564359ea69dc12d19c8e5e05d73bb9dbe140`.
Read compatibility, domain assumptions, complete flags, providers, and native equivalence remain unproved. No recovery count changes.

### Shared static queue initializer

The normal Debug and Release library builds now retain the complete 72-byte initializer at `00559DC0..00559E07`.
Every code byte and all fourteen relocations per configuration match the qualified private body and its native address mapping.
All nine previous bodies in the two rebuilt units remain unchanged. Each archive contains one initializer provider and 1,697 unchanged other payloads.
Both builds pass with zero warnings and errors. The final snapshot preserves all 3,524 selected build files.
The total becomes 3,889 bodies, including 616 networking bodies. No assembly, storage owner, import, source unit, or CMake entry enters this change.

The first archive check fails on LLVM's member-name delimiter. Its source and receipt remain unchanged.
A separate format correction passes, with report SHA-256 `abbe43bdb5e3b0c29418fe35be4556a5b4dae2f875bdf95919b8ba01405729ee`.
Provider composition, ownership, complete startup and shutdown, metadata semantics, faults, and component compatibility remain unproved.

### Archive mip-flag setter probe

The complete native setter at `10001240..10001249` reads one public byte, stores it, and returns with four-byte argument cleanup.
Both private compiler configurations succeed, but each adds a saved-EBP frame around the thirteen-byte candidate.
An aliased receiver store can overwrite saved EBP before its restore. The native ten-byte leaf preserves EBP in that case.
Both getters remain exact. Independent inspection checks 45 unique capture input/output lengths, timestamps, and hashes without a mismatch.
That draft remains private and uncounted. Review withheld its second capture stage and shared adoption.

A separate one-line source correction requests frame omission for the setter only.
Both private compile stages pass in Debug and Release, with ten source/header inputs per configuration.
Both final setters match the complete ten-byte native body. Both getters retain their exact four-byte bodies.

A fixed static audit also passes for both objects, complete executable padding, symbols, relocations, and exact typed Debug records.
All 88 observed identities remain unchanged. The original parser exclusions remain explicit rather than receive a general waiver.

At the private checkpoint, the PDB type graph, frame-program evaluation, archive providers, historical exports, and component compatibility remained pending.
The corrected setter remained private and uncounted at that checkpoint.

The later shared adoption passes both normal library builds and exact code and typed metadata checks.
Each archive contains one getter provider and one setter provider. All 1,698 other member payloads per configuration remain byte-identical.
The final snapshot preserves all 3,524 selected files. Independent inspection matches 7,048 source/copy records and 54 qualification inputs.

The total becomes 3,888 bodies, including 737 graphics bodies. Historical DLL export mapping and whole-component compatibility remain unproved.

### Conditional evidence checks

Twenty invented menu controls pass: six positive cases and fourteen required rejections.
They cover the XOR dependency marker, fixed instruction windows, and conditional four-byte cell links.
Five input identities remain unchanged. At that checkpoint, the actual binding runner remained unrun.
Those controls establish no native equivalence or recovered bodies.

All 677 retained menu inputs still match. Initial review found that a TEST writer used its preceding load's ledger index as an occurrence label.
The physical instruction bytes remained bound, but the occurrence label needed correction before the actual binding run.
The private receipt is `rts-seven-cell-link-runner-prep-v1/root-pure-controls-01.json` under `.local/menus/group-destruction`.
Its SHA-256 is `5767ab858701079491c3e563ad3d9c795305799c2a941c13a18cd2f0b6ed3cb4`.

The physics Access32 input freeze fails on one changed project file among 745 records.
The getter build changed the active project. The retained pre-build snapshot still contains the exact historical project bytes.
A reviewed historical-evidence design keeps the raw match result false and grants no current compiler-context qualification.
At that checkpoint, implementation and actual native binding remained pending. The failed receipts and original expectations remain unchanged.

The corrected menu occurrence controls now pass thirty cases: seven positive cases and 23 required rejections.
The later actual binding run covers 18 invocations, 28 paths, 24 writes, twenty TEST reads, and four XOR writes.
Independent inspection checks 703 current input/output identities and all twenty explicit TEST anchors. All earlier occurrence arrays remain unchanged.
The report SHA-256 is `4450f2817091d2d7943ff780c1446b9e6fedbc62e7eda37f99c01bd5a89bbfd1`.
This conditional result does not prove numeric values, actual process settings, provider behavior, or native equivalence.

The physics historical route now passes 49 invented controls and completes its actual partial binding.
Independent inspection checks 762 current input identities, with the one historical project mismatch retained.
It binds stores at `1001FCAD`, `1001FCA4`, and `1001FC9B`, plus the byte OR at `1001FD92`.
The report SHA-256 is `8b359278c82e2c880288266debb87252e3d627bd9bcc07b2bd13e298d98c4317`.
Current compiler context, full-DWORD arrival values, the old byte's zero value, and whole-function equivalence remain unproved. Recovery credit remains zero.

A separate finite arrival component passes 39 invented controls: two positive cases and 37 required rejections.
It derives three old-byte-zero facts and six guarded DWORD states only for invented instruction fixtures.
Actual-input binding remains pending. Outside-write exclusions remain explicit hypotheses, and these controls add no recovered function.

The later actual binding derives three conditional old-byte-zero facts at `1001FD92` and six guarded DWORD states before `1001FD96`.
Independent inspection matches 783 current input identities and the complete prior Access32 result, native rows, context, and graph.
The result retains all 101 frame-register observations and 26 memory writes. The one historical project mismatch remains explicit.
The report SHA-256 is `884c05474ecd33f42c8dd9fc4e247897413ee3d7a6ff9e9124f4f0b2d37b36d0`.
Outside-write exclusions remain hypotheses. Current compiler context, provider behavior, source equivalence, and whole-function equivalence remain unproved. Recovery credit remains zero.

### Archive mip-flag getter

The complete native `Archive::isMustLoadMips` body at `10001230..10001233` reads one raw byte and returns.
The first private draft passes both compiler stages. Exact COFF checks match its four-byte Release leaf. Separate PE checks bind the original export at ordinal 33.
Debug clears upper EAX bits before an unresolved runtime-check call. Its helper, stack cleanup, and comparison also change flags.
Independent inspection checks all 172 input/output identities. The first draft remains private and uncounted, with DLL export mapping and full compatibility unproven.

A later direct-read source preserves the complete four-byte body in both normal library builds, without a helper, frame, or runtime-check call.
Static checks bind both unique archive providers and the typed Debug register-range record. All 1,687 earlier payloads per archive remain exact.
Eleven MASM objects per archive change only their COFF timestamps. The final snapshot preserves all 3,524 selected build files.
The total becomes 3,887, including 736 graphics bodies, but complete renderer replacement and historical DLL export mapping remain unproven.

### Queue initializer probe

A complete static capture binds `00559DC0..00559E07`, its six queue-field stores, and two nine-byte holder-clear providers.
The 72-byte body makes three calls and one tail jump. The decompiler hides the final tail jump.
Both private C++ probes compile, but neither passes complete static qualification.
Release omits the native flag-setting XOR. Debug also adds a frame, stack comparison, and RTC call.
An exact static check includes both shared providers and establishes a concrete carry-flag mismatch for Release.
The draft remains private and uncounted. Flags, provider composition, queue ownership, startup, and drop-in compatibility remain unproven.

A separate size-optimized C++ draft now matches the complete 72-byte initializer at `00559DC0..00559E07` in both private configurations.
Static checks map all fourteen relocations per object and reject two changed-XOR objects. Fourteen current input identities remain unchanged.
This corrects the earlier draft's carry-flag mismatch and added frame without assembly or a shared source change.
The report SHA-256 is `69e7289e8711f2fb831937959d839b86318b63a733b78267dd2b3113e27248f1`.
Metadata, shared builds, provider composition, storage ownership, and startup lifecycle remain unqualified. The draft remains private and uncounted.

### Formatted queue getter

The six-byte getter at `0055C810..0055C815` now has readable source in the existing client-text unit.
Both normal library builds pass without warnings or errors. Static checks bind both complete bodies, address relocations, and unique archive providers.
All eight previous bodies per configuration in the two rebuilt units remain unchanged. No storage owner or build target was added.
The final snapshot preserves 3,522 complete files. The total becomes 3,886, with queue ownership, lifecycle, and full compatibility still unproven.

### Scene free-cell initializer

The eleven-byte leaf at `005AE3C0..005AE3CA` now uses one readable volatile address assignment.
The original table pointer, direct jump, complete store/RET path, and padding establish its boundary despite the absent typed Ghidra owner.
Both normal library builds pass with zero warnings or errors. Static checks bind both complete bodies, two address relocations, and unique physical archive providers.
All sixteen previous compiled bodies per configuration in the three rebuilt units remain unchanged.
The archive inventories retain every previous non-section definition and add only this initializer.
The final snapshot preserves 3,522 complete files. The total becomes 3,885 without a new storage owner, import, target, or assembly.
Private-frame aliases, faults, asynchronous effects, ownership, startup composition, and pool lifecycle remain unproven. No behavioral test or original code runs.
A later static check maps the two scene entries into the CRT initializer range and checks three complete dispatch listings, totaling 83 bytes.
The native walker rereads its end argument on every iteration. Earlier callbacks, mutable argument storage, and full startup composition remain unproven.
The shared walker now reloads that argument after each callback. Both normal library builds pass, and both compiled bodies retain the reload.
This fixes the earlier optimized bound capture. It does not prove complete native equivalence or increase the recovery count.

### Background-wake setter

The twenty-byte setter at `0055A620..0055A633` now uses one readable volatile 64-bit assignment.
Both normal library builds pass. Exact static checks bind both argument captures before the ordered DWORD stores, without helpers or EDX changes.
Both complete compiled bodies retain the native EAX/ECX words and flags, with balanced EBP frames and unique physical archive providers.
The wake getter and background-index setter also pass their static backstops. Independent inspection checks all thirteen unchanged inputs and six physical bodies.
The earlier shift-based draft remains rejected. The total becomes 3,884, without a new storage owner or public interface.
Arbitrary aliases, faults, concurrency, atomic stores, portable object guarantees, complete ownership, and full background behavior remain unproven.

### Background-wake getter

The twelve-byte getter at `0055A640..0055A64B` now has readable source and exact Debug/Release static checks.
Both normal library builds pass. The ordered low/high DWORD reads preserve the native EAX/EDX result without helper calls.
The earlier shift-based setter draft failed static review and remains rejected and uncounted. Its rejected source and Debug object remain private.
The total becomes 3,883. Atomic snapshots, arbitrary aliases, faults, concurrency, complete ownership, and full background behavior remain unproven.
A fresh static capture covers the complete 119-byte background clock reset and identifies reusable canonical model and rate providers.
Its two exits have different physical stack and register contracts. The predicate, tail provider, source, and compiled equivalence remain open.
Five related provider windows now have complete static byte captures: 327 bytes and 104 instruction rows.
The predicate retains a partial-register exit, and cleanup reaches a mutable callback scan. The provider graph remains open and uncounted.
Four deeper providers now have complete static captures: 425 bytes and 132 instruction rows.
The listings expose a cursor store that the decompiler mislabels. Direct providers, virtual calls, and callback publications remain open.
Four buffer providers add 807 captured bytes and 264 rows, with exact static checks for 64 control transfers and returns.
The graph contains allocator recursion and a reused callback argument packet. Full provider behavior and compiled equivalence remain unproven.
Three registry writers and the dispatcher lookup add 218 captured bytes and 50 rows. They identify the actual cleanup callback columns.
Their late argument reads and store order remain part of the unresolved native/source contract.
A separate static operand check passes for all four registry bodies: 218 bytes and 50 rows.
It binds every explicit operand and retains the interleaved argument reads and stores. Compiled equivalence and source adoption remain open.
Registry startup, a publication forwarder, and two more callback scans add 910 captured bytes and 265 rows.
All 57 control fields and nine input fingerprints pass independent static checks.
The startup loop installs defaults at indices zero through 254 after a direction-flag-dependent table clear.
Eight descriptor calls reuse an existing recovered provider. Callback bodies, packet aliases, ownership, and compiled equivalence remain open.
A complete 24-byte registry query now has an eight-row static capture and independent physical-byte checks.
Its raw result retains index-derived upper EAX bits, while ECX returns zero or one and EDX retains the captured target.
The published default target contains a plain RET byte, but its function ownership remains unproven. Neither observation adds recovery credit.

### Background-index setter

The ten-byte body at `0055AB30..0055AB39` now has readable source that preserves its DWORD store and raw EAX return.
Both normal library builds pass. Static checks bind native bytes, both compiled bodies, the canonical relocation, and unique archive providers.
Debug reloads the public argument. The proof requires a stable normal call stack disjoint from image state.
The total becomes 3,882. Arbitrary aliases, faults, concurrency, complete state ownership, and full background behavior remain unproven.

### Pending point-partition proof

Five existing RTS allocator bodies now have complete static instruction comparisons: 766 bytes and 259 instructions.
The comparisons bind complete operands, control targets, the operation table, and selected import identities.
The private evidence remains in `.local/graphics/allocator-frontier-v1` and `.local/graphics/allocator-leaf-frontier-v1`.
This evidence does not establish compiled equivalence or complete allocator behavior.
The point-partition decoder now accepts all 8,088 selected native and compiled rows, with four complete indexed object ledgers.
It retains 769 separate padding rows and leaves external provider addresses unresolved. Instruction effects and source equivalence remain unproven.
The three proposed point-partition bodies remain private and uncounted. The project total remains 3,883.
Root review found that a pending step adapter accepts three stale-owner control transfers in invented cases.
The frozen adapter remains unapproved. A separate correction must reject those transfers before state changes.
The separate ownership correction passes source review and seven new no-mutation rejection controls, including same-owner ticket replay.
Actual ledger integration, graph composition, provider behavior, and native/source equivalence remain unproven.
The proposed full graph driver passes source review and invented controls for continuations, frame transfers, PHASE capture, and observation order/width/masks.
Graph runs, provider closure, and semantic credit remain absent.
The first full binding attempt stops before replay because a held routing digest contains 66 hexadecimal characters instead of 64.
All 26 observed inputs remain unchanged. The failed attempt stays intact.
A separate correction now passes the complete 8,088-record static binding check, with all 337 input fingerprints unchanged.
Independent comparison matches every bound record to its accepted decoded ledger, including 622 compiled relocation bindings.
All 135 unresolved relocation bindings retain null addresses. This check adds no recovered bodies or behavior-equivalence credit.
A reviewed static map now retains exact call, return, frame-transfer, and PHASE candidates across all 8,088 records.
The remaining native call boundaries comprise 30 calls to four canonical providers and six live indirect calls.
Those mappings grant no execution authority. Allocator dependencies, compiled provider behavior, and register/frame equivalence remain open.
Five further allocator providers now pass complete static instruction comparisons: 709 bytes, 277 rows, and seven exact call sites.
Independent inspection checks 47 unchanged inputs, 26 raw branch targets, ten returns, and seven listed incoming calls.
The complete size-class and block-split support bodies now pass native instruction comparisons: 394 bytes and 148 rows.
Independent inspection checks 22 unchanged inputs, two calls, 22 branch targets, two returns, and twelve listed incoming calls.
Their physical stack words, late reads, and residual registers remain required contracts for compiled review.
Current compiled behavior and complete allocator closure remain unproven. The recovered-body count does not change.
A proposed twenty-two-object capture now retains the complete allocator scope and strict compiler-provenance gates.
Inspection finds no allocator compiler invocations in the retained graphics build logs. A separate bounded normal-build proposal remains required.
Read-only MSBuild preprocessing now captures both normal project configurations, with exact native exits and unchanged project inputs.
The expanded files retain resolved import boundaries. Complete import coverage and the proposed allocator rebuild remain unqualified.
A read-only Evaluation API attempt fails before project evaluation because its PowerShell host cannot resolve the requested Immutable assembly version.
The failure remains intact. Installed assembly metadata and MSBuild binding policy identify the mismatch. No allocator rebuild follows.
A separate exact-binding attempt terminates with a stack overflow before its final receipt or import inventory.
The native exit, stderr, and twenty unchanged input identities remain private. The failure location and delegate cleanup remain unknown.
A separately compiled inventory callback resolves the exact Immutable dependency and records normal cleanup, without another fatal termination.
The inventory still fails on an unrecognized dependency before project evaluation. All 25 outer inputs and 81 journal identities remain unchanged.
This private tool result adds no recovered game source, import-coverage claim, or allocator rebuild credit.
A separate offline check now extracts 82 candidate input paths from each retained native preprocessing capture.
Independent inspection matches all 1,680 physical comment ranges per configuration and all 54 input observations.
Original-source marker exclusion, fresh file identities, and evaluation context still require proof. The replay reads no active input file and runs no build.
A later selected-source audit now excludes authored boundary markers in all 82 original inputs, with exact before/after identities and byte snapshots.
Both fresh native preprocessing commands return zero and retain the same candidate paths. Independent inspection checks all 528 read observations.
The 1,396 original comments contain no boundary markers. Response files, conditional inputs, and normal-build context equivalence remain open.
Read-only inspection also binds the library's three child projects without a build. Their commands include CMake stamp checks and import-library generation.
These possible commands extend the normal build context beyond the single-project preprocessing inventory and its five-tool rebuild proposal.
A proposed fixed-input audit fails review after an optional-file error: a failed snapshot can incorrectly become an accepted absence.
The reproduction uses invented objects only. The rejected packet remains unchanged.
The corrected derivative passes focused controls and a fixed-path audit of 134 unchanged inputs, including three optional absences.
Independent inspection checks all snapshot pairs. No native command runs, and complete build context and safe output preservation remain unproven.
A later bounded preservation tool passes invented filesystem controls after complete source review.
Its fixed inventory and before-copy snapshot both pass. Independent inspection matches 3,522 complete source/copy pairs, totaling 173,055,115 bytes.
No shared output changes. Generation, restore, build context, final preservation, and complete external-write coverage remain open.
A retained-data join later matches 85 source snapshots, 25 rule/tracking copies, four projects, and eight literal generation-command records.
Independent inspection checks every retained byte copy and command/read/write join. Effective metadata, task selection, native dispatch, and restore exclusion remain unproven.
Two later fixed CLI replays expose retained diagnostic events without a new build. Both native exits are zero, and all twelve inputs remain exact.
Complete decoding, current metadata, generation safety, restore exclusion, and host isolation remain unproven.
The retained headers name an amd64 MSBuild driver and automatic response-file use. The earlier fixed-driver audit does not bind their byte identities.
A separate bounded observation now retains those three current input identities. Historical loaded bytes and complete build context remain unproven.

### Renderer end-address candidate

A private readable candidate covers the complete seventeen-byte native leaf at `100103D0..100103E0`.
Its first capture fails after a successful Debug compile because dependency paths change letter case. The failed record remains intact.
A reviewed derivative preserves physical file identities and passes private Debug and Release captures with 111 actual inputs per configuration.
Independent inspection matches all 124 final input observations and output payloads. Both configurations retain the output-pointer result and stack cleanup.
Release changes the native ECX/EDX results. Debug also adds helpers, flag changes, and a runtime check.
The candidate remains unadopted and uncounted. Caller composition, aliases, faults, and full equivalence remain open.
A bounded caller check shows that ECX and EDX reach one caller's return boundary without an overwrite.
A separate arithmetic-packet candidate restores EDX but changes flags. A representation-copy candidate preserves Release EAX, EDX, and flags, but not ECX.
Both private captures pass in Debug and Release. Their Debug helpers, frames, flags, and provider effects remain unqualified.
A retained publication connects `PointLightDescriptor` to wrapper entry `10010150`, whose direct call is absent from the function and call catalogs.
Its mutable registry route retains another register boundary. This evidence supplies no typed wrapper extent, complete caller census, or register waiver.
A conditional constructor trace narrows that route's zero result to object word `FFFFFFFC`, after the wrapper adds four modulo 2^32.
No allocator bound or mapping contract excludes that value. The dispatcher path and register obligations remain open.

### Formatted queue getter evidence

A private readable getter now covers the complete six-byte body at `0055C810..0055C815`, with direct original-PE byte checks.
Both isolated compiler probes pass. Release retains the address-load/return sequence, while Debug adds a balanced frame and RTC lifecycle metadata.
Later normal builds and archive checks support the new shared getter. Storage ownership, private-stack aliases, faults, and complete lifecycle remain open.

### Event provider frontier

Four complete recording and scene dependency bodies now have static captures: 225 bytes and 69 instruction rows.
Independent inspection checks every physical byte, four terminal tool results, and eight unchanged input fingerprints.
The scene hook retains a virtual tail jump. The recycle helper reads one argument, not the pending size-like word.
Provider effects, compiled equivalence, source adoption, and complete activation/deactivation remain open. No body receives recovery credit.
Four related free-list and cleanup captures add 204 checked bytes and 79 rows, including one repeated sixteen-byte body.
Two private readable candidates compile in Debug and Release. Static inspection rejects the first recycle draft's repeated argument read.
The second draft fixes that read schedule. Residual registers, flags, caller coverage, and compiled equivalence still prevent adoption.
A fresh read-only Ghidra export adds a checked pop-caller body. Independent inspection matches 406 bytes and 141 rows across four bodies.
Its reference list still omits a separately captured recycle call. The fresh export does not establish complete caller coverage.
A raw executable-section scan finds three relative-call candidates for the two free-list entries, including that omitted call at `005AE453`.
This scan proves no instruction boundary or indirect-call coverage. Complete caller coverage remains open.
A separate read-only export locates the free-cell initializer jump and eleven-byte store/return sequence at `005AE3C0`.
Independent PE inspection checks its code bytes, table reference, and two loader-zero state locations.
A private readable candidate compiles in Debug and Release. Its complete executable spans and two address relocations match the bounded store sequence.
Typed function ownership, startup composition, private-frame aliases, metadata, and full lifecycle remain open. No function receives recovery credit.
A further read-only capture checks the complete 69-byte pool provider and its 64-node initialization layout.
Its startup thunk also registers the real RET callback. That registration cannot disappear merely because the callback does no work.
The private Release pool draft matches the complete native instruction stream after eight address substitutions and one alignment NOP.
Debug changes native-preserved EDX. A separate pragma variant retains that mismatch. Both drafts remain unadopted and uncounted.
A later static trace follows those register differences through registration to the real CRT lock and heap providers.
Registration does not replace ECX or EDX before those calls. Their complete incoming-register effects remain unproven.

### Pending stream-open source

A native-only stack-footprint checker passes twelve focused component controls after complete source review.
Its retained-evidence adapter remains pending. Provider effects, live-value integration, compiled frames, and whole-open equivalence remain unproven.
The adapter's input freeze later passes with 614 checked records, including all 530 original expectations.
Root then supplies the wrong physical manifest hash after line-ending normalization. The binding attempt stops before full manifest load or native-row checks.
The failed attempt remains intact. It adds no qualification or recovery credit.
A separate review checks the installed manifest and all unchanged inputs before a fresh binding attempt.
That attempt passes for all 241 selected native rows and four caller stack footprints, with the full 2,085-row context intact.
Independent inspection matches 615 current inputs, four complete predecessor sets, and 106 explicit stack-write separation facts.
Provider returns remain conditional. Producer values, compiled frames, aliases, faults, and whole-open equivalence remain unproven.
A separate preservation bridge passes 43 invented component controls, including 36 required rejections, after complete source review.
Its actual entry point remains disabled. No constructed fact or status label receives producer authority, and no native value receives new qualification.
A separate finite producer component passes 99 invented controls, including 98 required rejections, after complete source review.
It retains both constant-fact witnesses and individual write exclusions. Actual native binding and producer registration remain unavailable.
A later corrected adapter binds both constant Security fields to retained native bytes with all 241 rows and the full 2,085-row context intact.
Independent inspection matches all 634 current inputs. Producer registration stays disabled, and the two remaining field producers remain unproved.
A later Inherit32 component passes 38 invented controls, including 37 required rejections.
Its reviewed adapter binds the two guarded native stores at `1001FC58` and `1001FC65` to separate epochs.
Independent inspection matches all 649 current inputs and preserves the complete earlier Security result.
The full native rows and context remain intact. Flags8, provider effects, and compiled-frame equivalence remain unproven.
Producer registration and the bridge stay disabled. This result adds no recovered function or whole-open equivalence claim.
A later Flags8 component passes 41 invented controls, including forty required rejections.
Its reviewed adapter binds eight guarded native BYTE-value facts, with all 241 rows and the full context intact.
Independent inspection matches all 664 current inputs and the complete earlier Inherit result. Conditional reads and overlapping RMW effects retain separate epochs.
The later Access32 memory-effect mismatch remains unchanged. Producer authority, the bridge, and whole-open equivalence remain unavailable.
A separate BYTE-view candidate now compiles privately in Debug and Release, with all 682 current inputs unchanged.
Its guarded BYTE accesses remove the old unconditional DWORD modify/restore sequence, but still use separate load and store instructions.
Release also rereads a public flag byte. The candidate remains unadopted, and whole-open equivalence remains unproven.
A later private-capture qualifier removes Release's extra public read. Both configurations compile, with all 710 current inputs unchanged.
It adds private memory reads and retains the split BYTE update and instruction-order differences. Whole-open equivalence remains unproven.
A separate Access32 component passes 39 invented controls, including 38 required rejections.
All 710 current inputs and eighteen inspection records remain unchanged. The component retains three immediate DWORD stores and a symbolic old-BYTE update.
Actual input binding, full-DWORD arrival values, producer authority, and whole-open equivalence remain unproven. No function count changes.

Three private RTS stream-open drafts cover 617 native bytes and 218 instructions.
Their complete native instruction comparisons pass. Both Debug and Release compile the two source units and the ABI assertions.
The drafts reuse canonical locks, stream records, tables, and allocation providers. The lower descriptor-open function remains unresolved.
Static inspection now binds all six compiled objects and four complete code decodes to their physical bytes.
The inspection separates compiler switch tables and padding from function instructions and checks executable relocation fields.
The six-object control-flow and selected metadata checks also pass. All calls retain unresolved effects.
The private report remains in `.local/physics/rts-stream-open-preparation-20261016/coff-proposal-v1/root-llvm-02`.
Compiled-code equivalence and provider behavior remain unproven. These drafts add no recovery credit or storage owner.

The missing low-I/O mode setter at `10023D61` now has a separate private readable draft for its 97-byte native span.
Both normal configurations compile it. Complete static object decodes retain the canonical inline descriptor helper and genuine external references.
The draft remains unadopted and uncounted; native/source equivalence remains unproven.

A later read-only query produced exports for five existing lower descriptor functions.
Independent inspection matches all 525 instruction rows and 1524 bytes to the original RTS image.
The export wrapper remains failed, with an uncaptured native exit and timestamp changes.
These outputs add no implementation, owner, or recovery credit.
Separate benign batch controls demonstrate a scope-sensitive exit-capture failure. They do not reconstruct the original native exit.
A separate static qualifier now binds all five retained bodies, including 47 call targets and 96 raw branch targets.
It preserves the unknown native exit and failed lifecycle. Operand effects, provider behavior, and source equivalence remain unproven.
Review of new private lower drafts found two late DWORD flag reads where native instructions read one byte.
The separate correction now passes exact source-text checks for both native byte reads. All other source bytes remain unchanged.
All five lower draft bodies now compile in normal Debug and Release configurations through eight private compiler calls.
The drafts remain unadopted and uncounted. Compiled access widths, the resize stack-probe/frame ABI, and full function equivalence remain unproven.
The first object-inspection attempt fails because LLVM omits a 20-byte zero interval. The strict coverage check rejects the incomplete listing.
The failed receipt remains unchanged. A separate capture correction must request explicit zero-byte rows before the full inspection can proceed.
Read-only metadata preflight also finds the existing inline descriptor helper in both mode objects, beyond the five selected native bodies.
The unrun capture proposal must bind that exact helper without adding recovery credit or accepting arbitrary extra definitions.
The next capture fixes omitted zeroes but exposes a one-byte overlap when LLVM restarts at a local label. The strict partition check fails.
All raw bytes remain present. A separate physical-row correction must preserve the overlap without assigning instruction credit.
The corrected eight-object physical inspection now passes for 5,402 executable-section bytes and 1,657 unclassified rows, with the overlap retained.
At that checkpoint, typed spans and code/data separation remain unproven. The earlier failed attempts remain unchanged.
Four raw byte-load/mask pairs now match the actual open objects: two Debug MOVZX/AND pairs and two Release MOV AL/TEST AL pairs.
Their source-site and frame associations remain unproven. Full operand decoding remains pending.
The first twelve-function structural run stops at a metadata label-name assertion in the Debug open object.
Physical metadata names `finished` while its indexed COFF target names `$finished$65`; another retained object uses `$finished$19`.
All 275 selected input fingerprints remain unchanged. The failure stays intact; exact label relationships require a separate correction.
A separate label correction remains unrun because root source review found invalid JSON suffixes in its receipt emitter.
An isolated source-bound check reproduces that defect. All 288 frozen inputs remain unchanged; a minimal emitter correction is required.
Full operand decoding, provider effects, and native/source equivalence remain unproven.

The corrected twelve-function structural audit now passes across all eight objects, with 329 exact unchanged input fingerprints.
It binds 5,202 code bytes, 1,560 rows, all 324 relocation fields, required metadata, and two five-target switches.
Earlier failures remain intact, including the unsupported MOV-immediate field. The receipt correction remains separate from instruction proof.
Full operands, provider effects, source-site/frame correspondence, and native/source equivalence remain open. No recovered-body count changes.
The first full raw-operand check covers a proposed 2,085 rows: 1,560 compiled rows and 525 native rows.
It stops at a native relocation gate for `CMP EBP,0x10059360` at `1001F94E`.
The decoder identifies its four-byte immediate, but the gate does not accept that field role.
All 397 input fingerprints remain unchanged. The failed run stays intact, without a successful result or additional recovery credit.
A separate narrow correction now passes all 2,085 raw-operand comparisons, including the native CMP immediate field.
Independent inspection checks all 412 unchanged inputs, complete physical bytes and field boundaries, raw control targets, and 166 executable relocation bindings.
Both the earlier operand failure and the original failed export remain intact. Source/frame relationships and behavior equivalence remain unproven.
Separate static inspection locates the actual installed compiler runtime-check providers and retains their complete object member.
The indexed ESP-check body matches all 37 bytes. Its short return path requires entry ZF, while stack-variable checks can change volatile registers.
Actual linker selection, caller conditions, and full helper effects remain unproven. This toolchain evidence adds no recovered game bodies.
A static association check now binds all four open-flags reads in each native, Debug, and Release body.
It retains all 2,085 instruction identities, six late mask chains, nine guard records, and 433 unchanged inputs.
The pass covers source sites and structural stack/branch facts only. Cross-call epochs, frame aliases, predicate values, and behavior equivalence remain unproven.
A further static check retains all 17 scopes and 2,085 instruction identities while binding public slots and scratch-byte routes.
It checks 37 direct public accesses, seven Debug indirect BYTE accesses, six argument packets, and three caller-cleanup sites.
Independent inspection checks 466 unchanged inputs. Two historical command logs bind to exact retained copies. The other 431 inherited expectations stay unchanged.
The failed first freeze remains intact. Copy timestamps remain distinct from original timestamps. No new compilation or behavior-equivalence credit follows.
A later conditional stack-check proof stops because six retained compiler jump rows are unreachable from their body entries.
The failed run preserves all 493 input fingerprints. A separate correction must retain those rows and prove the reachable-path distinction.
All eighteen Debug stack-check sites remain in scope. Actual callee effects, valid return memory, and full function equivalence remain unproven.
A separate reachability correction now passes the conditional stack-check proof at all eighteen Debug sites.
Independent inspection checks all 510 unchanged inputs, the actual 37-byte compiler helper, and all five entry-reachable graphs.
The five bodies retain 906 physical rows, including six unreachable jumps. All eighteen helper calls remain reachable.
The proof requires normal callee cleanup, preserved frame memory, and valid return words. It retains the helper's unresolved failure edge.
Final linker selection, unconditional provider behavior, and complete native/source equivalence remain unproven. The recovered-body count does not change.
A complete conditional mode theorem now binds `10023D61..10023DC1`, both compiled mode bodies, and both descriptor-helper intervals: 137 instruction rows.
Independent inspection checks all 530 unchanged inputs, eleven complete mode paths, and full DWORD results for every possible flag BYTE.
Descriptor-address reasoning uses an all-DWORD algebraic identity. Defined C++ indexing still requires the canonical page index in zero through 63.
The theorem retains real errno effects, late mode reads, Debug spill aliases, and the existing conditional stack-check requirements.
It does not prove unconditional native/source equivalence or close the other four lower bodies. All drafts remain private and uncounted.
A pending open-region certificate retains 941 rows and 3,100 bytes across the native, Debug, and Release bodies.
Complete source review finds that its joins compare destination labels without checking the next region's required saved-value and argument facts.
Its input freezer and actual qualifier remain unrun. The corrected design must bind those facts without a general machine-state engine.

### Pending menu destruction targets

A separate static check qualifies retained ownership-query output for `004F24F0`, `004F2780`, and `004F2E70`.
Each target has an existing instruction but no assigned function at or around it.
The three table words and entry bytes match the original image.
A later bounded query records 57 instruction rows and 154 bytes per target, with two returns and no recorded stop.
All 171 queried rows match the original image. Providers, function extents, and source equivalence remain unproven.
Both earlier query wrappers remain failed because recorded file timestamps changed, despite unchanged content.
The separate check does not erase those failures or establish an unchanged-filesystem lifecycle.
The private report remains in `.local/menus/group-destruction/wave-ownership-qualifier-v1/runs/root-01`.
The seven destruction drafts remain private and uncounted.
Seven related RTS provider windows now match the original DLL: 348 bytes and 119 instruction rows.
Three windows lack catalog-owned function extents. Operand effects, current compiled behavior, and full provider equivalence remain unproven.
The seven native windows now pass complete static operand, control, cleanup, and relocation-field checks, including five actual table words.
This does not prove function ownership, instruction execution effects, or native/source equivalence.
The six current Debug/Release objects now have complete retained copies and 14 successful static LLVM captures under an unchanged 141-input source epoch.
At that checkpoint, typed metadata and public spans remain unproven. Native/current register and frame contracts remain open.
The first retained-copy audit stops at unreviewed CodeView record `0x1124` in the first Debug object.
All 246 recorded input fingerprints remain unchanged. The failed report and first whole-object inventory remain intact, with zero qualified objects.
The record requires a separate schema review. Listing-derived helper edges also require raw branch-field checks before exact control-flow credit.
A separate correction binds those metadata records and raw relative controls, then stops at an inherited checksum-size assertion.
All six retained checksum payloads contain eight bytes per physical section, not the asserted 28-byte stride.
All 267 recorded inputs remain unchanged. Both failed audits stay intact, with zero qualified objects or new recovery credit.

The corrected seven-entry structural audit now passes for all six objects and fourteen selected compiled entries.
Independent inspection checks 336 unchanged inputs, 2,069 whole-object rows, 94 spans, 258 control edges, and 183 executable relocation fields.
It preserves 135 separate padding rows and all earlier failures, including the missing SETG spelling. Operand semantics receive no text-inventory credit.
Callback triples, public-word capture order, physical frames, and native/source equivalence still require corrections and complete proof.
Pre-run review of a private correction compiler wrapper finds incomplete failure observations.
An actual-helper control shows that an unreadable first input prevents the later input observation. No compiler runs.
A per-path postflight correction remains required before the private compilation can start. No recovery credit follows from this preparation.
The separate correction now passes all 17 lifecycle controls, and the complete private menu draft compiles in normal Debug and Release.
All sixteen compiler calls return zero. Independent inspection checks eight final objects, exact recursive inputs and tools, and 265 current file identities.
No linking or execution occurs. Emitted transport, frame aliases, provider effects, and native/source equivalence remain unproven.
Complete static capture now retains all eight private objects through 26 successful reader commands and 281 unchanged inputs.
Four small native control streams match both compiled configurations exactly: eight entries and 126 bytes, without overlapping relocations.
Metadata, the larger transport, complete behavior, and production adoption remain unproven. No recovered-body count changes.
Four canonical control bodies now match the original streams in both normal library builds: 126 bytes across eight entries.
The source retains native register effects, public-word capture order, and REP copy behavior. Each symbol has one physical archive provider.
Whole-object metadata inspection stops at record `0x1111`. The broader streaming guard stops at the existing `seek_stream_file_slow` provider.
Both failures remain intact. Complete integration and the larger seven-body graph remain unproven. The recovered-body count stays unchanged.
The composed streaming regression also stops before its menu stage because its inherited seek check selects a stale private codec object.
The separate existing Debug shared write/codec structural check passes. A versioned shared-selection correction remains required before another composed attempt.

The separate shared-selection correction now passes both normal configurations through the complete streaming and Main audio proof chain.
Each configuration checks 38 native bodies, 2,498 bytes, 907 instructions, and eight seek comparisons against the selected shared objects.
Independent inspection checks both terminal receipts, all 33 source bindings per configuration, and the unchanged canonical build snapshot.
The earlier stale-private-object failure remains intact. These results add no recovered bodies or general behavior-equivalence credit.

The separate eight-object private audit first rejects a pool stub because its exact bytes are RET 0, not plain RET.
A narrow correction binds those exact bytes and passes all eight objects, with 533 unchanged input fingerprints.
Independent inspection covers 8,820 code-section bytes, 3,235 rows, 154 spans, 304 edges, and 239 executable relocation fields.
It retains 273 padding rows and checks seventeen register-relative metadata records and 38 transport bodies.
This private structural result does not close canonical whole-object metadata, helper continuations, frame aliases, or the remaining seven-body behavior proof.
A separate helper-effect checker now passes seven invented positive controls and 23 rejection controls after complete source review.
Its actual object check remains unrun. These controls add no helper-continuation, packed-flag, or native/source equivalence credit.
The first actual object check stops at `XOR EDX,EDX` in the compiled flag helper, with all 553 inputs unchanged.
It qualifies no unit. A separate full-register overwrite correction passes eight invented positives and 29 rejection controls, without an actual object run.
The corrected actual object check now stops at `Partial private pointer destruction`, before any unit qualifies.
All 567 selected inputs and 1,165 postflight comparisons remain unchanged. Independent inspection checks every current input fingerprint.
The versioned manifest retains all 533 structural occurrences and all 553 failed-run expectations exactly.
Both failed attempts remain intact. The partial-register effect requires further analysis before another correction.
Retained physical bytes locate the failure at Debug `initialize_source`, section 3 offset `0xAC9`: `MOV CL,[EBP-35h]`.
Only the new byte is consumed before a full ECX reload. A correction must retain the damaged pointer's provenance until that reload.
A separate damaged-pointer correction passes eleven invented positive controls and 45 rejection controls after complete source review.
It retains aliases and spills, permits only the written low byte, and rejects damaged full values across addresses, copies, calls, and returns.
Its actual object check remains unrun. Both earlier failures and all native-equivalence limits remain unchanged.
The next actual object check stops when a damaged register reaches a call boundary, before any unit qualifies.
All 581 inputs and 1,195 postflight comparisons remain unchanged. Independent inspection checks every current fingerprint.
The new manifest retains all 533 structural, 553 failed-v1, and 567 failed-v2 input occurrences exactly. All three failed attempts remain intact.
Physical inspection locates that call at Debug `initialize_source`, section 3 offset `0xBFD`.
Its complete eleven-byte word accessor neither reads nor writes ECX. Any correction must preserve the damaged tag through that exact callee, not weaken general boundaries.
The exact-callee correction passes 79 focused controls, including 67 required rejections, after complete source review.
It analyzes the six actual accessor instructions and retains the tag, argument words, return ownership, and caller reload requirement.
These invented controls do not qualify the retained objects or prove native equivalence. The actual object check remains pending.
The later actual object check passes all nine helpers in each configuration, across four retained Debug/Release objects.
All 595 inputs and 1,225 postflight comparisons remain unchanged. Independent inspection matches every current physical fingerprint.
The manifest preserves all four historical input arrays exactly. RTC composition, fresh PHASE capture, packed flags, and native equivalence remain unproven.
A separate finite RTC certificate passes 114 focused controls, including 99 required rejections, after source review.
Actual object composition remains pending. Candidate selection, cold failure effects, frame aliases, faults, and native equivalence remain open.
The later actual object check passes all nine helpers in both configurations with the real retained RTC candidate.
It checks twelve Debug sites and 24 path witnesses. Release has no RTC site.
Independent inspection matches all 615 current inputs and the actual provider bytes. All 1,284 postflight comparisons pass.
The five historical arrays remain exact. Candidate selection, cold effects, fresh PHASE capture, packed flags, and native equivalence remain open.
A separate finite prefix/restore certificate passes 35 invented controls, including 33 required rejections, after complete source review.
Its actual eighteen-instance adapter remains unrun. Helper-frame bounds, EBP preservation, packed flags, complete fresh capture, and native equivalence remain unproven.
The later actual check passes all eighteen instances across four retained objects, including 144 input-capture stores.
All 636 current inputs and 1,346 postflight comparisons remain unchanged. Every historical occurrence array and all four RTC outputs remain exact.
This result closes literal prefix/restore relations and conditional helper joins only. Frame bounds, EBP, packed flags, complete fresh capture, and native equivalence remain unproven.
A separate frame/EBP certificate passes twelve invented controls, including eight required rejections, after complete source review.
The complete positive event records remain retained. Actual numeric frame bounds and saved-slot chains remain unqualified.
A later actual check passes all eighteen instances and 28 helper paths. Independent inspection matches 428 stack writes and 83 explicit frame chains.
All 657 current inputs and 1,401 postflight comparisons remain exact. These bounds and chains retain explicit alias, DF, and RTC conditions, not unconditional equivalence.
A separate seven-field input lemma passes eighteen invented controls, including fifteen required rejections, after complete source review.
Actual input binding, flag-value rules, provider transport, and whole-body equivalence remain unproven.
A later actual check binds 126 conditional fresh input fields across all eighteen phases and 28 helper paths.
Independent inspection maps every physical prefix, CALL relocation, and indexed helper target. All 677 current inputs and 1,453 postflight comparisons remain exact.
Flag values, full eight-field capture, provider transport, and whole-body equivalence remain unproven.
A separate conditional flag component passes 24 invented controls, including twelve required rejections, with all 31 pinned inputs unchanged.
It preserves per-path AF definedness. Actual flag binding, process settings, full eight-field capture, and native equivalence remain unproven.
A separate finite provenance component passes 28 invented controls, including sixteen required rejections, with all sixteen direct pinned inputs unchanged.
It preserves bit positions and separate value/definedness origins. Caller-created records do not prove physical transport or derivability.
Actual operand binding, process settings, full eight-field capture, and native equivalence remain unproven. The recovery count does not change.

Root review rejected a pending graph qualifier because its specification rounds five exact timestamp pairs.
Its synthetic checks missed that defect. The frozen packet remains unchanged and unrun until a separate correction receives review.
A corrected static qualifier now passes with exact Main and later Support histories and complete current project membership.
It binds all 171 graph rows and 462 bytes while retaining both failed wrappers and zero recovery or function-extent credit.
A later read-only export records the six recognized clone providers. Independent inspection matches all 72 rows and 162 bytes.
The native exit is zero, but the strict wrapper fails on timestamp changes. Provider effects and source equivalence remain unproven.
Root reviewed all six ordered provider contracts, including physical stack packets, failure order, raw registers, and the conditional seven-body RTS source graph.
The retained-row audit passes. Native/current composition and source adoption remain open, with no additional recovery credit.

### Allocator register correction

The existing RTS allocator now retains raw registers through its region lookup, size-class lookup, release, and coalescing bodies.
The small-free path and operation case five compose those actual providers instead of register fixtures.
Both shared configurations pass 414 comparisons, sixteen normally returning decoded controls, and five normally returning physical controls with different observations.
Cases visit all 349 corrected support instructions and all 116 associated conditional directions.
The actual flag audit finds no internal consumer of the questionable flag results. It retains every compiler padding row.
Both builds, production-header ABI assertions, compatibility guards, import-gated Debug checks, SafeSEH, and preserved codec inputs pass.
No body, owner, import, interface, or CMake entry enters this correction. At that checkpoint, the total remained 3,873.
The seven menu destruction bodies, deeper backend and archive-close residuals, arbitrary frames, faults, and runtime equivalence remain unproven.

### Previous raw-register transport correction

The existing RTS allocator route now preserves the native callback registers and actual incoming words.
Both Main free bridges retain their genuine import tail. The selected archive destructor retains its post-close register capture.
Both shared configurations pass 291 composed comparisons and sixteen normally returning decoded mutations with different observations.
Cases cover all selected non-NOP native instructions and all 46 conditional directions.
Whole objects, typed metadata, production-header ABI assertions, actual compiler inputs, and eighteen unique archive entries pass.
This correction added no body, owner, or import. At that checkpoint, the total remained 3,852.
The seven proposed menu destruction bodies remain unimplemented and uncounted.
Other caller inputs, actual close residuals, DLL packaging, arbitrary frames, faults, and runtime equivalence remain unproven.

### Previous short-model correction

The new short-model comparison now composes the actual reset targets and their table-publication loops instead of a virtual-reset fixture.
Both shared configurations pass 400 comparisons and eleven normally returning decoded mutations with changed observations.
Cases visit all 86 native instructions and both directions at eight conditional sites in fourteen added, already recovered entries.
All 39 graph roots remain unique in both archives. Actual call and tail return continuations require exact checks.
Executable relocations, separate typed RTC metadata, source freshness, frozen inputs, and both earlier comparison regressions pass.
This proof-only update adds no body, owner, import, or production code. The total remains 3,838.
Complete startup, other fixture boundaries, numeric x87 accuracy, arbitrary aliases, faults, and runtime equivalence remain unproven.

## Earlier corrections

The existing renderer allocation wrapper now passes its actual incoming size word to the canonical provider.
It retains the native reload before stack cleanup and the complete nonzero-status mask.
Both shared configurations pass 256 comparisons and two normally returning physical copied-object mutations with changed observations.
The old Debug local-output fixture is rejected separately. All fourteen native direct callers match the fresh reference inventory.
Both builds, archive providers, import-gated Debug checks, SafeSEH, codec structure, preserved inputs, and repository privacy pass.
No body, owner, import, or interface enters the count. The total remains 3,826.
Allocator internals, complete caller execution, private frames, faults, threads, unwinding, and runtime equivalence remain unproven.

The short-model comparison now composes the existing coordinate writer and background query instead of their function fixtures.
Both shared configurations pass 280 comparisons and sixteen normally returning decoded mutations with changed observations.
The cases cover all 1,221 instructions and both conditional directions in the nine short-model bodies and two newly composed providers.
Sixteen canonical providers, actual surface tables, literal-byte checks, and unique archive roots also pass.
This proof-only update adds no recovered body or data owner. The total remains 3,826.
OS results, virtual reset, integer conversion, compiler checks, x87 accuracy, general reads, arbitrary aliases, faults, and runtime equivalence retain explicit limits.

The two existing RTS seek bodies now retain actual incoming-word addresses, the 24-byte dispatch record, and the original virtual callback packet.
Both shared configurations pass eight composed comparisons and the complete 38-body streaming regression.
Both builds, canonical archive providers, import-gated Debug checks, and SafeSEH checks pass.
This correction added no body or data owner. At that checkpoint, the total was 3774.
Opaque callbacks, general frame aliases, faults, and runtime equivalence remain unproven.

## Latest batch

Two background-object getters add twelve native bytes without new storage or assembly.
Both library builds and exact static instruction, relocation, and unique archive-provider checks pass.
The total becomes 3,881. The complete background callback and drop-in compatibility remain unproven.

### Previous background-phase getter

The background-phase getter adds one complete six-byte body without new storage or assembly.
Both library builds and exact static instruction, relocation, and unique archive-provider checks pass.
The total becomes 3,879. Complete startup and drop-in compatibility remain unproven.

### Previous renderer factory-list batch

Three renderer bodies recover factory-list population, list insertion, and the full-DWORD flag result.
They contain 566 native bytes, 191 instructions, and thirteen calls. No owner or import enters the batch.
Both shared configurations pass fifty composed comparisons and four normally returning physical copied-object mutations with different observations.
Cases visit every new native instruction and both directions at all seventeen conditional sites.
Whole objects, typed metadata, production-header interfaces, actual compiler inputs, and 34 unique archive providers pass.
Six views remain ownerless. The existing 22-byte name array retains its canonical owner and exact native bytes.
Both builds, import-gated Debug checks, all six SafeSEH entries, preserved inputs, local snapshots, and repository privacy pass.
The total becomes 3,876. The complete factory and game remain incomplete or unlinked.
Hardware FP status, arbitrary aliases, faults, threads, unwinding, and runtime equivalence remain unproven.

### Previous window-input batch

Nine core bodies recover window input setup, cleanup, keyboard hooks, and key-state changes.
They contain 1,143 native bytes and 313 instructions. No state owner or custom game import enters the batch.
Both actual shared configurations pass 1,225 comparisons and four normally returning physical copied-object mutations with different observations.
Cases visit every new native instruction and both directions at all 28 new conditional sites.
Whole objects, typed metadata, actual compiler inputs, canonical archive providers, import-gated Debug checks, and SafeSEH entries pass.
The two published callbacks remain unimplemented and uncounted.
The total becomes 3,873. Actual Windows behavior, callback execution, arbitrary aliases, faults, threads, and runtime equivalence remain unproven.

### Previous renderer transform batch

Four renderer bodies recover the second partition rebuild, bounds transformation, vector transformation, and the full-DWORD resource filter.
They contain 1,803 native bytes and 587 instructions. No owner or import enters the batch.
Both actual shared configurations pass 118 finite comparisons and four normally returning physical mutations with different observations.
Cases visit all selected native instructions and 89 feasible conditional directions. One direction has a separate byte-bound infeasibility proof.
Whole objects, typed metadata, production-header interfaces, actual MSBuild inputs, and fifteen unique archive providers pass.
The total becomes 3,864. The factory and game remain incomplete. Hardware FP status, arbitrary frames, faults, and runtime equivalence remain unproven.

### Previous interface startup batch

Eight core bodies recover interface publication, model-field initialization, flag-table binding, and their actual startup and shutdown entries.
They contain 582 native bytes and 146 instructions. No owner or import enters the batch.
Both actual shared configurations pass 104 composed comparisons and four normally returning physical copied-object mutations with changed observations.
Cases visit every native instruction and both directions at all eight conditional sites.
Whole objects, typed metadata, exact interfaces, actual MSBuild inputs, eight unique providers, and existing game-entry and shutdown-jump bindings pass.
The total becomes 3,860. Complete startup, hardware FP equivalence, arbitrary private frames, faults, and runtime equivalence remain unproven.

### Previous renderer partition batch

Four renderer bodies recover partition construction, recursive building, paired-array partitioning, and deletion.
They contain 1,588 native bytes and 557 instructions. No owner or import enters this batch.
Both actual shared configurations pass 92 comparisons and four normally returning physical copied-object mutations with different observations.
Cases visit all 557 selected native instructions and retain actual owned return continuations, physical packets, and typed cleanup.
Complete code, helpers, physical relocations, typed metadata, production-header ABI assertions, and actual MSBuild input provenance pass.
Both archives retain ten unique graph providers. The new table view remains undefined and unsized.
Both builds, earlier hierarchy and scalar comparisons, import-gated Debug checks, SafeSEH, codec structure, preserved inputs, and privacy checks pass.
The total becomes 3,852. The full factory, general aliases, faults, threads, unwinding, and runtime equivalence remain unproven.

### Previous scalar-write batch

Six RTS bodies recover the remaining scalar writers for double, float, signed byte, signed WORD, unsigned byte, and unsigned WORD.
They contain 162 native bytes and 72 instructions. No owner, import, source unit, or CMake entry enters this batch.
Both actual shared configurations pass 3,488 comparisons and four normally returning physical copied-object mutations with different observations.
Cases visit every native and compiled scalar instruction, including the two existing DWORD writers.
Actual incoming addresses, raw floating bits, late callback changes, saved registers, return continuations, and RTC/GS checks pass.
Complete code, helpers, physical relocations, typed metadata, exact interfaces, and eight unique scalar archive providers also pass.
The earlier 78-case write comparisons, eight seek comparisons, complete 38-body streaming checks, archive checks, and codec checks pass.
Both builds, import-gated Debug checks, SafeSEH, preserved codec inputs, and repository privacy pass.
The total becomes 3,848. Deeper providers, arbitrary frame aliases, general faults, threads, unwinding, and runtime equivalence remain unproven.

### Previous networking batch

Four networking bodies recover the selected session mode index, setter, record lookup, and signed kind query.
They contain 51 native bytes and sixteen instructions. No owner, import, state view, source unit, or CMake entry is added.
Both shared configurations pass 676 normal comparisons and twelve specified null-read fault comparisons across nine actual bodies.
Cases visit all 39 native instructions. Eight decoded mutations per configuration return normally and change observations.
Debug also passes one normal-return captured-input mutation. Structural, physical relocation, typed-interface, and source-freshness checks pass.
The earlier protected-double regression retains 180 comparisons and eleven mutations per configuration.
Both archives retain four unique new providers, twelve earlier providers, five typed owners, and both ownerless views.
Both builds, import-gated Debug checks, SafeSEH, codec structure, preserved inputs, and repository privacy pass.
The total becomes 3,842. Full activation, arbitrary concurrency, private-frame aliases, general faults, and runtime equivalence remain unproven.

### Previous renderer hierarchy batch

Five renderer bodies recover resource hierarchy construction, recursive building, bounds merging, deletion, and partial-failure cleanup.
They contain 1,683 native bytes and 595 instructions. The existing initializer also retains its seven native store widths and order.
Both shared configurations pass 107 comparisons and five normally returning physical object mutations with changed observations.
Cases visit all 595 native instructions. Separate relocation and debug-metadata negatives receive structural credit only.
Both archives contain eleven unique providers. Three new views remain undefined and unsized, with no new owner or import.
Both builds, import-gated Debug checks, SafeSEH, physics structure, preserved inputs, and repository privacy pass.
The total becomes 3,838. The complete resource factory, opaque providers, general frame aliases, faults, and runtime equivalence remain unproven.

### Previous core batch

Seven core bodies recover the short-model reset targets and their two table-publication loops.
They contain 201 native bytes and 59 instructions. Two startup jump thunks remain uncounted glue.
Both shared configurations pass 119 comparisons and eight normally returning decoded mutations with changed observations.
The cases visit all 88 native instructions and both directions at eight conditional sites across the composed graph.
Checks bind actual COFF relocation fields, types, symbols, and addends, including helpers and padding.
Both archives contain sixteen unique graph entries. Three new views remain undefined and unsized; no data owner or import is added.
Both builds, import-gated Debug checks, SafeSEH, physics structure, preserved inputs, and repository privacy pass.
The total becomes 3,833. Full startup, table ownership, numeric x87 accuracy, arbitrary aliases, faults, and runtime equivalence remain unproven.
The earlier decoder comparison still has its separate virtual-reset fixture boundary.

### Previous renderer batch

Nine complete renderer bodies add 1,286 native bytes and 457 instructions. They recover the reader cache, acquisition, insertion, and cleanup lifecycle.
The source retains actual incoming-word addresses, late callback reads, ordered rotations and writes, guard reloads, and wrapped counts.
Each shared configuration passes 1,236 bounded comparisons and four normally returning physical copied-object mutations with changed observations.
Cases visit 454 of 457 native instructions. Static checks include the three unvisited alternate rotation instructions.
Both shared builds, twenty-one unique archive providers, import-gated Debug checks, all six SafeSEH entries, and repository privacy pass.
Existing cache and locale byte comparisons, codec structure checks, and preserved codec input hashes also pass.

No data owner or import enters the count. Five native state views remain undefined and unsized.
Typed caller evidence permits void cleanup results, not arbitrary residual-register equivalence.
Malformed trees, general reads, private-frame aliases, arbitrary providers, faults, concurrency, and runtime equivalence remain unproven.
No original executable, DLL, provider, or new runtime fixture runs. The complete renderer and game remain unlinked.

## Previous batches

Six complete networking bodies add 1,427 native bytes and 461 instructions. They recover protected-double initialization, relocation, cycle filling, and selected-state access.
The source retains actual incoming-word changes, atomic operations, live pool reads, physical FLOAT-to-DOUBLE stores, ordered XOR reads, and the pending unlock packet.
Each shared configuration passes 180 comparisons and eleven normally returning decoded mutations with different observations.
Five proven writable zero-initialized owners add 6,169 bytes. Two unbounded state views remain undefined and unsized.
Both shared builds, twelve canonical function providers, typed owner checks, import-gated Debug checks, all six SafeSEH entries, and repository privacy pass.
The previous transition graph retains 374 comparisons and eighteen detected mutations per configuration.

No import enters this batch. The larger activation and event lifecycle remains incomplete.
Locks and cycle values retain explicit proof boundaries. General concurrency, negative-length completion, FP flags, NaNs, arbitrary frames, and runtime equivalence remain unproven.
No original executable, DLL, provider, or new runtime fixture runs. The complete game remains unlinked.

Five complete menu bodies add 425 native bytes and 135 instructions. They recover group construction and recursive record-driven child registration.
The source retains the exact child-array clear, untouched focus fields, actual public depth word, alias-sensitive reads, and late cursor reloads.
Each shared configuration passes 146 comparisons and fifteen normally returning decoded mutations with different observations.
The cases cover both outcomes of every native conditional branch. Two wrap cases use explicit synthetic null/high-page mappings.
Both shared builds, nine unique group providers, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
The earlier event and interaction graphs also pass their complete shared regressions.

No owner or import enters the count. Three actual table views remain undefined and unsized.
Other constructors, successful audio, arbitrary recursion, write faults, private-frame aliases, and runtime equivalence remain unproven.
No original executable, DLL, UI provider, or new runtime fixture runs. The complete game remains unlinked.

Nine complete physics bodies add 574 native bytes and 226 instructions. They recover compressed writes, scalar writes, and PIFF chunk construction.
The source retains actual value-word addresses, adjacent scratch fields, pending packets, late callback reads, wrapped sizes, and full DWORD results.
Each shared configuration passes 78 comparisons and detects five decoded mutations. The cases cover all 226 native instruction sites.
Two cases compose the actual codec. Thirteen others use an explicit codec boundary for packet and result checks.
Both shared builds, thirteen unique write/dispatch providers, complete structural checks, import-gated Debug checks, and all six SafeSEH entries pass.
The full 38-body streaming checks and eight selected-seek comparisons also pass in both configurations.

No data owner or import enters the count. The native workspace views remain undefined and unsized.
Mutation detection permits an interpreter rejection. General reads, arbitrary frame aliases, varied saved-register seeds, faults, concurrency, and runtime equivalence remain unproven.
No original binary, codec, IO provider, or new runtime fixture runs. The complete game still cannot link as an executable.

Fourteen complete physics bodies add 3,142 native bytes and 1,060 instructions. They recover implode compression, compressed size, compressed reads, and their callbacks.
The source retains actual incoming-word reads, adjacent callback scratch fields, forward copies, late carry reads, signed WORD links, and unsigned pointer bounds.
The original long Debug process and the Release process both finish successfully, with 119 composed comparisons and three detected decoded mutations each.
Every new body has positive native and compiled instruction coverage. This does not establish exhaustive paths or inputs.
Both shared builds, complete structural checks, exact typed interfaces, unique archive providers, import-gated Debug checks, and all six SafeSEH entries pass.

No data owner enters this batch. The encoder and decoder reuse their existing exact writable table owners.
The native empty stream remains four bytes, which the native decoder rejects. The source does not replace this behavior with a successful empty roundtrip.
Mutation detection permits an interpreter rejection. General reads, arbitrary aliases, varied saved-register seeds, faults, and runtime equivalence remain unproven.
No original binary, codec, IO provider, or new runtime fixture runs. The complete game still cannot link as an executable.

Nine complete core bodies add 2,786 native bytes and 808 instructions. They recover short-model decode, unpacking, prediction, direction angles, and quaternion operations.
The source retains actual incoming-word stores, late pointer reads, ordered x87 operations, uninitialized frame fields, and pending call packets.
Each shared configuration passes 216 composed comparisons and ten normally returning decoded mutations with different observations.
The cases cover every native instruction and both directions of every native conditional branch.
Both shared builds, 21 unique canonical graph providers, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.
The prior decoder and coordinate graphs also pass their complete shared regressions.

No data owner or import enters the count. Three literal views remain undefined and unsized.
The binary64 branch guide does not prove numeric x87 accuracy. General reads, arbitrary private-frame aliases, faults, and runtime equivalence remain unproven.
At that checkpoint, the long codec comparison remained live and uncounted with unchanged inputs. No original binary, provider, or new runtime fixture ran.

Twenty-nine complete menu bodies add 956 native bytes and 354 instructions. They recover multiline selection, focus, registration, state, and event dispatch.
The source retains actual incoming words, callback changes, range-record adjacency, full partial-AL results, five native leaves, and three true tails.
Each shared configuration passes 612 composed comparisons and seventeen normally terminating decoded-instruction mutations.
Both configurations also pass the preceding interaction graph's complete section checks, 494 comparisons, and eight mutations.
Both shared builds, 31 unique canonical providers, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.

No data owner or imported provider enters the count. Other control classes and normalization remain explicit callback boundaries.
Invalid pointers, arbitrary cycles, all callback code, arbitrary compiler-frame aliases, and runtime equivalence remain unproven.
No original executable, DLL, provider, or new runtime fixture runs.

Eleven complete networking bodies add 1,271 native bytes and 376 instructions. They recover session transitions, snapshots, reference holders, and scalar dependencies.
The source retains actual argument cells, callback changes, raw duration words, repeated rate reads, full results, and native cleanup.
Each shared configuration passes 374 composed comparisons and rejects eighteen decoded-instruction mutations.
The comparisons include four actual canonical reference, rate, and integer-conversion providers from the selected shared objects.
Both shared builds, fifteen unique function providers, the existing FLOAT-one owner, import-gated Debug checks, and all six SafeSEH entries pass.

No owner, global view, or import enters the count. The larger event callbacks remain unrecovered.
Virtual destruction remains an explicit callback boundary. General x87 arithmetic, arbitrary frames, all state combinations, faults, and runtime equivalence remain unproven.
No original binary, provider, or new runtime fixture runs.

Nine complete renderer bodies add 2,365 native bytes and 807 instructions. They recover the formatter engine, variadic wrapper, readers, wide conversion, and unsigned arithmetic.
The source retains actual argument words, scratch layouts, callback reads, pending packets, and native cleanup.
Each shared configuration passes 460 bounded comparisons and rejects four physical copied-COFF mutations.
The unchanged backend also passes 132 comparisons and three physical mutations per configuration.
Both shared builds, thirty canonical archive providers, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.

No data owner enters the count. Three new views, two backend views, and the null-string pointees remain unresolved.
Float and Windows conversion remain supplied-provider boundaries. Ambient bytes, arbitrary aliases, overflows, faults, and runtime equivalence remain unproven.
No original binary, provider, or new runtime fixture runs.

Three complete core bodies add 5,965 native bytes and 1,802 instructions. They recover the genuine coordinate converter, linked-surface selection, and segment search.
The source retains actual argument words, conditional captures, late output aliases, full results, and the pending surface/wrap packet.
Each shared configuration passes 55 composed comparisons and rejects eleven decoded mutations with different normally returned observations.
The prior decoder graph also passes 206 comparisons, seven mutations, and exact shell/glue checks in both configurations.
Both shared builds, nineteen canonical archive providers, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.

No data owner or import enters the count. The binary64 branch guide does not establish numeric x87 geometry.
General reads, arbitrary private-frame aliases, FP exceptions, faults, and runtime equivalence remain outside the proof.
No original binary, provider, or new runtime fixture runs.

Seven complete renderer bodies add 648 native bytes and 246 instructions. They recover character output, buffer allocation, descriptor flags, and seek behavior.
The source retains full results, actual packet words, partial updates, read widths, and pending lock/seek/unlock arguments.
Each shared configuration passes 132 bounded comparisons and rejects three physical copied-COFF mutations.
Seven comparisons also compose five canonical bodies. Fifteen providers remain unique in both shared archives.
Both shared builds, complete new-object checks, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.

No data owner enters the count. Two new views and the native formatter remain undefined.
Heap, TLS, lock, write, error-map, and Win32 internals remain explicit provider boundaries.
Arbitrary frames, every private read, uninitialized ambient bytes, faults, and runtime equivalence remain unproven.
No original binary, provider, or new runtime fixture runs.

Twenty complete menu bodies add 1,598 native bytes and 602 instructions. Actual table slots connect interaction, scrolling, selection, and geometry.
The existing move helper now exposes full EAX. That correction adds no body count and preserves the old caller's behavior.
Each shared configuration passes 494 composed comparisons and eight normally terminating mutation checks.
The affected 22-body layout checks retain all callback packets, switches, stack joins, and source-order checks.
Both shared builds, 28 canonical archive providers, import-gated Debug checks, all six SafeSEH entries, and the repository privacy check pass.

No data owner enters the count. Width and callback internals remain explicit provider assumptions.
Arbitrary compiler-frame aliases, every read order, fault timing, and runtime equivalence remain unproven.
No original binary, provider, or new runtime fixture runs.

Four complete renderer bodies add 1,123 native bytes and 387 instructions. Actual factory calls connect the effects and skidmark loaders.
The source retains incoming-word aliases, pending formatter/file packets, partial failures, cleanup gaps, and late deletion reads.
Each shared configuration passes 111 bounded comparisons and rejects four changed compiled instructions.
Both shared builds, complete new-object checks, nine canonical archive providers, import-gated Debug checks, and all six SafeSEH entries pass.
No new data owner enters the count. Ten literal views and the native formatter remain undefined.

Formatter and image/texture internals remain explicit provider boundaries. Two damaged-provider alias cases cover prefixes only.
Arbitrary overflowing names, private-frame aliases, faults, and runtime equivalence remain unproven.
No original binary, provider, or new runtime fixture runs.

Eight complete networking bodies add 594 native bytes and 197 instructions. Native event rows connect the five submission callbacks.
The source retains complete results, late reads, wrapped indices, signed capacity gates, and the overlapping timestamp prefix.
Each shared configuration passes 384 bounded decoded comparisons and rejects nine changed instructions.
Both shared builds, native and public-body checks, canonical archive checks, import-gated Debug checks, and all six SafeSEH entries pass.
No new data owner enters the count. Seven new views remain undefined and unsized.

Formatter, context, transfer, and queue internals remain provider boundaries. Four disjoint internal pointer reads remain outside the trace.
Compiler runtime sections, arbitrary frames, all integer states, faults, and runtime equivalence remain outside the proof.
No original binary, provider, or new runtime fixture runs.

Four complete core bodies add 810 native bytes and 233 instructions. A separate five-byte position jump remains uncounted glue.
The decoder retains full results, late rate reads, the 152-byte frame copy, and the seven-word pending frame packet.
Both shared configurations pass complete new-code checks, exact 52-byte shell/glue checks, and canonical archive checks.
Each configuration passes 206 composed comparisons and rejects seven decoded mutations through different normally returned observations.
Both shared builds, import-gated Debug checks, and all six SafeSEH entries pass. No new data owner enters the count.

FP values remain symbolic. Numerical geometry, general read traces, arbitrary frame aliases, and runtime equivalence remain outside the proof.
The real coordinate converter remains unresolved. No original binary, provider, or new runtime fixture runs.

Three complete menu bodies add 508 native bytes and 178 instructions.
They retain multiline drawing, ordered disposal, late deletion flags, and the complete receiver return.
Fresh caller evidence supports the draw and disposal void interfaces. New callers cannot assume residual EAX from these interfaces.
Each shared configuration passes 379 bounded comparisons and rejects six decoded instruction mutations.
The existing seventeen-body multiline graph also passes its 178 comparisons and three mutations in each shared configuration.
Both shared builds, fourteen unique archive providers, existing import-gated Debug checks, and all six SafeSEH entries pass.

No data owner or imported provider enters the count. Table views remain undefined and unsized.
FP values remain symbolic. Numerical conversion, general memory-read traces, arbitrary frames, provider internals, and runtime equivalence remain outside the proof.
No original binary, provider, or new runtime fixture runs.

Eleven complete renderer bodies add 1,806 native bytes and 486 instructions.
Actual renderer table slots connect the resource constructor, pbuffer acquisition, and view provider.
Ten bodies use readable C++. The matrix body retains all 195 native bytes and 54 x87 instructions.
Each shared configuration passes 41 bounded comparisons and rejects four changed compiled instructions.
Whole-object checks cover code, relocations, helpers, scratch metadata, interfaces, cleanup, and include timestamps.
Both shared builds, 28 unique archive providers, existing import-gated Debug checks, and all six SafeSEH entries pass.

No new data owner or imported provider enters the count. Twelve new views remain undefined and unsized.
Numerical matrix cases cover signed zero only. The largest signed-gate case covers two callback entries.
Provider internals, arbitrary frames, faults, concurrency, and runtime equivalence remain outside the proof.
No original binary, provider, or new runtime fixture runs.

Five complete networking callbacks add 159 native bytes and 59 instructions.
Actual event rows connect them to canonical session transfer providers.
The source retains full results, unsigned length wrap, context capture, and overlapping forward copies.
Each shared configuration passes 1,920 bounded instruction comparisons and rejects four changed instructions.
Both shared builds, complete native and public-body checks, unique archive-provider checks, existing import-gated Debug checks, and all six SafeSEH entries pass.
No new data owner or import enters the count.

The packet destination remains an undefined unsized view. Native caller storage and the standard clear direction flag remain required.
Provider internals, arbitrary physical frames, faults, all integer states, and runtime equivalence remain outside the proof.
No original binary, provider, or new runtime fixture runs.

Three complete core bodies add 853 native bytes and 289 instructions.
The extended receive graph retains mode branches, packet fields, frame-angle extraction, and complete builder results.
Each shared configuration passes 409 composed instruction comparisons and rejects five decoded mutations.
The existing fourteen-body receive-dispatch checks pass with the corrected exact receiver return type.
Both shared builds, complete new-body checks, canonical archive-provider checks, existing import-gated Debug checks, and all six SafeSEH entries pass.
No new data owner enters the count.

The comparisons retain raw packets, physical FP operands, late reads, actual incoming-word aliases, and full EAX.
They do not establish arbitrary accumulated-stack access, numeric transcendental results, complete provider internals, or runtime equivalence.
No original binary, provider, or new runtime fixture runs.

Eight complete native decoder tables add 976 writable initialized bytes.
Exact copy counts, lookup counts, a reverse WORD walk, and all-byte references establish their boundaries.
Both shared configurations pass complete byte, extent, type, section-flag, and unique archive-owner checks.
The preceding forty-body static and dependency checks also pass in both shared configurations.
Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.

This data-only batch adds no recovered function. The total remains 3,657 bodies.
No existing function or declaration changes. Neighboring strings, padding, and workspaces remain excluded.
The earlier 244-case comparisons already use these exact PE bytes and do not run again for this batch.
Runtime equivalence remains unproven. No original binary, provider, or new runtime fixture runs.

Seven complete native compression tables add 944 writable initialized bytes.
The exact copy lengths, bounded loops, end comparison, and all-byte references establish their boundaries.
Both shared configurations pass complete byte, extent, type, section-flag, and unique archive-owner checks.
No startup code, relocation, padding, neighboring string, or workspace owner enters the batch.
Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.

The data-only batch adds no recovered function. The total remains 3,657 bodies.
The compression function drafts still require their complete checks before integration.
Workspace extents and runtime equivalence remain unproven. No original binary, provider, or new runtime fixture runs.

Six complete core bodies add 526 native bytes and 152 instructions.
They recover reset descriptor initialization, two scales, and the native acos intrinsic.
Two five-byte tail jumps remain uncounted glue.
Ten complete data owners add 181 bytes, without adjacent padding or guessed range owners.
Each shared configuration passes 140 composed instruction comparisons and rejects five decoded mutations.
The existing thirteen-body reset regression passes 336 comparisons and five mutations in each shared configuration.

Both shared builds, complete new-body and data checks, archive-provider checks, existing import-gated Debug checks, and all six SafeSEH entries pass.
The comparisons retain physical FP operands, operation order, raw packets, and incoming-word changes.
They do not establish numeric transcendental results, arbitrary frame identity, complete provider internals, or runtime equivalence.
No original binary, provider, or new runtime fixture runs.

Seven complete renderer bodies add 1,372 native bytes and 425 instructions.
The pbuffer graph retains allocation, initialization, reference changes, virtual deletion, and native partial-failure behavior.
Each shared configuration passes 416 bounded instruction comparisons and rejects four compiled mutations.
Complete new-object checks cover all code bytes, relocations, typed interfaces, scratch metadata, and canonical dependencies.
Both shared builds, archive-provider checks, existing import-gated Debug checks, and all six SafeSEH entries pass.
No new data owner enters the count.

The format array remains uninitialized. The comparisons consume only provider-defined format output.
Provider internals, unwritten scratch bytes, arbitrary frame identity, faults, concurrency, and unmasked x87 exceptions remain outside the proof.
These checks do not establish runtime equivalence. No original binary, provider, or new runtime fixture runs.

This correction preserves full DWORD results from two existing core packet builders.
Fresh caller evidence shows that the extended receiver and its virtual caller propagate these results.
Each shared configuration passes 336 decoded comparisons and five changed-instruction checks.
The reset's machine-code bytes and relocation sites remain unchanged. Only the two callee return-type symbol names change.
Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.

The correction adds no recovered body or data owner. The total remains 3,644 bodies.
The checks do not establish numeric equivalence, arbitrary physical frame identity, or runtime equivalence.
No original executable, DLL, provider, or new runtime fixture runs.

This batch adds four complete renderer bodies with 268 original instruction bytes and 51 instructions.
The actual CRT initializer slot reaches capability reset, registration, and cleanup.
Each shared configuration passes 72 bounded comparisons, three changed-instruction checks, and one physically changed object check.
The comparisons retain all 39 stores, their widths and order, untouched gaps, registration results, cleanup, and nonvolatile registers.
Both shared builds, complete new-body checks, canonical archive-provider checks, import-gated Debug checks, and SafeSEH checks pass.
No new data owner enters the count.

The capability object, table, and initializer array remain undefined views without guessed extents.
The exit-list append remains a bounded proof boundary. These checks do not establish the complete CRT startup or runtime equivalence.
No original executable, DLL, provider, or new runtime fixture runs.

This batch adds thirteen complete core bodies with 1,209 original instruction bytes and 362 instructions.
The reset graph gains mode queries, quantized packet builders, signed clamps, flags, and two receivers.
Each shared configuration passes 336 bounded decoded comparisons and three changed-instruction checks.
The comparisons retain raw input words, late reads, physical FP operands, bit packing, receiver results, and cleanup.
Both shared builds, complete new-body checks, canonical archive-provider checks, import-gated Debug checks, and SafeSEH checks pass.
No new data owner enters the count.

Descriptor initialization and scale writers still prevent the complete reset graph from linking.
The checks do not prove general numeric equivalence, arbitrary accumulated-stack inspection, floating-point exceptions, or runtime equivalence.
No original executable, DLL, provider, or new runtime fixture runs.

This batch adds one complete core body with 99 original instruction bytes and 27 instructions.
The short-packet receiver retains forward copies, overlapping input behavior, the late header read, and its complete count result.
Each shared configuration passes 156 bounded instruction comparisons and three changed-instruction checks.
Four additional comparisons per configuration compose the reset with the actual receiver and canonical count body.
Both shared builds, reset regressions, receive-dispatch regressions, import-gated Debug checks, and SafeSEH checks pass.
No new data owner enters the count.

These checks do not prove all integer states, arbitrary physical frame identity, faults, or runtime equivalence.
No original executable, DLL, provider, or new runtime fixture runs.

This batch adds one complete renderer body with 474 original instruction bytes and 149 instructions.
The bitmap-font function retains native glyph coordinates, incoming-word scratch, color packets, matrix stacks, and import-pointer read order.
Each shared configuration passes twenty-four bounded instruction comparisons and four changed-instruction checks.
Both shared builds and canonical archive-provider checks pass. No new data owner enters the count.

The arithmetic checks cover finite power-of-two glyph operations and the supplied viewport and truncation cases.
They do not prove arbitrary extended precision, unmasked floating-point exceptions, every stack alias, or runtime equivalence.
No original executable, DLL, OpenGL provider, GLU provider, or new runtime fixture runs.

This batch adds seventeen complete menu bodies with 1,858 original instruction bytes and 669 instructions.
The multiline control graph includes construction, text insertion, wrapping, scroll state, row selection, and cleanup.
The existing factory uses these bodies without another body count. No new data owner enters the count.
Each shared configuration passes 178 bounded instruction comparisons and three changed-instruction checks.
Both shared builds, complete new-body proofs, and four scoped menu regression pairs pass.

The source retains native allocation failures, truncation, leaks, counter changes, and signed division faults.
The checks do not prove general integer equivalence, arbitrary physical frame identity, or runtime equivalence.
No original executable, DLL, provider, or new runtime fixture runs.

This batch adds three complete core bodies with 877 original instruction bytes and 263 instructions.
The model reset, smoothing function, and channel reader retain the native coordinate and packet paths.
The existing state setter also preserves incoming EAX, without another body count.
Each shared configuration passes 387 bounded instruction comparisons and three changed-instruction checks.
Both shared builds and complete new-body proofs pass. No new data owner enters the count.

Mode queries, packet builders, receivers, and state owners still prevent the full game from linking.
The floating-point checks compare ordered instructions and symbolic stores, not numeric results or runtime equivalence.
No original executable, DLL, provider, or new runtime fixture runs.

This batch adds ten complete networking bodies with 700 original instruction bytes and 246 instructions.
The bodies cover server transport attachment, adapter queries, discovery activation, and lifecycle callbacks.
Each shared configuration passes 700 bounded instruction comparisons and nine changed-instruction checks.
The checks retain actual incoming-word aliases, late reads, linked call packets, signed adapter bounds, and typed results.
Both shared builds and complete new-body proofs pass. No new data owner enters the count.

The larger server-start event remains unrecovered.

The checks model external providers. They do not prove general integer equivalence, arbitrary physical frame identity, or runtime equivalence.
No original executable, DLL, provider, device, or new runtime fixture runs.
The complete game remains unrecovered and does not link as a game executable.

This batch adds three complete core bodies with 362 original instruction bytes and 132 instructions.
The coordinate writer and two vector helpers serve the native model reset at `0052D910`.
That reset body remains unrecovered. No new data owner enters the count.
Shared Debug and Release checks each pass 636 bounded instruction comparisons.
The comparisons cover x87 instruction order, memory operands, incoming-word aliases, complete pending call packets, pointer results, and stack cleanup.
Three changed compiled instructions fail the comparisons in each configuration.
Both shared builds, existing import-gated Debug checks, and all six SafeSEH entries pass.

The checks use symbolic floating-point stores and modeled external providers. They do not calculate floating-point results or prove runtime equivalence.
Unseeded symbolic addresses contain zero. The alias traces do not prove that every resulting pointer names valid runtime storage.
No original executable, DLL, provider, or new runtime fixture runs.
The full game remains unrecovered and does not link as a game executable.

This batch adds fifty-four complete bodies with 3,964 original instruction bytes and 1,326 instructions.
Core adds six pose-preparation, position, velocity, and history-reset bodies.
Networking adds eleven client activation, record initialization, and view-phase bodies.
Physics adds fifteen archive existence, configuration, startup, shutdown, and cache-cleanup bodies.
Menus adds nineteen text-sprite lifecycle, draw, font, fit, origin, and wide-text bodies.
Graphics adds three Main screenshot event, filename, and renderer-dispatch bodies.

The existing archive destructor and menu automatic-size body receive full-return corrections, without added body counts.
All new data views remain undefined and unsized. No new storage owner enters the count.
No stub, partial body, or approximate model enters the count.

Core checks cover all forty-nine pose and velocity floating-point instructions and fifty bounded instruction comparisons per configuration.
Networking passes 253 bounded comparisons per configuration, including 121 view-phase cases and the pending session-start packet.
Physics passes 109 bounded comparisons per configuration, including complete return values, scratch aliases, late reloads, and recursive cleanup.
Menus passes 389 bounded comparisons per configuration across text replacement, automatic sizing, callbacks, equality, copy overlap, fonts, and fit predicates.
Graphics passes fifty-five comparisons per configuration, including both pending argument packets, signed counter wrap, renderer reloads, and full results.

Changed compiled instructions fail each area's comparisons. Complete source and native instruction review supplements these bounded checks.
Shared Debug and Release builds, all new whole-body proofs, and all scoped regression pairs pass.
Both existing Debug checks, their original-DLL import gates, and all six SafeSEH entries pass after integration.

The checks model external providers. They do not prove general integer or floating-point equivalence, arbitrary physical stack aliases, or runtime equivalence.
Overlapping text-copy cases use sixteen-write prefixes. The source retains the native nontermination behavior.
No original binary, original DLL, graphics provider, filesystem provider, device, or new runtime fixture runs.
The complete game remains unrecovered and does not link as a game executable.

The preceding batch adds seventy-three complete bodies with 12,951 original instruction bytes and 4,212 instructions.
Core adds track initialization at `0052C120` and the protected reader at `0040E980`.
Graphics adds three screenshot and client-rectangle bodies, including screenshot export at `1001443A`.
Menus adds twenty-one layout control, sprite, color, font, and text bodies.
Networking adds seven Internet client and transport-selection bodies.
Physics adds forty archive-backed file, cache, and native decompression bodies.

Two existing socket bodies and two existing file dispatchers receive evidence-backed corrections without added body counts.
The menu setter and constructor also retain their composed raw EAX handoff, without another body count.
All new data views remain undefined and unsized. No new storage owner enters the count.
No stub, partial body, or approximate model enters the count.

Core checks cover all fifty-six initializer floating-point operations and the seven-call pending argument packet.
The protected reader passes 113 bounded instruction comparisons per configuration, including overlap and incoming-word aliases.
Graphics passes twenty-three screenshot comparisons per configuration, including row bytes, complete scratch state, and callback changes.
Menu checks include 180 composed setter, constructor, and sizing comparisons per configuration.
Networking passes 576 bounded comparisons per configuration, including both corrected socket bodies.
Physics passes 244 bounded comparisons per configuration, with exact native decoder tables and successful literal-output oracles.

Changed compiled instructions fail the core, graphics, menu, networking, and physics checks.
Two additional changed native-instruction cases check late input reloads and unwritten allocation outputs.
Complete source and native instruction review supplements these bounded checks.
Shared Debug and Release builds, all new whole-body proofs, and all scoped regression pairs pass.
Both existing Debug checks, their original-DLL import gates, and all six SafeSEH entries pass after integration.

The checks model external providers. They do not prove general integer equivalence, arbitrary stack aliases, or runtime equivalence.
No original binary, original DLL, graphics provider, filesystem provider, device, or new runtime fixture runs.
The complete game remains unrecovered and does not link as a game executable.

An earlier batch adds eighty-eight complete bodies with 15,145 original instruction bytes and 4,909 instructions.
Core adds the complete track-frame updater at `0052C640` and three damage accumulation, copy, and total bodies.
Menus adds twenty-two cached-view activation and binary-layout bodies.
Networking adds thirty-seven serial transport and server-selection bodies.
Physics adds twenty-five archive manager, parser, enumeration, and supporting file-dispatch bodies.
The graphics count remains unchanged.

Sixteen complete serial owners add 401 bytes, including the complete twenty-one-slot dispatch table and eight separate terminated COM names.
All other new storage views remain undefined and unsized.
No stub, partial body, or approximate model enters the count.

Core checks cover every x87 operation, comparison state, virtual packet, and pending argument window in the track-frame updater.
Separate checks cover damage loops, field masks, raw input words, and ordered numerical operands.
Menu checks retain selector branches, constructor sizes, callback arguments, stack packets, and separate rectangle and text buffers.
Serial checks compare 560 bounded trace pairs per configuration and reject four independently changed compiled instructions.
Archive checks cover parser formats, overlapping scratch records, cache eviction, failures, cleanup, incoming-word changes, and direct tail frames.
Complete source and native instruction review supplements these bounded checks.

Shared Debug and Release builds and all new whole-body proof pairs pass.
All scoped affected regression pairs pass, including five surrounding archive dependency checks in both configurations.
Both existing Debug checks, their original-DLL import gates, and all six SafeSEH entries pass after final integration.
The earlier Release BFF parser limitation remains documented. Its section-aware replacement passes.
No original executable, original DLL, serial device, filesystem provider, or new runtime fixture runs.

These checks do not prove general integer equivalence, arbitrary stack aliases, or runtime equivalence.
The game remains incomplete and does not link as a complete executable.

This batch adds ninety-six complete bodies with 9,875 original instruction bytes and 3,313 instructions.
Graphics adds thirteen bodies for split-region drawing, compact pixel updates, dimension queries, and remaining named-resource virtual methods.
Physics adds twenty-four archive-key, shared-storage, ordered-tree insertion, lookup, and recursive teardown bodies.
Menus adds twenty-nine profile-session event, tooltip, focus, and child-registration bodies.
Core adds the complete 2,584-byte child interval and response updater at `00530CA0`.
Networking adds twenty-nine bodies for the native loopback transport and its complete twenty-one-entry dispatch table.

Nine complete loopback owners add 129 bytes, including two socket objects, the dispatch table, four parameters, one flag, and the terminated name.
The two backing records remain undefined and unsized. All other new views and resource tables remain unowned.
No stub or approximate model enters the count.

Two genuine one-byte RTS callbacks and the native return-only loopback callback retain their complete original bodies.
The unsupported renderer update retains its genuine five-byte zero-result body.
Ten padding bytes remain excluded from the discontiguous loopback tick body.

The core numerical graph covers all x87 operations, all eight comparison states, and each ordered selector case.
Separate operand checks cover all twenty-one virtual packets, scratch aliases, row strides, vtable capture epochs, and the reused final stack packet.
Physics compares 110 bounded instruction traces, including complete non-stack memory, incoming words, callbacks, tree rotations, and teardown.
Graphics compares sixty-four traces, including raw GL packets, pixel aliases, and the complete EDX:EAX truncation return.
Menu checks cover thirty-eight virtual slots and argument counts, incoming-word aliases, raw partial-register packets, and the shared removal tail frame.
Networking compares 652 instruction traces, including full-width reads, signed division faults, callback packets, and copy-driven incoming-word overwrites.

Complete source and native instruction review supplements these bounded checks.
Changed numerical operands, comparison edges, argument sources, stride registers, allocation sizes, field bytes, copies, and branches fail their respective checks.
Shared Debug and Release builds and all new whole-body proof pairs pass.
All scoped affected regression pairs pass, including the child updater's six surrounding graphs and its canonical depositor.

Both existing Debug checks, their original-DLL import gates, and all six SafeSEH entries pass after final integration.
The earlier Release BFF parser limitation remains documented. Its section-aware replacement passes.
No original executable, original DLL, GL provider, filesystem provider, loopback transfer, or new runtime fixture runs.
These checks do not prove general integer equivalence, arbitrary stack aliases, or runtime equivalence.
The game remains incomplete and does not link as a complete executable.

This batch adds forty-one complete bodies with 4,768 original instruction bytes and 1,664 instructions.
Graphics adds the complete region texture constructor and flag-aware draw body.
Physics adds six bodies for the remaining non-archive file dispatcher paths.
Menus adds twenty-seven application-profile, cache, image, input, and session bodies.
Core adds the complete child response depositor. Its larger caller at `00530CA0` remained analysis-only at that point.
Networking adds five external-transfer and discovery APIs.

The batch adds no global data owner. New tables, state arrays, strings, and scalar views remain unowned.
No stub or approximate model receives a recovered-body count.
The genuine one-byte bitmap release callback retains its complete native RET body.

The depositor graph covers all 52 x87 operations, all eight comparison states, and the cyclic loop.
Separate bounded operand checks retain signed interval indices, wrapping counters, mark stores, and pointer-read epochs.
Graphics instruction traces cover all sixteen flag combinations, filter changes, raw NaN payloads, and captured GL imports.
Menu checks retain actual incoming-word overwrites, all nine image packets, and eighteen height-call argument epochs.
Static traces also cover file failures, late callback changes, queue packets, and partial-register results.
Complete source and native instruction review supplements these bounded checks.

Final shared Debug and Release builds and all new whole-body proof pairs pass.
All scoped affected regression pairs also pass, including the unchanged menu-table owners.
The earlier Release BFF parser limitation remains documented. Its section-aware replacement passes.
Both existing Debug checks, their original-DLL import gates, and all six SafeSEH entries pass after final integration.
No original executable, original DLL, new filesystem operation, GL callback, or new runtime fixture runs.
These checks do not prove complete integer equivalence or runtime equivalence.
The game remains incomplete and does not link as a complete executable.

This batch adds fifty-nine complete bodies with 4,669 original instruction bytes and 1,623 instructions.
Graphics adds blank-resource creation and two public resource interfaces.
Physics adds the complete stream-positioning and write graph, ten stream methods, and five dispatcher bodies.
Menus adds complete application-view activation, renderer-mode selection, input rectangles, and the session workflow.
Core adds five neighbor-notification providers and ten foreground task-update providers.
The network audit also identifies the next complete session and discovery dependencies without adding speculative storage.

Seven complete task-update owners add 295 bytes.
They contain thirty-three queue slots, the canonical ring descriptor, one callback, and four complete native strings.
All other new state and constant views remain undefined and unsized.
The native warning import remains an actual external dependency, not a replacement warning function.

The notification graphs cover all 74 x87 operations and all eight comparison states.
The 36-byte fallback dispatcher retains its original jump and shared caller argument word.
The activation proof checks every x87 input depth, branch join, and return.
Static instruction traces cover stream failures, mutable incoming words, locking, allocation failures, and late callback changes.
The original code and source receive complete-body review before the shared checks.

Compiled review preserves the incoming renderer-mode scratch word and the native argument frames across rectangle and locked-stream calls.
The stream-table and renderer-table views remain unowned.
No complete game executable results from the archive.
Final shared Debug and Release builds and all new whole-body proof pairs pass.
All scoped affected regression pairs also pass.

Both existing Debug checks, their original-DLL import gates, and all six SafeSEH entries pass.
No original executable, original DLL, new filesystem operation, renderer callback, or new runtime fixture runs.
These checks do not prove complete integer equivalence or runtime equivalence.

This batch adds seventy-eight complete bodies with 4,726 original instruction bytes and 1,578 instructions.
Graphics adds guarded named-cache cleanup, recursive erasure, initialization, and exit registration.
Physics adds finder construction, deletion, handle access, initialization, and exit registration.
Menus adds the complete manager pump, drag and close waits, profile exchange, input, ticks, and overlays.
Core adds the complete 613-byte child ranker and the canonical ten-byte foreground-mode setter.
Networking adds complete error startup, custom formatting, numeric conversion, output handlers, debugger output, and fourteen genuine one-byte return callbacks.

Eighteen complete network owners add seventy bytes.
All other new state and constant views remain undefined and unsized.
The callbacks retain their actual custom register contracts and supported direction-flag transitions.
The public native startup retains the normal cdecl requirement that the direction flag is clear.
No generic arithmetic-FLAGS, SIMD-register, or arbitrary callback-stack equivalence is claimed.

The rank graph covers all fifty x87 operations, two raw direction writes, actual calls, and all eight comparison states.
Separate checks cover scratch arrays, captures, signed rank comparisons, selector metadata, and loop backedges.
Static traces cover finder failures, recursive cache deletion, reentrant shutdown, and late state reloads.
Compiled review corrected the drag receiver reload and the formatter result storage before integration.
The original code and source receive complete-body review before the shared checks.

Final shared Debug and Release builds pass.
The existing Debug checks, original-DLL import gates, and all six SafeSEH entries pass.
All new shared proof pairs and scoped affected regression pairs pass.
These checks do not prove complete integer equivalence or runtime equivalence.
No original executable, original DLL, new filesystem operation, renderer callback, or new runtime fixture runs.
The game remains incomplete and does not link as a complete executable.

### Earlier checkpoints

This batch adds twenty-two complete bodies with 4,779 original instruction bytes and 1,621 instructions.
Graphics adds complete split-texture construction, allocation failures, bounded rectangle splitting, and texture-table replacement.
Physics adds the raw-file creator, registry insertion and removal, stream cleanup, and deleting destructors.
Menus adds event dispatch, hit traversal, allocation callbacks, registration, resource advance, draw advance, and the actual callback exit.
Core adds the complete 1,498-byte response applier.
Networking adds the native variadic printf provider and its two actual temporary-buffer providers.

Four complete writable physics literals add 148 bytes.
All other new state and constant views remain undefined and unsized.
The texture declaration fix uses the existing canonical providers without linker aliases or additional recovered bodies.
The shared printf dependency check identified two missing buffer bodies before integration.
Both complete native buffer bodies now supply those definitions without host substitutes.

The response graph covers 143 native x87 operations, actual calls, 21 raw or partial-byte writes, and all eight comparison states.
Separate checks cover the mutable incoming words, virtual arguments, signed loops, and target-excluding limit walk.
The texture worklist retains its table, 64 rectangles, and adjacent pending count.
Static callback traces change that count through the actual rectangle pointer and cover all four signed capacity gates.
Other static traces cover creation failures, registry exhaustion, duplicate slots, stream-close failure, and original table transitions.

The original code and source receive full-body review before the final shared checks.
The checks do not prove complete integer equivalence or runtime equivalence.
Final shared Debug and Release builds and all new complete-body proof pairs pass.
The existing Debug checks, original-DLL import gates, and all six SafeSEH entries pass.
Affected core, physics, menu, graphics, and networking regression pairs also pass.
No original executable, original DLL, new filesystem operation, renderer callback, or new runtime fixture runs.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds forty-four complete bodies with 6,706 original instruction bytes and 2,248 instructions.
Graphics adds the complete region-texture provider and its actual probe and texture-builder calls.
Physics adds the complete recursive directory-removal workflow, file search, path traversal, and native handle providers.
Menus adds the complete 817-byte registry draw, finalizers, timing, fill, query, and overlay providers.
Core adds the complete 1,636-byte response preparer, two numerical converters, model-kind predicate, canonical ceiling, and foreground-mode getter.
Networking adds the actual options load, save, parse, release, entry, line-read, and CRT line-buffer providers.

Ten complete writable owners add thirty bytes.
They comprise seven physics search-state and literal owners and three options-profile literals.
All other new state and constant views remain undefined and unsized.
Existing allocators, file streams, CRT math, renderer providers, constants, and foreground state retain their canonical owners.

The response graph covers 206 native x87 operations, nine raw writes, actual calls, and all eight comparison states.
Two numerical converters add five exact x87 operations and the canonical integer-conversion call.
Separate operand checks cover immutable captures, complete callback arguments, nine signed loops, backedges, and live bound reloads.
Negative self-checks reject changed numerical operands, scratch writes, and comparison-state edges.
These checks do not prove complete integer equivalence or runtime equivalence.

The menu draw retains its partial-byte scratch initialization and later full-word capture.
Its console callback retains the actual ECX receiver and no stack arguments.
The fill and finalizer packets retain their native contiguous fields and post-callback reloads.
The region-texture provider retains actual incoming cursor and coordinate scratch words.
Compiled review found and corrected these callback and scratch-word contracts before the final shared builds.

Static recursive-removal traces cover ten success and failure scenarios without filesystem operations.
The options reader retains its mutable incoming count and late EOF comparison against the actual original buffer word.
Its parser retains the original allocation-failure paths and adjacent scratch fields.
The new filesystem backends add no validation or cleanup that changes native failure behavior.

Both final shared builds and the existing Debug checks pass.
The original-DLL import gates and all six SafeSEH entries also pass.
All new shared static proof pairs and scoped affected regression pairs pass.
The menu regression chain uses the section-aware replacement for the known legacy Release BFF parser limitation.
No original executable, original DLL, new filesystem operation, renderer callback, or new runtime fixture runs.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds thirty-two complete bodies with 2,957 original instruction bytes and 968 instructions.
Graphics adds the complete compact-resource draw with its twelve actual OpenGL calls.
Physics adds three actual file-mutation wrappers and their three CRT backends.
Menus adds five renderer bridges and the actual color constructor.
Core adds the complete model update, neighbor traversal, four predicates, response values, and child tail dispatcher.
Networking adds eight actual error-console bodies, including five register-preserving write providers.

Two complete console DWORD owners add eight bytes.
All other new state and constant views remain undefined and unsized.
The console shells retain every general-purpose register and the original direction flag.
The cell loops retain their native zero-count wrap and BYTE or WORD stores.
The file backends retain their native zero-last-error success path after a failed Win32 call.
The draw proof compares every OpenGL argument tuple and six floating-point stores, including callback changes to source values.

The core graph covers 81 native x87 operations and six further exact value-provider instructions.
It retains all eight comparison states, actual calls, Boolean results, and four conditional response writes.
Exact Debug counter and backedge guards support normalization of four loop entries.
Negative self-checks reject changed numerical operands and Boolean results.
Separate operand checks and complete source review cover the remaining integer gates and callback boundaries.
These checks do not prove complete integer equivalence or runtime equivalence.

Both shared builds, all new static proof pairs, and scoped affected regression pairs pass.
The existing Debug checks, original-DLL import gates, and six SafeSEH entries also pass.
The older BFF checker has a Release section-mapping error.
A section-aware replacement checks its affected providers and canonical color copy in both shared configurations.
The menu evidence records this limitation and the passing replacement.

No original executable, original DLL, or new runtime fixture runs.
Native filesystem changes, console writes, renderer calls, model updates, and complete game behavior remain unrun.
The game remains incomplete and does not link as a complete executable.

### Earlier checkpoints

The previous batch adds twenty-six complete bodies with 5,229 original instruction bytes and 1,754 instructions.
Graphics adds the actual empty-resource provider and its native descriptor calculation.
Physics adds the complete 33-case directory dispatcher, direct directory change, CRT directory change, and multibyte uppercase provider.
Menus adds the actual registry sort, red-black insertion, lookup, comparison, cleanup, and allocator providers.
Core adds twelve actual coordinate, distance, braking, rule, radius, and complete reaction-curve providers.
Networking adds the actual profile shutdown and recursive node cleanup.

One complete writable `chdir` literal adds six bytes.
All other new state and constant views remain undefined and unsized.
Existing allocators, CRT routines, numerical constants, tree helpers, track state, and callback providers retain their canonical owners.
The remaining named track-reaction providers now have complete bodies, but their state and virtual-method dependencies remain incomplete.

The new core proofs cover 228 native x87 operations, complete wrapping cycles, and all eight comparison states.
Three field providers add five exact x87 instructions with row and field guards.
Negative self-checks reject a changed loop-status edge and a changed curve operand.
Separate operand guards and full source review cover integer gates, late reads, captured pointers, scratch aliases, and callback arguments.
These checks do not claim complete integer equivalence or runtime equivalence.

The registry sort retains its original allocation-failure behavior without an arbitrary source out-of-bounds read.
A bounded record maps the native sentinel resource read to the actual incoming return-address word.
Private object review also found and corrected tree and node reloads after callbacks.
The complete directory dispatcher retains all 33 real cases, argument counts, and BYTE or DWORD result stores.

Both final shared builds and all new static proof pairs pass.
All affected regression pairs and existing Debug checks also pass.
Both Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
No original executable, original DLL, or new runtime fixture runs.
Native directory operations, sorting, resource creation, reaction curves, shutdown callbacks, and complete game behavior remain unrun.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds twenty-two complete bodies with 5,083 original instruction bytes and 1,568 instructions.
Graphics adds three actual region readiness and split bodies.
Physics adds five actual CRT directory and drive bodies.
Menus adds five actual registry clock, recursive update, move, and resize bodies.
Core adds the complete 2,880-byte track-finish child at `00530110`.
Networking adds eight actual file startup, shutdown, pool, log, and executable-path bodies.

Three complete file-state and literal owners add 22 bytes.
All other new state and constant views remain unsized undefined declarations.
The RTS character search reuses a byte-identical canonical provider without another body count.
The Main `fileGetDir` import now binds directly to its actual recovered RTS provider.

The child proof covers all 18 selector entries and all 341 native x87 operations in Debug and Release.
It compares floating-point operands, calls, raw sample stores, and all eight comparison states.
A negative self-check rejects a changed native parity mask.
Separate guards and independent source review cover integer gates, captured pointers, virtual arguments, reset stores, and selector bounds.
This is not a complete integer-equivalence proof or a runtime-equivalence claim.

Independent source review found and corrected the menu draft's second-invalidation rectangle.
The native move and resize functions publish the updated rectangle before their setter call and second invalidation.
The directory backend retains its late incoming output-pointer read despite the compiler's security shadow copy.
The renderer retains captured scan bounds, forward zero stores, late field reloads, and different x/y link-store orders.

Both final shared builds and all new static proof pairs pass after the menu correction.
The affected regression pairs and existing Debug checks also pass.
Both Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
No original executable, original DLL, or new runtime fixture runs.
Native file startup, directory changes, region splitting, registry updates, track-child finishing, and complete game behavior remain unrun.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds forty-six complete bodies with 4,205 original instruction bytes and 1,326 instructions.
Graphics adds eleven named-resource destructors, deleting entries, successor traversal, and recursive region-release bodies.
Physics adds ten directory, drive, push/pop, and callback-dispatch bodies.
Menus adds twelve actual stereo PCM constructor, pool, lifetime, clone, playback, seek, and position bodies.
Core adds nine actual track-child reaction, cache-refresh, and pit-query providers.
Networking adds four actual memory startup, shutdown, and operation-dispatch bodies.

One complete writable directory-depth owner adds four bytes.
The directory stack, stereo table, renderer tables, numerical constants, and deeper provider views remain unsized undefined declarations.
The renderer reuses its actual cache, allocator, string, tree-removal, memory, and OpenGL providers.
The stereo factory now resolves its last missing constructor and allocator to their actual providers.
At that checkpoint, the complete track-finish child remained evidence only, while the batch supplied nine of its real dependencies.

Both final shared builds and the existing Debug checks pass.
All new static proofs and affected regression pairs pass in Debug and Release.
The Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The core proofs compare 180 x87 operations and complete status-labelled floating-point, call, and raw-store decision graphs.
They cover twenty status-word reads, all 65,536 parity words, and captures across callback boundaries.
The directory dispatchers retain addresses of the actual incoming arguments and their native result frames.
The stereo source retains its original halfword repeat skip and seek offset, without compatibility replacements.
The renderer retains its adjusted receivers, captured OpenGL pointers, live loop counts, reverse destruction, and late release flags.

No original executable, original DLL, or new runtime fixture runs.
Native directory changes, memory startup, stereo playback, resource destruction, numerical reactions, and complete game behavior remain unrun.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds fifty-one complete bodies with 7,210 original instruction bytes and 2,443 instructions.
Graphics adds four pixel-upload, RGBA, RGB, and alpha-conversion bodies.
Physics adds the actual CRT stream-read wrapper and backend.
Menus adds thirty-eight streaming-source constructor, destructor, virtual, pool, segment, seek, pump, and read bodies.
Core adds the complete model track-finish provider.
Networking adds six RTS startup, shutdown, handle, CPU, options, and argument-removal bodies.

Ten complete writable owners add 87 bytes, including the runtime handle, CPU flags, and six literals.
The native parser frame retains its actual size and offsets without a host parser replacement.
The source tables, renderer state, constant views, startup buffers, and profile views remain unsized undefined declarations.
At that checkpoint, the track-finish child and deeper startup and stream providers remained unresolved.
Existing import entries now bind directly to their actual recovered providers without another body count.

Both final shared builds and the existing Debug checks pass.
All new static proofs and affected regression pairs pass in Debug and Release.
The Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The new core proof covers 149 x87 operations and all 4,680 status-labelled paths after the child batch.
It checks all 65,536 status words and the three exact virtual argument sequences.
The pixel converters retain their actual image captures, format reloads, signed crop limits, and byte-store order.
The stream reader retains wrapped size products, late state reads, lock boundaries, and complete return values.

No original executable, original DLL, or new runtime fixture runs.
Native stream pumping, pixel upload, startup, model finishing, and complete game behavior remain unrun.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds thirty-six complete bodies with 3,619 original instruction bytes and 1,013 instructions.
Graphics adds seven compact-resource population, texture-builder, cache-initializer, and retain/release bodies.
Physics adds seven concrete raw-file, stream-open, read, buffer, and archive-constructor bodies.
Menus adds eight streaming-source and enabled-profile startup bodies plus two actual RTS import jumps.
Core adds eight weight-construction, random-update, configuration, component, and getter bodies.
Networking adds four actual task callback-registration exports and removes their import attributes.

Seven complete mutable mode strings add 25 bytes.
The identical strings retain separate owners at their original addresses.
The weight speed scale, renderer cache, tables, wrap state, diagnostic text, source state, and profile views remain unsized undefined declarations.
The streaming implementation, native CRT read backend, archive-open graph, pixel uploader, and other deeper providers remain unresolved.

Both final shared builds and the existing Debug checks pass.
All new static proofs and affected regression pairs pass in Debug and Release.
The Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The new core proofs cover 148 x87 operations, all 64 update paths, all 65,536 timer-status values, and three exact extended getters.
The constructor and configuration paths retain their ordered forward copies, original providers, and late incoming argument reads.
The renderer proofs retain all 40 point-loop operations and both compiled paths through four GL parameter calls.

No original executable, original DLL, or new runtime fixture runs.
Native construction, random updates, stream reads, source startup, callback registration, texture building, and resource population remain unrun.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds thirty-five complete bodies with 4,107 original instruction bytes and 1,256 instructions.
Graphics adds five named-resource acquisition, proxy-probe, format, constructor, and exponent-lookup bodies.
Physics adds eight file-open, retry, archive-fallback, and callback-dispatch bodies.
Menus adds eighteen sound-dispatch and callback-voice bodies.
Core adds four weight-finalizer, model-binding, blend-control, and secondary-sampler bodies.
Networking binds four profile imports to their existing recovered RTS providers and removes three uncounted forwarding bodies.

This batch adds no data owners.
The renderer tables, cache, diagnostic strings, exponent lookup, weight views, and audio state remain unsized undefined declarations.
Actual file constructors, archive methods, directory providers, and deeper dispatch providers remain unresolved.
Allocation sizes and field accesses do not establish complete object extents.

Both final shared builds and the existing Debug checks pass.
All new Debug and Release static proofs and affected regression proof pairs pass.
The Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The weight proofs cover 159 x87 operations, all 512 finalizer branch combinations, and all 65,536 status-word values.
The file and renderer paths retain their late incoming-slot loads, callback results, signed limits, and alias-sensitive captures.

No original executable, original DLL, or new runtime fixture runs.
Native weight updates, file retries, archive fallback, resource acquisition, OpenGL probes, sound dispatch, and callback voices remain unrun.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds thirty-nine complete bodies with 4,601 original instruction bytes and 1,519 instructions.
Graphics adds four named-resource cache insertion, key-copy, comparison, and allocator-access bodies.
Physics adds six actual file read, size, close, and virtual-dispatch bodies.
Menus adds thirteen registration, pruning, queue, device-teardown, and current-root lifetime bodies.
Core adds eleven damage-reception, notification, weighted-selection, and packed-field bodies.
Networking adds five actual version-resource startup and numeric-conversion bodies.

Three complete writable literals add 79 bytes.
The named cache reuses the existing five-byte `Node` label without another data-owner count.
The label now has its original writable protection instead of an incorrect read-only declaration.
Model storage and packet providers reuse their canonical owners.
The new threshold, renderer allocator, product-name, startup receiver, and earlier unproven views remain unsized undefined declarations.
The native CRT entries remain explicit recovered functions, without substitute host startup constructors.

Both final shared builds and the existing Debug checks pass.
All new Debug and Release static proofs and affected regression proof pairs pass.
The Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The damage selector retains its 35 weighted candidate stores, extended comparisons, native random conversion, and incoming argument-slot writes.
The file callbacks retain the actual incoming argument-slot addresses, full results, and post-callback object reloads.
The renderer retains the native sentinel, rotations, recoloring, and complete EAX comparator result.

No original executable, original DLL, or new runtime fixture runs.
Native damage, random selection, file operations, resource queries, audio teardown, renderer insertion, and callbacks remain unrun.
At that stage, the weight finalizer, shared file dispatcher, remaining startup graph, and other deeper providers remained unresolved.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds thirty-three complete bodies with 4,672 original instruction bytes and 1,369 instructions.
Graphics adds two image-acquisition and borrowed-surface upload bodies.
Physics adds four command-line profile, assignment, delimiter-search, and locale-comparison bodies.
Menus adds thirteen registration-list, pool, ring, exit-registration, and teardown bodies.
Core adds ten model-preparation, damage-packet, row, child-reset, random-sample, and weight bodies.
Networking adds four actual product-version export bodies.

Twenty-three complete data owners add 13,550 bytes.
They contain eleven profile literals, nine audio registration and ring owners, and three version-text, format, and number owners.
The model, renderer, product-name, and remaining audio views retain their unsized undefined declarations.
The Windows-version export reuses its existing canonical physics owner through a symbol alias, without another body or wrapper.
The existing session-model preparation function remains unchanged in its original source file.

Both final shared builds and the existing Debug checks pass.
All new Debug and Release static proofs and affected regression proof pairs pass.
The Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The static proofs check complete native spans, current code sections, typed owners, stack cleanup, callbacks, and alias-sensitive field reloads.
The model sampler retains all 113 native opcode bytes after relocation to actual dependencies.
The audio ownership evidence includes complete producers and independent consumers, not inferred adjacent object extents.

No original executable, original DLL, or new runtime fixture runs.
Native model, random, damage, renderer, audio, command-line, locale, file, and version paths remain unrun.
Three deeper model-preparation providers remain genuinely unresolved.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds sixty-nine complete bodies with 9,576 original instruction bytes and 3,262 instructions.
Graphics adds six actual image-cache startup, registration, teardown, recursive cleanup, and allocator-access bodies.
Physics adds two profile-default and section-traversal bodies.
Menus adds twenty-eight audio-tick, channel-processing, reference, list, priority, voice, and vector bodies.
Core adds twenty-two target-bank, configuration, pending-release, input-parser, command-selection, and actual import bodies.
Networking adds eleven complete stream-formatter, output, argument, wide-conversion, and native division bodies.

Four complete data owners add 29 bytes: two terminated null strings and their two writable pointer slots.
The formatter lookup, audio clock, registration queues, cache state, track rows, and input buffers remain unsized undefined views.
The profile loader now calls its existing canonical mutable parser, without a duplicate alias or another recovered-body count.
The input import retains the actual six-byte `getToken` jump, not a substitute tokenizer.

Both final shared builds and the existing Debug checks pass.
The final Debug and Release static proofs pass for every new body.
The Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The formatter retains its 584-byte local layout, partial-register results, and original Windows conversion boundary.
Its two native division bodies match all 221 original bytes in both configurations, including divide faults and stack cleanup.
The audio graph retains all 143 native x87 operations across nine exact instruction bodies.
The target, list, reference, and pool paths retain native alias-sensitive captures, callbacks, and pointer reloads.

No original executable, original DLL, or new runtime fixture runs.
Native input, track updates, profile restoration, cache lifetime, audio playback, formatting, file I/O, and thread interleavings remain unrun.
The game remains incomplete and does not link as a complete executable.

The preceding batch adds forty-four complete bodies with 8,797 original instruction bytes and 3,027 instructions.
Graphics adds eleven texture-refresh, image-load, cache, path, lifetime, and native string bodies.
Physics adds seven actual directory, profile-load, buffer-load, peak-report, and native stream bodies.
Menus adds thirteen playback, PCM, MMX, and actual import-thunk bodies.
Core adds thirteen track-update, timer, input, controller, and target-access bodies.
Networking retains its 380 bodies while the shared runtime graph expands.

Five complete writable data owners add 45 bytes.
They contain two separate slash strings and three report literals.
The five audio scalar views, three audio scratch views, renderer zero and table views, and directory buffer remain unowned.
Scalar operand widths alone do not establish complete object extents.
The existing Main profile-load bridge now calls the actual recovered RTS provider, without another body count.

Both shared builds and the existing Debug checks pass.
The Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The focused static checks cover complete native spans, typed owners, branch paths, x87 precision, MMX registers, callbacks, and native imports.
The track average retains its extended accumulator and original FLOAT stores.
The playback code retains the actual MMX feature import and native instruction behavior, without a host mixer substitute.
The existing readonly menu-table declaration still emits C4325, with actual object protection checked independently.
No new runtime fixture enters this batch.
Actual texture loads, audio playback, directory changes, profile parsing, file I/O, track rows, and model callbacks remain unrun.
The game remains incomplete and does not link as a complete executable.

An earlier batch adds seventeen complete bodies with 5,368 original instruction bytes and 1,694 instructions.
Graphics adds the actual texture-cache pressure processor and mip-eviction provider.
Menus adds six sound-bank weight, finish, transition, curve, and time bodies.
Core adds six model-list, bank, packet-write, and damage-event bodies.
Networking adds three formatter-output and descriptor helpers.
Physics retains its 436 bodies and corrects the existing damage-snapshot return contract.

Four complete data owners add 78 bytes.
They contain three readonly float constants and the writable renderer path string.
The renderer retains the exact 532-byte eviction frame and genuine external cache state.
The core code adds no model or event storage owner.
The snapshot correction returns the native destination pointer and retains the original forward 26-DWORD copy.
Its existing isolated check now also checks the returned pointer, without another recovered-body count.

Both shared builds and the existing Debug checks pass.
The Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The focused static checks cover complete native spans, current instructions, typed owners, x87 widths, and pointer reloads.
The renderer rebuild still emits existing C4733 warnings in legacy exception code.
No new runtime fixture enters this batch.
Actual eviction, playback, formatter I/O, model lists, damage events, and callbacks remain unrun.
The game executable and runtime equivalence remain unproven.

The preceding batch adds forty-seven complete bodies with 8,287 original instruction bytes and 2,668 instructions.
Graphics adds nine conversion, tiling, color, and compressed-block decoding bodies.
Physics adds nine heap startup, shutdown, cleanup, and page-touch bodies.
Menus adds fifteen sound-bank control, forwarding, clone, and metric bodies.
Core adds fourteen session-step and model-provider bodies.
Networking retains its 377 existing bodies while the shared native runtime graph expands.

Nine complete data owners add 4,317 bytes.
They contain three readonly sound-bank tables and six writable memory-profile, region, and page-touch objects.
The tables retain all 45 actual method targets through static relocations, including five genuinely unresolved playback providers.
The step function's lower-address tail belongs to the same native body and adds no separate function count.
The renderer uses the actual block decoders, not a host DXT substitute.
The core code adds no model storage owner or callback substitute.

Shared Debug and Release builds pass, as do the focused static checks and affected regression checks.
The existing Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The menu table declaration emits C4325; the object checks independently confirm readonly storage and complete static relocations.
No new runtime fixture enters this batch.
The actual texture conversion, playback, native heap startup, page touching, session models, and callbacks remain unrun.
These checks do not establish runtime equivalence or a complete game link.

The preceding batch adds thirty-three complete bodies with 6,035 original instruction bytes and 1,858 instructions.
Graphics adds seven actual upload, format, proxy, filter, level, and byte-accounting bodies.
Menus adds twelve bank factory, construction, routing, and lifetime bodies.
Core adds eight native packed-value providers used by the existing packet initializer.
Networking adds five queue methods and the actual RTS variable-argument formatter.
Physics retains its 427 existing bodies while networking extends the shared runtime graph.

Thirteen complete data owners add 549 bytes.
They contain four readonly float constants, eight writable renderer literals, and the five-byte native message format.
The renderer and menu code reuses canonical surface, voice, pool, and memory providers.
The shared bank layout replaces its exact former private copy without another type or body count.
Unproven bank tables, packet descriptors, renderer state, and deeper native providers remain genuine unresolved boundaries.

The final shared Debug and Release builds pass.
The focused static checks and affected reader, queue, ring, session, and renderer checks also pass in both configurations.
The existing Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The packet providers retain extended x87 results until their caller's original float store.
The queue formatter retains its four initialized stream fields and actual variable-argument boundary, without a host CRT substitute.
No new runtime fixture enters this batch.
The actual renderer uploads, banks, packet providers, global queues, native formatter, and callbacks remain unrun.

The preceding batch adds thirty complete bodies with 2,813 original instruction bytes and 1,003 instructions.
Graphics adds the actual texture constructor, population body, and alpha scanner.
Physics adds five native capacity-query, virtual-memory, and Windows-version bodies.
Menus adds ten sound-bank pool startup, allocation, and free bodies.
Core adds twelve packet-default, session-skip, interface-callback, and bank-cleanup bodies.
Networking retains its 371 existing bodies while this batch extends the shared native memory providers.

Five complete writable data owners add 640,168 bytes.
They contain the native audio-pool descriptor, 322 complete slots, its bound pointer, and two memory-capacity DWORDs.
The last audio slot remains a sentinel, so the initialized pool supplies 321 allocations.
The renderer constructor retains seven canonical table references without a new table owner.
The core bank pools remain genuine unresolved storage views, not substitutes for the recovered menu pool.

The final shared Debug and Release builds and focused static checks pass.
The existing Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The checks cover all fifteen renderer format outcomes, native callback contracts, pool boundaries, x87 comparisons, and alias-sensitive list reloads.
The memory query contains 678 instruction bytes across its five bodies.
Its 54 control-table bytes and 25 alignment bytes do not count as code or new global owners.
No new runtime fixture enters this batch.
The actual renderer, audio startup, Windows queries, model banks, callbacks, and session paths remain unrun.

An earlier batch adds fifty-six complete bodies with 3,283 original instruction bytes and 1,048 instructions.
Graphics adds twenty-one white-resource lifetime, cache, adapter, and table-method bodies.
Physics adds eight actual allocation and region-operation backends.
Menus adds four sound-variant profile construction and lifetime bodies.
Core adds twenty session-selection, timing, packet, flag, and context-reset bodies.
Networking adds the three actual message-queue methods used by existing callers.

The count also removes one duplicated renderer body at `10057A30`.
All callers now use its older canonical one-byte return body, without an alias wrapper or another count.
The original `100133B0` context-state provider also replaces an older unresolved source name at its actual caller.
These corrections make the net increase fifty-five bodies, from 2,422 to 2,477.

Ten new complete data owners contain 255 original bytes.
They consist of four renderer tables, one renderer class name, three sound-profile objects or strings, and two timing constants.
Two existing profile tables now retain their complete 104 readonly bytes through static method relocations, without runtime table initializers.
The message class retains its proven 28-byte layout and the existing twenty-byte ring descriptor.
The source adds no fake queue, host container, callback provider, or state owner.

The final shared Debug and Release builds and focused static checks pass.
The existing Debug checks pass the original-DLL import gates, and all six SafeSEH entries remain present.
The current checks retain native alias-sensitive loads, x87 rounding, unsigned timing arithmetic, and queue truncation or draining behavior.
No new runtime fixture enters this batch.
The graphics, audio startup, heap, native queues, session updates, and actual callbacks remain unrun.
The complete game remains unrecovered and does not produce a game executable.

An earlier batch adds thirty-seven complete bodies with 7,895 original instruction bytes and 2,521 instructions.
Graphics adds thirteen initialization, extension, random-number, conversion, and GLU bodies.
Physics adds five actual region and block allocation bodies.
Menus adds two startup sound-resource bodies.
Core adds fourteen receive and session bodies, plus the actual transfer acceptance policy.
Networking adds the two receive acceptance setters.

The new data consists of 132 complete owners with 2,747 original bytes.
These owners contain renderer literals and constants, sound descriptors and pointers, sound variant state, filenames, and one server format.
Unproven storage extents remain unsized external views, without substitute owners.
The time provider returns its extended x87 result without a DOUBLE conversion.
The acceptance proof checks all 256 identifier outcomes against the original control tables.

The final shared Debug and Release builds and focused static checks pass.
The existing Debug checks pass their original-DLL import gates, and all six SafeSEH entries remain present.
No new runtime fixture enters this batch.
The actual graphics, sound-device, native heap, packet, transfer, and callback paths remain unrun.
The complete game still does not link or run.

An earlier batch adds forty-one original bodies with 6,306 unique original instruction bytes.
Graphics adds four small-block finder, free, resize, and memory-move bodies without new state owners.
Physics adds eleven native copy and floating-point startup, control, probe, and trap bodies.
Each copy routine spans 821 physical bytes, including 664 instruction bytes, 120 table bytes, and 37 padding bytes.
Both complete sets of thirty original table targets have raw byte and address evidence.
The readable copy bodies retain byte and DWORD widths, alignment, overlap direction, and the completed backward-copy clear of DF.

Core adds four device calibration, enumeration, POV setup, and release bodies without fabricated native context storage.
Networking adds six actual modem setup and DCB bodies, with five small original stack-probe shims.
The readable setup code retains partial stores, original provider offsets, returned sizes, and native failure behavior.
The DCB check covers 1,980 guarded cases without a native modem provider.

Menus adds sixteen mode-two audio factory, pool, base, lifetime, open, format, and shutdown bodies.
Both complete five-slot tables retain genuine forward dependencies.
The actual DirectSound creation wrapper remains explicit and is not replaced with a host factory.
The real pool contains two four-byte records, including its sentinel.
Its focused check restores all twenty-eight storage bytes without a constructor or native audio call.

Current Debug and Release object proofs pass for full spans, actual data, calling conventions, and canonical bindings.
The independent copies, device metadata, DCB, and actual audio-pool checks pass in the shared Debug driver.
Both Debug executables pass the original-DLL import gates, and all six SafeSEH entries remain present.
Both archive builds pass, but neither proves full-game linking or Release runtime behavior.
Native heap, floating-point startup, COM devices, modem setup, and native audio paths remain unexecuted.
Non-ABI DF states, fault-mid-copy behavior, invalid pointers, and concurrent mutation remain unchecked.
No original executable or DLL ran, and no original assets or private evidence left this workspace.

The previous batch adds thirty-three original bodies with 4,226 unique original instruction bytes.
Graphics adds three small-block region, group, and allocation producers with the real native heap and state owners.
Physics adds six multibyte and onexit startup bodies with 528 exact original state and table bytes.
Networking adds four remaining modem-table bodies with two real readonly float owners.
Its device-storage extent and native setup helpers remain genuine unresolved dependencies.

Core adds seven platform input initialization, query, selection, reset, and lifetime bodies.
Their new owners match 747 original state bytes without a fabricated native context.
A metadata-only import library retains the actual legacy DirectInput name and provider.
A link-only PE check proves its stdcall binding without a native call.

Menus adds thirteen audio-root pool, lifetime, control, and device-startup bodies.
The actual empty finalizer contains one original return byte, not a replacement stub.
The exact five-byte bind thunk adds separate glue, not a body count.
The complete table contains one genuine destructor slot.
Its real pool contains eight 24-byte records, including the original sentinel.

Current Debug and Release object proofs pass for complete spans, actual owners, native bindings, and canonical dependencies.
The focused modem-progress and audio-root checks pass against bounded actual state.
Both Debug executables pass the original-DLL import gates, and all six SafeSEH entries remain present.
Both archive builds pass, but neither proves full-game linking or Release runtime behavior.
The new renderer allocation, RTS multibyte, modem setup, platform input, and native audio startup paths remain unexecuted.
No original executable or DLL ran, and no original assets or private evidence left this workspace.

The previous batch adds thirty original bodies with 4,983 unique original instruction bytes.
Graphics adds four legacy block and page allocation bodies with the existing exact state owners.
Physics adds eight RTS startup, environment, argument, and initializer bodies.
Its new owners match 813 original bytes, including both complete callback tables and all 58 actual pointer targets.
Networking adds eight configuration and header bodies with the actual modem pool and table.
Menus adds three compressed-voice clone and state bodies without replacement decoder or memory providers.

Core adds seven stream-open, selection, descriptor-open, resize, and mode bodies.
The owned-file check reaches the real dynamic stream producer with eighteen simultaneous streams.
It covers invalid suffixes, Ctrl-Z removal, automatic buffers, binary newlines, file growth, shrink, and delete-on-close.
The page-run and modem-header checks use bounded actual state and restore that state after each check.

Current Debug and Release proofs pass for complete spans, genuine owners, native imports, and canonical dependencies.
Both Debug checks, original-DLL import gates, six linked SafeSEH entries, and both archive builds pass.
The new renderer allocation, RTS startup, network factory, and compressed-voice clone paths remain unexecuted.
Release runtime equivalence and the complete game remain unchecked.
No original executable or DLL ran, and no original assets or private evidence left this workspace.

The previous batch adds twenty-seven original bodies with 2,371 unique original instruction bytes.
Graphics adds five real heap initialization, teardown, region-release, and decommit bodies.
Their eight mutable owners match 8,252 original bytes and five actual pointer bindings.
The earlier calloc branch description now states its original HeapAlloc fallthrough.
That documentation correction changes no source body or count.

Physics adds three actual TLS initialization, teardown, and thread-release bodies.
They reuse the actual TLS index, thread initializer, heap functions, locks, and exception-action table.
The source preserves original failure retention, ordered frees, and both post-call memory reads.
Networking adds six frame-encoding, send, readiness, and buffer-access bodies.
Its unchanged completion adapter moves to a separate source file without a body-count increase.

Core adds the original public and locked buffered stream writers.
The owned-file check covers buffer exhaustion, high bytes, zero capacity, wrapped counts, and access-denied errors.
Menus adds eleven compressed-voice lifetime and pool-startup bodies with the real thirteen-slot table.
The exact five-byte bind thunk adds separate glue, not an original body count.
The pool producer proves twenty descriptor bytes and thirty-two 749-byte records.

The encoder, actual modem-pool readiness branches, and compressed-pool checks pass without native transport or decoder providers.
The compressed pool retains its original sentinel and partial initialization.
Its check restores all actual storage and the actual pool pointer.
The full voice table retains its genuine unresolved clone target.

Both build configurations pass original-span, state-owner, native-import, ABI, and canonical-binding evidence.
The Debug checks, original-DLL import gates, six linked SafeSEH entries, and Release archive pass.
The new renderer heap, RTS TLS, transport, and compressed-voice lifetime paths remain unexecuted.
The complete game remains unrecovered.

The previous batch adds twenty original bodies with 2,294 unique original instruction bytes.
Graphics adds six TLS initialization, lifetime, and zero-allocation bodies.
The allocator retains its actual native exception frame, two scope records, and internal unwind entries.
Its 317-byte coverage includes 28 internal unwind bytes, not two extra function bodies.
The existing renderer memory-fill owner and its tests remain unchanged.

Physics adds three actual descriptor and stream-table startup and teardown bodies.
They reuse the actual descriptor pages, stream table, heap functions, and native imports.
They retain the original unchecked inherited-handle layout, signed count behavior, fallback, and partial initialization.
Networking adds the actual modem pool allocator, constructor, destructor, and twenty-entry dispatch table.
Its producer proves four records and four objects without inferred capacity.
Menus adds eight compressed-audio decoder and voice playback methods.
The methods retain genuine Vorbis dependencies and the original x87 seek and position operations.
The length and position fixture covers wrapped signed denominators and three x87 precision modes without a native decoder.

Two existing core flush bodies now use readable C++ instead of assembly.
Their 138 original bytes add no recovered body count.
The owned-file check covers buffered writes, native commit, update-mode flags, input reset, and write and commit errors.
The pure modem allocator check covers every actual slot, exhaustion, unchanged bytes, and restored state.

Both current build configurations pass original-span, state-owner, native-import, ABI, and canonical-binding evidence.
The Debug checks, original-DLL gates, all six linked SafeSEH entries, and Release archive pass.
Native renderer and RTS startup, modem creation and destruction, Vorbis reads and seeks, and complete application integration remain unexecuted.
The complete game remains unrecovered.

The previous batch adds 41 original bodies with 4,596 original instruction bytes.
Graphics adds twelve lower descriptor I/O, locking, handle, and native error bodies.
Physics adds nine lower descriptor I/O, locking, handle, and native error bodies.
Networking adds eight frame parsing, CRC16, and transport-state bodies.
Core adds the actual bounded byte-search body used by that parser.
Menus adds eleven bodies for the missing mono PCM variant and its real thirteen-slot table.

The wave variant retains its actual factory selector, `0x1588` (5512), despite the existing descriptive label `5500`.
Its pure checks cover read and skip cycles, byte phase wrap, aliases, length, seek, and unrounded x87 position.
The parser checks cover real CRC vectors, escaping, corruption, capacity failure, fragmented input, counters, and last-complete-frame selection.
The byte-search check covers all byte values, four alignments, bounded tails, and zero counts.
Neither group supplies a fake table, allocator, communication provider, or native audio backend.

Two existing core writer bodies now use readable C++ instead of assembly.
They retain the original scratch extent, oversized translation chunk, partial-write accounting, append behavior, and error overrides.
The owned-file check covers chunk-boundary CRLF output, append mode, access-denied errors, invalid descriptors, and native handle cleanup.
This rewrite adds no recovered body count.

Current original-span, data, ABI, import, and archive-owner evidence checks pass.
The shared Debug checks, Release archive, original-DLL gates, and all six linked SafeSEH entries pass.
Native module I/O, startup producers, wave construction, and audio playback remain unexecuted or unresolved.
The full curve initializer checks remain compile-only through their canonical tables.
The complete game remains unrecovered.

The previous batch adds 33 original bodies with 3,017 original instruction bytes.
Graphics adds twelve native stream, flush, close, and lock bodies.
Physics adds fifteen native stream, pretermination, descriptor boundary, and error-access bodies.
Networking adds six identity reception, adapter, and framed or raw read bodies.
Both native stream groups retain their actual static tables, buffers, locks, and genuine lower I/O dependencies.
The original noncontiguous RTS pretermination tail remains part of its actual body.

The existing core classifier now uses readable C++ and retains the native two-word result's overlap with the mask argument.
The native converter check covers configured CP1252 and CP932 cases through actual Windows APIs.
It also covers direct table entries, packed characters, short-input errors, output guards, and restored shared state.
These checks do not prove complete locale initialization or concurrent locale behavior.

Two existing exponential callbacks now retain their original x87 operation and store order.
Their checks cover differing floating-point rounding modes, aliased output, unchanged input, and signaling-NaN status.
All ten repaired curve bodies pass the current-object precision check.
The full curve initializers remain compile-only through their canonical tables.

Current original-span, data, ABI, import, and archive-owner checks pass for all new groups.
The shared Debug checks, Release archive, original-DLL gates, and all six linked SafeSEH entries pass.
Native stream cleanup, identity reception, and framed or raw communication reads remain unexecuted.
Their genuine lower providers and parser dependencies remain unresolved.
The complete game remains unrecovered.

The previous batch adds 32 original bodies with 3,141 original instruction bytes.
Graphics adds twelve original error, string, and termination bodies.
Physics adds fourteen custom-memory release, coalescing, and default-callback bodies.
Networking adds six TAPI lifecycle and native completion-poll bodies.
The physics spans also contain six original alignment bytes, separate from the instruction count.

Two existing exponential-curve bodies now retain x87 comparisons, intermediate values, sign changes, sample calculations, and original store order.
The actual constant owners contain 44 exact bytes across all eight repaired curve bodies.
Both full curve-initialization checks remain compile-only through their canonical tables.
Native file, wave, and Vorbis dependencies remain genuine unresolved references.

The existing native handle-adoption body now uses readable C++ instead of assembly.
The scanner passes owned temporary-file and anonymous-pipe checks through actual recovered descriptor and stream helpers.
These checks cover CRLF lookahead, saved pipe bytes, Ctrl-Z, EOF, mode flags, and native invalid-handle errors.
The custom-memory check covers real size classification, default callbacks, guarded coalescing branches, and class-minus-one access.
The graphics string check covers alignment, high-bit bytes, zero padding, return pointers, and byte guards.

All current-object, original-span, data, and import evidence checks pass.
The shared Debug checks, Release archive, original-DLL gates, and all six linked SafeSEH entries pass.
Fatal paths, dialogs, process termination, configured custom-memory dispatch, and native TAPI completion remain unexecuted.
The complete game remains unrecovered.

The previous batch adds 53 original bodies with 6,409 original instruction bytes.
Core adds fourteen scanner, stream, locale, descriptor-read, and shift bodies.
Graphics adds twenty real compiled-state methods, defaults, and callbacks.
Physics adds seventeen RTS table, string, fatal, message, and exit bodies.
Networking adds two TAPI phase-service and answer bodies.

Five existing Bezier bodies now retain x87 precision with readable branch, callback, and loop control.
This repair adds no recovered body count.
The runtime check covers real callbacks across three x87 controls and three SSE rounding modes.
The full initializer check remains compile-only because its canonical table pulls unresolved decoder and native file dependencies.

The scanner check also calls the real Boolean input setter without a host scanf replacement.
The source retains legacy modifiers, original EOF rules, unchecked format behavior, and actual data owners.
All primary instruction and data checks pass.
The Debug behavior checks, Release archive, original-DLL import gate, and all six linked SafeSEH checks pass.

Non-C locale conversion, renderer deletion, fatal and exit paths, and virtual modem service remain unexecuted.
The native constructor and curve-initialization graphs remain unresolved, without substitute tables or providers.
The complete game remains unrecovered.

The previous batch adds 33 original bodies with 3,956 original instruction bytes.
Core adds ten power and special-case bodies.
Graphics adds fifteen OpenGL module, lifetime, pool, allocation, and seed bodies.
Physics adds three RTS constructor and manager-startup bodies.
Networking adds five teardown, status, phase, and lazy-API bodies.

The tire-wear caller now uses the recovered original power intrinsic, not the installed CRT implementation.
The power-to-curve check exposed an SSE rounding fault in the previous C++ evaluator.
The repaired evaluator retains x87 precision and status masks with readable branch and callback control.
This repair adds no recovered function count.

The checks cover finite and special powers, restored floating-point state, real curve callbacks, and raw plateau copies.
They also cover actual cached API failures, status-output preservation, OpenGL seed selection, guarded initialization, and reference-count branches.
The primary data and instruction checks pass for all four areas.
Both focused executables pass the original-DLL import gate and the six linked SafeSEH checks.

The constructor check remains compile-only because its actual table and lifecycle graph contain 31 unresolved dependencies.
OpenGL table and callback targets remain genuine unresolved dependencies, without a substitute backend.
Native module binding, profile construction, TAPI teardown, unmasked power errors, and complete curve initialization remain unchecked.

An earlier batch adds 36 original bodies with 2,106 original instruction bytes.
Graphics adds 26 renderer and Boolean-profile bodies.
Physics adds three RTS locale and bounded-string bodies.
Networking adds seven TAPI dispatcher and handle-release bodies.

The source retains actual constructor imports, readonly table targets, cache words, packed fields, and failure paths.
The task flag retains one real data owner, separate from the incomplete game-entry code.
Small checks cover raw Boolean values, renderer-copy limits, bounded strings, and cached API failures.
The checks do not supply fake providers or run native profile constructors, locale calls, or handle release.
The private evidence checks cover 750 graphics bytes, 920 native CRT bytes, and 436 networking bytes.
Compiler-generated exception cleanup retains the original catch-all allocation behavior, without an instruction-identity claim.

An earlier batch adds 68 original bodies with 5,064 original instruction bytes.
Core adds nine curve-math bodies.
Menus adds 48 curve methods, callbacks, and cache producers.
Networking adds eight modem setup, rollback, rate, phase, and transfer-window bodies.
Physics adds three native allocation, thread-initialization, and callback bodies.

Five existing startup-video bodies now use readable C++, without another function count.
The new source retains real callees, original failure paths, and original data owners.
Small x87 blocks preserve hardware rounding, NaN loads, integer conversion, and reserved exception flags.
Native allocation uses compiler-generated exception cleanup.
Neither implementation claims identity with the original compiler's instruction or exception-table output.

Static checks cover 196 curve-table bytes, 362 math-data bytes, 124 native allocation-data bytes, and the actual modem data and imports.
The curve definitions retain 49 original pointer words.
Their known prefixes do not prove a maximum virtual capacity.
The original curve base is exactly `2.7182818286`, not the usual value of e.
The typed power bridge retains the real floating-point stack order and now calls the recovered original kernel.

The focused check covers real callbacks, linear interpolation, nine modf result pairs, raw NaN classification, and control restoration.
It also covers native partial initialization, a null allocation callback, modem phase, wrapping transfer arithmetic, and video pacing.
No fake provider supplies native behavior.
Both focused executables pass the original-DLL import gate.
All six actual recovered handlers remain in the linked SafeSEH table.

Slow-mode power errors, native file access, allocation, exception paths, complete curve initialization, and playback remain unexecuted.
Extended-precision equivalence of the C++ curve arithmetic remains unproven.
The full game and its startup graph remain unrecovered.

The previous readable batch added 100 complete bodies in readable C++.
Core adds 78 season lifetime and string-profile methods.
Physics adds ten native CRT selector dependencies with recovered names.
Menus adds nine bank, sample, decoder, and resource readers.
Networking adds three TAPI callback, dispatch, and state bodies.

The source retains original branches, packed fields, call targets, and failure paths.
Current C++ objects are not claimed to match original instruction bytes.
Original instruction exports and address evidence remain in `.local`.
The new season tables retain readonly storage and 41 actual table or startup targets.
No replacement native callbacks, profile constructors, or decoders supply missing behavior.

Three small checks cover selective season field writes, actual-record TAPI state changes, and the audio constructor's signed count guard.
Neither focused executable imports the original game DLLs.
All six recovered exception handlers remain in the linked SafeSEH table.
Native startup, profile registration, audio, file access, and TAPI dispatch remain unexecuted.
Earlier recovered assembly remains in the baseline; this batch adds none.

The preceding exact-instruction batch added twenty-three complete startup bodies across core logic, graphics, physics, and menus.
Their primary Debug objects match 5904 original code, embedded-table, and padding bytes with 405 relocated targets.
Four uncounted native import bridges retain 24 original bytes and four exact targets.
The season initializer retains its actual 64-event and eight-session bounds, without replacement profile constructors.
The audio sources retain the actual five-bank and engine-bank producers, loader, and cleanup order.
The video sources retain the full original loop, frame, pacing, window procedure, and paint bodies.
The native copy routine includes all 157 bytes that the initial Ghidra function extent omitted.
Its two suspicious indexed bases remain unchanged and unexecuted, not redirected to different tables.
The pointer fixture checks only the actual sixteen-byte setter, without native file access.
Both focused executables exclude Bink and the other original game DLL imports.

The original variadic formatter now supports the recovered game and networking callers.
Twenty-one output cases check the actual integer, string, wide-character, pointer, count, and floating-point paths.
The fixture runs the real float-entry installer and two assignment cases, then restores its state.
The application error formatter also uses that recovered body, without a process launch or host formatter.
All six recovered core, renderer, and native RTS handlers appear in the actual linked SafeSEH table.

The full numeric parser and fixed/exponential formatter chain now run in the focused fixture.
Eight parsed values retain exact result bits and end pointers. Ten formatted outputs match their expected text.
The parser retains all twelve private branch targets, without a host parser or formatter.
The address fixture calls the actual decoder and lookup, with native byte-order conversions but no socket calls.
The renderer string fixture retains the genuine shared return and private substring tail entry.

Twelve additional socket import bridges now bind to actual Windows providers, without another recovered-body count.
Two corrected socket declarations retain the original import ordinals and caller argument counts.
Two native compatibility wrappers retain their original module, rather than direct WinSock2 substitutions.
The adapter lookup also retains its original Boolean result in AL, without a return adapter.

The numeric fixture checks rounding, output construction, and five basic binary conversions.
The socket fixture checks the actual queue and address matcher without native network calls.
The renderer fixture checks the actual lock table and null-handler dispatcher without heap allocation.

The checks cover synthetic inputs and independent recovered behavior.
The model fixture calls the actual damage-update chain, without a substitute model-total function.
The tree fixture uses recovered rotations, removal, and balancing code without an allocator mock.
The argument fixture checks the original Windows entry loop without starting a window or process.
The category fixture calls the actual native table entries and preserves 32-bit arithmetic overflow.
The network fixture checks context iteration, fallback selection, message text, and both task-rate branches.
The model initializer fixture checks all written and untouched bytes across both 48-record arrays.
The classification fixture calls the real damage chain and covers packed flags, thresholds, and unordered floating-point comparisons.
The BFF fixture covers original node initialization, partial glyph initialization, and key comparisons.
The task fixture covers atomic signal acquisition, release, and 32-bit overflow.
The clock fixture covers the original x87 integer conversion and CPU sample selection.
The font fixture covers the original default-character fallback without a replacement glyph.
The network fixture covers configuration limits and all 44 contiguous context records.
The physics input fixture calls the actual condition and damage-update chain.
Its snapshot checks cover all 104 bytes, the interrupt counter, and context mask restoration.
The thread fixture covers actual critical-section initialization, rotation, wrap, and cleanup without workers.
The font metric fixture uses the original x87 conversion and glyph lookup without a replacement renderer.
The BMP pixel fixture covers all channel values across seven formats, strides, and adjacent memory.
The network query and parser fixtures cover counter wrap and original parsing edge cases without network calls.
The model fixture covers both iterators and the original lap-state bounds.
The view fixture checks every initialized byte, adjacent guards, and the original return widths.
The feedback fixture checks the actual reset and rate clamp without running worker threads.
The protocol fixture checks packed state fields, counter wrap, and packet-count bits without a socket replacement.
The view fixture covers resource-list rotation and missing registry removal without replacement virtual methods.
The packet fixture covers every 16-bit header value, size limits, and the shared background signal.
The coefficient fixture checks all 144 metadata records and their original values with an independent content hash.
The existing physics methods now read and write the actual relocated coefficient table.
The copy fixture covers four byte alignments, lengths and terminators through 64, zero padding, and adjacent guards.
The vertical font fixture covers signed maxima, full-width default metrics, character fallback, and unsigned byte conversion.
The transfer fixture covers real fragment receive, buffered flush, completion, cancellation, progress, rewind, and latency without replacement sockets.
The profile dependency fixture checks exact category and pit-lane metadata and initial state without native profile calls.
The string fixture covers byte alignments, overlapping patterns, high bytes, empty patterns, and all 256 character values.
The font draw objects match all 443 original instruction bytes except ten checked call relocations.
The wave fixture checks actual buffer primitives and a Windows memory stream without game DLL imports.
The wave primitives match 114 instruction bytes. The factory and compressed helper match 814 bytes with 29 checked call targets.
The vertex fixture checks direct coordinate, count, normalization, name, and no-op methods without replacement virtual objects.
The pit-lane fixture checks the actual selector, record writer, active-model iterator, and fallback methods with shared recovered state.
The adapter fixture checks address formatting and parser round trips without network discovery calls.
The locale fixture checks the original 257-entry table, shared initial state, and complete length helper.
The resource and network callers now use the canonical core locale state and original exit-registration body.
The lock fixture checks all 48 initial pointers, actual static initialization, and recursive unlock behavior.
The voice fixture checks actual scale handling and pool allocation without replacement dispatch tables.
The five voice bodies match 329 instruction bytes and 17 checked relocation targets.
The triangle fixture checks names, empty visitors, and repeated-index rejection without a replacement callback.
All 547 triangle instructions have static comparison evidence.
The IPv4 fixture checks exact initial hostname storage, timeout, discovery flags, and the six-address result layout.
Live hostname lookup, registry discovery, and their original thread-start dependency remain unexecuted.
The original registry path has no record-capacity guard. Its existing storage risk remains documented, not repaired.
The exit-table fixture checks ordered callbacks, null entries, and empty or reversed ranges.
The 165-byte original exit finalizer matches with all 18 relocations checked.
The handle fixture checks sentinel values, actual Windows event-handle closure, and the original null-handle failure.
The voice pool fixture checks every link, exhaustion, and release rotation in the actual 1536-entry pool.
The voice primitive fixture checks original return widths and exact cursor-reset writes.
The shape fixture calls only the original name getters, without native object or archive replacements.
The track fixture checks the actual refresh flag and track-length getters with restored shared state.
The full pit-lane refresh and track-frame calculation retain static instruction evidence, not runtime-equivalence claims.
The thread fixture checks all initialized and untouched bytes in the original 116-byte record and the exact default action table.
The original thread entry retains its structured exception path. No worker or TLS allocation path ran.
TLS means the original thread-local storage used by Windows.
The stream fixture checks the actual zero-initialized table pointer and count, without replacement stream storage.
Stream writes, commits, closes, and active stream cleanup remain unexecuted through genuine unresolved dependencies.
The heap fixture checks original initial metadata and new-handler argument and result behavior with synthetic input.
The original memory-fill body matches all 88 instruction bytes. Its fixture checks byte values, alignments, lengths, and guards.
The mono processing fixture checks original sample conversion, phase, reads, skips, looping, seek, and position without native runtime imports.
All six mono processing and clone bodies match 760 bytes with four checked call and table relocations.
The coordinate fixture checks exact noise data and real surface branches, plus map reset and population with geometry refresh disabled.
The appearance fixture calls only the original name getter. Archive callbacks and native graph paths remain unexecuted.
The exception fixture checks actual action-table lookup, missing codes, and the original zero-count branch without handler execution.
The small-heap fixture uses Windows-owned heap and virtual memory, without replacement allocator providers.
It checks 17 regions, header growth, group links, page tags, ownership lookup, and restored shared state.
The signed-division body matches all 170 original bytes. Its fixture checks signed boundary values and the original overflow result.
The compressed-wave fixture checks exact initialization writes, position, close, and the original one-byte return body.
The nine compressed-wave bodies match 717 bytes with checked call, callback, and pool targets.
Native Vorbis decoding remains unresolved and unexecuted.
The texture fixture calls the original name getter. Native archive, image, cache, and loader paths remain unexecuted.
The track fixture checks all four rounding modes and restores the floating-point control word and stack value.
Full track allocation, initialization, and teardown retain static evidence, not runtime-equivalence claims.
The session fixture checks exact release and close-flag writes in the actual last context row, then restores that row.
Native queue initialization, transfer reset, acquisition, and socket workers remain unexecuted.
The allocator fixture covers 2,041 real small-block allocations across multiple regions, all supported request sizes, payloads, tags, alignment, and allocation counts.
The allocator matches 777 original bytes except nine checked relocations to actual recovered calls and shared state.
The old-heap fixture checks the original circular header, all 1,024 page records, cursor, and rejected-address outputs.
The old ownership query matches 87 bytes except one checked header relocation.
Its initial header and cursor match all 8,228 bytes except five checked relocated pointers.
The bounded comparator matches all 56 bytes and covers every unsigned byte pair, null zero-bound inputs, terminators, and bounded nonterminated arrays.
The cache fixture calls the actual key construction, key copy, comparison, end, and lookup bodies.
It retains original same-pointer behavior and full-width nonterminated names, without a replacement allocator or cache implementation.
All 358 instructions across the ten cache and image bodies have full-span static comparison evidence.
The material fixture covers all twenty-four original mapping entries, out-of-domain inputs, and floating-point stack and control preservation.
The six polynomial and boundary builders retain all original x87 instruction bytes, including nine self-add encodings.
The protected-pool fixture checks actual zero-initialized metadata and the exact backing extent, without replacement cells.
Protected-context relocation, timestamp refill, and original native lock paths remain unexecuted.
The mono PCM allocation and lifetime chain adds six bodies with 182 matching bytes and ten checked relocation targets.
The existing real-pool fixture now exercises both mono allocation and return bodies, exhaustion, and release rotation.
The length fixture checks null input, loop flags, signed sizes, and unchanged voice and reference fields.
The constructor, destructor, and disposal paths remain unexecuted.
The overlap-move body matches all 821 instruction and embedded-table bytes except 46 checked code and table relocations.
Its fixture covers 66,564 alignment, overlap, separation, and length cases, adjacent bytes, return values, and direction-flag restoration.
The mode-three release body matches all 809 bytes except 23 checked shared-state, Windows import, and recovered-call relocations.
The real region fixture now releases all 2,041 allocations in a fixed permuted order and checks retained live payloads.
It checks coalescing masks, repeated-free rejection, native decommit and reservation release, header removal, and the last deferred group.
The final-character search matches all 39 bytes and checks repeated matches, high bytes, empty input, terminators, alignments, and flag restoration.
The six image-path bodies retain comparison evidence for all 634 original instructions. Their native runtime paths remain unexecuted.
The four remaining field and curve bodies retain full-span evidence for all original instructions and x87 bytes.
All nine field builders now have complete source bodies, without a replacement geometry library or synthetic track records.
The protected-pool fixture uses and restores the actual backing region and pool object.
It checks original minimum-size rejection, partial-cell tails, busy buckets, 1,521-cell exhaustion, returns, and reuse.
All four pool-provider bodies match 774 bytes except 21 checked relocated targets. Their lazy timestamp path remains unexecuted.
The five mono PCM clone and playback methods match 575 bytes except four checked relocated targets.
The playback fixture checks sample conversion, reads, skips, looping, seeks, position, null input, and adjacent guards.
Cloning and the original looping-empty skip division-by-zero path remain unexecuted.
The six mode-two heap providers match all 1,485 original bytes except 43 checked relocations and field addends.
The real-memory fixture covers 2,200 allocations, every supported unit count, bitmap tags, page bounds, payload retention, trimming, and region release.
It preserves the original zero-length fill call and checks the original empty-page counter wrap during a complete trim.
Both small-block allocation, ownership, and release chains now have complete source bodies, without host allocator replacements.
The three surface-validator bodies retain all 124 original instructions and the actual three-entry parse table.
They share the existing rejection callback without a duplicate body count. Native parser, reader, and seek paths remain unexecuted.
The nine segment-link bodies retain comparison evidence for all 1,813 instructions, including exact bytes for 1,201 x87 instructions.
Every direct call and absolute data symbol resolves to its actual original owner in the static comparison.
The scalar fixture checks normalization, parallel lines, intersections, inclusive segment endpoints, outside-range rejection, and floating-point state preservation.
Full bounds, edge-plane, link allocation, and initialized geometry paths remain unexecuted.
The six protected-context lifecycle bodies match 1,121 bytes except fifty checked relocated targets.
The XOR fixture checks aligned and unaligned buffers, lengths, guards, in-place results, and zero-length null inputs.
The actual context producer, teardown, exit registration, and native critical-section lifecycle remain unexecuted.
The six 16-bit mono PCM construction and lifetime bodies match 192 bytes except ten checked relocated targets.
The source retains the actual thirteen-entry format table and the shared original voice pool.
The length fixture checks odd, negative, extreme, null, and looping inputs with the original division toward zero.
The real-pool fixture now checks allocation, exhaustion, returns, and rotation through all three recovered format providers.
The 16-bit constructor, cleanup, and remaining playback methods remain unexecuted.
The four image-lifetime bodies retain all 161 instructions across 481 bytes and the proven one-entry image table.
The cache fixture also checks the actual independent cache-end body.
The eleven session and queue callers match 1,148 instruction bytes and 74 checked relocated targets.
Their fixture checks the two actual backing regions and socket getter across all 44 existing contexts.
The two heap-threshold bodies match 224 bytes and eleven checked import, call, and state targets.
The fixture covers actual linker-version bytes, limits, rounding, unsigned wrap, invalid modes, and native provider initialization.
The three physics entries and nine shared x87 helpers retain 692 bytes, 209 instructions, and 39 x87 instructions.
The classifier fixture checks returned bits, the zero flag, a live x87 value, and the control word across eleven raw double patterns.
The x87 engines, math-error dispatcher, image cleanup, session startup, and native queue paths remain unexecuted.
The eight heap-startup, uppercase, and integer-parser bodies match 1,346 bytes and 47 checked relocated targets.
The stack-probe fixture checks twelve exact stack movements and the preserved register through actual native stack pages.
Both environment names and their alignment byte match all 45 compiled section bytes.
The five cache-startup and cleanup bodies retain 334 bytes and 106 instructions.
The initializer proves the actual twenty-byte cache owner and checks all five state words without replacement storage.
The five 16-bit mono methods match 627 instruction bytes and four checked relocated targets.
The playback fixture checks actual signed samples, output guards, cursor changes, skip counts, seek clamps, position, and loop behavior.
The original empty-loop division by zero remains unchanged and unexecuted.
The eleven math-error bodies retain the actual dispatcher, exception record, default handler, status, control, and mantissa operations.
Full-span comparison covers 1,861 bytes, 713 instructions, 94 x87 instructions, and 36 checked call or data targets.
Their primitive fixture checks control-word changes, smallest-subnormal decomposition, status clearing, and full x87 state restoration.
At that stage, exception raising, math-error callbacks, integer parsing, native locale conversion, and the full heap-startup chain remained unexecuted.
The initial startup link-only probe identified eight genuine missing locale, error-output, heap-resize, and stream dependencies.

The later recovery resolves all eight. That startup executable now links without original game DLL imports and remains unexecuted.
The actual owned-resource fixture runs heap startup, original thread-local initialization, nineteen parser cases, and all three heap resize modes.
It also runs the original square-root, cosine, and sine entries with real thread-local error storage.
The masked negative square root returns the original NaN and error 33 without raising an exception.

The fixture restores the full x87 state and error field. Unmasked exceptions and math-error callbacks remain unexecuted.
The ten heap and exception-support bodies match 3,393 code and table bytes with 127 checked relocated targets.
Four scope records match 48 metadata bytes and their exact private recovery entries.
The build disables incremental linking and code folding to preserve the original interior offsets.
Both recovered exception-handler addresses occur in the linked image's actual safe-handler table.

The fifteen stream and descriptor bodies match 1,566 bytes and 84 checked relocated targets.
Their real startup data includes twenty static stream records, the input buffer, and the original descriptor table.
All 640 stream bytes and both original buffer pointers match. Native descriptor allocation and I/O remain unexecuted.
The two native locale bodies retain 877 bytes, 316 instructions, and 37 checked relocated targets.

Their fixture runs native query, conversion, classification, truncation, failure, and sort-key paths with the actual API-probe state.
The five error-output and string bodies match 839 bytes and 38 checked relocated targets.
Their data preserves all eighteen error records, the adjacent old-heap header, and all 27 original strings.

The console fixture checks actual Windows pipe output for every original record, without a replacement writer.
The independent second move body now receives the same 66,564 overlap and alignment checks as the first body.
The eight graphics caller and reference bodies retain 763 bytes and 307 instructions.
The reference fixture covers actual nonterminal release, positive increments, overflow, guards, and untouched fields without replacement virtual methods.
The focused executables contain no original game DLL imports.

The runtime bindings passed a link-only check against local DLL exports.
That executable did not run. See [Runtime bindings](runtime.md).
The unresolved caller chains have compile and instruction evidence, with no replacement runtime checks.
The power caller now uses the recovered original kernel instead of the installed runtime.
They do not prove complete game compatibility.

The latest heap teardown body matches 168 bytes and thirteen checked state or import targets.
The fixture runs all three heap modes and proves native heap destruction and release of four owned reservations.
The actual exit array also grows through 130 registrations, with all entries retained and the original null-registration result.
The five descriptor startup bodies match 1,110 bytes and 51 checked targets.
Their native fixture runs real startup, file adoption, binary write, commit, seek, close, file deletion, and descriptor cleanup.
It restores all changed shared state and releases its owned resources.

The four random-number bodies match 245 bytes, 74 instructions, and fifteen checked targets.
Physics and networking now share their original seed state and canonical entries.
The five surface population bodies match 2,016 bytes, 580 instructions, and 104 checked targets.
The fixture checks real random-number results, empty population, recursive sample construction, stride, clamp, and full x87 state restoration.
The four view registration bodies match 438 bytes and five checked direct targets.
Their fixture checks duplicate and capacity guards without virtual callbacks.

The eight OpenGL texture bodies recover the actual renderer slots, cache lookup, and original key lifetime chain.
They match all 1,080 bytes with 59 checked relocated targets.
Two uncounted import bridges retain twelve original jump bytes and two checked import targets.
Native texture creation, GPU calls, full surface population, and view registration callbacks remain unexecuted.
The full game remains incomplete.

The latest process entry and three startup helpers match 433 bytes and 41 checked relocated targets.
Their data retains all seven loader-zero fields, the actual optional initializer, and the complete twelve-byte entry scope.
The entry includes its original private handler, not only the shorter Ghidra function span.
Argument, environment, multibyte, math, and initializer-table dependencies remain unresolved.
The full entry does not run during the checks.

Eight more OpenGL cache bodies match 840 bytes, 300 instructions, and fourteen checked targets.
They retain the actual red-black insertion, key copy and comparison, node allocation, and exact debug label.
The real locale comparison, allocator singleton, texture constructor, and GPU dependencies remain unresolved or unexecuted.
Three track allocation and startup bodies match 278 bytes, 89 instructions, and thirty checked targets.
They retain the actual rollback order and callback address, without a replacement scene or allocator.

Five socket lifecycle bodies match 448 bytes and 21 checked targets.
Their count fixture covers the original signed predicate and restores its shared state, without a socket or callback replacement.
Both new native import bridges retain their original six-byte jumps and add no body counts.
The native track callback export also passes a link-only probe, which remains unexecuted.
The shared Debug build, both focused executables, original-DLL import gate, and linked safe-handler table check pass.

The latest five core bodies match 360 bytes and 25 checked relocated targets.
The complete C initializer table matches 24 bytes and five exact function pointers.
The stream fixture runs actual startup inside the real heap and thread-local lifetime, checks all 512 entries, and restores its state.
The multiplication and timestamp fixtures check integer boundaries, wrap, and the actual native Windows time value.
Exception installation and the complete initializer walk remain unexecuted.

Five more renderer bodies match 471 bytes, 184 instructions, and 22 checked targets.
They retain original locale comparison, lazy allocator access, the actual one-byte callback, and exit registration.
Four menu geometry and creation bodies plus one renderer getter match 685 bytes and fifteen checked targets.
The rectangle fixture checks the exact `1.34` threshold, integer clamp, signed dimensions, untouched fields, and full x87 state restoration.
Native renderer callbacks and object creation remain unexecuted.

Four material-profile bodies match 1,232 bytes, 304 instructions, and 162 checked call or data targets.
Their metadata preserves 53 original strings, 47 pointer targets, and the original null description.
Their numeric data matches 248 bytes and reuses the existing tire state owners.
The 48 profile objects retain their actual loader-zero storage. Their original startup initializers remain unresolved.

The isolated fixture checks the actual record writer and both getters without a native profile parser or constructor replacement.
The native loader remains unexecuted.

Four environment and startup helpers match 543 bytes and 33 checked relocated targets.
Their new environment state matches twelve loader-zero bytes.
The real capture fixture covers both initial and cached native API selection, complete returned bytes, allocation ownership, and state restoration.
It does not print or save environment contents.
The later native fixture also covers the complete environment vector initialization.

Ten original material-profile initializers match 430 bytes, 100 instructions, and 68 data targets.
They retain all original field writes, array counts, and strides without host constructors or replacement callbacks.
Six renderer locale and exit-list callees match 379 bytes, 135 instructions, and thirty checked targets.
Their three actual Windows import names also match.
Their native global and heap dependencies remain unresolved or unexecuted.

Two protected-value callees match 1110 original bytes and 82 checked targets.
The native fixture covers float storage, all three cell relocations, checksum repair, complete pool exhaustion, and state restoration.
It uses the recovered context producer and actual Windows locks, without sockets or replacement callbacks.
The existing CPU-counter binding and two state definitions now occupy separate source files.
These separations prevent unrelated original DLL imports and add no recovered-body count.
Both Debug checks passed the import gate and runtime checks after these changes.
The linked PE safe-handler table retains the actual recovered core handlers.

Five multibyte initialization bodies match 984 bytes and 61 targets.
Their original data matches 244 initialized bytes and 545 loader-zero bytes, including the existing ready flag.
The native fixture covers code-page selection, locale selection, reset, actual initialization, repeated initialization, and state restoration.

Thirty material-profile startup, registration, and destructor bodies match 356 bytes, 100 instructions, and sixty targets.
The original forty-byte startup-table fragment also matches.
Their actual native profile destructor remains unexecuted.

Three renderer text bodies match 917 bytes and 37 targets, including all private exception fragments.
Their original scope metadata matches 36 bytes and six function-pointer addends.
The bounded text-length fixture passes 39 assertions.
The later renderer recovery supplies their original exception-dispatch dependency and native text-state owners.
Both text wrappers now pass native-path checks without a replacement handler or cache preset.

Four socket-pool bodies match 191 bytes and twelve targets.
The fixture covers all 42 actual slots, exhaustion, activity predicates, and both release guards without native socket access.
The unchanged socket service state now resides in a separate source file to avoid unrelated original DLL imports.
Both Debug executables pass the import gate and focused checks, and the Release library builds.

Four argument startup bodies match 655 bytes and nineteen targets.
Their state matches 276 loader-zero bytes, including the existing command-line pointer.
The fixture covers seven parser cases, count-only and populated passes, character classification, actual native startup allocation, and state restoration.
The fixture does not print or save the command line or program path.

The renderer stack probe and memory fill match all 135 bytes without relocation masking.
The fill fixture covers 33795 inputs, including alignment, all byte values, boundaries, return pointers, and adjacent bytes.
The stack probe remains unexecuted because it uses the original EAX-sized calling convention.

Three menu registry cleanup bodies match 326 bytes and fifteen targets.
They retain the original unchecked array shift and apparent duplicate-free hazard.
Their native allocator dependency and cleanup paths remain unexecuted.

Three socket factory and availability bodies match 514 bytes and sixteen targets.
The actual dispatch table matches eighty bytes and all twenty original targets.
The later leaf and tick recovery supplies all twenty table target bodies, without replacement callbacks.
Receive, polling, queue, and formatting dependencies remain unresolved.
The availability fixture covers actual flags and signed count extremes without discovery, workers, or socket access.
The complete factory remains unexecuted.

Ten math startup and control-word bodies match 567 bytes and 28 targets.
Their data matches 59 initialized bytes, 24 static pointer bytes with six targets, and four loader-zero bytes.
The fixture covers every sixteen-bit control word, normalized encoding, twelve hardware control updates, native processor features, and the original division probe.
It preserves the complete x87 state and leaves hardware exceptions masked.
The later recovery supplies all five installed float-entry bodies and five immediate callers.
Their numeric conversion backends remain unresolved, and the full initializer remains unexecuted.

The actual environment vector initializer now runs after the recovered multibyte initialization.
The fixture checks all retained native strings, skipped drive-directory records, final null pointers, allocation ownership, and state restoration.
No environment contents appear in output or saved evidence.

Five renderer exception bodies match 383 bytes and ten code targets, with a separate six-byte native bridge.
Their original jump record matches sixteen bytes, and their actual native unwind import name also matches.
The PE safe-handler table contains all four original core and renderer handler addresses.
The pure guard fixture covers 32 SDK exception records without native unwinding or replacement frames.
Full exception dispatch and native unwinding remain unexecuted.

Twelve socket dispatch leaves match 428 bytes and two references to the existing four-byte float constant.
The fixture covers all 42 actual records, header negotiation, signed cooldown limits, capacities, intervals, and buffer addresses without native socket access.
The later recovery supplies both original communication ticks, without native network execution.

Five native RTS profile bodies match 1338 bytes, 463 instructions, and 66 targets.
Their original tables match 48 readonly bytes and twelve targets.
Their state matches 139 initialized string bytes and nineteen loader-zero bytes, without host initialization callbacks.
The source reuses the actual packed profile layout, but its allocator and tree dependencies remain unresolved.
The native lifecycle and registration paths remain unexecuted.

Ten float-entry bodies match 754 bytes and 26 targets, with the original one-byte decimal separator.
The converter retains its five actual stack arguments, despite the misleading six-argument Ghidra library match.
The fixture covers eight trimming cases, five decimal insertion cases, seven sign comparisons, buffer guards, and full x87 state restoration.
Full numeric conversion and assignment still require genuine unresolved digit, rounding, output, and extended-conversion backends.

Nine view-object disposal and dispatch bodies match 256 bytes and five targets.
Their actual virtual table remains unresolved, without guessed capacity or callback entries.
The virtual and destruction paths remain unexecuted.

Five socket tick and sender bodies match 752 bytes and 34 targets.
Their data matches 74 initialized bytes, eighty queue bytes, and four existing counter bytes.
The actual queue producer proves four twenty-byte entries, not a capacity inferred from adjacent storage.
The token fixture covers all 42 actual objects and canonical port flags and values without network activity.
The native datagram bridge matches the original six-byte jump and native symbol, without a body-count increase.
The ticks and sender remain unexecuted.

Four renderer text-state owners match sixteen actual loader-zero bytes, without new body counts.
Seven native wrapper calls cover initial and cached classification, lowercase output and query, sort-key output and query, and a small-buffer failure.
Native Windows outputs, adjacent bytes, the exception-frame chain, caches, thread locale, error values, and FX state pass their checks.
Both Debug executables pass their import gates and focused checks, and the Release library builds.
Full native unwinding, GPU work, and complete game startup remain unexecuted.

The next checkpoint adds 42 original bodies across 5653 instruction bytes.
Eight core input bodies cover 1366 bytes, including enumeration, native configuration, saved-state polling, and masked axis output.
The exact device GUID adds sixteen bytes; context storage and the complete joystick format remain unresolved.
Three renderer bodies cover 1648 code bytes, including both complete realloc unwind entries and a distinct copy body.
The actual realloc scope owner contains twenty-four bytes and two true unwind-entry pointers.
The renderer copy retains its thirty original table targets without counting inline data or padding as code.

Eighteen native RTS bodies cover 1518 bytes and connect all five real conversion-vector providers.
Five complete data owners add 66 bytes, including actual IEEE descriptors and the exponent template.
At this checkpoint, the numeric backend graph remained unresolved, and its original move target remained unchanged and unexecuted.
Four networking bodies cover 310 bytes and retain real TAPI loader, cache, export, and argument contracts.
Their eight complete data owners add 81 bytes.
Nine menu bodies cover 811 bytes and retain native audio dispatch, listener ordering, creation, rate limits, and volume conversion.

Current Debug and Release archives build, and the recovered owners occur once in each archive.
The gated Debug recovery and pixel checks pass, including guarded axis output, renderer copy, zero cropping, and volume cases.
All six actual linked SafeSEH entries pass.
Native input, heap, numeric formatter, modem, DirectSound, COM, and complete startup paths remain unexecuted.
Release runtime equivalence and a linked game executable remain unproven.
Ponytail kept each area in a small source commit and added only focused leaf checks.
The complete game remains unrecovered.

The next checkpoint adds 60 original bodies across 5702 instruction bytes.
Fifteen core bodies cover 868 bytes and supply context lifetime, driver requests, buttons, and effect control.
The original constructor, disposer, final device fields, and two WinMM records prove the complete 4924-byte loader-zero context.
Both context virtual tables and the full joystick format remain genuine unresolved dependencies.
The guarded button check covers 2520 cases without native input or effects.

Three renderer bodies cover 766 bytes and supply native allocation size plus descriptor initialization and destruction.
The exact 238-byte size frame includes both complete unwind entries and its real 24-byte scope owner.
The descriptor paths retain actual startup buffers, handle selectors, partial allocation, field widths, and all 64 existing block slots.
Native startup and heap paths remain unexecuted.

Ten native RTS bodies cover 1085 bytes and close both binary conversion backends with their actual carry, rounding, and shift providers.
They reuse the original complete IEEE descriptors and add no data or import.
Independent literal-bit checks cover twelve extension patterns, thirty-four packed outputs, guards, and helper operations.
At this checkpoint, decimal formatting and parsing remained unresolved, and the original move remained unchanged and unexecuted.

Thirteen networking bodies cover 1656 bytes and connect actual hardware enumeration, capability production, readers, builders, and two TAPI wrappers.
Seven complete data owners add 67 bytes.
Raw stack review corrected the extension, string-format, and provider-subrecord offsets before any native execution.
The native result, line output, and saved handle retain their actual frame locations and reload order.
The device-table capacity remains unresolved, without an inferred array or replacement provider.

Nineteen menu bodies cover 1327 bytes and close buffer allocation, construction, native open, lifetime, pool startup, and listener transformation.
The original producer proves a 5076-byte pool with 64 packed 79-byte entries and a reserved tail sentinel.
Three complete nineteen-slot tables retain all 57 actual targets, including unresolved methods and real pure-call entries.
The exact vector kernel retains all 121 bytes and its alias-sensitive x87 behavior.
The real five-byte binding thunk adds zero bodies.
Menu owners total 5324 data bytes, including the pool, pointer, tables, and identifier.

Current Debug and Release archive and object proofs pass across all five areas.
Every recovered body has one current archive owner, including helpers that Release inlines.
The final Debug recovery and pixel checks pass after their original-DLL import gates.
The audio checks cover real pool exhaustion, tail returns, guarded word clearing, and nine vector calls across three x87 precision settings.
All six actual linked SafeSEH entries pass.
These checks do not run original binaries or native constructor, hardware, heap, input, modem, or audio graphs.

Ponytail kept the changes in small source commits and used only focused checks for closed functions.
Volatile writes retain original constructor field widths without forced no-inlining annotations.
Simple-English keeps the evidence notes short and states the remaining native boundaries.
Release runtime equivalence and the complete game executable remain unproven.

## Native dependency checkpoint

This checkpoint adds thirty original bodies and 1595 instruction bytes.
The total is 1968, with five pure tail-jump entries excluded from the new body count.
The new complete data owners cover 1040 original bytes.

Core supplies all 44 joystick object records, the actual descriptor, and eight complete GUID owners.
These ten owners cover 856 data bytes and add no function count.
Graphics adds three environment startup bodies, five real state owners, and both original guard reads.
Physics adds four decimal word helpers with their original carry, alias, narrow-access, and normalization behavior.
Networking adds nine timing, record, and profile startup bodies, plus 152 full data bytes.
Menus adds fourteen voice, scalar, and leaf bodies, including three original x87 kernels and twelve constant bytes.

Current Debug and Release object and archive proofs pass.
The shared Debug recovery and pixel checks pass after the original-DLL import gates.
All six actual linked SafeSEH entries pass.
The focused checks preserve actual storage and full x87 state without native input, modem, profile, or audio services.
The five source commits and one integration commit remain local.

Ponytail keeps each change within its actual dependency and avoids replacement providers.
Simple-English keeps the evidence notes short and states the native boundaries.
The remaining decimal backends, renderer codepage provider, input virtual tables, and complete game executable remain recovery work.
Release runtime equivalence and native hardware behavior remain unchecked.

## Codepage, scaling, sample, and discovery checkpoint

This checkpoint adds twenty actual bodies and 4367 original instruction bytes.
The new complete data owners cover 2509 original bytes.
The source total is 1988. No supporting producer export or private helper increases that count.

Graphics adds five codepage bodies and all 785 writable data bytes from their actual native owners.
Physics adds the integer multiplier, decimal scaler, and both complete 29-record power tables.
Menus adds six spatial and restore methods, with their real SDK slots and x87 operations.
Core adds the actual sample-update dependency of the remaining calibration entry, with readable integer branches and small x87 sections.
Networking adds six discovery tick, metadata, and address-decoder bodies and twenty proven data owners.

Current Debug and Release static, data, calling-convention, and archive checks pass across all five areas.
The Debug recovery and pixel checks pass after the original-DLL import checks.
All six actual linked SafeSEH entries pass.
The focused checks use only actual closed functions and restore the changed state.
They include 1200 axis cases across three x87 precision settings and all reachable decimal table records.

Ponytail keeps each native dependency in a small source change without substitute providers.
Simple-English keeps the recovery notes short and records the precision-dependent threshold outcome.
The full axis calibration, decimal formatter and parser, buffer processing, and remaining renderer interfaces still need recovery.
Native input, codepage, discovery, queue, and spatial graphs remain unexecuted.
Release runtime equivalence and the complete game executable remain unproven.

## Calibration, arguments, and native numeric closure

This checkpoint adds fourteen actual bodies and 4862 original instruction bytes.
Nineteen complete data owners add 5215 original bytes.
The source total is now 2002. This count excludes supporting exports, private helpers, and pure jump glue.

Core adds the actual calibration entry and two-percent margin, with its real sample-update and conversion dependencies.
Its complete kernel matches all original bytes after 47 actual operand relocations.
Graphics adds the renderer argument builder and parser, including the original count-only multibyte discrepancy.
Physics closes both actual decimal providers and retains their native digit, rollback, and narrow-output rules.
Networking adds discovery startup, socket production, cleanup, and all producer-proven queue backing storage.
Menus adds native audio processing and the actual voice-query dispatch.

Current Debug and Release body, data, calling-convention, and archive checks pass across all five areas.
The shared Debug recovery and pixel checks pass after the original-DLL import checks.
All six actual linked SafeSEH entries pass.
The focused checks include 432 calibration cases, twenty literal argument records, 109 decimal-provider calls, and native-free discovery guards.
All changed fixture state returns to its saved value.

Ponytail keeps the changes within real dependency boundaries and adds no substitute providers.
Simple-English keeps the notes short and records the remaining unchecked paths.
This checkpoint left input virtual tables, renderer initializer tables, discovery configuration, and the audio update graph as recovery work.
At this checkpoint, the move-dependent formatting graph, native input and hardware services, and native playback remained unexecuted.
Release runtime equivalence and the complete game executable remain unproven.

The previous checkpoint adds sixteen original bodies with 1778 original instruction bytes.
Twenty-two complete data owners add 555 original bytes.
Two core deleting destructors bind both complete one-entry input tables to their actual targets.
The renderer adds its real CRT dispatcher and four initializer and termination bodies.
This checkpoint left its full initializer tables and FP callback unresolved, without clipped owners or substitute callbacks.

Physics replaces the existing move assembly with its own readable implementation, without adding another counted move body.
The full range proof corrects the earlier unsafe-index classification.
Negative indices reach the actual tables through the original biased bases and 32-bit address wrap.
Two additional bodies supply extended-number packing and the actual string-conversion wrapper.
The closed buffer check covers 449 moves, thirteen packed outputs, twenty parser calls, and 39 full formatter calls.

Networking adds six configuration, hostname, and port-profile lifetime bodies.
The actual text producer proves the complete 128-byte target buffer, and the existing integer-profile class supplies its original table.
The empty-target fixture covers eleven literal floating-point cases and five port overrides without DNS, sockets, or native profile construction.
Menus adds the complete audio update, including fade, scalar caches, spatial callbacks, processing, and muting.
Its original initializer and final entry write prove the complete 64-entry channel table.

Current Debug and Release body, data, calling-convention, and archive proofs pass across all five areas.
The shared Debug recovery and pixel checks pass after their original-DLL import checks.
All six actual linked SafeSEH entries pass, and both archive builds pass.
The focused checks restore all changed state and add no native callback substitutes.

Ponytail keeps the changes focused on actual dependencies, and simple-English keeps the evidence notes short.
Native startup, allocation, input, DNS, profile construction, and audio callbacks remain unexecuted.
Nonstandard direction-flag states, mid-copy faults, invalid pointers, concurrent mutation, and Release runtime equivalence remain unchecked.
The complete game executable remains unrecovered. No original executable or DLL ran, and no original assets left the workspace.

The preceding checkpoint adds 44 original bodies with 6396 original instruction bytes.
The count excludes a duplicate background-counter provider found during the next integration check.
Forty-two complete data owners add 1264 original bytes.
Core adds the actual foreground callback and state-exchange methods, including the complete 64-record registry and its thirteen-byte stride.
The other two main game callbacks and the foreground view storage remain unresolved.

Graphics adds ten actual FP startup, probe, callback, control, and mapping bodies.
The two small x87 kernels retain all 115 original bytes after their actual relocations.
The formatter targets and both complete initializer tables remain genuine unresolved boundaries.
The focused mapper check uses integer operations only and does not run a native FP probe or startup callback.

Physics adds the complete RTS scanner and fifteen actual input, locale, character, and integer providers.
The proof covers all sixteen bodies, 1494 instructions, 125 native address operands, and three complete data owners.
The fallback descriptor remains an unsized external boundary because its complete extent is unproven.
The implementation does not define its flags byte as a clipped object or supply a substitute provider.
The full scanner runtime remains unrun.

Networking adds both actual timing-profile startup and lifetime chains with their original float-class table and complete raw storage.
Menus adds the actual scalar and spatial voice updates, six exact scalar owners, and an evidence-backed listener-pointer correction.
The pan calculation uses transformed Y after the matrix output overwrites the earlier stack value.
The final proof checks those aliased operands, not only the floating-point opcode sequence.
The rotated-listener case covers the resulting nonzero pan path.

The focused registry check covers 129 actual calls and restores every registry byte.
The guarded voice check covers 24 calls across three x87 precision settings and restores all changed channel and x87 state.
Both Debug executables pass the original-DLL import checks, and all six actual SafeSEH entries remain present.
Debug and Release builds and the current body, data, ABI, dependency, and archive proofs pass across all five areas.

Ponytail keeps the changes within real dependency boundaries. Simple-English keeps the evidence and remaining limits explicit.
Native startup, probes, hardware interfaces, game callbacks, and the full game remain unexecuted.
Invalid pointers, arbitrary aliasing, concurrent mutation, exceptional math paths, and Release runtime equivalence remain unchecked.
No original executable or DLL ran, and no original assets or private extracts left the workspace.

## Prior integration checkpoint

Five recovery batches add 57 original bodies and 5318 original instruction bytes.
The owner audit removes four previously double-counted bodies and 161 duplicate instruction bytes.
The net change from the previous committed checkpoint is 53 unique bodies and 5157 instruction bytes.
The complete game remains unrecovered.

Core adds the complete background callback and seven task/control providers.
The callback retains five separate context reads and both calls to its first object provider.
Both native x87 control bodies match all 62 original bytes.
The server callback has a complete 672-byte export but still lacks source.
Its game state, record arrays, and session providers require further recovery.

Graphics adds all five formatter callbacks and their actual eighteen-body provider graph.
Two complete six-field descriptors replace the earlier partial scalar views.
Four genuine numeric backends remain unresolved.
The trim fixture runs only with ordinary buffers and restores the native decimal DWORD.

Physics adds the real exit-registration and heap-resize graph with all four complete exception funclets.
Both complete scope tables retain their real handler offsets and native consumers.
The full graph remains unrun.
The fallback descriptor still has no invented storage owner.

Networking adds the complete 128-character target-profile class, startup, lifetime, table, and 294-byte profile owner.
Seven buffer methods run without native profile construction or destruction.
Separate lifecycle source prevents their unresolved imports from entering that fixture.
Menus adds the actual audio-root bridge, registry, dispatcher, and cleanup graph.
Its producers prove three complete lists, eight complete nodes, and their shared descriptor.

The cross-module audit keeps one canonical provider for each of three repeated native addresses.
Graphics now reuses the physics vector normalizer and both readable core resource releases.
The core task-state code also reuses the existing networking background-counter read.
The release bodies branch on the captured wrapped decrement, without a second field read.
State-explicit series helpers no longer carry native entry addresses in their names.

After the descriptor migration and duplicate-scalar removal, twelve net data owners add 677 original bytes.
Ponytail keeps each change within its actual dependency graph.
Simple-English keeps the evidence notes and unchecked paths explicit.

Both archive builds and all current Debug and Release static proofs pass.
Both shared Debug checks pass after the original-DLL import gates, including the audio registry and dispatcher checks.
All six actual linked SafeSEH entries remain present.
The audio registry fixture covers the native preinitialized-pool case, not the exit-registration startup branch.
Native game callbacks, formatter backends, profile lifecycle, RTS heap operations, hardware interfaces, and full-game execution remain unchecked.
No original executable or DLL ran, and no original assets or private extracts left the workspace.

## Earlier callback integration checkpoint

Five coherent recovery batches add 73 original bodies and 7677 original instruction bytes.
Thirty-five complete new data owners add 14419 original bytes, without compiler alignment padding.
The complete game remains unrecovered and does not yet link as a game executable.

Core adds the complete server callback, both context visitors, the native options copy, and four phase/control methods.
All three original game callbacks now have source bodies.
The server callback retains repeated phase reads, the four-case switch, context cleanup, and the original partially initialized options block.
Its record storage, session state, and many actual game providers remain unresolved.
The empty-context fixture runs no callback or game code and restores every changed context byte.

Graphics adds all eighteen numeric backends behind the formatter and assignment callbacks.
Both complete 29-record power tables and all four special-value texts retain their native bytes.
The old locale anchor now resolves through the actual locale DWORD with two flag-preserving address instructions.
The proof accounts for the extra three compiled bytes and checks every remaining byte, branch, and relocation.
This adds no placeholder owner or new recovered body.

The formatter integration fixture exposed an unresolved native thread-action table at `100750B0` during linking.
Its plausible record pattern does not establish its complete storage extent.
The fixture remains private and unrun, and the table remains an unsized external declaration.
No fake table, locale object, TLS state, or host converter supplies that dependency.
The numeric source bodies compile and pass their complete static proofs without a formatter-runtime claim.

Physics adds the complete deferred-profile text-loader graph, native tokenizer, span helper, and three name classifiers.
The parser retains the actual thread cursor, destructive trimming, ordered linked-list stops, and three virtual table reloads.
Its first virtual mode word retains the native pointer-derived upper bytes.
The final virtual call still receives the complete original mode word.
The full profile/TLS callback graph remains unrun, and no pool or sentinel extent enters this batch.

Networking adds eleven real RTS ring providers with their original exported names and argument order.
The import audit proves that main thunk `005CFF66` calls `ringbufHead`, not the earlier source's `ringbufTail`.
The corrected adapter and receive-head method now use the real head provider.
The providers retain all native descriptor load/store sequences, post-copy index reloads, cached capacity, and forward overlap behavior.
The ordinary-buffer fixture covers head/tail differences, wrapping, raw arithmetic, independent spans, and descriptor-alias cases without global queues or hardware.

Menus adds the actual audio option-startup graph and its channel registration providers.
The native producer and terminal consumer prove all 256 records, their 53-byte stride, and the complete 13568-byte storage span.
The eight channel-volume settings remain separate DWORD owners, not an inferred array.
Indices seven and eight retain their native shared setting, without a new input guard.
The seven relative-volume floats retain their actual indexed-loop bound and original bit patterns.
Startup and native audio interfaces remain unrun, without a substitute channel initializer or device provider.

Ponytail keeps each change within a real dependency graph, and simple-English keeps the evidence and limits explicit.
Both archive builds and all final static proofs pass in Debug and Release.
Both shared Debug checks pass after the original-DLL import gates, and all six actual SafeSEH entries remain present.
Native startup, game callbacks, full formatter and profile graphs, thread interleavings, and full-game execution remain unchecked.
No original executable or DLL ran, and no original assets or private extracts left the workspace.

## Earlier context integration checkpoint

The five recovery areas add 37 complete original bodies and 2882 original instruction bytes.
Twelve complete data owners add 13176 original bytes, without alignment padding.
The complete game still does not link as an executable.

Core adds the actual server context-update, report, acceptance, and close-caller graph.
The acceptance gates retain repeated phase-counter reads and the canonical physics model getter.
The socket update preserves both rounded float results, the original index, and the mode-flag reload after the view callback.
The report path retains its unbounded scan, signed prefix, actual buffers, explicit terminator, and real imported queue writer.
Four whole writable format strings add 43 bytes.
No new owner substitutes for the actual game records, view sequence, view records, phase counter, or queue pointer.

Networking adds both actual session-parameter tail dispatchers and the native socket-release and serial-cleanup providers.
The native socket type selects the real local, socket, serial, or TAPI release provider.
The serial cleanup retains its real reporting and Windows device boundaries.
The corrected Ghidra boundary separates the 22-byte core caller from the 56-byte networking dispatcher.
The old discontiguous export does not add another recovered body.

Physics adds the initialized-profile loader, both tree lookups, initialized value lookup, and section/assignment parsers.
The file lookup destroys its native local key before the final payload read.
The section lookup instead captures its payload before key destruction.
Two complete native register-dependent bodies preserve the successful slot pointer's upper bytes in the first virtual mode word.
Three distinct complete writable delimiter owners add eleven bytes.
The file-tree lifecycle, two key destructors, and complete section table remain unresolved, without invented tree or TLS storage.

Menus adds the actual channel-list startup, exit registration, reverse disposal, and complete pool initialization graph.
The complete 64-node pool, 1026-node queue pool, and two once bytes add 13118 loader-zero bytes.
Disposal retains the pending payload release, subsequent pool reload, ordered queue return, and the distinct active-node path.
Both empty finalizers match their actual one-byte native return bodies and are not unresolved stubs.
Voice allocation, channel reconciliation, and native audio interfaces remain unrecovered or unrun.

Graphics adds the actual PE entry and renderer lifecycle handler with their three-argument stdcall interfaces.
One complete four-byte loader-zero owner supplies the optional native hook.
Detach retains every canonical renderer-pointer reload, the actual byte at offset `7C`, and the captured allocation's destructor/free order.
Release inlines the real handler and removes its unreachable attach-failure rollback, while both standalone archive owners remain present.
The thread-action table and complete CRT initializer tables remain unresolved.

Both complete Debug and Release archives pass the new original-byte and current-object static proofs.
Both shared Debug checks pass after their original-DLL import gates.
All six actual SafeSEH handlers remain present in the linked recovered-source check.
The new native lifecycle, context, device, tree, profile, and audio graphs remain unrun.
No original executable or DLL ran, and no original assets or private extracts left the workspace.

## Current integration checkpoint

Five recovery batches add 53 complete original bodies and 4316 original instruction bytes.
Their native spans contain 1521 complete instructions.
Eight complete data owners add 36 original bytes, without alignment padding.
The full game still does not link as an executable.

Core adds all three server-phase orchestration bodies and five actual context visitors.
The model-mask walk retains its 48-model bound, all original model-provider calls, and the iterator's final pointer.
Phase two retains both phase/counter gates and the wrapped session-index arithmetic.
The sparse session initializer clears only the native fields and eight-DWORD span.
The phase-three packet retains its uninitialized sixteen-byte storage and both availability checks.
The transfer coordinator preserves the whole native stack words after byte-only query outputs.

Networking supplies all four actual transfer-query and close-reason providers for that coordinator.
The callback flag retains the captured count's upper bytes, while the original count remains a separate argument.
Both partial-EAX query results retain their actual upper bytes instead of a substituted Boolean result.
The output stores retain their original alias-sensitive read order.
The native import audit binds the queue operations to the existing recovered RTS tail and advance providers.
No new queue, transfer-record, or context-storage owner enters this batch.

Physics adds the guarded file-tree lifecycle, key destructors, deleting entries, constructors, recursive node erasure, and actual pool getters.
The complete twenty-byte tree, three guard bytes, and read-only section-table pointer add 27 bytes.
The existing section guard and file table remain canonical.
All seventeen bodies use readable C++, including the three proven empty native exit callbacks.
Their compiled cleanup can inline without proof-only attributes or replacement containers.
The three pool addresses remain genuine unsized external owners, without invented one-byte or 32-byte storage.

Menus adds actual target distribution, buffer allocation, active-node allocation, excess-buffer trimming, and reconciliation.
The complete flag and read-ahead scalar add five initialized writable bytes.
The allocator preserves the complete native callback flag word and the final argument's proven low-byte contract.
The x87 comparison retains its unordered and negative branches and subsequent raw scalar reload.
The source retains null-buffer insertion, the native node-exhaustion leak, callback reloads, and allocation-attempt counting.
No synthetic backend, node pool, device callback, or runtime fixture supplies that graph.

Graphics adds thirteen actual immediate-mode interface providers and one complete read-only four-byte color scale.
The methods retain native SDK call order, signed counts and indices, packed 24-byte input stride, and wrapped rectangle arithmetic.
The clear method retains the actual x87 conversions rather than a host SSE rounding model.
Textured quads capture one index, submit its texture coordinates, then read and submit the matching position.
The source claims no full renderer-table owner or OpenGL runtime result.

Both final Debug and Release archives pass all five new static proof chains.
The earlier initialized-profile proof also passes with the new exact canonical lifecycle and section-table owners.
Both shared Debug checks pass after their original-DLL import gates, and all six actual SafeSEH entries remain present.
The new native phase, transfer-callback, tree, allocator, audio, and OpenGL graphs remain unrun.
No original executable or DLL ran, and no original assets or private extracts left the workspace.

The preceding batch adds fifty-four complete bodies with 5,133 original instruction bytes.
Graphics adds fourteen drawable, context refresh, texture-reset, viewport, and scissor bodies.
Its three complete writable source-path literals contain 198 bytes.
The capability object remains an unsized external view because its complete extent is unproven.

Physics adds nine profile allocation, insertion, rotation, and output bodies without new data owners.
Both insertion paths retain their original search, links, recoloring, rotations, and output-store order.
The native allocator and three pool owners remain unresolved.

Menus adds twenty mode-one DirectSound backend, pool, listener, buffer, and lifetime bodies.
Nine complete owners contain 148 bytes, including both complete callback tables.
The native buffer pool and inherited buffer methods reuse their canonical providers.

Core adds eight response-service, timeout, threshold, and broadcast bodies with one complete four-byte readonly owner.
The code retains the x87 conversion, partial callback word, actual virtual methods, repeated state reads, and native packet scan.
Its sparse initializer does not claim the complete service state or percentage owner.

Networking adds three transfer-submission, tag, and ring-head bodies.
The existing message formatter now calls the actual recovered formatter instead of the host library.
Two complete writable string owners contain eleven bytes.
The two native empty-string views remain undefined because their enclosing owners are unproven.
The four existing formatter assertions remain in a separate unlinked source file; they are not reported as passing runtime checks.

The batch adds fifteen complete data owners with 361 bytes.
Debug and Release builds and static checks pass for the current code.
Both linked Debug checks pass their original-DLL import gates; all six actual SafeSEH entries remain present.
The new native callbacks, audio devices, renderer contexts, allocator, transfer, and response-service graphs remain unrun.
No original executable or DLL ran, and no original assets or private evidence left the workspace.

The latest batch adds fifty-two complete bodies with 6,722 original instruction bytes and 2,280 instructions.
Graphics adds ten context construction, registration, rebind, removal, and texture-release bodies.
The actual factory proves its complete forty-byte context allocation.
The context table and capability object remain genuine unsized views without new global owners.

Physics adds five native allocation, operation-dispatch, and accounting bodies.
The physical evidence also contains forty control-table bytes and fifty-eight padding bytes outside the instruction count.
Three complete writable DWORD owners add twelve bytes.
The code retains all ten callback cases, full result words, and the original counter-read and store order.
Thirteen deeper providers and the three profile-pool owners remain unresolved.

Menus adds twenty-two mode-three factory, backend, buffer, listener, and property bodies.
Fifteen complete owners add 232 bytes, including both callback tables and five native GUIDs.
The code retains the legacy twenty-byte descriptor, exact HRESULT gates, receiver reloads, x87 gain conversion, and native failure behavior.
It reuses the canonical buffer pool and inherited methods.

Core adds twelve status-packet, model-selection, view-transfer, context-update, and error-code bodies without new global data.
The packet builders retain partial local writes and separate FLOAT and DOUBLE conversions through x87.
The selector retains the two different age-rounding paths and the original status-word comparison.
The clear-receive thunk has separate address evidence without another body count.

Networking adds three transfer-match, queue-predicate, and tail-relative peek bodies without new data.
Both query results retain their original upper return bytes.
The three new core call sites consume only AL.
The peek retains its second tail read and one signed wrap subtraction without an added index guard.

The batch adds eighteen complete global owners with 244 bytes.
Debug and Release builds and current static checks pass.
Both linked Debug checks pass their original-DLL import gates, and all six actual SafeSEH entries remain present.
The four formatter assertions remain unlinked until the two native empty-string owners are proven.
The new context, device, model, allocator, dispatcher, transfer, and packet paths remain unrun.
No original executable or DLL ran, and no original assets or private evidence left the workspace.

## Static exports

The initial Ghidra analysis recognized 16816 functions in the main executable.
The initial export contains 16578 function bodies with no reported decompiler failures.
The exporter skips external functions and thunks.
A thunk transfers control to another function.
These counts describe recognized functions, not complete source recovery.
Ghidra can miss function boundaries or infer incorrect types.
The networking recovery already corrected an incorrect Ghidra function signature.

The main project is `analysis-local/main/NR2003.gpr`.
The main exports are in `.local/main/exports/NR2003.exe`.
The renderer project is physically in `.local/graphics`.
Ghidra accesses it through the junction `H:/OpenNR2003LocalGraphics`.
The full renderer exports are in `.local/graphics/full`.
Static analysis and exports finished for `rend_ogl.dll`, `rend_dxg.dll`, and `rendserv.dll`.
Static analysis and exports also finished for these support binaries:

| Binary | Recognized functions | Exported bodies | Reported failures |
| --- | --- | --- | --- |
| `rts.dll` | 1102 | 1091 | 0 |
| `server.exe` | 16814 | 16576 | 0 |
| `PapyRes.dll` | 94 | 93 | 0 |

Their project is `analysis-local/support/GameSupport.gpr`.
Their reports remain in `.local/support/exports`.
These exports require manual type and dependency recovery before they can compile.
The selected-function script recovered missing boundaries at `0x005AEF50`, `0x005AF160`, and `0x00488D00`.
Their new evidence remains in `.local/selected`.
The Windows procedure at `0x005F54D0` and socket sender at `0x005C5770` also received boundary recovery.
The initial export counts exclude these additions.
No original game executable ran.

## Next recovery work

Recover remaining session, record, view, phase, and storage providers for all three game callbacks.
Recover the remaining phase-specific context updates, session advancement, transfer dispatch, and complete response-service state owners.
Prove the complete native renderer thread-action owner before the full formatter graph can link or run.
Prove the complete native RTS pool owners and recover the remaining native allocation providers.
Recover the remaining profile, filesystem, allocator, and parser dependencies of the series and car loader.
Recover the remaining native audio startup and buffer-open dependencies for actual channel allocation.
Recover the remaining PCM variants, compressed decoding, and the remaining font, view, and resource integration.
Recover later writes and configuration for the model record arrays.
Recover native profile parsing, remaining track-segment dependencies, and later coefficient writes.
Recover protocol session state and remaining thread and signal initialization.
Prove the complete empty-string owners before linking the native message formatter into its retained runtime checks.
Recover the renderer interfaces, contexts, textures, and geometry.
Recover remaining subsystem initialization and connect the complete application startup chain.
Recover and compile the runtime library and dedicated server from their static exports.

The game loop, full menus, full physics, graphics integration, and network sessions remain incomplete.
The final executable also requires recovered data layouts, imports, resources, and module interfaces.

## Auxiliary publication and assembly conversions

This batch recovers the 80-byte auxiliary publication entry at `005210F0` in the existing core startup unit.
The static comparison covers 144 supplied callback scenarios for the native and compiled Release instruction streams.
The slot provider at `00520AF0` remains external.

Eight existing functions now use readable C++ instead of assembly.
The functions cover one graphics flag, one physics flag, four compressed-wave primitives, and two network lock wrappers.
These conversions add no new recovery credit.
All changed source units pass private x86 Debug and Release compilation.
The remaining graphics assembly also passes its SafeSEH assembly check.
The subsystem documents record the addresses, evidence, and comparison limits.

No new source file or build rule is necessary.
Private compiler objects are temporary evidence and do not constitute replacement game components.
The complete EXE and DLL replacements remain incomplete.
No original game code ran, and no original assets or private evidence left the workspace.

## Auxiliary damage dependencies

The next complete dispatcher at `00520AF0` now uses readable C++ in the existing core extended unit.
Its 655 native code bytes route all 27 switch kinds and preserve the live argument slots.
The dispatcher connects two new physics providers at `0054B9B0` and `0054BA50`, with 121 native bytes in total.
The remaining floating-point damage providers still need recovery or assembly conversion.

The core comparison passes 4,140 cases per native or compiler instruction stream.
The physics comparison passes 11,198 cases per provider and stream.
The checks qualify public memory operations, callback arguments, return conventions, and normal stack balance within their stated limits.

Four existing functions also move from assembly to C++.
They cover the lateral graphics selector, two compressed-wave pool operations, and protected-context exit registration.
Private x86 Debug and Release compilations pass, and the remaining graphics assembly passes its SafeSEH check.
No new source file or build rule is necessary.
Temporary compiler objects are removed after their hashes and disassembly are recorded.

The original binaries remain unchanged and local.
No original game code, replacement component, or historical check executable ran.
Complete replacement EXE and DLL targets remain unfinished.

## Auxiliary sample startup path

The refresh, idle cleanup, and startup entries at `00521000`, `00520860`, and `00520260` now have C++ definitions in the existing extended unit.
Their 469 native bytes retain sample publication order, live reads, callback packets, and byte counters.
Startup composes the actual new refresh and cleanup bodies in the static comparison.
Both private compiler configurations pass 61 cases per entry and stream.
All selected executable instructions enter the comparison, with padding recorded separately.

Physics evidence records both mutable refresh tables, the getter's true ST0 behavior, and the bounded cleanup return-lane audit.
The tables still lack proven enclosing storage owners.
The new getter binding is only a declaration and adds no helper function.

Six existing functions also move from assembly to C++.
They cover convex-region deletion, two mono voice clones, and three socket availability predicates.
Their private compilations and focused static comparisons pass.
Temporary compiler objects are removed after evidence capture.
No source file or build rule is added.
No original game code ran, and no original assets or private evidence left the workspace.
Complete replacement EXE and DLL targets remain unfinished.

## Auxiliary scoring and selection

The score at `00520440` and selector at `005203D0` now have C++ definitions in the existing extended unit.
Their 337 native code bytes retain live table reads, argument-slot reuse, extended scoring, and the 27-index selection loop.
The selector retains its counter write when an enabled scan finds no positive winner.
Both private compiler configurations pass 904 score cases and 39 composed selector cases per stream.
The numerical and memory comparison limits remain explicit in the core document.

Physics evidence records the exact mutable byte-limit and FLOAT-weight read views.
These views and the activity scale still lack proven enclosing storage owners.
The existing minus-one owner remains shared.

Nine existing functions also move from assembly to C++.
They cover the shader-key comparator, five voice-pool providers, and three receive-queue wrappers.
Their private compilations and focused static comparisons pass.
The temporary compiler objects are removed after evidence capture.
No source file or build rule is added.
No original game code ran, and no original assets or private evidence left the workspace.
Complete replacement EXE and DLL targets remain unfinished.

## Ratio writer and subsystem conversions

Seventeen existing functions now use readable C++ in their existing units.
The damage ratio writer at `0054B5A0` moves from its assembly unit into the extended C++ unit.
The shader-key copy, two physics getters, three voice-pool operations, and ten socket dispatch getters complete this batch.
These conversions add no new recovered-function or storage-owner credit.

The ratio writer passes 7,032 static cases per stream, and its updated dispatcher passes 4,140 cases per stream.
The subsystem documents record the other focused static comparisons and their limits.
Both affected core units and all changed subsystem units pass private Debug and Release compilation.
Current core objects preserve a concurrent relay update while retaining proof only for the selected ratio writer and dispatcher.
The temporary compiler objects are removed after hashes and disassembly are retained.

No source file or build rule is added.
No original game code ran, and no original assets or private evidence left the workspace.
Complete replacement EXE and DLL targets remain unfinished.

## Scalar damage providers and resource lifetimes

Five scalar damage writers now have C++ definitions in the existing extended unit.
Their addresses are `0054B800`, `0054B840`, `0054B880`, `0054B8C0`, and `0054B900`, with 249 native bytes in total.
They preserve the native x87 conversion and field access order in the checked compiler outputs.
Each writer passes 6,912 static comparisons per instruction stream.
The dispatcher also passes its 4,140-case comparison after its five calls receive actual stack-packet preservation.
The current source contains an explicit limit for invalid casts when the compiler changes.

Six existing functions also move from assembly to C++.
They cover OpenGL material reference deletion, four wave-buffer primitives, and socket index calculation.
Private x86 Debug and Release compilations pass.
The subsystem documents record the focused static comparisons and their limits.
Temporary compiler objects are removed after evidence capture.

Physics evidence now records the complete indexed writer at `0054B6C0`, its conversion helper, and eleven descriptor read views.
That evidence packet contains no writer or descriptor owner definition.
At that checkpoint, the indexed writer at `0054B9F0` and the existing ratio assembly remained further dependencies.
No new source file or build rule is necessary for this batch.
No original game code ran, and no original assets or private evidence left the workspace.
Complete replacement EXE and DLL targets remain unfinished.

## Indexed damage and descriptor consumers

The complete indexed damage writers at `0054B6C0` and `0054B9F0` now have C++ definitions in the existing extended unit.
Their 353 native bytes preserve descriptor reads, extended conversion, NaN branches, and packed field publication.
The dispatcher retains actual stack arguments through both new method calls.
Private Debug and Release compilations pass after three small repairs to existing SDK integration in the extended unit.
The static comparisons pass 1,276 and 3,312 cases per writer stream, plus 4,140 cases per dispatcher stream.

Physics also recovers the descriptor vector reader at `00548760` and the component bit writer at `0054B7D0`.
These two providers add 82 native bytes in existing source files.
Their static comparisons cover public operation order, full return values, preserved registers, and normal stack cleanup.
The descriptor remains borrowed. Its allocation boundary and storage owner remain unresolved.

Six existing functions move from assembly to C++ in the graphics, menus, and networking units.
They cover basic-adapter deletion, three mono voice length queries, and two socket-pool predicates.
Their private compilations and focused static comparisons pass.
No new source file is necessary. Temporary compiler objects are removed after evidence capture.
No original game code ran, and no original assets or private evidence left the workspace.
Complete replacement EXE and DLL targets remain unfinished.

## Auxiliary update and complete shader insertion

Two new core functions now implement auxiliary update and pending total, covering 301 native bytes.
The existing damage accumulator also moves from assembly to C++ in the extended unit.
Each of these three entries passes 74 static cases per native or compiler stream.
Four private core compilations pass, with one accumulator definition across the two affected units.

The complete 568-byte OpenGL shader-cache insertion function now uses C++.
The shader-cache unit contains no assembly.
Its 2,072 cases compare public operations and final state, with separate tree-balance, ordering, count, and parent-link checks.
Three native instructions remain outside case coverage; their alternate stores remain in source and compiler output.
Four existing mono lifetime functions also move from assembly to C++, covering 86 native bytes.
Their checks retain the incoming delete-flag read after the disposal callback.
The context socket getter and report wrapper also move from assembly to C++, covering 39 native bytes.
Their 606 static comparisons retain the incoming capacity home as queue output storage.
The subsystem documents record the compiler checks and remaining limits.

No new source unit or build rule is necessary.
No original game code runs, and no original assets or private evidence leave the workspace.
Complete replacement EXE and DLL targets remain unfinished.
